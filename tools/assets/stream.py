"""STREAM: cutscene archives of gzip CCS files and the executable's STREAMDATA tables.

STR1.BIN and STRCMN.BIN hold the Japanese-voice cutscenes, STR1E.BIN and STRCMNE.BIN the English ones. Each
is a run of gzip members, each padded to a sector with 0xFF. A cutscene is usually two members: <name>e.tmp
(models, textures, and setup) and <name>.tmp (streamed frames). English members whose payload matches the
Japanese member of the same name are unpacked once, under the Japanese file.

STREAM/streams.json keeps the members of each file with their retail offsets, and the retail strtbl and
strtblp tables. Packing lays the members out again and rewrites every table entry that points at a member,
so the tables need no hand editing; entries for other volumes' files are kept as they are.
"""
import hashlib
import json
import struct
import zlib
from pathlib import Path

from elftools.elf.elffile import ELFFile

import archive
from extract import read_address

SECTOR = 2048
FILL = 0xFF
FILES = {'STR1.BIN': 'STR1E.BIN', 'STRCMN.BIN': 'STRCMNE.BIN'}
UNITS = {'strtbl': (0x30BF70, 0x30EF90), 'strtblp': (0x30F220, 0x3102F0)}
HEADER = ["// Cutscene stream tables. A cutscene's first entry gives its byte offset in STREAM/STRCMN.BIN (type 0) or",
          "// STREAM/STR<type>.BIN; the following entries, and the str7000 continuation tables, give each gzip member's",
          "// offset from it, compressed size, and decompressed size. Each table ends with an empty entry. Tables for",
          "// other volumes point past this disc's files. tools/assets/assets.py regenerates this file.", ""]


def members(data):
    """[(offset, gzip member bytes, gzip header, payload SHA-1)] of a STREAM file."""
    out, position, view = [], 0, memoryview(data)
    while position < len(data):
        if data[position:position + 4] != b'\x1f\x8b\x08\x08':
            raise ValueError(f'expected a gzip member with a file name at {position:#x}')
        start = data.index(b'\0', position + 10) + 1
        header = {'name': data[position + 10:start - 1].decode('latin1'), 'mtime': struct.unpack_from('<I', data, position + 4)[0],
                  'xfl': data[position + 8], 'os': data[position + 9]}
        inflate, digest, cursor = zlib.decompressobj(-15), hashlib.sha1(), start
        while not inflate.eof:
            digest.update(inflate.decompress(view[cursor:cursor + (1 << 20)]))
            cursor = min(cursor + (1 << 20), len(data)) - len(inflate.unused_data)
        length = cursor + 8 - position
        out.append((position, data[position:position + length], header, digest.hexdigest()))
        gap = data[position + length:position + length + (-length % SECTOR)]
        if gap != bytes([FILL]) * len(gap):
            raise ValueError(f'unexpected fill after the member at {position:#x}')
        position += length + len(gap)
    return out


def read_tables(elf_path):
    """{unit: [{name, entries}]} in address order, and which tables streamTbl and streamTblE point to."""
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        symbols = [s for s in elf.get_section_by_name('.symtab').iter_symbols() if s['st_info']['type'] == 'STT_OBJECT']
        names = {s['st_value']: s.name for s in symbols}

        def string(address):
            return read_address(elf, address, 64).split(b'\0')[0].decode() if address else None
        tables = {}
        for unit, (start, end) in UNITS.items():
            tables[unit] = []
            for symbol in sorted((s for s in symbols if start <= s['st_value'] < end), key=lambda s: s['st_value']):
                raw = read_address(elf, symbol['st_value'], symbol['st_size'])
                entries = [list(struct.unpack_from('<IiihhI', raw, i)) for i in range(0, len(raw), 20)]
                tables[unit].append({'name': symbol.name, 'entries': [[string(e[0])] + e[1:] for e in entries]})
        languages = {}
        for pointers, language in (('streamTbl', ''), ('streamTblE', 'E')):
            symbol = elf.get_section_by_name('.symtab').get_symbol_by_name(pointers)[0]
            raw = read_address(elf, symbol['st_value'], symbol['st_size'])
            for address in struct.unpack(f'<{len(raw) // 4}I', raw):
                languages.setdefault(names[address], set()).add(language)
    return tables, languages


def table_file(table, languages, tables):
    """The STREAM file a table's offsets point into, its base offset there, and the index of its first member entry."""
    entries = table['entries']
    if table['name'].startswith('str7000Tbl') and table['name'] not in ('str7000Tbl', 'str7000TblE'):
        # The str7000 continuation tables share str7000Tbl's base.
        english = table['name'].endswith('E')
        base = next(t for t in tables if t['name'] == ('str7000TblE' if english else 'str7000Tbl'))['entries'][0]
        return ('STRCMNE.BIN' if english else 'STRCMN.BIN'), base[1], 0
    kind = entries[0][3]
    if kind not in (0, 1):
        return None, 0, 1
    name = 'STRCMN.BIN' if kind == 0 else 'STR1.BIN'
    language = languages.get(table['name'], set())
    if language == {'E'}:
        name = FILES[name]
    elif language != {''}:
        return None, 0, 1  # tables both languages share point to other volumes
    return name, entries[0][1], 1


