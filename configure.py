#!/usr/bin/env python3
"""Split the retail images and configure Ninja from the Splat layouts."""
import argparse
import hashlib
import json
import re
import shlex
import shutil
import subprocess
import sys
from functools import cache
from io import StringIO
from pathlib import Path

import ninja_syntax
from rabbitizer import TrinaryValue
import spimdisasm
from splat.scripts import split
from splat.util import symbols
from tools.buildtools.elf_patcher import CROSS, read_elf, read_symbol_names, restore_names, symbols as elf_symbols
from tools.buildtools.mwcc import source_lines
from tools.setup import GCC_TOOLCHAINS, LINKER, MWCC_TOOLCHAINS

TARGETS = {
    'main': 'SLUS_202.67', 'gcmn': 'GCMN.PRG', 'demo': 'DEMO.PRG',
    'desktop': 'DESKTOP.PRG', 'toppage': 'TOPPAGE.PRG',
}
WIBO = 'tools/toolchain/wibo'
PATCHER = 'tools/buildtools/elf_patcher.py'
CONTEXT = 'tools/buildtools/mwcc_context.cpp'
BASE_FLAGS = '-c -g -Cpp_exceptions off -RTTI off -str readonly -Iinclude'
DEFAULT_FLAGS = '-O2,p -inline auto'
MWCC_VERSIONS = {'mw/runtime': '3.0'}
GCC_FLAGS = {
    'sdk/__sprint': '-O2 -G0',
    'sdk/_motionComp0': '-O2 -G0',
    'sdk/quorem': '-O2 -G0',
    'sdk/_sceFsIobSemaMK': '-O2 -G0',
    'sdk/__kernel_rem_pio2': '-O2 -G0',
    'sdk/sceMcInit': '-O2 -G0',
    'sdk/__kernel_rem_pio2f': '-O2 -G0',
    'sdk/_type2id': '-O2 -G0',
    'sdk/malloc_extend_top': '-O2 -G0',
    'sdk/CB_DelayTh': '-O2 -G0',
    'sdk/kputchar': '-O2 -G0',
    'sdk/__divdi3': '-O2 -G0',
    'sdk/_send_to_iop': '-O2 -G0',
    'sdk/__moddi3': '-O2 -G0',
    'sdk/sceSifInitRpc': '-O2 -G0',
    'sdk/_Balloc': '-O2 -G0',
    'sdk/__udivdi3': '-O2 -G0',
    'sdk/_lf_bind': '-O2 -G0',
    'sdk/__umoddi3': '-O2 -G0',
    'sdk/__ieee754_rem_pio2': '-O2 -G0 -fno-builtin',
    'sdk/atan': '-O2 -G0 -fno-builtin',
    'sdk/__ieee754_fmod': '-O2 -G0',
    'sdk/sceMpegInit': '-O2 -G0',
    'sdk/__sfvwrite': '-O2 -G0',
    'sdk/memclr': '-O2 -G0',
    'sdk/_initSeqAgain': '-O2 -G0',
    'sdk/_doCSC': '-O2 -G0',
    'sdk/__ieee754_atan2': '-O2 -G0 -fno-builtin',
    'sdk/_free_r': '-O2 -G0 -fargument-noalias-global',
    'sdk/_set_sreg': '-O2 -G0',
    'sdk/sceVu0ApplyMatrix': '-O2 -G0',
    'sdk/__ieee754_rem_pio2f': '-O2 -G0 -fno-builtin',
    'sdk/__ieee754_sqrt': '-O2 -G0',
    'sdk/QueueInit': '-O2 -G0',
    'sdk/sceGsSyncPath': '-O2 -G0',
    'sdk/__ieee754_acosf': '-O2 -G0 -fno-builtin',
    'sdk/__ieee754_asinf': '-O2 -G0 -fno-builtin',
    'sdk/sceCdStInit': '-O2 -G0',
    'sdk/SetTLBHandler': '-O2 -G0 -fexceptions -fsjlj-exceptions',
    'sdk/_fpadd_parts': '-O2 -G0',
    'sdk/dpmul': '-O2 -G0',
    'sdk/__kernel_cos': '-O2 -G0',
    'sdk/sceGsSetDefDispEnv': '-O2 -G0',
    'sdk/sceSdRemoteInit': '-O2 -G0',
    'sdk/atanf': '-O2 -G0 -fno-builtin',
    'sdk/floor': '-O2 -G0',
    'sdk/__kernel_tanf': '-O2 -G0 -fno-builtin',
    'sdk/topThread': '-O2 -G0',
    'sdk/__ieee754_atan2f': '-O2 -G0 -fno-builtin',
    'sdk/__kernel_sin': '-O2 -G0',
    'sdk/sceMSIn_Init': '-O2 -G0',
    'sdk/sceResetttyinit': '-O2 -G0',
    'sdk/sceSifResetIop': '-O2 -G0',
    'sdk/__ieee754_fmodf': '-O2 -G0',
    'sdk/sceGsSetDefDBuff': '-O2 -G0',
    'sdk/sceCdRead': '-O2 -G0',
    'sdk/setD4_CHCR': '-O2 -G0',
    'sdk/scalbn': '-O2 -G0',
    'sdk/setD3_CHCR': '-O2 -G0',
    'sdk/sceDevVu0CheckBusy': '-O2 -G0',
    'sdk/sceSifInitIopHeap': '-O2 -G0 -fno-common',
    'sdk/__errno': '-O2 -G0', 'sdk/sceGifPkInit': '-O2 -G0',
    'sdk/sceGifPkReset': '-O2 -G0', 'sdk/acosf': '-O2 -G0',
    'sdk/asinf': '-O2 -G0', 'sdk/atan2': '-O2 -G0',
    'sdk/atan2f': '-O2 -G0', 'sdk/fmod': '-O2 -G0',
    'sdk/fmodf': '-O2 -G0', 'sdk/sceGifPkReserve': '-O2 -G0',
    'sdk/sqrt': '-O2 -G0', 'sdk/sqrtf': '-O2 -G0',
    'sdk/_defStopDMA': '-O2 -G0', 'sdk/sceGifPkOpenGifTag': '-O2 -G0',
    'sdk/abort': '-O2 -G0 -fno-optimize-sibling-calls', 'sdk/sceGifPkAddGsAD': '-O2 -G0',
    'sdk/abs': '-O2 -G0', 'sdk/fabsf': '-O2 -G0 -mcpu=r4000',
    'sdk/__make_dp': '-O2 -G0', 'sdk/__make_fp': '-O2 -G0',
    'sdk/fabs': '-O2 -G0 -g',
    'sdk/copysignf': '-O2 -G0',
    'sdk/isnan': '-O2 -G0',
    'sdk/copysign': '-O2 -G0',
    'sdk/isinf': '-O2 -G0',
    'sdk/fptodp': '-O2 -G0',
    'sdk/_mbtowc_r': '-O2 -G0',
    'sdk/fprintf': '-O2 -G0',
    'sdk/dpcmp': '-O2 -G0',
    'sdk/dptofp': '-O2 -G0',
    'sdk/__fixsfdi': '-O2 -G0',
    'sdk/sceGsResetPath': '-O2 -G0',
    'sdk/__muldi3': '-O2 -G0',
    'sdk/srand': '-O2 -G0',
    'sdk/__unpack_f': '-O2 -G0',
    'sdk/sceGifPkCnt': '-O2 -G0',
    'sdk/sceGifPkEnd': '-O2 -G0',
    'sdk/DIntr': '-Os -G0',
    'sdk/_close_r': '-O2 -G0',
    'sdk/_read_r': '-O2 -G0',
    'sdk/_sbrk_r': '-O2 -G0',
    'sdk/_write_r': '-O2 -G0',
    'sdk/strlwr': '-O2 -G0',
    'sdk/strupr': '-O2 -G0',
    'sdk/_fstat_r': '-O2 -G0',
    'sdk/_lseek_r': '-O2 -G0',
    'sdk/sceGifPkTerminate': '-O2 -G0',
    'sdk/_kill_r': '-O2 -G0',
    'sdk/sceGsSwapDBuff': '-O2 -G0',
    'sdk/sceGifPkRef': '-O2 -G0',
    'sdk/malloc': '-O2 -G0',
    'sdk/sceGsSetHalfOffset': '-O2 -G0',
    'sdk/_printf_r': '-O2 -G0',
    'sdk/tanf': '-O2 -G0',
    'sdk/fptosi': '-O2 -G0',
    'sdk/fptoui': '-O2 -G0',
    'sdk/__sread': '-O2 -G0',
    'sdk/scalbnf': '-O2 -G0',
    'sdk/litodp': '-O2 -G0',
    'sdk/__ieee754_sqrtf': '-O2 -G0',
    'sdk/sceCdStatus': '-O2 -G0',
    'sdk/sceGsSetDefClear': '-O2 -G0',
    'sdk/_calloc_r': '-O2 -G0',
    'sdk/dptoul': '-O2 -G0',
    'sdk/__unpack_d': '-O2 -G0',
    'sdk/sceGszbufaddr': '-O2 -G0',
    'sdk/sceDeci2Open': '-O2 -G0',
    'sdk/sceGsSyncVCallback': '-O2 -G0',
    'sdk/dptoli': '-O2 -G0',
    'sdk/_setlocale_r': '-O2 -G0',
    'sdk/sceGifPkCloseGifTag': '-O2 -G0',
    'sdk/sceCdGetError': '-O2 -G0',
    'sdk/_fwalk': '-O2 -G0',
    'sdk/supplement_crt0': '-O2 -G0',
    'sdk/strstr': '-O2 -G0',
    'sdk/sceGsSyncV': '-O2 -G0',
    'sdk/_sprintf_r': '-O2 -G0',
    'sdk/modff': '-O2 -G0',
    'sdk/sceGsPutDispEnv': '-O2 -G0',
    'sdk/sceGsPutDrawEnv': '-O2 -G0',
    'sdk/__floatdidf': '-O2 -G0 -g',
    'sdk/__floatdisf': '-O2 -G0 -g',
    'sdk/__kernel_sinf': '-O2 -G0',
    'sdk/__pack_f': '-O2 -G0',
    'sdk/setup': '-O2 -G0',
    'sdk/_sysbitInit': '-O2 -G0',
    'sdk/floorf': '-O2 -G0',
    'sdk/__kernel_cosf': '-O2 -G0',
    'sdk/cosf': '-O2 -G0',
    'sdk/__fixunsdfdi': '-O2 -G0',
    'sdk/__pack_d': '-O2 -G0',
    'sdk/sinf': '-O2 -G0',
    'sdk/__fixunssfdi': '-O2 -G0',
    'sdk/fflush': '-O2 -G0',
    'sdk/__swsetup': '-O2 -G0',
    'sdk/cos': '-O2 -G0',
    'sdk/sin': '-O2 -G0',
    'sdk/std': '-O2 -G0',
    'sdk/_init_signal_r': '-O2 -G0',
    'sdk/__smakebuf': '-O2 -G0',
    'sdk/sceGsExecLoadImage': '-O2 -G0',
    'sdk/sceGsResetGraph': '-O2 -G0',
    'sdk/sceDevVif0Reset': '-O2 -G0',
    'sdk/sceGsSetDefDrawEnv': '-O2 -G0',
    'sdk/sceGsSetDefLoadImage': '-O2 -G0',
    'sdk/__fpcmp_parts_d': '-O2 -G0',
    'sdk/dpdiv': '-O2 -G0',
    'sdk/_sceSDC': '-O2 -G0',
    'sdk/QueryIntrContext': '-O2 -G0',
    'sdk/__malloc_lock': '-O2 -G0',
    'sdk/TerminateLibrary': '-O2 -G0',
}
GCC_VERSIONS = {
    'sdk/DIntr': '2.9',
    'sdk/_motionComp0': '2.9',
    'sdk/_sceFsIobSemaMK': '2.9',
    'sdk/sceMcInit': '2.9',
    'sdk/_type2id': '2.9',
    'sdk/CB_DelayTh': '2.9',
    'sdk/kputchar': '2.9',
    'sdk/_send_to_iop': '2.9',
    'sdk/sceSifInitRpc': '2.9',
    'sdk/_lf_bind': '2.9',
    'sdk/sceMpegInit': '2.9',
    'sdk/memclr': '2.9',
    'sdk/_initSeqAgain': '2.9',
    'sdk/_doCSC': '2.9',
    'sdk/_set_sreg': '2.9',
    'sdk/sceVu0ApplyMatrix': '2.9-dtls13010',
    'sdk/QueueInit': '2.9',
    'sdk/sceGsSyncPath': '2.9',
    'sdk/sceCdStInit': '2.9',
    'sdk/SetTLBHandler': '2.9',
    'sdk/sceGsSetDefDispEnv': '2.9',
    'sdk/sceSdRemoteInit': '2.9',
    'sdk/topThread': '2.9',
    'sdk/sceMSIn_Init': '2.9',
    'sdk/sceResetttyinit': '2.9',
    'sdk/sceSifResetIop': '2.9',
    'sdk/sceGsSetDefDBuff': '2.9',
    'sdk/sceCdRead': '2.9',
    'sdk/setD4_CHCR': '2.9',
    'sdk/setD3_CHCR': '2.9',
    'sdk/sceDevVu0CheckBusy': '2.9',
    'sdk/sceSifInitIopHeap': '2.9',
    'sdk/sceDevVif0Reset': '2.9',
    'sdk/QueryIntrContext': '2.9',
    'sdk/sceGsSetDefDrawEnv': '2.9',
    'sdk/sceGsResetGraph': '2.9',
    'sdk/sceGsSetDefLoadImage': '2.9',
    'sdk/sceGsExecLoadImage': '2.9',
    'sdk/_sceSDC': '2.9',
    'sdk/setup': '2.9',
    'sdk/_sysbitInit': '2.9',
    'sdk/sceCdStatus': '2.9',
    'sdk/sceGsSetDefClear': '2.9',
    'sdk/sceGszbufaddr': '2.9',
    'sdk/sceDeci2Open': '2.9',
    'sdk/sceGsSyncVCallback': '2.9',
    'sdk/sceGifPkCloseGifTag': '2.9',
    'sdk/sceCdGetError': '2.9',
    'sdk/supplement_crt0': '2.9',
    'sdk/sceGsSyncV': '2.9',
    'sdk/sceGsPutDispEnv': '2.9',
    'sdk/sceGsPutDrawEnv': '2.9',
    'sdk/_defStopDMA': '2.9', 'sdk/sceGsResetPath': '2.9',
    'sdk/sceGifPkCnt': '2.9', 'sdk/sceGifPkEnd': '2.9', 'sdk/sceGifPkTerminate': '2.9',
    'sdk/sceGsSwapDBuff': '2.9',
    'sdk/sceGifPkRef': '2.9',
    'sdk/sceGsSetHalfOffset': '2.9',
    'sdk/TerminateLibrary': '2.9',
}
GCC_AS_VERSIONS = {
    'sdk/SetTLBHandler': '2.96',
    'sdk/sceCdRead': '2.96',
    'sdk/__kernel_rem_pio2f': '2.9-991111',
    'sdk/__ieee754_rem_pio2f': '2.9-991111',
    'sdk/__ieee754_asinf': '2.9-991111',
    'sdk/floorf': '2.9-991111',
    'sdk/__ieee754_sqrtf': '2.9-991111',
    'sdk/DIntr': '2.96',
    'sdk/__sprint': '2.9',
    'sdk/_motionComp0': '2.96',
    'sdk/quorem': '2.9',
    'sdk/__kernel_rem_pio2': '2.9',
    'sdk/CB_DelayTh': '2.96',
    'sdk/kputchar': '2.9-dtls13010',
    'sdk/_Balloc': '2.9',
    'sdk/__ieee754_rem_pio2': '2.9',
    'sdk/atan': '2.9',
    'sdk/__ieee754_fmod': '2.9',
    'sdk/sceMpegInit': '2.96',
    'sdk/memclr': '2.96',
    'sdk/_initSeqAgain': '2.96',
    'sdk/_doCSC': '2.96',
    'sdk/__ieee754_atan2': '2.9',
    'sdk/sceVu0ApplyMatrix': '2.9-dtls13010',
    'sdk/__ieee754_sqrt': '2.9',
    'sdk/QueueInit': '2.96',
    'sdk/sceGsSyncPath': '2.96',
    'sdk/__kernel_cos': '2.9',
    'sdk/atanf': '2.9-991111',
    'sdk/floor': '2.9',
    'sdk/__kernel_sin': '2.9',
    'sdk/__ieee754_fmodf': '2.9-991111',
    'sdk/scalbn': '2.9',
    'sdk/sceDevVif0Reset': '2.96',
    'sdk/sin': '2.9',
    'sdk/cos': '2.9',
    'sdk/__fixsfdi': '2.9',
    'sdk/__fixunsdfdi': '2.9',
    'sdk/__fixunssfdi': '2.9',
    'sdk/sceGsResetPath': '2.96',
    'sdk/_sysbitInit': '2.96',
}
# Original `.S` units are preprocessed and assembled by this toolchain unless selected above.
GAS_VERSION = '2.9'
GCC_AS_CPUS = {
    'sdk/__ieee754_acosf': '4000',
    'sdk/__kernel_tanf': '4000',
    'sdk/__ieee754_atan2f': '4000',
    'sdk/modff': '4000',
    'sdk/__kernel_sinf': '4000',
    'sdk/__kernel_cosf': '4000',
}
FILE_FLAGS = {
    'mw/runtime': '-O3,p -inline auto -sdatathreshold 0',
    'msl/iostream': '-O4,p -inline auto',
    'mw/gcc_wrapper': '-O3,p -inline auto',
    'source/mwUtils_PS2': '-O2', 'system/main': '-O2',
    'source/MediaTbl': '-O2', 'source/NameCodeTbl': '-O2',
    'source/desktop': '-O2', 'source/htmltbl': '-O2',
    'source/walltbl': '-O2', 'source/wavetbl': '-O2',
    'system/fade': '-O2,p', 'source/snow': '-O2,p',
    'system/oakdebug': '-O4,p', 'system/shadow': '-O4,p -inline auto',
    'system/libcc3d': '-O4,p -inline auto',
    'system/libccs': '-O4,p -inline auto -Isrc',
    'system/libccs2': '-O4,p -inline auto',
    'source/water': '-O4,p -inline auto',
    'source/fractal': '-O2,p -inline auto,level=8',
    'system/system': '-O2,p -inline auto -Isrc',
}
# Retail ships an empty exception table and index, so compiled exception tables are never linked.
DATA_SECTIONS = {'.data', '.rodata', '.sdata', '.sbss', '.bss', '.init', '.vtables', '.exception', '.exceptix'}
AS_FLAGS = '-EL -march=r5900 -mabi=o64 -G0 -no-pad-sections -mno-pdr -mno-branch-relocs -Iinclude'


