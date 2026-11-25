#!/usr/bin/env python3
"""Check a uniform layout shift in an isolated native MWLD link.

  python tools/verify_shift.py --delta 0x8000
  python tools/verify_shift.py --base 0x108000
  python tools/verify_shift.py --delta 0x10000 --output build-shift-64k
  python tools/verify_shift.py --delta 0x8000 --compare /path/to/shifted/build
"""
import argparse
import io
import json
import math
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

from elftools.elf.elffile import ELFFile

from compare_debug import compare_relocations, debug_sections, relocation_tables
from dwarf1 import (ATTRIBUTE_HIGH_PC, ATTRIBUTE_LOCATION, ATTRIBUTE_LOW_PC,
                    DwarfInfo, read_attribute)

STARTUP_PARAMETERS = {'_stack', '_stack_size', '_heap_size'}
LINKER_SETTINGS = STARTUP_PARAMETERS | {'_align_segment'}

TAG_PADDING = 0x00
ATTRIBUTE_LOCATION = 0x02
ATTRIBUTE_LOW_PC = 0x11
ATTRIBUTE_HIGH_PC = 0x12
DWARF_FORM_SIZES = {1: 4, 2: 4, 5: 2, 6: 4, 7: 8}


class VerificationError(Exception):
    pass


def require(condition, message):
    if not condition:
        raise VerificationError(message)


def debug_sections(path):
    sections = {}
    with path.open('rb') as file:
        elf = ELFFile(file)
        for section in elf.iter_sections():
            if section.name == '.mwcats':
                name = '.mwcats ' + elf.get_section(section['sh_link']).name
            elif section.name in ('.debug', '.line'):
                name = section.name
            else:
                continue
            require(name not in sections, f'{path}: duplicate linked section {name}')
            sections[name] = section.data()
    return sections


def relocation_tables(path):
    tables = {}
    with path.open('rb') as file:
        elf = ELFFile(file)
        sections = list(elf.iter_sections())
        symbols = {}
        for section in sections:
            if section['sh_type'] != 'SHT_REL':
                continue
            name = sections[section['sh_info']].name
            require(name not in tables, f'{path}: duplicate relocation table for {name}')
            table_index = section['sh_link']
            if table_index not in symbols:
                targets = []
                for sym in sections[table_index].iter_symbols():
                    index = sym['st_shndx']
                    owner = sections[index].name if isinstance(index, int) else index
                    targets.append((owner, sym['st_value']))
                symbols[table_index] = targets
            targets = symbols[table_index]
            tables[name] = [(rel['r_offset'], rel['r_info_type'], targets[rel['r_info_sym']]) for rel in section.iter_relocations()]
    return tables


def compare_relocations(reference_path, build_path):
    reference, build = (relocation_tables(p) for p in (reference_path, build_path))
    complete = reference.keys() == build.keys()
    for name in sorted(reference.keys() | build.keys()):
        retail, rebuilt = reference.get(name, []), build.get(name, [])
        sites, built_sites = [r[:2] for r in retail], [r[:2] for r in rebuilt]
        shared = sum((Counter(sites) & Counter(built_sites)).values())
        ordered = sum(a == b for a, b in zip(sites, built_sites))
        target_count = sum(r[2][0] != 'SHN_UNDEF' for r in retail)
        matched = sum(a[:2] == b[:2] and a[2] == b[2] for a, b in zip(retail, rebuilt) if a[2][0] != 'SHN_UNDEF')
        print(f'Relocations ({name}): {shared}/{len(retail)} sites and kinds, {ordered} in retail position, '
              f'{matched}/{target_count} defined target bases, {len(rebuilt)} in build')
        if sites != built_sites or matched != target_count:
            complete = False
    return complete


def read_dwarf_attribute(data, offset, limit):
    start = offset
    require(offset + 2 <= limit, f'truncated DWARF attribute at {start:#x}')
    encoded, = struct.unpack_from('<H', data, offset)
    offset += 2
    form = encoded & 0xF
    if form in DWARF_FORM_SIZES:
        length = DWARF_FORM_SIZES[form]
    elif form in (3, 4):
        size = 2 if form == 3 else 4
        require(offset + size <= limit, f'truncated DWARF block length at {start:#x}')
        length = int.from_bytes(data[offset:offset + size], 'little')
        offset += size
    elif form == 8:
        end = data.find(b'\0', offset, limit)
        require(end >= 0, f'unterminated DWARF string at {start:#x}')
        return encoded >> 4, data[offset:end], end + 1
    else:
        raise VerificationError(f'unsupported DWARF 1 form {form:#x} at {start:#x}')
    end = offset + length
    require(end <= limit, f'truncated DWARF attribute value at {start:#x}')
    return encoded >> 4, data[offset:end], end


