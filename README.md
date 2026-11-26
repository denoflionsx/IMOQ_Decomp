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
| Main | 934,604 | ~941,788 | ~99.2372% |
| GCMN | 2,018,444 | ~2,023,356 | ~99.7572% |
| DEMO | 55,292 | 55,292 | 100% |
| DESKTOP | 113,624 | 113,624 | 100% |
| TOPPAGE | 16,896 | 16,896 | 100% |
| **Total** | **3,138,860** | **~3,150,956** | **~99.6161%** |

```sh
sudo apt install python3 python3-venv ninja-build git clang lld p7zip-full libc6-i386
```

The retail ELF is stripped, so the layouts take their unit boundaries and symbol names
from a reference build: Mutation's source compiled with Outbreak's compiler. Every
reference function and data input was located in the Outbreak images by
relocation-masked comparison, and the relocations of the matched code give the Outbreak
addresses of the symbols it references. All code, data, rodata, bss, sdata, sbss, vtables, and constructors compile from C/C++
source with zero remaining non-dotted assembly segments; only five `INCLUDE_ASM`
functions remain (`Func_str7100` and `Func_str0710` in `main/source/strdemo`,
`DUNGEON::SetItemBox` in `gcmn/source/dungeon`, and `ccMenuCtrl::GtListMenuDisp` and
`ccMenuCtrl::GtRecordMenuDisp` in `gcmn/source/menu`) due to MWCC 3.0b38 vs.
unreleased-retail register-allocation differences. Both `tools/verify_shift.py --delta 0x8000`
and `tools/verify_shift.py --base 0x108000` pass across all five images.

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
