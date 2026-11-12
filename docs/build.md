# Building

Use Linux x86-64 or WSL and Python 3.12+. Setup installs the pinned toolchain and
analysis tools. asm-differ also needs GNU MIPS objdump 2.42 or newer:

```sh
git submodule update --init --recursive
sudo apt install python3-venv binutils-mips-linux-gnu cpp p7zip-full less libc6-i386
python3 -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
python tools/setup.py
```

Setup verifies installed downloads and preserves unchanged extracted files.
It installs MWCC 3.0 / 3.0.1 and EE GCC 2.96-ee-001003-1 / 2.9-ee-991111-01; source units
select their compiler in `configure.py`. Additional pinned 2.9-ee-991111
archives supply the assembler variants used by units such as `floorf` and
`kputchar`; the DTL-S13010 variant includes its Linux loader/runtime. The C++
runtime uses MWCC 3.0; game units use 3.0.1. GCC profiles include their
matching EE assembler; `GCC_AS_VERSIONS` can select another pinned assembler
independently.

Original assembly sources, `src/**/*.S`, use the `gas` segment type from
`tools/splat_ext/`. EE `cpp` preprocesses them in assembler mode, and the
`GAS_VERSION` toolchain assembles them unless `GCC_VERSIONS` or
`GCC_AS_VERSIONS` selects another. Their objects are normalized and linked
like complete GCC units; a segment's `align` sets text alignment the source
does not record. Reconstructed native `.s` units remain `hasm`, assembled by
GNU `as` without progress credit.

Under WSL, keep the checkout on the Linux filesystem for faster linking and
reliable file watching. Windows mounts such as `/mnt/c` may not deliver change events.

