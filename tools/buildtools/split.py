#!/usr/bin/env python3
"""Cut the unstripped retail program into one relocatable object per unit, following config/split.tsv."""
import argparse
import struct
from bisect import bisect_right
from collections import defaultdict, namedtuple
from pathlib import Path

Piece = namedtuple('Piece', 'target section unit start end align')
Symbol = namedtuple('Symbol', 'name value size kind bind other section')

R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_DVP = 2, 4, 5, 6, 7, 123
STB_LOCAL, STB_GLOBAL = 0, 1
STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_SECTION = 0, 1, 2, 3
SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_NOBITS, SHT_REL = 1, 2, 3, 8, 9
SHF_WRITE, SHF_ALLOC, SHF_EXECINSTR = 1, 2, 4
EM_MIPS, EF_R5900 = 8, 0x20924001
SECTION_FLAGS = {'.text': SHF_ALLOC | SHF_EXECINSTR, '.init': SHF_ALLOC | SHF_EXECINSTR, '.vutext': SHF_ALLOC | SHF_EXECINSTR,
                 '.rodata': SHF_ALLOC}
NOBITS = ('.bss', '.sbss')
COMPILER_MARKS = ('gcc2_compiled.', '__gnu_compiled_c')


def read_split(path):
    rows = [line.split('\t') for line in Path(path).read_text().splitlines() if line and not line.startswith('#')]
    return [Piece(target, section, unit, int(start, 0), int(end, 0), int(align)) for target, section, unit, start, end, align in rows]


class Program:
    """Symbols, relocations and images of the retail ELF and its overlay files."""

    def __init__(self, directory, main, symbols=None):
        if symbols:
            self.read_stripped(directory, main, symbols)
            return
        blob = Path(directory, main).read_bytes()
        table, = struct.unpack_from('<I', blob, 0x20)
        count, names = struct.unpack_from('<HH', blob, 0x30)
        headers = [struct.unpack_from('<10I', blob, table + 40 * i) for i in range(count)]

        def string(section, offset):
            start = headers[section][4] + offset
            return blob[start:blob.index(b'\0', start)].decode('latin1')

        self.images, self.targets = {}, {}
        for index, header in enumerate(headers):
            name = string(names, header[0])
            if header[1] != SHT_PROGBITS:
                continue
            if name == 'main':
                self.images['main'] = (header[3], blob[header[4]:header[4] + header[5]])
                self.targets[index] = 'main'
            elif name.endswith('.prg'):
                target = name.removesuffix('.prg')
                self.images[target] = (header[3], Path(directory, f'{target.upper()}.PRG').read_bytes())
                self.targets[index] = target
        symtab = next(header for header in headers if header[1] == SHT_SYMTAB)
        self.symbols = []
        for offset in range(symtab[4], symtab[4] + symtab[5], 16):
            name, value, size, info, other, section = struct.unpack_from('<IIIBBH', blob, offset)
            self.symbols.append(Symbol(string(symtab[6], name), value, size, info & 15, info >> 4, other, self.targets.get(section)))
        self.relocations = defaultdict(list)
        for header in headers:
            if header[1] == SHT_REL and header[7] in self.targets:
                for offset in range(header[4], header[4] + header[5], 8):
                    address, info = struct.unpack_from('<II', blob, offset)
                    self.relocations[self.targets[header[7]]].append((address, info & 0xff, info >> 8))
        self.gp = next(symbol.value for symbol in self.symbols if symbol.name == '_gp')

    def read_stripped(self, directory, main, symbols):
        """A stripped program keeps its addresses: the pieces carry no relocations, and their names come from a list."""
        blob = Path(directory, main).read_bytes()
        table, = struct.unpack_from('<I', blob, 0x1c)
        _, offset, base, _, size = struct.unpack_from('<5I', blob, table)
        self.images = {'main': (base, blob[offset:offset + size])}
        for path in sorted(Path(directory).glob('*.PRG')):
            data = path.read_bytes()
            self.images[path.stem.lower()] = (struct.unpack_from('<I', data, 8)[0], data)
        rows = [line.split('\t') for line in Path(symbols).read_text().splitlines() if line and not line.startswith('#')]
        self.symbols = [Symbol(name, int(address, 0), int(size), int(kind), int(bind), 0, target)
                        for target, address, name, size, kind, bind in rows]
        self.relocations, self.gp = defaultdict(list), None


