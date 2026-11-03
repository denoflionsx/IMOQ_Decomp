#!/usr/bin/env python3
"""Prepare a decomp.me scratch for one function.

Writes build/decompme/<function>/:
  target.s     the original function's assembly (between glabel and endlabel),
               in the macro format decomp.me's PS2 prelude understands
  context.cpp  self-contained declarations: the file's local headers inlined,
               plus everything in the .cpp before its first function
               (decomp.me compiles with -nostdinc, so nothing may be #included)
  source.cpp   the current attempt at the function from src/, if any
  README.txt   platform, compiler, flags and notes to paste into the form

Usage: decompme.py <mangled function name> [--target main]
"""
import argparse, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))

COMPILER = 'mwcps2-3.0.1-020123'


def load_units():
    flags = {}
    path = os.path.join(ROOT, 'config', 'units.txt')
    for line in open(path):
        line = line.split('#', 1)[0].split()
        if len(line) >= 2:
            flags[line[0]] = ' '.join(line[2:])
    return flags


def find_asm(func, target):
    """(unit, asm text of the function) from asm/<target>/**.s."""
    pat = re.compile(r'^glabel "?' + re.escape(func) + r'"?\s*$', re.M)
    for path in glob.glob(os.path.join(ROOT, 'asm', target, '**', '*.s'), recursive=True):
        text = open(path).read()
        m = pat.search(text)
        if not m:
            continue
        end = re.compile(r'^endlabel "?' + re.escape(func) + r'"?\s*$', re.M).search(text, m.end())
        body = text[m.start():end.end()]
        rel = os.path.relpath(path, os.path.join(ROOT, 'asm', target))
        unit = rel[:-2]
        if unit.startswith('data' + os.sep):
            unit = unit[5:]
        for suf in ('.sinit',):
            if unit.endswith(suf):
                unit = unit[:-len(suf)]
        return unit.replace(os.sep, '/'), body
    return None, None


def clean_asm(body):
    """Drop spimdisasm's address/bytes comments; keep labels and instructions."""
    out = []
    for line in body.split('\n'):
        line = re.sub(r'/\*\s*[0-9A-F]+ [0-9A-F]+ [0-9A-F]+\s*\*/\s*', '', line)
        out.append(line.rstrip())
    return '.section .text\n\n' + '\n'.join(out) + '\n'


def inline_includes(text, seen):
    """Replace #include "x" (resolved in include/) with the file's text."""
    def repl(m):
        name = m.group(1)
        for base in ('include',):
            p = os.path.join(ROOT, base, name)
            if os.path.exists(p):
                if p in seen:
                    return ''
                seen.add(p)
                inner = inline_includes(open(p, encoding='utf-8').read(), seen)
                return f'// ---- {base}/{name} ----\n{inner}\n// ---- end {base}/{name} ----'
        return m.group(0)  # system header: leave it (decomp.me will reject it)
    return re.sub(r'^#include\s+"([^"]+)"\s*$', repl, text, flags=re.M)


FUNC_START = re.compile(r'^[A-Za-z_][^;{}()\n]*\([^;{}]*\)\s*(const\s*)?$')


def split_cpp(text, func_plain):
    """(preamble before the first function definition, source of `func_plain`)."""
    lines = text.split('\n')
    first, mine = None, None
    i = 0
    while i < len(lines):
        if FUNC_START.match(lines[i]) and i + 1 < len(lines) and lines[i + 1].strip() == '{':
            # include the comment block right above the definition
            j = i
            while j > 0 and lines[j - 1].startswith('//'):
                j -= 1
            if first is None:
                first = j
            depth, k = 0, i + 1
            while k < len(lines):
                depth += lines[k].count('{') - lines[k].count('}')
                if depth == 0:
                    break
                k += 1
            if re.search(r'\b' + re.escape(func_plain) + r'\s*\(', lines[i]):
                mine = '\n'.join(lines[j:k + 1]) + '\n'
            i = k + 1
            continue
        i += 1
    pre = '\n'.join(lines[:first if first is not None else len(lines)])
    return pre, mine


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('func')
    ap.add_argument('--target', default='main')
    a = ap.parse_args()

    unit, body = find_asm(a.func, a.target)
    if not unit:
        sys.exit(f'{a.func}: not found in asm/{a.target}/ (use the mangled name)')
    plain = a.func.split('__')[0] or a.func
    out = os.path.join(ROOT, 'build', 'decompme', a.func)
    os.makedirs(out, exist_ok=True)
    open(os.path.join(out, 'target.s'), 'w', newline='\n').write(clean_asm(body))

    src = None
    for ext in ('.cpp', '.c', '.CPP'):
        p = os.path.join(ROOT, 'src', unit + ext)
        if os.path.exists(p):
            src = p
            break
    context, mine = '', None
    if src:
        pre, mine = split_cpp(open(src, encoding='utf-8').read(), plain)
        context = inline_includes(pre, set())
    else:
        context = '// No src/ file yet: start from docs/dwarf/' + unit + '.h\n'
    header = (f'// decomp.me context for {a.func} ({unit}.cpp)\n'
              f'// Generated by tools/decompme.py; self-contained (decomp.me uses -nostdinc).\n\n')
    open(os.path.join(out, 'context.cpp'), 'w', newline='\n').write(header + context.strip() + '\n')
    if mine:
        open(os.path.join(out, 'source.cpp'), 'w', newline='\n').write(mine)

    # Optimization from config/units.txt (default -O4,p) plus the project's base flags.
    # -lang c++: decomp.me saves the code as .c files, which would compile as C.
    opt = load_units().get(f'{a.target}:{unit}', '')
    flags = (opt if opt.startswith('-O') else '-O4,p') + ' -Cpp_exceptions off -RTTI off -str readonly -lang c++'
    readme = f'''decomp.me scratch for {a.func}

  Platform:        PlayStation 2
  Compiler:        {COMPILER}   (also worth trying: mwcps2-3.0.3-020716)
  Compiler flags:  {flags}
  Diff label:      {a.func}
  Target asm:      target.s
  Context:         context.cpp
  Starting source: {"source.cpp" if mine else "(none yet)"}

Original file: {unit}.cpp. Debug-info reference: docs/dwarf/{unit}.h
(types, locals in reverse declaration order, registers).
'''
    open(os.path.join(out, 'README.txt'), 'w', newline='\n').write(readme)
    print(f'wrote {os.path.relpath(out, ROOT)}/: target.s, context.cpp'
          + (', source.cpp' if mine else '') + ', README.txt')


if __name__ == '__main__':
    main()
