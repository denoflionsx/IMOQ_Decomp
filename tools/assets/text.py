"""Game text: the executable's message tables as editable JSON.

Each text unit unpacks to TEXT/<unit>.json under disc/, one line per message, with strings decoded from Shift-JIS
(code page 932) to UTF-8. A string that does not survive that round trip is kept as {"hex": "..."}. The
game's control codes stay as text: #0 is the player's name, and #R, #W, and the like change the colour.

Packing writes <unit>_text.inc, the include src/source/<unit>.cpp builds its tables from.

  strmsg   cutscene subtitles (ccEvMsgData): mode, speaker, and three lines. ccMessage::SetMsg reads exactly
           three lines, each ended by NUL, so unused lines are empty strings. Tables ending in p are Japanese.
"""
import json
import struct

from elftools.elf.elffile import ELFFile

from executable import objects, read_address, symbol, write_include

ENCODING = 'cp932'
LINES = 3
# Each unit's tables run from its first table up to the first symbol after them.
UNITS = {'strmsg': ('strMsg0090', 'evStrMsgTbl')}
HEADERS = {'strmsg': ['// Cutscene subtitles: mode, speaker, and three lines, each ended by \\0 (unused lines are empty).',
                      '// tools/assets/assets.py regenerates this file.', '']}


def decode(raw):
    try:
        text = raw.decode(ENCODING)
        if text.encode(ENCODING) == raw:
            return text
    except UnicodeDecodeError:
        pass
    return {'hex': raw.hex()}


def encode(value, where):
    if isinstance(value, dict):
        return bytes.fromhex(value['hex'])
    try:
        return value.encode(ENCODING)
    except UnicodeEncodeError as error:
        raise ValueError(f'{where}: {value!r} has a character Shift-JIS cannot hold') from error


def c_literal(raw):
    """A C string literal for raw bytes, split where an escape would run into the next character."""
    out, escape = '"', None
    for byte in raw:
        char = chr(byte)
        if (escape == 'x' and char in '0123456789abcdefABCDEF') or (escape == '0' and char in '01234567'):
            out += '" "'
        escape = None
        if byte == 0:
            out, escape = out + '\\0', '0'
        elif char in '"\\':
            out += '\\' + char
        elif 0x20 <= byte < 0x7F:
            out += char
        else:
            out, escape = out + f'\\x{byte:02X}', 'x'
    return out + '"'


def read_lines(elf, address):
    data, position, lines = read_address(elf, address, 2048), 0, []
    for _ in range(LINES):
        end = data.index(b'\0', position)
        lines.append(data[position:end])
        position = end + 1
    return lines


def unpack(elf_path, out):
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for unit, (first, after) in UNITS.items():
            start, end = symbol(elf, first)['st_value'], symbol(elf, after)['st_value']
            tables = {}
            for entry in objects(elf):
                if start <= entry['st_value'] < end and entry['st_size']:
                    raw = read_address(elf, entry['st_value'], entry['st_size'])
                    rows = []
                    for i in range(0, len(raw), 12):
                        mode, name, text = struct.unpack_from('<iII', raw, i)
                        rows.append({'mode': mode,
                                     'name': decode(read_address(elf, name, 64).split(b'\0')[0]) if name else None,
                                     'lines': [decode(line) for line in read_lines(elf, text)] if text else None})
                    tables[entry.name] = rows
            path = out / 'TEXT' / f'{unit}.json'
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(dumps(tables))


def dumps(tables):
    """JSON with one line per message; text stays readable (not \\u-escaped)."""
    parts = []
    for name, rows in tables.items():
        lines = ',\n'.join('  ' + json.dumps(row, ensure_ascii=False) for row in rows)
        parts.append(f' "{name}": [\n{lines}\n ]')
    return '{\n' + ',\n'.join(parts) + '\n}\n'


def pack(src, include):
    for unit in UNITS:
        tables = json.loads((src / 'TEXT' / f'{unit}.json').read_text())
        lines = list(HEADERS[unit])
        for name, rows in tables.items():
            lines.append(f'ccEvMsgData {name}[{len(rows)}] = {{')
            for index, row in enumerate(rows):
                where = f'TEXT/{unit}.json {name}[{index}]'
                speaker = c_literal(encode(row['name'], where)) if row['name'] is not None else '0'
                if row['lines'] is None:
                    text = '0'
                else:
                    if len(row['lines']) > LINES:
                        raise ValueError(f'{where}: a message holds at most {LINES} lines')
                    padded = list(row['lines']) + [''] * (LINES - len(row['lines']))
                    text = c_literal(b''.join(encode(line, where) + b'\0' for line in padded))
                mode = f'{row["mode"]:#x}' if row['mode'] else '0'
                lines.append(f'    {{ {mode}, {speaker}, {text} }},')
            lines += ['};', '']
        write_include(include / 'source' / f'{unit}_text.inc', lines)
