#!/usr/bin/env python3
"""Generate build.ninja for the .hack//Infection decomp.

Run inside WSL/Linux:
    python3 configure.py          # write build.ninja
    python3 configure.py --split  # re-run splat first (regenerates asm/)
    ninja                         # build and verify against orig/
"""
import argparse, glob, os, subprocess, sys

ROOT = os.path.dirname(os.path.abspath(__file__))
CROSS = 'mips-linux-gnu-'
VENV_BIN = os.path.join(ROOT, '.venv', 'bin')

AS_FLAGS = '-EL -march=r5900 -mabi=o64 -G0 -no-pad-sections -Iinclude'

TARGETS = {
    # name: (splat config, original file the build must match)
    'main': ('config/main.yaml', 'orig/main.bin'),
    'gcmn': ('config/gcmn.yaml', 'orig/GCMN.PRG'),
    'demo': ('config/demo.yaml', 'orig/DEMO.PRG'),
    'desktop': ('config/desktop.yaml', 'orig/DESKTOP.PRG'),
    'toppage': ('config/toppage.yaml', 'orig/TOPPAGE.PRG'),
}


def tool(name):
    p = os.path.join(VENV_BIN, name)
    return p if os.path.exists(p) else name


def run_splat(cfg):
    subprocess.check_call([tool('splat'), 'split', cfg], cwd=ROOT)


def write_ninja(out):
    w = []
    w.append('ninja_required_version = 1.10\n')
    w.append(f'cross = {CROSS}\n')
    w.append(f'asflags = {AS_FLAGS}\n\n')
    # GAS forces 16-byte alignment on MIPS .text/.data/.bss, but the original
    # objects are packed tighter. Every split piece already ends where the next
    # one starts (padding included), so drop the section alignment to 1.
    realign = ' '.join(f'--set-section-alignment {s}=1'
                       for s in ('.text', '.data', '.rodata', '.sdata', '.sbss', '.bss'))
    w.append(f'realign = {realign}\n\n')
    w.append('rule as\n  command = ${cross}as $asflags -o $out $in && ${cross}objcopy $realign $out\n'
             '  description = AS $in\n\n')
    w.append('rule bin\n  command = printf \'.section .data\\n.incbin "%s"\\n\' $in | ${cross}as $asflags -o $out - && ${cross}objcopy $realign $out'
             '\n  description = BIN $in\n\n')
    w.append('rule ld\n  command = ${cross}ld -EL -T $ldscript $ldextra -Map $map --no-check-sections -o $out\n'
             '  description = LD $out\n\n')
    w.append('rule objcopy\n  command = ${cross}objcopy -O binary $in $out\n  description = OBJCOPY $out\n\n')
    w.append('rule check\n  command = cmp $in $expected && echo "$name: OK (matches $expected)" > $out '
             '|| (echo "$name: MISMATCH vs $expected" && exit 1)\n  description = CHECK $name\n\n')

    checks = []
    for name, (cfg, expected) in TARGETS.items():
        objs = []
        for s in sorted(glob.glob(f'asm/{name}/**/*.s', recursive=True)):
            o = f'build/{s}.o'
            w.append(f'build {o}: as {s}\n')
            objs.append(o)
        for b in sorted(glob.glob(f'assets/{name}/**/*.bin', recursive=True)):
            if '.textbin.' in b:  # included by its own .s via .incbin
                continue
            o = f'build/{b}.o'
            w.append(f'build {o}: bin {b}\n')
            objs.append(o)
        ld = f'build/{name}.ld'
        extra = [f'build/undefined_syms_auto_{name}.txt', f'build/undefined_funcs_auto_{name}.txt']
        elf, binf = f'build/{name}.elf', f'build/{name}.bin'
        w.append(f'build {elf} | build/{name}.map: ld {ld} {" ".join(extra)} | {" ".join(objs)}\n')
        w.append(f'  ldscript = {ld}\n  ldextra = {" ".join("-T " + e for e in extra)}\n  map = build/{name}.map\n')
        w.append(f'build {binf}: objcopy {elf}\n')
        ok = f'build/{name}.ok'
        w.append(f'build {ok}: check {binf} | {expected}\n  expected = {expected}\n  name = {name}\n\n')
        checks.append(ok)
    w.append(f'build check: phony {" ".join(checks)}\n')
    w.append('default check\n')
    with open(out, 'w', newline='\n') as f:
        f.writelines(w)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--split', action='store_true', help='run splat before generating')
    args = ap.parse_args()
    os.chdir(ROOT)
    for name, (cfg, expected) in TARGETS.items():
        if not os.path.exists(expected):
            sys.exit(f'missing {expected}: run tools/extract.py <iso> orig first')
        if args.split or not os.path.isdir(f'asm/{name}'):
            run_splat(cfg)
    write_ninja('build.ninja')
    print('wrote build.ninja')


if __name__ == '__main__':
    main()
