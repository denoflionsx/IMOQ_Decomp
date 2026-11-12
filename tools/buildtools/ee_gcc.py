#!/usr/bin/env python3
"""Compile C units, or preprocess `.S` assembly units, with the pinned EE GCC and GNU assembler."""
import argparse
import subprocess
import tempfile
from pathlib import Path

from tools.setup import GCC_TOOLCHAINS, file_matches
from .elf_patcher import fix


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True)
    parser.add_argument('--cpp', required=True)
    parser.add_argument('--assembler', required=True)
    parser.add_argument('--assembler-cpu', choices=('4000', '5900'), default='5900')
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
    cpp_flags = [flag for flag in flags if flag.startswith('-D')]
    flags = [flag for flag in flags if not flag.startswith('-D')]
    assembly_source = args.source.suffix == '.S'
    cpp = [args.cpp, *(['-lang-asm'] if assembly_source else []), *('-D' + define for define in profile['cpp_defines']),
           *cpp_flags, '-DM2CTX', '-Iinclude']
    dependencies = subprocess.check_output([*cpp, '-MM', str(args.source)], text=True)
    with tempfile.TemporaryDirectory(dir=args.raw.parent) as temporary:
        directory = Path(temporary).relative_to(Path.cwd())
        preprocessed = directory / 'source.i'
        assembly = directory / 'source.s'
        raw = directory / 'source.o'
        if assembly_source:
            subprocess.run([*cpp, str(args.source), str(assembly)], check=True)
        else:
            subprocess.run([*cpp, str(args.source), str(preprocessed)], check=True)
            subprocess.run([args.compiler, '-quiet', *flags, str(preprocessed), '-o', str(assembly)], check=True)
        assembler_flags = ['-g'] if '-g' in flags else []
        subprocess.run([args.assembler, '-EL', '-mcpu=' + args.assembler_cpu, '-mips3', '-G0', *assembler_flags,
                        '-o', str(raw), str(assembly)], check=True)
        original = raw.read_bytes()
    # The raw object keeps the vendor ABI flags; the comparison and link copy is normalized for GNU tools.
    normalized = bytearray(original)
    fix(normalized)
    args.raw.write_bytes(original)
    args.output.write_bytes(normalized)
    target = str(args.output).replace('$', '$$').replace('#', r'\#').replace(' ', r'\ ')
    Path(str(args.output) + '.d').write_text(target + ':' + dependencies.partition(':')[2])


if __name__ == '__main__':
    main()
