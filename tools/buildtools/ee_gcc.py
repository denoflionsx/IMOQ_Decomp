#!/usr/bin/env python3
"""Compile C, or preprocess `.S`, with the pinned EE GCC and assembler."""
import argparse
import os
import shlex
import subprocess
import tempfile
from pathlib import Path

from tools.setup import GCC_TOOLCHAINS, file_matches
from .elf_patcher import fix
from .mwcc_run import write_depfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True)
    parser.add_argument('--cpp', required=True)
    parser.add_argument('--assembler', required=True)
    parser.add_argument('--assembler-cpu', choices=('4000', '5900'), default='5900')
    layout = parser.add_mutually_exclusive_group()
    layout.add_argument('--libgcc-layout', choices=('fp', 'dp'))
    layout.add_argument('--newlib-layout', action='store_true', help='assemble under the source path recorded in newlib')
    layout.add_argument('--source-directory', action='store_true', help='compile under the basename recorded in the SDK object')
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--raw', required=True, type=Path)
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
        path, expected = selected[tool], selected[tool + '_hash']
        if not file_matches(Path(path), expected):
            parser.exit(1, 'EE GCC checksum mismatch; run tools/setup.py\n')
    for selected in (profile, assembler_profile):
        for path, expected in selected.get('support_hashes', {}).items():
            if not file_matches(Path(selected['root'], path), expected):
                parser.exit(1, 'EE GCC runtime checksum mismatch; run tools/setup.py\n')
    flags = args.flags[1:] if args.flags[:1] == ['--'] else args.flags
    for output in (args.output, args.raw):
        output.parent.mkdir(parents=True, exist_ok=True)
    libgcc_flags = flags.copy()
    cpp_flags = ['-D' + define for define in profile['cpp_defines']]
    cpp_flags.extend(flag for flag in flags if flag.startswith('-D'))
    flags = [flag for flag in flags if not flag.startswith('-D')]
    rebased_inputs = None
    with tempfile.TemporaryDirectory(dir=args.raw.parent) as temporary:
        directory = Path(temporary).relative_to(Path.cwd())
        depfile = directory / 'source.d'
        assembly = directory / 'source.s'
        raw = directory / 'source.o'
        if args.libgcc_layout:
            from .ee_libgcc import compile_module
            original = compile_module(args.source, args.compiler, args.assembler, libgcc_flags, directory, args.libgcc_layout)
            dependencies = 'source.o: ' + str(args.source) + ' ' + str(args.source.with_name('fp-bit.h')) + '\n'
        else:
            working_directory = args.source.parent if args.source_directory else Path('.')
            source = args.source.name if args.source_directory else args.source
            if args.newlib_layout:
                layout_root = directory.resolve() / 'newlib'
                source_directory = layout_root / 'src/newlib/libc/machine/r5900'
                source_directory.parent.mkdir(parents=True)
                source_directory.symlink_to(args.source.parent.resolve(), target_is_directory=True)
                working_directory = layout_root / 'build/ee/newlib/libc/machine/r5900'
                working_directory.mkdir(parents=True)
                source = Path(os.path.relpath(source_directory / args.source.name, working_directory))
            cpp_flags.extend(('-DM2CTX', '-I' + os.path.relpath('include', working_directory)))
            if args.source.suffix == '.S':
                frontend = [Path(args.cpp).resolve(), '-lang-asm', *cpp_flags]
                output_option = []
            else:
                # The period GCC driver passes C source directly to cc1, which records its name in .mdebug.
                frontend = [Path(args.compiler).resolve(), '-quiet', *cpp_flags, *flags]
                output_option = ['-o']
            # This CPP omits project headers included through angle brackets from -MMD.
            dependency_flag = '-MD' if args.newlib_layout else '-MMD'
            subprocess.run([*frontend, dependency_flag, depfile.resolve(), source, *output_option, assembly.resolve()],
                           cwd=working_directory, check=True)
            dependencies = depfile.read_text()
            assembler_flags = ['-g'] if '-g' in flags else []
            subprocess.run([args.assembler, '-EL', '-mcpu=' + args.assembler_cpu, '-mips3', '-G0', '-mabi=eabi', *assembler_flags,
                            '-o', str(raw), str(assembly)], check=True)
            original = raw.read_bytes()
            if args.source_directory or args.newlib_layout:
                # Rebase CPP's prerequisites while the original-layout symlink still exists.
                inputs = shlex.split(dependencies.partition(':')[2].replace('\\\n', ' '))
                if args.newlib_layout:
                    rebased_inputs = {Path(os.path.relpath((working_directory / path).resolve())) for path in inputs}
                else:
                    rebased_inputs = {Path(os.path.normpath(working_directory / path)) for path in inputs}
    # Raw keeps the vendor ABI flags; the output is normalized for GNU tools.
    normalized = bytearray(original)
    fix(normalized)
    args.raw.write_bytes(original)
    args.output.write_bytes(normalized)
    if rebased_inputs is not None:
        write_depfile(args.output, rebased_inputs)
    else:
        target = str(args.output).replace('$', '$$').replace('#', r'\#').replace(' ', r'\ ')
        Path(str(args.output) + '.d').write_text(target + ':' + dependencies.partition(':')[2])


if __name__ == '__main__':
    main()
