"""Anime chunk payloads as editable JSON, and back to identical bytes.

An Anime payload holds its object id, a frame count, and a word count, then a nested chunk stream:
object, material, and light controllers, then per-frame chunks, each frame introduced by F_Top. An object controller
names an object and has four tracks: position (x, y, z), rotation (Euler degrees, applied Z, then Y, then X),
scale (x, y, z), and alpha. Material controllers hold U/V; lights hold transform, packed color, intensity,
and attenuation/cone tracks. Tracks are absent, fixed values, or keys of {frame, values}. Named frame
records use frame_chunks.py; unsupported records keep their payload as hex.
"""
import json
import math
import struct

import frame_chunks

import chunks
from f32 import f32s

TRACKS = (('position', 3), ('rotation', 3), ('scale', 3), ('alpha', 1))


# Slot numbers are the three-bit fields of the stored controller flag word.
LIGHT_TRACKS = (('position', 0, '3f'), ('rotation', 1, '3f'), ('color', 2, 'I'), ('intensity', 3, 'f'),
                ('far_down_start', 4, 'f'), ('far_down_end', 5, 'f'), ('hot_spot', 6, 'f'), ('fall_off', 7, 'f'))
CONTROLLERS = {
    0x0102: tuple((name, slot, f'{width}f') for slot, (name, width) in enumerate(TRACKS)),
    0x0202: (('u', 0, 'f'), ('v', 1, 'f')),
    0x0603: tuple(track for track in LIGHT_TRACKS if track[1] in (1, 2, 3)),
    0x0605: LIGHT_TRACKS,
    0x0607: LIGHT_TRACKS,
    0x0609: tuple(track for track in LIGHT_TRACKS if track[1] in (0, 2, 3, 4, 5)),
}


def decode_controller(payload, kind=0x0102):
    """Named fixed/keyed tracks, or None for unsupported modes, non-finite values, or trailing bytes."""
    try:
        target, modes = struct.unpack_from('<II', payload)
        cursor, tracks = 8, {}
        for name, slot, form in CONTROLLERS[kind]:
            mode = (modes >> (slot * 3)) & 7
            width = struct.calcsize('<' + form)

            def values(offset):
                result = struct.unpack_from('<' + form, payload, offset)
                if form.endswith('f'):
                    if not all(math.isfinite(v) for v in result):
                        raise ValueError('non-finite controller value')
                    result = f32s(result)
                return list(result)

            if mode == 1:
                tracks[name] = values(cursor)
                cursor += width
            elif mode == 2:
                count = struct.unpack_from('<I', payload, cursor)[0]
                cursor += 4
                if not count or cursor + count * (4 + width) > len(payload):
                    return None
                keys = []
                for _ in range(count):
                    frame = struct.unpack_from('<I', payload, cursor)[0]
                    keys.append([frame] + values(cursor + 4))
                    cursor += 4 + width
                tracks[name] = {'keys': keys}
            elif mode:
                return None
        if cursor != len(payload):
            return None
        return {'object': target, 'flags': modes, 'tracks': tracks}
    except (struct.error, ValueError):
        return None


def encode_controller(entry, kind=0x0102):
    modes, body = entry.get('flags', 0), b''
    schema = CONTROLLERS[kind]
    if set(entry['tracks']) - {name for name, _, _ in schema}:
        raise ValueError('unknown controller track')
    for name, slot, form in schema:
        modes &= ~(7 << (slot * 3))
        track = entry['tracks'].get(name)

        def packed(values):
            if form.endswith('f') and not all(math.isfinite(v) for v in values):
                raise ValueError('non-finite controller value')
            return struct.pack('<' + form, *values)
        if isinstance(track, list):
            modes |= 1 << (slot * 3)
            body += packed(track)
        elif track is not None:
            if not track['keys']:
                raise ValueError('a keyed track must contain a key')
            modes |= 2 << (slot * 3)
            body += struct.pack('<I', len(track['keys']))
            body += b''.join(struct.pack('<I', key[0]) + packed(key[1:]) for key in track['keys'])
    return struct.pack('<II', entry['object'], modes) + body


def decode(payload):
    animation, frames, words = struct.unpack_from('<III', payload)
    position, stop, entries = 12, 12 + words * 4, []
    while position < stop:
        kind, tag, size = struct.unpack_from('<HHI', payload, position)
        body = payload[position + 8:position + 8 + size * 4]
        entry = None
        if kind in CONTROLLERS:
            entry = decode_controller(body, kind)
            if entry is not None:
                entry = {'type': chunks.name(kind), **entry}
        elif kind == 0xFF01 and size == 1:
            entry = {'frame': struct.unpack('<I', body)[0]}
        if entry is None and kind in frame_chunks.KINDS:
            try:
                fields = frame_chunks.decode(kind, body)
                if frame_chunks.encode(kind, fields) == body:
                    entry = {'type': chunks.name(kind), 'fields': fields}
            except (ValueError, struct.error):
                pass
        if entry is None:
            entry = {'type': chunks.name(kind), 'data': body.hex()}
        if tag != chunks.TAG:
            entry['tag'] = tag
        entries.append(entry)
        position += 8 + size * 4
    if position != len(payload):
        raise ValueError('animation payload has trailing data')
    return {'animation': animation, 'frames': frames, 'chunks': entries}


def encode(anim):
    body = bytearray()
    for entry in anim['chunks']:
        if 'frame' in entry:
            kind, data = 0xFF01, struct.pack('<I', entry['frame'])
        elif 'tracks' in entry:
            kind = chunks.kind(entry['type'])
            data = encode_controller(entry, kind)
        elif 'fields' in entry:
            kind = chunks.kind(entry['type'])
            data = frame_chunks.encode(kind, entry['fields'])
        else:
            kind = chunks.kind(entry['type'])
            data = bytes.fromhex(entry['data'])
        body += struct.pack('<HHI', kind, entry.get('tag', chunks.TAG), len(data) // 4) + data
    return struct.pack('<III', anim['animation'], anim['frames'], len(body) // 4) + bytes(body)


def dumps(anim):
    """JSON with one line per chunk (and per key), so files stay readable and diffable."""
    lines = []
    for entry in anim['chunks']:
        if 'tracks' in entry:
            tracks = []
            for name, track in entry['tracks'].items():
                if isinstance(track, list):
                    tracks.append(f'    "{name}": {json.dumps(track)}')
                else:
                    keys = ',\n'.join('      ' + json.dumps(key) for key in track['keys'])
                    tracks.append(f'    "{name}": {{"keys": [\n{keys}\n    ]}}')
            extra = ''.join(f', "{k}": {json.dumps(v)}' for k, v in entry.items() if k not in ('type', 'object', 'tracks'))
            lines.append(f'  {{"type": {json.dumps(entry["type"])}, "object": {entry["object"]}{extra}, "tracks": {{\n' + ',\n'.join(tracks) + '\n  }}')
        else:
            lines.append('  ' + json.dumps(entry))
    return (f'{{\n "animation": {anim["animation"]},\n "frames": {anim["frames"]},\n "chunks": [\n'
            + ',\n'.join(lines) + '\n ]\n}\n')
