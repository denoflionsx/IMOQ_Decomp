#!/usr/bin/env python3
"""Adapt Metrowerks ELF metadata; prepare link objects."""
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
SHT_MWCATS = 0xCA2A82C2
STB_GLOBAL = 1
STB_MULTIDEF = 13  # MWCC binding for duplicate inline functions and vtables


def read_elf(data):
    if data[:6] != b'\x7fELF\x01\x01':
        raise ValueError('expected a 32-bit little-endian ELF')
    return ELFFile(BytesIO(data))


def symbols(elf):
    for section in elf.iter_sections():
        if section['sh_type'] == 'SHT_SYMTAB':
            for index, symbol in enumerate(section.iter_symbols()):
                yield section['sh_offset'] + index * section['sh_entsize'], symbol


def restore_alignment(data, original, assembly):
    """Restore alignment of compiler literals and imported assembly data."""
    elf = read_elf(data)
    compiled = read_elf(original)
    for index, section in enumerate(elf.iter_sections()):
        if index < compiled.num_sections() and compiled.get_section(index).name == '.rodata':
            if section.name != '.rodata':
                raise ValueError('mwccgap changed section indices; cannot preserve alignment')
            offset = elf['e_shoff'] + index * elf['e_shentsize']
            struct.pack_into('<I', data, offset + 32, compiled.get_section(index)['sh_addralign'])
    for _, symbol in symbols(elf):
        index = symbol['st_shndx']
        if symbol.name in assembly and isinstance(index, int) and elf.get_section(index).name == '.rodata':
            offset = elf['e_shoff'] + index * elf['e_shentsize']
            struct.pack_into('<I', data, offset + 32, assembly[symbol.name])


def fix(data):
    """Adapt Metrowerks metadata for GNU tools."""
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
    """Apply retail literal alignment to the link copy."""
    elf = read_elf(data)
    literals = {symbol['st_shndx'] for _, symbol in symbols(elf) if symbol.name.startswith('@')}
    for index, section in enumerate(elf.iter_sections()):
        if index in literals and section.name == '.rodata':
            if section['sh_size'] < minimum and section['sh_addralign'] < minimum:
                offset = elf['e_shoff'] + index * elf['e_shentsize']
                struct.pack_into('<I', data, offset + 32, minimum)


def align_small_data(data, minimum):
    """Apply retail small-data alignment to the link copy."""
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
        if kind in ('STT_FUNC', 'STT_OBJECT') and name in assembly_references and not name.startswith('@'):
            names.append(name)
    return names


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
        struct.pack_into('<II', data, offset + 4, 0, len(value))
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
    """Rename sections by index with a new name table."""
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
        if not isinstance(index, int) or symbol['st_info']['type'] == 'STT_SECTION' or sections[index].name not in ('.data', '.sdata', '.bss', '.sbss'):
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
    """A variable whose storage the link drops retains its declaration at address zero."""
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
    # Objcopy clears sh_link on this vendor section. Its relocated function identifies the owner.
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


def objcopy(path, arguments, renames=None, multidefs=()):
    """Run objcopy, keeping Metrowerks duplicate-definition bindings."""
    elf = read_elf(path.read_bytes())
    names = {symbol.name for _, symbol in symbols(elf)
             if symbol['st_shndx'] != 'SHN_UNDEF'
             and (symbol['st_info']['bind'] == 'STB_LOPROC' or symbol.name in multidefs)}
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


def read_symbol_names(tables):
    names = {}
    for table in tables:
        for line in table.read_text().splitlines():
            safe, real = line.split('\t')
            names.setdefault(safe, real)
    return names


def bind_local_data_names(data, names):
    """Bind a fallback's assembler-safe name to the local definition."""
    elf = read_elf(data)
    entries = list(symbols(elf))
    definitions = {}
    for offset, symbol in entries:
        index = symbol['st_shndx']
        if not isinstance(index, int) or symbol['st_info']['bind'] != 'STB_LOCAL':
            continue
        kind, section = symbol['st_info']['type'], elf.get_section(index).name
        if (kind == 'STT_OBJECT' and section in {'.data', '.sdata', '.bss', '.sbss'}) or (kind == 'STT_FUNC' and section == '.text'):
            definitions.setdefault(symbol.name, []).append(offset)
    aliases = {}
    for offset, symbol in entries:
        real = names.get(symbol.name)
        if (symbol['st_shndx'] == 'SHN_UNDEF' and real in definitions
                and re.fullmatch(re.escape(real) + r'_[0-9A-Fa-f]{6,8}', symbol.name)):
            aliases.setdefault(real, []).append(offset)
    for real, offsets in aliases.items():
        if len(offsets) != 1 or len(definitions[real]) != 1:
            raise ValueError(f'ambiguous local name: {real}')
        definition = definitions[real][0]
        # Objcopy localizes the alias below.
        data[offsets[0] + 4:offsets[0] + 16] = data[definition + 4:definition + 16]
        data[offsets[0] + 12] = (STB_GLOBAL << 4) | 1
    bound = {offsets[0] for offsets in aliases.values()}
    return {symbol.name for offset, symbol in entries if offset in bound}


