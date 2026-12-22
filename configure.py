#!/usr/bin/env python3
"""Verify the disc files and generate the retail build."""
import argparse
import hashlib
import json
import shlex
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

import ninja_syntax
from tools.buildtools.elf_patcher import CROSS, read_elf
from tools.buildtools.split import read_split
from tools.setup import DVP_ASSEMBLER, GCC_TOOLCHAINS, JANUARY_LINKER, LINKER, MW_ASSEMBLER, MWCC_TOOLCHAINS, compiler_path

VERSIONS = ('us', 'jp', 'kr', 'pal')
LANGUAGES = ('english', 'french', 'german', 'italian', 'spanish')
WIBO = 'tools/toolchain/wibo'
PATCHER = 'tools/buildtools/elf_patcher.py'
BASE_FLAGS = '-c -g -Cpp_exceptions off -RTTI off -enum min -str readonly -Iinclude -Isrc'
PREFIX = 'include/prefix.pch'
GAS_VERSION = '2.9-dtls13010'
PREPARED = 'build/mwcc.stamp'
AS_FLAGS = '-EL -march=r5900 -mabi=o64 -G0 -no-pad-sections -mno-pdr -mno-branch-relocs -Iinclude'


def mwcc_settings(version):
    flags = '-O2,p -inline auto,level=8'
    runtime = '-inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on'
    tail = '-pragma "tailcall off"'
    defaults = dict(version=version, flags=flags, prefix=PREFIX)
    units = {
        'source/dtmenu': dict(flags=flags + ' -sym off'),
        'source/mwUtils_PS2': dict(flags=flags + ' -lang c++'),
        'system/libcc3d': dict(prefix='include/prefix_libcc3d.pch'),
        'mw/gcc_wrapper': dict(flags='-O3,p -inline auto -sdatathreshold 0 -lang c++'),
    }
    if version in ('2.4', '3.0.1'):
        units['mw/'] = dict(version='3.0', prefix=None, flags=f'-O3,p {runtime} {tail} -sym off')
        units['mw/MWRTTI'] = dict(flags=f'-Isrc/msl -O3,p {runtime} -wchar_t on {tail} -sym off')
        units['mw/ExceptionHandler'] = dict(flags=f'-O4,p {runtime} -wchar_t on {tail} -sym off')
        units['mw/gcc_wrapper']['version'] = '3.0.1'
        units['msl/'] = dict(version='3.0', prefix=None, flags='-Isrc/msl -O4,p -inline auto,level=8 -RTTI on -Cpp_exceptions on -wchar_t on -DNEWLIB_1_8')
        units['msl/iostream'] = dict(version='3.0.1')
    else:
        pad = ' -pragma "padloop off"' if version == '3.0b38' else ''
        units['mw/'] = dict(prefix=None, flags=f'-O4,p {runtime} {tail}{pad} -sym off')
    if version == '2.4':
        units['system/fade'] = units['system/libcc3d']
        units['mw/StaticInitializers'] = dict(version=version)
        units['msl/iostream'] = dict(version=version, flags='-Isrc/msl -O0,p -inline off -RTTI on -Cpp_exceptions on -wchar_t on -DNEWLIB_1_8 -str noreadonly')
        for unit in ('source/mailtbl', 'source/mailtblp'):
            units[unit] = dict(prefix=None)
    return defaults, units


