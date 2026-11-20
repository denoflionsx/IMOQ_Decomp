"""Compare the linked DWARF 1 sections, Metrowerks catalogs and DTK's rendered records."""
import argparse
import re
import struct
import subprocess
from bisect import bisect_left
from collections import Counter, defaultdict
from difflib import unified_diff
from pathlib import Path

from elftools.elf.constants import SH_FLAGS
from elftools.elf.elffile import ELFFile

from dwarf1 import (ATTRIBUTE_GLOBAL_REFERENCES, ATTRIBUTE_HIGH_PC, ATTRIBUTE_LANGUAGE, ATTRIBUTE_LOW_PC, ATTRIBUTE_MEMBER, ATTRIBUTE_RESTORE_SP,
                    ATTRIBUTE_SIBLING, ATTRIBUTE_STMT_LIST, DwarfInfo, TAG_COMPILE_UNIT, TAG_GLOBAL_FUNCTION, TAG_LOCAL_FUNCTION, TAG_MW_OVERLAY,
                    excess_unreferenced_arrays, file_type_graph, file_type_rotation, function_reference_sites,
                    named_definition_multisets, ordered_graph, referenced_types, type_definition_sequences, verify_type_mapping)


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
            if name in sections:
                raise ValueError(f'{path}: duplicate linked section {name}')
            sections[name] = section.data()
    return sections


def relocation_tables(path, *, symbol_details=False):
    tables = {}
    with path.open('rb') as file:
        elf = ELFFile(file)
        sections = list(elf.iter_sections())
        symbols = {}
        for section in sections:
            if section['sh_type'] != 'SHT_REL':
                continue
            name = sections[section['sh_info']].name
            if name in tables:
                raise ValueError(f'{path}: duplicate relocation table for {name}')
            table_index = section['sh_link']
            if table_index not in symbols:
                targets = []
                for symbol in sections[table_index].iter_symbols():
                    index = symbol['st_shndx']
                    owner = sections[index].name if isinstance(index, int) else index
                    target = (owner, symbol['st_value'])
                    if symbol_details:
                        target += (symbol.name, symbol['st_size'], symbol['st_info']['bind'],
                                   symbol['st_info']['type'], tuple(symbol['st_other'].items()))
                    elif index == 'SHN_UNDEF':
                        target = None
                    targets.append(target)
                symbols[table_index] = targets
            targets = symbols[table_index]
            tables[name] = [(rel['r_offset'], rel['r_info_type'], targets[rel['r_info_sym']]) for rel in section.iter_relocations()]
    return tables


def compare_relocations(reference_path, build_path, *, symbol_details=False):
    reference, build = (relocation_tables(path, symbol_details=True) for path in (reference_path, build_path))
    complete = reference.keys() == build.keys()
    symbols_matched = symbols_total = 0
    differences = Counter()
    fields = ('section', 'value', 'name', 'size', 'binding', 'type', 'visibility')
    for name in sorted(reference.keys() | build.keys()):
        retail = reference.get(name, [])
        rebuilt = build.get(name, [])
        sites = [row[:2] for row in retail]
        built_sites = [row[:2] for row in rebuilt]
        shared = sum((Counter(sites) & Counter(built_sites)).values())
        ordered = sum(a == b for a, b in zip(sites, built_sites))
        # verify_shift.py checks the retail undefined VU operands against the input program's symbols.
        target_count = sum(row[2][0] != 'SHN_UNDEF' for row in retail)
        matched_targets = sum(a[:2] == b[:2] and a[2][:2] == b[2][:2]
                              for a, b in zip(retail, rebuilt) if a[2][0] != 'SHN_UNDEF')
        print(f'Relocations ({name}): {shared}/{len(retail)} sites and kinds, {ordered} in retail position, '
              f'{matched_targets}/{target_count} defined target bases, {len(rebuilt)} in build')
        if sites != built_sites or matched_targets != target_count:
            complete = False
        if symbol_details:
            exact = 0
            for expected, actual in zip(retail, rebuilt):
                if expected == actual:
                    exact += 1
                elif expected[:2] == actual[:2]:
                    changed = tuple(field for field, left, right in zip(fields, expected[2], actual[2]) if left != right)
                    differences[changed] += 1
            symbols_matched += exact
            symbols_total += len(retail)
            print(f'Relocation target symbols ({name}): {exact}/{len(retail)} identical in retail position')
            if exact != len(retail):
                complete = False
    if symbol_details:
        print(f'Relocation target symbols (all images): {symbols_matched}/{symbols_total} identical in retail position')
        for changed, count in differences.most_common():
            print(f'  {count} corresponding sites differ in target {", ".join(changed)}')
    return complete


