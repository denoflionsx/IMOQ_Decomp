"""Field generation ported from WORLD_MAN::SimGenerateCode, WORLD::Init, and WORLD::Generate.

Fields are not stored on the disc. Three keywords seed a linear congruential generator, which
rolls the field's parameters and then builds an 80x80 height grid and its object layout. Heights
use float32 arithmetic; the PS2 FPU rounds toward zero, so heights may differ in the last bits.
"""
import math
import struct

from extract import read_address, symbol_bytes, symbol_value


def F(value):
    """Round to float32; every float operation below rounds its result."""
    return struct.unpack('<f', struct.pack('<f', value))[0]
GCMN_BASE = 0x400800


class Random:
    """fieldrand: seed = (seed * 109 + 1021) mod 0xFFFFFFFE with 32-bit wrapping; returns seed mod range."""

    def __init__(self, seed):
        self.seed = seed & 0xFFFFFFFF
        self.count = 0

    def __call__(self, range_):
        self.seed = ((self.seed * 109 + 1021) & 0xFFFFFFFF) % 0xFFFFFFFE
        self.count += 1
        return self.seed % range_

    def skip(self, count):
        for _ in range(count):
            self(1)


# WORDPARAM: word, ID, pri, fieldType, dungeonSize, weather, ground, object, areaLevel, enemyOfs, itemOfs, circleOfs.
PARAM_FIELDS = ('fieldType', 'dungeonSize', 'weather', 'ground', 'object', 'areaLevel', 'enemyOfs', 'itemOfs', 'circleOfs')


def string(elf, address):
    return read_address(elf, address, 64).split(b'\0')[0].decode('latin1') if address else None


def keyword_tables(elf):
    """Keywords per slot (A, B, C): {word: (id, pri, params)} from word_a1..word_c4 in world_man."""
    slots = []
    for slot in 'abc':
        words = {}
        for table in range(1, 5):
            data = symbol_bytes(elf, f'word_{slot}{table}')
            for offset in range(0, len(data), 0x30):
                address, ident, pri, *params = struct.unpack_from('<I11i', data, offset)
                words[string(elf, address)] = (ident, pri, dict(zip(PARAM_FIELDS, params)))
        slots.append(words)
    return slots


def event_areas(elf):
    """EVENTAREA_INFO entries: (code, words, server, overrides)."""
    data = symbol_bytes(elf, 'eventAreaInfo')
    count = struct.unpack('<i', read_address(elf, symbol_value(elf, 'eventAreaInfoNum'), 4))[0]
    areas = []
    for offset in range(0, count * 0x54, 0x54):
        code, a, b, c, server, circle, enemy, item, _, _, type_, bgnum = struct.unpack_from('<i3I8i', data, offset)
        words = (string(elf, a), string(elf, b), string(elf, c))
        areas.append((code, words, server, dict(circleOfs=circle, enemyOfs=enemy, itemOfs=item, fieldType=type_,
                                                weather=bgnum)))
    return areas


def limit_weather(field_type, weather):
    """The weather switch SimGenerateCode applies after rolling and after event overrides."""
    if field_type in (0, 1, 2, 3, 4):
        return 0 if weather >= 4 else weather
    if field_type in (7, 8, 9, 10):
        return 0 if weather >= 8 else weather
    if field_type in (5, 6):
        return {8: 4, 9: 5}.get(weather, 0 if weather >= 4 else weather)
    return weather


def weather_code(field_type, bgnum):
    """WORLD_MAN::GetWeather: 4 and 5 are light and heavy snow."""
    if field_type in (0, 1, 2, 3):
        return 1 if bgnum == 3 else 0
    if field_type in (4, 7, 8, 9, 10):
        return (0, 0, 0, 1, 2, 2, 3, 3)[bgnum] if 0 <= bgnum < 8 else 0
    return 4 if 0 <= bgnum <= 3 else 5


