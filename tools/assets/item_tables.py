"""Item, shop, trade, and enemy lists in the executable and GCMN.

An item is stored as (category << 16) | index. Categories 0-5 are the six weapon classes, 6-9 head, body, arm,
and leg equipment, and 10-15 the item tables R, D, U, X, T, and E; the item and equipment tables give each
entry the code of its category's letter and its index, such as 'R012' or 'H003'. TEXT/<unit>.json writes every
entry as that code followed by the entry's name; only the code is read back, and the name is a label refreshed
by unpacking. Item stacks (ccItemList) write their count after the code, as 'R000 x5 <name>'. Enemies are
indices into enemyTbl, written as '130 <name>'. An empty slot (-1) is null. Pointer lookups list the arrays
they select by name.

  trapitemlist  menu.cpp's AreaItem picks a list by server (and field attribute), then reads one of its 130
                codes by area level, floor, and a 0-4 roll; DangerItemBoxList for trapped chests, SukaItemBoxList
                for Suka boxes.
  itemlist      the same, for ordinary chests (ItemBoxList) and time idols (idolItemList, idolSubItemList).
  enelist       entctrl.cpp registers enemies from ccEnemyListInfo[server][field attribute], reading its list
                from an index set by area level; each list's length is written as its count.
  shoplist      the items, equipment, and magic each town's shops sell.
  charitem      the player's starting items and key items, and each party character's (by ID) items.
  tradelst      party characters' (spc) and town characters' (npc) trade rates and offers, and the town player
                trades the book records (tpcTradeList).
  fetbl         each list holds one equipment category's indices in fountain rank order, and feTbl selects a
                list by category.

Packing regenerates <unit>_tables.inc in each unit's declaration order.
"""
import json
import struct
from pathlib import Path

from elftools.elf.elffile import ELFFile

from executable import GCMN_BASE, read_address, symbol, write_include
from text import ENEMY_FIELDS, field_format

LETTERS = '123456HAGBRDUXTE'
# Name tables by category, with each entry's size; the name pointer is the first member.
NAME_TABLES = [(f'equipmentWeapon{i}Tbl', 72) for i in range(1, 7)] + [
    (f'equipment{slot}Tbl', 72) for slot in ('Head', 'Body', 'Arm', 'Leg')] + [
    (f'itemTbl{letter}', 20) for letter in 'RDUXTE']
ENEMY_SIZE = struct.calcsize('<' + field_format(ENEMY_FIELDS))
GENERATED = '// tools/assets/assets.py regenerates this file from disc/.'
# Declarations are (name, kind, static, shape, category): shape lists the array's dimensions.
# Kinds: 'item' packed item codes, 'equipment' equipment indices of category, 'enemy' enemy indices, 'stack'
# ccItemList, 'trade' ccTradeList, 'short' plain numbers, 'lookup' a pointer per array, 'enemylist' ccEnemyList.
CTYPES = {'item': 'int', 'equipment': 'short', 'enemy': 'int', 'stack': 'ccItemList', 'trade': 'ccTradeList', 'short': 'short',
          'enemylist': 'ccEnemyList'}
ELEMENT_SIZES = {'item': 4, 'equipment': 2, 'enemy': 4, 'stack': 4, 'trade': 8, 'short': 2, 'lookup': 4, 'enemylist': 8}


def grid(prefix, rows, columns, separator=''):
    return [f'{prefix}{r}{separator}{c}' for r in range(rows) for c in range(columns)]


def lists(prefix, names, kind='item', count=130, lookup=True):
    out = [(name, kind, True, [count], None) for name in names]
    return out + ([(prefix, 'lookup', False, [len(names)], None)] if lookup else [])


def shops(counts):
    out = []
    for prefix, sizes in counts:
        out += [(f'{prefix}_{i:02d}', 'item', True, [size], None) for i, size in enumerate(sizes, 1)]
        out.append((prefix, 'lookup', False, [len(sizes)], None))
    return out


FE_CATEGORIES = {'H': 6, 'A': 7, 'G': 8, 'B': 9, **{str(i): i - 1 for i in range(1, 7)}}
UNITS = {
    'trapitemlist': ('// Packed item codes selected by area, floor and chest type.',
                     lists('areaItemList', grid('areaItemList', 5, 6)) + lists('DangerItemBoxList', grid('DangerItemBoxList', 5, 6))
                     + lists('SukaItemBoxList', [f'SukaItemBoxList{s}' for s in range(5)])),
    'itemlist': ('// Item and equipment code lists drawn from by area, shop, and reward tables.',
                 lists('ItemBoxList', grid('ItemBoxList', 5, 6)) + lists('idolItemList', grid('idolItemList', 5, 6))
                 + lists('idolSubItemList', [f'idolSubItemList{s}' for s in range(5)])),
    'enelist': ('// Enemy lists: the enemy codes each area level can spawn, and the list table.',
                lists('enemyList', grid('enemyList', 5, 7), 'enemy', lookup=False)
                + [('ccEnemyListInfo', 'enemylist', False, [5, 7], None)]),
    'shoplist': ('// Shop stock lists: the items each shop sells.',
                 shops([('itemShopItemList', [24] * 5), ('equipShopItemList', [24] * 5), ('magicShopItemList', [25, 25, 24, 24, 24])])),
    'charitem': ("// Characters' item lists.",
                 [('playerDefaultItemList', 'stack', False, [24], None), ('playerDefaultImportantItemList', 'stack', False, [24], None),
                  ('spcDefaultItemList', 'stack', False, [18, 10], None)]),
    'tradelst': ('// Trade lists: the items characters offer and accept in trades.',
                 [('spcTradeRateTbl', 'short', False, [17, 14], None), ('npcTradeRateTbl', 'short', False, [48, 14], None),
                  ('spcDefTradeList', 'trade', False, [17, 16], None), ('npcDefTradeList', 'trade', False, [48, 16], None),
                  ('tpcTradeList', 'stack', False, [24, 3, 4], None)]),
    'fetbl': ('// Equipment IDs in fountain rank order.',
              [(f'feTbl{k}', 'equipment', False, None, FE_CATEGORIES[k]) for k in 'HAGB123456']
              + [('feTbl', 'lookup', False, [10], None)]),
}


