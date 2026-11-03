#!/usr/bin/env python3
"""Turn the DWARF 1.1 debug info of SLUS_202.67 into C++ declarations.

For every original source file it writes docs/dwarf/<unit>.h with
  * the classes, structs and enums the file uses (members, offsets, sizes,
    bitfields, base classes, member function declarations),
  * the globals and statics it defines or references, with addresses,
  * every function it defines: signature, address, parameters and local
    variables with their register or stack slot.
It also writes docs/dwarf/types.h with every named type once.

These are dumps for reference, not headers to compile as-is.

Usage: dwarfdump.py <elf> [--out docs/dwarf] [--unit system/sysmem]
"""
import argparse, os, struct, sys
from collections import defaultdict
sys.path.insert(0, os.path.dirname(__file__))
import dwarf1
import filemap

# ---- DWARF 1.1 constants ----------------------------------------------------
TAG = {0x01: 'array_type', 0x02: 'class_type', 0x03: 'entry_point', 0x04: 'enumeration_type',
       0x05: 'formal_parameter', 0x06: 'global_subroutine', 0x07: 'global_variable',
       0x0a: 'label', 0x0b: 'lexical_block', 0x0c: 'local_variable', 0x0d: 'member',
       0x0f: 'pointer_type', 0x10: 'reference_type', 0x11: 'compile_unit',
       0x13: 'structure_type', 0x14: 'subroutine', 0x15: 'subroutine_type', 0x16: 'typedef',
       0x17: 'union_type', 0x18: 'unspecified_parameters', 0x1c: 'inheritance',
       0x1d: 'inlined_subroutine', 0x1f: 'ptr_to_member_type'}
AT_sibling, AT_location, AT_name = 0x0012, 0x0023, 0x0038
AT_fund_type, AT_mod_fund_type, AT_user_def_type, AT_mod_u_d_type = 0x0055, 0x0063, 0x0072, 0x0083
AT_subscr_data, AT_byte_size, AT_bit_offset, AT_bit_size = 0x00a3, 0x00b6, 0x00c5, 0x00d6
AT_element_list, AT_low_pc, AT_high_pc, AT_member = 0x00f4, 0x0111, 0x0121, 0x0142
AT_private, AT_protected, AT_public, AT_virtual, AT_pure_virtual = 0x0248, 0x0268, 0x0288, 0x0308, 0x0298
AT_MW_mangled, AT_MW_spec = 0x2008, 0x2303

FUND = {0x01: 'char', 0x02: 'signed char', 0x03: 'unsigned char', 0x04: 'short',
        0x05: 'signed short', 0x06: 'unsigned short', 0x07: 'int', 0x08: 'int',
        0x09: 'unsigned int', 0x0a: 'long', 0x0b: 'long', 0x0c: 'unsigned long',
        0x0d: 'void*', 0x0e: 'float', 0x0f: 'double', 0x10: 'long double', 0x14: 'void',
        0x15: 'bool', 0x8008: 'long long', 0x8108: 'long long', 0x8208: 'unsigned long long',
        0xa510: 'u_long128'}  # 0xa510: Metrowerks' 128-bit EE integer (a member is named `ul128`)
MOD = {0x01: 'ptr', 0x02: 'ref', 0x03: 'const', 0x04: 'volatile'}
OP_REG, OP_BASEREG, OP_ADDR, OP_CONST, OP_DEREF2, OP_DEREF4, OP_ADD = 1, 2, 3, 4, 5, 6, 7
OP_MW_FREG = 0x80  # Metrowerks: value lives in floating-point register n
# MWCC records register 2 for parameters still sitting in their argument register.
PARAM_IN_ARG_REG = 2
REGS = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
        's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']


def reg_name(r):
    if r < 32:
        return '$' + REGS[r]
    if 32 <= r < 64:
        return f'$f{r - 32}'
    return f'$r{r}'


class Die:
    __slots__ = ('off', 'tag', 'at', 'children', 'parent')

    def __init__(self, off, tag, at):
        self.off, self.tag, self.at, self.children, self.parent = off, tag, at, [], None

    @property
    def name(self):
        return self.at.get(AT_name)


