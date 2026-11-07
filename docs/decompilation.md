# Decompilation

See [build.md](build.md) for setup, comparisons, and progress reports.

## Completing a translation unit

1. Find its code and data boundaries in `config/main.yaml` or
   `config/<overlay>/<overlay>.yaml`. Compare the reference in `obj/<target>/`
   with the compiler output in `build/<target>/src/`.
2. Recover declarations, ownership, and control flow before tuning allocation.
   Compiler flags are in `configure.py`; preserve source filename case.
3. Change the code segment to `c` or `cpp`. Use
   `INCLUDE_ASM("asm/<target>/nonmatchings/<unit>", symbol);` for unfinished functions.
   Guard a C/C++ attempt with `NON_MATCHING` and put its include in the `#else` branch.
4. Add `o` entries for selected function sections and dotted data entries
   (`.data`, `.rodata`, etc.) for sections owned by the compiled unit. For data
   stored in main by an overlay unit, add `o` entries there after the
   `linker_entry: false` assembly, as `desktop` does for `.sdata` and `.sbss`.
   A unit without code, such as `walltbl`, uses `o` entries for every section;
   it links from its image's `.data`, `.rodata`, or `.init` entries and has no
   code report. Its assembly may have carried padding up to a 0x80-aligned
   section start; replace that with a `pad` entry.
5. Run `python configure.py --objdiff` and `ninja`. Check raw compiler output,
   relocation targets, BSS addresses, and image hashes. Remove all fallbacks
   before marking the unit complete.

Assembly includes must start in column one, as upstream mwccgap's parser requires.
`INCLUDE_RODATA` uses byte-array placeholders; check their compiler alignment
against the actual data type and retail layout. Typed declarations and assembly
alignment directives do not necessarily carry through.

A fallback's `INCLUDE_ASM` file carries the literals and jump tables only it uses, so
mwccgap places them after the function as MWCC does. `configure.py` writes them in
the subset mwccgap parses: retail bytes, symbolic words for relocations, and strings
at their own length so the placeholder gets the literal's alignment. A literal MWCC
pooled with compiled code is emitted once under a compiler name; the link copy binds
the fallback's label to the compiled literal with the same bytes. Data or BSS used
only by a fallback cannot be supplied this way; decompile that function instead.
mwccgap reads only the main source file, so fallbacks in `#include`d files, such as
`system.cpp`'s `sys*.cpp`, are not expanded.

## Layout and ownership

`configure.py` writes one Metrowerks linker command file from Splat's linker
entries; `ld_legacy_generation` keeps ROM order, including initializer code after
rodata. Compiled code entries use `linker_entry: false`; adjacent `o` entries name
the unit's functions. MWLD places an object's `.text` sections in compiler order.
Separate entries mark a unit whose retail order differs, as in `uprollstr` and
`DataControl`; its link copy is reordered to match. This is provisional until the
source emits retail order; in both units MWCC emits an inline copy later than retail.
mwccgap keeps fallbacks at their source positions.

The LCF writes each 64-byte `MWo3` header using `OVERLAYID`, `ADDR`, and linked
text/data/BSS boundaries. Text size excludes the header and includes alignment
padding; data includes rodata, initializer code, and the initializer pointer table.
Data, BSS, and the image end align to `0x80`. Initializer ranges use the linked
table and its end label; an empty table has both bounds at the data end, as in
TOPPAGE. The YAML header entries remain extraction references with
`linker_entry: false`.

Retail places overlay units' small data and vtables in main. Small-data references
must stay within the signed 16-bit displacement range of the shared GP; vtables
follow the observed layout, not a GP requirement. The joint link lets an overlay
unit own file-local data in main without exporting or renaming those statics.

Dotted data entries select the compiled object; `disassemble_all` retains assembly
references. `pad` entries describe verified zero ranges. Input-section alignment
supplies BSS gaps. `system/system.cpp` includes the system implementations as one TU,
so its entries describe the combined object.

