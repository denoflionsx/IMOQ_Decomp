#!/usr/bin/env python3
"""Generate assembler-safe symbol_addrs files for splat from the ELF symtab.

MWCC C++ names contain characters GNU as rejects (<>,*&@ etc.) and compiler
locals like `@3922` repeat across files, so names are sanitized and made
unique across main and all overlays (overlay code references main's
symbols, so both files are loaded together). Sanitized -> original names go
to <out>.names.tsv.

Usage: gen_splat_symbols.py <elf> [outdir]   (default outdir: config)
Writes symbol_addrs_<main|gcmn|demo|desktop|toppage>.txt
"""
import bisect, os, re, sys
sys.path.insert(0, os.path.dirname(__file__))
from elf_symbols import symbols

BAD = re.compile(r'[^A-Za-z0-9_.$]')
# seWavTbl's voice tables are file offset/size pairs. They can't reference
# symbols, so the disassembler doesn't turn an offset that equals an address
# into one.
NUMERIC = re.compile(r'voice\w*Tbl(E|2)?$')

# (ELF section, file tag, address range)
TARGETS = [
    ('main', 'main', 0x100000, 0x400800),
    ('gcmn.prg', 'gcmn', 0x400800, 0x730600),
    ('demo.prg', 'demo', 0x400800, 0x410400),
    ('desktop.prg', 'desktop', 0x400800, 0x46A380),
    ('toppage.prg', 'toppage', 0x400800, 0x42AB00),
]


def sanitize(name):
    if name.startswith('@'):
        name = 'lit' + name[1:]
    if name.startswith('.'):
        name = 'dot' + name
    name = BAD.sub('_', name)
    if name[0].isdigit():
        name = '_' + name
    return name


def pick(all_syms, sec, lo, hi):
    syms = [s for s in all_syms if s['sec'] == sec and s['name'] and lo <= s['addr'] < hi
            and s['type'] in ('func', 'object', 'notype')]
    # Drop local labels that sit inside a sized function (hand-written asm `$L` labels).
    funcs = sorted((s['addr'], s['addr'] + s['size']) for s in syms if s['type'] == 'func' and s['size'])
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
    return [best[a][1] for a in sorted(best)]


def main():
    elf = sys.argv[1]
    outdir = sys.argv[2] if len(sys.argv) > 2 else 'config'
    all_syms = symbols(elf)
    used = set()
    for sec, tag, lo, hi in TARGETS:
        lines, renames = [], []
        for s in pick(all_syms, sec, lo, hi):
            addr = s['addr']
            name = sanitize(s['name'])
            for cand in (name, f'{name}_{addr:X}', f'{name}_{tag}_{addr:X}'):
                if cand not in used:
                    name = cand
                    break
            used.add(name)
            attrs = ''
            if s['type'] == 'func':
                attrs += ' type:func'
            elif NUMERIC.match(name):
                attrs += ' can_reference:False'
            if s['size']:
                attrs += f" size:0x{s['size']:X}"
            lines.append(f'{name} = 0x{addr:08X}; //{attrs}\n')
            if name != s['name']:
                renames.append(f'{name}\t{s["name"]}\n')
        out = os.path.join(outdir, f'symbol_addrs_{tag}.txt')
        with open(out, 'w', newline='\n') as f:
            f.writelines(lines)
        with open(os.path.join(outdir, f'symbol_addrs_{tag}.names.tsv'), 'w', newline='\n') as f:
            f.writelines(renames)
        print(f'{len(lines):6d} symbols -> {out}')


if __name__ == '__main__':
    main()
