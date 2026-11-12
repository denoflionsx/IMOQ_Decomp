#!/usr/bin/env python3
"""Split the retail images and write build.ninja."""
import argparse
import hashlib
import json
import re
import shlex
import shutil
import subprocess
import sys
from functools import cache
from io import StringIO
from pathlib import Path
from tempfile import TemporaryDirectory

import ninja_syntax
from rabbitizer import TrinaryValue
import spimdisasm
from splat.scripts import split
from splat.util import symbols
from tools.buildtools.elf_patcher import CROSS, read_elf, read_symbol_names, restore_names, symbols as elf_symbols
from tools.buildtools.mwcc import source_lines
from tools.buildtools.gcc_support import SECTIONS as GCC_SECTIONS, PREFIX as GCC_PREFIX
from tools.setup import GCC_SUPPORT_LIBRARY, DVP_ASSEMBLER, GCC_TOOLCHAINS, JANUARY_LINKER, LINKER, MW_ASSEMBLER, MWCC_TOOLCHAINS

TARGETS = {
    'main': 'SLUS_202.67', 'gcmn': 'GCMN.PRG', 'demo': 'DEMO.PRG',
    'desktop': 'DESKTOP.PRG', 'toppage': 'TOPPAGE.PRG',
}
# The PS2 linker aligns segment ends independently of section starts.
SEGMENT_ALIGNMENT = 0x80
WIBO = 'tools/toolchain/wibo'
PATCHER = 'tools/buildtools/elf_patcher.py'
# The asset pipeline writes regenerated data tables here; they replace include/'s retail copies.
ASSET_INCLUDE = 'build/assets/include'
ASSET_TABLES = [f'{ASSET_INCLUDE}/source/{name}' for name in ('datatbl_files.inc', 'datatbl_offsets.inc', 'seWavTbl.inc',
                                                                    'strtbl_files.inc', 'strtblp_files.inc', 'strmsg_text.inc', 'evmsg_text.inc', 'msgtbl_text.inc',
                                                                    'mailtbl_text.inc', 'mailtblp_text.inc',
                                                                    'bbsmsg_text.inc', 'bbsmsgP_text.inc', 'menumsg_text.inc', 'spcchat_text.inc', 'rtownnpc_text.inc',
                                                                    'itemtbl_text.inc', 'equiptbl_text.inc', 'skilltbl_text.inc', 'bosstbl_text.inc',
                                                                    'enemytbl_text.inc', 'npctbl_text.inc', 'gimtbl_text.inc', 'srdata_text.inc', 'loaddisp_text.inc', 'chartbl_text.inc',
                                                                    'snddtbl_tables.inc', 'book_text.inc', 'world_man_text.inc', 'voicetbl.inc', 'trapitemlist_tables.inc', 'fetbl_tables.inc',
                                                                    'itemlist_tables.inc', 'enelist_tables.inc', 'shoplist_tables.inc', 'charitem_tables.inc', 'tradelst_tables.inc',
                                                                    'BossSkilltbl_text.inc', 'LvUpPar_text.inc')]
ASSET_TABLES += [f'{ASSET_INCLUDE}/system/font_spacing.inc']
# Font sheets packed from disc/FONT/, assembled in place of splat's retail extraction of main's vu/ segments.
ASSET_FONTS = ('vu/kf14x16', 'vu/kf20x20', 'vu/kfa20x20', 'vu/kfa14x16', 'vu/ef12x20', 'vu/ef8x16')
BASE_FLAGS = '-c -g -Cpp_exceptions off -RTTI off -enum min -str readonly' + (f' -I{ASSET_INCLUDE}' if Path('disc').is_dir() else '') + ' -Iinclude -Isrc'
# Retail precompiled the engine headers: their inlines have no debug records, unit names start past them.
PREFIX = 'include/prefix.pch'
# Settings by source directory: "dir/" covers its units; a unit key overrides.
# MWCC 3.0.1 for the game, 3.0 for the runtime and MSL; `-sym off` where retail has no debug records.
MWCC_DEFAULT = dict(version='3.0.1', flags='-O2,p -inline auto,level=8', prefix=PREFIX)
# Retail's data symbols: MWCC units drop external data the link stripped.
RETAIL_DATA = 'build/retail_data.txt'
MWCC_UNITS = {
    'mw/': dict(version='3.0', prefix=None, flags='-O3,p -inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on -pragma "tailcall off" -sym off'),
    'mw/MWRTTI': dict(flags='-Isrc/msl -O3,p -inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on -wchar_t on -pragma "tailcall off" -sym off'),
    'mw/ExceptionHandler': dict(flags='-O4,p -inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on -wchar_t on -pragma "tailcall off" -sym off'),
    'mw/gcc_wrapper': dict(version='3.0.1', flags='-O3,p -inline auto -sdatathreshold 0 -lang c++'),
    # Metrowerks built MSL against newlib 1.8's headers.
    'msl/': dict(version='3.0', prefix=None, flags='-Isrc/msl -O4,p -inline auto,level=8 -RTTI on -Cpp_exceptions on -wchar_t on -DNEWLIB_1_8'),
    'msl/iostream': dict(sdk_layout=True),
    'source/dtmenu': dict(flags='-O2,p -inline auto,level=8 -sym off'),
    'source/mwUtils_PS2': dict(flags='-O2,p -inline auto,level=8 -lang c++'),
    # libcc3d's own view of the engine headers (LIBCC3D_IMPL).
    'system/libcc3d': dict(prefix='include/prefix_libcc3d.pch'),
}
# EE GCC: Sony libraries use DTL-S13010; newlib and libgcc use 2.96 with the 991111 assembler.
NEWLIB = dict(compiler='2.96', assembler='2.9-991111', flags='-O2 -G0 -g -fno-builtin', assembly_flags='-g')
GCC_UNITS = {
    'sdk/': dict(compiler='2.9-dtls13010', assembler='2.9-dtls13010', assembler_cpu='5900', flags='-O2 -G0'),
    'sdk/libdev/': dict(source_directory=True),
    'sdk/libipu/': dict(source_directory=True),
    'sdk/libkernl/': dict(source_directory=True),
    'sdk/libmpeg/': dict(source_directory=True),
    'sdk/libpad/': dict(source_directory=True),
    'sdk/libvu0/': dict(source_directory=True),
    'sdk/libc/': dict(NEWLIB, assembly_layout='newlib'),
    'sdk/libgcc/': NEWLIB,
    'sdk/libm/': NEWLIB,
    'sdk/libc/_free_r': dict(flags=NEWLIB['flags'] + ' -fargument-noalias-global'),
    'sdk/libc/abort': dict(flags=NEWLIB['flags'] + ' -fno-optimize-sibling-calls'),
    'sdk/libkernl/diei': dict(flags='-Os -G0'),
    'sdk/libkernl/tlbfunc': dict(flags='-O2 -G0 -fexceptions -fsjlj-exceptions'),
    'sdk/libm/fabsf': dict(flags=NEWLIB['flags'] + ' -mcpu=r4000'),
    'sdk/libm/modff': dict(assembler='2.96', assembler_cpu='4000'),
}
# Original libgcc fine-grained modules compiled from the shared period source.
LIBGCC_FP_UNITS = {
    '__make_fp': 'make_sf',
    '__make_dp': 'make_df',
    '__pack_f': 'pack_sf',
    '__pack_d': 'pack_df',
    '__unpack_f': 'unpack_sf',
    '__unpack_d': 'unpack_df',
    '__fpcmp_parts_d': 'fpcmp_parts_df',
    '_fpadd_parts': 'addsub_df',
    'dpcmp': 'compare_df',
    'dpdiv': 'div_df',
    'dpmul': 'mul_df',
    'dptofp': 'df_to_sf',
    'dptoli': 'df_to_si',
    'dptoul': 'df_to_usi',
    'fptodp': 'sf_to_df',
    'fptosi': 'sf_to_si',
    'fptoui': 'sf_to_usi',
    'litodp': 'si_to_df',
    '__thenan_df': 'thenan_df',
}
for unit, module in LIBGCC_FP_UNITS.items():
    single = (module.endswith('_sf') and not module.startswith('df_')) or module.startswith('sf_')
    defines = '-DFINE_GRAINED_LIBRARIES -DFLOAT_BIT_ORDER_MISMATCH -DUS_SOFTWARE_GOFAST -DNO_DENORMALS -DL_' + module
    if single:
        defines += ' -DFLOAT -DLARGEST_EXPONENT_IS_NORMAL'
    GCC_UNITS['sdk/libgcc/' + unit] = dict(source='src/sdk/libgcc/period/fp-bit.c', compiler='2.96', assembler='2.96',
                                         flags='-O2 -G0 -g1 ' + defines, libgcc_layout='fp' if single else 'dp')

