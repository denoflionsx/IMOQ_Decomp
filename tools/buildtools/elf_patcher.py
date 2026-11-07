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


def restore_alignment(data, original):
    """mwccgap writes sh_addralign as though it were an exponent; restore the compiler's byte alignment."""
    elf = read_elf(data)
    compiled = read_elf(original)
    for index, section in enumerate(elf.iter_sections()):
        if index < compiled.num_sections() and compiled.get_section(index).name == '.rodata':
            if section.name != '.rodata':
                raise ValueError('mwccgap changed section indices; cannot preserve alignment')
            offset = elf['e_shoff'] + index * elf['e_shentsize']
            struct.pack_into('<I', data, offset + 32, compiled.get_section(index)['sh_addralign'])


def fix(data):
    """Adapt Metrowerks metadata for GNU tools in comparison copies."""
    elf = read_elf(data)
    for index, section in enumerate(elf.iter_sections()):
        if section['sh_type'] in ('SHT_MIPS_DEBUG', SHT_MWCATS):
            offset = elf['e_shoff'] + index * elf['e_shentsize']
            struct.pack_into('<I', data, offset + 4, 1)  # SHT_PROGBITS
    flags = (elf['e_flags'] & ~0xF000) | 0x2000  # O64 ABI
    struct.pack_into('<I', data, 0x24, flags)
    # MWCC binding 13 permits duplicate inline functions and vtables.
    for offset, symbol in symbols(elf):
        if symbol['st_info']['bind'] == 'STB_LOPROC':
            data[offset + 12] = (STB_GLOBAL << 4) | (data[offset + 12] & 0xF)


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


def bind_literals(data, literals):
    """Point fallback references at literals MWCC pooled with compiled code.

    A literal shared by compiled and assembly functions is emitted once, under a compiler-local
    name; the assembly names it by its retail label. Each label binds to the one compiled literal
    with the same bytes.
    """
    elf = read_elf(data)
    sections = list(elf.iter_sections())
    pooled = {}
    for _, symbol in symbols(elf):
        index = symbol['st_shndx']
        if symbol.name.startswith('@') and isinstance(index, int) and sections[index].name == '.rodata' and symbol['st_value'] == 0:
            pooled.setdefault(sections[index].data(), []).append(index)
    for offset, symbol in symbols(elf):
        if symbol['st_shndx'] != 'SHN_UNDEF' or symbol.name not in literals:
            continue
        matches = pooled.get(literals[symbol.name], [])
        if len(matches) != 1:
            continue
        struct.pack_into('<II', data, offset + 4, 0, len(literals[symbol.name]))  # value, size
        data[offset + 12] = (STB_GLOBAL << 4) | 1  # STT_OBJECT
        struct.pack_into('<H', data, offset + 14, matches[0])


def rename_sections(data, renamed):
    """Rewrite section names by index, appending a new section name table."""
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


def discard_unkept(data, keep):
    """Mark functions absent from retail, with their literals and catalog entries, for removal.

    The link runs without dead-stripping (see docs/decompilation.md), so unused inline copies are removed here.
    """
    elf = read_elf(data)
    sections = list(elf.iter_sections())
    functions = function_sections(elf)
    drop = {index for index, name in functions.items() if name not in keep}
    if not drop:
        return
    drop |= dropped_rodata(elf, functions, keep)
    for section in sections:
        if section['sh_type'] == 'SHT_REL' and sections[section['sh_info']].name == '.mwcats':
            symtab = elf.get_section(section['sh_link'])
            if {symtab.get_symbol(r['r_info_sym'])['st_shndx'] for r in section.iter_relocations()} & drop:
                drop.add(section['sh_info'])
    drop |= {index for index, section in enumerate(sections) if section['sh_type'] == 'SHT_REL' and section['sh_info'] in drop}
    # A discarded inline copy that kept code still calls resolves to the copy retail kept elsewhere.
    referenced = set()
    for section in sections:
        if section['sh_type'] == 'SHT_REL' and section['sh_info'] not in drop and sections[section['sh_info']].name not in ('.debug', '.line'):
            referenced |= {relocation['r_info_sym'] for relocation in section.iter_relocations()}
    for index, (offset, symbol) in enumerate(symbols(elf)):
        if index in referenced and symbol['st_shndx'] in drop and symbol['st_info']['bind'] != 'STB_LOCAL':
            struct.pack_into('<II', data, offset + 4, 0, 0)  # value, size
            data[offset + 12] = STB_GLOBAL << 4  # STT_NOTYPE
            struct.pack_into('<H', data, offset + 14, 0)  # SHN_UNDEF
    rename_sections(data, {index: '.rel.discard' if sections[index]['sh_type'] == 'SHT_REL' else '.discard' for index in drop})


