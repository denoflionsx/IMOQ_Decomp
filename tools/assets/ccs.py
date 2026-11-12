"""Unpack CCS files into editable folders and pack them back to identical bytes.

A CCS folder holds ccs.json, which lists the file's chunks in order, plus:

  textures/<TEX name>.png        indexed image with its palette; mip levels as <name>.mip<n>.png
  palettes/<CLT name>.png        palettes no texture in the file uses, as a 1-pixel-high image
  models/<MDL name>.json         Model chunks: parts with one line per vertex (see model.py)
  collisions/<HIT name>.json     collision groups and paired triangle vertex blocks (see collision.py)
  animations/<ANM name>.json     Anime chunks: object controller tracks and frame chunks (see animation.py)
  frames.json, audio.wav         a cutscene's frame stream and its audio (see frames.py); short streams
                                 without audio stay in ccs.json as the Frame chunk's "stream"
  other.bin                      remaining chunks, referenced by offset and size (none on the retail disc)

The header (file name, version, frame count, scene sizes), objects, materials, clumps, and dummy positions are
decoded into ccs.json fields; object references are indices into the Index chunk's object list, which ccs.json
also holds. Palette alpha uses the PS2 range, where 0x80 is opaque; PNG alpha rescales it to 0-255.
"""
import json
import math
import struct
from pathlib import Path

import animation
import collision
import frames
import model
import png
import setup_chunks
import wav
from chunks import TAG, chunks, kind as chunk_kind, name as chunk_name
from f32 import f32, f32s


def alpha_to_png(alpha):
    return (alpha * 255 + 64) // 128


def alpha_from_png(alpha):
    return (alpha * 128 + 127) // 255


assert all(alpha_from_png(alpha_to_png(a)) == a for a in range(129))


def header_fields(payload):
    """ccStream::DecodeHeaderSection's fields: the file name, version, frame count, and each scene's size."""
    if len(payload) < 48 or payload[:4] != b'CCSF':
        return None
    version, padding, frame_max, scene_count = struct.unpack_from('<HHII', payload, 36)
    if len(payload) != 48 + scene_count * 4:
        return None
    fields = {'name': name_field(payload[4:36]), 'version': version, 'frames': frame_max,
              'scenes': list(struct.unpack_from(f'<{scene_count}I', payload, 48))}
    if padding:
        fields['padding'] = padding
    if name_bytes(fields['name']) != payload[4:36]:
        return None
    return fields


def name_field(field):
    """A 32-byte Index name. Object names end with a 16-bit index of the source file they came from."""
    text = field.split(b'\0')[0].decode('latin1')
    if field == text.encode('latin1').ljust(32, b'\0'):
        return text
    source = struct.unpack_from('<H', field, 30)[0]
    if field == text.encode('latin1').ljust(30, b'\0') + struct.pack('<H', source):
        return {'name': text, 'file': source}
    return {'name': text, 'raw': field.hex()}


def name_bytes(value):
    if isinstance(value, str):
        return value.encode('latin1').ljust(32, b'\0')
    if 'raw' in value:
        return bytes.fromhex(value['raw'])
    return value['name'].encode('latin1').ljust(30, b'\0') + struct.pack('<H', value['file'])


def floats(raw):
    """Little-endian float32 values, or None when a value would not survive JSON (NaN)."""
    values = struct.unpack(f'<{len(raw) // 4}f', raw)
    return None if any(math.isnan(v) for v in values) else f32s(values)


def safe_name(name, used):
    stem = ''.join(c if c.isalnum() or c in '_-.' else '_' for c in name) or 'unnamed'
    candidate, n = stem, 1
    while candidate.lower() in used:
        n += 1
        candidate = f'{stem}~{n}'
    used.add(candidate.lower())
    return candidate


TEXTURE_HEADER = struct.Struct('<IIIBBBBBBHHHI')  # ids, flag, psm, mipmap, aref, tw, th, fill, x, y, pixel words
CLUT_HEADER = struct.Struct('<IIBBBBHHI')  # id, blit group, flag, cpsm, two padding bytes, x, y, colour count


