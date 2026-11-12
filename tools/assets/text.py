"""Game text: the executable's and overlays' message tables as editable JSON.

Each text unit unpacks to TEXT/<unit>.json under disc/, one line per message, with strings decoded from Shift-JIS
(code page 932) to UTF-8. A byte or pair that does not survive that round trip is written «81AD». The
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

Board units (bbsmsg, bbsmsgP in TOPPAGE) hold message-board posts (ccBBSMsgList: a date index, title, poster,
and body like a mail's) and threads (ccBBSThreadList: a title, the index of the thread's first post, and its
post count).

String units (menumsg and loaddisp in the executable; spcchat and rtownnpc in GCMN) hold arrays of strings and single
strings: menu labels and help, party members' chat, and the town players' speech bubbles. rtownnpc's chat tables
are static and sit among its other data; only they are generated. A string with embedded NULs is a list of its lines. Objects small
enough for the small data section land there, as the compiler places them; the JSON lists every object in source
order, recovered by taking next whichever object first uses the next string in the retail layout.

Parameter units (itemtbl, equiptbl, skilltbl, enemytbl, bosstbl, npctbl, gimtbl in GCMN; chartbl in DEMO; srdata in
DESKTOP) hold arrays of classes whose names, models, and descriptions sit among stats, item codes (four-character
constants such as 'R000'), prices, and pointers to entry functions, messages, and animations. Every field is kept by its DWARF name.

Mixed units (book in GCMN and world_man in the executable) preserve the original order of strings,
messages, reward tables, and world-generation records. Book messages have four string slots; their chain
pointers name another message in the same unit. Layouts and declaration order are in table_units.py.

Retail strings sometimes carry extra NULs that the game never reads but that keep each string's size, which
MWCC aligns to 16 bytes from 16 bytes up and to 8 below. Unpacking recovers them from the retail layout:
messages get extra empty lines after the three, and mail bodies a "pad" count.
"""
import json
import re
import struct
from pathlib import Path

from elftools.elf.elffile import ELFFile

import table_units
from executable import GCMN_BASE, objects, read_address, symbol, write_include

ENCODING = 'cp932'
LINES = 3
GENERATED = '// tools/assets/assets.py regenerates this file.'
DESKTOP_BASE = 0x400800
TOPPAGE_BASE = 0x400800
DEMO_BASE = 0x400800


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


class BoardUnit:
    kind = 'board'

    def __init__(self, posts, threads, overlay):
        self.posts, self.threads, self.overlay = posts, threads, overlay


class StringUnit:
    """Arrays of strings and single strings in address ranges (first object, last object); shapes gives the
    two-dimensional arrays and scalars the single strings."""
    kind = 'strings'

    def __init__(self, ranges, header, shapes=None, scalars=(), overlay=None, static=False):
        self.ranges, self.header, self.overlay, self.static = ranges, header, overlay, static
        self.shapes, self.scalars = shapes or {}, set(scalars)


class ParamUnit:
    """Arrays of a parameter class whose fields mix strings with numbers, given as (name, field) pairs: 's' a
    string, 'aN' a string in a char[N], 'i' an int, 'c' an int given as a four-character code, 'h' a short, 'f' a
    float, 'p' a pointer to a symbol (a function by its unmangled name), 'xN' N bytes of the compiler's alignment
    padding, 'z' an int member the header declares over a gap the DWARF leaves (always zero), a (field, count) tuple
    an array, and a list of pairs a member class. A table is a name, or (name, class, fields) when it differs from the
    unit's. externs gives the declaration of each symbol a pointer field (by its dotted path) may name, or None
    for a table defined earlier in the unit."""
    kind = 'params'

    def __init__(self, cls, fields, tables, header, overlay, externs=None, literal_boundary=True):
        # Whether the unit's last string is padded up to the next object, as when function literals follow it.
        self.literal_boundary = literal_boundary
        self.tables = [(t, cls, fields) if isinstance(t, str) else t for t in tables]
        self.header, self.overlay, self.externs = header, overlay, externs or {}


class MixedUnit:
    """Primitive arrays, pointer strings, and scalar/array records sharing one source literal pool."""
    kind = 'mixed'

    def __init__(self, declarations, overlay=None):
        self.declarations = declarations
        self.tables = [(name, cls, table_units.SCHEMAS[cls]) for name, cls, _ in declarations]
        self.overlay = overlay
        # Function literals follow these table literals in the same TU; they constrain their own alignment.
        self.literal_boundary = False


ITEM_FIELDS = [('name', 's'), ('code', 'c'), ('skillID', 'i'), ('price', 'i'), ('str', 's')]
EQUIPMENT_FIELDS = [
    ('name', 's'), ('ccsname', 's'), ('auraSW', 'h'),
    ('elm', [('battleAbility', [(name, 'h') for name in 'pAtk pDef pHit pEva mAtk mDef mHit mEva'.split()]),
             ('attribute', [(name, 'h') for name in 'soil water fire wind thunder dark'.split()]),
             ('tolerance', [('spirit', 'h'), ('body', 'h')])]),
    ('beff', [(name, 'h') for name in 'drainHP drainSP critical dying invincible'.split()]),
    ('code', 'c'), ('level', 'h'), ('skillID', ('h', 3)), ('price', 'i'), ('str', 's')]
