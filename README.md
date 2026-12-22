# .hack//IMOQ

Build Infection, Mutation, Outbreak and Quarantine as a single PS2 DVD-9 image. IMOQ uses the Quarantine engine, all four US discs (`VERSION_US`), Japanese and English audio, and one save directory (`/BASLUS-20564DOTHACK`).

For matching retail builds, use the `infection`, `mutation`, `outbreak` or `quarantine` branch. Each supports US, JP, KR and all five PAL languages.

## Build and verify

Use Python 3.11 or newer and put Clang or GCC on `PATH` for the host LZ4 compressor. Place `infection.iso`, `mutation.iso`, `outbreak.iso` and `quarantine.iso` in the repository root. Run these commands there in a virtual environment.

```sh
python -m pip install -r requirements.txt
python tools/setup.py
python configure.py
ninja iso
python tools/verify_superrom.py
```

Setup installs ps2dev v2.0.0 (GCC 15.2, C++20, Binutils and `dvp-as`). Configure extracts fonts and writes `build.ninja`. Reconfigure after adding discs. The `--clean` option deletes `build/` and `assets/`, including walkthrough checkpoints.

| Target | Output |
| --- | --- |
| `ninja` or `ninja elf` | `build/SLUS_205.64` and four `MWo3` overlays under `build/DATA/` |
| `ninja repack` | LZ4-HC `DATA.BIN`, stream banks and asset catalogs |
| `ninja iso` | `build/IMOQ.iso` (about 6.1 GiB) |

For an ELF-only build, `quarantine.iso` or its extracted `iso/SLUS_205.64` supplies the fonts. Without all four discs, the build uses the checked-in catalogs. Repacking and ISO creation require all four discs.

The verifier checks the ELF, VU1 code, overlays, ISO layout, data and stream banks, voices, dialogue, subtitles and source conventions.

## PCSX2 walkthrough

`python tools/walkthrough/run.py --check` checks route coverage without launching PCSX2. The Windows runner uses localhost PINE, a temporary portable profile and a dedicated test card. It was tested with PCSX2 2.8.2.

```powershell
python configure.py --walkthrough
ninja iso
python -B tools/walkthrough/run.py --pcsx2 "D:\PCSX2\pcsx2-qt.exe" --bios "D:\PCSX2\bios\scph39001.bin"
```

Omit `--bios` for a configured portable installation. A fresh run replaces the test checkpoint on its first save. Use `--resume` to load it.

- `--until 317` stops after the stories and sidequests. A full run also follows one path per friendship mail thread and verifies the final save after a restart.
- `--all-portals` adds optional fights. `--play-streams` enables cutscenes.

Find `report.json`, `pcsx2.log` and `walkthrough.ps2` in `build/walkthrough/`. Failures exit nonzero. Scripted input, debug combat and fast dialogue limit coverage of balance, branching choices and audiovisual playback.

`--walkthrough` enables debug combat and test hooks. Use `python configure.py --debug-mode` for debug combat alone. Restore a normal build with `python configure.py` and `ninja iso`.

Adapted from the earlier IMOQ runner and the `IMOQ_Recomp` walkthroughs.
