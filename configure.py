#!/usr/bin/env python3
"""Extract retail font assets and generate build.ninja."""
import argparse
import hashlib
import json
import shlex
import shutil
import subprocess
import sys
import tomllib
from functools import cache
from pathlib import Path

import ninja_syntax
from tools.buildtools.elf_patcher import CROSS, read_elf
from tools.setup import DVP_ASSEMBLER, GCC_TOOLCHAINS, JANUARY_LINKER, LINKER, MW_ASSEMBLER, MWCC_TOOLCHAINS, compiler_path

SEGMENT_ALIGNMENT = 0x80
WIBO = 'tools/toolchain/wibo'
PATCHER = 'tools/buildtools/elf_patcher.py'
BASE_FLAGS = '-c -g -Cpp_exceptions off -RTTI off -enum min -str readonly -Iinclude -Isrc'
PREFIX = 'include/prefix.pch'
MWCC_DEFAULT = dict(version='3.0.1', flags='-O2,p -inline auto,level=8', prefix=PREFIX)
MWCC_UNITS = {
    'mw/': dict(version='3.0', prefix=None, flags='-O3,p -inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on -pragma "tailcall off" -sym off'),
    'mw/MWRTTI': dict(flags='-Isrc/msl -O3,p -inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on -wchar_t on -pragma "tailcall off" -sym off'),
    'mw/ExceptionHandler': dict(flags='-O4,p -inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on -wchar_t on -pragma "tailcall off" -sym off'),
    'mw/gcc_wrapper': dict(version='3.0.1', flags='-O3,p -inline auto -sdatathreshold 0 -lang c++'),
    'msl/': dict(version='3.0', prefix=None, flags='-Isrc/msl -O4,p -inline auto,level=8 -RTTI on -Cpp_exceptions on -wchar_t on -DNEWLIB_1_8'),
    'msl/iostream': dict(version='3.0.1'),
    'source/dtmenu': dict(flags='-O2,p -inline auto,level=8 -sym off'),
    'source/mwUtils_PS2': dict(flags='-O2,p -inline auto,level=8 -lang c++'),
    'system/libcc3d': dict(prefix='include/prefix_libcc3d.pch'),
}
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
LIBGCC_FP_UNITS = {
    '__make_fp': 'make_sf', '__make_dp': 'make_df', '__pack_f': 'pack_sf', '__pack_d': 'pack_df',
    '__unpack_f': 'unpack_sf', '__unpack_d': 'unpack_df', '__fpcmp_parts_d': 'fpcmp_parts_df',
    '_fpadd_parts': 'addsub_df', 'dpcmp': 'compare_df', 'dpdiv': 'div_df', 'dpmul': 'mul_df',
    'dptofp': 'df_to_sf', 'dptoli': 'df_to_si', 'dptoul': 'df_to_usi', 'fptodp': 'sf_to_df',
    'fptosi': 'sf_to_si', 'fptoui': 'sf_to_usi', 'litodp': 'si_to_df', '__thenan_df': 'thenan_df',
}
for _unit, _module in LIBGCC_FP_UNITS.items():
    _single = (_module.endswith('_sf') and not _module.startswith('df_')) or _module.startswith('sf_')
    _defines = '-DFINE_GRAINED_LIBRARIES -DFLOAT_BIT_ORDER_MISMATCH -DUS_SOFTWARE_GOFAST -DNO_DENORMALS -DL_' + _module
    if _single:
        _defines += ' -DFLOAT -DLARGEST_EXPONENT_IS_NORMAL'
    GCC_UNITS['sdk/libgcc/' + _unit] = dict(source='src/sdk/libgcc/period/fp-bit.c', compiler='2.96', assembler='2.96',
                                            flags='-O2 -G0 -g1 ' + _defines, libgcc_layout='fp' if _single else 'dp')

LIBGCC_INTEGER_UNITS = ('__divdi3', '__fixsfdi', '__fixunsdfdi', '__fixunssfdi', '__floatdidf',
                        '__floatdisf', '__moddi3', '__muldi3', '__udivdi3', '__umoddi3')
for _unit in LIBGCC_INTEGER_UNITS:
    _defines = ('-D__GNUC__=2 -D__GNUC_MINOR__=96 -D__GNUC_PATCHLEVEL__=0 -D__mips__ '
                "'-D__SIZE_TYPE__=unsigned int' -D__PTRDIFF_TYPE__=int "
                '-DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -DL_' + _unit[2:])
    GCC_UNITS['sdk/libgcc/' + _unit] = dict(source='src/sdk/libgcc/period/integer/libgcc2.c', compiler='2.96',
                                            assembler='2.9-dtls13010' if _unit == '__fixsfdi' else '2.96',
                                            flags='-O2 -G0 -g1 ' + _defines, libgcc_layout='integer')

