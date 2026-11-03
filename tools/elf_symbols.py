#!/usr/bin/env python3
"""Dump the SLUS_202.67 symbol table, grouped by section (main / overlays).

Writes splat-style symbol_addrs files: config/symbols/<section>.txt
"""
import struct, sys, os, re
sys.path.insert(0, os.path.dirname(__file__))
from dwarf1 import load_sections

STT = {0: 'notype', 1: 'object', 2: 'func', 3: 'section', 4: 'file'}


def symbols(path):
    data = open(path, 'rb').read()
    secs = load_sections(data)
    symtab = next(s for n, s in secs if n == '.symtab')
    strtab = secs[symtab[6]][1]
    out = []
    for i in range(symtab[5] // 16):
        name_off, value, size, info, other, shndx = struct.unpack_from('<IIIBBH', data, symtab[4] + i * 16)
        name = data[strtab[4] + name_off:data.index(b'\0', strtab[4] + name_off)].decode('latin1')
        sec = secs[shndx][0] if 0 < shndx < len(secs) else None
        out.append(dict(name=name, addr=value, size=size, type=STT.get(info & 0xf, '?'),
                        bind=info >> 4, sec=sec))
    return out


def main():
    elf, outdir = sys.argv[1], sys.argv[2]
    os.makedirs(outdir, exist_ok=True)
    by_sec = {}
    for s in symbols(elf):
        if s['sec'] and s['name'] and s['type'] in ('func', 'object', 'notype'):
            by_sec.setdefault(s['sec'], []).append(s)
    for sec, syms in by_sec.items():
        fn = os.path.join(outdir, re.sub(r'[^\w]', '_', sec).strip('_') + '.txt')
        seen = set()
        with open(fn, 'w', newline='\n') as f:
            for s in sorted(syms, key=lambda s: (s['addr'], s['name'])):
                if (s['name'], s['addr']) in seen: continue
                seen.add((s['name'], s['addr']))
                attrs = f" type:{s['type']}" if s['type'] != 'notype' else ''
                if s['size']: attrs += f" size:0x{s['size']:X}"
                f.write(f"{s['name']} = 0x{s['addr']:08X}; //{attrs}\n")
        print(f'{sec:16s} {len(seen):6d} symbols -> {fn}')


if __name__ == '__main__':
    main()
