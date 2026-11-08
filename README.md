# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 207,316 | 886,340 | 23.3901% |
| GCMN | 561,900 | 1,888,136 | 29.7595% |
| DEMO | 53,248 | 53,248 | 100% |
| DESKTOP | 107,712 | 108,672 | 99.1166% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **946,476** | **2,952,696** | **32.0546%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
