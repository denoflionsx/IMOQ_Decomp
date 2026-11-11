"""Model chunk payloads as editable JSON, and back to identical bytes.

A Model chunk holds its object id, a scale, a kind, a part count, flags, a signed depth offset, and a
reserved word, then its parts. Positions are signed 16-bit values; multiply by scale / 4096 for world units. Normals are signed
8-bit x, y, z, then a strip flag: 0 closes a triangle with the two previous vertices. UVs are signed 16-bit
values in 1/256ths of the texture. Kinds (low bit is a flag):

  0x0    rigid: parent, material, vertices {position, normal, colour RGBA, UV}
  0x4    skinned: parts are rigid {material, unknown, parent, position, normal, UV} except the last, which is
         skinned when its weight count is non-zero: weights {bone-local position, joint word}, one normal
         per weight, then UVs. Joint word: bone = word >> 10 (a clump node), bit 9 ends a vertex, the low
         byte is the weight / 255, bit 8 means a single full weight.
  0x8    shadow: positions and 32-bit index words
  0x600  morph target: parent, material, vertices {position, normal}
"""
import json
import struct

from f32 import f32


def pad4(size):
    return (size + 3) & ~3


def positions(data, offset, count):
    """Signed 16-bit triples padded to 4 bytes; non-zero padding is kept."""
    values = [list(struct.unpack_from('<3h', data, offset + i * 6)) for i in range(count)]
    padding = data[offset + count * 6:offset + pad4(count * 6)]
    return values, padding, offset + pad4(count * 6)


def quads(data, offset, count, fmt):
    return [list(struct.unpack_from(fmt, data, offset + i * 4)) for i in range(count)], offset + count * 4


def decode(payload):
    model, scale, kind, parts, flags, depth_offset, reserved = struct.unpack_from('<IfHHHhI', payload)
    out = {'model': model, 'scale': f32(scale), 'kind': kind, 'flags': flags, 'depth_offset': depth_offset, 'reserved': reserved, 'parts': []}
    position, base = 20, kind & 0xFFFE
    for index in range(parts):
        part = {}
        if base in (0x0, 0x600):
            part['parent'], part['material'], count = struct.unpack_from('<III', payload, position)
            xyz, padding, position = positions(payload, position + 12, count)
            normals, position = quads(payload, position, count, '<3bB')
            columns = [xyz, normals]
            if base == 0x0:
                colours, position = quads(payload, position, count, '<4B')
                uvs, position = quads(payload, position, count, '<2h')
                columns += [colours, uvs]
            part['vertices'] = [sum(row, []) for row in zip(*columns)]
        elif base == 0x8:
            count, indices = struct.unpack_from('<II', payload, position)
            part['positions'], padding, position = positions(payload, position + 8, count)
            part['indices'] = list(struct.unpack_from(f'<{indices}I', payload, position))
            position += indices * 4
        elif base == 0x4:
            material, count, skinned = struct.unpack_from('<III', payload, position)
            if index == parts - 1 and skinned:
                part['material'] = material
                weights = [list(struct.unpack_from('<3hH', payload, position + 12 + i * 8)) for i in range(skinned)]
                position += 12 + skinned * 8
                normals, position = quads(payload, position, skinned, '<3bB')
                part['weights'] = [w + n for w, n in zip(weights, normals)]
                part['uvs'], position = quads(payload, position, count, '<2h')
                padding = b''
            else:
                part['material'], _, part['unknown'], part['parent'] = struct.unpack_from('<IIII', payload, position)
                xyz, padding, position = positions(payload, position + 16, count)
                normals, position = quads(payload, position, count, '<3bB')
                uvs, position = quads(payload, position, count, '<2h')
                part['vertices'] = [sum(row, []) for row in zip(xyz, normals, uvs)]
        else:
            raise ValueError(f'unknown model kind {kind:#x}')
        if padding.strip(b'\0'):
            part['padding'] = padding.hex()
        out['parts'].append(part)
    if position != len(payload):
        raise ValueError('model payload has trailing data')
    return out


def encode(model):
    parts, base = model['parts'], model['kind'] & 0xFFFE
    if 'unknown' in model:
        header = struct.pack('<IfHHII', model['model'], model['scale'], model['kind'], len(parts), *model['unknown'])
    else:
        header = struct.pack('<IfHHHhI', model['model'], model['scale'], model['kind'], len(parts),
                             model['flags'], model['depth_offset'], model['reserved'])
    out = bytearray(header)

    def put_positions(rows, padding):
        data = b''.join(struct.pack('<3h', *row[:3]) for row in rows)
        out.extend(data + (bytes.fromhex(padding) if padding else bytes(pad4(len(data)) - len(data))))
    for index, part in enumerate(parts):
        padding = part.get('padding')
        if base in (0x0, 0x600):
            rows = part['vertices']
            out.extend(struct.pack('<III', part['parent'], part['material'], len(rows)))
            put_positions(rows, padding)
            out.extend(b''.join(struct.pack('<3bB', *row[3:7]) for row in rows))
            if base == 0x0:
                out.extend(b''.join(struct.pack('<4B', *row[7:11]) for row in rows))
                out.extend(b''.join(struct.pack('<2h', *row[11:13]) for row in rows))
        elif base == 0x8:
            out.extend(struct.pack('<II', len(part['positions']), len(part['indices'])))
            put_positions(part['positions'], padding)
            out.extend(struct.pack(f'<{len(part["indices"])}I', *part['indices']))
        elif 'weights' in part:
            weights = part['weights']
            out.extend(struct.pack('<III', part['material'], len(part['uvs']), len(weights)))
            out.extend(b''.join(struct.pack('<3hH', *row[:4]) for row in weights))
            out.extend(b''.join(struct.pack('<3bB', *row[4:8]) for row in weights))
            out.extend(b''.join(struct.pack('<2h', *uv) for uv in part['uvs']))
        else:
            rows = part['vertices']
            # A skinned model's rigid part stores 0 as its weight count, which shares the slot of 'unknown'.
            out.extend(struct.pack('<IIII', part['material'], len(rows), part['unknown'], part['parent']))
            put_positions(rows, padding)
            out.extend(b''.join(struct.pack('<3bB', *row[3:7]) for row in rows))
            out.extend(b''.join(struct.pack('<2h', *row[7:9]) for row in rows))
    return bytes(out)


def dumps(model):
    """JSON with one line per vertex, weight, UV, or index row, so files stay readable and diffable."""
    def rows(name, values):
        return f'   "{name}": [\n' + ',\n'.join('    ' + json.dumps(v, separators=(',', ' ')) for v in values) + '\n   ]'
    lines = ['{', f' "model": {model["model"]},', f' "scale": {json.dumps(model["scale"])},', f' "kind": {model["kind"]},']
    if 'unknown' in model:
        lines.append(f' "unknown": {json.dumps(model["unknown"])},')
    else:
        lines += [f' "flags": {model["flags"]},', f' "depth_offset": {model["depth_offset"]},', f' "reserved": {model["reserved"]},']
    lines.append(' "parts": [')
    parts = []
    for part in model['parts']:
        fields = [f'   "{k}": {json.dumps(v)}' for k, v in part.items() if not isinstance(v, list)]
        fields += [rows(k, v) for k, v in part.items() if isinstance(v, list)]
        parts.append('  {\n' + ',\n'.join(fields) + '\n  }')
    return '\n'.join(lines) + '\n' + ',\n'.join(parts) + '\n ]\n}\n'