def reorder_functions(data, order):
    """Move function sections, each with the sections MWCC emits after it, into the given order."""
    elf = read_elf(data)
    count = elf.num_sections()
    functions = {name: index for index, name in function_sections(elf).items()}
    wanted = [functions[name] for name in order if name in functions]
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
    # Unlisted functions in the span are inline copies absent from retail; they follow and are discarded later.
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


def multidef_names(data):
    return {symbol.name for _, symbol in symbols(read_elf(data))
            if symbol['st_info']['bind'] == 'STB_LOPROC' and symbol['st_shndx'] != 'SHN_UNDEF'}


def restore_multidef(data, names):
    """GNU objcopy demotes binding 13 to local; restore it."""
    for offset, symbol in symbols(read_elf(data)):
        if symbol.name in names and symbol['st_shndx'] != 'SHN_UNDEF' and symbol['st_info']['type'] != 'STT_SECTION':
            data[offset + 12] = (STB_MULTIDEF << 4) | (data[offset + 12] & 0xF)


def objcopy(path, arguments):
    """Run GNU objcopy without losing Metrowerks duplicate-definition bindings."""
    names = multidef_names(path.read_bytes())
    subprocess.run([CROSS + 'objcopy', *arguments, str(path)], check=True)
    if names:
        data = bytearray(path.read_bytes())
        restore_multidef(data, names)
        path.write_bytes(data)


def rename_symbols(path, names):
    if names:
        with tempfile.NamedTemporaryFile('w') as file:
            file.writelines(f'{old} {new}\n' for old, new in sorted(names.items()))
            file.flush()
            objcopy(path, [f'--redefine-syms={file.name}'])


def read_symbol_names(tables):
    names = {}
    for table in tables:
        for line in table.read_text().splitlines():
            safe, real = line.split('\t')
            names.setdefault(safe, real)
    return names


def restore_names(path, names):
    """Undo assembler-safe spelling for stock objdiff; preserve ambiguous locals."""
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
    parser.add_argument('--keep-funcs', type=Path, required=True)
    parser.add_argument('--order', type=Path, help='function order for units the layout places out of compiler order')
    parser.add_argument('--literals', type=Path, help='retail bytes of rodata labels that assembly fallbacks reference')
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    # The source is native MWCC output; the link copy keeps Metrowerks section types and bindings for MWLD.
    data = bytearray(args.source.read_bytes())
    align_literals(data, 8)
    if args.order:
        reorder_functions(data, args.order.read_text().split())
    if args.literals:
        bind_literals(data, {name: bytes.fromhex(value) for name, value in
                             (line.split() for line in args.literals.read_text().splitlines() if line.strip())})
    gone = extern_sections(data, args.extern_section)
    discard_unkept(data, set(args.keep_funcs.read_text().split()))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(data)
    # The static initializer table and debug information remain outside the linked objects.
    arguments = []
    for section in [*gone, '.discard', '.ctor', '.debug', '.line']:
        arguments += ['--remove-section', section, '--remove-section', '.rel' + section]
    keep = set(args.keep_local_names.read_text().splitlines())
    only = set(args.globalize_names.read_text().splitlines())
    names = local_symbols(data, keep, only)
    with tempfile.NamedTemporaryFile('w') as file:
        if names:
            file.write('\n'.join(names) + '\n')
            file.flush()
            arguments.append(f'--globalize-symbols={file.name}')
        objcopy(args.output, arguments)


if __name__ == '__main__':
    main()
