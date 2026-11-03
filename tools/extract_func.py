#!/usr/bin/env python3
"""Copy one function out of a file's split assembly, for INCLUDE_ASM.

A source file keeps a function it can't match yet as
    #ifdef NON_MATCHING
    ...C body...
    #else
    INCLUDE_ASM("asm/nonmatchings/<unit>/<function>.s")
    #endif
and the build links this file's copy of the original assembly in its place.
The copy runs from the function's `nonmatching` line to the next function, so
it includes the alignment padding after it.

Usage: extract_func.py <unit asm (asm/<target>/<unit>.s)> <function> <out.s>
"""
import os, sys

PRELUDE = '.include "macro.inc"\n\n.set noat\n.set noreorder\n\n.section .text, "ax"\n\n'


def extract(src, func):
    lines = open(src, encoding='utf-8').read().split('\n')
    start = next((i for i, l in enumerate(lines)
                  if l.strip().split(',')[0] == f'nonmatching {func}'), None)
    if start is None:
        sys.exit(f'extract_func: {func} not found in {src}')
    end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith('nonmatching ')),
               len(lines))
    return PRELUDE + '\n'.join(lines[start:end]).rstrip() + '\n'


def main():
    src, func, out = sys.argv[1:]
    os.makedirs(os.path.dirname(out), exist_ok=True)
    open(out, 'w', encoding='utf-8', newline='\n').write(extract(src, func))


if __name__ == '__main__':
    main()
