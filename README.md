# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 155,048 | 886,340 | 17.4931% |
| GCMN | 319,668 | 1,888,136 | 16.9303% |
| DEMO | 30,276 | 53,248 | 56.8585% |
| DESKTOP | 43,484 | 108,672 | 40.0140% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **564,776** | **2,952,696** | **19.1275%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
