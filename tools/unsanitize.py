#!/usr/bin/env python3
"""Give an objdiff target object back its original C++ symbol names.

The split asm uses assembler-safe names (see gen_splat_symbols.py), but the
compiled objects use the real ones. Several safe names can map to the same
real name across the whole game (`@123`, `setup`), so only symbols present in
this object are renamed, and only when that keeps names unique here.

Usage: unsanitize.py <obj.o> <names.tsv> [names.tsv ...]   (edits obj.o in place)
"""
import os, struct, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(__file__))
from dwarf1 import load_sections

CROSS = 'mips-linux-gnu-'


def symbol_names(path):
    d = open(path, 'rb').read()
    secs = load_sections(d)
    symtab = next(s for n, s in secs if n == '.symtab')
    strtab = secs[symtab[6]][1]
    names = set()
    for i in range(symtab[5] // 16):
        no, = struct.unpack_from('<I', d, symtab[4] + i * 16)
        names.add(d[strtab[4] + no:d.index(b'\0', strtab[4] + no)].decode('latin1'))
    return names


def main():
    obj, tsvs = sys.argv[1], sys.argv[2:]
    rename = {}
    for t in tsvs:
        for line in open(t):
            safe, real = line.rstrip('\n').split('\t')
            rename.setdefault(safe, real)
    present = symbol_names(obj)
    pairs = [(s, rename[s]) for s in present if s in rename and ' ' not in rename[s]]
    targets = [r for _, r in pairs]
    pairs = [(s, r) for s, r in pairs if targets.count(r) == 1 and r not in present]
    if not pairs:
        return
    with tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False) as f:
        f.writelines(f'{s} {r}\n' for s, r in pairs)
    try:
        subprocess.check_call([CROSS + 'objcopy', f'--redefine-syms={f.name}', obj])
    finally:
        os.unlink(f.name)


if __name__ == '__main__':
    main()