def config_path(target, suffix='.yaml'):
    directory = Path('config') if target == 'main' else Path('config', target)
    return directory / (target + suffix)


def write_file(path, text):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def clean():
    for name in ('build', 'asm', 'assets', 'obj'):
        path = Path(name).resolve()
        assert path.parent == Path.cwd().resolve()
        if path.exists():
            shutil.rmtree(path)


@cache
def asm_labels(path):
    return re.findall(r'^(?:glabel|dlabel|jlabel) (\S+)', path.read_text(), re.M)


@cache
def source_path(unit):
    # Case affects MWCC's __sinit_* symbol, notably sndSYS.CPP.
    parent = Path('src', unit).parent
    return next((p for p in parent.glob(Path(unit).name + '.*')
                 if p.suffix.lower() in ('.c', '.cpp', '.s')), None)


def symbol_name_files(target):
    tables = [config_path(target, '.symbol_names.tsv')]
    if target != 'main':
        tables.append(config_path('main', '.symbol_names.tsv'))
    return tables


def declared_symbols(target):
    return {line.partition('=')[0].strip()
            for line in config_path(target, '.symbol_addrs.txt').read_text().splitlines() if '=' in line}


@cache
def symbol_names(target):
    return read_symbol_names(symbol_name_files(target))


def rodata_literals(rodata_section, target, image):
    """{name: hex bytes} of the compiler literals (retail '@' names) in a rodata section."""
    literals = {}
    if rodata_section is not None:
        for symbol in rodata_section.symbolList:
            name = symbol.getNameUnquoted()
            if not symbol_names(target).get(name, name).startswith('@'):
                continue
            value = image[symbol.vromStart:symbol.vromEnd]
            size = symbol.contextSym.userDeclaredSize
            if size is not None:
                value = image[symbol.vromStart:symbol.vromStart + size]
            elif symbol.isString() and b'\0' in value:
                end = value.index(0) + 1
                if not any(value[end:]):
                    value = value[:end]
            literals[name] = value.hex()
    return literals


