# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 164,016 | 886,340 | 18.5049% |
| GCMN | 324,356 | 1,888,136 | 17.1786% |
| DEMO | 34,768 | 53,248 | 65.2945% |
| DESKTOP | 51,500 | 108,672 | 47.3903% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **590,940** | **2,952,696** | **20.0136%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
