# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 135,072 | 886,340 | 15.2393% |
| GCMN | 260,028 | 1,888,136 | 13.7717% |
| DEMO | 28,292 | 53,248 | 53.1325% |
| DESKTOP | 40,608 | 108,672 | 37.3675% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **480,300** | **2,952,696** | **16.2665%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