def parse_tree(d):
    """All DIEs by offset, linked into a tree using AT_sibling."""
    dies = {}
    stack = []  # (die, end of its children)
    off = 0
    roots = []
    while off < len(d):
        while stack and off >= stack[-1][1]:
            stack.pop()
        length, = struct.unpack_from('<I', d, off)
        if length < 8:
            off += max(length, 4)
            continue
        tag, = struct.unpack_from('<H', d, off + 4)
        at = {}
        p, end = off + 6, off + length
        while p < end:
            a, = struct.unpack_from('<H', d, p)
            p += 2
            form = a & 0xf
            if form in dwarf1.FORM_SIZE:
                sz = dwarf1.FORM_SIZE[form]
                v = int.from_bytes(d[p:p + sz], 'little')
                p += sz
            elif form == 0x3:
                n, = struct.unpack_from('<H', d, p)
                v = bytes(d[p + 2:p + 2 + n])
                p += 2 + n
            elif form == 0x4:
                n, = struct.unpack_from('<I', d, p)
                v = bytes(d[p + 4:p + 4 + n])
                p += 4 + n
            elif form == 0x8:
                e = d.index(b'\0', p)
                v = d[p:e].decode('latin1')
                p = e + 1
            else:
                raise ValueError(f'unknown form {form:#x} at {p:#x}')
            at[a] = v
        die = Die(off, tag, at)
        dies[off] = die
        if stack:
            die.parent = stack[-1][0]
            stack[-1][0].children.append(die)
        else:
            roots.append(die)
        sib = at.get(AT_sibling)
        if sib and sib > end:
            stack.append((die, sib))
        off = end
    return dies, roots


def location(block):
    """Decode a DWARF 1 location expression into ('reg', r) / ('addr', a) / ('stack', base, off) / ('offset', n)."""
    if not isinstance(block, bytes) or not block:
        return None
    st, p = [], 0
    while p < len(block):
        op = block[p]
        p += 1
        if op == OP_MW_FREG:
            v, = struct.unpack_from('<I', block, p)
            p += 4
            st.append((OP_MW_FREG, v))
        elif op in (OP_REG, OP_BASEREG, OP_ADDR, OP_CONST):
            v, = struct.unpack_from('<I', block, p)
            p += 4
            st.append((op, v))
        elif op == OP_ADD and len(st) == 1:
            # Members: "OP_CONST n; OP_ADD" adds n to the implied object address.
            b = st.pop()
            st.append((OP_CONST, b[1]) if b[0] == OP_CONST else ('expr', b))
        elif op == OP_ADD:
            b, a = st.pop(), st.pop()
            if a[0] == OP_BASEREG and b[0] == OP_CONST:
                st.append(('stack', a[1], struct.unpack('<i', struct.pack('<I', b[1]))[0]))
            elif a[0] == OP_CONST and b[0] == OP_CONST:
                st.append((OP_CONST, a[1] + b[1]))
            else:
                st.append(('expr', a, b))
        elif op in (OP_DEREF2, OP_DEREF4):
            st.append(('deref', st.pop()))
        else:
            return ('raw', block.hex())
    top = st[-1] if st else None
    if top is None:
        return None
    if top[0] == OP_REG:
        return ('reg', top[1])
    if top[0] == OP_MW_FREG:
        return ('reg', 32 + top[1])
    if top[0] == OP_ADDR:
        return ('addr', top[1])
    if top[0] == OP_CONST:
        return ('offset', top[1])
    return top


