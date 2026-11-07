#!/usr/bin/env python3
"""Extract and inspect .hack//Infection assets from an extracted disc.

  data      DATA/DATA.BIN -> <out>/data/<category>/<name>.CCS (decompressed)
  stream    STREAM/*.BIN  -> <out>/stream/<archive>/<name>
  textures  CCS textures  -> <out>/png/<category>/<file>/<object>.png
  models    CCS geometry posed at frame 0 -> <out>/obj/<category>/<file>/<file>.obj (run textures first)
  voice     VOICE*/SPC*.BIN -> <out>/voice/<bank>/<line>.wav (character voice lines)
  characters  GCMN npcTbl -> <out>/characters.tsv (display name, key, category, body file)
  field     --words A B C -> <out>/field/<words>/ (parameters, heightmap, terrain OBJ, object layout)
  walk      check that every extracted CCS file parses chunk by chunk

The DATA.BIN tables are read from the retail executable by symbol, as the
loader (src/source/filelib.cpp) reads them. See docs/assets.md for the formats.
"""
import argparse
import collections
import gzip
import math
import os
import re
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


def animation_tracks(data, offset):
    """Object controllers (0x0102) of an Anime chunk: {object id: [position, rotation, scale, alpha]}.

    A controller holds the object id and a word with three bits per track: 1 is one value, 2 is a count
    of {frame, value} keys. Each track is a list of (frame, value).
    """
    _, _, size = struct.unpack_from('<III', data, offset + 8)
    position, stop, tracks = offset + 20, offset + 20 + size * 4, {}
    while position < stop:
        kind, _, words = struct.unpack_from('<HHI', data, position)
        if kind == 0x0102:
            target, modes = struct.unpack_from('<II', data, position + 8)
            cursor, entry = position + 16, []
            for index, width in enumerate((3, 3, 3, 1)):
                mode, keys = (modes >> (index * 3)) & 7, []
                count = 1 if mode == 1 else struct.unpack_from('<I', data, cursor)[0] if mode == 2 else 0
                cursor += 4 if mode == 2 else 0
                for _ in range(count):
                    frame = 0 if mode == 1 else struct.unpack_from('<I', data, cursor)[0]
                    cursor += 0 if mode == 1 else 4
                    keys.append((frame, struct.unpack_from(f'<{width}f', data, cursor)))
                    cursor += width * 4
                entry.append(keys)
            tracks[target] = entry
        position += 8 + words * 4
    return tracks


def matrix_multiply(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(4)) for j in range(4)] for i in range(4)]


def transform(matrix, vector):
    return tuple(matrix[i][0] * vector[0] + matrix[i][1] * vector[1] + matrix[i][2] * vector[2] + matrix[i][3] for i in range(3))


