"""Read the DWARF 1 records emitted by the Metrowerks PS2 toolchain."""
import bisect
from collections import Counter, defaultdict
import re
import struct
from dataclasses import dataclass


TAG_PADDING = 0x00
TAG_ARRAY = 0x01
TAG_CLASS = 0x02
TAG_ENUMERATION = 0x04
TAG_GLOBAL_FUNCTION = 0x06
TAG_GLOBAL_VARIABLE = 0x07
TAG_PARAMETER = 0x05
TAG_LOCAL_VARIABLE = 0x0C
TAG_MEMBER = 0x0D
TAG_COMPILE_UNIT = 0x11
TAG_STRUCTURE = 0x13
TAG_LOCAL_FUNCTION = 0x14
TAG_FUNCTION_TYPE = 0x15
TAG_UNION = 0x17
TAG_MW_OVERLAY = 0x4080
TYPE_TAGS = {TAG_ARRAY, TAG_CLASS, TAG_ENUMERATION, 0x0F, 0x10, 0x12, TAG_STRUCTURE,
             TAG_FUNCTION_TYPE, 0x16, TAG_UNION, 0x1F, 0x20, 0x21}
FILE_DECLARATION_TAGS = TYPE_TAGS | {TAG_LOCAL_VARIABLE, TAG_GLOBAL_VARIABLE}

ATTRIBUTE_SIBLING = 0x01
ATTRIBUTE_LOCATION = 0x02
ATTRIBUTE_NAME = 0x03
ATTRIBUTE_FUNDAMENTAL_TYPE = 0x05
ATTRIBUTE_MODIFIED_FUNDAMENTAL_TYPE = 0x06
ATTRIBUTE_USER_TYPE = 0x07
ATTRIBUTE_MODIFIED_USER_TYPE = 0x08
ATTRIBUTE_SUBSCRIPT_DATA = 0x0A
ATTRIBUTE_STMT_LIST = 0x10
ATTRIBUTE_LOW_PC = 0x11
ATTRIBUTE_HIGH_PC = 0x12
ATTRIBUTE_LANGUAGE = 0x13
ATTRIBUTE_MEMBER = 0x14
ATTRIBUTE_MANGLED_NAME = 0x200
ATTRIBUTE_RESTORE_SP = 0x201
ATTRIBUTE_GLOBAL_REFERENCES = 0x230


FORM_SIZES = {1: 4, 2: 4, 5: 2, 6: 4, 7: 8}


@dataclass(frozen=True, slots=True)
class DwarfAttribute:
    number: int
    form: int
    value: bytes


@dataclass(slots=True)
class DwarfEntry:
    offset: int
    end: int
    tag: int
    attributes: tuple[DwarfAttribute, ...]

    def attribute(self, number):
        return next((attribute for attribute in self.attributes if attribute.number == number), None)

    def value(self, number, default=b''):
        attribute = self.attribute(number)
        return attribute.value if attribute is not None else default

    def integer(self, number):
        return int.from_bytes(self.value(number), 'little')

    def name(self):
        return self.value(ATTRIBUTE_NAME).decode('utf-8', errors='replace')


def read_attribute(data, offset, limit):
    start = offset
    if offset + 2 > limit:
        raise ValueError(f'truncated DWARF attribute at {start:#x}')
    encoded = struct.unpack_from('<H', data, offset)[0]
    offset += 2
    form = encoded & 0xF
    if form in FORM_SIZES:
        length = FORM_SIZES[form]
    elif form in (3, 4):
        size = 2 if form == 3 else 4
        if offset + size > limit:
            raise ValueError(f'truncated DWARF block length at {start:#x}')
        length = int.from_bytes(data[offset:offset + size], 'little')
        offset += size
    elif form == 8:
        end = data.find(b'\0', offset, limit)
        if end < 0:
            raise ValueError(f'unterminated DWARF string at {start:#x}')
        return DwarfAttribute(encoded >> 4, form, data[offset:end]), end + 1
    else:
        raise ValueError(f'unsupported DWARF 1 form {form:#x} at {start:#x}')
    end = offset + length
    if end > limit:
        raise ValueError(f'truncated DWARF attribute value at {start:#x}')
    return DwarfAttribute(encoded >> 4, form, data[offset:end]), end


