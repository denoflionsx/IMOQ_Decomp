"""Game text: the executable's message tables as editable JSON.

Each text unit unpacks to TEXT/<unit>.json under disc/, one line per message, with strings decoded from Shift-JIS
(code page 932) to UTF-8. A string that does not survive that round trip is kept as {"hex": "..."}. The
game's control codes stay as text: #0 is the player's name, and #R, #W, and the like change the colour.

Packing writes <unit>_text.inc, the include src/source/<unit>.cpp builds its tables from.

Messages are ccEvMsgData: a mode, a speaker, and three lines. ccMessage::SetMsg reads exactly three lines, each
ended by NUL, so unused lines are empty strings. Some retail messages carry more empty lines after those three;
the game never reads them, but they keep each string's size, which MWCC aligns to 16 bytes from 16 bytes up
and to 8 below. Tables ending in p are Japanese.

  strmsg   cutscene subtitles, listed by evStrMsgTbl and evStrMsgTblp in strmsg.cpp
  evmsg    event dialogue: static message tables, each group followed by its evMsgTbl pointer table
  msgtbl   GCMN's field, item, and character messages, with the pointer tables that list them

Pointer tables appear in the JSON as {"pointers": [table names]}; a table listing pointer tables is
ccEvMsgData**. In msgtbl, a pointer table is recognised by every word being zero or the start of a table.
"""
import json
import struct

from elftools.elf.elffile import ELFFile

from executable import GCMN_BASE, objects, read_address, symbol, write_include

ENCODING = 'cp932'
LINES = 3
GENERATED = '// tools/assets/assets.py regenerates this file.'


class Unit:
    """A text unit's tables: from its first table up to the first symbol after them. Message tables are static
    in units marked so; tables whose names start with the pointer prefix are pointer tables."""

    def __init__(self, first, after, header, static=False, pointers=None, overlay=None):
        self.first, self.after, self.header, self.static, self.pointers = first, after, header, static, pointers
        self.overlay = overlay  # (disc path, load address) for a unit in an overlay


class Memory:
    """Reads a unit's addresses from the executable, or from its overlay file."""

    def __init__(self, elf, disc, overlay):
        self.elf, self.image = elf, None
        if overlay:
            self.image, self.base = (disc / overlay[0]).read_bytes(), overlay[1]

    def read(self, address, size):
        if self.image is None:
            return read_address(self.elf, address, size)
        return self.image[address - self.base:address - self.base + size]


UNITS = {
    'strmsg': Unit('strMsg0090', 'evStrMsgTbl',
                   ['// Cutscene subtitles: mode, speaker, and three lines, each ended by \\0 (unused lines are empty).']),
    'evmsg': Unit('evMsgM101', 'evm101Tbl',
                  ['// Event dialogue: mode, speaker, and three lines, each ended by \\0 (unused lines are empty),',
                   "// and the evMsgTbl pointer tables that list each group's message tables."],
                  static=True, pointers='evMsgTbl'),
    'msgtbl': Unit('weaponMsg_01', 'spc0SeData',
                   ['// Field, item, and character messages: mode, speaker, and three lines, each ended by \\0 (unused',
                    '// lines are empty), and the pointer tables that list them.'],
                   pointers=True, overlay=('DATA/GCMN.PRG', GCMN_BASE)),
}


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


def read_lines(memory, address):
    data, position, lines = memory.read(address, 2048), 0, []
    for _ in range(LINES):
        end = data.index(b'\0', position)
        lines.append(data[position:end])
        position = end + 1
    return lines


def alignment(size):
    return 16 if size >= 16 else 8


def extra_lines(literals):
    """For literals in emission order as [address, size, rows], add to the messages using each literal the empty
    lines that make the next literal land where it does in retail."""
    for (address, size, rows), (following, next_size, _) in zip(literals, literals[1:]):
        if not rows:
            continue
        extra = 0
        while (address + size + extra + alignment(next_size) - 1) // alignment(next_size) * alignment(next_size) < following:
            extra += 1
        if extra > following - address:
            raise ValueError(f'cannot place the literal at {address:#x}')
        for row in rows:
            row['lines'] += [''] * extra


