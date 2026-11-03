#!/usr/bin/env python3
"""Compare functions in a compiled object against the original game code.

Relocated fields (jump targets, %hi/%lo immediates, gp offsets) are masked,
so a match means the same instructions and registers.

Usage: matchfunc.py <obj.o> [--target main] [func ...]
  With no function names, every function in the object is checked.
"""
import argparse, os, struct, sys
sys.path.insert(0, os.path.dirname(__file__))
from dwarf1 import load_sections

ORIG = {'main': ('orig/main.bin', 0x100000), 'gcmn': ('orig/GCMN.PRG', 0x400800),
        'demo': ('orig/DEMO.PRG', 0x400800), 'desktop': ('orig/DESKTOP.PRG', 0x400800),
        'toppage': ('orig/TOPPAGE.PRG', 0x400800)}
MASK = {2: 0x00000000, 4: 0xFC000000, 5: 0xFFFF0000, 6: 0xFFFF0000, 7: 0xFFFF0000}


def target_symbols(target):
    """{name: addr} from the splat symbol file (sanitized names) plus original names."""
    out = {}
    tsv = f'config/symbol_addrs_{target}.names.tsv'
    rename = dict(l.rstrip('\n').split('\t') for l in open(tsv)) if os.path.exists(tsv) else {}
    for line in open(f'config/symbol_addrs_{target}.txt'):
        name, rest = line.split(' = ', 1)
        addr = int(rest.split(';')[0], 16)
        out[name] = addr
        if name in rename:
            out.setdefault(rename[name], addr)
    return out


def obj_functions(path):
    d = open(path, 'rb').read()
    secs = load_sections(d)
    symtab = next(s for n, s in secs if n == '.symtab')
    strtab = secs[symtab[6]][1]
    funcs = []
    for i in range(symtab[5] // 16):
        no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, symtab[4] + i * 16)
        if info & 0xf != 2 or not (0 < shndx < len(secs)):
            continue
        name = d[strtab[4] + no:d.index(b'\0', strtab[4] + no)].decode('latin1')
        funcs.append((name, shndx, val, size))
    relocs = {}
    for idx, (n, s) in enumerate(secs):
        if s[1] in (9, 4):  # SHT_REL / SHT_RELA
            ent = 8 if s[1] == 9 else 12
            tgt = s[7]
            for j in range(s[5] // ent):
                off, info = struct.unpack_from('<II', d, s[4] + j * ent)
                relocs.setdefault(tgt, {})[off] = info & 0xff
    return d, secs, funcs, relocs


def disasm(code):
    """Disassemble raw little-endian R5900 code with objdump; one line per word."""
    import subprocess, tempfile
    with tempfile.NamedTemporaryFile(suffix='.bin', delete=False) as f:
        f.write(code)
    out = subprocess.run(['mips-linux-gnu-objdump', '-D', '-b', 'binary', '-m', 'mips:5900', '-EL',
                          '-M', 'no-aliases', f.name], capture_output=True, text=True).stdout
    os.unlink(f.name)
    lines = []
    for l in out.splitlines():
        parts = l.split('\t')
        if len(parts) >= 3 and parts[0].strip().endswith(':'):
            lines.append(' '.join(p.strip() for p in parts[2:]))
    return lines


def show(mine, theirs, rel, val):
    a, b = disasm(mine), disasm(theirs)
    print(f'      {"ours":40s} | original')
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else ''
        y = b[i] if i < len(b) else ''
        r = rel.get(val + i * 4)
        same = x == y or (r is not None and x.split(' ')[0] == y.split(' ')[0])
        print(f'  {"  " if same else "!!"}  {x:40s} | {y}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('obj')
    ap.add_argument('--target', default='main')
    ap.add_argument('--show', action='store_true', help='print a side-by-side disassembly of mismatches')
    ap.add_argument('--orig-size', type=lambda x: int(x, 0), help='bytes of original to show')
    ap.add_argument('funcs', nargs='*')
    a = ap.parse_args()
    path, base = ORIG[a.target]
    orig = open(path, 'rb').read()
    tsyms = target_symbols(a.target)
    d, secs, funcs, relocs = obj_functions(a.obj)
    ok = bad = 0
    for name, shndx, val, size in funcs:
        if a.funcs and name not in a.funcs:
            continue
        if name not in tsyms:
            print(f'  ?  {name}: not in the game symbols')
            continue
        sec = secs[shndx][1]
        mine = d[sec[4] + val:sec[4] + val + size]
        addr = tsyms[name]
        theirs = orig[addr - base:addr - base + size]
        rel = relocs.get(shndx, {})
        diffs = []
        for k in range(0, size, 4):
            w1, = struct.unpack_from('<I', mine, k)
            w2, = struct.unpack_from('<I', theirs, k) if k + 4 <= len(theirs) else (None,)
            m = MASK.get(rel.get(val + k), 0xFFFFFFFF)
            if w2 is None or (w1 & m) != (w2 & m):
                diffs.append(k)
        # The original may be longer if our function is shorter: compare sizes via next symbol.
        if not diffs:
            ok += 1
            print(f'  OK {name} ({size:#x} bytes)')
        else:
            bad += 1
            print(f'  -- {name}: {len(diffs)}/{size // 4} instructions differ (first at +{diffs[0]:#x})')
            if a.show:
                orig_size = a.orig_size or size
                show(mine, orig[addr - base:addr - base + orig_size], rel, val)
    print(f'{ok} matching, {bad} not')
    sys.exit(0 if bad == 0 else 1)


if __name__ == '__main__':
    main()