def array_element_attribute(data):
    """Separate constant array bounds from DW_FMT_ET's element-type attribute."""
    offset = 0
    while offset < len(data) and data[offset] != 8:
        # DW_FMT_FT_C_C: a fundamental index type and two four-byte constants.
        if data[offset] != 0 or offset + 11 > len(data):
            raise ValueError(f'unsupported DWARF array-bound format at {offset:#x}: {data.hex()}')
        offset += 11
    if offset == len(data):
        raise ValueError('DWARF array has no element-type attribute')
    attribute, end = read_attribute(data, offset + 1, len(data))
    if end != len(data):
        raise ValueError('trailing bytes after DWARF array element type')
    return data[:offset + 1], attribute


class DwarfInfo:
    def __init__(self, data):
        self.entries = []
        offset = 0
        while offset < len(data):
            if offset + 4 > len(data):
                raise ValueError(f'truncated DWARF entry length at {offset:#x}')
            length = struct.unpack_from('<I', data, offset)[0]
            if length < 6:
                # Four-byte null entries terminate sibling lists; some linkers pad with zeroes.
                if length not in (0, 4):
                    raise ValueError(f'invalid DWARF entry length {length} at {offset:#x}')
                offset += 4
                continue
            end = offset + length
            if end > len(data):
                raise ValueError(f'truncated DWARF entry at {offset:#x}')
            tag = struct.unpack_from('<H', data, offset + 4)[0]
            # TAG_padding has no attributes. MWLD also emits six- and seven-byte forms.
            position = end if tag == TAG_PADDING else offset + 6
            attributes = []
            while position < end:
                attribute, position = read_attribute(data, position, end)
                attributes.append(attribute)
            self.entries.append(DwarfEntry(offset, end, tag, tuple(attributes)))
            offset = end
        self.entries_by_offset = {entry.offset: entry for entry in self.entries}
        self.entry_offsets = [entry.offset for entry in self.entries]
        self.type_signatures = {}

    def descendants(self, entry):
        end = entry.integer(ATTRIBUTE_SIBLING)
        start_index = bisect.bisect_right(self.entry_offsets, entry.offset)
        end_index = bisect.bisect_left(self.entry_offsets, end)
        return self.entries[start_index:end_index]

    def compilation_units(self):
        for entry in self.entries:
            if entry.tag == TAG_COMPILE_UNIT:
                yield entry, [entry, *self.descendants(entry)]

    def attribute_type_signature(self, attributes, active):
        attributes = {attribute.number: attribute for attribute in attributes}
        for number, label in [(ATTRIBUTE_FUNDAMENTAL_TYPE, 'fundamental'),
                              (ATTRIBUTE_MODIFIED_FUNDAMENTAL_TYPE, 'modified fundamental')]:
            if number in attributes:
                return label, attributes[number].value
        if ATTRIBUTE_USER_TYPE in attributes:
            offset = int.from_bytes(attributes[ATTRIBUTE_USER_TYPE].value, 'little')
            return 'reference', self.type_signature(offset, active)
        if ATTRIBUTE_MODIFIED_USER_TYPE in attributes:
            value = attributes[ATTRIBUTE_MODIFIED_USER_TYPE].value
            offset = int.from_bytes(value[-4:], 'little')
            return 'modified reference', value[:-4], self.type_signature(offset, active)
        return ('void',)

    def type_signature(self, offset, active=()):
        """Use declared identities for named types and definitions for unnamed types."""
        if offset in self.type_signatures:
            return self.type_signatures[offset]
        entry = self.entries_by_offset.get(offset)
        if entry is None:
            raise ValueError(f'DWARF type reference does not name an entry: {offset:#x}')
        name = entry.name()
        if name and not name.startswith('@anon'):
            return entry.tag, name
        if offset in active:
            return entry.tag, 'recursive'
        active = (*active, offset)
        if entry.tag == TAG_ARRAY:
            bounds, element = array_element_attribute(entry.value(ATTRIBUTE_SUBSCRIPT_DATA))
            signature = entry.tag, bounds, self.attribute_type_signature((element,), active)
        elif entry.tag in (TAG_FUNCTION_TYPE, TAG_STRUCTURE, TAG_CLASS, TAG_UNION):
            members = []
            for child in self.descendants(entry):
                if child.tag in (TAG_PARAMETER, TAG_MEMBER):
                    members.append((child.tag, child.name(), self.attribute_type_signature(child.attributes, active)))
            signature = entry.tag, self.attribute_type_signature(entry.attributes, active), tuple(members)
        else:
            signature = entry.tag, tuple((attribute.number, attribute.form, attribute.value) for attribute in entry.attributes
                                         if attribute.number not in (ATTRIBUTE_SIBLING, ATTRIBUTE_NAME))
        self.type_signatures[offset] = signature
        return signature

    def type_sequence(self, entries):
        return [self.type_signature(entry.offset) for entry in entries if entry.tag in TYPE_TAGS]

    def variable_signature(self, entry):
        return (entry.tag, entry.name(), entry.value(ATTRIBUTE_MANGLED_NAME), entry.value(ATTRIBUTE_LOCATION),
                self.attribute_type_signature(entry.attributes, ()))

    def variable_sequence(self, entries):
        return tuple(self.variable_signature(entry) for entry in entries if entry.tag in (TAG_GLOBAL_VARIABLE, TAG_LOCAL_VARIABLE))

    def variable_type_order(self, entries):
        """Distinguish equal-shaped types by the file variables that refer to them."""
        users = defaultdict(Counter)
        for entry in entries:
            if entry.tag in (TAG_GLOBAL_VARIABLE, TAG_LOCAL_VARIABLE):
                target = entry.value(ATTRIBUTE_USER_TYPE) or entry.value(ATTRIBUTE_MODIFIED_USER_TYPE)
                if target:
                    identity = (entry.tag, entry.name(), entry.value(ATTRIBUTE_MANGLED_NAME))
                    users[int.from_bytes(target[-4:], 'little')][identity] += 1
        return [(self.type_signature(entry.offset), frozenset(users[entry.offset].items()))
                for entry in entries if entry.tag in TYPE_TAGS and entry.offset in users]

    def global_references(self, attribute):
        """Resolve the ordered Metrowerks list of file-scope variable records."""
        if attribute is None:
            return None
        targets = (self.entries_by_offset[offset] for (offset,) in struct.iter_unpack('<I', attribute.value))
        return tuple(self.variable_signature(target) for target in targets)

    def function_records(self, unit, entries):
        """Preserve attribute order, values and forms independently of linked debug offsets."""
        result = []
        for entry in entries:
            attributes = []
            for attribute in entry.attributes:
                number, value = attribute.number, attribute.value
                if number == ATTRIBUTE_SIBLING:
                    value = int.from_bytes(value, 'little') - unit.offset
                elif number in (ATTRIBUTE_USER_TYPE, ATTRIBUTE_MODIFIED_USER_TYPE):
                    value = (value[:-4], self.type_signature(int.from_bytes(value[-4:], 'little')))
                elif number == ATTRIBUTE_GLOBAL_REFERENCES:
                    value = self.global_references(attribute)
                elif number == ATTRIBUTE_STMT_LIST:
                    # The caller compares the referenced line table separately.
                    value = None
                attributes.append((number, attribute.form, value))
            result.append((entry.tag, tuple(attributes)))
        return result


