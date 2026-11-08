# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 205,264 | 886,340 | 23.1586% |
| GCMN | 500,196 | 1,888,136 | 26.4915% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 106,580 | 108,672 | 98.0749% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **880,296** | **2,952,696** | **29.8133%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