class Splitter:
    def __init__(self, program, pieces):
        self.program = program
        self.by_target = defaultdict(list)
        self.by_unit = defaultdict(list)
        for piece in pieces:
            self.by_target[piece.target].append(piece)
            self.by_unit[piece.unit].append(piece)
        self.starts = {}
        for target, entries in self.by_target.items():
            entries.sort(key=lambda piece: piece.start)
            self.starts[target] = [piece.start for piece in entries]
        self.home = [self.piece_at(symbol.section, symbol.value, symbol.size) if symbol.section else None for symbol in program.symbols]
        self.crossing = {}

    def piece_at(self, target, address, size=0):
        index = bisect_right(self.starts[target], address) - 1
        if index < 0:
            return None
        piece = self.by_target[target][index]
        # A label may sit on the end of its section; anything beyond that belongs to the linker.
        return piece if address < piece.end or (address == piece.end and not size) else None

    def build(self, unit, pieces):
        """One ELF object: a section per piece, the symbols inside them, and the relocations they need."""
        index_of = {piece: number for number, piece in enumerate(pieces, 1)}
        symbols = {}
        for number, symbol in enumerate(self.program.symbols):
            piece = self.home[number]
            if piece in index_of and symbol.kind != STT_SECTION and symbol.name not in COMPILER_MARKS:
                symbols[number] = (symbol.name, symbol.value - piece.start, symbol.size, symbol.kind,
                                   symbol.bind, symbol.other, index_of[piece])
        bodies, relocations = [], []
        for piece in pieces:
            base, image = self.program.images[piece.target]
            body = bytearray(image[piece.start - base:piece.end - base])
            entries = []
            if piece.section not in NOBITS:
                entries = self.relocate(piece, body, symbols, index_of)
            bodies.append(bytes(body))
            relocations.append(entries)
        return write_object(pieces, bodies, relocations, symbols)

    def relocate(self, piece, body, symbols, index_of):
        """Turn linked values back into addends. Table order matters: it keeps each HI16 next to its LO16."""
        entries, high = [], []
        base = piece.start
        for address, kind, number in self.program.relocations[piece.target]:
            if not piece.start <= address < piece.end or kind == R_MIPS_DVP:
                continue
            symbol, offset = self.program.symbols[number], address - base
            if symbol.section is None and not symbol.value:
                continue  # VU microprogram label: retail kept the name but not the value, so its uses stay constants
            home = self.home[number]
            if number not in symbols:
                if home in index_of:
                    symbols[number] = (f'$section_{symbol.value:x}', symbol.value - home.start, 0, STT_NOTYPE, STB_LOCAL, 0, index_of[home])
                else:
                    if symbol.bind == STB_LOCAL:
                        self.crossing[number] = (piece, symbol, home)
                    symbols[number] = (symbol.name, 0, 0, STT_NOTYPE, STB_GLOBAL, 0, 0)
            word, = struct.unpack_from('<I', body, offset)
            if kind == R_MIPS_32:
                word = word - symbol.value & 0xffffffff
            elif kind == R_MIPS_26:
                word = word & 0xfc000000 | ((word & 0x3ffffff) - (symbol.value >> 2) & 0x3ffffff)
            elif kind == R_MIPS_HI16:
                high.append((offset, number))
            elif kind == R_MIPS_LO16:
                low = (word & 0xffff ^ 0x8000) - 0x8000
                matching = [entry for entry in high if entry[1] == number]
                addend = None
                for upper, _ in matching:
                    top, = struct.unpack_from('<I', body, upper)
                    addend = (top << 16) + low - symbol.value
                    addend = (addend + 0x80000000 & 0xffffffff) - 0x80000000
                    struct.pack_into('<I', body, upper, top & 0xffff0000 | (addend + 0x8000 >> 16 & 0xffff))
                if matching:
                    high = [entry for entry in high if entry[1] != number]
                word = word & 0xffff0000 | (low - symbol.value & 0xffff)
            elif kind == R_MIPS_GPREL16:
                value = (word & 0xffff ^ 0x8000) - 0x8000
                word = word & 0xffff0000 | (value + self.program.gp - symbol.value & 0xffff)
            else:
                raise ValueError(f'{piece.unit}: relocation type {kind} at {address:#x}')
            struct.pack_into('<I', body, offset, word)
            entries.append((offset, kind, number))
        if high:
            raise ValueError(f'{piece.unit}: unpaired HI16 at {[hex(base + offset) for offset, _ in high[:4]]}')
        return entries


