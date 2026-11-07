#!/usr/bin/env python3
"""Unpack the disc's game data into editable files and pack them back.

  unpack   iso/disc (and iso/game.iso) -> disc/   editable tree; see docs/assets.md
  pack     disc/ -> build/disc/                    identical to the retail files when nothing was edited
  check    compare build/disc/ with config/disc.sha1
  image    build/disc/ and the built executables -> build/game.iso
  blender  CCS folders -> <folder>/blender/<file>.gltf for editing models; packing imports the edits

Run from the repository root after tools/setup.py, with the full disc extracted to iso/disc/. configure.py
runs pack, check, and image from Ninja when disc/ exists.
"""
import argparse
import hashlib
import json
import shutil
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from elftools.elf.elffile import ELFFile

import archive
import iso
import stream
import voice

# Files the pipeline does not unpack yet; they are copied as they are.
PASSTHROUGH = ['SYSTEM.CNF', 'IOPRP243.IMG', 'OUTSIDE.BIN', 'DATA/ICON.BIN', 'DATA/SNDDATA.BIN', 'MODULES', 'PSS']
RETAIL_IMAGE = Path('iso/game.iso')
RETAIL_EXECUTABLE = Path('iso/SLUS_202.67')
# The overlays build as complete files; the executable builds as its main load image.
PROGRAMS = {'DATA/GCMN.PRG': 'build/GCMN.PRG.rom', 'DATA/DEMO.PRG': 'build/DEMO.PRG.rom',
            'DATA/DESKTOP.PRG': 'build/DESKTOP.PRG.rom', 'DATA/TOPPAGE.PRG': 'build/TOPPAGE.PRG.rom'}


def copy_tree(source, destination, names):
    for name in names:
        path, target = source / name, destination / name
        if path.is_dir():
            shutil.copytree(path, target, dirs_exist_ok=True)
        else:
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(path, target)


def unpack(disc, elf, out):
    with ProcessPoolExecutor() as pool:
        archive.unpack_data_bin(disc, elf, out, pool)
        stream.unpack(disc, elf, out, pool)
    voice.unpack(disc, elf, out)
    copy_tree(disc, out, PASSTHROUGH)
    if RETAIL_IMAGE.is_file():
        iso.unpack(RETAIL_IMAGE, out / 'iso')


def pack(src, out, depfile=None, include=None):
    with ProcessPoolExecutor() as pool:
        archive.pack_data_bin(src, out, pool, include)
        stream.pack(src, out, pool, include)
    voice.pack(src, out, include)
    copy_tree(src, out, PASSTHROUGH)
    if depfile:
        # Folders are listed too, so a new file (such as a Blender export) triggers a pack.
        inputs = sorted(str(path).replace(' ', '\\ ') for path in [src, *src.rglob('*')])
        depfile.write_text(f'{depfile.with_suffix("")}: ' + ' '.join(inputs) + '\n')


def splice_executable(retail, rom, output):
    """The retail ELF with its main section replaced by the built load image (symbols and debug data are kept)."""
    data = bytearray(retail.read_bytes())
    with open(retail, 'rb') as file:
        section = ELFFile(file).get_section_by_name('main')
        offset, size = section['sh_offset'], section['sh_size']
    image = rom.read_bytes()
    if len(image) != size:
        raise ValueError(f'{rom}: {len(image):#x} bytes; the retail main section holds {size:#x}')
    data[offset:offset + size] = image
    output.write_bytes(data)


def image(src, out, output):
    splice_executable(RETAIL_EXECUTABLE, Path('build/SLUS_202.67.rom'), out / 'SLUS_202.67')
    sources = dict(PROGRAMS)
    for entry in json.loads((src / 'iso' / 'layout.json').read_text())['files']:
        sources.setdefault(entry['path'], out / entry['path'])
    iso.pack(src / 'iso', sources, output)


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
    parser.add_argument('command', choices=('unpack', 'pack', 'check', 'image', 'blender'))
    parser.add_argument('folders', nargs='*', type=Path, help='with blender: CCS folders under disc/')
    parser.add_argument('--disc', type=Path, default=Path('iso/disc'), help='extracted retail disc')
    parser.add_argument('--elf', type=Path, default=RETAIL_EXECUTABLE, help='retail executable, for its tables')
    parser.add_argument('--src', type=Path, default=Path('disc'), help='editable tree')
    parser.add_argument('--out', type=Path, default=Path('build/disc'))
    parser.add_argument('--sums', type=Path, default=Path('config/disc.sha1'))
    parser.add_argument('--image', type=Path, default=Path('build/game.iso'), help='with image: output path')
    parser.add_argument('--depfile', type=Path, help='with pack: write a Ninja depfile listing every input')
    parser.add_argument('--tables', type=Path, help='with pack: write the regenerated executable tables under this include path')
    args = parser.parse_args()
    if args.command == 'unpack':
        unpack(args.disc, args.elf, args.src)
    elif args.command == 'pack':
        pack(args.src, args.out, args.depfile, args.tables)
    elif args.command == 'blender':
        import gltf
        for folder in args.folders:
            print(f'{folder}: {gltf.export(folder)} meshes -> {folder / "blender"}')
    elif args.command == 'image':
        image(args.src, args.out, args.image)
    else:
        check(args.out, args.sums)


if __name__ == '__main__':
    main()
