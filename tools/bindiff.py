#!/usr/bin/env python3
"""Show where a rebuilt binary differs from the original.

Usage: bindiff.py <built.bin> <orig.bin> [--vram 0x100000] [--map build/main.map] [-n 20]
Prints differing ranges (merged when closer than 16 bytes) with the object
file that covers each range according to the linker map.
"""
import argparse, bisect, re


def map_objects(path):
    """[(vram, size, object)] from a GNU ld map file."""
    out = []
    pat = re.compile(r'^ (\.\S+)?\s*0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+\.o)$')
    pending = None
    for line in open(path):
        line = line.rstrip('\n')
        m = pat.match(line)
        if m:
            out.append((int(m.group(2), 16), int(m.group(3), 16), m.group(4)))
            continue
        m = re.match(r'^ (\.\S+)$', line)
        pending = m.group(1) if m else None
    return sorted(o for o in out if o[1])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('built')
    ap.add_argument('orig')
    ap.add_argument('--vram', type=lambda x: int(x, 0), default=0x100000)
    ap.add_argument('--map')
    ap.add_argument('-n', type=int, default=20)
    a = ap.parse_args()
    b, o = open(a.built, 'rb').read(), open(a.orig, 'rb').read()
    if len(b) != len(o):
        print(f'size differs: built {len(b):#x}, orig {len(o):#x}')
    objs = map_objects(a.map) if a.map else []
    starts = [x[0] for x in objs]
    ranges = []
    for i in range(min(len(b), len(o))):
        if b[i] != o[i]:
            if ranges and i - ranges[-1][1] < 16:
                ranges[-1][1] = i + 1
            else:
                ranges.append([i, i + 1])
    print(f'{len(ranges)} differing ranges')
    for lo, hi in ranges[:a.n]:
        v = lo + a.vram
        where = ''
        j = bisect.bisect_right(starts, v) - 1
        if j >= 0 and v < objs[j][0] + objs[j][1]:
            where = f'{objs[j][2]} +{v - objs[j][0]:#x}'
        print(f'  {v:08x}-{hi + a.vram:08x} ({hi - lo:#x} bytes) {where}')
        print(f'      built {b[lo:min(hi, lo + 16)].hex()}  orig {o[lo:min(hi, lo + 16)].hex()}')


if __name__ == '__main__':
    main()