class Dumper:
    def __init__(self, elf):
        data = open(elf, 'rb').read()
        secs = dwarf1.load_sections(data)
        dbg = next(s for n, s in secs if n == '.debug')
        self.dies, self.roots = parse_tree(data[dbg[4]:dbg[4] + dbg[5]])
        self.unknown_fund = set()
        self.class_by_name = {}
        for d in self.dies.values():
            if d.tag in (0x02, 0x13, 0x17) and d.name and AT_byte_size in d.at:
                self.class_by_name.setdefault(d.name, d.off)

    # ---- types ----------------------------------------------------------------
    def type_of(self, die):
        """Type of a DIE as a nested tuple: ('fund', ft) / ('udt', off) / (mod, inner)."""
        at = die.at
        if AT_fund_type in at:
            return ('fund', at[AT_fund_type])
        if AT_user_def_type in at:
            return ('udt', at[AT_user_def_type])
        if AT_mod_fund_type in at:
            b = at[AT_mod_fund_type]
            t, mods = ('fund', struct.unpack_from('<H', b, len(b) - 2)[0]), b[:-2]
        elif AT_mod_u_d_type in at:
            b = at[AT_mod_u_d_type]
            t, mods = ('udt', struct.unpack_from('<I', b, len(b) - 4)[0]), b[:-4]
        else:
            return ('fund', 0x14)  # no type: void
        for m in reversed(mods):
            t = (MOD.get(m, f'mod{m:#x}'), t)
        return t

    def type_name(self, die):
        if die.name:
            return die.name
        kind = {0x02: 'class', 0x13: 'struct', 0x17: 'union', 0x04: 'enum'}.get(die.tag, 'type')
        return f'anon_{kind}_{die.off:x}'

    def fund(self, ft):
        if ft not in FUND:
            self.unknown_fund.add(ft)
            return f'__fund_{ft:#x}'
        return FUND[ft]

    def decl(self, t, s='', refs=None):
        """C declarator for type t around declarator string s."""
        k = t[0]
        if k == 'fund':
            return f'{self.fund(t[1])} {s}'.rstrip()
        if k == 'udt':
            die = self.dies.get(t[1])
            if die is None:
                return f'__missing_{t[1]:x} {s}'.rstrip()
            if refs is not None and die.tag in (0x02, 0x13, 0x17, 0x04):
                refs.add(die.off)
            if die.tag == 0x01:
                return self.array_decl(die, s, refs)
            if die.tag == 0x15:
                return self.func_type_decl(die, s, refs)
            if die.tag == 0x16:
                return f'{die.name} {s}'.rstrip()
            return f'{self.type_name(die)} {s}'.rstrip()
        if k in ('ptr', 'ref'):
            sym = '*' if k == 'ptr' else '&'
            inner = t[1]
            wrap = inner[0] == 'udt' and self.dies.get(inner[1]) is not None and \
                self.dies[inner[1]].tag in (0x01, 0x15)
            return self.decl(inner, f'({sym}{s})' if wrap else f'{sym}{s}', refs)
        if k in ('const', 'volatile'):
            inner = t[1]
            if inner[0] in ('ptr', 'ref'):
                return self.decl(inner, f'{k} {s}'.rstrip(), refs)
            return f'{k} ' + self.decl(inner, s, refs)
        return f'/*{k}*/ ' + self.decl(t[1], s, refs)

    def array_decl(self, die, s, refs):
        b = die.at.get(AT_subscr_data, b'')
        dims, p, elem = [], 0, ('fund', 0x07)
        while p < len(b):
            fmt = b[p]
            p += 1
            if fmt == 0x0:      # FMT_FT_C_C: index type, low, high constants
                p += 2
                lo, hi = struct.unpack_from('<ii', b, p)
                p += 8
                dims.append(hi - lo + 1)
            elif fmt == 0x4:    # FMT_UT_C_C
                p += 4
                lo, hi = struct.unpack_from('<ii', b, p)
                p += 8
                dims.append(hi - lo + 1)
            elif fmt == 0x8:    # FMT_ET: element type attribute follows
                a, = struct.unpack_from('<H', b, p)
                p += 2
                fake = Die(0, 0, {})
                if a == AT_fund_type:
                    fake.at[a] = struct.unpack_from('<H', b, p)[0]
                    p += 2
                elif a == AT_user_def_type:
                    fake.at[a] = struct.unpack_from('<I', b, p)[0]
                    p += 4
                else:
                    n, = struct.unpack_from('<H', b, p)
                    fake.at[a] = b[p + 2:p + 2 + n]
                    p += 2 + n
                elem = self.type_of(fake)
                break
            else:
                dims.append('?')
                break
        return self.decl(elem, s + ''.join(f'[{n}]' for n in dims), refs)

    def params(self, die, refs, names=True):
        ps = []
        for c in die.children:
            if c.tag == 0x05:
                ps.append(self.decl(self.type_of(c), c.name if names and c.name else '', refs))
            elif c.tag == 0x18:
                ps.append('...')
        return ', '.join(ps) or 'void'

    def func_type_decl(self, die, s, refs):
        return self.decl(self.type_of(die), f'{s}({self.params(die, refs, names=False)})', refs)

    # ---- classes ----------------------------------------------------------------
    def class_def(self, die, refs):
        kw = {0x02: 'class', 0x13: 'struct', 0x17: 'union'}[die.tag]
        size = die.at.get(AT_byte_size)
        bases = []
        for c in die.children:
            if c.tag == 0x1c:
                virt = 'virtual ' if AT_virtual in c.at else ''
                bases.append(f'{access(c)}{virt}' + self.decl(self.type_of(c), '', refs))
        head = f'{kw} {self.type_name(die)}'
        if bases:
            head += ' : ' + ', '.join(bases)
        lines = [f'{head} {{' + (f'  // size {size:#x}' if size is not None else '  // declaration only')]
        cur = None
        for c in die.children:
            if c.tag == 0x1c:
                continue
            acc = access(c).strip() or None
            if acc and acc != cur:
                lines.append(f'{acc}:')
                cur = acc
            if c.tag == 0x0d:
                loc = location(c.at.get(AT_location))
                off = f'/* {loc[1]:#05x} */ ' if loc and loc[0] == 'offset' else '/* static */ '
                bits = ''
                if AT_bit_size in c.at:
                    bits = f' : {c.at[AT_bit_size]}'
                    off = off[:-4] + f' bit_offset {c.at.get(AT_bit_offset, 0)} */ '
                lines.append(f'    {off}{self.decl(self.type_of(c), c.name or "", refs)}{bits};')
            elif c.tag in (0x06, 0x14):
                virt = 'virtual ' if AT_virtual in c.at else ''
                stat = '' if self.has_this(c) else 'static '
                pure = ' = 0' if AT_pure_virtual in c.at else ''
                lines.append(f'    {virt}{stat}{self.decl(self.type_of(c), (c.name or "?") + "(" + self.params(c, refs, names=False) + ")", refs)}{pure};')
            elif c.tag in (0x02, 0x13, 0x17, 0x04):
                lines.append(f'    // nested {self.type_name(c)}')
                refs.add(c.off)
        lines.append('};')
        return lines

    def has_this(self, f):
        """Member function declarations list `this` as their first parameter."""
        first = next((c for c in f.children if c.tag == 0x05), None)
        return first is not None and first.name == 'this'

    def enum_def(self, die):
        b = die.at.get(AT_element_list, b'')
        items, p = [], 0
        while p + 4 <= len(b):
            v, = struct.unpack_from('<i', b, p)
            e = b.index(b'\0', p + 4)
            items.append((b[p + 4:e].decode('latin1'), v))
            p = e + 1
        items.reverse()  # DWARF 1 lists enumerators last-first
        lines = [f'enum {self.type_name(die)} {{  // size {die.at.get(AT_byte_size, 0):#x}']
        lines += [f'    {n} = {v},' for n, v in items]
        lines.append('};')
        return lines

    def type_def(self, off, refs):
        die = self.dies[off]
        if die.tag == 0x04:
            return self.enum_def(die)
        return self.class_def(die, refs)

    # ---- functions and variables -------------------------------------------------
    def qualified(self, f):
        """Class-qualified name, from the Metrowerks-mangled symbol (name__<class>F...)."""
        mangled = f.at.get(AT_MW_mangled) or ''
        name = f.name or '?'
        cls = demangle_class(mangled, name)
        if not cls:
            return name, None
        last = cls.split('::')[-1]
        pretty = {'__ct': last, '__dt': '~' + last}.get(name, name)
        return f'{cls}::{pretty}', self.class_by_name.get(cls)

    def var_line(self, v, refs, indent):
        loc = location(v.at.get(AT_location))
        if loc is None:
            where = ''
        elif loc[0] == 'reg':
            where = f'  // {reg_name(loc[1])}'
        elif loc[0] == 'stack':
            where = f'  // {reg_name(loc[1])}{loc[2]:+#x}'
        elif loc[0] == 'addr':
            where = f'  // {loc[1]:#010x}'
        else:
            where = f'  // {loc}'
        static = 'static ' if loc and loc[0] == 'addr' else ''
        return f'{indent}{static}{self.decl(self.type_of(v), v.name or "?", refs)};{where}'

    def block_lines(self, die, refs, indent):
        out = []
        for c in die.children:
            if c.tag == 0x0c:
                out.append(self.var_line(c, refs, indent))
        for c in die.children:
            if c.tag == 0x0b:
                inner = self.block_lines(c, refs, indent + '    ')
                if inner:
                    out += [f'{indent}{{'] + inner + [f'{indent}}}']
            elif c.tag == 0x0a and c.name:
                out.append(f'{indent}// label {c.name} at {c.at.get(AT_low_pc, 0):#010x}')
        return out

    def function(self, f, refs):
        name, cls = self.qualified(f)
        if cls is not None:
            refs.add(cls)
        params, dwarf_params = [], []
        for c in f.children:
            if c.tag == 0x05:
                loc = location(c.at.get(AT_location))
                where = ''
                if loc and loc[0] == 'reg' and loc[1] != PARAM_IN_ARG_REG:
                    where = f' /* {reg_name(loc[1])} */'
                elif loc and loc[0] == 'stack':
                    where = f' /* {reg_name(loc[1])}{loc[2]:+#x} */'
                if c.name == 'this':
                    continue
                dwarf_params.append((c.name or '', where))
                params.append(self.decl(self.type_of(c), c.name or '', refs) + where)
            elif c.tag == 0x18:
                params.append('...')
        lo, hi = f.at.get(AT_low_pc, 0), f.at.get(AT_high_pc, 0)
        mangled = f.at.get(AT_MW_mangled, '')
        note = ''
        const_member = ''
        dm = demangle_params(mangled, f.name or '')
        if dm is not None:
            types, is_const = dm
            const_member = ' const' if is_const else ''
            # The mangled name has the exact types (incl. const); DWARF has the names.
            if len(types) == len(dwarf_params):
                params = [t(n) + w for t, (n, w) in zip(types, dwarf_params)]
            else:
                params = [t('') for t in types]
                note = f'  // debug info names: {", ".join(n for n, _ in dwarf_params) or "none"}'
        static = 'static ' if f.tag == 0x14 else ''
        lines = [f'// {lo:#010x}-{hi:#010x} {mangled}',
                 f'{static}' + self.decl(self.type_of(f), f'{name}({", ".join(params) or "void"}){const_member}', refs)
                 + note,
                 '{']
        lines += self.block_lines(f, refs, '    ')
        lines.append('}')
        return lines

    # ---- per file ---------------------------------------------------------------
    def globals_by_addr(self):
        """{address: global_variable DIE}, preferring entries with a mangled name."""
        if not hasattr(self, '_globals'):
            g = {}
            for d in self.dies.values():
                if d.tag == 0x07:
                    loc = location(d.at.get(AT_location))
                    if loc and loc[0] == 'addr' and loc[1]:
                        if loc[1] not in g or (AT_MW_mangled in d.at and AT_MW_mangled not in g[loc[1]].at):
                            g[loc[1]] = d
            self._globals = g
        return self._globals

    def dump_unit(self, cu_offs, owned=None):
        """owned(addr) -> True if this file defines the data at addr (from the split)."""
        refs = set()
        funcs, gvars = [], []
        for off in cu_offs:
            cu = self.dies[off]
            for c in cu.children:
                if c.tag in (0x06, 0x14) and AT_low_pc in c.at:
                    funcs.append(c)
                elif c.tag == 0x07:
                    gvars.append(c)
        # A variable is often described only in another file's units (sysmem.cpp's
        # heap statics sit in system.cpp's), so add every global this file owns.
        if owned is not None:
            listed = {location(v.at.get(AT_location)) for v in gvars}
            for addr, v in self.globals_by_addr().items():
                if owned(addr) and ('addr', addr) not in listed:
                    gvars.append(v)
        body = []
        seen_vars = set()
        defined, externs = [], []
        for v in sorted(gvars, key=lambda v: (location(v.at.get(AT_location)) or ('', 0))[1:]):
            loc = location(v.at.get(AT_location))
            key = (v.name, str(loc))
            if key in seen_vars:
                continue
            seen_vars.add(key)
            mangled = v.at.get(AT_MW_mangled) or ''
            cls = demangle_member(mangled, v.name or '')
            shown = Die(v.off, v.tag, dict(v.at))
            if cls:
                shown.at[AT_name] = f'{cls}::{v.name}'
                if cls in self.class_by_name:
                    refs.add(self.class_by_name[cls])
            line = self.var_line(shown, refs, '').replace('static ', '', 1)
            if owned is not None and loc and loc[0] == 'addr' and owned(loc[1]):
                defined.append(line)
            else:
                externs.append('extern ' + line)
        var_lines = defined + ([''] if defined and externs else []) + externs
        for f in sorted(funcs, key=lambda f: f.at[AT_low_pc]):
            body += self.function(f, refs) + ['']
        # Types: everything reachable from what this file uses.
        types, todo, done = [], list(refs), set()
        while todo:
            off = todo.pop()
            if off in done:
                continue
            done.add(off)
            sub = set()
            types.append((off, self.type_def(off, sub)))
            todo += [s for s in sub if s not in done]
        names = {}
        for off, lines in types:
            names.setdefault(self.type_name(self.dies[off]), []).append((off, lines))
        type_lines = []
        for n in sorted(names):
            variants = {tuple(l) for _, l in names[n]}
            # Prefer a full definition over a declaration-only copy.
            best = sorted(variants, key=lambda l: ('declaration only' in l[0], -len(l)))
            type_lines += list(best[0]) + ['']
        return type_lines, var_lines, body


