# Build, Architecture, and Verification

Follow the setup commands in [README.md](../README.md). `python configure.py` extracts the font images from `quarantine.iso` (via [tools/buildtools/extract_images.py](../tools/buildtools/extract_images.py) and [config/layout.toml](../config/layout.toml)) and generates `build.ninja` using Python stdlib only (no third-party Python packages required). Re-run `python configure.py` whenever [config/layout.toml](../config/layout.toml) or [configure.py](../configure.py) changes.

## Modern PS2SDK Toolchain

The `IMOQ` branch drops Metrowerks CodeWarrior matching in favor of the modern `ps2dev` v2.0.0 Emotion Engine toolchain installed locally by [tools/setup.py](../tools/setup.py) into `tools/toolchain/ps2dev/`:

- **C/C++ Compiler**: `mips64r5900el-ps2-elf-gcc` / `g++` 15.2.0 (`-O3 -std=gnu++20 -fno-exceptions -fno-rtti -EL -march=r5900 -mtune=r5900 -mabi=n32 -mhard-float -msingle-float -fno-pic -G0 -mno-check-zero-division -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -ffunction-sections -fdata-sections`)
- **Assembler & VU1 Microcode**: GNU Binutils 2.45.1 (`mips64r5900el-ps2-elf-as -call_nonpic`) and `dvp-as` 2.45.1 (produces bit-exact 15,120-byte VU1 microcode from `src/system/ccInitDL.dsm`)
- **Precompiled Headers**: `include/prefix.pch` and `include/prefix_libcc3d.pch` built as GCC `.gch`

## Modern C++20 Architecture & Modability

The game and engine sources (`src/source/`, `src/system/`) compile warning-free under C++20 and replace legacy fixed-cap PS2 boilerplate with modular, data-driven structures while preserving PS2 binary/hardware/save (`ccSaveData`) compatibility:

- **Freestanding C++20 Core Utilities**: [include/msl_vector.h](../include/msl_vector.h) provides a clean freestanding C++20 `std::vector<T>` (`if constexpr` trivial-copy fast paths, move semantics, `emplace_back`, `reserve`, `resize`, `empty`, `const` overloads) replacing Metrowerks MSL; [include/source/registry.h](../include/source/registry.h) adds `imoq::Span<T>`, `Clamp`/`Min`/`Max`, and bounds-checked bitset helpers.
- **Virtual Polymorphic Hierarchies & Factory Tables**: All polymorphic base classes (`ROOTTOWN`, `EVENTAREA`, `ccSpcChar`, `ccEntryObj`, `Data_Control`, `ccPrimRadiate`) declare `virtual` destructors, eliminating type-switching deletion blocks in [src/source/world_man.cpp](../src/source/world_man.cpp) and replacing town/event-area instantiation switches with `constexpr` factory tables.
- **Dynamic Loaders & Manager Pools**: Arbitrary static caps have been replaced with dynamic `std::vector` storage in the scene file loader ([src/source/filelib.cpp](../src/source/filelib.cpp), removing the 128-file `ccHalt` and 16 direct-CCS limits), cutscene stream loader ([include/source/stream.h](../include/source/stream.h) / [src/source/stream.cpp](../src/source/stream.cpp), removing 16-part and 4-preload limits), effect/boss-effect managers ([include/source/effect2.h](../include/source/effect2.h), [include/source/bosseff.h](../include/source/bosseff.h)), BBS thread manager ([include/source/bbs.h](../include/source/bbs.h)), and area entity registration pools ([src/source/entctrl.cpp](../src/source/entctrl.cpp), with clean overlay-exit teardown).
- **Data-Driven Content Tables**: Item, equipment, skill, enemy, boss, gimmick, NPC, BBS, stream, movie, BGM wave, wallpaper, and web news counts and lookups derive dynamically from array sizes via `std::size` and `imoq::Span` accessors (`ccGetItemTable`, `ccGetEquipTable`, `ccGetSkillCount`, `ccGetEnemyCount`, `ccGetBossCount`, `ccGetGimmickCount`, `ccGetNpcCount`, `ccGetBbsThreadCount`, `ccGetStreamCount`, `ccGetMovieCount`, `ccGetWallCount`, `ccGetHtmlCount`) rather than hardcoded counts or parallel limit enums.

## Overlay & Memory Layout

