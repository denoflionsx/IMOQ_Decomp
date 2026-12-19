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
from tools.buildtools.split import Program, names_by_unit, read_split
from tools.setup import DVP_ASSEMBLER, GCC_TOOLCHAINS, JANUARY_LINKER, LINKER, MW_ASSEMBLER, MWCC_TOOLCHAINS, compiler_path

SEGMENT_ALIGNMENT = 0x80
LANGUAGES = ('english', 'french', 'german', 'italian', 'spanish')
WIBO = 'tools/toolchain/wibo'
PATCHER = 'tools/buildtools/elf_patcher.py'
BASE_FLAGS = '-c -g -Cpp_exceptions off -RTTI off -enum min -str readonly -Iinclude -Isrc'
PREFIX = 'include/prefix.pch'
MWCC_DEFAULT = dict(version='3.0b52', flags='-O2,p -inline auto,level=8', prefix=PREFIX)
MWCC_UNITS = {
    'mw/': dict(prefix=None, flags='-O4,p -inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on -pragma "tailcall off" -sym off'),
    'mw/gcc_wrapper': dict(flags='-O3,p -inline auto -sdatathreshold 0 -lang c++'),
    'source/dtmenu': dict(flags='-O2,p -inline auto,level=8 -sym off'),
    'source/mwUtils_PS2': dict(flags='-O2,p -inline auto,level=8 -lang c++'),
    'system/libcc3d': dict(prefix='include/prefix_libcc3d.pch'),
}
NEWLIB = dict(compiler='2.96-1', assembler='2.96', assembler_cpu='5900', flags='-O2 -G0 -g -fno-builtin', assembly_flags='-g')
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
    GCC_UNITS['sdk/libgcc/' + _unit] = dict(source='src/sdk/libgcc/period/fp-bit.c', compiler='2.96-1', assembler='2.96',
                                            flags='-O2 -G0 -g1 ' + _defines, libgcc_layout='fp' if _single else 'dp')

LIBGCC_INTEGER_UNITS = ('__divdi3', '__fixsfdi', '__fixunsdfdi', '__fixunssfdi', '__floatdidf',
                        '__floatdisf', '__moddi3', '__muldi3', '__udivdi3', '__umoddi3')
for _unit in LIBGCC_INTEGER_UNITS:
    _defines = ('-D__GNUC__=2 -D__GNUC_MINOR__=96 -D__GNUC_PATCHLEVEL__=0 -D__mips__ '
                "'-D__SIZE_TYPE__=unsigned int' -D__PTRDIFF_TYPE__=int "
                '-DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -DL_' + _unit[2:])
    GCC_UNITS['sdk/libgcc/' + _unit] = dict(source='src/sdk/libgcc/period/integer/libgcc2.c', compiler='2.96-1', assembler='2.96',
                                            flags='-O2 -G0 -g1 ' + _defines, libgcc_layout='integer')

GAS_VERSION = '2.9-dtls13010'
AS_FLAGS = '-EL -march=r5900 -mabi=o64 -G0 -no-pad-sections -mno-pdr -mno-branch-relocs -Iinclude'


def unit_settings(table, unit, defaults=()):
    settings = dict(defaults)
    for key in sorted(table, key=len):
        if unit == key or (key.endswith('/') and unit.startswith(key)):
            settings.update(table[key])
    return settings


def write_file(path, data):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if isinstance(data, str):
        data = data.encode()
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


def language_flags(language):
    """Translated headers come first; the languages other than English have their own programs."""
    return f'-DLANGUAGE=LANGUAGE_{language.upper()} -Iinclude/{language} {BASE_FLAGS}' if language else BASE_FLAGS


def prefix_output(prefix):
    return f'build/{Path(prefix).stem}.mch'


def flat_name(path):
    name = Path(path).relative_to('build').as_posix().replace('/', '.')
    if len(name) > 63:
        name = 'h' + hashlib.sha1(name.encode()).hexdigest()[:8] + '.' + name[-53:]
    return name


def unit_defines(settings):
    return [flag for flag in shlex.split(settings.get('flags', '')) if flag.startswith('-D')]


