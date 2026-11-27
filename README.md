# .hack//Mutation

Matching decompilation of the US PlayStation 2 release (SLUS_205.62). The native build reproduces the main program image and all four overlays.

## Build

Use x86-64 Linux or a WSL2 Linux filesystem, Python 3.11 or newer, and your US disc. On Ubuntu or Debian, run the following. Replace the ISO path with your own.

```sh
sudo apt install git python3-venv p7zip-full libc6-i386 clang lld
git clone -b mutation https://github.com/denoflionsx/IMOQ_Decomp.git
cd IMOQ_Decomp
python3 -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
python tools/setup.py
7z e '/path/to/Mutation.iso' -oiso SLUS_205.62 DATA/GCMN.PRG DATA/DEMO.PRG DATA/DESKTOP.PRG DATA/TOPPAGE.PRG
python configure.py
ninja
```

Run `ninja` after source edits. All five output hashes must pass. [Build options and relocation checks](docs/build.md)
