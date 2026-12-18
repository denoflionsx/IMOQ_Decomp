# .hack//Quarantine

Matching decompilation of the US PlayStation 2 release (`SLUS_205.64`). Builds the main program image and all four overlays (`GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, `TOPPAGE.PRG`) and verifies all five outputs against `config/rom.sha1`.

## Build

Use x86-64 Linux or a WSL2 Linux filesystem, Python 3.11+, and your US disc.

```sh
sudo apt install git python3-venv p7zip-full libc6-i386
git clone -b quarantine https://github.com/denoflionsx/IMOQ_Decomp.git
cd IMOQ_Decomp
python3 -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
python tools/setup.py
7z e '/path/to/Quarantine.iso' -oiso SLUS_205.64 DATA/GCMN.PRG DATA/DEMO.PRG DATA/DESKTOP.PRG DATA/TOPPAGE.PRG
python configure.py
ninja
```

`python configure.py` checks `config/iso.sha1`, extracts font assets from `iso/SLUS_205.64`, and writes `build.ninja` (pass `--clean` for a fresh build).

## Toolchain Notes

- Game code and runtime build with MWCC 3.0b38 (with hash-verified constant-loader patches under Wibo), and Sony SDK/newlib/libgcc with EE GCC 2.9 / 2.96.
- `tools/setup.py` installs the December 2000 MWLD linker by default. To use the January 2002 linker from CodeWarrior for PS2 3.01, run `MWLDPS2_JANUARY='/path/to/mwldps2.exe' python tools/setup.py` and optionally select either via `python configure.py --linker-profile january|december`.
