"""Reading the retail executable and overlays by symbol, and writing generated includes."""
import splice
import struct

from elftools.elf.elffile import ELFFile

OVERLAY_BASE = 0x400800  # every overlay (DATA/*.PRG) loads here


def cached(elf, key, build):
    """A value built once per ELF; extraction reads many tables from one executable."""
    cache = elf.__dict__.setdefault('_assets', {})
    if key not in cache:
        cache[key] = build()
    return cache[key]


def read_address(elf, address, size):
    segments = cached(elf, 'segments', lambda: [(s['p_vaddr'], s.data()) for s in elf.iter_segments() if s['p_type'] == 'PT_LOAD'])
    for start, data in segments:
        if start <= address < start + len(data):
            return data[address - start:address - start + size]
    raise ValueError(f'{address:#x} is not in a loaded segment')


def symbols(elf):
    """Every symbol, in table order."""
    return cached(elf, 'symbols', lambda: list(elf.get_section_by_name('.symtab').iter_symbols()))


def symbol(elf, name):
    by_name = cached(elf, 'by_name', lambda: {s.name: s for s in reversed(symbols(elf))})
    return by_name[name]


def symbol_bytes(elf, name):
    entry = symbol(elf, name)
    return read_address(elf, entry['st_value'], entry['st_size'])


class Memory:
    """Reads addresses from the executable, or from an overlay file (such as 'GCMN.PRG') under disc/DATA."""

    def __init__(self, elf, disc=None, overlay=None):
        self.elf = elf
        self.image = (disc / 'DATA' / overlay).read_bytes() if overlay else None

    def read(self, address, size):
        if self.image is None or not OVERLAY_BASE <= address < OVERLAY_BASE + len(self.image):
            return read_address(self.elf, address, size)
        return self.image[address - OVERLAY_BASE:address - OVERLAY_BASE + size]

    def symbol(self, name):
        entry = symbol(self.elf, name)
        return self.read(entry['st_value'], entry['st_size'])

    def string(self, address):
        return self.read(address, 512).split(b'\0')[0]


def string(elf, address, size=64):
    return read_address(elf, address, size).split(b'\0')[0].decode('latin1')


def objects(elf):
    """Every data symbol, in address order."""
    return cached(elf, 'objects', lambda: sorted((s for s in symbols(elf) if s['st_info']['type'] == 'STT_OBJECT'),
                                                 key=lambda s: s['st_value']))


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


def write_if_changed(path, data):
    """Write bytes, leaving the file untouched when nothing changed so whatever builds from it stays built."""
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def write_include(path, lines):
    """Merge regenerated tables into the files that define them (see splice.py)."""
    splice.write(path, '\n'.join(lines).rstrip() + '\n')
