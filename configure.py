#!/usr/bin/env python3
"""Configure the IMOQ build for ps2dev."""
import argparse
import json
import shutil
import sys
import tomllib
from pathlib import Path

from tools import build_languages, discs
from tools.setup import EE_TARGET, PS2DEV_PREFIX, tool_paths


SEGMENT_ALIGNMENT = 0x80
PREFIX = 'build/pch/prefix.pch'
LIBCC3D_PREFIX = 'build/pch/prefix_libcc3d.pch'
CATALOGS = {
    'source/filelib': 'build/include/source/datatbl_offsets.inc',
    'source/datatbl': 'build/include/source/datatbl_files.inc',
    'source/strtbl': 'build/include/source/strtbl_files.inc',
}
COMMON_ARCH_FLAGS = (
    '-EL -march=r5900 -mtune=r5900 -mabi=n32 -mhard-float -msingle-float '
    '-fno-pic -G0 -mno-check-zero-division'
)
COMMON_OPT_FLAGS = (
    '-O3 -ffreestanding -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks '
    '-fno-math-errno -fno-trapping-math -ffunction-sections -fdata-sections'
)
C_FLAGS = f'{COMMON_ARCH_FLAGS} {COMMON_OPT_FLAGS} -std=gnu17 -fgnu89-inline -Iinclude -Isrc -Wno-implicit-function-declaration'
CXX_FLAGS = (
    f'{COMMON_ARCH_FLAGS} {COMMON_OPT_FLAGS} -Wall -Wno-multichar -Wimplicit-fallthrough -Wsign-compare '
    '-std=gnu++20 -fno-exceptions -fno-rtti -iquote build/languages/include -iquote build/languages -Iinclude -Isrc'
)
AS_FLAGS = '-EL -march=r5900 -mabi=n32 -msingle-float -call_nonpic -G0 -Iinclude'
LD_FLAGS = '-EL -nostdlib --gc-sections -z max-page-size=128'


class NinjaWriter:
    def __init__(self, output):
        self.output = output

    @staticmethod
    def paths(values):
        if isinstance(values, str):
            values = [values]
        return ' '.join(path.replace('$', '$$').replace(' ', '$ ').replace(':', '$:') for path in values)

    def variable(self, name, value):
        self.output.write(f'{name} = {value}\n')

    def rule(self, name, command, description, **options):
        self.output.write(f'rule {name}\n  command = {command}\n  description = {description}\n')
        for key, value in options.items():
            self.output.write(f'  {key} = {value}\n')
        self.output.write('\n')

    def build(self, outputs, rule, inputs, implicit=(), implicit_outputs=(), **variables):
        line = f'build {self.paths(outputs)}'
        if implicit_outputs:
            line += ' | ' + self.paths(implicit_outputs)
        line += f': {rule} {self.paths(inputs)}'
        if implicit:
            line += ' | ' + self.paths(implicit)
        self.output.write(line + '\n')
        for key, value in variables.items():
            self.output.write(f'  {key} = {value}\n')

    def default(self, target):
        self.output.write(f'default {self.paths(target)}\n')


def write_file(path, data):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if isinstance(data, str):
        data = data.encode('utf-8')
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def source_path(unit):
    source = Path('src', unit)
    for path in source.parent.glob(source.name + '.*'):
        if path.suffix.lower() in ('.c', '.cpp', '.s', '.dsm'):
            return path
    raise ValueError(f'{unit}: source file not found')


def find_libgcc():
    candidates = sorted((PS2DEV_PREFIX / 'ee/lib/gcc' / EE_TARGET).glob('*/libgcc.a'))
    if not candidates:
        raise SystemExit('Missing ps2dev libgcc.a. Run `python tools/setup.py` first.')
    return candidates[-1].as_posix()


