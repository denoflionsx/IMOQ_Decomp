# Building

Work on the `infection` branch. For an existing checkout whose local branch
is still named `main`, update its name and tracking:

```sh
git branch -m main infection
git fetch origin
git branch -u origin/infection infection
git remote set-head origin -a
```

Use Linux x86-64 or WSL and Python 3.12+. The pinned PS2 binutils binaries
require glibc 2.38 or newer. asm-differ also needs GNU MIPS objdump 2.42 or newer.
The default iostream build needs 32-bit Wine and `wineserver` on the path.
Wine 8 was used for the archive comparison.

```sh
git submodule update --init --recursive
sudo apt install python3-venv binutils-mips-linux-gnu cpp p7zip-full less libc6-i386 clang lld llvm build-essential gzip
python3 -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
python tools/setup.py
```

Setup verifies installed downloads and preserves unchanged extracted files. It also builds GNU gzip
1.2.4 for the asset tools, which needs `make` and a C compiler (`build-essential`).
It installs MWCC 3.0 / 3.0.1 and the EE GCC tools. Newlib uses the
DTL-S2324 SDK's 2.96-ee-001003 C frontend. Setup also installs its hard-float
`libgcc.a` for the native link. If an earlier checkout already has the
compilers, rerun `python tools/setup.py` to install the support library.
The 2.96-ee-001003-1 package
supplies the assembler for `modff`. Setup also installs the DTL-S13010 SDK's
2.9-ee-991111-01 with its Linux runtime and the earlier 2.9-ee-991111
assembler. It adds the SDK's VU assembler, `ee-dvp-as`, as
parappa2 ships it, to the DTL-S13010 package, whose loader runs it.

For retail overlay debug records, install the January 15, 2002 linker from your
CodeWarrior for PlayStation 2 3.01 installation. Use the `mwldps2.exe` in its
Command Line Tools directory. Setup verifies the executable's SHA-256 before
copying it into the local toolchain.

```sh
MWLDPS2_JANUARY='/path/to/Command Line Tools/mwldps2.exe' python tools/setup.py
```

Configuration selects the January linker when installed. The downloaded
December 2000 linker also builds all five images. Select either explicitly
with `--linker-profile january` or `--linker-profile december`.

MWCC 3.0.1 runs as [mwccps2-recomp](https://github.com/denoflionsx/mwccps2-recomp)'s
extension build: the pinned exe with its additions merged in, and otherwise the
original's code. Setup clones the recomp at `RECOMP_COMMIT` (you need access to
that repository), builds it with clang and lld, and stamps the result. LLVM 23.1.5
produced a working wrapper. One build with LLVM 14 exited before printing compiler
help. Set `MWCCPS2_RECOMP` to build from an existing checkout. The build enables three
(`RECOMP_ENVIRONMENT`):

- `line_path`: the path in a file's first line, `#line 2 "<path>"`, is the file's
  name in debug records, and the real path never reaches the compiler's tables.
  The code no longer depends on where the checkout is.
- `stale_hascall`: `#pragma stale_hascall` states what a constant's node found
  in reused memory, which decides the order constant arguments are loaded in.
  Setup also sets `MWRECOMP_HASCALL=off`: such memory reads clear unless a pragma
  says otherwise.
- `name_counter`: `#pragma name_counter N [after K]` states the number of a
  private name (`@N`, `name$N`), counted from the pragma in the order names are taken.
  Set `MWRECOMP_NAMES_TRACE=1` when recompiling a unit to print its name sequence;
  the compiler runner forwards this optional flag to the guest.

