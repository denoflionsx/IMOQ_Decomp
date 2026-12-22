#!/usr/bin/env python3
"""Link the main program and overlays and extract their ROMs and maps."""
import argparse
import json
import os
import re
import shutil
import subprocess
from bisect import bisect_left
from collections import Counter, defaultdict, deque
from concurrent.futures import ThreadPoolExecutor
from itertools import groupby
from pathlib import Path

from tools.setup import JANUARY_LINKER_HASH, LINKER_HASH, file_matches
from .elf_patcher import CROSS, mark_dead_sections, objcopy, read_elf, rename_symbols, symbols

OVERLAY_SUFFIX = '$overlay$'
GNU_ONLY = ('.MIPS.abiflags', '.gnu.attributes')
ALLOC_SECS = {'.text', '.data', '.rodata', '.sdata', '.sbss', '.bss', '.init', '.vtables', '.ctor', '.vutext', '.vudata', '.vubss'}
PLACED = ('.text', '.data', '.rodata', '.sdata', '.sbss', '.bss', '.init', '.vudata')
SEGMENT_ALIGNMENT = 0x80


def object_info(elf):
    sections = {s.name for s in elf.iter_sections() if s.name in ALLOC_SECS and s['sh_size']}
    defined, undefined = set(), set()
    for _, symbol in symbols(elf):
        if symbol['st_shndx'] == 'SHN_COMMON':
            sections.add('COMMON')
        if not symbol.name or symbol['st_info']['type'] in ('STT_SECTION', 'STT_FILE'):
            continue
        if symbol['st_shndx'] == 'SHN_UNDEF':
            undefined.add(symbol.name)
        elif symbol['st_info']['bind'] != 'STB_LOCAL':
            defined.add(symbol.name)
    return defined, undefined, sections


def compute_dead_sections(manifest):
    """Prune before linking. MWLD 2.4 needs KEEP_SECTION even with -dead."""
    objects = manifest['objects']
    gp_mode = manifest.get('gp_mode', 'infection')
    raw_sections = {}
    global_defs = defaultdict(list)
    for obj in objects:
        oname, target = obj['name'], obj['target']
        elf = read_elf(Path(obj['path']).read_bytes())
        secs = list(elf.iter_sections())
        symtab = list(elf.get_section_by_name('.symtab').iter_symbols())
        for sym in symtab:
            idx = sym['st_shndx']
            if not isinstance(idx, int) or idx <= 0 or secs[idx].name not in ALLOC_SECS:
                continue
            if not sym.name or sym['st_info']['type'] in ('STT_SECTION', 'STT_FILE') or sym['st_info']['bind'] == 'STB_LOCAL':
                continue
            global_defs[target, sym.name].append((oname, idx))
            if target != 'main':
                global_defs['ANY_OVL', sym.name].append((oname, idx))
        sec_rels = defaultdict(list)
        for sec in secs:
            if sec['sh_type'] == 'SHT_REL' and secs[sec['sh_info']].name in ALLOC_SECS:
                for rel in sec.iter_relocations():
                    sec_rels[sec['sh_info']].append(symtab[rel['r_info_sym']])
        for idx, sec in enumerate(secs):
            if sec.name in ALLOC_SECS and sec['sh_size'] > 0:
                raw_sections[(oname, idx)] = (sec.name, target, sec_rels[idx])

    retail = {obj['name'] for obj in objects if obj.get('retail')}

    def resolve(target, name):
        # A split object already holds the copies of inline functions that the retail linker kept.
        for scope in (target, 'main'):
            for node in global_defs.get((scope, name), ()):
                if node[0] in retail:
                    return node
        prefer_local = gp_mode == 'outbreak' and target != 'main' and manifest['version'] != 'jp'
        order = (target, 'main', 'ANY_OVL') if prefer_local else ('main', target, 'ANY_OVL')
        for scope in order:
            cands = global_defs.get((scope, name))
            if cands:
                return cands[0]
        return None

    visited = {node for node, (section, _, _) in raw_sections.items()
               if node[0] in retail or section in ('.ctor', '.vutext', '.vudata', '.vubss')}
    entry = resolve('main', 'ENTRYPOINT')
    if entry in raw_sections:
        visited.add(entry)
    queue = deque(visited)
    while queue:
        node = queue.popleft()
        _, target, rels = raw_sections[node]
        for sym in rels:
            index = sym['st_shndx']
            if index == 'SHN_UNDEF':
                dest = resolve(target, sym.name)
            elif isinstance(index, int) and index > 0:
                dest = resolve(target, sym.name) if sym['st_info']['bind'] in ('STB_LOPROC', 'STB_WEAK') else (node[0], index)
            else:
                continue
            if dest in raw_sections and dest not in visited:
                visited.add(dest)
                queue.append(dest)

    dead = defaultdict(set)
    for name, index in raw_sections.keys() - visited:
        dead[name].add(index)
    return dead


