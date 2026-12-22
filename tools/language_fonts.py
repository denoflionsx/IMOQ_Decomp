"""Pack both sizes of each used retail glyph into four shades of ink."""
import collections
import re
import struct


# File offsets of the small and large fonts in the Quarantine executables.
FONTS = {
    'us': (0xF6680, 0xF3200),
    'pal': (0x101F80, 0xFAF00),
    'jp': (0x115780, 0x173880),
    'extra': (0x224180, 0x21B800),
    'kr': (0xF3600, 0x155D00),
}
# Japanese glyphs outside the contiguous JIS rows, in the order of extendedFont.
EXTRA_CODES = bytes.fromhex("""
    e4a9 e748 e5e1 994e e6d1 e17a 9db9 e0f8 9a67 9fad ea69 9aba e8a6 e183 e3c4 e387
    99ef 9a4c e1fb e08a 99e1 e080 9c66 9c72 e5eb e359 e477 e590 e592 e58e e59e e595
    9e86 e9eb 9e4f 9aee e34a e581 9a6a 9980 e7eb e666 e0a3 ea61 998b e6f8 e757 e485
    99ea e944 9d9e 9d7c 9a6b e587 e3a9 e0c9 e0d3 e978 e753 e74f 9b5a 9fe9 e6d2 9968
    9d43 e249 9e77 9c41 e056 e282 e8b9 9ef2 9c70 9c6a 98eb e1d5 9bb3 99f4 9a4b 9f4e
    9ff9 9b9b 9c63 e774 e36b e3e8 9faf e472 9d66 9de3 9cd4 e1c1
""")
EXTENDED = {pair[0]: index for index, pair in enumerate(struct.iter_unpack('>H', EXTRA_CODES), 26)}
EXTENDED.update({0x83A2: 0, 0x83A9: 1, 0x83B0: 2, 0x83B6: 3, 0x83A6: 4})
JAPANESE = re.compile(rb'%[0-9A-P]|[\x81-\x9f\xe0-\xfc].', re.S)
KOREAN = re.compile(rb'[\x80-\xff].', re.S)
GLYPH_BYTES = 2 + 16 * 4 + 20 * 5


