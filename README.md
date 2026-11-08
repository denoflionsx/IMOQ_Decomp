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
| DEMO | 33,008 | 53,248 | 61.9892% |
| DESKTOP | 43,484 | 108,672 | 40.0140% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **581,164** | **2,952,696** | **19.6825%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
