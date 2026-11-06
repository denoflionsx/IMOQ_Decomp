#!/usr/bin/env python3
"""Run MWCC with its compiler context and mwccgap assembly fallbacks."""
import argparse
import hashlib
from pathlib import Path
import subprocess
import sys
import tempfile

from elf_patcher import CROSS, fix, restore_alignment

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'mwccgap'))
from mwccgap import mwccgap


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True)
    parser.add_argument('--wibo', required=True)
    parser.add_argument('--context', default='')
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--raw', required=True, type=Path)
    parser.add_argument('--asm-output', type=Path, help='mwccgap object for a partially decompiled unit')
    parser.add_argument('flags', nargs=argparse.REMAINDER)
    args = parser.parse_args()
    args.source = args.source.resolve().relative_to(Path.cwd())
    if hashlib.sha256(Path(args.compiler).read_bytes()).hexdigest() != '488675890770ef9940a0db12ae2181e729bad55bccd8991e0d370754e4a021b8':
        parser.exit(1, 'MWCC 3.0.1 checksum mismatch; run tools/setup.py\n')
    flags = args.flags[1:] if args.flags[:1] == ['--'] else args.flags
    for output in (args.raw, args.output, args.asm_output):
        if output is not None:
            output.parent.mkdir(parents=True, exist_ok=True)
    if args.source.suffix.lower() == '.cpp':
        flags += ['-lang', 'c++']

    def compile_file(source):
        with tempfile.TemporaryDirectory(dir=args.raw.parent) as temporary:
            # Wibo 1.2.0 needs relative paths in checkouts containing spaces.
            directory = Path(temporary).relative_to(Path.cwd())
            source = source.resolve().relative_to(Path.cwd())
            sources = ([args.context] if args.context else []) + [str(source)]
            subprocess.run([args.wibo, args.compiler, *flags, '-o', str(directory), *sources],
                           env={'MWCIncludes': 'include'}, check=True)
            data = (directory / (source.stem + '.o')).read_bytes()
        if args.asm_output:
            args.asm_output.with_suffix('.raw.o').write_bytes(data)
        if source == args.source:
            args.raw.write_bytes(data)
            diagnostic = bytearray(data)
            fix(diagnostic)
            args.output.write_bytes(diagnostic)
        return data

    if args.asm_output:
        # Retain the context TU for both mwccgap compiler passes.
        class Compiler(mwccgap.Compiler):
            def compile_file(self, source):
                return compile_file(source)

        mwccgap.Compiler = Compiler
        mwccgap.process_c_file(args.source, args.asm_output, as_path=CROSS + 'as',
                              as_march='r5900', as_mabi='o64', as_flags=['-G0', '-no-pad-sections', '-mno-pdr', '-mno-branch-relocs'],
                              macro_inc_path=Path('include/macro.inc'))
        # The combined object stays native for MWLD apart from mwccgap's alignment encoding.
        data = bytearray(args.asm_output.read_bytes())
        restore_alignment(data, args.asm_output.with_suffix('.raw.o').read_bytes())
        args.asm_output.write_bytes(data)
        with args.source.open() as file:
            _, includes = mwccgap.Preprocessor().preprocess_c_file(file)
        dependencies = [str(path) for path, _ in includes]
    else:
        compile_file(args.source)
        dependencies = []
    dependencies += ['include/macro.inc', 'include/gte_macros.inc']
    Path(str(args.output) + '.d').write_text(str(args.output) + ': ' + ' '.join(dependencies) + '\n')


if __name__ == '__main__':
    main()
