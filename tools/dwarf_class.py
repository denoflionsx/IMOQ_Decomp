#!/usr/bin/env python3
"""Turn classes from the debug-info dump (docs/dwarf/types.h) into compilable C++.

    dwarf_class.py [--have A,B,...] <class> [<class> ...]

Prints the named classes and every class they contain by value (members and
bases), dependencies first. Classes only used through pointers are forward-
declared. Layout is checked against the dump:

  * a `float x[...][4]` member the dump puts on a 16-byte boundary further on
    than plain layout would becomes sceVu0FVECTOR (the SDK's aligned vector);
  * each class gets a compile-time size check, so a remaining difference (a
    vtable pointer the dump doesn't show, say) stops the build instead of
    shifting offsets.

--have lists classes already defined in a header: they aren't printed (or
forward-declared) but still count for layout. Member functions, virtual ones
included, aren't in the dump; add them by hand. A vtable pointer goes after
the members of the first class that declares virtual functions.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HEAD = re.compile(r'^(class|struct|union) (\S+?)(?: : (.+?))? \{  // size 0x([0-9a-f]+)')
MEMBER = re.compile(r'^\s*/\* 0x([0-9a-f]+)(?: bit_offset (\d+))? \*/ (.*);$')
BASIC = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'short': 2, 'signed short': 2,
         'unsigned short': 2, 'int': 4, 'signed int': 4, 'unsigned int': 4, 'long': 4,
         'signed long': 4, 'unsigned long': 4, 'float': 4, 'double': 8, 'long long': 8,
         'unsigned long long': 8, 'bool': 1, 'void': 1}


def parse(path):
    classes = {}
    cur = None
    for line in open(path, encoding='utf-8'):
        m = HEAD.match(line)
        if m:
            kind, name, bases, size = m.groups()
            bases = [b.split()[-1] for b in bases.split(',')] if bases else []
            cur = {'kind': kind, 'name': name, 'bases': bases, 'size': int(size, 16), 'members': []}
            classes[name] = cur
            continue
        if cur is None:
            continue
        if line.startswith('};'):
            cur = None
            continue
        m = MEMBER.match(line)
        if m:
            off, bit, decl = m.groups()
            cur['members'].append({'off': int(off, 16), 'bit': bit, 'decl': decl})
    return classes


def split_decl(decl):
    """(type, name, dims, indirect) for a simple declaration; indirect when it
    is a pointer, reference or function pointer."""
    decl = re.sub(r'\s*:\s*\d+$', '', decl)  # bitfield width
    if '(' in decl:
        return None, None, [], True
    m = re.match(r'^(.*?)([*&\s]+)(\w+)((?:\[\d+\])*)$', decl)
    if not m:
        return None, None, [], True
    typ, mid, name, dims = m.groups()
    dims = [int(x) for x in re.findall(r'\[(\d+)\]', dims)]
    return typ.strip(), name, dims, '*' in mid or '&' in mid


class Layout:
    def __init__(self, classes):
        self.c = classes
        self.memo = {}

    def size_align(self, typ):
        if typ in BASIC:
            return BASIC[typ], min(BASIC[typ], 8)
        if typ == 'sceVu0FVECTOR':
            return 16, 16
        if typ in self.c:
            return self.c[typ]['size'], self.align(typ)
        return 4, 4  # unknown (enum, typedef): assume int-like

    def align(self, name):
        if name in self.memo:
            return self.memo[name]
        self.memo[name] = 4
        c = self.c[name]
        a = 1
        for b in c['bases']:
            if b in self.c:
                a = max(a, self.align(b))
        for m in c['members']:
            typ, _, dims, ind = split_decl(m['decl'])
            if ind or typ is None:
                a = max(a, 4)
            else:
                a = max(a, self.size_align(typ)[1])
                if typ == 'float' and dims and dims[-1] == 4 and m['off'] % 16 == 0:
                    pass  # decided in emit; alignment comes from the dump below
        # a class whose size is a multiple of 16 with a 16-aligned vector member
        if any(self._is_vec(name, m) for m in c['members']):
            a = 16
        self.memo[name] = a
        return a

    def _is_vec(self, cname, m):
        typ, _, dims, ind = split_decl(m['decl'])
        # An aligned vector shows as a gap before it, or (when there's no gap,
        # e.g. at offset 0) as a class size that is a multiple of 16: derived
        # classes depend on that alignment for their size.
        return (not ind and typ == 'float' and dims and dims[-1] == 4 and m['off'] % 16 == 0
                and (self.natural_off(cname, m) != m['off'] or self.c[cname]['size'] % 16 == 0))

    def natural_off(self, cname, target):
        """Offset plain layout would give `target`, from the previous member's end."""
        c = self.c[cname]
        prev_end = 0
        for b in c['bases']:
            if b in self.c:
                prev_end = self.c[b]['size']
        for m in c['members']:
            if m is target:
                break
            typ, _, dims, ind = split_decl(m['decl'])
            if m['bit'] is not None:
                prev_end = max(prev_end, m['off'] + 1)
                continue
            if ind or typ is None:
                sz = 4
            else:
                sz = self.size_align(typ)[0]
            n = 1
            for d in dims:
                n *= d
            prev_end = m['off'] + sz * n
        typ, _, dims, ind = split_decl(target['decl'])
        al = 4 if ind or typ is None else self.size_align(typ)[1]
        return (prev_end + al - 1) // al * al