# The integer helpers share GCC's real fine-grained libgcc2 source.
LIBGCC_INTEGER_UNITS = ('__divdi3', '__fixsfdi', '__fixunsdfdi', '__fixunssfdi', '__floatdidf',
                       '__floatdisf', '__moddi3', '__muldi3', '__udivdi3', '__umoddi3')
for unit in LIBGCC_INTEGER_UNITS:
    defines = '-D__GNUC__=2 -D__GNUC_MINOR__=96 -D__GNUC_PATCHLEVEL__=0 -D__mips__ '
    defines += "'-D__SIZE_TYPE__=unsigned int' -D__PTRDIFF_TYPE__=int "
    defines += '-DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -DL_' + unit[2:]
    GCC_UNITS['sdk/libgcc/' + unit] = dict(source='src/sdk/libgcc/period/integer/libgcc2.c', compiler='2.96',
                                         assembler='2.9-dtls13010' if unit == '__fixsfdi' else '2.96',
                                         flags='-O2 -G0 -g1 ' + defines, libgcc_layout='integer')

# Toolchain for `.S` units.
GAS_VERSION = '2.9-dtls13010'
# Retail's exception table is empty; compiled ones are not linked.
DATA_SECTIONS = {'.data', '.rodata', '.sdata', '.sbss', '.bss', '.init', '.vtables', '.exception', '.exceptix'}
AS_FLAGS = '-EL -march=r5900 -mabi=o64 -G0 -no-pad-sections -mno-pdr -mno-branch-relocs -Iinclude'
# `ninja modern`: non-matching current-GCC build in build/modern, retail's EABI (64-bit registers, 32-bit long).
# The game halts with null stores, puns types and declares a static extern first, hence the -f flags.
MODERN_FLAGS = ('-EL -march=r5900 -mabi=eabi -mgp64 -mlong32 -mhard-float -msingle-float -mno-abicalls -fno-pic -G0 -O2 '
                '-ffreestanding -fno-strict-aliasing -fno-delete-null-pointer-checks -fwrapv -nostdinc -Iinclude -Isrc')
MODERN_COMPILERS = {
    '.c': 'mips-linux-gnu-gcc -std=gnu89',
    '.cpp': 'mips-linux-gnu-g++ -std=gnu++98 -fno-exceptions -fno-rtti -fpermissive -nostdinc++ -Wno-write-strings -Wno-multichar',
}
MODERN_ASSEMBLER = 'mips-linux-gnu-as -EL -march=r5900 -mabi=eabi -mgp64 -G0 -Iinclude'
MODERN_LINKER = 'mips-linux-gnu-ld -EL --no-warn-mismatch -nostdlib'


def current_gcc_flags(unit, source, settings):
    """Current compiler arguments for the same fine-grained runtime module."""
    if settings.get('libgcc_layout') == 'integer':
        return ['-DIN_LIBGCC2', '-D__GCC_FLOAT_NOT_NEEDED', '-Dinhibit_libc', '-DNO_ASM',
                '-DL_' + unit.rsplit('/', 1)[1][2:], '-I' + str(source.parent),
                '-include', str(source.with_name('ee-libgcc-target.h'))]
    return [flag for flag in shlex.split(settings.get('flags', '')) if flag.startswith('-D')]


def unit_settings(table, unit, defaults=()):
    """Defaults, then matching directory entries, then the unit's own."""
    settings = dict(defaults)
    for key in sorted(table, key=len):
        if unit == key or (key.endswith('/') and unit.startswith(key)):
            settings.update(table[key])
    return settings


def config_path(target, suffix='.yaml'):
    directory = Path('config') if target == 'main' else Path('config', target)
    return directory / (target + suffix)


def write_file(path, text):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def clean():
    for name in ('build', 'asm', 'assets', 'obj'):
        path = Path(name).resolve()
        assert path.parent == Path.cwd().resolve()
        if path.exists():
            shutil.rmtree(path)


@cache
def asm_labels(path):
    return re.findall(r'^(?:glabel|dlabel|jlabel) (\S+)', path.read_text(), re.M)


@cache
def source_path(unit):
    shared = unit_settings(GCC_UNITS, unit).get('source')
    if shared:
        return Path(shared)
    # MWCC names __sinit_* after the file, case included (sndSYS.CPP).
    parent = Path('src', unit).parent
    return next((p for p in parent.glob(Path(unit).name + '.*')
                 if p.suffix.lower() in ('.c', '.cpp', '.s')), None)


def prefix_output(prefix):
    return f'build/{Path(prefix).stem}.mch'


def symbol_name_files(target):
    tables = [config_path(target, '.symbol_names.tsv')]
    if target != 'main':
        tables.append(config_path('main', '.symbol_names.tsv'))
    return tables


def declared_symbols(target):
    return {line.partition('=')[0].strip()
            for line in config_path(target, '.symbol_addrs.txt').read_text().splitlines() if '=' in line}


@cache
def symbol_names(target):
    return read_symbol_names(symbol_name_files(target))


def rodata_literals(rodata_section, target, image):
    """{name: hex bytes} of the '@' literals in a rodata section."""
    literals = {}
    if rodata_section is not None:
        for symbol in rodata_section.symbolList:
            name = symbol.getNameUnquoted()
            if not symbol_names(target).get(name, name).startswith('@'):
                continue
            value = image[symbol.vromStart:symbol.vromEnd]
            size = symbol.contextSym.userDeclaredSize
            if size is not None:
                value = image[symbol.vromStart:symbol.vromStart + size]
            elif symbol.isString() and b'\0' in value:
                end = value.index(0) + 1
                if not any(value[end:]):
                    value = value[:end]
            literals[name] = value.hex()
    return literals


def split_function_assembly(segment, target, image, link_objects):
    directory = Path('asm', target, 'nonmatchings', segment.name)
    directory.mkdir(parents=True, exist_ok=True)
    rodata = segment.siblings.get('.rodata')
    if (rodata is not None and segment.type in ('c', 'cpp')
            and str(Path('build', str(rodata.asm_out_path()) + '.o')) in link_objects):
        rodata = None
    rodata_section = rodata.spim_section.get_section() if rodata is not None else None
    literals = rodata_literals(rodata_section, target, image)
    entries = spimdisasm.mips.FunctionRodataEntry.getAllEntriesFromSections(segment.spim_section.get_section(), rodata_section)
    # Explicit string padding for mwccgap placeholders.
    string_guesser = spimdisasm.common.GlobalConfig.RODATA_STRING_GUESSER_LEVEL
    spimdisasm.common.GlobalConfig.RODATA_STRING_GUESSER_LEVEL = 0
    try:
        for entry in entries:
            if entry.function is not None:
                for instruction in entry.function.instructions:
                    instruction.flag_r5900UseDollar = TrinaryValue.TRUE
                path = directory / (entry.function.getNameUnquoted() + '.s')
                file = StringIO()
                file.write('.set noat\n.set noreorder\n')
                # Alignment is relative to this file.
                parents = {}
                for symbol in entry.rodataSyms + entry.lateRodataSyms:
                    parent = symbol.parent
                    if parent is not None and id(parent) not in parents:
                        parents[id(parent)] = (parent, parent.vram)
                        parent.vram = symbol.vram
                try:
                    entry.writeToFile(file)
                finally:
                    for parent, vram in parents.values():
                        parent.vram = vram
                write_file(path, file.getvalue())
            else:
                for symbol in entry.rodataSyms + entry.lateRodataSyms:
                    path = directory / (symbol.getNameUnquoted() + '.s')
                    alignment = symbol.contextSym.getAlignment()
                    if alignment is None:
                        alignment = min(16, symbol.vram & -symbol.vram) if symbol.vram else 1
                    write_file(path, f'.section .rodata\n.align {alignment.bit_length() - 1}\n' + symbol.disassemble())
    finally:
        spimdisasm.common.GlobalConfig.RODATA_STRING_GUESSER_LEVEL = string_guesser
    return literals