def ordered_graph(entries):
    """Preserve record order and reference identity, independent of linked debug offsets.

    CU paths and global runtime locations are excluded; member locations are retained.
    """
    offsets = [entry.offset for entry in entries]
    type_indices = {entry.offset: index for index, entry in enumerate(entry for entry in entries if entry.tag in TYPE_TAGS)}

    def type_reference(value):
        offset = int.from_bytes(value, 'little')
        if offset not in type_indices:
            raise ValueError(f'type reference outside file compilation unit: {offset:#x}')
        return type_indices[offset]

    result = []
    for entry in entries:
        attributes = []
        for attribute in entry.attributes:
            number = attribute.number
            value = attribute.value
            if number == ATTRIBUTE_LOCATION and entry.tag in (TAG_GLOBAL_VARIABLE, TAG_LOCAL_VARIABLE):
                continue
            if number == ATTRIBUTE_NAME and entry.tag == TAG_COMPILE_UNIT:
                continue
            if number == ATTRIBUTE_SIBLING:
                offset = int.from_bytes(value, 'little')
                index = bisect.bisect_left(offsets, offset)
                value = ('entry' if index < len(offsets) and offsets[index] == offset else 'boundary', index)
            elif number == ATTRIBUTE_USER_TYPE:
                value = ('reference', type_reference(value))
            elif number == ATTRIBUTE_MODIFIED_USER_TYPE:
                value = ('modified reference', value[:-4], type_reference(value[-4:]))
            elif number == ATTRIBUTE_SUBSCRIPT_DATA:
                bounds, element = array_element_attribute(value)
                if element.number == ATTRIBUTE_USER_TYPE:
                    value = (bounds, element.number, element.form, type_reference(element.value))
                elif element.number == ATTRIBUTE_MODIFIED_USER_TYPE:
                    value = (bounds, element.number, element.form, element.value[:-4], type_reference(element.value[-4:]))
            attributes.append((number, attribute.form, value))
        result.append((entry.tag, tuple(attributes)))
    return result


