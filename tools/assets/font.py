"""The executable's 4-bit font sheets as PNGs, and the English fonts' spacing tables (font_spacing.inc)."""
import json

from elftools.elf.elffile import ELFFile

import png
from executable import read_address, symbol, symbol_bytes, write_if_changed, write_include
from jsonfmt import dumps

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
    (folder / 'spacing.json').write_text(dumps(spacing))


def read_sheet(path, name):
    width, height = sheet_size(name)
    found_width, found_height, pixels, palette = png.read(path)
    if (found_width, found_height) != (width, height):
        raise ValueError(f'{path}: the sheet must be {width}x{height}, not {found_width}x{found_height}')
    # Levels are grey values in steps of 17, read through the palette so editors may reorder it.
    colours = [pixels[i:i + 3] for i in range(0, len(pixels), 4)] if palette is None else [palette[i][:3] for i in pixels]
    if any(r != g or g != b for r, g, b in set(map(tuple, colours))):
        raise ValueError(f'{path}: font sheets must be grey')
    levels = bytes(round(c[0] / 17) for c in colours)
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


def pack_sheets(src, directory):
    """Write each edited sheet as its vu/ segment binary, <font>.databin.bin, in directory."""
    for name in FONTS:
        path = src / 'FONT' / f'{name}.png'
        if path.exists():
            write_if_changed(directory / f'{name}.databin.bin', encode(read_sheet(path, name)))


def pack_spacing(src, include):
    """Regenerate system/font_spacing.inc under the include path."""
    lines = spacing_include(json.loads((src / 'FONT' / 'spacing.json').read_text()))
    write_include(include / 'system' / 'font_spacing.inc', lines)
