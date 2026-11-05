#!/usr/bin/env python3
"""Generate build.ninja and objdiff.json for the .hack//Infection decomp.

Run inside WSL/Linux:
    python3 configure.py          # write build.ninja + objdiff.json
    python3 configure.py --split  # re-run splat first (regenerates asm/)
    ninja                         # build and verify against orig/

Source files live in src/ under their original paths (src/system/main.cpp).
config/units.txt says which of them are linked into the game and which
compiler flags they need; see that file for the format.
"""
import argparse, glob, json, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.abspath(__file__))
CROSS = 'mips-linux-gnu-'
VENV_BIN = os.path.join(ROOT, '.venv', 'bin')

AS_FLAGS = '-EL -march=r5900 -mabi=o64 -G0 -no-pad-sections -Iinclude'

WIBO = 'tools/bin/wibo'
MWCC = 'tools/bin/compilers/mwcps2-3.0.1-020123/mwccps2.exe'
# Base flags for every file. Optimization differs per file (see config/units.txt).
MWCC_FLAGS = '-c -g -Cpp_exceptions off -RTTI off -str readonly -Iinclude'
DEFAULT_OPT = '-O4,p'

TARGETS = {
    # name: (splat config, original file the build must match)
    'main': ('config/main.yaml', 'orig/main.bin'),
    'gcmn': ('config/gcmn.yaml', 'orig/GCMN.PRG'),
    'demo': ('config/demo.yaml', 'orig/DEMO.PRG'),
    'desktop': ('config/desktop.yaml', 'orig/DESKTOP.PRG'),
    'toppage': ('config/toppage.yaml', 'orig/TOPPAGE.PRG'),
}
BASE_VRAM = {'main': 0x100000}

# split type -> (asm file suffix, section in the .s, section MWCC uses)
PIECE = {
    'asm': ('.s', '.text', '.text'),
    'data': ('.data.s', '.data', '.data'),
    'rodata': ('.rodata.s', '.rodata', '.rodata'),
    'sdata': ('.sdata.s', '.sdata', '.sdata'),
    'sbss': ('.sbss.s', '.sbss', '.sbss'),
    'bss': ('.bss.s', '.bss', '.bss'),
}
NOT_UNITS = {'header', 'static_init', 'common', 'linker_data'}
# Sections of a compiled object that hold data (see the globalize rule).
DATA_SECTIONS = {'.data', '.rodata', '.sdata', '.sbss', '.bss', '.vtables', '.init'}


def tool(name):
    p = os.path.join(VENV_BIN, name)
    return p if os.path.exists(p) else name


def run_splat(cfg):
    subprocess.check_call([tool('splat'), 'split', cfg], cwd=ROOT)


def pieces(t):
    """Every split piece of target t: dicts with vram, type, name, unit, obj, sec, mwsec."""
    out = []
    for line in open(f'docs/{t}_split.txt'):
        if line.startswith('#'):
            continue
        vram, size, typ, name = line.split()
        p = {'vram': int(vram, 16), 'size': int(size, 16), 'type': typ, 'name': name}
        if typ == 'bin':
            p['obj'] = f'build/assets/{t}/{name}.bin.o'
            p['src'] = f'assets/{t}/{name}.bin'
            p['unit'] = None
        elif typ == 'textbin':
            p['obj'] = f'build/asm/{t}/data/{name}.s.o'
            p['src'] = f'asm/{t}/data/{name}.s'
            p['unit'] = None
        else:
            suffix, sec, mwsec = PIECE[typ]
            sub = '' if typ == 'asm' else 'data/'
            p['src'] = f'asm/{t}/{sub}{name}{suffix}'
            p['obj'] = f'build/{p["src"]}.o'
            unit = name
            if name.endswith('.sinit'):
                unit, mwsec = name[:-6], '.init'
            elif name.endswith('.vt'):
                unit, mwsec = name[:-3], '.vtables'
            p['sec'], p['mwsec'] = sec, mwsec
            p['unit'] = None if unit in NOT_UNITS else unit
        out.append(p)
    return out


