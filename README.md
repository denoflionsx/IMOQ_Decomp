# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Verified source bytes | Linked source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: | ---: |
| Main | 75,932 | 70,100 | 886,340 | 8.5669% |
| GCMN | 157,552 | 148,896 | 1,888,136 | 8.3443% |
| DEMO | 812 | 812 | 53,248 | 1.5249% |
| DESKTOP | 26,356 | 21,132 | 108,672 | 24.2528% |
| TOPPAGE | 16,300 | 16,300 | 16,300 | 100% |
| **Total** | **276,952** | **257,240** | **2,952,696** | **9.3796%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