def image_symbols(path, symbol_type):
    with path.open('rb') as file:
        elf = ELFFile(file)
        table = elf.get_section_by_name('.symtab')
        result = Counter()
        if table is None:
            return result
        images = {index: section.name for index, section in enumerate(elf.iter_sections()) if section['sh_flags'] & SH_FLAGS.SHF_ALLOC}
        for symbol in table.iter_symbols():
            image = images.get(symbol['st_shndx'])
            info = symbol['st_info']
            if image is not None and symbol.name and info['type'] == symbol_type:
                result[image, symbol['st_value'], symbol['st_size'], symbol.name, info['bind'], symbol['st_other']['visibility']] += 1
    return result


def function_symbols(path):
    return image_symbols(path, 'STT_FUNC')


def list_symbol_differences(reference, build):
    for label, differences in [('retail', reference - build), ('build', build - reference)]:
        for image, address, size, name, binding, visibility in sorted(differences.elements()):
            print(f'  {label:6}  {image} {address:#x}+{size:#x}  {name}  {binding}  {visibility}')


def compare_function_symbols(reference_path, build_path, list_differences):
    reference, build = (function_symbols(path) for path in (reference_path, build_path))
    shared = reference & build
    extents = Counter(row[:3] for row in reference.elements()) & Counter(row[:3] for row in build.elements())
    print(f'Function symbols: {extents.total()}/{reference.total()} image, address and size, '
          f'{shared.total()}/{reference.total()} identical with name, binding and visibility, {build.total()} in build')
    if list_differences:
        list_symbol_differences(reference, build)
    return reference == build


def compare_untyped_symbols(reference_path, build_path, list_differences):
    def branch_labels(symbols):
        return sum(count for (_, _, _, name, binding, _), count in symbols.items()
                   if binding == 'STB_LOCAL' and re.fullmatch(r'\$L\d+', name))

    reference, build = (image_symbols(path, 'STT_NOTYPE') for path in (reference_path, build_path))
    shared = reference & build
    print(f'Untyped symbols (allocated sections): {shared.total()}/{reference.total()} identical, {build.total()} in build')
    print(f'Local $L branch labels: {branch_labels(shared)}/{branch_labels(reference)} identical, '
          f'{branch_labels(build)} in build')
    if list_differences:
        list_symbol_differences(reference, build)
    return reference == build


UNIT_HEADER = re.compile(r'^/\*\n    Compile unit: ([^\n]+)\n    Producer: ([^\n]+)\n    Language: ([^\n]+)\n'
                         r'(?:    Code range: (0x[0-9A-Fa-f]+) -> (0x[0-9A-Fa-f]+)\n)?\*/$', re.M)
OVERLAY_HEADER = re.compile(r'^/\*\n    Overlay: ([^\n]+)\n    Overlay ID: (\d+)\n'
                            r'    Code range: (0x[0-9A-Fa-f]+) -> (0x[0-9A-Fa-f]+)\n(?:    [^\n]*\n)*\*/$', re.M)


