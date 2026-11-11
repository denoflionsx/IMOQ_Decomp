"""Cutscene frame streams and their audio.

A streamed CCS file (STREAM/*.tmp) has a Frame chunk after its setup chunks, then every frame's chunks to the
end of the file: F_Top (frame number), camera, lights, object transforms, materials, morph weights, and F_Pcm
audio. ccs.json keeps the Frame chunk and refers to:

  frames.json   one line per chunk after Frame. F_Top is {"frame": n}; F_Pcm is {"pcm": blocks} with its audio
                in audio.wav. Recovered frame records have {"type": name, "fields": {...}}. Others retain
                {"type": name, "v": [words]}, each word an integer or an ordinary float32.
  audio.wav     16-bit stereo at 48 kHz: the Pcm setup chunk's samples, then each F_Pcm chunk's in order.

Audio is stored in blocks of 256 samples per channel, left and right alternating. The Pcm chunk holds
{0, 0x11000, blocks per channel, 256} and F_Pcm {0, 18 << 16 | blocks per channel, 256}; a cutscene plays
about 1,600 samples per channel per frame (30 frames per second), so F_Pcm chunks hold 6 or 7 blocks.
Changing the audio's length is not supported: each chunk takes the same number of blocks back.
"""
import json
import math
import struct

import chunks
import frame_chunks
from f32 import f32

BLOCK = 256  # samples per channel in each block
PCM_HEADER = (0, 0x11000)  # the Pcm setup chunk's first two words
F_PCM_HEADER = (0, 18)  # an F_Pcm chunk's first word and the high half of its second


def word_value(word):
    """An int, or a float when the word reads as a float32 of ordinary size. Small integers are denormal floats,
    so they stay integers."""
    value = struct.unpack('<f', struct.pack('<I', word))[0]
    if word and math.isfinite(value) and 1e-30 <= abs(value) <= 1e30:
        return f32(value)
    return word


def value_word(value):
    return struct.unpack('<I', struct.pack('<f', value))[0] if isinstance(value, float) else value


def blocks_to_frames(data, blocks):
    """Interleaved stereo PCM bytes from `blocks` left/right block pairs."""
    samples = struct.unpack(f'<{blocks * 2 * BLOCK}h', data)
    left = [s for b in range(blocks) for s in samples[2 * b * BLOCK:(2 * b + 1) * BLOCK]]
    right = [s for b in range(blocks) for s in samples[(2 * b + 1) * BLOCK:(2 * b + 2) * BLOCK]]
    return struct.pack(f'<{len(left) * 2}h', *(s for pair in zip(left, right) for s in pair))


def frames_to_blocks(data):
    samples = struct.unpack(f'<{len(data) // 2}h', data)
    left, right = samples[0::2], samples[1::2]
    out = []
    for b in range(len(left) // BLOCK):
        out += left[b * BLOCK:(b + 1) * BLOCK] + right[b * BLOCK:(b + 1) * BLOCK]
    return struct.pack(f'<{len(out)}h', *out)


def decode_pcm(payload, header):
    """(blocks, interleaved stereo bytes) for a Pcm or F_Pcm payload with the expected header, else None."""
    if header is PCM_HEADER:  # four header words
        if len(payload) < 16:
            return None
        w0, w1, blocks, size = struct.unpack_from('<4I', payload)
        start, ok = 16, (w0, w1) == header
    else:
        if len(payload) < 12:
            return None
        w0, w1, size = struct.unpack_from('<3I', payload)
        blocks, start, ok = w1 & 0xFFFF, 12, (w0, w1 >> 16) == header
    if not ok or size != BLOCK or len(payload) != start + blocks * 2 * BLOCK * 2:
        return None
    return blocks, blocks_to_frames(payload[start:], blocks)


def encode_pcm(blocks, audio, header):
    data = frames_to_blocks(audio)
    if header is PCM_HEADER:
        return struct.pack('<4I', *header, blocks, BLOCK) + data
    return struct.pack('<3I', header[0], header[1] << 16 | blocks, BLOCK) + data


def decode_frames(chunk_list, audio):
    """frames.json lines from (kind, tag, payload) chunks, one at a time; F_Pcm samples are appended to audio."""
    for kind, tag, payload in chunk_list:
        entry = None
        if kind == 0xFF01 and len(payload) == 4:
            entry = {'frame': struct.unpack('<I', payload)[0]}
        elif kind == 0x2201:
            decoded = decode_pcm(payload, F_PCM_HEADER)
            if decoded:
                entry = {'pcm': decoded[0]}
                audio.extend(decoded[1])
        if entry is None and kind in frame_chunks.KINDS:
            try:
                fields = frame_chunks.decode(kind, payload)
                if frame_chunks.encode(kind, fields) == payload:
                    entry = {'type': chunks.name(kind), 'fields': fields}
            except (ValueError, struct.error):
                pass
        if entry is None:
            entry = {'type': chunks.name(kind),
                     'v': [word_value(w) for w in struct.unpack(f'<{len(payload) // 4}I', payload)]}
            if len(payload) % 4:
                entry['tail'] = payload[len(payload) // 4 * 4:].hex()
        if tag != chunks.TAG:
            entry['tag'] = tag
        yield entry


def encode_frames(lines, audio, position):
    """Chunk bytes for frames.json lines, taking F_Pcm samples from audio at position; returns (bytes, position)."""
    out = bytearray()
    for entry in lines:
        if 'frame' in entry:
            kind, payload = 0xFF01, struct.pack('<I', entry['frame'])
        elif 'pcm' in entry:
            size = entry['pcm'] * BLOCK * 4
            kind, payload = 0x2201, encode_pcm(entry['pcm'], audio[position:position + size], F_PCM_HEADER)
            position += size
        elif 'fields' in entry:
            kind = chunks.kind(entry['type'])
            payload = frame_chunks.encode(kind, entry['fields'])
        else:
            kind = chunks.kind(entry['type'])
            payload = struct.pack(f'<{len(entry["v"])}I', *map(value_word, entry['v'])) + bytes.fromhex(entry.get('tail', ''))
        out += struct.pack('<HHI', kind, entry.get('tag', chunks.TAG), len(payload) // 4) + payload
    return bytes(out), position


def write(path, lines):
    """Write frames.json as a JSON array with one line per chunk, without holding the lines in memory."""
    with open(path, 'w') as file:
        file.write('[')
        for index, line in enumerate(lines):
            file.write((',\n' if index else '\n') + json.dumps(line, separators=(',', ':')))
        file.write('\n]\n')


def read(path):
    """frames.json lines one at a time, relying on write()'s one-chunk-per-line layout when it holds."""
    with open(path) as file:
        text = file.readline()
        if text.strip() != '[':
            yield from json.loads(text + file.read())  # reformatted by hand: read it whole
            return
        for text in file:
            text = text.strip().rstrip(',')
            if text and text != ']':
                yield json.loads(text)
