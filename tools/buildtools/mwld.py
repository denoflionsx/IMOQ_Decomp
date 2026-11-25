#!/usr/bin/env python3
"""Prune unreachable sections, build the MWLD LCF, link all five images, and extract ROMs/maps."""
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
from .elf_patcher import CROSS, objcopy, read_elf, read_symbol_names, rename_symbols, restore_names, symbols
from .gcc_support import prepare_library, duplicate_winners, expected_duplicates

OVERLAY_SUFFIX = '$overlay$'
GNU_ONLY = ('.MIPS.abiflags', '.gnu.attributes')
ALLOC_SECS = {'.text', '.data', '.rodata', '.sdata', '.sbss', '.bss', '.init', '.vtables', '.ctor', '.vutext', '.vudata', '.vubss'}
PLACED = ('.text', '.data', '.rodata', '.sdata', '.sbss', '.bss', '.init', '.vudata')
SEGMENT_ALIGNMENT = 0x80


def read_symbols(path):
    defined, undefined = set(), set()
    for _, symbol in symbols(read_elf(path.read_bytes())):
        if not symbol.name or symbol['st_info']['type'] in ('STT_SECTION', 'STT_FILE'):
            continue
        if symbol['st_shndx'] == 'SHN_UNDEF':
            undefined.add(symbol.name)
        elif symbol['st_info']['bind'] != 'STB_LOCAL':
            defined.add(symbol.name)
    return defined, undefined


def compute_dead_sections(manifest):
    """Link-time BFS reachability matching MWLD -dead (needed because MWLD 2.4 crashes without KEEP_SECTION)."""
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
            if isinstance(idx, int) and idx > 0 and secs[idx].name in ALLOC_SECS:
                if sym['st_info']['type'] not in ('STT_SECTION', 'STT_FILE') and sym.name and sym['st_info']['bind'] != 'STB_LOCAL':
                    global_defs[(target, sym.name)].append((oname, idx))
                    if target != 'main':
                        global_defs[('ANY_OVL', sym.name)].append((oname, idx))
        sec_rels = defaultdict(list)
        for sec in secs:
            if sec['sh_type'] == 'SHT_REL' and secs[sec['sh_info']].name in ALLOC_SECS:
                for rel in sec.iter_relocations():
                    sec_rels[sec['sh_info']].append(symtab[rel['r_info_sym']])
        for idx, sec in enumerate(secs):
            if sec.name in ALLOC_SECS and sec['sh_size'] > 0:
                raw_sections[(oname, idx)] = (sec.name, target, sec_rels[idx])

    def resolve(target, name, prefer_local=False):
        order = (target, 'main', 'ANY_OVL') if prefer_local else ('main', target, 'ANY_OVL')
        for scope in order:
            cands = global_defs.get((scope, name))
            if cands:
                return cands[0]
        return None

    roots = set()
    ep = resolve('main', 'ENTRYPOINT')
    if ep:
        roots.add(ep)
    for node, (sname, _, _) in raw_sections.items():
        if sname in ('.ctor', '.vutext', '.vudata', '.vubss'):
            roots.add(node)

    visited = set(roots)
    queue = deque(roots)
    while queue:
        node = queue.popleft()
        if node not in raw_sections:
            continue
        oname, _ = node
        _, target, rels = raw_sections[node]
        for sym in rels:
            shndx = sym['st_shndx']
            bind = sym['st_info']['bind']
            if isinstance(shndx, int) and shndx > 0:
                if bind in ('STB_LOPROC', 'STB_WEAK'):
                    nxt = resolve(target, sym.name, prefer_local=(gp_mode == 'outbreak' and target != 'main'))
                else:
                    nxt = (oname, shndx)
            elif shndx == 'SHN_UNDEF':
                nxt = resolve(target, sym.name, prefer_local=(gp_mode == 'outbreak' and target != 'main'))
            else:
                nxt = None
            if nxt and nxt in raw_sections and nxt not in visited:
                visited.add(nxt)
                queue.append(nxt)

    dead = defaultdict(set)
    for (oname, idx) in raw_sections:
        if (oname, idx) not in visited:
            dead[oname].add(idx)
    return dead


