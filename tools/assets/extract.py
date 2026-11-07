#!/usr/bin/env python3
"""Extract and inspect .hack//Infection assets from an extracted disc.

  data      DATA/DATA.BIN -> <out>/data/<category>/<name>.CCS (decompressed)
  stream    STREAM/*.BIN  -> <out>/stream/<archive>/<name>
  textures  CCS textures  -> <out>/png/<category>/<file>/<object>.png
  voice     VOICE*/SPC*.BIN -> <out>/voice/<bank>/<line>.wav (character voice lines)
  walk      check that every extracted CCS file parses chunk by chunk

The DATA.BIN tables are read from the retail executable by symbol, as the
loader (src/source/filelib.cpp) reads them. See docs/assets.md for the formats.
"""
import argparse
import collections
import gzip
import struct
import sys
import zlib
from pathlib import Path

from elftools.elf.elffile import ELFFile

# Chunk types decoded by ccStream: setup chunks (DecodeSetupSection) and frame chunks (DecodeFrameChunk).
SETUP_CHUNKS = {
    0x0001: 'Header', 0x0002: 'Index', 0x0003: 'Setup', 0x0005: 'Frame', 0x0100: 'Obj', 0x0200: 'Material',
    0x0300: 'Texture', 0x0400: 'Clut', 0x0500: 'Camera', 0x0600: 'Light', 0x0700: 'Anime', 0x0800: 'Model',
    0x0900: 'Clump', 0x0A00: 'ExtObj', 0x0B00: 'Hit', 0x0C00: 'Bbox', 0x0D00: 'Particle', 0x0E00: 'Eff',
    0x1000: 'BltGrp', 0x1100: 'FBRect', 0x1200: 'FBPage', 0x1300: 'DummyPos', 0x1400: 'DummyPosRot',
    0x1700: 'Layer', 0x1800: 'Shadow', 0x1900: 'Morpher', 0x2000: 'Obj2', 0x2200: 'Pcm',
}
FRAME_CHUNKS = {
    0xFF01: 'F_Top', 0x0101: 'F_Obj', 0x0108: 'F_Note', 0x0201: 'F_Material', 0x0502: 'F_Camera',
    0x0601: 'F_Ambient', 0x0602: 'F_DistantLight', 0x0604: 'F_DirectLight', 0x0606: 'F_SpotLight',
    0x0608: 'F_OmniLight', 0x0802: 'F_ModelVertex', 0x0803: 'F_ModelNormal', 0x1801: 'F_Shadow',
    0x1901: 'F_Morpher', 0x2201: 'F_Pcm',
}
CHUNKS = SETUP_CHUNKS | FRAME_CHUNKS


def symbol_bytes(elf, name):
    symtab = elf.get_section_by_name('.symtab')
    symbol = symtab.get_symbol_by_name(name)[0]
    address, size = symbol['st_value'], symbol['st_size']
    return read_address(elf, address, size)


def read_address(elf, address, size):
    for segment in elf.iter_segments():
        start = segment['p_vaddr']
        if segment['p_type'] == 'PT_LOAD' and start <= address < start + segment['p_filesz']:
            return segment.data()[address - start:address - start + size]
    raise ValueError(f'{address:#x} is not in a loaded segment')


def data_tables(elf_path):
    """(category, byte offset in DATA.BIN, [(name, offset, size, gzip)]) for each archive category."""
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        paths = struct.unpack('<20I', symbol_bytes(elf, 'categoryPathTbl'))
        tables = struct.unpack('<20I', symbol_bytes(elf, 'categoryFDTbl'))
        offsets = struct.unpack('<20Q', symbol_bytes(elf, 'cateCDOfsTbl'))
        result = []
        for path, table, offset in zip(paths, tables, offsets):
            category = read_address(elf, path, 32).split(b'\0')[0].decode().rsplit('\\', 1)[-1].removesuffix('.bin')
            if not category:
                continue  # Category 19 opens loose files by name.
            entries = []
            while True:
                name, ofs, size, flag = struct.unpack('<32siii', read_address(elf, table + len(entries) * 0x2C, 0x2C))
                name = name.split(b'\0')[0].decode('ascii')
                if not name:
                    break
                entries.append((name, ofs, size, flag))
            result.append((category, offset, entries))
        return result


def extract_data(disc, elf_path, out):
    data = (disc / 'DATA' / 'DATA.BIN').read_bytes()
    count = 0
    for category, base, entries in data_tables(elf_path):
        directory = out / 'data' / category
        directory.mkdir(parents=True, exist_ok=True)
        for name, ofs, size, flag in entries:
            blob = data[base + ofs:base + ofs + size]
            (directory / name).write_bytes(gzip.decompress(blob) if flag else blob)
            count += 1
    print(f'{count} files')


