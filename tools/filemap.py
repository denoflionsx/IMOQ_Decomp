#!/usr/bin/env python3
"""Recover the per-object-file layout of SLUS_202.67 (main + overlays).

Evidence used:
  * DWARF 1.1 compile units. MWCC emits one unit per function plus one
    data-only unit per file, in link order, so the unit order gives the
    global object order (including files that contain only data).
  * Section symbols: the start of each non-debug object (Sony SDK, MW
    runtime) in .text/.vutext.
  * Relocations (.relmain, .relgcmn.prg, ...): a data item belongs to the
    file whose code references it. File-local (static) symbols are strong
    evidence, globals weak.

The linker lays out each output section's input pieces in object order, so
within one output section the owning file index can only increase. A
small dynamic program picks the best such assignment.

Usage: filemap.py <elf> [--dump out.txt]
"""
import argparse, bisect, os, struct, sys
from collections import Counter, defaultdict
sys.path.insert(0, os.path.dirname(__file__))
import dwarf1
from elf_symbols import symbols

B = chr(92)
MAIN_VRAM = 0x100000
OVL_VRAM = 0x400800
TEXT_END = 0x1DAC80
GP = 0x37FAF0
OVERLAYS = ['gcmn.prg', 'demo.prg', 'desktop.prg', 'toppage.prg']
PRG_FILES = {'gcmn.prg': 'GCMN.PRG', 'demo.prg': 'DEMO.PRG', 'desktop.prg': 'DESKTOP.PRG',
             'toppage.prg': 'TOPPAGE.PRG'}

# Output sections of `main` that hold per-object data, in address order.
MAIN_DATA_SECTIONS = [
    ('.data', 0x2F7200, 0x348480),
    ('.rodata', 0x348480, 0x375100),
    ('.vtables', 0x3759A0, 0x377AF0),
    ('.sdata', 0x377B00, 0x378880),
    ('.sbss', 0x378880, 0x378E80),
    ('.bss', 0x378E80, 0x400780),
]
# Start of .rodata in each overlay's data block, as first estimated. The real
# start, where the owning file order restarts, is found from the references
# (Layout._split_overlay_rodata); these only break ties.
OVL_RODATA_START = {'gcmn.prg': 0x6A2A00, 'demo.prg': 0x40E6C8,
                    'desktop.prg': 0x42DEF8, 'toppage.prg': 0x408510}
# Regions laid out by the linker rather than per object.
MAIN_SPECIAL = [
    ('.vutext', 0x1DAC80, 0x2F7200),
    ('.sinit', 0x375100, 0x375970),     # __sinit_<file> static initializers
    ('.ctors', 0x375970, 0x3759A0),     # __static_init table
    ('.common', 0x400780, 0x400800),    # common symbols (errno, ...)
    # Linker-made words before .sdata (0x00100000, 0x00400800) between the empty
    # exception table and __data_end, then padding. Nothing refers to them.
    ('.linker_data', 0x377AF0, 0x377B00),
]


def short_name(path):
    p = path.replace(B, '/')
    for pre in ('D:/usr/RpgUS/prog/', 'C:/CodeWarrior/'):
        if p.startswith(pre):
            p = p[len(pre):]
    if 'Msl/' in p:
        p = 'msl/' + p.rsplit('/', 1)[1]
    p = p.replace('PS2 Support/', 'mw/')
    return p.replace(' ', '_')


def is_header(name):
    if name.startswith('msl/'):
        return not name.endswith('.cpp')  # MSL template headers (vector, stdexcept)
    return name.endswith('.h')


def stem(name):
    """Object name without the source extension: 'source/camera.cpp' -> 'source/camera'."""
    base = name.rsplit('/', 1)[-1]
    if '.' in base:
        return name[:name.rindex('.')]
    return name


