#!/usr/bin/env python3
"""Link the main image and overlays in one MWLD run and extract the retail load images."""
import argparse
import hashlib
import json
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from elf_patcher import CROSS, multidef_names, read_elf, restore_multidef, symbols

GNU_ONLY = ('.pdr', '.rel.pdr', '.reginfo', '.MIPS.abiflags', '.gnu.attributes')
PLACED = ('.text', '.data', '.rodata', '.sdata', '.sbss', '.bss', '.init')


def flat_name(path):
    # LCF file references cannot contain directories.
    return Path(path).relative_to('build').as_posix().replace('/', '.')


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
    """GNU as emits empty .text/.data/.bss sections that the layout never places."""
    elf = read_elf(path.read_bytes())
    used = {s['st_shndx'] for _, s in symbols(elf) if s['st_info']['type'] != 'STT_SECTION'}
    return [s.name for i, s in enumerate(elf.iter_sections())
            if s.name in PLACED and s['sh_size'] == 0 and i not in used]


def objcopy(path, arguments):
    if arguments:
        names = multidef_names(path.read_bytes())
        subprocess.run([CROSS + 'objcopy', *arguments, str(path)], check=True)
        if names:
            data = bytearray(path.read_bytes())
            restore_multidef(data, names)
            path.write_bytes(data)


def read_misc(path):
    """Linker fragments: symbol aliases ("real" = safe) and fixed addresses."""
    aliases, fixed = {}, {}
    for line in path.read_text().splitlines():
        m = re.fullmatch(r'PROVIDE\("(.+)" = ([^"]+)\);', line)
        if m:
            aliases[m.group(1)] = m.group(2)
            aliases[m.group(2)] = m.group(1)
            continue
        m = re.fullmatch(r'PROVIDE\(([^"\s]+) = (0x[0-9A-Fa-f]+)\);', line)
        if m:
            fixed[m.group(1)] = int(m.group(2), 16)
        elif line.strip() and not re.fullmatch(r'PROVIDE\([^"]+ = "[^"]+"\);', line):
            raise ValueError(f'{path}: unsupported linker fragment: {line}')
    return aliases, fixed


def read_fixed(path):
    fixed = {}
    for line in path.read_text().splitlines():
        m = re.fullmatch(r'(\S+) = (0x[0-9A-Fa-f]+);(?:\s*//.*)?', line.strip())
        if m:
            fixed[m.group(1)] = int(m.group(2), 16)
    return fixed


def stage(manifest, directory):
    objects = manifest['objects']
    for obj in objects:
        source, staged = Path(obj['path']), directory / flat_name(obj['path'])
        shutil.copyfile(source, staged)
        if obj['path'].startswith('build/asm/'):
            drop = [*GNU_ONLY, *unused_sections(staged)]
            objcopy(staged, [argument for name in drop for argument in ('--remove-section', name)])
    tables = {}
    for obj in objects:
        defined, undefined = read_symbols(directory / flat_name(obj['path']))
        tables[obj['path']] = undefined
        obj['defined'] = defined
    defined = set().union(*(obj['defined'] for obj in objects))
    aliases, fixed = {}, {}
    for target, info in manifest['targets'].items():
        aliases[target], target_fixed = read_misc(Path(info['misc']))
        for path in info['fixed']:
            target_fixed |= read_fixed(Path(path))
        for name, value in target_fixed.items():
            fixed.setdefault(name, set()).add(value)
    # Like GNU ld's PROVIDE: redirect only references that would otherwise be unresolved.
    for obj in objects:
        names = aliases[obj['target']]
        renames = {u: names[u] for u in tables[obj['path']] if u not in defined and names.get(u) in defined}
        if renames:
            with tempfile.NamedTemporaryFile('w', suffix='.txt') as table:
                table.writelines(f'{old} {new}\n' for old, new in sorted(renames.items()))
                table.flush()
                objcopy(directory / flat_name(obj['path']), [f'--redefine-syms={table.name}'])
    fixed = {name: values for name, values in fixed.items() if name not in defined}
    conflicts = {name: values for name, values in fixed.items() if len(values) > 1}
    if conflicts:
        raise ValueError(f'conflicting fixed addresses: {sorted(conflicts)[:10]}')
    return {name: values.pop() for name, values in fixed.items()}