def extract_streams(disc, out):
    count = 0
    for archive in sorted((disc / 'STREAM').glob('*.BIN')):
        data = archive.read_bytes()
        # Each file is a gzip member that records its name, starting on a sector boundary.
        starts = [o for o in range(0, len(data), 0x800) if data[o:o + 3] == b'\x1f\x8b\x08' and data[o + 3] & 8]
        directory = out / 'stream' / archive.stem
        directory.mkdir(parents=True, exist_ok=True)
        for index, start in enumerate(starts):
            name = data[start + 10:data.index(b'\0', start + 10)].decode('ascii')
            stop = starts[index + 1] if index + 1 < len(starts) else len(data)
            (directory / name).write_bytes(zlib.decompressobj(31).decompress(data[start:stop]))
            count += 1
    print(f'{count} files')


def texture_end(data, offset):
    # Texture chunk sizes are unreliable; the header gives the pixel size and mip count.
    *_, mips, _, _, _, _, _, words = struct.unpack_from('<IIIBBBBBBHII', data, offset + 8)
    position = offset + 36 + words * 4
    for _ in range(mips):
        _, count = struct.unpack_from('<II', data, position)
        position += 8 + count * 4
    return position


def model_end(data, offset):
    """Model chunk sizes are unreliable; walk the primitives instead.

    Kinds (low bit ignored): 0x0 rigid, 0x4 skinned, 0x8 shadow, 0x600 morph target. A skinned
    model's parts are rigid except the last, which is skinned when its skinned-vertex count is non-zero.
    """
    _, _, kind, primitives = struct.unpack_from('<IfHH', data, offset + 8)
    position, kind = offset + 28, kind & 0xFFFE
    for index in range(primitives):
        if kind == 0x0:  # parent, material, count; positions, normals, colours, UVs
            count = struct.unpack_from('<I', data, position + 8)[0]
            position += 12 + pad4(count * 6) + count * 12
        elif kind == 0x600:  # parent, material, count; positions, normals
            count = struct.unpack_from('<I', data, position + 8)[0]
            position += 12 + pad4(count * 6) + count * 4
        elif kind == 0x8:  # vertex count, index count; positions, indices
            count, indices = struct.unpack_from('<II', data, position)
            position += 8 + pad4(count * 6) + indices * 4
        elif kind == 0x4:
            _, count, skinned = struct.unpack_from('<III', data, position)
            if index == primitives - 1 and skinned:  # material, UV count, vertex count; weighted positions, normals, UVs
                position += 12 + skinned * 12 + count * 4
            else:  # material, count, unknown, parent; positions, normals, UVs
                position += 16 + pad4(count * 6) + count * 8
        else:
            raise ValueError(f'unknown model kind {kind:#x} at {offset:#x}')
    return position


def pad4(size):
    return (size + 3) & ~3


def chunks(data):
    """(offset, type, size in words, end) for each chunk. The upper half of the type word is ignored."""
    position = 0
    while position + 8 <= len(data):
        kind, _, words = struct.unpack_from('<HHI', data, position)
        if kind == 0x0300:
            end = texture_end(data, position)
        elif kind == 0x0800:
            end = model_end(data, position)
        else:
            end = position + 8 + words * 4
        yield position, kind, words, end
        position = end


def object_names(data):
    # Index chunk: file and object counts, 32-byte file names, then 32-byte object names.
    files, objects = struct.unpack_from('<II', data, 0x44)
    base = 0x4C + files * 32
    return [data[base + i * 32:base + i * 32 + 30].split(b'\0')[0].decode('ascii', 'replace') for i in range(objects)]


def write_png(path, width, height, rgba):
    def chunk(tag, payload):
        return struct.pack('>I', len(payload)) + tag + payload + struct.pack('>I', zlib.crc32(tag + payload))
    rows = b''.join(b'\0' + rgba[y * width * 4:(y + 1) * width * 4] for y in range(height))
    header = struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0)
    path.write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', header) + chunk(b'IDAT', zlib.compress(rows)) + chunk(b'IEND', b''))