def is_pointer_table(unit, entry, raw, starts):
    if unit.pointers is True:
        return all(word == 0 or word in starts for word in struct.unpack(f'<{len(raw) // 4}I', raw))
    return bool(unit.pointers) and entry.name.startswith(unit.pointers)


def unpack(disc, elf_path, out):
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for name, unit in UNITS.items():
            memory = Memory(elf, disc, unit.overlay)
            start, end = symbol(elf, unit.first)['st_value'], symbol(elf, unit.after)['st_value']
            entries = [entry for entry in objects(elf) if start <= entry['st_value'] < end and entry['st_size']]
            names = {entry['st_value']: entry.name for entry in entries}
            tables, literals = {}, {}
            for entry in entries:
                raw = memory.read(entry['st_value'], entry['st_size'])
                if is_pointer_table(unit, entry, raw, names):
                    pointers = struct.unpack(f'<{len(raw) // 4}I', raw)
                    tables[entry.name] = {'pointers': [names[p] if p else None for p in pointers]}
                    continue
                rows = []
                for i in range(0, len(raw), 12):
                    mode, speaker, text = struct.unpack_from('<iII', raw, i)
                    lines = read_lines(memory, text) if text else None
                    label = memory.read(speaker, 64).split(b'\0')[0] if speaker else None
                    row = {'mode': mode, 'name': decode(label) if speaker else None,
                           'lines': [decode(line) for line in lines] if text else None}
                    rows.append(row)
                    if speaker:
                        literals.setdefault(speaker, [speaker, len(label) + 1, []])
                    if text:
                        literals.setdefault(text, [text, sum(len(line) + 1 for line in lines) + 1, []])[2].append(row)
                tables[entry.name] = rows
            extra_lines(sorted(literals.values(), key=lambda literal: literal[0]))
            path = out / 'TEXT' / f'{name}.json'
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(dumps(tables))


def dumps(tables):
    """JSON with one line per message or pointer table; text stays readable (not \\u-escaped)."""
    parts = []
    for name, rows in tables.items():
        if isinstance(rows, dict):
            parts.append(f' "{name}": {json.dumps(rows)}')
        else:
            lines = ',\n'.join('  ' + json.dumps(row, ensure_ascii=False) for row in rows)
            parts.append(f' "{name}": [\n{lines}\n ]')
    return '{\n' + ',\n'.join(parts) + '\n}\n'


def message(row, where):
    speaker = c_literal(encode(row['name'], where)) if row['name'] is not None else '0'
    if row['lines'] is None:
        text = '0'
    else:
        if any(row['lines'][LINES:]):
            raise ValueError(f'{where}: the game shows {LINES} lines; lines after them must be empty')
        padded = list(row['lines']) + [''] * (LINES - len(row['lines']))
        text = c_literal(b''.join(encode(line, where) + b'\0' for line in padded))
    mode = f'{row["mode"]:#x}' if row['mode'] else '0'
    return f'    {{ {mode}, {speaker}, {text} }},'


def include(name, tables):
    """The lines of <name>_text.inc for a unit's tables."""
    unit = UNITS[name]
    lines = unit.header + [GENERATED, '']
    storage = 'static ' if unit.static else ''
    for table, rows in tables.items():
        if isinstance(rows, dict):
            # A table that lists pointer tables holds pointers to pointers.
            stars = '**' if any(isinstance(tables.get(p), dict) for p in rows['pointers'] if p) else '*'
            lines.append(f'ccEvMsgData{stars} {table}[{len(rows["pointers"])}] = {{')
            lines += [f'    {p or 0},' for p in rows['pointers']]
        else:
            lines.append(f'{storage}ccEvMsgData {table}[{len(rows)}] = {{')
            lines += [message(row, f'TEXT/{name}.json {table}[{i}]') for i, row in enumerate(rows)]
        lines += ['};', '']
    return lines


def pack(src, include_path):
    for name in UNITS:
        tables = json.loads((src / 'TEXT' / f'{name}.json').read_text())
        write_include(include_path / 'source' / f'{name}_text.inc', include(name, tables))