def split_function_assembly(segment, target, image, link_objects):
    directory = Path('asm', target, 'nonmatchings', segment.name)
    directory.mkdir(parents=True, exist_ok=True)
    rodata = segment.siblings.get('.rodata')
    if (rodata is not None and segment.type in ('c', 'cpp')
            and str(Path('build', str(rodata.asm_out_path()) + '.o')) in link_objects):
        rodata = None
    rodata_section = rodata.spim_section.get_section() if rodata is not None else None
    literals = rodata_literals(rodata_section, target, image)
    entries = spimdisasm.mips.FunctionRodataEntry.getAllEntriesFromSections(segment.spim_section.get_section(), rodata_section)
    # Emit string padding explicitly for mwccgap's byte-array placeholders.
    string_guesser = spimdisasm.common.GlobalConfig.RODATA_STRING_GUESSER_LEVEL
    spimdisasm.common.GlobalConfig.RODATA_STRING_GUESSER_LEVEL = 0
    try:
        for entry in entries:
            if entry.function is not None:
                for instruction in entry.function.instructions:
                    instruction.flag_r5900UseDollar = TrinaryValue.TRUE
                path = directory / (entry.function.getNameUnquoted() + '.s')
                file = StringIO()
                file.write('.set noat\n.set noreorder\n')
                # Alignment inside the extracted block is relative to this file.
                parents = {}
                for symbol in entry.rodataSyms + entry.lateRodataSyms:
                    parent = symbol.parent
                    if parent is not None and id(parent) not in parents:
                        parents[id(parent)] = (parent, parent.vram)
                        parent.vram = symbol.vram
                try:
                    entry.writeToFile(file)
                finally:
                    for parent, vram in parents.values():
                        parent.vram = vram
                write_file(path, file.getvalue())
            else:
                for symbol in entry.rodataSyms + entry.lateRodataSyms:
                    path = directory / (symbol.getNameUnquoted() + '.s')
                    alignment = symbol.contextSym.getAlignment()
                    if alignment is None:
                        alignment = min(16, symbol.vram & -symbol.vram) if symbol.vram else 1
                    write_file(path, f'.section .rodata\n.align {alignment.bit_length() - 1}\n' + symbol.disassemble())
    finally:
        spimdisasm.common.GlobalConfig.RODATA_STRING_GUESSER_LEVEL = string_guesser
    return literals


