#!/usr/bin/env python3
"""Split the retail images and configure Ninja from the Splat layouts."""
import argparse
import json
import re
import shlex
import shutil
import subprocess
import sys
from functools import cache
from pathlib import Path

import ninja_syntax
from rabbitizer import TrinaryValue
import spimdisasm
from splat.scripts import split
from splat.util import symbols
from tools.buildtools.elf_patcher import CROSS, read_symbol_names, restore_names

TARGETS = {
    'main': 'SLUS_202.67', 'gcmn': 'GCMN.PRG', 'demo': 'DEMO.PRG',
    'desktop': 'DESKTOP.PRG', 'toppage': 'TOPPAGE.PRG',
}
COMPILER = 'tools/toolchain/mwcps2-3.0.1-020123/mwccps2.exe'
WIBO = 'tools/toolchain/wibo'
PATCHER = 'tools/buildtools/elf_patcher.py'
CONTEXT = 'tools/buildtools/mwcc_context.cpp'
BASE_FLAGS = '-c -g -Cpp_exceptions off -RTTI off -str readonly -Iinclude'
DEFAULT_FLAGS = '-O2,p -inline auto'
FILE_FLAGS = {
    'source/mwUtils_PS2': '-O2', 'system/main': '-O2',
    'source/MediaTbl': '-O2', 'source/NameCodeTbl': '-O2',
    'source/desktop': '-O2', 'source/htmltbl': '-O2',
    'source/walltbl': '-O2', 'source/wavetbl': '-O2',
    'system/fade': '-O2,p', 'source/snow': '-O2,p',
    'system/oakdebug': '-O4,p', 'system/shadow': '-O4,p -inline auto',
    'source/water': '-O4,p -inline auto',
    'system/system': '-O2,p -inline auto -Isrc',
}
DATA_SECTIONS = {'.data', '.rodata', '.sdata', '.sbss', '.bss', '.init', '.vtables'}
AS_FLAGS = '-EL -march=r5900 -mabi=o64 -G0 -no-pad-sections -Iinclude'


def config_path(target, suffix='.yaml'):
    directory = Path('config') if target == 'main' else Path('config', target)
    return directory / (target + suffix)


def write_file(path, text):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def clean():
    for name in ('build', 'asm', 'assets', 'obj'):
        path = Path(name).resolve()
        assert path.parent == Path.cwd().resolve()
        if path.exists():
            shutil.rmtree(path)


@cache
def asm_labels(path):
    return re.findall(r'^(?:glabel|dlabel|jlabel) (\S+)', path.read_text(), re.M)


@cache
def source_path(unit):
    # Case affects MWCC's __sinit_* symbol, notably sndSYS.CPP.
    parent = Path('src', unit).parent
    return next((p for p in parent.glob(Path(unit).name + '.*')
                 if p.suffix.lower() in ('.c', '.cpp')), None)


def symbol_name_files(target):
    tables = [config_path(target, '.symbol_names.tsv')]
    if target != 'main':
        tables.append(config_path('main', '.symbol_names.tsv'))
    return tables


def declared_symbols(target):
    return {line.partition('=')[0].strip()
            for line in config_path(target, '.symbol_addrs.txt').read_text().splitlines() if '=' in line}


@cache
def symbol_names(target):
    return read_symbol_names(symbol_name_files(target))


def split_function_assembly(segment, target):
    directory = Path('asm', target, 'nonmatchings', segment.name)
    directory.mkdir(parents=True, exist_ok=True)
    entries = spimdisasm.mips.FunctionRodataEntry.getAllEntriesFromSections(segment.spim_section.get_section(), None)
    for entry in entries:
        if entry.function is not None:
            for instruction in entry.function.instructions:
                instruction.flag_r5900UseDollar = TrinaryValue.TRUE
            path = directory / (entry.function.getNameUnquoted() + '.s')
            with path.open('w') as file:
                file.write('.set noat\n.set noreorder\n')
                entry.writeToFile(file)


