"""Sound banks: DATA/SNDDATA.BIN.

The file is 79 banks in a row, each starting on a sector: an HD header, the bank's SQ sequences (none to three),
0xFF fill to the next sector, then the BD body of ADPCM samples, filled with 0xFF to the next sector. snddtbl's
SQ_LOAD tables give each bank's offset and the sizes of its header, sequences, and body; commseTbl gives the shared
sound effect bank's.

An HD header is a Vers chunk, a Head chunk (the header and body sizes and where the other chunks start), and four
indexed chunks: Vagi (each sample's offset in the body, its rate, and whether it loops), Smpl, Sset, and Prog. An
indexed chunk is its last index, an offset table (-1 for an empty slot), and its entries in order.

Banks unpack to DATA/SNDDATA/<bank>/, named after the first table entry that loads them (commse for the shared
bank): one WAV per sample, one MIDI file per sequence (midi.py), and bank.json with the Smpl, Sset, and Prog
entries as hex. A WAV keeps its loop in a smpl chunk and its blocks' filter and shift bytes in a vagh chunk;
while its samples still match them it packs back to its retail blocks, and otherwise (sound editors drop the
chunk) it is encoded afresh (adpcm.py).

DATA/SNDDATA/SNDDATA.json lists the banks in file order and every declaration in snddtbl, which packing regenerates
as snddtbl_tables.inc from where each bank lands. An SQ_LOAD entry names its bank and which of the bank's sequences
fills each of its three slots (an empty slot takes no space), or is null (all -1) or 0 (all zero). One retail entry
loads more body than its bank holds; bdExtra keeps the difference.
"""
import json
import struct
from array import array

from elftools.elf.elffile import ELFFile

import adpcm
import midi
import wav
from executable import objects, read_address, symbol, write_include
from stream import cache_key

SECTOR = 2048
FILL = b'\xFF'
INDEXED = ('Vagi', 'Smpl', 'Sset', 'Prog')
TABLES = (0x307420, 0x308DB0)  # snddtbl's SQ_LOAD tables
SKIPPED_TABLES = ('sqDataField',)  # pointers to other tables
# snddtbl's declarations in source order: (name, kind, static). playType arrays give each entry's play type.
DECLARATIONS = [('commseTbl', 'bank', False)]
for _letter in 'ACEGIKMO':
    DECLARATIONS += [(f'type{_letter}', 'loads', True), (f'type{_letter}playType', 'chars', True)]
DECLARATIONS += [
    ('piroshi', 'loads', True), ('piroshiPlayType', 'chars', True), ('sqDataField', 'loadTables', False),
    ('playTypeTbl', 'charTables', False), ('sqDataDungeon', 'loads', False), ('dungeonPlayType', 'chars', False),
    ('sqDataTown', 'loads', False), ('sqDataTitle', 'loads', False), ('sqDataDesktop', 'loads', False),
    ('sqDataToppage', 'loads', False), ('sqDataEvent', 'loads', False), ('eventPlayType', 'chars', False),
    ('sqDataStream', 'loads', False)]


def disk_tag(name):
    """An SCEI chunk tag as stored: two little-endian words, so 'Vers' reads IECSsreV."""
    return b'IECS' + name.encode()[::-1]