CHAR_BASE_FIELDS = [('name', 's'), ('ccsname', 's'), ('type', 'i'), ('id', 'h'), ('level', 'h'), ('exp', 'h'), (None, 'x2'),
                    ('gold', 'i'), ('height', 'f'), ('width', 'f'), ('msg', 'p')]
BOSS_FIELDS = [
    ('base', CHAR_BASE_FIELDS), ('maxHP', 'h'), ('maxSP', 'h'), ('elm', EQUIPMENT_FIELDS[3][1]), ('beff', EQUIPMENT_FIELDS[4][1]),
    ('maxPP', 'h'), ('pDefPP', 'h'), ('mDefPP', 'h'), ('item', ('i', 3)), ('Exdefense', 'h'), (None, 'x2')]
ENTRY_FIELDS = [('exist', 'i'), ('func', 'p'), ('esize', 'i'), ('ep', 'p'), ('ccsc', 'p'), ('ccsc2', 'p'), ('anm', 'p'), (None, 'z'),
                ('clut', 'a30'), (None, 'x2'), ('fileList', [('category', 'i'), ('name', 's')])]
ENTRY_EXTERNS = {'param.base.msg': 'extern ccEvMsgData {}[];', 'entry.func': 'ccChar* {}(ccEntry* entry);',
                 'entry.anm': 'extern char {}[][30];', 'func': 'ccChar* {}(ccEntry* entry);'}
SKILL_FIELDS = [
    ('name', 's'), ('filename', 's'), ('atk', 'h'), ('hit', 'h'),
    ('attribute', [(name, 'h') for name in 'soil water fire wind thunder dark'.split()]),
    ('condition', 'i'), ('triggerRange', 'f'), ('targetRange', 'f'), ('targetType', 'i'), ('cost', 'i'), ('type', 'i'),
    ('level', 'h'), ('dmgRate', 'h'), ('str', 's')]

LEVEL_UP_FIELDS = [('maxHP', 'h'), ('maxSP', 'h')] + EQUIPMENT_FIELDS[3][1]
NPC_FIELDS = [('param', [('base', CHAR_BASE_FIELDS)]), (None, 'z'), ('entry', ENTRY_FIELDS)]
ENEMY_FIELDS = [
    ('param', BOSS_FIELDS), ('entry', ENTRY_FIELDS),
    ('think', [(name, 'f') for name in 'area territory viewRange atkRangeA atkRangeB atkRangeC'.split()]
     + [('attackDelay', 'i'), ('maxSpd', 'f'), ('anmSpd', 'f'), ('targetType', 'i')]),
    ('skill', [('atc0', SKILL_FIELDS), ('atc1', SKILL_FIELDS), ('mag0', 'i'), ('mag1', 'i'), ('ski0', SKILL_FIELDS),
               ('ski1', SKILL_FIELDS)])]
SR_FIELDS = [('x', 'i'), ('y', 'i'), ('str', 's')]
SR_GROUP_FIELDS = [('data', 'p'), ('dataNum', 'i'), ('bgName', 's')]
SR_TABLES = ['g_srData' + name for name in (
    'CharacterDesign ScriptEditor Scenario RadioActor RadioActor2 RadioActor3 RadioActor4 RadioActor5 JpRec UsRec UsRec2 '
    'Move CC_Plan_Graphic CC_Graphic2 CC_Program CC_Sound UsStaff WebDesign GrandDesign Producer Producer2 Manufacture '
    'Manufacture2 Player ProjectName TobeContinued').split()]
RACE_FIELDS = [('func', 'p'), ('raceNum', 'i'), ('seCategory', 'i')]
SPC_FIELDS = [
    ('base', CHAR_BASE_FIELDS), ('maxHP', 'h'), ('maxSP', 'h'), ('elm', EQUIPMENT_FIELDS[3][1]),
    ('equipment', [(name, 'h') for name in 'head body arm leg weapon shield'.split()]), ('velocity', 'f'), ('job', 'h'),
    ('friendship', 'h')]


def field_format(fields):
    """The packed struct format of fields, with their padding given as fields."""
    out = ''
    for _, field in fields:
        if isinstance(field, list):
            out += field_format(field)
        elif isinstance(field, tuple):
            out += field_format([(None, field[0])] * field[1])
        else:
            out += f'{field[1:]}{field[0].replace("a", "s")}' if field[0] in 'xa' else {
                's': 'I', 'i': 'i', 'b': 'b', 'z': 'i', 'c': 'i', 'h': 'h', 'f': 'f', 'p': 'I'}[field]
    return out