def texture_fields(header):
    """Decode_Texture's header fields that the images do not give (mip count, size, and pixel words)."""
    texture, clut, blit, flag, psm, mipmap, aref, tw, th, fill, x, y, words = TEXTURE_HEADER.unpack(header)
    fields = {'clut': clut, 'blit': blit, 'flag': flag, 'psm': psm, 'aref': aref, 'x': x, 'y': y}
    if fill != 0xCDCD:
        fields['fill'] = fill
    return fields


def texture_header(entry, mipmap, tw, th, words):
    return TEXTURE_HEADER.pack(entry['texture'], entry['clut'], entry['blit'], entry['flag'], entry['psm'], mipmap,
                               entry['aref'], tw, th, entry.get('fill', 0xCDCD), entry['x'], entry['y'], words)


def clut_fields(header):
    """Decode_Clut's header fields besides the colour count."""
    clut, blit, flag, cpsm, pad0, pad1, x, y, _ = CLUT_HEADER.unpack(header)
    fields = {'blit': blit, 'flag': flag, 'cpsm': cpsm, 'x': x, 'y': y}
    if pad0 or pad1:
        fields['padding'] = [pad0, pad1]
    return fields


def clut_header(entry, count):
    return CLUT_HEADER.pack(entry['clut'], entry['blit'], entry['flag'], entry['cpsm'], *entry.get('padding', (0, 0)),
                            entry['x'], entry['y'], count)


def decode_texture(payload, palette):
    """Texture payload: ids and header (28 bytes), pixels, then mip levels of (position, word count, pixels)."""
    psm, mips, wlog, hlog = payload[13], payload[14], payload[16], payload[17]
    words = struct.unpack_from('<I', payload, 24)[0]
    width, height, bits = 1 << wlog, 1 << hlog, 8 if psm == 0x13 else 4
    levels, position = [], 28
    for level in range(mips + 1):
        if level:
            position_word, words = struct.unpack_from('<II', payload, position)
            position += 8
        pixels = payload[position:position + words * 4]
        position += words * 4
        w, h = max(width >> level, 1), max(height >> level, 1)
        if bits == 8:
            rows = [pixels[y * w:(y + 1) * w] for y in range(h)]
        else:
            rows = [bytes((pixels[(y * w + x) >> 1] >> (4 * (x & 1))) & 0xF for x in range(w)) for y in range(h)]
        if len(pixels) != (w * h * bits + 7) // 8:
            return None  # padded or truncated pixel data: keep the chunk raw
        image = b''.join(reversed(rows))  # rows are stored bottom-up
        levels.append((w, h, image, None if not level else position_word))
    if position != len(payload):
        return None
    return levels, payload[:28]


def encode_pixels(image, width, height, bits):
    rows = [image[y * width:(y + 1) * width] for y in range(height)][::-1]
    if bits == 8:
        return b''.join(rows)
    flat = b''.join(rows)
    return bytes(flat[i] | (flat[i + 1] << 4) for i in range(0, len(flat), 2))


