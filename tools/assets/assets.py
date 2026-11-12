#!/usr/bin/env python3
"""Unpack the disc's game data into editable files and pack them back.

  unpack   iso/disc (and iso/game.iso) -> disc/   editable tree; see docs/assets.md
  pack     disc/ -> build/disc/                    identical to the retail files when nothing was edited
  check    compare build/disc/ with config/disc.sha1
  image    build/disc/ and compiled executables (build/ by default) -> build/game.iso
  blender  CCS folders (all under disc/ by default) -> <folder>/blender/<file>.gltf; packing imports the edits

Run from the repository root after tools/setup.py, with the full disc extracted to iso/disc/. The executables
are code: pack --tables writes the regenerated tables they include (pass include to update the source), and
pack --fonts the font sheets they link; compile them as usual, then build the image from the compiled files.
"""
import argparse
import hashlib
import json
import shutil
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from elftools.elf.elffile import ELFFile

import archive
import font
import iso
import item_tables
import sound
import stream
import text
import voice

# Files the pipeline does not unpack yet; they are copied as they are.
PASSTHROUGH = ['SYSTEM.CNF', 'IOPRP243.IMG', 'OUTSIDE.BIN', 'DATA/ICON.BIN', 'MODULES', 'PSS']
RETAIL_IMAGE = Path('iso/game.iso')
RETAIL_EXECUTABLE = Path('iso/SLUS_202.67')
# Compiled files the image takes from --programs: the overlays as complete files, and the executable's ELF.
PROGRAMS = {'DATA/GCMN.PRG': 'GCMN.PRG.rom', 'DATA/DEMO.PRG': 'DEMO.PRG.rom',
            'DATA/DESKTOP.PRG': 'DESKTOP.PRG.rom', 'DATA/TOPPAGE.PRG': 'TOPPAGE.PRG.rom'}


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
        sound.unpack(disc, elf, out, pool)
    voice.unpack(disc, elf, out)
    text.unpack(disc, elf, out)
    item_tables.unpack(disc, elf, out)
    font.unpack(disc, elf, out)
    copy_tree(disc, out, PASSTHROUGH)
    if RETAIL_IMAGE.is_file():
        iso.unpack(RETAIL_IMAGE, out / 'iso')


def pack(src, out, include=None, fonts=None):
    """Pack src into out; with include, also write the executables' regenerated tables there, and with fonts
    their font sheets."""
    with ProcessPoolExecutor() as pool:
        archive.pack_data_bin(src, out, pool, include)
        stream.pack(src, out, pool, include)
        sound.pack(src, out, pool, include)
    voice.pack(src, out, include)
    if include:
        text.pack(src, include)
        item_tables.pack(src, include)
        font.pack_spacing(src, include)
    if fonts:
        font.pack_sheets(src, fonts)
    copy_tree(src, out, PASSTHROUGH)


def executable(retail, linked, output):
    """The executable for the image. When the main load image keeps its retail size, it replaces the retail ELF's
    main section, so symbols and debug data are kept and an unedited build matches the retail file. Otherwise
    (edited text changes its size) the linker's own ELF is used, provided main still ends before the overlays."""
    with open(retail, 'rb') as file:
        section = ELFFile(file).get_section_by_name('main')
        offset, size = section['sh_offset'], section['sh_size']
    with open(linked, 'rb') as file:
        elf = ELFFile(file)
        image = elf.get_section_by_name('main').data()
        segments = [(s['p_vaddr'], s['p_vaddr'] + s['p_memsz']) for s in elf.iter_segments() if s['p_type'] == 'PT_LOAD']
        heap = elf.get_section_by_name('.symtab').get_symbol_by_name('_end')[0]['st_value']
    overlays = segments[1][0]
    if segments[0][1] > overlays:
        raise ValueError(f'{linked}: main ends at {segments[0][1]:#x}, {segments[0][1] - overlays:#x} bytes into the overlays '
                         f'at {overlays:#x}; shorten the edited text')
    for start, end in segments[1:]:
        # The heap starts at _end, after GCMN; the other overlays must still end before it.
        if end > heap:
            raise ValueError(f'{linked}: an overlay ends at {end:#x}, {end - heap:#x} bytes past the heap at {heap:#x}; '
                             'shorten the edited text')
    if len(image) == size:
        data = bytearray(retail.read_bytes())
        data[offset:offset + size] = image
        output.write_bytes(data)
    else:
        shutil.copyfile(linked, output)


def image(src, out, output, programs):
    executable(RETAIL_EXECUTABLE, programs / 'SLUS_202.67.elf', out / 'SLUS_202.67')
    sources = {path: programs / name for path, name in PROGRAMS.items()}
    for entry in json.loads((src / 'iso' / 'layout.json').read_text())['files']:
        sources.setdefault(entry['path'], out / entry['path'])
    iso.pack(src / 'iso', sources, output)


def differing(out, sums):
    """The files under out whose contents differ from the retail checksums."""
    changed = []
    for line in sums.read_text().splitlines():
        digest, name = line.split(maxsplit=1)
        path = out / name
        if not path.is_file() or hashlib.sha1(path.read_bytes()).hexdigest() != digest:
            changed.append(name)
    return changed


def check(out, sums):
    changed = differing(out, sums)
    for line in sums.read_text().splitlines():
        name = line.split(maxsplit=1)[1]
        print(f'{name}: {"FAILED" if name in changed else "OK"}')
    raise SystemExit(1 if changed else 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('command', choices=('unpack', 'pack', 'check', 'image', 'blender'))
    parser.add_argument('folders', nargs='*', type=Path, help='with blender: CCS folders under disc/ (default: all of them)')
    parser.add_argument('--disc', type=Path, default=Path('iso/disc'), help='extracted retail disc')
    parser.add_argument('--elf', type=Path, default=RETAIL_EXECUTABLE, help='retail executable, for its tables')
    parser.add_argument('--src', type=Path, default=Path('disc'), help='editable tree')
    parser.add_argument('--out', type=Path, default=Path('build/disc'))
    parser.add_argument('--sums', type=Path, default=Path('config/disc.sha1'))
    parser.add_argument('--image', type=Path, default=Path('build/game.iso'), help='with image: output path')
    parser.add_argument('--tables', type=Path, help='with pack: write the tables the executables include under this '
                                                    'include path (include updates the source)')
    parser.add_argument('--fonts', type=Path, help='with pack: write the font sheets the executable links to this directory')
    parser.add_argument('--programs', type=Path, default=Path('build'),
                        help='with image: directory of the compiled SLUS_202.67.elf and overlay .rom files')
    args = parser.parse_args()
    if args.command == 'unpack':
        unpack(args.disc, args.elf, args.src)
    elif args.command == 'pack':
        pack(args.src, args.out, args.tables, args.fonts)
    elif args.command == 'blender':
        import gltf
        # With no folders, export every CCS folder under the editable tree.
        folders = args.folders or sorted(path.parent for path in args.src.rglob('ccs.json'))
        for folder in folders:
            print(f'{folder}: {gltf.export(folder)} meshes -> {folder / "blender"}')
    elif args.command == 'image':
        image(args.src, args.out, args.image, args.programs)
    else:
        check(args.out, args.sums)


if __name__ == '__main__':
    main()
