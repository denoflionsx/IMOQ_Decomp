# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 131,856 | 886,340 | 14.8765% |
| GCMN | 251,880 | 1,888,136 | 13.3401% |
| DEMO | 28,292 | 53,248 | 53.1325% |
| DESKTOP | 40,008 | 108,672 | 36.8154% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **468,336** | **2,952,696** | **15.8613%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
