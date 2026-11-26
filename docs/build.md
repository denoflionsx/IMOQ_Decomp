# Build and verification

Work on the `outbreak` branch, which builds .hack//Outbreak (USA, SLUS_205.63)
from the Mutation decompilation on the `mutation` branch:

```sh
git fetch origin
git switch -c outbreak --track origin/outbreak
```

The game uses MWCC 3.0.1 with the pinned mwccps2-recomp extensions. Setup builds them with Clang and LLD. Set `MWCCPS2_RECOMP` to use a local checkout. The runtime and MSL also use MWCC 3.0. The line-path extension and the default clear literal state reproduce checkout-independent code generation and retail float literals. Wibo runs Metrowerks tools in a fixed-length guest path. The EE GCC 2.9 and 2.96 toolchains build the Sony SDK, newlib and libgcc. Per-unit flags and precompiled headers are in [configure.py](../configure.py). Sony SDK 2.4.3 headers in `include/` derive from KH1's copies. [Fine-grained libgcc sources](../src/sdk/libgcc/period/integer/README.md)

The layout lists object order, alignment exceptions, fonts and startup symbols. MWLD links the main program and four overlays in one pass. It derives overlay headers and load addresses from section boundaries. Ninja checks the five resulting images against `config/rom.sha1`.

Setup installs the December 2000 linker. To use the January 2002 linker from CodeWarrior for PS2 3.01, run the following before configuring. Configure prefers January when installed. Select either explicitly with `--linker-profile january` or `--linker-profile december`.

```sh
MWLDPS2_JANUARY='/path/to/Command Line Tools/mwldps2.exe' python tools/setup.py
```

## Relocation checks

## MWCC extensions, prefixes, and SDK headers

