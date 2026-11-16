# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
The build reconstructs the main image and four overlays.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 879,628 | 879,628 | 100% |
| GCMN | 1,888,136 | 1,888,136 | 100% |
| DEMO | 53,248 | 53,248 | 100% |
| DESKTOP | 108,672 | 108,672 | 100% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **2,945,984** | **2,945,984** | **100%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction. Initializer code is verified separately and excluded from these totals.

Hand-written assembly is excluded from both columns. That is 6,708 bytes of main's code: the game's native assembly (crt0, the kernel syscall gates in `RFU000_FullReset`, and the TLB and debug exception entries; 3,212 bytes) and newlib's R5900 `mem*` and `str*` routines, linked from their original assembly sources (3,496 bytes). objdiff's own report counts them: it gives main 883,124 of 886,336 bytes, with only the native assembly unmatched.

The VU microcode is not EE code and is outside these totals: `src/system/ccInitDL.dsm` holds the VU0 and VU1 programs (15,872 bytes with their VIF and DMA framing), which the SDK's `ee-dvp-as` reassembles exactly.
