# .hack//IMOQ — 4-in-1 Super-ROM

Unified PlayStation 2 build of all four `.hack//IMOQ` volumes (*Vol. 1: Infection*, *Vol. 2: Mutation*, *Vol. 3: Outbreak*, and *Vol. 4: Quarantine*) on a single DVD-9 disc image (`build/IMOQ.iso`).

Built from the Quarantine engine baseline with all four volumes' dialogue, dual-audio cutscenes (Japanese + English), voice banks, subtitles, opening FMVs, character/starter tables, and staff rolls merged in on a single memory card directory (`/BASLUS-20564DOTHACK`). Compiled with a modern `ps2dev` GCC 15.2 / C++20 R5900 toolchain.

## Prerequisites

- Python 3.11+ (stdlib only), `ninja`, and a host C compiler (`gcc` or `clang`, for `tools/lz4_hc.c`) on `PATH`
- Your four US PlayStation 2 disc images in the repository root:
  - `infection.iso`
  - `mutation.iso`
  - `outbreak.iso`
  - `quarantine.iso`

## Build & Verify

```sh
python tools/setup.py
python configure.py
ninja iso
python tools/verify_superrom.py
```

- `python tools/setup.py` installs the pinned `ps2dev` v2.0.0 Emotion Engine toolchain (`mips64r5900el-ps2-elf-gcc`/`g++` 15.2.0, GNU Binutils 2.45.1, `dvp-as`) into `tools/toolchain/ps2dev/`.
- `python configure.py` extracts font images from `quarantine.iso` (`config/layout.toml`) and generates `build.ninja` (pass `--clean` for a fresh build, or `--debug-mode` for an optional `IMOQ_DEBUG_MODE` build).
- `ninja repack` runs `tools/repack_assets.py` to repack `DATA.BIN` into LZ4-HC frames and build the dual-audio `STREAM/*.BIN` banks.
- `ninja` builds the bootable PS2 ELF (`build/SLUS_205.64`) and all four `MWo3` overlays (`build/DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG`).
- `ninja iso` writes `build/IMOQ.iso` (~6.3 GiB DVD-9).
- `python tools/verify_superrom.py` validates the ELF, VU1 microcode, `MWo3` overlays, ISO9660 layout, `DATA.BIN`, all `STREAM/*.BIN` banks, all 16 `VOICE`/`VOICE_E` banks, dialogue/subtitle tables, and codebase cleanliness.

## PCSX2 walkthrough

On Windows with PCSX2 2.8.2, build the instrumented ISO and run the four volumes on one test card.

```powershell
python configure.py --walkthrough
ninja iso
python -B tools/walkthrough/run.py --pcsx2 "D:\PCSX2\pcsx2-qt.exe" --bios "D:\PCSX2\bios\scph39001.bin"
```

The runner uses a temporary portable profile, localhost PINE and uncapped speed. It never uses your cards. Omit `--bios` to use the BIOS configured in a portable installation.

- `--check` compares the route with the event tables without launching PCSX2.
- `--resume` loads the last successful save in `build/walkthrough/walkthrough.ps2`. A fresh run replaces that checkpoint on its first save.
- `--until 317` stops after all story and quest groups. The full run also raises friendship with gifts and follows one route through each mail thread after the epilogue.
- `--all-portals` adds optional encounters. `--play-streams` enables cutscene playback.

See `build/walkthrough/report.json` for results and `build/walkthrough/pcsx2.log` for emulator output. A failed step exits nonzero. Debug combat, scripted actions, fast dialogue and skipped movies test progression. They do not verify normal combat balance, every conversation branch or audiovisual playback.

Run `python configure.py` and `ninja iso` to restore a normal build.

The test hooks and scenarios adapt the earlier IMOQ runner and the `IMOQ_Recomp` walkthroughs.
