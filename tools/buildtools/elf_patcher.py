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


def align_literals(data, minimum):
    """Apply retail literal and small read-only object alignment to the link copy."""
    elf = read_elf(data)
    literals = {symbol['st_shndx'] for _, symbol in symbols(elf)
                if symbol.name.startswith('@') or symbol['st_info']['type'] == 'STT_OBJECT'}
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


def local_symbols(data, assembly_references):
    """Find file-local definitions referenced by linked assembly."""
    names = []
    elf = read_elf(data)
    for _, symbol in symbols(elf):
        if symbol['st_info']['bind'] != 'STB_LOCAL' or symbol['st_shndx'] == 'SHN_UNDEF':
            continue
        if isinstance(symbol['st_shndx'], int) and elf.get_section(symbol['st_shndx']).name == '.discard':
            continue
        kind, name = symbol['st_info']['type'], symbol.name
        # MWCC pads static-initializer names with spaces; assembly spells them unpadded.
        if kind in ('STT_FUNC', 'STT_OBJECT') and name.rstrip(' ') in assembly_references and not name.startswith('@'):
            names.append(name)
    return names


def make_undefined(data, offset):
    struct.pack_into('<II', data, offset + 4, 0, 0)
    data[offset + 12] = STB_GLOBAL << 4
    struct.pack_into('<H', data, offset + 14, 0)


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


def unreferenced_data(elf, sections, drop, exported, retail):
    """Data that retail's linker stripped: no kept section or assembly refers to it, and it is file-local or retail's
    symbol table lacks it."""
    candidates, shared = set(), set()
    for _, symbol in symbols(elf):
        index = symbol['st_shndx']
        if not isinstance(index, int) or symbol['st_info']['type'] == 'STT_SECTION' or sections[index].name not in ('.data', '.sdata', '.rodata', '.bss', '.sbss'):
            continue
        stripped = symbol['st_info']['bind'] == 'STB_LOCAL' or (symbol['st_info']['bind'] == 'STB_GLOBAL' and symbol.name not in retail)
        if symbol['st_info']['type'] == 'STT_OBJECT' and stripped and symbol.name not in exported:
            candidates.add(index)
        else:
            shared.add(index)
    candidates -= shared
    gone = set()
    while True:
        used = set()
        for section in sections:
            source = section['sh_info']
            if section['sh_type'] != 'SHT_REL' or source in drop or source in gone or not sections[source]['sh_flags'] & 2:
                continue
            symtab = elf.get_section(section['sh_link'])
            used.update(symtab.get_symbol(r['r_info_sym'])['st_shndx'] for r in section.iter_relocations())
        more = candidates - used - gone
        if not more:
            return gone
        gone |= more


def discard_unkept(data, keep, keep_ctors=False, strip_sbss=False, retail_data=None, exported=frozenset(),
                   removed_sections=frozenset()):
    """Discard unowned definitions, their literals, and catalog entries."""
    elf = read_elf(data)
    sections = list(elf.iter_sections())
    functions = function_sections(elf)
    drop = {index for index, name in functions.items() if name not in keep}
    for _, symbol in symbols(elf):
        index = symbol['st_shndx']
        if not isinstance(index, int) or symbol['st_info']['type'] != 'STT_OBJECT' or symbol.name in keep:
            continue
        if sections[index].name == '.vtables' or (strip_sbss and sections[index].name == '.sbss' and symbol['st_info']['bind'] != 'STB_LOCAL'):
            drop.add(index)
    if retail_data is not None:
        drop |= unreferenced_data(elf, sections, drop, exported, retail_data)
    if not drop:
        return
    drop = dropped_rodata(elf, drop)
    # MWCC names the section symbols for each function's DWARF and line table after the function.
    stripped_functions = {name for index, name in functions.items() if index in drop}
    for _, symbol in symbols(elf):
        index = symbol['st_shndx']
        if symbol['st_info']['type'] == 'STT_SECTION' and isinstance(index, int):
            if sections[index].name in ('.debug', '.line') and symbol.name.partition('_')[2] in stripped_functions:
                drop.add(index)
                # BFD recognizes SHT_MIPS_DEBUG only under its original names.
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
        # For example, an omitted exception index can still name a discarded function.
        if not source['sh_flags'] & 2 or source.name in removed_sections or (source.name == '.ctor' and not keep_ctors):
            continue
        required.update(r['r_info_sym'] for r in section.iter_relocations())
    for index, (offset, symbol) in enumerate(symbols(elf)):
        if symbol['st_shndx'] in drop and index in required and symbol['st_info']['type'] != 'STT_SECTION':
            if symbol['st_info']['bind'] == 'STB_LOCAL':
                raise ValueError(f'cannot discard referenced file-local function: {symbol.name}')
            make_undefined(data, offset)
    rename_sections(data, {index: '.rel.discard' if sections[index]['sh_type'] == 'SHT_REL' else '.discard' for index in drop})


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
    # 3.0b38 pads static initializer names (`__sinit_MediaTbl.cpp   `) with spaces; assembly spells them unpadded.
    padded = sorted({symbol.name for _, symbol in symbols(read_elf(data)) if symbol.name != symbol.name.rstrip(' ')})
    if padded:
        objcopy(args.output, [argument for name in padded for argument in ('--redefine-sym', f'{name}={name.rstrip(" ")}')])
        data = bytearray(args.output.read_bytes())
    arguments += [argument for name in local_symbols(data, assembly_references) for argument in ('--globalize-symbol', name)]
    objcopy(args.output, arguments)


if __name__ == '__main__':
    main()
