"""Game text: the executable's and overlays' message tables as editable JSON.

Each text unit unpacks to TEXT/<unit>.json under disc/, one line per message, with strings decoded from Shift-JIS
(code page 932) to UTF-8. A string that does not survive that round trip is kept as {"hex": "..."}. The
game's control codes stay as text: #0 is the player's name, and #R, #W, and the like change the colour. Tables
and units ending in p are Japanese. Packing writes <unit>_text.inc, the include src/source/<unit>.cpp builds its
tables from.

Message units hold ccEvMsgData: a mode, a speaker, and three lines. ccMessage::SetMsg reads exactly three lines,
each ended by NUL, so unused lines are empty strings.

  strmsg   cutscene subtitles, listed by evStrMsgTbl and evStrMsgTblp in strmsg.cpp
  evmsg    event dialogue: static message tables, each group followed by its evMsgTbl pointer table
  msgtbl   GCMN's field, item, and character messages, with the pointer tables that list them

Pointer tables appear in the JSON as {"pointers": [table names]}; a table listing pointer tables is
ccEvMsgData**. In msgtbl, a pointer table is recognised by every word being zero or the start of a table.

Mail units (mailtbl, mailtblp in DESKTOP) hold replies (ccReMailData) and mails (ccMailData). A body is its
lines, each ended by NUL (the compiler's terminator ends the last); its line count is stored beside it. A mail
offers up to two replies, given as indexes into the reply table: the source initialises them from it, so the
compiler copies them at start-up in the unit's static initialiser, which unpacking reads them from.

Retail strings sometimes carry extra NULs that the game never reads but that keep each string's size, which
MWCC aligns to 16 bytes from 16 bytes up and to 8 below. Unpacking recovers them from the retail layout:
messages get extra empty lines after the three, and mail bodies a "pad" count.
"""
import json
import struct

from elftools.elf.elffile import ELFFile

from executable import GCMN_BASE, objects, read_address, symbol, write_include

ENCODING = 'cp932'
LINES = 3
GENERATED = '// tools/assets/assets.py regenerates this file.'
DESKTOP_BASE = 0x400800


class Unit:
    """A message unit's tables: from its first table up to the first symbol after them. Message tables are static
    in units marked so; tables whose names start with the pointer prefix (or, with True, that hold only table
    addresses) are pointer tables."""
    kind = 'messages'

    def __init__(self, first, after, header, static=False, pointers=None, overlay=None):
        self.first, self.after, self.header, self.static, self.pointers = first, after, header, static, pointers
        self.overlay = overlay  # (disc path, load address) for a unit in an overlay


class MailUnit:
    kind = 'mail'

    def __init__(self, replies, mails, overlay):
        self.replies, self.mails, self.overlay = replies, mails, overlay
        self.sinit = f'__sinit_{"mailtbl" if replies == "ReMail" else "mailtblp"}.cpp'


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

    def string(self, address):
        return self.read(address, 512).split(b'\0')[0]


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
    'mailtbl': MailUnit('ReMail', 'MailTbl', ('DATA/DESKTOP.PRG', DESKTOP_BASE)),
    'mailtblp': MailUnit('ReMailp', 'MailTblp', ('DATA/DESKTOP.PRG', DESKTOP_BASE)),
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


def read_lines(memory, address, count):
    data, position, lines = memory.read(address, 4096), 0, []
    for _ in range(count):
        end = data.index(b'\0', position)
        lines.append(data[position:end])
        position = end + 1
    return lines


def alignment(size):
    return 16 if size >= 16 else 8