def iter_dwarf_entries(data):
    offset = 0
    while offset < len(data):
        require(offset + 4 <= len(data), f'truncated DWARF entry length at {offset:#x}')
        length, = struct.unpack_from('<I', data, offset)
        if length < 6:
            require(length in (0, 4), f'invalid DWARF entry length {length} at {offset:#x}')
            offset += 4
            continue
        end = offset + length
        require(end <= len(data), f'truncated DWARF entry at {offset:#x}')
        tag, = struct.unpack_from('<H', data, offset + 4)
        position = end if tag == TAG_PADDING else offset + 6
        attrs = []
        while position < end:
            number, value, position = read_dwarf_attribute(data, position, end)
            attrs.append((number, value, position))
        yield attrs
        offset = end


class Link:
    def __init__(self, directory, manifest):
        self.directory = directory
        self.manifest = manifest
        self.path = directory / (manifest['targets']['main']['basename'] + '.elf')
        self.elf = ELFFile(io.BytesIO(self.path.read_bytes()))
        self.symbols = defaultdict(set)
        self.scoped_symbols = defaultdict(set)
        self.settings = defaultdict(set)
        for symbol in self.elf.get_section_by_name('.symtab').iter_symbols():
            index = symbol['st_shndx']
            if symbol.name in LINKER_SETTINGS:
                self.settings[symbol.name].add(symbol['st_value'])
            if index == 'SHN_UNDEF':
                continue
            self.symbols[symbol.name].add(symbol['st_value'])
            if isinstance(index, int):
                owner = self.elf.get_section(index).name
                self.scoped_symbols[symbol.name, owner].add(symbol['st_value'])
        self.images = {info['section']: (directory / (info['basename'] + '.rom')).read_bytes()
                       for info in manifest['targets'].values()}
        self.origins = {name: self.elf.get_section_by_name(name)['sh_addr'] for name in self.images}

    def symbol(self, name):
        values = self.symbols.get(name, set())
        require(len(values) == 1, f'{self.path}: missing or ambiguous symbol {name}: {values}')
        return next(iter(values))

    def setting(self, name):
        values = self.settings[name]
        require(len(values) == 1, f'{self.path}: missing or ambiguous linker setting {name}: {values}')
        return next(iter(values))


def relocations(elf):
    result = {}
    for section in elf.iter_sections():
        if section['sh_type'] != 'SHT_REL':
            continue
        owner = elf.get_section(section['sh_info']).name
        table = elf.get_section(section['sh_link'])
        result[owner] = [(rel['r_offset'], rel['r_info_type'], rel['r_info_sym'],
                          table.get_symbol(rel['r_info_sym'])) for rel in section.iter_relocations()]
    return result


def low_pairs(rows):
    lows, pairs = {}, {}
    for index in range(len(rows) - 1, -1, -1):
        address, kind, symbol, _ = rows[index]
        if kind == 6:
            lows[symbol] = address
        elif kind == 5 and symbol in lows:
            pairs[index] = lows[symbol]
    return pairs


def word(data, offset):
    require(0 <= offset <= len(data) - 4, f'relocation outside image at {offset:#x}')
    return struct.unpack_from('<I', data, offset)[0]


def hi_lo_value(high, low):
    signed_low = (low & 0xFFFF) - (0x10000 if low & 0x8000 else 0)
    return (((high & 0xFFFF) << 16) + signed_low) & 0xFFFFFFFF


def staged_path(build, repo, obj):
    staged = build / 'link' / obj['name']
    return staged if staged.is_file() else (repo / obj['path'])


def vu_offsets(build, repo, manifest):
    offsets = defaultdict(set)
    for obj in manifest['objects']:
        if not obj['name'].endswith('.dsm.o'):
            continue
        with staged_path(build, repo, obj).open('rb') as file:
            elf = ELFFile(file)
            sections = {index for index, section in enumerate(elf.iter_sections()) if section.name.startswith('.DVP.overlay.')}
            for symbol in elf.get_section_by_name('.symtab').iter_symbols():
                if symbol.name and symbol['st_shndx'] in sections:
                    offsets[symbol.name].add(symbol['st_value'])
    return offsets


