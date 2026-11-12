"""Rebuild the disc image from the retail layout and the built files.

The image is ISO 9660 with 2,048-byte sectors: the PlayStation system area, volume descriptors, path tables,
and directories come before the first file, and files follow contiguously in a fixed order. Unpacking keeps
everything outside the file data verbatim (iso/header.bin and iso/tail.bin) and records each file's directory
record in iso/layout.json. Packing writes the files in the same order, moving later files when one grows, and
patches their directory records and the volume size. The game opens files by path, so moved files still load.
"""
import json
import struct
from pathlib import Path
from jsonfmt import dumps

SECTOR = 2048


def sectors(size):
    return (size + SECTOR - 1) // SECTOR


def records(image, extent, size, path=''):
    """(path, record offset in the image, extent, size, is directory) for each entry below a directory."""
    data = image[extent * SECTOR:extent * SECTOR + size]
    position = 0
    while position < size:
        length = data[position]
        if length == 0:
            position = (position // SECTOR + 1) * SECTOR
            continue
        record = data[position:position + length]
        start, length_bytes, flags = struct.unpack_from('<I', record, 2)[0], struct.unpack_from('<I', record, 10)[0], record[25]
        name = record[33:33 + record[32]]
        if name not in (b'\0', b'\1'):
            name = name.decode('ascii').split(';')[0]
            yield f'{path}/{name}'.lstrip('/'), extent * SECTOR + position, start, length_bytes, bool(flags & 2)
            if flags & 2:
                yield from records(image, start, length_bytes, f'{path}/{name}')
        position += length


def unpack(image_path, out):
    with open(image_path, 'rb') as file:
        image = file.read()
    root = image[16 * SECTOR + 156:16 * SECTOR + 190]
    entries = list(records(image, struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0]))
    files = sorted((extent, path, record, size) for path, record, extent, size, directory in entries if not directory)
    first = files[0][0]
    end = files[-1][0] + sectors(files[-1][3])
    if any(record >= first * SECTOR for _, _, record, _ in files):
        raise ValueError('a directory lies after the first file')
    for (extent, path, _, size), following in zip(files, files[1:]):
        if extent + sectors(size) != following[0]:
            raise ValueError(f'{path}: files are not contiguous')
    out.mkdir(parents=True, exist_ok=True)
    (out / 'header.bin').write_bytes(image[:first * SECTOR])
    (out / 'tail.bin').write_bytes(image[end * SECTOR:])
    layout = [{'path': path, 'record': record} for _, path, record, _ in files]
    (out / 'layout.json').write_text(dumps({'files': layout}))


def pack(src, sources, output):
    """sources maps each disc path to the built file that replaces it."""
    header = bytearray((src / 'header.bin').read_bytes())
    tail = (src / 'tail.bin').read_bytes()
    layout = json.loads((src / 'layout.json').read_text())['files']
    extent = len(header) // SECTOR
    output.parent.mkdir(parents=True, exist_ok=True)
    with open(output, 'wb') as file:
        file.seek(len(header))
        for entry in layout:
            data = Path(sources[entry['path']]).read_bytes()
            record = entry['record']
            struct.pack_into('<I', header, record + 2, extent)
            struct.pack_into('>I', header, record + 6, extent)
            struct.pack_into('<I', header, record + 10, len(data))
            struct.pack_into('>I', header, record + 14, len(data))
            file.write(data + bytes(-len(data) % SECTOR))
            extent += sectors(len(data))
        file.write(tail)
        total = extent + len(tail) // SECTOR
        volume = 16 * SECTOR + 80
        struct.pack_into('<I', header, volume, total)
        struct.pack_into('>I', header, volume + 4, total)
        file.seek(0)
        file.write(header)