def restore_names(path, names):
    """Restore real names for objdiff; keep ambiguous locals."""
    present = {symbol.name for _, symbol in symbols(read_elf(path.read_bytes()))}
    pairs = {safe: names[safe] for safe in present if safe in names and ' ' not in names[safe]}
    counts = Counter(pairs.values())
    pairs = {safe: real for safe, real in pairs.items() if counts[real] == 1 and real not in present}
    rename_symbols(path, pairs)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--globalize-names', type=Path, required=True)
    parser.add_argument('--keep-local-names', type=Path, required=True)
    parser.add_argument('--extern-section', action='append', default=[])
    parser.add_argument('--keep-symbols', type=Path, required=True)
    parser.add_argument('--order', type=Path, help='function order for units the layout places out of compiler order')
    parser.add_argument('--keep-ctors', action='store_true', help='retain the initializer pointer table explicitly selected by the layout')
    parser.add_argument('--strip-sbss', action='store_true', help="discard small-bss definitions that retail's copy of the unit does not name")
    parser.add_argument('--strip-data', type=Path, help="discard unreferenced data that is file-local or absent from this list of retail's data symbols")
    parser.add_argument('--literals', type=Path, help='retail values of shared fallback literals')
    parser.add_argument('--data-literals', type=Path, help="retail values of literals in the unit's assembly-owned rodata")
    parser.add_argument('--text-align', type=int, help='retail text alignment that the assembled source does not record')
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    data = bytearray(args.source.read_bytes())
    align_literals(data, 8)
    align_small_data(data, 4)
    if args.order:
        reorder_functions(data, args.order.read_text().split())
    data_literals = {}
    if args.data_literals:
        data_literals = {name: bytes.fromhex(value) for name, value in
                         (line.split() for line in args.data_literals.read_text().splitlines())}
    keep_local = set(args.keep_local_names.read_text().splitlines())
    assembly_references = set(args.globalize_names.read_text().splitlines()) - keep_local
    # Discard first, so only used literals need a binding.
    retail_data = set(args.strip_data.read_text().splitlines()) if args.strip_data else None
    discard_unkept(data, set(args.keep_symbols.read_text().split()), args.keep_ctors, args.strip_sbss,
                   retail_data, assembly_references, frozenset(args.extern_section))
    gone, bound_data = extern_sections(data, args.extern_section, data_literals)
    literals = {}
    if args.literals:
        literals = {name: bytes.fromhex(value) for name, value in
                    (line.split() for line in args.literals.read_text().splitlines())}
    bound = bind_literals(data, literals) if literals else set()
    bound |= bind_placeholders(data)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    arguments = [argument for name in sorted(bound) for argument in ('--localize-symbol', name)]
    arguments += [argument for local, retail in sorted(bound_data.items()) for argument in ('--redefine-sym', f'{local}={retail}')]
    if args.text_align:
        arguments += ['--set-section-alignment', f'.text={args.text_align}']
    # GCC labels even an empty .text (gcc2_compiled.); the linker cannot place an empty section.
    text = read_elf(data).get_section_by_name('.text')
    empty = ['.text'] if text is not None and text['sh_size'] == 0 else []
    removed = [*gone, *empty, '.discard', *([] if args.keep_ctors else ['.ctor']), '.mdebug', '.mdebug.eabi64']
    discard_debug_references(data, removed)
    args.output.write_bytes(data)
    for section in removed:
        arguments += ['--remove-section', section, '--remove-section', '.rel' + section]
    arguments += [argument for name in local_symbols(data, assembly_references) for argument in ('--globalize-symbol', name)]
    objcopy(args.output, arguments)


if __name__ == '__main__':
    main()
