#!/usr/bin/env python3
"""Verify surviving C/C++ data and uninitialized storage against the native map and retail images."""
import argparse
import hashlib
import json
import re
import struct
import sys
from collections import Counter, defaultdict, namedtuple
from pathlib import Path

from buildtools.elf_patcher import read_elf
from compare_debug import relocation_tables
from verify_shift import VerificationError, require


def compiler_outputs(ninja):
    """Find the original compiler output for each native link input."""
    result = {}
    text = ninja.read_text().replace('$\n', '')
    for rule in re.finditer(r'^build ([^:\n]+):\s*(?:mwcc|ee_gcc)\s', text, re.M):
        outputs = rule[1].replace('|', ' ').split()
        raw = [path for path in outputs if path.endswith('.raw.o') and not path.endswith('.asm.raw.o')]
        if len(raw) == 1:
            result.update((path, raw[0]) for path in outputs)
    return result


def map_entries(path, targets):
    result = defaultdict(list)
    current = None
    for line in path.read_text(errors='replace').splitlines():
        header = re.fullmatch(r'# \.(\w+)', line)
        if header:
            current = targets.get(header[1], {}).get('section')
            continue
        entry = re.fullmatch(r'  ([0-9A-F]{8}) ([0-9A-F]{8}) (\.[\w.]+)\s+(.+?)\t\((\S+)\)', line)
        if entry and current:
            address, size, section, label, owner = entry.groups()
            result[owner, section].append((current, int(address, 16), int(size, 16), label))
    return result


def binding(elf, symbol):
    index = symbol['st_shndx']
    owner = elf.get_section(index).name if isinstance(index, int) else index
    return owner, symbol['st_value']


def storage_symbol(symbol):
    return symbol.name, symbol['st_size'], symbol['st_info']['bind'], symbol['st_info']['type']


def private_name(name):
    # MWCC numbers its anonymous and local statics. EE GCC uses a dotted suffix.
    return re.sub(r'([$.])\d+$', r'\1#', re.sub(r'^@\d+$', '@#', name))


def load_image_objects(native, retail, images, targets, differences):
    """Compare named object symbols in the load images, including zero-size labels."""
    Symbol = namedtuple('Symbol', 'name size binding type visibility')

    def inventory(elf, sizes):
        result = defaultdict(Counter)
        sections = {index: section.name for index, section in enumerate(elf.iter_sections()) if section.name in images}
        for symbol in elf.get_section_by_name('.symtab').iter_symbols():
            image = sections.get(symbol['st_shndx'])
            name = symbol.name
            if not image or not name:
                continue
            origin = images[image][0]
            address = symbol['st_value']
            if not 0 <= address - origin < sizes[image]:
                continue
            base, separator, overlay = name.rpartition('$overlay$')
            if separator and overlay in targets:
                name = base
            if re.fullmatch(r'@\d+', name):
                continue
            info = symbol['st_info']
            if info['type'] not in ('STT_FILE', 'STT_SECTION'):
                attributes = Symbol(name, symbol['st_size'], info['bind'], info['type'], symbol['st_other']['visibility'])
                result[image, address, private_name(name)][attributes] += 1
        return result

    expected = inventory(retail, {name: len(original) for name, (_, _, original) in images.items()})
    actual = inventory(native, {name: len(current) for name, (_, current, _) in images.items()})
    counts = Counter()
    for key in sorted(expected.keys() | actual.keys()):
        left, right = expected[key], actual[key]
        if not any(symbol.type == 'STT_OBJECT' for symbol in left.keys() | right.keys()):
            continue
        shared = left & right
        counts['identical named load-image object symbols'] += shared.total()
        left, right = left - shared, right - shared
        if not left and not right:
            continue
        if Counter(row[1:] for row in left.elements()) == Counter(row[1:] for row in right.elements()):
            counts['load-image symbols with different compiler numbers'] += left.total()
            continue
        counts['other named load-image object differences'] += 1
        if differences is not None:
            image, address, name = key
            differences.append(dict(image=image, address=hex(address), name=name,
                                    retail=[symbol._asdict() for symbol in sorted(left.elements())],
                                    native=[symbol._asdict() for symbol in sorted(right.elements())]))
    return counts