def load_units():
    """{(target, unit): (status, opt flags)} from config/units.txt."""
    units = {}
    for line in open('config/units.txt'):
        line = line.split('#', 1)[0].strip()
        if not line:
            continue
        parts = line.split()
        t, u = parts[0].split(':', 1)
        units[(t, u)] = (parts[1], ' '.join(parts[2:]) or DEFAULT_OPT)
    return units


def find_source(unit):
    for ext in ('.cpp', '.c', '.CPP'):
        p = f'src/{unit}{ext}'
        if os.path.exists(p):
            return p
    return None


def align_of(addr):
    """Alignment for an assembly piece: the largest power of two dividing its
    original address, capped at 16 (higher values would also raise the
    alignment of the whole output section). Pieces right after a compiled
    object are positioned explicitly instead (see write_link_script)."""
    a = 1
    while a < 16 and addr % (a * 2) == 0:
        a *= 2
    return a


ASM_REF_RE = re.compile(r'(?:\.word\s+|%(?:hi|lo|gp_rel)\()([A-Za-z_.$][\w.$]*)')


ASM_DEF_RE = re.compile(r'^\s*(?:glabel|dlabel|jlabel)\s+([A-Za-z_.$][\w.$]*)', re.M)


def asm_refs(ps):
    """Symbols the given assembly pieces refer to as data, without the ones
    they define themselves."""
    names, defs = set(), set()
    for p in ps:
        if p['type'] != 'bin' and os.path.exists(p['src']):
            text = open(p['src'], encoding='utf-8', errors='replace').read()
            names.update(ASM_REF_RE.findall(text))
            defs.update(ASM_DEF_RE.findall(text))
    return names - defs