def generate_linker_script(layout, by_target, overlays):
    shared = [f'{name} = 0x{value:X};' for name, value in sorted(layout['symbols'].items())]
    text = '.text .text.*'
    data = '.rodata .rodata.* .data .data.* .sdata .sdata.* .vutext .vudata'
    bss = '.sbss .sbss.* .bss .bss.* COMMON'
    init = '.init_array .init_array.* .ctors .ctors.*'

    def place(objects, sections, keep=False):
        out = []
        for obj in objects:
            entry = f'"{obj}"({sections})'
            out.append(f'KEEP({entry})' if keep else entry)
        return out

    main_objs = by_target['main']
    main_body = [
        'KEEP("build/obj/src/source/crt0.s.o"(.text .text.*))',
        *place(main_objs, text),
        '*libgcc.a:(.text .text.*)',
        '. = ALIGN(0x80);',
        'KEEP(*(.vutext))',
        'KEEP(*(.vudata))',
        *place(main_objs, data),
        '*libgcc.a:(.rodata .rodata.* .data .data.* .sdata .sdata.*)',
        '. = ALIGN(0x10);',
        '__static_init = .;',
        *place(main_objs, init, keep=True),
        '__static_init_end = .;',
        '. = ALIGN(0x10);',
        '__exception_table_start__ = .;',
        '__exception_table_end__ = .;',
        '_overlay_group_addresses = .;',
        'LONG(ADDR(.main));',
        f'LONG(ADDR(.{overlays[0]}));',
        'LONG(0);',
        '__data_end = .;',
        '. = ALIGN(0x80);',
        '_gp = . + 0x7FF0;',
    ]
    main_bss_body = [
        '_fbss = .;',
        *place(main_objs, bss),
        '*libgcc.a:(.sbss .sbss.* .bss .bss.* COMMON)',
        '. = ALIGN(_align_segment);',
    ]

    lines = [
        'ENTRY(ENTRYPOINT)',
        *shared,
        f'_align_segment = {SEGMENT_ALIGNMENT:#x};',
        'SECTIONS',
        '{',
        f'\t. = 0x{layout["game"]["origin"]:X};',
        '\t.main :',
        '\t{',
        *(f'\t\t{line}' for line in main_body),
        '\t}',
        '\t.main.bss (NOLOAD) :',
        '\t{',
        *(f'\t\t{line}' for line in main_bss_body),
        '\t}',
        '\tOVERLAY :',
        '\t{',
    ]

    for number, target in enumerate(overlays, 1):
        objs = by_target[target]
        region = ' '.join(f'BYTE(0x{v:02X});' for v in f'{target}.prg'.encode('ascii').ljust(32, b'\0'))
        overlay = [
            f'LONG(0x336F574D); LONG({number}); LONG(ADDR(.{target}));',
            *(f'LONG(_{target}_{n});' for n in ('text_size', 'data_size', 'bss_size', 'init_start', 'init_end')),
            region,
            f'_{target}_text_start = .;',
            *place(objs, text, keep=True),
            '. = ALIGN(0x80);',
            f'_{target}_data_start = .;',
            *place(objs, data, keep=True),
            '. = ALIGN(0x10);',
            f'_{target}_init_start = .;',
            *place(objs, init, keep=True),
            f'_{target}_init_end = .;',
            '. = ALIGN(0x80);',
            f'_{target}_bss_start = .;',
            *place(objs, bss, keep=True),
            '. = ALIGN(_align_segment);',
            f'_{target}_text_size = ABSOLUTE(_{target}_data_start - _{target}_text_start);',
            f'_{target}_data_size = ABSOLUTE(_{target}_bss_start - _{target}_data_start);',
            f'_{target}_bss_size = ABSOLUTE(. - _{target}_bss_start);',
        ]
        lines += [f'\t\t.{target}', '\t\t{', *(f'\t\t\t{line}' for line in overlay), '\t\t}']

    lines += [
        '\t}',
        '\t. = ALIGN(_align_segment);',
        '\tend = .;',
        '\t_end = .;',
        '\t/DISCARD/ : { *(.comment) *(.pdr) *(.mdebug*) '
        '*(.gnu.attributes) *(.MIPS.abiflags) *(.reginfo) *(.note*) *(.eh_frame*) *(.gcc_except_table*) '
        '*(.DVP.ovly*) }',
        '}',
    ]
    return '\n'.join(lines) + '\n'