def split_data_assembly(segment, target):
    directory = Path('asm', target, 'nonmatchings', segment.name)
    directory.mkdir(parents=True, exist_ok=True)
    section = segment.get_linker_section_linksection()
    string_guesser = spimdisasm.common.GlobalConfig.DATA_STRING_GUESSER_LEVEL
    spimdisasm.common.GlobalConfig.DATA_STRING_GUESSER_LEVEL = 0
    try:
        for symbol in segment.spim_section.get_section().symbolList:
            alignment = symbol.contextSym.getAlignment()
            if alignment is None:
                alignment = min(16, symbol.vram & -symbol.vram) if symbol.vram else 1
            path = directory / (symbol.getNameUnquoted() + '.s')
            write_file(path, f'.section {section}\n.align {alignment.bit_length() - 1}\n' + strip_zero_pads(symbol.disassemble()))
    finally:
        spimdisasm.common.GlobalConfig.DATA_STRING_GUESSER_LEVEL = string_guesser


# Splat folds zero-filled pad blocks into the preceding small-data literal, but each
# mwccgap placeholder holds one symbol; compiler alignment recreates the padding.
ZERO_PAD = re.compile(r'\nnonmatching (D_\w+)\n\n/\* Automatically generated and unreferenced pad \*/\n'
                      r'dlabel \1\n((?:[^\n]*\.(?:byte|short|word|space) 0x0+\n)+)enddlabel \1\n')


def strip_zero_pads(text):
    return ZERO_PAD.sub('\n', text)