def round_up(value):
    return -(-value // SECTOR) * SECTOR


def split(data):
    """[(header, [sequences], body)] for each bank, checking the fill between them."""
    banks, position = [], 0
    while position < len(data):
        if data[position:position + 8] != disk_tag('Vers') or struct.unpack_from('<H', data, position + 14)[0] != 2:
            raise ValueError(f'SNDDATA.BIN: no HD header at {position:#x}')
        header_size, body_size = struct.unpack_from('<2I', data, position + 0x1C)
        p, sequences = position + header_size, []
        while data[p:p + 8] == disk_tag('Vers'):
            total = struct.unpack_from('<I', data, p + 28)[0]
            sequences.append(data[p:p + total])
            p += total
        body = round_up(p)
        end = round_up(body + body_size)
        if data[p:body].strip(FILL) or data[body + body_size:end].strip(FILL):
            raise ValueError(f'SNDDATA.BIN: the bank at {position:#x} is not filled with 0xFF')
        banks.append((data[position:position + header_size], sequences, data[body:body + body_size]))
        position = end
    return banks


def parse_header(header):
    """Each indexed chunk's entries (bytes, or None for an empty slot); an entry runs to the next one."""
    chunks, position = {}, 16 + 64
    for name in INDEXED:
        if header[position:position + 8] != disk_tag(name):
            raise ValueError(f'expected a {name} chunk at {position:#x}')
        size, last = struct.unpack_from('<2I', header, position + 8)
        offsets = struct.unpack_from(f'<{last + 1}i', header, position + 16)
        present = [o for o in offsets if o != -1]
        if present != sorted(present) or (present and present[0] != 16 + 4 * len(offsets)):
            raise ValueError(f'{name} entries are not in index order after the offset table')
        ends = dict(zip(present, present[1:] + [size]))
        body = header[position:position + size]
        chunks[name] = [body[o:ends[o]] if o != -1 else None for o in offsets]
        position += size
    if build_header(chunks, struct.unpack_from('<I', header, 0x20)[0]) != header:
        raise ValueError('the HD header does not rebuild')
    return chunks


def build_header(chunks, body_size):
    parts = []
    for name in INDEXED:
        entries = chunks[name]
        offsets, data = [], b''
        for entry in entries:
            offsets.append(-1 if entry is None else 16 + 4 * len(entries) + len(data))
            data += entry or b''
        parts.append(disk_tag(name) + struct.pack(f'<II{len(entries)}i', 16 + 4 * len(entries) + len(data), len(entries) - 1,
                                                  *offsets) + data)
    starts = [80]
    for part in parts:
        starts.append(starts[-1] + len(part))
    vagi, smpl, sset, prog, total = starts
    head = disk_tag('Head') + struct.pack('<7I', 64, total, body_size, prog, sset, smpl, vagi) + FILL * 28
    return disk_tag('Vers') + struct.pack('<IHH', 16, 0, 2) + head + b''.join(parts)


def bank_names(elf_path, banks):
    """Each bank's name: the first SQ_LOAD entry that loads it, in declaration order; the bank at 0 is commse."""
    starts, position = {}, 0
    for header, sequences, body in banks:
        starts[position] = len(starts)
        position = round_up(round_up(len(header) + sum(map(len, sequences))) + len(body)) + position
    names = {0: 'commse'}
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for entry in objects(elf):
            if TABLES[0] <= entry['st_value'] < TABLES[1] and entry['st_size'] % 24 == 0 and entry.name not in SKIPPED_TABLES:
                raw = read_address(elf, entry['st_value'], entry['st_size'])
                for index in range(entry['st_size'] // 24):
                    offset = struct.unpack_from('<i', raw, index * 24)[0]
                    if offset in starts:
                        names.setdefault(offset, f'{entry.name}{index}')
    if len(names) != len(banks):
        raise ValueError('a bank is not loaded by any SQ_LOAD entry')
    return [names[offset] for offset in sorted(starts)]


def layout(banks):
    """{offset: (header size, [sequence sizes], body size)} for banks in file order."""
    out, position = {}, 0
    for header, sequences, body in banks:
        out[position] = (len(header), [len(q) for q in sequences], len(body))
        position += round_up(round_up(len(header) + sum(map(len, sequences))) + len(body))
    return out


def read_tables(elf_path, banks, names):
    """snddtbl's declarations as SNDDATA.json lists them."""
    places = layout(banks)
    bank_at = dict(zip(places, names))
    out = []
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        addresses = {entry['st_value']: entry.name for entry in objects(elf)}
        for name, kind, _ in DECLARATIONS:
            entry = symbol(elf, name)
            raw = read_address(elf, entry['st_value'], entry['st_size'])
            if kind == 'bank':
                offset, header, body = struct.unpack('<3I', raw)
                if places.get(offset) != (header, [], body):
                    raise ValueError(f'{name} does not match the bank at {offset:#x}')
                value = bank_at[offset]
            elif kind == 'loads':
                value = []
                for index in range(0, len(raw), 24):
                    record = struct.unpack_from('<6i', raw, index)
                    value.append(load_entry(record, places, bank_at, f'{name}[{index // 24}]'))
            elif kind == 'chars':
                value = list(raw)
            else:
                value = [addresses[p] for p in struct.unpack(f'<{len(raw) // 4}I', raw)]
            out.append({'name': name, kind: value})
    return out


def load_entry(record, places, bank_at, where):
    if record == (-1,) * 6:
        return None
    if record == (0,) * 6:
        return 0
    offset, header, slots, body = record[0], record[1], record[2:5], record[5]
    if offset not in places or places[offset][0] != header:
        raise ValueError(f'{where} does not start a bank')
    sizes = places[offset][1]
    filled = [i for i, size in enumerate(slots) if size]
    if [slots[i] for i in filled] != sizes:
        raise ValueError(f'{where} does not load its bank\'s sequences in order')
    order = iter(range(len(sizes)))
    value = {'bank': bank_at[offset], 'slots': [next(order) if size else None for size in slots]}
    if body != places[offset][2]:
        value['bdExtra'] = body - places[offset][2]
    return value


def write_tables(declarations, banks, names, include):
    """snddtbl_tables.inc: the declarations, with each SQ_LOAD entry filled from where its bank now lies."""
    places = layout(banks)
    where = {name: offset for name, offset in zip(names, places)}
    kinds = {name: (kind, static) for name, kind, static in DECLARATIONS}
    lines = ['// Sound bank tables: where each bank lies in DATA/SNDDATA.BIN and the sizes of its header, sequence slots,',
             '// and body, with each entry\'s play type. tools/assets/assets.py regenerates this file from disc/.', '']
    for declaration in declarations:
        name = declaration['name']
        kind, static = kinds[name]
        value = declaration[kind]
        storage = 'static ' if static else ''
        if kind == 'bank':
            header, _, body = places[where[value]]
            lines += [f'unsigned int {name}[3] = {{ {where[value]:#x}, {header}, {body} }};', '']
        elif kind == 'loads':
            lines.append(f'{storage}SQ_LOAD {name}[{len(value)}] = {{')
            for entry in value:
                if entry is None or entry == 0:
                    record = [entry if entry is not None else -1] * 6
                else:
                    offset = where[entry['bank']]
                    header, sizes, body = places[offset]
                    slots = [sizes[i] if i is not None else 0 for i in entry['slots']]
                    record = [f'{offset:#x}', header, *slots, body + entry.get('bdExtra', 0)]
                lines.append('    { ' + ', '.join(map(str, record)) + ' },')
            lines += ['};', '']
        elif kind == 'chars':
            values = ', '.join(str(v - 256 if v > 127 else v) for v in value)
            lines += [f'{storage}char {name}[{len(value)}] = {{ {values} }};', '']
        else:
            ctype = 'SQ_LOAD*' if kind == 'loadTables' else 'char*'
            lines += [f'{ctype} {name}[{len(value)}] = {{ {", ".join(value)} }};', '']
    write_include(include / 'source' / 'snddtbl_tables.inc', lines)


def smpl_chunk(rate, loop_start, end):
    return struct.pack('<9I6I', 0, 0, 1000000000 // rate, 60, 0, 0, 0, 1, 0, 0, 0, loop_start, end, 0, 0)


def unpack_bank(args):
    header, sequences, body, directory = args
    chunks = parse_header(header)
    vagi = chunks['Vagi']
    entries = [struct.unpack_from('<IHBB', entry) for entry in vagi]
    if any(len(entry) != 8 for entry in vagi[:-1]) or any(e[3] != 0xFF for e in entries):
        raise ValueError(f'{directory}: unexpected Vagi entries')
    starts = [e[0] for e in entries]
    if starts != sorted(starts) or (starts and starts[0]):
        raise ValueError(f'{directory}: samples are not in order in the body')
    manifest = {'vagiPad': vagi[-1][8:].hex(), 'samples': []}
    for index, ((start, rate, looped, _), end) in enumerate(zip(entries, starts[1:] + [len(body)])):
        data = body[start:end]
        marks = [data[b + 1] for b in range(0, len(data), 16)]
        if looped:
            loop, audio = marks.index(6), data
        else:
            audio = data[:-16]
            if data[-16:] != adpcm.END_BLOCK:
                raise ValueError(f'{directory}: sample {index} does not end with the end block')
            loop = None
        if not adpcm.check_flags(audio, loop):
            raise ValueError(f'{directory}: sample {index} has unexpected block flags')
        samples = adpcm.decode(audio)
        shifts = bytes(audio[0::16])
        kept = adpcm.mismatched(audio, samples, shifts, loop)
        vagh = struct.pack('<I', len(shifts)) + shifts + struct.pack('<I', len(kept))
        vagh += b''.join(struct.pack('<I', k) + audio[k * 16:k * 16 + 16] for k in kept)
        extra = [(b'smpl', smpl_chunk(rate, loop * adpcm.SAMPLES, len(samples) - 1))] if loop is not None else []
        name = f'{index:03d}.wav'
        wav.write_chunks(directory / name, samples.tobytes(), rate, extra + [(b'vagh', vagh)])
        manifest['samples'].append({'file': name, 'rate': rate})
    manifest['sequences'] = []
    for index, sequence in enumerate(sequences):
        resolution, events, explicit = midi.parse_sq(sequence)
        name = f'{index}.mid'
        (directory / name).write_bytes(midi.write_midi(resolution, events))
        manifest['sequences'].append({'file': name, 'events': midi.fingerprint(resolution, events), 'explicitZero': explicit})
    for name in INDEXED[1:]:
        manifest[name] = [entry.hex() if entry is not None else None for entry in chunks[name]]
    (directory / 'bank.json').write_text(dumps(manifest))


def dumps(manifest):
    """bank.json with one line per entry."""
    parts = []
    for key, value in manifest.items():
        if isinstance(value, list):
            rows = ',\n'.join('  ' + json.dumps(row) for row in value)
            parts.append(f' "{key}": [\n{rows}\n ]' if value else f' "{key}": []')
        else:
            parts.append(f' "{key}": {json.dumps(value)}')
    return '{\n' + ',\n'.join(parts) + '\n}\n'


def unpack(disc, elf_path, out, pool):
    banks = split((disc / 'DATA' / 'SNDDATA.BIN').read_bytes())
    names = bank_names(elf_path, banks)
    root = out / 'DATA' / 'SNDDATA'
    for name in names:
        (root / name).mkdir(parents=True, exist_ok=True)
    list(pool.map(unpack_bank, [(h, s, b, root / name) for (h, s, b), name in zip(banks, names)], chunksize=1))
    tables = read_tables(elf_path, banks, names)
    rows = ',\n'.join('  ' + json.dumps(row) for row in tables)
    (root / 'SNDDATA.json').write_text(f'{{\n "banks": {json.dumps(names)},\n "snddtbl": [\n{rows}\n ]\n}}\n')


def read_sample(path, where):
    """(rate, samples, loop block, blocks or None): the retail blocks when the vagh chunk still applies."""
    rate, raw, chunks = wav.read_chunks(path)
    samples = array('h', raw)
    loop = None
    if b'smpl' in chunks and struct.unpack_from('<I', chunks[b'smpl'], 28)[0]:
        loop = struct.unpack_from('<I', chunks[b'smpl'], 44)[0] // adpcm.SAMPLES
    blocks = None
    if b'vagh' in chunks:
        vagh = chunks[b'vagh']
        count = struct.unpack_from('<I', vagh)[0]
        shifts = vagh[4:4 + count]
        position = 4 + count
        kept = {}
        for _ in range(struct.unpack_from('<I', vagh, position)[0]):
            index = struct.unpack_from('<I', vagh, position + 4)[0]
            kept[index] = vagh[position + 8:position + 24]
            position += 20
        blocks = adpcm.rebuild(samples, shifts, loop, kept)
        if blocks is not None and adpcm.decode(blocks) != samples:
            blocks = None
    return rate, samples, loop, blocks


def pack_bank(args):
    directory, cache = args
    path = cache / f'{cache_key(directory, directory.name)}.bin'
    if path.is_file():
        return path.read_bytes()
    manifest = json.loads((directory / 'bank.json').read_text())
    body, vagi = b'', []
    for entry in manifest['samples']:
        rate, samples, loop, blocks = read_sample(directory / entry['file'], f'{directory.name}/{entry["file"]}')
        if blocks is None:
            blocks = adpcm.encode(samples, loop)
        if loop is None:
            blocks += adpcm.END_BLOCK
        vagi.append(struct.pack('<IHBB', len(body), rate, loop is not None, 0xFF))
        body += blocks
    vagi[-1] += bytes.fromhex(manifest['vagiPad'])
    chunks = {'Vagi': vagi}
    for name in INDEXED[1:]:
        chunks[name] = [bytes.fromhex(e) if e is not None else None for e in manifest[name]]
    sequences = b''
    for entry in manifest['sequences']:
        resolution, events = midi.read_midi((directory / entry['file']).read_bytes(), f'{directory.name}/{entry["file"]}')
        explicit = entry['explicitZero'] if midi.fingerprint(resolution, events) == entry['events'] else ()
        sequences += midi.write_sq(resolution, events, explicit)
    header = build_header(chunks, len(body)) + sequences
    bank = header + FILL * (round_up(len(header)) - len(header)) + body
    bank += FILL * (round_up(len(bank)) - len(bank))
    cache.mkdir(parents=True, exist_ok=True)
    path.write_bytes(bank)
    return bank


def pack(src, out, pool, include=None):
    """Rebuild SNDDATA.BIN; with include, regenerate snddtbl_tables.inc there."""
    root = src / 'DATA' / 'SNDDATA'
    manifest = json.loads((root / 'SNDDATA.json').read_text())
    names = manifest['banks']
    cache = out.parent / 'sound-cache'
    (out / 'DATA').mkdir(parents=True, exist_ok=True)
    data = b''.join(pool.map(pack_bank, [(root / name, cache) for name in names], chunksize=1))
    (out / 'DATA' / 'SNDDATA.BIN').write_bytes(data)
    if include:
        write_tables(manifest['snddtbl'], split(data), names, include)
