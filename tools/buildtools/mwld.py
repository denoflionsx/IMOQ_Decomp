#!/usr/bin/env python3
"""Link the main image and overlays in one MWLD run and extract the retail load images."""
import argparse
import json
import os
import re
import shutil
import subprocess
from bisect import bisect_left
from collections import Counter
from pathlib import Path

from tools.setup import LINKER_HASH, file_matches
from .elf_patcher import CROSS, objcopy, read_elf, read_symbol_names, rename_symbols, symbols

OVERLAY_SUFFIX = '$overlay$'
GNU_ONLY = ('.reginfo', '.MIPS.abiflags', '.gnu.attributes')
PLACED = ('.text', '.data', '.rodata', '.sdata', '.sbss', '.bss', '.init')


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


def unused_sections(path):
    """Assemblers emit empty .text/.data/.bss sections that the layout never places."""
    elf = read_elf(path.read_bytes())
    used = {s['st_shndx'] for _, s in symbols(elf) if s['st_info']['type'] != 'STT_SECTION'}
    for section in elf.iter_sections():
        if section['sh_type'] in ('SHT_REL', 'SHT_RELA'):
            symtab = elf.get_section(section['sh_link'])
            used.update(symtab.get_symbol(rel['r_info_sym'])['st_shndx'] for rel in section.iter_relocations())
    return [s.name for i, s in enumerate(elf.iter_sections())
            if s.name in PLACED and s['sh_size'] == 0 and i not in used]


def read_fixed(path):
    fixed = {}
    for line in path.read_text().splitlines():
        m = re.fullmatch(r'(\S+) = (0x[0-9A-Fa-f]+);(?:\s*//.*)?', line.strip())
        if m:
            fixed[m.group(1)] = int(m.group(2), 16)
    return fixed


def stage(manifest, directory):
    objects = manifest['objects']
    aliases, fixed, multidefs = {}, {}, {}
    for target, info in manifest['targets'].items():
        names = read_symbol_names(map(Path, info['names']))
        aliases[target] = names.copy()
        for safe, real in names.items():
            aliases[target].setdefault(real, safe)
        names = set(info['multidefs'])
        multidefs[target] = names | {safe for safe, real in aliases[target].items() if real in names}
        for path in info['fixed']:
            for name, value in read_fixed(Path(path)).items():
                fixed.setdefault(name, set()).add(value)
    tables, visible = {}, {target: set() for target in manifest['targets']}
    for obj in objects:
        source, staged = Path(obj['path']), directory / obj['name']
        shutil.copyfile(source, staged)
        drop = unused_sections(staged)
        if obj['path'].startswith('build/asm/') or obj['path'].endswith('.s.o'):
            drop = [*GNU_ONLY, *drop]
        if drop:
            objcopy(staged, [argument for name in drop for argument in ('--remove-section', name)],
                    multidefs=multidefs[obj['target']])
        exports, undefined = read_symbols(staged)
        tables[obj['name']] = exports, undefined
        visible[obj['target']].update(exports)
    defined = set().union(*visible.values())
    counts = Counter(name for target, names in visible.items() if target != 'main' for name in names)
    shared = {name for name, count in counts.items() if count > 1}
    # Limit alias lookup to the current overlay and main.
    visible = {target: defined if target == 'main' else names | visible['main'] for target, names in visible.items()}
    unresolved = set()
    for obj in objects:
        names, scope = aliases[obj['target']], visible[obj['target']]
        exports, undefined = tables[obj['name']]
        missing = undefined - scope
        renames = {name: names[name] for name in missing if names.get(name) in scope}
        unresolved.update(missing - renames.keys() - defined)
        path = directory / obj['name']
        # Keep these steps separate: objcopy rejects multiple rename sources with one target.
        rename_symbols(path, renames)
        # MWLD otherwise resolves duplicate inline names to the first overlay's copy.
        if obj['target'] != 'main':
            current = {renames.get(name, name) for name in exports | undefined}
            rename_symbols(path, {name: f'{name}{OVERLAY_SUFFIX}{obj["target"]}' for name in current & shared})
    fixed = {name: values for name, values in fixed.items() if name in unresolved}
    conflicts = {name: values for name, values in fixed.items() if len(values) > 1}
    if conflicts:
        raise ValueError(f'conflicting fixed addresses: {sorted(conflicts)[:10]}')
    return {name: values.pop() for name, values in fixed.items()}


def write_maps(xmap, elf_path, manifest, out):
    """Combine xMAP input ranges and ELF symbols into GNU-style maps for the diff tools."""
    owner = {obj['name']: obj for obj in manifest['objects']}
    pattern = re.compile(r'^  ([0-9A-F]{8}) ([0-9A-F]{8}) (\.[\w.]+)\s+.+?\t\((\S+)\)$')
    runs = {target: [] for target in manifest['targets']}
    current = None
    for line in xmap.read_text(errors='replace').splitlines():
        header = re.fullmatch(r'# \.(\w+)', line)
        if header:
            current = header.group(1) if header.group(1) in runs else None
            continue
        m = pattern.match(line)
        if not m or m.group(4) not in owner or current is None:
            continue
        address, size, section, staged = int(m.group(1), 16), int(m.group(2), 16), m.group(3), m.group(4)
        if section.startswith('.text.'):
            section = '.text'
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
            # Keep the generated header in the map's ROM-offset calculation.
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
    if not file_matches(Path(args.linker), LINKER_HASH):
        parser.exit(1, 'MWLD 2.4 checksum mismatch; run tools/setup.py\n')
    manifest = json.loads(args.lcf.with_suffix('.json').read_text())
    out = args.lcf.parent
    directory = out / 'link'
    if directory.exists():
        shutil.rmtree(directory)
    directory.mkdir(parents=True)
    fixed = stage(manifest, directory)
    layout = args.lcf.read_text()
    assignments = ''.join(f'\t{name} = 0x{value:X};\n' for name, value in sorted(fixed.items()))
    layout = layout.replace('SECTIONS\n{\n', 'SECTIONS\n{\n' + assignments, 1)
    (directory / 'link.lcf').write_text(layout)
    basename = manifest['targets']['main']['basename']
    elf, xmap = basename + '.elf', basename + '.xMAP'
    command = [str(Path(args.wibo).resolve()), str(Path(args.linker).resolve()), '-nostdlib', '-main', 'ENTRYPOINT',
               '-nodead', '-map', '-o', elf, 'link.lcf', *(obj['name'] for obj in manifest['objects'])]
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