def rendered_units(path):
    dump = subprocess.check_output(['tools/bin/dtk', 'dwarf', 'dump', '--no-color', str(path)], text=True)
    headers = list(UNIT_HEADER.finditer(dump))
    if not headers:
        raise ValueError(f'{path}: DTK reported no compilation units')
    headers.extend(OVERLAY_HEADER.finditer(dump))
    headers.sort(key=lambda header: header.start())
    units = {'Functions': {}, 'Assembly': {}, 'Files': {}, 'Overlays': {}}
    for index, header in enumerate(headers):
        limit = headers[index + 1].start() if index + 1 < len(headers) else len(dump)
        if header.re is OVERLAY_HEADER:
            filename, _, start, end = header.groups()
            group = units['Overlays']
            record = dump[header.start():limit].strip()
        else:
            filename, producer, language, start, end = header.groups()
            if language == 'MwAsm':
                group = units['Assembly']
            elif start:
                group = units['Functions']
            else:
                group = units['Files']
            record = (producer, language, dump[header.end():limit].strip())
        key = (filename, start, end)
        if key in group:
            raise ValueError(f'{path}: ambiguous DWARF record {key}')
        group[key] = record
    return units


def normalized_filename(filename):
    return re.sub('/+', '/', filename.replace('\\', '/'))


def select_files(files, directories):
    if not directories:
        return files
    return {filename: entries for filename, entries in files.items() if set(filename.split('/')[:-1]).intersection(directories)}


def raw_units(info, line_section, type_directories=()):
    files = {}
    functions = {}
    unit_order = []
    line_tables = []
    for unit, entries in info.compilation_units():
        filename = normalized_filename(unit.name())
        key = (filename, unit.integer(ATTRIBUTE_LOW_PC), unit.integer(ATTRIBUTE_HIGH_PC))
        unit_order.append(key)
        if line_section is not None and unit.attribute(ATTRIBUTE_STMT_LIST) is not None:
            offset = unit.integer(ATTRIBUTE_STMT_LIST)
            if offset + 8 > len(line_section):
                raise ValueError(f'{filename}: invalid line table offset {offset:#x}')
            size, = struct.unpack_from('<I', line_section, offset)
            if size < 8 or (size - 8) % 10 or offset + size > len(line_section):
                raise ValueError(f'{filename}: invalid line table length {size} at {offset:#x}')
            line_tables.append((offset, key, line_section[offset:offset + size]))
        if unit.attribute(ATTRIBUTE_LOW_PC) is None and unit.integer(ATTRIBUTE_LANGUAGE) in (1, 2, 4):
            if filename in files:
                raise ValueError(f'ambiguous file compilation unit: {filename}')
            files[filename] = entries
        for entry in entries:
            if entry.tag not in (TAG_GLOBAL_FUNCTION, TAG_LOCAL_FUNCTION):
                continue
            if entry.attribute(ATTRIBUTE_LOW_PC) is None or entry.attribute(ATTRIBUTE_HIGH_PC) is None:
                continue
            key = (filename, entry.integer(ATTRIBUTE_LOW_PC), entry.integer(ATTRIBUTE_HIGH_PC))
            if key in functions:
                raise ValueError(f'ambiguous function compilation unit: {key}')
            functions[key] = (unit, entries, entry)
    return select_files(files, type_directories), functions, unit_order, {key: data for _, key, data in sorted(line_tables)}


def report_raw_comparison(label, expected, actual, list_differences):
    changed = {key for key in expected.keys() & actual.keys() if expected[key] != actual[key]}
    missing = expected.keys() - actual.keys()
    extra = actual.keys() - expected.keys()
    matched = len(expected) - len(changed) - len(missing)
    print(f'{label}: {matched}/{len(expected)} identical, {len(changed)} different, '
          f'{len(missing)} missing, {len(extra)} extra')
    if list_differences:
        for status, keys in [('different', changed), ('missing', missing), ('extra', extra)]:
            for key in sorted(keys):
                if isinstance(key, tuple):
                    filename, start, end = key
                    key = f'{filename} {start:#x}..{end:#x}'
                print(f'  {status}  {key}')
    return changed, missing, extra


def ordered_type_count(reference, build):
    """Length of the longest common subsequence, including repeated signatures."""
    positions = defaultdict(list)
    for index, signature in enumerate(build):
        positions[signature].append(index)
    ends = []
    for signature in reference:
        # Use one occurrence of this retail entry per subsequence.
        for index in reversed(positions.get(signature, ())):
            length = bisect_left(ends, index)
            if length == len(ends):
                ends.append(index)
            else:
                ends[length] = index
    return len(ends)


