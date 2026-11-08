# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 164,016 | 886,340 | 18.5049% |
| GCMN | 325,284 | 1,888,136 | 17.2278% |
| DEMO | 51,284 | 53,248 | 96.3116% |
| DESKTOP | 64,252 | 108,672 | 59.1247% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **621,136** | **2,952,696** | **21.0362%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
