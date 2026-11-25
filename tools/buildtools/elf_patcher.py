#!/usr/bin/env python3
"""Adapt compiled ELF objects for MWLD."""
import argparse
import struct
import subprocess
import tempfile
from io import BytesIO
from pathlib import Path

from elftools.elf.elffile import ELFFile

CROSS = 'tools/binutils/mips-ps2-decompals-'
SHT_MWCATS = 0xCA2A82C2
STB_GLOBAL = 1
STB_MULTIDEF = 13


def read_elf(data):
    if data[:6] != b'\x7fELF\x01\x01':
        raise ValueError('expected a 32-bit little-endian ELF')
    return ELFFile(BytesIO(data))


def symbols(elf):
    for section in elf.iter_sections():
        if section['sh_type'] == 'SHT_SYMTAB':
            for index, symbol in enumerate(section.iter_symbols()):
                yield section['sh_offset'] + index * section['sh_entsize'], symbol


def fix(data):
    """Adapt vendor ELF metadata for GNU tools."""
    elf = read_elf(data)
    for index, section in enumerate(elf.iter_sections()):
        if section['sh_type'] in ('SHT_MIPS_DEBUG', SHT_MWCATS):
            offset = elf['e_shoff'] + index * elf['e_shentsize']
            struct.pack_into('<I', data, offset + 4, 1)  # SHT_PROGBITS
    flags = (elf['e_flags'] & ~0xF000) | 0x2000  # O64 ABI
    struct.pack_into('<I', data, 0x24, flags)
    for offset, symbol in symbols(elf):
        if symbol['st_info']['bind'] == 'STB_LOPROC':
            data[offset + 12] = (STB_GLOBAL << 4) | (data[offset + 12] & 0xF)


def align_literals(data, minimum, all_objects=False):
    elf = read_elf(data)
    literals = {symbol['st_shndx'] for _, symbol in symbols(elf)
                if symbol.name.startswith('@') or (all_objects and symbol['st_info']['type'] == 'STT_OBJECT')}
    for index, section in enumerate(elf.iter_sections()):
        if index in literals and section.name == '.rodata':
            if section['sh_size'] < minimum and section['sh_addralign'] < minimum:
                offset = elf['e_shoff'] + index * elf['e_shentsize']
                struct.pack_into('<I', data, offset + 32, minimum)


def align_small_data(data, minimum):
    elf = read_elf(data)
    for index, section in enumerate(elf.iter_sections()):
        if section.name in ('.sdata', '.sbss') and section['sh_addralign'] < minimum:
            offset = elf['e_shoff'] + index * elf['e_shentsize']
            struct.pack_into('<I', data, offset + 32, minimum)


def make_undefined(data, offset):
    struct.pack_into('<II', data, offset + 4, 0, 0)  # value, size
    data[offset + 12] = STB_GLOBAL << 4  # STT_NOTYPE
    struct.pack_into('<H', data, offset + 14, 0)  # SHN_UNDEF


def extern_sections(data, names, data_literals=None):
    """Undefine exported symbols of removed sections; bind each used file-local literal to the retail literal with its bytes.
    Returns removed section names and {local: retail} bindings."""
    elf = read_elf(data)
    sections = list(elf.iter_sections())
    targets = {index: section.name for index, section in enumerate(sections) if section.name in names}
    used = set()
    for section in sections:
        if section['sh_type'] != 'SHT_REL' or section['sh_info'] in targets:
            continue
        source = sections[section['sh_info']]
        if source['sh_flags'] & 2 and source.name not in ('.discard', '.ctor'):  # allocated sections that are linked
            used.update(relocation['r_info_sym'] for relocation in section.iter_relocations())
    owners = {}
    for name, value in (data_literals or {}).items():
        owners.setdefault(value, []).append(name)
    missing, bound = [], {}
    for index, (offset, symbol) in enumerate(symbols(elf)):
        if symbol['st_shndx'] not in targets or symbol['st_info']['type'] == 'STT_SECTION':
            continue
        if symbol['st_info']['bind'] != 'STB_LOCAL':
            make_undefined(data, offset)
            continue
        if index not in used:
            continue
        section = sections[symbol['st_shndx']]
        value = section.data()[symbol['st_value']:symbol['st_value'] + symbol['st_size']]
        candidates = owners.get(value, [])
        if symbol.name.startswith('@') and len(candidates) == 1:
            make_undefined(data, offset)
            bound[symbol.name] = candidates[0]
        else:
            missing.append(symbol.name)
    if missing:
        raise ValueError(f'cannot discard sections defining file-local symbols: {missing}')
    return sorted(set(targets.values())), bound