class ImageSymbols:
    def __init__(self, elf, path):
        self.names = defaultdict(set)
        self.storage = defaultdict(list)
        self.literals = defaultdict(Counter)
        for symbol in elf.get_section_by_name('.symtab').iter_symbols():
            location = binding(elf, symbol)
            if location[0] != 'SHN_UNDEF' and symbol.name:
                self.names[symbol.name].add(location)
                if symbol['st_info']['type'] in ('STT_OBJECT', 'STT_NOTYPE'):
                    self.storage[location].append(storage_symbol(symbol))
                if symbol['st_info']['type'] == 'STT_OBJECT' and symbol['st_info']['bind'] == 'STB_LOCAL' and re.fullmatch(r'@\d+', symbol.name):
                    key = (*location, symbol['st_size'], symbol['st_other']['visibility'])
                    self.literals[key][symbol.name] += 1
        self.pointers = {}
        for owner, rows in relocation_tables(path).items():
            for address, kind, target in rows:
                if kind == 2:
                    require((owner, address) not in self.pointers, f'{path}: duplicate pointer at {owner} {address:#x}')
                    self.pointers[owner, address] = target

    def claim_storage(self, position, symbol, label, allow_private_numbers=False):
        candidates = self.storage.get(position, [])
        match = symbol
        if symbol not in candidates and allow_private_numbers and symbol[2] == 'STB_LOCAL':
            matches = [s for s in candidates if s[1:] == symbol[1:] and private_name(s[0]) == private_name(symbol[0])]
            require(len(matches) == 1, f'{label}: missing or ambiguous private symbol {symbol[0]} at {position}')
            match = matches[0]
        require(match in candidates, f'{label}: storage symbol {symbol} differs at {position}')
        candidates.remove(match)
        return match != symbol


class InputObject:
    def __init__(self, path):
        elf = read_elf(path.read_bytes())
        self.sections = list(elf.iter_sections())
        self.symbols = list(elf.get_section_by_name('.symtab').iter_symbols())
        self.allocated = defaultdict(list)
        self.owners = defaultdict(list)
        for symbol in self.symbols:
            if symbol['st_info']['type'] not in ('STT_FILE', 'STT_SECTION'):
                self.owners[symbol['st_shndx']].append(symbol)
        self.data = []
        self.relocations = defaultdict(list)
        self.target_keys = {}
        for index, section in enumerate(self.sections):
            if section['sh_flags'] & 2 and section['sh_size']:
                self.allocated[section.name].append(index)
                if section['sh_type'] != 'SHT_NOBITS' and not section['sh_flags'] & 4 and section.name not in ('.text', '.init', '.fini'):
                    self.data.append(index)
        data_indices = set(self.data)
        for section in self.sections:
            if section['sh_type'] == 'SHT_REL' and section['sh_info'] in data_indices:
                table = self.sections[section['sh_link']]
                for rel in section.iter_relocations():
                    self.relocations[section['sh_info']].append((rel['r_offset'], rel['r_info_type'], table.get_symbol(rel['r_info_sym'])))

    def fragment(self, index):
        section = self.sections[index]
        relocations = []
        for offset, kind, symbol in self.relocations[index]:
            # The adapter can discard a duplicate definition and keep its named reference.
            # A section symbol has no such identity. Compare its target section and contents.
            if symbol.name and symbol['st_info']['type'] != 'STT_SECTION':
                target = symbol.name
            else:
                target_index = symbol['st_shndx']
                if target_index not in self.target_keys:
                    target_section = self.sections[target_index]
                    digest = None if target_section['sh_type'] == 'SHT_NOBITS' else hashlib.sha256(target_section.data()).digest()
                    self.target_keys[target_index] = (target_section.name, target_section['sh_size'], digest)
                target = self.target_keys[target_index]
            relocations.append((offset, kind, target, symbol['st_value']))
        return section.name, section.data(), tuple(relocations)

    def positions(self, obj, entries, native):
        result = {}
        for name, indices in self.allocated.items():
            rows = entries[obj['name'], name]
            addresses = {(image, address) for image, address, _, _ in rows}
            candidates = {}
            for index in indices:
                anchors = {(image, address) for image, address, _, label in rows if label == name} if len(indices) == 1 else set()
                for symbol in self.owners[index]:
                    for spelling in (symbol.name, symbol.name + '$overlay$' + obj['target']):
                        for image, address in native.names.get(spelling, set()) & addresses:
                            anchors.add((image, address - symbol['st_value']))
                candidates[index] = anchors
                if len(anchors) == 1:
                    result[index] = next(iter(anchors))
            # Some fragments have no unique symbol. Recover them in input order only
            # when the complete run, including every alignment and known anchor, fits.
            images = {row[0] for row in rows}
            if len(images) != 1:
                continue
            image = next(iter(images))
            start = cursor = min(row[1] for row in rows)
            end = max(row[1] + row[2] for row in rows)
            positions = {}
            for index in indices:
                section = self.sections[index]
                alignment = max(1, section['sh_addralign'])
                cursor = (cursor + alignment - 1) // alignment * alignment
                positions[index] = (image, cursor)
                cursor += section['sh_size']
            if cursor != end and not (len(indices) == 1 and start == end):
                continue
            if any(anchors and positions[index] not in anchors for index, anchors in candidates.items()):
                continue
            for index in indices:
                if len(candidates[index]) <= 1:
                    result[index] = positions[index]
        return result

    def storage(self, raw=False):
        for indices in self.allocated.values():
            for index in indices:
                section = self.sections[index]
                if section['sh_type'] != 'SHT_NOBITS':
                    continue
                alignment = max(1, section['sh_addralign'])
                if raw and section.name == '.sbss':
                    alignment = max(4, alignment)  # native small-data alignment
                symbols = tuple(sorted((s['st_value'], storage_symbol(s)) for s in self.owners[index] if s.name))
                yield index, (section.name, section['sh_flags'], section['sh_size'], alignment, symbols)
        for symbol in self.owners['SHN_COMMON']:
            yield None, ('COMMON', 0, symbol['st_size'], max(1, symbol['st_value']), ((0, storage_symbol(symbol)),))


