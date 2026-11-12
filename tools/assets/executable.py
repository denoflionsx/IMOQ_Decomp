"""Tables read from the retail executable, and the generated includes that replace them.

Unpacking reads each table by symbol from iso/SLUS_202.67, as the game's loaders do. Packing writes the
regenerated tables as includes under the override directory's include/, which `configure.py --override`
puts ahead of include/, so the executables are rebuilt to match the packed files.
"""
import struct

from elftools.elf.elffile import ELFFile

GCMN_BASE = 0x400800  # load address of DATA/GCMN.PRG


def read_address(elf, address, size):
    for segment in elf.iter_segments():
        start = segment['p_vaddr']
        if segment['p_type'] == 'PT_LOAD' and start <= address < start + segment['p_filesz']:
            return segment.data()[address - start:address - start + size]
    raise ValueError(f'{address:#x} is not in a loaded segment')


def symbol(elf, name):
    # Reuse the section's name index while extracting many tables from one executable.
    if not hasattr(elf, '_asset_symtab'):
        elf._asset_symtab = elf.get_section_by_name('.symtab')
    return elf._asset_symtab.get_symbol_by_name(name)[0]


def symbol_bytes(elf, name):
    entry = symbol(elf, name)
    return read_address(elf, entry['st_value'], entry['st_size'])


def string(elf, address, size=64):
    return read_address(elf, address, size).split(b'\0')[0].decode('latin1')


def objects(elf):
    """Every data symbol, in address order."""
    entries = [s for s in elf.get_section_by_name('.symtab').iter_symbols() if s['st_info']['type'] == 'STT_OBJECT']
    return sorted(entries, key=lambda s: s['st_value'])


def data_tables(elf_path):
    """DATA.BIN categories as filelib.cpp reads them: [(category, byte offset, [(name, offset, size, length)])]."""
    with open(elf_path, 'rb') as file:
        elf = ELFFile(file)
        paths = struct.unpack('<20I', symbol_bytes(elf, 'categoryPathTbl'))
        tables = struct.unpack('<20I', symbol_bytes(elf, 'categoryFDTbl'))
        offsets = struct.unpack('<20Q', symbol_bytes(elf, 'cateCDOfsTbl'))
        result = []
        for path, table, offset in zip(paths, tables, offsets):
            category = string(elf, path, 32).rsplit('\\', 1)[-1].removesuffix('.bin')
            if not category:
                continue  # category 19 opens loose files by name
            entries = []
            while True:
                name, ofs, size, length = struct.unpack('<32siii', read_address(elf, table + len(entries) * 0x2C, 0x2C))
                name = name.split(b'\0')[0].decode('ascii')
                if not name:
                    break
                entries.append((name, ofs, size, length))
            result.append((category, offset, entries))
        return result


def write_include(path, lines):
    """Write a generated include, leaving it untouched when nothing changed so dependent objects stay built."""
    text = '\n'.join(lines).rstrip() + '\n'
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text() != text:
        path.write_text(text)