def build_target(ninja, target, basename, entries, objdiff_units, nonmatching):
    groups = {id(entry.segment.get_most_parent()): entry.segment.get_most_parent() for entry in entries}
    segments = [segment for group in groups.values() for segment in group.subsegments]
    linked = {segment.name: segment.type for segment in segments if segment.type in ('c', 'cpp')}
    link_objects = {str(entry.object_path) for entry in entries if entry.object_path is not None}
    expected = {f'build/src/{unit}.{kind}.o' for unit, kind in linked.items()}
    actual = {path for path in link_objects if path.startswith('build/src/')}
    if actual != expected:
        raise ValueError(f'{target}: source units and linked objects disagree: {actual ^ expected}')

    pieces, code_units = [], []
    for seg in segments:
        if seg.type in ('o', 'pad'):
            continue
        kind, unit = seg.type, seg.name
        if kind in ('asm', 'c', 'cpp'):
            if not unit.endswith('.sinit'):
                code_units.append(unit)
            path = Path(f'asm/{target}/{unit}.s')
            if source_path(unit) is not None:
                split_function_assembly(seg, target)
        elif hasattr(seg, 'asm_out_path'):
            path = seg.asm_out_path()
        else:
            path = seg.out_path()
        section = seg.get_linker_section_linksection()
        obj = Path('build', str(path) + '.o')
        if str(obj) in link_objects:
            alignment = min(16, seg.vram_start & -seg.vram_start) if seg.vram_start else 1
            align = ' '.join(f'--align-section={s}:{alignment if s == section else 1}'
                             for s in ('.text', '.data', '.rodata', '.init', '.vtables', '.sdata', '.sbss', '.bss'))
            dependencies = [CROSS + 'as', 'include/macro.inc', 'include/gte_macros.inc']
            if kind.endswith('bin'):
                dependencies.append(str(seg.bin_path()))
            obj.parent.mkdir(parents=True, exist_ok=True)
            ninja.build(str(obj), 'ee_as', str(path), implicit=dependencies, variables={'align': align})
        mwsection = '.init' if unit.endswith('.sinit') else '.vtables' if unit.endswith('.vt') else section
        owner = unit.removesuffix('.sinit').removesuffix('.vt')
        pieces.append(dict(unit=owner, path=path, section=mwsection, asmsection=section))

    names = symbol_names(target)
    refs, defs = set(), set()
    for piece in pieces:
        if piece['unit'] in linked:
            continue
        assembly = piece['path'].read_text()
        refs.update(re.findall(r'(?:\.word\s+|%(?:hi|lo|gp_rel)\()([A-Za-z_.$][\w.$]*)', assembly))
        defs.update(asm_labels(piece['path']))
    refs_path = f'build/{target}/asm_refs.txt'
    write_file(refs_path, ''.join(name + '\n' for name in sorted(refs - defs)))
    main_names = declared_symbols('main')
    safe_names = declared_symbols(target)
    duplicate_names = {re.sub(r'_[0-9A-F]{6,8}$', '', n) for n in safe_names if re.search(r'_[0-9A-F]{6,8}$', n)} & safe_names
    source_dependencies = sorted({COMPILER, WIBO, CROSS + 'as', CROSS + 'objcopy',
                                  'tools/buildtools/mwcc.py', PATCHER, 'tools/mwccgap/mwccgap/mwccgap.py',
                                  *map(str, symbol_name_files(target)),
                                  *map(str, Path('include').rglob('*.h')),
                                  *map(str, Path('tools/mwccgap/mwccgap').glob('*.py'))})
    for unit in code_units:
        src = source_path(unit)
        has_assembly = src is not None and re.search(r'^\s*INCLUDE_(?:ASM|RODATA)\(', src.read_text(), re.M) is not None
        complete = unit in linked and not has_assembly
        report = dict(name=f'{target}/{unit}', target_path=f'obj/{target}/{unit}.o',
                      metadata=dict(complete=complete, progress_categories=[target]))
        dependencies = source_dependencies.copy()
        context = '' if unit == 'source/webnews' else f'--context {CONTEXT}'
        if context:
            dependencies.append(CONTEXT)
        variables = {'flags': FILE_FLAGS.get(unit, DEFAULT_FLAGS), 'context': context}
        outputs = []
        if unit in linked:
            if src is None:
                raise ValueError(f'{unit}: linked source unit has no source file')
            owned = {p['section'] for p in pieces if p['unit'] == unit}
            keep = f'build/{target}/keep/{unit}.txt'
            functions = re.findall(r'^glabel (\S+)', Path(f'asm/{target}/{unit}.s').read_text(), re.M)
            write_file(keep, ''.join(names.get(function, function) + '\n' for function in functions))
            keep_local = f'build/{target}/keep/{unit}.local.txt'
            if target == 'main':
                local_names = {name for piece in pieces if piece['unit'] != unit and piece['asmsection'] != '.text'
                               for name in asm_labels(piece['path'])}
            else:
                local_names = main_names | duplicate_names
            write_file(keep_local, ''.join(name + '\n' for name in sorted(local_names)))
            extern = ' '.join('--extern-section ' + section for section in sorted(DATA_SECTIONS - owned))
            link = f'build/src/{unit}{src.suffix.lower()}.o'
            dependencies += [keep, keep_local, refs_path]
            outputs.append(link)
            link_input = f'build/{target}/{src}.o'
            if has_assembly:
                link_input = f'build/{target}/{src}.asm.o'
                variables['assembly'] = f'--asm-output {link_input}'
                outputs += [link_input, str(Path(link_input).with_suffix('.raw.o'))]
            variables['link_command'] = (f'&& $python {PATCHER} {extern} --keep-funcs {keep} --globalize-names {refs_path} '
                f'--keep-local-names {keep_local} {link_input} {link}')
        else:
            variables['flags'] += ' -DNON_MATCHING'
        if src is not None:
            obj = f'build/{target}/{src}.o'
            raw = str(Path(obj).with_suffix('.raw.o'))
            variables['raw'] = raw
            includes = [str(p) for p in Path('src/system').glob('sys*.cpp')] if unit == 'system/system' else []
            ninja.build(obj, 'ee_cc' if src.suffix == '.c' else 'ee_cpp', str(src),
                        implicit=dependencies + includes, implicit_outputs=[raw] + outputs, variables=variables)
            if unit in linked or report['name'] in nonmatching:
                report['base_path'] = obj
            if unit in linked and has_assembly:
                attempt = f'build/{target}/nonmatching/{src}.o'
                attempt_raw = str(Path(attempt).with_suffix('.raw.o'))
                attempt_variables = variables | {'flags': variables['flags'] + ' -DNON_MATCHING',
                                                 'raw': attempt_raw, 'assembly': '', 'link_command': ''}
                ninja.build(attempt, 'ee_cc' if src.suffix == '.c' else 'ee_cpp', str(src),
                            implicit=dependencies + includes, implicit_outputs=[attempt_raw], variables=attempt_variables)
                if report['name'] in nonmatching:
                    report['base_path'] = attempt
            report['metadata']['source_path'] = str(src)
        objdiff_units.append(report)

    script = f'build/{basename}.ld'
    extra = [str(config_path(target, '.misc.txt')), f'build/undefined_funcs_auto_{target}.txt', f'build/undefined_syms_auto_{target}.txt']
    ninja.build(f'build/{basename}.elf', 'ee_ld', script, implicit=sorted(link_objects) + extra + [CROSS + 'ld'],
                implicit_outputs=[f'build/{basename}.map'],
                variables={'extra': ' '.join('-T ' + path for path in extra), 'map': f'build/{basename}.map'})
    ninja.build(f'build/{basename}.rom', 'rom', f'build/{basename}.elf', implicit=[CROSS + 'objcopy'])
    ninja.build(f'build/{basename}.rom.ok', 'sha1sum', str(config_path(target, '.checksum.sha1')), implicit=[f'build/{basename}.rom'])


