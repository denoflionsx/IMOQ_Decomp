"""Settings for tools/diff/diff.py (asm-differ)."""
import json
from pathlib import Path

import mapfile_parser

TARGETS = {'main': 'SLUS_202.67', 'gcmn': 'GCMN.PRG', 'demo': 'DEMO.PRG',
           'desktop': 'DESKTOP.PRG', 'toppage': 'TOPPAGE.PRG'}


def add_custom_arguments(parser):
    parser.add_argument('-t', '--target', choices=TARGETS, default='main')
    parser.add_argument('-u', '--unit', help='source unit within the target (for example source/area03); requires -o')


def find_symbol(map_path, name):
    if not Path(map_path).exists():
        raise SystemExit('Build the selected image with ninja before looking up symbols, or use -o --unit.')
    map_file = mapfile_parser.MapFile()
    map_file.readMapFile(Path(map_path))
    matches = [mapfile_parser.FoundSymbolInfo(section, symbol)
               for segment in map_file for section in segment for symbol in section if symbol.name == name]
    if len(matches) > 1:
        raise SystemExit(f'{name} is ambiguous; use -o --unit or a numeric ROM offset.')
    if not matches:
        raise SystemExit(f'{name} is not in {map_path}; use -o --unit for unlinked or file-local functions.')
    return matches[0]


def object_paths(args, map_path):
    if args.file:
        return  # Explicit -f/-F retain asm-differ's normal behavior.
    manifest = Path('objdiff.json')
    if not manifest.exists():
        raise SystemExit('Run python configure.py --objdiff to prepare reference objects.')
    units = [unit for unit in json.loads(manifest.read_text())['units']
             if unit['name'].startswith(args.target + '/')]
    if args.unit:
        name = args.unit if args.unit.startswith(args.target + '/') else f'{args.target}/{args.unit}'
        candidates = [unit for unit in units if unit['name'] == name]
    else:
        found = find_symbol(map_path, args.start)
        object_path = str(found.section.filepath).lower()
        candidates = [unit for unit in units if object_path in (
            f'build/asm/{unit["name"]}.s.o'.lower(),
            f'build/{unit["metadata"].get("source_path", "")}.o'.lower())]
    if len(candidates) != 1:
        raise SystemExit('Cannot identify a unique reference object; select -t TARGET --unit UNIT.')
    unit = candidates[0]
    source = unit['metadata'].get('source_path')
    args.file = unit.get('base_path') or (f'build/{args.target}/{source}.o' if source else f'build/asm/{unit["name"]}.s.o')
    args.ref_file = args.ref_file or unit['target_path']
    if not Path(args.ref_file).exists():
        raise SystemExit('Reference object missing; run python configure.py --objdiff.')


def apply(config, args):
    basename = TARGETS[args.target]
    config['arch'] = 'mipsee'
    # Decompals' objdump 2.40 includes stray relocations when filtering by symbol.
    config['objdump_executable'] = 'mips-linux-gnu-objdump'
    config['baseimg'] = f'iso/{basename}' + ('.rom' if args.target == 'main' else '')
    config['myimg'] = f'build/{basename}.rom'
    config['mapfile'] = f'build/{basename}.map'
    config['map_format'] = 'gnu'
    config['make_command'] = ['ninja']
    config['source_directories'] = ['src', 'include', 'tools/buildtools']
    config['source_extensions'] = ['.c', '.cpp', '.CPP', '.h', '.inc', '.py']
    config['build_dir'] = 'build/'
    config['expected_dir'] = 'expected/'
    config['show_line_numbers_default'] = False
    if args.diff_elf_symbol:
        raise SystemExit('These targets are raw load images; use -o for objects or omit -o for binary comparison.')
    if args.unit and not args.diff_obj:
        raise SystemExit('--unit requires -o.')
    # mapfile_parser handles wrapped function-section entries that asm-differ cannot.
    if args.diff_obj:
        object_paths(args, config['mapfile'])
        # -D preserves symbol filtering across MWCC's repeated .text sections; -d clears it.
        config['objdump_flags'] = [f'--disassemble={args.start}']
        config['disassemble_all'] = True
    elif args.start and (args.start[0].isalpha() or args.start[0] == '_') and not args.file:
        found = find_symbol(config['mapfile'], args.start)
        if found.symbol.vrom is None:
            raise SystemExit(f'{args.start} has no ROM offset.')
        args.start = hex(found.symbol.vrom)
        if args.end is None and found.symbol.size:
            args.end = hex(found.symbol.vrom + found.symbol.size)
