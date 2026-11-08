# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 171,468 | 886,340 | 19.3456% |
| GCMN | 343,612 | 1,888,136 | 18.1985% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 83,264 | 108,672 | 76.6196% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **666,600** | **2,952,696** | **22.5760%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
