# .hack//Mutation

Matching decompilation of the USA PlayStation 2 release, **SLUS_205.62**.

## Build

- Linux x86-64 (or WSL2 on a Linux filesystem)
- Python 3.11+ (`python3-venv`)
- `git`
- `ninja`
- `clang` and `lld`
- `p7zip-full` (`7z`)
- `libc6-i386`

### Linux Dependencies

```sh
sudo apt install python3 python3-venv ninja-build git clang lld p7zip-full libc6-i386
```

### Clone the repository

```sh
git clone -b mutation https://github.com/denoflionsx/IMOQ_Decomp.git
cd IMOQ_Decomp
```

### Install Python requirements

```sh
python3 -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
```

### Prepare

Download and build the pinned toolchain, then extract `SLUS_205.62`, `GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, and `TOPPAGE.PRG` from your USA disc ISO into `iso/`:

```sh
python tools/setup.py
7z e '/path/to/Dot Hack Part 2 - Mutation (USA).iso' -oiso SLUS_205.62 DATA/GCMN.PRG DATA/DEMO.PRG DATA/DESKTOP.PRG DATA/TOPPAGE.PRG
```

### Build

```sh
python configure.py
ninja
```

See [docs/build.md](docs/build.md) for toolchain details, shift verification, and the optional modern GCC build.