def unpack(disc, elf_path, out, pool):
    tables, languages = read_tables(elf_path)
    root, manifest, jobs, payloads = out / 'STREAM', {'files': {}}, [], {}
    for japanese, english in FILES.items():
        for name in (japanese, english):
            entries = []
            for offset, member, header, digest in members((disc / 'STREAM' / name).read_bytes()):
                source = f'{name}/{header["name"]}'
                shared = payloads.get(f'{japanese}/{header["name"]}')
                if name == english and shared and shared[0] == digest:
                    source = shared[1]
                else:
                    jobs.append((member, root / source))
                    payloads[f'{name}/{header["name"]}'] = (digest, source)
                entries.append({'offset': offset, 'source': source, 'gzip': header})
            manifest['files'][name] = entries
    list(pool.map(archive.unpack_member, jobs, chunksize=1))
    manifest['tables'] = tables
    manifest['languages'] = {k: sorted(v) for k, v in languages.items()}
    (root / 'streams.json').write_text(dumps(manifest))


def dumps(manifest):
    """JSON with one line per member and table entry."""
    lines = ['{', ' "files": {']
    files = []
    for name, entries in manifest['files'].items():
        files.append(f'  "{name}": [\n' + ',\n'.join('   ' + json.dumps(e) for e in entries) + '\n  ]')
    lines += [',\n'.join(files), ' },', ' "tables": {']
    units = []
    for unit, tables in manifest['tables'].items():
        rows = []
        for table in tables:
            entries = ',\n'.join('     ' + json.dumps(e) for e in table['entries'])
            rows.append(f'   {{"name": "{table["name"]}", "entries": [\n{entries}\n   ]}}')
        units.append(f'  "{unit}": [\n' + ',\n'.join(rows) + '\n  ]')
    lines += [',\n'.join(units), ' },', f' "languages": {json.dumps(manifest["languages"])}', '}']
    return '\n'.join(lines) + '\n'


def cache_key(directory, header):
    """Changes when the member's files, its gzip header, or the packing code change."""
    digest = hashlib.sha1(json.dumps(header, sort_keys=True).encode())
    for path in sorted(Path(__file__).parent.glob('*.py')):
        digest.update(path.read_bytes())
    target = directory if directory.is_dir() else directory.with_suffix(directory.suffix + '.bin')
    paths = sorted(target.rglob('*')) if target.is_dir() else [target]
    for path in paths:
        if path.is_file():
            stat = path.stat()
            digest.update(f'{path.relative_to(target)}\0{stat.st_size}\0{stat.st_mtime_ns}\n'.encode())
    return digest.hexdigest()


def pack_cached(args):
    directory, header, cache = args
    if (directory / 'blender').is_dir():
        return archive.pack_member((directory, header))  # imports Blender edits, which changes the folder
    path = cache / f'{cache_key(directory, header)}.gz'
    if path.is_file():
        return path.read_bytes()
    member = archive.pack_member((directory, header))
    cache.mkdir(parents=True, exist_ok=True)
    path.write_bytes(member)
    return member


def pack(src, out, pool, include=None):
    """Rebuild the STREAM files; with include, regenerate strtbl_files.inc and strtblp_files.inc there."""
    manifest = json.loads((src / 'STREAM' / 'streams.json').read_text())
    cache = out.parent / 'stream-cache'
    moved = {}  # (file, retail offset) -> (offset, compressed size, decompressed size)
    (out / 'STREAM').mkdir(parents=True, exist_ok=True)
    for name, entries in manifest['files'].items():
        jobs = [(src / 'STREAM' / e['source'], e['gzip'], cache) for e in entries]
        position = 0
        with open(out / 'STREAM' / name, 'wb') as file:
            for entry, member in zip(entries, pool.map(pack_cached, jobs, chunksize=1)):
                moved[name, entry['offset']] = (position, len(member), struct.unpack_from('<I', member, len(member) - 4)[0])
                member += bytes([FILL]) * (-len(member) % SECTOR)
                file.write(member)
                position += len(member)
    if include:
        write_tables(manifest, moved, include)


def relocate(manifest, moved):
    """The tables with every entry that names a member moved to where that member now is."""
    languages = {k: set(v) for k, v in manifest['languages'].items()}
    # Continuation tables need str7000Tbl's retail base, so resolve every table before rewriting any.
    plans = [(unit, table, table_file(table, languages, tables))
             for unit, tables in manifest['tables'].items() for table in tables]
    out = {unit: [] for unit in manifest['tables']}
    for unit, table, (name, base, first) in plans:
        entries = [list(e) for e in table['entries']]
        if name:
            new_base = moved[name, base][0]
            if first:
                entries[0][1] = new_base
            for entry in entries[first:]:
                if entry[0] is None:
                    break
                target = moved.get((name, base + entry[1]))
                if target is None:
                    raise ValueError(f'{table["name"]}: {entry[0]} does not start a member of {name}')
                entry[1], entry[2], entry[5] = target[0] - new_base, target[1], target[2]
        out[unit].append({'name': table['name'], 'entries': entries})
    return out


def write_tables(manifest, moved, include):
    for unit, tables in relocate(manifest, moved).items():
        lines = list(HEADER)
        for table in tables:
            lines.append(f'STREAMDATA {table["name"]}[{len(table["entries"])}] = {{')
            for name, offset, size, kind, flag, length in table['entries']:
                text = f'"{name}"' if name is not None else '0'
                lines.append(f'    {{ {text}, {offset:#x}, {size}, {kind}, {flag}, {length} }},')
            lines += ['};', '']
        archive.write_if_changed(include / 'source' / f'{unit}_files.inc', '\n'.join(lines).rstrip() + '\n')