def build_rules(ninja, tools, flags):
    python = Path(sys.executable)
    if python.is_relative_to(Path.cwd()):
        python = python.relative_to(Path.cwd())
    ninja.variable('ninja_required_version', '1.10')
    for name, path in {**tools, 'python': python}.items():
        value = path.as_posix()
        ninja.variable(name, f'"{value}"' if ' ' in value else value)
    ninja.variable('cflags', flags['cc'])
    ninja.variable('cxxflags', flags['cxx'])
    ninja.variable('asflags', flags['as'])
    ninja.variable('ldflags', LD_FLAGS)
    ninja.variable('libgcc', find_libgcc())

    for name, command in [('pch', '$cxx $cxxflags -x c++-header'), ('cc', '$cc $cflags $extra'), ('cxx', '$cxx $cxxflags $extra')]:
        ninja.rule(name, command + ' -MD -MF $out.d -c $in -o $out', f'{name.upper()} $in', depfile='$out.d', deps='gcc')
    ninja.rule('cpp_as', '$cc $cflags -x assembler-with-cpp -c $in -o $out', 'AS $in')
    ninja.rule('as', '$gas $asflags -o $out $in', 'AS $in')
    ninja.rule('dvp_as', '$dvp_as -o $out $in', 'DVP AS $in')
    ninja.rule('ld', '$ld $ldflags -T $script -Map $map -o $out $in $libgcc', 'LD $out')
    ninja.rule('extract', '$python tools/extract_images.py --full-elf $in --main-elf $main_elf '
                          '--data-dir build/DATA --objcopy $objcopy --overlays $overlays', 'EXTRACT ELF & OVERLAYS')
    # Unchanged catalogs keep their timestamps.
    ninja.rule('repack', '$python tools/repack_assets.py --build-dir build', 'REPACK DATA & CUTSCENES', restat='1')
    ninja.rule('build_iso', '$python tools/build_iso.py --output $out --build-dir build', 'BUILD SUPER-ROM ISO $out')

    for prefix in (PREFIX, LIBCC3D_PREFIX):
        ninja.build(prefix + '.gch', 'pch', 'include/' + Path(prefix).name, implicit=['build/languages/include/source/namemsg.h'])


def language_rules(ninja, sets):
    write_file('build/languages/discs.json', json.dumps(sets) + '\n')
    sources = build_languages.sources()
    generated = {path.as_posix(): (build_languages.BUILD / path).as_posix() for path in sources}
    images = [path for paths in sets.values() for path in paths] or [build_languages.us_executable().as_posix()]
    inputs = ['tools/discs.py', 'tools/build_languages.py', 'tools/language_fonts.py', 'tools/language_art.py',
              'tools/language_credits.py', 'tools/build_iso.py', 'config/language_art.tsv', 'config/language_credits.tsv', 'config/languages/discs.tsv',
              *generated, *(path.as_posix() for path in sources.values() if path), *images]
    binaries = [f'build/languages/{name}.bin' for name in ('gText', 'gGlyphs')]
    ninja.rule('languages', '$python -m tools.build_languages', 'PACK TEXT & FONTS', restat='1')
    ninja.build('build/languages/languages.s', 'languages', 'build/languages/discs.json', implicit=inputs,
                implicit_outputs=[build_languages.BANK, 'build/languages/languages.inc', 'build/languages/credits.inc', 'build/languages/credits4.inc', *binaries, *generated.values()])
    ninja.build('build/obj/languages.s.o', 'as', 'build/languages/languages.s', implicit=binaries)
    return generated


def build_objects(ninja, layout, tools, flags, catalogs, localized):
    commands = []

    def build_unit(unit):
        path = source_path(unit)
        src = localized.get(path.as_posix(), path.as_posix())
        obj = f'build/obj/src/{unit}{path.suffix}.o'
        if path.suffix == '.dsm':
            ninja.build(obj, 'dvp_as', src)
        elif path.suffix == '.s':
            ninja.build(obj, 'as', src, implicit=['include/macro.inc', 'include/gte_macros.inc'])
        elif path.suffix == '.S':
            ninja.build(obj, 'cpp_as', src)
        else:
            rule = 'cc' if path.suffix.lower() == '.c' else 'cxx'
            extra, implicit = [], []
            if rule == 'cxx' and not unit.startswith('mw/'):
                prefix = LIBCC3D_PREFIX if unit == 'system/libcc3d' else PREFIX
                extra = ['-include', prefix]
                implicit.append(prefix + '.gch')
            if unit == 'source/language':
                implicit.append('build/languages/languages.inc')
            if unit in ('source/srdata', 'source/srdata4'):
                implicit.append('build/languages/credits4.inc' if unit.endswith('4') else 'build/languages/credits.inc')
            if unit in catalogs:
                extra = ['-iquote', 'build/include', *extra]
                implicit.append(catalogs[unit])
            ninja.build(obj, rule, src, implicit=implicit, extra=' '.join(extra))
            commands.append({
                'directory': str(Path.cwd()),
                'file': src,
                'arguments': [tools[rule].as_posix(), *flags[rule].split(), *extra, '-c', src, '-o', obj],
            })
        return obj

    by_target = {target: [build_unit(unit) for unit in units] for target, units in layout['targets'].items()}
    write_file('compile_commands.json', json.dumps(commands, indent=2) + '\n')
    return by_target