def startup_parameters(manifest):
    values = {}
    for name in STARTUP_PARAMETERS:
        if name in manifest.get('symbols', {}):
            value = manifest['symbols'][name]
            require(-0x80000000 <= value <= 0xFFFFFFFF, f'{name}: startup parameter is not 32-bit')
            values[name] = value & 0xFFFFFFFF
    return values


def relocated_word(value, kind, change, gp_change, source, new_source, low=None):
    if kind == 2:
        return (value + change) & 0xFFFFFFFF
    if kind == 4:
        target = (((source + 4) & 0xF0000000) | ((value & 0x3FFFFFF) << 2)) + change
        require(target & 3 == 0 and target & 0xF0000000 == (new_source + 4) & 0xF0000000,
                f'R_MIPS_26 target outside jump region at {source:#x}')
        return (value & 0xFC000000) | ((target >> 2) & 0x3FFFFFF)
    if kind == 5:
        if not change:
            return value
        require(low is not None, f'unpaired moving HI16 at {source:#x}')
        effective = hi_lo_value(value, low)
        return (value & 0xFFFF0000) | (((effective + change + 0x8000) >> 16) & 0xFFFF)
    if kind in (6, 7):
        adjustment = change - (gp_change if kind == 7 else 0)
        return (value & 0xFFFF0000) | ((value + adjustment) & 0xFFFF)
    if kind == 123:
        return value
    raise VerificationError(f'unsupported relocation kind {kind} at {source:#x}')


def exact_fields(old, new, fields, label):
    require(len(old) == len(new), f'{label}: size changed ({len(old)} -> {len(new)})')
    cursor = 0
    for start, end, expected in sorted(fields):
        require(start >= cursor, f'{label}: overlapping address fields')
        require(old[cursor:start] == new[cursor:start], f'{label}: non-address bytes differ before {start:#x}')
        require(new[start:end] == expected, f'{label}: wrong address at {start:#x}')
        cursor = end
    require(old[cursor:] == new[cursor:], f'{label}: trailing non-address bytes differ')


