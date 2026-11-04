#!/usr/bin/env python3
"""Put a function's original code into a compiled object, in place of its C attempt.

A function kept as assembly (INCLUDE_ASM) normally links from its own assembled
object. That doesn't work when it owns compiler literals or a jump table: they
are `@N` sections of the C file's .rodata, which the compiler only emits along
with the function's C body. So for a function written as

    #ifdef NON_MATCHING
    ...C body...
    #else
    INCLUDE_ASM(...)
    #endif

the linked object is built with the C body, and this tool then replaces that
function's .text section (MWCC gives every function its own) with the original
code:

- The section's bytes become the assembled original's, and its relocations are
  rebuilt from the original's. Each reference to one of the game's literals
  (`litN_ADDR` in the split assembly) goes to the C object's matching `@N`. The
  game numbers its literals differently, so they are paired in order of first
  use in the function, and each pair must have the same size.
- Each jump table the function owns (a literal whose relocations point at the
  function) gets the game's case offsets, read from the split data.

Usage: graft.py <in.o> <out.o> (--func NAME FUNC.s FUNC.s.o)... --data UNIT_DATA.s...
"""
import re, struct, sys

SHT_SYMTAB, SHT_STRTAB, SHT_REL = 2, 3, 9
R_MIPS_32 = 2
R_MIPS_PC16 = 10
LIT = re.compile(r'\blit(\d+)_([0-9A-F]+)\b')


