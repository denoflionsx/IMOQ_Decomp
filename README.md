# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 166,516 | 886,340 | 18.7869% |
| GCMN | 343,612 | 1,888,136 | 18.1985% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 78,340 | 108,672 | 72.0885% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **656,724** | **2,952,696** | **22.2415%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