def staging_options(path, assembler_input):
    """Strip empty placed sections and GNU-only metadata before passing to MWLD."""
    elf = read_elf(path.read_bytes())
    entries = [symbol for _, symbol in symbols(elf)]
    used = {s['st_shndx'] for s in entries if s['st_info']['type'] != 'STT_SECTION'}
    for section in elf.iter_sections():
        if section['sh_type'] in ('SHT_REL', 'SHT_RELA'):
            symtab = elf.get_section(section['sh_link'])
            used.update(symtab.get_symbol(rel['r_info_sym'])['st_shndx'] for rel in section.iter_relocations())
    drop = [s.name for i, s in enumerate(elf.iter_sections())
            if s.name in PLACED and s['sh_size'] == 0 and i not in used]
    if assembler_input:
        drop.extend(GNU_ONLY)
    options = [argument for name in drop for argument in ('--remove-section', name)]
    if assembler_input and any(s.name.endswith('.NON_MATCHING') for s in entries):
        # Splat's unmatched-code markers overlap the real symbols, which MWLD rejects.
        options += ['--wildcard', '--strip-symbol', '*.NON_MATCHING']
    reginfo = elf.get_section_index('.reginfo')
    if reginfo is not None and reginfo not in used and elf.get_section(reginfo)['sh_type'] == 'SHT_MIPS_REGINFO':
        named = [s for s in entries if s.name == '.reginfo']
        if all(s['st_shndx'] == reginfo and s['st_info']['type'] == 'STT_SECTION' and
               s['st_info']['bind'] == 'STB_LOCAL' for s in named):
            options.extend(('--strip-symbol', '.reginfo'))
    return options


def surviving_sections(path):
    elf = read_elf(path.read_bytes())
    present = {s.name for s in elf.iter_sections() if s.name in ALLOC_SECS and s['sh_size'] > 0}
    if any(s['st_shndx'] == 'SHN_COMMON' for _, s in symbols(elf)):
        present.add('COMMON')
    return present


def stage(manifest, directory, scoped_overlays=False):
    objects = manifest['objects']
    dead_by_obj = compute_dead_sections(manifest)

    def prepare_one(obj):
        source, staged = Path(obj['path']), directory / obj['name']
        data = bytearray(source.read_bytes())
        pruned = mark_dead_sections(data, dead_by_obj.get(obj['name']))
        staged.write_bytes(data)
        assembler_input = obj['path'].startswith('build/vu/') or obj['path'].endswith('.s.o')
        options = staging_options(staged, assembler_input)
        if pruned:
            options += ['--remove-section', '.discard', '--remove-section', '.rel.discard']
        if options:
            objcopy(staged, options)
        return obj['name'], read_symbols(staged), surviving_sections(staged)

    tables, sections_by_obj = {}, {}
    visible = {target: set() for target in manifest['targets']}
    with ThreadPoolExecutor() as pool:
        for name, sym_info, secs in pool.map(prepare_one, objects):
            tables[name] = sym_info
            sections_by_obj[name] = secs
    for obj in objects:
        visible[obj['target']].update(tables[obj['name']][0])
    defined = set().union(*visible.values())
    # Assembly spells compiled names in their Splat-safe form: a special-character definition that only
    # one symbol carries takes the compiled spelling, then so does any reference nothing else defines.
    assembly = [obj for obj in objects if (obj['path'].startswith('build/asm/') or obj['path'].endswith('.s.o'))
                and manifest['targets'][obj['target']].get('names')]
    tables_names = {}
    for obj in assembly:
        names = read_symbol_names([Path(p) for p in manifest['targets'][obj['target']]['names']])
        tables_names[obj['name']] = names, Counter(names.values())
    for phase in ('definitions', 'references'):
        for obj in assembly:
            names, counts = tables_names[obj['name']]
            exports, undefined = tables[obj['name']]
            if phase == 'definitions':
                pairs = {safe: names[safe] for safe in exports if safe in names and counts[names[safe]] == 1
                         and re.search(r'[<>, ]', names[safe]) and names[safe] not in defined}
            else:
                # Address-suffixed names are distinct file-local duplicates: never bind them to the plain name.
                pairs = {safe: names[safe] for safe in undefined if safe in names and safe not in defined and names[safe] in defined
                         and not re.fullmatch(re.escape(names[safe]) + r'_[0-9A-Fa-f]{6,8}', safe)}
            if pairs:
                rename_symbols(directory / obj['name'], pairs)
                tables[obj['name']] = read_symbols(directory / obj['name'])
                visible[obj['target']].update(tables[obj['name']][0])
        defined = set().union(*visible.values())
        if phase == 'definitions':
            defined -= {safe for obj in assembly for safe in tables_names[obj['name']][0]
                        if tables_names[obj['name']][0][safe] in defined and safe not in tables[obj['name']][0]}
    defined = set().union(*visible.values())
    counts = Counter(name for target, names in visible.items() if target != 'main' for name in names)
    shared = {name for name, count in counts.items() if count > 1}
    unresolved = set()
    for obj in objects:
        exports, undefined = tables[obj['name']]
        unresolved.update(undefined - defined)
        if not scoped_overlays and obj['target'] != 'main':
            rename_symbols(directory / obj['name'],
                           {name: f'{name}{OVERLAY_SUFFIX}{obj["target"]}' for name in (exports | undefined) & shared})
    fixed = {name: value for name, value in manifest.get('symbols', {}).items() if name in unresolved}
    return fixed, sections_by_obj