def emit(classes, roots, skip=()):
    lay = Layout(classes)
    order, seen, fwd = [], set(), set()

    def visit(name):
        if name in seen or name not in classes or name in skip:
            return
        seen.add(name)
        c = classes[name]
        for b in c['bases']:
            visit(b)
        for m in c['members']:
            typ, mname, dims, ind = split_decl(m['decl'])
            if not ind and typ in classes:
                visit(typ)
            if typ is not None:
                words = set(re.findall(r'\w+', typ))   # the type part only
            else:
                # function pointer: everything but the member's own name
                own = re.search(r'\(\*+\s*(\w+)', m['decl'])
                words = set(re.findall(r'\w+', m['decl'])) - ({own.group(1)} if own else set())
            for w in words:
                if w in classes and (ind or w != typ):
                    fwd.add(w)
        order.append(name)

    for r in roots:
        if r not in classes:
            sys.exit(f'no class {r} in the dump')
        visit(r)
    out = []
    fw = sorted(fwd - set(skip))   # also those defined further down
    if fw:
        out += [f'class {n};' for n in fw] + ['']
    for name in order:
        c = classes[name]
        bases = f' : {", ".join("public " + b for b in c["bases"])}' if c['bases'] else ''
        kw = 'union' if c['kind'] == 'union' else 'class'
        out.append(f'{kw} {name}{bases} {{  // size 0x{c["size"]:x}')
        if kw == 'class':
            out.append('public:')
        for m in c['members']:
            decl = m['decl']
            typ, mname, dims, ind = split_decl(decl)
            if lay._is_vec(name, m):
                rest = ''.join(f'[{d}]' for d in dims[:-1])
                decl = f'sceVu0FVECTOR {mname}{rest}'
            off = f'/* 0x{m["off"]:02X} */' if m['bit'] is None else f'/* 0x{m["off"]:02X} bit {m["bit"]} */'
            out.append(f'    {off} {decl};')
        out.append('};')
        out.append(f'typedef char check_size_{name}[sizeof({name}) == 0x{c["size"]:x} ? 1 : -1];')
        out.append('')
    return '\n'.join(out)


def main():
    args = sys.argv[1:]
    have = set()
    if '--have' in args:
        i = args.index('--have')
        have = set(args[i + 1].split(','))
        del args[i:i + 2]
    classes = parse(os.path.join(ROOT, 'docs', 'dwarf', 'types.h'))
    # classes defined elsewhere still count for layout (sizes), not for output
    out = emit(dict(classes), args, skip=have)
    print(out)


if __name__ == '__main__':
    main()
