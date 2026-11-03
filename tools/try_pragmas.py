#!/usr/bin/env python3
"""Compile a source file with each MWCC pragma toggled and report match changes.

Usage: try_pragmas.py <file.cpp> [--opt -O4,p] [--target main] [--pragmas a,b,...]
For every pragma in the list, both `on` and `off` are tried (prepended to the
file). Prints the number of differing instructions per function versus the
baseline, so you can see whether any compiler switch explains a mismatch.
"""
import argparse, os, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MWCC = 'tools/bin/compilers/mwcps2-3.0.1-020123/mwccps2.exe'
# Back-end and optimizer pragmas found in mwccps2.exe's pragma table.
DEFAULT = ('peephole schedule tailcall conditional_move padloop dividefix fast_fptosi usefloatacc '
           'inline_intrinsics nomacro irocseglobaladdresses fastmath gencvtcheck trunc '
           'opt_common_subs opt_loop_invariants opt_propagation opt_unroll_loops opt_lifetimes '
           'opt_strength_reduction opt_strength_reduction_strict opt_dead_code opt_dead_assignments '
           'opt_vectorize_loops opt_pointer_analysis optimize_for_size global_optimizer auto_inline '
           'inline_bottom_up').split()


def run(src_text, opt, target):
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, 'build')) as tmp:
        src, obj = os.path.join(tmp, 'p.cpp'), os.path.join(tmp, 'p.o')
        open(src, 'w').write(src_text)
        r = subprocess.run(['tools/bin/wibo', MWCC, '-c', opt, '-Cpp_exceptions', 'off', '-Iinclude', '-Isrc',
                            '-o', obj, src], cwd=ROOT, env=dict(os.environ, MWCIncludes='include'),
                           capture_output=True, text=True)
        if not os.path.exists(obj):
            return None
        out = subprocess.run([sys.executable, 'tools/matchfunc.py', obj, '--target', target],
                             capture_output=True, text=True, cwd=ROOT).stdout
    res = {}
    for line in out.splitlines():
        m = re.match(r'\s+OK (\S+)', line)
        if m:
            res[m.group(1)] = 0
        m = re.match(r'\s+-- (\S+): (\d+)/', line)
        if m:
            res[m.group(1)] = int(m.group(2))
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src')
    ap.add_argument('--opt', default='-O4,p')
    ap.add_argument('--target', default='main')
    ap.add_argument('--pragmas')
    a = ap.parse_args()
    text = open(a.src).read()
    base = run(text, a.opt, a.target)
    print('baseline:', {k: v for k, v in base.items() if v} or 'all match')
    for p in (a.pragmas.split(',') if a.pragmas else DEFAULT):
        for val in ('on', 'off'):
            r = run(f'#pragma {p} {val}\n' + text, a.opt, a.target)
            if r is None:
                print(f'{p} {val}: compile error')
                continue
            better = {k: (base.get(k), v) for k, v in r.items() if v < base.get(k, 10 ** 6)}
            worse = [k for k, v in r.items() if v > base.get(k, -1)]
            if better or worse:
                print(f'{p:28s} {val:3s} better: {better}  worse: {len(worse)} funcs')


if __name__ == '__main__':
    main()