def generate_code(elf, words, server=0):
    """WORLD_MAN::SimGenerateCode: (field parameters, field seed, event area number)."""
    slots = keyword_tables(elf)
    entries = [slots[i][word] for i, word in enumerate(words)]
    root = entries[0][0] * 1000000 + entries[1][0] * 1000 + entries[2][0]
    rand = Random(root)
    field_seed = rand(0xFFFFFFFE)
    dungeon_seeds = [rand(0xFFFFFFFE) for _ in range(3)]
    param = {'fieldType': rand(11)}
    param['weather'] = limit_weather(param['fieldType'], rand(10))
    param.update(dungeonSize=rand(10) + 1, ground=rand(3), object=rand(3), areaLevel=rand(5) + 1,
                 enemyOfs=rand(20) - 9, itemOfs=rand(20) - 9, circleOfs=rand(3))
    # Keyword parameters override in ascending priority (an insertion sort on pri); 255 means none.
    merged = {}
    for _, _, params in sorted(entries, key=lambda entry: entry[1]):
        for name, value in params.items():
            if value != 0 if name == 'dungeonSize' else value != 255:
                merged[name] = value
    param.update(merged)
    area = 0
    for code, area_words, area_server, overrides in event_areas(elf):
        if area_words[0] and area_server == server and tuple(area_words) == tuple(words):
            area = code
            param.update({name: value for name, value in overrides.items() if value != 255})
            break
    param['weather'] = limit_weather(param['fieldType'], param['weather'])
    if param['dungeonSize'] >= 11:
        param['dungeonSize'] = 1
    return param, field_seed, dungeon_seeds, area


def init_draws(field_type, bgnum):
    """Random draws WORLD::Init makes before Generate: snow and fireflies (SNOW) and smoke (SetSmoke2d)."""
    draws = {4: 100 * 7, 5: 200 * 8}.get(weather_code(field_type, bgnum), 0)
    if field_type == 0:
        draws += 16 * 7
    if field_type in (2, 3, 5, 6):
        draws += 1 + 5 * 4
    return draws


def spline(keys, size):
    """FRACTAL2::InitNaturalSpline: (frameno, framespan, a, b, c, d) per key."""
    count = len(keys)
    step = size // (count - 1)
    local = list(keys) + [keys[-1], keys[-1]]
    frameno = [step * i for i in range(count)]
    frameno[0], frameno[-1] = 0, size
    span = [F(frameno[i + 1] - frameno[i]) if i < count - 1 else 10.0 for i in range(count)]
    segments = []
    for i in range(count):
        r0, r1 = local[i], local[i + 1]
        if i == 0:
            r2 = F(r1 - r0)
        else:
            r2 = F(F(F(span[i] * F(r0 - local[i - 1])) + F(span[i - 1] * F(r1 - r0))) / F(span[i - 1] + span[i]))
        if i == count - 1:
            r3 = F(local[i + 2] - r1)
        else:
            r3 = F(F(F(span[i] * F(local[i + 2] - r1)) + F(span[i + 1] * F(r1 - r0))) / F(span[i] + span[i + 1]))
        a = F(F(F(F(2 * r0) - F(2 * r1)) + r2) + r3)
        b = F(F(F(F(-3 * r0) + F(3 * r1)) - F(2 * r2)) - r3)
        segments.append((frameno[i], span[i], a, b, r2, r0))
    return segments


def sample(segments, size, precheck=False):
    """Steps a spline one frame at a time, as FRACTAL2::Generate's inline helpers do."""
    frame, key, values = 0, 0, []

    def update():
        nonlocal key
        if not frame < F(segments[key][0] + segments[key][1]):
            key += 1
    if precheck:
        update()
    for _ in range(size):
        frame += 1
        update()
        start, span, a, b, c, d = segments[key]
        t = F((frame - start) / span)
        t2 = F(t * t)
        t3 = F(t2 * t)
        values.append(F(F(F(F(t3 * a) + F(t2 * b)) + F(t * c)) + d))
    return values