def build_target(ninja, target, basename, entries):
    groups = {id(entry.segment.get_most_parent()): entry.segment.get_most_parent() for entry in entries}
    segments = [segment for group in groups.values() for segment in group.subsegments]
    linked = {segment.name: 'S' if segment.type == 'gas' else segment.type for segment in segments if segment.type in ('c', 'cpp', 'gas')}
    # The retail objects of original assembly units were aligned beyond their `.align` directives.
    text_align = {segment.name: segment.align for segment in segments if segment.type == 'gas' and segment.align}
    link_objects = {str(entry.object_path) for entry in entries if entry.object_path is not None}
    fallback_objects = set()

    data = Path('iso', basename + ('.rom' if target == 'main' else '')).read_bytes()
    pieces, code_units, literals, data_literals = [], [], {}, {}
    for seg in segments:
        if seg.type == 'o' and seg.name.startswith(f'asm/{target}/nonmatchings/') and seg.name.endswith('.s'):
            obj = str(Path('build', seg.name + '.o'))
            if obj not in fallback_objects:
                unit = Path(seg.name).parent.relative_to(Path('asm', target, 'nonmatchings')).as_posix()
                source = next(s for s in segments if s.name == unit and s.type in ('c', 'cpp'))
                function = next(f for f in source.spim_section.get_section().symbolList if f.getNameUnquoted() == Path(seg.name).stem)
                alignment = function.contextSym.getAlignment()
                if alignment is None:
                    alignment = min(16, function.vram & -function.vram) if function.vram else 1
                ninja.build(obj, 'ee_as', ['include/macro.inc', seg.name],
                            implicit=[CROSS + 'as', 'include/gte_macros.inc'], variables={'align': f'--align-section=.text:{alignment}'})
                fallback_objects.add(obj)
        if seg.type == 'o' and Path(seg.name).parts[0] == 'src' and not seg.section.startswith('.text'):
            # A compiled section placed by another image's layout, such as an overlay unit's small data in main.
            unit = str(Path(seg.name).relative_to('src').with_suffix(''))
            pieces.append(dict(unit=unit, path=None, section=seg.section, asmsection=seg.section, compiled=True))
        if seg.type in ('o', 'pad'):
            continue
        kind, unit = seg.type, seg.name
        if kind in ('asm', 'c', 'cpp', 'hasm', 'gas'):
            if not unit.endswith('.sinit'):
                code_units.append(unit)
            path = seg.asm_out_path() if kind == 'hasm' else Path(f'asm/{target}/{unit}.s')
            if kind in ('asm', 'c', 'cpp') and source_path(unit) is not None:
                literals[unit] = split_function_assembly(seg, target, data, link_objects)
                # Compiled code may use literals that the unit's assembly-owned rodata keeps under retail names.
                rodata = seg.siblings.get('.rodata')
                if kind in ('c', 'cpp') and rodata is not None and rodata.type == 'rodata':
                    data_literals[unit] = rodata_literals(rodata.spim_section.get_section(), target, data)
        elif hasattr(seg, 'asm_out_path'):
            path = seg.asm_out_path()
        else:
            path = seg.out_path()
        section = seg.get_linker_section_linksection()
        if section in ('.data', '.bss', '.sdata', '.sbss') and source_path(unit) is not None:
            split_data_assembly(seg, target)
        obj = Path('build', str(path) + '.o')
        if str(obj) in link_objects:
            alignment = seg.align or (min(16, seg.vram_start & -seg.vram_start) if seg.vram_start else 1)
            align = ' '.join(f'--align-section={s}:{alignment if s == section else 1}'
                             for s in ('.text', '.data', '.rodata', '.init', '.vtables', '.sdata', '.sbss', '.bss'))
            dependencies = [CROSS + 'as', 'include/macro.inc', 'include/gte_macros.inc']
            if kind.endswith('bin'):
                dependencies.append(str(seg.bin_path()))
            obj.parent.mkdir(parents=True, exist_ok=True)
            ninja.build(str(obj), 'ee_as', str(path), implicit=dependencies, variables={'align': align})
        mwsection = '.init' if unit.endswith('.sinit') else '.vtables' if unit.endswith('.vt') else section
        owner = unit.removesuffix('.sinit').removesuffix('.vt')
        pieces.append(dict(unit=owner, path=path, section=mwsection, asmsection=section, compiled=kind.startswith('.')))

    names = symbol_names(target)
    refs, defs = set(), set()
    for piece in pieces:
        if piece['unit'] in linked or piece['path'] is None:
            continue
        # Extraction-only references do not impose assembly linkage on compiled data.
        if str(Path('build', str(piece['path']) + '.o')) not in link_objects:
            continue
        assembly = piece['path'].read_text()
        refs.update(re.findall(r'(?:\.word\s+|%(?:hi|lo|gp_rel)\()([A-Za-z_.$][\w.$]*)', assembly))
        defs.update(asm_labels(piece['path']))
    refs_path = f'build/{target}/asm_refs.txt'
    write_file(refs_path, ''.join(name + '\n' for name in sorted(refs - defs)))
    main_names = declared_symbols('main')
    safe_names = declared_symbols(target)
    duplicate_names = {re.sub(r'_[0-9A-F]{6,8}$', '', n) for n in safe_names if re.search(r'_[0-9A-F]{6,8}$', n)} & safe_names
    source_dependencies = sorted({WIBO, CROSS + 'as', CROSS + 'objcopy',
                                  'tools/buildtools/mwcc.py', 'tools/setup.py', PATCHER,
                                  *map(str, symbol_name_files(target)),
                                  *map(str, Path('include').rglob('*.h')),
                                  *map(str, Path('tools/mwccgap/mwccgap').glob('*.py'))})
    return dict(target=target, basename=basename, entries=entries, linked=linked, link_objects=link_objects,
                pieces=pieces, code_units=code_units, names=names, refs_path=refs_path, main_names=main_names,
                duplicate_names=duplicate_names, source_dependencies=source_dependencies, literals=literals, data_literals=data_literals,
                text_align=text_align)


def split_text_objects(entries):
    """Objects whose text groups have another object or explicit padding between them."""
    seen, split, previous = set(), set(), None
    for entry in entries:
        if entry.section_order_type != '.text':
            continue
        if entry.segment.type == 'pad':
            previous = None
            continue
        obj = str(entry.object_path)
        if obj != previous:
            if obj in seen:
                split.add(obj)
            seen.add(obj)
            previous = obj
    return split


