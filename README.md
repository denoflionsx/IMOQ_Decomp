# .hack//Mutation

Matching decompilation of the USA PlayStation 2 release, **SLUS_205.62**.
It is complete on the `mutation` branch: every game and library unit of the five
images is built from source, with no assembly fallbacks; as in Infection, the fonts
are binary data and startup and the VU programs are assembly sources. It was ported from the complete .hack//Infection (SLUS_202.67)
decompilation on the `infection` branch, which shares the engine and most of the game
code.
The build links the main image and four overlays in one MWLD invocation. All five
load images match the USA release byte for byte, and `tools/verify_shift.py` checks that
the link stays correct when the layout moves.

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
| Main | 976,788 | 976,788 | 100% |
| GCMN | 2,014,924 | 2,014,924 | 100% |
| DEMO | 54,100 | 54,100 | 100% |
| DESKTOP | 110,000 | 110,000 | 100% |
| TOPPAGE | 16,596 | 16,596 | 100% |
| **Total** | **3,172,408** | **3,172,408** | **100%** |

Code progress includes libraries and excludes assembly fallbacks, the native startup
and SDK assembly, the VU microcode and the font images.

The retail ELF is stripped, so the layouts take their unit boundaries and symbol names
from the Infection build: every Infection function and data input was located in the
Mutation images by relocation-masked comparison, and the relocations of the matched code
give the Mutation addresses of the symbols it references. Units identical in every section
compile from the Infection source and ported units from their Mutation source; the others
link from Splat assembly until ported.
Assembly data still holds raw words where a pointer-like value cannot be bound to a symbol,
so the current build is not yet shiftable.

See [CLAUDE.md](CLAUDE.md).
