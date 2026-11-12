"""Named frame payloads shared by streamed frames and embedded Anime chunks.

Flag-controlled components retain the stored flag word; packing updates presence bits from the named
fields. Other flags, packed colors, unknown note parameters, and alignment bytes are preserved.
"""
import struct

from chunks import pad4
from model import positions
from setup_chunks import read_fields, write_fields

FIXED = {
    0x0005: [('frame_count', 'I')],
    0x0108: [('object', 'I'), ('event', 'I'), ('parameter', 'I')],
    0x0601: [('color', 'I')],
    0x0604: [('object', 'I'), ('flags', 'I'), ('position', '3f'), ('rotation', '3f'), ('color', 'I'),
             ('intensity', 'f'), ('hot_spot', 'f'), ('fall_off', 'f'), ('far_down_start', 'f'), ('far_down_end', 'f')],
    0x0608: [('object', 'I'), ('flags', 'I'), ('position', '3f'), ('color', 'I'), ('intensity', 'f'),
             ('far_down_start', 'f'), ('far_down_end', 'f')],
    0x1801: [('object', 'I'), ('rotation', '3f'), ('transparency', 'f')],
}
FIXED[0x0606] = FIXED[0x0604]
OBJECT = [(name, 1 << (i + 1), 'I' if name == 'display' else 'f') for i, name in enumerate(
    ('x', 'y', 'z', 'rx', 'ry', 'rz', 'sx', 'sy', 'sz', 'transparency', 'display'))]
CAMERA = OBJECT[:6] + [('rotation_w', 0x80, 'f'), ('view_range', 0x100, 'f')]
OPTIONAL = {0x0101: OBJECT, 0x0502: CAMERA, 0x0201: [('u', 1, 'f'), ('v', 2, 'f')]}
KINDS = set(FIXED) | set(OPTIONAL) | {0x0602, 0x0802, 0x0803, 0x1901}


def decode(kind, payload):
    if kind in FIXED:
        result, offset = read_fields(FIXED[kind], payload)
    elif kind in OPTIONAL:
        index, flags = struct.unpack_from('<II', payload)
        result, offset = {'object': index, 'flags': flags}, 8
        for name, mask, form in OPTIONAL[kind]:
            if not flags & mask:
                value, offset = read_fields([(name, form)], payload, offset)
                result.update(value)
    elif kind == 0x0602:
        schema = [('object', 'I'), ('flags', 'I'), ('rotation', '3f'), ('color', 'I')]
        result, offset = read_fields(schema, payload)
        if result['flags'] & 0x20:
            value, offset = read_fields([('intensity', 'f')], payload, offset)
            result.update(value)
    elif kind == 0x1901:
        index, count, padding = struct.unpack_from('<IHH', payload)
        result, offset = {'object': index, 'padding': padding, 'targets': []}, 8
        for _ in range(count):
            target, offset = read_fields([('model', 'I'), ('weight', 'f')], payload, offset)
            result['targets'].append(target)
    else:
        index, count = struct.unpack_from('<II', payload)
        result, offset = {'object': index, 'meshes': []}, 8
        for _ in range(count):
            count = struct.unpack_from('<I', payload, offset)[0]
            offset += 4
            if kind == 0x0802:
                if offset + pad4(count * 6) > len(payload):
                    raise ValueError('truncated vertex frame')
                vertices, padding, offset = positions(payload, offset, count)
                result['meshes'].append({'vertices': vertices, 'padding': padding.hex()})
            else:
                result['meshes'].append({'normals': list(struct.unpack_from(f'<{count}I', payload, offset))})
                offset += count * 4
    if offset != len(payload):
        raise ValueError('frame payload size mismatch')
    return result


def encode(kind, entry):
    if kind in FIXED:
        return write_fields(FIXED[kind], entry)
    if kind in OPTIONAL:
        flags = entry['flags']
        for name, mask, _ in OPTIONAL[kind]:
            flags = flags & ~mask if name in entry else flags | mask
        return struct.pack('<II', entry['object'], flags) + b''.join(
            write_fields([(name, form)], entry) for name, _, form in OPTIONAL[kind] if name in entry)
    if kind == 0x0602:
        flags = entry['flags'] | 0x20 if 'intensity' in entry else entry['flags'] & ~0x20
        schema = [('object', 'I'), ('flags', 'I'), ('rotation', '3f'), ('color', 'I')]
        if 'intensity' in entry:
            schema.append(('intensity', 'f'))
        return write_fields(schema, entry | {'flags': flags})
    if kind == 0x1901:
        return struct.pack('<IHH', entry['object'], len(entry['targets']), entry['padding']) + b''.join(
            write_fields([('model', 'I'), ('weight', 'f')], item) for item in entry['targets'])
    if kind not in (0x0802, 0x0803):
        raise ValueError('unknown frame kind')
    out = bytearray(struct.pack('<II', entry['object'], len(entry['meshes'])))
    for mesh in entry['meshes']:
        if kind == 0x0803:
            out += struct.pack(f'<I{len(mesh["normals"])}I', len(mesh['normals']), *mesh['normals'])
        else:
            vertices = mesh['vertices']
            data = b''.join(struct.pack('<3h', *row) for row in vertices)
            padding = bytes.fromhex(mesh['padding'])
            required = pad4(len(data)) - len(data)
            if len(padding) != required:
                if any(padding):
                    raise ValueError('vertex count changed: update nonzero frame padding')
                padding = bytes(required)
            out += struct.pack('<I', len(vertices)) + data + padding
    return bytes(out)