def read_layout(language):
    layout = tomllib.loads(Path('config/layout.toml').read_text())
    if language != 'english':
        changes = tomllib.loads(Path('config', language, 'layout.toml').read_text())
        layout['game'].update(changes['game'])
        layout['fonts'].update(changes['fonts'])
        for unit, successor in changes.get('before', {}).items():
            for units in layout['targets'].values():
                if unit in units:
                    units.remove(unit)
                    units.insert(units.index(successor), unit)
    return layout


def configure(clean, linker_profile=None, language='english'):
    layout = read_layout(language)
    game = layout['game']
    subdirectory = '' if language == 'english' else language
    config, iso = Path('config', subdirectory), Path('iso', subdirectory)
    if linker_profile is None:
        linker_profile = 'january' if Path(JANUARY_LINKER).is_file() else 'december'
    linker = {'january': JANUARY_LINKER, 'december': LINKER}[linker_profile]
    if not Path(linker).is_file():
        raise SystemExit(f'Missing {linker}. Run `python tools/setup.py` first.')
    print(f'Using {linker_profile} MWLD: {linker}')
    subprocess.run(['sha1sum', '-c', str(config / 'iso.sha1')], check=True)
    if clean:
        for name in ('build', 'assets'):
            path = Path(name).resolve()
            assert path.parent == Path.cwd().resolve()
            if path.exists():
                shutil.rmtree(path)
    Path('build').mkdir(exist_ok=True)
    main_basename = game['main']
    retail = read_elf((iso / main_basename).read_bytes())
    symbol_list = game.get('symbols')
    rom_data = retail.get_segment(0).data()
    vubins = {}
    for symbol, font in layout['fonts'].items():
        unit = f'vu/{symbol}'
        bin_path = Path(f'assets/{unit}.bin')
        asm_path = Path(f'build/{unit}.s')
        write_file(bin_path, rom_data[font['offset']:font['offset'] + font['size']])
        write_file(asm_path, f'.section .vutext, "ax"\n.balign 16\n.globl {symbol}\n{symbol}:\n'
                             f'.incbin "{bin_path}"\n.section .vubss, "aw", @nobits\n')
        vubins[unit] = (asm_path, bin_path)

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
    base_flags = language_flags(game.get('language'))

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
        ninja.rule('mwcc', f'$python -m tools.buildtools.mwcc {WIBO} $compiler $in $out {base_flags} $flags && $python -m tools.buildtools.elf_patcher $patch $out',
                   description='MWCC $in', depfile='$out.d', deps='gcc')
        ninja.rule('mwcc_pch', f'$python -m tools.buildtools.mwcc --precompile {WIBO} $compiler $in $out {base_flags} $flags -lang c++',
                   description='MWCC PCH $in', depfile='$out.d', deps='gcc')
        ninja.rule('ee_gcc', '$python -m tools.buildtools.ee_gcc --compiler $gcc --cpp $gcc_cpp --assembler $gcc_as '
                             '--assembler-cpu $gcc_as_cpu $source_dir $libgcc_layout --source $in --output $out -- $flags && $python -m tools.buildtools.elf_patcher $patch $out',
                   description='EE GCC $in', depfile='$out.d', deps='gcc')
        ninja.rule('mwld', f'$python -m tools.buildtools.mwld --linker {linker} --wibo {WIBO} $in', description='MWLD $out')
        ninja.rule('sha1sum', 'sha1sum -c $in && touch $out', description='CHECK $in')

        prefix_compiler = compiler_path(MWCC_TOOLCHAINS[MWCC_DEFAULT['version']])
        prefixes = {s['prefix'] for s in (MWCC_DEFAULT, *MWCC_UNITS.values()) if s.get('prefix')}
        for prefix in sorted(prefixes):
            ninja.build(prefix_output(prefix), 'mwcc_pch', prefix, implicit=[WIBO, prefix_compiler, 'tools/buildtools/mwcc.py'],
                        variables={'compiler': prefix_compiler, 'flags': MWCC_DEFAULT['flags'] + ' -pragma "cats off"'})

        split_units = {piece.unit for piece in read_split(game['split'])} if 'split' in game else set()
        built = set(layout.get('source', {}).get('units', ())) if split_units else None
        if split_units:
            ninja.rule('split', f'$python -m tools.buildtools.split --split $in {f"--symbols {symbol_list} " if symbol_list else ""}--stamp $out {iso} {main_basename}', description='SPLIT $in', restat=True)
            ninja.build('build/split.ok', 'split', game['split'],
                        implicit=['tools/buildtools/split.py', *([symbol_list] if symbol_list else []), *(str(iso / info["basename"]) for info in targets_meta.values())],
                        implicit_outputs=[f'build/split/{unit}.o' for unit in sorted(split_units)])

        base_deps = [CROSS + 'objcopy', 'tools/buildtools/mwcc.py', 'tools/setup.py', PATCHER]
        for target, units in layout['targets'].items():
            for unit in units:
                retail_unit = built is not None and unit not in vubins and unit not in built
                if retail_unit:
                    if unit not in split_units:
                        raise ValueError(f'{unit}: neither split nor built from source')
                    obj = f'build/split/{unit}.o'
                elif unit in vubins:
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
                                                           '-Iinclude', '-Isrc', *unit_defines(gcc), '-fsyntax-only', str(src)]})
                        patch_args = ['--align-all-rodata']
                        deps = list(base_deps)
                        if unit in orders:
                            patch_args.append('--order ' + shlex.quote(' '.join(orders[unit])))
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
                            mwcc = unit_settings(MWCC_UNITS, unit, MWCC_DEFAULT)
                            compiler = compiler_path(MWCC_TOOLCHAINS[mwcc['version']])
                            flags = mwcc['flags']
                            if mwcc['prefix']:
                                flags += f' -prefix {prefix_output(mwcc["prefix"])}'
                                deps.append(prefix_output(mwcc['prefix']))
                            deps.extend([WIBO, compiler])
                            ninja.build(obj, 'mwcc', str(src), implicit=deps,
                                        variables={'flags': flags, 'compiler': compiler,
                                                   'patch': ' '.join(patch_args)})
                manifest_objects.append(dict(unit=unit, path=obj, name=flat_name(obj), target=target, retail=retail_unit))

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
        if symbol_list:
            manifest['keep'] = names_by_unit(read_split(game['split']), Program(iso, main_basename, symbol_list))
        write_file('build/link.json', json.dumps(manifest, indent=1) + '\n')
        rom_outputs = [f'build/{info["basename"]}.rom' for info in targets_meta.values()]
        map_outputs = [f'build/{info["basename"]}.map' for info in targets_meta.values()]
        link_tools = [linker, WIBO, CROSS + 'objcopy', 'tools/buildtools/mwld.py', 'tools/setup.py', PATCHER]
        ninja.build(f'build/{main_basename}.elf', 'mwld', 'build/link.json',
                    implicit=[o['path'] for o in manifest_objects] + link_tools,
                    implicit_outputs=['build/link.lcf', f'build/{main_basename}.xMAP', *rom_outputs, *map_outputs])
        ninja.build('build/iso.ok', 'sha1sum', str(config / 'iso.sha1'), implicit=[str(iso / info["basename"]) for info in targets_meta.values()])
        ninja.build('build/rom.ok', 'sha1sum', str(config / 'rom.sha1'), implicit=rom_outputs)
        ninja.default(['build/iso.ok', 'build/rom.ok'])
    write_file('compile_commands.json', json.dumps(commands, indent=2) + '\n')
    print(f'Configured {len(targets_meta)} images ({len(manifest_objects)} objects).')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clean', action='store_true', help='remove previous build and extracted assets')
    parser.add_argument('--linker-profile', choices=('january', 'december'),
                        help='select MWLD (default: January 2002 when installed, otherwise December 2000)')
    parser.add_argument('--language', default='english', choices=LANGUAGES, help='select the programs to build (default: english)')
    args = parser.parse_args()
    configure(args.clean, args.linker_profile, args.language)
