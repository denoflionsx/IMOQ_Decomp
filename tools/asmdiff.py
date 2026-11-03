#!/usr/bin/env python3
"""Diff one function against the original with asm-differ.

Finds the compiled object that defines the function (build/<target>/src/...)
and its reference object (build/<target>/target/..., all of the original
file's pieces with the real symbol names), then runs asm-differ's diff.py in
object mode. Run from the repo root inside WSL.

Usage:
  python3 tools/asmdiff.py <mangled function name> [diff.py options]

Useful diff.py options:
  -m      rebuild the object with ninja first
  -w      watch: rebuild and re-diff whenever a source file changes
  -mw     both (the usual way to work on a function)
  -s      stop at the end of the function   -3  three-column (shows the previous diff too)

Example:
  python3 tools/asmdiff.py InitFirst__6ccHeapFv -mw
"""
import glob, os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from matchfunc import obj_functions

DIFF = os.path.join(ROOT, 'tools', 'bin', 'asm-differ', 'diff.py')


def find_object(func):
    for obj in sorted(glob.glob(os.path.join(ROOT, 'build', '*', 'src', '**', '*.o'), recursive=True)):
        if obj.endswith('.raw.o'):
            continue
        try:
            _, _, funcs, _ = obj_functions(obj)
        except Exception:
            continue
        if any(name == func for name, *_ in funcs):
            rel = os.path.relpath(obj, ROOT)
            target = rel.split(os.sep)[1]
            unit = os.path.splitext(os.path.relpath(rel, os.path.join('build', target, 'src')))[0]
            return rel, os.path.join('build', target, 'target', unit + '.o'), target
    return None


def main():
    if len(sys.argv) < 2 or sys.argv[1].startswith('-'):
        sys.exit(__doc__)
    func, rest = sys.argv[1], sys.argv[2:]
    found = find_object(func)
    if not found:
        sys.exit(f'{func} is not defined in any compiled object under build/*/src/ '
                 '(is the file in src/, and has ninja built it? use the mangled name)')
    base, ref, target = found
    if not os.path.exists(os.path.join(ROOT, ref)):
        subprocess.check_call([os.path.join(ROOT, '.venv', 'bin', 'ninja'), ref], cwd=ROOT)
    # Always use the Levenshtein algorithm (minimal diff) unless told otherwise,
    # and run with the project's Python, which has the Levenshtein module.
    if not any(a == '--algorithm' or a.startswith('--algorithm=') for a in rest):
        rest = ['--algorithm', 'levenshtein'] + rest
    python = os.path.join(ROOT, '.venv', 'bin', 'python')
    if not os.path.exists(python):
        python = sys.executable
    cmd = [python, DIFF, '-o', '-f', base, '--ref-file', ref] + rest + [func]
    os.execv(python, cmd)


if __name__ == '__main__':
    main()