See [decompilation.md](decompilation.md#file-names-and-stale-memory).

`configure.py` selects compilers and flags by source directory, then lists the
few files that differ (`MWCC_UNITS`, `GCC_UNITS`):

| Directory | Compiler | Flags |
| --- | --- | --- |
| `src/source`, `src/system` | MWCC 3.0.1 | `-O2,p -inline auto,level=8 -prefix build/prefix.mch` |
| `src/mw` except `gcc_wrapper.c` | MWCC 3.0 | `-O3,p -inline on,deferred -sdatathreshold 0 -RTTI on -pragma "tailcall off" -sym off` |
| `src/mw/gcc_wrapper.c` | MWCC 3.0.1 | `-O3,p -inline auto -sdatathreshold 0 -lang c++` |
| `src/msl/iostream.cpp` | MWCC 3.0 | `-O4,p -inline auto,level=8 -RTTI on -Cpp_exceptions on -wchar_t on` |
| `src/sdk/<Sony library>` | GCC 2.9-ee-991111-01 and assembler (DTL-S13010) | `-O2 -G0` |
| `src/sdk/libc`, `libm` | GCC 2.96 with the 2.9-ee-991111 assembler | `-O2 -G0 -g -fno-builtin` |
| `src/sdk/libgcc/period/fp-bit.c` | EE GCC 2.96 and its assembler | `-O2 -G0 -g1` and the SDK's fine-grained module definitions |
| `src/sdk/libgcc/period/integer/libgcc2.c` | EE GCC 2.96 with the DTL-S13010 assembler for `__fixsfdi` and the 2.96 assembler for the other nine modules | `-O2 -G0 -g1` and the SDK's module and target definitions |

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
assembly includes. For ordinary source and header edits, run Ninja. MWCC records
the headers it actually reads, including the text-table `.inc` files and the
extensionless MSL headers.

MWLD links main and all overlays together using `build/link.lcf` and `link.json`.
It derives overlay headers from linked boundaries; extracted retail headers are
references. Outputs are `build/SLUS_202.67.{elf,xMAP}` and a `.rom` and `.map` per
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
images in `iso`.

```sh
python tools/verify_shift.py --delta 0x8000
python tools/verify_shift.py --base 0x108000
```

With `--delta`, the verifier copies the native objects and support archive, appends a
zero-filled gap to the test startup object and calls MWLD. With `--base`,
it changes the main load address in a copy of the linker command file and
relinks the original objects, including startup. It checks the ELF entry
point, every program and section header, and every output symbol at the new
base. Both modes check the five load images, relocation
targets and encoded words, linker-generated boundaries, DWARF addresses, line
tables and function catalogs against the baseline. The five register usage
masks in the MIPS `.reginfo` section must stay fixed, and its global pointer
must equal the new link's `_gp`.
The verifier uses the linker's path recorded in `build/link.json`. It checks the
22 VU address pairs directly against symbols in the `.DVP.overlay` input
sections. The January ELF reproduces all 30 of retail's named undefined EE
symbol entries, including all 26 public VU routines, the three EE startup
settings and the segment alignment. EE code
refers to 21 of the VU routines. Startup passes `_stack` and `_stack_size`
to `SetupThread` and `_heap_size` to `SetupHeap`. MWLD resolves these
settings while linking and omits their sites from the final relocation table.
The verifier checks the encoded arguments against `config/undefined_syms.txt`
using the compiler and assembler input relocations. It also checks the stack
size read by the game.

The requested delta is also the expected movement of each address after
startup. The current link requires a multiple of `0x80` for uniform movement.
Both linker scripts use `_align_segment` at the end of main and each overlay.
`end` and `_end` share the start of the heap after the largest image.
In a separate 16-byte January relink, the first function after startup moved
by 16 bytes. The kernel input at `0x119480` moved by 64 bytes. The read-only
data at `0x348480` and the four overlay origins moved by 128 bytes. Comparing
the input contributions in the two maps accounts for all five images, the
relocation operands and the debug addresses at those different displacements.
Use `--output DIR`
to keep an isolated link in a new directory or `--compare DIR` to check a
previously shifted build.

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
`cmp iso/SLUS_202.67.rom build/SLUS_202.67.rom`.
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

Each linked C and C++ unit compiles to `build/modern/<source>.o` for the R5900, and the assembly and data
units go through the current assembler, except for `crt0.s` and the VU programs.
`llvm-objcopy` removes the two vendor debug sections from the modern startup object
so GNU ld can read it. See `MODERN_FLAGS` and `MODERN_COMPILERS` in `configure.py`. The objects
use retail's ABI, the EABI with 64-bit registers, so arguments travel in retail's registers. GNU ld links them
into `build/modern/IMOQ.elf` with `build/modern/link.ld`: main at retail's address and the four overlays in an
`OVERLAY` after it, each behind the header `mwLoadOverlay` reads. `src/modern/runtime.c` gives GCC's double
helpers over the game's own libgcc (`dpadd`, `dpcmp`, ...) and stubs the C++ runtime: static destructors never
run and a throw halts. GNU ld retains the overlay entry points and their data.
For iostream it collects unused functions and suppresses GCC's stream initializer
to mirror the Metrowerks build. The ELF is untested on hardware.

The startup overlay table holds two addresses, one for main and one shared by
the four overlays. Each overlay's 64-byte header stores its text, data and BSS
byte counts and the addresses of its initializer table. With the GNU link base
moved by 32 KiB and 64 KiB, both group addresses and the initializer pointers
move by the displacement. The byte counts stay fixed. At all three bases, the
header plus text and initialized data ends at the first byte that the loader
clears for BSS. The GNU ELF stores the full memory image of each overlay,
including that BSS space.

GNU section garbage collection keeps the three overlay-loader functions that
the game calls. It discards the unused VIF and DMA debugger routines and the
Metrowerks implementation of `__dynamic_cast`, which uses the CodeWarrior ABI.
The six startup initializer targets remain rooted by the linker script.
GNU also discards the unused `std::unexpected` handler and both handler setters.
All previously exported GNU runtime functions keep their definitions.

Relinking with `--emit-relocs` preserves all allocated bytes at each base.
At both displacements, the 140,955 retained MIPS relocation records and 14
address words written by the linker script account for every changed byte.
Applying the target displacements to the baseline operands reproduces all
6,607,360 allocated bytes in each shifted ELF. The check also covers every
symbol in the diagnostic link.

`include/types.h` names the types whose retail meaning a current compiler does not share and selects each by
compiler: `slong`/`ulong` for the EE's 64-bit `long`, `spointer`/`upointer` for an integer that holds an
address, `ssize`/`usize` for object sizes, and `u128` (Sony's `u_long128`) for the 128-bit integer. For MWCC
and EE GCC each is the type the code had before. Write them instead of `long`, of `int` for an address, and
of an `L` suffix (`(slong)1 << n`). `ARRAY_ASSIGN(dst, src)` is Metrowerks' assignment of one array to another
and a `memcpy` for other compilers. A 64-bit front end, such as
`clang --target=mips64el-unknown-elf -mabi=n64 -fsyntax-only`, reports the casts that still assume 32-bit pointers.

Every unit compiles and the link resolves every symbol; `ninja build/modern/src/system/thread.cpp.o` builds one
unit.

Guard compiler-specific source with `#ifdef __MWERKS__` and keep the retail branch unchanged: Metrowerks
assembly gets a C or GCC-asm `#else`, and GCC 2's spellings (the `h` and `l` constraints, VU0's bare `ACC` and
`Q`) sit under `__GNUC__ < 3`. Size assertions
on classes with virtual functions or padded bases hold only for Metrowerks' object layout, so they carry that guard.

## Inspecting debug information

Run the comparison from the repository root after linking. It compares the raw
`.debug`, `.line` and five `.mwcats` sections, then uses decomp-toolkit to compare
the rendered compilation units by original path and PC range. `--list` prints
each differing unit. Exit status 1 means a section or a rendered unit differs.

```sh
python tools/compare_debug.py
python tools/compare_debug.py --list
python tools/compare_debug.py --detail --type-dir source --type-dir system
```

The detailed comparison reports the shared relocation sites and kinds in each
image and checks each defined target's section and base address at its retail
position. It also compares the target names, sizes, bindings, types and
visibility at every site, including the VU references. It reads the DWARF 1
records directly to check compilation unit order, the order and bytes of
every line table, and the program counters for its individual rows. For each
function it compares the attribute forms, values and order, resolving sibling offsets, type
signatures and references to file-scope variables. The report also breaks out
stack-restore expressions and ordered global references. Across all C/C++ files
it compares variable names, linkage, types and storage, including the order
in which each file records those variables. For file-level types it reports
both the longest common subsequence and the count at the original position
within each file. It totals both measures across the selected files and
identifies the units whose entire graph agrees. The
directory filters apply to these type comparisons. The report also checks
whether a file emits the complete retail type sequence from a different starting
point. It keeps the variables in declaration order and verifies the target of
every file-level reference. Add `--list` to see the counts for individual
files and the rotation, in type entries, for each file that matches this way.

For the complete retail dump, use [decomp-toolkit](https://github.com/encounter/decomp-toolkit).

```sh
tools/bin/dtk dwarf dump iso/SLUS_202.67 --no-color -o build/dwarf.txt
```

Use the dump to check declarations, sizes, and ownership. The game project's
`gcc_wrapper.c` has a debug unit. The Metrowerks runtime library and
`dtmenu.cpp` compile with `-sym off`. Sony and newlib have no DWARF 1 units in retail.
