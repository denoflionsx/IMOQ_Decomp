# .hack//Mutation

Matching decompilation of the USA PlayStation 2 release, **SLUS_205.62**.
Matching work continues on the `mutation` branch. It is ported from the complete
.hack//Infection (SLUS_202.67) decompilation on the `infection` branch, which shares
the engine and most of the game code.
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
| Main | 677,328 | ~976,788 | ~69.3424% |
| GCMN | 1,066,152 | ~2,014,940 | ~52.9123% |
| DEMO | 15,760 | ~54,100 | ~29.1312% |
| DESKTOP | 110,000 | 110,000 | 100% |
| TOPPAGE | 3,752 | ~16,596 | ~22.6079% |
| **Total** | **1,872,992** | **~3,172,424** | **~59.0398%** |

Code progress includes libraries and excludes assembly fallbacks, the native startup
and SDK assembly, the VU microcode and the font images. Totals marked `~` count the
remaining Splat assembly, which still includes alignment padding.

The retail ELF is stripped, so the layouts take their unit boundaries and symbol names
from the Infection build: every Infection function and data input was located in the
Mutation images by relocation-masked comparison, and the relocations of the matched code
give the Mutation addresses of the symbols it references. Units identical in every section
compile from the Infection source and ported units from their Mutation source; the others
link from Splat assembly until ported.
Assembly data still holds raw words where a pointer-like value cannot be bound to a symbol,
so the current build is not yet shiftable.

See [CLAUDE.md](CLAUDE.md).
