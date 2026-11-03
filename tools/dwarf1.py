#!/usr/bin/env python3
"""Minimal DWARF 1.1 reader for the Metrowerks PS2 ELF (SLUS_202.67).

Lists compile units (original source files) with their address ranges and
the functions each one defines.
"""
import struct, sys, argparse

FORM_SIZE = {0x1: 4, 0x2: 4, 0x5: 2, 0x6: 4, 0x7: 8}
AT_sibling, AT_name, AT_low_pc, AT_high_pc = 0x12, 0x38, 0x111, 0x121
TAG_compile_unit = 0x11
TAG_subroutines = {0x06, 0x0a, 0x14, 0x1d}  # entry_point, global_sub, subroutine, inlined_sub


def load_sections(data):
    shoff, = struct.unpack_from('<I', data, 0x20)
    shnum, shstrndx = struct.unpack_from('<HH', data, 0x30)
    sh = [struct.unpack_from('<10I', data, shoff + i * 40) for i in range(shnum)]
    stroff = sh[shstrndx][4]
    out = []
    for s in sh:
        name = data[stroff + s[0]:data.index(b'\0', stroff + s[0])].decode()
        out.append((name, s))
    return out


def parse_die(d, off):
    length, = struct.unpack_from('<I', d, off)
    if length < 8:
        return max(length, 4), None, {}
    tag, = struct.unpack_from('<H', d, off + 4)
    p, end, attrs = off + 6, off + length, {}
    while p < end:
        at, = struct.unpack_from('<H', d, p); p += 2
        form = at & 0xf
        if form in FORM_SIZE:
            sz = FORM_SIZE[form]
            v = int.from_bytes(d[p:p + sz], 'little'); p += sz
        elif form == 0x3:
            n, = struct.unpack_from('<H', d, p); v = d[p + 2:p + 2 + n]; p += 2 + n
        elif form == 0x4:
            n, = struct.unpack_from('<I', d, p); v = d[p + 4:p + 4 + n]; p += 4 + n
        elif form == 0x8:
            e = d.index(b'\0', p); v = d[p:e].decode('latin1'); p = e + 1
        else:
            raise ValueError(f'unknown form {form:#x} at {p:#x}')
        attrs[at >> 4] = v
    return length, tag, attrs


def compile_units(path):
    data = open(path, 'rb').read()
    secs = load_sections(data)
    dbg = next(s for n, s in secs if n == '.debug')
    d = data[dbg[4]:dbg[4] + dbg[5]]
    units, off = [], 0
    while off < len(d):
        length, tag, a = parse_die(d, off)
        if tag != TAG_compile_unit:
            off += length; continue
        end = a.get(AT_sibling >> 4, len(d))
        cu = {'name': a.get(AT_name >> 4, '?'), 'lo': a.get(AT_low_pc >> 4),
              'hi': a.get(AT_high_pc >> 4), 'funcs': []}
        p = off + length
        while p < end:
            l2, t2, a2 = parse_die(d, p)
            if t2 in TAG_subroutines and (AT_low_pc >> 4) in a2:
                cu['funcs'].append((a2[AT_low_pc >> 4], a2.get(AT_high_pc >> 4), a2.get(AT_name >> 4, '?')))
            p += l2
        units.append(cu)
        off = end
    return units


def source_files(units):
    """Merge consecutive per-function units into per-file address ranges (in link order)."""
    groups = []
    for cu in units:
        if cu['lo'] is None:
            continue
        if groups and groups[-1]['name'] == cu['name'] and 0 <= cu['lo'] - groups[-1]['hi'] < 0x100:
            groups[-1]['hi'] = max(groups[-1]['hi'], cu['hi'])
            groups[-1]['funcs'] += cu['funcs']
        else:
            groups.append(dict(cu, funcs=list(cu['funcs'])))
    return groups


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('elf')
    ap.add_argument('--funcs', action='store_true', help='also list functions')
    ap.add_argument('--files', action='store_true', help='merge units into source files, in link order')
    args = ap.parse_args()
    if args.files:
        for g in source_files(compile_units(args.elf)):
            print(f"{g['lo']:08x} {g['hi']:08x} {len(g['funcs']):4d} {g['name']}")
            if args.funcs:
                for flo, fhi, fn in sorted(g['funcs']):
                    print(f"    {flo:08x} {fhi or 0:08x} {fn}")
        return
    for cu in sorted(compile_units(args.elf), key=lambda c: (c['lo'] is None, c['lo'] or 0)):
        lo = f"{cu['lo']:08x}" if cu['lo'] is not None else '--------'
        hi = f"{cu['hi']:08x}" if cu['hi'] is not None else '--------'
        print(f"{lo} {hi} {len(cu['funcs']):4d} {cu['name']}")
        if args.funcs:
            for flo, fhi, fn in sorted(cu['funcs']):
                print(f"    {flo:08x} {fhi or 0:08x} {fn}")


if __name__ == '__main__':
    main()
