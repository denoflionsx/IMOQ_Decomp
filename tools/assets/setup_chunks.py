"""Named CCS setup records, following ccStream's recovered Decode_* loaders.

Object numbers refer to the CCS Index. Flags and padding retain their stored values;
unknown bit meanings are not inferred. Variable records derive their counts when packed.
"""
import math
import struct

from f32 import f32

FIELDS = {
    0x0500: [('camera', 'I')],
    0x0600: [('light', 'I'), ('kind', 'h'), ('padding', 'H')],
    0x0A00: [('object', 'I'), ('parent', 'I'), ('linked_object', 'I')],
    0x0C00: [('bbox', 'I'), ('model', 'I'), ('minimum', '3f'), ('maximum', '3f')],
    0x0D00: [('particle', 'I'), ('parent', 'I'), ('kind', 'H'), ('padding', 'H')],
    0x1100: [('framebuffer', 'I'), ('kind', 'B'), ('padding', '3s'), ('x', 'H'), ('y', 'H'), ('width', 'H'), ('height', 'H')],
    0x1800: [('shadow', 'I'), ('buffer_x', 'H'), ('buffer_y', 'H'), ('buffer_width', 'H'), ('buffer_height', 'H'),
             ('depth_x', 'H'), ('depth_y', 'H'), ('multi', 'B'), ('shift', 'B'), ('padding', 'H'), ('length', 'f')],
    0x1900: [('morpher', 'I'), ('model', 'I')],
    0x2000: [('object', 'I'), ('succession', 'I'), ('modifier', 'I'), ('layer', 'I'), ('shadow_layer', 'I')],
}
EFFECT = [('effect', 'I'), ('texture', 'I'), ('flags', 'H'), ('depth_offset', 'h'), ('alpha_reference', 'B'), ('padding', 'B'),
          ('pattern_count', 'H'), ('x0', 'f'), ('y0', 'f'), ('x1', 'f'), ('y1', 'f'), ('width', 'H'), ('height', 'H')]
PATTERN = [('u', 'H'), ('v', 'H'), ('transparency', 'H'), ('padding', 'H')]
PAGE = [('x', 'B'), ('y', 'B'), ('width', 'B'), ('height', 'B'), ('kind', 'B'), ('padding', '3s')]
LAYER = [('kind', 'B'), ('padding', '3s'), ('object', 'I')]
KINDS = set(FIELDS) | {0x0E00, 0x1000, 0x1200, 0x1700}


def read_fields(fields, payload, offset=0):
    result = {}
    for name, form in fields:
        values = struct.unpack_from('<' + form, payload, offset)
        offset += struct.calcsize('<' + form)
        if form.endswith('f'):
            if not all(math.isfinite(value) for value in values):
                raise ValueError('non-finite setup value')
            values = tuple(f32(value) for value in values)
        result[name] = values[0].hex() if form.endswith('s') else values[0] if len(values) == 1 else list(values)
    return result, offset


def write_fields(fields, values):
    result = bytearray()
    for name, form in fields:
        value = values[name]
        if form.endswith('s'):
            value = bytes.fromhex(value)
            if len(value) != struct.calcsize('<' + form):
                raise ValueError('incorrect padding length')
        arguments = value if isinstance(value, list) else [value]
        if form.endswith('f') and not all(math.isfinite(v) for v in arguments):
            raise ValueError('non-finite setup value')
        result += struct.pack('<' + form, *arguments)
    return bytes(result)


def decode(kind, payload):
    if kind in FIELDS:
        result, offset = read_fields(FIELDS[kind], payload)
    elif kind == 0x0E00:
        result, offset = read_fields(EFFECT, payload)
        count = result.pop('pattern_count')
        result['patterns'] = []
        for _ in range(count):
            pattern, offset = read_fields(PATTERN, payload, offset)
            result['patterns'].append(pattern)
    elif kind == 0x1000:
        index, count = struct.unpack_from('<II', payload)
        result = {'blit_group': index, 'textures': list(struct.unpack_from(f'<{count}I', payload, 8))}
        offset = 8 + count * 4
    else:
        if kind == 0x1200:
            index, count = struct.unpack_from('<II', payload)
            result, offset, field, schema = {'framebuffer': index}, 8, 'pages', PAGE
        elif kind == 0x1700:
            count, padding = struct.unpack_from('<HH', payload)
            result, offset, field, schema = {'padding': padding}, 4, 'layers', LAYER
        else:
            raise ValueError('unknown setup record')
        result[field] = []
        for _ in range(count):
            item, offset = read_fields(schema, payload, offset)
            result[field].append(item)
    if offset != len(payload):
        raise ValueError('setup payload size mismatch')
    return result


def encode(kind, entry):
    if kind in FIELDS:
        return write_fields(FIELDS[kind], entry)
    if kind == 0x0E00:
        return write_fields(EFFECT, entry | {'pattern_count': len(entry['patterns'])}) + b''.join(
            write_fields(PATTERN, item) for item in entry['patterns'])
    if kind == 0x1000:
        return struct.pack(f'<II{len(entry["textures"])}I', entry['blit_group'], len(entry['textures']), *entry['textures'])
    if kind == 0x1200:
        return struct.pack('<II', entry['framebuffer'], len(entry['pages'])) + b''.join(write_fields(PAGE, item) for item in entry['pages'])
    if kind == 0x1700:
        return struct.pack('<HH', len(entry['layers']), entry['padding']) + b''.join(write_fields(LAYER, item) for item in entry['layers'])
    raise ValueError('unknown setup record')