def dropped_rodata(elf, dropped):
    """Literal sections whose every user is discarded: a function, a vtable, or such a literal (type records)."""
    users = {}
    for section in elf.iter_sections():
        if section['sh_type'] != 'SHT_REL':
            continue
        source = elf.get_section(section['sh_info'])
        if not source['sh_flags'] & 2 or source.name in ('.ctor', '.discard'):
            continue
        symtab = elf.get_section(section['sh_link'])
        for relocation in section.iter_relocations():
            target = symtab.get_symbol(relocation['r_info_sym'])['st_shndx']
            if isinstance(target, int) and elf.get_section(target).name == '.rodata':
                users.setdefault(target, set()).add(section['sh_info'])
    gone = set(dropped)
    while True:
        more = {index for index, sources in users.items() if index not in gone and sources <= gone}
        if not more:
            return gone
        gone |= more


def bind_literals(data, literals):
    """Share identical compiler literals and fallbacks within a partial unit."""
    elf = read_elf(data)
    sections = list(elf.iter_sections())
    entries = list(symbols(elf))
    references, used, relocated = set(), set(), set()
    for section in sections:
        if section['sh_type'] != 'SHT_REL':
            continue
        source = sections[section['sh_info']]
        if source.name == '.rodata':
            relocated.add(section['sh_info'])
        if not source['sh_flags'] & 2 or source.name in ('.discard', '.ctor'):
            continue
        table = elf.get_section(section['sh_link'])
        for relocation in section.iter_relocations():
            references.add(relocation['r_info_sym'])
            used.add(table.get_symbol(relocation['r_info_sym'])['st_shndx'])
    pooled = {}
    for _, symbol in entries:
        index = symbol['st_shndx']
        if (symbol.name.startswith('@') and index in used and index not in relocated
                and isinstance(index, int) and sections[index].name == '.rodata' and symbol['st_value'] == 0):
            pooled.setdefault(sections[index].data(), set()).add(index)
    placeholders = {symbol.name: symbol for _, symbol in entries if isinstance(symbol['st_shndx'], int)}
    literal_counts = Counter(literals.values())
    owners = {}
    for name, symbol in placeholders.items():
        index = symbol['st_shndx']
        value = literals.get(name)
        if (value and literal_counts[value] == 1 and value.endswith(b'\0') and all(32 <= byte < 127 for byte in value[:-1])
                and index not in relocated and sections[index].name == '.rodata'
                and symbol['st_value'] == 0 and symbol['st_size'] == sections[index]['sh_size']
                and sections[index].data()[:len(value)] == value and not any(sections[index].data()[len(value):])):
            owners.setdefault(value, set()).add(index)
    folded = {}
    for value, candidates in pooled.items():
        targets = owners.get(value, set()) - candidates
        if len(candidates) != 1 or len(targets) != 1:
            continue
        source, target = next(iter(candidates)), next(iter(targets))
        if sections[target]['sh_addralign'] >= sections[source]['sh_addralign']:
            folded[source] = target
    if folded:
        for offset, symbol in entries:
            if symbol['st_shndx'] in folded:
                # The placeholder's symbol spans the section; MWLD rejects overlapping sizes.
                struct.pack_into('<I', data, offset + 8, 0)
                struct.pack_into('<H', data, offset + 14, folded[symbol['st_shndx']])
        rename_sections(data, dict.fromkeys(folded, '.discard'))
        pooled = {value: {folded.get(index, index) for index in indices} for value, indices in pooled.items()}
    bound = set()
    for index, (offset, symbol) in enumerate(entries):
        if index not in references or symbol['st_shndx'] != 'SHN_UNDEF' or symbol.name not in literals:
            continue
        value = literals[symbol.name]
        matches = pooled.get(value, [])
        if not matches and symbol.name in placeholders:
            continue
        if len(matches) != 1:
            raise ValueError(f'{symbol.name}: expected one live compiler literal, found {len(matches)}')
        # Unsized: the compiler literal's own symbol spans the section, and MWLD rejects overlapping sizes.
        struct.pack_into('<II', data, offset + 4, 0, 0)
        data[offset + 12] = (STB_GLOBAL << 4) | 1  # STT_OBJECT; objcopy localizes the alias below.
        struct.pack_into('<H', data, offset + 14, next(iter(matches)))
        bound.add(symbol.name)
    return bound