def split_data_assembly(segment, target):
    directory = Path('asm', target, 'nonmatchings', segment.name)
    directory.mkdir(parents=True, exist_ok=True)
    section = segment.get_linker_section_linksection()
    string_guesser = spimdisasm.common.GlobalConfig.DATA_STRING_GUESSER_LEVEL
    spimdisasm.common.GlobalConfig.DATA_STRING_GUESSER_LEVEL = 0
    try:
        for symbol in segment.spim_section.get_section().symbolList:
            alignment = symbol.contextSym.getAlignment()
            if alignment is None:
                alignment = min(16, symbol.vram & -symbol.vram) if symbol.vram else 1
            path = directory / (symbol.getNameUnquoted() + '.s')
            write_file(path, f'.section {section}\n.align {alignment.bit_length() - 1}\n' + strip_zero_pads(symbol.disassemble()))
    finally:
        spimdisasm.common.GlobalConfig.DATA_STRING_GUESSER_LEVEL = string_guesser


# One symbol per mwccgap placeholder: drop Splat's folded zero pads.
ZERO_PAD = re.compile(r'\nnonmatching (D_\w+)\n\n/\* Automatically generated and unreferenced pad \*/\n'
                      r'dlabel \1\n((?:[^\n]*\.(?:byte|short|word|space) 0x0+\n)+)enddlabel \1\n')


def strip_zero_pads(text):
    return ZERO_PAD.sub('\n', text)


def build_target(ninja, target, basename, entries):
    groups = {id(entry.segment.get_most_parent()): entry.segment.get_most_parent() for entry in entries}
    segments = [segment for group in groups.values() for segment in group.subsegments]
    linked = {segment.name: 'S' if segment.type == 'gas' else segment.type for segment in segments if segment.type in ('c', 'cpp', 'gas')}
    # Retail aligned `.S` objects beyond their `.align`.
    text_align = {segment.name: segment.align for segment in segments if segment.type == 'gas' and segment.align}
    link_objects = {str(entry.object_path) for entry in entries if entry.object_path is not None}

    data = Path('iso', basename + ('.rom' if target == 'main' else '')).read_bytes()
    pieces, code_units, literals, data_literals = [], [], {}, {}
    for seg in segments:
        if seg.type == 'o' and Path(seg.name).parts[0] == 'src' and not seg.section.startswith('.text'):
            # Compiled section placed by another image, e.g. overlay small data in main.
            unit = str(Path(seg.name).relative_to('src').with_suffix(''))
            pieces.append(dict(unit=unit, path=None, section=seg.section, asmsection=seg.section, compiled=True))
        if seg.type in ('o', 'pad'):
            continue
        kind, unit = seg.type, seg.name
        if kind in ('asm', 'c', 'cpp', 'hasm', 'gas'):
            if not unit.endswith('.sinit'):
                code_units.append(unit)
            path = seg.asm_out_path() if kind == 'hasm' else Path(f'asm/{target}/{unit}.s')
            if kind in ('asm', 'c', 'cpp') and source_path(unit) is not None:
                literals[unit] = split_function_assembly(seg, target, data, link_objects)
                # Compiled code may use literals kept by assembly-owned rodata.
                rodata = seg.siblings.get('.rodata')
                if kind in ('c', 'cpp') and rodata is not None and rodata.type == 'rodata':
                    data_literals[unit] = rodata_literals(rodata.spim_section.get_section(), target, data)
        elif hasattr(seg, 'asm_out_path'):
            path = seg.asm_out_path()
        else:
            path = seg.out_path()
        section = seg.get_linker_section_linksection()
        if section in ('.data', '.bss', '.sdata', '.sbss') and source_path(unit) is not None:
            split_data_assembly(seg, target)
        obj = Path('build', str(path) + '.o')
        if str(obj) in link_objects and kind == 'vutext':
            ninja.build(str(obj), 'dvp_as', str(path), implicit=[DVP_ASSEMBLER])
        elif kind == 'hasm' and unit == 'source/crt0':
            ninja.build(str(obj), 'mw_as', str(path), implicit=[WIBO, MW_ASSEMBLER, 'tools/buildtools/mw_as.py'])
        elif str(obj) in link_objects:
            alignment = seg.align or (min(16, seg.vram_start & -seg.vram_start) if seg.vram_start else 1)
            align = ' '.join(f'--align-section={s}:{alignment if s == section else 1}'
                             for s in ('.text', '.data', '.rodata', '.init', '.vtables', '.sdata', '.sbss', '.bss'))
            dependencies = [CROSS + 'as', 'include/macro.inc', 'include/gte_macros.inc']
            rule = 'ee_as'
            if kind.endswith('bin'):
                dependencies.append(str(seg.bin_path()))
                if target == 'main' and unit in ASSET_FONTS and Path('disc').is_dir():
                    rule = 'ee_as_asset'
                    dependencies.append(f'build/{seg.bin_path()}')
            obj.parent.mkdir(parents=True, exist_ok=True)
            ninja.build(str(obj), rule, str(path), implicit=dependencies, variables={'align': align})
        mwsection = '.init' if unit.endswith('.sinit') else '.vtables' if unit.endswith('.vt') else section
        owner = unit.removesuffix('.sinit').removesuffix('.vt')
        pieces.append(dict(unit=owner, path=path, section=mwsection, asmsection=section, compiled=kind.startswith('.')))

    names = symbol_names(target)
    refs, defs = set(), set()
    for piece in pieces:
        if piece['path'] is None:
            continue
        # Extraction-only references add no assembly linkage.
        if str(Path('build', str(piece['path']) + '.o')) not in link_objects:
            continue
        assembly = piece['path'].read_text()
        refs.update(re.findall(r'(?:\.word\s+|%(?:hi|lo|gp_rel)\()([A-Za-z_.$][\w.$]*)', assembly))
        defs.update(asm_labels(piece['path']))
    refs_path = f'build/{target}/asm_refs.txt'
    write_file(refs_path, ''.join(name + '\n' for name in sorted(refs - defs)))
    main_names = declared_symbols('main')
    safe_names = declared_symbols(target)
    duplicate_names = {re.sub(r'_[0-9A-F]{6,8}$', '', n) for n in safe_names if re.search(r'_[0-9A-F]{6,8}$', n)} & safe_names
    source_dependencies = sorted({WIBO, CROSS + 'as', CROSS + 'objcopy',
                                  'tools/buildtools/mwcc.py', 'tools/buildtools/mwcc_run.py', 'tools/setup.py', PATCHER,
                                  *map(str, symbol_name_files(target)),
                                  *map(str, Path('tools/mwccgap/mwccgap').glob('*.py'))})
    return dict(target=target, basename=basename, entries=entries, linked=linked, link_objects=link_objects,
                pieces=pieces, code_units=code_units, names=names, refs_path=refs_path, main_names=main_names,
                duplicate_names=duplicate_names, source_dependencies=source_dependencies, literals=literals, data_literals=data_literals,
                text_align=text_align)