GAS_VERSION = '2.9-dtls13010'
AS_FLAGS = '-EL -march=r5900 -mabi=o64 -G0 -no-pad-sections -mno-pdr -mno-branch-relocs -Iinclude'
MODERN_FLAGS = ('-EL -march=r5900 -mabi=eabi -mgp64 -mlong32 -mhard-float -msingle-float -mno-abicalls -fno-pic -G0 -O2 '
                '-ffreestanding -fno-strict-aliasing -fno-delete-null-pointer-checks -fwrapv -nostdinc -Iinclude -Isrc')
MODERN_COMPILERS = {
    '.c': 'mips-linux-gnu-gcc -std=gnu89',
    '.cpp': 'mips-linux-gnu-g++ -std=gnu++98 -fno-exceptions -fno-rtti -fpermissive -nostdinc++ -Wno-write-strings -Wno-multichar',
}
MODERN_ASSEMBLER = 'mips-linux-gnu-as -EL -march=r5900 -mabi=eabi -mgp64 -G0 -Iinclude'
MODERN_LINKER = 'mips-linux-gnu-ld -EL --no-warn-mismatch -nostdlib'


def unit_settings(table, unit, defaults=()):
    settings = dict(defaults)
    for key in sorted(table, key=len):
        if unit == key or (key.endswith('/') and unit.startswith(key)):
            settings.update(table[key])
    return settings


def write_file(path, text):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def write_bytes(path, data):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


@cache
def source_path(unit):
    shared = unit_settings(GCC_UNITS, unit).get('source')
    if shared:
        return Path(shared)
    parent = Path('src', unit).parent
    return next((p for p in parent.glob(Path(unit).name + '.*')
                 if p.suffix.lower() in ('.c', '.cpp', '.s', '.dsm')), None)


def prefix_output(prefix):
    return f'build/{Path(prefix).stem}.mch'


def flat_name(path):
    name = Path(path).relative_to('build').as_posix().replace('/', '.')
    if len(name) > 63:
        name = 'h' + hashlib.sha1(name.encode()).hexdigest()[:8] + '.' + name[-53:]
    return name


def current_gcc_flags(unit, source, settings):
    if settings.get('libgcc_layout') == 'integer':
        return ['-DIN_LIBGCC2', '-D__GCC_FLOAT_NOT_NEEDED', '-Dinhibit_libc', '-DNO_ASM',
                '-DL_' + unit.rsplit('/', 1)[1][2:], '-I' + str(source.parent),
                '-include', str(source.with_name('ee-libgcc-target.h'))]
    return [flag for flag in shlex.split(settings.get('flags', '')) if flag.startswith('-D')]