def bind_placeholders(data):
    """Bind undefined references to same-named definitions; mwccgap leaves them undefined."""
    elf = read_elf(data)
    defined = {symbol.name: symbol for _, symbol in symbols(elf) if symbol.name and isinstance(symbol['st_shndx'], int)}
    bound = set()
    for offset, symbol in symbols(elf):
        target = defined.get(symbol.name)
        if symbol['st_shndx'] != 'SHN_UNDEF' or target is None:
            continue
        # Exported fallbacks resolve at link time; binding would localize them.
        if target['st_info']['type'] == 'STT_FUNC' and target['st_info']['bind'] == 'STB_GLOBAL':
            continue
        struct.pack_into('<II', data, offset + 4, target['st_value'], target['st_size'])
        data[offset + 12] = (STB_GLOBAL << 4) | 1  # STT_OBJECT; objcopy localizes the alias below.
        struct.pack_into('<H', data, offset + 14, target['st_shndx'])
        bound.add(symbol.name)
    return bound


def rename_sections(data, renamed):
    elf = read_elf(data)
    table = bytearray(b'\0')
    for index, section in enumerate(elf.iter_sections()):
        offset = elf['e_shoff'] + index * elf['e_shentsize']
        struct.pack_into('<I', data, offset, len(table))
        table += renamed.get(index, section.name).encode('latin1') + b'\0'
    offset = elf['e_shoff'] + elf['e_shstrndx'] * elf['e_shentsize']
    struct.pack_into('<II', data, offset + 16, len(data), len(table))
    data += table


def function_sections(elf):
    return {symbol['st_shndx']: symbol.name for _, symbol in symbols(elf)
            if symbol['st_info']['type'] == 'STT_FUNC' and symbol['st_value'] == 0
            and isinstance(symbol['st_shndx'], int) and elf.get_section(symbol['st_shndx']).name == '.text'}


def discard_debug_references(data, removed):
    """Variables whose storage the link drops retain declarations at address zero."""
    elf = read_elf(data)
    sections = list(elf.iter_sections())
    removed_indices = {index for index, section in enumerate(sections) if section.name in removed}
    if not removed_indices:
        return
    for index, section in enumerate(sections):
        if section.name != '.rel.debug':
            continue
        table = sections[section['sh_link']]
        source = sections[section['sh_info']]
        start = section['sh_offset']
        entry_size = section['sh_entsize']
        write = start
        for position, relocation in enumerate(section.iter_relocations()):
            target = table.get_symbol(relocation['r_info_sym'])['st_shndx']
            if target in removed_indices:
                if relocation['r_info_type'] != 2:
                    raise ValueError('expected R_MIPS_32 in DWARF')
                struct.pack_into('<I', data, source['sh_offset'] + relocation['r_offset'], 0)
            else:
                read = start + position * entry_size
                if write != read:
                    data[write:write + entry_size] = data[read:read + entry_size]
                write += entry_size
        struct.pack_into('<I', data, elf['e_shoff'] + index * elf['e_shentsize'] + 20, write - start)