Each overlay is split with its own and main's symbols in a fresh context.
[`exclusive_ram_id`](https://github.com/ethteck/splat/blob/main/src/splat/util/metadata/segment_manager.py)
isolates mutually exclusive overlays in a shared context; it does not recover TU
data ownership or resolve cross-image imports. Overlapping addresses alone do
not establish an overlay-to-overlay dependency.

Unresolved file-local ownership keeps a unit unfinished; assembly that still owns a
unit's statics must be replaced by the compiled sections, not by exported copies.
A matching prefix or a relocation-masked comparison is insufficient. Code-free
entropy declarations remain provisional pending header reconstruction. Keep fakematches labeled;
do not introduce emitted dummy functions, artificial volatile accesses, or
fixed-address substitutes for local data.

## Metrowerks compatibility

`mwcc.py` runs the pinned compiler under Wibo. A context TU precedes the game TU in
the same process, except for the `webnews` attempt; its object is discarded.

PaRappa's `macro.inc`, `labels.inc`, and `gte_macros.inc` are unchanged, with Splat
macro regeneration disabled. MWCC 3.0.1 rejects GCC's global assembly syntax and
native assembly `.include` directives. The header therefore keeps PaRappa's
`(folder, name)` interface with empty MWCC macros for
[mwccgap](https://github.com/mkst/mwccgap/tree/147598b36b198f267e80adbe04dd5804d070dbb3).

The downloaded mwccgap package is unmodified. The wrapper adapts compiler invocation
for the context TU, C++ mode, and Wibo paths. mwccgap replaces only explicit
assembly placeholders. Compare its actual linked C/C++ too: placeholder compilation
can change compiler state. Compiler-only comparison objects exclude fallback code.

`elf_patcher.py` converts vendor section types, ABI flags, and binding 13 only in
comparison copies. Link copies keep MWCC's native metadata for MWLD. They export
statics referenced by assembly and remove sections that assembly still owns.
Removal of file-local definitions is rejected. GNU objcopy demotes binding 13, so
the patcher restores it afterwards.

Assembly reaches much of the program only by address, so MWLD's dead-stripping
needs the retail functions as roots, and MWLD 2.4 crashes when given them.
MWLD 3.0b38 and 3.0b52 reject the assembly objects' symbol sizes. The link
therefore uses `-nodead`. Link copies drop
functions absent from retail, together with their literals and catalog entries.
The static initializer table, exception table, and `linker_data` remain assembly,
so link copies omit MWCC's `.ctor` entries; debug sections are also omitted.

Assembly uses `-mno-branch-relocs`: MWLD 2.4 resolves GNU `R_MIPS_PC16` addends one
instruction off. `-mno-pdr` disables unused GNU procedure descriptors. `mwld.py`
removes the remaining GNU-only metadata and empty placeholder sections. LCF file
references cannot contain directories, so configuration assigns flat staging names.
Aliases apply only to undefined references. MWLD resolves a duplicate inline copy to
its first definition in any overlay, while retail resolves each overlay to its own copy,
so `mwld.py` gives names defined in several overlays an overlay suffix. Assembly copies
in a second overlay use address-suffixed names, as `ccKanji::ccKanji` does in DEMO and
DESKTOP. Only still-referenced symbols receive
fixed-address fallbacks from Splat and the `*.misc.txt` fragments; unknown references,
conflicting addresses, and linker warnings fail the build.

Two alignment adjustments remain explicit:

- mwccgap writes `sh_addralign = 2` as though the ELF field were an exponent.
  The adapter restores the placeholder compiler object's byte alignment.
- Small literal sections receive an eight-byte minimum alignment in the link copy.
  This is an inferred retail layout requirement, not a proven MWLD default:
  MWLD 2.4 places `ungzip`'s three-byte literals at four-byte alignment.

## Verified compiler observations

The compiler reports **3.0.1**, runtime built **Jan 23 2002 19:54:36**; its checksum
is pinned in `tools/setup.py`. Both it and retail contain
`MW MIPS C Compiler (2.4.1.01)`, which identifies the backend, not the product version.
Flags remain empirical. Retail library RTTI exists despite the game-class
`-RTTI off` setting.

Stock 3.0.1 retains runtime-helper register masks between files. A preceding
double-add TU changes `EigenVector`'s instructions; disassembly at `0x4A5390`
shows an empty reset loop. This supports the explicit compiler context without
establishing the historical invocation.

Float-node entropy is separate: allocation at `0x4694B0` leaves byte +5 uninitialized.
The supplied `MQCompiler_Decomp.zip` study attributes literal ordering to earlier
declarations within the TU; prior TUs and path-length changes did not fix its
tested cases. The archive was inspected, not imported
(SHA-256 `98c147284700373bfd88ccd283265afcfafe4856ffca9caddfb87482f031143a`).

All 15 `ungzip` functions matched with 3.0.1 at `784eb4e`; only six instruction
candidates agreed under 3.0.3. A seven-instruction backward loop was identical
under both versions, so loop padding alone is not a version fingerprint.

To inspect the compiler and retail metadata:

```sh
tools/toolchain/wibo tools/toolchain/mwcps2-3.0.1-020123/mwccps2.exe -version
objdump -d -M intel --start-address=0x4a5390 --stop-address=0x4a53f0 tools/toolchain/mwcps2-3.0.1-020123/mwccps2.exe
tools/binutils/mips-ps2-decompals-readelf -p .comment -l -S iso/SLUS_202.67
```

## Retail evidence

The USA release was scheduled for February 11, 2003 in
[Bandai's announcement](https://www.bandai.co.jp/releases/images/3/7126.pdf).
The ELF contains DWARF 1, symbols, relocations, and `D:\usr\RpgUS\prog` paths.
Use decomp-toolkit for DWARF inspection; PaRappa's CCC v2.1 does not support this format.

The ELF records one Metrowerks link: sections `main`, `gcmn.prg`, `demo.prg`,
`desktop.prg`, and `toppage.prg`, each with relocations and a `.mwcats` catalog, and
an empty `heap` section. Overlay sections are empty in the ELF; MWLD wrote their
contents to the PRG files.

The main load image is `0x278880` bytes at `0x100000`; BSS ends at `0x400800`.
Overlays start there with a 64-byte `MWo3` header: ID (+4), load address (+8),
text/data/BSS sizes (+12/+16/+20), initializer bounds (+24/+28), and name (+32).
`src/source/mwUtils_PS2.c` clears BSS and runs the initializer table.

Sony markers include `libkernl2430`, `libmc 2430`, `libcdvd 2420`, `libpad 2410`,
`libdma 2400`, `libsdr 2400`, and `libgraph2400`. They support a 2.4.x SDK family,
not one version for every library member. Library code remains assembly.

## Reference projects and tool choices

Reviewed November 2026. These projects inform tool choices, not this game's
compiler flags or original source.

| Reference | Applied here or reason to differ |
| --- | --- |
| [PaRappa 2](https://github.com/parappadev/parappa2/tree/45694de3b6ed8d8bb0514e27bcaf091198698faf) | Splat/Ninja structure, assembly macros, and objdiff. MWCC requires native link objects and an LCF generated from Splat entries. |
| [3s-decomp](https://github.com/crowded-street/3s-decomp/blob/main/tools/lcf/generate_lcf.py) | Direct Splat-entry-to-LCF generation. Its game-specific alignment tables and assembly rewrites are unnecessary here. |
| [SPPS](https://github.com/Daniel-McCarthy/SPPS/blob/main/Makefile) | Also uses `-nodead` and compiler-only comparisons. Parsing GNU scripts and merging objects would add an unnecessary conversion step here. |
| [memory-of-alessa](https://github.com/dreamingmoths/memory-of-alessa/blob/main/Makefile) | Native MWLD, separate compiler/linker versions, and `-mno-branch-relocs`. Keep upstream mwccgap rather than adopting its fork and larger build framework. |
| [mh1j](https://github.com/2Tie/mh1j/blob/main/tools/lcf/generate_lcf.py) | Joint MWLD overlay regions, direct Splat entries, and LCF-written `MWo3` headers. These fit the existing generator without another build step. |

Assembler `-mno-pdr` and explicit `MWCIncludes` follow
[mh1j's Makefile](https://github.com/2Tie/mh1j/blob/main/Makefile), avoiding descriptor
removal and warning filtering. No additional build rules or conversion tools are needed.

[Decompals binutils v0.10](https://github.com/decompals/binutils-mips-ps2-decompals/releases/tag/v0.10)
sets assembler alignment directly. asm-differ uses Ubuntu objdump 2.42 because the
bundled 2.40 prints relocations preceding a selected function.
[decomp-toolkit](https://github.com/encounter/decomp-toolkit#dwarf-dump) supplies
DWARF 1 inspection; its GameCube/Wii reconstruction pipeline does not replace Splat.

This project has four Ninja rules: assembly, MWCC, MWLD, and checksums. Its progress
includes SDK code that PaRappa excludes, so percentages are not directly comparable.

## Shiftability

The images match at retail addresses; the complete program is not yet shiftable.
A native MWLD 2.4 relink with all five memory origins increased by `0x1000` moved
all 43,924 checked `R_MIPS_32` pointers and the headers' load addresses and initializer
bounds. Independent text, data, and BSS growth checks also preserved header sizes
and ELF memory bounds, including adding BSS to TOPPAGE. These checks do not establish
runtime correctness or complete instruction relocation coverage.

Remaining work:

- Replace remaining address-only imports with shared link-time definitions. Main
  and overlays reference one another; overlapping overlay addresses alone imply no dependency.
- Verify GP placement, heap bounds, data ownership, alignment, and code relocations
  under layout changes.

MWLD 2.4 is not established as the original linker version. `_gp`, overlay headers,
initializer table starts, and the empty exception table are layout-derived. The
initializer table contents and `linker_data` remain assembly. Keep unknown
references fatal and check every image byte.
