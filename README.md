# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 131,776 | 886,340 | 14.8674% |
| GCMN | 245,400 | 1,888,136 | 12.9969% |
| DEMO | 28,292 | 53,248 | 53.1325% |
| DESKTOP | 39,696 | 108,672 | 36.5283% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **461,464** | **2,952,696** | **15.6286%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