def modern_layout(layout, by_target):
    shared = [f'{name} = 0x{value:X};' for name, value in sorted(layout['symbols'].items())]
    text = '.text .text.*'
    data = '.rodata .rodata.* .data .data.* .sdata .sdata.* .vutext .vudata'
    bss = '.sbss .sbss.* .bss .bss.* COMMON'
    init = '.init_array .init_array.* .ctors .ctors.*'
    iostream = 'build/modern/src/msl/iostream.cpp.o'
    gc_objects = {iostream, 'build/modern/src/mw/MWRTTI.cpp.o', 'build/modern/src/mw/NMWException.cpp.o',
                  'build/modern/src/source/mwUtils_PS2.c.o'}

    def place(objects, sections):
        out = []
        for obj in objects:
            if obj == iostream and sections == init:
                continue
            entry = f'"{obj}"({sections})'
            out.append(entry if obj in gc_objects and sections != init else f'KEEP({entry})')
        return out

    overlays = [t for t in layout['targets'] if t != 'main']
    main = by_target['main']
    body = place(main, text) + place(main, data)
    body += ['. = ALIGN(0x10);', '__static_init = .;', *place(main, init), '__static_init_end = .;', '. = ALIGN(0x10);',
             '_gp = . + 0x8000;', '__exception_table_start__ = .;', '__exception_table_end__ = .;',
             '_overlay_group_addresses = .;', 'LONG(ADDR(.main));', f'LONG(ADDR(.{overlays[0]}));', '__data_end = .;',
             '. = ALIGN(0x80);', '_fbss = .;', *place(main, bss), '. = ALIGN(_align_segment);']
    lines = ['ENTRY(ENTRYPOINT)', *shared, f'_align_segment = {SEGMENT_ALIGNMENT:#x};', 'SECTIONS', '{',
             f'\t. = 0x{layout["game"]["origin"]:X};', '\t.main :', '\t{', *(f'\t\t{l}' for l in body), '\t}', '\tOVERLAY :', '\t{']
    for number, target in enumerate(overlays, 1):
        objects = by_target.get(target, [])
        region = ' '.join(f'BYTE(0x{v:02X});' for v in f'{target}.prg'.encode('ascii').ljust(32, b'\0'))
        header = [f'LONG(0x336F574D); LONG({number}); LONG(ADDR(.{target}));',
                  *(f'LONG(_{target}_{n});' for n in ('text_size', 'data_size', 'bss_size', 'init_start', 'init_end')), region]
        obody = [*header, f'_{target}_text_start = .;', *place(objects, text), '. = ALIGN(0x80);', f'_{target}_data_start = .;',
                 *place(objects, data), '. = ALIGN(0x10);', f'_{target}_init_start = .;', *place(objects, init),
                 f'_{target}_init_end = .;', '. = ALIGN(0x80);', f'_{target}_bss_start = .;', *place(objects, bss),
                 '. = ALIGN(_align_segment);',
                 f'_{target}_text_size = ABSOLUTE(_{target}_data_start - _{target}_text_start);',
                 f'_{target}_data_size = ABSOLUTE(_{target}_bss_start - _{target}_data_start);',
                 f'_{target}_bss_size = ABSOLUTE(. - _{target}_bss_start);']
        lines += [f'\t\t.{target}', '\t\t{', *(f'\t\t\t{l}' for l in obody), '\t\t}']
    lines += ['\t}', '\tend = .;', '\t_end = .;', f'\t/DISCARD/ : {{ "{iostream}"({init}) *(.comment) *(.pdr) *(.mdebug*) '
              '*(.gnu.attributes) *(.MIPS.abiflags) *(.reginfo) *(.note*) *(.eh_frame) *(.gcc_except_table*) }', '}']
    return '\n'.join(lines) + '\n'


def build_modern(ninja, layout, manifest_objects):
    ninja.variable('modern_flags', MODERN_FLAGS)
    ninja.rule('modern_cc', '$compiler $modern_flags -MD -MF $out.d -c $in -o $out', description='MODERN $in', depfile='$out.d', deps='gcc')
    ninja.rule('modern_as', f'{MODERN_ASSEMBLER} -o $out $in', description='MODERN AS $in')
    ninja.rule('modern_vu', '$python -m tools.buildtools.modern_vu $in $out', description='MODERN VU OBJECT $in')
    ninja.rule('modern_mwas_object', 'llvm-objcopy -R .debug -R .line $in $out', description='MODERN MW AS OBJECT $in')
    ninja.rule('modern_cpp_as', '$compiler $modern_flags -x assembler-with-cpp -c $in -o $out', description='MODERN AS $in')
    ninja.rule('modern_ld', f'{MODERN_LINKER} --gc-sections -T $script -Map $map -o $out $in', description='MODERN LD $out')
    built, by_target = {}, {}
    for entry in manifest_objects:
        unit, target = entry['unit'], entry['target']
        src = source_path(unit)
        if src and src.suffix.lower() in ('.c', '.cpp'):
            obj = f'build/modern/src/{unit}{src.suffix}.o'
            gcc = unit_settings(GCC_UNITS, unit)
            prefix = (src.suffix.lower() == '.cpp' and not gcc and unit_settings(MWCC_UNITS, unit, MWCC_DEFAULT)['prefix'])
            exceptions = unit.startswith('msl/') or unit == 'mw/MWRTTI'
            extra = ' -fexceptions' if exceptions else ''
            if gcc.get('libgcc_layout'):
                extra += ' ' + shlex.join(current_gcc_flags(unit, src, gcc))
            if exceptions or unit in ('mw/NMWException', 'source/mwUtils_PS2'):
                extra += ' -ffunction-sections -fdata-sections'
            ninja.build(obj, 'modern_cc', str(src), implicit=['include/gte_macros.inc'],
                        variables={'compiler': MODERN_COMPILERS[src.suffix.lower()] + extra + (f' -include {prefix}' if prefix else '')})
            built[unit] = obj
        elif unit == 'source/crt0':
            obj = 'build/modern/src/source/crt0.s.o'
            ninja.build(obj, 'modern_mwas_object', entry['path'])
        elif src and src.suffix == '.dsm':
            obj = f'build/modern/src/{unit}.dsm.o'
            ninja.build(obj, 'modern_vu', entry['path'], implicit=['tools/buildtools/modern_vu.py'])
        elif src and src.suffix == '.S':
            obj = f'build/modern/src/{unit}.S.o'
            ninja.build(obj, 'modern_cpp_as', str(src), variables={'compiler': MODERN_COMPILERS['.c']})
        else:
            asm_src = str(src) if src else f'build/{unit}.s'
            obj = f'build/modern/{unit}.s.o'
            ninja.build(obj, 'modern_as', asm_src, implicit=['include/macro.inc', 'include/gte_macros.inc'])
        by_target.setdefault(target, []).append(obj)
    runtime = 'build/modern/src/modern/runtime.c.o'
    ninja.build(runtime, 'modern_cc', 'src/modern/runtime.c', variables={'compiler': MODERN_COMPILERS['.c']})
    by_target['main'].append(runtime)
    write_file('build/modern/link.ld', modern_layout(layout, by_target))
    objects = [o for target in layout['targets'] for o in by_target.get(target, [])]
    elf = 'build/modern/IMOQ.elf'
    ninja.build(elf, 'modern_ld', objects, implicit=['build/modern/link.ld'],
                implicit_outputs=['build/modern/IMOQ.map'], variables={'script': 'build/modern/link.ld', 'map': 'build/modern/IMOQ.map'})
    ninja.build('modern', 'phony', [*built.values(), elf])
    print(f'Modern build: {len(built)} units and the link in `ninja modern`.')


