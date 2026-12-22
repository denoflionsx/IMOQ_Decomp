# .hack//IMOQ

IMOQ is the nonmatching build of Infection, Mutation, Outbreak and Quarantine on one PS2 DVD-9. It uses the Quarantine engine and one save directory (`/BASLUS-20564DOTHACK`).

For matching retail builds, use the `infection`, `mutation`, `outbreak` or `quarantine` branch. Each supports US, JP, KR and all five PAL languages.

## Build and verify

Place **one ISO per game from the same region** in the repository root. Any one of the sets below is enough. Filenames can be anything ending in `.iso`. Add another complete set to unlock its text languages.

| Set | Text |
| --- | --- |
| US | English (US) |
| PAL | English (PAL), French, German, Italian, Spanish |
| KR | Korean |
| JP | Japanese |

Use Python 3.11 or newer and put Clang or GCC on `PATH` for the host LZ4 compressor. Run these commands in a virtual environment.

```sh
python -m pip install -r requirements.txt
python tools/setup.py
python configure.py
ninja iso
python tools/verify_superrom.py
```

Setup installs ps2dev v2.0.0 (GCC 15.2, C++20, Binutils and `dvp-as`). Reconfigure after changing discs. The `--clean` option deletes `build/` and `assets/`, including walkthrough checkpoints.

Configure includes all complete sets and skips partial ones. To select a subset, use `python configure.py --regions pal jp`. Every requested set must be complete.

The first selected set in **US → PAL → KR → JP** order supplies the base game and default language. JP alone has Japanese audio and lacks 40 bonus wallpapers. Other bases include English and Japanese audio.

## Runtime languages

Choose **Option → Language → Text language** on the title screen, desktop or in-game. Changes take effect immediately. US and PAL English are separate choices. Saves remember the language. Use L1/R1 to change keyboard pages during registration.

**Voiceover** is independent. With one text language, the menu opens the available setting directly.

## Build targets

| Target | Output |
| --- | --- |
| `ninja` or `ninja elf` | `build/SLUS_205.64` and four `MWo3` overlays under `build/DATA/` |
| `ninja repack` | LZ4-HC `DATA.BIN`, asset catalogs and rebuilt Vol. 1 and 2 streams for the US base |
| `ninja iso` | `build/IMOQ.iso` |

For a US ELF-only build without a complete set, supply `quarantine.iso` or its extracted `iso/SLUS_205.64`. This uses the checked-in catalogs.

The verifier checks the ELF, VU1 code, overlays, ISO layout, data and stream banks, languages, fonts, gate keywords, voices, dialogue, subtitles and source conventions.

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
