#!/usr/bin/env python3
"""Build C and preprocessed assembly with the pinned EE toolchain."""
import argparse
import os
import shlex
import subprocess
import tempfile
from pathlib import Path

from tools.setup import GCC_TOOLCHAINS, file_matches
from .elf_patcher import fix
from .mwcc import write_depfile


def compile_source(args, flags, profile, directory):
    if args.newlib_layout:
        root = directory.resolve() / 'newlib'
        sources = root / 'src/newlib/libc/machine/r5900'
        sources.parent.mkdir(parents=True)
        sources.symlink_to(args.source.parent.resolve(), target_is_directory=True)
        cwd = root / 'build/ee/newlib/libc/machine/r5900'
        cwd.mkdir(parents=True)
        source = os.path.relpath(sources / args.source.name, cwd)
    elif args.source_directory:
        cwd, source = args.source.parent, args.source.name
    else:
        cwd, source = Path('.'), args.source

    depfile = directory / 'source.d'
    assembly = directory / 'source.s'
    obj = directory / 'source.o'
    cpp_flags = ['-D' + define for define in profile['cpp_defines']]
    cpp_flags.extend(flag for flag in flags if flag.startswith('-D'))
    cpp_flags.append('-I' + os.path.relpath('include', cwd))
    if args.source.suffix == '.S':
        frontend = [Path(args.cpp).resolve(), '-lang-asm', *cpp_flags]
        output = []
    else:
        frontend = [Path(args.compiler).resolve(), '-quiet', *cpp_flags]
        frontend.extend(flag for flag in flags if not flag.startswith('-D'))
        output = ['-o']
    dependency_flag = '-MD' if args.newlib_layout else '-MMD'
    subprocess.run([*frontend, dependency_flag, depfile.resolve(), source, *output, assembly.resolve()], cwd=cwd, check=True)
    debug = ['-g'] if '-g' in flags else []
    subprocess.run([args.assembler, '-EL', '-mcpu=' + args.assembler_cpu, '-mips3', '-G0', '-mabi=eabi', *debug,
                    '-o', obj, assembly], check=True)

    inputs = shlex.split(depfile.read_text().partition(':')[2].replace('\\\n', ' '))
    if args.newlib_layout:
        dependencies = {Path(os.path.relpath((cwd / path).resolve())) for path in inputs}
    else:
        dependencies = {Path(os.path.normpath(cwd / path)) for path in inputs}
    return obj.read_bytes(), dependencies


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True)
    parser.add_argument('--cpp', required=True)
    parser.add_argument('--assembler', required=True)
    parser.add_argument('--assembler-cpu', choices=('4000', '5900'), default='5900')
    layout = parser.add_mutually_exclusive_group()
    layout.add_argument('--libgcc-layout', choices=('fp', 'dp', 'integer'))
    layout.add_argument('--newlib-layout', action='store_true')
    layout.add_argument('--source-directory', action='store_true')
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('flags', nargs=argparse.REMAINDER)
    args = parser.parse_args()
    if args.newlib_layout and args.source.suffix != '.S':
        parser.error('--newlib-layout requires preprocessed assembly')
    profile = next((p for p in GCC_TOOLCHAINS.values() if p['compiler'] == args.compiler and p['cpp'] == args.cpp), None)
    assembler_profile = next((p for p in GCC_TOOLCHAINS.values() if p['assembler'] == args.assembler), None)
    if profile is None or assembler_profile is None:
        parser.exit(1, 'Unknown EE GCC toolchain\n')
    for tool in ('compiler', 'cpp', 'assembler'):
        selected = assembler_profile if tool == 'assembler' else profile
        if not file_matches(Path(selected[tool]), selected[tool + '_hash']):
            parser.exit(1, 'EE GCC checksum mismatch; run tools/setup.py\n')
    for selected in (profile, assembler_profile):
        for path, expected in selected.get('support_hashes', {}).items():
            if not file_matches(Path(selected['root'], path), expected):
                parser.exit(1, 'EE GCC runtime checksum mismatch; run tools/setup.py\n')
    flags = args.flags[1:] if args.flags[:1] == ['--'] else args.flags
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=args.output.parent.resolve()) as temporary:
        directory = Path(temporary).relative_to(Path.cwd())
        if args.libgcc_layout:
            from .ee_libgcc import compile_module
            original, dependencies = compile_module(args.source, args.compiler, args.assembler, flags, directory, args.libgcc_layout)
        else:
            original, dependencies = compile_source(args, flags, profile, directory)
    normalized = bytearray(original)
    fix(normalized)
    args.output.write_bytes(normalized)
    write_depfile(args.output, dependencies)


if __name__ == '__main__':
    main()