class Memory:
    """Reads a unit's addresses from the executable, or from its overlay file."""

    def __init__(self, elf, disc, overlay):
        self.elf, self.image = elf, None
        if overlay:
            self.image, self.base = (disc / overlay[0]).read_bytes(), overlay[1]

    def read(self, address, size):
        if self.image is None or not self.base <= address < self.base + len(self.image):
            return read_address(self.elf, address, size)
        return self.image[address - self.base:address - self.base + size]

    def string(self, address):
        return self.read(address, 512).split(b'\0')[0]


UNITS = {
    'book': MixedUnit(table_units.BOOK, ('DATA/GCMN.PRG', GCMN_BASE)),
    'world_man': MixedUnit(table_units.WORLD),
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
    'menumsg': StringUnit(
        [('personalMenuHelp', 'gateWordListMsg'), ('resetMenuInfo', 'epitaphStr0X')],
        ['// Menu labels, help, and warnings: arrays of strings and single strings. A string with \\0 inside holds',
         '// several lines.'],
        shapes={'dataDrainEvolutionStr': (11, 4), 'statusMenuHelp': (5, 15)},
        scalars='ctrlMenuStr soundMenuStr ctrlMenuStrBtn ctrlMenuStrCam ctrlMenuStrMov dialogDefault dialogOnOff dialogVoice '
                'chatMenuStr chatMenuTag skillMenuTag itemMenuTag impItemMenuTag targetMenuInfo targetMenuWarn targetMenuDrainWarn '
                'dataDrainWarn statusClassStr gateoutMenuInfo logoutMenuInfo inBattleMenuWarn getItemMenuStr getTrapMenuStr '
                'getSkillMenuStr timeIdolMenuStr fountainMenuStr fountainNameStr breederMenuStr breedingMenuStr tradeMenuStr shopStr '
                'recordMenuStr gtHackInfo gtMenuInfo gtNewStr0 gtTownMenuStr serverStr gtHackStr gtTownMenuWarn gtListMenuWarn '
                'addAreaCodeStr deadInfo showMapInfo statusUpStr trapDischargeStr puccigusoCallWarnStr installWarnStr tpcTalkStr '
                'cheatHpStr newMailStr kyviaStatusStr'.split()),
    'spcchat': StringUnit(
        [('chatCmdStandbyAcceptMessages', 'walkingTalkMessages')],
        ["// Party members' chat: arrays of strings, most by character (19) and variant (3)."],
        shapes={name: (19, 3) for name in (
            'chatCmdAcceptMessages chatCmdUseAllAttackSkillAcceptMessages enteredFieldMessages victoryMessages neutralMessages '
            'bullMessages dashForEnemyMessages timidMessages smallDamagedMessages damagedMessages fatalDamagedMessages '
            'attackSmallHitMessages attackHitMessages attackFatalHitMessages reencounterMessages walkingTalkMessages').split()},
        overlay=('DATA/GCMN.PRG', GCMN_BASE)),
    'rtownnpc': StringUnit(
        [('rtpcChatTbl', 'rtpc4ChatTbl')],
        ["// Town players' speech bubbles: general, by shop (weapon, magic, item, elf, record, gate), and conversations."],
        overlay=('DATA/GCMN.PRG', GCMN_BASE), static=True),
    'enemytbl': ParamUnit(
        'ccEnemyTable', ENEMY_FIELDS, [('ccEntryRaceTbl', 'ccEnemyRace', RACE_FIELDS), 'enemyTbl'],
        ['// Enemies: each race\'s entry function, then every enemy\'s parameters (name, model, stats), entry (entry',
         '// function, animations, colour table, file), behaviour, and attacks and skills.'],
        ('DATA/GCMN.PRG', GCMN_BASE), ENTRY_EXTERNS),
    'bosstbl': ParamUnit(
        'ccBossParamData', BOSS_FIELDS, ['bossTbl'],
        ['// Bosses: name, model, type, ID, level, experience, gold, size, stats, battle effects, PP, items, and Exdefense.'],
        ('DATA/GCMN.PRG', GCMN_BASE)),
    'npctbl': ParamUnit(
        'ccNpcTable', NPC_FIELDS, ['npcTbl'],
        ['// Town characters: name, model, size, and messages, then the entry (entry function, animations, colour table,',
         '// file).'],
        ('DATA/GCMN.PRG', GCMN_BASE), ENTRY_EXTERNS),
    'gimtbl': ParamUnit(
        'ccGimmickTable', NPC_FIELDS, ['gimmickTbl'],
        ['// Field objects (treasure, food, idols, gates): name, model, and size, then the entry (entry function,',
         '// animations, colour table, file).'],
        ('DATA/GCMN.PRG', GCMN_BASE), ENTRY_EXTERNS),
    'skilltbl': ParamUnit(
        'ccSkillParam', SKILL_FIELDS, ['skillTbl'],
        ['// Skills: name, file, attack, hit, attributes, condition, ranges, target type, cost, type, level, damage rate,',
         '// and description.'],
        ('DATA/GCMN.PRG', GCMN_BASE)),
    'BossSkilltbl': ParamUnit(
        'ccSkillParam', SKILL_FIELDS, ['BossSkillTbl'],
        ['// Boss skills: name, effect file, attack, hit, attributes, condition, ranges, target, cost, type, level, damage',
         '// rate, and description.'],
        ('DATA/GCMN.PRG', GCMN_BASE), literal_boundary=False),
    'LvUpPar': ParamUnit(
        'ccLevelUpTbl', LEVEL_UP_FIELDS, ['LevelUpParamTbl'],
        ["// Each party character's gains per level, by character ID: HP, SP, battle abilities, attributes, and",
         '// tolerances.'],
        ('DATA/GCMN.PRG', GCMN_BASE)),
    'itemtbl': ParamUnit(
        'ccItemParam', ITEM_FIELDS, 'itemTblR itemTblD itemTblU itemTblX itemTblT itemTblE'.split(),
        ['// Items by category: name, item code, skill, price, and description.'],
        ('DATA/GCMN.PRG', GCMN_BASE)),
    'equiptbl': ParamUnit(
        'ccEquipmentParam', EQUIPMENT_FIELDS,
        ['equipmentHeadTbl', 'equipmentBodyTbl', 'equipmentArmTbl', 'equipmentLegTbl'] + [f'equipmentWeapon{i}Tbl' for i in range(1, 7)],
        ['// Equipment by slot, weapons by class: name, model, stats, item code, level, skills, price, and description.'],
        ('DATA/GCMN.PRG', GCMN_BASE)),
    'chartbl': ParamUnit(
        'ccSpcParamData', SPC_FIELDS, ['charTbl'],
        ['// Party characters: name, model, size, stats, starting equipment, walking speed, class, and friendship.'],
        ('DATA/DEMO.PRG', DEMO_BASE), {'base.msg': 'extern ccEvMsgData* {}[];'}),
    'srdata': ParamUnit(
        'ccSRData', SR_FIELDS, SR_TABLES + [('g_srDataGrp', 'ccSRDataGrp', SR_GROUP_FIELDS)],
        ['// Staff roll: each page\'s lines (x, y, text), then the pages (lines, line count, background texture). Two',
         '// pages\' lines (g_srDataTop and g_srDataHomePage in the DWARF) did not survive the link; their pointers are null.'],
        ('DATA/DESKTOP.PRG', DESKTOP_BASE), {'data': None}),
    'loaddisp': StringUnit(
        [('townNameTbl', 'serverNameTbl')],
        ["// Loading screen: each town's title, name, and server letter, and the server letters."],
        shapes={'townNameTbl': (5, 3)}, static=True),
    'bbsmsg': BoardUnit('bbsMsgTbl', 'bbsThreadTbl', ('DATA/TOPPAGE.PRG', TOPPAGE_BASE)),
    'bbsmsgP': BoardUnit('bbsMsgTblP', 'bbsThreadTblP', ('DATA/TOPPAGE.PRG', TOPPAGE_BASE)),
}


