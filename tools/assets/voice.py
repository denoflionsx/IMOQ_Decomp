"""Voice banks: VOICE/*.BIN and VOICE_E/*.BIN.

A bank is headerless 16-bit PCM at 48 kHz; BGM.BIN is stereo with interleaved samples. GCMN's seWavTbl tables
give each line's byte offset and size. Banks those tables describe unpack to one WAV per line, with
<bank>.json recording each line's offset and the fill between lines; other banks unpack whole.
VOICE/seWavTbl.json lists every table's lines by file name.

Packing puts lines back at their offsets (sector aligned on the disc), moving later lines when one grows, and
regenerates seWavTbl.inc for src/source/seWavTbl.cpp from where each line lands.
"""
import json
import struct

from elftools.elf.elffile import ELFFile

import wav
from executable import GCMN_BASE, objects, read_address, string, symbol, write_include

SECTOR = 2048
# seWavTbl tables that sndlib's voiceData and voiceDataE do not point to.
OTHER_TABLES = {'bgmWavTbl': 'VOICE/BGM.BIN', 'voiceFoodTbl': 'VOICE/FOOD.BIN', 'voiceFoodTblE': 'VOICE_E/FOOD_E.BIN'}


def tables(disc, elf_path):
    """GCMN's seWavTbl tables in address order: [(name, bank path, [(offset, size)])]."""
    gcmn = (disc / 'DATA' / 'GCMN.PRG').read_bytes()
    banks = {}
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for data, paths in (('voiceData', 'spcVoiceData'), ('voiceDataE', 'spcVoiceDataE')):
            names = struct.unpack('<18I', read_address(elf, symbol(elf, paths)['st_value'], 72))
            for table, name in zip(struct.unpack('<18I', read_address(elf, symbol(elf, data)['st_value'], 72)), names):
                banks[table] = string(elf, name, 48).removeprefix('cdrom0:\\').replace('\\', '/')
        out = []
        for entry in objects(elf):
            address = entry['st_value']
            bank = banks.get(address) or OTHER_TABLES.get(entry.name)
            if bank and entry['st_size']:
                raw = gcmn[address - GCMN_BASE:address - GCMN_BASE + entry['st_size']]
                out.append((entry.name, bank, [struct.unpack_from('<ii', raw, i) for i in range(0, len(raw), 8)]))
    return out


def uniform(data):
    return data and data == bytes([data[0]]) * len(data)


def unpack(disc, elf_path, out):
    listing = tables(disc, elf_path)
    segments = {}
    for _, bank, entries in listing:
        segments.setdefault(bank, {})
        for index, (offset, size) in enumerate(entries):
            if size:
                segments[bank].setdefault((offset, size), f'{index:03d}.wav')
    for folder in ('VOICE', 'VOICE_E'):
        for path in sorted((disc / folder).glob('*.BIN')):
            bank = path.read_bytes()
            channels = 2 if path.name == 'BGM.BIN' else 1
            manifest = {'size': len(bank)}
            lines = sorted(segments.get(f'{folder}/{path.name}', {}).items())
            if lines and all(a[0][0] + a[0][1] <= b[0][0] for a, b in zip(lines, lines[1:])):
                manifest['channels'] = channels
                manifest['lines'], cursor = [], 0
                for (offset, size), name in lines:
                    gap, line = bank[cursor:offset], {'file': name, 'offset': offset}
                    if uniform(gap) and gap[0]:
                        line['fill'] = gap[0]  # padding before this line, up to its offset
                    elif gap and not uniform(gap):
                        line['gap'] = gap.hex()
                    wav.write(out / folder / path.name / name, bank[offset:offset + size], channels)
                    manifest['lines'].append(line)
                    cursor = offset + size
                tail = bank[cursor:]
                if uniform(tail) and tail[0]:
                    manifest['fill'] = tail[0]
                elif tail and not uniform(tail):
                    manifest['tail'] = tail.hex()
            else:
                wav.write(out / folder / f'{path.stem}.wav', bank, channels)
                manifest['wav'] = f'{path.stem}.wav'
            (out / folder / f'{path.name}.json').write_text(json.dumps(manifest, indent=1) + '\n')
    entries = [{'name': name, 'bank': bank, 'lines': [segments[bank][entry] if entry[1] else None for entry in lines]}
               for name, bank, lines in listing]
    (out / 'VOICE' / 'seWavTbl.json').write_text(json.dumps(entries, indent=1) + '\n')


def pack(src, out, include=None):
    placed = {}
    for folder in ('VOICE', 'VOICE_E'):
        for manifest_path in sorted((src / folder).glob('*.BIN.json')):
            manifest = json.loads(manifest_path.read_text())
            name = manifest_path.name.removesuffix('.json')
            if 'wav' in manifest:
                bank = wav.read(src / folder / manifest['wav'])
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
                    samples = wav.read(src / folder / name / line['file'])
                    placed[(f'{folder}/{name}', line['file'])] = (len(bank), len(samples))
                    bank += samples
                if 'tail' in manifest:
                    bank += bytes.fromhex(manifest['tail'])
                else:
                    bank += bytes([manifest.get('fill', 0)]) * max(0, manifest['size'] - len(bank))
            path = out / folder / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(bank)
    if include:
        lines = ['// Voice line tables: byte offset and size of each line in its VOICE or VOICE_E bank; {0, 0} is no line.',
                 '// tools/assets/assets.py regenerates this file from disc/.', '']
        for table in json.loads((src / 'VOICE' / 'seWavTbl.json').read_text()):
            lines.append(f'VOICE_DATA {table["name"]}[{len(table["lines"])}] = {{')
            for line in table['lines']:
                offset, size = placed[(table['bank'], line)] if line else (0, 0)
                lines.append(f'    {{ 0x{offset:X}, {size} }},')
            lines += ['};', '']
        write_include(include / 'source' / 'seWavTbl.inc', lines)
