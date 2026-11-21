#!/usr/bin/env python3
"""Link main and the overlays in one MWLD run; extract the load images."""
import argparse
import json
import os
import re
import shutil
import subprocess
from bisect import bisect_left
from collections import Counter
from itertools import groupby
from pathlib import Path

from tools.setup import JANUARY_LINKER_HASH, LINKER_HASH, file_matches
from .elf_patcher import CROSS, objcopy, read_elf, rename_symbols, symbols
from .gcc_support import prepare_library, duplicate_winners, expected_duplicates

OVERLAY_SUFFIX = '$overlay$'
GNU_ONLY = ('.MIPS.abiflags', '.gnu.attributes')
PLACED = ('.text', '.data', '.rodata', '.sdata', '.sbss', '.bss', '.init', '.vudata')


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


def staging_options(path, assembler_input):
    """Keep linked sections and MIPS register masks when passing GNU objects to MWLD."""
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
    reginfo = elf.get_section_index('.reginfo')
    if reginfo is not None and reginfo not in used and elf.get_section(reginfo)['sh_type'] == 'SHT_MIPS_REGINFO':
        # GNU objcopy names the vendor assembler's anonymous section symbol.
        # MWLD merges the actual register masks without needing this label.
        named = [s for s in entries if s.name == '.reginfo']
        if all(s['st_shndx'] == reginfo and s['st_info']['type'] == 'STT_SECTION' and
               s['st_info']['bind'] == 'STB_LOCAL' for s in named):
            options.extend(('--strip-symbol', '.reginfo'))
    return options


def read_fixed(path):
    fixed = {}
    for line in path.read_text().splitlines():
        m = re.fullmatch(r'(\S+) = (0x[0-9A-Fa-f]+);(?:\s*//.*)?', line.strip())
        if m:
            fixed[m.group(1)] = int(m.group(2), 16)
    return fixed


def stage(manifest, directory, scoped_overlays=False):
    objects = manifest['objects']
    fixed, multidefs = {}, {}
    for target, info in manifest['targets'].items():
        multidefs[target] = set(info['multidefs'])
        for path in info['fixed']:
            for name, value in read_fixed(Path(path)).items():
                fixed.setdefault(name, set()).add(value)
    tables, visible = {}, {target: set() for target in manifest['targets']}
    for obj in objects:
        source, staged = Path(obj['path']), directory / obj['name']
        shutil.copyfile(source, staged)
        assembler_input = obj['path'].startswith('build/asm/') or obj['path'].endswith('.s.o')
        options = staging_options(staged, assembler_input)
        if options:
            objcopy(staged, options, multidefs=multidefs[obj['target']])
        exports, undefined = read_symbols(staged)
        tables[obj['name']] = exports, undefined
        visible[obj['target']].update(exports)
    defined = set().union(*visible.values())
    counts = Counter(name for target, names in visible.items() if target != 'main' for name in names)
    shared = {name for name, count in counts.items() if count > 1}
    unresolved = set()
    for obj in objects:
        exports, undefined = tables[obj['name']]
        unresolved.update(undefined - defined)
        # Else MWLD binds duplicate inline names to the first overlay.
        if not scoped_overlays and obj['target'] != 'main':
            rename_symbols(directory / obj['name'], {name: f'{name}{OVERLAY_SUFFIX}{obj["target"]}' for name in (exports | undefined) & shared})
    fixed = {name: values for name, values in fixed.items() if name in unresolved}
    conflicts = {name: values for name, values in fixed.items() if len(values) > 1}
    if conflicts:
        raise ValueError(f'conflicting fixed addresses: {sorted(conflicts)[:10]}')
    return {name: values.pop() for name, values in fixed.items()}


