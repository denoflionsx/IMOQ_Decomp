#!/usr/bin/env python3
"""Generate an assembler-safe symbol_addrs file for splat from the ELF symtab.

MWCC C++ names contain characters GNU as rejects (<>,*&@ etc.) and compiler
locals like `@3922` repeat across files, so names are sanitized and made
unique. Sanitized -> original names go to <out>.names.tsv.

Usage: gen_splat_symbols.py <elf> <section> <lo> <hi> <out>
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(__file__))
from elf_symbols import symbols

BAD = re.compile(r'[^A-Za-z0-9_.$]')


def sanitize(name):
    if name.startswith('@'):
        name = 'lit' + name[1:]
    if name.startswith('.'):
        name = 'dot' + name
    name = BAD.sub('_', name)
    if name[0].isdigit():
        name = '_' + name
    return name


def main():
    elf, sec, lo, hi, out = sys.argv[1], sys.argv[2], int(sys.argv[3], 0), int(sys.argv[4], 0), sys.argv[5]
    syms = [s for s in symbols(elf) if s['sec'] == sec and s['name'] and lo <= s['addr'] < hi
            and s['type'] in ('func', 'object', 'notype')]
    # Drop local labels that sit inside a sized function (hand-written asm `$L` labels).
    funcs = sorted((s['addr'], s['addr'] + s['size']) for s in syms if s['type'] == 'func' and s['size'])
    import bisect
    starts = [f[0] for f in funcs]

    def inside_func(a):
        i = bisect.bisect_right(starts, a) - 1
        return i >= 0 and funcs[i][0] < a < funcs[i][1]
    syms = [s for s in syms if s['type'] == 'func' or not inside_func(s['addr'])]
    # One name per address: prefer typed+sized, then global.
    best = {}
    for s in syms:
        key = (s['type'] != 'notype', s['size'] > 0, s['bind'] == 1)
        if s['addr'] not in best or key > best[s['addr']][0]:
            best[s['addr']] = (key, s)
    used, lines, renames = set(), [], []
    for addr in sorted(best):
        s = best[addr][1]
        name = sanitize(s['name'])
        if name in used:
            name = f'{name}_{addr:X}'
        used.add(name)
        attrs = ''
        if s['type'] == 'func':
            attrs += ' type:func'
        if s['size']:
            attrs += f" size:0x{s['size']:X}"
        lines.append(f'{name} = 0x{addr:08X}; //{attrs}\n')
        if name != s['name']:
            renames.append(f'{name}\t{s["name"]}\n')
    with open(out, 'w', newline='\n') as f:
        f.writelines(lines)
    with open(os.path.splitext(out)[0] + '.names.tsv', 'w', newline='\n') as f:
        f.writelines(renames)
    print(f'{len(lines)} symbols -> {out}')


if __name__ == '__main__':
    main()
