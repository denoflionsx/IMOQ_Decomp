#!/usr/bin/env python3
"""Make a Metrowerks PS2 object loadable by GNU binutils.

MWCC types its DWARF 1 sections (.debug, .line) as SHT_MIPS_DEBUG and its
.mwcats section with a vendor type. BFD's MIPS backend rejects both, so the
whole object is treated as generic ELF and cannot be linked. Retype them as
SHT_PROGBITS (the linker script discards them).

MWCC also marks its objects EABI64, while the assembled pieces are O64 (same
64-bit registers, o32 register names; see configure.py). ld refuses to mix
the two, so the ABI field is set to O64. Code and relocations are untouched.

With --globalize-funcs (used for objects linked into the game), every
file-local function is also made global. The game's own linker let other
files call a file's static functions (inlined wrappers in other files call
sysmem.cpp's static _ccMalloc); GNU ld only resolves globals.

With --extern-section NAME (repeatable, also for linked objects), the section
is removed and every symbol defined in it becomes an undefined global, so the
link takes it from elsewhere. An overlay file's vtables live in main's data
(source/gimmick.vt), not in the overlay, so the overlay's copy must go.

With --abs-syms FILE (lines "name address"), those symbols of the removed
sections are made absolute at the given address instead. That covers file-local
data another target holds: every DESKTOP file has its own static STR_NAME in
main's .sdata, so the name alone can't be resolved.

With --name-text-sections, each function's .text section (MWCC gives every
function its own) is renamed .text.<function>, so the link script can put
compiled functions and INCLUDE_ASM functions in their original order.

Usage: mwfix.py [--globalize-funcs] [--globalize-data] [--globalize-names FILE] [--keep-local-names FILE]
                [--extern-section NAME ...] [--abs-syms FILE]
                [--name-text-sections [--keep-funcs FILE]] <in.o> <out.o>
"""
import os, re, struct, subprocess, sys, tempfile

SHT_PROGBITS = 1
SHT_MIPS_DEBUG = 0x70000005
SHT_MWCATS = 0xCA2A82C2
EF_MIPS_ABI = 0x0000F000
E_MIPS_ABI_O64 = 0x00002000
STT_FUNC = 2
STT_OBJECT = 1
STB_LOCAL = 0
STB_WEAK = 2
STB_LOPROC = 13