def gcc_settings(compiler):
    updated = compiler == '2.96-1'
    newlib = dict(compiler=compiler, assembler='2.96' if updated else '2.9-991111', flags='-O2 -G0 -g -fno-builtin', assembly_flags='-g')
    units = {
        'sdk/': dict(compiler=GAS_VERSION, assembler=GAS_VERSION, assembler_cpu='5900', flags='-O2 -G0'),
        'sdk/libc/': dict(newlib, assembly_layout='newlib'),
        'sdk/libgcc/': newlib,
        'sdk/libm/': newlib,
        'sdk/libc/abort': dict(flags=newlib['flags'] + ' -fno-optimize-sibling-calls'),
        'sdk/libkernl/diei': dict(flags='-Os -G0'),
        'sdk/libkernl/tlbfunc': dict(flags='-O2 -G0 -fexceptions -fsjlj-exceptions'),
        'sdk/libm/fabsf': dict(flags=newlib['flags'] + ' -mcpu=r4000'),
    }
    for library in ('libdev', 'libipu', 'libkernl', 'libmpeg', 'libpad', 'libvu0'):
        units[f'sdk/{library}/'] = dict(source_directory=True)
    if not updated:
        units['sdk/libc/_free_r'] = dict(flags=newlib['flags'] + ' -fargument-noalias-global')
        units['sdk/libm/modff'] = dict(assembler='2.96', assembler_cpu='4000')

    fp_units = {
        '__make_fp': 'make_sf', '__make_dp': 'make_df', '__pack_f': 'pack_sf', '__pack_d': 'pack_df',
        '__unpack_f': 'unpack_sf', '__unpack_d': 'unpack_df', '__fpcmp_parts_d': 'fpcmp_parts_df',
        '_fpadd_parts': 'addsub_df', 'dpcmp': 'compare_df', 'dpdiv': 'div_df', 'dpmul': 'mul_df',
        'dptofp': 'df_to_sf', 'dptoli': 'df_to_si', 'dptoul': 'df_to_usi', 'fptodp': 'sf_to_df',
        'fptosi': 'sf_to_si', 'fptoui': 'sf_to_usi', 'litodp': 'si_to_df', '__thenan_df': 'thenan_df',
    }
    for unit, module in fp_units.items():
        single = (module.endswith('_sf') and not module.startswith('df_')) or module.startswith('sf_')
        defines = '-DFINE_GRAINED_LIBRARIES -DFLOAT_BIT_ORDER_MISMATCH -DUS_SOFTWARE_GOFAST -DNO_DENORMALS -DL_' + module
        if single:
            defines += ' -DFLOAT -DLARGEST_EXPONENT_IS_NORMAL'
        units['sdk/libgcc/' + unit] = dict(source='src/sdk/libgcc/period/fp-bit.c', compiler=compiler, assembler='2.96',
                                           flags='-O2 -G0 -g1 ' + defines, libgcc_layout='fp' if single else 'dp')

    integer_units = ('__divdi3', '__fixsfdi', '__fixunsdfdi', '__fixunssfdi', '__floatdidf',
                     '__floatdisf', '__moddi3', '__muldi3', '__udivdi3', '__umoddi3')
    for unit in integer_units:
        defines = ('-D__GNUC__=2 -D__GNUC_MINOR__=96 -D__GNUC_PATCHLEVEL__=0 -D__mips__ '
                    "'-D__SIZE_TYPE__=unsigned int' -D__PTRDIFF_TYPE__=int "
                    '-DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -DL_' + unit[2:])
        units['sdk/libgcc/' + unit] = dict(source='src/sdk/libgcc/period/integer/libgcc2.c', compiler=compiler,
                                           assembler=GAS_VERSION if not updated and unit == '__fixsfdi' else '2.96',
                                           flags='-O2 -G0 -g1 ' + defines, libgcc_layout='integer')
    return units


def unit_settings(table, unit, defaults=()):
    settings = dict(defaults)
    path = ''
    for directory in unit.split('/')[:-1]:
        path += directory + '/'
        settings.update(table.get(path, {}))
    settings.update(table.get(unit, {}))
    return settings


def write_file(path, data):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if isinstance(data, str):
        data = data.encode()
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def source_path(unit, gcc, game):
    if unit == 'source/crt0' and game.get('clear_registers'):
        return Path('src/source/crt0_clear.s')
    if 'source' in gcc:
        return Path(gcc['source'])
    source = Path('src', unit)
    for path in source.parent.glob(source.name + '.*'):
        if path.suffix.lower() in ('.c', '.cpp', '.s', '.dsm'):
            return path
    raise ValueError(f'{unit}: source file not found')


