# .hack//Infection (USA) decompilation

A work-in-progress decompilation of **.hack//Infection** (PS2, SLUS-202.67, CyberConnect2 / Bandai, 2002).
The goal is C/C++ source that compiles back to byte-identical game files and, eventually, a matching ISO.

## Status

| Target | Size | State |
|---|---|---|
| `SLUS_202.67` `main` section | 2.5 MB | 709 pieces across its original object files; rebuilds **byte-identical** |
| `GCMN.PRG` overlay | 3.0 MB | 373 pieces; rebuilds **byte-identical** |
| `DESKTOP.PRG` overlay | 420 KB | 65 pieces; rebuilds **byte-identical** |
| `TOPPAGE.PRG` overlay | 170 KB | 10 pieces; rebuilds **byte-identical** |
| `DEMO.PRG` overlay | 60 KB | 22 pieces; rebuilds **byte-identical** |

Decompiled: 1,296 of 5,420 functions (23.91%; 13.95% of the code by size). Which files are linked from C++ and which are still objdiff-only is in `config/units.txt`; functions that don't match yet are marked `NONMATCHING` in their source. `ninja report` prints current numbers.

## What we know about the binary

- **Compiler:** the ELF says `MW MIPS C Compiler (2.4.1.01)`, but that is the code generator's internal version; CodeWarrior PS2 2.4, 3.0 and 3.0.1 all stamp it. Testing real functions shows the game was built with **CodeWarrior PS2 3.0.1** (2.4 emits different code). The build's `mwccps2.exe` is byte-identical to the one in the CodeWarrior PS2 3.01 install. Three files not decompiled yet (`source/entctrl`, `source/personal`, `system/ungzip`) look like 3.0.3 output. The game is C++.
- **Flags:** `-g -Cpp_exceptions off -RTTI off -str readonly`, with optimization chosen per file in `config/units.txt`. Most files need `-O2,p -inline auto`, and the data-table files `-O2`. `system.cpp` is `-O2,p -inline auto` with `#pragma optimization_level 4` after its first header: inline functions from headers keep the command line's level, as in the game.
- **Libraries:** the Sony SDK (2.4.x), the CodeWarrior runtime (`MSLGCC_PS2.LIB`) and MSL's `iostream.o` are the shipped library objects, unchanged. They stay as assembly.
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
| `0x400800–0x400840` | `MWo3` header |
| `_X_text_start–_X_text_end` | `.text` |
| `_X_data_start–` | `.data` (data and string literals) |
| then | `.rodata` (constants), starting at the first file-order restart |
| then | `__sinit_*` code and the `__static_init` table, up to `_X_data_end` (= end of file) |
| `_X_bss_start–_X_bss_end` | `.bss` |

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
3. Download the compiler, wibo and objdiff into `tools/bin/` (add `--gui` for the Windows objdiff GUI):

```bash
sh tools/download_tools.sh --gui
```

4. Create the Python environment and extract the game files:

```bash
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
```

```bash
.venv/bin/python tools/extract.py "Dot Hack Part 1 - Infection (USA).iso" orig
```

5. Split and build:

```bash
.venv/bin/python configure.py --split && .venv/bin/ninja
```

A successful build writes `main: OK (matches orig/main.bin)` and the same for each overlay into `build/<target>.ok`. If one doesn't match, `tools/bindiff.py build/main.bin orig/main.bin --map build/main.map` shows where and in which object.

## Decompiling

1. Pick a file from `docs/<target>_split.txt` and create `src/<unit>.cpp` under its original path, e.g. `src/source/camera.cpp`. Work from:
   - the assembly: `asm/<target>/<unit>.s` (and `asm/<target>/data/<unit>.*.s` for its data);
   - the debug-info dump `docs/dwarf/<unit>.h`: the classes it uses with member offsets, the globals it defines and uses, and every function's exact signature with its parameter and local variable names and registers. Matching usually depends on using the real types and declaring locals the way the original did. `docs/dwarf/types.h` has every named type once.
