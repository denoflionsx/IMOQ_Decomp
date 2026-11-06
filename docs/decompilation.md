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
   (`.data`, `.rodata`, etc.) for sections owned by the compiled unit. An overlay
   unit's small data and vtables sit in main's layout; select them there with
   `o` entries after the `linker_entry: false` assembly, as `desktop` does.
5. Run `python configure.py --objdiff` and `ninja`. Check raw compiler output,
   relocation targets, BSS addresses, and image hashes. Remove all fallbacks
   before marking the unit complete.

Assembly includes must start in column one, as upstream mwccgap's parser requires.
`INCLUDE_RODATA` uses byte-array placeholders; check their compiler alignment
against the actual data type and retail layout. Typed declarations and assembly
alignment directives do not necessarily carry through.

## Layout and ownership

`configure.py` writes one Metrowerks linker command file from Splat's linker
entries; `ld_legacy_generation` keeps ROM order, including initializer code after
rodata. Compiled code entries use `linker_entry: false`; adjacent `o` entries name
the unit's functions. MWLD places an object's `.text` sections in compiler order.
Separate entries mark a unit whose retail order differs, as in `uprollstr`; its link
copy is reordered to match. This is provisional until the source emits retail order.
mwccgap keeps fallbacks at their source positions.

The retail link gathered every unit's `.sdata`, `.sbss`, and `.vtables` into main,
because GP-relative addressing reaches only main. File-local small data therefore
belongs to an overlay unit while living in main's image; the joint link resolves it
without exporting or renaming the statics.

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
A matching prefix or a relocation-masked comparison is insufficient. Code-free entropy declarations remain
provisional pending header reconstruction. Keep provisional fakematches labeled;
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
instruction off. `mwld.py` strips GNU-only sections and empty placeholder sections
from staged assembly objects. LCF file references cannot contain directories, so
objects are staged under flattened names. Unresolved references fall back to
Splat's fixed addresses, and aliases apply only where a reference is otherwise undefined.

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
| [PaRappa 2](https://github.com/parappadev/parappa2/tree/45694de3b6ed8d8bb0514e27bcaf091198698faf) | Splat/Ninja structure, assembly macros, and objdiff. We use Splat's linker output directly, overlay config folders, and pinned downloads. MWCC needs an ELF adapter and function-section selection. |
| [3s-decomp](https://github.com/crowded-street/3s-decomp/blob/main/Makefile) | Upstream mwccgap and separate library compiler flags. Its LCF generator and assembly rewrites are game-specific. |
| [SPPS](https://github.com/Daniel-McCarthy/SPPS/blob/main/tools/Scripts/convert_ld_to_lcf.py) | mwccgap, PS2 binutils, and decomp-toolkit. Its LCF converter depends on merged objects, a template, and inferred alignment. |
| [memory-of-alessa](https://github.com/dreamingmoths/memory-of-alessa/blob/main/Makefile) | Decompals binutils and `-mno-branch-relocs` for mwccgap. Its fork and extensive LCF template are unnecessary here. |
| [mh1j](https://github.com/2Tie/mh1j/blob/main/Makefile) | Its MWLD overlay regions and LCF-written `MWo3` headers model the joint link. Its encryption tools and selective byte checks do not replace full-image hashes. |

[Decompals binutils v0.10](https://github.com/decompals/binutils-mips-ps2-decompals/releases/tag/v0.10)
sets assembler alignment directly. asm-differ uses Ubuntu objdump 2.42 because the
bundled 2.40 prints relocations preceding a selected function.
[decomp-toolkit](https://github.com/encounter/decomp-toolkit#dwarf-dump) supplies
DWARF 1 inspection; its GameCube/Wii reconstruction pipeline does not replace Splat.

This project has five Ninja rules. Its progress includes SDK code that PaRappa
excludes, so percentages are not directly comparable.

## Shiftability

The images match at retail addresses; the complete program is not yet shiftable.
A `0x1000` main-image relink updated all 10,353 checked `R_MIPS_32` pointers into
main. That check does not establish runtime correctness or complete relocation coverage.

Remaining work:

- Replace absolute imports between main and overlays with shared link-time definitions.
  References exist in both directions.
- Generate overlay header addresses, sizes, and initializer bounds from the layout.
- Verify GP placement, heap bounds, data ownership, alignment, and code relocations
  under layout changes.

MWLD 2.4 now links all five images jointly and defines `_gp`, the initializer table
start, and the empty exception table from the layout. That linker version is not
established as original, and the `0x1000` shift has not been repeated with MWLD.
Overlay headers, the initializer table, and `linker_data` are still assembly, and
cross-image references named only by address keep Splat's fixed addresses.
Do not permit unresolved references or exclude bytes from the checksum.