def definition_record(info, entry):
    """Return the nested declaration and its ordered references to other types."""
    targets = []

    def attributes(items):
        result = []
        for attribute in items:
            number, value = attribute.number, attribute.value
            if number == ATTRIBUTE_SIBLING:
                continue
            if number == ATTRIBUTE_NAME:
                value = re.sub(rb'@anon[0-9]+', b'@anon', value)
            elif number in (ATTRIBUTE_USER_TYPE, ATTRIBUTE_MODIFIED_USER_TYPE):
                targets.append(int.from_bytes(value[-4:], 'little'))
                value = ('reference', value[:-4], len(targets) - 1)
            elif number == ATTRIBUTE_SUBSCRIPT_DATA:
                bounds, element = array_element_attribute(value)
                value = (bounds, attributes((element,)))
            result.append((number, attribute.form, value))
        return tuple(result)

    def definition(current):
        children = []
        descendants = iter(info.descendants(current))
        child = next(descendants, None)
        while child is not None:
            children.append(definition(child))
            end = max(child.end, child.integer(ATTRIBUTE_SIBLING))
            child = next((item for item in descendants if item.offset >= end), None)
        return current.tag, attributes(current.attributes), tuple(children)

    return definition(entry), targets


def classify(signatures):
    identities = {}
    return [identities.setdefault(signature, len(identities)) for signature in signatures]


def _definition_partitions(infos, roots):
    """Jointly refine complete definitions and their ordered cyclic references."""
    indices = {}
    nodes = []

    def reference(side, offset):
        key = (side, offset)
        if key not in indices:
            entry = infos[side].entries_by_offset[offset]
            if entry.tag not in TYPE_TAGS:
                raise ValueError(f'definition reference is not a type: {offset:#x}')
            indices[key] = len(nodes)
            nodes.append((side, entry))
        return indices[key]

    for side, entries in enumerate(roots):
        for entry in entries:
            reference(side, entry.offset)
    payloads, edges = [], []
    for side, entry in nodes:
        payload, targets = definition_record(infos[side], entry)
        payloads.append(payload)
        edges.append(tuple(reference(side, offset) for offset in targets))

    partitions = classify(payloads)
    while True:
        updated = classify((partitions[index], tuple(partitions[target] for target in targets))
                           for index, targets in enumerate(edges))
        if updated == partitions:
            break
        partitions = updated
    return tuple([partitions[indices[side, entry.offset]] for entry in entries]
                 for side, entries in enumerate(roots))


def type_definition_sequences(reference_info, reference_entries, build_info, build_entries):
    """Return definition classes in file emission order for this paired comparison.

    Keep every occurrence. Different declarations can have identical recursive
    definitions and belong to separate owners.
    """
    roots = ([entry for entry in reference_entries if entry.tag in TYPE_TAGS],
             [entry for entry in build_entries if entry.tag in TYPE_TAGS])
    return _definition_partitions((reference_info, build_info), roots)


