"""Gzip members and DATA/DATA.BIN.

Every compressed file on the disc is a gzip member that records its file name and time. GNU gzip 1.2.4 at
level 6 reproduces all of them (gzip 1.14 differs in the final bytes of some), so packing compresses with the
copy tools/setup.py builds and restores each member's original header fields.

DATA.BIN holds 19 categories of gzip CCS files, each file and category sector aligned and zero padded, laid out
in the order of the executable's FILEDATA tables. DATA/DATA.BIN.json keeps the categories, their files, and
each member's gzip header; packing regenerates datatbl_files.inc and datatbl_offsets.inc from the new layout.
"""
import json
import struct
import subprocess
import zlib
from pathlib import Path

import ccs
from executable import data_tables, write_include
from jsonfmt import dumps

GZIP = Path('tools/bin/gzip-1.2.4')
SECTOR = 2048


def gunzip(member):
    """(payload, header fields) of a gzip member with a stored file name, as on the disc."""
    flags, mtime, xfl, os_ = member[3], struct.unpack_from('<I', member, 4)[0], member[8], member[9]
    if member[:3] != b'\x1f\x8b\x08' or flags != 8:
        raise ValueError('unexpected gzip header')
    end = member.index(b'\0', 10)
    payload = zlib.decompress(member[end + 1:], -15)
    return payload, {'name': member[10:end].decode('latin1'), 'mtime': mtime, 'xfl': xfl, 'os': os_}


def gzip(payload, header):
    """Compress as the disc does: GNU gzip 1.2.4 -6, with the member's original name and time."""
    deflated = subprocess.run([str(GZIP), '-c', '-n', '-6'], input=payload, capture_output=True, check=True).stdout[10:-8]
    return (b'\x1f\x8b\x08\x08' + struct.pack('<I', header['mtime']) + bytes([header['xfl'], header['os']])
            + header['name'].encode('latin1') + b'\0' + deflated + struct.pack('<II', zlib.crc32(payload), len(payload)))


def pad(data, fill=0):
    return data + bytes([fill]) * (-len(data) % SECTOR)


def unpack_member(args):
    """Decompress a member into a CCS folder, or into <path>.bin when it is not a CCS file."""
    member, directory = args
    payload, header = gunzip(member)
    if payload[:4] == bytes.fromhex('0100cccc'):
        ccs.unpack(payload, directory)
    else:
        directory.parent.mkdir(parents=True, exist_ok=True)
        directory.with_suffix(directory.suffix + '.bin').write_bytes(payload)
    return header


def pack_member(args):
    directory, header = args
    if directory.is_dir():
        if (directory / 'blender').is_dir():
            import gltf
            for path in gltf.import_(directory):
                print(f'{directory / path}: rebuilt from Blender')
        payload = ccs.pack(directory)
    else:
        payload = directory.with_suffix(directory.suffix + '.bin').read_bytes()
    return gzip(payload, header)


def unpack_data_bin(disc, elf_path, out, pool):
    archive = (disc / 'DATA' / 'DATA.BIN').read_bytes()
    root = out / 'DATA' / 'DATA.BIN'
    categories, jobs = [], []
    for category, base, entries in data_tables(elf_path):
        files = []
        for name, offset, size, _ in entries:
            files.append({'name': name})
            jobs.append((archive[base + offset:base + offset + size], root / category / name))
        categories.append({'name': category, 'files': files})
    headers = iter(pool.map(unpack_member, jobs, chunksize=4))
    for category in categories:
        for entry in category['files']:
            entry['gzip'] = next(headers)
    (out / 'DATA' / 'DATA.BIN.json').write_text(dumps({'categories': categories}))


def pack_data_bin(src, out, pool, include=None):
    manifest = json.loads((src / 'DATA' / 'DATA.BIN.json').read_text())
    root = src / 'DATA' / 'DATA.BIN'
    jobs = [(root / category['name'] / entry['name'], entry['gzip'])
            for category in manifest['categories'] for entry in category['files']]
    path = out / 'DATA' / 'DATA.BIN'
    path.parent.mkdir(parents=True, exist_ok=True)
    layout, position = [], 0
    members = pool.map(pack_member, jobs, chunksize=4)
    with open(path, 'wb') as file:
        for category in manifest['categories']:
            start, files = position, []
            for entry in category['files']:
                member = next(members)
                files.append((entry['name'], position - start, len(member), struct.unpack_from('<I', member, len(member) - 4)[0]))
                member = pad(member)
                file.write(member)
                position += len(member)
            layout.append((category['name'], start, files))
    if include:
        write_tables(layout, include)


def write_tables(layout, include):
    """datatbl_files.inc and datatbl_offsets.inc in the format of their retail copies in include/source/."""
    lines = ['// DATA.BIN file tables: name, byte offset in the category, compressed size, and decompressed size.',
             '// Each table ends with an empty entry. tools/assets/assets.py regenerates this file from disc/.', '']
    for name, _, files in layout:
        lines.append(f'FILEDATA {name}CCSTbl[{len(files) + 1}] = {{')
        for file_name, offset, size, length in files:
            if len(file_name) > 31:
                raise ValueError(f'{file_name}: DATA.BIN names hold at most 31 characters')
            lines.append(f'    {{ "{file_name}", 0x{offset:X}, {size}, {length} }},')
        lines += ['    { "", 0x0, 0, 0 },', '};', '']
    write_include(include / 'source' / 'datatbl_files.inc', lines)
    offsets = [start for _, start, _ in layout] + [0]
    rows = [', '.join(f'0x{o:08X}' for o in offsets[i:i + 10]) for i in (0, 10)]
    write_include(include / 'source' / 'datatbl_offsets.inc',
                  ['// Byte offset of each category in DATA.BIN; tools/assets/assets.py regenerates this file from disc/.',
                   ',\n'.join(rows) + ','])
