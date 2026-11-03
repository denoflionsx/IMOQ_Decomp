#!/usr/bin/env python3
"""Extract code files from the retail ISO and slice them into split inputs.

Usage: extract.py <iso> <outdir>

Produces in <outdir>:
  SLUS_202.67          the original ELF
  main.bin             loaded bytes of the ELF's `main` section (vram 0x100000)
  GCMN.PRG, ...        the four overlay files as stored on disc
"""
import hashlib, os, struct, sys

SECTOR = 2048
WANTED = {'SLUS_202.67', 'DATA/GCMN.PRG', 'DATA/DEMO.PRG', 'DATA/DESKTOP.PRG', 'DATA/TOPPAGE.PRG'}
ISO_SHA1 = 'b0956193524f51a704a3057f91346c2d2528020c'


def walk(f, lba, size, prefix=''):
    f.seek(lba * SECTOR)
    data = f.read(size)
    p = 0
    while p < len(data):
        n = data[p]
        if n == 0:  # records never straddle sectors; skip to next one
            p = (p // SECTOR + 1) * SECTOR
            continue
        ext, = struct.unpack_from('<I', data, p + 2)
        ln, = struct.unpack_from('<I', data, p + 10)
        flags = data[p + 25]
        name = data[p + 33:p + 33 + data[p + 32]]
        p += n
        if name in (b'\0', b'\1'):
            continue
        name = name.decode('ascii').split(';')[0]
        if flags & 2:
            yield from walk(f, ext, ln, prefix + name + '/')
        else:
            yield prefix + name, ext, ln


def main():
    iso, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    with open(iso, 'rb') as f:
        f.seek(16 * SECTOR)
        pvd = f.read(SECTOR)
        assert pvd[1:6] == b'CD001', 'not an ISO9660 image'
        root = pvd[156:156 + 34]
        rlba, = struct.unpack_from('<I', root, 2)
        rlen, = struct.unpack_from('<I', root, 10)
        for path, lba, ln in walk(f, rlba, rlen):
            if path not in WANTED:
                continue
            f.seek(lba * SECTOR)
            dst = os.path.join(out, os.path.basename(path))
            with open(dst, 'wb') as o:
                o.write(f.read(ln))
            print(f'extracted {path} ({ln} bytes)')

    # Slice the loadable `main` section out of the ELF.
    elf = open(os.path.join(out, 'SLUS_202.67'), 'rb').read()
    phoff, = struct.unpack_from('<I', elf, 0x1c)
    _, off, vaddr, _, filesz, memsz, _, _ = struct.unpack_from('<8I', elf, phoff)
    assert vaddr == 0x100000
    with open(os.path.join(out, 'main.bin'), 'wb') as o:
        o.write(elf[off:off + filesz])
    print(f'main.bin: {filesz:#x} bytes, sha1 {hashlib.sha1(elf[off:off + filesz]).hexdigest()}')


if __name__ == '__main__':
    main()
