#!/usr/bin/env python3
"""Unpack the disc's game data into editable files and pack them back.

  unpack   iso/disc -> disc/   (editable tree; see docs/assets.md)
  pack     disc/ -> build/disc/  (identical to the retail files when nothing was edited)
  check    compare build/disc/ with config/disc.sha1
  image    build/disc/ and the built executables -> build/game.iso
  blender  CCS folders -> <folder>/blender/<file>.gltf for editing models in Blender; packing imports edits

Run from the repository root after tools/setup.py, with the full disc extracted to iso/disc/.
"""
import argparse
import hashlib
import shutil
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import archive
import iso
import stream

# Files the pipeline does not unpack yet; they are copied as they are.
PASSTHROUGH = ['SYSTEM.CNF', 'IOPRP243.IMG', 'OUTSIDE.BIN', 'DATA/ICON.BIN', 'DATA/SNDDATA.BIN', 'MODULES', 'PSS']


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
        stream.unpack(disc, elf, out, pool)
    archive.unpack_voice(disc, elf, out)
    copy_tree(disc, out, PASSTHROUGH)
    if Path('iso/game.iso').is_file():
        iso.unpack(Path('iso/game.iso'), out / 'iso')


def pack(src, out, depfile=None, tables=None):
    with ProcessPoolExecutor() as pool:
        archive.pack_data_bin(src, out, pool, tables)
        stream.pack(src, out, pool, tables)
    archive.pack_voice(src, out, tables)
    copy_tree(src, out, PASSTHROUGH)
    if depfile:
        # Folders are listed too, so a new file (such as a Blender export) triggers a pack.
        inputs = sorted(str(path).replace(' ', '\\ ') for path in [src, *src.rglob('*')])
        depfile.write_text(f'{depfile.with_suffix("")}: ' + ' '.join(inputs) + '\n')


# The overlays build as complete files; the executable builds as its main load image.
PROGRAMS = {'DATA/GCMN.PRG': 'build/GCMN.PRG.rom', 'DATA/DEMO.PRG': 'build/DEMO.PRG.rom',
            'DATA/DESKTOP.PRG': 'build/DESKTOP.PRG.rom', 'DATA/TOPPAGE.PRG': 'build/TOPPAGE.PRG.rom'}


def executable(retail, rom, output):
    """The retail ELF with its main section replaced by the built load image (symbols and debug data are kept)."""
    from elftools.elf.elffile import ELFFile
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
    executable(Path('iso/SLUS_202.67'), Path('build/SLUS_202.67.rom'), out / 'SLUS_202.67')
    sources = {**PROGRAMS}
    for entry in __import__('json').loads((src / 'iso' / 'layout.json').read_text())['files']:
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
    parser.add_argument('--elf', type=Path, default=Path('iso/SLUS_202.67'), help='retail executable (for tables)')
    parser.add_argument('--src', type=Path, default=Path('disc'), help='editable tree')
    parser.add_argument('--out', type=Path, default=Path('build/disc'))
    parser.add_argument('--sums', type=Path, default=Path('config/disc.sha1'))
    parser.add_argument('--image', type=Path, default=Path('build/game.iso'), help='with image: output path')
    parser.add_argument('--depfile', type=Path, help='with pack: write a Ninja depfile listing every input')
    parser.add_argument('--tables', type=Path, help='with pack: write the executable\'s DATA.BIN, voice, and stream tables under this include path')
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