def extract_disc(disc, checksums, version, language):
    """Verify all five inputs before writing any of them."""
    overlays = 'DATA'
    if version == 'pal':
        overlays = 'PRG_PR' + (language[0].upper() if language != 'english' else '')
    images = {}
    for line in checksums.read_text().splitlines():
        digest, name = line.split()
        output = Path(name)
        entry = f'{overlays}/{output.name}' if output.suffix == '.PRG' else output.name
        data = subprocess.check_output(['7z', 'e', '-so', '--', disc, entry])
        if hashlib.sha1(data).hexdigest() != digest:
            raise SystemExit(f'{disc}: missing or incorrect {entry} for {version}/{language}')
        if output.exists() and output.read_bytes() != data:
            raise SystemExit(f'Will not overwrite different file: {output}')
        images[output] = data
    for path, data in images.items():
        write_file(path, data)


def prefix_output(prefix):
    return f'build/{Path(prefix).stem}.mch'


def flat_name(path):
    name = Path(path).relative_to('build').as_posix().replace('/', '.')
    if len(name) > 63:
        name = 'h' + hashlib.sha1(name.encode()).hexdigest()[:8] + '.' + name[-53:]
    return name


def read_layout(config, language):
    layout = tomllib.loads((config / 'layout.toml').read_text())
    if language != 'english':
        changes = tomllib.loads((config / language / 'layout.toml').read_text())
        for key in ('game', 'fonts', 'mwcc_batches'):
            if key in changes:
                layout.setdefault(key, {}).update(changes[key])
        if 'pads' in changes:
            layout.setdefault('pads', []).extend(changes['pads'])
        for unit, successor in changes.get('before', {}).items():
            for units in layout['targets'].values():
                if unit in units:
                    units.remove(unit)
                    units.insert(units.index(successor), unit)
    return layout


def clang_command(src, cpp_flags, settings):
    if 'compiler' in settings:
        command = ['clang', '-m32', '-std=gnu89']
    else:
        command = ['clang++', '-xc++', '-std=c++98', '--target=mips64el-none-elf', '-mabi=n32',
                   '-fforce-enable-int128', '-fshort-enums', '-fms-extensions']
    flags = [flag for flag in shlex.split(settings['flags']) if flag.startswith(('-D', '-I'))]
    if settings.get('prefix'):
        flags += ['-include', settings['prefix']]
    return dict(directory=str(Path.cwd()), file=str(src),
                arguments=[*command, *cpp_flags, '-Iinclude', '-Isrc', *flags, '-fsyntax-only', str(src)])


def build_gcc(ninja, src, obj, gcc, define, deps, patch):
    assembly = src.suffix == '.S'
    profile = GCC_TOOLCHAINS[GAS_VERSION if assembly else gcc['compiler']]
    assembler = GCC_TOOLCHAINS[GAS_VERSION if assembly else gcc['assembler']]
    flags = gcc.get('assembly_flags', '') if assembly else gcc['flags']
    source_dir = '--source-directory' if gcc.get('source_directory') else ''
    if assembly and gcc.get('assembly_layout') == 'newlib':
        source_dir = '--newlib-layout'
    layout = gcc.get('libgcc_layout')
    if layout:
        deps.append('tools/buildtools/ee_libgcc.py')
        if layout != 'integer':
            deps.append(str(src.with_name('fp-bit.h')))
    deps += [profile['compiler'], profile['cpp'], assembler['assembler'], 'tools/buildtools/ee_gcc.py']
    ninja.build(obj, 'ee_gcc', str(src), implicit=deps, variables={
        'flags': f'{define} {flags}', 'gcc': profile['compiler'], 'gcc_cpp': profile['cpp'],
        'gcc_as': assembler['assembler'], 'gcc_as_cpu': gcc['assembler_cpu'], 'source_dir': source_dir,
        'libgcc_layout': f'--libgcc-layout {layout}' if layout else '', 'patch': ' '.join(patch),
    })


