"""Minimal PNG reading and writing for indexed and RGBA images, using only the standard library."""
import struct
import zlib

SIGNATURE = b'\x89PNG\r\n\x1a\n'


def _chunk(tag, payload):
    return struct.pack('>I', len(payload)) + tag + payload + struct.pack('>I', zlib.crc32(tag + payload))


def write_indexed(path, width, height, indices, palette):
    """indices: one byte per pixel, top row first; palette: [(r, g, b, a)]."""
    rows = b''.join(b'\0' + bytes(indices[y * width:(y + 1) * width]) for y in range(height))
    header = struct.pack('>IIBBBBB', width, height, 8, 3, 0, 0, 0)
    plte = b''.join(bytes(colour[:3]) for colour in palette)
    trns = bytes(colour[3] for colour in palette)
    path.write_bytes(SIGNATURE + _chunk(b'IHDR', header) + _chunk(b'PLTE', plte) + _chunk(b'tRNS', trns)
                     + _chunk(b'IDAT', zlib.compress(rows, 9)) + _chunk(b'IEND', b''))


def write_rgba(path, width, height, rgba):
    rows = b''.join(b'\0' + rgba[y * width * 4:(y + 1) * width * 4] for y in range(height))
    header = struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0)
    path.write_bytes(SIGNATURE + _chunk(b'IHDR', header) + _chunk(b'IDAT', zlib.compress(rows, 9)) + _chunk(b'IEND', b''))


def _paeth(a, b, c):
    p = a + b - c
    pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
    return a if pa <= pb and pa <= pc else b if pb <= pc else c


def read(path):
    """(width, height, pixels, palette): pixels are palette indices for indexed images, else RGBA bytes."""
    data = path.read_bytes()
    if data[:8] != SIGNATURE:
        raise ValueError(f'{path}: not a PNG')
    position, idat, palette, alpha = 8, b'', None, b''
    while position < len(data):
        length, tag = struct.unpack_from('>I4s', data, position)
        payload = data[position + 8:position + 8 + length]
        if tag == b'IHDR':
            width, height, depth, colour, _, _, interlace = struct.unpack('>IIBBBBB', payload)
        elif tag == b'PLTE':
            palette = [tuple(payload[i:i + 3]) for i in range(0, length, 3)]
        elif tag == b'tRNS':
            alpha = payload
        elif tag == b'IDAT':
            idat += payload
        position += 12 + length
    if interlace:
        raise ValueError(f'{path}: interlaced PNGs are not supported')
    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[colour]
    bits = depth * channels
    stride = (width * bits + 7) // 8
    step = max(1, bits // 8)
    raw, rows, previous = zlib.decompress(idat), [], bytearray(stride)
    for y in range(height):
        kind, row = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for x in range(stride):
            left = row[x - step] if x >= step else 0
            up, corner = previous[x], previous[x - step] if x >= step else 0
            row[x] = (row[x] + (0, left, up, (left + up) // 2, _paeth(left, up, corner))[kind]) & 0xFF
        rows.append(row)
        previous = row
    count, mask = width * channels, (1 << min(depth, 8)) - 1

    def samples(row):
        """A row's samples as bytes; 16-bit samples keep their high byte."""
        if depth >= 8:
            return row[::depth // 8][:count]
        per_byte = 8 // depth
        return bytes((row[i // per_byte] >> (8 - depth * (i % per_byte + 1))) & mask for i in range(count))
    if colour == 3:
        pixels = b''.join(samples(row) for row in rows)
        palette = [palette[i] + ((alpha[i],) if i < len(alpha) else (255,)) for i in range(len(palette))]
        return width, height, pixels, palette
    rgba = bytearray()
    for row in rows:
        values = samples(row)
        if depth < 8:  # greyscale only: scale levels to 0-255
            values = bytes(v * 255 // mask for v in values)
        for x in range(width):
            pixel = values[x * channels:(x + 1) * channels]
            if colour == 0:
                rgba += bytes((pixel[0],) * 3 + (255,))
            elif colour == 2:
                rgba += pixel + b'\xff'
            elif colour == 4:
                rgba += bytes((pixel[0],) * 3) + pixel[1:2]
            else:
                rgba += pixel
    return width, height, bytes(rgba), None
