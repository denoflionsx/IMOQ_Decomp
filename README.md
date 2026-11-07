# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 131,776 | 886,340 | 14.8674% |
| GCMN | 226,168 | 1,888,136 | 11.9784% |
| DEMO | 28,292 | 53,248 | 53.1325% |
| DESKTOP | 39,024 | 108,672 | 35.9099% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **441,560** | **2,952,696** | **14.9545%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