def linker_inputs(manifest, scoped_overlays, support=None):
    order = list(manifest.get('input_order', (obj['name'] for obj in manifest['objects'])))
    owners = {obj['name']: obj['target'] for obj in manifest['objects']}
    if (scoped_overlays or support) and (len(order) != len(owners) or set(order) != set(owners)):
        raise ValueError('input_order must contain every staged object exactly once')
    if not scoped_overlays:
        if support:
            first_overlay = next((i for i, name in enumerate(order) if owners[name] != 'main'), len(order))
            order.insert(first_overlay, support)
        return order
    groups = [(target, list(names)) for target, names in groupby(order, key=owners.__getitem__)]
    targets = [target for target, _ in groups]
    if not targets or targets[0] != 'main' or len(targets) != len(set(targets)):
        raise ValueError('scoped overlay inputs require main first and one contiguous group per target')
    result = []
    for index, (target, names) in enumerate(groups):
        if index:
            if index == 1:
                # 0xff is the documented overlay-group base meaning after main.
                result += ['-overlaygroup', 'overlays,0xff']
            result += ['-overlay', manifest['targets'][target]['basename']]
        result += names
        if target == 'main' and support:
            result.append(support)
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
        if staged not in owner and manifest.get('gcc_support') and staged.startswith('libgcc.a '):
            member = staged.split(' ', 1)[1].strip().removesuffix('/')
            owner[staged] = dict(path=f'{manifest["gcc_support"]}({member})', target='main')
        if staged not in owner:
            continue
        address, size, section, staged = int(m.group(1), 16), int(m.group(2), 16), m.group(3), m.group(4)
        obj = owner[staged]
        run = runs[current]
        if not run or run[-1]['key'] != (staged, section):
            run.append({'key': (staged, section), 'path': obj['path'], 'section': section, 'start': address, 'end': address})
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
        name = symbol.name.split(OVERLAY_SUFFIX)[0]
        if target and not name.endswith('.NON_MATCHING'):
            names[target].setdefault(symbol['st_value'], []).append(name)
    for target, info in manifest['targets'].items():
        run = sorted(runs[target], key=lambda entry: entry['start'])
        addresses = sorted(names[target])
        base = elf.get_section_by_name(info['section'])['sh_addr']
        if target != 'main':
            # Count the generated header in ROM offsets.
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
    parser.add_argument('lcf', type=Path)
    args = parser.parse_args()
    if file_matches(Path(args.linker), JANUARY_LINKER_HASH):
        scoped_overlays = True
    elif file_matches(Path(args.linker), LINKER_HASH):
        scoped_overlays = False
    else:
        parser.exit(1, 'MWLD checksum mismatch; run tools/setup.py\n')
    manifest = json.loads(args.lcf.with_suffix('.json').read_text())
    try:
        inputs = linker_inputs(manifest, scoped_overlays, 'libgcc.a' if manifest.get('gcc_support') else None)
    except ValueError as error:
        parser.error(str(error))
    out = args.lcf.parent
    directory = out / 'link'
    if directory.exists():
        shutil.rmtree(directory)
    directory.mkdir(parents=True)
    fixed = stage(manifest, directory, scoped_overlays)
    winners, definitions = {}, {}
    if manifest.get('gcc_support'):
        _, definitions = prepare_library(manifest['gcc_support'], directory, read_symbols)
        winners = duplicate_winners(manifest, directory, read_symbols)
    layout = args.lcf.read_text()
    # The layout's own symbols need no fixed address.
    derived = set(re.findall(r'^\t\t(\w+) = ', layout, re.M))
    assignments = ''.join(f'\t{name} = 0x{value:X};\n' for name, value in sorted(fixed.items()) if name not in derived)
    layout = layout.replace('SECTIONS\n{\n', 'SECTIONS\n{\n' + assignments, 1)
    (directory / 'link.lcf').write_text(layout)
    basename = manifest['targets']['main']['basename']
    elf, xmap = basename + '.elf', basename + '.xMAP'
    # Older layouts predate KEEP_SECTION and retain their inputs with -nodead.
    deadstrip = '-dead' if manifest.get('deadstrip') else '-nodead'
    command = [str(Path(args.wibo).resolve()), str(Path(args.linker).resolve()), '-nostdlib', '-main', 'ENTRYPOINT',
               deadstrip, '-g', '-map', '-o', elf, 'link.lcf',
               *inputs]
    result = subprocess.run(command, cwd=directory, env=os.environ | {'MWCIncludes': '.'}, capture_output=True, text=True)
    messages = result.stdout + result.stderr
    if messages:
        print(messages, end='')
    diagnostics_ok = expected_duplicates(messages, winners, definitions) if winners else not ('Warning' in messages or 'Error' in messages)
    if result.returncode != 0 or not diagnostics_ok:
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
