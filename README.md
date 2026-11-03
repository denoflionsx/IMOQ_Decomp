# .hack//Infection (USA) decompilation

A work-in-progress decompilation of **.hack//Infection** (PS2, SLUS-202.67, CyberConnect2 / Bandai, 2002).
The goal is C/C++ source that compiles back to byte-identical game files and, eventually, a matching ISO.

## Status

| Target | Size | State |
|---|---|---|
| `SLUS_202.67` `main` section | 2.5 MB | 687 pieces across its original object files; rebuilds **byte-identical** |
| `GCMN.PRG` overlay | 3.0 MB | 363 pieces; rebuilds **byte-identical** |
| `DESKTOP.PRG` overlay | 420 KB | 53 pieces; rebuilds **byte-identical** |
| `TOPPAGE.PRG` overlay | 170 KB | 8 pieces; rebuilds **byte-identical** |
| `DEMO.PRG` overlay | 60 KB | 20 pieces; rebuilds **byte-identical** |

No functions are decompiled to C++ yet.

## What we know about the binary

- **Compiler:** `MW MIPS C Compiler (2.4.1.01)`, CodeWarrior for PlayStation 2 2.4 (front end 4.2.5). The game is C++.
- **The retail ELF was shipped unstripped.** It contains:
  - a full symbol table: about 9,500 symbols in `main`, 5,400 named functions across main + overlays (C++-mangled, Metrowerks style)
  - DWARF 1.1 debug info (`.debug`, `.line`): original source paths (`D:\usr\RpgUS\prog\source\*.cpp`), function ranges, types and line numbers
  - relocation sections for `main` and all four overlays
  - section symbols that mark each library object's start, even where there is no debug info
- Overlays (`DATA/*.PRG`) all load at `0x400800`. Each file is loaded whole, including its 0x40-byte `MWo3` header (id, load address, text/data/bss sizes, static-init table range, name).
- The overlays' vtables, small data (`.sdata`/`.sbss`) and gp-relative variables live in **`main`**, after main's own objects. Main and all overlays were linked in one link.

### `main` layout

| VRAM | Output section | Contents |
|---|---|---|
| `0x100000–0x1DAC80` | `.text` | game system code, MW runtime, Sony SDK, then game code |
| `0x1DAC80–0x2F7200` | `.vutext` | VU microcode and DMA data (7 objects) |
| `0x2F7200–0x348480` | `.data` | |
| `0x348480–0x375100` | `.rodata` | |
| `0x375100–0x375970` | | `__sinit_*` static initializers |
| `0x375970–0x3759A0` | | `__static_init` table |
| `0x3759A0–0x377AF0` | | vtables (main objects, then overlay objects) |
| `0x377AF0–0x378880` | `.sdata` | main, then overlays (`_gp = 0x37FAF0`) |
| `0x378880–0x378E80` | `.sbss` | main, then overlays |
| `0x378E80–0x400780` | `.bss` | |
| `0x400780–0x400800` | | common symbols (`errno`, ...) |

### Overlay layout

Every overlay has the same shape, described by its linker symbols (`_gcmn_text_start`, `_gcmn_data_end`, ...):

| Range | Contents |
|---|---|
| `0x400800�0x400840` | `MWo3` header |
| `_X_text_start�_X_text_end` | `.text` |
| `_X_data_start�` | `.data` (data and string literals) |
| then | `.rodata` (constants), starting at the first file-order restart |
| then | `__sinit_*` code and the `__static_init` table, up to `_X_data_end` (= end of file) |
| `_X_bss_start�_X_bss_end` | `.bss` |

The overlays' vtables, `.sdata` and `.sbss` are in `main` (see above).

### How the file split was recovered

`tools/filemap.py` combines three sources:

1. **Debug units.** MWCC emits one DWARF unit per function, plus one data-only unit per file, in link order. That gives the order of every object, including data-only table files such as `datatbl.cpp`. `#include`d `.cpp` files (e.g. `anmctrl.cpp` inside `libccs.cpp`) and header inlines are folded into their parent object.
2. **Section symbols** mark the start of every non-debug object (Sony SDK, MW runtime).
3. **Relocations** from main and all overlays show which code references each data item. A forward-only assignment per output section (objects never go backwards in link order) then places each data item in a file. File-local symbols weigh 20× more than globals.

The result is in `docs/<target>_split.txt`. All `.text` boundaries are exact. For data, most boundaries are pinned by references (369 of 425 in main). Where unreferenced items sit between two files, those items may belong to the neighbouring file. Compiling those files will settle it. For overlay data, only references from the same overlay count, because the overlays share one address range.

## Setup

You need your own copy of the game. Builds run in **WSL/Linux**.

1. Put `Dot Hack Part 1 - Infection (USA).iso` in the repo root (SHA-1 `b0956193524f51a704a3057f91346c2d2528020c`).
2. Install MIPS binutils (Ubuntu: `sudo apt install binutils-mips-linux-gnu`).
3. Create the Python environment and extract the game files:

```bash
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
```

```bash
.venv/bin/python tools/extract.py "Dot Hack Part 1 - Infection (USA).iso" orig
```

4. Split and build:

```bash
.venv/bin/python configure.py --split && .venv/bin/ninja
```

A successful build writes `main: OK (matches orig/main.bin)` and the same for each overlay into `build/<target>.ok`. If one doesn't match, `tools/bindiff.py build/main.bin orig/main.bin --map build/main.map` shows where and in which object.

## Layout

```
config/            splat configs and symbol files
docs/              recovered source file map and per-object split
include/macro.inc  assembler macros used by the generated asm
tools/             extraction, DWARF, symbol and layout tools
configure.py       writes build.ninja
asm/, assets/, build/, orig/   generated or game data (not committed)
```

## Tools

- `tools/extract.py <iso> orig`: pulls the ELF and overlays out of the ISO and slices `main.bin`.
- `tools/dwarf1.py <elf> [--files] [--funcs]`: reads the DWARF 1.1 debug info.
- `tools/gen_splat_symbols.py <elf>`: turns the ELF symtab into splat `symbol_addrs` files for main and each overlay. C++ names are sanitized for the assembler and kept unique across all five files; `config/symbol_addrs_<target>.names.tsv` maps them back to the original mangled names.
- `tools/filemap.py`: recovers the object order and per-object data layout.
- `tools/gen_configs.py <elf> [targets]`: writes `config/<target>.yaml` and `docs/<target>_split.txt` from that layout. Edit the generator, not the yaml.
- `tools/bindiff.py`: shows differing ranges between two binaries and the object each falls in.

Build notes: the assembler runs with `-march=r5900 -mabi=o64` (o32 register names with 64-bit registers). Every object's section alignment is reset to 1 after assembling, because GAS forces 16-byte alignment and the original objects are packed tighter.

## Roadmap

1. ~~Split `main` per original source file.~~
2. ~~Split the four overlays the same way.~~
3. Get the MWCC 2.4.1.01 compiler running (wibo or wine) and set up objdiff.
4. Decompile, starting with small leaf functions. The DWARF info gives real types, struct layouts and local variable names.
5. Rebuild the full ELF (including symbol and debug sections) and the ISO.
