"""Write regenerated tables into the files that define them, changing only the values that differ.

The generators emit whole declarations. The repository's sources own each table's spelling (declarator, comments,
braces, string padding, number style, macros, included pieces), so a regenerated table is merged into the source
that defines it: a value is replaced only where it changed, in whichever file spells it, and an initializer whose
shape changed (rows added or removed) is replaced whole. Unedited data therefore rewrites nothing.
"""
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOKEN = re.compile(r'''
    (?P<comment>//[^\n]*|/\*.*?\*/)
  | (?P<directive>^[ \t]*\#[^\n]*)
  | (?P<string>"(?:\\.|[^"\\\n])*")
  | (?P<char>'(?:\\.|[^'\\\n])+')
  | (?P<number>(?:0[xX][0-9a-fA-F.]+(?:[pP][-+]?\d+)?|\d+\.?\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?)[uUlLfF]*)
  | (?P<name>[A-Za-z_]\w*)
  | (?P<space>\s+)
  | (?P<punct>.)
''', re.S | re.M | re.X)
ESCAPES = {'n': 10, 't': 9, 'r': 13, '0': 0, '\\': 92, '"': 34, "'": 39, 'a': 7, 'b': 8, 'f': 12, 'v': 11, '?': 63}
QUALIFIERS = ('static', 'const', 'extern', 'volatile')


class Token:
    """A token and where it is spelled: file is None for tokens a macro expanded, which cannot be edited in place."""
    __slots__ = ('kind', 'text', 'start', 'end', 'file')

    def __init__(self, kind, text, start, end, file):
        self.kind, self.text, self.start, self.end, self.file = kind, text, start, end, file


def read(path, cache={}):
    if path not in cache:
        cache[path] = path.read_text(encoding='latin1')
    return cache[path]


def tokens(text, file=None, start=0, end=None, macros=None, expand=False):
    """The tokens of text[start:end] that matter; with expand, `#include "x.inc"` lines are expanded from include/
    and the given object-like macros too."""
    out = []
    for m in TOKEN.finditer(text, start, len(text) if end is None else end):
        kind = m.lastgroup
        if kind == 'directive':
            inc = re.match(r'\s*#\s*include\s+"([^"]+\.inc)"', m.group())
            if expand and inc and (ROOT / 'include' / inc.group(1)).is_file():
                path = ROOT / 'include' / inc.group(1)
                out += tokens(read(path), path, macros=macros, expand=True)
        elif kind == 'name' and macros and m.group() in macros:
            out += [Token(t.kind, t.text, t.start, t.end, None) for t in tokens(macros[m.group()], macros=macros, expand=True)]
        elif kind not in ('space', 'comment'):
            out.append(Token(kind, m.group(), m.start(), m.end(), file))
    return out


