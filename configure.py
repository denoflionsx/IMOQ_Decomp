#!/usr/bin/env python3
"""Split the retail images and configure Ninja from the Splat layouts."""
import argparse
import ast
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

TARGETS = {
    'main': 'SLUS_202.67', 'gcmn': 'GCMN.PRG', 'demo': 'DEMO.PRG',
    'desktop': 'DESKTOP.PRG', 'toppage': 'TOPPAGE.PRG',
}
COMPILER = 'tools/toolchain/mwcps2-3.0.1-020123/mwccps2.exe'
LINKER = 'tools/toolchain/mwldps2-2.4-001213/mwldps2.exe'
WIBO = 'tools/toolchain/wibo'
PATCHER = 'tools/buildtools/elf_patcher.py'
CONTEXT = 'tools/buildtools/mwcc_context.cpp'
BASE_FLAGS = '-c -g -Cpp_exceptions off -RTTI off -str readonly -Iinclude'
DEFAULT_FLAGS = '-O2,p -inline auto'
FILE_FLAGS = {
    'source/mwUtils_PS2': '-O2', 'system/main': '-O2',
    'source/MediaTbl': '-O2', 'source/NameCodeTbl': '-O2',
    'source/desktop': '-O2', 'source/htmltbl': '-O2',
    'source/walltbl': '-O2', 'source/wavetbl': '-O2',
    'system/fade': '-O2,p', 'source/snow': '-O2,p',
    'system/oakdebug': '-O4,p', 'system/shadow': '-O4,p -inline auto',
    'source/water': '-O4,p -inline auto',
    'system/system': '-O2,p -inline auto -Isrc',
}
DATA_SECTIONS = {'.data', '.rodata', '.sdata', '.sbss', '.bss', '.init', '.vtables'}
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
                 if p.suffix.lower() in ('.c', '.cpp')), None)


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


DATA_SIZES = {'byte': 1, 'short': 2, 'word': 4, 'long': 4, 'float': 4, 'double': 8}


def rodata_symbols(text, image):
    """Retail literal extents, excluding trailing string padding."""
    labels, items = [], {}
    for line in text.splitlines():
        label = re.fullmatch(r'\s*[dj]label ([^\s,]+)(?:, local)?', line)
        if label:
            labels.append([label.group(1), None])
            continue
        data = re.match(r'\s*/\* ([0-9A-F]+) [0-9A-F]+(?: [0-9A-F]+)? \*/\s+\.(\w+)\s+(.*)$', line)
        if not data:
            continue
        offset, kind, value = int(data.group(1), 16), data.group(2), data.group(3).strip()
        size = len(ast.literal_eval(value)) + (kind == 'asciz') if kind in ('ascii', 'asciz') else DATA_SIZES[kind]
        if kind == 'asciz':
            size = (size + 3) & ~3
        items[offset] = (kind, value, size)
        for entry in labels:
            if entry[1] is None:
                entry[1] = offset
    labels = [entry for entry in labels if entry[1] is not None]
    if not labels:
        return []
    end = max(offset + size for offset, (_, _, size) in items.items())
    symbols_out = []
    for index, (name, start) in enumerate(labels):
        stop = labels[index + 1][1] if index + 1 < len(labels) else end
        kind, value, _ = items[start]
        if kind in ('ascii', 'asciz'):
            length = len(ast.literal_eval(value)) + (kind == 'asciz')
            if not any(image[start + length:stop]):
                stop = start + length
        symbols_out.append((name, start, stop))
    return symbols_out


def split_function_assembly(segment, target, segments):
    directory = Path('asm', target, 'nonmatchings', segment.name)
    directory.mkdir(parents=True, exist_ok=True)
    rodata = segment.siblings.get('.rodata')
    rodata_section = rodata.spim_section.get_section() if rodata is not None else None
    entries = spimdisasm.mips.FunctionRodataEntry.getAllEntriesFromSections(segment.spim_section.get_section(), rodata_section)
    # Emit string padding explicitly for mwccgap's byte-array placeholders.
    string_guesser = spimdisasm.common.GlobalConfig.RODATA_STRING_GUESSER_LEVEL
    data_string_guesser = spimdisasm.common.GlobalConfig.DATA_STRING_GUESSER_LEVEL
    spimdisasm.common.GlobalConfig.RODATA_STRING_GUESSER_LEVEL = 0
    spimdisasm.common.GlobalConfig.DATA_STRING_GUESSER_LEVEL = 0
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
                    write_file(path, '.section .rodata\n' + symbol.disassemble())
        for section in ('.data', '.bss'):
            sibling = next((s for s in segments if s.name == segment.name and hasattr(s, 'spim_section')
                            and s.get_linker_section_linksection() == section), None)
            if sibling is not None:
                for symbol in sibling.spim_section.get_section().symbolList:
                    path = directory / (symbol.getNameUnquoted() + '.s')
                    alignment = min(16, symbol.vram & -symbol.vram) if symbol.vram else 1
                    write_file(path, f'.section {section}\n.align {alignment.bit_length() - 1}\n' + symbol.disassemble())
    finally:
        spimdisasm.common.GlobalConfig.RODATA_STRING_GUESSER_LEVEL = string_guesser
        spimdisasm.common.GlobalConfig.DATA_STRING_GUESSER_LEVEL = data_string_guesser