Extract `SLUS_202.67`, `GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, and
`TOPPAGE.PRG` from your USA disc into `iso/`, without directory prefixes.
The PRGs are in the disc's `DATA/` directory. For an ISO:

```sh
7z e /path/to/game.iso -oiso SLUS_202.67 DATA/GCMN.PRG DATA/DEMO.PRG DATA/DESKTOP.PRG DATA/TOPPAGE.PRG
python configure.py
ninja
```

Configuration verifies inputs, extracts the ELF's main load image, and runs Splat.
It cleans generated artifacts by default; `--noclean` and `--objdiff` preserve them.
Reconfigure after changing layouts, compiler flags, the source-file inventory, or
assembly includes. Ordinary source and header edits only need Ninja.

MWLD links main and all overlays together using `build/link.lcf` and `link.json`.
It derives overlay headers from linked boundaries; extracted retail headers are
references. Outputs are `build/SLUS_202.67.{elf,xMAP}` and a `.rom` and `.map` per
image. All five checksums must report `OK`.

The ELF has empty overlay sections, as in retail; the `.rom` files contain the
matching load images. GNU-style `.map` files provide ROM offsets for the diff tools.

## Comparing code

```sh
python configure.py --objdiff
ninja
mkdir -p progress
tools/objdiff/objdiff-cli report generate -p . -o progress/report.json -f json-pretty
```

Open the repository in [objdiff](https://github.com/encounter/objdiff) 3.8.3 or newer.
Launch the GUI from the activated environment so it can invoke Ninja.

References in `obj/<target>/` include unfinished code and libraries. Comparison
objects exclude assembly fallbacks. Use `complete_code` and `complete_units`
for completed-TU progress. README also counts linked C/C++ functions in partial
units, using retail function sizes after image verification; fallback functions
remain excluded. Placeholder compilation can change compiler state, so check
the combined object's C/C++ when an initial compiler-only comparison differs.
`matched_data` does not establish data ownership or cover all game data. Image
checksums exclude BSS; check its bounds and symbol addresses in the map.

Enable an unfinished source attempt:

```sh
python configure.py --nonmatching gcmn/source/dungeon
tools/objdiff/objdiff-cli diff -p . -u gcmn/source/dungeon -o build/dungeon.diff.json
```

Repeat `--nonmatching TARGET/UNIT` to select several attempts. They compile with
`NON_MATCHING`, remain incomplete, and are not linked. Running `--objdiff` without
selections restores the linked-source comparisons. CLI exports read existing
objects; run Ninja after editing source.

[asm-differ](https://github.com/simonlindholm/asm-differ) uses the same reference
and comparison objects:

```sh
python tools/diff/diff.py -mwo mwInit -t main
python tools/diff/diff.py -mwo __ct__11EVENTAREA03Fv -t gcmn --unit source/area03
```

Targets are `main`, `gcmn`, `demo`, `desktop`, and `toppage`. `-m` builds and
`-w` watches. Use a linker symbol name; add `--unit` for file-local or unlinked
functions. Explicit `-f OBJECT -F REFERENCE` paths also work. Relocation aliases
can differ despite resolving to the same address; check the map and linked bytes.
MWCC's repeated `.text` sections can leave target-only jump-table annotations.
Use `-R` to hide those annotations and check the table's relocations in objdiff.

asm-differ defaults to a 1,024-line window. For larger functions, raise
`--max-lines` above the full instruction count; use `--max-lines 12000` for
`ccEvent::Execute`. Check the last compared address before relying on a zero score.

Omit `-o` to compare a linked image by symbol or ROM offset:

```sh
python tools/diff/diff.py -m mwInit -t main --no-pager
python tools/diff/diff.py 0x2d90 0x3240 -t gcmn --no-pager
```

For JSON output, build first and use `--format json` without `-m` or `-w`.
For the first differing image byte, run
`python -m mapfile_parser first_diff -v us-main -e little`.
`compile_commands.json` supplies approximate Clang editor settings, including data-only units.

## Partial units and build objects

See [decompilation.md](decompilation.md#completing-a-translation-unit) for source
and layout changes. Ninja accepts individual comparison targets, such as
`ninja build/gcmn/src/source/area03.cpp.o`; its default build compiles linked units.

Files beside each source object's path in `build/<target>/src/` serve different purposes:

| Suffix | Contents |
| --- | --- |
| `.raw.o` | Untouched initial compiler output, without assembly fallbacks. |
| `.o` | Comparison copy with GNU-compatible ELF metadata. |
| `.asm.raw.o` | Untouched mwccgap placeholder compilation, for partial units. |
| `.asm.o` | Combined C/C++ and assembly object, for partial units. |

GCC raw objects retain the vendor ABI flags. The normalized compiler-only `.o`
provides consistent register names while preserving the raw code and relocation
bytes. A raw export can otherwise show `fv1` versus `fv0f` on a relocated load
even when the instruction encoding agrees.

Before linking, `tools/buildtools/elf_patcher.py` discards a unit's definitions that
its source does not own and the data sections that its assembly still owns. A file-local
compiler literal that kept code uses must then bind to a retail literal: Configuration
lists the `@`-named literals in the unit's assembly-owned rodata, with their retail
bytes, in `build/<target>/keep/<unit>.data_literals.txt`. A compiled literal with exactly
one byte-identical entry becomes a reference to it; any other remains an error. Compiled
exception tables (`.exception`, `.exceptix`) are always discarded, because retail's
exception table and index are empty.

Partial GCC units use the same pinned, unmodified mwccgap as MWCC units.
The wrapper compiles with `-ffunction-sections -fdata-sections` and adapts section
names for mwccgap. It translates upstream's explicit nop placeholders, and the rodata arrays
that follow them, into GNU assembly declarations; GCC would otherwise emit the
arrays after every function, away from their text. Upstream performs the
assembly transplant. Empty vendor
RELA containers and unused empty default sections become discarded metadata.
The adapter checks that each placeholder retains the complete assembled text
section. The raw compiler and placeholder objects remain untouched. Compare the
recovered functions in both compilations before linking. `--nonmatching`
compiles the C drafts with GCC and excludes fallbacks.
Compiler-only comparison copies for partial and unlinked GCC units restore
assembler-safe symbol spellings through the reference name tables. Raw objects
and combined link objects retain the original relocatable names.

`build/src/` contains the MWLD link copies; `build/link/` holds the staged link
inputs. A partial linked unit's `--nonmatching` attempt goes under
`build/<target>/nonmatching/src/`; it does not replace the linked fallback.

## Inspecting debug information

[decomp-toolkit](https://github.com/encounter/decomp-toolkit) reads the retail DWARF:

```sh
tools/bin/dtk dwarf dump iso/SLUS_202.67 --no-color -o build/dwarf.txt
```

Use the dump to check declarations, sizes, and ownership.
