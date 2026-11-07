# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 132,480 | 886,340 | 14.9469% |
| GCMN | 260,028 | 1,888,136 | 13.7717% |
| DEMO | 28,292 | 53,248 | 53.1325% |
| DESKTOP | 40,280 | 108,672 | 37.0657% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **477,380** | **2,952,696** | **16.1676%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
