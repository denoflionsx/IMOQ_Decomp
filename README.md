# .hack//Outbreak

Matching decompilation of the USA PlayStation 2 release, **SLUS_205.63**.
Matching work continues on the `outbreak` branch. It is ported from the complete
.hack//Mutation (SLUS_205.62) decompilation on the `mutation` branch, which shares the
engine and most of the game code. Outbreak's game code was compiled with a build of
MWCC 3.0b38 (March 2003) instead of Mutation's 3.0.1; setup patches the public 3.0b38
to load 64-bit constants as retail's build did (see the decompilation notes).
The build links the main image and four overlays in one MWLD invocation. All five
load images match the USA release byte for byte.

## Build

- Linux x86-64 (or WSL2 on a Linux filesystem)
- Python 3.11+ (`python3-venv`)
- `git`
- `ninja`
- `clang` and `lld`
- `p7zip-full` (`7z`)
- `libc6-i386`

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 243,340 | ~941,788 | ~25.8381% |
| GCMN | 738,548 | ~2,015,144 | ~36.6499% |
| DEMO | 39,468 | ~55,292 | ~71.3810% |
| DESKTOP | 21,428 | ~113,632 | ~18.8574% |
| TOPPAGE | 3,904 | ~16,892 | ~23.1115% |
| **Total** | **1,046,688** | **~3,142,748** | **~33.3049%** |

```sh
sudo apt install python3 python3-venv ninja-build git clang lld p7zip-full libc6-i386
```

The retail ELF is stripped, so the layouts take their unit boundaries and symbol names
from a reference build: Mutation's source compiled with Outbreak's compiler. Every
reference function and data input was located in the Outbreak images by
relocation-masked comparison, and the relocations of the matched code give the Outbreak
addresses of the symbols it references. Units identical in every section compile from
the Mutation source and ported units from their Outbreak source; the others link from
Splat assembly until ported.
Assembly data still holds raw words where a pointer-like value cannot be bound to a symbol,
so the current build is not yet shiftable.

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