def build_mwcc(ninja, compilations, batches, orders):
    batches = list(batches.values())
    grouped = {unit for batch in batches for unit in batch}
    if len(grouped) != sum(map(len, batches)) or not grouped <= compilations.keys():
        raise ValueError('MWCC batches must name distinct MWCC source files')
    batches.extend([unit] for unit in compilations if unit not in grouped)
    for batch in batches:
        outputs, inputs, settings = zip(*(compilations[unit] for unit in batch))
        if any(setting != settings[0] for setting in settings):
            raise ValueError(f'{batch}: incompatible compiler settings in MWCC batch')
        deps, flags, compiler, patch = settings[0]
        for unit, output in zip(batch, outputs):
            if unit in orders:
                patch.append(shlex.join(['--order', output, ' '.join(orders[unit])]))
        ninja.build(list(outputs), 'mwcc', list(inputs), implicit=deps, order_only=[PREPARED],
                    variables={'flags': flags, 'compiler': compiler, 'patch': ' '.join(patch), 'first': outputs[0]})


def build_objects(ninja, layout, cpp_flags, iso, iso_inputs):
    game = layout['game']
    mwcc_default, mwcc_units = mwcc_settings(game['mwcc'])
    gcc_units = gcc_settings(game['newlib'])
    align_text = layout.get('align', {}).get('text', {})
    prefix_compiler = compiler_path(MWCC_TOOLCHAINS[game['mwcc']])
    prefixes = {s['prefix'] for s in (mwcc_default, *mwcc_units.values()) if s.get('prefix')}
    for prefix in sorted(prefixes):
        ninja.build(prefix_output(prefix), 'mwcc_pch', prefix, order_only=[PREPARED],
                    implicit=[WIBO, prefix_compiler, 'tools/buildtools/mw_source.py', 'tools/buildtools/mwcc.py'],
                    variables={'compiler': prefix_compiler, 'flags': mwcc_default['flags'] + ' -pragma "cats off"'})

    main_basename = game['main']
    split_units = {piece.unit for piece in read_split(game['split'])} if 'split' in game else set()
    if split_units:
        ninja.rule('split', f'$python -m tools.buildtools.split --split $in --stamp $out {iso} {main_basename}', description='SPLIT $in', restat=True)
        ninja.build('build/split.ok', 'split', game['split'],
                    implicit=['tools/buildtools/split.py', *iso_inputs],
                    implicit_outputs=[f'build/split/{unit}.o' for unit in sorted(split_units)])

    rom_data = read_elf((iso / main_basename).read_bytes()).get_segment(0).data()
    vubins = {}
    for symbol, font in layout['fonts'].items():
        unit = f'vu/{symbol}'
        bin_path = Path(f'assets/{unit}.bin')
        asm_path = Path(f'build/{unit}.s')
        write_file(bin_path, rom_data[font['offset']:font['offset'] + font['size']])
        write_file(asm_path, f'.section .vutext, "ax"\n.balign 16\n.globl {symbol}\n{symbol}:\n'
                             f'.incbin "{bin_path}"\n.section .vubss, "aw", @nobits\n')
        vubins[unit] = (asm_path, bin_path)

    default_patch = [] if game['mwcc'] in ('2.4', '3.0.1') else ['--align-all-rodata']
    compilations, commands = {}, []

    def build_unit(unit):
        if unit in vubins:
            src, binary = vubins[unit]
            obj = f'{src}.o'
            ninja.build(obj, 'ee_as', str(src), implicit=[CROSS + 'as', str(binary)])
            return obj

        gcc = unit_settings(gcc_units, unit)
        src = source_path(unit, gcc, game)
        obj = f'build/src/{unit}{src.suffix}.o'
        if src.suffix == '.dsm':
            ninja.build(obj, 'dvp_as', str(src), implicit=[DVP_ASSEMBLER])
            return obj
        if unit == 'source/crt0':
            ninja.build(obj, 'mw_as', str(src), implicit=[WIBO, MW_ASSEMBLER, 'tools/buildtools/mw_as.py'])
            return obj
        if src.suffix == '.s':
            ninja.build(obj, 'ee_as', str(src), implicit=[CROSS + 'as', 'include/macro.inc', 'include/gte_macros.inc'])
            return obj

        deps = [CROSS + 'objcopy', 'tools/buildtools/mwcc.py', 'tools/setup.py', PATCHER]
        patch = default_patch.copy()
        if unit in align_text:
            patch.append(f'--text-align {align_text[unit]}')
        settings = gcc or unit_settings(mwcc_units, unit, mwcc_default)
        if src.suffix != '.S':
            commands.append(clang_command(src, cpp_flags, settings))
        if gcc:
            build_gcc(ninja, src, obj, gcc, cpp_flags[0], deps, patch)
            return obj

        compiler = compiler_path(MWCC_TOOLCHAINS[settings['version']])
        flags = settings['flags']
        if settings['prefix']:
            prefix = prefix_output(settings['prefix'])
            flags += f' -prefix {prefix}'
            deps.append(prefix)
        deps.extend([WIBO, compiler, 'tools/buildtools/mw_source.py'])
        compilations[unit] = (obj, str(src), (deps, flags, compiler, patch))
        return obj

    built = vubins.keys() | layout.get('source', {}).get('units', ())
    objects, sources = [], []
    for target, units in layout['targets'].items():
        for unit in units:
            obj = build_unit(unit)
            sources.append(obj)
            retail = bool(split_units) and unit not in built
            if retail and unit not in split_units:
                raise ValueError(f'{unit}: neither split nor built from source')
            path = f'build/split/{unit}.o' if retail else obj
            objects.append(dict(unit=unit, path=path, name=flat_name(path), target=target, retail=retail))

    build_mwcc(ninja, compilations, layout.get('mwcc_batches', {}), layout.get('order', {}))
    if len({obj['name'] for obj in objects}) != len(objects):
        raise ValueError('link objects have colliding staged filenames')
    return objects, sources, commands


