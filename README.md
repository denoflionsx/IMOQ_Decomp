# .hack//Quarantine (PAL)

Matching decompilation of the European PlayStation 2 release (SLES_524.68) in its five languages. The disc holds one set of programs per language: `HACK.04E`, `HACK.04F`, `HACK.04G`, `HACK.04I` and `HACK.04S`, each with its own overlays. Files listed under `[source]` in `config/layout.toml` are built from source; the rest are cut from the retail programs by `config/split.tsv`. Each build makes the main program image and all four overlays (`GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, `TOPPAGE.PRG`) of one language and verifies all five outputs against `config/rom.sha1`.

## Build

Use x86-64 Linux or a WSL2 Linux filesystem, Python 3.11+, and your European disc.

```sh
sudo apt install git python3-venv p7zip-full libc6-i386
git clone -b quarantine https://github.com/denoflionsx/IMOQ_Decomp.git
cd IMOQ_Decomp
python3 -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
python tools/setup.py
7z e '/path/to/Quarantine.iso' -oiso HACK.04E PRG_PR/GCMN.PRG PRG_PR/DEMO.PRG PRG_PR/DESKTOP.PRG PRG_PR/TOPPAGE.PRG
python configure.py
ninja
```

## Languages

English is the default. For another language, extract its programs to a directory of its own and name it when configuring:

| Language | Extract to | Files on the disc |
| --- | --- | --- |
| `french` | `iso/french` | `HACK.04F`, `PRG_PRF/*.PRG` |
| `german` | `iso/german` | `HACK.04G`, `PRG_PRG/*.PRG` |
| `italian` | `iso/italian` | `HACK.04I`, `PRG_PRI/*.PRG` |
| `spanish` | `iso/spanish` | `HACK.04S`, `PRG_PRS/*.PRG` |

```sh
7z e '/path/to/Quarantine.iso' -oiso/french HACK.04F PRG_PRF/GCMN.PRG PRG_PRF/DEMO.PRG PRG_PRF/DESKTOP.PRG PRG_PRF/TOPPAGE.PRG
python configure.py --language french
ninja
```

All languages share `src/`. Long tables of text are in `include/source/` (English) and `include/<language>/source/`; short texts and numbers use `LOCALIZED(english, french, german, italian, spanish)` from `include/language.h`. `config/<language>/` holds the addresses, checksums and layout changes of each language. Source files are UTF-8, and the build converts accented letters to the game's Windows-1252.

## Configuration

`python configure.py` checks `config/iso.sha1`, extracts font assets from `iso/HACK.04E`, and writes `build.ninja` (pass `--clean` for a fresh build).

## Toolchain Notes

- Game code and runtime build with MWCC 3.0b38 (with hash-verified constant-loader patches under Wibo), and Sony SDK/newlib/libgcc with EE GCC 2.9 / 2.96.
- `tools/setup.py` installs the December 2000 MWLD linker by default. To use the January 2002 linker from CodeWarrior for PS2 3.01, run `MWLDPS2_JANUARY='/path/to/mwldps2.exe' python tools/setup.py` and optionally select either via `python configure.py --linker-profile january|december`.