def staging_options(elf, assembler_input):
    """Drop empty sections and GNU metadata that MWLD cannot use."""
    sections = list(elf.iter_sections())
    tables = {i: list(s.iter_symbols()) for i, s in enumerate(sections) if s['sh_type'] == 'SHT_SYMTAB'}
    used = {s['st_shndx'] for table in tables.values() for s in table if s['st_info']['type'] != 'STT_SECTION'}
    for section in sections:
        if section['sh_type'] in ('SHT_REL', 'SHT_RELA'):
            table = tables[section['sh_link']]
            used.update(table[rel['r_info_sym']]['st_shndx'] for rel in section.iter_relocations())
    drop = [s.name for i, s in enumerate(sections) if s.name in PLACED and not s['sh_size'] and i not in used]
    if assembler_input:
        drop.extend(GNU_ONLY)
    options = [argument for name in drop for argument in ('--remove-section', name)]
    reginfo = elf.get_section_index('.reginfo')
    if reginfo is not None and reginfo not in used and sections[reginfo]['sh_type'] == 'SHT_MIPS_REGINFO':
        named = (s for table in tables.values() for s in table if s.name == '.reginfo')
        if all(s['st_shndx'] == reginfo and s['st_info']['type'] == 'STT_SECTION' and
               s['st_info']['bind'] == 'STB_LOCAL' for s in named):
            options.extend(('--strip-symbol', '.reginfo'))
    return options


def stage(manifest, directory, scoped_overlays=False):
    objects = manifest['objects']
    dead_by_obj = compute_dead_sections(manifest)

    def prepare_one(obj):
        source, staged = Path(obj['path']), directory / obj['name']
        data = bytearray(source.read_bytes())
        pruned = mark_dead_sections(data, dead_by_obj.get(obj['name']))
        staged.write_bytes(data)
        assembler_input = obj['path'].startswith('build/vu/') or obj['path'].endswith('.s.o')
        elf = read_elf(data)
        options = staging_options(elf, assembler_input)
        if pruned:
            options += ['--remove-section', '.discard', '--remove-section', '.rel.discard']
        if options:
            objcopy(staged, options)
            elf = read_elf(staged.read_bytes())
        return object_info(elf)

    tables, sections_by_obj = {}, {}
    visible = {target: set() for target in manifest['targets']}
    with ThreadPoolExecutor() as pool:
        for obj, (exports, undefined, sections) in zip(objects, pool.map(prepare_one, objects), strict=True):
            tables[obj['name']] = exports, undefined
            sections_by_obj[obj['name']] = sections
            visible[obj['target']].update(exports)
    defined = set().union(*visible.values())
    counts = Counter(name for target, names in visible.items() if target != 'main' for name in names)
    shared = {name for name, count in counts.items() if count > 1}
    unresolved = set()
    for obj in objects:
        exports, undefined = tables[obj['name']]
        unresolved.update(undefined - defined)
        if not scoped_overlays and obj['target'] != 'main':
            # An overlay with its own copy of an inline function uses that one, even if main has another.
            own = shared
            if manifest['version'] == 'pal':
                own = shared | (visible['main'] & visible[obj['target']])
            rename_symbols(directory / obj['name'],
                           {name: f'{name}{OVERLAY_SUFFIX}{obj["target"]}' for name in (exports | undefined) & own})
    fixed = {name: value for name, value in manifest.get('symbols', {}).items() if name in unresolved}
    return fixed, sections_by_obj


