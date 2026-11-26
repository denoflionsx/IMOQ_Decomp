# Building and Toolchain Notes

Standard setup and build commands are in [README.md](../README.md). This document covers the pinned compilers, Metrowerks extensions, linking, shift verification, and the optional modern GCC build.

## Compilers and profiles

All Windows toolchain binaries (`mwccps2.exe`, `asm_r5900_elf.exe`, `mwldps2.exe`) run under [Wibo](https://github.com/decompals/wibo); Wine is not required. `configure.py` selects compilers and flags by directory (`MWCC_UNITS`, `GCC_UNITS`):

| Directory / unit | Toolchain | Flags |
| --- | --- | --- |
| `src/source/`, `src/system/` | MWCC 3.0.1 (`mwccps2-recomp`) | `-O2,p -inline auto,level=8 -prefix build/prefix.mch` (`libcc3d` uses `prefix_libcc3d.pch`; `dtmenu` adds `-sym off`; `mwUtils_PS2` adds `-lang c++`) |
| `src/mw/` (except `gcc_wrapper.c`) | MWCC 3.0 | `-O3,p -inline auto,deferred -sdatathreshold 0 -RTTI on -Cpp_exceptions on -pragma "tailcall off" -sym off` (`MWRTTI` adds `-Isrc/msl -wchar_t on`; `ExceptionHandler` uses `-O4,p -Isrc/msl -wchar_t on`) |
| `src/mw/gcc_wrapper.c` | MWCC 3.0.1 (`mwccps2-recomp`) | `-O3,p -inline auto -sdatathreshold 0 -lang c++` |
| `src/msl/` (`iostream.cpp` uses 3.0.1) | MWCC 3.0 / 3.0.1 | `-Isrc/msl -O4,p -inline auto,level=8 -RTTI on -Cpp_exceptions on -wchar_t on -DNEWLIB_1_8` |
| `src/sdk/<Sony library>` | EE GCC 2.9-dtls13010 + its `as` | `-O2 -G0` (`diei`: `-Os -G0`; `tlbfunc`: `-fexceptions -fsjlj-exceptions`) |
| `src/sdk/libc/`, `libm/` | EE GCC 2.96 + 2.9-991111 `as` (`.S`: 2.9-dtls13010) | `-O2 -G0 -g -fno-builtin` (`fabsf`: `-mcpu=r4000`; `modff`: 2.96 `as -mcpu=r4000`) |
| `src/sdk/libgcc/period/` | EE GCC 2.96 + 2.96 `as` (`__fixsfdi`: 2.9-dtls13010 `as`) | `-O2 -G0 -g1` fine-grained modules (see `src/sdk/libgcc/period/integer/README.md`) |
| `crt0.s` / `ccInitDL.dsm` / `*.s` & fonts | `asm_r5900_elf.exe` / `ee-dvp-as` / bundled `mips-ps2-decompals-as` | Native startup, VU microcode, kernel assembly, and extracted `.vubin` fonts |

Five game/engine units override optimization after their includes with `#pragma optimization_level 4`: `libcc3d`, `libccs`, `libccs2`, `system`, and `water`.

**Linker profiles:** `tools/setup.py` downloads the public December 2000 MWLD 2.4 linker by default. To use the January 15, 2002 MWLD 3.0.1 linker from CodeWarrior for PS2 3.01 instead, install it with:

```sh
MWLDPS2_JANUARY='/path/to/Command Line Tools/mwldps2.exe' python tools/setup.py
```

`configure.py` selects the January linker automatically when installed and falls back to December otherwise; pass `--linker-profile january` or `--linker-profile december` to select explicitly. Both produce byte-identical retail ROMs.

## MWCC extensions, prefixes, and SDK headers

- **`mwccps2-recomp`:** `tools/setup.py` clones and builds [mwccps2-recomp](https://github.com/denoflionsx/mwccps2-recomp) with `clang` and `lld` (set `MWCCPS2_RECOMP` to use a local checkout). Its `line_path` extension reads line-1 `#line 2 "<path>"` as the file's logical name, paired with a fixed-length `/tmp` working directory in `mwcc_run.py`, keeping codegen independent of checkout path. Its `stale_hascall` extension runs with `MWRECOMP_HASCALL=off` so uninitialized float-literal `hascall` bytes read clear unless overridden by `#pragma stale_hascall(...)`.
- **`DroppedDouble` (`// FAKEMATCH`):** MWCC never clears runtime-helper argument-register masks across functions in a unit, so units that depend on prior double arithmetic keep a dead `DroppedDouble` helper that the link discards.
- **Precompiled headers:** Game units compile against `include/prefix.pch` (`build/prefix.mch`), precompiled with `-pragma "cats off"`. `system/libcc3d` uses `include/prefix_libcc3d.pch` (`LIBCC3D_IMPL`).
- **SDK headers:** Sony SDK 2.4.3 headers in `include/` are adapted from KH1's copies with five edits: MWCC 128-bit types in `eetypes.h`, 64-bit `u_long`/`slong` via `include/types.h`, `ThreadParam::entry` as `void*`, KH1's `f32`/static helper removed from `libvu0.h`, and `isceSifSetDChain` omitted from `sif.h`.

## Linking, overlays, and shift verification

`configure.py` verifies `config/iso.sha1`, extracts `iso/SLUS_202.67.rom` and the six font bitmaps (`assets/vu/*.bin`) listed in `config/layout.toml`, and generates `build.ninja`, `build/link.json`, and `compile_commands.json`. Pass `--noclean` to preserve existing `build/` and `assets/`.

`tools/buildtools/mwld.py` runs reachability pruning across all compiled objects, generates `build/link.lcf`, and invokes MWLD once to link `main` and all four overlays (`GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, `TOPPAGE.PRG`) into `build/SLUS_202.67.{elf,xMAP}` plus per-image `.rom` and `.map` files. The link derives 64-byte `MWo3` overlay headers from linked boundaries, places overlay `.sdata`/`.vtables` in `main`, aligns segment ends to `0x80` (`_align_segment`), bases overlays at `ORIGIN = AFTER(main)`, and defines `[symbols]` startup defaults (`_stack_size`, `_stack`, `_heap_size`). Ninja verifies all five ROMs against `config/rom.sha1`.

Verify native layout shiftability (tests shifted images, all relocations, linker boundaries, and VU address pairs):

```sh
python tools/verify_shift.py --delta 0x8000
python tools/verify_shift.py --base 0x108000
```

## Modern GCC build

An optional non-matching R5900 EABI build links `build/modern/IMOQ.elf` (untested on hardware) using current GNU tools:

```sh
sudo apt install gcc-mips-linux-gnu g++-mips-linux-gnu llvm
python configure.py --modern
ninja modern
```

It uses `src/modern/runtime.c`, `tools/buildtools/modern_vu.py`, portable types from `include/types.h` (`slong`/`ulong`, `spointer`/`upointer`, `ssize`/`usize`, `u128`, `ARRAY_ASSIGN`), and `#ifdef __MWERKS__` / `__GNUC__ < 3` guards.
