#!/usr/bin/env python3
"""Find 32-bit little-endian values (pointers) in a PE's data sections.

Usage: pe_xref.py <exe> <hexaddr> [...]  -> "where<TAB>value" lines
"""
import struct, sys
sys.path.insert(0, __import__('os').path.dirname(__file__))
from pe_strings import sections


def main():
    d = open(sys.argv[1], 'rb').read()
    want = {int(a, 16) for a in sys.argv[2:]}
    for name, va, roff, rsize in sections(d):
        if name == '.text':
            continue
        for i in range(0, rsize - 3, 1):
            v, = struct.unpack_from('<I', d, roff + i)
            if v in want:
                print(f'{va + i:08x}\t{v:08x}\t{name}')


if __name__ == '__main__':
    main()
