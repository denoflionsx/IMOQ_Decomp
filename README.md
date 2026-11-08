# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 190,140 | 886,340 | 21.4523% |
| GCMN | 370,972 | 1,888,136 | 19.6475% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 98,156 | 108,672 | 90.3232% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **727,524** | **2,952,696** | **24.6393%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
