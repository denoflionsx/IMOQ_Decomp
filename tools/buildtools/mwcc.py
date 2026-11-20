#!/usr/bin/env python3
"""Run MWCC with mwccgap fallbacks."""
import argparse
import re
import struct
import sys
import tempfile
from io import StringIO
from pathlib import Path

from tools.setup import MWCC_TOOLCHAINS, compiler_matches
from .elf_patcher import CROSS, bind_local_data_names, fix, make_undefined, objcopy, read_elf, read_symbol_names, rename_sections, restore_alignment, symbols
from .mwcc_run import run as run_mwcc, write_depfile


def source_lines(path, dependencies):
    """Expand included implementations for mwccgap, keeping paths and lines."""
    dependencies.add(path)
    for number, line in enumerate(path.read_text().splitlines(keepends=True), 1):
        include = re.fullmatch(r'\s*#include\s+"([^"]+\.(?:c|cpp))"\s*', line, re.I)
        if include:
            child = path.parent / include.group(1)
            if not child.is_file():
                child = Path('src', include.group(1))
            yield f'#line 1 "{child.as_posix()}"\n'
            yield from source_lines(child, dependencies)
            yield f'#line {number + 1} "{path.as_posix()}"\n'
        else:
            yield line


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True)
    parser.add_argument('--msl-layout', action='store_true')
    parser.add_argument('--wibo', required=True)
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--raw', required=True, type=Path)
    parser.add_argument('--asm-output', type=Path, help='mwccgap object for a partially decompiled unit')
    parser.add_argument('--symbol-names', type=Path, action='append', default=[])
    parser.add_argument('flags', nargs=argparse.REMAINDER)
    args = parser.parse_args()
    args.source = args.source.resolve().relative_to(Path.cwd())
    profile = next((p for p in MWCC_TOOLCHAINS.values() if args.compiler in (p['compiler'], p.get('recomp'))), None)
    if profile is None or not compiler_matches(Path(args.compiler), profile):
        parser.exit(1, 'MWCC checksum mismatch; run tools/setup.py\n')
    flags = args.flags[1:] if args.flags[:1] == ['--'] else args.flags
    for output in (args.raw, args.output, args.asm_output):
        if output is not None:
            output.parent.mkdir(parents=True, exist_ok=True)
    if args.source.suffix.lower() == '.cpp':
        flags += ['-lang', 'c++']

    dependencies = set()

    def compile_file(source):
        source = source.resolve().relative_to(Path.cwd())
        parent = '/tmp' if args.msl_layout else args.raw.parent
        with tempfile.TemporaryDirectory(dir=parent) as temporary:
            directory = Path(temporary)
            if args.msl_layout:
                from .mwcc_msl import compile_msl
                dependencies.update(compile_msl(args.compiler, flags, source, directory))
            else:
                # Wibo needs relative paths when the checkout path contains spaces.
                directory = directory.relative_to(Path.cwd())
                dependencies.update(run_mwcc([args.wibo, args.compiler, *flags, '-MD', '-o', str(directory), str(source)],
                                             directory / (source.stem + '.d')))
            data = (directory / (source.stem + '.o')).read_bytes()
        if args.asm_output:
            args.asm_output.with_suffix('.raw.o').write_bytes(data)
        if source == args.source:
            args.raw.write_bytes(data)
            diagnostic = bytearray(data)
            fix(diagnostic)
            args.output.write_bytes(diagnostic)
        return data

    if args.asm_output:
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'mwccgap'))
        from mwccgap import mwccgap

        class Compiler(mwccgap.Compiler):
            def compile_file(self, source):
                return compile_file(source)

        mwccgap.Compiler = Compiler
        undefined = set()
        alignment = {}
        imported_data = {}

        class Assembler(mwccgap.Assembler):
            def assemble_file(self, source):
                data = super().assemble_file(source)
                elf = read_elf(data)
                sections = {index: '.rodata' for index, section in enumerate(elf.iter_sections())
                            if section.name in ('.data', '.bss', '.sdata', '.sbss') and section['sh_size']}
                jump_entries = {}
                for section in elf.iter_sections():
                    if section['sh_type'] != 'SHT_REL' or elf.get_section(section['sh_info']).name != '.rodata':
                        continue
                    table = elf.get_section(section['sh_link'])
                    for relocation in section.iter_relocations():
                        target = table.get_symbol(relocation['r_info_sym'])['st_shndx']
                        if isinstance(target, int) and elf.get_section(target).name == '.text':
                            jump_entries.setdefault(section['sh_info'], set()).add(relocation['r_offset'])
                for _, symbol in symbols(elf):
                    index = symbol['st_shndx']
                    if index == 'SHN_UNDEF':
                        undefined.add(symbol.name)
                    elif isinstance(index, int) and elf.get_section(index).name in ('.rodata', '.data', '.bss', '.sdata', '.sbss'):
                        section = elf.get_section(index)
                        jump_table = any(symbol['st_value'] <= offset < symbol['st_value'] + symbol['st_size']
                                         for offset in jump_entries.get(index, ()))
                        # MWCC aligns jump tables and objects of 16+ bytes to 16.
                        minimum = 16 if jump_table or symbol['st_size'] >= 16 else 8
                        if section.name in ('.sdata', '.sbss'):
                            alignment[symbol.name] = section['sh_addralign']
                        else:
                            alignment[symbol.name] = max(minimum, section['sh_addralign'])
                        if index in sections:
                            imported_data[symbol.name] = (section.name, section['sh_type'], section['sh_flags'])
                if sections:
                    data = bytearray(data)
                    # Zero bytes for transplanted NOBITS data.
                    for index in sections:
                        section = elf.get_section(index)
                        if section['sh_type'] == 'SHT_NOBITS':
                            offset = elf['e_shoff'] + index * elf['e_shentsize']
                            struct.pack_into('<I', data, offset + 4, 1)  # SHT_PROGBITS
                            struct.pack_into('<I', data, offset + 16, len(data))
                            data += bytes(section['sh_size'])
                    sections.update({index: '.rel.rodata' for index, section in enumerate(elf.iter_sections())
                                     if section['sh_type'] == 'SHT_REL' and section['sh_info'] in sections})
                    rename_sections(data, sections)
                return bytes(data)

        mwccgap.Assembler = Assembler
        preprocess = mwccgap.Preprocessor.preprocess_s_file

        def preprocess_assembly(function, file):
            # Upstream skips these annotations only outside rodata.
            lines = []
            for line in file:
                if re.fullmatch(r'\s*(?:nonmatching .*|/\*.*\*/)\s*', line):
                    continue
                space = re.search(r'\.space\s+(\S+)', line)
                lines.append('/* BSS */ .byte 0\n' * int(space[1], 0) if space else
                             re.sub(r'\.section \.(?:data|bss|sdata|sbss)', '.section .rodata', line))
            return preprocess(function, StringIO(''.join(lines)))

        mwccgap.Preprocessor.preprocess_s_file = staticmethod(preprocess_assembly)
        preprocess_source = mwccgap.Preprocessor.preprocess_c_file

        def preprocess_unit(self, file):
            lines, includes = preprocess_source(self, StringIO(''.join(source_lines(Path(file.name), dependencies))))
            dependencies.update(path for path, _ in includes)
            return lines, includes

        mwccgap.Preprocessor.preprocess_c_file = preprocess_unit
        mwccgap.process_c_file(args.source, args.asm_output, as_path=CROSS + 'as',
                              as_march='r5900', as_mabi='o64', as_flags=['-G0', '-no-pad-sections', '-mno-pdr', '-mno-branch-relocs'],
                              macro_inc_path=Path('include/macro.inc'))
        data = bytearray(args.asm_output.read_bytes())
        original = args.asm_output.with_suffix('.raw.o').read_bytes()
        restore_alignment(data, original, alignment)
        defined = set()
        for _, symbol in symbols(read_elf(original)):
            if symbol['st_shndx'] != 'SHN_UNDEF':
                name = symbol.name.removeprefix(mwccgap.FUNCTION_PREFIX).replace(mwccgap.SYMBOL_DOLLAR, mwccgap.DOLLAR_SIGN)
                if name.startswith(mwccgap.SYMBOL_AT):
                    name = '@' + name.removeprefix(mwccgap.SYMBOL_AT)
                defined.add(name)
        # Upstream treats every rodata relocation as a local label.
        elf = read_elf(data)
        sections = {}
        for offset, symbol in symbols(elf):
            if symbol.name in undefined and symbol.name not in defined:
                make_undefined(data, offset)
            if symbol.name in imported_data and isinstance(symbol['st_shndx'], int):
                sections[symbol['st_shndx']] = imported_data[symbol.name]
        if sections:
            for index, (_, kind, flags) in sections.items():
                offset = elf['e_shoff'] + index * elf['e_shentsize']
                struct.pack_into('<II', data, offset + 4, 8 if kind == 'SHT_NOBITS' else 1, flags)
            renamed = {index: name for index, (name, _, _) in sections.items()}
            renamed.update({index: '.rel' + sections[section['sh_info']][0] for index, section in enumerate(elf.iter_sections())
                            if section['sh_type'] == 'SHT_REL' and section['sh_info'] in sections})
            rename_sections(data, renamed)
        names = read_symbol_names(args.symbol_names)
        bound_local_names = bind_local_data_names(data, names)
        args.asm_output.write_bytes(data)
        local = bound_local_names | {symbol.name for _, symbol in symbols(read_elf(data))
                 if symbol.name in alignment and names.get(symbol.name, symbol.name).startswith('@')
                 and symbol['st_shndx'] != 'SHN_UNDEF' and symbol['st_info']['bind'] != 'STB_LOCAL'}
        if local:
            objcopy(args.asm_output, [argument for name in sorted(local) for argument in ('--localize-symbol', name)])
    else:
        compile_file(args.source)
    dependencies.update([Path('include/macro.inc'), Path('include/gte_macros.inc')])
    write_depfile(args.output, dependencies)


if __name__ == '__main__':
    main()