class Elf:
    def __init__(self, data):
        self.d = bytearray(data)
        d = self.d
        assert d[:4] == b'\x7fELF' and d[4] == 1 and d[5] == 1, 'expected a 32-bit little-endian ELF'
        self.shoff, = struct.unpack_from('<I', d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from('<HHH', d, 0x2e)
        self.sh = [list(struct.unpack_from('<10I', d, self.shoff + i * self.shentsize)) for i in range(self.shnum)]
        self.symtab = next(i for i, s in enumerate(self.sh) if s[1] == SHT_SYMTAB)

    def secname(self, i):
        strs = self.sh[self.shstrndx][4]
        o = strs + self.sh[i][0]
        return self.d[o:self.d.index(b'\0', o)].decode('latin1')

    def data(self, i):
        s = self.sh[i]
        return bytes(self.d[s[4]:s[4] + s[5]])

    def syms(self):
        s = self.sh[self.symtab]
        strtab = self.sh[s[6]][4]
        out = []
        for j in range(s[5] // 16):
            no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', self.d, s[4] + j * 16)
            name = self.d[strtab + no:self.d.index(b'\0', strtab + no)].decode('latin1')
            out.append((name, val, size, info, other, shndx))
        return out

    def rels(self, i):
        """Relocations of section i: [(offset, type, sym)], and the REL section index."""
        for k, s in enumerate(self.sh):
            if s[1] == SHT_REL and s[7] == i:
                raw = self.data(k)
                return [(o, info & 0xff, info >> 8) for o, info in struct.iter_unpack('<II', raw)], k
        return [], None

    def replace(self, i, data):
        """Give section i new contents, appended to the file."""
        while len(self.d) % 16:
            self.d.append(0)
        self.sh[i][4], self.sh[i][5] = len(self.d), len(data)
        self.d += data

    def add_undef(self, name):
        """Append an undefined global symbol; returns its index."""
        st = self.sh[self.symtab]
        strsec = st[6]
        strtab = bytearray(self.data(strsec))
        no = len(strtab)
        strtab += name.encode('latin1') + b'\0'
        self.replace(strsec, bytes(strtab))
        syms = bytearray(self.data(self.symtab))
        syms += struct.pack('<IIIBBH', no, 0, 0, (1 << 4) | 0, 0, 0)
        self.replace(self.symtab, bytes(syms))
        return len(syms) // 16 - 1

    def save(self, path):
        for i, s in enumerate(self.sh):
            struct.pack_into('<10I', self.d, self.shoff + i * self.shentsize, *s)
        open(path, 'wb').write(self.d)


def game_tables(paths):
    """From split data assembly: label -> its words (jump table entries are
    absolute code addresses), and label -> size up to the next label."""
    words, start, order, nbytes = {}, {}, [], {}
    for p in paths:
        cur = None
        for line in open(p, encoding='utf-8'):
            m = re.match(r'\s*dlabel (\S+)', line)
            if m:
                cur = m.group(1)
                words[cur] = []
                order.append(cur)
                continue
            m = re.match(r'\s*/\* \w+ ([0-9A-F]{8})(?: ([0-9A-F]+))? \*/', line)
            if m and cur:
                start.setdefault(cur, int(m.group(1), 16))
                if m.group(2):
                    b = bytes.fromhex(m.group(2))
                    words[cur] += [b[k:k + 4] for k in range(0, len(b), 4)]
                    nbytes[cur] = nbytes.get(cur, 0) + len(b)
                continue
            m = re.match(r'\s*/\* ([0-9A-F]+) \*/\s*$', line)  # a string's bytes
            if m and cur:
                nbytes[cur] = nbytes.get(cur, 0) + len(m.group(1)) // 2
        if cur is not None and cur in start:
            # the last label runs to the end of its bytes
            start.setdefault(cur + '#end', start[cur] + nbytes.get(cur, 0))
    sizes = {}
    labels = sorted((a, n) for n, a in start.items() if not n.endswith('#end'))
    ends = {n[:-4]: a for n, a in start.items() if n.endswith('#end')}
    for k, (a, n) in enumerate(labels):
        nxt = labels[k + 1][0] if k + 1 < len(labels) else ends.get(n, a)
        sizes[n] = nxt - a
    return words, sizes


def first_lits(asm_path):
    """The game literals a function's split assembly uses, in order of first use,
    and the function's address."""
    seen, vram = [], None
    for line in open(asm_path, encoding='utf-8'):
        m = re.match(r'\s*/\* \w+ ([0-9A-F]{8}) [0-9A-F]{8} \*/', line)
        if m and vram is None:
            vram = int(m.group(1), 16)
        for lm in LIT.finditer(line.split('*/', 1)[-1]):
            n = lm.group(0)
            if n not in seen:
                seen.append(n)
    return seen, vram


def graft(e, func, asm_path, asmobj_path, tables):
    syms = e.syms()
    fidx = next((j for j, s in enumerate(syms) if s[0] == func and s[3] & 0xf == 2), None)
    if fidx is None:
        sys.exit(f'graft: {func} is not defined in the object')
    sec = syms[fidx][5]
    # Our literals, in order of first use by the C body.
    crels, crel_sec = e.rels(sec)
    ours = []
    for off, typ, si in sorted(crels):
        n = syms[si][0]
        if n.startswith('@') and n not in ours:
            ours.append(n)
    game, vram = first_lits(asm_path)
    if len(game) != len(ours):
        sys.exit(f'graft: {func}: the game uses {len(game)} literals {game}, the C body {len(ours)} {ours}')
    pair = {}
    for g, o in zip(game, ours):
        gsize = tables[1].get(g, 0)
        osec = syms[next(j for j, s in enumerate(syms) if s[0] == o)][5]
        osize = e.sh[osec][5]
        # the split data includes the padding up to the next literal
        if not (osize <= gsize < osize + 16):
            sys.exit(f'graft: {func}: game {g} ({gsize} bytes with padding) and our {o} ({osize}) differ')
        pair['@' + LIT.match(g).group(1)] = o
    # The original code and its relocations.
    a = Elf(open(asmobj_path, 'rb').read())
    atext = next(i for i in range(a.shnum) if a.secname(i) == '.text')
    asyms = a.syms()
    arels, _ = a.rels(atext)
    code = a.data(atext)
    byname = {}
    for j, s in enumerate(syms):
        if s[0] and s[3] & 0xf != 3:  # not section symbols
            byname.setdefault(s[0], j)
    new = bytearray()
    code = bytearray(code)
    for off, typ, si in arels:
        if asyms[si][5] == atext and typ == R_MIPS_PC16:
            # a branch to one of the function's own (global) jump labels
            ins, = struct.unpack_from('<I', code, off)
            imm = ((asyms[si][1] - (off + 4)) >> 2) & 0xFFFF
            struct.pack_into('<I', code, off, (ins & 0xFFFF0000) | imm)
            continue
        if asyms[si][5] == atext:
            sys.exit(f'graft: {func}: relocation type {typ} against its own label {asyms[si][0]}')
        n = asyms[si][0]
        n = pair.get(n, n)
        if n.startswith('@') and n not in byname:
            sys.exit(f'graft: {func}: no literal for {asyms[si][0]}')
        if n not in byname:
            byname[n] = e.add_undef(n)
        new += struct.pack('<II', off, (byname[n] << 8) | typ)
    e.replace(sec, bytes(code))
    if crel_sec is None:
        sys.exit(f'graft: {func}: the C body has no relocations to replace')
    e.replace(crel_sec, bytes(new))
    # Jump tables: our literals relocated against this function get the game's offsets.
    for g, o in zip(game, ours):
        osec = syms[next(j for j, s in enumerate(syms) if s[0] == o)][5]
        trels, _ = e.rels(osec)
        if not trels or not all(syms[si][0] == func and typ == R_MIPS_32 for _, typ, si in trels):
            continue
        words = tables[0][g]
        data = bytearray(e.data(osec))
        for off, _, _ in trels:
            target, = struct.unpack('<I', words[off // 4])
            struct.pack_into('<I', data, off, target - vram)
        e.replace(osec, bytes(data))
    # The function symbol's size.
    st = e.sh[e.symtab]
    struct.pack_into('<I', e.d, st[4] + fidx * 16 + 8, len(code))


def main():
    args = sys.argv[1:]
    src, dst = args[0], args[1]
    funcs, data, i = [], [], 2
    while i < len(args):
        if args[i] == '--func':
            funcs.append(args[i + 1:i + 4])
            i += 4
        elif args[i] == '--data':
            i += 1
            while i < len(args) and not args[i].startswith('--'):
                data.append(args[i])
                i += 1
        else:
            sys.exit(f'graft: unexpected argument {args[i]}')
    e = Elf(open(src, 'rb').read())
    tables = game_tables(data)
    for func, asm_path, asmobj in funcs:
        graft(e, func, asm_path, asmobj, tables)
    e.save(dst)


if __name__ == '__main__':
    main()
