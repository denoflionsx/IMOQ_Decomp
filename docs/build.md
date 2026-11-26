# Build and verification

Standard setup and build commands are in [README.md](../README.md). This document covers the pinned compilers, Metrowerks extensions, linking, shift verification, and the optional modern GCC build.

## Compilers and profiles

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

Verify native layout shiftability (Mutation's retail ELF is stripped, so the verifier compares relocations against the baseline native link, checking all five images, relocations, linker boundaries, and VU address pairs):

```sh
python tools/verify_shift.py --delta 0x8000
python tools/verify_shift.py --base 0x108000
```

## Modern GCC

With a MIPS Linux cross GCC/G++, GNU binutils and LLVM (`llvm-objcopy`) on PATH, build the R5900 EABI executable with the following. On distributions that package them, install `g++-mips-linux-gnu` and `llvm`. The output is `build/modern/IMOQ.elf`. Hardware execution is unverified.

```sh
sudo apt install gcc-mips-linux-gnu g++-mips-linux-gnu llvm
python configure.py --modern
ninja modern
```