def defines(path, seen=None):
    """The object-like macros a file and the headers it includes define."""
    seen = set() if seen is None else seen
    if path in seen or not path.is_file():
        return {}
    seen.add(path)
    text, out = read(path), {}
    for inc in re.findall(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', text, re.M):
        for base in (ROOT / 'include', ROOT / 'src', path.parent):
            if (base / inc).is_file():
                out.update(defines(base / inc, seen))
                break
    out.update({m.group(1): m.group(2).replace('\\\n', ' ')
                for m in re.finditer(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+((?:[^\n\\]|\\\n|\\.)*)', text, re.M)})
    return out


def literal_bytes(text):
    """A string or character literal's bytes."""
    body, out, i = text[1:-1], bytearray(), 0
    while i < len(body):
        c = body[i]
        if c != '\\':
            out += c.encode('latin1')
            i += 1
            continue
        nxt = body[i + 1]
        if nxt == 'x':
            digits = re.match(r'[0-9a-fA-F]+', body[i + 2:]).group()
            out.append(int(digits, 16) & 0xFF)
            i += 2 + len(digits)
        elif nxt in '01234567':
            digits = re.match(r'[0-7]{1,3}', body[i + 1:]).group()
            out.append(int(digits, 8) & 0xFF)
            i += 1 + len(digits)
        else:
            out.append(ESCAPES[nxt])
            i += 2
    return bytes(out)


def number_value(text):
    lower = text.lower()
    if lower.startswith('0x') and ('p' in lower or '.' in lower):
        value = float.fromhex(text.rstrip('fFlL'))
        return struct.unpack('<f', struct.pack('<f', value))[0] if lower.endswith('f') else value
    digits = text.rstrip('uUlL')
    if lower.startswith('0x'):
        return int(digits, 16)
    if lower.endswith('f'):
        return struct.unpack('<f', struct.pack('<f', float(digits.rstrip('fF'))))[0]
    if re.search(r'[.e]', lower):
        return float(digits)
    return int(digits, 8) if re.fullmatch(r'0[0-7]+', digits) else int(digits)


def element(toks):
    """(kind, value) of one initializer element: S string bytes without trailing NULs, V number, N name, or E for an
    expression kept as spelled."""
    if all(t.kind == 'string' for t in toks):
        return 'S', b''.join(literal_bytes(t.text) for t in toks).rstrip(b'\0')
    if len(toks) == 1 and toks[0].kind in ('number', 'char'):
        t = toks[0]
        return 'V', number_value(t.text) if t.kind == 'number' else int.from_bytes(literal_bytes(t.text), 'big')
    if len(toks) == 2 and toks[0].text == '-' and toks[1].kind == 'number':
        return 'V', -number_value(toks[1].text)
    if len(toks) == 1 and toks[0].kind == 'name':
        return 'N', toks[0].text
    return 'E', None


def values(toks):
    """An initializer's elements in order, braces ignored (C allows them elided): [(kind, value, tokens)]."""
    out, current, depth = [], [], 0
    for t in toks + [Token('punct', ',', 0, 0, None)]:
        if t.kind == 'punct' and t.text in '()':
            depth += 1 if t.text == '(' else -1
        if t.kind == 'punct' and depth == 0 and t.text in ',{}':
            if current:
                out.append((*element(current), current))
            current = []
        else:
            current.append(t)
    return out


def zero(value):
    return value[1] in (0, b'', 'NULL')


def declarations(text):
    """{name: (initializer start, initializer end)} for each top-level `... name ... = ...;`."""
    toks, out, depth, start = tokens(text), {}, 0, 0
    for k, t in enumerate(toks):
        if t.text in '{(' and t.kind == 'punct':
            depth += 1
        elif t.text in '})' and t.kind == 'punct':
            depth -= 1
            if t.text == '}' and depth == 0 and (k + 1 == len(toks) or toks[k + 1].text not in (';', ',')):
                start = k + 1  # a function or namespace body ends without a semicolon
        elif t.text == ';' and depth == 0:
            stmt = toks[start:k]
            eq = next((i for i, s in enumerate(stmt) if s.text == '=' and s.kind == 'punct'), None)
            if eq is not None and eq + 1 < len(stmt):
                head, inside = [], 0
                for s in stmt[:eq]:  # the declared name: the last identifier outside array bounds and attributes
                    if s.kind == 'punct':
                        inside += s.text in '[('
                        inside -= s.text in '])'
                    elif s.kind == 'name' and not inside and s.text not in QUALIFIERS:
                        head.append(s)
                if head:
                    out[head[-1].text] = (stmt[eq + 1].start, stmt[-1].end)
            start = k + 1
    return out


def merge(source, generated, name):
    """Edits that put the generated initializer of name into source's: [(file, start, end, text)]."""
    text = read(source)
    ts, te = declarations(text)[name]
    gs, ge = declarations(generated)[name]
    tv = values(tokens(text, source, ts, te, defines(source), expand=True))
    gv = values(tokens(generated, None, gs, ge))
    n = min(len(tv), len(gv))
    same_shape = all(zero(v) for v in tv[n:] + gv[n:]) and all(a[0] == b[0] or a[0] == 'E' for a, b in zip(tv, gv))
    edits = []
    if same_shape:
        for (kind, a, t_toks), (_, b, g_toks) in zip(tv, gv):
            if kind == 'E' or a == b:
                continue
            if any(t.file != t_toks[0].file or t.file is None for t in t_toks):
                same_shape = False  # a macro spells it
                break
            edits.append((t_toks[0].file, t_toks[0].start, t_toks[-1].end, generated[g_toks[0].start:g_toks[-1].end]))
    if not same_shape:
        return [(source, ts, te, generated[gs:ge])]
    return edits


def owner(name, rel):
    """The repository file that defines a table: the include file of that name, the unit's own source, the files it
    includes, then any source or include file."""
    unit = re.sub(r'(_text|_tables|_files|_offsets|_spacing)?\.inc$', '', rel.name)
    candidates = [ROOT / 'include' / rel]
    for path in sorted((ROOT / 'src').rglob(f'{unit}.*')):
        if path.suffix.lower() in ('.c', '.cpp'):
            candidates.append(path)
            candidates += [ROOT / 'include' / inc for inc in re.findall(r'^#include "([^"]+\.inc)"', read(path), re.M)]
    for path in candidates:
        if path.is_file() and name in declarations(read(path)):
            return path
    found = [p for p in sorted((ROOT / 'src').rglob('*')) + sorted((ROOT / 'include').rglob('*'))
             if p.suffix.lower() in ('.c', '.cpp', '.inc', '.h') and p.is_file()
             and re.search(rf'\b{re.escape(name)}\b[^;{{]*=', read(p)) and name in declarations(read(p))]
    if len(found) != 1:
        raise ValueError(f'{name}: {"no" if not found else len(found)} defining files for {rel}')
    return found[0]


def write(path, text):
    """Merge a generated table file (path under an include directory) into the files that define its tables. Files
    under include/ are written under path's include directory, files under src/ in its sibling src/."""
    include_root, rel = path.parents[1], Path(*path.parts[-2:])
    src_root = include_root.with_name('src') if include_root.name == 'include' else include_root / 'src'
    edits = {}
    for name in declarations(text):
        for file, start, end, new in merge(owner(name, rel), text, name):
            edits.setdefault(file, []).append((start, end, new))
    for file, changes in edits.items():
        content = read(file)
        for start, end, new in sorted(changes, reverse=True):
            content = content[:start] + new + content[end:]
        part = file.relative_to(ROOT)
        target = include_root / part.relative_to('include') if part.parts[0] == 'include' else src_root / part.relative_to('src')
        target.parent.mkdir(parents=True, exist_ok=True)
        data = content.encode('latin1')
        if not target.exists() or target.read_bytes() != data:
            target.write_bytes(data)
