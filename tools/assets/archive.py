"""Disc archives: gzip members, DATA.BIN, and voice banks."""
import json
import struct
import subprocess
import wave
import zlib
from pathlib import Path

from elftools.elf.elffile import ELFFile

import ccs
from extract import data_tables, read_address, symbol_size_at, symbol_value

GZIP = Path('tools/bin/gzip-1.2.4')
SECTOR = 2048
GCMN_BASE = 0x400800


def gunzip(member):
    """(payload, header fields) of a gzip member with a stored file name, as on the disc."""
    flags, mtime, xfl, os_ = member[3], struct.unpack_from('<I', member, 4)[0], member[8], member[9]
    if member[:3] != b'\x1f\x8b\x08' or flags != 8:
        raise ValueError('unexpected gzip header')
    end = member.index(b'\0', 10)
    name = member[10:end].decode('latin1')
    payload = zlib.decompress(member[end + 1:], -15)
    return payload, {'name': name, 'mtime': mtime, 'xfl': xfl, 'os': os_}


def gzip(payload, header):
    """Compress as the disc does: GNU gzip 1.2.4 -6, with the member's original name and time."""
    deflated = subprocess.run([str(GZIP), '-c', '-n', '-6'], input=payload, capture_output=True, check=True).stdout[10:-8]
    return (b'\x1f\x8b\x08\x08' + struct.pack('<I', header['mtime']) + bytes([header['xfl'], header['os']])
            + header['name'].encode('latin1') + b'\0' + deflated + struct.pack('<II', zlib.crc32(payload), len(payload)))


def pad(data, alignment=SECTOR):
    return data + bytes(-len(data) % alignment)


def unpack_member(args):
    member, directory = args
    payload, header = gunzip(member)
    if payload[:4] == bytes.fromhex('0100cccc'):
        ccs.unpack(payload, directory)
    else:
        directory.parent.mkdir(parents=True, exist_ok=True)
        directory.with_suffix(directory.suffix + '.bin').write_bytes(payload)
    return header


def pack_member(args):
    directory, header = args
    if directory.is_dir():
        if (directory / 'blender').is_dir():
            import gltf
            for path in gltf.import_(directory):
                print(f'{directory / path}: rebuilt from Blender')
        payload = ccs.pack(directory)
    else:
        payload = directory.with_suffix(directory.suffix + '.bin').read_bytes()
    return gzip(payload, header)


def unpack_data_bin(disc, elf_path, out, pool):
    """DATA.BIN: 19 categories of gzip CCS files, each sector aligned, laid out in table order."""
    archive = (disc / 'DATA' / 'DATA.BIN').read_bytes()
    root = out / 'DATA' / 'DATA.BIN'
    categories, jobs = [], []
    for category, base, entries in data_tables(elf_path):
        files = []
        for name, offset, size, _ in entries:
            files.append({'name': name})
            jobs.append((archive[base + offset:base + offset + size], root / category / name))
        categories.append({'name': category, 'files': files})
    headers = iter(pool.map(unpack_member, jobs, chunksize=4))
    for category in categories:
        for entry in category['files']:
            entry['gzip'] = next(headers)
    (out / 'DATA' / 'DATA.BIN.json').write_text(json.dumps({'categories': categories}, indent=1) + '\n')


def pack_data_bin(src, out, pool, tables=None):
    manifest = json.loads((src / 'DATA' / 'DATA.BIN.json').read_text())
    root = src / 'DATA' / 'DATA.BIN'
    jobs = [(root / category['name'] / entry['name'], entry['gzip'])
            for category in manifest['categories'] for entry in category['files']]
    path = out / 'DATA' / 'DATA.BIN'
    path.parent.mkdir(parents=True, exist_ok=True)
    layout, position = [], 0
    members = pool.map(pack_member, jobs, chunksize=4)
    with open(path, 'wb') as file:
        for category in manifest['categories']:
            start, files = position, []
            for entry in category['files']:
                member = next(members)
                files.append((entry['name'], position - start, len(member), struct.unpack_from('<I', member, len(member) - 4)[0]))
                member = pad(member)
                file.write(member)
                position += len(member)
            layout.append((category['name'], start, files))
    if tables:
        write_tables(layout, tables)


