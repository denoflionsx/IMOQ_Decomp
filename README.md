# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 135,072 | 886,340 | 15.2393% |
| GCMN | 262,852 | 1,888,136 | 13.9212% |
| DEMO | 28,292 | 53,248 | 53.1325% |
| DESKTOP | 40,608 | 108,672 | 37.3675% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **483,124** | **2,952,696** | **16.3621%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