class Shift:
    def __init__(self, old, new, cutoff, delta, boundary_names):
        self.old, self.new, self.cutoff, self.delta = old, new, cutoff, delta
        self.boundary_names = boundary_names
        self.allowed = {name: bytearray(len(data)) for name, data in old.images.items()}
        self.counts = Counter()
        self.gp_change = new.symbol('_gp') - old.symbol('_gp')

    def moved(self, address):
        return address + self.delta if address >= self.cutoff else address

    def symbol_value(self, name, address):
        if name in LINKER_SETTINGS or (name in self.boundary_names and name.endswith('_size')):
            return address
        return self.moved(address)

    def offset(self, image, address, shifted=False):
        moved = self.moved(address) if shifted else address
        return moved - (self.new if shifted else self.old).origins[image]

    def check_word(self, image, source, kind, change, low_source=None):
        offset = self.offset(image, source)
        new_offset = self.offset(image, source, True)
        value = word(self.old.images[image], offset)
        actual = word(self.new.images[image], new_offset)
        low = word(self.old.images[image], self.offset(image, low_source)) if low_source is not None else None
        expected = relocated_word(value, kind, change, self.gp_change, source, self.moved(source), low)
        require(actual == expected,
                f'{image} {source:#x} relocation {kind}: {actual:#010x}, expected {expected:#010x}')
        self.allowed[image][offset:offset + 4] = b'\1' * 4

    def check_relocations(self, retail, vu_addresses):
        original = relocations(retail)
        old, new = relocations(self.old.elf), relocations(self.new.elf)
        require(original.keys() == old.keys() == new.keys(), 'relocation image sets differ')
        vu_markers = set()
        for image, rows in old.items():
            require(len(rows) == len(new[image]) == len(original[image]), f'{image}: relocation count changed')
            pairs = low_pairs(rows)
            paired_lows = set(pairs.values())
            for index, ((source, kind, _, symbol), other, reference) in enumerate(zip(rows, new[image], original[image])):
                address, new_kind, _, new_symbol = other
                require((address, new_kind) == (self.moved(source), kind), f'{image}: relocation order/site changed at {index}')
                require(symbol.name == new_symbol.name and symbol['st_shndx'] == new_symbol['st_shndx'],
                        f'{image}: relocation target identity changed at {source:#x}')
                require(all(symbol[key] == new_symbol[key] for key in ('st_info', 'st_other', 'st_size')),
                        f'{image}: relocation target binding, type, visibility or size changed at {source:#x}')
                target, target2 = symbol['st_value'], new_symbol['st_value']
                if kind == 123:
                    require(symbol.name == reference[3].name, f'VU marker differs from retail: {symbol.name}')
                    require(target2 == target, f'VU marker identity/value changed: {symbol.name}')
                    vu_markers.add((image, symbol.name))
                    self.counts['VU instruction fields unchanged'] += 1
                else:
                    require(target2 == self.symbol_value(symbol.name, target),
                            f'{image}: target binding changed for {symbol.name}')
                if reference[3]['st_shndx'] == 'SHN_UNDEF':
                    name = reference[3].name
                    offsets = vu_addresses.get(name, set())
                    require(name == symbol.name and len(offsets) == 1 and target == target2 == reference[3]['st_value'],
                            f'{image}: missing or ambiguous VU binding for {name}')
                    if kind == 5 and index in pairs:
                        high = word(self.old.images[image], self.offset(image, source))
                        low = word(self.old.images[image], self.offset(image, pairs[index]))
                        require(hi_lo_value(high, low) in offsets, f'{image}: wrong encoded VU address for {name} at {source:#x}')
                        self.counts['resolved VU address pairs'] += 1
                    else:
                        require(kind == 6 and source in paired_lows, f'{image}: unpaired or unsupported VU relocation for {name}')
                    self.counts['retail undefined bindings'] += 1
                else:
                    require(symbol['st_shndx'] != 'SHN_UNDEF', f'unresolved native relocation: {symbol.name}')
                self.check_word(image, source, kind, 0 if kind == 123 else target2 - target, pairs.get(index))
                self.counts['relocations'] += 1
                self.counts[f'relocation type {kind}'] += 1
        self.counts['VU marker identities'] = len(vu_markers)

    def check_boundaries(self, manifest, repo):
        parameters = startup_parameters(manifest)
        tracked_names = self.boundary_names | STARTUP_PARAMETERS
        used_parameters = set()
        for obj in manifest['objects']:
            image = manifest['targets'][obj['target']]['section']
            with staged_path(self.old.directory, repo, obj).open('rb') as file:
                elf = ELFFile(file)
                symbols = list(elf.get_section_by_name('.symtab').iter_symbols())
                for relsec in elf.iter_sections():
                    if relsec['sh_type'] != 'SHT_REL':
                        continue
                    section_index = relsec['sh_info']
                    section = elf.get_section(section_index)
                    if not section['sh_flags'] & 2 or section['sh_type'] == 'SHT_NOBITS':
                        continue
                    rows = [(rel['r_offset'], rel['r_info_type'], rel['r_info_sym'], symbols[rel['r_info_sym']])
                            for rel in relsec.iter_relocations()]
                    selected = [(index, row) for index, row in enumerate(rows) if row[3].name in tracked_names]
                    if not selected:
                        continue
                    anchors = set()
                    for symbol in symbols:
                        if symbol['st_shndx'] != section_index or symbol['st_info']['type'] in ('STT_SECTION', 'STT_FILE'):
                            continue
                        names = (symbol.name, symbol.name + '$overlay$' + obj['target'])
                        values = set().union(*(self.old.scoped_symbols.get((name, image), set()) for name in names))
                        if len(values) == 1:
                            anchors.add(next(iter(values)) - symbol['st_value'])
                    require(len(anchors) == 1, f'cannot locate input section {obj["name"]}:{section.name}: {anchors}')
                    base = next(iter(anchors))
                    pairs = low_pairs(rows)
                    for index, (offset, kind, _, symbol) in selected:
                        if symbol.name in STARTUP_PARAMETERS:
                            before, after = self.old.setting(symbol.name), self.new.setting(symbol.name)
                            require(symbol.name in parameters and before == after == parameters[symbol.name],
                                    f'{symbol.name}: configured startup parameter changed')
                            if kind == 5 and index in pairs:
                                low_source = base + pairs[index]
                                for link, shifted in ((self.old, False), (self.new, True)):
                                    high_word = word(link.images[image], self.offset(image, base + offset, shifted))
                                    low_word = word(link.images[image], self.offset(image, low_source, shifted))
                                    require(hi_lo_value(high_word, low_word) == parameters[symbol.name],
                                            f'{symbol.name}: wrong encoded startup parameter')
                                self.counts['startup parameter pairs'] += 1
                                used_parameters.add(symbol.name)
                            else:
                                require(kind == 6 and offset in pairs.values(),
                                        f'{symbol.name}: unsupported startup parameter relocation')
                        else:
                            before, after = self.old.symbol(symbol.name), self.new.symbol(symbol.name)
                        change = after - before
                        low = base + pairs[index] if index in pairs else None
                        self.check_word(image, base + offset, kind, change, low)
                        counter = 'startup parameter relocations' if symbol.name in STARTUP_PARAMETERS else 'input boundary relocations'
                        self.counts[counter] += 1
        require(used_parameters == set(parameters), 'configured startup parameter has no input HI16/LO16 pair')
        for name in sorted(self.boundary_names):
            if name == '_align_segment':
                expected = segment_alignment((self.old.directory / 'link.lcf').read_text())
                require(self.old.setting(name) == self.new.setting(name) == expected, 'configured segment alignment changed')
                self.counts['segment alignment settings'] += 1
                continue
            old, new = self.old.symbol(name), self.new.symbol(name)
            require(new == self.symbol_value(name, old), f'linker boundary {name}: {old:#x} -> {new:#x}')
            self.counts['linker boundaries'] += 1

    def generated_words(self, layout, manifest):
        for target, info in manifest['targets'].items():
            if target == 'main':
                continue
            image = info['section']
            for index, suffix in ((2, '_segment_start'), (3, '_text_size'), (4, '_data_size'),
                                  (5, '_bss_size'), (6, '_static_init'), (7, '_static_init_end')):
                name = '_' + target + suffix
                old, new = self.old.symbol(name), self.new.symbol(name)
                require(word(self.old.images[image], index * 4) == old and word(self.new.images[image], index * 4) == new,
                        f'{image}: generated header {name} differs')
                self.allowed[image][index * 4:index * 4 + 4] = b'\1' * 4
                self.counts['generated words'] += 1
        table = re.search(r'_overlay_group_addresses\s*=\s*\.;(.*?)__data_end\s*=\s*\.;', layout, re.S)
        require(table is not None, 'missing generated overlay address table')
        for index, expression in enumerate(re.findall(r'WRITEW\s+([^;]+);', table[1])):
            old = self.old.origins['main'] if expression == 'ADDR(.main)' else self.old.symbol(expression.strip())
            new = self.new.origins['main'] if expression == 'ADDR(.main)' else self.new.symbol(expression.strip())
            address = self.old.symbol('_overlay_group_addresses') + index * 4
            require(word(self.old.images['main'], self.offset('main', address)) == old and
                    word(self.new.images['main'], self.offset('main', address, True)) == new,
                    'generated overlay address table differs')
            self.allowed['main'][self.offset('main', address):self.offset('main', address) + 4] = b'\1' * 4
            self.counts['generated words'] += 1

    def check_images(self):
        for image, old in self.old.images.items():
            new = self.new.images[image]
            if image == 'main' and self.cutoff > self.old.origins[image]:
                offset = self.cutoff - self.old.origins[image]
                require(len(new) == len(old) + self.delta, 'main image has wrong shifted size')
                require(new[offset:offset + self.delta] == bytes(self.delta), 'insertion gap is not zero-filled')
                mapped = new[:offset] + new[offset + self.delta:]
            else:
                require(len(new) == len(old), f'{image}: size changed')
                mapped = new
            bad = [i for i, (a, b) in enumerate(zip(old, mapped)) if a != b and not self.allowed[image][i]]
            require(not bad, f'{image}: unexplained changed bytes at {[hex(x) for x in bad[:8]]}')
            require(self.new.origins[image] == self.moved(self.old.origins[image]),
                    f'{image}: incorrect section origin')
            self.counts['images'] += 1
        require(self.new.symbol('_root') == self.moved(self.old.symbol('_root')), 'incorrect startup address')
        require(self.new.elf.header['e_entry'] == self.moved(self.old.elf.header['e_entry']), 'incorrect ELF entry point')
        require(self.new.elf.get_section_by_name('heap')['sh_addr'] == self.moved(self.old.elf.get_section_by_name('heap')['sh_addr']),
                'incorrect heap origin')

    def check_register_info(self):
        sections = [link.elf.get_section_by_name('.reginfo') for link in (self.old, self.new)]
        require(all(s is not None and s['sh_type'] == 'SHT_MIPS_REGINFO' and s['sh_size'] == 24 for s in sections),
                'missing or malformed MIPS register information')
        before, after = (struct.unpack('<6I', s.data()) for s in sections)
        require(before[:5] == after[:5], 'MIPS register usage masks changed')
        require((before[5], after[5]) == (self.old.symbol('_gp'), self.new.symbol('_gp')),
                'MIPS register information does not name the linked global pointer')
        self.counts['MIPS register masks'] = 5

    def check_rebased_elf(self):
        old, new = self.old.elf, self.new.elf
        expected = dict(old.header, e_entry=self.moved(old['e_entry']))
        require(expected == new.header, 'rebased ELF header differs')
        for before, after in zip(old.iter_segments(), new.iter_segments()):
            expected = dict(before.header, p_vaddr=self.moved(before['p_vaddr']), p_paddr=self.moved(before['p_paddr']))
            require(expected == after.header, 'rebased program header differs')
        for before, after in zip(old.iter_sections(), new.iter_sections()):
            address = self.moved(before['sh_addr']) if before['sh_flags'] & 2 else before['sh_addr']
            require(before.name == after.name and dict(before.header, sh_addr=address) == after.header,
                    f'{before.name}: rebased section header differs')
        originals, rebased = old.get_section_by_name('.symtab'), new.get_section_by_name('.symtab')
        require(originals.num_symbols() == rebased.num_symbols(), 'rebased symbol table size differs')
        for before, after in zip(originals.iter_symbols(), rebased.iter_symbols()):
            index, value = before['st_shndx'], before['st_value']
            if before.name in LINKER_SETTINGS or before.name in self.boundary_names:
                value = self.symbol_value(before.name, value)
            elif isinstance(index, int) and old.get_section(index)['sh_flags'] & 2:
                value = self.moved(value)
            require(before.name == after.name and dict(before.entry, st_value=value) == after.entry,
                    f'{before.name}: rebased symbol differs')
        self.counts['output symbols'] = originals.num_symbols()

    def check_debug(self):
        old, new = debug_sections(self.old.path), debug_sections(self.new.path)
        require(old.keys() == new.keys(), 'debug/line/catalog section sets changed')
        if '.debug' in old:
            data, fields = old['.debug'], []
            for attrs in iter_dwarf_entries(data):
                for number, value, end in attrs:
                    if number in (ATTRIBUTE_LOW_PC, ATTRIBUTE_HIGH_PC):
                        address = int.from_bytes(value, 'little')
                        fields.append((end - len(value), end, self.moved(address).to_bytes(len(value), 'little')))
                        self.counts['DWARF PC fields'] += 1
                    elif number == ATTRIBUTE_LOCATION and len(value) == 5 and value[0] == 3:
                        address = int.from_bytes(value[1:], 'little')
                        fields.append((end - 4, end, self.moved(address).to_bytes(4, 'little')))
                        self.counts['DWARF storage fields'] += 1
            exact_fields(data, new['.debug'], fields, 'DWARF')
        if '.line' in old:
            data, fields, offset = old['.line'], [], 0
            while offset < len(data):
                size, start = struct.unpack_from('<II', data, offset)
                require(size >= 8 and (size - 8) % 10 == 0 and offset + size <= len(data), 'invalid line table')
                moved_start = self.moved(start)
                fields.append((offset + 4, offset + 8, moved_start.to_bytes(4, 'little')))
                for row in range(offset + 8, offset + size, 10):
                    relative, = struct.unpack_from('<I', data, row + 6)
                    moved = self.moved(start + relative) - moved_start
                    fields.append((row + 6, row + 10, moved.to_bytes(4, 'little')))
                    self.counts['line rows'] += 1
                offset += size
            exact_fields(data, new['.line'], fields, 'line tables')
        for name in old:
            if not name.startswith('.mwcats '):
                continue
            data, fields, offset = old[name], [], 0
            while offset < len(data):
                words, extra = struct.unpack_from('<BB', data, offset)
                size = (words + extra) * 4
                require(words >= 2 and size >= 8 and offset + size <= len(data), f'invalid catalog {name}')
                position = offset + (words - 1) * 4
                address, = struct.unpack_from('<I', data, position)
                fields.append((position, position + 4, self.moved(address).to_bytes(4, 'little')))
                offset += size
                self.counts['catalog records'] += 1
            exact_fields(data, new[name], fields, name)


