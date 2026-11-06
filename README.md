# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Verified source bytes | Linked source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: | ---: |
| Main | 70,976 | 70,100 | 886,340 | 8.0078% |
| GCMN | 132,088 | 132,088 | 1,888,136 | 6.9957% |
| DEMO | 0 | 0 | 53,252 | 0% |
| DESKTOP | 664 | 364 | 108,672 | 0.6110% |
| TOPPAGE | 16,300 | 16,300 | 16,300 | 100% |
| **Total** | **220,028** | **218,852** | **2,952,700** | **7.4518%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