def named_definition_multisets(reference_info, reference_entries, build_info, build_entries):
    """Compare named aggregate definitions through their complete cyclic type graphs.

    Partition the two file graphs jointly. References compare by their target
    definitions, never by linked offsets or declaration order. Qualifiers,
    bounds, member order/access/layout and duplicate definitions are retained;
    only sibling offsets and compiler-generated @anon counters are normalized.
    """
    aggregate_tags = {TAG_CLASS, TAG_ENUMERATION, TAG_STRUCTURE, TAG_UNION}
    infos = (reference_info, build_info)
    roots = ([entry for entry in reference_entries if entry.tag in aggregate_tags and entry.name()],
             [entry for entry in build_entries if entry.tag in aggregate_tags and entry.name()])
    partitions = _definition_partitions(infos, roots)
    return tuple(Counter((entry.tag, re.sub(r'@anon[0-9]+', '@anon', entry.name()), partition)
                         for entry, partition in zip(entries, side_partitions))
                 for entries, side_partitions in zip(roots, partitions))


def referenced_types(info):
    """Include references from function units as well as the file declarations."""
    offsets = set()
    for entry in info.entries:
        for attribute in entry.attributes:
            if attribute.number == ATTRIBUTE_SUBSCRIPT_DATA:
                _, attribute = array_element_attribute(attribute.value)
            if attribute.number in (ATTRIBUTE_USER_TYPE, ATTRIBUTE_MODIFIED_USER_TYPE):
                offsets.add(int.from_bytes(attribute.value[-4:], 'little'))
    return offsets


def excess_unreferenced_arrays(info, entries, excess, referenced):
    candidates = defaultdict(list)
    if excess:
        for entry in entries:
            if entry.tag == TAG_ARRAY and entry.offset not in referenced:
                signature = info.type_signature(entry.offset)
                if excess[signature]:
                    candidates[signature].append(entry)
    omitted = set()
    for signature, arrays in candidates.items():
        count = excess[signature]
        if len(arrays) < count:
            continue
        if len(arrays) > count:
            # With no incoming references, equal definitions and identical target offsets are interchangeable.
            first = definition_record(info, arrays[0])
            if any(definition_record(info, array) != first for array in arrays[1:]):
                continue
        omitted.update(array.offset for array in arrays[-count:])
    return omitted


def function_reference_sites(functions, files):
    """Identify each function's references to declarations in the selected files."""
    declarations = {entry.offset for entries in files.values() for entry in entries if entry.tag in FILE_DECLARATION_TAGS}
    sites = {}
    for key, (_, entries, _) in functions.items():
        occurrences = Counter()
        for entry in entries:
            identity = entry.tag, entry.value(ATTRIBUTE_NAME)
            occurrence = occurrences[identity]
            occurrences[identity] += 1
            for attribute in entry.attributes:
                if attribute.number in (ATTRIBUTE_USER_TYPE, ATTRIBUTE_MODIFIED_USER_TYPE):
                    targets = (int.from_bytes(attribute.value[-4:], 'little'),)
                elif attribute.number == ATTRIBUTE_GLOBAL_REFERENCES:
                    targets = (offset for (offset,) in struct.iter_unpack('<I', attribute.value))
                else:
                    continue
                for position, target in enumerate(targets):
                    if target in declarations:
                        sites[key, identity, occurrence, attribute.number, position] = target
    return sites


def file_type_graph(info, entries, excluded, function_uses=None):
    """Keep declaration attributes and variable order while numbering the type references locally."""
    variable_tags = {TAG_LOCAL_VARIABLE, TAG_GLOBAL_VARIABLE}
    roots = [e for e in entries if e.tag in FILE_DECLARATION_TAGS and e.offset not in excluded]
    indices = {entry.offset: index for index, entry in enumerate(roots)}
    records, edges = [], []
    variable_index = 0
    for entry in roots:
        record, targets = definition_record(info, entry)
        ordinal = None
        if entry.tag in variable_tags:
            ordinal = variable_index
            variable_index += 1
        if function_uses is not None:
            record = (record, tuple(function_uses.get(entry.offset, ())))
        records.append((ordinal, record))
        edges.append(tuple(indices[offset] for offset in targets))
    return records, edges


