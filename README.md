# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 197,072 | 886,340 | 22.2344% |
| GCMN | 427,732 | 1,888,136 | 22.6537% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 103,264 | 108,672 | 95.0236% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **796,324** | **2,952,696** | **26.9694%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