def write_maps(xmap, elf_path, manifest, out):
    """Write a GNU-style map for each image so mapfile_parser and asm-differ can locate symbols.

    The xMAP supplies input-section ranges by object; the ELF supplies mangled symbol names.
    """
    owner = {flat_name(obj['path']): obj for obj in manifest['objects']}
    pattern = re.compile(r'^  ([0-9A-F]{8}) ([0-9A-F]{8}) (\.\w+)\s+.+?\t\((\S+)\)$')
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
        obj = owner[staged]
        run = runs[current]
        if not run or run[-1]['key'] != (staged, section):
            run.append({'key': (staged, section), 'path': obj['path'], 'section': section, 'start': address, 'end': address})
        run[-1]['start'] = min(run[-1]['start'], address)
        run[-1]['end'] = max(run[-1]['end'], address + size)
    elf = read_elf(elf_path.read_bytes())
    regions = {('main' if info['image'] == 'main' else f'{target}.prg'): target for target, info in manifest['targets'].items()}
    names = {target: {} for target in manifest['targets']}
    for _, symbol in symbols(elf):
        if symbol['st_info']['type'] in ('STT_SECTION', 'STT_FILE') or not isinstance(symbol['st_shndx'], int):
            continue
        target = regions.get(elf.get_section(symbol['st_shndx']).name)
        if target and not symbol.name.endswith('.NON_MATCHING'):
            names[target].setdefault(symbol['st_value'], []).append(symbol.name)
    for target, info in manifest['targets'].items():
        run = sorted(runs[target], key=lambda entry: entry['start'])
        base = info['vram']
        end = max((entry['end'] for entry in run), default=base)
        lines = ['', 'Linker script and memory map', '',
                 f'.{target:<15} 0x{base:08x} {end - base:#10x} load address 0x00000000']
        for entry in run:
            lines.append(f' {entry["section"]:<14} 0x{entry["start"]:08x} {entry["end"] - entry["start"]:#10x} {entry["path"]}')
            for address in range(entry['start'], entry['end']):
                lines += [f'                0x{address:08x}                {name}' for name in names[target].pop(address, [])]
        (out / f'{info["basename"]}.map').write_text('\n'.join(lines) + '\n')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--linker', required=True)
    parser.add_argument('--wibo', required=True)
    parser.add_argument('--manifest', required=True, type=Path)
    parser.add_argument('--stage', required=True, type=Path)
    parser.add_argument('lcf', type=Path)
    args = parser.parse_args()
    if hashlib.sha256(Path(args.linker).read_bytes()).hexdigest() != '9d161412e67bb96d3b0c6f75b89eb9ebc2b7601215cbd2565c6cb814c40e2737':
        parser.exit(1, 'MWLD 2.4 checksum mismatch; run tools/setup.py\n')
    manifest = json.loads(args.manifest.read_text())
    if args.stage.exists():
        shutil.rmtree(args.stage)
    args.stage.mkdir(parents=True)
    fixed = stage(manifest, args.stage)
    # Unresolved cross-image references keep their retail addresses until they are linked by symbol.
    layout = args.lcf.read_text()
    assignments = ''.join(f'\t{name} = 0x{value:X};\n' for name, value in sorted(fixed.items()))
    layout = layout.replace('SECTIONS\n{\n', 'SECTIONS\n{\n' + assignments, 1)
    (args.stage / 'link.lcf').write_text(layout)
    main_target = next(t for t, info in manifest['targets'].items() if info['image'] == 'main')
    elf = manifest['targets'][main_target]['basename'] + '.elf'
    # MWLD 2.4 crashes while dead-stripping this program; the link copies already omit unused functions.
    command = [str(Path(args.wibo).resolve()), str(Path(args.linker).resolve()), '-nostdlib', '-main', 'ENTRYPOINT',
               '-nodead', '-map', '-o', elf, 'link.lcf', *(flat_name(obj['path']) for obj in manifest['objects'])]
    result = subprocess.run(command, cwd=args.stage, capture_output=True, text=True)
    messages = [line for line in (result.stdout + result.stderr).splitlines() if 'MWCIncludes' not in line
                and not line.startswith('### mwldps2.exe Usage Warning')]
    if result.returncode != 0 or any('Linker Warning' in line or 'Linker Error' in line for line in messages):
        print('\n'.join(messages))
        parser.exit(1, 'MWLD link failed\n')
    out = Path('build')
    shutil.move(args.stage / elf, out / elf)
    shutil.move(args.stage / (elf + '.xMAP'), out / (manifest['targets'][main_target]['basename'] + '.xMAP'))
    for target, info in manifest['targets'].items():
        rom = out / f'{info["basename"]}.rom'
        if info['image'] == 'main':
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '--only-section=main', str(out / elf), str(rom)], check=True)
        else:
            shutil.move(args.stage / info['basename'], rom)
    write_maps(out / (manifest['targets'][main_target]['basename'] + '.xMAP'), out / elf, manifest, out)


if __name__ == '__main__':
    main()