class Labels:
    """Item and enemy names from the retail tables."""

    def __init__(self, elf, gcmn):
        self.items = []
        for table, size in NAME_TABLES:
            entry = symbol(elf, table)
            base = entry['st_value'] - GCMN_BASE
            self.items.append([string(gcmn, struct.unpack_from('<I', gcmn, offset)[0])
                               for offset in range(base, base + entry['st_size'], size)])
        entry = symbol(elf, 'enemyTbl')
        base = entry['st_value'] - GCMN_BASE
        self.enemies = [string(gcmn, struct.unpack_from('<I', gcmn, offset)[0])
                        for offset in range(base, base + entry['st_size'], ENEMY_SIZE)]

    def item(self, category, index, count=None):
        code = f'{LETTERS[category]}{index:03d}'
        if count is not None:
            code += f' x{count}'
        if category < len(self.items) and index < len(self.items[category]):
            return f'{code} {self.items[category][index]}'
        return code

    def enemy(self, index):
        return f'{index:03d} {self.enemies[index]}' if 0 <= index < len(self.enemies) else f'{index:03d}'


def string(gcmn, address):
    start = address - GCMN_BASE
    return gcmn[start:gcmn.index(b'\0', start)].decode('cp932')


def parse(text, category=None):
    """The (category, index) of a label's code; category, when given, is the only one allowed."""
    code = text.split(maxsplit=1)[0]
    found = LETTERS.find(code[0]) if len(code) == 4 and code[1:].isdigit() else -1
    if found < 0 or (category is not None and found != category):
        raise ValueError(f'{text!r} is not an item code{"" if category is None else " for category " + LETTERS[category]}')
    return found, int(code[1:])


def parse_stack(text):
    """(category, index, count) of an item stack label."""
    words = text.split()
    if len(words) < 2 or words[1][:1] != 'x' or not words[1][1:].isdigit():
        raise ValueError(f'{text!r} is not an item code and count, such as R000 x5')
    category, index = parse(text)
    return category, index, int(words[1][1:])


def parse_enemy(text):
    code = str(text).split(maxsplit=1)[0]
    if not code.isdigit():
        raise ValueError(f'{text!r} is not an enemy number')
    return int(code)


def nest(values, shape):
    """Values in row-major order as nested lists of shape's outer dimensions."""
    for size in reversed(shape[1:]):
        values = [values[i:i + size] for i in range(0, len(values), size)]
    return values


def flatten(value, shape, where):
    if len(shape) == 1:
        if len(value) != shape[0]:
            raise ValueError(f'{where} needs {shape[0]} entries, not {len(value)}')
        return list(value)
    if len(value) != shape[0]:
        raise ValueError(f'{where} needs {shape[0]} rows, not {len(value)}')
    return [item for i, row in enumerate(value) for item in flatten(row, shape[1:], f'{where}[{i}]')]


def unpack(disc, elf_path, out):
    gcmn = (disc / 'DATA' / 'GCMN.PRG').read_bytes()
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        labels = Labels(elf, gcmn)
        addresses, sizes = {}, {}
        for unit, (_, declarations) in UNITS.items():
            tables = {}
            for name, kind, _, shape, category in declarations:
                entry = symbol(elf, name)
                addresses[entry['st_value']] = name
                sizes[name] = entry['st_size'] // ELEMENT_SIZES[kind]
                raw = read_address(elf, entry['st_value'], entry['st_size']) if entry['st_value'] < GCMN_BASE else \
                    gcmn[entry['st_value'] - GCMN_BASE:entry['st_value'] - GCMN_BASE + entry['st_size']]
                tables[name] = nest(decode(kind, raw, category, labels, addresses, sizes), shape or [None])
            path = out / 'TEXT' / f'{unit}.json'
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(dumps(tables))


def stack_label(entry, labels):
    index, category, count = entry
    if (index, category) == (-1, -1):
        if count:
            raise ValueError(f'an empty item stack has count {count}')
        return None
    return labels.item(category, index, count)


