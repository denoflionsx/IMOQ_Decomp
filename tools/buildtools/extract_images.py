#!/usr/bin/env python3
"""Split the linked ELF into the boot program and MWo3 overlays."""
import argparse
import struct
import subprocess
from pathlib import Path

MWO3_MAGIC = 0x336F574D
EE_RAM_LIMIT = 0x01FFE000  # 32 MB minus top kernel/stack margin used by ccHeap::InitFirst
PT_LOAD = 1
SHT_SYMTAB = 2
SHT_NOBITS = 8


def check_elf32(raw: bytes):
    if len(raw) < 52 or raw[:6] != b'\x7fELF\x01\x01':
        raise ValueError('expected a 32-bit little-endian ELF')


def read_first_load_segment(raw: bytes) -> bytes:
    check_elf32(raw)
    offset, stride, count = struct.unpack_from('<I10xHH', raw, 28)
    for index in range(count):
        kind, start, size = struct.unpack_from('<II8xI', raw, offset + index * stride)
        if kind == PT_LOAD:
            if start + size > len(raw):
                raise ValueError('truncated PT_LOAD segment')
            return raw[start:start + size]
    raise ValueError('ELF has no PT_LOAD segment')


def parse_elf32(raw: bytes):
    check_elf32(raw)
    entry, offset, stride, count, names = struct.unpack_from('<I4xI10xHHH', raw, 24)
    headers = [struct.unpack_from('<10I', raw, offset + index * stride) for index in range(count)]

    def contents(index):
        header = headers[index]
        start, size = header[4:6]
        if header[1] == SHT_NOBITS:
            return b''
        if start + size > len(raw):
            raise ValueError(f'truncated ELF section {index}')
        return raw[start:start + size]

    def cstr(table, offset):
        end = table.index(b'\0', offset)
        return table[offset:end].decode('ascii', errors='replace')

    labels = contents(names)
    sections = {}
    symbols = {}
    for index, (label, kind, _, address, start, size, link, _, _, step) in enumerate(headers):
        data = contents(index)
        sections[cstr(labels, label)] = {'sh_addr': address, 'sh_offset': start, 'sh_size': size, 'data': data}
        if kind == SHT_SYMTAB and step >= 16:
            strings = contents(link)
            for pos in range(0, size, step):
                name, value = struct.unpack_from('<II', data, pos)
                if name and (symbol := cstr(strings, name)):
                    symbols[symbol] = value
    return entry, sections, symbols


def extract_images(full_elf: Path, main_elf: Path, data_dir: Path, objcopy: str, overlays: list[str]):
    e_entry, sections, syms = parse_elf32(full_elf.read_bytes())

    data_dir.mkdir(parents=True, exist_ok=True)
    main_sec = sections.get('.main')
    if main_sec is None:
        raise SystemExit(f'{full_elf}: missing .main section')

    if '_end' not in syms:
        raise SystemExit(f'{full_elf}: missing symbol _end')
    end_addr = syms['_end']
    stack_size = syms.get('_stack_size', 0x8000)
    free_heap = EE_RAM_LIMIT - (end_addr + stack_size + 0x2000)

    print(f'Main ELF .main : addr=0x{main_sec["sh_addr"]:08X} size=0x{main_sec["sh_size"]:X} '
          f'entry=0x{e_entry:08X}')
    print(f'Static end _end: 0x{end_addr:08X} ({end_addr / (1024 * 1024):.2f} MiB) | '
          f'Free ccHeap: {free_heap / (1024 * 1024):.2f} MiB')
    if free_heap < 8 * 1024 * 1024:
        raise SystemExit(f'Static footprint too large! Only {free_heap} bytes left for heap.')

    for name in overlays:
        sec = sections.get(f'.{name}')
        if sec is None:
            raise SystemExit(f'{full_elf}: missing overlay section .{name}')
        sec_addr = sec['sh_addr']
        bss_start = syms.get(f'_{name}_bss_start')
        if bss_start is None:
            raise SystemExit(f'{full_elf}: missing symbol _{name}_bss_start')
        file_size = bss_start - sec_addr
        data = sec['data']
        if len(data) < 0x40 or not 0x40 <= file_size <= EE_RAM_LIMIT:
            raise SystemExit(f'.{name}: invalid overlay size {file_size}')

        magic, ovl_id, addr, sz_text, sz_data, sz_bss, init_start, init_end = struct.unpack_from('<8I', data)
        ovl_name = data[0x20:0x40].split(b'\0', 1)[0].decode('ascii', errors='replace')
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
        # Fill any alignment gap before BSS.
        out_path.write_bytes(data[:file_size].ljust(file_size, b'\0'))
        print(f'  Overlay {out_path.name:11s}: id={ovl_id} addr=0x{addr:08X} '
              f'file=0x{file_size:X} (text=0x{sz_text:X} data=0x{sz_data:X} bss=0x{sz_bss:X}) '
              f'ctors={(init_end - init_start) // 4} ({ovl_name})')

    cmd = [objcopy, '--strip-debug', '--remove-section=.DVP.overlay*']
    for name in overlays:
        cmd.extend(['--remove-section', f'.{name}'])
    subprocess.run([*cmd, full_elf, main_elf], check=True)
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
