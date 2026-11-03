#!/usr/bin/env python3
"""Compare a compiled object's debug info with the game's, function by function.

For every function our object describes, find the game's entry with the same
mangled name and compare its parameters and local variables: names, order,
lexical-block nesting and a coarse type signature (fundamental type code, or
the pointer/reference modifiers for user types). Code can match while these
differ; a byte-identical ELF needs both.

Usage: dwarfcmp.py <obj.o> [--elf orig/SLUS_202.67] [-v]
"""
import argparse, os, struct, sys
sys.path.insert(0, os.path.dirname(__file__))
import dwarf1
from dwarfdump import (parse_tree, AT_fund_type, AT_mod_fund_type, AT_user_def_type,
                       AT_mod_u_d_type, AT_low_pc, AT_MW_mangled)

TAG_FUNCS = (0x06, 0x14)
TAG_PARAM, TAG_LOCAL, TAG_BLOCK = 0x05, 0x0c, 0x0b


def type_sig(die):
    at = die.at
    if AT_fund_type in at:
        return f'ft{at[AT_fund_type]:#x}'
    if AT_mod_fund_type in at:
        b = at[AT_mod_fund_type]
        return f'mods{b[:-2].hex()}:ft{struct.unpack_from("<H", b, len(b) - 2)[0]:#x}'
    if AT_mod_u_d_type in at:
        return f'mods{at[AT_mod_u_d_type][:-4].hex()}:udt'
    if AT_user_def_type in at:
        return 'udt'
    return 'void'


def describe(func):
    """[(depth, kind, name, typesig)] for params and locals, in order."""
    out = []

    def walk(d, depth):
        for c in d.children:
            if c.tag == TAG_PARAM:
                out.append((depth, 'param', c.name or '', type_sig(c)))
            elif c.tag == TAG_LOCAL:
                out.append((depth, 'local', c.name or '', type_sig(c)))
            elif c.tag == TAG_BLOCK:
                out.append((depth, 'block', '', ''))
                walk(c, depth + 1)
    walk(func, 0)
    return out


def functions_in(blob):
    dies, roots = parse_tree(blob)
    res = {}
    for d in dies.values():
        if d.tag in TAG_FUNCS and AT_low_pc in d.at:
            # extern "C" functions (main) have no mangled name; use the plain one
            key = d.at.get(AT_MW_mangled) or d.name
            if key:
                res[key] = d
    return res


def object_debug_blobs(path):
    data = open(path, 'rb').read()
    return [data[s[4]:s[4] + s[5]] for n, s in dwarf1.load_sections(data) if n == '.debug']


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('obj')
    ap.add_argument('--elf', default='orig/SLUS_202.67')
    ap.add_argument('-v', action='store_true', help='print both lists for every function')
    a = ap.parse_args()

    game = {}
    for blob in object_debug_blobs(a.elf):
        game.update(functions_in(blob))
    ok = bad = 0
    for blob in object_debug_blobs(a.obj):
        for mangled, d in functions_in(blob).items():
            if mangled not in game:
                print(f'  ?  {mangled}: not in the game\'s debug info')
                continue
            ours, theirs = describe(d), describe(game[mangled])
            same = ours == theirs
            ok += same
            bad += not same
            print(f'  {"OK" if same else "--"} {mangled}')
            if not same or a.v:
                for i in range(max(len(ours), len(theirs))):
                    x = ours[i] if i < len(ours) else None
                    y = theirs[i] if i < len(theirs) else None
                    fmt = lambda e: '' if e is None else f'{"  " * e[0]}{e[1]} {e[2]} {e[3]}'.rstrip()
                    print(f'      {"  " if x == y else "!!"} {fmt(x):44s} | {fmt(y)}')
    print(f'{ok} matching, {bad} not')
    sys.exit(0 if bad == 0 else 1)


if __name__ == '__main__':
    main()
