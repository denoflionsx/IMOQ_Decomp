"""Item drop lists (GCMN's trapitemlist) and fountain equipment orders (GCMN's fetbl).

An item is stored as (category << 16) | index. Categories 0-5 are the six weapon classes, 6-9 head, body, arm,
and leg equipment, and 10-15 the item tables R, D, U, X, T, and E; the item and equipment tables give each
entry the code of its category's letter and its index, such as 'R012' or 'H003'. TEXT/trapitemlist.json and
TEXT/fetbl.json write every entry as that code followed by the entry's name. Only the code is read back; the
name is a label refreshed by unpacking. Pointer lookups list the arrays they select by name.

trapitemlist: menu.cpp's AreaItem picks a list by server (and field attribute), then reads one of its 130 codes
by area level, floor, and a 0-4 roll. fetbl: each list holds one equipment category's indices in fountain rank
order, and feTbl selects a list by category.

Packing regenerates trapitemlist_tables.inc and fetbl_tables.inc in their units' declaration order.
"""
import json
import struct
from pathlib import Path

from elftools.elf.elffile import ELFFile

from executable import GCMN_BASE, read_address, symbol, write_include

LETTERS = '123456HAGBRDUXTE'
# Name tables by category, with each entry's size; the name pointer is the first member.
NAME_TABLES = [(f'equipmentWeapon{i}Tbl', 72) for i in range(1, 7)] + [
    (f'equipment{slot}Tbl', 72) for slot in ('Head', 'Body', 'Arm', 'Leg')] + [
    (f'itemTbl{letter}', 20) for letter in 'RDUXTE']
GENERATED = '// tools/assets/assets.py regenerates this file from disc/.'


def trap_units():
    """trapitemlist's declarations in source order: (name, kind, static, count, category)."""
    out = []
    for prefix, servers, attributes in (('areaItemList', 5, 6), ('DangerItemBoxList', 5, 6)):
        names = [f'{prefix}{s}{a}' for s in range(servers) for a in range(attributes)]
        out += [(name, 'item', True, 130, None) for name in names]
        out.append((prefix, 'lookup', False, len(names), None))
    names = [f'SukaItemBoxList{s}' for s in range(5)]
    out += [(name, 'item', True, 130, None) for name in names] + [('SukaItemBoxList', 'lookup', False, 5, None)]
    return out


FE_CATEGORIES = {'H': 6, 'A': 7, 'G': 8, 'B': 9, **{str(i): i - 1 for i in range(1, 7)}}
UNITS = {
    'trapitemlist': ('// Packed item codes selected by area, floor and chest type.', trap_units()),
    'fetbl': ('// Equipment IDs in fountain rank order.',
              [(f'feTbl{k}', 'equipment', False, None, FE_CATEGORIES[k]) for k in 'HAGB123456']
              + [('feTbl', 'lookup', False, 10, None)]),
}


def names(elf, gcmn):
    """Each category's entry names."""
    out = []
    for table, size in NAME_TABLES:
        entry = symbol(elf, table)
        base = entry['st_value'] - GCMN_BASE
        labels = []
        for offset in range(base, base + entry['st_size'], size):
            pointer = struct.unpack_from('<I', gcmn, offset)[0] - GCMN_BASE
            labels.append(gcmn[pointer:gcmn.index(b'\0', pointer)].decode('cp932'))
        out.append(labels)
    return out


def label(category, index, labels):
    code = f'{LETTERS[category]}{index:03d}'
    if category < len(labels) and index < len(labels[category]):
        return f'{code} {labels[category][index]}'
    return code


def parse(text, category=None):
    """The (category, index) of a label's code; category, when given, is the only one allowed."""
    code = text.split(maxsplit=1)[0]
    found = LETTERS.find(code[0]) if len(code) == 4 and code[1:].isdigit() else -1
    if found < 0 or (category is not None and found != category):
        raise ValueError(f'{text!r} is not an item code{"" if category is None else " for category " + LETTERS[category]}')
    return found, int(code[1:])


def unpack(disc, elf_path, out):
    gcmn = (disc / 'DATA' / 'GCMN.PRG').read_bytes()
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        labels = names(elf, gcmn)
        addresses = {}
        for unit, (_, declarations) in UNITS.items():
            tables = {}
            for name, kind, _, _, category in declarations:
                entry = symbol(elf, name)
                addresses[entry['st_value']] = name
                raw = read_address(elf, entry['st_value'], entry['st_size']) if entry['st_value'] < GCMN_BASE else \
                    gcmn[entry['st_value'] - GCMN_BASE:entry['st_value'] - GCMN_BASE + entry['st_size']]
                if kind == 'item':
                    tables[name] = [label(v >> 16, v & 0xFFFF, labels) for v in struct.unpack(f'<{len(raw) // 4}I', raw)]
                elif kind == 'equipment':
                    tables[name] = [label(category, v, labels) for v in struct.unpack(f'<{len(raw) // 2}h', raw)]
                else:
                    tables[name] = [addresses[v] for v in struct.unpack(f'<{len(raw) // 4}I', raw)]
            path = out / 'TEXT' / f'{unit}.json'
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(json.dumps(tables, indent=1, ensure_ascii=False) + '\n')


def include(unit, tables):
    header, declarations = UNITS[unit]
    lines = [header, GENERATED, '']
    for name, kind, static, count, category in declarations:
        values = tables[name]
        if count is not None and kind != 'lookup' and len(values) != count:
            raise ValueError(f'{unit}.{name} needs {count} entries, not {len(values)}')
        if kind == 'item':
            words = [f'0x{c << 16 | i:08X}' for c, i in map(parse, values)]
            ctype, per_line = 'int', 8
        elif kind == 'equipment':
            words = [str(parse(value, category)[1]) for value in values]
            ctype, per_line = 'short', 12
        else:
            words = list(values)
            ctype, per_line = ('short*' if unit == 'fetbl' else 'int*'), 6
        lines.append(f'{"static " if static else ""}{ctype} {name}[{len(words)}] = {{')
        lines += ['    ' + ', '.join(words[i:i + per_line]) + ',' for i in range(0, len(words), per_line)]
        lines += ['};', '']
    return lines


def pack(src, include_path):
    for unit in UNITS:
        path = src / 'TEXT' / f'{unit}.json'
        if path.exists():
            lines = include(unit, json.loads(path.read_text()))
        else:  # older trees use the bundled retail include
            lines = Path('include/source', f'{unit}_tables.inc').read_text().splitlines()
        write_include(include_path / 'source' / f'{unit}_tables.inc', lines)
