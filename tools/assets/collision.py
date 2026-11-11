"""CCS Hit chunks as editable collision triangles, preserving the unused second vertex block.

The runtime decoder reads a header (id, parent model, group count, padding, total vertex count), then
per-group vertex counts and attributes. Each group contains two blocks of float32 XYZ vertices. The
first block supplies the collision triangles; the second is read and discarded by the retail decoder.
Both blocks are kept per triangle so edits can add or remove triangles without losing their pairing.
"""
import json
import math
import struct

from f32 import f32s


def decode(payload):
    hit, parent, group_count, padding, total = struct.unpack_from('<IIHHI', payload)
    result = {'hit': hit, 'parent': parent, 'padding': padding, 'groups': []}
    cursor, vertices = 16, 0
    for _ in range(group_count):
        count, attribute = struct.unpack_from('<II', payload, cursor)
        cursor += 8
        if count % 3 or cursor + count * 24 > len(payload):
            raise ValueError('invalid collision vertex count')
        triangles = []
        for offset in range(0, count, 3):
            primary = struct.unpack_from('<9f', payload, cursor + offset * 12)
            secondary = struct.unpack_from('<9f', payload, cursor + count * 12 + offset * 12)
            if not all(math.isfinite(value) for value in primary + secondary):
                raise ValueError('non-finite collision vertex')
            primary, secondary = f32s(primary), f32s(secondary)
            triangles.append({'vertices': [primary[i:i + 3] for i in (0, 3, 6)],
                              'extra': [secondary[i:i + 3] for i in (0, 3, 6)]})
        result['groups'].append({'attribute': attribute, 'triangles': triangles})
        cursor += count * 24
        vertices += count
    if vertices != total or cursor != len(payload):
        raise ValueError('collision header or payload size mismatch')
    return result


def triangle_bytes(values):
    if len(values) != 3 or any(len(vertex) != 3 for vertex in values):
        raise ValueError('a collision triangle must have three XYZ vertices')
    flat = [value for vertex in values for value in vertex]
    if not all(math.isfinite(value) for value in flat):
        raise ValueError('non-finite collision vertex')
    return struct.pack('<9f', *flat)


def encode(collision):
    groups = collision['groups']
    total = sum(len(group['triangles']) * 3 for group in groups)
    out = bytearray(struct.pack('<IIHHI', collision['hit'], collision['parent'], len(groups), collision['padding'], total))
    for group in groups:
        triangles = group['triangles']
        out += struct.pack('<II', len(triangles) * 3, group['attribute'])
        out += b''.join(triangle_bytes(triangle['vertices']) for triangle in triangles)
        out += b''.join(triangle_bytes(triangle['extra']) for triangle in triangles)
    return bytes(out)


def dumps(collision):
    groups = []
    for group in collision['groups']:
        triangles = ',\n'.join('   ' + json.dumps(triangle) for triangle in group['triangles'])
        groups.append(f'  {{"attribute": {group["attribute"]}, "triangles": [\n{triangles}\n  ]}}')
    return (f'{{\n "hit": {collision["hit"]},\n "parent": {collision["parent"]},\n'
            f' "padding": {collision["padding"]},\n "groups": [\n' + ',\n'.join(groups) + '\n ]\n}\n')