def overlay_header(target, region):
    fields = [f'_{target}_{name}' for name in ('text_size', 'data_size', 'bss_size', 'static_init', 'static_init_end')]
    body = [f'_{target}_segment_start = .;'] + [f'{field} = 0;' for field in fields]
    body += [f'WRITEW {value};' for value in ('0x336F574D', f'OVERLAYID(.{target})', f'ADDR(.{target})', *fields)]
    body += [f'WRITEB 0x{value:02X};' for value in region.encode('ascii').ljust(32, b'\0')]
    return body + [f'_{target}_text_start = .;']


def generate_lcf(manifest, sections_by_obj):
    """Build the MWLD linker command file directly from input_order and surviving object sections."""
    targets = manifest['targets']
    objects = manifest['objects']
    align_data = manifest.get('align', {}).get('data', {})
    pads = manifest.get('pads', [])
    gp_mode = manifest.get('gp_mode', 'infection')
    origin = manifest.get('origin', 0x100000)

    def pad_lines(target, section, unit, position):
        return [f'. = . + 0x{p["size"]:X};' for p in pads
                if p['target'] == target and p['section'] == section and p.get(position) == unit]

    keep_sections = set()
    memories, sections_blocks = [], []
    overlays = [t for t in targets if t != 'main']

    for target, info in targets.items():
        overlay = target != 'main'
        region = info['section']
        owned = [o for o in objects if o['target'] == target]
        body = overlay_header(target, region) if overlay else []

        def place(obj, sec, align_map=None):
            body.extend(pad_lines(target, sec, obj['unit'], 'before'))
            if align_map and obj['unit'] in align_map:
                body.append(f'. = ALIGN({align_map[obj["unit"]]});')
            body.append(f'{obj["name"]} ({sec})')
            if sec != 'COMMON':
                keep_sections.add(sec)
            body.extend(pad_lines(target, sec, obj['unit'], 'after'))

        if not overlay:
            for o in owned:
                if '.text' in sections_by_obj[o['name']]:
                    place(o, '.text')
            vu_objs = [o for o in owned if '.vutext' in sections_by_obj[o['name']]]
            if vu_objs:
                body.append('. = ALIGN(0x80);')
                for o in vu_objs:
                    place(o, '.vutext')
                for o in vu_objs:
                    place(o, '.vudata')
            body.append('__data_start = .;')
            for o in owned:
                if '.data' in sections_by_obj[o['name']]:
                    place(o, '.data', align_data)
            body.append('. = ALIGN(0x80);')
            for o in owned:
                if '.rodata' in sections_by_obj[o['name']]:
                    place(o, '.rodata')
            body.append('. = ALIGN(0x80);')
            for o in owned:
                if '.init' in sections_by_obj[o['name']]:
                    place(o, '.init')
            body += ['. = ALIGN(0x10);', '__static_init = .;']
            for o in owned:
                if '.ctor' in sections_by_obj[o['name']]:
                    place(o, '.ctor')
            body += ['__static_init_end = .;', '. = ALIGN(0x10);']
            for o in objects:
                if '.vtables' in sections_by_obj[o['name']]:
                    place(o, '.vtables')
            group = overlays[0]
            if gp_mode == 'infection':
                body += ['. = ALIGN(0x10);', '_gp = . + 0x8000;', '__exception_table_start__ = .;', '__exception_table_end__ = .;',
                         '_overlay_group_addresses = .;', 'WRITEW ADDR(.main);',
                         f'_{group}_segment_start = 0;', f'WRITEW _{group}_segment_start;', '__data_end = .;', '. = ALIGN(0x10);']
            elif gp_mode == 'mutation':
                body += ['. = ALIGN(0x10);', '__exception_table_start__ = .;', '__exception_table_end__ = .;',
                         '_overlay_group_addresses = .;', 'WRITEW ADDR(.main);',
                         f'_{group}_segment_start = 0;', f'WRITEW _{group}_segment_start;', '__data_end = .;', '. = ALIGN(0x10);',
                         '_gp = . + 0x8000;', '. = . + 0x10;']
            else:
                body += ['. = ALIGN(0x10);', '__exception_table_start__ = .;', '__exception_table_end__ = .;',
                         '_overlay_group_addresses = .;', 'WRITEW ADDR(.main);',
                         f'_{group}_segment_start = 0;', f'WRITEW _{group}_segment_start;', '__data_end = .;',
                         '. = ALIGN(0x80);', '_gp = . + 0x7FF0;']
            for o in objects:
                if '.sdata' in sections_by_obj[o['name']]:
                    place(o, '.sdata')
            body += ['. = ALIGN(0x80);', '_fbss = .;']
            for o in objects:
                if '.sbss' in sections_by_obj[o['name']]:
                    place(o, '.sbss')
            body.append('__bss_start = .;')
            for o in owned:
                if '.bss' in sections_by_obj[o['name']]:
                    place(o, '.bss')
            for o in owned:
                if 'COMMON' in sections_by_obj[o['name']]:
                    place(o, 'COMMON')
            body.append('. = ALIGN(_align_segment);')
            for o in vu_objs:
                place(o, '.vubss')
            body += ['__bss_end = .;', '__bss_size = __bss_end - __bss_start;', '__data_size = __data_end - __data_start;']
            memories.append(f'{region} (RWX) : ORIGIN = 0x{origin:X}, LENGTH = 0')
        else:
            body.append('. = ALIGN(0x80);')
            for o in owned:
                if '.text' in sections_by_obj[o['name']]:
                    place(o, '.text')
            body += ['. = ALIGN(0x80);', f'_{target}_data_start = .;']
            for o in owned:
                if '.data' in sections_by_obj[o['name']]:
                    place(o, '.data', align_data)
            ro_objs = [o for o in owned if '.rodata' in sections_by_obj[o['name']]]
            if ro_objs:
                body.append('. = ALIGN(0x80);')
                for o in ro_objs:
                    place(o, '.rodata')
            init_objs = [o for o in owned if '.init' in sections_by_obj[o['name']]]
            ctor_objs = [o for o in owned if '.ctor' in sections_by_obj[o['name']]]
            if init_objs or ctor_objs:
                body.append('. = ALIGN(0x80);')
                for o in init_objs:
                    place(o, '.init')
                body += ['. = ALIGN(0x10);', f'_{target}_static_init = .;']
                for o in ctor_objs:
                    place(o, '.ctor')
                body.append(f'_{target}_static_init_end = .;')
            body += ['. = ALIGN(0x80);', f'_{target}_bss_start = .;']
            for o in owned:
                if '.bss' in sections_by_obj[o['name']]:
                    place(o, '.bss')
            body += ['. = ALIGN(_align_segment);', f'_{target}_segment_end = .;', f'_{target}_bss_end = .;',
                     f'_{target}_data_end = _{target}_bss_start;', f'_{target}_text_end = _{target}_data_start;']
            for name in ('text', 'data', 'bss'):
                body.append(f'_{target}_{name}_size = _{target}_{name}_end - _{target}_{name}_start;')
            if not ctor_objs:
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
    order = [obj['name'] for obj in manifest['objects']]
    owners = {obj['name']: obj['target'] for obj in manifest['objects']}
    if not scoped_overlays:
        return order
    groups = [(target, list(names)) for target, names in groupby(order, key=owners.__getitem__)]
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
    pattern = re.compile(r'^  ([0-9A-F]{8}) ([0-9A-F]{8}) (\.[\w.]+)\s+.+?\t\(([^)]*)\)$')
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
        run = runs[current]
        if not run or run[-1]['key'] != (staged, section):
            run.append({'key': (staged, section), 'path': owner[staged]['path'], 'section': section, 'start': address, 'end': address})
        run[-1]['start'] = min(run[-1]['start'], address)
        run[-1]['end'] = max(run[-1]['end'], address + size)
    elf = read_elf(elf_path.read_bytes())
    regions = {info['section']: target for target, info in manifest['targets'].items()}
    names = {target: {} for target in manifest['targets']}
    bounds = {}
    for _, symbol in symbols(elf):
        if symbol.name.endswith(('_bss_start', '_bss_size')):
            bounds[symbol.name] = symbol['st_value']
        if symbol['st_info']['type'] in ('STT_SECTION', 'STT_FILE') or not isinstance(symbol['st_shndx'], int):
            continue
        target = regions.get(elf.get_section(symbol['st_shndx']).name)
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
    parser.add_argument('--lcf', type=Path, help='use an existing linker command file instead of generating one')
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
    if args.lcf:
        layout = args.lcf.read_text()
    else:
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
