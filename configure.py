#!/usr/bin/env python3
"""Configure the modern ps2dev GCC 15.2 / C++20 IMOQ super-ROM build."""
import argparse
import json
import shutil
import struct
import subprocess
import sys
import tomllib
from functools import cache
from pathlib import Path

from tools.build_iso import DEFAULT_ISOS
from tools.buildtools.extract_images import read_first_load_segment
from tools.setup import PS2DEV_PREFIX, toolchain_exe


class NinjaWriter:
    """Minimal built-in build.ninja emitter (zero third-party dependency)."""

    def __init__(self, output):
        self.output = output

    @staticmethod
    def _as_list(value):
        if value is None:
            return []
        return [value] if isinstance(value, str) else list(value)

    @staticmethod
    def _escape_path(word: str) -> str:
        return word.replace('$ ', '$$ ').replace(' ', '$ ').replace(':', '$:')

    def variable(self, key: str, value: str, indent: int = 0):
        self.output.write(f'{"  " * indent}{key} = {value}\n')

    def rule(self, name: str, command: str, description: str = None, depfile: str = None, deps: str = None,
             restat: bool = False):
        self.output.write(f'rule {name}\n')
        self.variable('command', command, indent=1)
        if description:
            self.variable('description', description, indent=1)
        if depfile:
            self.variable('depfile', depfile, indent=1)
        if deps:
            self.variable('deps', deps, indent=1)
        if restat:
            self.variable('restat', '1', indent=1)
        self.output.write('\n')

    def build(self, outputs, rule: str, inputs=None, implicit=None, implicit_outputs=None, variables=None):
        outs = [self._escape_path(p) for p in self._as_list(outputs)]
        imp_outs = [self._escape_path(p) for p in self._as_list(implicit_outputs)]
        ins = [self._escape_path(p) for p in self._as_list(inputs)]
        imps = [self._escape_path(p) for p in self._as_list(implicit)]
        line = 'build ' + ' '.join(outs)
        if imp_outs:
            line += ' | ' + ' '.join(imp_outs)
        line += f': {rule}'
        if ins:
            line += ' ' + ' '.join(ins)
        if imps:
            line += ' | ' + ' '.join(imps)
        self.output.write(line + '\n')
        if variables:
            for k, v in variables.items():
                self.variable(k, v, indent=1)

    def default(self, paths):
        self.output.write('default ' + ' '.join(self._escape_path(p) for p in self._as_list(paths)) + '\n')

SEGMENT_ALIGNMENT = 0x80
QUARANTINE_ISO = Path(DEFAULT_ISOS['quarantine'])

# Optimal bug-free PS2 Emotion Engine (R5900) flags using ps2dev GCC 15.2 (N32 ABI).
COMMON_ARCH_FLAGS = (
    '-EL -march=r5900 -mtune=r5900 -mabi=n32 -mhard-float -msingle-float '
    '-fno-pic -G0 -mno-check-zero-division'
)
COMMON_OPT_FLAGS = (
    '-O3 -ffreestanding -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks '
    '-fno-math-errno -fno-trapping-math -ffunction-sections -fdata-sections'
)
COMMON_WARN_FLAGS = (
    '-Wall -Wno-multichar '
    '-Wimplicit-fallthrough -Wsign-compare'
)

C_FLAGS = f'{COMMON_ARCH_FLAGS} {COMMON_OPT_FLAGS} -std=gnu17 -fgnu89-inline -Iinclude -Isrc -Wno-implicit-function-declaration'
CXX_FLAGS = (
    f'{COMMON_ARCH_FLAGS} {COMMON_OPT_FLAGS} {COMMON_WARN_FLAGS} '
    '-std=gnu++20 -fno-exceptions -fno-rtti -Iinclude -Isrc'
)
AS_FLAGS = '-EL -march=r5900 -mabi=n32 -msingle-float -call_nonpic -G0 -Iinclude'
LD_FLAGS = '-EL -nostdlib --gc-sections -z max-page-size=128'