def fractal(rand, size, keys=5, low=128, high=768):
    """FRACTAL2::Generate: random keys per row, a spline along each row, then down each column."""
    rows = []
    for j in range(keys):
        row = [float(rand(low if i in (0, keys - 1) or j in (0, keys - 1) else high)) for i in range(keys)]
        rows.append(sample(spline(row, size), size))
    height = [0.0] * (size * size)
    for j in range(size):
        column = sample(spline([rows[i][j] for i in range(keys)], size), size, precheck=True)
        for i, value in enumerate(column):
            height[i + j * size] = max(value, 0.0)
    return height


class Field:
    """FIELD's 80x80 height grid and its 40x40 occupancy grids (check, check3 hidden, mnt mountains)."""

    def __init__(self):
        self.map = [[0.0] * 80 for _ in range(80)]
        self.check = [[0] * 40 for _ in range(40)]
        self.hidden = [[0] * 40 for _ in range(40)]
        self.mnt = [[0] * 40 for _ in range(40)]

    def get(self, x, y):
        x = x - 80 if x >= 80 else x + 79 if x < 0 else x
        y = y - 80 if y >= 80 else y + 79 if y < 0 else y
        return self.map[x][y]

    def set(self, x, y, z):
        self.map[x - 80 if x >= 80 else x][y - 80 if y >= 80 else y] = max(F(z), 0.0)

    def flat(self, x, y, w, h):
        for j in range(y * 2, h + y * 2):
            for i in range(x * 2, w + x * 2):
                self.set(i, j, 0)

    def area(self, grid, x, y, x2, y2):
        return any(grid[i][j] for j in range(y, y2) for i in range(x, x2))

    def steep(self, heights, x, y, w, h):
        """CheckAreaHeight on the quads InitQuad last built: whether their heights span more than 64."""
        values = [heights(i + di, j + dj) for j in range(y * 2, (y + h) * 2) for i in range(x * 2, (x + w) * 2)
                  for di in (0, 1) for dj in (0, 1)]
        return max(values) - min(values) > 64

    def hide(self, x, y, w, h):
        for j in range(y, y + h):
            for i in range(x, x + w):
                self.hidden[i][j] = 1

    def occupy(self, x, y, w, h):
        for j in range(y, y + h):
            for i in range(x, x + w):
                self.check[i][j] = 1

    def snapshot(self):
        grid = [row[:] for row in self.map]
        return lambda x, y: grid[x - 80 if x >= 80 else x][y - 80 if y >= 80 else y]


def object_tables(gcmn, elf):
    """FOBJECT_TABLE[11] arrays in GCMN: {table name: [[FOBJECT_INFO_TABLE entry]] per field type}."""
    def text(address):
        return gcmn[address - GCMN_BASE:gcmn.index(b'\0', address - GCMN_BASE)].decode('ascii') if address else None
    tables = {}
    for name in ('EnterObjTABLE', 'KeyObjTABLE', 'LakeObjTABLE', 'SubObjTABLE', 'BaseObjTABLE', 'TreeObjTABLE'):
        offset = symbol_value(elf, name) - GCMN_BASE
        per_type = []
        for field_type in range(11):
            pointer, count = struct.unpack_from('<Ii', gcmn, offset + field_type * 8)
            entries = []
            for k in range(count if pointer else 0):
                anm, clump, kind, w, h, rot, flat = struct.unpack_from('<IIiiiii', gcmn, pointer - GCMN_BASE + k * 0x1C)
                entries.append(dict(anm=text(anm), clump=text(clump), type=kind, w=w, h=h, rot=rot, flat=flat))
            per_type.append(entries)
        tables[name] = per_type
    return tables


