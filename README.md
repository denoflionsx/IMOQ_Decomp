# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 203,340 | 886,340 | 22.9415% |
| GCMN | 485,644 | 1,888,136 | 25.7208% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 106,176 | 108,672 | 97.7032% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **863,416** | **2,952,696** | **29.2416%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
