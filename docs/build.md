# Build and verification

Standard setup and build commands are in [README.md](../README.md). This document covers the pinned compilers, the MWCC 3.0b38 patch, linking, shift verification, and the optional modern GCC build.

## Compilers and profiles

All Windows toolchain binaries (`mwccps2.exe`, `asm_r5900_elf.exe`, `mwldps2.exe`) run under [Wibo](https://github.com/decompals/wibo); neither Wine nor `mwccps2-recomp` is required. `configure.py` selects compilers and flags by directory (`MWCC_UNITS`, `GCC_UNITS`):

| Directory / unit | Toolchain | Flags |
| --- | --- | --- |
| `src/source/`, `src/system/` | MWCC 3.0b38 (patched) | `-O2,p -inline auto,level=8 -prefix build/prefix.mch` (`libcc3d` uses `prefix_libcc3d.pch`; `dtmenu` adds `-sym off`; `mwUtils_PS2` adds `-lang c++`) |
| `src/mw/` (except `gcc_wrapper.c`) | MWCC 3.0b38 (patched) | `-O4,p -inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on -pragma "tailcall off" -pragma "padloop off" -sym off` |
| `src/mw/gcc_wrapper.c` | MWCC 3.0b38 (patched) | `-O3,p -inline auto -sdatathreshold 0 -lang c++` |
| `src/sdk/<Sony library>` | EE GCC 2.9-dtls13010 + its `as` | `-O2 -G0` (`diei`: `-Os -G0`; `tlbfunc`: `-fexceptions -fsjlj-exceptions`) |
| `src/sdk/libc/`, `libm/` | EE GCC 2.96 + 2.9-991111 `as` (`.S`: 2.9-dtls13010) | `-O2 -G0 -g -fno-builtin` (`fabsf`: `-mcpu=r4000`; `modff`: 2.96 `as -mcpu=r4000`) |
| `src/sdk/libgcc/period/` | EE GCC 2.96 + 2.96 `as` (`__fixsfdi`: 2.9-dtls13010 `as`) | `-O2 -G0 -g1` fine-grained modules (see `src/sdk/libgcc/period/integer/README.md`) |
| `crt0.s` / `ccInitDL.dsm` / `*.s` & fonts | `asm_r5900_elf.exe` (3.0b38) / `ee-dvp-as` / bundled `mips-ps2-decompals-as` | Native startup, VU microcode, kernel assembly, and extracted `.vubin` fonts |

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

`configure.py` verifies `config/iso.sha1`, extracts `iso/SLUS_205.63.rom` and the six font bitmaps (`assets/vu/*.bin`) listed in `config/layout.toml`, and generates `build.ninja`, `build/link.json`, and `compile_commands.json`. Pass `--noclean` to preserve existing `build/` and `assets/`.

`tools/buildtools/mwld.py` runs reachability pruning across all compiled objects, generates `build/link.lcf`, and invokes MWLD once to link `main` and all four overlays (`GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, `TOPPAGE.PRG`) into `build/SLUS_205.63.{elf,xMAP}` plus per-image `.rom` and `.map` files. The link derives 64-byte `MWo3` overlay headers from linked boundaries, places overlay `.sdata`/`.vtables` in `main`, aligns segment ends to `0x80` (`_align_segment`), bases overlays at `ORIGIN = AFTER(main)`, and defines `[symbols]` startup defaults (`_stack_size`, `_stack`, `_heap_size`). Ninja verifies all five ROMs against `config/rom.sha1`.

Verify native layout shiftability (Outbreak's retail ELF is stripped, so the verifier compares relocations against the baseline native link, checking all five images, relocations, linker boundaries, and VU address pairs):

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