def bitmap(data, offset, slot, width, height, font):
    stride = width * 8
    start = offset + (slot // 16) * stride * height + (slot % 16) * (width // 2)
    rows = bytearray()
    for row in range(height):
        pixels = 0
        for column in range(width):
            pair = data[start + row * stride + column // 2]
            ink = (pair >> (4 * (column % 2))) & 15
            if font == 'us':
                shade = (ink + 2) // 5
            elif font == 'pal':
                shade = 3 if ink else 0
            else:
                shade = min(3, ink // 3)
            pixels |= shade << (2 * column)
        rows.extend(pixels.to_bytes(height // 4, 'little'))
    return rows


class Fonts:
    def __init__(self, images):
        self.images = images
        self.glyphs = {}
        self.used = collections.defaultdict(set)
        self.pixels = bytearray(256 * GLYPH_BYTES)
        if 'us' in images or 'pal' in images:
            for slot in range(112):
                if 'us' in images:
                    self.latin('us', slot, slot, slot, 0xFC620, 0xFC520)
                else:
                    self.latin('pal', slot, slot, slot, 0x10A000, 0x109E00)
        if 'pal' in images:
            for code in (0x8C, 0x9C, *range(0xA1, 0x100)):
                large = code - (0x21 if 0xA1 <= code < 0xB0 else 0x20)
                small = large ^ 1 if code in (0xC8, 0xC9) else large
                self.latin('pal', code, small, large, 0x10A000, 0x109E00)
        self.keyboards = self.name_keys()
        if not ('us' in images or 'pal' in images):
            self.half_width('jp' if 'jp' in images else 'kr')
        if 'pal' not in images:
            # Accented letters can survive in names saved on a PAL-enabled disc.
            mark = (ord('?') - 32) * GLYPH_BYTES
            self.pixels[128 * GLYPH_BYTES:256 * GLYPH_BYTES] = self.pixels[mark:mark + GLYPH_BYTES] * 128

    def half_width(self, language):
        # The CJK discs use full-width letters even for Latin names.
        encoding = 'cp932' if language == 'jp' else 'cp949'
        symbols = 'ΔΘΛΣΩ△□○×↑↓←→★☆●■'
        for code in range(0x20, 0x90):
            char = chr(code + 0xFEE0) if code < 127 else symbols[code - 127]
            if code == 32:
                char = '　'
            if language == 'jp':
                char = {'＂': '”', '＇': '’', '－': '−', '～': '〜'}.get(char, char)
            pair = self.encode(language, char.encode(encoding))
            offset = (256 + (pair[0] - 0x84) * 216 + pair[1] - 0x28) * GLYPH_BYTES
            glyph = bytearray((1, 2))
            start = offset + 2
            for rows, stride in ((16, 4), (20, 5)):
                for _ in range(rows):
                    pixels = int.from_bytes(self.pixels[start:start + stride], 'little')
                    pairs = [max(value & 3, value >> 2) for value in ((pixels >> shift) & 15 for shift in range(0, stride * 8, 4))]
                    glyph.extend(sum(pair << (2 * i) for i, pair in enumerate(pairs)).to_bytes(stride, 'little'))
                    start += stride
            pos = (code - 32) * GLYPH_BYTES
            self.pixels[pos:pos + GLYPH_BYTES] = glyph

    def name_keys(self):
        pages = {}
        if 'pal' in self.images:
            accents = 'ÀÁÂÃÄÅÆÇÈÉÊËÌÍÎÏÐÑÒÓÔÕÖØÙÚÛÜÝÞŒß'
            pages['pal'] = b''.join(self.encode('pal', ch.encode('cp1252')).ljust(2) for ch in accents + accents[:-1].lower() + 'ÿ¡¿').ljust(180)

        # Reserve the same codes for saved names even if one region is absent.
        if 'jp' in self.images or 'kr' in self.images:
            kana = ('あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほ'
                    'まみむめもや　ゆ　よらりるれろわ　を　んぁぃぅぇぉゃゅょっー'
                    'がぎぐげござじずぜぞだぢづでどばびぶべぼぱぴぷぺぽ　　ゎゐゑ')
            katakana = ''.join(chr(ord(c) + 96) if 'ぁ' <= c <= 'ん' else c for c in kana)
            keys = self.encode('jp', (kana + katakana[:-5] + 'ヵヶヴヰヱ').encode('cp932')).replace(self.glyph('jp', 0), b'  ')
            # JIS X 0208 level 1 and KS X 1001 Hangul in their retail font order.
            kanji = b''.join(self.glyph('jp', 464 + index) for index in range(2965))
            hangul = b''.join(self.glyph('kr', row * 96 + column) for row in range(12, 37) for column in range(94))
            pages['jp'] = keys + kanji.ljust(33 * 180)
            pages['kr'] = hangul.ljust(27 * 180)
        return pages

    def latin(self, font, code, small, large, small_widths, large_widths):
        data = self.images[font]
        first, second = FONTS[font]
        glyph = bytearray((data[small_widths + 2 * small], data[large_widths + 2 * large]))
        glyph.extend(bitmap(data, first, small, 8, 16, font))
        glyph.extend(bitmap(data, second, large, 12, 20, font))
        self.pixels[code * GLYPH_BYTES:(code + 1) * GLYPH_BYTES] = glyph

    def glyph(self, font, slot):
        if (font, slot) in self.glyphs:
            return self.glyphs[font, slot]
        row, column = divmod(len(self.glyphs), 216)
        if row >= 28:
            raise ValueError('Too many double-byte glyphs')
        code = bytes((0x84 + row, 0x28 + column))
        self.glyphs[font, slot] = code
        data = self.images.get('jp' if font == 'extra' else font)
        if not data:
            self.pixels.extend(bytes(GLYPH_BYTES))
            return code
        first, second = FONTS[font]
        self.pixels.extend((2, 4))
        self.pixels.extend(bitmap(data, first, slot, 14, 16, font))
        self.pixels.extend(bitmap(data, second, slot, 20, 20, font))
        return code

    def remember(self, language, text):
        for high, low in re.findall(rb'[\x84-\x9f].', text, re.S):
            self.used[language].add((high - 0x84) * 216 + low - 0x28)
        return text

    def resident(self, language):
        data = bytearray(len(self.glyphs) * 4)
        for slot in sorted(self.used['shared'] | self.used[language]):
            struct.pack_into('<I', data, slot * 4, len(data))
            offset = (256 + slot) * GLYPH_BYTES
            pixels = self.pixels[offset + 2:offset + GLYPH_BYTES]
            # A presence bit per byte omits transparent pixels from the resident font.
            mask = sum(1 << index for index, value in enumerate(pixels) if value)
            data.extend(mask.to_bytes((len(pixels) + 7) // 8, 'little'))
            data.extend(filter(None, pixels))
        return data

    def japanese(self, match):
        high, low = match[0]
        code = high * 256 + low
        # These characters have no bitmap in the retail font.
        if code == 0x9CDF:
            return self.encode('jp', 'つ'.encode('cp932'))
        if code == 0x9C92:
            return self.encode('jp', 'こう'.encode('cp932'))
        if code == 0x8773:
            return b'kg'
        if high == ord('%'):
            index = low - (48 if low <= 57 else 55)
        elif code in EXTENDED:
            index = EXTENDED[code]
        else:
            row = (high - 0x81) * 2 + (low >= 0x9F)
            column = low - (0x40 if low < 0x7F else 0x41 if low < 0x9F else 0x9F)
            slot = row * 94 + column - (946 if row >= 5 else 0)
            if not 0 <= slot < 3440:
                raise ValueError(f'Unsupported Shift JIS glyph {code:04X}')
            return self.glyph('jp', slot)

        record = struct.unpack_from('<6h', self.images['jp'], 0x22D170 + 12 * index)
        return b''.join(self.glyph('extra', slot) for slot in record[1:1 + record[0]])

    def korean(self, match):
        if match[0] == b'\x9e\x88':
            return self.encode('kr', '엿'.encode('cp949'))
        if match[0] == b'\x89B':
            return self.encode('kr', '덧'.encode('cp949'))
        high, low = match[0]
        if not (0xA1 <= high <= 0xC8 and 0xA1 <= low <= 0xFE and not 0xAD <= high <= 0xAF):
            raise ValueError(f'Unsupported Korean glyph {high:02X}{low:02X}')
        row = high - 0xA1 - (3 if high >= 0xB0 else 0)
        return self.glyph('kr', row * 96 + low - 0xA1)

    def encode(self, language, text):
        if language == 'jp':
            return JAPANESE.sub(self.japanese, text)
        if language == 'kr':
            return KOREAN.sub(self.korean, text)
        return text.replace(b'\x8c', b'\x80').replace(b'\x9c', b'\x82')
