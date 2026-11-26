# Build and verification

Standard setup and build commands are in [README.md](../README.md). This document covers the pinned compilers, the MWCC 3.0b38 patch, linking, shift verification, and the optional modern GCC build.

## Compilers and profiles

The game and runtime use MWCC 3.0b38. Setup hash-checks the four constant-loader patches that reproduce retail unsigned 64-bit immediates. The compiler writes dependency files beside its inputs. Wibo runs Metrowerks tools in a fixed-length guest path. The EE GCC 2.9 and 2.96 toolchains build the Sony SDK, newlib and libgcc. Per-unit flags and precompiled headers are in [configure.py](../configure.py). Sony SDK 2.4.3 headers in `include/` derive from KH1's copies. [Fine-grained libgcc sources](../src/sdk/libgcc/period/integer/README.md)

The layout lists object order, alignment exceptions, fonts and startup symbols. MWLD links the main program and four overlays in one pass. It derives overlay headers and load addresses from section boundaries. Ninja checks the five resulting images against `config/rom.sha1`.

Setup installs the December 2000 linker. To use the January 2002 linker from CodeWarrior for PS2 3.01, run the following before configuring. Configure prefers January when installed. Select either explicitly with `--linker-profile january` or `--linker-profile december`.

```sh
MWLDPS2_JANUARY='/path/to/Command Line Tools/mwldps2.exe' python tools/setup.py
```

## Relocation checks

## MWCC 3.0b38 patch, prefixes, and SDK headers

- **MWCC 3.0b38 constant-loader patch:** Retail's compiler matches MWCC `3.0b38-030307` in alignment, inlining, and register allocation, except retail loads top-bit-set unsigned 64-bit constants without `3.0b38`'s `pcpyld` (matching `3.0b22-020926`). `tools/setup.py` patches four jumps in `3.0b38` (file offsets `0xA068E`, `0xA06DE`, `0xA07B1`, `0xA088A`, pinned by SHA-256) to restore the `020926` integer-constant loader. `mwcc_run.py` compiles in a fixed-length `/tmp` working directory and relocates `3.0b38`'s beside-source `.d` dependency files; `elf_patcher.py` runs with `--align-all-rodata`.
- **`DroppedDouble` (`// FAKEMATCH`):** MWCC never clears runtime-helper argument-register masks across functions in a unit, so units that depend on prior double arithmetic keep a dead `DroppedDouble` helper that the link discards.
- **Precompiled headers:** Game units compile against `include/prefix.pch` (`build/prefix.mch`), precompiled with `-pragma "cats off"`. `system/libcc3d` uses `include/prefix_libcc3d.pch` (`LIBCC3D_IMPL`).
- **SDK headers:** Sony SDK 2.4.3 headers in `include/` are adapted from KH1's copies with five edits: MWCC 128-bit types in `eetypes.h`, 64-bit `u_long`/`slong` via `include/types.h`, `ThreadParam::entry` as `void*`, KH1's `f32`/static helper removed from `libvu0.h`, and `isceSifSetDChain` omitted from `sif.h`.

## Linking, overlays, and shift verification

`configure.py` verifies `config/iso.sha1`, extracts `iso/SLUS_205.64.rom` and the two English font bitmaps (`assets/vu/*.bin`) listed in `config/layout.toml`, and generates `build.ninja`, `build/link.json`, and `compile_commands.json`. Pass `--noclean` to preserve existing `build/` and `assets/`.

`tools/buildtools/mwld.py` runs reachability pruning across all compiled objects, generates `build/link.lcf`, and invokes MWLD once to link `main` and all four overlays (`GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, `TOPPAGE.PRG`) into `build/SLUS_205.64.{elf,xMAP}` plus per-image `.rom` and `.map` files. The link derives 64-byte `MWo3` overlay headers from linked boundaries, places overlay `.sdata`/`.vtables` in `main`, aligns segment ends to `0x80` (`_align_segment`), bases overlays at `ORIGIN = AFTER(main)`, and defines `[symbols]` startup defaults (`_stack_size`, `_stack`, `_heap_size`). Ninja verifies all five ROMs against `config/rom.sha1`.

Verify native layout shiftability (Quarantine's retail ELF is stripped, so the verifier compares relocations against the baseline native link, checking all five images, relocations, linker boundaries, and VU address pairs):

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