def names_by_unit(pieces, program):
    """The global names that each unit defines in the retail program."""
    splitter, names = Splitter(program, pieces), defaultdict(list)
    for symbol, piece in zip(program.symbols, splitter.home):
        if piece and symbol.bind != STB_LOCAL:
            names[piece.unit].append(symbol.name)
    return dict(names)


def write_object(pieces, bodies, relocations, symbols):
    order = sorted(symbols, key=lambda number: symbols[number][4] != STB_LOCAL)
    position = {number: index for index, number in enumerate(order, 1)}
    strings, offsets = bytearray(b'\0'), {}
    table = bytearray(16)
    for number in order:
        name, value, size, kind, bind, other, section = symbols[number]
        if name not in offsets:
            offsets[name] = len(strings)
            strings += name.encode('latin1') + b'\0'
        table += struct.pack('<IIIBBH', offsets[name], value, size, bind << 4 | kind, other, section)
    local = 1 + sum(symbols[number][4] == STB_LOCAL for number in order)
    sections = [('', 0, 0, b'', 0, 0, 0, 0, 0)]
    for piece, body in zip(pieces, bodies):
        nobits = piece.section in NOBITS
        sections.append((piece.section, SHT_NOBITS if nobits else SHT_PROGBITS, SECTION_FLAGS.get(piece.section, SHF_WRITE | SHF_ALLOC),
                         body, 0, 0, piece.align, 0, piece.end - piece.start))
    symtab = len(sections) + sum(bool(entries) for entries in relocations)
    for index, (piece, entries) in enumerate(zip(pieces, relocations), 1):
        if entries:
            body = b''.join(struct.pack('<II', offset, position[number] << 8 | kind) for offset, kind, number in entries)
            sections.append(('.rel' + piece.section, SHT_REL, 0, body, symtab, index, 4, 8, len(body)))
    sections.append(('.symtab', SHT_SYMTAB, 0, bytes(table), symtab + 1, local, 4, 16, len(table)))
    sections.append(('.strtab', SHT_STRTAB, 0, bytes(strings), 0, 0, 1, 0, len(strings)))
    names, name_offsets = bytearray(b'\0'), []
    for section in (*sections, ('.shstrtab',)):
        name_offsets.append(len(names) if section[0] else 0)
        names += section[0].encode() + b'\0' if section[0] else b''
    sections.append(('.shstrtab', SHT_STRTAB, 0, bytes(names), 0, 0, 1, 0, len(names)))
    data, headers = bytearray(52), b''
    for name, (_, kind, flags, body, link, info, align, entry, size) in zip(name_offsets, sections):
        data += bytes(-len(data) % 16)
        headers += struct.pack('<10I', name, kind, flags, 0, len(data) if kind else 0, size, link, info, align, entry)
        data += body
    data += bytes(-len(data) % 4)
    data[:52] = struct.pack('<16sHHIIIIIHHHHHH', b'\x7fELF\x01\x01\x01', 1, EM_MIPS, 1, 0, 0, len(data), EF_R5900, 52, 0, 0, 40,
                            len(sections), len(sections) - 1)
    return bytes(data + headers)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--split', default='config/split.tsv')
    parser.add_argument('--symbols', help='names for a stripped program: target, address, name, size, type, binding')
    parser.add_argument('--out', type=Path, default=Path('build/split'))
    parser.add_argument('--stamp', type=Path, help='file to touch once every object is written')
    parser.add_argument('directory')
    parser.add_argument('main')
    args = parser.parse_args()
    splitter = Splitter(Program(args.directory, args.main, args.symbols), read_split(args.split))
    for unit, pieces in splitter.by_unit.items():
        path = args.out / f'{unit}.o'
        path.parent.mkdir(parents=True, exist_ok=True)
        data = splitter.build(unit, pieces)
        if not path.exists() or path.read_bytes() != data:
            path.write_bytes(data)
    if splitter.crossing:
        parser.exit(1, ''.join(f'{piece.unit}{piece.section} uses local {symbol.name} of {home and home.unit} at {symbol.value:#x}\n'
                               for piece, symbol, home in splitter.crossing.values()))
    if args.stamp:
        args.stamp.touch()
    print(f'Wrote {len(splitter.by_unit)} objects.')


if __name__ == '__main__':
    main()