def build_target(ninja, target, basename, entries):
    groups = {id(entry.segment.get_most_parent()): entry.segment.get_most_parent() for entry in entries}
    segments = [segment for group in groups.values() for segment in group.subsegments]
    linked = {segment.name: segment.type for segment in segments if segment.type in ('c', 'cpp')}
    link_objects = {str(entry.object_path) for entry in entries if entry.object_path is not None}

    pieces, code_units = [], []
    for seg in segments:
        if seg.type == 'o' and Path(seg.name).parts[0] == 'src' and not seg.section.startswith('.text'):
            # A compiled section placed by another image's layout, such as an overlay unit's small data in main.
            unit = str(Path(seg.name).relative_to('src').with_suffix(''))
            pieces.append(dict(unit=unit, path=None, section=seg.section, asmsection=seg.section, compiled=True))
        if seg.type in ('o', 'pad'):
            continue
        kind, unit = seg.type, seg.name
        if kind in ('asm', 'c', 'cpp'):
            if not unit.endswith('.sinit'):
                code_units.append(unit)
            path = Path(f'asm/{target}/{unit}.s')
            if source_path(unit) is not None:
                split_function_assembly(seg, target, segments)
        elif hasattr(seg, 'asm_out_path'):
            path = seg.asm_out_path()
        else:
            path = seg.out_path()
        section = seg.get_linker_section_linksection()
        obj = Path('build', str(path) + '.o')
        if str(obj) in link_objects:
            alignment = min(16, seg.vram_start & -seg.vram_start) if seg.vram_start else 1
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
        assembly = piece['path'].read_text()
        refs.update(re.findall(r'(?:\.word\s+|%(?:hi|lo|gp_rel)\()([A-Za-z_.$][\w.$]*)', assembly))
        defs.update(asm_labels(piece['path']))
    refs_path = f'build/{target}/asm_refs.txt'
    write_file(refs_path, ''.join(name + '\n' for name in sorted(refs - defs)))
    main_names = declared_symbols('main')
    safe_names = declared_symbols(target)
    duplicate_names = {re.sub(r'_[0-9A-F]{6,8}$', '', n) for n in safe_names if re.search(r'_[0-9A-F]{6,8}$', n)} & safe_names
    source_dependencies = sorted({COMPILER, WIBO, CROSS + 'as', CROSS + 'objcopy',
                                  'tools/buildtools/mwcc.py', PATCHER,
                                  *map(str, symbol_name_files(target)),
                                  *map(str, Path('include').rglob('*.h')),
                                  *map(str, Path('tools/mwccgap/mwccgap').glob('*.py'))})
    return dict(target=target, basename=basename, entries=entries, linked=linked, link_objects=link_objects,
                pieces=pieces, code_units=code_units, names=names, refs_path=refs_path, main_names=main_names,
                duplicate_names=duplicate_names, source_dependencies=source_dependencies, data_only=set(),
                image=str(Path('iso', basename + ('.rom' if target == 'main' else ''))))