2. Re-run `configure.py`. Every file in `src/` is compiled with the game's compiler and gets an objdiff unit.
3. Compare. Any of:
   - **asm-differ**, for working on one function: `.venv/bin/python tools/asmdiff.py <mangled name> -mw`. It rebuilds the object (`-m`) and re-diffs whenever a source file changes (`-w`). Rows are aligned with the Levenshtein algorithm (minimal edit distance; the wrapper always passes `--algorithm levenshtein` and runs with the project's Python, which has the module); `r` marks register-only differences, `i` immediate/symbol differences, `<`/`>` missing or extra instructions. `CURRENT (0)` means the function matches. Settings are in `diff_settings.py`.
   - **objdiff**: open `tools/bin/objdiff.exe` in the repo root (it reads `objdiff.json` and rebuilds through WSL).
   - **`tools/matchfunc.py build/main/src/<unit>.o`** for a quick yes/no on every function in a file. Its `--show` view compares position by position without realigning, so one inserted instruction makes everything after it look different. Use asm-differ or objdiff to see what really changed.
4. If the code is right but scheduling or register use differs, check the file's flags in `config/units.txt` first: most files are `-O2,p -inline auto`, data-table files `-O2`, and an unlisted file defaults to `-O4,p`. **[docs/MATCHING.md](docs/MATCHING.md) collects what has made functions match**, by symptom: register colouring and declaration order, inline argument binding, the float-constant "stale byte" problem and knobs, switch and branch shapes, literals in `NON_MATCHING` attempts, C++ layout and debug info. The essentials:
   - **Declare locals in the reverse of the debug dump's order.** `tools/permute_decls.py <file.cpp> <mangled name>` tries every order of the declarations marked `// @perm` and reports the best (120 orders take about a minute).
   - **Small inlines decide evaluation order and registers.** Arguments are bound right to left, an object-first setter loads the object before the value, and a local the game's debug info has in `$v0` was a copy of a temp (usually an inline's result).
   - **`-inline auto` only inlines functions of at most 15 statements** defined earlier in the file.
   - **Float-argument load order** depends on an uninitialized byte in the compiler's parse nodes, so an unrelated edit earlier in a file, or in a header it includes, can change it. Run the full check after every header change.
   - **Block-scoped locals.** When the dump lists a name twice (`size`, `free` in `_ccFree`), the original declared it in separate `{ }` blocks.
   - **Shared error paths.** `_ccMalloc` only matched once both "out of memory" branches shared one halt block (`goto halt`). A tell: in the original assembly, one error path jumps into another branch's code.
   - **The `nop` after the fatal-error store** (`sw $zero, 0($zero)`) comes from the original's halt macro; `ccHalt()` in `include/cchalt.h` reproduces it.
5. A function that won't match yet stays as its original assembly (`CLAUDE.md`, "Nonmatching"):
   ```cpp
   #ifdef NON_MATCHING
   // ...C body...
   #else
   INCLUDE_ASM("asm/nonmatchings/<unit>/<mangled name>.s")
   #endif
   ```
   with `#include "include_asm.h"`. The file can then be linked while that function is unfinished. `configure.py` compiles it with `NON_MATCHING`, and `tools/graft.py` replaces the function's code in that object with the original's (`tools/extract_func.py` copies it out of the split assembly). The C attempt still emits the literals and jump tables the function owns, at their places in the file's `.rodata`; the graft pairs the game's literals with ours in order of first use and gives the jump tables the original case offsets. So the attempt has to use the same literals as the original. An `INCLUDE_ASM` line without a C attempt is linked from its own assembled object instead, between the compiled functions in the original order. **Such a function can't own literals**: every function that has a local array initializer, a string or a jump table needs a C attempt, even a rough one, or the file's `.rodata` comes out short.
6. When the file's data and every function not kept as `INCLUDE_ASM` match, set it to `link` in `config/units.txt`. The game is then linked from the compiled object, and `ninja` proves it still matches byte for byte.

`ninja report` writes objdiff's progress report to `build/report.json`.

### How C++ objects are linked