def build_rules(ninja, game, version, language, linker):
    version_define = f'VERSION_{version.upper()}=1'
    cpp_flags = [f'-D{version_define}']
    if language != 'english':
        cpp_flags += [f'-DLANGUAGE=LANGUAGE_{language.upper()}', f'-Iinclude/{version}/{language}']
    if version != 'us':
        cpp_flags.append(f'-Iinclude/{version}')
    base_flags = ' '.join([*cpp_flags, BASE_FLAGS])
    python = Path(sys.executable)
    if python.is_relative_to(Path.cwd()):
        python = python.relative_to(Path.cwd())
    ninja.variable('ninja_required_version', '1.10')
    ninja.variable('cross', CROSS)
    ninja.variable('python', shlex.quote(str(python)))
    ninja.variable('asflags', f'{AS_FLAGS} --defsym {version_define}')
    ninja.rule('ee_as', '${cross}as $asflags -o $out $in', description='AS $in')
    ninja.rule('mw_as', f'$python -m tools.buildtools.mw_as {WIBO} {MW_ASSEMBLER} $in $out', description='MW AS $in')
    ninja.rule('dvp_as', f'{DVP_ASSEMBLER} -o $out $in', description='DVP AS $in')
    ninja.rule('mwcc', f'$python -m tools.buildtools.mwcc {WIBO} $compiler $in -o $out -- {base_flags} $flags && $python -m tools.buildtools.elf_patcher $patch $out',
               description='MWCC $in', depfile='$first.d', deps='gcc')
    ninja.rule('mwcc_pch', f'$python -m tools.buildtools.mwcc --precompile {WIBO} $compiler $in -o $out -- {base_flags} $flags -lang c++',
               description='MWCC PCH $in', depfile='$out.d', deps='gcc')
    ninja.rule('ee_gcc', '$python -m tools.buildtools.ee_gcc --compiler $gcc --cpp $gcc_cpp --assembler $gcc_as '
                         '--assembler-cpu $gcc_as_cpu $source_dir $libgcc_layout --source $in --output $out -- $flags && $python -m tools.buildtools.elf_patcher $patch $out',
               description='EE GCC $in', depfile='$out.d', deps='gcc')
    ninja.rule('mwld', f'$python -m tools.buildtools.mwld --linker {linker} --wibo {WIBO} $in', description='MWLD $out')
    ninja.rule('sha1sum', 'sha1sum -c $in && touch $out', description='CHECK $in')

    # Keep original source and header paths in Ninja's dependency graph.
    inputs = [str(path) for folder in ('include', 'src') for path in sorted(Path(folder).rglob('*')) if path.is_file()]
    root = shlex.quote(game.get('source_root', ''))
    ninja.rule('prepare', f'$python -m tools.buildtools.mw_source {version} {root} $in && touch $out', description='Prepare MWCC input')
    ninja.build(PREPARED, 'prepare', inputs, implicit=['tools/buildtools/mw_source.py'])
    return cpp_flags


