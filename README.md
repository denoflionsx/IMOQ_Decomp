# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 194,088 | 886,340 | 21.8977% |
| GCMN | 418,228 | 1,888,136 | 22.1503% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 100,168 | 108,672 | 92.1746% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **780,740** | **2,952,696** | **26.4416%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