- MWCC puts every function in its own `.text` section, static initializers in `.init`, the init table in `.ctor` and vtables in `.vtables`. The split names pieces to match (`<unit>.sinit.s`, `<unit>.vt.data.s`).
- `tools/mwfix.py` retypes MWCC's vendor debug sections and relabels the ABI as O64. Without that, GNU binutils refuses the objects. The untouched compiler output is kept as `*.raw.o`. For linking, data sections a unit doesn't own in its target are removed and their symbols left undefined (`--extern-section`): an overlay file's vtables live in main's data, so the overlay takes them from main. File-local data held by another target (each DESKTOP file's own `STR_*` statics in main's `.sdata`) is made absolute at its original address instead (`--abs-syms`, written by `configure.py` from the owning target's symbols).
- `configure.py` copies splat's linker script and points a linked file's sections at its compiled object (`build/<target>.link.ld`). A file with `INCLUDE_ASM` functions gets one line per function: `mwfix.py --name-text-sections` names each compiled function's section `.text.<name>`.
- Each assembly piece gets the alignment of its original address, so compiled objects and assembly can sit side by side.
- Assembler-safe and real C++ names are bridged with `PROVIDE()` aliases (`build/<target>.aliases.ld`).
- objdiff target objects (`build/<target>/target/<unit>.o`) combine all of a file's pieces, with MWCC's section names and the real symbol names (`tools/unsanitize.py`).

A linked file's `__sinit_*` code comes from its compiled object. The shared `__static_init` table (`.ctor`) is still one assembly piece.

### Combined compiles

The game's `system.cpp` was one compile that `#include`d twelve other system files' sources (its debug info has one file-level unit for all of main `0x100370`–`0x10B624`). The decomp builds it the same way: `src/system/system.cpp` includes `sysmem.cpp` … `syspcm.cpp` in the game's order (found through `-Isrc`). `config/combined.txt` lists the members, so `configure.py` gives all their split pieces to the one object, keeps each member's functions at their original places, and places each data section once. Only that compile produces the debug menus' vtables, the static initializer and the data in the game's layout. Each global is defined in the file the game had it in, because data order follows the include order.

system.cpp starts with `libcc3d.h` and `sysdl.h` under `#pragma sym off`, then `#pragma optimization_level 4` before the includes. The command line is `-O2,p`, so the inline bodies in those two headers (`ccLight::CheckRange`, `ccDrawPacketCtrl::AddPacketBack`) compile unscheduled and without debug-info entries, as in the game. `libcc3d.cpp` likewise includes `shadow.cpp` at its end.

## Layout

```
config/            splat configs, symbol files, units.txt (which src files link, and their flags), combined.txt (compiles that include other files)
docs/              recovered source file map, per-object split; dwarf/ is the generated debug-info dump
include/           shared C++ headers (game classes under source/ and system/, Sony SDK subsets) and assembler macros
src/               decompiled C++, under the original source paths
tools/             extraction, DWARF, symbol, layout and matching tools
configure.py       writes build.ninja and objdiff.json
asm/, assets/, build/, orig/, tools/bin/   generated, game data or downloaded tools (not committed)
```

## Tools

- `tools/extract.py <iso> orig`: pulls the ELF and overlays out of the ISO and slices `main.bin`.
- `tools/dwarf1.py <elf> [--files] [--funcs]`: reads the DWARF 1.1 debug info.
- `tools/gen_splat_symbols.py <elf>`: turns the ELF symtab into splat `symbol_addrs` files for main and each overlay. C++ names are sanitized for the assembler and kept unique across all five files; `config/symbol_addrs_<target>.names.tsv` maps them back to the original mangled names.
- `tools/filemap.py`: recovers the object order and per-object data layout from the debug info and the game's relocations, including references from static initializers and from data. An overlay's `.rodata` starts where the owning file order restarts.
- `tools/gen_configs.py <elf> [targets]`: writes `config/<target>.yaml` and `docs/<target>_split.txt` from that layout. Edit the generator, not the yaml.
- `tools/bindiff.py`: shows differing ranges between two binaries and the object each falls in.
- `tools/matchfunc.py <obj> [--show]`: compares each function in a compiled object with the original, ignoring relocated fields (position by position). It doesn't list `static` functions; the full build's byte compare covers those.
- `tools/tu_score.py [--funcs target:unit]`: ranks the files not started yet by predicted effort (the formula in `CLAUDE.md`), or one file's functions. Members of a combined compile count only their remaining `INCLUDE_ASM` functions.
- `tools/dwarf_class.py <class> ...`: prints compilable C++ for classes from `docs/dwarf/types.h` and everything they contain by value, with a compile-time size check per class (16-byte-aligned `float[4]` members become `sceVu0FVECTOR`).
- `tools/gen_table.py <target> <variable> <field types> [count]`: prints C++ initializers for a data table from the game's bytes; pointers become exact string literals or the name of the variable they point at.
- `tools/extract_func.py <unit asm> <function> <out.s>`: copies one function out of a file's split assembly for `INCLUDE_ASM` (run by the build).
- `tools/asmdiff.py <function> [diff.py options]`: runs asm-differ on the function's compiled object against its original (`build/<target>/target/<unit>.o`).
- `tools/dwarfdump.py <elf>`: writes `docs/dwarf/` (run automatically by `configure.py` when missing; not committed). Notes on what MWCC's DWARF 1.1 does and doesn't record:
  - `const`/`volatile` and unnamed parameters are missing, so signatures come from the demangled symbol name, with parameter names from the debug info. A `// debug info names:` note marks functions where the counts differ.
  - Register 2 on a parameter means "still in its argument register"; vendor opcode `0x80` is a float register; fundamental type `0xa510` is the 128-bit `u_long128`.
  - Variables are often described in another file's units. A file's dump lists every global whose address lies in that file's data (from the split) as defined there.
  - Bitfields show DWARF's raw `bit_offset`; member order is what matters for matching.
- `tools/mwfix.py`, `tools/unsanitize.py`: object fix-ups used by the build (see above).
- `tools/permute_decls.py`: brute-forces the declaration order of a function's locals (see Decompiling).
- Compiler behaviour: [docs/MATCHING.md](docs/MATCHING.md) is the practical guide. The full rules, with the probes and decompiled compiler code behind them, are in the compiler-decomp project (`MQCompiler_Decomp`, `docs/QUIRKS.md`), which also answers this project's open questions (`questions/` → `answers/`, with patches in `tools/imoq/fixes/`). [docs/mwcc/README.md](docs/mwcc/README.md) covers what disassembling `mwccps2.exe` showed (pass order, all pragmas, NOP insertion rules, how register coalescing decides, opcode latencies) and the tools for it (`tools/try_pragmas.py`, `tools/mwcc_opcodes.py`, `tools/pe_strings.py`, `tools/pe_xref.py`).
- `tools/dwarfcmp.py build/<target>/src/<unit>.raw.o`: compares each function's parameters and locals (names, order, nesting, coarse types) in our object's debug info with the game's. Code can match while these differ, and a byte-identical ELF needs both. Status: every linked file matches except a few non-matching functions' locals in `desktop:source/acces`, `desktop:source/audio` and `main:system/system`.
- `tools/decompme.py <function>`: writes a decomp.me scratch bundle to `build/decompme/<function>/` (target asm, self-contained context, current source, compiler and flags). decomp.me also has `mwcps2-3.0.3-020716`, a build closer to the game's date that the project hasn't been able to test locally.
- `tools/download_tools.sh`: fetches the pinned compiler, wibo and objdiff releases.

Build notes: the assembler runs with `-march=r5900 -mabi=o64` (o32 register names with 64-bit registers). GAS forces 16-byte section alignment, but the original objects are packed tighter, so each assembled piece gets the alignment of its original address, capped at 16.

## Roadmap

1. ~~Split `main` per original source file.~~
2. ~~Split the four overlays the same way.~~
3. ~~Get the compiler running and set up objdiff.~~
4. ~~Write a DWARF type dumper.~~
5. Decompile, starting with small leaf functions and moving shared classes from `docs/dwarf/` into headers under `include/` (like `include/system/sysmem.h`). Headers never go in `src/`.
6. Rebuild the full ELF (including symbol and debug sections) and the ISO.
