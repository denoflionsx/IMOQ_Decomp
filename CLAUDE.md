# Contributing

100%-matched, shiftable PS2 decompilation of .hack//Mutation (USA, `SLUS_205.62`) on branch `mutation`, derived from `infection`. Shared changes land on `infection` first and cascade `infection -> mutation -> outbreak -> quarantine`. See [docs/build.md](docs/build.md).

## Core rules

- Check `git status` before editing and preserve unrelated work. Keep tool binaries, `iso/` files, and generated outputs out of Git.
- Run `ninja` before and after edits; all five retail image SHA-1s (`SLUS_205.62`, `GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, `TOPPAGE.PRG`) must pass `OK`. Do not add test suites or patch generated build artifacts.
- Preserve shiftability: keep all pointers relocatable, derive boundaries from linked symbols, and never hardcode VRAM addresses. Verify structural or layout changes with `python tools/verify_shift.py --delta 0x8000` and `python tools/verify_shift.py --base 0x108000`.
- Preserve the optional modern GCC build (`python configure.py --modern && ninja modern`): use `include/types.h` (`slong`/`ulong`, `spointer`/`upointer`, `ssize`/`usize`, `u128`, `ARRAY_ASSIGN`), guard MWCC-only asm and layout assertions with `#ifdef __MWERKS__`, and guard GCC 2 constraints with `__GNUC__ < 3`.
- Keep every unit compiled from source; do not reintroduce assembly fallbacks or `INCLUDE_ASM`.
- Preserve retail-evidenced names, types, scope, and declaration/VRAM order. Never replace struct or class field access with raw pointer arithmetic.
- Keep line-1 `#line 2 "<path>"` on MWCC sources and headers (required for checkout-path-invariant codegen). Do not add bare `#line N`, `#pragma name_counter`, artificial blank-line padding, or DWARF-only stubs.
- `#pragma stale_hascall(...)` records retail's uninitialized-literal state (not a `FAKEMATCH`). Label every non-natural matching construct (`DroppedDouble`, layout/rodata anchors, dead initializers, volatile tricks) with `// FAKEMATCH` (brief reason if non-obvious), and remove it whenever a natural match is found.

## Repository layout

- `config/layout.toml`, `config/iso.sha1`, `config/rom.sha1`: target unit order, font assets, startup symbols, alignment/order overrides, and checksums.
- `src/`, `include/`: game (`source/`, `system/`), Metrowerks runtime and MSL (`mw/`, `msl/`), Sony SDK/newlib/libgcc (`sdk/`), modern runtime stub (`modern/`), and Sony SDK 2.4.3 EE headers.
- `configure.py`, `tools/setup.py`, `tools/buildtools/`, `tools/verify_shift.py`: build generation, pinned toolchain setup, compiler/linker wrappers, and shift verifier.
- `iso/`, `assets/`, `build/`: local retail inputs and generated outputs (ignored by Git).

## Code and comment style

- Four spaces, Stroustrup braces, pointer `*` with the type, no one-line function or control bodies, and no cuddled `else`.
- Format game and engine C++ with `.clang-format` (clang-format 18+, WebKit + Stroustrup, 170-column base; manual allowance up to 185 for `if` conditions and 190 for call-less statements; wrapped calls place one argument per line with `)` on its own line). Wrap MWCC `asm` blocks in `// clang-format off` / `// clang-format on`.
- Keep declarations near the top in order: includes, macros/types, extern data, BSS/data/rodata, prototypes, functions. Recheck matching after any formatting change.
- Use `//` for prose explaining non-obvious behavior, formats, or hardware constraints. Keep `/* 0x00 */` field-offset and trailing struct-size block comments, `// FAKEMATCH` labels, and license notices intact. Do not add code-restating, diff, or investigation-history comments.
