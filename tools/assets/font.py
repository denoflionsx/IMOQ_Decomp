"""The executable's bitmap fonts (main's vu/ data) and the English fonts' glyph spacing (system/font.cpp).

Each font is a 4-bit sheet, 16 glyph cells wide, stored row by row with the left pixel in the low nibble.
FONT/<font>.png holds the sheet as a 16-colour indexed image: index 0 is the background and 15 full ink, and the
grey palette only previews the levels the game's CLUT gives them. Editors that save greyscale or RGB keep the
levels as grey values in steps of 17.

ef8x16 and ef12x20 are the English fonts ccKanji::Extract copies from; their cells follow ASCII from 0x20, and
"%0"-"%9" and "%A" onward select the cells after 0x5F. FONT/spacing.json gives each cell the pixels Extract
trims from its advance (englishFontOfsS for ef8x16, englishFontOfsL for ef12x20). The kanji fonts (kf*, kfa*)
list JIS X 0208 in order with the unassigned codes left out; this executable does not reference them.

Packing writes the sheets as assets/main/vu/<font>.databin.bin under the override directory, which
`configure.py --override` assembles in place of splat's retail extraction, and regenerates system/font_spacing.inc.
"""
import json
from pathlib import Path

from elftools.elf.elffile import ELFFile

import png
from executable import read_address, symbol, symbol_bytes, write_include

# Glyph cell width, height, and count.
FONTS = {
    'kf14x16': (14, 16, 3440),
    'kf20x20': (20, 20, 3440),
    'kfa20x20': (20, 20, 176),
    'kfa14x16': (14, 16, 176),
    'ef12x20': (12, 20, 112),
    'ef8x16': (8, 16, 112),
}
COLUMNS = 16
PALETTE = [(level * 17,) * 3 + (255,) for level in range(16)]
SPACING = {'ef8x16': 'englishFontOfsS', 'ef12x20': 'englishFontOfsL'}
SPACING_CELLS = 128
GENERATED = '// tools/assets/assets.py regenerates this file from disc/.'


def sheet_size(name):
    width, height, count = FONTS[name]
    return width * COLUMNS, height * count // COLUMNS


def cell_label(cell):
    """The text that selects an English font cell."""
    if cell < 0x5F:
        return repr(chr(0x20 + cell))
    return '%' + '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ'[cell - 0x5F]


def decode(data):
    return bytes(byte >> shift & 0xF for byte in data for shift in (0, 4))


def encode(levels):
    return bytes(levels[i] | levels[i + 1] << 4 for i in range(0, len(levels), 2))


def unpack(disc, elf_path, out):
    folder = out / 'FONT'
    folder.mkdir(parents=True, exist_ok=True)
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for name in FONTS:
            width, height = sheet_size(name)
            data = read_address(elf, symbol(elf, name)['st_value'], width * height // 2)
            png.write_indexed(folder / f'{name}.png', width, height, decode(data), PALETTE)
        spacing = {}
        for name, table in SPACING.items():
            values = symbol_bytes(elf, table)
            spacing[name] = {f'{cell:02X} {cell_label(cell)}': int.from_bytes(values[2 * cell:2 * cell + 2], 'little', signed=True)
                             for cell in range(SPACING_CELLS)}
    (folder / 'spacing.json').write_text(json.dumps(spacing, indent=1, ensure_ascii=False) + '\n')


def read_sheet(path, name):
    width, height = sheet_size(name)
    found_width, found_height, pixels, palette = png.read(path)
    if (found_width, found_height) != (width, height):
        raise ValueError(f'{path}: the sheet must be {width}x{height}, not {found_width}x{found_height}')
    if palette is None:  # greyscale or RGB: levels in steps of 17
        levels = bytes(round(pixels[i] / 17) for i in range(0, len(pixels), 4))
    else:
        levels = pixels
    if max(levels) > 15:
        raise ValueError(f'{path}: use only the first 16 palette entries')
    return levels


def spacing_include(spacing):
    lines = ['// Pixels ccKanji::Extract trims from each English glyph cell\'s advance.', GENERATED, '']
    for name, table in reversed(SPACING.items()):  # font.cpp declares the L table first
        values = list(spacing[name].values())
        if len(values) != SPACING_CELLS:
            raise ValueError(f'spacing.json: {name} needs {SPACING_CELLS} cells, not {len(values)}')
        lines.append(f'static short {table}[{SPACING_CELLS}] = {{')
        lines += ['    ' + ', '.join(map(str, values[i:i + 16])) + ',' for i in range(0, SPACING_CELLS, 16)]
        lines += ['};', '']
    return lines


def write_if_changed(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def pack(src, include):
    """Write each sheet as main's vu/ segment binary under the override directory, and the spacing include."""
    binaries = include.parent / 'assets' / 'main' / 'vu'
    for name in FONTS:
        path = src / 'FONT' / f'{name}.png'
        output = binaries / f'{name}.databin.bin'
        if path.exists():
            write_if_changed(output, encode(read_sheet(path, name)))
        else:  # older trees use splat's retail extraction
            write_if_changed(output, Path('assets/main/vu', output.name).read_bytes())
    path = src / 'FONT' / 'spacing.json'
    if path.exists():
        lines = spacing_include(json.loads(path.read_text()))
    else:
        lines = Path('include/system/font_spacing.inc').read_text().splitlines()
    write_include(include / 'system' / 'font_spacing.inc', lines)