def unpack(data, directory):
    directory = Path(directory)
    directory.mkdir(parents=True, exist_ok=True)
    found = list(chunks(data))
    names = []
    palettes = {}
    for offset, kind, _, end in found:
        if kind == 0x0002:
            files, objects = struct.unpack_from('<II', data, offset + 8)
            base = offset + 16 + files * 32
            names = [data[base + i * 32:base + i * 32 + 32].split(b'\0')[0].decode('latin1') for i in range(objects)]
        elif kind == 0x0400:
            palettes[struct.unpack_from('<I', data, offset + 8)[0]] = offset
    texture_cluts = {struct.unpack_from('<I', data, offset + 12)[0] for offset, kind, _, _ in found if kind == 0x0300}

    def label(index):
        return names[index] if 0 <= index < len(names) else f'#{index}'
    used = {'textures': set(), 'palettes': set(), 'models': set(), 'animations': set(), 'collisions': set()}
    other, entries = bytearray(), []

    def raw(offset, end):
        if entries and 'raw' in entries[-1] and entries[-1]['raw'][0] + entries[-1]['raw'][1] == len(other):
            entries[-1]['raw'][1] += end - offset
        else:
            entries.append({'raw': [len(other), end - offset]})
        other.extend(data[offset:end])

    def write_file(folder, name, content):
        path = directory / folder / f'{safe_name(name, used[folder])}'
        path.parent.mkdir(exist_ok=True)
        path.write_bytes(content)
        return path.relative_to(directory).as_posix()

    def palette_colours(offset):
        count = struct.unpack_from('<I', data, offset + 24)[0]
        colours = [tuple(data[offset + 28 + i * 4:offset + 32 + i * 4]) for i in range(count)]
        return [(r, g, b, alpha_to_png(a)) for r, g, b, a in colours], count

    audio, stream = bytearray(), None
    for offset, kind, words, end in found:
        kind_word, tag, _ = struct.unpack_from('<HHI', data, offset)
        payload = data[offset + 8:end]
        if stream is not None:
            stream.append((kind_word, tag, offset + 8, end))
            continue
        entry = {'type': chunk_name(kind_word)}
        if tag != TAG:
            entry['tag'] = tag
        if words * 4 != len(payload):
            entry['words'] = words
        if kind_word == 0x0001 and header_fields(payload) is not None:
            entry.update(header_fields(payload))
        elif kind_word == 0x0003 and not payload:
            pass  # the Setup section marker; its chunks follow
        elif kind_word == 0x0002:
            files, objects = struct.unpack_from('<II', payload)
            entry['files'] = [name_field(payload[8 + i * 32:40 + i * 32]) for i in range(files)]
            base = 8 + files * 32
            entry['objects'] = [name_field(payload[base + i * 32:base + 32 + i * 32]) for i in range(objects)]
            if base + objects * 32 != len(payload):
                entry['tail'] = payload[base + objects * 32:].hex()
        elif kind_word in setup_chunks.KINDS:
            try:
                fields = setup_chunks.decode(kind_word, payload)
                if setup_chunks.encode(kind_word, fields) != payload:
                    raise ValueError('not reproducible')
                entry['fields'] = fields
            except (ValueError, struct.error):
                raw(offset, end)
                continue
        elif kind_word == 0x0300:
            texture, clut = struct.unpack_from('<II', payload)
            decoded = decode_texture(payload, palettes.get(clut))
            if decoded is None or clut not in palettes:
                raw(offset, end)
                continue
            levels, header = decoded
            colours, _ = palette_colours(palettes[clut])
            name = label(texture)
            entry['texture'] = texture
            fields = texture_fields(header)
            check = dict(entry, **fields)
            if texture_header(check, header[14], header[16], header[17], struct.unpack_from('<I', header, 24)[0]) == header:
                entry.update(fields)
            else:
                entry['header'] = header.hex()
            entry['images'] = []
            stem = safe_name(name, used['textures'])
            for level, (w, h, image, position_word) in enumerate(levels):
                path = directory / 'textures' / (f'{stem}.png' if not level else f'{stem}.mip{level}.png')
                path.parent.mkdir(exist_ok=True)
                png.write_indexed(path, w, h, image, colours)
                item = {'image': path.relative_to(directory).as_posix()}
                if level:
                    item['position'] = position_word
                entry['images'].append(item)
        elif kind_word == 0x0400:
            clut = struct.unpack_from('<I', payload)[0]
            colours, count = palette_colours(offset)
            if len(payload) != 20 + count * 4:
                raw(offset, end)
                continue
            entry['clut'] = clut
            fields = clut_fields(payload[:20])
            if clut_header(dict(entry, **fields), count) == payload[:20]:
                entry.update(fields)
            else:
                entry['header'] = payload[:20].hex()
            if clut not in texture_cluts:
                path = directory / 'palettes' / f'{safe_name(label(clut), used["palettes"])}.png'
                path.parent.mkdir(exist_ok=True)
                png.write_rgba(path, count, 1, b''.join(bytes(c) for c in colours))
                entry['palette'] = path.relative_to(directory).as_posix()
        elif kind_word == 0x0100 and len(payload) in (12, 16):
            values = struct.unpack(f'<{len(payload) // 4}I', payload)
            entry.update(zip(('object', 'parent', 'model', 'shadow'), values))
            entry['name'] = label(values[0])
        elif kind_word == 0x0200 and len(payload) == 16 and floats(payload[8:12]) is not None:
            material, texture, alpha, extra = struct.unpack('<IIfI', payload)
            entry.update(material=material, texture=texture, alpha=f32(alpha), crop_u=extra & 0xFFFF, crop_v=extra >> 16, name=label(material))
        elif kind_word == 0x0900 and len(payload) >= 8 and len(payload) == 8 + struct.unpack_from('<I', payload, 4)[0] * 4:
            clump, count = struct.unpack_from('<II', payload)
            entry.update(clump=clump, nodes=list(struct.unpack_from(f'<{count}I', payload, 8)), name=label(clump))
        elif kind_word in (0x1300, 0x1400) and floats(payload[4:]) is not None:
            values = floats(payload[4:])
            entry['object'] = struct.unpack_from('<I', payload)[0]
            entry['name'] = label(entry['object'])
            entry['position'] = values[:3]
            if kind_word == 0x1400:
                entry['rotation'] = values[3:]
        elif kind_word == 0x2200 and frames.decode_pcm(payload, frames.PCM_HEADER):
            blocks, samples = frames.decode_pcm(payload, frames.PCM_HEADER)
            entry.update(blocks=blocks, audio='audio.wav')
            audio.extend(samples)
        elif kind_word == 0x0005 and all(w * 4 == e - o - 8 for o, _, w, e in found if o > offset):
            # Every chunk after Frame belongs to the frame stream.
            entry['v'] = list(struct.unpack(f'<{len(payload) // 4}I', payload))
            stream, stream_entry = [], entry
        elif kind_word in (0x0700, 0x0800, 0x0B00) and payload:
            folder, codec = {0x0700: ('animations', animation), 0x0800: ('models', model), 0x0B00: ('collisions', collision)}[kind_word]
            name = label(struct.unpack_from('<I', payload)[0])
            try:
                text = codec.dumps(codec.decode(payload))
                if codec.encode(json.loads(text)) != payload:
                    raise ValueError('not reproducible')
                entry['data'] = write_file(folder, name + '.json', text.encode())
            except (ValueError, struct.error):
                entry['data'] = write_file(folder, name + '.bin', payload)
        else:
            raw(offset, end)
            continue
        entries.append(entry)
    if stream is not None:
        lines = frames.decode_frames(((k, t, data[s:e]) for k, t, s, e in stream), audio)
        if len(stream) < 16 and not any(k == 0x2201 for k, _, _, _ in stream):
            stream_entry['stream'] = list(lines)  # most files end with Frame and a single end marker
        else:
            stream_entry['frames'] = 'frames.json'
            frames.write(directory / 'frames.json', lines)
    if audio:
        wav.write(directory / 'audio.wav', bytes(audio), channels=2)
    if other:
        (directory / 'other.bin').write_bytes(other)
    (directory / 'ccs.json').write_text(json.dumps({'chunks': entries}, indent=1) + '\n')


