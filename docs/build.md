# Build and verification

Follow the [setup commands](../README.md). `python configure.py` verifies `config/iso.sha1`, extracts the fonts listed in `config/layout.toml` and writes the Ninja build. Reconfigure after changing the layout or build scripts. Existing outputs are reused. Pass `--clean` for a fresh build.

## Native toolchain

The game uses MWCC 3.0.1 with the pinned mwccps2-recomp extensions. Setup builds them with Clang and LLD. Set `MWCCPS2_RECOMP` to use a local checkout. The runtime and MSL also use MWCC 3.0. The line-path extension and the default clear literal state reproduce checkout-independent code generation and retail float literals. Wibo runs Metrowerks tools in a fixed-length guest path. The EE GCC 2.9 and 2.96 toolchains build the Sony SDK, newlib and libgcc. Per-unit flags and precompiled headers are in [configure.py](../configure.py). Sony SDK 2.4.3 headers in `include/` derive from KH1's copies. [Fine-grained libgcc sources](../src/sdk/libgcc/period/integer/README.md)

The layout lists object order, alignment exceptions, fonts and startup symbols. MWLD links the main program and four overlays in one pass. It derives overlay headers and load addresses from section boundaries. Ninja checks the five resulting images against `config/rom.sha1`.

Setup installs the December 2000 linker. To use the January 2002 linker from CodeWarrior for PS2 3.01, run the following before configuring. Configure prefers January when installed. Select either explicitly with `--linker-profile january` or `--linker-profile december`.

```sh
MWLDPS2_JANUARY='/path/to/Command Line Tools/mwldps2.exe' python tools/setup.py
```

## Relocation checks

After a matching build, grow startup by 32 KiB and independently move the whole image to a new base. Both checks verify the five images, relocated references and linker boundaries. The retail ELF contains relocation tables, so the verifier also compares the baseline link's relocation metadata with the disc.

```sh
python tools/verify_shift.py --delta 0x8000
python tools/verify_shift.py --base 0x108000
```

## Modern GCC

With a MIPS Linux cross GCC/G++, GNU binutils and LLVM (`llvm-objcopy`) on PATH, build the R5900 EABI executable with the following. On distributions that package them, install `g++-mips-linux-gnu` and `llvm`. The output is `build/modern/IMOQ.elf`. Hardware execution is unverified.

```sh
python configure.py --modern
ninja modern
```
