#!/usr/bin/env python3
"""Adapt Metrowerks ELF metadata and prepare objects for linking."""
import argparse
import re
import struct
import subprocess
import tempfile
from collections import Counter
from io import BytesIO
from pathlib import Path

from elftools.elf.elffile import ELFFile

CROSS = 'tools/binutils/mips-ps2-decompals-'


def read_elf(data):
    if data[:6] != b'\x7fELF\x01\x01':
        raise ValueError('expected a 32-bit little-endian ELF')
    return ELFFile(BytesIO(data))


def symbols(elf):
    for section in elf.iter_sections():
        if section['sh_type'] == 'SHT_SYMTAB':
            for index, symbol in enumerate(section.iter_symbols()):
                yield section['sh_offset'] + index * section['sh_entsize'], symbol


def fix(data, original=None):
    elf = read_elf(data)
    compiled = read_elf(original) if original is not None else None
    for index, section in enumerate(elf.iter_sections()):
        if compiled is not None and index < compiled.num_sections():
            previous = compiled.get_section(index)
            if previous.name == '.rodata':
                # mwccgap treats sh_addralign as an exponent instead of a byte count.
                if section.name != previous.name:
                    raise ValueError('mwccgap changed section indices; cannot preserve alignment')
                offset = elf['e_shoff'] + index * elf['e_shentsize']
                struct.pack_into('<I', data, offset + 32, previous['sh_addralign'])
        if section['sh_type'] in ('SHT_MIPS_DEBUG', 0xCA2A82C2):  # SHT_MWCATS
            offset = elf['e_shoff'] + index * elf['e_shentsize']
            struct.pack_into('<I', data, offset + 4, 1)  # SHT_PROGBITS
    flags = (elf['e_flags'] & ~0xF000) | 0x2000  # O64 ABI
    struct.pack_into('<I', data, 0x24, flags)
    # MWCC binding 13 permits duplicate inline functions and vtables.
    for offset, symbol in symbols(elf):
        if symbol['st_info']['bind'] == 'STB_LOPROC':
            data[offset + 12] = (2 << 4) | (data[offset + 12] & 0xF)


def align_literals(data, minimum):
    """Apply the inferred retail alignment only to the link copy."""
    elf = read_elf(data)
    literals = {symbol['st_shndx'] for _, symbol in symbols(elf) if symbol.name.startswith('@')}
    for index, section in enumerate(elf.iter_sections()):
        if index in literals and section.name == '.rodata':
            if section['sh_size'] < minimum and section['sh_addralign'] < minimum:
                offset = elf['e_shoff'] + index * elf['e_shentsize']
                struct.pack_into('<I', data, offset + 32, minimum)


def local_symbols(data, keep, only):
    """Export local functions and requested static data, excluding literals."""
    names = []
    exported_data = only - keep
    for _, symbol in symbols(read_elf(data)):
        if symbol['st_info']['bind'] != 'STB_LOCAL' or symbol['st_shndx'] == 'SHN_UNDEF':
            continue
        kind, name = symbol['st_info']['type'], symbol.name
        if kind == 'STT_FUNC' or (kind == 'STT_OBJECT' and name in exported_data and not name.startswith('@')):
            names.append(name)
    return names


def extern_sections(data, names):
    """Make exported symbols in removed sections undefined; reject file locals."""
    elf = read_elf(data)
    targets = {index: section.name for index, section in enumerate(elf.iter_sections()) if section.name in names}
    missing = []
    for offset, symbol in symbols(elf):
        if symbol['st_shndx'] not in targets or symbol['st_info']['type'] == 'STT_SECTION':
            continue
        if symbol['st_info']['bind'] == 'STB_LOCAL':
            missing.append(symbol.name)
        else:
            struct.pack_into('<II', data, offset + 4, 0, 0)  # value, size
            data[offset + 12] = 1 << 4  # STB_GLOBAL, STT_NOTYPE
            struct.pack_into('<H', data, offset + 14, 0)  # SHN_UNDEF
    if missing:
        raise ValueError(f'cannot discard sections defining file-local symbols: {missing}')
    return sorted(set(targets.values()))