def verify(repo, differences=None):
    build = repo / 'build'
    manifest = json.loads((build / 'link.json').read_text())
    native_name = manifest['targets']['main']['basename']
    native_path, retail_path = build / (native_name + '.elf'), repo / 'iso' / native_name
    native_elf, retail_elf = read_elf(native_path.read_bytes()), read_elf(retail_path.read_bytes())
    native, retail = ImageSymbols(native_elf, native_path), ImageSymbols(retail_elf, retail_path)
    entries = map_entries(build / (native_name + '.xMAP'), manifest['targets'])
    compiler = compiler_outputs(repo / 'build.ninja')
    boundaries = set(re.findall(r'^\s*([\w$]+)\s*=', (build / 'link.lcf').read_text(), re.M))
    images = {}
    bss = {}
    for target, info in manifest['targets'].items():
        name = info['section']
        origin = native_elf.get_section_by_name(name)['sh_addr']
        require(retail_elf.get_section_by_name(name)['sh_addr'] == origin, f'{name}: baseline origin differs')
        original = retail_elf.get_section_by_name(name).data() if target == 'main' else (repo / 'iso' / info['basename']).read_bytes()
        images[name] = (origin, (build / (info['basename'] + '.rom')).read_bytes(), original)
        bounds = ('_fbss', '__bss_end') if target == 'main' else (f'_{target}_bss_start', f'_{target}_bss_end')
        addresses = []
        for bound in bounds:
            values = native.names[bound]
            require(len(values) == 1 and values == retail.names[bound], f'{name}: ambiguous or different {bound}')
            owner, address = next(iter(values))
            require(owner == name, f'{name}: {bound} belongs to {owner}')
            addresses.append(address)
        bss[name] = addresses
    spans = defaultdict(list)
    totals = Counter()
    for key in retail.literals.keys() | native.literals.keys():
        expected = retail.literals.get(key, Counter())
        actual = native.literals.get(key, Counter())
        image, address, size, visibility = key
        require(expected.total() == actual.total(),
                f'{image} {address:#x}: expected {expected.total()} {size}-byte {visibility} literal objects, found {actual.total()}')
        totals['literal objects'] += expected.total()
        totals['literal objects with identical compiler numbers'] += (expected & actual).total()
    common = set()
    for obj in manifest['objects']:
        path = obj['path']
        if not path.lower().endswith(('.c.o', '.cpp.o')):
            continue
        require(path in compiler, f'{path}: missing raw compiler build edge')
        raw, linked = (InputObject(repo / name) for name in (compiler[path], path))
        originals = Counter(raw.fragment(index) for index in raw.data)
        positions = linked.positions(obj, entries, native)
        totals['source inputs'] += 1
        totals['inputs with data'] += bool(linked.data)
        for index in linked.data:
            section = linked.sections[index]
            label = f'{path} section {index} ({section.name})'
            fragment = linked.fragment(index)
            require(originals[fragment] > 0, f'{label}: payload or relocation differs from compiler output')
            originals[fragment] -= 1
            require(index in positions, f'{label}: missing or ambiguous native map position')
            image, address = positions[index]
            origin, current, original = images[image]
            offset = address - origin
            payload = bytearray(fragment[1])
            require(0 <= offset <= min(len(current), len(original)) - len(payload), f'{label}: range outside {image}')
            for relative, kind, symbol in linked.relocations[index]:
                site = address + relative
                require(kind == 2 and 0 <= relative <= len(payload) - 4, f'{label}: unexpected relocation at {site:#x}')
                symbol_index = symbol['st_shndx']
                if isinstance(symbol_index, int):
                    require(symbol_index in positions, f'{label}: missing target section for {symbol.name} at {site:#x}')
                    owner, base = positions[symbol_index]
                    base += symbol['st_value']
                elif symbol_index == 'SHN_ABS':
                    owner, base = symbol_index, symbol['st_value']
                else:
                    require(symbol_index in ('SHN_UNDEF', 'SHN_COMMON'), f'{label}: invalid target for {symbol.name}')
                    bindings = native.names.get(symbol.name, set()) | native.names.get(symbol.name + '$overlay$' + obj['target'], set())
                    require(len(bindings) == 1, f'{label}: ambiguous external {symbol.name}')
                    owner, base = next(iter(bindings))
                    require((owner, base) in retail.names.get(symbol.name, ()), f'{label}: external {symbol.name} differs from retail')
                key = (image, site)
                if key not in native.pointers and key not in retail.pointers:
                    require(symbol.name in boundaries, f'{label}: missing linked relocation at {site:#x}')
                    totals['linker boundary pointers'] += 1
                else:
                    final = native.pointers.get(key)
                    require(final is not None and final == retail.pointers.get(key), f'{label}: linked relocation differs from retail at {site:#x}')
                    require(final[0] == owner, f'{label}: target image differs at {site:#x}')
                addend = struct.unpack_from('<I', payload, relative)[0]
                struct.pack_into('<I', payload, relative, (base + addend) & 0xFFFFFFFF)
                totals['input relocations'] += 1
            for source, content in (('native', current), ('retail', original)):
                actual = content[offset:offset + len(payload)]
                if actual != payload:
                    bad = next(i for i, (left, right) in enumerate(zip(actual, payload)) if left != right)
                    raise VerificationError(f'{label}: {source} byte differs at {image} {address + bad:#x}')
            spans[image].append((address, address + len(payload), label))
            totals['initialized fragments'] += 1
            totals['initialized bytes'] += len(payload)
        raw_storage = Counter(fragment for _, fragment in raw.storage(raw=True))
        for index, fragment in linked.storage():
            name, _, size, alignment, symbols = fragment
            label = f'{path} {name}'
            require(raw_storage[fragment] > 0, f'{label}: storage layout or symbols differ from compiler output')
            raw_storage[fragment] -= 1
            if index is None:
                symbol = symbols[0][1][0]
                require(len(native.names[symbol]) == 1, f'{label}: missing or ambiguous COMMON {symbol}')
                image, address = next(iter(native.names[symbol]))
                if (image, address, fragment) in common:
                    continue
                common.add((image, address, fragment))
                totals['common objects'] += 1
                totals['common bytes'] += size
            else:
                require(index in positions, f'{label}: missing or ambiguous native map position')
                image, address = positions[index]
                totals['uninitialized fragments'] += 1
                totals['uninitialized bytes'] += size
            low, high = bss[image]
            require(low <= address <= high - size and address % alignment == 0, f'{label}: invalid storage at {image} {address:#x}')
            require(symbols, f'{label}: storage has no symbol to check against retail')
            for offset, symbol in symbols:
                require(0 <= offset <= size - symbol[1], f'{label}: symbol {symbol[0]} outside storage')
                position = image, address + offset
                native.claim_storage(position, symbol, label)
                changed = retail.claim_storage(position, symbol, label, allow_private_numbers=True)
                totals['storage symbols'] += 1
                totals['storage symbols with different compiler numbers'] += changed
            spans[image].append((address, address + size, label))
    for image, ranges in spans.items():
        ordered = sorted(ranges)
        for previous, current in zip(ordered, ordered[1:]):
            require(current[0] >= previous[1], f'{image}: overlapping {previous[2]} and {current[2]}')
    require(totals['initialized bytes'] > 0, 'no initialized compiler data found')
    totals.update(load_image_objects(native_elf, retail_elf, images, manifest['targets'], differences))
    return totals


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument('--list', action='store_true', help='list named load-image symbols with different attributes or ownership')
    args = parser.parse_args()
    try:
        differences = [] if args.list else None
        result = dict(verify(args.repo.resolve(), differences))
        if differences is not None:
            result['different named load-image symbols'] = differences
        print(json.dumps(result, indent=2))
    except (VerificationError, OSError, ValueError, KeyError, struct.error) as error:
        sys.exit(f'FAIL: {error}')
