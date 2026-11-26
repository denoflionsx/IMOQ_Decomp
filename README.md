# .hack//Quarantine

Matching decompilation of the USA PlayStation 2 release, **SLUS_205.64**.
Matching work lives on the `quarantine` branch. It is ported from the complete
.hack//Outbreak (SLUS_205.63) decompilation on the `outbreak` branch, which shares the
engine, toolchain (patched MWCC 3.0b38, EE GCC 2.9/2.96, and January MWLD 3.0.1), and
most of the game code. The build links the main image and four overlays in one MWLD
invocation. All five load images match the USA release byte for byte.

## Build

- Linux x86-64 (or WSL2 on a Linux filesystem)
- Python 3.11+ (`python3-venv`)
- `git`
- `ninja`
- `p7zip-full` (`7z`)
- `libc6-i386`

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 972,132 | 972,132 | 100% |
| GCMN | 2,042,336 | 2,042,336 | 100% |
| DEMO | 55,388 | 55,388 | 100% |
| DESKTOP | 105,668 | 105,668 | 100% |
| TOPPAGE | 16,896 | 16,896 | 100% |
| **Total** | **3,192,420** | **3,192,420** | **100%** |

The totals are the linked C/C++ `.text` contributions in the five image maps.
They include libraries and exclude native startup and SDK assembly, VU microcode,
and font images.

The retail ELF is stripped, so the layouts take their unit boundaries and symbol names
from a reference Outbreak build. Every reference function and data input was located in
the Quarantine images by relocation-masked comparison, and all Quarantine changes and new
units (`source/fellow18`, `source/fellow19`, `source/fellow20`, `source/stfroll4`, and
`source/srdata4` in `GCMN.PRG`) have been reconstructed in C++. Compared to Outbreak,
Quarantine drops the four unused Kanji font bitmaps (`kf14x16`, `kf20x20`, `kfa14x16`,
`kfa20x20`), removes `source/stfroll` and `source/srdata` from `DESKTOP.PRG` (moving the
Vol. 4 credits roll into `GCMN.PRG` as `source/stfroll4`/`source/srdata4`), populates
`source/evWav4` data, and adds three new party fellows. C/C++ supplies all code, data,
rodata, bss, sdata, sbss, vtables, and constructors across all five images with zero
assembly fallbacks or `INCLUDE_ASM`. Both `tools/verify_shift.py --delta 0x8000` and
`tools/verify_shift.py --base 0x108000` pass across all five images.

```sh
sudo apt install git python3-venv p7zip-full libc6-i386
git clone -b outbreak https://github.com/denoflionsx/IMOQ_Decomp.git
cd IMOQ_Decomp
python3 -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
python tools/setup.py
7z e '/path/to/Outbreak.iso' -oiso SLUS_205.63 DATA/GCMN.PRG DATA/DEMO.PRG DATA/DESKTOP.PRG DATA/TOPPAGE.PRG
python configure.py
ninja
```

Run `ninja` after source edits. All five output hashes must pass. [Build options and relocation checks](docs/build.md)