def line_row_addresses(table):
    start, = struct.unpack_from('<I', table, 4)
    return tuple(start + offset for _, _, offset in struct.iter_unpack('<IHI', table[8:]))


def relative_line_rows(table):
    """Keep the base PC and every row, allowing a single source-line offset."""
    start, = struct.unpack_from('<I', table, 4)
    rows = list(struct.iter_unpack('<IHI', table[8:]))
    first = next((line for line, _, _ in rows if line), 0)
    return start, tuple((line - first if line else None, column, offset) for line, column, offset in rows)


def compare_named_definitions(reference_info, reference_files, build_info, build_files, list_differences):
    matched = changed = missing = extra = total = identities = equal_identities = 0
    for filename in sorted(reference_files.keys() | build_files.keys()):
        expected, actual = named_definition_multisets(reference_info, reference_files.get(filename, ()),
                                                     build_info, build_files.get(filename, ()))
        expected_groups, actual_groups = defaultdict(Counter), defaultdict(Counter)
        for (tag, name, partition), count in expected.items():
            expected_groups[tag, name][partition] += count
        for (tag, name, partition), count in actual.items():
            actual_groups[tag, name][partition] += count
        identities += len(expected_groups)
        equal_identities += sum(values == actual_groups.get(key) for key, values in expected_groups.items())
        total += expected.total()
        matched += (expected & actual).total()
        expected_only, actual_only = expected - actual, actual - expected
        # Pair changed definitions only within the same normalized declared
        # identity; unmatched duplicate instances remain explicitly missing/extra.
        expected_names, actual_names = Counter(), Counter()
        for (tag, name, _), count in expected_only.items():
            expected_names[tag, name] += count
        for (tag, name, _), count in actual_only.items():
            actual_names[tag, name] += count
        paired = expected_names & actual_names
        changed += paired.total()
        missing += (expected_names - paired).total()
        extra += (actual_names - paired).total()
        if list_differences:
            for status, counts in [('different', paired), ('missing', expected_names - paired), ('extra', actual_names - paired)]:
                for (tag, name), count in sorted(counts.items()):
                    print(f'  definition {status}  {filename}: {name} (tag {tag:#x}, {count} instance(s))')
    print(f'Named aggregate identities: {equal_identities}/{identities} identical multisets')
    print(f'Named aggregate definitions: {matched}/{total} identical, {changed} different, {missing} missing, {extra} extra')
    return changed == missing == extra == 0