def mark_dead_sections(data, dead):
    """Rename dead sections, their debug/line/catalog metadata and relocations to .discard/.rel.discard."""
    if not dead:
        return False
    elf = read_elf(data)
    sections = list(elf.iter_sections())
    functions = function_sections(elf)
    drop = set(dead)
    stripped_functions = {name for index, name in functions.items() if index in drop}
    for _, symbol in symbols(elf):
        index = symbol['st_shndx']
        if symbol['st_info']['type'] == 'STT_SECTION' and isinstance(index, int):
            if sections[index].name in ('.debug', '.line') and symbol.name.partition('_')[2] in stripped_functions:
                drop.add(index)
                struct.pack_into('<I', data, elf['e_shoff'] + index * elf['e_shentsize'] + 4, 1)
    for section in sections:
        if section['sh_type'] == 'SHT_REL' and sections[section['sh_info']].name == '.mwcats':
            symtab = elf.get_section(section['sh_link'])
            if {symtab.get_symbol(r['r_info_sym'])['st_shndx'] for r in section.iter_relocations()} & drop:
                drop.add(section['sh_info'])
    drop |= {index for index, section in enumerate(sections) if section['sh_type'] == 'SHT_REL' and section['sh_info'] in drop}
    required = set()
    for section in sections:
        if section['sh_type'] != 'SHT_REL' or section['sh_info'] in drop:
            continue
        source = sections[section['sh_info']]
        if not source['sh_flags'] & 2:
            continue
        required.update(r['r_info_sym'] for r in section.iter_relocations())
    for index, (offset, symbol) in enumerate(symbols(elf)):
        if symbol['st_shndx'] in drop and index in required and symbol['st_info']['type'] != 'STT_SECTION':
            if symbol['st_info']['bind'] == 'STB_LOCAL':
                raise ValueError(f'cannot discard referenced file-local symbol: {symbol.name}')
            make_undefined(data, offset)
    rename_sections(data, {index: '.rel.discard' if sections[index]['sh_type'] == 'SHT_REL' else '.discard' for index in drop})
    discard_debug_references(data, {'.discard'})
    return True


def reorder_functions(data, order):
    """Reorder function sections, each with the sections emitted after it."""
    elf = read_elf(data)
    count = elf.num_sections()
    functions = {name: index for index, name in function_sections(elf).items()}
    missing = set(order) - functions.keys()
    if missing:
        raise ValueError(f'function order names missing definitions: {sorted(missing)}')
    wanted = [functions[name] for name in order]
    if wanted == sorted(wanted):
        return
    groups, current = {}, None
    for index in range(1, count):
        if index in functions.values():
            current = index
        if current is not None:
            groups.setdefault(current, []).append(index)
    first = min(wanted)
    last = max(groups[index][-1] for index in wanted)
    others = [start for start in sorted(groups) if first < start < last and start not in wanted]
    moved = [index for start in wanted + others for index in groups[start]]
    if sorted(moved) != list(range(first, last + 1)):
        raise ValueError('reordered functions are not contiguous in the object')
    order_map = list(range(count))
    order_map[first:last + 1] = moved
    new_index = {old: new for new, old in enumerate(order_map)}
    shoff, size = elf['e_shoff'], elf['e_shentsize']
    headers = [bytes(data[shoff + i * size:shoff + (i + 1) * size]) for i in range(count)]
    for new, old in enumerate(order_map):
        header = bytearray(headers[old])
        sh_type, = struct.unpack_from('<I', header, 4)
        link, info = struct.unpack_from('<II', header, 24)
        struct.pack_into('<II', header, 24, new_index[link] if link else 0, new_index[info] if sh_type == 9 else info)
        data[shoff + new * size:shoff + (new + 1) * size] = header
    for offset, _ in symbols(elf):
        shndx, = struct.unpack_from('<H', data, offset + 14)
        if 0 < shndx < 0xFF00:
            struct.pack_into('<H', data, offset + 14, new_index[shndx])
    struct.pack_into('<H', data, 0x32, new_index[elf['e_shstrndx']])