def build_units(ninja, image, owned_sections, retail_names, objdiff_units):
    """Compile edges for one image's units."""
    target, entries, linked, pieces = image['target'], image['entries'], image['linked'], image['pieces']
    names, refs_path = image['names'], image['refs_path']
    commands = []
    padding = [piece['unit'] for piece in pieces if piece['unit'].startswith('padding/')]
    for unit in dict.fromkeys([*image['code_units'], *linked, *padding]):
        src = source_path(unit)
        report = dict(name=f'{target}/{unit}', target_path=f'obj/{target}/{unit}.o',
                      metadata=dict(complete=False, progress_categories=[target]))
        if unit in image['code_units']:
            objdiff_units.append((report, [Path(f'asm/{target}/{unit}.s')]))
        elif unit in padding or (src and src.suffix.lower() in ('.c', '.cpp')):
            # Initializer code has its own comparison outside the data totals.
            assembly = [piece['path'] for piece in pieces if piece['unit'] == unit and piece['path']
                        and piece['section'] in DATA_SECTIONS and piece['section'] != '.init']
            if assembly:
                category = 'linker-padding' if unit in padding else 'data-only'
                report['metadata']['progress_categories'].append(category)
                objdiff_units.append((report, list(dict.fromkeys(assembly))))
        if src is None:
            if unit in linked:
                raise ValueError(f'{unit}: linked source unit has no source file')
            continue
        if src.suffix == '.s':
            # Native assembly, linked by Splat.
            report['metadata']['source_path'] = str(src)
            continue
        if unit not in linked:
            raise ValueError(f'{unit}: its layout does not link this source unit')
        is_c = src.suffix.lower() == '.c'
        is_gas = src.suffix == '.S'
        gcc = unit_settings(GCC_UNITS, unit)
        if not is_gas:
            commands.append({'directory': str(Path.cwd()), 'file': str(src),
                             'arguments': ['clang' if is_c else 'clang++', '-m32', '-std=gnu89' if is_c else '-std=c++98',
                                           '-Iinclude', '-Isrc',
                                           *current_gcc_flags(unit, src, gcc),
                                           '-fsyntax-only', str(src)]})
        sources = set()
        has_assembly = re.search(r'^\s*INCLUDE_(?:ASM|RODATA)\(', ''.join(source_lines(src, sources)), re.M) is not None
        obj = f'build/{target}/src/{unit}{src.suffix}.o'
        raw = str(Path(obj).with_suffix('.raw.o'))
        report['metadata'].update(complete=not has_assembly, source_path=str(src))
        report['base_path'] = obj
        dependencies = image['source_dependencies'].copy()
        variables = {'raw': raw}
        if gcc:
            if src.suffix not in ('.c', '.S'):
                raise ValueError(f'{unit}: EE GCC requires a C or preprocessed assembly unit')
            if has_assembly:
                raise ValueError(f'{unit}: EE GCC units have no assembly fallbacks')
            rule = 'ee_gcc'
            profile = GCC_TOOLCHAINS[GAS_VERSION if is_gas else gcc['compiler']]
            assembler_profile = GCC_TOOLCHAINS[GAS_VERSION if is_gas else gcc['assembler']]
            variables['libgcc_layout'] = '--libgcc-layout ' + gcc['libgcc_layout'] if gcc.get('libgcc_layout') else ''
            if gcc.get('libgcc_layout'):
                dependencies += ['tools/buildtools/ee_libgcc.py']
                if gcc['libgcc_layout'] != 'integer':
                    dependencies += [str(src.with_name('fp-bit.h'))]
            source_dir = '--source-directory' if gcc.get('source_directory') else ''
            if is_gas and gcc.get('assembly_layout') == 'newlib':
                source_dir = '--newlib-layout'
            variables.update(flags=gcc.get('assembly_flags', '') if is_gas else gcc['flags'], gcc=profile['compiler'], gcc_cpp=profile['cpp'],
                             gcc_as=assembler_profile['assembler'], gcc_as_cpu=gcc['assembler_cpu'],
                             source_dir=source_dir)
            dependencies += [profile['compiler'], profile['cpp'], assembler_profile['assembler'], 'tools/buildtools/ee_gcc.py', 'tools/buildtools/mwcc_run.py']
        else:
            rule = 'mwcc'
            mwcc = unit_settings(MWCC_UNITS, unit, MWCC_DEFAULT)
            profile = MWCC_TOOLCHAINS[mwcc['version']]
            compiler = profile.get('recomp', profile['compiler'])
            flags = mwcc['flags']
            if mwcc['prefix']:
                flags += f' -prefix {prefix_output(mwcc["prefix"])}'
                dependencies.append(prefix_output(mwcc['prefix']))
            variables.update(flags=flags, compiler=compiler,
                             msl_layout='--msl-layout' if mwcc.get('sdk_layout') else '',
                             names=' '.join('--symbol-names ' + str(path) for path in symbol_name_files(target)))
            dependencies += [compiler]
            if mwcc.get('sdk_layout'):
                dependencies += ['tools/buildtools/mwcc_msl.py', str(Path(compiler).with_name('LMGR326B.dll'))]
        owned = owned_sections[unit]
        keep = f'build/{target}/keep/{unit}.txt'
        code = Path(f'asm/{target}/{unit}.s')
        functions = re.findall(r'^glabel (\S+)', code.read_text(), re.M) if code.exists() else []
        link = f'build/src/{unit}.{linked[unit]}.o'
        text_entries = [entry.section_link for entry in entries
                        if str(entry.object_path) == link and entry.section_link.startswith('.text.')]
        # Fallbacks keep address-suffixed names.
        keep_names = (list(dict.fromkeys([names.get(function, function) for function in functions] + functions))
                      + sorted(name for kept in retail_names[unit].values() for name in kept))
        write_file(keep, ''.join(name + '\n' for name in keep_names))
        keep_local = f'build/{target}/keep/{unit}.local.txt'
        if target == 'main':
            local_names = {name for piece in pieces if piece['unit'] != unit and piece['asmsection'] != '.text'
                           and piece['path'] is not None for name in asm_labels(piece['path'])} | image['duplicate_names']
        else:
            local_names = image['main_names'] | image['duplicate_names']
        write_file(keep_local, ''.join(name + '\n' for name in sorted(local_names)))
        extern = ' '.join('--extern-section ' + section for section in sorted(DATA_SECTIONS - owned))
        dependencies += [keep, keep_local, refs_path]
        outputs = [link]
        # GCC links the normalized object, MWCC the raw one.
        link_input = obj if gcc else raw
        literals = ''
        if has_assembly:
            # mwccgap recompiles with placeholders and transplants fallbacks.
            link_input = f'build/{target}/{src}.asm.o'
            variables['assembly'] = f'--asm-output {link_input}'
            outputs += [link_input, str(Path(link_input).with_suffix('.raw.o'))]
            if image['literals'].get(unit):
                literal_path = f'build/{target}/keep/{unit}.literals.txt'
                write_file(literal_path, ''.join(f'{name} {value}\n' for name, value in image['literals'][unit].items()))
                dependencies.append(literal_path)
                literals = f'--literals {literal_path} '
        if image['data_literals'].get(unit):
            data_literal_path = f'build/{target}/keep/{unit}.data_literals.txt'
            write_file(data_literal_path, ''.join(f'{name} {value}\n' for name, value in image['data_literals'][unit].items()))
            dependencies.append(data_literal_path)
            literals += f'--data-literals {data_literal_path} '
        # Separate text entries reorder functions.
        order = ''
        if len(text_entries) > 1:
            order_path = f'build/{target}/keep/{unit}.order.txt'
            write_file(order_path, ''.join(names.get(name, name) + '\n' for selector in text_entries
                                           for name in (part.removeprefix('.text.') for part in selector.split())))
            dependencies.append(order_path)
            order = f'--order {order_path} '
        text_align = f'--text-align {image["text_align"][unit]} ' if unit in image['text_align'] else ''
        ctors = '--keep-ctors ' if '.ctor' in owned else ''
        sbss = '--strip-sbss ' if '.sbss' in retail_names[unit] else ''
        strip = '' if gcc else f'--strip-data {RETAIL_DATA} '
        if not gcc:
            dependencies.append(RETAIL_DATA)
        variables['link_command'] = (f'&& $python -m tools.buildtools.elf_patcher {extern} {order}{literals}{ctors}{sbss}{strip}{text_align}--keep-symbols {keep} --globalize-names {refs_path} '
            f'--keep-local-names {keep_local} {link_input} {link}')
        dependencies += [str(path) for path in sorted(sources - {src})]
        dependencies += [str(Path('include', name)) for name in re.findall(r'^#include "([^"]+\.inc)"', src.read_text(), re.M)
                         if Path('include', name).is_file()]
        if Path('disc').is_dir() and unit in ('source/datatbl', 'source/filelib', 'source/seWavTbl', 'source/strtbl', 'source/strtblp', 'source/strmsg', 'source/evmsg', 'source/msgtbl',
                                                    'source/mailtbl', 'source/mailtblp',
                                                    'source/bbsmsg', 'source/bbsmsgP', 'source/menumsg', 'source/spcchat', 'source/rtownnpc',
                                                    'source/itemtbl', 'source/equiptbl', 'source/skilltbl', 'source/bosstbl',
                                                    'source/enemytbl', 'source/npctbl', 'source/gimtbl', 'source/srdata', 'source/loaddisp', 'source/snddtbl', 'source/chartbl', 'source/book', 'source/world_man', 'source/voicetbl', 'source/trapitemlist', 'source/fetbl', 'system/font',
                                                    'source/itemlist', 'source/enelist', 'source/shoplist', 'source/charitem', 'source/tradelst', 'source/BossSkilltbl', 'source/LvUpPar'):
            dependencies = dependencies + ASSET_TABLES
        ninja.build(obj, rule, str(src), implicit=dependencies, implicit_outputs=[raw] + outputs, variables=variables)
    return commands