- **`mwccps2-recomp`:** `tools/setup.py` clones and builds [mwccps2-recomp](https://github.com/denoflionsx/mwccps2-recomp) with `clang` and `lld` (set `MWCCPS2_RECOMP` to use a local checkout). Its `line_path` extension reads line-1 `#line 2 "<path>"` as the file's logical name, paired with a fixed-length `/tmp` working directory in `mwcc_run.py`, keeping codegen independent of checkout path. Its `stale_hascall` extension runs with `MWRECOMP_HASCALL=off` so uninitialized float-literal `hascall` bytes read clear unless overridden by `#pragma stale_hascall(...)`.
- **`DroppedDouble` (`// FAKEMATCH`):** MWCC never clears runtime-helper argument-register masks across functions in a unit, so units that depend on prior double arithmetic keep a dead `DroppedDouble` helper that the link discards.
- **Precompiled headers:** Game units compile against `include/prefix.pch` (`build/prefix.mch`), precompiled with `-pragma "cats off"`. `system/libcc3d` uses `include/prefix_libcc3d.pch` (`LIBCC3D_IMPL`).
- **SDK headers:** Sony SDK 2.4.3 headers in `include/` are adapted from KH1's copies with five edits: MWCC 128-bit types in `eetypes.h`, 64-bit `u_long`/`slong` via `include/types.h`, `ThreadParam::entry` as `void*`, KH1's `f32`/static helper removed from `libvu0.h`, and `isceSifSetDChain` omitted from `sif.h`.

## Linking, overlays, and shift verification

`configure.py` verifies `config/iso.sha1`, extracts `iso/SLUS_205.62.rom` and the six font bitmaps (`assets/vu/*.bin`) listed in `config/layout.toml`, and generates `build.ninja`, `build/link.json`, and `compile_commands.json`. Pass `--noclean` to preserve existing `build/` and `assets/`.

`tools/buildtools/mwld.py` runs reachability pruning across all compiled objects, generates `build/link.lcf`, and invokes MWLD once to link `main` and all four overlays (`GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, `TOPPAGE.PRG`) into `build/SLUS_205.62.{elf,xMAP}` plus per-image `.rom` and `.map` files. The link derives 64-byte `MWo3` overlay headers from linked boundaries, places overlay `.sdata`/`.vtables` in `main`, aligns segment ends to `0x80` (`_align_segment`), bases overlays at `ORIGIN = AFTER(main)`, and defines `[symbols]` startup defaults (`_stack_size`, `_stack`, `_heap_size`). Ninja verifies all five ROMs against `config/rom.sha1`.

The native build compiles 19 floating-point modules from `fp-bit.c` and ten
integer modules from `period/integer/libgcc2.c`. On Linux with unprivileged
user and mount namespaces, the compiler runs in a private mount at the SDK's
recorded working directory. This reproduces 28 complete archive objects.
`__fixsfdi` reproduces its text and ECOFF with a 52-byte difference in the ELF
packaging. If that layout is unavailable, compilation
runs in the checked-in source directory. Raw objects record the local directory
and remain repeatable in that checkout. Both layouts produce identical native
link inputs.

The GNU build and the Clang compilation database select the same module from
each shared source. For integer modules they use the R5900 ABI declarations and
the portable arithmetic in `longlong.h` selected by `NO_ASM`. There is one
Clang syntax-check entry per module.

The game's units compile against a precompiled header, as retail's did: the build
precompiles `include/prefix.pch` to `build/prefix.mch` and passes it with `-prefix`
(see [decompilation.md](decompilation.md#the-prefix-header)). `libcc3d` has its own,
`include/prefix_libcc3d.pch`. Pass `-pragma "cats off"` when compiling the prefix.
Retail's catalogs contain source-header inlines and omit prefix-header inlines.
The modern build includes the same files as text.

Game MWCC runs in a temporary directory under `/tmp` with links to the project's
sources, headers, tools and output directory. The temporary name has a fixed
length. This keeps compiler heap allocation and DWARF type order reproducible
when the checkout path changes.

MWCC 3.0b38 writes dependency files beside the source, through those links.
The runner moves them into the temporary directory before reading them, including
when `/tmp` and the checkout are on different filesystems.

For iostream, the November 2001 compiler opens the source and headers at the
CodeWarrior installation paths recorded in the MSL archive. Each invocation
stages the project's files in its own temporary Wine prefix. Ninja tracks the
headers that MWCC reports reading. On a system without 32-bit Wine, configure
with `--msl-profile january` to use the January 2002 compiler through Wibo.
Both profiles link all five retail images. The November compiler reproduces
more of the original archive's function bodies and debug records.

Game units that optimize differently say so after their includes:
`#pragma optimization_level 4` in `libcc3d`, `libccs`, `libccs2`, `system` and
`water`. What their headers define ahead of the pragma compiles at the project's level.

Original assembly sources, `src/**/*.S`, use the `gas` segment type from
`tools/splat_ext/`. The `GAS_VERSION` toolchain preprocesses them in assembler
mode and assembles them. The twelve newlib sources use `-g`, which preserves
all 78 referenced local branch labels recorded in retail. It also preserves
the `strncmp` branch target used only in the size-optimized build when that
configuration is selected. Their objects are normalized and linked
like complete GCC units; a segment's `align` sets text alignment the source
does not record. The native startup unit `src/source/crt0.s` uses the Metrowerks
R5900 assembler from the pinned 3.0.1 archive. Its original input path, 50 line
table rows and compilation unit are reproduced by the assembler. Other native
`.s` units use GNU `as`. The progress report excludes native assembly.

The SDK's `ee-dvp-as` assembles the VU microcode in `src/system/ccInitDL.dsm`.
MWLD applies its ten VU-address relocations and retains them in `.relmain`.
The native layout keeps the program sections with `KEEP_SECTION`. MWLD can
then discard the unreferenced debugger section and its local labels. Rerun
`configure.py` with `--noclean` and your usual build options to update an older layout.
The six font bitmaps also occupy `.vutext`, each with an unsized exported label
and an empty `.vubss`. For the modern GNU link, `tools/buildtools/modern_vu.py`
resolves the VU immediates and lets GNU objcopy reorder the local symbols.

Under WSL, keep the checkout on the Linux filesystem for faster linking and
reliable file watching. Windows mounts such as `/mnt/c` may not deliver change events.

Extract `SLUS_205.63`, `GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, and
`TOPPAGE.PRG` from your USA Outbreak disc into `iso/`, without directory prefixes.
The PRGs are in the disc's `DATA/` directory. For an ISO:

```sh
7z e '/path/to/Dot Hack Part 3 - Outbreak (USA).iso' -oiso SLUS_205.63 DATA/GCMN.PRG DATA/DEMO.PRG DATA/DESKTOP.PRG DATA/TOPPAGE.PRG
python configure.py
ninja
```

Configuration verifies inputs, extracts the ELF's main load image, and runs Splat.
It cleans generated artifacts by default; `--noclean` and `--objdiff` preserve them.
Reconfigure after changing layouts, compiler flags, the source-file inventory, or
assembly includes. For ordinary source and header edits, run Ninja. MWCC records
the headers it actually reads, including the text-table `.inc` files and the
extensionless MSL headers.

MWLD links main and all overlays together using `build/link.lcf` and `link.json`.
It derives overlay headers from linked boundaries; extracted retail headers are
references. Outputs are `build/SLUS_205.63.{elf,xMAP}` and a `.rom` and `.map` per
image. All five checksums must report `OK`. MWLD also relocates the retained
DWARF 1 records, source line tables, and per-image function catalogs into the ELF.
Configuration derives the linker's object order from the input order within each
section. Overlay objects retain their code-image ownership when main holds their
small data. This order controls the linked debug records and relocation tables.
The January linker associates each overlay's inputs with its output filename
using `-overlaygroup` and `-overlay`. This preserves the two overlay-local
`ccKanji` constructors and all 3,283 DWARF references to overlay compilation
units. The December linker uses qualified names for the constructors and
writes object filenames into the four overlay records.

The ELF has empty overlay sections, as in retail; the `.rom` files contain the
matching load images. GNU-style `.map` files provide ROM offsets for the diff tools.

## Verifying a native layout shift

Run the verifier from a checkout with a completed native build and the retail
images in `iso`. Outbreak's retail ELF, like Mutation's, is stripped and keeps no relocation tables,
so the verifier then takes the baseline link's relocations as the reference.
The check covers relocated words only: a pointer that assembly data stores as a plain
number does not move, so units still linked from assembly are not proven shiftable.

```sh
python tools/verify_shift.py --delta 0x8000
python tools/verify_shift.py --base 0x108000
```

## Modern GCC

With a MIPS Linux cross GCC/G++, GNU binutils and LLVM (`llvm-objcopy`) on PATH, build the R5900 EABI executable with the following. On distributions that package them, install `g++-mips-linux-gnu` and `llvm`. The output is `build/modern/IMOQ.elf`. Hardware execution is unverified.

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

Every pointer in the `world_man` word tables refers to the start of a symbol.
The split uses `dont_allow_addend:true` on seven arrays to preserve the numeric
field IDs and selection priorities. Three packed IDs happen to equal symbol
addresses and have explicit `MIPS_NONE` entries. The split retains all 762
retail pointer relocations. In `enemyL`, `eld1DustInfo` and `elBrParam`
contain only numeric fields. Marking these two symbols `can_reference:false`
preserves the paired shorts at four sites that the splitter inferred as pointers.

The `Data-only units` category covers 54 linked source units with 1,591,996
bytes of Splat data fragments. Their references contain zero executable bytes.
`datatbl` and `LvUpPar` reproduce their 45,972 and 648 bytes of `.data`.
In `skillTbl`, all 750 pointers target symbol starts. The same setting preserves
295 packed numeric words across 304 `ccSkillParam` entries and reproduces the
compiler's 17,024-byte `.data` section. All 1,841 pointers in the enemy table
also target symbol starts. Two packed values need explicit overrides, and three
byte-string literals need their element type specified. Both objdiff reports
credit all 143,832 reference bytes for `enemytbl`, including alignment.
The boss, NPC and boss skill tables contain 1,061 pointers to symbol starts.
Their strings include short model IDs such as `PC5` and `X11` and encoded skill
names whose bytes resemble addresses. The retail relocation table and compiler
objects agree on all 1,061 pointer sites and give these strings no relocations.
Both reports credit the three units' complete 34,640 bytes.
The GCMN item and skill tables contain 1,432 literal objects. Some descriptions
store several NUL-separated lines in one array. Describing those bytes at their
retail extents removes 66 spurious pointer relocations and restores 520 missing
and 14 incorrect symbol sizes in the reference objects. Both reports credit
all 35,196 bytes for `itemtbl` and all 42,672 for `skilltbl`.
The desktop reply tables `ReMail` and `ReMailp` each hold 294 records. Each
record contains two integers and three pointers. Splitting the tables as
32-bit words preserves all 882 pointer relocations per table. Both objdiff
reports credit the 29,360-byte `.data` section of `mailtbl`.
The parody mail and bulletin board contain 282 text literals whose character
bytes resemble pointers. Their complete source strings, including embedded
NUL bytes, establish the retail extents. With byte-array references, both
read-only sections compare exactly, covering 88,984 bytes in `mailtblp` and
71,088 bytes in `bbsmsgP`. All 3,009 incoming references still address the
original text and tables.

The English event, message, mail, bulletin-board and equipment tables contain
another 222 such literals. Of these, 217 have embedded NUL bytes. Their source
strings match every byte at the original addresses. The byte-array declarations
remove 227 spurious relocations from the five references and preserve all
9,702 retail pointers to the literals. Both reports credit the equipment table's
complete 64,384-byte read-only section.

The 364 units with code account for 884,144 of 1,381,784 reference data bytes,
or 1,125,120 after aligning the compiler's sections.

The `Linker alignment padding` category retains 28 verified gaps as
reference-only objects. The next 16-byte-aligned inputs after `datatbl`,
`LvUpPar` and the demo character table leave 12, 8 and 8 bytes, respectively.
The demo table contains 17 message pointers into GCMN. Each initializer
has a named `R_MIPS_32` relocation in the retail ELF. In GCMN, the first
inputs after `bossTbl` and `BossSkillTbl` are `naviMapTown1` and `chibigusoTbl`.
Their 16-byte alignment leaves eight bytes after each table. The item, shop,
item-list and fountain equipment tables end 4, 12, 12 and 8 bytes before the next
16-byte-aligned input. After the trap item list, MWLD aligns the first GCMN
read-only input to 128 bytes, leaving a 76-byte gap. The nine sound DMA globals
contribute 36 bytes before a 36-byte gap to the next 64-byte-aligned input.
The `errno` input contributes four bytes of COMMON storage and ends at
`0x400784`, followed by 124 bytes of alignment padding at the end of the program.
Sixteen data-only inputs end before the next alignment boundary. These gaps
account for another 168 bytes. For example, `navitbl` ends eight bytes before
the NPC table, and `evWav1` ends four bytes before the first menu-message
table. The final bulletin-board table and the desktop name-code table end
12 and 36 bytes before the linker's 128-byte read-only boundary. The two
reports include all 484 padding bytes in the denominator and give them zero
matching credit.

Run `python tools/verify_data.py` from a completed native build to check
the initialized data emitted by C and C++ directly. For each link input the
verifier finds its raw compiler output through the Ninja build rule, compares
the fragment and its relocations, then locates it using the native link map.
It resolves pointers from the input symbols and addends, checks the linked
relocation targets, and compares the resulting bytes at the same addresses in
the native and retail images. The 42,245 input pointers include one reference
to the linker-defined `_end` in the SDK's reset code. MWLD resolves that word
while writing the image.

The same command checks the uninitialized sections and COMMON declarations.
It compares their sizes, alignments and symbol layouts with the compiler
objects, checks that their mapped ranges fit in retail BSS without overlap,
and compares every symbol with both linked ELFs. A zero size field in an ELF
symbol is preserved. The compiler section still supplies the fragment's byte
count. The report counts private symbols with different compiler numbers
separately from symbols with identical names.

Export one unit's comparison from the command line:

```sh
tools/objdiff/objdiff-cli diff -p . -u gcmn/source/dungeon -o build/dungeon.diff.json
```

CLI exports read existing objects; run Ninja after editing source.

The project report's `fuzzy_match_percent` and a direct diff's `match_percent`
measure different things. A report can give a function 100% while a direct
diff still flags relocation target names. Inspect the direct diff and the
linked relocation targets when checking an exact object comparison.

An overlay's reference object includes its source-owned small data, BSS and
vtables from main's layout. These fragments retain their intended sections:
extracted vtables become `.vtables` rather than extending the overlay's
`.data`. A GNU relocatable link combines the reference fragments with a zero
object-level GP base, preserving imports of `_gp` itself. This affects only
comparison objects; the native link still uses the compiler's objects.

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
`cmp iso/SLUS_205.63.rom build/SLUS_205.63.rom`.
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
its source does not own and the data sections that its assembly still owns. It keeps the
functions of the unit's extracted assembly and, where the layout keeps an extracted
`<unit>.vt` or `.sbss` piece beside the compiled one, the vtables and global small-bss
definitions that piece names. Literals and type records used only by discarded
definitions go with them, as retail's link dropped them; so does data in MWCC units
that nothing kept refers to and that is file-local, such as a header's unused statics,
or absent from retail's symbol table (`build/retail_data.txt`). Small data and small
bss get retail's four-byte minimum alignment. A file-local
compiler literal that kept code uses must then bind to a retail literal: Configuration
lists the `@`-named literals in the unit's assembly-owned rodata, with their retail
bytes, in `build/<target>/keep/<unit>.data_literals.txt`. A compiled literal with exactly
one byte-identical entry becomes a reference to it; any other remains an error. Compiled
exception tables (`.exception`, `.exceptix`) are always discarded, because retail's
exception table and index are empty. When a function is discarded, its private
debug unit, line table and catalog go with it. File-level declarations survive.
Variables whose storage was discarded have address zero, as they do in retail.

Only MWCC units can hold assembly fallbacks (`INCLUDE_ASM`, `INCLUDE_RODATA`), through
the pinned, unmodified mwccgap; the raw compiler and placeholder objects remain
untouched. Compare the recovered functions in both compilations before linking.
EE GCC units are complete: `configure.py` rejects a fallback in one. It also
rejects a source file that its layout does not link, so there are no unlinked drafts.

`build/src/` contains the MWLD link copies; `build/link/` holds the staged link
inputs.

## Modern-compiler build

`--modern` adds a non-matching build of the same sources with a current GCC:

```sh
sudo apt install gcc-mips-linux-gnu g++-mips-linux-gnu
python configure.py --modern
ninja modern
```
