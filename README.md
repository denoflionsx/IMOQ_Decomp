# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Verified source bytes | Linked source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: | ---: |
| Main | 95,428 | 70,100 | 886,340 | 10.7665% |
| GCMN | 181,556 | 153,220 | 1,888,136 | 9.6156% |
| DEMO | 12,976 | 812 | 53,248 | 24.3690% |
| DESKTOP | 32,704 | 21,132 | 108,672 | 30.0942% |
| TOPPAGE | 16,300 | 16,300 | 16,300 | 100% |
| **Total** | **338,964** | **261,564** | **2,952,696** | **11.4798%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction.
