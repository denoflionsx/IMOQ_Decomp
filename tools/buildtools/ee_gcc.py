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
    parser.add_argument('--libgcc-layout', choices=('fp', 'dp'))
    parser.add_argument('--source-directory', action='store_true', help='compile under the basename recorded in the SDK object')
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--raw', required=True, type=Path)
    parser.add_argument('flags', nargs=argparse.REMAINDER)
    args = parser.parse_args()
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
    working_directory = args.source.parent if args.source_directory else Path('.')
    source = args.source.name if args.source_directory else args.source
    cpp_flags.extend(('-DM2CTX', '-I' + os.path.relpath('include', working_directory)))
    flags = [flag for flag in flags if not flag.startswith('-D')]
    if args.source.suffix == '.S':
        frontend = [Path(args.cpp).resolve(), '-lang-asm', *cpp_flags]
        output_option = []
    else:
        # The period GCC driver passes C source directly to cc1, which records its name in .mdebug.
        frontend = [Path(args.compiler).resolve(), '-quiet', *cpp_flags, *flags]
        output_option = ['-o']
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
            subprocess.run([*frontend, '-MMD', depfile.resolve(), source, *output_option, assembly.resolve()],
                           cwd=working_directory, check=True)
            dependencies = depfile.read_text()
            assembler_flags = ['-g'] if '-g' in flags else []
            subprocess.run([args.assembler, '-EL', '-mcpu=' + args.assembler_cpu, '-mips3', '-G0', '-mabi=eabi', *assembler_flags,
                            '-o', str(raw), str(assembly)], check=True)
            original = raw.read_bytes()
    # Raw keeps the vendor ABI flags; the output is normalized for GNU tools.
    normalized = bytearray(original)
    fix(normalized)
    args.raw.write_bytes(original)
    args.output.write_bytes(normalized)
    if args.source_directory:
        # GCC writes prerequisites relative to its working directory. Ninja runs from the project root.
        inputs = shlex.split(dependencies.partition(':')[2].replace('\\\n', ' '))
        write_depfile(args.output, {Path(os.path.normpath(working_directory / path)) for path in inputs})
    else:
        target = str(args.output).replace('$', '$$').replace('#', r'\#').replace(' ', r'\ ')
        Path(str(args.output) + '.d').write_text(target + ':' + dependencies.partition(':')[2])


if __name__ == '__main__':
    main()