def demangle_member(mangled, name):
    """Class of a static data member: `freeTbl__10ccHeapFree` -> 'ccHeapFree'."""
    cls = demangle_class(mangled, name)
    if cls is None:
        return None
    # A data member's mangled name is exactly name__<class>, nothing after it.
    pre = name + '__'
    rest = mangled[len(pre):]
    enc = (str(len(cls)) + cls) if '::' not in cls else None
    return cls if enc is None or rest == enc else None


def demangle_class(mangled, name):
    """Qualifying class of a Metrowerks-mangled function name, or None.

    `SearchFree__10ccHeapFreeFUi` -> 'ccHeapFree'; `f__Q23std9exceptionFv` -> 'std::exception'.
    """
    pre = name + '__'
    if not mangled.startswith(pre):
        return None
    s = mangled[len(pre):]
    if s[:1].isdigit():
        n = 0
        while s[:1].isdigit():
            n, s = n * 10 + int(s[0]), s[1:]
        return s[:n] if len(s) >= n else None
    if s.startswith('Q') and s[1:2].isdigit():
        count, s = int(s[1]), s[2:]
        parts = []
        for _ in range(count):
            n = 0
            while s[:1].isdigit():
                n, s = n * 10 + int(s[0]), s[1:]
            parts.append(s[:n])
            s = s[n:]
        return '::'.join(parts)
    return None