def segment_alignment(layout):
    definitions = re.findall(r'^\s*_align_segment\s*=\s*([^;]+);', layout, re.M)
    require(len(definitions) == 1, 'expected one _align_segment setting')
    text = definitions[0].strip()
    require(re.fullmatch(r'0[xX][0-9a-fA-F]+|[0-9]+', text) is not None, 'expected a literal _align_segment setting')
    value = int(text, 16 if text.lower().startswith('0x') else 10)
    require(0 < value <= 0xFFFFFFFF, 'segment alignment must be a positive 32-bit setting')
    return value


def uniform_alignment(build, repo, manifest, layout):
    quantum = 16
    for expression in re.findall(r'ALIGN\(([^)]+)\)', layout):
        expression = expression.strip()
        if expression == '_align_segment':
            alignment = segment_alignment(layout)
        else:
            require(re.fullmatch(r'0[xX][0-9a-fA-F]+|[0-9]+', expression) is not None,
                    f'cannot derive a uniform quantum from LCF ALIGN({expression})')
            alignment = int(expression, 16 if expression.lower().startswith('0x') else 10)
        require(alignment > 0, 'LCF alignment must be positive')
        quantum = math.lcm(quantum, alignment)
    for obj in manifest['objects']:
        with staged_path(build, repo, obj).open('rb') as file:
            for section in ELFFile(file).iter_sections():
                if section['sh_flags'] & 2 and section['sh_size']:
                    quantum = math.lcm(quantum, max(1, section['sh_addralign']))
    return quantum