def fix(d):
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum = struct.unpack_from('<HH', d, 0x2e)
    for i in range(shnum):
        off = shoff + i * shentsize + 4
        typ, = struct.unpack_from('<I', d, off)
        if typ in (SHT_MIPS_DEBUG, SHT_MWCATS):
            struct.pack_into('<I', d, off, SHT_PROGBITS)
    flags, = struct.unpack_from('<I', d, 0x24)
    struct.pack_into('<I', d, 0x24, (flags & ~EF_MIPS_ABI) | E_MIPS_ABI_O64)
    # Inline functions and vtables MWCC emits in every file that needs them
    # have binding 13 (STB_LOPROC, "multiple definitions OK"). GNU ld doesn't
    # resolve references to it; STB_WEAK means the same to it.
    sh = [struct.unpack_from('<10I', d, shoff + i * shentsize) for i in range(shnum)]
    for s in sh:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        for j in range(s[5] // 16):
            off = s[4] + j * 16 + 12
            info = d[off]
            if info >> 4 == STB_LOPROC:
                d[off] = (STB_WEAK << 4) | (info & 0xf)
    # In the game every string literal under 8 bytes is 8-byte aligned; this
    # compiler build gives them 4 (the largest power of two up to the size).
    # A literal is a .rodata section of its own holding an "@N" symbol.
    names = sh[struct.unpack_from('<H', d, 0x32)[0]]
    literal_secs = set()
    for s in sh:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        strtab = sh[s[6]]
        for j in range(s[5] // 16):
            no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, s[4] + j * 16)
            if d[strtab[4] + no:strtab[4] + no + 1] == b'@':
                literal_secs.add(shndx)
    for i in sorted(literal_secs):
        if i == 0 or i >= shnum:
            continue
        s = sh[i]
        name = d[names[4] + s[0]:d.index(b'\0', names[4] + s[0])]
        if name == b'.rodata' and s[5] < 8 and s[8] < 8:
            struct.pack_into('<I', d, shoff + i * shentsize + 32, 8)  # sh_addralign


def local_functions(d, data=False, keep=(), only=None):
    """Names of defined STB_LOCAL STT_FUNC symbols (and, with data, the
    file's static data objects other than compiler literals; with only, just
    those named in it)."""
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum = struct.unpack_from('<HH', d, 0x2e)
    sh = [struct.unpack_from('<10I', d, shoff + i * shentsize) for i in range(shnum)]
    names = []
    for s in sh:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        strtab = sh[s[6]]
        for j in range(s[5] // 16):
            no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, s[4] + j * 16)
            if info >> 4 != STB_LOCAL or shndx == 0:
                continue
            kind = info & 0xf
            name = d[strtab[4] + no:d.index(b'\0', strtab[4] + no)].decode('latin1')
            if kind == STT_FUNC or (data and kind == STT_OBJECT and name and name[0] != '@' and name not in keep
                                             and (only is None or name in only)):
                names.append(name)
    return names


SHN_ABS = 0xFFF1


def extern_sections(d, names, abs_syms):
    """Make symbols defined in the named sections undefined globals, or
    absolute at the address abs_syms gives for their name.

    Returns the names of the sections that exist (to be removed).
    """
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2e)
    sh = [struct.unpack_from('<10I', d, shoff + i * shentsize) for i in range(shnum)]
    strs = sh[shstrndx][4]
    secname = [d[strs + s[0]:d.index(b'\0', strs + s[0])].decode('latin1') for s in sh]
    targets = {i for i, n in enumerate(secname) if n in names}
    abs_syms = dict(abs_syms)
    # Function-local statics are named `name$N`, N a counter of the whole
    # compile, so ours differ from the game's (u$144 here, u$983 there). Pair
    # the ones with no exact match by base name, in address order.
    ours = {}
    for s in sh:
        if s[1] != 2:
            continue
        strtab = sh[s[6]][4]
        for j in range(s[5] // 16):
            no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, s[4] + j * 16)
            name = d[strtab + no:d.index(b'\0', strtab + no)].decode('latin1')
            if shndx in targets and '$' in name and name not in abs_syms:
                ours.setdefault(name.split('$')[0], []).append((shndx, val, name))
    theirs = {}
    for n, a in abs_syms.items():
        if '$' in n:
            theirs.setdefault(n.split('$')[0], []).append(a)
    for base, syms in ours.items():
        addrs = sorted(theirs.get(base, []))
        if len(addrs) == len(syms):
            for (_, _, name), a in zip(sorted(syms), addrs):
                abs_syms[name] = a
    # Compiler literals (`@N`, e.g. a local array's initializer in .sdata) are
    # numbered the same way. Pair the unmatched ones in address order when the
    # counts agree.
    our_lits = []
    for s in sh:
        if s[1] != 2:
            continue
        strtab = sh[s[6]][4]
        for j in range(s[5] // 16):
            no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, s[4] + j * 16)
            name = d[strtab + no:d.index(b'\0', strtab + no)].decode('latin1')
            if shndx in targets and name.startswith('@') and name not in abs_syms:
                our_lits.append((shndx, val, name))
    our_names = {n for _, _, n in our_lits}
    their_lits = sorted(a for n, a in abs_syms.items() if n.startswith('@') and n not in our_names)
    if our_lits and len(our_lits) == len(their_lits):
        for (_, _, name), a in zip(sorted(our_lits), their_lits):
            abs_syms[name] = a
    missing = []
    for s in sh:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        strtab = sh[s[6]][4]
        for j in range(s[5] // 16):
            off = s[4] + j * 16
            no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, off)
            if shndx not in targets or info & 0xf == 3:  # keep STT_SECTION symbols
                continue
            name = d[strtab + no:d.index(b'\0', strtab + no)].decode('latin1')
            if name in abs_syms:
                # keep binding and type; only the location changes
                struct.pack_into('<IIBBH', d, off + 4, abs_syms[name], size, info, other, SHN_ABS)
            elif info >> 4 == 0:
                missing.append(name)  # a local with nowhere to go
            else:
                struct.pack_into('<IIBBH', d, off + 4, 0, 0, (1 << 4) | 0, other, 0)
    if missing:
        sys.exit(f'mwfix: no address for file-local {missing} (from removed sections)')
    return sorted({secname[i] for i in targets})


