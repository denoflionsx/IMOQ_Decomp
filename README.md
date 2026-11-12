# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 811,396 | 886,336 | 91.5450% |
| GCMN | 1,856,484 | 1,888,136 | 98.3236% |
| DEMO | 53,248 | 53,248 | 100% |
| DESKTOP | 108,672 | 108,672 | 100% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **2,846,100** | **2,952,692** | **96.3900%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction. Initializer code is verified separately and excluded from these totals.