def build_units(ninja, image, owned_sections, owned_vtables, objdiff_units, nonmatching):
    """Compile edges for one image's source units; data ownership may span images."""
    target, entries, linked, pieces = image['target'], image['entries'], image['linked'], image['pieces']
    names, refs_path = image['names'], image['refs_path']
    for unit in image['code_units']:
        src = source_path(unit)
        report = dict(name=f'{target}/{unit}', target_path=f'obj/{target}/{unit}.o',
                      metadata=dict(complete=False, progress_categories=[target]))
        if unit not in image['data_only']:
            objdiff_units.append(report)
        if src is None:
            if unit in linked:
                raise ValueError(f'{unit}: linked source unit has no source file')
            continue
        sources = [src]
        if unit == 'system/system':
            sources += sorted(Path('src/system').glob('sys*.cpp'))
        has_assembly = any(re.search(r'^\s*INCLUDE_(?:ASM|RODATA)\(', path.read_text(), re.M) for path in sources)
        report['metadata'].update(complete=unit in linked and not has_assembly, source_path=str(src))
        dependencies = image['source_dependencies'].copy()
        context = '' if unit == 'source/webnews' else f'--context {CONTEXT}'
        if context:
            dependencies.append(CONTEXT)
        variables = {'flags': FILE_FLAGS.get(unit, DEFAULT_FLAGS), 'context': context,
                     'names': ' '.join('--symbol-names ' + str(path) for path in symbol_name_files(target))}
        outputs = []
        if unit in linked:
            owned = owned_sections[unit]
            keep = f'build/{target}/keep/{unit}.txt'
            code = Path(f'asm/{target}/{unit}.s')
            functions = re.findall(r'^glabel (\S+)', code.read_text(), re.M) if code.exists() else []
            keep_names = [names.get(function, function) for function in functions] + sorted(owned_vtables[unit])
            write_file(keep, ''.join(name + '\n' for name in keep_names))
            keep_local = f'build/{target}/keep/{unit}.local.txt'
            if target == 'main':
                local_names = {name for piece in pieces if piece['unit'] != unit and piece['asmsection'] != '.text'
                               and piece['path'] is not None for name in asm_labels(piece['path'])}
            else:
                local_names = image['main_names'] | image['duplicate_names']
            write_file(keep_local, ''.join(name + '\n' for name in sorted(local_names)))
            extern = ' '.join('--extern-section ' + section for section in sorted(DATA_SECTIONS - owned))
            link = f'build/src/{unit}{src.suffix.lower()}.o'
            dependencies += [keep, keep_local, refs_path]
            outputs.append(link)
            link_input = f'build/{target}/{src}.raw.o'
            if has_assembly:
                link_input = f'build/{target}/{src}.asm.o'
                variables['assembly'] = f'--asm-output {link_input}'
                outputs += [link_input, str(Path(link_input).with_suffix('.raw.o'))]
            literals = ''
            if has_assembly:
                # Fallbacks name literals that MWCC pooled with compiled code; record their retail bytes.
                rodata = next((piece['path'] for piece in pieces if piece['unit'] == unit and piece['asmsection'] == '.rodata'
                               and piece['path'] is not None and piece['path'].exists()), None)
                if rodata is not None:
                    data = Path(image['image']).read_bytes()
                    literal_path = f'build/{target}/keep/{unit}.literals.txt'
                    write_file(literal_path, ''.join(f'{name} {data[start:stop].hex()}\n'
                                                     for name, start, stop in rodata_symbols(rodata.read_text(), data)
                                                     if names.get(name, name).startswith('@')))
                    dependencies.append(literal_path)
                    literals = f'--literals {literal_path} '
            # Separate text entries in the layout place functions out of compiler order.
            text_entries = [entry.section_link for entry in entries
                            if str(entry.object_path) == link and entry.section_link.startswith('.text.')]
            order = ''
            if len(text_entries) > 1:
                order_path = f'build/{target}/keep/{unit}.order.txt'
                write_file(order_path, ''.join(names.get(name, name) + '\n' for selector in text_entries
                                               for name in (part.removeprefix('.text.') for part in selector.split())))
                dependencies.append(order_path)
                order = f'--order {order_path} '
            variables['link_command'] = (f'&& $python {PATCHER} {extern} {order}{literals}--keep-symbols {keep} --globalize-names {refs_path} '
                f'--keep-local-names {keep_local} {link_input} {link}')
        else:
            variables['flags'] += ' -DNON_MATCHING'
        obj = f'build/{target}/{src}.o'
        raw = str(Path(obj).with_suffix('.raw.o'))
        variables['raw'] = raw
        dependencies += [str(path) for path in sources if path != src]
        ninja.build(obj, 'mwcc', str(src), implicit=dependencies, implicit_outputs=[raw] + outputs, variables=variables)
        if unit in linked or report['name'] in nonmatching:
            report['base_path'] = obj
        if unit in linked and has_assembly:
            attempt = f'build/{target}/nonmatching/{src}.o'
            attempt_raw = str(Path(attempt).with_suffix('.raw.o'))
            attempt_variables = variables | {'flags': variables['flags'] + ' -DNON_MATCHING',
                                             'raw': attempt_raw, 'assembly': '', 'link_command': ''}
            ninja.build(attempt, 'mwcc', str(src),
                        implicit=dependencies, implicit_outputs=[attempt_raw], variables=attempt_variables)
            if report['name'] in nonmatching:
                report['base_path'] = attempt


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
    has_init = any(entry.segment.name == 'static_init' for entry in entries)
    small_data = False
    for entry in entries:
        if entry.segment.type == 'pad':
            body.append(f'. = . + 0x{entry.segment.size:X};')
            continue
        obj = str(entry.object_path)
        # MWCC function sections share the name .text and stay in object order.
        selector = '.text' if entry.section_link.startswith('.text.') else entry.section_link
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
        if entry.segment.name == 'static_init':
            body.append(f'_{target}_init_start = .;' if overlay else '__static_init = .;')
        if target == 'main' and entry.section_order_type == '.sdata' and not small_data:
            # Small data starts 0x8000 below GP; the empty exception table precedes it.
            small_data = True
            body += ['_gp = . + 0x8000;', '__exception_table_start__ = .;', '__overlay_info = .;']
        body.append(f'{flat_name(obj)} ({selector})')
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
    segment = entries[0].segment.get_most_parent()
    memory = (f'{region} (RWX) : ORIGIN = 0x{segment.vram_start:X}, LENGTH = 0' if target == 'main' else
              f'{region} (RWXO) : ORIGIN = 0x{segment.vram_start:X}, LENGTH = 0 > {basename}')
    section = [f'\t.{target} :', '\t{', *(f'\t\t{line}' for line in body), f'\t}} > {region}']
    fixed = [f'build/undefined_funcs_auto_{target}.txt', f'build/undefined_syms_auto_{target}.txt']
    info = dict(basename=basename, section=region, misc=str(config_path(target, '.misc.txt')), fixed=fixed)
    code = {f'build/src/{unit}.{kind}.o' for unit, kind in linked.items()}
    return dict(target=target, memory=memory, section=section, objects=objects, info=info, code=code)


