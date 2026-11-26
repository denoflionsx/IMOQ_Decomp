#!/usr/bin/env python3
"""Compile a C/C++ unit with MWCC under Wibo."""
import argparse
import tempfile
from pathlib import Path

from tools.setup import MWCC_TOOLCHAINS, compiler_matches
from .mwcc_run import run as run_mwcc, write_depfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True)
    parser.add_argument('--wibo', required=True)
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('flags', nargs=argparse.REMAINDER)
    args = parser.parse_args()
    source = args.source.resolve().relative_to(Path.cwd())
    profile = next((p for p in MWCC_TOOLCHAINS.values()
                    if args.compiler in (p['compiler'], p.get('recomp'), p.get('patched'))), None)
    if profile is None or not compiler_matches(Path(args.compiler), profile):
        parser.exit(1, 'MWCC checksum mismatch; run tools/setup.py\n')
    flags = args.flags[1:] if args.flags[:1] == ['--'] else args.flags
    if source.suffix.lower() == '.cpp':
        flags += ['-lang', 'c++']
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=args.output.parent) as temporary:
        directory = Path(temporary).relative_to(Path.cwd())
        dependencies = run_mwcc([args.wibo, args.compiler, *flags, '-MD', '-o', str(directory), str(source)],
                                directory / (source.stem + '.d'))
        args.output.write_bytes((directory / (source.stem + '.o')).read_bytes())
    write_depfile(args.output, dependencies | {source})


if __name__ == '__main__':
    main()