def grow_startup(repo, output, inputs, crt0, delta):
    startup = output / 'startup'
    source = startup / 'src/source/crt0.s'
    source.parent.mkdir(parents=True)
    text = (repo / 'src/source/crt0.s').read_text()
    require(text.count('\n.bss\n') == 1 and '_root:' in text, 'unexpected native startup source layout')
    source.write_text(text.replace('\n.bss\n', f'\n.space {delta:#x}\n\n.bss\n'))
    shifted_crt0 = inputs / 'shifted-crt0.s.o'
    from tools.setup import MW_ASSEMBLER
    command = [sys.executable, str(repo / 'tools/buildtools/mw_as.py'),
               str(repo / 'tools/toolchain/wibo'),
               str(repo / MW_ASSEMBLER),
               'src/source/crt0.s', str(shifted_crt0)]
    result = subprocess.run(command, cwd=startup, capture_output=True, text=True)
    (output / 'assemble.log').write_text(result.stdout + result.stderr)
    require(result.returncode == 0, f'test startup assembly failed:\n{result.stdout}{result.stderr}')
    original_crt0 = inputs / crt0['name']
    with original_crt0.open('rb') as a, shifted_crt0.open('rb') as b:
        before = ELFFile(a).get_section_by_name('.text').data()
        after = ELFFile(b).get_section_by_name('.text').data()
        require(after == before + bytes(delta), 'test startup changed instructions instead of appending padding')
    return shifted_crt0