def flat_name(path):
    # LCF file references cannot contain directories.
    return Path(path).relative_to('build').as_posix().replace('/', '.')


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
    extra = [path for info in infos for path in (info['misc'], *info['fixed'])]
    tools = [LINKER, WIBO, CROSS + 'objcopy', 'tools/buildtools/mwld.py', PATCHER, 'build/link.json']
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
        compile_command = (f'$python tools/buildtools/mwcc.py --compiler {COMPILER} --wibo {WIBO} '
                           f'$context $assembly $names --source $in --output $out --raw $raw -- {BASE_FLAGS} $flags $link_command')
        ninja.rule('mwcc', compile_command, description='MWCC $in', depfile='$out.d', deps='gcc')
        ninja.rule('mwld', f'$python tools/buildtools/mwld.py --linker {LINKER} --wibo {WIBO} '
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
            home['code_units'].append(unit)
            home['data_only'].add(unit)
        # An overlay unit's compiled small data and vtables may be placed in main's layout.
        owned_sections = {unit: set() for context in contexts for unit in context['linked']}
        owned_vtables = {unit: set() for unit in owned_sections}
        for context in contexts:
            for piece in context['pieces']:
                if piece['unit'] in context['linked'] or piece['compiled']:
                    owned_sections[piece['unit']].add(piece['section'])
                if piece['unit'] in owned_vtables and piece['section'] == '.vtables' and piece['path'] is not None:
                    owned_vtables[piece['unit']].update(context['names'].get(name, name) for name in asm_labels(piece['path']))
        linked = {f'build/src/{unit}.{kind}.o' for context in contexts for unit, kind in context['linked'].items()}
        actual = {path for context in contexts for path in context['link_objects'] if path.startswith('build/src/')}
        if actual != linked:
            raise ValueError(f'source units and linked objects disagree: {sorted(actual ^ linked)}')
        for context in contexts:
            build_units(ninja, context, owned_sections, owned_vtables, units, nonmatching)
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
                         'watch_patterns': ['src/**/*.c', 'src/**/*.cpp', 'src/**/*.CPP', 'include/**/*', 'tools/buildtools/*'],
                         'progress_categories': [{'id': target, 'name': basename} for target, basename in TARGETS.items()],
                         'units': units}
        write_file('objdiff.json', json.dumps(configuration, indent=2) + '\n')
        build_objdiff_objects(units)
    commands = [{'directory': str(Path.cwd()), 'file': u['metadata']['source_path'],
                 'arguments': ['clang++', '-m32', '-std=c++98', '-Iinclude', '-Isrc', '-fsyntax-only', u['metadata']['source_path']]}
                for u in units if 'base_path' in u]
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
