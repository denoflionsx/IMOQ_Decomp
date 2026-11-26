# Contributing

This is a matching PS2 decompilation of .hack//Quarantine, USA SLUS_205.64, ported from the
Outbreak (SLUS_205.63) decompilation on the `outbreak` branch, itself ported from
Mutation (SLUS_205.62) on the `mutation` branch and Infection (SLUS_202.67) on the `infection` branch. See
[docs/build.md](docs/build.md) and [docs/decompilation.md](docs/decompilation.md).

- Check Git status before editing and preserve unrelated work.
- Edit Splat YAML directly. Do not patch generated assembly, linker scripts, or reconstructed C/C++ instruction bytes. Upstream mwccgap may replace its explicit assembly placeholders.
- Run `ninja` before and after matching changes. All five image hashes must pass.
- Do not add test suites. Verify changes with the build, retail checksums, and the relevant diff tools.
- Keep untouched translation units as `asm`. Partially decompiled MWCC units may link C/C++ with `INCLUDE_ASM`/`INCLUDE_RODATA` fallbacks; EE GCC units have none, and every source file must be linked by its layout. Diff compiler-only objects so assembly fallbacks never count as recovered source; mark a unit complete only after removing its fallbacks.
- Preserve names, types, scope, and declaration order supported by retail evidence. Keep unknown names until their purpose is established across callers and overlays.
- Follow the code and comment style below; preserve matching when formatting.
- Prefer a natural match. A construct that exists only to force one (a dead initializer or store, a self-assignment, a discarded read, arena padding and the like) is a FAKEMATCH: allowed once ideas for a more natural match are exhausted, and only with a `// FAKEMATCH` comment on it, plus a few words when the trick is not evident. Investigate compiler state separately from source.
- A dead store that only keeps a local retail's debug records list (value unknown, same code without it) is commented `// UNUSED: for DWARF` instead.
- Keep tool binaries, game files, generated dumps, and MQCompiler_Decomp.zip out of Git.
- `#pragma stale_hascall(...)` records where retail's compiler found a literal's `hascall` byte set; it is not a FAKEMATCH and needs no label. `#pragma stale_hascall reset` is one: it hands a unit back to whatever the memory holds.
- A `Dropped*` function labelled `// FAKEMATCH` stands in for code retail compiled and the link dropped: double arithmetic that leaves the runtime-helper registers set (`DroppedDouble`), or references that retail's records keep. Replace it when the unit's own source does the same.
- Start game sources and headers, `mw/gcc_wrapper.c`, and `msl/iostream.cpp` with their recorded name, `#line 2 "<path>"`. Give other headers and C includes under `include` their repository name as described in [File names and stale memory](docs/decompilation.md#file-names-and-stale-memory).
- A bare `#line N` may sit between functions or file-scope declarations to put the following code at its retail source lines, taken from retail's line tables. Never place one inside a function body.
- Prefer the standard tools installed by `tools/setup.py` over new project scripts.
- Use the pinned, unmodified mwccgap for partial units. Keep compiler-only comparisons separate from assembly fallbacks, and inspect the placeholder compilation when compiler state changes.
- Retail checksums do not prove shiftability. Keep pointers relocatable, derive boundaries from linked symbols, and document unresolved cross-image bindings rather than hiding them with fixed addresses.
- Follow [PaRappa 2](https://github.com/parappadev/parappa2)'s standard of plausible source reconstruction and minimal custom tooling.
- Before committing, update README's matched code bytes and percentages for main, each overlay, and the total.
- Prefer batching matches and related cleanup by translation unit; verify and commit the combined changes.
- Work on `quarantine`. Fetch and integrate upstream before committing, then push each commit immediately.

## Repository layout

- `config/layout.toml`, `config/iso.sha1`, `config/rom.sha1`: target unit order, font assets, startup symbols, alignment/order overrides, and checksums.
- `src/`, `include/`: game (`source/`, `system/`), Metrowerks runtime (`mw/`), Sony SDK/newlib/libgcc (`sdk/`), modern runtime stub (`modern/`), and Sony SDK 2.4.3 EE headers.
- `configure.py`, `tools/setup.py`, `tools/buildtools/`, `tools/verify_shift.py`: build generation, pinned toolchain setup, compiler/linker wrappers, and shift verifier.
- `iso/`, `assets/`, `build/`: local retail inputs and generated outputs (ignored by Git).

## Code and comment style

- Four spaces, Stroustrup braces, pointer `*` with the type, no one-line function or control bodies, and no cuddled `else`.
- Format game and engine C++ with `.clang-format` (clang-format 18+, WebKit + Stroustrup, 170-column base; manual allowance up to 185 for `if` conditions and 190 for call-less statements; wrapped calls place one argument per line with `)` on its own line). Wrap MWCC `asm` blocks in `// clang-format off` / `// clang-format on`.
- Keep declarations near the top in order: includes, macros/types, extern data, BSS/data/rodata, prototypes, functions. Recheck matching after any formatting change.
- Use `//` for prose explaining non-obvious behavior, formats, or hardware constraints. Keep `/* 0x00 */` field-offset and trailing struct-size block comments, `// FAKEMATCH` labels, and license notices intact. Do not add code-restating, diff, or investigation-history comments.