def modern_layout(by_target):
    """GNU ld script for the modern link: main at retail's address, the overlays sharing a load address after it."""
    shared = [re.sub(r'\s*//.*$', '', line).strip() for line in Path('config/undefined_syms.txt').read_text().splitlines() if '=' in line]
    text, data, bss = '.text .text.*', '.rodata .rodata.* .data .data.* .sdata .sdata.* .vutext .vudata', '.sbss .sbss.* .bss .bss.* COMMON'
    init = '.init_array .init_array.* .ctors .ctors.*'
    iostream = 'build/modern/src/msl/iostream.cpp.o'
    gc_objects = {iostream, 'build/modern/src/mw/MWRTTI.cpp.o', 'build/modern/src/mw/NMWException.cpp.o',
                  'build/modern/src/source/mwUtils_PS2.c.o'}

    def place(objects, sections):
        entries = []
        for obj in objects:
            entry = f'"{obj}"({sections})'
            # MWCC suppresses stream initialization. GCC emits a startup routine for it.
            if obj == iostream and sections == init:
                continue
            if obj in gc_objects and sections != init:
                entries.append(entry)
            else:
                entries.append(f'KEEP({entry})')
        return entries

    main = by_target['main']
    overlays = [name for name in TARGETS if name != 'main']
    body = place(main, text) + place(main, data)
    # As in the matching layout: initializer table, exception table, overlay address table, then bss.
    body += ['. = ALIGN(0x10);', '__static_init = .;', *place(main, init), '__static_init_end = .;', '. = ALIGN(0x10);',
             '_gp = . + 0x8000;', '__exception_table_start__ = .;', '__exception_table_end__ = .;',
             '_overlay_group_addresses = .;', 'LONG(ADDR(.main));', f'LONG(ADDR(.{overlays[0]}));', '__data_end = .;',
             '. = ALIGN(0x80);', '_fbss = .;', *place(main, bss), '. = ALIGN(_align_segment);']
    lines = ['ENTRY(ENTRYPOINT)', *shared, f'_align_segment = {SEGMENT_ALIGNMENT:#x};', 'SECTIONS', '{', '\t. = 0x100000;', '\t.main :', '\t{',
             *(f'\t\t{line}' for line in body), '\t}', '\tOVERLAY :', '\t{']
    for number, target in enumerate(overlays, 1):
        objects = by_target.get(target, [])
        region = ' '.join(f'BYTE(0x{value:02X});' for value in f'{target}.prg'.encode('ascii').ljust(32, b'\0'))
        # The header mwLoadOverlay reads: magic, id, address, text/data/bss sizes, initializer bounds, region.
        header = [f'LONG(0x336F574D); LONG({number}); LONG(ADDR(.{target}));',
                  *(f'LONG(_{target}_{name});' for name in ('text_size', 'data_size', 'bss_size', 'init_start', 'init_end')), region]
        # The loader uses byte counts for the three sizes in the header.
        body = [*header, f'_{target}_text_start = .;', *place(objects, text), '. = ALIGN(0x80);', f'_{target}_data_start = .;',
                *place(objects, data), '. = ALIGN(0x10);', f'_{target}_init_start = .;', *place(objects, init),
                f'_{target}_init_end = .;', '. = ALIGN(0x80);', f'_{target}_bss_start = .;', *place(objects, bss), '. = ALIGN(_align_segment);',
                f'_{target}_text_size = ABSOLUTE(_{target}_data_start - _{target}_text_start);',
                f'_{target}_data_size = ABSOLUTE(_{target}_bss_start - _{target}_data_start);',
                f'_{target}_bss_size = ABSOLUTE(. - _{target}_bss_start);']
        lines += [f'\t\t.{target}', '\t\t{', *(f'\t\t\t{line}' for line in body), '\t\t}']
    # Exceptions halt in the modern runtime, so there is nothing to unwind.
    lines += ['\t}', '\tend = .;', '\t_end = .;', f'\t/DISCARD/ : {{ "{iostream}"({init}) *(.comment) *(.pdr) *(.mdebug*) *(.gnu.attributes) *(.MIPS.abiflags) *(.reginfo) '
              '*(.note*) *(.eh_frame) *(.gcc_except_table*) }', '}']
    return '\n'.join(lines) + '\n'


def build_modern(ninja, sources):
    """The modern build: every linked unit with a current GCC and binutils, linked into build/modern/IMOQ.elf."""
    units = sources
    ninja.variable('modern_flags', MODERN_FLAGS)
    ninja.rule('modern_cc', '$compiler $modern_flags -MD -MF $out.d -c $in -o $out', description='MODERN $in', depfile='$out.d', deps='gcc')
    ninja.rule('modern_as', f'{MODERN_ASSEMBLER} -o $out $in', description='MODERN AS $in')
    ninja.rule('modern_vu', '$python -m tools.buildtools.modern_vu $in $out', description='MODERN VU OBJECT $in')
    ninja.rule('modern_mwas_object', 'llvm-objcopy -R .debug -R .line $in $out', description='MODERN MW AS OBJECT $in')
    ninja.rule('modern_cpp_as', '$compiler $modern_flags -x assembler-with-cpp -c $in -o $out', description='MODERN AS $in')
    ninja.rule('modern_ld', f'{MODERN_LINKER} --gc-sections -T $script -Map $map -o $out $in', description='MODERN LD $out')
    built = {}
    for unit, src in units.items():
        obj = f'build/modern/src/{unit}{src.suffix}.o'
        # The prefix header, as text, for the C++ units that MWCC compiles against it.
        prefix = (src.suffix.lower() == '.cpp' and not unit_settings(GCC_UNITS, unit)
                  and unit_settings(MWCC_UNITS, unit, MWCC_DEFAULT)['prefix'])
        exceptions = unit.startswith('msl/') or unit == 'mw/MWRTTI'
        extra_flags = ' -fexceptions' if exceptions else ''
        gcc = unit_settings(GCC_UNITS, unit)
        if gcc.get('libgcc_layout'):
            extra_flags += ' ' + shlex.join(current_gcc_flags(unit, src, gcc))
        if exceptions or unit in ('mw/NMWException', 'source/mwUtils_PS2'):
            extra_flags += ' -ffunction-sections -fdata-sections'
        ninja.build(obj, 'modern_cc', str(src), implicit=['include/labels.inc', 'include/gte_macros.inc'],
                    variables={'compiler': MODERN_COMPILERS[src.suffix.lower()] + extra_flags + (f' -include {prefix}' if prefix else '')})
        built[unit] = obj
    runtime = 'build/modern/src/modern/runtime.c.o'
    ninja.build(runtime, 'modern_cc', 'src/modern/runtime.c', variables={'compiler': MODERN_COMPILERS['.c']})
    by_target = {}
    for entry in json.loads(Path('build/link.json').read_text())['objects']:
        rel = Path(entry['path']).relative_to('build')
        unit = str(rel.relative_to('src').with_suffix('').with_suffix('')) if rel.parts[0] == 'src' else None
        obj = built.get(unit)
        if unit == 'source/crt0':
            # GNU ld rejects the original assembler's vendor debug sections.
            obj = f'build/modern/{rel}'
            ninja.build(obj, 'modern_mwas_object', entry['path'])
        elif obj is None and rel.suffixes[-2:] == ['.dsm', '.o']:
            # Current GNU ld lacks the PS2 VU address relocation.
            obj = f'build/modern/{rel}'
            ninja.build(obj, 'modern_vu', entry['path'], implicit=['tools/buildtools/modern_vu.py'])
        elif obj is None:
            # Assembly and data units go through the modern assembler.
            source = rel.with_suffix('')
            obj = f'build/modern/{rel}'
            if source.suffix == '.S':
                ninja.build(obj, 'modern_cpp_as', str(source), variables={'compiler': MODERN_COMPILERS['.c']})
            else:
                ninja.build(obj, 'modern_as', str(source), implicit=['include/macro.inc', 'include/labels.inc'])
        by_target.setdefault(entry['target'], []).append(obj)
    by_target['main'].append(runtime)
    write_file('build/modern/link.ld', modern_layout(by_target))
    objects = [obj for target in TARGETS for obj in by_target.get(target, [])]
    elf = 'build/modern/IMOQ.elf'
    ninja.build(elf, 'modern_ld', objects, implicit=['build/modern/link.ld', 'config/undefined_syms.txt'],
                implicit_outputs=['build/modern/IMOQ.map'], variables={'script': 'build/modern/link.ld', 'map': 'build/modern/IMOQ.map'})
    ninja.build('modern', 'phony', [*built.values(), elf])
    print(f'Modern build: {len(built)} units and the link in `ninja modern`.')


def overlay_header(target, region):
    fields = [f'_{target}_{name}' for name in ('text_size', 'data_size', 'bss_size', 'static_init', 'static_init_end')]
    # MWLD needs declarations before WRITEW.
    body = [f'_{target}_segment_start = .;'] + [f'{field} = 0;' for field in fields]
    body += [f'WRITEW {value};' for value in ('0x336F574D', f'OVERLAYID(.{target})', f'ADDR(.{target})', *fields)]
    body += [f'WRITEB 0x{value:02X};' for value in region.encode('ascii').ljust(32, b'\0')]
    return body + [f'_{target}_text_start = .;']


