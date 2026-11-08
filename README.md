# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 164,016 | 886,340 | 18.5049% |
| GCMN | 336,772 | 1,888,136 | 17.8362% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 65,312 | 108,672 | 60.1001% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **634,356** | **2,952,696** | **21.4840%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
