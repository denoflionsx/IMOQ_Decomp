"""Voice banks: VOICE/*.BIN and VOICE_E/*.BIN.

A bank is headerless 16-bit PCM at 48 kHz; BGM.BIN is stereo with interleaved samples. GCMN's seWavTbl and
voicetbl tables give each line's byte offset and size. Banks those tables describe unpack to one WAV per line,
with <bank>.json recording each line's offset and the fill between lines; other banks unpack whole.
VOICE/seWavTbl.json and VOICE/voicetbl.json list every table's lines by file name.

Packing puts lines back at their offsets (sector aligned on the disc), moving later lines when one grows, and
regenerates seWavTbl.inc and voicetbl.inc for src/source/seWavTbl.cpp and voicetbl.cpp from where each line lands.
"""
import json
import struct
from pathlib import Path

from elftools.elf.elffile import ELFFile

import wav
from executable import GCMN_BASE, objects, read_address, string, symbol, write_include

SECTOR = 2048
# seWavTbl tables that sndlib's voiceData and voiceDataE do not point to.
OTHER_TABLES = {'bgmWavTbl': 'VOICE/BGM.BIN', 'voiceFoodTbl': 'VOICE/FOOD.BIN', 'voiceFoodTblE': 'VOICE_E/FOOD_E.BIN'}
# voicetbl tables and the evVoiceFile/evVoiceFileE index sndlib's message-voice dispatch plays each from.
# Index 19 (BOSSTALK.BIN) is not on the disc, so Fidhell's tables keep their recorded values.
EV_VOICE_FILES = {**{f'{enemy}Tbl': 0 for enemy in ('chibiguso', 'gusopon', 'kizoku', 'iron', 'poison', 'bone', 'sune',
                                                    'aqua', 'milk', 'rocker', 'wood')},
                  'fountainVoiceTbl': 1, 'partyInOutVoiceTbl': 2, 'spcTalkVoiceTbl': 3, 'presentVoiceTbl': 4,
                  **{f'inu{n}VoiceTbl': 5 for n in range(4)}, 'fidhellVoiceTbl': 19}
NO_LINE = {'seWavTbl': (0, 0), 'voicetbl': (-1, -1)}


def disc_path(elf, address):
    return string(elf, address, 48).removeprefix('cdrom0:\\').replace('\\', '/')


def tables(disc, elf_path):
    """GCMN's voice tables in address order: [(unit, name, bank path, [(offset, size)])]."""
    gcmn = (disc / 'DATA' / 'GCMN.PRG').read_bytes()
    banks, named = {}, dict(OTHER_TABLES)
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        for data, paths in (('voiceData', 'spcVoiceData'), ('voiceDataE', 'spcVoiceDataE')):
            names = struct.unpack('<18I', read_address(elf, symbol(elf, paths)['st_value'], 72))
            for table, name in zip(struct.unpack('<18I', read_address(elf, symbol(elf, data)['st_value'], 72)), names):
                banks[table] = disc_path(elf, name)
        files = [struct.unpack('<20I', read_address(elf, symbol(elf, name)['st_value'], 80)) for name in ('evVoiceFile', 'evVoiceFileE')]
        for name, index in EV_VOICE_FILES.items():
            named[name], named[name + 'E'] = disc_path(elf, files[0][index]), disc_path(elf, files[1][index])
        out = []
        for entry in objects(elf):
            address = entry['st_value']
            bank = banks.get(address) or named.get(entry.name)
            if bank and entry['st_size']:
                unit = 'voicetbl' if entry.name.removesuffix('E') in EV_VOICE_FILES else 'seWavTbl'
                raw = gcmn[address - GCMN_BASE:address - GCMN_BASE + entry['st_size']]
                out.append((unit, entry.name, bank, [struct.unpack_from('<ii', raw, i) for i in range(0, len(raw), 8)]))
    return out


def line_name(unit, name, index, shared):
    """A line's WAV name: its index, prefixed by its table where several tables share a bank."""
    if not shared:
        return f'{index:03d}.wav'
    return f'{name.removesuffix("E").removesuffix("Tbl").removesuffix("Voice")}_{index:03d}.wav'


def uniform(data):
    return data and data == bytes([data[0]]) * len(data)


def unpack(disc, elf_path, out):
    listing = tables(disc, elf_path)
    segments, users = {}, {}
    for unit, name, bank, _ in listing:
        users.setdefault(bank, set()).add(name)
    for unit, name, bank, entries in listing:
        segments.setdefault(bank, {})
        for index, (offset, size) in enumerate(entries):
            if (offset, size) != NO_LINE[unit] and size:
                segments[bank].setdefault((offset, size), line_name(unit, name, index, len(users[bank]) > 1))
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
    for unit in NO_LINE:
        entries = []
        for table_unit, name, bank, lines in listing:
            if table_unit != unit:
                continue
            if (disc / bank).is_file():
                entries.append({'name': name, 'bank': bank,
                                'lines': [segments[bank][entry] if entry != NO_LINE[unit] and entry[1] else None for entry in lines]})
            else:
                entries.append({'name': name, 'bank': bank, 'missing': True, 'entries': [list(entry) for entry in lines]})
        (out / 'VOICE' / f'{unit}.json').write_text(json.dumps(entries, indent=1) + '\n')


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
        voicetbl = src / 'VOICE' / 'voicetbl.json'
        if voicetbl.is_file():
            lines = voicetbl_include(json.loads(voicetbl.read_text()), placed)
        else:  # older trees, which keep these banks whole, use the bundled retail include
            lines = Path('include/source/voicetbl.inc').read_text().splitlines()
        write_include(include / 'source' / 'voicetbl.inc', lines)


def voicetbl_include(listing, placed):
    """voicetbl.cpp's tables: placed lines, {-1, -1} for no line, and recorded values for banks not on the disc."""
    lines = ['// Message voice tables: byte offset and size of each line in its VOICE or VOICE_E bank; {-1, -1} is no line.',
             '// Fidhell\'s tables name BOSSTALK.BIN, which is not on the disc, and keep their recorded values.',
             '// tools/assets/assets.py regenerates this file from disc/.', '']
    for table in listing:
        if table.get('missing'):
            entries = [tuple(entry) for entry in table['entries']]
        else:
            entries = [placed[(table['bank'], line)] if line else NO_LINE['voicetbl'] for line in table['lines']]
        lines.append(f'VOICE_DATA {table["name"]}[{len(entries)}] = {{')
        lines += [f'    {{ {number(offset)}, {number(size)} }},' for offset, size in entries]
        lines += ['};', '']
    return lines


def number(value):
    return str(value) if value < 0 else f'0x{value:08X}'