def export_textures(ccs, directory):
    data = ccs.read_bytes()
    palettes, textures = {}, []
    for offset, kind, _, _ in chunks(data):
        if kind == 0x0400:
            clut, _, _, _, count = struct.unpack_from('<5I', data, offset + 8)
            palettes[clut] = [data[offset + 28 + i * 4:offset + 32 + i * 4] for i in range(count)]
        elif kind == 0x0300:
            texture, clut, _, _, mode, _, _, wlog, hlog, _, _, words = struct.unpack_from('<IIIBBBBBBHII', data, offset + 8)
            textures.append((texture, clut, mode, 1 << wlog, 1 << hlog, data[offset + 36:offset + 36 + words * 4]))
    names, count = object_names(data), 0
    for texture, clut, mode, width, height, pixels in textures:
        if clut not in palettes or mode not in (0x13, 0x14):
            continue
        # Palettes are linear RGBA with PS2 alpha (0x80 opaque).
        palette = [color[:3] + bytes([min(color[3] * 2, 255)]) for color in palettes[clut]]
        indices = pixels if mode == 0x13 else bytes(v for byte in pixels for v in (byte & 0xF, byte >> 4))
        rows = [b''.join(palette[i] if i < len(palette) else bytes(4) for i in indices[y * width:(y + 1) * width])
                for y in range(height)]
        directory.mkdir(parents=True, exist_ok=True)
        name = names[texture] if texture < len(names) else f'texture{texture}'
        write_png(directory / f'{name}.png', width, height, b''.join(reversed(rows)))  # rows are stored bottom-up
        count += 1
    return count


def symbol_value(elf, name):
    return elf.get_section_by_name('.symtab').get_symbol_by_name(name)[0]['st_value']


def symbol_size_at(elf, address):
    for symbol in elf.get_section_by_name('.symtab').iter_symbols():
        if symbol['st_value'] == address and symbol['st_info']['type'] == 'STT_OBJECT':
            return symbol['st_size']
    raise ValueError(f'no object at {address:#x}')


def write_wav(path, samples, rate=48000):
    header = struct.pack('<4sI4s4sIHHIIHH4sI', b'RIFF', 36 + len(samples), b'WAVE', b'fmt ', 16, 1, 1, rate,
                         rate * 2, 2, 16, b'data', len(samples))
    path.write_bytes(header + samples)


def extract_voice(disc, elf_path, out):
    """Character voice lines: sndlib's voiceData points to {offset, size} tables in GCMN's seWavTbl."""
    gcmn = (disc / 'DATA' / 'GCMN.PRG').read_bytes()
    count = 0
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for tables, paths in (('voiceData', 'spcVoiceData'), ('voiceDataE', 'spcVoiceDataE')):
            names = struct.unpack('<18I', read_address(elf, symbol_value(elf, paths), 72))
            for table, name in zip(struct.unpack('<18I', read_address(elf, symbol_value(elf, tables), 72)), names):
                path = read_address(elf, name, 48).split(b'\0')[0].decode().removeprefix('cdrom0:\\').replace('\\', '/')
                bank = (disc / path).read_bytes()
                size = symbol_size_at(elf, table)
                pairs = struct.unpack(f'<{size // 4}I', gcmn[table - 0x400800:table - 0x400800 + size])
                directory = out / 'voice' / Path(path).stem
                directory.mkdir(parents=True, exist_ok=True)
                for index in range(0, len(pairs), 2):
                    offset, length = pairs[index:index + 2]
                    if length:
                        # Streamed by SEWORDS.IRX through SPU block transfer, which plays at 48 kHz.
                        write_wav(directory / f'{index // 2:03d}.wav', bank[offset:offset + length])
                        count += 1
    print(f'{count} lines')


def walk(paths):
    clean, kinds, problems = 0, collections.Counter(), []
    for path in paths:
        data, end = path.read_bytes(), 0
        for offset, kind, _, end in chunks(data):
            if kind not in CHUNKS:
                problems.append(f'{path}: unknown chunk {kind:#06x} at {offset:#x}')
                break
            kinds[CHUNKS[kind]] += 1
        else:
            clean += end == len(data)
    print(f'{clean} of {len(paths)} files parse to their end')
    for line in problems[:20]:
        print(line)
    for name, count in kinds.most_common():
        print(f'{count:9} {name}')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('command', choices=('data', 'stream', 'textures', 'voice', 'walk'))
    parser.add_argument('--disc', type=Path, default=Path('dump/disc'), help='extracted disc root')
    parser.add_argument('--elf', type=Path, default=Path('iso/SLUS_202.67'))
    parser.add_argument('--out', type=Path, default=Path('dump'))
    args = parser.parse_args()
    ccs_files = sorted((args.out / 'data').glob('*/*.CCS')) + sorted((args.out / 'stream').glob('*/*'))
    if args.command == 'data':
        extract_data(args.disc, args.elf, args.out)
    elif args.command == 'stream':
        extract_streams(args.disc, args.out)
    elif args.command == 'textures':
        total = sum(export_textures(path, args.out / 'png' / path.parent.name / path.stem)
                    for path in sorted((args.out / 'data').glob('*/*.CCS')))
        print(f'{total} textures')
    elif args.command == 'voice':
        extract_voice(args.disc, args.elf, args.out)
    else:
        walk(ccs_files)


if __name__ == '__main__':
    sys.exit(main())
