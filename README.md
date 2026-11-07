# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 146,932 | 886,340 | 16.5774% |
| GCMN | 285,584 | 1,888,136 | 15.1252% |
| DEMO | 28,292 | 53,248 | 53.1325% |
| DESKTOP | 43,484 | 108,672 | 40.0140% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **520,592** | **2,952,696** | **17.6311%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