def restore_link_metadata(data, names):
    """Restore multidef bindings and the code section each Metrowerks catalog describes."""
    elf = read_elf(data)
    for offset, symbol in symbols(elf):
        if symbol.name in names and symbol['st_shndx'] != 'SHN_UNDEF' and symbol['st_info']['type'] != 'STT_SECTION':
            data[offset + 12] = (STB_MULTIDEF << 4) | (data[offset + 12] & 0xF)
    for section in elf.iter_sections():
        if section.name != '.rel.mwcats':
            continue
        table = elf.get_section(section['sh_link'])
        owners = {table.get_symbol(rel['r_info_sym'])['st_shndx'] for rel in section.iter_relocations()}
        owner = next(iter(owners), None)
        if len(owners) != 1 or not isinstance(owner, int):
            raise ValueError('Metrowerks catalog requires one defining section')
        offset = elf['e_shoff'] + section['sh_info'] * elf['e_shentsize']
        struct.pack_into('<I', data, offset + 24, owner)


def objcopy(path, arguments, renames=None):
    """Run objcopy while preserving Metrowerks multidef bindings and catalog links."""
    elf = read_elf(path.read_bytes())
    names = {symbol.name for _, symbol in symbols(elf)
             if symbol['st_shndx'] != 'SHN_UNDEF' and symbol['st_info']['bind'] == 'STB_LOPROC'}
    if renames:
        names = {renames.get(name, name) for name in names}
    subprocess.run([CROSS + 'objcopy', *arguments, str(path)], check=True)
    if names or elf.get_section_by_name('.mwcats') is not None:
        data = bytearray(path.read_bytes())
        restore_link_metadata(data, names)
        path.write_bytes(data)


def rename_symbols(path, names):
    if names:
        with tempfile.NamedTemporaryFile('w') as file:
            file.writelines(f'{old} {new}\n' for old, new in sorted(names.items()))
            file.flush()
            objcopy(path, [f'--redefine-syms={file.name}'], names)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--order', help='space-separated function symbols')
    parser.add_argument('--text-align', type=int)
    parser.add_argument('--align-all-rodata', action='store_true')
    parser.add_argument('path', type=Path)
    args = parser.parse_args()
    data = bytearray(args.path.read_bytes())
    align_literals(data, 8, all_objects=args.align_all_rodata)
    align_small_data(data, 4)
    if args.order:
        reorder_functions(data, args.order.split())
    elf = read_elf(data)
    present = {section.name for section in elf.iter_sections()}
    removed = [s for s in ('.exception', '.exceptix', '.mdebug', '.mdebug.eabi64') if s in present]
    if '.text' in present and all(s['sh_size'] == 0 for s in elf.iter_sections() if s.name == '.text'):
        removed.append('.text')
    if removed:
        discard_debug_references(data, set(removed))
    args.path.write_bytes(data)
    padded = sorted({symbol.name for _, symbol in symbols(read_elf(data)) if symbol.name != symbol.name.rstrip(' ')})
    if padded:
        objcopy(args.path, [arg for name in padded for arg in ('--redefine-sym', f'{name}={name.rstrip(" ")}')])
    arguments = []
    if args.text_align:
        arguments += ['--set-section-alignment', f'.text={args.text_align}']
    for section in removed:
        arguments += ['--remove-section', section, '--remove-section', '.rel' + section]
    if arguments:
        objcopy(args.path, arguments)


if __name__ == '__main__':
    main()