def build_objdiff_objects(units):
    for unit in units:
        output = Path(unit['target_path'])
        output.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run([CROSS + 'as', *AS_FLAGS.split(), '-o', str(output), f'asm/{unit["name"]}.s'], check=True)
        restore_names(str(output), symbol_names(unit['name'].split('/', 1)[0]))
    print(f'Prepared {len(units)} objdiff reference objects.')


def configure(noclean, objdiff, nonmatching=()):
    asm_labels.cache_clear()
    symbol_names.cache_clear()
    source_path.cache_clear()
    subprocess.run(['sha1sum', '-c', 'config/iso.sha1'], check=True)
    if not noclean:
        clean()
    Path('build').mkdir(exist_ok=True)
    subprocess.run([CROSS + 'objcopy', '-I', 'elf32-little', '-O', 'binary', '--only-section=main',
                    'iso/SLUS_202.67', 'iso/SLUS_202.67.rom'], check=True)
    units = []
    python = Path(sys.executable)
    if python.is_relative_to(Path.cwd()):
        python = python.relative_to(Path.cwd())
    with open('build.ninja', 'w') as file:
        ninja = ninja_syntax.Writer(file)
        ninja.variable('ninja_required_version', '1.10')
        ninja.variable('cross', CROSS)
        ninja.variable('python', shlex.quote(str(python)))
        ninja.variable('asflags', AS_FLAGS)
        ninja.rule('ee_as', '${cross}as $asflags $align -o $out $in', description='AS $in')
        compile_command = (f'$python tools/buildtools/mwcc.py --compiler {COMPILER} --wibo {WIBO} '
                           f'$context $assembly --source $in --output $out --raw $raw -- {BASE_FLAGS} $flags $link_command')
        ninja.rule('ee_cc', compile_command, description='CC $in', depfile='$out.d', deps='gcc')
        ninja.rule('ee_cpp', compile_command, description='CXX $in', depfile='$out.d', deps='gcc')
        ninja.rule('ee_ld', '${cross}ld -EL -T $in $extra -Map $map -o $out', description='LD $out')
        ninja.rule('rom', '${cross}objcopy -O binary $in $out', description='ROM $out')
        ninja.rule('sha1sum', 'sha1sum -c $in && touch $out', description='CHECK $in')
        ninja.build('build/iso.ok', 'sha1sum', 'config/iso.sha1', implicit=[f'iso/{b}' for b in TARGETS.values()])
        for target, basename in TARGETS.items():
            symbols.spim_context = spimdisasm.common.Context()
            symbols.reset_symbols()
            split.main([config_path(target)], modes=['all'], verbose=False, use_cache=False)
            build_target(ninja, target, basename, split.linker_writer.entries, units, nonmatching)
        ninja.default(['build/iso.ok'] + [f'build/{basename}.rom.ok' for basename in TARGETS.values()])
    if objdiff:
        selected = [unit for unit in units if unit['name'] in nonmatching and 'base_path' in unit]
        missing = set(nonmatching) - {unit['name'] for unit in selected}
        if missing:
            raise ValueError(f'No source unit for: {", ".join(sorted(missing))}')
        if selected:
            ninja_path = shutil.which('ninja') or str(Path(sys.executable).with_name('ninja'))
            subprocess.run([ninja_path] + [unit['base_path'] for unit in selected], check=True)
        configuration = {'$schema': 'https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json',
                         'min_version': '3.8.3',
                         'custom_make': 'ninja', 'build_target': False, 'build_base': True,
                         'watch_patterns': ['src/**/*.c', 'src/**/*.cpp', 'src/**/*.CPP', 'include/**/*', 'tools/buildtools/*'],
                         'progress_categories': [{'id': target, 'name': basename} for target, basename in TARGETS.items()],
                         'units': units}
        write_file('objdiff.json', json.dumps(configuration, indent=2) + '\n')
        build_objdiff_objects(units)
    commands = [{'directory': str(Path.cwd()), 'file': u['metadata']['source_path'],
                 'arguments': ['clang++', '-m32', '-std=c++98', '-Iinclude', '-Isrc', '-fsyntax-only', u['metadata']['source_path']]}
                for u in units if 'base_path' in u]
    write_file('compile_commands.json', json.dumps(commands, indent=2) + '\n')
    print(f'Configured {len(TARGETS)} images; {sum(u["metadata"]["complete"] for u in units)} complete source units.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('-noc', '--noclean', action='store_true', help='keep existing split and build artifacts')
    parser.add_argument('-objdiff', '--objdiff', action='store_true', help='keep the build and prepare reference objects for objdiff')
    parser.add_argument('--nonmatching', action='append', default=[], metavar='TARGET/UNIT',
                        help='build and enable a source attempt in objdiff (repeatable; implies --objdiff)')
    args = parser.parse_args()
    objdiff = args.objdiff or bool(args.nonmatching)
    configure(args.noclean or objdiff, objdiff, args.nonmatching)