def target_layout(target, basename, entries, linked):
    """One MWLD output section, in layout order."""
    overlay = target != 'main'
    region = f'{target}.prg' if overlay else 'main'
    body = overlay_header(target, region) if overlay else []
    objects, seen, boundaries = [], set(), set()
    vu_objects = []
    section_inputs = {}
    keep_sections = set()

    def place_input(name, section):
        body.append(f'{name} ({section})')
        if section != 'COMMON':
            keep_sections.add(section)

    starts = {'data_start': DATA_SECTIONS, 'bss_start': {'.sbss', '.bss'}}
    ctor_entries = [entry for entry in entries if entry.section_link == '.ctor']
    has_init = any(entry.segment.name == 'static_init' for entry in entries)
    if ctor_entries and has_init:
        raise ValueError(f'{target}: constructor table has both compiled and assembly ownership')
    has_init = has_init or bool(ctor_entries)
    for entry in entries:
        if entry.segment.type == 'pad':
            if entry.segment.has_linker_entry:
                body.append(f'. = . + 0x{entry.segment.size:X};')
            continue
        obj = str(entry.object_path)
        selector = entry.section_link
        # `.text.<function>` entries only order functions.
        if selector.startswith('.text.'):
            selector = '.text'
        if (obj, selector) in seen:
            continue
        seen.add((obj, selector))
        if selector in ('.text', '.vutext', '.rodata', '.data', '.sdata', '.sbss', '.bss', '.vtables'):
            section_inputs.setdefault(selector, []).append(obj)
        if obj not in objects:
            objects.append(obj)
        if selector == '.vutext':
            vu_objects.append(flat_name(obj))
        if entry.section_order_type in ('.rodata', '.init') and entry.section_order_type not in boundaries:
            body.append('. = ALIGN(0x80);')
            boundaries.add(entry.section_order_type)
        if overlay:
            for name, sections in starts.items():
                if name not in boundaries and entry.section_order_type in sections:
                    body += ['. = ALIGN(0x80);', f'_{target}_{name} = .;']
                    boundaries.add(name)
        elif entry.section_order_type == '.data' and '.data' not in boundaries:
            for name in vu_objects:
                place_input(name, '.vudata')
            body.append('__data_start = .;')
            boundaries.add('.data')
        elif entry.section_order_type == '.sbss' and '.sbss' not in boundaries:
            body += ['. = ALIGN(0x80);', '_fbss = .;']
            boundaries.add('.sbss')
        elif entry.section_order_type == '.bss' and '.bss' not in boundaries:
            body.append('__bss_start = .;')
            boundaries.add('.bss')
        if entry.segment.name == 'static_init' or (ctor_entries and entry is ctor_entries[0]):
            # The initializer table is 16-byte aligned.
            body += [f'_{target}_static_init = .;'] if overlay else ['. = ALIGN(0x10);', '__static_init = .;']
        if target == 'main' and entry.section_order_type == '.sdata' and '.sdata' not in boundaries:
            # Small data starts 16-aligned, 0x8000 below GP, after the empty exception table and the
            # address of each overlay group: main's, then the one the overlays share.
            boundaries.add('.sdata')
            group = next(name for name in TARGETS if name != 'main')
            body += ['. = ALIGN(0x10);', '_gp = . + 0x8000;', '__exception_table_start__ = .;', '__exception_table_end__ = .;',
                     '_overlay_group_addresses = .;', 'WRITEW ADDR(.main);',
                     # MWLD needs the declaration before WRITEW; the overlay's section sets the value.
                     f'_{group}_segment_start = 0;', f'WRITEW _{group}_segment_start;', '__data_end = .;', '. = ALIGN(0x10);']
        if entry.segment.type == '.data' and entry.segment.align:
            body.append(f'. = ALIGN({entry.segment.align});')
        for section in selector.split():
            place_input(flat_name(obj), section)
        if ctor_entries and entry is ctor_entries[-1]:
            body.append(f'_{target}_static_init_end = .;' if overlay else '__static_init_end = .;')
    if not overlay:
        # A real fallback member belongs to the same main section as project inputs.
        for section in GCC_SECTIONS:
            last = next((i for i in reversed(range(len(body))) if body[i].endswith(f' ({section})')), None)
            if last is None:
                raise ValueError(f'Main layout has no {section} input for the GNU support library')
            body.insert(last + 1, f'* ({GCC_PREFIX}{section})')
        # The segment alignment, which the overlays' load address follows.
        body.append('. = ALIGN(_align_segment);')
        for name in vu_objects:
            place_input(name, '.vubss')
        body += ['__bss_end = .;', '__bss_size = __bss_end - __bss_start;', '__data_size = __data_end - __data_start;']
    else:
        for name in starts:
            if name not in boundaries:
                body += ['. = ALIGN(0x80);', f'_{target}_{name} = .;']
        body += ['. = ALIGN(_align_segment);', f'_{target}_segment_end = .;', f'_{target}_bss_end = .;',
                 f'_{target}_data_end = _{target}_bss_start;', f'_{target}_text_end = _{target}_data_start;']
        for name in ('text', 'data', 'bss'):
            body.append(f'_{target}_{name}_size = _{target}_{name}_end - _{target}_{name}_start;')
        if not has_init:
            body += [f'_{target}_static_init = _{target}_bss_start;', f'_{target}_static_init_end = _{target}_bss_start;']
    segment = entries[0].segment.get_most_parent()
    # Overlays load where main ends.
    memory = (f'{region} (RWX) : ORIGIN = 0x{segment.vram_start:X}, LENGTH = 0' if target == 'main' else
              f'{region} (RWXO) : ORIGIN = AFTER(main), LENGTH = 0 > {basename}')
    section = [f'\t.{target} :', '\t{', *(f'\t\t{line}' for line in body), f'\t}} > {region}']
    info = dict(basename=basename, section=region, fixed=['config/undefined_syms.txt'])
    code = {f'build/src/{unit}.{kind}.o' for unit, kind in linked.items()}
    return dict(target=target, memory=memory, section=section, objects=objects, section_inputs=section_inputs,
                keep_sections=keep_sections, info=info, code=code)


def flat_name(path):
    # LCF names cannot contain directories.
    name = Path(path).relative_to('build').as_posix().replace('/', '.')
    # MWLD 2.4 rejects names over 63 characters.
    if len(name) > 63:
        name = 'h' + hashlib.sha1(name.encode()).hexdigest()[:8] + '.' + name[-53:]
    return name


def linker_input_order(layouts, objects):
    """Merge the project order preserved by each input section, including overlay data placed in main."""
    chains = [chain for layout in layouts for chain in layout['section_inputs'].values()]
    # These objects share no ordinary section. The CU order places LvUpPar first in GCMN,
    # and the VU relocations put ccInitDL between ungzip and cdvd in main.
    # Retail's symbol table lists each input's local symbols in input order: libsdr's data-only
    # callback object follows sceSdRemoteInit, and dptoul follows __thenan_df.
    chains += [['build/src/source/LvUpPar.cpp.o', 'build/src/source/dfcomplete.cpp.o'],
               ['build/src/system/ungzip.cpp.o', 'build/src/system/ccInitDL.dsm.o', 'build/src/system/cdvd.cpp.o'],
               ['build/src/sdk/libsdr/sceSdRemoteInit.c.o', 'build/src/sdk/libsdr/_sce_sdr_gDMA0CB.c.o', 'build/src/sdk/libm/__ieee754_atan2.c.o'],
               ['build/src/sdk/libgcc/__thenan_df.c.o', 'build/src/sdk/libgcc/dptoul.c.o', 'build/src/sdk/libcdvd/CB_DelayTh.c.o'],
               # The font microcode objects have only section symbols: four follow effect, two calc.
               ['build/src/source/effect.cpp.o', 'build/asm/main/data/vu/kf14x16.s.o', 'build/asm/main/data/vu/kf20x20.s.o',
                'build/asm/main/data/vu/kfa20x20.s.o', 'build/asm/main/data/vu/kfa14x16.s.o', 'build/src/source/calc.cpp.o',
                'build/asm/main/data/vu/ef12x20.s.o', 'build/asm/main/data/vu/ef8x16.s.o']]
    predecessors = {path: set() for path in objects}
    for chain in chains:
        previous = {}
        for path in chain:
            if path in objects:
                target = objects[path]['target']
                if target in previous:
                    predecessors[path].add(previous[target])
                previous[target] = path

    # Use layout order to break ties between independent inputs in the same image.
    done = set()
    names = []
    for layout in layouts:
        pending = {path: predecessors[path] for path, obj in objects.items() if obj['target'] == layout['target']}
        while pending:
            for path, dependencies in pending.items():
                if dependencies <= done:
                    break
            else:
                raise ValueError(f'Conflicting input order in {layout["target"]}: {pending}')
            done.add(path)
            names.append(objects[path]['name'])
            del pending[path]
    return names