MANGLE_BUILTIN = {'v': 'void', 'c': 'char', 'Sc': 'signed char', 'Uc': 'unsigned char', 's': 'short',
                  'Us': 'unsigned short', 'i': 'int', 'Ui': 'unsigned int', 'l': 'long',
                  'Ul': 'unsigned long', 'x': 'long long', 'Ux': 'unsigned long long', 'f': 'float',
                  'd': 'double', 'r': 'long double', 'b': 'bool', 'w': 'wchar_t', 'e': '...'}


class Demangler:
    """Parameter types of Metrowerks (CFront-style) mangled names.

    The debug info drops const/volatile and unnamed parameters; the mangled
    name keeps both.
    """

    def __init__(self, s):
        self.s, self.p, self.args = s, 0, []

    def peek(self, n=1):
        return self.s[self.p:self.p + n]

    def number(self):
        n = 0
        start = self.p
        while self.peek().isdigit():
            n = n * 10 + int(self.peek())
            self.p += 1
        if self.p == start:
            raise ValueError('number expected')
        return n

    def name(self):
        n = self.number()
        v = self.s[self.p:self.p + n]
        self.p += n
        return v

    def qualified(self):
        if self.peek() == 'Q':
            self.p += 1
            count = int(self.peek())
            self.p += 1
            return '::'.join(self.name() for _ in range(count))
        return self.name()

    def type(self):
        """Returns (base, declarator-builder) as a function of an inner declarator."""
        c = self.peek()
        if c in 'CV':
            self.p += 1
            q = 'const' if c == 'C' else 'volatile'
            inner = self.type()
            return lambda d, inner=inner, q=q: (inner(f'{q} {d}'.rstrip()) if inner('').rstrip().endswith(('*', '&'))
                                                else f'{q} ' + inner(d))
        if c in 'PR':
            self.p += 1
            sym = '*' if c == 'P' else '&'
            inner = self.type()
            return lambda d, inner=inner, sym=sym: inner(f'{sym}{d}')
        if c == 'A':
            self.p += 1
            n = self.number()
            assert self.peek() == '_'
            self.p += 1
            inner = self.type()
            return lambda d, inner=inner, n=n: inner(f'({d})[{n}]' if d.startswith(('*', '&')) else f'{d}[{n}]')
        if c == 'F':
            self.p += 1
            ps = self.param_list(end='_')
            self.p += 1  # '_'
            ret = self.type()
            return lambda d, ret=ret, ps=ps: ret(f'({d})({ps})' if d else f'(*)({ps})')
        if c == 'M':
            self.p += 1
            cls = self.qualified()
            inner = self.type()
            return lambda d, inner=inner, cls=cls: inner(f'{cls}::*{d}')
        if c == 'T':  # Tn: same type as parameter n (1-based)
            self.p += 1
            n = int(self.peek())
            self.p += 1
            prev = self.args[n - 1]
            return prev
        if c == 'N':  # Nmn: repeat parameter n, m times
            raise ValueError('N repeat handled in param_list')
        if c.isdigit() or c == 'Q':
            nm = self.qualified()
            return lambda d, nm=nm: f'{nm} {d}'.rstrip()
        for k in (2, 1):
            code = self.peek(k)
            if code in MANGLE_BUILTIN:
                self.p += k
                nm = MANGLE_BUILTIN[code]
                return lambda d, nm=nm: f'{nm} {d}'.rstrip()
        raise ValueError(f'unknown type code {c!r} in {self.s}')

    def param_list(self, end=None):
        out = []
        while self.p < len(self.s) and (end is None or self.peek() != end):
            if self.peek() == 'N':
                self.p += 1
                times = int(self.peek())
                idx = int(self.s[self.p + 1])
                self.p += 2
                for _ in range(times):
                    self.args.append(self.args[idx - 1])
                    out.append(self.args[idx - 1](''))
                continue
            t = self.type()
            self.args.append(t)
            out.append(t(''))
        return ', '.join(out)