def write_if_changed(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    if not os.path.exists(path) or open(path, newline='').read() != text:
        with open(path, 'w', newline='\n') as f:
            f.write(text)


def write_aliases(t, out):
    """PROVIDE() both ways between assembler-safe names and the real C++ names."""
    files = [f'config/symbol_addrs_{t}.names.tsv']
    if t != 'main':
        files.append('config/symbol_addrs_main.names.tsv')
    pairs = [l.rstrip('\n').split('\t') for f in files for l in open(f)]
    count = {}
    for safe, real in pairs:
        count[real] = count.get(real, 0) + 1
    lines = []
    for safe, real in pairs:
        if count[real] != 1 or real.startswith('@') or real.startswith('.') or '"' in real:
            continue
        lines.append(f'PROVIDE("{real}" = {safe});\nPROVIDE({safe} = "{real}");\n')
    # linker symbols the split names differently (config/link_symbols.txt)
    for line in open('config/link_symbols.txt'):
        m = re.match(r'^(\S+)\s*=\s*(0x[0-9A-Fa-f]+);', line)
        if m:
            lines.append(f'PROVIDE({m.group(1)} = {m.group(2)});\n')
    with open(out, 'w', newline='\n') as f:
        f.writelines(lines)


def write_link_script(t, linked, out, asm_funcs=None):
    """Copy splat's linker script, pointing linked units at their compiled objects.

    A compiled object ends where its last data ends, without the padding the
    original object had before the next one (alignment of the next object,
    e.g. a 64-byte-aligned buffer). So the first assembly piece after a
    compiled object is placed at its original address explicitly. If the
    compiled object is too long, ld stops with "cannot move location counter
    backwards".
    """
    repl, drop, vram, lead = {}, set(), {}, {}
    for p in pieces(t):
        if 'sec' not in p:
            if p['type'] == 'textbin':
                # An overlay's MWo3 header starts its output section.
                vram[f'{p["obj"]}(.text);'] = p['vram']
            continue
        vram[f'{p["obj"]}({p["sec"]});'] = p['vram']
        if p['unit'] in linked:
            u = p['unit']
            if p['type'] == 'asm' and p['mwsec'] == '.text' and u in (asm_funcs or {}):
                # Compiled functions and INCLUDE_ASM functions, in the original order.
                real = real_names(t)
                parts = []
                for f in unit_functions(t, u):
                    if f in asm_funcs[u]:
                        parts.append(f'build/asm/nonmatchings/{u}/{f}.s.o(.text);')
                    else:
                        sec = re.sub(r'[^A-Za-z0-9_.$]', '_', real.get(f, f))  # as tools/mwfix.py names it
                        parts.append(f'build/{t}/link/{u}.o(.text.{sec});')
                repl[f'{p["obj"]}({p["sec"]});'] = parts
            else:
                repl[f'{p["obj"]}({p["sec"]});'] = [f'build/{t}/link/{u}.o({p["mwsec"]});']
            if p['type'] == 'asm' and p['mwsec'] == '.text':
                # An overlay's first file starts with the `_<target>_text_start`
                # label and padding: its code begins at its first real function.
                funcs = [f for f in unit_functions(t, u) if not f.startswith(f'_{t}_')]
                if funcs and funcs[0] != unit_functions(t, u)[0]:
                    lead[f'{p["obj"]}({p["sec"]});'] = func_address(t, funcs[0])
            drop.add(p['obj'])
    vend = {}   # original end of each piece, padding included
    for p in pieces(t):
        if 'sec' in p:
            vend[f'{p["obj"]}({p["sec"]});'] = p['vram'] + p['size']
    lines = []
    after_compiled = None   # original end of the compiled piece just placed
    base = None  # start of the current output section: `.` inside it is an offset
    for line in open(f'build/{t}.ld'):
        key = line.strip()
        indent = line[:len(line) - len(line.lstrip())]
        if re.match(r'^\.\S+\s.*:', key) and not key.startswith('. '):
            base, after_compiled = None, None  # new output section
        if base is None and (key in vram or key in repl):
            base = vram[key]  # first real piece = the section's original start
        if key in vram and after_compiled is not None and (key in repl or key.split('(', 1)[0] not in drop):
            # any piece after a compiled one, compiled or not, at its original address
            lines.append(f'{indent}. = 0x{vram[key] - base:X}; /* 0x{vram[key]:X}: after a compiled object */\n')
            after_compiled = None
        elif after_compiled is not None and (key == '}' or re.match(r'^\w+_END = \.;$', key)):
            # the run of pieces ends with a compiled one: keep its trailing padding
            lines.append(f'{indent}. = 0x{after_compiled - base:X}; /* 0x{after_compiled:X}: end of a compiled object */\n')
            after_compiled = None
        if key in repl:
            line = ''.join(f'{indent}{r}\n' for r in repl[key])
            if key in lead:
                line = f'{indent}. = 0x{lead[key] - base:X}; /* 0x{lead[key]:X}: first function */\n' + line
            after_compiled = vend[key]
        elif key.split('(', 1)[0] in drop:
            continue  # splat lists every object once per section; the asm piece is gone
        lines.append(line)
    with open(out, 'w', newline='\n') as f:
        f.writelines(lines)


INCLUDE_ASM_RE = re.compile(r'^\s*INCLUDE_ASM\("asm/nonmatchings/(.+)/([^/"]+)\.s"\)', re.M)


def include_asm_funcs(src, unit):
    """Functions a source file keeps as assembly (INCLUDE_ASM lines), in file order."""
    out = []
    for path, func in INCLUDE_ASM_RE.findall(open(src, encoding='utf-8').read()):
        if path != unit:
            sys.exit(f'{src}: INCLUDE_ASM path asm/nonmatchings/{path}/ should be asm/nonmatchings/{unit}/')
        out.append(func)
    return out


GRAFT_RE = re.compile(r'^#else\n\s*INCLUDE_ASM\("asm/nonmatchings/.+/([^/"]+)\.s"\)', re.M)


def grafted_funcs(src):
    """INCLUDE_ASM functions with a C attempt (the `#else` of `#ifdef NON_MATCHING`).
    Their original code is grafted into the object compiled with the attempt
    (tools/graft.py), so the literals and jump tables they own come from it."""
    return GRAFT_RE.findall(open(src, encoding='utf-8').read())


def unit_functions(t, unit):
    """Function labels of a file's split assembly, in address order."""
    path = f'asm/{t}/{unit}.s'
    if not os.path.exists(path):
        return []
    return [l.split()[1] for l in open(path, encoding='utf-8') if l.startswith('glabel ')]


def func_address(t, label):
    with open(f'config/symbol_addrs_{t}.txt') as f:
        for line in f:
            m = re.match(r'\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+);', line)
            if m and m.group(1) == label:
                return int(m.group(2), 16)
    sys.exit(f'no address for {label} in config/symbol_addrs_{t}.txt')


def real_names(t):
    """{assembler-safe name: real name} for target t (and main, for overlays)."""
    real = {}
    for tt in ([t] if t == 'main' else [t, 'main']):
        with open(f'config/symbol_addrs_{tt}.names.tsv') as f:
            for line in f:
                a, b = line.rstrip('\n').split('\t')
                real.setdefault(a, b)
    return real


def symbol_table(t):
    """{address: real name} of target t's symbol_addrs (names unsanitized)."""
    real = {}
    with open(f'config/symbol_addrs_{t}.names.tsv') as f:
        for line in f:
            a, b = line.rstrip('\n').split('\t')
            real[a] = b
    out = {}
    with open(f'config/symbol_addrs_{t}.txt') as f:
        for line in f:
            m = re.match(r'\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+);', line)
            if m:
                out.setdefault(int(m.group(2), 16), []).append(real.get(m.group(1), m.group(1)))
    return out


def write_abs_syms(path, t, unit, all_pieces):
    """List the symbols of `unit`'s pieces in other targets (an overlay file's
    .sdata sits in main) with their addresses, for mwfix --abs-syms. Returns
    False when there are none."""
    lines = []
    for t2, ps in all_pieces.items():
        if t2 == t:
            continue
        ranges = [(p['vram'], p['vram'] + p['size']) for p in ps if p['unit'] == unit and 'sec' in p]
        if not ranges:
            continue
        for a, names in sorted(symbol_table(t2).items()):
            if any(lo <= a < hi for lo, hi in ranges):
                lines += [f'{n} 0x{a:08X}\n' for n in names]
    if not lines:
        return False
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', newline='\n') as f:
        f.writelines(lines)
    return True


def write_ninja(out, units):
    # The compiler writes no dependency files, so every compiled file depends
    # on every header: a header edit rebuilds all C++ objects.
    headers = ' '.join(sorted(h.replace('\\', '/') for h in glob.glob('include/**/*.h', recursive=True)))
    w = []
    w.append('ninja_required_version = 1.10\n')
    w.append(f'cross = {CROSS}\n')
    w.append(f'asflags = {AS_FLAGS}\n')
    w.append(f'wibo = {WIBO}\nmwcc = {MWCC}\nmwccflags = {MWCC_FLAGS}\n')
    w.append('warmup = tools/mwcc_warmup.cpp\n\n')
    # GAS forces 16-byte alignment on MIPS .text/.data/.bss, but the original
    # objects are packed tighter: give each piece the alignment of its address.
    w.append('rule as\n  command = ${cross}as $asflags -o $out $in && ${cross}objcopy $realign $out\n'
             '  description = AS $in\n\n')
    w.append('rule bin\n  command = printf \'.section .data\\n.incbin "%s"\\n\' $in | '
             '${cross}as $asflags -o $out - && ${cross}objcopy $realign $out\n  description = BIN $in\n\n')
    # mwfix retypes MWCC's vendor debug sections so binutils accepts the object;
    # the untouched compiler output is kept next to it as .raw.o.
    # tools/mwcc_warmup.cpp is compiled first in the same run, as the game's
    # files were compiled many per run (see that file); its object is dropped.
    # A unit marked nowarmup in config/units.txt is compiled without it: the
    # game compiled it before any double arithmetic in its compiler run.
    # The environment is fixed (env -i): its size moves wibo's heap in 32 KB
    # steps, and the heap layout decides some float argument orders (the
    # knobs in the enemy files; compiler decomp, answers round 6).
    w.append('rule mwcc\n  command = d=$raw.dir && rm -rf $$d && mkdir -p $$d && '
             'env -i MWCIncludes=include $wibo $mwcc $mwccflags $opt -o $$d $warmup $in'
             ' && n=$$(basename $in) && mv $$d/$${n%.*}.o $raw && rm -rf $$d'
             ' && python3 tools/mwfix.py $raw $out\n  description = MWCC $in\n\n')
    # objdiff target: all pieces of one original file in one object, with MWCC's
    # section names and the real (unsanitized) symbol names.
    w.append('rule globalize\n  command = python3 tools/mwfix.py --globalize-funcs $extern $in $out\n'
             '  description = GLOBALIZE $out\n\n')
    # INCLUDE_ASM: one function copied out of its file's split assembly.
    w.append('rule asmfunc\n  command = python3 tools/extract_func.py $unitasm $func $out\n'
             '  description = ASMFUNC $out\n\n')
    w.append('rule graft\n  command = python3 tools/graft.py $in $out $funcs --data $data\n'
             '  description = GRAFT $out\n\n')
    w.append('rule asfunc\n  command = ${cross}as $asflags -o $out $in && ${cross}objcopy $realign $out'
             ' && python3 tools/unsanitize.py $out $names\n  description = AS $in\n\n')
    w.append('rule rensec\n  command = ${cross}objcopy $rename $in $out\n  description = RENSEC $out\n\n')
    w.append('rule target\n  command = ${cross}ld -EL -r -o $out $in && python3 tools/unsanitize.py $out $names\n'
             '  description = TARGET $out\n\n')
    w.append('rule ld\n  command = ${cross}ld -EL -T $ldscript $ldextra -Map $map --no-check-sections -o $out\n'
             '  description = LD $out\n\n')
    w.append('rule objcopy\n  command = ${cross}objcopy -O binary $in $out\n  description = OBJCOPY $out\n\n')
    w.append('rule check\n  command = cmp $in $expected && echo "$name: OK (matches $expected)" > $out '
             '|| (echo "$name: MISMATCH vs $expected" && exit 1)\n  description = CHECK $name\n\n')

    checks, od_units, od_objs = [], [], []
    all_pieces = {t: pieces(t) for t in TARGETS}
    for t, (cfg, expected) in TARGETS.items():
        ps = all_pieces[t]
        asm_funcs = {}   # unit -> [functions kept as assembly]
        objs = []
        by_unit = {}
        for p in ps:
            sec = p.get('sec', '.data' if p['type'] == 'bin' else '.text')
            # The piece's own section gets the alignment of its original address;
            # the empty sections GAS adds to every file must not align anything.
            realign = ' '.join(f'--set-section-alignment {s}={align_of(p["vram"]) if s == sec else 1}'
                               for s in ('.text', '.data', '.rodata', '.sdata', '.sbss', '.bss'))
            rule = 'bin' if p['type'] == 'bin' else 'as'
            w.append(f'build {p["obj"]}: {rule} {p["src"]}\n  realign = {realign}\n')
            objs.append(p['obj'])
            if p['unit']:
                by_unit.setdefault(p['unit'], []).append(p)

        # Sanitized -> real names, so objdiff can pair our symbols with the compiler's.
        names = f'config/symbol_addrs_{t}.names.tsv'
        if t != 'main':
            names += ' config/symbol_addrs_main.names.tsv'

        # Names the assembly of files not yet linked refers to, for the statics
        # of fully compiled files (see --globalize-names).
        refs = f'build/{t}.asmrefs.txt'
        write_if_changed(refs, ''.join(f'{n}\n' for n in sorted(asm_refs(
            [p for p in ps if units.get((t, p['unit']), ('diff',))[0] != 'link']))))

        linked = set()
        for unit, ups in by_unit.items():
            parts = []
            for p in ups:
                if p['mwsec'] != p['sec']:
                    o = f'build/{t}/parts/{p["name"]}.o'
                    w.append(f'build {o}: rensec {p["obj"]}\n  rename = --rename-section {p["sec"]}={p["mwsec"]}\n')
                    parts.append(o)
                else:
                    parts.append(p['obj'])
            tgt = f'build/{t}/target/{unit}.o'
            w.append(f'build {tgt}: target {" ".join(parts)} | {names} tools/unsanitize.py\n  names = {names}\n')
            od_objs.append(tgt)
            od = {'name': f'{t}/{unit}', 'target_path': tgt, 'metadata': {}}
            src = find_source(unit)
            status, opt = units.get((t, unit), ('diff', DEFAULT_OPT))
            warm = ''
            if 'nowarmup' in opt.split():
                opt = ' '.join(o for o in opt.split() if o != 'nowarmup')
                warm = '  warmup =\n'
            if src:
                base = f'build/{t}/src/{unit}.o'
                raw = base[:-2] + '.raw.o'
                incl = include_asm_funcs(src, unit)
                # With INCLUDE_ASM functions, objdiff's copy is built with their C
                # attempts (NON_MATCHING) and the linked copy without them.
                bopt = opt + (' -DNON_MATCHING' if incl else '')
                w.append(f'build {base} | {raw}: mwcc {src} | tools/mwfix.py tools/mwcc_warmup.cpp {headers}\n  opt = {bopt}\n  raw = {raw}\n' + warm)
                od['base_path'] = base
                od_objs.append(base)
                od['metadata']['source_path'] = src
                if status == 'link':
                    linked.add(unit)
                    # Linked, but complete only without INCLUDE_ASM functions.
                    od['metadata']['complete'] = not incl
                    # The Metrowerks linker let other files call a file's static
                    # functions (e.g. inlined wrappers calling sysmem.cpp's static
                    # _ccMalloc); GNU ld does not, so the copy used for linking has
                    # its local functions made global.
                    lnk = f'build/{t}/link/{unit}.o'
                    # Data the unit doesn't own in this target (an overlay's
                    # vtables are in main) comes from the owning target.
                    owned = {p['mwsec'] for p in ups}
                    ext = ' '.join(f'--extern-section {x}' for x in sorted(DATA_SECTIONS - owned))
                    # File-local data held by another target keeps its address.
                    absf = f'build/{t}/link/{unit}.abs'
                    deps = 'tools/mwfix.py'
                    if write_abs_syms(absf, t, unit, all_pieces):
                        ext += f' --abs-syms {absf}'
                        deps += f' {absf}'
                    src_obj = base
                    if incl:
                        grafts = grafted_funcs(src)
                        names_tsv = f'config/symbol_addrs_{t}.names.tsv' + \
                            ('' if t == 'main' else ' config/symbol_addrs_main.names.tsv')
                        for func in incl:
                            fs = f'asm/nonmatchings/{unit}/{func}.s'
                            fo = f'build/{fs}.o'
                            al = align_of(func_address(t, func))
                            w.append(f'build {fs}: asmfunc asm/{t}/{unit}.s | tools/extract_func.py\n'
                                     f'  unitasm = asm/{t}/{unit}.s\n  func = {func}\n')
                            w.append(f'build {fo}: asfunc {fs} | {names_tsv} tools/unsanitize.py\n'
                                     f'  realign = --set-section-alignment .text={al}\n  names = {names_tsv}\n')
                            if func not in grafts:
                                asm_funcs.setdefault(unit, []).append(func)
                        if grafts:
                            # The object with the C attempts, their code replaced by
                            # the original's: their literals and jump tables stay.
                            src_obj = f'build/{t}/graft/{unit}.o'
                            data = sorted(glob.glob(f'asm/{t}/data/{unit}.*.s'))
                            fs = [(f, f'asm/nonmatchings/{unit}/{f}.s', f'build/asm/nonmatchings/{unit}/{f}.s.o')
                                  for f in grafts]
                            fargs = ' '.join(f'--func {f} {a} {o}' for f, a, o in fs)
                            fdeps = ' '.join(f'{a} {o}' for f, a, o in fs)
                            w.append(f'build {src_obj}: graft {base} | tools/graft.py {fdeps} {" ".join(data)}\n'
                                     f'  funcs = {fargs}\n  data = {" ".join(data)}\n')
                        else:
                            src_obj = f'build/{t}/match/{unit}.o'
                            mraw = src_obj[:-2] + '.raw.o'
                            w.append(f'build {src_obj} | {mraw}: mwcc {src} | tools/mwfix.py tools/mwcc_warmup.cpp {headers}\n'
                                     f'  opt = {opt}\n  raw = {mraw}\n' + warm)
                    # Each function gets its own .text section, placed in the
                    # original order. Anything else (inline functions the game
                    # kept from another file, as "multiple definitions OK") is
                    # discarded, as the original linker did, with the strings
                    # only they use (vector::at's message in a second file).
                    real = real_names(t)
                    keepf = f'build/{t}/keep/{unit}.txt'
                    write_if_changed(keepf, ''.join(f'{real.get(f, f)}\n' for f in unit_functions(t, unit)))
                    ext += f' --name-text-sections --keep-funcs {keepf}'
                    deps += f' {keepf}'
                    if incl:
                        ext += ' --globalize-data'
                    else:
                        # Only the statics that other files' assembly refers to
                        # (enemytbl and seWavTbl point at each enemy's WpInfo).
                        ext += f' --globalize-names {refs}'
                    if t != 'main':
                        # An overlay file's static data keeps its local name when
                        # main has a global of the same name (each DESKTOP file's
                        # static InfoMsg and main's InfoMsg).
                        ext += ' --keep-local-names config/symbol_addrs_main.txt'
                    asm_funcs.setdefault(unit, [])
                    gdeps = deps if incl else f'{deps} {refs}'
                    w.append(f'build {lnk}: globalize {src_obj} | {gdeps}\n  extern = {ext}\n')
            od_units.append(od)
        missing = {u for (tt, u), (s, _) in units.items() if tt == t and s == 'link'} - linked
        if missing:
            sys.exit(f'config/units.txt links {t}:{sorted(missing)} but no source file exists')

        ld = f'build/{t}.link.ld'
        write_link_script(t, linked, ld, asm_funcs)
        aliases = f'build/{t}.aliases.ld'
        write_aliases(t, aliases)
        extra = [f'build/undefined_syms_auto_{t}.txt', f'build/undefined_funcs_auto_{t}.txt', aliases]
        link_objs = [p['obj'] for p in ps if p['unit'] not in linked or 'sec' not in p] + \
                    [f'build/{t}/link/{u}.o' for u in sorted(linked)]
        link_objs += [f'build/asm/nonmatchings/{u}/{f}.s.o' for u, fs in sorted(asm_funcs.items()) for f in fs]
        elf, binf = f'build/{t}.elf', f'build/{t}.bin'
        w.append(f'build {elf} | build/{t}.map: ld {ld} {" ".join(extra)} | {" ".join(link_objs)}\n')
        w.append(f'  ldscript = {ld}\n  ldextra = {" ".join("-T " + e for e in extra)}\n  map = build/{t}.map\n')
        w.append(f'build {binf}: objcopy {elf}\n')
        ok = f'build/{t}.ok'
        w.append(f'build {ok}: check {binf} | {expected}\n  expected = {expected}\n  name = {t}\n\n')
        checks.append(ok)
    w.append(f'build check: phony {" ".join(checks)}\n')
    # `ninja objdiff` builds every unit's target/base object; `ninja report`
    # writes objdiff's progress report.
    w.append(f'build objdiff: phony {" ".join(od_objs)}\n')
    w.append('rule report\n  command = tools/bin/objdiff-cli report generate -o $out\n  description = REPORT\n')
    w.append('build build/report.json: report | objdiff objdiff.json\n')
    w.append('build report: phony build/report.json\n')
    w.append('default check\n')
    with open(out, 'w', newline='\n') as f:
        f.writelines(w)

    objdiff = {
        '$schema': 'https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json',
        'custom_make': 'wsl',
        'custom_args': ['-e', '.venv/bin/ninja'],
        'build_target': True,
        'build_base': True,
        'watch_patterns': ['*.cpp', '*.c', '*.h', '*.hpp'],
        'units': od_units,
    }
    with open('objdiff.json', 'w', newline='\n') as f:
        json.dump(objdiff, f, indent=2)
        f.write('\n')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--split', action='store_true', help='run splat before generating')
    args = ap.parse_args()
    os.chdir(ROOT)
    for t, (cfg, expected) in TARGETS.items():
        if not os.path.exists(expected):
            sys.exit(f'missing {expected}: run tools/extract.py <iso> orig first')
        if args.split or not os.path.isdir(f'asm/{t}') or not os.path.exists(f'build/{t}.ld'):
            run_splat(cfg)
    if args.split or not os.path.exists('docs/dwarf/types.h'):
        # Reference declarations from the game's debug info (not committed).
        subprocess.check_call([sys.executable, 'tools/dwarfdump.py', 'orig/SLUS_202.67', '--out', 'docs/dwarf'])
    write_ninja('build.ninja', load_units())
    print('wrote build.ninja and objdiff.json')


if __name__ == '__main__':
    main()
