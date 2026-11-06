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
  (`litN_ADDR` or `litN` in the split assembly) goes to the C object's matching `@N`. The
  game numbers its literals differently, so they are paired by content and
  size; jump tables pair in order.
- Each jump table the function owns (a literal whose relocations point at the
  function) gets the game's case offsets, read from the split data.

Usage: graft.py <in.o> <out.o> (--func NAME FUNC.s FUNC.s.o)... --data UNIT_DATA.s...
"""
import re, struct, sys

SHT_SYMTAB, SHT_STRTAB, SHT_NOBITS, SHT_REL = 2, 3, 8, 9
R_MIPS_32 = 2
R_MIPS_PC16 = 10
# Literals whose number is unique in the game have no address suffix (`lit2983`).
LIT = re.compile(r'\blit(\d+)(?:_([0-9A-F]+))?\b')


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
        if s[1] == SHT_NOBITS:
            return bytes(s[5])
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


class GameData:
    """Literals from split data assembly, by label: their bytes, their size up to
    the next label (padding included) and whether they are jump tables."""

    def __init__(self, paths):
        self.bytes, self.size, self.table = {}, {}, set()
        start, ends, file_of = {}, {}, {}
        for p in paths:
            cur = None
            for line in open(p, encoding='utf-8'):
                m = re.match(r'\s*dlabel (\S+)', line)
                if m:
                    cur = m.group(1)
                    self.bytes[cur] = b''
                    file_of[cur] = p
                    continue
                if not cur:
                    continue
                m = re.match(r'\s*/\* \w+ ([0-9A-F]{8})(?: ([0-9A-F]+))? \*/', line)
                if m:
                    start.setdefault(cur, int(m.group(1), 16))
                    if m.group(2):
                        w = bytes.fromhex(m.group(2))
                        # A pointer to a symbol: our object holds the
                        # relocation's zero addend there.
                        if re.search(r'\.word [A-Za-z_]', line) and '.word .L' not in line:
                            w = bytes(len(w))
                        self.bytes[cur] += w
                    mb = re.search(r'\.byte (0x[0-9A-Fa-f]+|\d+)', line)  # a short string as bytes
                    if mb:
                        self.bytes[cur] += bytes([int(mb.group(1), 0) & 0xFF])
                    if '.word .L' in line:
                        self.table.add(cur)
                    continue
                m = re.match(r'\s*/\* ([0-9A-F]{8}) \*/\s*\.space (\w+)', line)  # bss
                if m:
                    start.setdefault(cur, int(m.group(1), 16))
                    self.bytes[cur] += bytes(int(m.group(2), 0))
                    continue
                m = re.match(r'\s*/\* ([0-9A-F]+) \*/\s*$', line)  # a string's bytes
                if m:
                    self.bytes[cur] += bytes.fromhex(m.group(1))
            if cur in start:
                ends[cur] = start[cur] + len(self.bytes[cur])  # the file's last label
        # The next label in the same file: a file's last literal ends with the
        # file, not at the next section's first label.
        for p in paths:
            labels = sorted((addr, n) for n, addr in start.items() if file_of[n] == p)
            for k, (addr, n) in enumerate(labels):
                nxt = labels[k + 1][0] if k + 1 < len(labels) else ends.get(n, addr)
                self.size[n] = nxt - addr

    def words(self, label):
        b = self.bytes[label]
        return [struct.unpack_from('<I', b, k)[0] for k in range(0, len(b) - 3, 4)]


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


PAIRED = {}  # game literal -> our literal, for every function grafted so far


def graft(e, func, asm_path, asmobj_path, gd):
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
    # A game literal an earlier function of this object already paired keeps
    # that pairing: enemyL's setExtendSkill addresses elgSkillTbl as
    # `lit1275 + 0x10`, from moveEL2's jump table just before it.
    earlier = {}
    for g in list(game):
        if g in PAIRED:
            game.remove(g)
            earlier[g] = PAIRED[g]
            if PAIRED[g] in ours:
                ours.remove(PAIRED[g])
    if len(game) != len(ours):
        sys.exit(f'graft: {func}: the game uses {len(game)} literals {game}, the C body {len(ours)} {ours}')

    def sec_of(name):
        return syms[next(j for j, s in enumerate(syms) if s[0] == name)][5]

    def is_table(name):
        trels, _ = e.rels(sec_of(name))
        return bool(trels) and all(syms[si][0] == func and typ == R_MIPS_32 for _, typ, si in trels)

    # Pair by content and size (compiler decomp, answers round 4, 3): the order
    # literals are first used in can differ from the original. Jump tables pair
    # in order; literals with the same content fall back to order of first use.
    pair, used = {}, set()
    gtables = [g for g in game if g in gd.table]
    otables = [o for o in ours if is_table(o)]
    if len(gtables) != len(otables):
        sys.exit(f'graft: {func}: the game has jump tables {gtables}, the C body {otables}')
    for g, o in zip(gtables, otables):
        if len(e.data(sec_of(o))) // 4 > len(gd.words(g)):
            sys.exit(f'graft: {func}: our jump table {o} is longer than the game table {g}')
        pair[g] = o
        used.add(o)
    for g in game:
        if g in pair:
            continue
        gbytes, gsize = gd.bytes[g], gd.size[g]
        for o in ours:
            if o in used:
                continue
            odata = e.data(sec_of(o))
            # the split data includes the padding up to the next literal
            if len(odata) <= gsize < len(odata) + 16 and gbytes[:len(odata)] == odata:
                pair[g] = o
                used.add(o)
                break
        else:
            sys.exit(f'graft: {func}: no literal of the C body has the content of the game literal {g}')
    PAIRED.update(pair)
    pair.update(earlier)
    pair = {'@' + LIT.match(g).group(1): o for g, o in pair.items()}
    tables = {('@' + LIT.match(g).group(1)): g for g in gtables}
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
    if crel_sec is not None:
        e.replace(crel_sec, bytes(new))
    elif new:
        sys.exit(f'graft: {func}: the original has relocations but the C body has no section for them')
    # Jump tables: our tables get the game's case offsets.
    for gname, g in tables.items():
        osec = sec_of(pair[gname])
        trels, _ = e.rels(osec)
        words = gd.words(g)
        data = bytearray(e.data(osec))
        for off, _, _ in trels:
            struct.pack_into('<I', data, off, words[off // 4] - vram)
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
    gd = GameData(data)
    for func, asm_path, asmobj in funcs:
        graft(e, func, asm_path, asmobj, gd)
    e.save(dst)


if __name__ == '__main__':
    main()
