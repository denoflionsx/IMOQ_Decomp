#!/usr/bin/env python3
"""Compile complete C units with the pinned EE GCC and GNU assembler."""
import argparse
import subprocess
import tempfile
from pathlib import Path

from tools.setup import GCC_TOOLCHAINS, file_matches
from .elf_patcher import CROSS


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True)
    parser.add_argument('--cpp', required=True)
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--raw', required=True, type=Path)
    parser.add_argument('flags', nargs=argparse.REMAINDER)
    args = parser.parse_args()
    profile = next((p for p in GCC_TOOLCHAINS.values() if p['compiler'] == args.compiler and p['cpp'] == args.cpp), None)
    if profile is None:
        parser.exit(1, 'Unknown EE GCC compiler/preprocessor pair\n')
    for path, expected in ((args.compiler, profile['compiler_hash']), (args.cpp, profile['cpp_hash'])):
        if not file_matches(Path(path), expected):
            parser.exit(1, 'EE GCC checksum mismatch; run tools/setup.py\n')
    flags = args.flags[1:] if args.flags[:1] == ['--'] else args.flags
    for output in (args.output, args.raw):
        output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=args.raw.parent) as temporary:
        directory = Path(temporary).relative_to(Path.cwd())
        preprocessed = directory / 'source.i'
        assembly = directory / 'source.s'
        cpp = [args.cpp, '-Iinclude']
        subprocess.run([*cpp, str(args.source), str(preprocessed)], check=True)
        subprocess.run([args.compiler, '-quiet', *flags, str(preprocessed), '-o', str(assembly)], check=True)
        subprocess.run([CROSS + 'as', '-EL', '-march=r5900', '-mabi=o64', '-G0', '-no-pad-sections',
                        '-mno-pdr', '-mno-branch-relocs', '-o', str(args.raw), str(assembly)], check=True)
        dependencies = subprocess.check_output([*cpp, '-MM', str(args.source)], text=True)
    args.output.write_bytes(args.raw.read_bytes())
    target = str(args.output).replace('$', '$$').replace('#', r'\#').replace(' ', r'\ ')
    Path(str(args.output) + '.d').write_text(target + ':' + dependencies.partition(':')[2])


if __name__ == '__main__':
    main()
