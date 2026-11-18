#!/usr/bin/env python3
"""Convert a native ee-dvp-as object for a GNU linker without PS2 VU relocations."""
import argparse
import struct
import subprocess
from pathlib import Path

from .elf_patcher import read_elf

R_MIPS_DVP_U15_S3 = 123


def resolve_vu_addresses(data):
    """Resolve IADDIU immediates in VU address space, independent of their EE load address."""
    data = bytearray(data)
    elf = read_elf(bytes(data))
    for section in elf.iter_sections():
        if section['sh_type'] != 'SHT_REL':
            continue
        symtab, target = elf.get_section(section['sh_link']), elf.get_section(section['sh_info'])
        for index, rel in enumerate(section.iter_relocations()):
            if rel['r_info_type'] != R_MIPS_DVP_U15_S3:
                continue
            at = target['sh_offset'] + rel['r_offset']
            word, = struct.unpack_from('<I', data, at)
            # The 15-bit immediate is split: bits 24-21 hold its top four bits.
            value = ((word >> 21 & 15) << 11 | word & 0x7FF) + (symtab.get_symbol(rel['r_info_sym'])['st_value'] >> 3)
            struct.pack_into('<I', data, at, word & ~0x01E007FF | (value >> 11 & 15) << 21 | value & 0x7FF)
            struct.pack_into('<I', data, section['sh_offset'] + index * section['sh_entsize'] + 4, 0)
    return bytes(data)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    args.output.write_bytes(resolve_vu_addresses(args.source.read_bytes()))
    # GNU ld requires local symbols to precede globals in the symbol table.
    subprocess.run(['mips-linux-gnu-objcopy', str(args.output)], check=True)


if __name__ == '__main__':
    main()
