#!/usr/bin/env python3
"""Make a Metrowerks PS2 object loadable by GNU binutils.

MWCC types its DWARF 1 sections (.debug, .line) as SHT_MIPS_DEBUG and its
.mwcats section with a vendor type. BFD's MIPS backend rejects both, so the
whole object is treated as generic ELF and cannot be linked. Retype them as
SHT_PROGBITS (the linker script discards them).

MWCC also marks its objects EABI64, while the assembled pieces are O64 (same
64-bit registers, o32 register names; see configure.py). ld refuses to mix
the two, so the ABI field is set to O64. Code and relocations are untouched.

With --globalize-funcs (used for objects linked into the game), every
file-local function is also made global. The game's own linker let other
files call a file's static functions (inlined wrappers in other files call
sysmem.cpp's static _ccMalloc); GNU ld only resolves globals.

Usage: mwfix.py [--globalize-funcs] <in.o> <out.o>
"""
import os, struct, subprocess, sys, tempfile

SHT_PROGBITS = 1
SHT_MIPS_DEBUG = 0x70000005
SHT_MWCATS = 0xCA2A82C2
EF_MIPS_ABI = 0x0000F000
E_MIPS_ABI_O64 = 0x00002000
STT_FUNC = 2
STB_LOCAL = 0


def fix(d):
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum = struct.unpack_from('<HH', d, 0x2e)
    for i in range(shnum):
        off = shoff + i * shentsize + 4
        typ, = struct.unpack_from('<I', d, off)
        if typ in (SHT_MIPS_DEBUG, SHT_MWCATS):
            struct.pack_into('<I', d, off, SHT_PROGBITS)
    flags, = struct.unpack_from('<I', d, 0x24)
    struct.pack_into('<I', d, 0x24, (flags & ~EF_MIPS_ABI) | E_MIPS_ABI_O64)


def local_functions(d):
    """Names of defined STB_LOCAL STT_FUNC symbols."""
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum = struct.unpack_from('<HH', d, 0x2e)
    sh = [struct.unpack_from('<10I', d, shoff + i * shentsize) for i in range(shnum)]
    names = []
    for s in sh:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        strtab = sh[s[6]]
        for j in range(s[5] // 16):
            no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, s[4] + j * 16)
            if info & 0xf == STT_FUNC and info >> 4 == STB_LOCAL and shndx != 0:
                names.append(d[strtab[4] + no:d.index(b'\0', strtab[4] + no)].decode('latin1'))
    return names


def main():
    args = sys.argv[1:]
    globalize = '--globalize-funcs' in args
    args = [a for a in args if a != '--globalize-funcs']
    src, dst = args
    d = bytearray(open(src, 'rb').read())
    assert d[:4] == b'\x7fELF' and d[4] == 1 and d[5] == 1, 'expected a 32-bit little-endian ELF'
    fix(d)
    open(dst, 'wb').write(d)
    if globalize:
        names = local_functions(d)
        if names:
            with tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False) as f:
                f.write('\n'.join(names) + '\n')
            try:
                subprocess.check_call(['mips-linux-gnu-objcopy', f'--globalize-symbols={f.name}', dst])
            finally:
                os.unlink(f.name)


if __name__ == '__main__':
    main()