class Literals:
    """String literals by retail address, with the size each takes in the source and the entries whose padding
    can grow it."""

    def __init__(self):
        self.entries = {}

    def add(self, address, size, holder=None):
        literal = self.entries.setdefault(address, [address, size, []])
        if holder is not None:
            literal[2].append(holder)

    def place(self):
        """Give each paddable literal the size that reproduces the retail layout. A literal's size decides its
        own alignment as well as where the next one lands, so find every feasible size from the end, then take
        the smallest from the start; holders receive the number of extra NULs."""
        ordered = sorted(self.entries.values(), key=lambda literal: literal[0])
        feasible = [None] * len(ordered)
        for index in range(len(ordered) - 1, -1, -1):
            address, size, holders = ordered[index]
            last = index + 1 == len(ordered)
            sizes = range(size, (size if last else ordered[index + 1][0] - address) + 1) if holders else [size]
            feasible[index] = [total for total in sizes if address % alignment(total) == 0 and (last or any(
                -(-(address + total) // alignment(t)) * alignment(t) == ordered[index + 1][0] for t in feasible[index + 1]))]
            if not feasible[index]:
                raise ValueError(f'cannot place the string at {address:#x}')
        previous = None
        for index, (address, size, holders) in enumerate(ordered):
            options = feasible[index]
            if previous is not None:
                options = [t for t in options if -(-sum(previous) // alignment(t)) * alignment(t) == address]
            total = min(options)
            for holder in holders:
                holder(total - size)
            previous = (address, total)


def is_pointer_table(unit, entry, raw, starts):
    if unit.pointers is True:
        return all(word == 0 or word in starts for word in struct.unpack(f'<{len(raw) // 4}I', raw))
    return bool(unit.pointers) and entry.name.startswith(unit.pointers)


def unpack_messages(elf, memory, unit):
    start, end = symbol(elf, unit.first)['st_value'], symbol(elf, unit.after)['st_value']
    entries = [entry for entry in objects(elf) if start <= entry['st_value'] < end and entry['st_size']]
    names = {entry['st_value']: entry.name for entry in entries}
    tables, literals = {}, Literals()
    for entry in entries:
        raw = memory.read(entry['st_value'], entry['st_size'])
        if is_pointer_table(unit, entry, raw, names):
            pointers = struct.unpack(f'<{len(raw) // 4}I', raw)
            tables[entry.name] = {'pointers': [names[p] if p else None for p in pointers]}
            continue
        rows = []
        for i in range(0, len(raw), 12):
            mode, speaker, text = struct.unpack_from('<iII', raw, i)
            lines = read_lines(memory, text, LINES) if text else None
            label = memory.string(speaker) if speaker else None
            row = {'mode': mode, 'name': decode(label) if speaker else None,
                   'lines': [decode(line) for line in lines] if text else None}
            rows.append(row)
            if speaker:
                literals.add(speaker, len(label) + 1)
            if text:
                literals.add(text, sum(len(line) + 1 for line in lines) + 1, lambda extra, row=row: row['lines'].extend([''] * extra))
        tables[entry.name] = rows
    literals.place()
    return tables


def reply_copies(elf, memory, unit):
    """{offset in the mail table: reply index} from the static initialiser, which copies each reply with a
    lui/addiu pair for the reply, then one for its place in the mail table."""
    replies, mails = symbol(elf, unit.replies)['st_value'], symbol(elf, unit.mails)['st_value']
    init = symbol(elf, unit.sinit)
    code = memory.read(init['st_value'], init['st_size'])
    high, addresses = {}, []
    for i in range(0, len(code), 4):
        word = struct.unpack_from('<I', code, i)[0]
        op, rs, rt, immediate = word >> 26, (word >> 21) & 31, (word >> 16) & 31, word & 0xFFFF
        if op == 0x0F:
            high[rt] = immediate << 16
        elif op == 0x09 and rs == rt and rt in high:
            addresses.append(high.pop(rt) + (immediate - 0x10000 if immediate & 0x8000 else immediate))
    copies = {}
    for source, target in zip(addresses[0::2], addresses[1::2]):
        copies[target - mails] = (source - replies) // 20
    return copies


def unpack_mail(elf, memory, unit):
    literals = Literals()

    def strings(row, title, sender, count, body):
        row['title'] = decode(memory.string(title)) if title else None
        row['from'] = decode(memory.string(sender)) if sender else None
        for address in (title, sender):
            if address:
                literals.add(address, len(memory.string(address)) + 1)
        if body:
            lines = read_lines(memory, body, count)
            row['lines'] = [decode(line) for line in lines]
            literals.add(body, sum(len(line) + 1 for line in lines), lambda extra: row.update(pad=extra) if extra else None)
        else:
            row['lines'] = None
    replies, mails = [], []
    entry = symbol(elf, unit.replies)
    for i in range(0, entry['st_size'], 20):
        flag, title, sender, count, body = struct.unpack('<iIIiI', memory.read(entry['st_value'] + i, 20))
        row = {'mailFlg': flag}
        strings(row, title, sender, count, body)
        replies.append(row)
    copies = reply_copies(elf, memory, unit)
    entry = symbol(elf, unit.mails)
    for i in range(0, entry['st_size'], 0x48):
        raw = memory.read(entry['st_value'] + i, 0x48)
        number, reply_flag, flag, title, sender, sender_number, count, body = struct.unpack_from('<iiiIIiiI', raw)
        row = {'NO': number, 'reFlg': reply_flag, 'mailFlg': flag}
        strings(row, title, sender, count, body)
        row['fromNO'] = sender_number
        row['replies'] = [copies.get(i + offset) for offset in (0x20, 0x34)]
        if any(row['replies'][k] is None and raw[offset:offset + 20] != bytes(20) for k, offset in enumerate((0x20, 0x34))):
            raise ValueError(f'{unit.mails}[{i // 0x48}] has a reply that is not copied from {unit.replies}')
        mails.append(row)
    literals.place()
    return {unit.replies: replies, unit.mails: mails}


def unpack(disc, elf_path, out):
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for name, unit in UNITS.items():
            memory = Memory(elf, disc, unit.overlay)
            tables = unpack_mail(elf, memory, unit) if unit.kind == 'mail' else unpack_messages(elf, memory, unit)
            path = out / 'TEXT' / f'{name}.json'
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(dumps(tables))


def dumps(tables):
    """JSON with one line per message, mail, or pointer table; text stays readable (not \\u-escaped)."""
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


def include_messages(unit, name, tables):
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


def mail_strings(row, where):
    """C initialisers for a reply's or mail's title, sender, line count, and body."""
    def string(value):
        return c_literal(encode(value, where)) if value is not None else '0'
    if row['lines'] is None:
        return string(row['title']), string(row['from']), 0, '0'
    # The compiler's terminating NUL ends the last line.
    body = b''.join(encode(line, where) + b'\0' for line in row['lines'])[:-1] + b'\0' * row.get('pad', 0)
    return string(row['title']), string(row['from']), len(row['lines']), c_literal(body)


def include_mail(unit, name, tables):
    replies, mails = tables[unit.replies], tables[unit.mails]
    lines = [f'// Mail: replies ({unit.replies}) and received mails ({unit.mails}). A body holds its line count of',
             '// NUL-terminated lines. A mail offers up to two replies, copied from the reply table at start-up.',
             GENERATED, '', f'ccReMailData {unit.replies}[{len(replies)}] = {{']
    for i, row in enumerate(replies):
        title, sender, count, body = mail_strings(row, f'TEXT/{name}.json {unit.replies}[{i}]')
        lines.append(f'    {{ {row["mailFlg"]}, {title}, {sender}, {count}, {body} }},')
    lines += ['};', '', f'ccMailData {unit.mails}[{len(mails)}] = {{']
    for i, row in enumerate(mails):
        title, sender, count, body = mail_strings(row, f'TEXT/{name}.json {unit.mails}[{i}]')
        offered = [f'{unit.replies}[{k}]' if k is not None else '{ 0 }' for k in row['replies']]
        lines.append(f'    {{ {row["NO"]}, {row["reFlg"]}, {row["mailFlg"]}, {title}, {sender}, {row["fromNO"]}, {count}, {body}, '
                     f'{offered[0]}, {offered[1]} }},')
    return lines + ['};']


def pack(src, include_path):
    for name, unit in UNITS.items():
        tables = json.loads((src / 'TEXT' / f'{name}.json').read_text())
        lines = include_mail(unit, name, tables) if unit.kind == 'mail' else include_messages(unit, name, tables)
        write_include(include_path / 'source' / f'{name}_text.inc', lines)
