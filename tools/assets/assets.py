#!/usr/bin/env python3
"""Unpack the disc's game data into editable files and pack them back.

  unpack   iso/disc -> disc/   (editable tree; see docs/assets.md)
  pack     disc/ -> build/disc/  (identical to the retail files when nothing was edited)
  check    compare build/disc/ with config/disc.sha1

Run from the repository root after tools/setup.py, with the full disc extracted to iso/disc/.
"""
import argparse
import hashlib
import shutil
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import archive

# Files the pipeline does not unpack yet; they are copied as they are.
PASSTHROUGH = ['SYSTEM.CNF', 'IOPRP243.IMG', 'OUTSIDE.BIN', 'DATA/ICON.BIN', 'DATA/SNDDATA.BIN', 'MODULES', 'PSS', 'STREAM']


def copy_tree(source, destination, names):
    for name in names:
        path = source / name
        target = destination / name
        if path.is_dir():
            shutil.copytree(path, target, dirs_exist_ok=True)
        else:
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(path, target)


def unpack(disc, elf, out):
    with ProcessPoolExecutor() as pool:
        archive.unpack_data_bin(disc, elf, out, pool)
    archive.unpack_voice(disc, elf, out)
    copy_tree(disc, out, PASSTHROUGH)


def pack(src, out, depfile=None, tables=None):
    with ProcessPoolExecutor() as pool:
        archive.pack_data_bin(src, out, pool, tables)
    archive.pack_voice(src, out, tables)
    copy_tree(src, out, PASSTHROUGH)
    if depfile:
        inputs = sorted(str(path).replace(' ', '\\ ') for path in src.rglob('*') if path.is_file())
        depfile.write_text(f'{depfile.with_suffix("")}: ' + ' '.join(inputs) + '\n')


def check(out, sums):
    failed = 0
    for line in sums.read_text().splitlines():
        digest, name = line.split(maxsplit=1)
        path = out / name
        ok = path.is_file() and hashlib.sha1(path.read_bytes()).hexdigest() == digest
        failed += not ok
        print(f'{name}: {"OK" if ok else "FAILED"}')
    raise SystemExit(1 if failed else 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('command', choices=('unpack', 'pack', 'check'))
    parser.add_argument('--disc', type=Path, default=Path('iso/disc'), help='extracted retail disc')
    parser.add_argument('--elf', type=Path, default=Path('iso/SLUS_202.67'), help='retail executable (for tables)')
    parser.add_argument('--src', type=Path, default=Path('disc'), help='editable tree')
    parser.add_argument('--out', type=Path, default=Path('build/disc'))
    parser.add_argument('--sums', type=Path, default=Path('config/disc.sha1'))
    parser.add_argument('--depfile', type=Path, help='with pack: write a Ninja depfile listing every input')
    parser.add_argument('--tables', type=Path, help='with pack: write the executable\'s DATA.BIN tables under this include path')
    args = parser.parse_args()
    if args.command == 'unpack':
        unpack(args.disc, args.elf, args.src)
    elif args.command == 'pack':
        pack(args.src, args.out, args.depfile, args.tables)
    else:
        check(args.out, args.sums)


if __name__ == '__main__':
    main()