def compare_type_mappings(reference_info, reference_files, reference_functions, build_info, build_files, build_functions, list_differences):
    used_reference = referenced_types(reference_info)
    used_build = referenced_types(build_info)
    reference_sites = function_reference_sites(reference_functions, reference_files)
    build_sites = function_reference_sites(build_functions, build_files)
    shared = reference_sites.keys() & build_sites.keys()
    reference_uses, build_uses = defaultdict(list), defaultdict(list)
    for site in sorted(shared):
        reference_uses[reference_sites[site]].append(site)
        build_uses[build_sites[site]].append(site)
    complete = verified = with_functions = 0
    rotations = {}
    reference_arrays = build_arrays = 0
    names = reference_files.keys() | build_files.keys()
    for name in sorted(reference_files.keys() & build_files.keys()):
        left, right = reference_files[name], build_files[name]
        left_types = Counter(reference_info.type_sequence(left))
        right_types = Counter(build_info.type_sequence(right))
        omit_left = excess_unreferenced_arrays(reference_info, left, left_types - right_types, used_reference)
        omit_right = excess_unreferenced_arrays(build_info, right, right_types - left_types, used_build)
        left_graph = file_type_graph(reference_info, left, omit_left)
        right_graph = file_type_graph(build_info, right, omit_right)
        matched = verify_type_mapping(left_graph, right_graph)
        if matched:
            verified += 1
            reference_arrays += len(omit_left)
            build_arrays += len(omit_right)
            if not omit_left and not omit_right:
                complete += 1
                rotation = file_type_rotation(left_graph, right_graph)
                if rotation is not None:
                    rotations[name] = rotation
            if verify_type_mapping(file_type_graph(reference_info, left, omit_left, reference_uses),
                                   file_type_graph(build_info, right, omit_right, build_uses)):
                with_functions += 1
            elif list_differences:
                print(f'  function-to-file reference mapping unverified  {name}')
            if list_differences:
                for label, offsets in [('retail', omit_left), ('build', omit_right)]:
                    for offset in sorted(offsets):
                        print(f'  excess unreferenced {label} array  {name}  {offset:#x}')
        elif list_differences:
            print(f'  type-reference mapping unverified  {name}')
    print(f'File type-reference graphs (emission order ignored): {complete}/{len(names)} verified with every entry')
    in_order = sum(start == 0 for start in rotations.values())
    print(f'File type order (all file references): {in_order} in order, {len(rotations) - in_order} more after rotation')
    if list_differences:
        for name, start in rotations.items():
            if start:
                print(f'  rotate first {start} build type entries to the end  {name}')
    print(f'File type-reference graphs (excess unreferenced arrays excluded): {verified}/{len(names)} verified, '
          f'{reference_arrays} retail and {build_arrays} build array entries excluded')
    print(f'Function references to file declarations: {len(shared)} paired sites, '
          f'{len(reference_sites) - len(shared)} retail only, {len(build_sites) - len(shared)} build only')
    print(f'File graphs with paired function references (excess unreferenced arrays excluded): {with_functions}/{len(names)} verified')
    if list_differences:
        for label, sites, other in [('retail', reference_sites, build_sites), ('build', build_sites, reference_sites)]:
            for key, (_, name), occurrence, attribute, position in sorted(sites.keys() - other.keys()):
                filename, start, end = key
                print(f'  {label}-only function reference  {filename} {start:#x}..{end:#x}  {name.decode(errors="replace")} '
                      f'(occurrence {occurrence + 1}, attribute {attribute:#x}, reference {position + 1})')
    return complete == with_functions == len(names) and len(shared) == len(reference_sites) == len(build_sites)


def overlay_records(info):
    units = [entry for entry in info.entries if entry.tag == TAG_COMPILE_UNIT]
    identities = {entry.offset: (index, entry.name(), entry.value(ATTRIBUTE_LOW_PC), entry.value(ATTRIBUTE_HIGH_PC))
                  for index, entry in enumerate(units)}
    records, members = [], []
    for entry in info.entries:
        if entry.tag != TAG_MW_OVERLAY:
            continue
        attributes, targets = [], []
        for attribute in entry.attributes:
            value = attribute.value
            if attribute.number == ATTRIBUTE_SIBLING and attribute.form == 2:
                value = int.from_bytes(value, 'little') - entry.offset
            elif attribute.number == ATTRIBUTE_MEMBER and attribute.form == 2:
                offset = int.from_bytes(value, 'little')
                if offset not in identities:
                    raise ValueError(f'overlay member at {entry.offset:#x} refers to a non-compilation unit at {offset:#x}')
                value = identities[offset]
                targets.append(value)
            attributes.append((attribute.number, attribute.form, value))
        records.append((entry.end - entry.offset, attributes))
        members.append(targets)
    return records, members


