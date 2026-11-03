# .hack//Infection (USA) decompilation

A work-in-progress decompilation of **.hack//Infection** (PS2, SLUS-202.67, CyberConnect2 / Bandai, 2002).
The goal is C/C++ source that compiles back to byte-identical game files and, eventually, a matching ISO.

## Status

| Target | Size | State |
|---|---|---|
| `SLUS_202.67` `main` section | 2.5 MB | Splits into asm and rebuilds **byte-identical** |
| `GCMN.PRG` overlay | 3.0 MB | Not split yet |
| `DESKTOP.PRG` overlay | 420 KB | Not split yet |
| `TOPPAGE.PRG` overlay | 170 KB | Not split yet |
| `DEMO.PRG` overlay | 60 KB | Not split yet |

No functions are decompiled to C++ yet.

## What we know about the binary

- **Compiler:** `MW MIPS C Compiler (2.4.1.01)`, CodeWarrior for PlayStation 2 2.4 (front end 4.2.5). The game is C++.
- **The retail ELF was shipped unstripped.** It contains:
  - a full symbol table: about 9,500 symbols in `main`, 5,400 named functions across main + overlays (C++-mangled, Metrowerks style)
  - DWARF 1.1 debug info (`.debug`, `.line`): original source paths (`D:\usr\RpgUS\prog\source\*.cpp`), function ranges, types and line numbers
  - relocation sections for `main` and all four overlays
  - section symbols that mark each library object's start, even where there is no debug info
- `docs/source_files.txt` lists the original source files in link order with address ranges, recovered from the debug info. `docs/source_files_funcs.txt` adds every function in each file.
- Overlays (`DATA/*.PRG`) all load at `0x400800`. Each has a 0x40-byte `MWo3` header followed by the loaded bytes.

### `main` layout

| VRAM | Contents |
|---|---|
| `0x100000–0x1DAC80` | `.text` (game code, then SCE libraries and MSL runtime) |
| `0x1DAC80–0x2F7200` | `.vutext` (VU microcode and DMA data) |
| `0x2F7200–0x348800` | `.data` |
| `0x348800–0x375740` | `.rodata` |
| `0x375740–0x375970` | `__sinit_*` static initializers |
| `0x375970–0x378880` | static-init table, vtables, exception tables |
| `0x378880–0x400800` | `.bss` (`_gp = 0x37FAF0`) |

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

A successful build prints `main: OK (matches orig/main.bin)`.

## Layout

```
config/            splat configs and symbol files (generated from the ELF, then hand-edited)
docs/              recovered source file map
include/macro.inc  assembler macros used by the generated asm
tools/             extract.py, dwarf1.py, elf_symbols.py, gen_splat_symbols.py
configure.py       writes build.ninja
asm/, assets/, build/, orig/   generated or game data (not committed)
```

## Tools

- `tools/extract.py <iso> orig`: pulls the ELF and overlays out of the ISO and slices `main.bin`.
- `tools/dwarf1.py <elf> [--files] [--funcs]`: reads the DWARF 1.1 debug info.
- `tools/gen_splat_symbols.py`: turns the ELF symtab into a splat `symbol_addrs` file. C++ names are sanitized for the assembler; `config/symbol_addrs_main.names.tsv` maps them back to the original mangled names.

## Roadmap

1. Split `main` per original source file using `docs/source_files.txt` and the section symbols.
2. Split the four overlays the same way.
3. Get the MWCC 2.4.1.01 compiler running (wibo or wine) and set up objdiff.
4. Decompile, starting with small leaf functions. The DWARF info gives real types, struct layouts and local variable names.
5. Rebuild the full ELF (including symbol and debug sections) and the ISO.
