# .hack//Infection

The `infection` branch matches the retail PS2 program and four overlays (`GCMN`, `DEMO`, `DESKTOP`, `TOPPAGE`). For the combined game and runtime languages, use `IMOQ`.

| Region (`--version`) | Define | Disc program | MWCC |
| --- | --- | --- | --- |
| `us` | `VERSION_US` | `SLUS_202.67` | 3.0.1 |
| `jp` | `VERSION_JP` | `SLPS_251.21` | 2.4 |
| `kr` | `VERSION_KR` | `SLKA_250.80` | 3.0b38 |
| `pal` | `VERSION_PAL` | `HACK.01{E,F,G,I,S}` | 3.0b38 |

## Build

Use x86-64 Linux with glibc 2.38+ and Python 3.11+. On WSL2, use the Linux filesystem. On Debian 13 (LLVM 19), run these commands from the repository root.

```sh
sudo apt install git python3-venv p7zip-full libc6-i386 clang lld llvm
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r requirements.txt
python tools/setup.py
python configure.py --version us --disc '/path/to/Infection.iso'
ninja
```

US is the default. To change editions, reconfigure with the corresponding disc and run `ninja`. PAL accepts `--language english` (default), `french`, `german`, `italian` or `spanish`.

```sh
python configure.py --version pal --language french --disc '/path/to/Infection-PAL.iso'
ninja
```

Configure checks all five inputs against `iso.sha1`. Omit `--disc` after extraction. US uses `iso/` and `config/`. Other editions use subdirectories such as `iso/jp/` and `config/pal/french/`. Ninja verifies `build/*.rom` against `rom.sha1`. Add `--clean` to recreate `build/` and `assets/`.

## Japanese build

The original JP compiler remains unidentified. Setup patches MWCC 2.4 to save the return address with SD/LD and preserve array element types on assignment. The JP build links 271 source objects, four font objects and 149 objects extracted from the verified disc. See `[source]` in `config/jp/layout.toml` and `config/jp/split.tsv`. Use `ninja sources` to compile the remaining units too.

## Toolchain

- Keep source text in UTF-8. The MWCC wrapper encodes literals for the selected region.
- Setup installs the shared toolchain for all four games (MWCC, Wibo, EE GCC and the December 2000 MWLD). Set `MWCCPS2_RECOMP` to a local checkout to build the 3.0.1 compiler extensions from it.
- MWCC retains register allocation state across files. Preserve `stale_helper_args` for 3.0.1 and `[mwcc_batches]` order for the other compilers.
- To install the optional January 2002 MWLD, run `MWLDPS2_JANUARY='/path/to/mwldps2.exe' python tools/setup.py`. US selects it when installed. Use `--linker-profile december` to override that choice.
