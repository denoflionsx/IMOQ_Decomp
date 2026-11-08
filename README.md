# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 184,996 | 886,340 | 20.8719% |
| GCMN | 350,328 | 1,888,136 | 18.5542% |
| DEMO | 51,956 | 53,248 | 97.5736% |
| DESKTOP | 94,928 | 108,672 | 87.3528% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **698,508** | **2,952,696** | **23.6566%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
