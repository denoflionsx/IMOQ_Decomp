# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 597,852 | 886,336 | 67.4521% |
| GCMN | 1,313,676 | 1,888,136 | 69.5753% |
| DEMO | 53,248 | 53,248 | 100% |
| DESKTOP | 108,672 | 108,672 | 100% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **2,089,748** | **2,952,692** | **70.7743%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