def overlay_header(target, region):
    fields = [f'_{target}_{name}' for name in ('text_size', 'data_size', 'bss_size', 'static_init', 'static_init_end')]
    body = [f'_{target}_segment_start = .;'] + [f'{field} = 0;' for field in fields]
    body += [f'WRITEW {value};' for value in ('0x336F574D', f'OVERLAYID(.{target})', f'ADDR(.{target})', *fields)]
    body += [f'WRITEB 0x{value:02X};' for value in region.encode('ascii').ljust(32, b'\0')]
    return body + [f'_{target}_text_start = .;']


def generate_lcf(manifest, sections_by_obj):
    """Place surviving sections in manifest order."""
    targets = manifest['targets']
    align_data = manifest.get('align', {}).get('data', {})
    pads = manifest.get('pads', [])
    gp_mode = manifest.get('gp_mode', 'infection')
    origin = manifest.get('origin', 0x100000)

    members = defaultdict(lambda: defaultdict(list))
    for obj in manifest['objects']:
        for section in sections_by_obj[obj['name']]:
            # Small data and vtables from all overlays live in the main image.
            owner = 'main' if section in ('.sdata', '.sbss', '.vtables') else obj['target']
            members[owner][section].append(obj)

    padding = defaultdict(list)
    for pad in pads:
        for position in ('before', 'after'):
            if position in pad:
                padding[pad['target'], pad['section'], pad[position], position].append(f'. = . + 0x{pad["size"]:X};')

    keep_sections = set()
    memories, sections_blocks = [], []
    overlays = [t for t in targets if t != 'main']

    for target, info in targets.items():
        overlay = target != 'main'
        region = info['section']
        sections = members[target]
        body = overlay_header(target, region) if overlay else []

        def place(section, source=None):
            for obj in sections[source or section]:
                unit = obj['unit']
                body.extend(padding.get((target, section, unit, 'before'), ()))
                if section == '.data' and unit in align_data:
                    body.append(f'. = ALIGN({align_data[unit]});')
                body.append(f'{obj["name"]} ({section})')
                if section != 'COMMON':
                    keep_sections.add(section)
                body.extend(padding.get((target, section, unit, 'after'), ()))

        if not overlay:
            place('.text')
            if sections['.vutext']:
                body.append('. = ALIGN(0x80);')
                place('.vutext')
                place('.vudata', '.vutext')
            body.append('__data_start = .;')
            place('.data')
            body.append('. = ALIGN(0x80);')
            place('.rodata')
            body.append('. = ALIGN(0x80);')
            place('.init')
            body += ['. = ALIGN(0x10);', '__static_init = .;']
            place('.ctor')
            body += ['__static_init_end = .;', '. = ALIGN(0x10);']
            place('.vtables')
            group = overlays[0]
            body.append('. = ALIGN(0x10);')
            if gp_mode == 'infection':
                body.append('_gp = . + 0x8000;')
            body += ['__exception_table_start__ = .;', '__exception_table_end__ = .;',
                     '_overlay_group_addresses = .;', 'WRITEW ADDR(.main);',
                     f'_{group}_segment_start = 0;', f'WRITEW _{group}_segment_start;', '__data_end = .;']
            if gp_mode == 'infection':
                body.append('. = ALIGN(0x10);')
            elif gp_mode == 'mutation':
                body += ['. = ALIGN(0x10);', '_gp = . + 0x8000;', '. = . + 0x10;']
            else:
                body += ['. = ALIGN(0x80);', '_gp = . + 0x7FF0;']
            place('.sdata')
            body += ['. = ALIGN(0x80);', '_fbss = .;']
            place('.sbss')
            if manifest.get('bss_align') == 'before':
                body.append('. = ALIGN(0x80);')
            body.append('__bss_start = .;')
            if manifest.get('bss_align') == 'after':
                body.append('. = ALIGN(0x80);')
            place('.bss')
            place('COMMON')
            body.append('. = ALIGN(_align_segment);')
            place('.vubss', '.vutext')
            body += ['__bss_end = .;', '__bss_size = __bss_end - __bss_start;', '__data_size = __data_end - __data_start;']
            memories.append(f'{region} (RWX) : ORIGIN = 0x{origin:X}, LENGTH = 0')
        else:
            body.append('. = ALIGN(0x80);')
            place('.text')
            body += ['. = ALIGN(0x80);', f'_{target}_data_start = .;']
            place('.data')
            if sections['.rodata']:
                body.append('. = ALIGN(0x80);')
                place('.rodata')
            if sections['.init'] or sections['.ctor']:
                body.append('. = ALIGN(0x80);')
                place('.init')
                body += ['. = ALIGN(0x10);', f'_{target}_static_init = .;']
                place('.ctor')
                body.append(f'_{target}_static_init_end = .;')
            body += ['. = ALIGN(0x80);', f'_{target}_bss_start = .;']
            place('.bss')
            body += ['. = ALIGN(_align_segment);', f'_{target}_segment_end = .;', f'_{target}_bss_end = .;',
                     f'_{target}_data_end = _{target}_bss_start;', f'_{target}_text_end = _{target}_data_start;']
            for name in ('text', 'data', 'bss'):
                body.append(f'_{target}_{name}_size = _{target}_{name}_end - _{target}_{name}_start;')
            if not sections['.ctor']:
                body += [f'_{target}_static_init = _{target}_bss_start;', f'_{target}_static_init_end = _{target}_bss_start;']
            memories.append(f'{region} (RWXO) : ORIGIN = AFTER(main), LENGTH = 0 > {info["basename"]}')
        sections_blocks += [f'\t.{target} :', '\t{', *(f'\t\t{line}' for line in body), f'\t}} > {region}', '']

    regions = ', '.join(info['section'] for info in targets.values())
    lcf = ['MEMORY', '{', *(f'\t{m}' for m in memories),
           f'\theap (RW) : ORIGIN = AFTER({regions}), LENGTH = 0', '}', '',
           'KEEP_SECTION', '{', '\t' + ', '.join(sorted(keep_sections)), '}', '',
           'SECTIONS', '{', f'\t_align_segment = {SEGMENT_ALIGNMENT:#x};',
           *sections_blocks, '\t.heap :', '\t{', '\t\tend = .;', '\t\t_end = .;', '\t} > heap', '}']
    return '\n'.join(lcf) + '\n'


