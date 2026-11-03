#!/usr/bin/env python3
"""Write C++ initializers for a data table straight from the game's bytes.

For table files (DESKTOP's htmltbl, wavetbl, ...): every string literal is
emitted with its exact bytes (sizes from the symbol table, so embedded NULs
survive), and a pointer to another variable of the file becomes its name.

    gen_table.py <target> <variable> <type> [<count>]

<type> is a struct spec: comma-separated fields, each `int`, `short`, `char`,
`str` (a char* to a literal) or `ptr` (a pointer to a variable), e.g.
    gen_table.py desktop HtmlTbl int,int,str,str,str,ptr,int 70
Prints the rows. Variables and their addresses come from the game's symbols.
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(__file__))
from elf_symbols import symbols

IMAGES = {'main': ('orig/main.bin', 0x100000), 'gcmn': ('orig/GCMN.PRG', 0x400800),
          'demo': ('orig/DEMO.PRG', 0x400800), 'desktop': ('orig/DESKTOP.PRG', 0x400800),
          'toppage': ('orig/TOPPAGE.PRG', 0x400800)}
SIZE = {'int': 4, 'short': 2, 'char': 1, 'str': 4, 'ptr': 4}


class Image:
    def __init__(self, target):
        path, self.base = IMAGES[target]
        self.d = open(path, 'rb').read()
        sec = 'main' if target == 'main' else target + '.prg'
        syms = [s for s in symbols('orig/SLUS_202.67') if s['sec'] == sec and s['name']]
        self.lit = {s['addr']: s['size'] for s in syms if s['name'].startswith('@')}
        self.var = {s['addr']: s['name'] for s in syms
                    if s['type'] == 'object' and not s['name'].startswith('@')}
        self.by_name = {v: a for a, v in self.var.items()}

    def u32(self, a):
        return struct.unpack_from('<I', self.d, a - self.base)[0]

    def s16(self, a):
        return struct.unpack_from('<h', self.d, a - self.base)[0]

    def literal(self, a):
        if a == 0:
            return '0'
        if a not in self.lit:
            sys.exit(f'0x{a:08X} is not a string literal')
        raw = self.d[a - self.base:a - self.base + self.lit[a] - 1]
        return c_string(raw)

    def pointer(self, a):
        if a == 0:
            return '0'
        if a in self.var:
            return self.var[a]
        sys.exit(f'0x{a:08X} is not a known variable')


def c_string(raw):
    bs = chr(92)
    out = ''
    for k, c in enumerate(raw):
        if c == 0:
            nxt = raw[k + 1] if k + 1 < len(raw) else None
            out += bs + ('000' if nxt is not None and 0x30 <= nxt <= 0x37 else '0')
        elif c == 0x22:
            out += bs + '"'
        elif c == 0x5c:
            out += bs + bs
        elif c == 0x0a:
            out += bs + 'n'
        elif 0x20 <= c < 0x7f:
            out += chr(c)
        else:
            out += bs + f'x{c:02X}'
            # a following hex digit would continue the escape
            if k + 1 < len(raw) and chr(raw[k + 1]) in '0123456789abcdefABCDEF':
                out += '" "'
    return '"' + out + '"'


def rows(img, addr, spec, count):
    fields = spec.split(',')
    size = sum(SIZE[f] for f in fields)
    out = []
    for i in range(count):
        a = addr + i * size
        vals = []
        for f in fields:
            if f == 'int':
                v = img.u32(a)
                vals.append(str(v - (1 << 32) if v >= 1 << 31 else v))
            elif f == 'short':
                vals.append(str(img.s16(a)))
            elif f == 'char':
                vals.append(str(img.d[a - img.base]))
            elif f == 'str':
                vals.append(img.literal(img.u32(a)))
            elif f == 'ptr':
                vals.append(img.pointer(img.u32(a)))
            a += SIZE[f]
        out.append('{ ' + ', '.join(vals) + ' },')
    return out


def main():
    target, var, spec = sys.argv[1:4]
    count = int(sys.argv[4]) if len(sys.argv) > 4 else 1
    img = Image(target)
    if var not in img.by_name:
        sys.exit(f'no variable {var} in {target}')
    print('\n'.join(rows(img, img.by_name[var], spec, count)))


if __name__ == '__main__':
    main()