def dropped_rodata(elf, functions, keep):
    """Literal sections referenced only by discarded inline functions."""
    users = {}
    for section in elf.iter_sections():
        if section['sh_type'] != 'SHT_REL' or elf.get_section(section['sh_info']).name != '.text':
            continue
        symtab = elf.get_section(section['sh_link'])
        for relocation in section.iter_relocations():
            target = symtab.get_symbol(relocation['r_info_sym'])['st_shndx']
            if isinstance(target, int) and elf.get_section(target).name == '.rodata':
                users.setdefault(target, set()).add(functions.get(section['sh_info']))
    return {index for index, names in users.items() if None not in names and names.isdisjoint(keep)}


def name_text_sections(data, keep):
    """Name function sections for the linker; mark unused inline literals for discard."""
    elf = read_elf(data)
    sections = list(elf.iter_sections())
    functions = {symbol['st_shndx']: symbol.name for _, symbol in symbols(elf)
                 if symbol['st_info']['type'] == 'STT_FUNC' and symbol['st_value'] == 0}
    dropped = dropped_rodata(elf, functions, keep)
    renamed = {}
    for index, section in enumerate(sections):
        if section.name == '.text' and index in functions:
            # Template punctuation is not valid in a linker script.
            renamed[index] = '.text.' + re.sub(r'[^A-Za-z0-9_.$]', '_', functions[index])
        elif index in dropped:
            renamed[index] = '.rodata.dropped'
    for index, section in enumerate(sections):
        if section['sh_type'] == 'SHT_REL' and section['sh_info'] in renamed:
            renamed[index] = '.rel' + renamed[section['sh_info']]
    table = bytearray(b'\0')
    for index, section in enumerate(sections):
        offset = elf['e_shoff'] + index * elf['e_shentsize']
        struct.pack_into('<I', data, offset, len(table))
        table += renamed.get(index, section.name).encode('latin1') + b'\0'
    offset = elf['e_shoff'] + elf['e_shstrndx'] * elf['e_shentsize']
    struct.pack_into('<II', data, offset + 16, len(data), len(table))
    data += table


def read_symbol_names(tables):
    names = {}
    for table in tables:
        for line in table.read_text().splitlines():
            safe, real = line.split('\t')
            names.setdefault(safe, real)
    return names


def restore_names(obj, names):
    """Undo assembler-safe spelling for stock objdiff; preserve ambiguous locals."""
    present = {symbol.name for _, symbol in symbols(read_elf(Path(obj).read_bytes()))}
    pairs = {safe: names[safe] for safe in present if safe in names and ' ' not in names[safe]}
    counts = Counter(pairs.values())
    pairs = {safe: real for safe, real in pairs.items() if counts[real] == 1 and real not in present}
    if pairs:
        with tempfile.NamedTemporaryFile('w') as file:
            file.writelines(f'{safe} {real}\n' for safe, real in sorted(pairs.items()))
            file.flush()
            subprocess.run([CROSS + 'objcopy', f'--redefine-syms={file.name}', obj], check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--globalize-names', type=Path, required=True)
    parser.add_argument('--keep-local-names', type=Path, required=True)
    parser.add_argument('--extern-section', action='append', default=[])
    parser.add_argument('--keep-funcs', type=Path, required=True)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    data = bytearray(args.source.read_bytes())
    fix(data)
    align_literals(data, 8)
    gone = extern_sections(data, args.extern_section)
    name_text_sections(data, set(args.keep_funcs.read_text().splitlines()))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(data)
    command = [CROSS + 'objcopy']
    for section in gone:
        command += ['--remove-section', section, '--remove-section', '.rel' + section]
    keep = set(args.keep_local_names.read_text().splitlines())
    only = set(args.globalize_names.read_text().splitlines())
    names = local_symbols(data, keep, only)
    with tempfile.NamedTemporaryFile('w') as file:
        if names:
            file.write('\n'.join(names) + '\n')
            file.flush()
            command.append(f'--globalize-symbols={file.name}')
        if len(command) > 1:
            subprocess.run(command + [str(args.output)], check=True)


if __name__ == '__main__':
    main()