def configure(clean=False, debug_mode=False, walkthrough=False, regions=None):
    tools = tool_paths()
    for path in tools.values():
        if not path.is_file():
            raise SystemExit(f'Missing {path}. Run python tools/setup.py first.')

    layout = tomllib.loads(Path('config/layout.toml').read_text(encoding='utf-8'))
    sets = discs.discover(Path('.'), regions)
    if not sets and not build_languages.us_executable().is_file():
        raise SystemExit('Supply one complete four-disc set (US, PAL, JP or KR), or US Quarantine for an ELF-only build.')
    base = next(iter(sets), 'us')
    version = f'VERSION_{base.upper()}=1'
    defines = f' -D{version}'
    if debug_mode or walkthrough:
        defines += ' -DIMOQ_DEBUG_MODE'
    flags = {'cc': C_FLAGS + defines, 'cxx': CXX_FLAGS + defines, 'as': f'{AS_FLAGS} --defsym {version}'}
    if base in ('kr', 'pal'):
        flags['cc'] += ' -DIMOQ_IOP255'
        flags['as'] += ' --defsym IMOQ_IOP255=1'
    if walkthrough:
        flags['cxx'] += ' -DIMOQ_WALKTHROUGH'
        layout['targets']['main'].append('source/testhook')
        layout['targets']['gcmn'].append('source/testworld')
    layout['targets']['main'].append('modern/runtime')
    if clean:
        root = Path.cwd().resolve()
        folders = (root / 'build', root / 'assets')
        for path in folders:
            if path.is_symlink() or path.resolve() != path:
                raise SystemExit(f'Will not clean a linked directory: {path}')
            if path.exists() and not path.is_dir():
                raise SystemExit(f'Expected a directory: {path}')
        for path in folders:
            if path.exists():
                shutil.rmtree(path)

    # ELF-only builds without a full disc set use the checked-in catalogs.
    catalogs = CATALOGS if sets else {}
    overlays = [name for name in layout['targets'] if name != 'main']
    with open('build.ninja', 'w', encoding='utf-8') as file:
        ninja = NinjaWriter(file)
        build_rules(ninja, tools, flags)
        localized = language_rules(ninja, sets)
        by_target = build_objects(ninja, layout, tools, flags, catalogs, localized)
        by_target['main'].append('build/obj/languages.s.o')
        objects = [obj for group in by_target.values() for obj in group]
        script = 'build/link.ld'
        write_file(script, generate_linker_script(layout, by_target, overlays))

        full_elf = 'build/IMOQ_full.elf'
        main_elf = f'build/{layout["game"]["main"]}'
        programs = [main_elf, *(f'build/DATA/{name.upper()}.PRG' for name in overlays)]
        assets = ['build/DATA/DATA.BIN', 'build/SYSTEM.CNF']
        if base == 'us':
            assets += ['build/STREAM/STR1.BIN', 'build/STREAM/STR2.BIN']
        ninja.build(full_elf, 'ld', objects, implicit=[script], implicit_outputs=['build/IMOQ.map'], script=script, map='build/IMOQ.map')
        ninja.build(programs, 'extract', full_elf, implicit=['tools/extract_images.py'], main_elf=main_elf, overlays=' '.join(overlays))
        ninja.build([*assets, *sorted(catalogs.values())], 'repack', 'config/retail_tables.json',
                    implicit=['tools/repack_assets.py', 'tools/build_iso.py', 'tools/discs.py', 'tools/lz4_hc.c',
                              'build/languages/discs.json', 'config/languages/discs.tsv', *sets.get(base, [])])
        ninja.build('build/IMOQ.iso', 'build_iso', [*programs, *assets, build_languages.BANK],
                    implicit=['tools/build_iso.py', 'config/layout.toml', *layout['game'].get('standalone_ccs', [])])
        ninja.build('repack', 'phony', assets)
        ninja.build('elf', 'phony', programs)
        ninja.build('iso', 'phony', 'build/IMOQ.iso')
        ninja.default('elf')

    mode = 'walkthrough' if walkthrough else 'debug' if debug_mode else 'normal'
    if sets:
        print(f'Disc base {base.upper()}, text languages {", ".join(build_languages.language_names(sets))}.')
    print(f'Configured IMOQ ({mode}, {len(objects)} objects, {len(overlays)} overlays).')
    print('Run ninja iso to build the disc image.' if sets else 'Run ninja to build the ELF and overlays.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clean', action='store_true', help='remove previous build and extracted assets')
    parser.add_argument('--debug-mode', action='store_true',
                        help='enable debug combat, refill gold and supply Virus Cores once gate hacking is available')
    parser.add_argument('--walkthrough', action='store_true', help='build the PCSX2 story test with debug combat')
    parser.add_argument('--regions', nargs='+', type=str.lower, choices=discs.REGIONS,
                        help='include only these four-disc sets (default: all complete sets)')
    args = parser.parse_args()
    configure(args.clean, args.debug_mode, args.walkthrough, args.regions)
