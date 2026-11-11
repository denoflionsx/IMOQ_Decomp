# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 726,952 | 886,336 | 82.0177% |
| GCMN | 1,695,404 | 1,888,136 | 89.7925% |
| DEMO | 53,248 | 53,248 | 100% |
| DESKTOP | 108,672 | 108,672 | 100% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **2,600,576** | **2,952,692** | **88.0747%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
