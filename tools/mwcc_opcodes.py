#!/usr/bin/env python3
"""Extract mwccps2.exe's internal MIPS opcode table.

The compiler registers every machine instruction it can emit with a call to
its opcode-registration routine (0x48E800 in CodeWarrior PS2 3.0.1), passing
an index, mnemonic, operand format, encoding, flags, simulator name, unit
class and latency. This reads the pushed constants at every call site.

Usage: mwcc_opcodes.py <mwccps2.exe> <objdump -d -M intel output> > opcodes.tsv

Operand format: '=' defines, '+' reads and writes, ';' separates implicit
operands. s/t/d: GPR fields, S/T/D: FPR fields ('!' = double), i/j: immediates,
o(s): offset(base), p: branch target, a: jump address, h/H: HI/LO and HI1/LO1,
r: $ra.
"""
import re, struct, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from pe_strings import sections

REGISTER_FN = 'call   0x48e800'


def main():
    exe, asm = sys.argv[1], sys.argv[2]
    d = open(exe, 'rb').read()
    secs = sections(d)

    def cstr(va):
        for name, sva, roff, rsize in secs:
            if sva <= va < sva + rsize and name != '.text':
                b = d[roff + va - sva:roff + va - sva + 64]
                return b[:b.index(0)].decode('latin1') if 0 in b else None
        return None

    lines = open(asm).read().split('\n')
    rows = []
    for i, l in enumerate(lines):
        if REGISTER_FN not in l:
            continue
        pushes, j = [], i - 1
        while j > i - 40 and len(pushes) < 8:
            m = re.search(r'push   (0x[0-9a-f]+|e[a-z]{2})$', lines[j])
            if m:
                pushes.append(m.group(1))
            elif 'call' in lines[j] or 'ret' in lines[j]:
                break
            j -= 1
        if len(pushes) < 8 or not all(p.startswith('0x') for p in pushes):
            continue  # computed arguments (a few aliases); skip
        idx, name, fmt, enc, flags, sim, unit, lat = (int(p, 16) for p in pushes)
        rows.append((idx, cstr(name) or '', cstr(fmt) or '', enc, flags, cstr(sim) or '', unit, lat))
    print('index\tmnemonic\toperands\tencoding\tflags\tsim_name\tunit\tlatency')
    for r in sorted(rows):
        print(f'{r[0]}\t{r[1]}\t{r[2]}\t{r[3]:#010x}\t{r[4]:#x}\t{r[5]}\t{r[6]:#x}\t{r[7]}')


if __name__ == '__main__':
    main()