def configure(noclean, modern, linker_profile=None):
    layout = tomllib.loads(Path('config/layout.toml').read_text())
    game = layout['game']
    if linker_profile is None:
        linker_profile = 'january' if Path(JANUARY_LINKER).is_file() else 'december'
    linker = {'january': JANUARY_LINKER, 'december': LINKER}[linker_profile]
    if not Path(linker).is_file():
        raise SystemExit(f'Missing {linker}. Run `python tools/setup.py` first.')
    print(f'Using {linker_profile} MWLD: {linker}')
    subprocess.run(['sha1sum', '-c', 'config/iso.sha1'], check=True)
    if not noclean:
        for name in ('build', 'assets'):
            path = Path(name).resolve()
            assert path.parent == Path.cwd().resolve()
            if path.exists():
                shutil.rmtree(path)
    Path('build').mkdir(exist_ok=True)
    main_basename = game['main']
    retail = read_elf(Path('iso', main_basename).read_bytes())
    segment = retail.get_segment(0)
    rom_data = segment.data()[:segment['p_filesz']]
    write_bytes(f'iso/{main_basename}.rom', rom_data)

    vubins = {}
    for entry in layout.get('vubin', []):
        bin_path = Path('assets', entry['name'] + '.bin')
        write_bytes(bin_path, rom_data[entry['offset']:entry['offset'] + entry['size']])
        asm_path = Path('build', entry['name'] + '.s')
        write_file(asm_path, f'.section .vutext, "ax"\n.balign 16\n.globl {entry["symbol"]}\n{entry["symbol"]}:\n'
                             f'.incbin "{bin_path.as_posix()}"\n.section .vubss, "aw", @nobits\n')
        vubins[entry['name']] = (asm_path, bin_path)

    targets_meta = {
        target: dict(basename=main_basename if target == 'main' else f'{target.upper()}.PRG',
                     section='main' if target == 'main' else f'{target}.prg')
        for target in layout['targets']
    }
    python = Path(sys.executable)
    if python.is_relative_to(Path.cwd()):
        python = python.relative_to(Path.cwd())
    align_text = layout.get('align', {}).get('text', {})
    orders = layout.get('order', {})
    align_all_rodata = '--align-all-rodata ' if game.get('mwcc') == '3.0b38' else ''

    manifest_objects, commands = [], []
    with open('build.ninja', 'w') as file:
        ninja = ninja_syntax.Writer(file)
        ninja.variable('ninja_required_version', '1.10')
        ninja.variable('cross', CROSS)
        ninja.variable('python', shlex.quote(str(python)))
        ninja.variable('asflags', AS_FLAGS)
        ninja.rule('ee_as', '${cross}as $asflags -o $out $in', description='AS $in')
        ninja.rule('mw_as', f'$python -m tools.buildtools.mw_as {WIBO} {MW_ASSEMBLER} $in $out', description='MW AS $in')
        ninja.rule('dvp_as', f'{DVP_ASSEMBLER} -o $out $in', description='DVP AS $in')
        ninja.rule('mwcc', f'$python -m tools.buildtools.mwcc --compiler $compiler --wibo {WIBO} --source $in --output $out -- {BASE_FLAGS} $flags && $python -m tools.buildtools.elf_patcher $patch $out',
                   description='MWCC $in', depfile='$out.d', deps='gcc')
        ninja.rule('mwcc_pch', f'$python -m tools.buildtools.mwcc_run --precompile $out $in {WIBO} $compiler {BASE_FLAGS} $flags -lang c++',
                   description='MWCC PCH $in', depfile='$out.d', deps='gcc')
        ninja.rule('ee_gcc', '$python -m tools.buildtools.ee_gcc --compiler $gcc --cpp $gcc_cpp --assembler $gcc_as '
                             '--assembler-cpu $gcc_as_cpu $source_dir $libgcc_layout --source $in --output $out -- $flags && $python -m tools.buildtools.elf_patcher $patch $out',
                   description='EE GCC $in', depfile='$out.d', deps='gcc')
        ninja.rule('mwld', f'$python -m tools.buildtools.mwld --linker {linker} --wibo {WIBO} $in', description='MWLD $out')
        ninja.rule('sha1sum', 'sha1sum -c $in && touch $out', description='CHECK $in')

        default_mwcc = dict(MWCC_DEFAULT, version=game.get('mwcc', MWCC_DEFAULT['version']))
        prefix_compiler = compiler_path(MWCC_TOOLCHAINS[default_mwcc['version']])
        prefixes = {s['prefix'] for s in (default_mwcc, *MWCC_UNITS.values()) if s.get('prefix')}
        for prefix in sorted(prefixes):
            ninja.build(prefix_output(prefix), 'mwcc_pch', prefix, implicit=[WIBO, prefix_compiler, 'tools/buildtools/mwcc_run.py'],
                        variables={'compiler': prefix_compiler, 'flags': default_mwcc['flags'] + ' -pragma "cats off"'})

        base_deps = [WIBO, CROSS + 'objcopy', 'tools/buildtools/mwcc.py', 'tools/buildtools/mwcc_run.py', 'tools/setup.py', PATCHER]
        for target, units in layout['targets'].items():
            for unit in units:
                if unit in vubins:
                    asm_path, bin_path = vubins[unit]
                    obj = f'build/{unit}.s.o'
                    ninja.build(obj, 'ee_as', str(asm_path), implicit=[CROSS + 'as', str(bin_path)])
                else:
                    src = source_path(unit)
                    if src is None:
                        raise ValueError(f'{unit}: source file not found')
                    obj = f'build/src/{unit}{src.suffix}.o'
                    if src.suffix == '.dsm':
                        ninja.build(obj, 'dvp_as', str(src), implicit=[DVP_ASSEMBLER])
                    elif unit == 'source/crt0':
                        ninja.build(obj, 'mw_as', str(src), implicit=[WIBO, MW_ASSEMBLER, 'tools/buildtools/mw_as.py'])
                    elif src.suffix == '.s':
                        ninja.build(obj, 'ee_as', str(src), implicit=[CROSS + 'as', 'include/macro.inc', 'include/gte_macros.inc'])
                    else:
                        gcc = unit_settings(GCC_UNITS, unit)
                        is_c, is_gas = src.suffix.lower() == '.c', src.suffix == '.S'
                        if not is_gas:
                            commands.append({'directory': str(Path.cwd()), 'file': str(src),
                                             'arguments': ['clang' if is_c else 'clang++', '-m32', '-std=gnu89' if is_c else '-std=c++98',
                                                           '-Iinclude', '-Isrc', *current_gcc_flags(unit, src, gcc), '-fsyntax-only', str(src)]})
                        patch_args = []
                        deps = list(base_deps)
                        if unit in orders:
                            order_path = f'build/order/{unit}.txt'
                            write_file(order_path, '\n'.join(orders[unit]) + '\n')
                            deps.append(order_path)
                            patch_args.append(f'--order {order_path}')
                        if unit in align_text:
                            patch_args.append(f'--text-align {align_text[unit]}')
                        if gcc:
                            profile = GCC_TOOLCHAINS[GAS_VERSION if is_gas else gcc['compiler']]
                            asm_profile = GCC_TOOLCHAINS[GAS_VERSION if is_gas else gcc['assembler']]
                            source_dir = '--newlib-layout' if (is_gas and gcc.get('assembly_layout') == 'newlib') else ('--source-directory' if gcc.get('source_directory') else '')
                            libgcc_layout = '--libgcc-layout ' + gcc['libgcc_layout'] if gcc.get('libgcc_layout') else ''
                            if gcc.get('libgcc_layout'):
                                deps.append('tools/buildtools/ee_libgcc.py')
                                if gcc['libgcc_layout'] != 'integer':
                                    deps.append(str(src.with_name('fp-bit.h')))
                            deps += [profile['compiler'], profile['cpp'], asm_profile['assembler'], 'tools/buildtools/ee_gcc.py']
                            ninja.build(obj, 'ee_gcc', str(src), implicit=deps, variables={
                                'flags': gcc.get('assembly_flags', '') if is_gas else gcc['flags'],
                                'gcc': profile['compiler'], 'gcc_cpp': profile['cpp'],
                                'gcc_as': asm_profile['assembler'], 'gcc_as_cpu': gcc['assembler_cpu'],
                                'source_dir': source_dir, 'libgcc_layout': libgcc_layout, 'patch': ' '.join(patch_args),
                            })
                        else:
                            mwcc = unit_settings(MWCC_UNITS, unit, default_mwcc)
                            compiler = compiler_path(MWCC_TOOLCHAINS[mwcc['version']])
                            flags = mwcc['flags']
                            if mwcc['prefix']:
                                flags += f' -prefix {prefix_output(mwcc["prefix"])}'
                                deps.append(prefix_output(mwcc['prefix']))
                            deps.append(compiler)
                            ninja.build(obj, 'mwcc', str(src), implicit=deps,
                                        variables={'flags': flags, 'compiler': compiler,
                                                   'patch': (align_all_rodata + ' '.join(patch_args)).strip()})
                manifest_objects.append(dict(unit=unit, path=obj, name=flat_name(obj), target=target))

        if len({o['name'] for o in manifest_objects}) != len(manifest_objects):
            raise ValueError('link objects have colliding staged filenames')
        manifest = dict(
            objects=manifest_objects,
            targets=targets_meta,
            symbols=layout.get('symbols', {}),
            align=layout.get('align', {}),
            pads=layout.get('pads', []),
            origin=game['origin'],
            gp_mode=game['gp_mode'],
            linker=linker,
        )
        write_file('build/link.json', json.dumps(manifest, indent=1) + '\n')
        rom_outputs = [f'build/{info["basename"]}.rom' for info in targets_meta.values()]
        map_outputs = [f'build/{info["basename"]}.map' for info in targets_meta.values()]
        link_tools = [linker, WIBO, CROSS + 'objcopy', 'tools/buildtools/mwld.py', 'tools/setup.py', PATCHER]
        ninja.build(f'build/{main_basename}.elf', 'mwld', 'build/link.json',
                    implicit=[o['path'] for o in manifest_objects] + link_tools,
                    implicit_outputs=['build/link.lcf', f'build/{main_basename}.xMAP', *rom_outputs, *map_outputs])
        ninja.build('build/iso.ok', 'sha1sum', 'config/iso.sha1', implicit=[f'iso/{info["basename"]}' for info in targets_meta.values()])
        ninja.build('build/rom.ok', 'sha1sum', 'config/rom.sha1', implicit=rom_outputs)
        if modern:
            build_modern(ninja, layout, manifest_objects)
        ninja.default(['build/iso.ok', 'build/rom.ok'])
    write_file('compile_commands.json', json.dumps(commands, indent=2) + '\n')
    print(f'Configured {len(targets_meta)} images ({len(manifest_objects)} objects).')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('-noc', '--noclean', action='store_true', help='keep existing build and extracted assets')
    parser.add_argument('-modern', '--modern', action='store_true', help='add the `modern` target with current GCC')
    parser.add_argument('--linker-profile', choices=('january', 'december'),
                        help='select MWLD (default: January 2002 when installed, otherwise December 2000)')
    args = parser.parse_args()
    configure(args.noclean, args.modern, args.linker_profile)