[configure.py](../configure.py) generates a GNU LD linker script (`build/link.ld`) from [config/layout.toml](../config/layout.toml) that links the resident main program (`0x00100000`) and all four `MWo3` overlays (`GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, `TOPPAGE.PRG`) in one pass at a shared overlay base address:

- `source/mpeg`, `source/stfroll`, and `source/srdata` reside in `main` so Vol. 1–3 staff rolls and Vol. 2–4 opening FMVs can play during Desktop-to-Desktop volume transitions without overlay conflicts.
- [tools/buildtools/extract_images.py](../tools/buildtools/extract_images.py) validates every `MWo3` header, writes `build/DATA/*.PRG`, strips overlay/DVP sections via `objcopy`, and outputs the single-`PT_LOAD` bootable PS2 ELF (`build/SLUS_205.64`, leaving ~25 MiB of free `ccHeap` out of 32 MiB EE RAM).

## 4-in-1 Super-ROM Content, Dual-Audio Muxing, & LZ4-HC Compression

[tools/repack_assets.py](../tools/repack_assets.py) (with [tools/lz4_hc.c](../tools/lz4_hc.c)) and [tools/build_iso.py](../tools/build_iso.py) assemble 112 deduplicated files across 9 directories from all four US discs plus `build/` into an ECMA-119 ISO9660 DVD-9 image (`build/IMOQ.iso`):

- **Unified Dual-Audio Cutscene Streams (Zero Duplicated Cutscene Geometry)**:
  - Vol. 1 (`STREAM/STR1E.BIN`): Infection's `STR1.BIN` JP audio (with legacy 12-byte `0x2201` `CCSTRM_FSET_PCM` chunks upgraded to Quarantine's 16-byte `voice=0` format) muxed directly into Quarantine's `STR1E.BIN` (`voice=1`), eliminating the separate 338 MiB `STR1.BIN`.
  - Vol. 2 (`STREAM/STR2E.BIN`): Mutation's `STR2.BIN` JP audio (upgraded 12-byte → 16-byte `voice=0`) muxed directly into Quarantine's `STR2E.BIN` (`voice=1`), eliminating the separate 407 MiB `STR2.BIN`.
  - Vol. 3 (`STREAM/STR3E.BIN`, sourced from Outbreak's dual-audio bank), Vol. 4 (`STREAM/STR4E.BIN`), Common (`STREAM/STRCMNE.BIN`), and Sub-events (`STREAM/STRSUBE.BIN`): all natively dual-audio through `ccCd->fpStreamP[0..5]` and `streamTbl[140]`.
  - All 16 event voice banks (`VOICE/EVVOL1..4{,S}.BIN` + `VOICE_E/EVVOL1..4{_E,SE}.BIN`) and all 4 opening FMVs (`PSS/OPENING{,2,3,4}.PSS`) are included.
- **Fast Zero-Copy Standard LZ4 Frame Compression**:
  - Every compressed entry in `DATA/DATA.BIN` (all 1,072 files) and all 6 `STREAM/*.BIN` banks is recompressed with LZ4-HC into Standard LZ4 Frame (`0x184D2204`) using `32 KiB` (`0x8000`) independent blocks (matching `ccRingBufferTh::blockSize`) with uncompressed-block passthrough (`0x80000000`) for incompressible ADPCM audio blocks.
  - [src/system/ungzip.cpp](../src/system/ungzip.cpp) dispatches automatically on magic bytes (`0x184D2204` → zero-copy `DecodeLz4Frame()`, `0x1F8B` → legacy gzip fallback), delivering ~25x–40x faster decompression on the PS2 R5900 with zero extra output copies or CRC overhead.
  - [config/retail_tables.json](../config/retail_tables.json) preserves the immutable retail offset manifests so `ninja repack` is 100% deterministic and idempotent.
- **Seamless Progression & Saves**: `volumeNum` is mutable runtime state (`src/source/mother.cpp`) starting at Vol. 1 on a new game. Completing a volume's finale (`src/source/evmng.cpp`) runs its staff roll (`g_srDataGrpVol1` 28-page Infection roll for Vol. 1, 30-page Mutation/Outbreak rolls for Vol. 2–3, and 3D `ENDING.CCS` `ccStartStaffRoll4` for Vol. 4), prompts for Clear Save, converts the save in-place (`ccStartEventConvert` + `saveData->ConvGame`), plays the next volume's opening FMV, and transitions directly into the next volume's Desktop (`M202`/`M302`/`M402`). All four volumes share a single memory card directory (`/BASLUS-20564DOTHACK`), and loading any save automatically syncs `volumeNum` (and auto-converts Vol. 1–3 Clear Saves into the next volume).

## Verification

Run `python tools/verify_superrom.py` after `ninja iso`. It verifies:

1. Bootable ELF header, entry point, `PT_LOAD` layout, mutable `volumeNum`, ~25 MiB free `ccHeap`, `ccUngzip::DecodeLz4Frame`, all merged 4-volume symbols, bit-exact 15,120-byte VU1 microcode, and all four `MWo3` overlays.
2. ECMA-119 ISO9660 compliance (PVD, terminator, sorted directory records, sector alignment, DVD-9 size cap, `SYSTEM.CNF`, byte-exact match of all 12 built files on the ISO, absence of redundant `STR1.BIN`/`STR2.BIN`, and all 40 critical 4-volume assets).
3. In-bounds + Standard LZ4 Frame magic verification across all 1,072 `DATA.BIN` entries, full LZ4 decompression + CCS magic checks on `TITLE1..4.CCS`, `STFROLL1..3.CCS`, and `ENDING.CCS`, all 6 `STREAM/*.BIN` banks (including Gate Hacking `str7000Tbl*`), and full LZ4 decompression + dual-audio CCS (`voice=0` JP + `voice=1` EN) verification across Vol. 1–4.
4. In-bounds verification of all 16 `VOICE`/`VOICE_E` banks across Vol. 1–4 plus full population of all Vol. 1–4 dialogue (`evMsgTbl*`) and subtitle (`evStrMsgTbl`) tables.
5. Modern C++20 codebase cleanliness (zero `#line`, zero `__MWERKS__`, zero `DroppedDouble`, zero obsolete `#pragma`, zero `FAKEMATCH` comments, zero function-local struct/class definitions).

In addition to static verification, `build/IMOQ.iso` has been tested live end-to-end in an instrumented PCSX2 fork (`scph39001.bin` BIOS) covering cold boot, LZ4-HC `DATA.BIN` + all 6 dual-audio `STREAM/*.BIN` banks (including DVD-9 high-LBA reads past the 2,298,496-sector DVD-5 boundary), 3D Mac Anu (`GCMN.PRG`), memory card format/save/load, all four volume TOPPAGEs (`ver. 2.75`, `2.90`, `3.02`, `3.65`), all four finales and staff rolls (`STFROLL1..3.CCS` + 3D `ENDING.CCS`), all three automatic volume transitions (`OPENING2..4.PSS` + `ConvGame`), Vol. 1–4 Clear Save reload auto-conversion, and Vol. 4 post-game (`M416`).
