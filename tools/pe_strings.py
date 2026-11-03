#!/usr/bin/env python3
"""List printable strings in a PE file with their virtual addresses.

Usage: pe_strings.py <exe> [min_len]   -> "VA<TAB>section<TAB>string" lines
"""
import struct, sys


def sections(d):
    pe, = struct.unpack_from('<I', d, 0x3c)
    nsec, = struct.unpack_from('<H', d, pe + 6)
    optsz, = struct.unpack_from('<H', d, pe + 20)
    base, = struct.unpack_from('<I', d, pe + 24 + 28)
    out = []
    for i in range(nsec):
        o = pe + 24 + optsz + i * 40
        name = d[o:o + 8].rstrip(b'\0').decode()
        vsize, va, rsize, roff = struct.unpack_from('<IIII', d, o + 8)
        out.append((name, base + va, roff, rsize))
    return out


def main():
    d = open(sys.argv[1], 'rb').read()
    n = int(sys.argv[2]) if len(sys.argv) > 2 else 4
    for name, va, roff, rsize in sections(d):
        if name == '.text':
            continue
        blob = d[roff:roff + rsize]
        i = 0
        while i < len(blob):
            j = i
            while j < len(blob) and (32 <= blob[j] < 127 or blob[j] in (9, 10)):
                j += 1
            if j - i >= n and j < len(blob) and blob[j] == 0:
                s = blob[i:j].decode('latin1').replace('\n', '\n').replace('\t', '\t')
                print(f'{va + i:08x}\t{name}\t{s}')
            i = j + 1


if __name__ == '__main__':
    main()
