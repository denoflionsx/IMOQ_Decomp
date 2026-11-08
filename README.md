# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 196,688 | 886,340 | 22.1910% |
| GCMN | 426,724 | 1,888,136 | 22.6003% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 102,808 | 108,672 | 94.6039% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **794,476** | **2,952,696** | **26.9068%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
