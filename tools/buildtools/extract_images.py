#!/usr/bin/env python3
"""Extract the bootable PS2 main ELF and MWo3 overlay .PRG binaries from the linked super-ELF."""
import argparse
import struct
import subprocess
from pathlib import Path

from tools.buildtools.elf_patcher import read_elf

MWO3_MAGIC = 0x336F574D
EE_RAM_LIMIT = 0x01FFE000  # 32 MB minus top kernel/stack margin used by ccHeap::InitFirst


def extract_images(full_elf: Path, main_elf: Path, data_dir: Path, objcopy: str, overlays: list[str]):
    raw = full_elf.read_bytes()
    elf = read_elf(raw)

    symtab = elf.get_section_by_name('.symtab')
    syms = {}
    if symtab:
        for sym in symtab.iter_symbols():
            if sym.name:
                syms[sym.name] = sym['st_value']

    data_dir.mkdir(parents=True, exist_ok=True)
    main_sec = elf.get_section_by_name('.main')
    if main_sec is None:
        raise SystemExit(f'{full_elf}: missing .main section')

    end_addr = syms.get('_end', 0)
    stack_size = syms.get('_stack_size', 0x8000)
    free_heap = EE_RAM_LIMIT - (end_addr + stack_size + 0x2000)

    print(f'Main ELF .main : addr=0x{main_sec["sh_addr"]:08X} size=0x{main_sec["sh_size"]:X} '
          f'entry=0x{elf["e_entry"]:08X}')
    print(f'Static end _end: 0x{end_addr:08X} ({end_addr / (1024 * 1024):.2f} MiB) | '
          f'Free ccHeap: {free_heap / (1024 * 1024):.2f} MiB')
    if free_heap < 8 * 1024 * 1024:
        raise SystemExit(f'Static footprint too large! Only {free_heap} bytes left for heap.')

    for name in overlays:
        sec = elf.get_section_by_name(f'.{name}')
        if sec is None:
            raise SystemExit(f'{full_elf}: missing overlay section .{name}')
        sec_addr = sec['sh_addr']
        bss_start = syms.get(f'_{name}_bss_start')
        if bss_start is None:
            raise SystemExit(f'{full_elf}: missing symbol _{name}_bss_start')
        file_size = bss_start - sec_addr
        sec_bytes = sec.data()
        if file_size > len(sec_bytes):
            # Pad with zeros if trailing init/data was SHT_NOBITS-adjacent
            prg_bytes = sec_bytes + b'\x00' * (file_size - len(sec_bytes))
        else:
            prg_bytes = sec_bytes[:file_size]

        magic, ovl_id, addr, sz_text, sz_data, sz_bss, init_start, init_end = struct.unpack_from('<8I', prg_bytes, 0)
        ovl_name = prg_bytes[0x20:0x40].split(b'\x00', 1)[0].decode('ascii', errors='replace')
        if magic != MWO3_MAGIC:
            raise SystemExit(f'.{name}: bad overlay magic 0x{magic:08X} (expected 0x{MWO3_MAGIC:08X})')
        if addr != sec_addr:
            raise SystemExit(f'.{name}: header address 0x{addr:08X} != section address 0x{sec_addr:08X}')
        if 0x40 + sz_text + sz_data != file_size:
            raise SystemExit(
                f'.{name}: header size 0x40 + 0x{sz_text:X} + 0x{sz_data:X} = 0x{0x40 + sz_text + sz_data:X} '
                f'!= file_size 0x{file_size:X}'
            )

        out_path = data_dir / f'{name.upper()}.PRG'
        out_path.write_bytes(prg_bytes)
        print(f'  Overlay {out_path.name:11s}: id={ovl_id} addr=0x{addr:08X} '
              f'file=0x{file_size:X} (text=0x{sz_text:X} data=0x{sz_data:X} bss=0x{sz_bss:X}) '
              f'ctors={(init_end - init_start) // 4} ({ovl_name})')

    # Produce the clean single-segment bootable PS2 main ELF (without overlapping overlay or DVP meta sections).
    cmd = [objcopy, '--strip-debug', '--remove-section=.DVP.overlay*']
    for name in overlays:
        cmd.extend(['--remove-section', f'.{name}'])
    cmd.extend([str(full_elf), str(main_elf)])
    subprocess.run(cmd, check=True)
    print(f'Wrote bootable PS2 ELF: {main_elf} ({main_elf.stat().st_size:,} bytes)')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--full-elf', type=Path, required=True)
    parser.add_argument('--main-elf', type=Path, required=True)
    parser.add_argument('--data-dir', type=Path, required=True)
    parser.add_argument('--objcopy', required=True)
    parser.add_argument('--overlays', nargs='+', required=True)
    args = parser.parse_args()
    extract_images(args.full_elf, args.main_elf, args.data_dir, args.objcopy, args.overlays)


if __name__ == '__main__':
    main()