def relink(repo, build, manifest, layout, delta, output, crt0):
    output.mkdir(parents=True, exist_ok=False)
    inputs = output / 'inputs'
    inputs.mkdir()
    frozen = json.loads(json.dumps(manifest))
    for obj in frozen['objects']:
        destination = inputs / obj['name']
        shutil.copy2(staged_path(build, repo, obj), destination)
        obj['path'] = str(destination.resolve())
    if crt0 is not None:
        shifted = grow_startup(repo, output, inputs, crt0, delta)
        next(obj for obj in frozen['objects'] if obj['name'] == crt0['name'])['path'] = str(shifted)
    (output / 'link.lcf').write_text(layout)
    (output / 'link.json').write_text(json.dumps(frozen, indent=2) + '\n')
    command = [sys.executable, '-m', 'tools.buildtools.mwld', '--linker',
               manifest.get('linker', 'tools/toolchain/mwldps2-2.4-001213/mwldps2.exe'),
               '--wibo', 'tools/toolchain/wibo', '--lcf', str(output / 'link.lcf'), str(output / 'link.json')]
    result = subprocess.run(command, cwd=repo, capture_output=True, text=True)
    (output / 'link.log').write_text(result.stdout + result.stderr)
    require(result.returncode == 0, f'isolated native link failed:\n{result.stdout}{result.stderr}')
    return output


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--repo', type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument('--build', type=Path, default=Path('build'))
    parser.add_argument('--retail', type=Path, default=Path('iso'))
    shift = parser.add_mutually_exclusive_group(required=True)
    shift.add_argument('--delta', type=lambda value: int(value, 0), help='insert this many bytes after startup')
    shift.add_argument('--base', type=lambda value: int(value, 0), help='relink all original inputs at this main load address')
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--output', type=Path, help='keep the relink inputs and outputs in a new directory')
    group.add_argument('--compare', type=Path, help='verify an existing relink at the requested layout')
    args = parser.parse_args()
    if args.delta is not None:
        require(args.delta > 0, 'delta must be positive')
    repo = args.repo.resolve()
    sys.path.insert(0, str(repo))
    build, retail = (repo / args.build).resolve(), (repo / args.retail).resolve()
    manifest = json.loads((build / 'link.json').read_text())
    layout = (build / 'link.lcf').read_text()
    names = set(re.findall(r'^\s*([\w_$]+)\s*=', layout, re.M))
    old = Link(build, manifest)
    for target, info in manifest['targets'].items():
        with (retail / info['basename']).open('rb') as image:
            expected = ELFFile(image).get_segment(0).data() if target == 'main' else image.read()
        require(old.images[info['section']] == expected, f'{target}: baseline is not retail-layout matching')
    reference = retail / manifest['targets']['main']['basename']
    if relocation_tables(reference):
        require(compare_relocations(reference, old.path), 'baseline native relocation metadata is not retail matching')
    else:
        # A stripped retail ELF keeps no relocation tables: the baseline link is the reference.
        print('Retail ELF has no relocation tables; checking against the baseline link', flush=True)
        reference = old.path
    quantum = uniform_alignment(repo, manifest, layout)
    origin = old.origins['main']
    cutoff = origin
    crt0 = None
    if args.base is None:
        delta = args.delta
        crt0s = [obj for obj in manifest['objects'] if obj['path'].endswith('crt0.s.o') or obj['name'].endswith('.crt0.s.o')]
        require(len(crt0s) == 1, 'manifest must contain one native crt0 object')
        crt0 = crt0s[0]
        with staged_path(build, repo, crt0).open('rb') as file:
            section = ELFFile(file).get_section_by_name('.text')
            require(section is not None, 'crt0 has no text section')
            cutoff = old.origins['main'] + section['sh_size']
    else:
        require(0 <= args.base < 2**32, 'main base must be a 32-bit address')
        delta = args.base - origin
        pattern = r'(?m)^(\s*main\s*\(RWX\)\s*:\s*ORIGIN\s*=\s*)(0[xX][\da-fA-F]+|\d+)(?=\s*,)'
        matches = list(re.finditer(pattern, layout))
        require(len(matches) == 1 and int(matches[0].group(2), 0) == origin,
                'expected one main memory origin matching the baseline ELF')
        begin, end = matches[0].span(2)
        layout = layout[:begin] + hex(args.base) + layout[end:]
        for section in old.elf.iter_sections():
            if section['sh_flags'] & 2:
                start = section['sh_addr'] + delta
                require(0 <= start and start + section['sh_size'] <= 2**32, f'{section.name}: rebased section exceeds 32-bit addresses')
    if delta % quantum:
        message = f'uniform movement requires a multiple of {quantum:#x}.'
        if crt0 is not None:
            message += f' MWLD can absorb the requested {delta:#x} gap at an alignment boundary.'
        raise VerificationError(message)
    print(f'Uniform alignment quantum: {quantum:#x}', flush=True)
    with tempfile.TemporaryDirectory(prefix='imoq-native-shift-') as temporary:
        output = args.compare.resolve() if args.compare else relink(repo, build, manifest, layout, delta,
                         args.output.resolve() if args.output else Path(temporary) / 'build', crt0)
        new = Link(output, manifest)
        check = Shift(old, new, cutoff, delta, names)
        with reference.open('rb') as file:
            check.check_relocations(ELFFile(file), vu_offsets(build, repo, manifest))
        check.check_boundaries(manifest, repo)
        check.generated_words(layout, manifest)
        check.check_images()
        check.check_register_info()
        check.check_debug()
        if args.base is not None:
            check.check_rebased_elf()
        print(json.dumps(dict(check.counts), indent=2))
        print(f'PASS: five native images, relocations, boundaries, DWARF, lines and catalogs shifted by {delta:#x}')
        if args.output:
            print(f'Isolated outputs: {output}')


if __name__ == '__main__':
    try:
        main()
    except (VerificationError, OSError, ValueError, KeyError, struct.error) as error:
        print(f'FAIL: {error}', file=sys.stderr)
        sys.exit(1)