def build_units(ninja, image, owned_sections, owned_vtables, objdiff_units, nonmatching):
    """Compile edges for one image's source units; data ownership may span images."""
    target, entries, linked, pieces = image['target'], image['entries'], image['linked'], image['pieces']
    names, refs_path = image['names'], image['refs_path']
    split_text = split_text_objects(entries)
    commands = []
    for unit in dict.fromkeys([*image['code_units'], *linked]):
        src = source_path(unit)
        report = dict(name=f'{target}/{unit}', target_path=f'obj/{target}/{unit}.o',
                      metadata=dict(complete=False, progress_categories=[target]))
        if unit in image['code_units']:
            objdiff_units.append(report)
        if src is None:
            if unit in linked:
                raise ValueError(f'{unit}: linked source unit has no source file')
            continue
        if src.suffix == '.s':
            # Native bootstrap assembly is linked by Splat, without C/C++ progress credit.
            report['metadata']['source_path'] = str(src)
            continue
        is_c = src.suffix.lower() == '.c'
        is_gas = src.suffix == '.S'
        gcc = unit in GCC_FLAGS or is_gas
        if not is_gas:
            commands.append({'directory': str(Path.cwd()), 'file': str(src),
                             'arguments': ['clang' if is_c else 'clang++', '-m32', '-std=gnu89' if is_c else '-std=c++98',
                                           '-Iinclude', '-Isrc', '-fsyntax-only', str(src)]})
        sources = set()
        has_assembly = re.search(r'^\s*INCLUDE_(?:ASM|RODATA)\(', ''.join(source_lines(src, sources)), re.M) is not None
        report['metadata'].update(complete=unit in linked and not has_assembly, source_path=str(src))
        dependencies = image['source_dependencies'].copy()
        context = '' if unit in ('source/evmng', 'source/mailer', 'source/menu', 'source/webnews', 'system/libcc3d', 'source/particle', 'mw/runtime') else f'--context {CONTEXT}'
        if context:
            dependencies.append(CONTEXT)
        compiler = MWCC_TOOLCHAINS[MWCC_VERSIONS.get(unit, '3.0.1')]['compiler']
        dependencies.append(compiler)
        variables = {'compiler': compiler, 'flags': FILE_FLAGS.get(unit, DEFAULT_FLAGS), 'context': context,
                     'names': ' '.join('--symbol-names ' + str(path) for path in symbol_name_files(target))}
        obj = f'build/{target}/{src}.o'
        raw = str(Path(obj).with_suffix('.raw.o'))
        variables['raw'] = raw
        outputs = []
        if unit in linked:
            owned = owned_sections[unit]
            keep = f'build/{target}/keep/{unit}.txt'
            code = Path(f'asm/{target}/{unit}.s')
            functions = re.findall(r'^glabel (\S+)', code.read_text(), re.M) if code.exists() else []
            link = f'build/src/{unit}.{linked[unit]}.o'
            text_entries = [entry.section_link for entry in entries
                            if str(entry.object_path) == link and entry.section_link.startswith('.text.')]
            named_text = text_entries and link in split_text
            if named_text:
                functions = [name.removeprefix('.text.') for selector in text_entries for name in selector.split()]
            # Assembly fallbacks keep address-suffixed names until their source definition replaces them.
            keep_names = list(dict.fromkeys([names.get(function, function) for function in functions] + functions)) + sorted(owned_vtables[unit])
            write_file(keep, ''.join(name + '\n' for name in keep_names))
            keep_local = f'build/{target}/keep/{unit}.local.txt'
            if target == 'main':
                local_names = {name for piece in pieces if piece['unit'] != unit and piece['asmsection'] != '.text'
                               and piece['path'] is not None for name in asm_labels(piece['path'])} | image['duplicate_names']
            else:
                local_names = image['main_names'] | image['duplicate_names']
            write_file(keep_local, ''.join(name + '\n' for name in sorted(local_names)))
            extern = ' '.join('--extern-section ' + section for section in sorted(DATA_SECTIONS - owned))
            dependencies += [keep, keep_local, refs_path]
            outputs.append(link)
            link_input = obj if gcc else raw
            literals = ''
            if has_assembly:
                link_input = f'build/{target}/{src}.asm.o'
                variables['assembly'] = f'--asm-output {link_input}'
                outputs += [link_input, str(Path(link_input).with_suffix('.raw.o'))]
                if image['literals'].get(unit):
                    literal_path = f'build/{target}/keep/{unit}.literals.txt'
                    write_file(literal_path, ''.join(f'{name} {value}\n' for name, value in image['literals'][unit].items()))
                    dependencies.append(literal_path)
                    literals = f'--literals {literal_path} '
            if image['data_literals'].get(unit):
                data_literal_path = f'build/{target}/keep/{unit}.data_literals.txt'
                write_file(data_literal_path, ''.join(f'{name} {value}\n' for name, value in image['data_literals'][unit].items()))
                dependencies.append(data_literal_path)
                literals += f'--data-literals {data_literal_path} '
            # Separate text entries in the layout place functions out of compiler order.
            order = ''
            if len(text_entries) > 1:
                order_path = f'build/{target}/keep/{unit}.order.txt'
                write_file(order_path, ''.join(names.get(name, name) + '\n' for selector in text_entries
                                               for name in (part.removeprefix('.text.') for part in selector.split())))
                dependencies.append(order_path)
                order = f'--order {order_path} '
            named = '--named-text ' if named_text else ''
            text_align = f'--text-align {image["text_align"][unit]} ' if unit in image['text_align'] else ''
            ctors = '--keep-ctors ' if '.ctor' in owned else ''
            variables['link_command'] = (f'&& $python -m tools.buildtools.elf_patcher {extern} {order}{literals}{named}{ctors}{text_align}--keep-symbols {keep} --globalize-names {refs_path} '
                f'--keep-local-names {keep_local} {link_input} {link}')
        else:
            variables['flags'] += ' -DNON_MATCHING'
        dependencies += [str(path) for path in sorted(sources - {src})]
        rule = 'mwcc'
        if gcc:
            if src.suffix not in ('.c', '.S'):
                raise ValueError(f'{unit}: EE GCC requires a C or preprocessed assembly unit')
            rule = 'ee_gcc'
            # Complete GCC units link their normalized object; alias names stay intact there.
            if unit in linked and not has_assembly:
                variables['names'] = ''
            variables['flags'] = GCC_FLAGS.get(unit, '') + ('' if unit in linked else ' -DNON_MATCHING')
            version = GCC_VERSIONS.get(unit, GAS_VERSION if is_gas else '2.96')
            profile = GCC_TOOLCHAINS[version]
            assembler_profile = GCC_TOOLCHAINS[GCC_AS_VERSIONS.get(unit, version)]
            variables.update(gcc=profile['compiler'], gcc_cpp=profile['cpp'], gcc_as=assembler_profile['assembler'],
                             gcc_as_cpu=GCC_AS_CPUS.get(unit, '5900'))
            dependencies += [profile['compiler'], profile['cpp'], assembler_profile['assembler'], 'tools/buildtools/ee_gcc.py']
        ninja.build(obj, rule, str(src), implicit=dependencies, implicit_outputs=[raw] + outputs, variables=variables)
        if unit in linked or report['name'] in nonmatching:
            report['base_path'] = obj
        if unit in linked and has_assembly:
            attempt = f'build/{target}/nonmatching/{src}.o'
            attempt_raw = str(Path(attempt).with_suffix('.raw.o'))
            attempt_variables = variables | {'flags': variables['flags'] + ' -DNON_MATCHING',
                                             'raw': attempt_raw, 'assembly': '', 'link_command': ''}
            ninja.build(attempt, rule, str(src),
                        implicit=dependencies, implicit_outputs=[attempt_raw], variables=attempt_variables)
            if report['name'] in nonmatching:
                report['base_path'] = attempt
    return commands


def overlay_header(target, region):
    fields = [f'_{target}_{name}' for name in ('text_size', 'data_size', 'bss_size', 'init_start', 'init_end')]
    # MWLD requires declarations before WRITEW; later assignments supply the linked values.
    body = [f'{field} = 0;' for field in fields]
    body += [f'WRITEW {value};' for value in ('0x336F574D', f'OVERLAYID(.{target})', f'ADDR(.{target})', *fields)]
    body += [f'WRITEB 0x{value:02X};' for value in region.encode('ascii').ljust(32, b'\0')]
    return body + [f'_{target}_text_start = .;']


