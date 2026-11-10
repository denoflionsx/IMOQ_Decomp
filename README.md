# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 542,476 | 886,336 | 61.2043% |
| GCMN | 1,138,568 | 1,888,136 | 60.3012% |
| DEMO | 53,248 | 53,248 | 100% |
| DESKTOP | 108,672 | 108,672 | 100% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **1,859,264** | **2,952,692** | **62.9684%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