def linker_inputs(manifest, scoped_overlays):
    objects = manifest['objects']
    if not scoped_overlays:
        return [obj['name'] for obj in objects]
    groups = [(target, [obj['name'] for obj in group]) for target, group in groupby(objects, key=lambda obj: obj['target'])]
    targets = [target for target, _ in groups]
    if not targets or targets[0] != 'main' or len(targets) != len(set(targets)):
        raise ValueError('scoped overlay inputs require main first and one contiguous group per target')
    result = []
    for index, (target, names) in enumerate(groups):
        if index:
            if index == 1:
                result += ['-overlaygroup', 'overlays,0xff']
            result += ['-overlay', manifest['targets'][target]['basename']]
        result += names
    return result


def write_maps(xmap, elf_path, manifest, out):
    """Write GNU-style maps from the xMAP and ELF symbols."""
    owner = {obj['name']: obj for obj in manifest['objects']}
    pattern = re.compile(r'^  ([0-9A-F]{8}) ([0-9A-F]{8}) (\.[\w.]+|COMMON)\s+.+?\t\(([^)]*)\)$')
    runs = {target: [] for target in manifest['targets']}
    current = None
    for line in xmap.read_text(errors='replace').splitlines():
        header = re.fullmatch(r'# \.(\w+)', line)
        if header:
            current = header.group(1) if header.group(1) in runs else None
            continue
        m = pattern.match(line)
        if not m or current is None:
            continue
        staged = m.group(4)
        if staged not in owner:
            continue
        address, size, section = int(m.group(1), 16), int(m.group(2), 16), m.group(3)
        if section == 'COMMON':
            section = '.bss'
        run = runs[current]
        if not run or run[-1]['key'] != (staged, section):
            run.append({'key': (staged, section), 'path': owner[staged]['path'], 'section': section, 'start': address, 'end': address})
        run[-1]['start'] = min(run[-1]['start'], address)
        run[-1]['end'] = max(run[-1]['end'], address + size)
    elf = read_elf(elf_path.read_bytes())
    regions = {info['section']: target for target, info in manifest['targets'].items()}
    names = {target: {} for target in manifest['targets']}
    section_targets = [regions.get(section.name) for section in elf.iter_sections()]
    bounds = {}
    for _, symbol in symbols(elf):
        if symbol.name.endswith(('_bss_start', '_bss_size')):
            bounds[symbol.name] = symbol['st_value']
        if symbol['st_info']['type'] in ('STT_SECTION', 'STT_FILE') or not isinstance(symbol['st_shndx'], int):
            continue
        target = section_targets[symbol['st_shndx']]
        if target:
            names[target].setdefault(symbol['st_value'], []).append(symbol.name.split(OVERLAY_SUFFIX)[0])
    for target, info in manifest['targets'].items():
        run = sorted(runs[target], key=lambda entry: entry['start'])
        addresses = sorted(names[target])
        base = elf.get_section_by_name(info['section'])['sh_addr']
        if target != 'main':
            run.insert(0, dict(section='.header', start=base, end=base + 0x40, path=out / 'link.lcf'))
            end = bounds[f'_{target}_bss_start'] + bounds[f'_{target}_bss_size']
        else:
            end = max((entry['end'] for entry in run), default=base)
        lines = ['', 'Linker script and memory map', '',
                 f'.{target:<15} 0x{base:08x} {end - base:#10x} load address 0x00000000']
        cursor = base
        for entry in run:
            if entry['start'] > cursor:
                lines.append(f' *fill*         0x{cursor:08x} {entry["start"] - cursor:#10x} 00000000')
            lines.append(f' {entry["section"]:<14} 0x{entry["start"]:08x} {entry["end"] - entry["start"]:#10x} {entry["path"]}')
            first, last = bisect_left(addresses, entry['start']), bisect_left(addresses, entry['end'])
            for address in addresses[first:last]:
                lines += [f'                0x{address:08x}                {name}' for name in names[target].pop(address, [])]
            cursor = max(cursor, entry['end'])
        if end > cursor:
            lines.append(f' *fill*         0x{cursor:08x} {end - cursor:#10x} 00000000')
        (out / f'{info["basename"]}.map').write_text('\n'.join(lines) + '\n')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--linker', required=True)
    parser.add_argument('--wibo', required=True)
    parser.add_argument('manifest', type=Path)
    args = parser.parse_args()
    if file_matches(Path(args.linker), JANUARY_LINKER_HASH):
        scoped_overlays = True
    elif file_matches(Path(args.linker), LINKER_HASH):
        scoped_overlays = False
    else:
        parser.exit(1, 'MWLD checksum mismatch; run tools/setup.py\n')
    manifest = json.loads(args.manifest.read_text())
    inputs = linker_inputs(manifest, scoped_overlays)
    out = args.manifest.parent
    directory = out / 'link'
    if directory.exists():
        shutil.rmtree(directory)
    directory.mkdir(parents=True)
    fixed, sections_by_obj = stage(manifest, directory, scoped_overlays)
    layout = generate_lcf(manifest, sections_by_obj)
    (out / 'link.lcf').write_text(layout)
    derived = set(re.findall(r'^\t\t(\w+) = ', layout, re.M))
    assignments = ''.join(f'\t{name} = 0x{value:X};\n' for name, value in sorted(fixed.items()) if name not in derived)
    (directory / 'link.lcf').write_text(layout.replace('SECTIONS\n{\n', 'SECTIONS\n{\n' + assignments, 1))
    basename = manifest['targets']['main']['basename']
    elf, xmap = basename + '.elf', basename + '.xMAP'
    command = [str(Path(args.wibo).resolve()), str(Path(args.linker).resolve()), '-nostdlib', '-main', 'ENTRYPOINT',
               '-dead', '-g', '-map', '-o', elf, 'link.lcf', *inputs]
    result = subprocess.run(command, cwd=directory, env=os.environ | {'MWCIncludes': '.'}, capture_output=True, text=True)
    messages = result.stdout + result.stderr
    if messages:
        print(messages, end='')
    if result.returncode != 0 or 'Warning' in messages or 'Error' in messages:
        parser.exit(1, 'MWLD link failed\n')
    shutil.move(directory / elf, out / elf)
    shutil.move(directory / (elf + '.xMAP'), out / xmap)
    for target, info in manifest['targets'].items():
        rom = out / f'{info["basename"]}.rom'
        if target == 'main':
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '--only-section=main', str(out / elf), str(rom)], check=True)
        else:
            shutil.move(directory / info['basename'], rom)
    write_maps(out / xmap, out / elf, manifest, out)


if __name__ == '__main__':
    main()