def target_layout(target, basename, entries, linked):
    """One output section of the joint MWLD link, in Splat's layout order."""
    overlay = target != 'main'
    region = f'{target}.prg' if overlay else 'main'
    body = overlay_header(target, region) if overlay else []
    objects, seen, boundaries = [], set(), set()
    starts = {'data_start': DATA_SECTIONS, 'bss_start': {'.sbss', '.bss'}}
    ctor_entries = [entry for entry in entries if entry.section_link == '.ctor']
    has_init = any(entry.segment.name == 'static_init' for entry in entries)
    if ctor_entries and has_init:
        raise ValueError(f'{target}: constructor table has both compiled and assembly ownership')
    has_init = has_init or bool(ctor_entries)
    named_text = split_text_objects(entries)
    for entry in entries:
        if entry.segment.type == 'pad':
            body.append(f'. = . + 0x{entry.segment.size:X};')
            continue
        obj = str(entry.object_path)
        selector = entry.section_link
        if selector.startswith('.text.') and obj not in named_text:
            selector = '.text'
        if (obj, selector) in seen:
            continue
        seen.add((obj, selector))
        if obj not in objects:
            objects.append(obj)
        if entry.section_order_type in ('.rodata', '.init') and entry.section_order_type not in boundaries:
            body.append('. = ALIGN(0x80);')
            boundaries.add(entry.section_order_type)
        if overlay:
            for name, sections in starts.items():
                if name not in boundaries and entry.section_order_type in sections:
                    body += ['. = ALIGN(0x80);', f'_{target}_{name} = .;']
                    boundaries.add(name)
        if entry.segment.name == 'static_init' or (ctor_entries and entry is ctor_entries[0]):
            # The initializer table is 16-byte aligned; the last .init object may end short of it.
            body += [f'_{target}_init_start = .;'] if overlay else ['. = ALIGN(0x10);', '__static_init = .;']
        if target == 'main' and entry.section_order_type == '.sdata' and '.sdata' not in boundaries:
            # Small data starts 0x8000 below GP; the empty exception table precedes it.
            boundaries.add('.sdata')
            body += ['_gp = . + 0x8000;', '__exception_table_start__ = .;', '__overlay_info = .;']
        body.extend(f'{flat_name(obj)} ({section})' for section in selector.split())
        if ctor_entries and entry is ctor_entries[-1]:
            body.append(f'_{target}_static_init_end = .;' if overlay else '__static_init_end = .;')
    if overlay:
        for name in starts:
            if name not in boundaries:
                body += ['. = ALIGN(0x80);', f'_{target}_{name} = .;']
        body += ['. = ALIGN(0x80);', f'_{target}_text_size = _{target}_data_start - _{target}_text_start;',
                 f'_{target}_data_size = _{target}_bss_start - _{target}_data_start;',
                 f'_{target}_bss_size = . - _{target}_bss_start;']
        if has_init:
            body.append(f'_{target}_init_end = _{target}_static_init_end;')
        else:
            body += [f'_{target}_init_start = _{target}_bss_start;', f'_{target}_init_end = _{target}_bss_start;']
        if target == 'gcmn':
            # The heap starts after GCMN, the largest overlay, as in retail (_end = _gcmn_bss_end).
            body.append('_end = .;')
    segment = entries[0].segment.get_most_parent()
    memory = (f'{region} (RWX) : ORIGIN = 0x{segment.vram_start:X}, LENGTH = 0' if target == 'main' else
              f'{region} (RWXO) : ORIGIN = 0x{segment.vram_start:X}, LENGTH = 0 > {basename}')
    section = [f'\t.{target} :', '\t{', *(f'\t\t{line}' for line in body), f'\t}} > {region}']
    fixed = ['config/undefined_syms.txt', f'build/undefined_funcs_auto_{target}.txt', f'build/undefined_syms_auto_{target}.txt']
    imports = config_path(target, '.imports.txt')
    if imports.exists():
        fixed.append(str(imports))
    info = dict(basename=basename, section=region, names=list(map(str, symbol_name_files(target))), fixed=fixed)
    code = {f'build/src/{unit}.{kind}.o' for unit, kind in linked.items()}
    return dict(target=target, memory=memory, section=section, objects=objects, info=info, code=code)


def flat_name(path):
    # LCF file references cannot contain directories.
    name = Path(path).relative_to('build').as_posix().replace('/', '.')
    # MWLD 2.4 cannot open an object whose name is longer than 63 characters.
    if len(name) > 63:
        name = 'h' + hashlib.sha1(name.encode()).hexdigest()[:8] + '.' + name[-53:]
    return name


def build_link(ninja, layouts):
    lcf = ['MEMORY', '{', *(f'\t{layout["memory"]}' for layout in layouts), '}', '', 'SECTIONS', '{']
    for layout in layouts:
        lcf += layout['section'] + ['']
    lcf.append('}')
    write_file('build/link.lcf', '\n'.join(lcf) + '\n')
    objects, targets = {}, {}
    owners = {obj: layout['target'] for layout in layouts for obj in layout['code']}
    for layout in layouts:
        targets[layout['target']] = layout['info']
        for obj in layout['objects']:
            # A compiled unit belongs to its code image, even when main holds its small data.
            objects.setdefault(obj, dict(path=obj, name=flat_name(obj), target=owners.get(obj, layout['target'])))
    if len({obj['name'] for obj in objects.values()}) != len(objects):
        raise ValueError('link objects have colliding staged filenames')
    retail = read_elf(Path('iso/SLUS_202.67').read_bytes())
    multidefs = {info['section']: set() for info in targets.values()}
    for _, symbol in elf_symbols(retail):
        if symbol['st_info']['bind'] == 'STB_LOPROC' and isinstance(symbol['st_shndx'], int):
            section = retail.get_section(symbol['st_shndx']).name
            if section in multidefs:
                multidefs[section].add(symbol.name)
    for info in targets.values():
        info['multidefs'] = sorted(multidefs[info['section']])
    manifest = dict(objects=list(objects.values()), targets=targets)
    write_file('build/link.json', json.dumps(manifest, indent=1) + '\n')
    infos = targets.values()
    main = targets['main']
    outputs = [f'build/{info["basename"]}.{suffix}' for info in infos for suffix in ('rom', 'map')]
    extra = sorted({path for info in infos for path in [*info['names'], *info['fixed']]})
    tools = [LINKER, WIBO, CROSS + 'objcopy', 'tools/buildtools/mwld.py', 'tools/setup.py', PATCHER, 'build/link.json']
    ninja.build(f'build/{main["basename"]}.elf', 'mwld', 'build/link.lcf', implicit=list(objects) + extra + tools,
                implicit_outputs=outputs + [f'build/{main["basename"]}.xMAP'])
    for target, info in targets.items():
        ninja.build(f'build/{info["basename"]}.rom.ok', 'sha1sum', str(config_path(target, '.checksum.sha1')),
                    implicit=[f'build/{info["basename"]}.rom'])


def build_objdiff_objects(units):
    for unit in units:
        output = Path(unit['target_path'])
        output.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run([CROSS + 'as', *AS_FLAGS.split(), '-o', str(output), f'asm/{unit["name"]}.s'], check=True)
        restore_names(output, symbol_names(unit['name'].split('/', 1)[0]))
    print(f'Prepared {len(units)} objdiff reference objects.')