def dropped_rodata(d, keep):
    """Indexes of the .rodata sections that only functions not in keep refer
    to (an inline function the game kept from another file, and its strings)."""
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2e)
    sh = [struct.unpack_from('<10I', d, shoff + i * shentsize) for i in range(shnum)]
    strs = sh[shstrndx][4]
    secname = [d[strs + s[0]:d.index(b'\0', strs + s[0])].decode('latin1') for s in sh]
    symsec, func_at, symtab = {}, {}, None
    for i, s in enumerate(sh):
        if s[1] != 2:  # SHT_SYMTAB
            continue
        symtab = i
        strtab = sh[s[6]][4]
        for j in range(s[5] // 16):
            no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, s[4] + j * 16)
            symsec[j] = shndx
            if info & 0xf == STT_FUNC and val == 0 and shndx < shnum:
                func_at[shndx] = d[strtab + no:d.index(b'\0', strtab + no)].decode('latin1')
    users = {}  # rodata section -> functions whose code refers to it
    for s in sh:
        if s[1] != 9 or s[6] != symtab or secname[s[7]] != '.text':  # SHT_REL of code
            continue
        for k in range(s[5] // 8):
            off, info = struct.unpack_from('<II', d, s[4] + k * 8)
            target = symsec.get(info >> 8)
            if target is not None and target < shnum and secname[target] == '.rodata':
                users.setdefault(target, set()).add(func_at.get(s[7]))
    return {r for r, fs in users.items() if fs and all(f is not None and f not in keep for f in fs)}


def name_text_sections(d, keep=None):
    """Rename every .text section (and its .rel section) after the function
    that starts it. Appends a new section-name table to the file.

    With keep (the functions the game has in this file), a .rodata section
    that only other functions refer to is renamed .rodata.dropped, so the
    link script discards it with them."""
    drop = dropped_rodata(d, keep) if keep is not None else set()
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2e)
    sh = [list(struct.unpack_from('<10I', d, shoff + i * shentsize)) for i in range(shnum)]
    strs = sh[shstrndx][4]
    secname = [d[strs + s[0]:d.index(b'\0', strs + s[0])].decode('latin1') for s in sh]
    func_at = {}
    for s in sh:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        strtab = sh[s[6]][4]
        for j in range(s[5] // 16):
            no, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, s[4] + j * 16)
            if info & 0xf == STT_FUNC and val == 0 and shndx < shnum:
                func_at[shndx] = d[strtab + no:d.index(b'\0', strtab + no)].decode('latin1')
    new = {}
    for i, n in enumerate(secname):
        if n == '.text' and i in func_at:
            # Template names (`<`, `,`) are not valid in a link script.
            new[i] = '.text.' + re.sub(r'[^A-Za-z0-9_.$]', '_', func_at[i])
        elif i in drop:
            new[i] = '.rodata.dropped'
    for i, s in enumerate(sh):
        if s[1] == 9 and s[7] in new:  # SHT_REL for a renamed section
            new[i] = '.rel' + new[s[7]]
    table = bytearray(b'\0')
    for i, s in enumerate(sh):
        name = new.get(i, secname[i])
        s[0] = len(table)
        table += name.encode('latin1') + b'\0'
    sh[shstrndx][4], sh[shstrndx][5] = len(d), len(table)
    d += table
    for i, s in enumerate(sh):
        struct.pack_into('<10I', d, shoff + i * shentsize, *s)


def main():
    args = sys.argv[1:]
    name_text = '--name-text-sections' in args
    args = [a for a in args if a != '--name-text-sections']
    # With --keep-funcs FILE (one function name per line, the game's functions
    # in this file), strings only the other functions use are dropped too.
    keep_funcs = None
    if '--keep-funcs' in args:
        i = args.index('--keep-funcs')
        keep_funcs = {l.strip() for l in open(args[i + 1]) if l.strip()}
        del args[i:i + 2]
    globalize = '--globalize-funcs' in args
    args = [a for a in args if a != '--globalize-funcs']
    # With --globalize-data, file-static data is made global too, so that
    # INCLUDE_ASM functions (separate objects) can reach the file's tables.
    gdata = '--globalize-data' in args
    args = [a for a in args if a != '--globalize-data']
    # With --keep-local-names FILE (a symbol_addrs file), static data named like
    # one of its symbols stays local, so it can't clash with that global.
    keep = set()
    if '--keep-local-names' in args:
        i = args.index('--keep-local-names')
        keep = {l.split('=', 1)[0].strip() for l in open(args[i + 1]) if '=' in l}
        del args[i:i + 2]
    # With --globalize-names FILE, only the static data named in FILE is made
    # global (what other files' assembly refers to).
    only = None
    if '--globalize-names' in args:
        i = args.index('--globalize-names')
        only = {l.strip() for l in open(args[i + 1]) if l.strip()}
        gdata = True
        del args[i:i + 2]
    externs = []
    while '--extern-section' in args:
        i = args.index('--extern-section')
        externs.append(args[i + 1])
        del args[i:i + 2]
    abs_syms = {}
    if '--abs-syms' in args:
        i = args.index('--abs-syms')
        for line in open(args[i + 1]):
            if line.strip():
                n, a = line.split()
                abs_syms[n] = int(a, 0)
        del args[i:i + 2]
    src, dst = args
    d = bytearray(open(src, 'rb').read())
    assert d[:4] == b'\x7fELF' and d[4] == 1 and d[5] == 1, 'expected a 32-bit little-endian ELF'
    fix(d)
    gone = extern_sections(d, externs, abs_syms) if externs else []
    if name_text:
        name_text_sections(d, keep_funcs)
    open(dst, 'wb').write(d)
    if gone:
        cmd = ['mips-linux-gnu-objcopy']
        for n in gone:
            cmd += ['--remove-section', n, '--remove-section', '.rel' + n]
        subprocess.check_call(cmd + [dst])
    if globalize:
        names = local_functions(d, gdata, keep, only)
        if names:
            with tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False) as f:
                f.write('\n'.join(names) + '\n')
            try:
                subprocess.check_call(['mips-linux-gnu-objcopy', f'--globalize-symbols={f.name}', dst])
            finally:
                os.unlink(f.name)


if __name__ == '__main__':
    main()
