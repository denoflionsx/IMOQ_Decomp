"""Anime chunk payloads as editable JSON, and back to identical bytes.

An Anime payload holds its object id, a frame count, and a word count, then a nested chunk stream:
object controllers (0x0102), then per-frame chunks, each frame introduced by F_Top. An object controller
names an object and has four tracks: position (x, y, z), rotation (Euler degrees, applied Z, then Y, then X),
scale (x, y, z), and alpha. A track is absent, one value, or keys of {frame, value}. Other chunks keep their
payload as hex.
"""
import json
import struct

from extract import CHUNKS
from f32 import f32s

TRACKS = (('position', 3), ('rotation', 3), ('scale', 3), ('alpha', 1))
NAMES = {**CHUNKS, 0x0102: 'Controller'}
TYPES = {name: kind for kind, name in NAMES.items()}


def decode_controller(payload):
    """{object, tracks} when the payload is exactly an object controller, else None."""
    target, modes = struct.unpack_from('<II', payload)
    if modes >> 12:
        return None
    cursor, tracks = 8, {}
    for index, (name, width) in enumerate(TRACKS):
        mode = (modes >> (index * 3)) & 7
        if mode == 1:
            tracks[name] = f32s(struct.unpack_from(f'<{width}f', payload, cursor))
            cursor += width * 4
        elif mode == 2:
            count = struct.unpack_from('<I', payload, cursor)[0]
            cursor += 4
            keys = []
            for _ in range(count):
                frame = struct.unpack_from('<I', payload, cursor)[0]
                keys.append([frame] + f32s(struct.unpack_from(f'<{width}f', payload, cursor + 4)))
                cursor += 4 + width * 4
            tracks[name] = {'keys': keys}
        elif mode:
            return None
    if cursor != len(payload) or any(v != v for t in tracks.values() for v in (t if isinstance(t, list) else sum(t['keys'], []))):
        return None  # trailing data or NaN, which JSON cannot carry exactly
    return {'object': target, 'tracks': tracks}


def encode_controller(entry):
    modes, body = 0, b''
    for index, (name, width) in enumerate(TRACKS):
        track = entry['tracks'].get(name)
        if isinstance(track, list):
            modes |= 1 << (index * 3)
            body += struct.pack(f'<{width}f', *track)
        elif track is not None:
            modes |= 2 << (index * 3)
            body += struct.pack('<I', len(track['keys']))
            body += b''.join(struct.pack(f'<I{width}f', int(key[0]), *key[1:]) for key in track['keys'])
    return struct.pack('<II', entry['object'], modes) + body


def decode(payload):
    animation, frames, words = struct.unpack_from('<III', payload)
    position, stop, chunks = 12, 12 + words * 4, []
    while position < stop:
        kind, tag, size = struct.unpack_from('<HHI', payload, position)
        body = payload[position + 8:position + 8 + size * 4]
        entry = None
        if kind == 0x0102:
            entry = decode_controller(body)
            if entry is not None:
                entry = {'type': 'Controller', **entry}
        elif kind == 0xFF01 and size == 1:
            entry = {'frame': struct.unpack('<I', body)[0]}
        if entry is None:
            entry = {'type': NAMES.get(kind, f'{kind:#06x}'), 'data': body.hex()}
        if tag != 0xCCCC:
            entry['tag'] = tag
        chunks.append(entry)
        position += 8 + size * 4
    if position != len(payload):
        raise ValueError('animation payload has trailing data')
    return {'animation': animation, 'frames': frames, 'chunks': chunks}


def encode(anim):
    body = bytearray()
    for entry in anim['chunks']:
        if 'frame' in entry:
            kind, data = 0xFF01, struct.pack('<I', entry['frame'])
        elif entry['type'] == 'Controller' and 'tracks' in entry:
            kind, data = 0x0102, encode_controller(entry)
        else:
            kind = TYPES.get(entry['type']) or int(entry['type'], 16)
            data = bytes.fromhex(entry['data'])
        body += struct.pack('<HHI', kind, entry.get('tag', 0xCCCC), len(data) // 4) + data
    return struct.pack('<III', anim['animation'], anim['frames'], len(body) // 4) + bytes(body)


def dumps(anim):
    """JSON with one line per chunk (and per key), so files stay readable and diffable."""
    lines = []
    for entry in anim['chunks']:
        if entry.get('type') == 'Controller' and 'tracks' in entry:
            tracks = []
            for name, track in entry['tracks'].items():
                if isinstance(track, list):
                    tracks.append(f'    "{name}": {json.dumps(track)}')
                else:
                    keys = ',\n'.join('      ' + json.dumps(key) for key in track['keys'])
                    tracks.append(f'    "{name}": {{"keys": [\n{keys}\n    ]}}')
            extra = ''.join(f', "{k}": {json.dumps(v)}' for k, v in entry.items() if k not in ('type', 'object', 'tracks'))
            lines.append(f'  {{"type": "Controller", "object": {entry["object"]}{extra}, "tracks": {{\n' + ',\n'.join(tracks) + '\n  }}')
        else:
            lines.append('  ' + json.dumps(entry))
    return (f'{{\n "animation": {anim["animation"]},\n "frames": {anim["frames"]},\n "chunks": [\n'
            + ',\n'.join(lines) + '\n ]\n}\n')