def local_matrix(position, rotation, scale):
    """Translation, Euler rotation in degrees applied Z, then Y, then X, and scale."""
    matrix = [[scale[0], 0, 0, 0], [0, scale[1], 0, 0], [0, 0, scale[2], 0], [0, 0, 0, 1]]
    for axis in (2, 1, 0):
        c, s = math.cos(math.radians(rotation[axis])), math.sin(math.radians(rotation[axis]))
        i, j = ((1, 2), (2, 0), (0, 1))[axis]
        turn = [[1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]
        turn[i][i], turn[i][j], turn[j][i], turn[j][j] = c, -s, s, c
        matrix = matrix_multiply(turn, matrix)
    for axis in range(3):
        matrix[axis][3] = position[axis]
    return matrix


def strip_triangles(flags):
    # A vertex whose normal flag byte is zero closes a triangle with the two before it; others restart the strip.
    triangles, run = [], 0
    for index, flag in enumerate(flags):
        run = run + 1 if flag == 0 else 0
        if flag == 0 and index >= 2:
            a, b, c = index - 2, index - 1, index
            triangles.append((a, b, c) if run % 2 else (b, a, c))
    return triangles


def placement_tables(disc, elf_path):
    """Static model and object tables from roottown/area code in GCMN: [(kind, [(name, postype, posname)])].

    STATIC_MODEL_INFO is {type, model name, postype, position name, clip}; STATIC_OBJ_INFO is {type, clump name,
    animation name, postype, position name, clip}. postype 1 takes a DummyPos position and 2 a DummyPosRot
    position and rotation, which sobj.cpp applies with SetMatrix_PosRotZYX.
    """
    gcmn, base = (disc / 'DATA' / 'GCMN.PRG').read_bytes(), 0x400800

    def string(address):
        return gcmn[address - base:gcmn.index(b'\0', address - base)].decode('ascii') if address else None
    tables = []
    with open(elf_path, 'rb') as file:
        for symbol in ELFFile(file).get_section_by_name('.symtab').iter_symbols():
            match = re.fullmatch(r'(?:RT|EA)_(MODEL|OBJ)TABLE\w*', symbol.name)
            if not match or symbol['st_info']['type'] != 'STT_OBJECT':
                continue
            size = 0x14 if match.group(1) == 'MODEL' else 0x18
            entries = []
            for offset in range(symbol['st_value'] - base, symbol['st_value'] - base + symbol['st_size'], size):
                if size == 0x14:
                    _, name, postype, posname = struct.unpack_from('<iIiI', gcmn, offset)
                else:
                    _, name, _, postype, posname = struct.unpack_from('<iIIiI', gcmn, offset)
                entries.append((string(name), postype, string(posname)))
            tables.append((match.group(1), entries))
    return tables


def scene(data):
    """Object hierarchy, materials, clump node lists, and frame 0 of the first animation driving each object."""
    names = object_names(data)
    parents, owners, materials, clumps, pose = {}, {}, {}, [], {}
    for offset, kind, words, _ in chunks(data):
        if kind == 0x0100:
            entry = struct.unpack_from(f'<{words}I', data, offset + 8)
            parents[entry[0]] = entry[1]
            owners[entry[2]] = entry[0]
        elif kind == 0x0200:
            material, texture = struct.unpack_from('<II', data, offset + 8)
            materials[material] = texture
        elif kind == 0x0900:
            count = struct.unpack_from('<I', data, offset + 12)[0]
            clumps.append(list(struct.unpack_from(f'<{count}I', data, offset + 16)))
        elif kind == 0x0700:
            # An animation drives its own object entries, linked to scene objects of the same name. Field and
            # area files animate each prop separately, so every animation contributes the objects it drives.
            for target, tracks in animation_tracks(data, offset).items():
                pose.setdefault(names[target], tracks)
    cache = {}

    def world(obj):
        if obj not in cache:
            tracks = pose.get(names[obj], [[], [], [], []])
            first = [track[0][1] if track else default for track, default in zip(tracks, ((0, 0, 0), (0, 0, 0), (1, 1, 1)))]
            matrix = local_matrix(*first)
            if parents.get(obj):
                matrix = matrix_multiply(world(parents[obj]), matrix)
            cache[obj] = matrix
        return cache[obj]
    return names, owners, materials, clumps, world


def placements(data, names, tables):
    """{model or clump name: matrix} from the static table whose names best match this file."""
    present, dummies = set(names), {}
    for offset, kind, words, _ in chunks(data):
        if kind in (0x1300, 0x1400):
            values = struct.unpack_from(f'<I{words - 1}f', data, offset + 8)
            dummies[names[values[0]]] = (values[1:4], values[4:7] if kind == 0x1400 else (0, 0, 0))
    result = {}
    for kind in ('MODEL', 'OBJ'):
        candidates = [entries for table_kind, entries in tables if table_kind == kind]
        best = max(candidates, key=lambda entries: sum(name in present for name, _, _ in entries), default=[])
        for name, postype, posname in best:
            if name in present and posname in dummies and postype in (1, 2):
                position, rotation = dummies[posname]
                result[name] = local_matrix(position, rotation if postype == 2 else (0, 0, 0), (1, 1, 1))
    return result


def posed_models(data, tables=()):
    """Rigid and skinned primitives posed in world space: [(model, material, positions, flags, uvs)].

    Positions are signed 16-bit values times scale / 4096 (as ccBbox_SetBox scales them). Rigid parts of a
    skinned model follow the node their parent field names in the clump containing the model's object. A skinned entry holds a bone-local position
    and a word: bone = word >> 10, bit 9 ends a vertex, and the low byte is the weight (bit 8: full weight).
    Shadow and morph-target models are not exported.
    """
    names, owners, materials, clumps, world = scene(data)
    placed = placements(data, names, tables)
    clump_names = {}
    for offset, kind, _, _ in chunks(data):
        if kind == 0x0900:
            clump, count = struct.unpack_from('<II', data, offset + 8)
            for node in struct.unpack_from(f'<{count}I', data, offset + 16):
                clump_names.setdefault(node, names[clump])
    identity = [[1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]
    out = []
    for offset, kind, _, _ in chunks(data):
        if kind != 0x0800:
            continue
        model, scale, model_kind, primitives = struct.unpack_from('<IfHH', data, offset + 8)
        position, model_kind, unit = offset + 28, model_kind & 0xFFFE, scale / 4096
        # Bone indices refer to the clump that contains the model's object.
        nodes = next((nodes for nodes in clumps if owners.get(model) in nodes), clumps[0] if clumps else [])
        for index in range(primitives):
            if model_kind == 0x0:
                _, material, count = struct.unpack_from('<III', data, position)
                start, header, colours = position + 12, 12, count * 4
                bone = owners.get(model)
            elif model_kind == 0x4:
                material, count, skinned, parent = struct.unpack_from('<IIII', data, position)
                if index == primitives - 1 and skinned:
                    normals, vertices, flags, influences = position + 12 + skinned * 8, [], [], []
                    for entry in range(skinned):
                        x, y, z, word = struct.unpack_from('<3hH', data, position + 12 + entry * 8)
                        weight = 1.0 if word & 0x100 else (word & 0xFF) / 255
                        influences.append((transform(world(nodes[word >> 10]), (x * unit, y * unit, z * unit)), weight))
                        if word & 0x200:
                            total = sum(w for _, w in influences) or 1
                            vertices.append(tuple(sum(p[axis] * w for p, w in influences) / total for axis in range(3)))
                            flags.append(data[normals + entry * 4 + 3])
                            influences = []
                    uvs = [struct.unpack_from('<2h', data, normals + skinned * 4 + i * 4) for i in range(count)]
                    out.append((model, material, vertices, flags, uvs))
                    break
                start, header, colours = position + 16, 16, 0
                bone = nodes[parent] if parent < len(nodes) else None
            else:
                break
            matrix = world(bone) if bone is not None else identity
            # Town and area code places static models and clumps at named dummies.
            place = placed.get(names[model]) or placed.get(clump_names.get(owners.get(model)))
            if place is not None:
                matrix = matrix_multiply(place, matrix)
            vertices = [transform(matrix, tuple(c * unit for c in struct.unpack_from('<3h', data, start + i * 6)))
                        for i in range(count)]
            normals = start + pad4(count * 6)
            flags = [data[normals + i * 4 + 3] for i in range(count)]
            uvs = [struct.unpack_from('<2h', data, normals + count * 4 + colours + i * 4) for i in range(count)]
            out.append((model, material, vertices, flags, uvs))
            position += header + pad4(count * 6) + count * 4 + colours + count * 4
    return names, materials, out


def export_models(ccs, directory, textures, tables=()):
    data = ccs.read_bytes()
    names, materials, parts = posed_models(data, tables)
    if not parts:
        return 0
    directory.mkdir(parents=True, exist_ok=True)
    mtl = []
    for material, texture in sorted(materials.items()):
        mtl.append(f'newmtl {material_name(names, material)}')
        image = textures / f'{names[texture]}.png' if texture < len(names) else None
        if image is not None and image.exists():
            mtl.append(f'map_Kd {Path(os.path.relpath(image, directory)).as_posix()}')
    obj, vertex, current = [f'mtllib {ccs.stem}.mtl'], 1, None
    for model, material, vertices, flags, uvs in parts:
        if model != current:
            obj.append(f'o {names[model]}')
            current = model
        obj += [f'v {x:g} {y:g} {z:g}' for x, y, z in vertices]
        obj += [f'vt {u / 256:g} {v / 256:g}' for u, v in uvs]  # UVs are 1/256 of the texture
        obj.append(f'usemtl {material_name(names, material)}')
        obj += [f'f {a + vertex}/{a + vertex} {b + vertex}/{b + vertex} {c + vertex}/{c + vertex}'
                for a, b, c in strip_triangles(flags)]
        vertex += len(vertices)
    (directory / f'{ccs.stem}.obj').write_text('\n'.join(obj) + '\n')
    (directory / f'{ccs.stem}.mtl').write_text('\n'.join(mtl) + '\n')
    return 1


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


def extract_characters(disc, elf_path, out):
    """GCMN's npcTbl: ccNpcTable is a ccCharBaseParam (name, ccsname key, type, id, ...) and a ccEntry at 0x28
    whose fileList (category, CCS name) is at 0x68. Party characters use keys EVSPCnn, matching voice banks SPCnn."""
    gcmn, base = (disc / 'DATA' / 'GCMN.PRG').read_bytes(), 0x400800

    def string(address):
        return gcmn[address - base:gcmn.index(b'\0', address - base)].decode('shift_jis') if address else ''
    with open(elf_path, 'rb') as file:
        symbol = next(s for s in ELFFile(file).get_section_by_name('.symtab').iter_symbols()
                      if s.name == 'npcTbl' and s['st_size'])
    rows = ['name\tkey\tid\tcategory\tfile']
    for offset in range(symbol['st_value'] - base, symbol['st_value'] - base + symbol['st_size'], 0x70):
        name, key, _, character = struct.unpack_from('<IIih', gcmn, offset)
        category, ccs = struct.unpack_from('<iI', gcmn, offset + 0x68)
        rows.append(f'{string(name)}\t{string(key)}\t{character}\t{category}\t{string(ccs)}')
    (out / 'characters.tsv').write_text('\n'.join(rows) + '\n')
    print(f'{len(rows) - 1} characters')


def material_name(names, material):
    """CCS files repeat material names (MAT_material #26 for every floor texture); the id keeps them unique."""
    return f'{names[material]}_{material}'.replace(' ', '_') if material < len(names) else str(material)


def export_field(disc, elf_path, out, words, gate=True):
    """Generate a field from three keywords and write its parameters, heightmap, and a textured OBJ scene."""
    import fieldgen
    gcmn = (disc / 'DATA' / 'GCMN.PRG').read_bytes()
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        param, field_seed, _, area = fieldgen.generate_code(elf, words)
        tables = fieldgen.object_tables(gcmn, elf)
        info = symbol_bytes(elf, 'FIELDINFO')
        ccs_name = read_address(elf, struct.unpack_from('<I', info, param['fieldType'] * 12)[0], 32).split(b'\0')[0].decode()
    field, objects, covers, rand = fieldgen.generate(param, field_seed, area, tables, gate)
    directory = out / 'field' / '_'.join(word.replace(' ', '-') for word in words)
    directory.mkdir(parents=True, exist_ok=True)
    lines = [f'words\t{" / ".join(words)}', f'field seed\t{field_seed:#010x}', f'event area\t{area}',
             f'field file\t{ccs_name}', f'draws\t{rand.count}'] + [f'{name}\t{value}' for name, value in param.items()]
    (directory / 'parameters.tsv').write_text('\n'.join(lines) + '\n')
    heights = [[float(field.get(i, j)) for j in range(80)] for i in range(80)]
    top = max(max(row) for row in heights) or 1
    write_png(directory / 'height.png', 80, 80,
              b''.join(bytes([int(heights[i][j] / top * 255)] * 3 + [255]) for j in range(80) for i in range(80)))

    stem = Path(ccs_name).stem
    letter = stem[-1].lower()
    textures = out / 'png' / 'field' / stem
    data = (out / 'data' / 'field' / ccs_name).read_bytes()
    names, materials, parts = posed_models(data)
    mtl = []

    def texture_material(name, image):
        mtl.extend([f'newmtl {name}', f'map_Kd {Path(os.path.relpath(image, directory)).as_posix()}'])
    texture_material('floor', textures / f'TEX_sf{letter}flo_1.png')
    for variant in range(7):
        texture_material(f'cover{variant}', textures / f'TEX_sf{letter}flo_{variant + 2}.png')
    for material, texture in sorted(materials.items()):
        mtl.append(f'newmtl {material_name(names, material)}')
        if texture < len(names) and (textures / f'{names[texture]}.png').exists():
            mtl.append(f'map_Kd {Path(os.path.relpath(textures / (names[texture] + ".png"), directory)).as_posix()}')
    obj = ['mtllib field.mtl', 'o terrain']
    obj += [f'v {600 * i} {600 * j} {heights[i % 80][j % 80]:g}' for j in range(81) for i in range(81)]
    obj += [f'vt {i} {j}' for j in range(81) for i in range(81)]  # the floor texture repeats once per cell
    obj.append('usemtl floor')
    for j in range(80):
        for i in range(80):
            if field.hidden[i // 2][j // 2]:
                continue  # Hide: the object's own ground patch replaces this tile
            a, b, c, d = j * 81 + i + 1, j * 81 + i + 2, j * 81 + i + 83, j * 81 + i + 82
            obj += [f'f {a}/{a} {b}/{b} {c}/{c}', f'f {a}/{a} {c}/{c} {d}/{d}']
    vertex, uv = 81 * 81 + 1, 81 * 81 + 1
    obj.append('o cover')
    for x, y, variant in covers:
        corners = [(x, y), (x + 1, y), (x + 1, y + 1), (x, y + 1)]
        obj += [f'v {600 * cx} {600 * cy} {heights[cx % 80][cy % 80] + 1:g}' for cx, cy in corners]
        obj += ['vt 0 0', 'vt 1 0', 'vt 1 1', 'vt 0 1', f'usemtl cover{variant}']
        obj += [f'f {vertex}/{uv} {vertex + 1}/{uv + 1} {vertex + 2}/{uv + 2}',
                f'f {vertex}/{uv} {vertex + 2}/{uv + 2} {vertex + 3}/{uv + 3}']
        vertex, uv = vertex + 4, uv + 4
    # Objects are their clumps' models moved to the placed cell's centre and the ground height there.
    clump_of = {}
    for offset, kind, _, _ in chunks(data):
        if kind == 0x0900:
            clump, count = struct.unpack_from('<II', data, offset + 8)
            for node in struct.unpack_from(f'<{count}I', data, offset + 16):
                clump_of.setdefault(node, names[clump])
    owners = {}
    for offset, kind, words_, _ in chunks(data):
        if kind == 0x0100:
            entry = struct.unpack_from(f'<{words_}I', data, offset + 8)
            owners[entry[2]] = entry[0]
    by_clump = {}
    for part in parts:
        by_clump.setdefault(clump_of.get(owners.get(part[0])), []).append(part)
    rows = ['kind\tclump\tanimation\tcell x\tcell y\tw\th\tworld x\tworld y\tworld z']
    missing = set()
    for kind, entry, x, y in objects:
        wx, wy = 1200 * x + 1200 * entry['w'] / 2, 1200 * y + 1200 * entry['h'] / 2
        wz = 0.0 if entry['flat'] & 2 else fieldgen.height_at(field, wx, wy)
        rows.append(f"{kind}\t{entry['clump']}\t{entry['anm'] or ''}\t{x}\t{y}\t{entry['w']}\t{entry['h']}\t{wx:g}\t{wy:g}\t{wz:g}")
        if entry['clump'] not in by_clump:
            missing.add(entry['clump'])
            continue
        obj.append(f'o {kind}_{entry["clump"]}_{x}_{y}')
        for _, material, vertices, flags, uvs in by_clump[entry['clump']]:
            obj += [f'v {px + wx:g} {py + wy:g} {pz + wz:g}' for px, py, pz in vertices]
            obj += [f'vt {u / 256:g} {v / 256:g}' for u, v in uvs]
            obj.append(f'usemtl {material_name(names, material)}')
            obj += [f'f {a + vertex}/{a + uv} {b + vertex}/{b + uv} {c + vertex}/{c + uv}' for a, b, c in strip_triangles(flags)]
            vertex, uv = vertex + len(vertices), uv + len(uvs)
    (directory / 'objects.tsv').write_text('\n'.join(rows) + '\n')
    (directory / 'field.obj').write_text('\n'.join(obj) + '\n')
    (directory / 'field.mtl').write_text('\n'.join(mtl) + '\n')
    print(f'{directory}: {ccs_name}, field type {param["fieldType"]}, {len(objects)} objects, {len(covers)} covers, '
          f'{rand.count} draws' + (f'; no models for {sorted(missing)}' if missing else ''))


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
    parser.add_argument('command', choices=('data', 'stream', 'textures', 'models', 'voice', 'characters', 'field', 'walk'))
    parser.add_argument('--disc', type=Path, default=Path('dump/disc'), help='extracted disc root')
    parser.add_argument('--elf', type=Path, default=Path('iso/SLUS_202.67'))
    parser.add_argument('--out', type=Path, default=Path('dump'))
    parser.add_argument('--words', nargs=3, metavar='WORD', help='field keywords, such as Bursting "Passed Over" Capsule')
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
    elif args.command == 'models':
        tables = placement_tables(args.disc, args.elf)
        total = sum(export_models(path, args.out / 'obj' / path.parent.name / path.stem,
                                  args.out / 'png' / path.parent.name / path.stem, tables)
                    for path in sorted((args.out / 'data').glob('*/*.CCS')))
        print(f'{total} files with models')
    elif args.command == 'field':
        export_field(args.disc, args.elf, args.out, args.words)
    elif args.command == 'characters':
        extract_characters(args.disc, args.elf, args.out)
    elif args.command == 'voice':
        extract_voice(args.disc, args.elf, args.out)
    else:
        walk(ccs_files)


if __name__ == '__main__':
    sys.exit(main())