def build_link(ninja, layouts, linker):
    # The heap follows the largest image, as retail's empty `heap` section does.
    regions = ', '.join(layout['info']['section'] for layout in layouts)
    # Keep the program sections placed by Splat during MWLD dead stripping.
    keep_sections = sorted(set().union(*(layout['keep_sections'] for layout in layouts)))
    lcf = ['MEMORY', '{', *(f'\t{layout["memory"]}' for layout in layouts),
           f'\theap (RW) : ORIGIN = AFTER({regions}), LENGTH = 0', '}', '',
           'KEEP_SECTION', '{', '\t' + ', '.join(keep_sections), '}', '',
           'REF_INCLUDE', '{', '\t' + ', '.join(GCC_PREFIX + section for section in GCC_SECTIONS), '}', '',
           'SECTIONS', '{',
           f'\t_align_segment = {SEGMENT_ALIGNMENT:#x};']
    for layout in layouts:
        lcf += layout['section'] + ['']
    lcf += ['\t.heap :', '\t{', '\t\tend = .;', '\t\t_end = .;', '\t} > heap', '}']
    write_file('build/link.lcf', '\n'.join(lcf) + '\n')
    objects, targets = {}, {}
    owners = {obj: layout['target'] for layout in layouts for obj in layout['code']}
    for layout in layouts:
        targets[layout['target']] = layout['info']
        for obj in layout['objects']:
            # A unit belongs to its code image, even with small data in main.
            objects.setdefault(obj, dict(path=obj, name=flat_name(obj), target=owners.get(obj, layout['target'])))
    if len({obj['name'] for obj in objects.values()}) != len(objects):
        raise ValueError('link objects have colliding staged filenames')
    retail = read_elf(Path('iso/SLUS_202.67').read_bytes())
    multidefs = {info['section']: set() for info in targets.values()}
    for _, symbol in elf_symbols(retail):
        if symbol['st_info']['bind'] == 'STB_LOPROC' and isinstance(symbol['st_shndx'], int):
            section = retail.get_section(symbol['st_shndx']).name
            if section in multidefs:
                multidefs[section].add(symbol.name)
    for info in targets.values():
        info['multidefs'] = sorted(multidefs[info['section']])
    manifest = dict(objects=list(objects.values()), targets=targets, input_order=linker_input_order(layouts, objects),
                    linker=linker, deadstrip=True, gcc_support=GCC_SUPPORT_LIBRARY)
    write_file('build/link.json', json.dumps(manifest, indent=1) + '\n')
    infos = targets.values()
    main = targets['main']
    outputs = [f'build/{info["basename"]}.{suffix}' for info in infos for suffix in ('rom', 'map')]
    extra = sorted({path for info in infos for path in info['fixed']})
    tools = [linker, WIBO, CROSS + 'objcopy', 'tools/buildtools/mwld.py', 'tools/setup.py', PATCHER, 'build/link.json']
    tools += [GCC_SUPPORT_LIBRARY, CROSS + 'ar', 'tools/buildtools/gcc_support.py']
    ninja.build(f'build/{main["basename"]}.elf', 'mwld', 'build/link.lcf', implicit=list(objects) + extra + tools,
                implicit_outputs=outputs + [f'build/{main["basename"]}.xMAP'])
    for target, info in targets.items():
        ninja.build(f'build/{info["basename"]}.rom.ok', 'sha1sum', str(config_path(target, '.checksum.sha1')),
                    implicit=[f'build/{info["basename"]}.rom'])


def build_objdiff_objects(units, contexts):
    for unit, assembly in units:
        target, name = unit['name'].split('/', 1)
        supplemental = []
        if 'base_path' in unit:
            # Overlay inputs can own small data and vtables in main.
            supplemental = [piece
                for context in contexts if context['target'] != target
                for piece in context['pieces']
                if piece['unit'] == name and piece['path'] is not None
                and piece['section'] in DATA_SECTIONS and piece['section'] != '.init']
        output = Path(unit['target_path'])
        output.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run([CROSS + 'as', *AS_FLAGS.split(), '-o', str(output), *assembly], check=True)
        if supplemental:
            with TemporaryDirectory(prefix='imoq-objdiff-') as directory:
                objects = [str(output)]
                gp_import = '_gp=__objdiff_gp_reference'
                subprocess.run([CROSS + 'objcopy', '--redefine-sym', gp_import, str(output)], check=True)
                for index, piece in enumerate(supplemental):
                    obj = str(Path(directory, f'{index}.o'))
                    subprocess.run([CROSS + 'as', *AS_FLAGS.split(), '-o', obj, piece['path']], check=True)
                    options = ['--redefine-sym', gp_import]
                    if piece['asmsection'] != piece['section']:
                        options += ['--rename-section', f'{piece["asmsection"]}={piece["section"]}']
                    subprocess.run([CROSS + 'objcopy', *options, obj], check=True)
                    objects.append(obj)
                combined = str(Path(directory, 'combined.o'))
                # Preserve the zero GP base without resolving imports of _gp itself.
                subprocess.run([CROSS + 'ld', '-EL', '-r', '--defsym', '_gp=0', '-o', combined, *objects], check=True)
                subprocess.run([CROSS + 'objcopy', '--strip-symbol', '_gp', combined], check=True)
                subprocess.run([CROSS + 'objcopy', '--redefine-sym', '__objdiff_gp_reference=_gp', combined], check=True)
                shutil.copyfile(combined, output)
        restore_names(output, symbol_names(unit['name'].split('/', 1)[0]))
    print(f'Prepared {len(units)} objdiff reference objects.')