def decode(kind, raw, category, labels, addresses, sizes):
    if kind == 'item':
        return [None if v == -1 else labels.item(v >> 16, v & 0xFFFF) for v in struct.unpack(f'<{len(raw) // 4}i', raw)]
    if kind == 'equipment':
        return [labels.item(category, v) for v in struct.unpack(f'<{len(raw) // 2}h', raw)]
    if kind == 'enemy':
        return [labels.enemy(v) for v in struct.unpack(f'<{len(raw) // 4}i', raw)]
    if kind == 'short':
        return list(struct.unpack(f'<{len(raw) // 2}h', raw))
    if kind == 'stack':
        return [stack_label(entry, labels) for entry in struct.iter_unpack('<hbb', raw)]
    if kind == 'trade':
        out = []
        for index, item_category, count, switch in struct.iter_unpack('<hbbi', raw):
            item = stack_label((index, item_category, count), labels)
            if item is None and switch:
                raise ValueError(f'an empty trade has switch {switch}')
            out.append(None if item is None else [item, switch])
        return out
    if kind == 'enemylist':
        out = []
        for pointer, count in struct.iter_unpack('<Ii', raw):
            target = addresses[pointer]
            if count != sizes[target]:
                raise ValueError(f'{target} has {sizes[target]} entries but a count of {count}')
            out.append(target)
        return out
    return [addresses[v] for v in struct.unpack(f'<{len(raw) // 4}I', raw)]


def dumps(tables):
    """JSON with one table row per line."""
    lines = []
    for name, value in tables.items():
        if value and isinstance(value[0], list) and not isinstance(value[0][0], str):
            rows = [json.dumps(row, ensure_ascii=False) for row in value]
        else:
            rows = [json.dumps(item, ensure_ascii=False) for item in value]
        lines.append(f' {json.dumps(name)}: [\n' + ',\n'.join('  ' + row for row in rows) + '\n ]')
    return '{\n' + ',\n'.join(lines) + '\n}\n'


def initialiser(kind, value, category, where):
    if kind == 'item':
        if value is None:
            return '-1'
        found, index = parse(value)
        return f'0x{found << 16 | index:08X}'
    if kind == 'equipment':
        return str(parse(value, category)[1])
    if kind == 'enemy':
        return str(parse_enemy(value))
    if kind == 'short':
        return str(int(value))
    if kind == 'stack':
        if value is None:
            return '{ -1, -1, 0 }'
        found, index, count = parse_stack(value)
        if count > 127:
            raise ValueError(f'{where}: {value!r} holds more than 127')
        return f'{{ {index}, {found}, {count} }}'
    if kind == 'trade':
        if value is None:
            return '{ { -1, -1, 0 }, 0 }'
        return f'{{ {initialiser("stack", value[0], None, where)}, {int(value[1])} }}'
    return value


def include(unit, tables):
    header, declarations = UNITS[unit]
    lines = [header, GENERATED, '']
    lengths = {}
    for name, kind, static, shape, category in declarations:
        value = tables[name]
        where = f'TEXT/{unit}.json {name}'
        if kind == 'enemylist':
            names = flatten(value, shape, where)
            missing = [target for target in names if target not in lengths]
            if missing:
                raise ValueError(f'{where}: {missing[0]} is not an enemy list before it')
            rows = nest([f'{{ {target}, {lengths[target]} }}' for target in names], shape)
            lines.append(f'ccEnemyList {name}[{shape[0]}][{shape[1]}] = {{')
            lines += ['    { ' + ', '.join(row) + ' },' for row in rows]
            lines += ['};', '']
            continue
        if kind == 'lookup':
            ctype = 'short*' if unit == 'fetbl' else 'int*'
            items = flatten(value, shape, where)
        else:
            ctype = CTYPES[kind]
            items = [initialiser(kind, item, category, f'{where}[{i}]')
                     for i, item in enumerate(flatten(value, shape or [len(value)], where))]
        lengths[name] = len(items)
        dims = ''.join(f'[{size}]' for size in (shape or [len(items)]))
        declaration = f'{"static " if static else ""}{ctype} {name}{dims}'
        if shape and len(shape) > 1:
            rows = nest(items, shape)
            lines.append(f'{declaration} = {{')
            lines += ['    ' + brace(row) + ',' for row in rows]
        else:
            per_line = 4 if kind in ('stack', 'trade') else 6 if kind == 'lookup' else 8 if kind == 'item' else 12
            lines.append(f'{declaration} = {{')
            lines += ['    ' + ', '.join(items[i:i + per_line]) + ',' for i in range(0, len(items), per_line)]
        lines += ['};', '']
    return lines


def brace(row):
    return '{ ' + ', '.join(brace(item) if isinstance(item, list) else item for item in row) + ' }'


def pack(src, include_path):
    for unit in UNITS:
        path = src / 'TEXT' / f'{unit}.json'
        if path.exists():
            lines = include(unit, json.loads(path.read_text()))
        else:  # older trees use the bundled retail include
            lines = Path('include/source', f'{unit}_tables.inc').read_text().splitlines()
        write_include(include_path / 'source' / f'{unit}_tables.inc', lines)
