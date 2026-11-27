# Contributing

Land shared changes on the earliest applicable branch, then rebase descendants in order: infection → mutation → outbreak → quarantine. Check `git status` before edits and preserve unrelated work. Commit source and configuration only. Keep disc files, downloaded tools and generated output local.

- Run `ninja` before and after edits. All five retail hashes must pass. For structural or layout changes run both shift checks in [docs/build.md](docs/build.md). Preserve the modern GCC target. Keep verification in the existing build and shift checker.
- Compile every unit from source. Use linked symbols for pointers and boundaries. Preserve evidenced names, types, scope, field access and declaration order. Keep assembly fallbacks, absolute VRAM addresses and edits to generated binaries out of fixes.
- Retain the initial `#line 2 "<path>"` in MWCC files. Avoid bare line directives, blank-line padding, `name_counter` and DWARF-only stubs. On this release, preserve `#pragma stale_hascall` where it reproduces retail's uninitialized literal state.
- Mark artificial matching constructs with `// FAKEMATCH` and explain non-obvious cases. Replace them when a natural equivalent matches. Use `include/types.h` for portable widths, pointers and array assignment. Guard MWCC-specific code and layout checks with `__MWERKS__` and old GCC constraints with `__GNUC__ < 3`.
- Follow `.clang-format` (clang-format 18+, four spaces, Stroustrup braces, pointer stars with the type). Keep bodies multiline and wrapped call arguments one per line with the closing parenthesis on its own line. Allow up to 185 columns for conditions and 190 for call-less statements. Disable formatting around MWCC asm.
- Keep includes, types, externs, data, prototypes and functions in order. Preserve field offsets, type sizes, license notices and matching annotations. Use `//` to explain formats, hardware or non-obvious behavior.
