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


def voice_tables(disc, elf_path):
    """{bank path: [(offset, length)]} from voiceData/voiceDataE, which point at GCMN seWavTbl tables."""
    gcmn = (disc / 'DATA' / 'GCMN.PRG').read_bytes()
    tables = {}
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for data, paths in (('voiceData', 'spcVoiceData'), ('voiceDataE', 'spcVoiceDataE')):
            names = struct.unpack('<18I', read_address(elf, symbol_value(elf, paths), 72))
            for table, name in zip(struct.unpack('<18I', read_address(elf, symbol_value(elf, data), 72)), names):
                path = read_address(elf, name, 48).split(b'\0')[0].decode().removeprefix('cdrom0:\\').replace('\\', '/')
                size = symbol_size_at(elf, table)
                pairs = struct.unpack(f'<{size // 4}I', gcmn[table - GCMN_BASE:table - GCMN_BASE + size])
                tables[path] = [pairs[i:i + 2] for i in range(0, len(pairs), 2)]
    return tables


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


def unpack_voice(disc, elf_path, out):
    """Voice banks are headerless 16-bit PCM at 48 kHz. Character banks split into lines by their tables;
    other banks unpack whole. BGM.BIN is stereo with interleaved samples; the rest are mono."""
    tables = voice_tables(disc, elf_path)
    for folder in ('VOICE', 'VOICE_E'):
        for path in sorted((disc / folder).glob('*.BIN')):
            relative = f'{folder}/{path.name}'
            bank = path.read_bytes()
            directory = out / folder / path.name
            manifest = {'size': len(bank)}
            segments = sorted({(o, n) for o, n in tables.get(relative, []) if n})
            ordered = all(a[0] + a[1] <= b[0] for a, b in zip(segments, segments[1:]))
            if segments and ordered and len(bank) % 2 == 0:
                lines, cursor = [], 0
                index = {pair: i for i, pair in reversed(list(enumerate(tables[relative])))}
                for offset, length in segments:
                    gap = bank[cursor:offset]
                    line = {'file': f'{index[(offset, length)]:03d}.wav', 'offset': offset}
                    if gap and gap == bytes([gap[0]]) * len(gap):
                        if gap[0]:
                            line['fill'] = gap[0]  # padding before this line, up to its offset
                    elif gap:
                        line['gap'] = gap.hex()
                    write_wav(directory / line['file'], bank[offset:offset + length])
                    lines.append(line)
                    cursor = offset + length
                tail = bank[cursor:]
                manifest['lines'] = lines
                if tail and tail == bytes([tail[0]]) * len(tail):
                    if tail[0]:
                        manifest['fill'] = tail[0]
                elif tail:
                    manifest['tail'] = tail.hex()
            else:
                channels = 2 if path.name == 'BGM.BIN' else 1
                write_wav(directory.with_suffix('.wav'), bank, channels)
                manifest['wav'] = path.with_suffix('.wav').name
            (out / folder / f'{path.name}.json').write_text(json.dumps(manifest, indent=1) + '\n')


def pack_voice(src, out):
    """Lines go back at their offsets (sector aligned on the disc); later lines move if one grows."""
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
                    bank += read_wav(src / folder / name / line['file'])
                if 'tail' in manifest:
                    bank += bytes.fromhex(manifest['tail'])
                else:
                    bank += bytes([manifest.get('fill', 0)]) * max(0, manifest['size'] - len(bank))
            path = out / folder / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(bank)
