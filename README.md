# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 151,912 | 886,340 | 17.1392% |
| GCMN | 293,988 | 1,888,136 | 15.5703% |
| DEMO | 28,292 | 53,248 | 53.1325% |
| DESKTOP | 43,484 | 108,672 | 40.0140% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **533,976** | **2,952,696** | **18.0844%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
