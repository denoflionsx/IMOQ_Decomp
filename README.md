# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 176,072 | 886,340 | 19.8651% |
| GCMN | 349,608 | 1,888,136 | 18.516% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 86,308 | 108,672 | 79.4206% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **680,244** | **2,952,696** | **23.0381%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
