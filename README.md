# .hack//Quarantine

Matching decompilation of the USA PlayStation 2 release, **SLUS_205.64**.

## Build

- Linux x86-64 (or WSL2 on a Linux filesystem)
- Python 3.11+ (`python3-venv`)
- `git`
- `ninja`
- `p7zip-full` (`7z`)
- `libc6-i386`

### Linux Dependencies

```sh
sudo apt install python3 python3-venv ninja-build git p7zip-full libc6-i386
```

### Clone the repository

```sh
git clone -b quarantine https://github.com/denoflionsx/IMOQ_Decomp.git
cd IMOQ_Decomp
python3 -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
```

### Prepare

Download the pinned toolchain, then extract `SLUS_205.64`, `GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, and `TOPPAGE.PRG` from your USA disc ISO into `iso/`:

```sh
python tools/setup.py
7z e '/path/to/Dot Hack Part 4 - Quarantine (USA).iso' -oiso SLUS_205.64 DATA/GCMN.PRG DATA/DEMO.PRG DATA/DESKTOP.PRG DATA/TOPPAGE.PRG
```

### Build

```sh
python configure.py
ninja
```

Run `ninja` after source edits. All five output hashes must pass. [Build options and relocation checks](docs/build.md)