def configure(clean, linker_profile=None, version='us', language='english', disc=None):
    if version != 'pal' and language != 'english':
        raise SystemExit('Only PAL has separate language programs.')
    region = '' if version == 'us' else version
    subdirectory = '' if language == 'english' else language
    layout = read_layout(Path('config', region), language)
    game = layout['game']
    config = Path('config', region, subdirectory)
    iso = Path('iso', region, subdirectory)
    if linker_profile is None:
        linker_profile = 'january' if version == 'us' and Path(JANUARY_LINKER).is_file() else 'december'
    linker = {'january': JANUARY_LINKER, 'december': LINKER}[linker_profile]
    if not Path(linker).is_file():
        raise SystemExit(f'Missing {linker}. Run `python tools/setup.py` first.')
    print(f'Using {linker_profile} MWLD: {linker}')
    if disc:
        extract_disc(disc, config / 'iso.sha1', version, language)
    subprocess.run(['sha1sum', '-c', str(config / 'iso.sha1')], check=True)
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
    Path('build').mkdir(exist_ok=True)
    main_basename = game['main']
    targets_meta = {
        target: dict(basename=main_basename if target == 'main' else f'{target.upper()}.PRG',
                     section='main' if target == 'main' else f'{target}.prg')
        for target in layout['targets']
    }

    with open('build.ninja', 'w') as file:
        ninja = ninja_syntax.Writer(file)
        cpp_flags = build_rules(ninja, game, version, language, linker)

        basenames = [info['basename'] for info in targets_meta.values()]
        iso_inputs = [str(iso / name) for name in basenames]
        objects, sources, commands = build_objects(ninja, layout, cpp_flags, iso, iso_inputs)
        manifest = dict(objects=objects, version=version, bss_align=game.get('bss_align'), targets=targets_meta,
                        symbols=layout.get('symbols', {}), align=layout.get('align', {}), pads=layout.get('pads', []),
                        origin=game['origin'], gp_mode=game['gp_mode'], linker=linker)
        write_file('build/link.json', json.dumps(manifest, indent=1) + '\n')
        rom_outputs = [f'build/{name}.rom' for name in basenames]
        map_outputs = [f'build/{name}.map' for name in basenames]
        link_tools = [linker, WIBO, CROSS + 'objcopy', 'tools/buildtools/mwld.py', 'tools/setup.py', PATCHER]
        ninja.build(f'build/{main_basename}.elf', 'mwld', 'build/link.json',
                    implicit=[obj['path'] for obj in objects] + link_tools,
                    implicit_outputs=['build/link.lcf', f'build/{main_basename}.xMAP', *rom_outputs, *map_outputs])
        ninja.build('build/iso.ok', 'sha1sum', str(config / 'iso.sha1'), implicit=iso_inputs)
        ninja.build('build/rom.ok', 'sha1sum', str(config / 'rom.sha1'), implicit=rom_outputs)
        ninja.build('sources', 'phony', sources)
        ninja.default(['build/iso.ok', 'build/rom.ok'])
    write_file('compile_commands.json', json.dumps(commands, indent=2) + '\n')
    print(f'Configured {len(targets_meta)} images ({len(objects)} objects).')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version', default='us', type=str.lower, choices=VERSIONS, help='select the disc region (default: us)')
    parser.add_argument('--disc', type=Path, help='extract the five required files from this ISO using 7z')
    parser.add_argument('--clean', action='store_true', help='remove previous build and extracted assets')
    parser.add_argument('--linker-profile', choices=('january', 'december'),
                        help='select MWLD (default: December 2000, or January 2002 for US when installed)')
    parser.add_argument('--language', default='english', choices=LANGUAGES, help='select the programs to build (default: english)')
    args = parser.parse_args()
    configure(args.clean, args.linker_profile, args.version, args.language, args.disc)