def pack(directory):
    directory = Path(directory)
    manifest = json.loads((directory / 'ccs.json').read_text())
    other = (directory / 'other.bin').read_bytes() if (directory / 'other.bin').exists() else b''
    # Texture images carry their palettes; clut chunks take their colours from them.
    clut_colours = {}
    for entry in manifest['chunks']:
        if entry.get('type') == 'Texture':
            _, _, _, colours = png.read(directory / entry['images'][0]['image'])
            clut = entry['clut'] if 'header' not in entry else struct.unpack_from('<I', bytes.fromhex(entry['header']), 4)[0]
            clut_colours[clut] = colours
    audio = wav.read(directory / 'audio.wav', channels=2) if (directory / 'audio.wav').exists() else b''
    position = 0
    out = bytearray()
    for entry in manifest['chunks']:
        if 'raw' in entry:
            offset, size = entry['raw']
            out += other[offset:offset + size]
            continue
        kind = chunk_kind(entry['type'])
        if kind == 0x0001 and 'name' in entry:
            payload = b'CCSF' + name_bytes(entry['name']) + struct.pack(
                f'<HHII{len(entry["scenes"])}I', entry['version'], entry.get('padding', 0), entry['frames'],
                len(entry['scenes']), *entry['scenes'])
        elif kind == 0x0003 and set(entry) <= {'type', 'tag', 'words'}:
            payload = b''
        elif kind == 0x0002:
            payload = struct.pack('<II', len(entry['files']), len(entry['objects']))
            payload += b''.join(name_bytes(name) for name in entry['files'] + entry['objects'])
            payload += bytes.fromhex(entry.get('tail', ''))
        elif kind in setup_chunks.KINDS and 'fields' in entry:
            payload = setup_chunks.encode(kind, entry['fields'])
        elif kind == 0x0300:
            header = bytearray.fromhex(entry['header']) if 'header' in entry else bytearray(TEXTURE_HEADER.size)
            psm = header[13] if 'header' in entry else entry['psm']
            bits = 8 if psm == 0x13 else 4
            levels = []
            for level, item in enumerate(entry['images']):
                width, height, image, _ = png.read(directory / item['image'])
                if level == 0:
                    header[16], header[17] = width.bit_length() - 1, height.bit_length() - 1
                    header[14] = len(entry['images']) - 1
                levels.append((item, encode_pixels(image, width, height, bits)))
            struct.pack_into('<I', header, 24, len(levels[0][1]) // 4)
            if 'header' not in entry:
                header = texture_header(entry, header[14], header[16], header[17], len(levels[0][1]) // 4)
            payload = bytes(header) + levels[0][1]
            for item, pixels in levels[1:]:
                payload += struct.pack('<II', item['position'], len(pixels) // 4) + pixels
        elif kind == 0x0400:
            if 'palette' in entry:
                width, _, rgba, _ = png.read(directory / entry['palette'])
                colours = [tuple(rgba[i * 4:i * 4 + 4]) for i in range(width)]
            else:
                colours = clut_colours[entry['clut']]
            if 'header' in entry:
                header = bytes.fromhex(entry['header'])[:16] + struct.pack('<I', len(colours))
            else:
                header = clut_header(entry, len(colours))
            payload = header + b''.join(bytes((r, g, b, alpha_from_png(a))) for r, g, b, a in colours)
        elif kind == 0x0100:
            fields = [entry[k] for k in ('object', 'parent', 'model', 'shadow') if k in entry]
            payload = struct.pack(f'<{len(fields)}I', *fields)
        elif kind == 0x0200:
            crop = entry['extra'] if 'extra' in entry else entry['crop_u'] | (entry['crop_v'] << 16)
            payload = struct.pack('<IIfI', entry['material'], entry['texture'], entry['alpha'], crop)
        elif kind == 0x0900:
            payload = struct.pack(f'<II{len(entry["nodes"])}I', entry['clump'], len(entry['nodes']), *entry['nodes'])
        elif kind in (0x1300, 0x1400):
            values = entry['position'] + entry.get('rotation', [])
            payload = struct.pack(f'<I{len(values)}f', entry['object'], *values)
        elif kind == 0x2200 and 'blocks' in entry:
            size = entry['blocks'] * frames.BLOCK * 4
            payload = frames.encode_pcm(entry['blocks'], audio[position:position + size], frames.PCM_HEADER)
            position += size
        elif kind == 0x0005 and ('frames' in entry or 'stream' in entry):
            payload = struct.pack(f'<{len(entry["v"])}I', *entry['v'])
            out += struct.pack('<HHI', kind, entry.get('tag', TAG), len(payload) // 4) + payload
            lines = entry['stream'] if 'stream' in entry else frames.read(directory / entry['frames'])
            stream, position = frames.encode_frames(lines, audio, position)
            out += stream
            continue
        elif kind in (0x0700, 0x0800, 0x0B00):
            path = directory / entry['data']
            if path.suffix == '.json':
                payload = {0x0700: animation, 0x0800: model, 0x0B00: collision}[kind].encode(json.loads(path.read_text()))
            else:
                payload = path.read_bytes()
        else:
            raise ValueError(f'{directory}: cannot pack chunk {entry}')
        words = entry.get('words', len(payload) // 4)
        out += struct.pack('<HHI', kind, entry.get('tag', TAG), words) + payload
    return bytes(out)
