"""Keep each unit's `#pragma name_counter` block in step with retail's private-name numbers.

  python tools/name_counter.py check      list the units whose linked @N/name$N names differ from retail
  python tools/name_counter.py refresh    strip every block, build once with MWRECOMP_NAMES_TRACE=1,
                                          write each unit's block from the trace and rebuild

Run from the repository root after a configured build. A block names, in the order the compiler
takes names, where retail's numbers start a new run (docs/decompilation.md, File names and stale
memory). Names that never reach the linked image keep counting, except where that would repeat a
number, which stops MWCC: those move to numbers from 900000 up.
"""
import argparse
import os
import re
import subprocess
import sys
from bisect import bisect_right
from collections import defaultdict
from pathlib import Path

from elftools.elf.elffile import ELFFile

RETAIL = Path('iso/SLUS_202.67')
BUILD = Path('build/SLUS_202.67.elf')
TRACE = Path('build/name_trace.log')
BLOCK_START = "// The compiler numbers of retail's private names (#pragma name_counter, see docs)."
FRESH = 900000
SECTION_RE = re.compile(r'^ (\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(build/src/\S+)\.o$')
IMAGE = {'main': 'SLUS_202.67', 'gcmn.prg': 'GCMN.PRG', 'demo.prg': 'DEMO.PRG', 'desktop.prg': 'DESKTOP.PRG', 'toppage.prg': 'TOPPAGE.PRG'}
NAME_RE = re.compile(r'^(?:@(\d+)|.+\$(\d+))$')


def sources():
    return [p for p in sorted(Path('src').rglob('*')) if p.is_file() and p.suffix.lower() in ('.c', '.cpp')]


def read_lines(path):
    text = path.read_bytes().decode('utf-8', 'surrogateescape')
    newline = '\r\n' if '\r\n' in text else '\n'
    return text.split(newline), newline


def write_lines(path, lines, newline):
    path.write_bytes(newline.join(lines).encode('utf-8', 'surrogateescape'))


def without_block(lines):
    if len(lines) > 1 and lines[1] == BLOCK_START:
        end = lines.index('#line 2', 1)
        return lines[:1] + lines[end + 1:]
    return lines


def unit_ranges():
    out = defaultdict(list)
    for path in Path('build').glob('*.map'):
        image = path.name.split('.map')[0]
        for line in path.read_text(errors='replace').split('\n'):
            m = SECTION_RE.match(line)
            if m and int(m.group(3), 16):
                start = int(m.group(2), 16)
                out[image].append((start, start + int(m.group(3), 16), m.group(4)[len('build/'):].lower()))
    for ranges in out.values():
        ranges.sort()
    return out


def numbered_names(path):
    out = {}
    with path.open('rb') as file:
        elf = ELFFile(file)
        sections = [s.name for s in elf.iter_sections()]
        for symbol in elf.get_section_by_name('.symtab').iter_symbols():
            m = NAME_RE.match(symbol.name)
            if m and isinstance(symbol['st_shndx'], int) and symbol['st_shndx']:
                stem = symbol.name.split('$')[0] if '$' in symbol.name else '@'
                out[(sections[symbol['st_shndx']], symbol['st_value'], stem)] = int(m.group(1) or m.group(2))
    return out


def name_pairs():
    """unit (lower-case source path) -> {our number: retail number} for every linked private name."""
    ranges = unit_ranges()
    retail, build = numbered_names(RETAIL), numbered_names(BUILD)
    pairs = defaultdict(dict)
    for key, ours in build.items():
        if key not in retail:
            continue
        units = ranges.get(IMAGE.get(key[0]), [])
        i = bisect_right(units, (key[1], 1 << 40, '')) - 1
        if i >= 0 and units[i][0] <= key[1] < units[i][1]:
            pairs[units[i][2]][ours] = retail[key]
    return pairs


def traces(log):
    units = defaultdict(list)
    unit = None
    for line in log.read_text(errors='replace').split('\n'):
        m = re.match(r'^\[\d+/\d+\] MWCC (src/\S+)$', line)
        if m:
            # a unit compiled again (after a crash elsewhere) keeps only its last trace
            unit = m.group(1)
            units[unit] = []
        elif line.startswith('['):
            unit = None
        elif unit:
            m = re.match(r'^mwrecomp: name (\d+) (\d+) ', line)
            if m:
                units[unit].append((int(m.group(1)), int(m.group(2))))
    return units


def entries_for(stream, pairs):
    """The (place, number) list that gives retail's numbers to the mapped names, collision-free."""
    place = {number: p for p, number in stream}
    if len(place) != len(stream):
        raise ValueError('a name number repeats in the trace')
    want = {place[ours]: theirs for ours, theirs in pairs.items() if ours in place}
    reserved = set(want.values())
    used = set()
    entries = []
    current = None
    fresh = FRESH
    for p in sorted(place.values()):
        if p in want:
            if current != want[p]:
                entries.append((p, want[p]))
                current = want[p]
        elif current is None or current in reserved or current in used:
            while fresh in used or fresh in reserved:
                fresh += 1
            entries.append((p, fresh))
            current = fresh
        used.add(current)
        current += 1
    return entries


def ninja(log=None, trace=False):
    environment = dict(os.environ)
    if trace:
        environment['MWRECOMP_NAMES_TRACE'] = '1'
    output = []
    for _ in range(6):
        # MWCC under Wibo occasionally segfaults; a rerun continues where it stopped.
        result = subprocess.run(['ninja'], capture_output=True, text=True, errors='replace', env=environment)
        output.append(result.stdout + result.stderr)
        if result.returncode == 0:
            break
    else:
        sys.exit(output[-1][-4000:])
    if log:
        log.write_text(''.join(output))


def check():
    pairs = name_pairs()
    differing = {unit: sum(ours != theirs for ours, theirs in names.items()) for unit, names in pairs.items()}
    differing = {unit: count for unit, count in differing.items() if count}
    for unit, count in sorted(differing.items()):
        print(f'{unit}: {count} names differ')
    print(f'{sum(differing.values())} names in {len(differing)} units differ from retail')
    return 1 if differing else 0


def refresh():
    files = sources()
    for path in files:
        lines, newline = read_lines(path)
        bare = without_block(lines)
        if bare != lines:
            write_lines(path, bare, newline)
    Path('include/prefix.pch').touch()
    ninja(TRACE, trace=True)
    pairs = name_pairs()
    streams = traces(TRACE)
    written = 0
    for path in files:
        stream = streams.get(path.as_posix())
        names = pairs.get(path.as_posix().lower())
        if not stream or not names:
            continue
        lines, newline = read_lines(path)
        if not lines[0].startswith('#line 2 "'):
            print(f'{path}: no `#line 2 "<path>"` first line')
            continue
        block = [BLOCK_START]
        block += [f'#pragma name_counter {number}' + (f' after {p}' if p else '') for p, number in entries_for(stream, names)]
        block.append('#line 2')
        write_lines(path, lines[:1] + block + lines[1:], newline)
        written += 1
    ninja()
    print(f'wrote blocks for {written} units')
    return check()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('action', choices=('check', 'refresh'))
    sys.exit(check() if parser.parse_args().action == 'check' else refresh())
