# .hack//IMOQ — 4-in-1 Super-ROM

Unified PlayStation 2 build of all four `.hack//IMOQ` volumes (*Vol. 1: Infection*, *Vol. 2: Mutation*, *Vol. 3: Outbreak*, and *Vol. 4: Quarantine*) on a single DVD-9 disc image (`build/IMOQ.iso`).

Built from the Quarantine engine baseline with all four volumes' dialogue, dual-audio cutscenes (Japanese + English), voice banks, subtitles, opening FMVs, character/starter tables, and staff rolls merged in, enabling seamless progression from Vol. 1 through Vol. 4 on a single memory card directory (`/BASLUS-20564DOTHACK`). Compiled with a modern `ps2dev` GCC 15.2 / C++20 R5900 toolchain.

## Prerequisites

- Python 3.11+ and `ninja` on `PATH`
- Your four US PlayStation 2 disc images in the repository root:
  - `Dot Hack Part 1 - Infection (USA).iso`
  - `Dot Hack Part 2 - Mutation (USA).iso`
  - `Dot Hack Part 3 - Outbreak (USA).iso`
  - `Dot Hack Part 4 - Quarantine (USA).iso`

## Build & Verify

```sh
python tools/setup.py
python configure.py
ninja repack
ninja
ninja iso
python tools/verify_superrom.py
```

- `ninja repack` runs [tools/repack_assets.py](tools/repack_assets.py): muxes Vol. 1 (`STR1.BIN` + `STR1E.BIN` → `STR1E.BIN`) and Vol. 2 (`STR2.BIN` + `STR2E.BIN` → `STR2E.BIN`) into native dual-audio CCS containers (eliminating duplicated cutscene geometry) and recompresses `DATA.BIN` plus all 6 `STREAM/*.BIN` banks into Standard LZ4 Frame (`32 KiB` LZ4-HC blocks) for fast zero-copy PS2 decompression.
- `ninja` builds the bootable PS2 ELF (`build/SLUS_205.64`) and all four `MWo3` overlays (`build/DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG`).
- `ninja iso` streams all four retail discs plus the newly built binaries and repacked assets into `build/IMOQ.iso` (~6.3 GiB DVD-9, 112 files).
- `python tools/verify_superrom.py` validates the ELF, VU1 microcode, `MWo3` overlays, ISO9660 structure, LZ4-HC `DATA.BIN`, all 6 dual-audio `STREAM/*.BIN` banks (JP + EN), all 16 `VOICE`/`VOICE_E` banks, dialogue/subtitle tables, and codebase cleanliness.

See [docs/build.md](docs/build.md) for toolchain, overlay, and Super-ROM architecture details.
