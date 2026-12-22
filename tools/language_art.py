"""Collect textures, palettes and label geometry from regional discs."""
import csv
import gzip
import hashlib
import itertools
import struct
from pathlib import Path

from .build_iso import SECTOR_SIZE


def read_stream(row, source):
    path, _, start = row['start'].rpartition('@')
    volume, _, path = path.rpartition('#')
    disc = source[int(volume or '4') - 1]
    packed = disc[path or 'DATA/DATA.BIN'].read(int(start, 16), int(row['packed']))
    data = gzip.decompress(packed)
    if hashlib.sha1(data).hexdigest() != row['sha1']:
        raise ValueError(f"Unsupported {row['language']} artwork for {row['stream']}")
    return data


def read_chunks(row, source, base=None):
    data = read_stream(row, source)
    slots = {}
    chunks = {}
    for entry in row['chunks'].split(','):
        key, *parts = entry.split(':')
        key, _, native = key.partition('=')
        index = int(key)
        slots[abs(index)] = int(native) if native else abs(index)
        if parts == ['clear']:
            # The German opening omits the translation beneath the German poem.
            chunks[abs(index)] = bytes(len(base[abs(index)]))
            continue
        pixels = bytearray()
        for start, length in zip(parts[::2], parts[1::2], strict=True):
            offset, size = int(start, 16), int(length, 16)
            if offset + size > len(data):
                raise ValueError(f"Invalid chunk {entry} for {row['stream']}")
            pixels.extend(data[offset:offset + size])

        # Some releases store the same texture with four-bit indices instead of eight.
        if base:
            size = len(base[abs(index)])
            if len(parts) == 6:
                # Instantiated models keep the scale of the base mesh.
                scale = struct.unpack_from('<f', pixels)[0] / struct.unpack_from('<f', base[index])[0]
                coords = struct.unpack_from('<12h', pixels, 4)
                struct.pack_into('<12h', pixels, 4, *(round(x * scale) for x in coords))
            elif index < 0 and len(pixels) == 64 and size == 1024:
                pixels.extend(bytes(size - 64))
            elif index > 0 and len(pixels) * 2 == size:
                pixels = bytes(value for pair in pixels for value in (pair & 15, pair >> 4))
        if index < 0 and len(pixels) == 1024:
            # Decode_Clut interchanges bits 3 and 4 of each palette index.
            palette = bytearray(1024)
            for start in range(0, 1024, 128):
                for block, slot in enumerate((0, 2, 1, 3)):
                    pos = start + 32 * slot
                    src = start + 32 * block
                    palette[pos:pos + 32] = pixels[src:src + 32]
            pixels = bytes(palette)
        chunks[abs(index)] = pixels

    if base:
        for index, pixels in chunks.items():
            if len(pixels) == len(base[index]) * 2:
                # The Korean end credits use four-bit alpha for the two white logos.
                palette = chunks[index - 1]
                alpha = bytes(round(value * 15 / 128) for value in palette[3::4])
                indices = pixels.translate(alpha)
                chunks[index] = bytes(a | (b << 4) for a, b in zip(indices[::2], indices[1::2], strict=True))
                chunks[index - 1] = bytes(v for level in range(16) for v in (255, 255, 255, round(level * 128 / 15)))
    return chunks, slots


def append_artwork(output, sources):
    records = []
    files = []
    if not sources:
        return records, files

    primary = next(iter(sources))
    with Path('config/language_art.tsv').open(encoding='utf-8') as file:
        rows = csv.DictReader(file, delimiter='\t')
        for name, group in itertools.groupby(rows, lambda row: row['stream']):
            selected = {row['language']: row for row in group if row['language'] in sources}
            # The PAL race animations have different meshes and texture counts.
            if selected and all(row['chunks'] == 'full' for row in selected.values()):
                for language, row in selected.items():
                    stream = bytearray(read_stream(row, sources[language]))
                    stream[12:44] = name.encode('ascii').ljust(32, b'\0')
                    sector = len(output) // SECTOR_SIZE
                    output.extend(stream)
                    output.extend(bytes(-len(output) % SECTOR_SIZE))
                    files.append(f'    {{ "{name.upper()}.CCS", {list(sources).index(language)}, {sector}, {len(stream)} }},\n')
                continue
            if primary not in selected:
                continue
            original = selected[primary]
            if len(selected) < 2:
                if int(original['height']):
                    records.append(f'    {{ "{name}", 0, {{ {{ 0, {original["height"]} }} }} }},\n')
                continue
            base, slots = read_chunks(original, sources[primary])
            positions = {}
            offsets = []
            for language, source in sources.items():
                row = selected.get(language, original)
                checksum = row['sha1']
                if checksum not in positions:
                    chunks = base.copy()
                    if language != primary:
                        chunks.update(read_chunks(row, source, base)[0])
                    sector = len(output) // SECTOR_SIZE
                    for index, pixels in chunks.items():
                        if len(pixels) != len(base[index]):
                            raise ValueError(f'{name} has incompatible {language} chunk {index}')
                        output.extend(struct.pack('<II', slots[index], len(pixels)))
                        output.extend(pixels)
                    output.extend(bytes(8))
                    output.extend(bytes(-len(output) % SECTOR_SIZE))
                    sectors = len(output) // SECTOR_SIZE - sector
                    positions[checksum] = sector
                offsets.append(f"{{ {positions[checksum]}, {row['height']} }}")
            records.append(f'    {{ "{name}", {sectors}, {{ {", ".join(offsets)} }} }},\n')
    return records, files