def compare_details(reference_sections, build_sections, type_directories, list_differences, rendered_changes):
    reference_info = DwarfInfo(reference_sections['.debug'])
    build_info = DwarfInfo(build_sections['.debug'])
    reference_files, reference_functions, reference_order, reference_lines = raw_units(reference_info, reference_sections.get('.line'))
    build_files, build_functions, build_order, build_lines = raw_units(build_info, build_sections.get('.line'))
    expected_records, expected_members = overlay_records(reference_info)
    actual_records, actual_members = overlay_records(build_info)
    matched = sum(left == right for left, right in zip(expected_records, actual_records))
    member_matches = sum(left == right for expected, actual in zip(expected_members, actual_members) for left, right in zip(expected, actual))
    print(f'Overlay debug records: {matched}/{len(expected_records)} identical, {len(actual_records)} in build, '
          f'{member_matches}/{sum(map(len, expected_members))} compilation-unit references in retail position')
    complete = expected_records == actual_records
    for label, expected, actual in [('Compilation units', reference_order, build_order), ('Line tables', list(reference_lines), list(build_lines))]:
        matched = sum(left == right for left, right in zip(expected, actual))
        print(f'{label} (link order): {matched}/{len(expected)} in retail position, {len(actual)} in build')
        if expected != actual:
            complete = False
    if any(report_raw_comparison('Line tables (bytes)', reference_lines, build_lines, list_differences)):
        complete = False
    for label, comparison in [('relative source lines', relative_line_rows), ('row PCs', line_row_addresses)]:
        expected = {key: comparison(table) for key, table in reference_lines.items()}
        actual = {key: comparison(table) for key, table in build_lines.items()}
        if any(report_raw_comparison(f'Line tables ({label})', expected, actual, list_differences)):
            complete = False
    expected = {filename: reference_info.variable_sequence(entries) for filename, entries in reference_files.items()}
    actual = {filename: build_info.variable_sequence(entries) for filename, entries in build_files.items()}
    print(f'File-scope variables: {sum(map(len, expected.values()))} in retail, {sum(map(len, actual.values()))} in build')
    for label, comparison in [('membership', Counter), ('order', tuple)]:
        if any(report_raw_comparison(f'Files (variable {label})', {key: comparison(items) for key, items in expected.items()},
                                     {key: comparison(items) for key, items in actual.items()}, list_differences)):
            complete = False
    reference_files = select_files(reference_files, type_directories)
    build_files = select_files(build_files, type_directories)
    if not compare_named_definitions(reference_info, reference_files, build_info, build_files, list_differences):
        complete = False
    if not compare_type_mappings(reference_info, reference_files, reference_functions, build_info, build_files, build_functions, list_differences):
        complete = False
    expected_types = {filename: reference_info.type_sequence(entries) for filename, entries in reference_files.items()}
    actual_types = {filename: build_info.type_sequence(entries) for filename, entries in build_files.items()}
    expected_definitions, actual_definitions = {}, {}
    for name in reference_files.keys() | build_files.keys():
        expected_definitions[name], actual_definitions[name] = type_definition_sequences(
            reference_info, reference_files.get(name, ()), build_info, build_files.get(name, ()))
    for label, expected, actual in [
            ('Type entries', expected_types, actual_types),
            ('Type definitions', expected_definitions, actual_definitions),
            ('Types directly referenced by file variables',
             {name: reference_info.variable_type_order(entries) for name, entries in reference_files.items()},
             {name: build_info.variable_type_order(entries) for name, entries in build_files.items()})]:
        matched = same_index = total = 0
        for name in sorted(expected):
            reference = expected[name]
            rebuilt = actual.get(name, ())
            ordered = ordered_type_count(reference, rebuilt)
            aligned = sum(left == right for left, right in zip(reference, rebuilt))
            matched += ordered
            same_index += aligned
            total += len(reference)
            if list_differences and label == 'Type definitions' and (aligned < len(reference) or len(reference) != len(rebuilt)):
                print(f'  type definitions  {name}: {aligned}/{len(reference)} at the original index, '
                      f'{ordered} in relative order, {len(rebuilt)} in build')
        print(f'{label} (longest common subsequence per file): {matched}/{total} in retail order')
        print(f'{label} (same index per file): {same_index}/{total} in retail position')
    print('Type-definition sequences retain duplicates. Identical definitions can have different owners.')
    for label, expected, actual in [
            ('Types (structural multiset)', {key: Counter(items) for key, items in expected_types.items()},
             {key: Counter(items) for key, items in actual_types.items()}),
            ('Types (structural sequence)', expected_types, actual_types),
            ('Files (ordered graph)', {key: ordered_graph(entries) for key, entries in reference_files.items()},
             {key: ordered_graph(entries) for key, entries in build_files.items()})]:
        differences = report_raw_comparison(label, expected, actual, list_differences)
        if any(differences):
            complete = False
    for label, comparison in [('attributes', lambda info, unit, entries, function: info.function_records(unit, entries)),
                              ('global references', lambda info, unit, entries, function: info.global_references(function.attribute(ATTRIBUTE_GLOBAL_REFERENCES))),
                              ('restore-SP', lambda info, unit, entries, function: function.attribute(ATTRIBUTE_RESTORE_SP))]:
        expected = {key: comparison(reference_info, *record) for key, record in reference_functions.items()}
        actual = {key: comparison(build_info, *record) for key, record in build_functions.items()}
        changed, missing, extra = report_raw_comparison(f'Functions ({label})', expected, actual, list_differences)
        if label == 'restore-SP':
            print(f'Restore-SP differences also rendered by DTK: {len(changed & rendered_changes)}/{len(changed)}')
        if changed or missing or extra:
            complete = False
    return complete


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('reference', type=Path, nargs='?', default=Path('iso/SLUS_202.67'))
    parser.add_argument('build', type=Path, nargs='?', default=Path('build/SLUS_202.67.elf'))
    parser.add_argument('--list', action='store_true', help='list differing compilation units with their code ranges')
    parser.add_argument('--detail', action='store_true', help='compare function symbols, relocations, link order, line tables, type graphs and function attributes')
    parser.add_argument('--type-dir', action='append', default=[], metavar='DIRECTORY',
                        help='select a filename directory component for type checks (repeatable; requires --detail)')
    args = parser.parse_args()
    if args.type_dir and not args.detail:
        parser.error('--type-dir requires --detail')
    reference, build = (debug_sections(p) for p in (args.reference, args.build))
    for name in sorted(reference.keys() | build.keys()):
        if name not in build:
            status = 'missing'
        elif name not in reference:
            status = 'extra'
        else:
            status = 'identical' if reference[name] == build[name] else 'different'
        print(f'{name:<22} {status}')
    complete = reference == build and {'.debug', '.line'} <= build.keys()
    retail_units, built_units = (rendered_units(p) for p in (args.reference, args.build))
    rendered_changes = set()
    for group, expected in retail_units.items():
        actual = built_units[group]
        changed = {k for k in expected.keys() & actual.keys() if expected[k] != actual[k]}
        if group == 'Functions':
            rendered_changes = {(normalized_filename(filename), int(start, 16), int(end, 16))
                                for filename, start, end in changed}
        missing = expected.keys() - actual.keys()
        extra = actual.keys() - expected.keys()
        matched = len(expected) - len(changed) - len(missing)
        if changed or missing or extra:
            complete = False
        print(f'{group} (DTK): {matched}/{len(expected)} identical, {len(changed)} different, '
              f'{len(missing)} missing, {len(extra)} extra')
        if args.list:
            for status, keys in [('different', changed), ('missing', missing), ('extra', extra)]:
                for key in sorted(keys):
                    filename, start, end = key
                    location = f' {start}..{end}' if start else ''
                    print(f'  {status}  {filename}{location}')
                    if args.detail and group == 'Functions' and status == 'different':
                        retail_lines = '\n'.join(expected[key]).splitlines()
                        build_lines = '\n'.join(actual[key]).splitlines()
                        for line in unified_diff(retail_lines, build_lines, fromfile='retail', tofile='build', n=1, lineterm=''):
                            print(f'    {line}')
    if args.detail:
        symbols_complete = compare_function_symbols(args.reference, args.build, args.list)
        untyped_complete = compare_untyped_symbols(args.reference, args.build, args.list)
        relocations_complete = compare_relocations(args.reference, args.build, symbol_details=True)
        details_complete = compare_details(reference, build, args.type_dir, args.list, rendered_changes)
        complete = complete and symbols_complete and untyped_complete and relocations_complete and details_complete
    return 0 if complete else 1


if __name__ == '__main__':
    raise SystemExit(main())
