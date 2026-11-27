#!/usr/bin/env python3
"""Extract the bootable PS2 main ELF and MWo3 overlay .PRG binaries from the linked super-ELF."""
import argparse
import struct
import subprocess
from pathlib import Path

MWO3_MAGIC = 0x336F574D
EE_RAM_LIMIT = 0x01FFE000  # 32 MB minus top kernel/stack margin used by ccHeap::InitFirst
PT_LOAD = 1
SHT_SYMTAB = 2


def read_first_load_segment(raw: bytes) -> bytes:
    """Return the file payload of the first PT_LOAD segment from a 32-bit LE ELF."""
    if raw[:6] != b'\x7fELF\x01\x01':
        raise ValueError('expected a 32-bit little-endian ELF')
    e_phoff, _, _, _, e_phentsize, e_phnum = struct.unpack_from('<IIIHHH', raw, 28)
    for i in range(e_phnum):
        p_type, p_offset, _, _, p_filesz = struct.unpack_from('<5I', raw, e_phoff + i * e_phentsize)
        if p_type == PT_LOAD:
            return raw[p_offset:p_offset + p_filesz]
    raise ValueError('ELF has no PT_LOAD segment')


def parse_elf32(raw: bytes):
    """Parse entry point, named sections, and symbol table from a 32-bit LE ELF."""
    if raw[:6] != b'\x7fELF\x01\x01':
        raise ValueError('expected a 32-bit little-endian ELF')
    e_entry, _, e_shoff, _, _, _, _, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('<IIIIHHHHHH', raw, 24)

    sh_headers = [
        struct.unpack_from('<10I', raw, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr_off = sh_headers[e_shstrndx][4]
    shstr_sz = sh_headers[e_shstrndx][5]
    shstrtab = raw[shstr_off:shstr_off + shstr_sz]

    def cstr(table: bytes, off: int) -> str:
        end = table.find(b'\x00', off)
        return table[off:end if end >= 0 else len(table)].decode('ascii', errors='replace')

    sections = {}
    syms = {}
    for sh_name, sh_type, _, sh_addr, sh_offset, sh_size, sh_link, _, _, sh_entsize in sh_headers:
        name = cstr(shstrtab, sh_name)
        sections[name] = {
            'sh_addr': sh_addr,
            'sh_offset': sh_offset,
            'sh_size': sh_size,
            'data': raw[sh_offset:sh_offset + sh_size] if sh_type != 8 else b'',
        }
        if sh_type == SHT_SYMTAB and sh_entsize >= 16:
            str_off = sh_headers[sh_link][4]
            str_sz = sh_headers[sh_link][5]
            strtab = raw[str_off:str_off + str_sz]
            for off in range(sh_offset, sh_offset + sh_size, sh_entsize):
                st_name, st_value = struct.unpack_from('<II', raw, off)
                if st_name:
                    sym_name = cstr(strtab, st_name)
                    if sym_name:
                        syms[sym_name] = st_value

    return e_entry, sections, syms


def extract_images(full_elf: Path, main_elf: Path, data_dir: Path, objcopy: str, overlays: list[str]):
    raw = full_elf.read_bytes()
    e_entry, sections, syms = parse_elf32(raw)

    data_dir.mkdir(parents=True, exist_ok=True)
    main_sec = sections.get('.main')
    if main_sec is None:
        raise SystemExit(f'{full_elf}: missing .main section')

    end_addr = syms.get('_end', 0)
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
        sec_bytes = sec['data']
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