def configure(noclean, objdiff, nonmatching=()):
    asm_labels.cache_clear()
    symbol_names.cache_clear()
    source_path.cache_clear()
    subprocess.run(['sha1sum', '-c', 'config/iso.sha1'], check=True)
    if not noclean:
        clean()
    Path('build').mkdir(exist_ok=True)
    subprocess.run([CROSS + 'objcopy', '-I', 'elf32-little', '-O', 'binary', '--only-section=main',
                    'iso/SLUS_202.67', 'iso/SLUS_202.67.rom'], check=True)
    units = []
    python = Path(sys.executable)
    if python.is_relative_to(Path.cwd()):
        python = python.relative_to(Path.cwd())
    with open('build.ninja', 'w') as file:
        ninja = ninja_syntax.Writer(file)
        ninja.variable('ninja_required_version', '1.10')
        ninja.variable('cross', CROSS)
        ninja.variable('python', shlex.quote(str(python)))
        ninja.variable('asflags', AS_FLAGS)
        ninja.rule('ee_as', '${cross}as $asflags $align -o $out $in', description='AS $in')
        compile_command = (f'$python -m tools.buildtools.mwcc --compiler $compiler --wibo {WIBO} '
                           f'$context $assembly $names --source $in --output $out --raw $raw -- {BASE_FLAGS} $flags $link_command')
        ninja.rule('mwcc', compile_command, description='MWCC $in', depfile='$out.d', deps='gcc')
        gcc_command = ('$python -m tools.buildtools.ee_gcc --compiler $gcc --cpp $gcc_cpp --assembler $gcc_as '
                       '--assembler-cpu $gcc_as_cpu $assembly $names --source $in --output $out --raw $raw -- $flags $link_command')
        ninja.rule('ee_gcc', gcc_command, description='EE GCC $in', depfile='$out.d', deps='gcc')
        ninja.rule('mwld', f'$python -m tools.buildtools.mwld --linker {LINKER} --wibo {WIBO} '
                   '$in', description='MWLD $out')
        ninja.rule('sha1sum', 'sha1sum -c $in && touch $out', description='CHECK $in')
        ninja.build('build/iso.ok', 'sha1sum', 'config/iso.sha1', implicit=[f'iso/{b}' for b in TARGETS.values()])
        contexts = []
        for target, basename in TARGETS.items():
            symbols.spim_context = spimdisasm.common.Context()
            symbols.reset_symbols()
            split.main([config_path(target)], modes=['all'], verbose=False, use_cache=False)
            contexts.append(build_target(ninja, target, basename, split.linker_writer.entries))
        # A unit with no code is linked when its layout selects compiled data from its source.
        code_linked = {unit for context in contexts for unit in context['linked']}
        data_only = {}
        for context in contexts:
            for piece in context['pieces']:
                unit = piece['unit']
                if piece['compiled'] and piece['path'] is None and unit not in code_linked and source_path(unit):
                    data_only.setdefault(unit, []).append((context, piece['section']))
        for unit, placements in data_only.items():
            home = next((context for context, section in placements if section in ('.data', '.rodata', '.init', '.bss')),
                        placements[0][0])
            home['linked'][unit] = source_path(unit).suffix.lower().lstrip('.')
        # An overlay unit's compiled small data and vtables may be placed in main's layout.
        owned_sections = {unit: set() for context in contexts for unit in context['linked']}
        owned_vtables = {unit: set() for unit in owned_sections}
        for context in contexts:
            for piece in context['pieces']:
                assembly_linked = (piece['path'] is not None
                                   and f"build/{piece['path']}.o" in context['link_objects'])
                if piece['compiled'] or (piece['unit'] in context['linked'] and not assembly_linked):
                    owned_sections[piece['unit']].add(piece['section'])
                # A vtable segment is source-owned only once its assembly copy leaves the link (linker_entry: false).
                if (piece['unit'] in owned_vtables and piece['section'] == '.vtables' and piece['path'] is not None
                        and f"build/{piece['path']}.o" not in context['link_objects']):
                    owned_vtables[piece['unit']].update(context['names'].get(name, name) for name in asm_labels(piece['path']))
        linked = {f'build/src/{unit}.{kind}.o' for context in contexts for unit, kind in context['linked'].items()}
        native = {str(entry.object_path) for context in contexts for entry in context['entries']
                  if entry.segment.type == 'hasm' and entry.object_path is not None and str(entry.object_path).startswith('build/src/')}
        actual = {path for context in contexts for path in context['link_objects'] if path.startswith('build/src/')}
        if actual != linked | native:
            raise ValueError(f'source units and linked objects disagree: {sorted(actual ^ (linked | native))}')
        commands = []
        for context in contexts:
            commands += build_units(ninja, context, owned_sections, owned_vtables, units, nonmatching)
        build_link(ninja, [target_layout(c['target'], c['basename'], c['entries'], c['linked']) for c in contexts])
        ninja.default(['build/iso.ok'] + [f'build/{basename}.rom.ok' for basename in TARGETS.values()])
    if objdiff:
        selected = [unit for unit in units if unit['name'] in nonmatching and 'base_path' in unit]
        missing = set(nonmatching) - {unit['name'] for unit in selected}
        if missing:
            raise ValueError(f'No source unit for: {", ".join(sorted(missing))}')
        if selected:
            ninja_path = shutil.which('ninja') or str(Path(sys.executable).with_name('ninja'))
            subprocess.run([ninja_path] + [unit['base_path'] for unit in selected], check=True)
        configuration = {'$schema': 'https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json',
                         'min_version': '3.8.3',
                         'custom_make': 'ninja', 'build_target': False, 'build_base': True,
                         'watch_patterns': ['src/**/*.c', 'src/**/*.cpp', 'src/**/*.CPP', 'src/**/*.S', 'include/**/*', 'tools/buildtools/*'],
                         'progress_categories': [{'id': target, 'name': basename} for target, basename in TARGETS.items()],
                         'units': units}
        write_file('objdiff.json', json.dumps(configuration, indent=2) + '\n')
        build_objdiff_objects(units)
    write_file('compile_commands.json', json.dumps(commands, indent=2) + '\n')
    print(f'Configured {len(TARGETS)} images; {sum(u["metadata"]["complete"] for u in units)} complete source units.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('-noc', '--noclean', action='store_true', help='keep existing split and build artifacts')
    parser.add_argument('-objdiff', '--objdiff', action='store_true', help='keep the build and prepare reference objects for objdiff')
    parser.add_argument('--nonmatching', action='append', default=[], metavar='TARGET/UNIT',
                        help='build and enable a source attempt in objdiff (repeatable; implies --objdiff)')
    args = parser.parse_args()
    objdiff = args.objdiff or bool(args.nonmatching)
    configure(args.noclean or objdiff, objdiff, args.nonmatching)