def configure(noclean, objdiff, modern, linker_profile=None):
    if linker_profile is None:
        linker_profile = 'january' if Path(JANUARY_LINKER).is_file() else 'december'
    linker = {'january': JANUARY_LINKER, 'december': LINKER}[linker_profile]
    if not Path(linker).is_file():
        raise SystemExit(f'Missing {linker}. See docs/build.md for the {linker_profile} linker profile.')
    print(f'Using {linker_profile} MWLD: {linker}')
    asm_labels.cache_clear()
    symbol_names.cache_clear()
    source_path.cache_clear()
    subprocess.run(['sha1sum', '-c', 'config/iso.sha1'], check=True)
    if not noclean:
        clean()
    Path('build').mkdir(exist_ok=True)
    subprocess.run([CROSS + 'objcopy', '-I', 'elf32-little', '-O', 'binary', '--only-section=main',
                    'iso/SLUS_202.67', 'iso/SLUS_202.67.rom'], check=True)
    retail = read_elf(Path('iso/SLUS_202.67').read_bytes())
    write_file(RETAIL_DATA, ''.join(sorted({symbol.name + '\n' for _, symbol in elf_symbols(retail) if symbol['st_info']['type'] == 'STT_OBJECT'})))
    units = []
    python = Path(sys.executable)
    if python.is_relative_to(Path.cwd()):
        python = python.relative_to(Path.cwd())
    with open('build.ninja', 'w') as file:
        ninja = ninja_syntax.Writer(file)
        ninja.variable('ninja_required_version', '1.10')
        ninja.variable('cross', CROSS)
        ninja.variable('python', shlex.quote(str(python)))
        ninja.variable('asflags', AS_FLAGS)
        ninja.rule('ee_as', '${cross}as $asflags $align -o $out $in', description='AS $in')
        ninja.rule('mw_as', f'$python -m tools.buildtools.mw_as {WIBO} {MW_ASSEMBLER} $in $out', description='MW AS $in')
        ninja.rule('dvp_as', f'{DVP_ASSEMBLER} -o $out $in', description='DVP AS $in')
        # The same, with the segment's .incbin read from the asset pipeline's build/assets/ copy.
        ninja.rule('ee_as_asset', "sed 's#^\\.incbin \"assets/#.incbin \"build/assets/#' $in | ${cross}as $asflags $align -o $out -",
                   description='AS $in')
        compile_command = (f'$python -m tools.buildtools.mwcc --compiler $compiler --wibo {WIBO} '
                           f'$assembly $names $msl_layout --source $in --output $out --raw $raw -- {BASE_FLAGS} $flags $link_command')
        ninja.rule('mwcc', compile_command, description='MWCC $in', depfile='$out.d', deps='gcc')
        ninja.rule('mwcc_pch', f'$python -m tools.buildtools.mwcc_run --precompile $out $in {WIBO} $compiler {BASE_FLAGS} $flags -lang c++',
                   description='MWCC PCH $in', depfile='$out.d', deps='gcc')
        profile = MWCC_TOOLCHAINS[MWCC_DEFAULT['version']]
        prefix_compiler = profile.get('recomp', profile['compiler'])
        prefixes = {settings['prefix'] for settings in (MWCC_DEFAULT, *MWCC_UNITS.values()) if settings.get('prefix')}
        for prefix in sorted(prefixes):
            # Retail has catalogs for ordinary functions, including source-header inlines, but none for prefix inlines.
            ninja.build(prefix_output(prefix), 'mwcc_pch', prefix, implicit=[WIBO, prefix_compiler, 'tools/buildtools/mwcc_run.py'],
                        variables={'compiler': prefix_compiler, 'flags': MWCC_DEFAULT['flags'] + ' -pragma "cats off"'})
        gcc_command = ('$python -m tools.buildtools.ee_gcc --compiler $gcc --cpp $gcc_cpp --assembler $gcc_as '
                       '--assembler-cpu $gcc_as_cpu $source_dir $libgcc_layout --source $in --output $out --raw $raw -- $flags $link_command')
        ninja.rule('ee_gcc', gcc_command, description='EE GCC $in', depfile='$out.d', deps='gcc')
        ninja.rule('mwld', f'$python -m tools.buildtools.mwld --linker {linker} --wibo {WIBO} '
                   '$in', description='MWLD $out')
        ninja.rule('sha1sum', 'sha1sum -c $in && touch $out', description='CHECK $in')
        ninja.build('build/iso.ok', 'sha1sum', 'config/iso.sha1', implicit=[f'iso/{b}' for b in TARGETS.values()])
        contexts = []
        for target, basename in TARGETS.items():
            symbols.spim_context = spimdisasm.common.Context()
            symbols.reset_symbols()
            split.main([config_path(target)], modes=['all'], verbose=False, use_cache=False)
            contexts.append(build_target(ninja, target, basename, split.linker_writer.entries))
        # A code-free unit is linked when a layout takes its compiled data.
        code_linked = {unit for context in contexts for unit in context['linked']}
        data_only = {}
        for context in contexts:
            for piece in context['pieces']:
                unit = piece['unit']
                if piece['compiled'] and unit not in code_linked and source_path(unit):
                    data_only.setdefault(unit, []).append((context, piece['section']))
        for unit, placements in data_only.items():
            home = next((context for context, section in placements if section in ('.data', '.rodata', '.init', '.bss')),
                        placements[0][0])
            home['linked'][unit] = source_path(unit).suffix.lower().lstrip('.')
        # Overlay small data and vtables may sit in main's layout.
        owned_sections = {unit: set() for context in contexts for unit in context['linked']}
        retail_names = {unit: {} for unit in owned_sections}
        for context in contexts:
            for piece in context['pieces']:
                assembly_linked = (piece['path'] is not None
                                   and f"build/{piece['path']}.o" in context['link_objects'])
                if piece['compiled'] or (piece['unit'] in context['linked'] and not assembly_linked):
                    owned_sections[piece['unit']].add(piece['section'])
                # Unlinked assembly copies of vtables and .sbss name what retail kept.
                if (piece['unit'] in retail_names and piece['section'] in ('.vtables', '.sbss') and piece['path'] is not None
                        and f"build/{piece['path']}.o" not in context['link_objects']):
                    retail_names[piece['unit']].setdefault(piece['section'], set()).update(
                        context['names'].get(name, name) for name in asm_labels(piece['path']))
        linked = {f'build/src/{unit}.{kind}.o' for context in contexts for unit, kind in context['linked'].items()}
        native = {str(entry.object_path) for context in contexts for entry in context['entries']
                  if entry.segment.type in ('hasm', 'vutext') and entry.object_path is not None and str(entry.object_path).startswith('build/src/')}
        actual = {path for context in contexts for path in context['link_objects'] if path.startswith('build/src/')}
        if actual != linked | native:
            raise ValueError(f'source units and linked objects disagree: {sorted(actual ^ (linked | native))}')
        commands = []
        for context in contexts:
            commands += build_units(ninja, context, owned_sections, retail_names, units)
        build_link(ninja, [target_layout(c['target'], c['basename'], c['entries'], c['linked']) for c in contexts], linker)
        if modern:
            modern_sources = {unit: source_path(unit) for context in contexts for unit in context['linked']
                              if source_path(unit) and source_path(unit).suffix.lower() in ('.c', '.cpp')}
            build_modern(ninja, modern_sources)
        defaults = ['build/iso.ok'] + [f'build/{basename}.rom.ok' for basename in TARGETS.values()]
        if Path('disc').is_dir():
            # Game data unpacked by tools/assets/assets.py; packing writes a depfile of every editable input.
            # Packing also regenerates the DATA.BIN tables the executable links (datatbl, filelib).
            ninja.rule('assets', f'$python tools/assets/assets.py pack --depfile $out.d --tables {ASSET_INCLUDE} && touch $out',
                       description='PACK disc', depfile='$out.d', deps='gcc', pool='console', restat=True)
            ninja.build('build/disc.packed', 'assets', implicit_outputs=ASSET_TABLES + [f'build/assets/main/{font}.databin.bin' for font in ASSET_FONTS],
                        implicit=[*map(str, Path('tools/assets').glob('*.py'))])
            # Retail checksums apply only while nothing under disc/ was edited.
            ninja.rule('disc_check', '$python tools/assets/assets.py check && touch $out', description='CHECK disc')
            ninja.build('build/disc.ok', 'disc_check', 'build/disc.packed', implicit=['config/disc.sha1'])
            defaults.append('build/disc.ok')
            if Path('disc/iso').is_dir():
                # The disc image: retail layout, rebuilt files, and the built executables.
                ninja.rule('image', '$python tools/assets/assets.py image --image $out', description='IMAGE $out')
                ninja.build('build/game.iso', 'image', 'build/disc.packed',
                            implicit=['build/SLUS_202.67.elf', *[f'build/{b}.rom' for b in TARGETS.values() if b.endswith('.PRG')],
                                      'disc/iso/header.bin', 'disc/iso/tail.bin', 'disc/iso/layout.json', 'iso/SLUS_202.67'])
                ninja.build('build/game.iso.ok', 'sha1sum', 'config/image.sha1', implicit=['build/game.iso'])
                defaults.append('build/game.iso.ok')
        ninja.default(defaults)
    reports = [report for report, _ in units]
    if objdiff:
        categories = [{'id': target, 'name': basename} for target, basename in TARGETS.items()]
        categories.append({'id': 'data-only', 'name': 'Data-only units'})
        categories.append({'id': 'linker-padding', 'name': 'Linker alignment padding'})
        configuration = {'$schema': 'https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json',
                         'min_version': '3.8.3',
                         'custom_make': 'ninja', 'build_target': False, 'build_base': True,
                         'watch_patterns': ['src/**/*.c', 'src/**/*.cpp', 'src/**/*.CPP', 'src/**/*.S', 'src/**/*.h', 'src/**/*.def', 'include/**/*', 'tools/buildtools/*'],
                         'progress_categories': categories,
                         'units': reports}
        write_file('objdiff.json', json.dumps(configuration, indent=2) + '\n')
        build_objdiff_objects(units, contexts)
    write_file('compile_commands.json', json.dumps(commands, indent=2) + '\n')
    print(f'Configured {len(TARGETS)} images; {sum(u["metadata"]["complete"] for u in reports)} complete source units.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('-noc', '--noclean', action='store_true', help='keep existing split and build artifacts')
    parser.add_argument('-objdiff', '--objdiff', action='store_true', help='keep the build and prepare reference objects for objdiff')
    parser.add_argument('-modern', '--modern', action='store_true', help='add the `modern` target: non-matching objects from a current GCC')
    parser.add_argument('--msl-profile', choices=('november', 'january'), default='november',
                        help='compile iostream with November MWCC and Wine or January MWCC and Wibo')
    parser.add_argument('--linker-profile', choices=('january', 'december'),
                        help='select MWLD (default: January 2002 when installed, otherwise December 2000)')
    args = parser.parse_args()
    if args.msl_profile == 'january':
        MWCC_UNITS['msl/iostream'] = dict(version='3.0.1')
    configure(args.noclean or args.objdiff, args.objdiff, args.modern, args.linker_profile)