def demangle_params(mangled, name):
    """[param types], const_member for a mangled function name, or None if not parseable."""
    pre = name + '__'
    if not mangled.startswith(pre):
        return None
    d = Demangler(mangled[len(pre):])
    try:
        if d.peek().isdigit() or d.peek() == 'Q':
            d.qualified()
        const = d.peek() == 'C'
        if const:
            d.p += 1
        if d.peek() != 'F':
            return None
        d.p += 1
        types = []
        while d.p < len(d.s):
            if d.peek() == 'N':
                d.p += 1
                times, idx = int(d.s[d.p]), int(d.s[d.p + 1])
                d.p += 2
                for _ in range(times):
                    d.args.append(d.args[idx - 1])
                    types.append(d.args[idx - 1])
                continue
            t = d.type()
            d.args.append(t)
            types.append(t)
        if [t('') for t in types] == ['void']:
            types = []
        return types, const
    except (ValueError, IndexError, AssertionError):
        return None


def access(die):
    if AT_private in die.at:
        return 'private '
    if AT_protected in die.at:
        return 'protected '
    if AT_public in die.at:
        return 'public '
    return ''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('elf')
    ap.add_argument('--out', default='docs/dwarf')
    ap.add_argument('--unit', action='append', help='only these units (e.g. system/sysmem)')
    a = ap.parse_args()
    D = Dumper(a.elf)
    L = filemap.Layout(a.elf)
    # Data ranges each file owns, from the split (docs/<target>_split.txt).
    owned_ranges = defaultdict(list)
    for t in ('main', 'gcmn', 'demo', 'desktop', 'toppage'):
        path = os.path.join('docs', f'{t}_split.txt')
        if not os.path.exists(path):
            continue
        for line in open(path):
            if line.startswith('#'):
                continue
            vram, size, typ, name = line.split()
            if typ in ('data', 'rodata', 'sdata', 'sbss', 'bss'):
                if name.endswith('.vt'):
                    name = name[:-3]
                owned_ranges[(t, name)].append((int(vram, 16), int(vram, 16) + int(size, 16)))
    all_types = {}
    count = 0
    for o in L.objs:
        if not o['cus']:
            continue
        unit = filemap.stem(o['name'])
        if a.unit and unit not in a.unit:
            continue
        target = 'main' if o['sec'] == 'main' else o['sec'].split('.')[0]
        # Overlay files also own pieces of main's .sdata/.sbss/vtables.
        ranges = owned_ranges[(target, unit)] + (owned_ranges[('main', unit)] if target != 'main' else [])
        owned = lambda addr, r=ranges: any(lo <= addr < hi for lo, hi in r)
        type_lines, var_lines, body = D.dump_unit(o['cus'], owned)
        path = os.path.join(a.out, unit + '.h')
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, 'w', encoding='utf-8', newline='\n') as f:
            f.write(f'// {o["name"]} ({target}) -- generated by tools/dwarfdump.py from the game\'s DWARF info.\n')
            f.write('// Reference only: not a header to compile as-is.\n\n')
            if type_lines:
                f.write('// ---- types ----\n\n' + '\n'.join(type_lines) + '\n')
            if var_lines:
                f.write('// ---- variables: defined in this file first, then externs it uses ----\n\n'
                        + '\n'.join(var_lines) + '\n\n')
            if body:
                f.write('// ---- functions ----\n\n' + '\n'.join(body))
        for i in range(len(type_lines)):
            if type_lines[i].split(' ')[0] in ('class', 'struct', 'union', 'enum') and type_lines[i].endswith(('{', '*/')) is False:
                pass
        # Collect named types for types.h
        blocks, cur = [], []
        for l in type_lines:
            if l == '':
                if cur:
                    blocks.append(cur)
                cur = []
            else:
                cur.append(l)
        for b in blocks:
            name = b[0].split(' ')[1]
            if name.startswith('anon_'):
                continue
            all_types.setdefault(name, set()).add(tuple(b))
        count += 1
    with open(os.path.join(a.out, 'types.h'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('// Every named type in the game\'s DWARF info -- generated by tools/dwarfdump.py.\n')
        f.write('// Reference only. Types defined differently in different files are listed once per variant.\n\n')
        for name in sorted(all_types, key=str.lower):
            variants = sorted(all_types[name], key=lambda l: ('declaration only' in l[0], -len(l)))
            full = [v for v in variants if 'declaration only' not in v[0]] or variants[:1]
            for v in full:
                f.write('\n'.join(v) + '\n\n')
    print(f'wrote {count} files to {a.out}/ and {a.out}/types.h ({len(all_types)} named types)')
    if D.unknown_fund:
        print('unknown fundamental types:', ', '.join(f'{x:#x}' for x in sorted(D.unknown_fund)))


if __name__ == '__main__':
    main()
