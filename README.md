# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, and mwccgap, with objdiff and asm-differ for code comparisons.

| Image | Matched code bytes | Total code bytes | Matched |
| --- | ---: | ---: | ---: |
| Main | 70,100 | 886,340 | 7.9089% |
| GCMN | 132,088 | 1,888,136 | 6.9957% |
| DEMO | 0 | 53,252 | 0% |
| DESKTOP | 0 | 108,676 | 0% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **218,488** | **2,952,704** | **7.3996%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
