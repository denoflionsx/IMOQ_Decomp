#!/usr/bin/env python3
"""Rank translation units (and their functions) by predicted matching effort.

Uses the formulas from CLAUDE.md:
  function: f = instructions + 3*branches + 2*jumps + 2*labels
  file:     TU_score = sum(f * (f / k) ** (p - 1))
with k = median function score over the files considered and p = 1.5.

Files already in config/units.txt (linked or in progress) are skipped, and so
is library code (sdk/, mw/, msl/), which wasn't built from the game's source,
and the hand-written startup assembly (crt0).
.sinit pieces count towards the file they belong to.

Usage: tu_score.py [--top N] [--all] [--funcs TU] [-p 1.5]
"""
import argparse, glob, os, re, statistics

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIBS = ('sdk/', 'mw/', 'msl/')
# Hand-written assembly in the original build (startup code), not C/C++.
ASM_UNITS = {'source/crt0'}
BRANCH = re.compile(r'^b|^bc[012][tf]')
JUMP = {'j', 'jal', 'jr', 'jalr'}


def functions(path):
    """[(name, score, instructions)] for each function in an asm file."""
    out = []
    name = None
    for line in open(path, encoding='utf-8'):
        line = re.sub(r'/\*.*?\*/', '', line).strip()
        if line.startswith('glabel '):
            name, ins, br, jp, lab = line.split()[1], 0, 0, 0, 0
        elif line.startswith('endlabel ') and name:
            out.append((name, ins + 3 * br + 2 * jp + 2 * lab, ins))
            name = None
        elif name and line:
            if line.startswith('.L') and line.endswith(':'):
                lab += 1
            elif not line.startswith('.') and not line.endswith(':'):
                op = line.split()[0]
                ins += 1
                if op in JUMP:
                    jp += 1
                elif BRANCH.match(op) and op not in ('break',):
                    br += 1
    return out


def known_units():
    units = set()
    for line in open(os.path.join(ROOT, 'config', 'units.txt')):
        line = line.split('#', 1)[0].split()
        if len(line) >= 2:
            units.add(line[0])
    return units


def combined_members():
    """{target:member: set of functions still INCLUDE_ASM in its source}.

    Members of a combined compile (config/combined.txt) have no units.txt line
    but are being decompiled; only their assembly-only functions are left.
    """
    out = {}
    path = os.path.join(ROOT, 'config', 'combined.txt')
    if not os.path.exists(path):
        return out
    for line in open(path):
        line = line.split('#', 1)[0].split()
        if not line:
            continue
        t = line[0].split(':', 1)[0]
        for m in line[1:]:
            left = set()
            for ext in ('.cpp', '.c', '.CPP'):
                src = os.path.join(ROOT, 'src', m + ext)
                if os.path.exists(src):
                    left = set(re.findall(r'INCLUDE_ASM\("asm/nonmatchings/[^"]*/([^"/]+)\.s"\)',
                                          open(src, encoding='utf-8').read()))
                    break
            out[f'{t}:{m}'] = left
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--top', type=int, default=15)
    ap.add_argument('--all', action='store_true', help='include library code and known units')
    ap.add_argument('--funcs', help='list this unit\'s functions (target:path) in difficulty order')
    ap.add_argument('-p', type=float, default=1.5)
    a = ap.parse_args()

    known = known_units()
    members = combined_members()
    tus = {}
    for t in ('main', 'gcmn', 'demo', 'desktop', 'toppage'):
        base = os.path.join(ROOT, 'asm', t)
        for path in glob.glob(os.path.join(base, '**', '*.s'), recursive=True):
            rel = os.path.relpath(path, base).replace('\\', '/')
            if rel.startswith('data/'):
                continue
            unit = rel[:-2].replace('.sinit', '')
            key = f'{t}:{unit}'
            if not a.all and (unit.startswith(LIBS) or unit in ASM_UNITS or key in known):
                continue
            fs = functions(path)
            if key in members and not a.all:
                fs = [f for f in fs if f[0] in members[key]]
            tus.setdefault(key, []).extend(fs)

    all_f = [f for fs in tus.values() for _, f, _ in fs]
    k = statistics.median(all_f)
    if a.funcs:
        for name, f, ins in sorted(tus[a.funcs], key=lambda x: x[1]):
            print(f'{f:6d}  {ins:5d} ins  {name}')
        return
    rows = sorted(((sum(f * (f / k) ** (a.p - 1) for _, f, _ in fs), key, len(fs))
                   for key, fs in tus.items() if fs))
    print(f'{len(rows)} files, {len(all_f)} functions, median function score k = {k}')
    for score, key, n in rows[:a.top]:
        print(f'{score:10.1f}  {n:4d} funcs  {key}')


if __name__ == '__main__':
    main()
