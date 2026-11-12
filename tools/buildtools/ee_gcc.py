#!/usr/bin/env python3
"""Compile C units with the pinned EE GCC and GNU assembler."""
import argparse
import json
import re
import struct
import subprocess
import sys
import tempfile
from io import StringIO
from pathlib import Path

from tools.setup import GCC_TOOLCHAINS, file_matches
from .elf_patcher import (CROSS, bind_local_data_names, fix, make_undefined, objcopy, read_elf, read_symbol_names,
                          rename_sections, restore_alignment, restore_names, symbols)
from .mwcc import source_lines


def keep_rodata_order(assembly):
    # With -fdata-sections, placeholder rodata gets sections of its own, while string literals share `.rdata`.
    # Every section is later renamed `.rodata` and linked in header order, which puts the placeholders after
    # all of the unit's literals. Literals that follow a placeholder go to new subsections instead; sections
    # are created in order of first appearance, so the linked `.rodata` keeps source order.
    lines = assembly.read_text().split('\n')
    chunk = 0
    for i, line in enumerate(lines):
        directive = line.strip()
        if directive.startswith('.section') and directive.split()[1].split(',')[0].startswith('.rodata.'):
            chunk += 1
        elif directive == '.rdata' and chunk:
            lines[i] = f'\t.section .rodata.~literals{chunk},"a",@progbits'
    assembly.write_text('\n'.join(lines))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True)
    parser.add_argument('--cpp', required=True)
    parser.add_argument('--assembler', required=True)
    parser.add_argument('--assembler-cpu', choices=('4000', '5900'), default='5900')
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--raw', required=True, type=Path)
    parser.add_argument('--asm-output', type=Path, help='mwccgap object for a partially decompiled unit')
    parser.add_argument('--symbol-names', type=Path, action='append', default=[], help='canonical names for the compiler-only comparison copy')
    parser.add_argument('flags', nargs=argparse.REMAINDER)
    args = parser.parse_args()
    profile = next((p for p in GCC_TOOLCHAINS.values() if p['compiler'] == args.compiler and p['cpp'] == args.cpp), None)
    assembler_profile = next((p for p in GCC_TOOLCHAINS.values() if p['assembler'] == args.assembler), None)
    if profile is None or assembler_profile is None:
        parser.exit(1, 'Unknown EE GCC toolchain\n')
    for tool in ('compiler', 'cpp', 'assembler'):
        selected = assembler_profile if tool == 'assembler' else profile
        path, expected = selected[tool], selected[tool + '_hash']
        if not file_matches(Path(path), expected):
            parser.exit(1, 'EE GCC checksum mismatch; run tools/setup.py\n')
    for selected in (profile, assembler_profile):
        for path, expected in selected.get('support_hashes', {}).items():
            if not file_matches(Path(selected['root'], path), expected):
                parser.exit(1, 'EE GCC runtime checksum mismatch; run tools/setup.py\n')
    flags = args.flags[1:] if args.flags[:1] == ['--'] else args.flags
    for output in (args.output, args.raw):
        output.parent.mkdir(parents=True, exist_ok=True)
    cpp_flags = [flag for flag in flags if flag.startswith('-D')]
    flags = [flag for flag in flags if not flag.startswith('-D')]
    cpp = [args.cpp, *('-D' + define for define in profile['cpp_defines']), *cpp_flags, '-DM2CTX', '-Iinclude']
    dependencies = subprocess.check_output([*cpp, '-MM', str(args.source)], text=True)
    placeholder = None

    def compile_file(source):
        nonlocal placeholder
        with tempfile.TemporaryDirectory(dir=args.raw.parent) as temporary:
            directory = Path(temporary).relative_to(Path.cwd())
            preprocessed = directory / 'source.i'
            assembly = directory / 'source.s'
            raw = directory / 'source.o'
            subprocess.run([*cpp, str(source), str(preprocessed)], check=True)
            partial_flags = ['-ffunction-sections', '-fdata-sections'] if args.asm_output else []
            subprocess.run([args.compiler, '-quiet', *flags, *partial_flags, str(preprocessed), '-o', str(assembly)], check=True)
            if args.asm_output:
                keep_rodata_order(assembly)
            assembler_flags = ['-g'] if '-g' in flags else []
            subprocess.run([args.assembler, '-EL', '-mcpu=' + args.assembler_cpu, '-mips3', '-G0', *assembler_flags,
                            '-o', str(raw), str(assembly)], check=True)
            original = raw.read_bytes()
        diagnostic = bytearray(original)
        fix(diagnostic)
        if args.asm_output:
            # Upstream expects a separate identically named section per function/object.
            elf = read_elf(diagnostic)
            renamed = {}
            defined_sections = {symbol['st_shndx'] for _, symbol in symbols(elf)
                                if symbol['st_info']['type'] in ('STT_FUNC', 'STT_OBJECT')}
            for index, section in enumerate(elf.iter_sections()):
                if section['sh_type'] == 'SHT_RELA':
                    if section['sh_size']:
                        raise ValueError('mwccgap does not support nonempty RELA sections')
                    offset = elf['e_shoff'] + index * elf['e_shentsize']
                    struct.pack_into('<I', diagnostic, offset + 4, 1)  # Empty vendor RELA container.
                    struct.pack_into('<III', diagnostic, offset + 24, 0, 0, 1)
                    struct.pack_into('<I', diagnostic, offset + 36, 0)
                    renamed[index] = '.discard'
                if (section.name in ('.text', '.data', '.bss', '.rodata', '.sdata', '.sbss')
                        and not section['sh_size'] and index not in defined_sections):
                    renamed[index] = '.discard'
                for name in ('.text', '.rodata', '.data', '.bss', '.sdata', '.sbss'):
                    if section.name.startswith(name + '.'):
                        renamed[index] = name
                    elif section.name.startswith('.rel' + name + '.'):
                        renamed[index] = '.rel' + name
            rename_sections(diagnostic, renamed)
        if source == args.source:
            args.raw.write_bytes(original)
            args.output.write_bytes(diagnostic)
            restore_names(args.output, read_symbol_names(args.symbol_names))
        else:
            args.asm_output.with_suffix('.raw.o').write_bytes(original)
            placeholder = diagnostic
        return diagnostic

    if args.asm_output:
        args.asm_output.parent.mkdir(parents=True, exist_ok=True)
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'mwccgap'))
        from mwccgap import mwccgap

        class Compiler(mwccgap.Compiler):
            def compile_file(self, source):
                return compile_file(source)

        mwccgap.Compiler = Compiler
        preprocess = mwccgap.Preprocessor.preprocess_s_file

        def preprocess_assembly(function, file):
            # Upstream skips Splat annotations only outside rodata.
            lines = [line for line in file if not line.strip().startswith('nonmatching ')
                     and re.sub(r'/\*.*?\*/', '', line).strip()]
            return preprocess(function, StringIO(''.join(lines)))

        mwccgap.Preprocessor.preprocess_s_file = staticmethod(preprocess_assembly)
        preprocess_source = mwccgap.Preprocessor.preprocess_c_file
        included = set()

        def preprocess_unit(self, file):
            lines, includes = preprocess_source(self, StringIO(''.join(source_lines(Path(file.name), included))))
            included.update(path for path, _ in includes)

            def gcc_placeholder(match):
                name = match[1]
                size = 4 * match[2].count('nop')
                assembly = (f'.section .text.{name},"ax",@progbits\n.align 3\n.globl {name}\n'
                            f'.type {name},@function\n{name}:\n.space {size}\n.size {name},.-{name}\n')
                # GCC emits initialized arrays after all functions; upstream expects rodata right after its text.
                # Keep the word alignment GCC gives char arrays.
                for static, symbol, size in re.findall(r'(static )?const unsigned char (\w+)\[(\d+)\] = \{(?:0, )*\};', match[3]):
                    binding = '' if static else f'.globl {symbol}\n'
                    assembly += (f'.section .rodata.{symbol},"a",@progbits\n.align 3\n{binding}.type {symbol},@object\n'
                                 f'{symbol}:\n.space {size}\n.size {symbol},{size}\n')
                return '__asm__(' + json.dumps(assembly + '.text\n') + ');'

            # Translate only upstream's explicit placeholders; it performs the transplant.
            placeholder_rodata = r'(?:\s*(?:static )?const unsigned char \w+\[\d+\] = \{(?:0, )*\};)*'
            text = re.sub(r'asm void (mwccgap_\w+)\(\) \{\s*((?:nop\s*)+)\}(' + placeholder_rodata + ')', gcc_placeholder, '\n'.join(lines))
            return text.splitlines(), includes

        mwccgap.Preprocessor.preprocess_c_file = preprocess_unit
        undefined = set()
        alignment = {}
        text_sizes = {}

        class Assembler(mwccgap.Assembler):
            def assemble_file(self, source):
                data = super().assemble_file(source)
                elf = read_elf(data)
                text = elf.get_section_by_name('.text')
                if text is not None:
                    text_sizes[source.stem] = text['sh_size']
                for _, symbol in symbols(elf):
                    index = symbol['st_shndx']
                    if index == 'SHN_UNDEF':
                        undefined.add(symbol.name)
                    elif isinstance(index, int) and elf.get_section(index).name == '.rodata':
                        # A symbol inside the section keeps only the alignment its offset implies.
                        offset = symbol['st_value']
                        alignment[symbol.name] = min(elf.get_section(index)['sh_addralign'], offset & -offset or 1 << 32)
                return data

        mwccgap.Assembler = Assembler
        mwccgap.process_c_file(args.source, args.asm_output, as_path=CROSS + 'as',
                              as_march='r5900', as_mabi='o64', as_flags=['-G0', '-no-pad-sections', '-mno-pdr', '-mno-branch-relocs'],
                              macro_inc_path=Path('include/macro.inc'))
        if placeholder is None:
            raise ValueError('partial GCC unit did not compile assembly placeholders')
        data = bytearray(args.asm_output.read_bytes())
        compiled = read_elf(placeholder)
        for _, symbol in symbols(compiled):
            if symbol.name in alignment and isinstance(symbol['st_shndx'], int):
                alignment[symbol.name] = max(alignment[symbol.name], compiled.get_section(symbol['st_shndx'])['sh_addralign'])
        restore_alignment(data, placeholder, alignment)
        elf = read_elf(data)
        for _, symbol in symbols(elf):
            if symbol.name in text_sizes and symbol['st_info']['type'] == 'STT_FUNC':
                size = elf.get_section(symbol['st_shndx'])['sh_size']
                if size != text_sizes[symbol.name]:
                    raise ValueError(f'{symbol.name}: GCC placeholder does not retain the complete assembly section')
        defined = {symbol.name.removeprefix(mwccgap.FUNCTION_PREFIX) for _, symbol in symbols(read_elf(placeholder))
                   if symbol['st_shndx'] != 'SHN_UNDEF'}
        # Upstream treats every rodata relocation as a local jump-table label.
        for offset, symbol in symbols(read_elf(data)):
            if symbol.name in undefined and symbol.name not in defined:
                make_undefined(data, offset)
        bound_local_names = bind_local_data_names(data, read_symbol_names(args.symbol_names))
        args.asm_output.write_bytes(data)
        if bound_local_names:
            objcopy(args.asm_output, [argument for name in sorted(bound_local_names) for argument in ('--localize-symbol', name)])
        dependencies = dependencies.rstrip() + ' ' + ' '.join(str(path).replace(' ', r'\ ') for path in sorted(included))
        dependencies += ' include/macro.inc include/gte_macros.inc\n'
    else:
        compile_file(args.source)
    target = str(args.output).replace('$', '$$').replace('#', r'\#').replace(' ', r'\ ')
    Path(str(args.output) + '.d').write_text(target + ':' + dependencies.partition(':')[2])


if __name__ == '__main__':
    main()