# A byte or pair Shift-JIS cannot decode, such as the game font's own glyph 81 AD, is written «81AD». Neither
# guillemet is in code page 932, so no editable string can contain one otherwise.
GLYPH = re.compile(r'«([0-9A-F]{2}(?:[0-9A-F]{2})?)»')


def decode(raw):
    try:
        text = raw.decode(ENCODING)
        if text.encode(ENCODING) == raw:
            return text
    except UnicodeDecodeError:
        pass
    out, i = [], 0
    while i < len(raw):
        width = 2 if (0x81 <= raw[i] <= 0x9F or 0xE0 <= raw[i] <= 0xFC) and i + 1 < len(raw) else 1
        piece = raw[i:i + width]
        try:
            char = piece.decode(ENCODING)
            if char.encode(ENCODING) != piece:
                raise UnicodeDecodeError(ENCODING, piece, 0, width, 'no round trip')
            out.append(char)
        except UnicodeDecodeError:
            out.append(f'«{piece.hex().upper()}»')
        i += width
    return ''.join(out)


def encode(value, where):
    if isinstance(value, dict):  # older trees
        return bytes.fromhex(value['hex'])
    out = b''
    for index, part in enumerate(GLYPH.split(value)):
        if index % 2:
            out += bytes.fromhex(part)
            continue
        try:
            out += part.encode(ENCODING)
        except UnicodeEncodeError as error:
            raise ValueError(f'{where}: {value!r} has a character Shift-JIS cannot hold') from error
    return out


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

    def place(self, end=None):
        """Give each paddable literal the size that reproduces the retail layout. A literal's size decides its
        own alignment as well as where the next one lands, so find every feasible size from the end, then take
        the smallest from the start; holders receive the number of extra NULs. Given the next object (its address
        and alignment), the last literal must also reach it."""
        ordered = sorted(self.entries.values(), key=lambda literal: literal[0])
        feasible = [None] * len(ordered)
        for index in range(len(ordered) - 1, -1, -1):
            address, size, holders = ordered[index]
            last = index + 1 == len(ordered)
            limit = (end[0] if end else address + size) if last else ordered[index + 1][0]
            sizes = range(size, limit - address + 1) if holders else [size]
            feasible[index] = [total for total in sizes if address % alignment(total) == 0 and ((
                last and (not end or -(-(address + total) // end[1]) * end[1] == end[0])) or not last and any(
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


def body_strings(memory, literals, row, title, sender, count, body, sender_field='from'):
    """Decode a mail's or post's title, sender, and body of count lines into row, noting their literals."""
    row['title'] = decode(memory.string(title)) if title else None
    row[sender_field] = decode(memory.string(sender)) if sender else None
    for address in (title, sender):
        if address:
            literals.add(address, len(memory.string(address)) + 1)
    if body:
        lines = read_lines(memory, body, count)
        row['lines'] = [decode(line) for line in lines]
        literals.add(body, sum(len(line) + 1 for line in lines), lambda extra: row.update(pad=extra) if extra else None)
    else:
        row['lines'] = None


def unpack_mail(elf, memory, unit):
    literals = Literals()

    def strings(row, title, sender, count, body):
        body_strings(memory, literals, row, title, sender, count, body)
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


def unpack_board(elf, memory, unit):
    literals, posts, threads = Literals(), [], []
    entry = symbol(elf, unit.posts)
    start = entry['st_value']
    for i in range(0, entry['st_size'], 20):
        date, title, poster, count, body = struct.unpack('<iIIiI', memory.read(start + i, 20))
        row = {'dateindex': date}
        body_strings(memory, literals, row, title, poster, count, body, 'transname')
        posts.append(row)
    entry = symbol(elf, unit.threads)
    for i in range(0, entry['st_size'], 12):
        title, first, count = struct.unpack('<IIi', memory.read(entry['st_value'] + i, 12))
        if first and (first - start) % 20:
            raise ValueError(f'{unit.threads}[{i // 12}] does not point at a post')
        threads.append({'title': decode(memory.string(title)) if title else None,
                        'msgList': (first - start) // 20 if first else None, 'msgNum': count})
        if title:
            literals.add(title, len(memory.string(title)) + 1)
    literals.place()
    return {unit.posts: posts, unit.threads: threads}


def string_value(lines, pad):
    value = lines[0] if len(lines) == 1 else lines
    return {'lines': lines, 'pad': pad} if pad else value


def unpack_strings(elf, memory, unit):
    sections = []
    for first, last in unit.ranges:
        start, end = symbol(elf, first)['st_value'], symbol(elf, last)['st_value'] + symbol(elf, last)['st_size']
        sections.append([entry for entry in objects(elf) if start <= entry['st_value'] < end and entry['st_size']])
    pointers = {entry.name: [p for p in struct.unpack(f'<{entry["st_size"] // 4}I', memory.read(entry['st_value'], entry['st_size']))]
                for section in sections for entry in section}
    addresses = sorted({p for values in pointers.values() for p in values if p})
    # The last string is read to its NUL; nothing after it constrains its size.
    bounds = addresses[1:] + [addresses[-1] + len(memory.string(addresses[-1])) + 1]
    literals, decoded = Literals(), {}
    for address, following in zip(addresses, bounds):
        content = memory.read(address, following - address).rstrip(b'\0')
        lines = content.split(b'\0')
        entry = {'lines': [decode(line) for line in lines], 'pad': 0}
        decoded[address] = entry
        literals.add(address, len(content) + 1, lambda extra, entry=entry: entry.update(pad=extra))
    literals.place()
    # Source order: the next object is the one that first uses the next string in the layout.
    order, queues, emitted, pending = [], [list(section) for section in sections], set(), list(addresses)
    while any(queues):
        while pending and pending[0] in emitted:
            pending.pop(0)
        def first_new(entry):
            return next((p for p in pointers[entry.name] if p and p not in emitted), None)
        heads = [queue for queue in queues if queue]
        chosen = next((q for q in heads if first_new(q[0]) is None), None) or next(
            (q for q in heads if first_new(q[0]) == (pending[0] if pending else None)), None)
        if chosen is None:
            raise ValueError('no declaration order reproduces the string layout')
        entry = chosen.pop(0)
        emitted.update(p for p in pointers[entry.name] if p)
        order.append(entry)
    tables = {}
    for entry in order:
        values = [string_value(decoded[p]['lines'], decoded[p]['pad']) if p else None for p in pointers[entry.name]]
        if entry.name in unit.scalars:
            tables[entry.name] = {'string': values[0]}
        elif entry.name in unit.shapes:
            rows, columns = unit.shapes[entry.name]
            tables[entry.name] = [values[r * columns:(r + 1) * columns] for r in range(rows)]
        else:
            tables[entry.name] = values
    return tables


def unpack_params(elf, memory, unit):
    records = {}
    for table, _, fields in unit.tables:
        form = '<' + field_format(fields)
        entry = symbol(elf, table)
        raw = memory.read(entry['st_value'], entry['st_size'])
        records[table] = [struct.unpack_from(form, raw, i) for i in range(0, len(raw), struct.calcsize(form))]
    fields_of = {table: fields for table, _, fields in unit.tables}
    # A string runs to the next one, and the last to its first empty line; NULs inside separate its lines. The
    # last string's padding reaches the next object, a literal aligned by its own size.
    strings = sorted({value for table, rows in records.items() for row in rows
                      for value, kind in zip(row, kinds(fields_of[table])) if kind == 's' and value})
    literals, decoded = Literals(), {}
    for address, following in zip(strings, strings[1:] + [None]):
        raw = memory.read(address, following - address) if following else memory.read(address, 4096).split(b'\0\0')[0] + b'\0'
        lines = raw.rstrip(b'\0').split(b'\0')
        entry = decoded[address] = {'lines': [decode(line) for line in lines], 'pad': 0}
        literals.add(address, len(raw.rstrip(b'\0')) + 1, lambda extra, entry=entry: entry.update(pad=extra))
    if unit.literal_boundary and strings:
        following = next(entry for entry in objects(elf) if entry['st_value'] > strings[-1])
        literals.place((following['st_value'], alignment(following['st_size'])))
    else:
        literals.place()

    names = {entry['st_value']: entry.name.split('__F')[0] if entry['st_info']['type'] == 'STT_FUNC' else entry.name
             for entry in elf.get_section_by_name('.symtab').iter_symbols()
             if entry['st_info']['type'] in ('STT_OBJECT', 'STT_FUNC') and entry['st_value']}

    def build(fields, values):
        row = {}
        for name, field in fields:
            if isinstance(field, str) and field[0] == 'x':
                continue
            if isinstance(field, list):
                row[name] = build(field, values)
            elif isinstance(field, tuple):
                row[name] = [build([('value', field[0])], values)['value'] for _ in range(field[1])]
            elif field == 's':
                address = next(values)
                row[name] = string_value(decoded[address]['lines'], decoded[address]['pad']) if address else None
            elif field == 'c':
                row[name] = tag(next(values))
            elif field == 'f':
                row[name] = short_float(next(values))
            elif field == 'p':
                address = next(values)
                if address and address not in names:
                    raise ValueError(f'{name}: {address:#x} is not the start of a symbol')
                row[name] = names[address] if address else None
            elif field == 'z':
                if next(values):
                    raise ValueError('a member over a DWARF gap is not zero')
            elif field[0] == 'a':
                raw = next(values)
                text = raw.split(b'\0')[0]
                if raw[len(text):].strip(b'\0'):
                    raise ValueError(f'{name}: {raw!r} has bytes after its NUL')
                row[name] = decode(text)
            else:
                row[name] = next(values)
        return row
    return {table: [build(fields_of[table], iter(row)) for row in rows] for table, rows in records.items()}


def unpack_mixed(elf, memory, unit):
    records = unpack_params(elf, memory, unit)
    out = {}
    for name, cls, count in unit.declarations:
        rows = records[name]
        if cls in ('int', 'char*'):
            rows = [row['value'] for row in rows]
        out[name] = rows if count is not None else rows[0]
    return out


def include_mixed(unit, name, tables):
    expected = {table for table, _, _ in unit.declarations}
    if set(tables) != expected:
        raise ValueError(f'TEXT/{name}.json must retain its declared table names')
    lines = [GENERATED, '']
    messages = {table for table, cls, _ in unit.declarations if cls == 'ccMsgData'}
    chains = {value['chain'] for table, value in tables.items() if table in messages and value['chain']}
    if chains - messages:
        raise ValueError('message chain must name a message in this unit')
    lines += [f'extern ccMsgData {target};' for target in sorted(chains)]
    for table, cls, count in unit.declarations:
        value = tables[table]
        rows = value if count is not None else [value]
        text = []
        for row in rows:
            where = f'TEXT/{name}.json {table}'
            if cls == 'char*':
                text.append(string_literal(row, where))
            elif cls == 'int':
                text.append(str(int(row)))
            elif cls == 'ccMsgData':
                if len(row['str']) > 4:
                    raise ValueError('ccMsgData has four string slots')
                strings = list(row['str'])
                while strings and strings[-1] is None:
                    strings.pop()
                fields = [hex(row['emode']), row['chain'] or '0']
                if strings:
                    fields.append('{ ' + ', '.join(string_literal(v, where) for v in strings) + ' }')
                text.append('{ ' + ', '.join(fields) + ' }')
            else:
                text.append(initialiser(table_units.SCHEMAS[cls], row, where, mixed_number))
        if table in table_units.COMMENTS:
            lines.append(f'// {table_units.COMMENTS[table]}')
        if count is None:
            lines += [f'{cls} {table} = {text[0]};', '']
        else:
            lines += array_lines(f'{cls} {table}[{len(rows)}]', text, table_units.ROW_WIDTHS.get(table)) + ['']
    return lines


def mixed_number(value):
    # 0xFF is the world tables' "any" value.
    return '0xFF' if value == 255 else str(value)


def array_lines(declaration, items, per_line=None, width=100):
    """An array initialiser: numbers on one line when they fit, otherwise packed per line; records and strings one
    per line unless per_line gives a row width."""
    single = f'{declaration} = {{ {", ".join(items)} }};'
    strings = any(item.startswith('"') for item in items)
    if per_line is None and not strings and len(single) <= width:
        return [single]
    if per_line:
        rows = [items[i:i + per_line] for i in range(0, len(items), per_line)]
    elif not strings and not any(item.startswith('{') for item in items):
        rows, row = [], []
        for item in items:
            if row and len('    ' + ', '.join(row + [item]) + ',') > width + 20:
                rows.append(row)
                row = []
            row.append(item)
        rows.append(row)
    else:
        rows = [[item] for item in items]
    return [f'{declaration} = {{'] + ['    ' + ', '.join(row) + ',' for row in rows] + ['};']


def kinds(fields):
    """The kind of each packed value in fields."""
    out = []
    for _, field in fields:
        if isinstance(field, list):
            out += kinds(field)
        elif isinstance(field, tuple):
            out += [field[0]] * field[1]
        elif field[0] != 'x':
            out.append(field[0] if field[0] == 'a' else field)
    return out


def short_float(value):
    """The shortest decimal that gives back the same single-precision float."""
    exact = struct.pack('<f', value)
    for digits in range(1, 10):
        text = f'{value:.{digits}g}'
        if struct.pack('<f', float(text)) == exact:
            return float(text)
    return value


def tag(value):
    """A four-character code as text when printable, as the source's multi-character constant gives it."""
    raw = struct.pack('>i', value)
    return raw.decode('ascii') if all(0x20 <= b < 0x7F and b not in b"'\\" for b in raw) else value


def unpack(disc, elf_path, out):
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for name, unit in UNITS.items():
            memory = Memory(elf, disc, unit.overlay)
            reader = {'mail': unpack_mail, 'board': unpack_board, 'strings': unpack_strings, 'params': unpack_params, 'mixed': unpack_mixed}.get(unit.kind, unpack_messages)
            tables = reader(elf, memory, unit)
            path = out / 'TEXT' / f'{name}.json'
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(dumps(tables))


def dumps(tables):
    """JSON with one line per message, mail, or pointer table; text stays readable (not \\u-escaped)."""
    parts = []
    for name, rows in tables.items():
        if not isinstance(rows, list):
            parts.append(f' "{name}": {json.dumps(rows, ensure_ascii=False)}')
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


def mail_strings(row, where, sender_field='from'):
    """C initialisers for a reply's or mail's title, sender, line count, and body."""
    def string(value):
        return c_literal(encode(value, where)) if value is not None else '0'
    if row['lines'] is None:
        return string(row['title']), string(row[sender_field]), 0, '0'
    # The compiler's terminating NUL ends the last line.
    body = b''.join(encode(line, where) + b'\0' for line in row['lines'])[:-1] + b'\0' * row.get('pad', 0)
    return string(row['title']), string(row[sender_field]), len(row['lines']), c_literal(body)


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


def include_board(unit, name, tables):
    posts, threads = tables[unit.posts], tables[unit.threads]
    lines = [f'// Message board: posts ({unit.posts}) and threads ({unit.threads}). A post holds its line count of',
             "// NUL-terminated lines; a thread points at its first post and gives its post count.",
             GENERATED, '', f'ccBBSMsgList {unit.posts}[{len(posts)}] = {{']
    for i, row in enumerate(posts):
        title, poster, count, body = mail_strings(row, f'TEXT/{name}.json {unit.posts}[{i}]', 'transname')
        lines.append(f'    {{ {row["dateindex"]}, {title}, {poster}, {count}, {body} }},')
    lines += ['};', '', f'ccBBSThreadList {unit.threads}[{len(threads)}] = {{']
    for i, row in enumerate(threads):
        title = c_literal(encode(row['title'], f'TEXT/{name}.json {unit.threads}[{i}]')) if row['title'] is not None else '0'
        first = f'&{unit.posts}[{row["msgList"]}]' if row['msgList'] is not None else '0'
        lines.append(f'    {{ {title}, {first}, {row["msgNum"]} }},')
    return lines + ['};']


def string_literal(value, where):
    if value is None:
        return '0'
    if isinstance(value, dict):
        lines, pad = value['lines'], value.get('pad', 0)
    else:
        lines, pad = ([value] if not isinstance(value, list) else value), 0
    # Lines are joined by NUL; the compiler's terminating NUL ends the last.
    return c_literal(b'\0'.join(encode(line, where) for line in lines) + b'\0' * pad)


def include_strings(unit, name, tables):
    lines = unit.header + [GENERATED, '']
    storage = 'static ' if unit.static else ''
    for table, value in tables.items():
        where = f'TEXT/{name}.json {table}'
        if isinstance(value, dict) and 'string' in value:
            lines += [f'{storage}char* {table} = {string_literal(value["string"], where)};', '']
            continue
        if table in unit.shapes:
            rows, columns = unit.shapes[table]
            lines.append(f'{storage}char* {table}[{rows}][{columns}] = {{')
            for row in value:
                lines.append('    { ' + ', '.join(string_literal(v, where) for v in row) + ' },')
        else:
            lines.append(f'{storage}char* {table}[{len(value)}] = {{')
            lines += [f'    {string_literal(v, where)},' for v in value]
        lines += ['};', '']
    return lines


def initialiser(fields, row, where, number=str):
    parts = []
    for name, field in fields:
        if isinstance(field, str) and field[0] == 'x':
            continue
        if field == 'z':
            parts.append('0')
            continue
        value = row[name]
        if isinstance(field, list):
            parts.append(initialiser(field, value, where, number))
        elif isinstance(field, tuple):
            if field[0] == 's':
                items = [string_literal(v, where) for v in value]
            elif field[0] == 'p':
                items = [v or '0' for v in value]
            elif field[0] == 'f':
                items = [c_float(v) for v in value]
            else:
                items = [number(v) for v in value]
            parts.append('{ ' + ', '.join(items) + ' }')
        elif field == 's':
            parts.append(string_literal(value, f'{where} {name}'))
        elif field == 'c' and isinstance(value, str):
            if len(value.encode('ascii')) != 4:
                raise ValueError(f'{where} {name}: {value!r} is not four characters')
            parts.append(f"'{value}'")
        elif field == 'f':
            parts.append(c_float(value))
        elif field == 'p':
            parts.append(value or '0')
        elif field[0] == 'a':
            raw = encode(value, f'{where} {name}')
            if len(raw) >= int(field[1:]):
                raise ValueError(f'{where} {name}: {value!r} does not fit in char[{field[1:]}] with its NUL')
            parts.append(c_literal(raw))
        else:
            parts.append(number(value))
    return '{ ' + ', '.join(parts) + ' }'


def c_float(value):
    text = repr(float(value))
    return (text if 'e' in text or '.' in text else text + '.0') + 'f'


def pointers(fields, row, path=''):
    """(field path, symbol) for each pointer that names a symbol."""
    for name, field in fields:
        if isinstance(field, list):
            yield from pointers(field, row[name], f'{path}{name}.')
        elif field == 'p' and row[name]:
            yield path + name, row[name]
        elif isinstance(field, tuple) and field[0] == 'p':
            raise ValueError('pointer arrays are not supported')


def include_params(unit, name, tables):
    lines = unit.header + [GENERATED, '']
    declared, classes = [], {table: (cls, fields) for table, cls, fields in unit.tables}
    for table, rows in tables.items():
        for i, row in enumerate(rows):
            for path, target in pointers(classes[table][1], row):
                if path not in unit.externs:
                    raise ValueError(f'TEXT/{name}.json {table}[{i}] {path}: this field must stay null')
                if unit.externs[path] is None:
                    if target not in list(tables)[:list(tables).index(table)]:
                        raise ValueError(f'TEXT/{name}.json {table}[{i}] {path}: {target} is not a table before it')
                elif unit.externs[path].format(target) not in declared:
                    declared.append(unit.externs[path].format(target))
    # Functions first, then data, each in order of first use.
    declared.sort(key=lambda line: line.startswith('extern'))
    lines += declared + ([''] if declared else [])
    for table, rows in tables.items():
        cls, fields = classes[table]
        lines.append(f'{cls} {table}[{len(rows)}] = {{')
        lines += [f'    {initialiser(fields, row, f"TEXT/{name}.json {table}[{i}]")},' for i, row in enumerate(rows)]
        lines += ['};', '']
    return lines


def pack(src, include_path):
    for name, unit in UNITS.items():
        path = src / 'TEXT' / f'{name}.json'
        if unit.kind == 'mixed' and not path.exists():
            retail = Path('include/source', f'{name}_text.inc')
            write_include(include_path / 'source' / f'{name}_text.inc', retail.read_text().splitlines())
            continue
        tables = json.loads(path.read_text())
        writer = {'mail': include_mail, 'board': include_board, 'strings': include_strings, 'params': include_params, 'mixed': include_mixed}.get(unit.kind, include_messages)
        lines = writer(unit, name, tables)
        write_include(include_path / 'source' / f'{name}_text.inc', lines)