def mapped_records_match(left, right, mapping):
    left_records, left_edges = left
    right_records, right_edges = right
    return all(left_records[i] == right_records[j] and tuple(mapping[t] for t in left_edges[i]) == right_edges[j]
               for i, j in enumerate(mapping))


def file_type_rotation(left, right):
    """Find the first left rotation of the build's types that preserves every file record and reference."""
    left_records, right_records = left[0], right[0]
    if len(left_records) != len(right_records):
        return None
    left_types = [i for i, (ordinal, _) in enumerate(left_records) if ordinal is None]
    right_types = [i for i, (ordinal, _) in enumerate(right_records) if ordinal is None]
    if len(left_types) != len(right_types):
        return None

    # Variables keep their declaration order, even when two of them use indistinguishable array shapes.
    right_variables = (i for i, (ordinal, _) in enumerate(right_records) if ordinal is not None)
    mapping = [next(right_variables) if ordinal is not None else None for ordinal, _ in left_records]
    for start in range(len(right_types) or 1):
        if left_types and left_records[left_types[0]] != right_records[right_types[start]]:
            continue
        for i, j in zip(left_types, right_types[start:] + right_types[:start]):
            mapping[i] = j
        if mapped_records_match(left, right, mapping):
            return start
    return None


def verify_type_mapping(left, right):
    """Prove a bijection by checking every record and ordered edge under the mapping."""
    left_records, left_edges = left
    right_records, right_edges = right
    count = len(left_records)
    if count != len(right_records):
        return False
    edges = left_edges + [tuple(count + index for index in targets) for targets in right_edges]
    incoming = [[] for _ in edges]
    for source, targets in enumerate(edges):
        for position, target in enumerate(targets):
            incoming[target].append((position, source))
    colors = classify(left_records + right_records)
    while True:
        if Counter(colors[:count]) != Counter(colors[count:]):
            return False
        updated = classify((color, tuple(colors[t] for t in targets),
                            tuple(sorted((pos, colors[s]) for pos, s in sources)))
                           for color, targets, sources in zip(colors, edges, incoming))
        if updated == colors:
            break
        colors = updated
    # Most ties are interchangeable under a direct pairing.
    by_color = defaultdict(list)
    for index, color in enumerate(colors[count:]):
        by_color[color].append(index)
    choices = {color: iter(indices) for color, indices in by_color.items()}
    mapping = [next(choices[color]) for color in colors[:count]]

    if mapped_records_match(left, right, mapping):
        return True

    # Tied dependency subgraphs can require a different one-to-one pairing.
    def pair(source, target, forward, reverse):
        pending = [(source, target)]
        while pending:
            source, target = pending.pop()
            if source in forward:
                if forward[source] != target:
                    return False
                continue
            if target in reverse or colors[source] != colors[count + target]:
                return False
            forward[source] = target
            reverse[target] = source
            pending.extend(zip(left_edges[source], right_edges[target]))
        return True

    def search(forward, reverse):
        pending = [(forward, reverse, None, None)]
        while pending:
            forward, reverse, source, targets = pending[-1]
            if len(forward) == count:
                return forward
            if targets is None:
                remaining = Counter(colors[index] for index in range(count) if index not in forward)
                color = min(remaining, key=remaining.get)
                source = next(index for index in range(count) if index not in forward and colors[index] == color)
                targets = iter(by_color[color])
                pending[-1] = (forward, reverse, source, targets)
            target = next(targets, None)
            if target is None:
                pending.pop()
                continue
            if target in reverse:
                continue
            next_forward, next_reverse = forward.copy(), reverse.copy()
            if pair(source, target, next_forward, next_reverse):
                pending.append((next_forward, next_reverse, None, None))
        return None

    forward, reverse = {}, {}
    for source, color in enumerate(colors[:count]):
        # Isolated rows have no relationships to constrain their direct pairing.
        if len(by_color[color]) == 1 or (not left_edges[source] and not incoming[source]):
            if not pair(source, mapping[source], forward, reverse):
                return False
    result = search(forward, reverse)
    return result is not None and mapped_records_match(left, right, [result[index] for index in range(count)])
