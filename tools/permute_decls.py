#!/usr/bin/env python3
"""Try every ordering of a function's local declarations and report the best.

MWCC's register allocator depends on declaration order, so when a function
matches except for register choice, this finds the order quickly.

Usage: permute_decls.py <file.cpp> <function> [--opt -O4,p] [--target main]
  The local declarations to permute must be consecutive lines marked with a
  trailing `// @perm` comment.
"""
import argparse, itertools, os, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MWCC = 'tools/bin/compilers/mwcps2-3.0.1-020123/mwccps2.exe'


def score(obj, func, target):
    out = subprocess.run([sys.executable, 'tools/matchfunc.py', obj, '--target', target, func],
                         capture_output=True, text=True, cwd=ROOT).stdout
    if f'OK {func}' in out:
        return 0
    m = re.search(r'(\d+)/\d+ instructions differ', out)
    return int(m.group(1)) if m else 10 ** 6


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src')
    ap.add_argument('func')
    ap.add_argument('--opt', default='-O4,p')
    ap.add_argument('--target', default='main')
    a = ap.parse_args()
    lines = open(a.src).read().split('\n')
    idx = [i for i, l in enumerate(lines) if l.rstrip().endswith('// @perm')]
    assert idx and idx == list(range(idx[0], idx[0] + len(idx))), 'mark consecutive declarations with // @perm'
    decls = [lines[i] for i in idx]
    best = None
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, 'build')) as tmp:
        src, obj = os.path.join(tmp, 'p.cpp'), os.path.join(tmp, 'p.o')
        for perm in itertools.permutations(decls):
            new = lines[:idx[0]] + list(perm) + lines[idx[-1] + 1:]
            open(src, 'w').write('\n'.join(new))
            env = dict(os.environ, MWCIncludes='include')
            subprocess.run(['tools/bin/wibo', MWCC, '-c', a.opt, '-Cpp_exceptions', 'off', '-Iinclude', '-Isrc',
                            '-o', obj, src], cwd=ROOT, env=env, capture_output=True)
            s = score(obj, a.func, a.target)
            if best is None or s < best[0]:
                best = (s, perm)
                print(f'{s:4d} differ: ' + ' | '.join(p.strip().replace('// @perm', '').strip() for p in perm), flush=True)
            if s == 0:
                break
    print('best:', best[0], 'instructions differ')


if __name__ == '__main__':
    main()