# Event areas that have no dungeon entrance (WORLD::Generate).
NO_ENTRANCE = {0x71, 0x70, 0x6F, 0x6E, 0x6D, 0x52, 0x51, 0x50, 0x4F, 0x4E, 0x39, 0x38, 0x37, 0x36, 0x35, 0x2A, 0x29,
               0x28, 0x27, 0x1C}


def make_hill(rand, field, size):
    """WORLD::MakeHill: overwrite a FRACTAL2 patch where no hill is yet; give up after 100 positions."""
    patch = fractal(rand, size)
    for _ in range(100):
        x, y = rand(80 - size), rand(80 - size)
        if not field.area(field.mnt, x // 2, y // 2, x // 2 + size // 2, y // 2 + size // 2):
            break
    else:
        return False
    for i in range(size):
        for j in range(size):
            field.set(i + x // 2 * 2, j + y // 2 * 2, patch[i + j * size])
            field.mnt[x // 2 + i // 2][y // 2 + j // 2] = 1
    return True


def place(rand, field, heights, entries, loop, kind, objects):
    """WORLD::SetKeyObject, SetSubObject, SetBaseObject, and SetTreeObject share this placement loop."""
    tries = 0
    for _ in range(loop):
        index = rand(len(entries))
        entry = entries[index]
        w, h, flat = entry['w'], entry['h'], entry['flat']
        while True:
            x, y = rand(40 - w), rand(40 - h)
            if flat & 2 or flat & 4:
                bad = field.area(field.mnt, x, y, x + w, y + h) or field.area(field.check, x, y, x + w, y + h)
            elif flat & 8:
                bad = (field.area(field.mnt, x, y, x + w, y + h) or field.steep(heights, x, y, w, h)
                       or field.area(field.check, x, y, x + w, y + h))
            else:
                bad = field.area(field.check, x, y, x + w, y + h)
            if not bad:
                break
            tries += 1
            if tries == 300:
                return
        if flat & 2 or (kind == 'sub' and flat & 4):
            field.flat(x, y, w * 3, h * 3)
            field.hide(x, y, w, h)
        field.occupy(x, y, w, h)
        objects.append((kind, entry, x, y))


def place_tree_rows(rand, field, entries, loop, objects):
    """WORLD::SetTreeObject_B (field type 1): rows of 3-5 trees with distinct end pieces."""
    tries = 0
    for _ in range(loop):
        length = rand(3) + 3
        while True:
            x, y = rand(40 - length), rand(39)
            if not (field.area(field.mnt, x, y, x + length, y + 1) or field.area(field.check, x, y, x + length, y + 1)):
                break
            tries += 1
            if tries == 300:
                return
        field.flat(x, y, length * 3, 3)
        field.hide(x, y, length, 1)
        pieces = [(rand(2), x)] + [(rand(2) + 2, x + k + 1) for k in range(length - 2)] + [(4, x + length - 1)]
        for index, px in pieces:
            entry = entries[index]
            field.occupy(px, y, entry['w'], entry['h'])
            objects.append(('tree', entry, px, y))


def generate(param, field_seed, area, tables, gate=True):
    """WORLD_MAN::GO, WORLD::Init, and WORLD::Generate up to the terrain and object layout."""
    field_type, bgnum = param['fieldType'], param['weather']
    rand = Random(field_seed)
    rand.skip(init_draws(field_type, bgnum))
    field = Field()
    for i in range(80):
        for j in range(80):
            field.map[i][j] = float(rand(64) & 0xFF)
    start = None
    if gate:
        for a in (-1, 0, 1):
            for b in (-1, 0, 1):
                field.check[20 + b][20 + a] = 1
                field.mnt[20 + b][20 + a] = 1
        field.flat(20, 20, 3, 3)
        start = (600.0 + 1200.0 * 20, 600.0 + 1200.0 * 20)
    small, large = {0: (3, 1), 1: (5, 1), 2: (8, 1)}.get(param['ground'], (0, 0))
    while large:
        if make_hill(rand, field, rand(10) + 20):
            large -= 1
    while small:
        if make_hill(rand, field, rand(10) + 10):
            small -= 1
    objects = []
    if area not in NO_ENTRANCE:
        entry = tables['EnterObjTABLE'][field_type][0]
        w, h = entry['w'], entry['h']
        while True:
            x, y = rand(40 - w), rand(40 - h)
            if field.area(field.mnt, x, y, x + w, y + h) or field.area(field.check, x, y, x + w, y + h):
                continue
            if start:
                px, py = F(1200 * x + F(1200 * w) / 2), F(1200 * y + F(1200 * h) / 2)
                near = math.hypot(px - start[0], py - start[1]) < 8000
                if near != (area == 14):
                    continue
            break
        if entry['flat'] & 2:
            field.flat(x, y, w * 3, h * 3)
            field.hide(x, y, w, h)
        field.occupy(x, y, w, h)
        objects.append(('entrance', entry, x, y))
    if field_type in (2, 3, 8, 9, 10):
        entries = tables['LakeObjTABLE'][field_type]
        entry = entries[rand(len(entries))]
        while True:
            x, y = rand(37), rand(37)
            if not (field.area(field.mnt, x, y, x + 3, y + 3) or field.area(field.check, x, y, x + 3, y + 3)):
                break
        field.hide(x + 1, y + 1, 1, 1)
        field.flat(x, y, 9, 9)
        field.occupy(x, y, 3, 3)
        field.occupy(x + 1, y + 1, entry['w'], entry['h'])
        objects.append(('lake', entry, x + 1, y + 1))
    counts = dict(key=20, base=35, sub=30, tree=35)
    if field_type == 7:
        counts.update(key=counts['key'] // 2, base=counts['base'] // 3, tree=counts['tree'] // 2)
    if field_type == 1:
        counts['tree'] //= 6
    scale = {0: F(0.8), 1: F(0.9)}.get(param['object'], 1.0)
    counts = {kind: int(F(count * scale)) for kind, count in counts.items()}
    heights = field.snapshot()
    place(rand, field, heights, tables['KeyObjTABLE'][field_type], counts['key'], 'key', objects)
    place(rand, field, heights, tables['SubObjTABLE'][field_type], counts['sub'], 'sub', objects)
    place(rand, field, heights, tables['BaseObjTABLE'][field_type], counts['base'], 'base', objects)
    if field_type == 1:
        place_tree_rows(rand, field, tables['TreeObjTABLE'][field_type], counts['tree'], objects)
    else:
        place(rand, field, heights, tables['TreeObjTABLE'][field_type], counts['tree'], 'tree', objects)
    covers = set_cover(rand, field, 7)
    return field, objects, covers, rand


def set_cover(rand, field, variants):
    """WORLD::SetCover: each visible 40x40 tile gets a decal on one of its four grid cells.

    Returns [(cell x, cell y, variant)], where variant indexes SmallMeshName (MDL_sfX5tur2 onward).
    """
    covers = []
    for x in range(40):
        for y in range(40):
            if field.hidden[x][y]:
                continue
            quadrant = rand(4)
            dx, dy = quadrant & 1, quadrant >> 1
            covers.append((2 * x + dx, 2 * y + dy, rand(variants)))
    return covers


def height_at(field, x, y):
    """Height under a world position, interpolated across the grid cell's two triangles."""
    gx, gy = x / 600, y / 600
    i, j = int(gx), int(gy)
    fx, fy = gx - i, gy - j
    h00, h10, h01, h11 = field.get(i, j), field.get(i + 1, j), field.get(i, j + 1), field.get(i + 1, j + 1)
    if fx + fy <= 1:
        return h00 + (h10 - h00) * fx + (h01 - h00) * fy
    return h11 + (h01 - h11) * (1 - fx) + (h10 - h11) * (1 - fy)