class Layout:
    def __init__(self, elf_path, orig_dir=None):
        self.data = open(elf_path, 'rb').read()
        self.secs = dwarf1.load_sections(self.data)
        main = next(s for n, s in self.secs if n == 'main')
        self.images = {'main': (MAIN_VRAM, self.data[main[4]:main[4] + main[5]])}
        orig_dir = orig_dir or os.path.dirname(elf_path)
        for ov, fn in PRG_FILES.items():
            p = os.path.join(orig_dir, fn)
            if os.path.exists(p):
                self.images[ov] = (OVL_VRAM, open(p, 'rb').read())
        self.syms = symbols(elf_path)
        self._read_units()
        self._build_order()

    # ---- DWARF ------------------------------------------------------------
    def _read_units(self):
        dbg = next(s for n, s in self.secs if n == '.debug')
        d = self.data[dbg[4]:dbg[4] + dbg[5]]
        self.units = []
        off = 0
        while off < len(d):
            length, tag, a = dwarf1.parse_die(d, off)
            if tag != dwarf1.TAG_compile_unit:
                off += length
                continue
            end = a.get(dwarf1.AT_sibling >> 4, len(d))
            u = {'name': short_name(a.get(dwarf1.AT_name >> 4, '?')),
                 'lo': a.get(dwarf1.AT_low_pc >> 4), 'hi': a.get(dwarf1.AT_high_pc >> 4), 'vars': [],
                 'off': off}
            p = off + length
            while p < end:
                l2, t2, a2 = dwarf1.parse_die(d, p)
                loc = a2.get(0x2)  # AT_location
                if t2 in (0x07, 0x0d) and isinstance(loc, bytes) and len(loc) == 5 and loc[0] == 3:
                    addr = struct.unpack_from('<I', loc, 1)[0]
                    if addr:
                        u['vars'].append(addr)
                p += l2
            self.units.append(u)
            off = end

    def _build_order(self):
        """Global object order: [{'name', 'sec', 'text': (lo, hi) or None}]."""
        # 1. Assign each unit to main/overlay. Overlay text restarts at 0x400880.
        sec_idx, last_lo = -1, 0
        seq = []
        for u in self.units:
            lo = u['lo']
            if lo is not None:
                if lo >= OVL_VRAM and (sec_idx == -1 or lo < last_lo - 0x1000):
                    sec_idx += 1
                last_lo = lo
            seq.append((OVERLAYS[sec_idx] if sec_idx >= 0 else 'main', u))

        # A file's data-only unit is not always next to its code (system.cpp's
        # sits before sysmem.cpp), so only files with no code keep the position
        # of their data unit; the rest have their variables merged into the code.
        text_sec = {u['name']: sec for sec, u in seq if u['lo'] is not None}
        moved_vars = defaultdict(list)
        moved_cus = defaultdict(list)
        kept = []
        for sec, u in seq:
            if u['lo'] is None and u['name'] in text_sec:
                moved_vars[(text_sec[u['name']], u['name'])] += u['vars']
                moved_cus[(text_sec[u['name']], u['name'])].append(u['off'])
            else:
                kept.append((sec, u))
        seq = kept

        # 2. Fold into objects: headers join the previous object; A,B,A means B was #included.
        objs = []
        for sec, u in seq:
            n = u['name']
            if objs and (is_header(n) or (objs[-1]['name'] == n and objs[-1]['sec'] == sec)):
                o = objs[-1]
            elif len(objs) >= 2 and objs[-2]['name'] == n and objs[-2]['sec'] == sec:
                inc = objs.pop()
                o = objs[-1]
                o['units'] += inc['units']
            else:
                o = {'name': n, 'sec': sec, 'units': []}
                objs.append(o)
            o['units'].append(u)
        for o in objs:
            pcs = [(u['lo'], u['hi']) for u in o['units'] if u['lo'] is not None]
            o['text'] = (min(p[0] for p in pcs), max(p[1] for p in pcs)) if pcs else None
            o['vars'] = [v for u in o['units'] for v in u['vars']] + moved_vars.get((o['sec'], o['name']), [])
            # DWARF compile-unit offsets that make up this object (for tools/dwarfdump.py)
            o['cus'] = [u['off'] for u in o['units']] + moved_cus.get((o['sec'], o['name']), [])
            del o['units']

        # Data-only files that open a section are listed at the end of the previous
        # one; move them when their variables lie outside that section's memory.
        ranges = {'main': (MAIN_VRAM, OVL_VRAM)}
        for ov in OVERLAYS:
            ph = self._overlay_memsz(ov)
            ranges[ov] = (OVL_VRAM, OVL_VRAM + ph)
        for i in range(len(objs) - 2, -1, -1):
            o, nxt = objs[i], objs[i + 1]
            if o['text'] is None and o['vars'] and o['sec'] != nxt['sec'] or \
                    (o['text'] is None and o['vars'] and nxt['text'] is None and nxt['sec'] != o['sec']):
                lo, hi = ranges[o['sec']]
                if not all(lo <= v < hi for v in o['vars']):
                    o['sec'] = nxt['sec']

        # 3. Insert non-debug objects of main's .text (SDK, runtime) at their address.
        msyms = [s for s in self.syms if s['sec'] == 'main']
        funcs = sorted((s['addr'], s['name']) for s in msyms if s['type'] == 'func')
        debug_lo = {o['text'][0] for o in objs if o['sec'] == 'main' and o['text']}
        extra = [(a, 'sdk/' + next((n for fa, n in funcs if fa >= a), 'unk'))
                 for a in sorted({s['addr'] for s in msyms if s['type'] == 'section' and s['name'] == '.text'})
                 if a not in debug_lo]
        extra += [(0x10B624, 'mw/runtime'), (0x169B00, 'source/dtmenu')]
        # The CodeWarrior runtime library (MSLGCC_PS2.LIB, no debug info) linked
        # after system.o carries its own std::exception RTTI and name string in
        # .rodata; nothing in system.cpp's code refers to them.
        extra_vars = {'mw/runtime': [s['addr'] for s in msyms
                                     if s['name'] in ('__RTTI__Q23std9exception', 'lit196')
                                     or s['addr'] == 0x3485E0]}
        for a, n in sorted(extra):
            i = next(i for i, o in enumerate(objs) if o['sec'] != 'main' or (o['text'] and o['text'][0] > a))
            objs.insert(i, {'name': n, 'sec': 'main', 'text': (a, a), 'vars': extra_vars.get(n, []), 'cus': []})
        # Text of every object runs to the start of the next one. An overlay's first
        # object also takes the alignment padding after the header.
        for sec in ['main'] + OVERLAYS:
            texts = [o for o in objs if o['sec'] == sec and o['text']]
            if sec == 'main':
                first, end = MAIN_VRAM, TEXT_END
            else:
                first, end = self.ovl_sym(sec, 'text_start'), self.ovl_sym(sec, 'text_end')
            texts[0]['text'] = (first, texts[0]['text'][1])
            for o, nxt in zip(texts, texts[1:] + [None]):
                o['text'] = (o['text'][0], nxt['text'][0] if nxt else end)

        keys = [(o['sec'], o['name']) for o in objs]
        dup = {k for k in keys if keys.count(k) > 1}
        assert not dup, f'non-contiguous objects: {dup}'
        self.objs = objs
        self.index = {k: i for i, k in enumerate(keys)}

    def ovl_sym(self, ov, what):
        """Linker symbol `_<overlay>_<what>`, e.g. ovl_sym('gcmn.prg', 'text_start')."""
        p = ov.split('.')[0]
        return next(s['addr'] for s in self.syms if s['sec'] == ov and s['name'] == f'_{p}_{what}')

    def ovl_sections(self, ov):
        """Per-object output sections of an overlay: [(name, lo, hi)].

        .data holds data, .rodata constants and (the game is built with -str
        readonly) string literals. .rodata starts where the owning file order
        restarts: found by assign_data, OVL_RODATA_START until then.
        """
        sinit = sorted(s['addr'] for s in self.syms if s['sec'] == ov and s['type'] == 'func'
                       and s['name'].startswith('__sinit_'))
        static_init = self.ovl_sym(ov, 'static_init')
        ro_end = sinit[0] if sinit else static_init
        ro = getattr(self, 'rodata_start', {}).get(ov, OVL_RODATA_START[ov])
        return [('.data', self.ovl_sym(ov, 'data_start'), ro),
                ('.rodata', ro, ro_end),
                ('.bss', self.ovl_sym(ov, 'bss_start'), self.ovl_sym(ov, 'bss_end'))]

    def _overlay_memsz(self, ov):
        """Memory size of an overlay from its program header (matched by order)."""
        phoff, = struct.unpack_from('<I', self.data, 0x1c)
        phnum, = struct.unpack_from('<H', self.data, 0x2c)
        ph = [struct.unpack_from('<8I', self.data, phoff + i * 32) for i in range(phnum)]
        return ph[1 + OVERLAYS.index(ov)][5]

    # ---- relocations ------------------------------------------------------
    def owner_of_text(self, sec, addr):
        if not hasattr(self, '_text_idx'):
            self._text_idx = defaultdict(list)
            for i, o in enumerate(self.objs):
                if o['text']:
                    self._text_idx[o['sec']].append((o['text'][0], o['text'][1], i))
            # __sinit_<file> static initializers sit after all code, but belong
            # to their file (often a data-only one).
            by_base = {}
            for i, o in enumerate(self.objs):
                by_base.setdefault((o['sec'], o['name'].rsplit('/', 1)[-1]), i)
            for sec_ in ['main'] + OVERLAYS:
                fs = sorted((s['addr'], s['addr'] + s['size'], s['name'][len('__sinit_'):])
                            for s in self.syms if s['sec'] == sec_ and s['type'] == 'func'
                            and s['name'].startswith('__sinit_'))
                for lo, hi, base in fs:
                    if (sec_, base) in by_base:
                        self._text_idx[sec_].append((lo, hi, by_base[(sec_, base)]))
            for v in self._text_idx.values():
                v.sort()
        rng = self._text_idx[sec]
        j = bisect.bisect_right(rng, (addr, 1 << 32, 0)) - 1
        if j >= 0 and rng[j][0] <= addr < rng[j][1]:
            return rng[j][2]
        return None

    def references(self):
        """Yield (section, where, target) for every relocation in every section."""
        for sec in ['main'] + OVERLAYS:
            rel = next((s for n, s in self.secs if n == '.rel' + sec), None)
            if rel is None or sec not in self.images:
                continue
            base, img = self.images[sec]
            word = lambda a: struct.unpack_from('<I', img, a - base)[0] if 0 <= a - base < len(img) - 3 else None
            his = {}
            for i in range(rel[5] // 8):
                off, info = struct.unpack_from('<II', self.data, rel[4] + i * 8)
                typ, si = info & 0xff, info >> 8
                s = self.syms[si]
                named = s['type'] in ('func', 'object', 'notype') and s['name']
                w = word(off)
                if w is None:
                    continue
                if typ == 2:      # R_MIPS_32: the word holds the final address
                    yield sec, off, w
                elif typ == 4:    # R_MIPS_26
                    yield sec, off, ((off + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                elif typ == 5:    # R_MIPS_HI16, resolved by the next LO16 of the same symbol
                    his.setdefault(si, []).append(off)
                elif typ == 6:    # R_MIPS_LO16
                    lo = w & 0xFFFF
                    lo -= (lo & 0x8000) << 1
                    pend = his.pop(si, [])
                    if pend:
                        hi = word(pend[0]) & 0xFFFF
                        t = ((hi << 16) + lo) & 0xFFFFFFFF
                        his[('last', si)] = hi
                        for h in pend:
                            yield sec, h, t
                        yield sec, off, t
                    elif ('last', si) in his:
                        yield sec, off, ((his[('last', si)] << 16) + lo) & 0xFFFFFFFF
                    elif named:
                        yield sec, off, s['addr']
                elif typ == 7:    # R_MIPS_GPREL16
                    imm = w & 0xFFFF
                    imm -= (imm & 0x8000) << 1
                    yield sec, off, GP + imm

    # ---- data assignment ----------------------------------------------------
    def main_data_items(self):
        """{addr: symbol} for named data in main's data sections."""
        return self.data_items('main', MAIN_DATA_SECTIONS[0][1], MAIN_DATA_SECTIONS[-1][2])

    def data_items(self, sec, lo, hi):
        """{addr: symbol} for named data of `sec` in [lo, hi)."""
        items = {}
        p = '_' + sec.split('.')[0] + '_'
        for s in self.syms:
            if s['sec'] == sec and s['name'] and s['type'] in ('object', 'notype', 'func') \
                    and lo <= s['addr'] < hi and not s['name'].startswith(p):
                if s['addr'] not in items or (s['size'] and not items[s['addr']]['size']):
                    items[s['addr']] = s
        return items

    def assign_main_data(self):
        """{section: [(start, obj_index)]} for main's per-object data sections."""
        return self.assign_data('main')

    def sections_of(self, sec):
        return MAIN_DATA_SECTIONS if sec == 'main' else self.ovl_sections(sec)

    def assign_data(self, target):
        """{section: [(start, obj_index)]} for the per-object data sections of `target`.

        Two passes over every target: the first uses references from code
        only; the second also counts references made from data (a table of
        string pointers, or an overlay file's .sdata in main pointing at its
        literals), credited to the owner the first pass gave that data.
        """
        if not hasattr(self, '_assigned'):
            cur = {t: self._assign(t, None) for t in ['main'] + OVERLAYS}
            # Repeat until stable: data that the first pass gave to the wrong
            # file (an unreferenced table, owned only through another table)
            # would otherwise keep crediting its strings to that file.
            for _ in range(4):
                owners = {t: self._run_index(t, runs) for t, runs in cur.items()}
                nxt = {t: self._assign(t, owners) for t in ['main'] + OVERLAYS}
                if nxt == cur:
                    break
                cur = nxt
            self._assigned = cur
        return self._assigned[target]

    def _run_index(self, target, runs):
        """[(start, end, obj)] covering the data sections of `target`."""
        out = []
        for name, lo, hi in self.sections_of(target):
            rs = runs[name]
            for (a, f), nxt in zip(rs, rs[1:] + [(hi, None)]):
                out.append((a, nxt[0], f))
        return sorted(out)

    def _data_owner(self, owners, sec, addr):
        rng = owners.get(sec, [])
        j = bisect.bisect_right(rng, (addr, 1 << 32, 0)) - 1
        if j >= 0 and rng[j][0] <= addr < rng[j][1]:
            return rng[j][2]
        return None

    def _assign(self, target, owners):
        secs = self.sections_of(target)
        lo_all = min(s[1] for s in secs)
        hi_all = max(s[2] for s in secs)
        items = self.data_items(target, lo_all, hi_all)
        starts = sorted(items)
        score = defaultdict(Counter)
        if not hasattr(self, '_refs'):
            self._refs = list(self.references())
        for sec, where, t in self._refs:
            o = self.owner_of_text(sec, where)
            if o is None and owners is not None:
                o = self._data_owner(owners, sec, where)
            if o is None:
                continue
            # Overlays share one address range: only their own files refer to them
            # (from the overlay itself, or from their .sdata in main).
            if target != 'main' and self.objs[o]['sec'] != target:
                continue
            if not (lo_all <= t < hi_all):
                continue
            j = bisect.bisect_right(starts, t) - 1
            if j < 0:
                continue
            a = starts[j]
            if not (a <= t < a + max(items[a]['size'], 4)):
                if j + 1 < len(starts) and starts[j + 1] - t < 16:
                    a = starts[j + 1]   # e.g. `buf - 1` lands in the padding before buf
                else:
                    a = t
                    items.setdefault(a, None)
            local = items.get(a) is not None and items[a]['bind'] == 0
            score[a][o] += 20 if local else 1
        for i, o in enumerate(self.objs):
            if target != 'main' and o['sec'] != target:
                continue
            w = 50 if not o['text'] else 3   # data-only files define what they list
            for v in o['vars']:
                score[v][i] += w
        own = {i for i, o in enumerate(self.objs) if o['sec'] == target}
        if target != 'main':
            secs = self._split_overlay_rodata(target, secs, items, score, own)
        result = {}
        for name, lo, hi in secs:
            addrs = sorted(a for a in set(items) | set(score) if lo <= a < hi)
            # Overlay objects only contribute to main's gp-relative and vtable sections.
            allowed = None if target == 'main' and name in ('.vtables', '.sdata', '.sbss') else own
            sc = score if allowed is None else {a: {f: v for f, v in c.items() if f in allowed}
                                                 for a, c in score.items()}
            path = self._monotone(addrs, sc, allowed)
            runs = []
            for a, f in zip(addrs, path):
                if not runs or runs[-1][1] != f:
                    runs.append((a, f))
            if runs and runs[0][0] != lo:
                runs[0] = (lo, runs[0][1])
            result[name] = runs
        self.data_score = score
        return result

    def _split_overlay_rodata(self, target, secs, items, score, own):
        """Find where an overlay's .rodata starts: the point where the owning
        file order restarts. .data and .rodata are each in link order, so the
        best split maximizes the two monotone assignments' total score. Ties go
        to the address nearest OVL_RODATA_START."""
        (dn, dlo, _), (rn, _, rhi) = secs[0], secs[1]
        addrs = sorted(a for a in set(items) | set(score) if dlo <= a < rhi)
        sc = {a: {f: v for f, v in c.items() if f in own} for a, c in score.items()}
        fwd = self._monotone_prefix(addrs, sc, own)
        F = len(self.objs)
        rev = {a: {F - 1 - f: v for f, v in c.items()} for a, c in sc.items()}
        bwd = self._monotone_prefix(addrs[::-1], rev, {F - 1 - f for f in own})[::-1]
        # cut before addrs[k]: .data = addrs[:k], .rodata = addrs[k:]
        hint = OVL_RODATA_START[target]
        best = None
        for k in range(1, len(addrs)):
            if addrs[k] % 8:
                continue
            total = fwd[k - 1] + bwd[k]
            key = (total, -abs(addrs[k] - hint))
            if best is None or key > best[0]:
                best = (key, addrs[k])
        cut = best[1]
        self.rodata_start = getattr(self, 'rodata_start', {})
        self.rodata_start[target] = cut
        return [(dn, dlo, cut), (rn, cut, rhi)] + secs[2:]

    def _monotone_prefix(self, addrs, score, allowed):
        """Best monotone-assignment score of each prefix addrs[:i+1]."""
        F = len(self.objs)
        NEG = -1e18
        best = [0.0 if f in allowed else NEG for f in range(F)]
        out = []
        for a in addrs:
            s = score.get(a, {})
            m = NEG
            nb = [NEG] * F
            for f in range(F):
                if best[f] > m:
                    m = best[f]
                if f in allowed:
                    nb[f] = m + s.get(f, 0)
            best = nb
            out.append(max(best))
        return out

    def _monotone(self, addrs, score, allowed=None):
        F = len(self.objs)
        NEG = -1e18
        best = [0.0 if allowed is None or f in allowed else NEG for f in range(F)]
        back = []
        for a in addrs:
            s = score.get(a, {})
            nb, bk = [NEG] * F, [0] * F
            m, mi = NEG, 0
            for f in range(F):
                if best[f] > m:
                    m, mi = best[f], f
                if allowed is not None and f not in allowed:
                    continue
                nb[f] = m + s.get(f, 0)
                bk[f] = mi
            best = nb
            back.append(bk)
        f = max(range(F), key=lambda i: (best[i], -i))
        path = []
        for bk in reversed(back):
            path.append(f)
            f = bk[f]
        return path[::-1]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('elf')
    ap.add_argument('--dump')
    args = ap.parse_args()
    L = Layout(args.elf)
    data = L.assign_main_data()
    out = open(args.dump, 'w', newline='\n') if args.dump else sys.stdout
    out.write('# main .text\n')
    for o in L.objs:
        if o['sec'] == 'main' and o['text']:
            out.write(f"{o['text'][0]:08x} {o['name']}\n")
    for name, runs in data.items():
        out.write(f'# main {name}\n')
        for a, f in runs:
            out.write(f"{a:08x} {L.objs[f]['sec']}:{L.objs[f]['name']}\n")


if __name__ == '__main__':
    main()