def write_if_changed(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def write_tables(layout, include):
    """datatbl_files.inc and datatbl_offsets.inc for src/source/datatbl.cpp and filelib.cpp, in the format of
    their retail copies in include/source/. They are rewritten only when the layout changes."""
    lines = ['// DATA.BIN file tables: name, byte offset in the category, compressed size, and decompressed size.',
             '// Each table ends with an empty entry. tools/assets/assets.py regenerates this file from disc/.', '']
    for name, _, files in layout:
        lines.append(f'FILEDATA {name}CCSTbl[{len(files) + 1}] = {{')
        for file_name, offset, size, length in files:
            if len(file_name) > 31:
                raise ValueError(f'{file_name}: DATA.BIN names hold at most 31 characters')
            lines.append(f'    {{ "{file_name}", 0x{offset:X}, {size}, {length} }},')
        lines += ['    { "", 0x0, 0, 0 },', '};', '']
    write_if_changed(include / 'source' / 'datatbl_files.inc', '\n'.join(lines).rstrip() + '\n')
    offsets = [start for _, start, _ in layout] + [0]
    rows = [', '.join(f'0x{o:08X}' for o in offsets[i:i + 10]) for i in (0, 10)]
    write_if_changed(include / 'source' / 'datatbl_offsets.inc',
                     '// Byte offset of each category in DATA.BIN; tools/assets/assets.py regenerates this file from disc/.\n'
                     + ',\n'.join(rows) + ',\n')


# seWavTbl tables that sndlib's voiceData and voiceDataE do not point to.
OTHER_VOICE_TABLES = {'bgmWavTbl': 'VOICE/BGM.BIN', 'voiceFoodTbl': 'VOICE/FOOD.BIN', 'voiceFoodTblE': 'VOICE_E/FOOD_E.BIN'}


def voice_tables(disc, elf_path):
    """GCMN's seWavTbl tables in address order: [(name, bank path, [(offset, size)])]."""
    gcmn = (disc / 'DATA' / 'GCMN.PRG').read_bytes()
    banks = {}
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for data, paths in (('voiceData', 'spcVoiceData'), ('voiceDataE', 'spcVoiceDataE')):
            names = struct.unpack('<18I', read_address(elf, symbol_value(elf, paths), 72))
            for table, name in zip(struct.unpack('<18I', read_address(elf, symbol_value(elf, data), 72)), names):
                banks[table] = read_address(elf, name, 48).split(b'\0')[0].decode().removeprefix('cdrom0:\\').replace('\\', '/')
        tables = []
        for symbol in elf.get_section_by_name('.symtab').iter_symbols():
            address = symbol['st_value']
            bank = banks.get(address) or OTHER_VOICE_TABLES.get(symbol.name)
            if bank and symbol['st_info']['type'] == 'STT_OBJECT' and symbol['st_size']:
                raw = gcmn[address - GCMN_BASE:address - GCMN_BASE + symbol['st_size']]
                tables.append((address, symbol.name, bank, [struct.unpack_from('<ii', raw, i) for i in range(0, len(raw), 8)]))
    return [entry[1:] for entry in sorted(tables)]


def write_wav(path, samples, channels=1, rate=48000):
    path.parent.mkdir(parents=True, exist_ok=True)
    with wave.open(str(path), 'wb') as file:
        file.setnchannels(channels)
        file.setsampwidth(2)
        file.setframerate(rate)
        file.writeframes(samples)


def read_wav(path):
    with wave.open(str(path), 'rb') as file:
        if file.getsampwidth() != 2:
            raise ValueError(f'{path}: voice banks hold 16-bit PCM')
        return file.readframes(file.getnframes())


def uniform(data):
    return data and data == bytes([data[0]]) * len(data)


def unpack_voice(disc, elf_path, out):
    """Voice banks are headerless 16-bit PCM at 48 kHz; BGM.BIN is stereo with interleaved samples.
    Banks that seWavTbl describes split into one WAV per line; VOICE/seWavTbl.json keeps each table's
    entries as line file names. Other banks unpack whole."""
    tables = voice_tables(disc, elf_path)
    segments = {}
    for _, bank, entries in tables:
        segments.setdefault(bank, {})
        for index, (offset, size) in enumerate(entries):
            if size:
                segments[bank].setdefault((offset, size), f'{index:03d}.wav')
    for folder in ('VOICE', 'VOICE_E'):
        for path in sorted((disc / folder).glob('*.BIN')):
            relative = f'{folder}/{path.name}'
            bank = path.read_bytes()
            channels = 2 if path.name == 'BGM.BIN' else 1
            manifest = {'size': len(bank)}
            lines = sorted(segments.get(relative, {}).items())
            if lines and all(a[0][0] + a[0][1] <= b[0][0] for a, b in zip(lines, lines[1:])):
                manifest['channels'] = channels
                manifest['lines'], cursor = [], 0
                for (offset, size), name in lines:
                    gap, line = bank[cursor:offset], {'file': name, 'offset': offset}
                    if uniform(gap) and gap[0]:
                        line['fill'] = gap[0]  # padding before this line, up to its offset
                    elif gap and not uniform(gap):
                        line['gap'] = gap.hex()
                    write_wav(out / folder / path.name / name, bank[offset:offset + size], channels)
                    manifest['lines'].append(line)
                    cursor = offset + size
                tail = bank[cursor:]
                if uniform(tail) and tail[0]:
                    manifest['fill'] = tail[0]
                elif tail and not uniform(tail):
                    manifest['tail'] = tail.hex()
            else:
                write_wav(out / folder / f'{path.stem}.wav', bank, channels)
                manifest['wav'] = f'{path.stem}.wav'
            (out / folder / f'{path.name}.json').write_text(json.dumps(manifest, indent=1) + '\n')
    listing = [{'name': name, 'bank': bank, 'lines': [segments[bank][entry] if entry[1] else None for entry in entries]}
               for name, bank, entries in tables]
    (out / 'VOICE' / 'seWavTbl.json').write_text(json.dumps(listing, indent=1) + '\n')


def pack_voice(src, out, tables=None):
    """Lines go back at their offsets (sector aligned on the disc); later lines move if one grows.
    With tables, seWavTbl.inc is regenerated from where each line lands."""
    placed = {}
    for folder in ('VOICE', 'VOICE_E'):
        for manifest_path in sorted((src / folder).glob('*.BIN.json')):
            manifest = json.loads(manifest_path.read_text())
            name = manifest_path.name.removesuffix('.json')
            if 'wav' in manifest:
                bank = read_wav(src / folder / manifest['wav'])
            else:
                bank = bytearray()
                for line in manifest['lines']:
                    fill = line.get('fill', 0)
                    if 'gap' in line:
                        bank += bytes.fromhex(line['gap'])
                    elif len(bank) < line['offset']:
                        bank += bytes([fill]) * (line['offset'] - len(bank))
                    else:
                        bank += bytes([fill]) * (-len(bank) % SECTOR)
                    samples = read_wav(src / folder / name / line['file'])
                    placed[(f'{folder}/{name}', line['file'])] = (len(bank), len(samples))
                    bank += samples
                if 'tail' in manifest:
                    bank += bytes.fromhex(manifest['tail'])
                else:
                    bank += bytes([manifest.get('fill', 0)]) * max(0, manifest['size'] - len(bank))
            path = out / folder / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(bank)
    if tables:
        lines = ['// Voice line tables: byte offset and size of each line in its VOICE or VOICE_E bank; {0, 0} is no line.',
                 '// tools/assets/assets.py regenerates this file from disc/.', '']
        for table in json.loads((src / 'VOICE' / 'seWavTbl.json').read_text()):
            lines.append(f'VOICE_DATA {table["name"]}[{len(table["lines"])}] = {{')
            for line in table['lines']:
                offset, size = placed[(table['bank'], line)] if line else (0, 0)
                lines.append(f'    {{ 0x{offset:X}, {size} }},')
            lines += ['};', '']
        write_if_changed(tables / 'source' / 'seWavTbl.inc', '\n'.join(lines).rstrip() + '\n')