def write_file(path, data):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if isinstance(data, str):
        data = data.encode('utf-8')
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def read_file_from_iso(iso_path: Path, filename: str) -> bytes:
    """Read a root-level file directly from an ISO9660 image."""
    with open(iso_path, 'rb') as f:
        f.seek(16 * 2048)
        pvd = f.read(2048)
        root_lba, root_sz = struct.unpack_from('<I', pvd, 158)[0], struct.unpack_from('<I', pvd, 166)[0]
        f.seek(root_lba * 2048)
        data = f.read(root_sz)
        pos = 0
        while pos < root_sz:
            rlen = data[pos]
            if rlen == 0:
                pos = ((pos // 2048) + 1) * 2048
                continue
            flba = struct.unpack_from('<I', data, pos + 2)[0]
            fsz = struct.unpack_from('<I', data, pos + 10)[0]
            nlen = data[pos + 32]
            name = data[pos + 33:pos + 33 + nlen].decode('ascii', errors='replace').split(';')[0]
            pos += rlen
            if name.upper() == filename.upper():
                f.seek(flba * 2048)
                return f.read(fsz)
    raise FileNotFoundError(f'{filename} not found in {iso_path}')


def extract_fonts(layout):
    main_basename = layout['game']['main']
    extracted_elf = Path('iso', main_basename)
    if extracted_elf.is_file():
        elf_bytes = extracted_elf.read_bytes()
    elif QUARANTINE_ISO.is_file():
        elf_bytes = read_file_from_iso(QUARANTINE_ISO, main_basename)
    else:
        raise SystemExit(
            f'Missing {QUARANTINE_ISO} and {extracted_elf}. '
            'Place the retail Quarantine ISO in the repository root to extract font bitmaps.'
        )

    rom_data = read_first_load_segment(elf_bytes)
    vubins = {}
    for symbol, font in layout['fonts'].items():
        unit = f'vu/{symbol}'
        bin_path = Path(f'assets/{unit}.bin')
        asm_path = Path(f'build/{unit}.s')
        write_file(bin_path, rom_data[font['offset']:font['offset'] + font['size']])
        write_file(
            asm_path,
            f'.section .vutext, "ax"\n.balign 16\n.globl {symbol}\n{symbol}:\n'
            f'.incbin "{bin_path.as_posix()}"\n.section .vubss, "aw", @nobits\n',
        )
        vubins[unit] = (asm_path, bin_path)
    return vubins


@cache
def source_path(unit):
    parent = Path('src', unit).parent
    return next(
        (p for p in parent.glob(Path(unit).name + '.*') if p.suffix.lower() in ('.c', '.cpp', '.s', '.dsm')),
        None,
    )


def find_libgcc():
    candidates = sorted((PS2DEV_PREFIX / 'ee' / 'lib' / 'gcc' / 'mips64r5900el-ps2-elf').glob('*/libgcc.a'))
    if not candidates:
        raise SystemExit('Missing ps2dev libgcc.a. Run `python tools/setup.py` first.')
    return candidates[-1].as_posix()


def generate_linker_script(layout, by_target):
    shared = [f'{name} = 0x{value:X};' for name, value in sorted(layout['symbols'].items())]
    text = '.text .text.*'
    data = '.rodata .rodata.* .data .data.* .sdata .sdata.* .vutext .vudata'
    bss = '.sbss .sbss.* .bss .bss.* COMMON'
    init = '.init_array .init_array.* .ctors .ctors.*'

    def place(objects, sections, keep=False):
        out = []
        for obj in objects:
            entry = f'"{obj}"({sections})'
            out.append(f'KEEP({entry})' if keep else entry)
        return out

    overlays = [t for t in layout['targets'] if t != 'main']
    main_objs = by_target['main']
    main_body = [
        'KEEP("build/obj/src/source/crt0.s.o"(.text .text.*))',
        *place(main_objs, text),
        '*libgcc.a:(.text .text.*)',
        '. = ALIGN(0x80);',
        'KEEP(*(.vutext))',
        'KEEP(*(.vudata))',
        *place(main_objs, data),
        '*libgcc.a:(.rodata .rodata.* .data .data.* .sdata .sdata.*)',
        '. = ALIGN(0x10);',
        '__static_init = .;',
        *place(main_objs, init, keep=True),
        '__static_init_end = .;',
        '. = ALIGN(0x10);',
        '__exception_table_start__ = .;',
        '__exception_table_end__ = .;',
        '_overlay_group_addresses = .;',
        'LONG(ADDR(.main));',
        f'LONG(ADDR(.{overlays[0]}));',
        'LONG(0);',
        '__data_end = .;',
        '. = ALIGN(0x80);',
        '_gp = . + 0x7FF0;',
    ]
    main_bss_body = [
        '_fbss = .;',
        *place(main_objs, bss),
        '*libgcc.a:(.sbss .sbss.* .bss .bss.* COMMON)',
        '. = ALIGN(_align_segment);',
    ]

    lines = [
        'ENTRY(ENTRYPOINT)',
        *shared,
        f'_align_segment = {SEGMENT_ALIGNMENT:#x};',
        'SECTIONS',
        '{',
        f'\t. = 0x{layout["game"]["origin"]:X};',
        '\t.main :',
        '\t{',
        *(f'\t\t{line}' for line in main_body),
        '\t}',
        '\t.main.bss (NOLOAD) :',
        '\t{',
        *(f'\t\t{line}' for line in main_bss_body),
        '\t}',
        '\tOVERLAY :',
        '\t{',
    ]

    for number, target in enumerate(overlays, 1):
        objs = by_target.get(target, [])
        region = ' '.join(f'BYTE(0x{v:02X});' for v in f'{target}.prg'.encode('ascii').ljust(32, b'\0'))
        header = [
            f'LONG(0x336F574D); LONG({number}); LONG(ADDR(.{target}));',
            *(f'LONG(_{target}_{n});' for n in ('text_size', 'data_size', 'bss_size', 'init_start', 'init_end')),
            region,
        ]
        obody = [
            *header,
            f'_{target}_text_start = .;',
            *place(objs, text, keep=True),
            '. = ALIGN(0x80);',
            f'_{target}_data_start = .;',
            *place(objs, data, keep=True),
            '. = ALIGN(0x10);',
            f'_{target}_init_start = .;',
            *place(objs, init, keep=True),
            f'_{target}_init_end = .;',
            '. = ALIGN(0x80);',
            f'_{target}_bss_start = .;',
            *place(objs, bss, keep=True),
            '. = ALIGN(_align_segment);',
            f'_{target}_text_size = ABSOLUTE(_{target}_data_start - _{target}_text_start);',
            f'_{target}_data_size = ABSOLUTE(_{target}_bss_start - _{target}_data_start);',
            f'_{target}_bss_size = ABSOLUTE(. - _{target}_bss_start);',
        ]
        lines += [f'\t\t.{target}', '\t\t{', *(f'\t\t\t{line}' for line in obody), '\t\t}']

    lines += [
        '\t}',
        '\t. = ALIGN(_align_segment);',
        '\tend = .;',
        '\t_end = .;',
        '\t/DISCARD/ : { *(.comment) *(.pdr) *(.mdebug*) '
        '*(.gnu.attributes) *(.MIPS.abiflags) *(.reginfo) *(.note*) *(.eh_frame*) *(.gcc_except_table*) '
        '*(.DVP.ovly*) }',
        '}',
    ]
    return '\n'.join(lines) + '\n'


def quote_cmd(path: Path) -> str:
    s = path.as_posix()
    return f'"{s}"' if ' ' in s else s


# Optional debug mode enabled by `configure.py --debug-mode`
DEBUG_MODE_FLAGS = '-DIMOQ_DEBUG_MODE'


def configure(clean=False, debug_mode=False, walkthrough=False):
    cc = toolchain_exe('mips64r5900el-ps2-elf-gcc')
    cxx = toolchain_exe('mips64r5900el-ps2-elf-g++')
    gas = toolchain_exe('mips64r5900el-ps2-elf-as')
    ld = toolchain_exe('mips64r5900el-ps2-elf-ld')
    objcopy = toolchain_exe('mips64r5900el-ps2-elf-objcopy')
    dvp_as = toolchain_exe('dvp-as', dvp=True)
    for tool in (cc, cxx, gas, ld, objcopy, dvp_as):
        if not tool.is_file():
            raise SystemExit(f'Missing {tool}. Run `python tools/setup.py` first.')
    c_flags = f'{C_FLAGS} {DEBUG_MODE_FLAGS}' if debug_mode else C_FLAGS
    cxx_flags = f'{CXX_FLAGS} {DEBUG_MODE_FLAGS}' if debug_mode else CXX_FLAGS

    layout = tomllib.loads(Path('config/layout.toml').read_text(encoding='utf-8'))
    if walkthrough:
        cxx_flags += ' -DIMOQ_WALKTHROUGH'
        layout['targets']['main'].append('source/testhook')
        layout['targets']['gcmn'].append('source/testworld')
    if clean:
        for name in ('build', 'assets'):
            p = Path(name).resolve()
            assert p.parent == Path.cwd().resolve()
            if p.exists():
                shutil.rmtree(p)
    Path('build').mkdir(exist_ok=True)

    vubins = extract_fonts(layout)
    libgcc = find_libgcc()

    python_exe = Path(sys.executable)
    if python_exe.is_relative_to(Path.cwd()):
        python_exe = python_exe.relative_to(Path.cwd())

    overlays = [t for t in layout['targets'] if t != 'main']
    # ELF-only builds can use the checked-in catalogs. With all discs available,
    # the three consumers must see the offsets produced by this repack: gzip output
    # (and so every bank offset) depends on the host's zlib, so repack writes its
    # catalogs under build/include, which -iquote puts ahead of include/.
    catalog_incs = {
        'source/filelib': 'build/include/source/datatbl_offsets.inc',
        'source/datatbl': 'build/include/source/datatbl_files.inc',
        'source/strtbl': 'build/include/source/strtbl_files.inc',
    } if all(Path(disc).is_file() for disc in DEFAULT_ISOS.values()) else {}
    by_target = {}
    compile_commands = []

    pch_default = 'build/pch/prefix.pch'
    pch_libcc3d = 'build/pch/prefix_libcc3d.pch'

    with open('build.ninja', 'w', encoding='utf-8') as f:
        ninja = NinjaWriter(f)
        ninja.variable('ninja_required_version', '1.10')
        ninja.variable('cc', quote_cmd(cc))
        ninja.variable('cxx', quote_cmd(cxx))
        ninja.variable('gas', quote_cmd(gas))
        ninja.variable('ld', quote_cmd(ld))
        ninja.variable('objcopy', quote_cmd(objcopy))
        ninja.variable('dvp_as', quote_cmd(dvp_as))
        ninja.variable('python', quote_cmd(python_exe))
        ninja.variable('cflags', c_flags)
        ninja.variable('cxxflags', cxx_flags)
        ninja.variable('asflags', AS_FLAGS)
        ninja.variable('ldflags', LD_FLAGS)
        ninja.variable('libgcc', libgcc)

        ninja.rule('pch', '$cxx $cxxflags -x c++-header -MD -MF $out.d -c $in -o $out',
                   description='PCH $in', depfile='$out.d', deps='gcc')
        ninja.rule('cc', '$cc $cflags $extra -MD -MF $out.d -c $in -o $out',
                   description='CC $in', depfile='$out.d', deps='gcc')
        ninja.rule('cxx', '$cxx $cxxflags $extra -MD -MF $out.d -c $in -o $out',
                   description='CXX $in', depfile='$out.d', deps='gcc')
        ninja.rule('cpp_as', '$cc $cflags -x assembler-with-cpp -c $in -o $out',
                   description='AS $in')
        ninja.rule('as', '$gas $asflags -o $out $in', description='AS $in')
        ninja.rule('dvp_as', '$dvp_as -o $out $in', description='DVP AS $in')
        ninja.rule('ld', '$ld $ldflags -T $script -Map $map -o $out $in $libgcc',
                   description='LD $out')
        ninja.rule(
            'extract',
            '$python -m tools.buildtools.extract_images --full-elf $in --main-elf $main_elf '
            '--data-dir build/DATA --objcopy $objcopy --overlays $overlays',
            description='EXTRACT ELF & OVERLAYS',
        )
        ninja.rule(
            'repack',
            '$python tools/repack_assets.py --build-dir build',
            description='REPACK DATA.BIN & JAPANESE CUTSCENE BANKS',
            # The catalogs are written only when they change; without restat an
            # unchanged repack leaves them older than its inputs and reruns forever.
            restat=True,
        )
        ninja.rule(
            'build_iso',
            '$python tools/build_iso.py --output $out --build-dir build',
            description='BUILD SUPER-ROM ISO $out',
        )

        # Build GCC precompiled headers for fast C++20 compilation.
        ninja.build(pch_default + '.gch', 'pch', 'include/prefix.pch')
        ninja.build(pch_libcc3d + '.gch', 'pch', 'include/prefix_libcc3d.pch')

        for target, units in layout['targets'].items():
            for unit in units:
                if unit in vubins:
                    asm_path, bin_path = vubins[unit]
                    obj = f'build/obj/{unit}.s.o'
                    ninja.build(obj, 'as', asm_path.as_posix(), implicit=[bin_path.as_posix()])
                else:
                    src = source_path(unit)
                    if src is None:
                        raise ValueError(f'{unit}: source file not found')
                    src_str = src.as_posix()
                    obj = f'build/obj/src/{unit}{src.suffix}.o'
                    suffix = src.suffix
                    if suffix == '.dsm':
                        ninja.build(obj, 'dvp_as', src_str)
                    elif suffix == '.s':
                        ninja.build(obj, 'as', src_str, implicit=['include/macro.inc', 'include/gte_macros.inc'])
                    elif suffix == '.S':
                        ninja.build(obj, 'cpp_as', src_str)
                    elif suffix.lower() == '.c':
                        ninja.build(obj, 'cc', src_str, variables={'extra': ''})
                        compile_commands.append({
                            'directory': str(Path.cwd()),
                            'file': src_str,
                            'arguments': [cc.as_posix(), *c_flags.split(), '-c', src_str, '-o', obj],
                        })
                    elif suffix.lower() == '.cpp':
                        is_mw = unit.startswith('mw/')
                        if is_mw:
                            extra = ''
                            implicit = []
                        elif unit == 'system/libcc3d':
                            extra = f'-include {pch_libcc3d}'
                            implicit = [pch_libcc3d + '.gch']
                        else:
                            extra = f'-include {pch_default}'
                            implicit = [pch_default + '.gch']
                        if unit in catalog_incs:
                            extra = f'-iquote build/include {extra}'.strip()
                            implicit.append(catalog_incs[unit])
                        ninja.build(obj, 'cxx', src_str, implicit=implicit, variables={'extra': extra})
                        compile_commands.append({
                            'directory': str(Path.cwd()),
                            'file': src_str,
                            'arguments': [cxx.as_posix(), *cxx_flags.split(), *(extra.split() if extra else []), '-c', src_str, '-o', obj],
                        })
                    else:
                        raise ValueError(f'Unsupported extension: {src}')
                by_target.setdefault(target, []).append(obj)

        # Add minimal modern GCC C/C++ runtime shim.
        rt_obj = 'build/obj/src/modern/runtime.c.o'
        ninja.build(rt_obj, 'cc', 'src/modern/runtime.c', variables={'extra': ''})
        by_target['main'].append(rt_obj)

        link_ld = 'build/link.ld'
        write_file(link_ld, generate_linker_script(layout, by_target))

        all_objs = [o for t in layout['targets'] for o in by_target.get(t, [])]
        full_elf = 'build/IMOQ_full.elf'
        main_elf = f'build/{layout["game"]["main"]}'
        prg_outputs = [f'build/DATA/{t.upper()}.PRG' for t in overlays]

        ninja.build(
            full_elf,
            'ld',
            all_objs,
            implicit=[link_ld],
            implicit_outputs=['build/IMOQ.map'],
            variables={'script': link_ld, 'map': 'build/IMOQ.map'},
        )
        ninja.build(
            [main_elf, *prg_outputs],
            'extract',
            full_elf,
            implicit=['tools/buildtools/extract_images.py'],
            variables={'main_elf': main_elf, 'overlays': ' '.join(overlays)},
        )
        repacked_assets = [
            'build/DATA/DATA.BIN',
            # Japanese Vol 1/2 cutscene banks; the other banks ship as the retail files
            'build/STREAM/STR1.BIN',
            'build/STREAM/STR2.BIN',
        ]
        ninja.build(
            [*repacked_assets, *sorted(set(catalog_incs.values()))],
            'repack',
            'config/retail_tables.json',
            implicit=['tools/repack_assets.py', 'tools/lz4_hc.c', *DEFAULT_ISOS.values()],
        )
        ninja.build(
            'build/IMOQ.iso',
            'build_iso',
            [main_elf, *prg_outputs, *repacked_assets],
            implicit=['tools/build_iso.py', 'config/layout.toml', *layout['game'].get('standalone_ccs', [])],
        )
        ninja.build('repack', 'phony', repacked_assets)
        ninja.build('elf', 'phony', [main_elf, *prg_outputs])
        ninja.build('iso', 'phony', 'build/IMOQ.iso')
        ninja.default(['elf'])

    write_file('compile_commands.json', json.dumps(compile_commands, indent=2) + '\n')
    print(f'Configured modern ps2dev GCC 15.2 build ({len(all_objs)} objects, {len(overlays)} overlays).')
    if debug_mode:
        print('Debug mode is ON (IMOQ_DEBUG_MODE). Run configure.py without --debug-mode for a normal build.')
    print('Run `ninja` to build ELF + overlays, or `ninja iso` to build build/IMOQ.iso.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clean', action='store_true', help='remove previous build and extracted assets')
    parser.add_argument('--debug-mode', action='store_true',
                        help='build the debug mode: the party deals 9999 damage and takes none, Kite carries every Virus Core, '
                             'and breakable enemies stay protect broken')
    parser.add_argument('--walkthrough', action='store_true', help='build the PCSX2 story test with debug combat')
    args = parser.parse_args()
    configure(args.clean, args.debug_mode or args.walkthrough, args.walkthrough)
