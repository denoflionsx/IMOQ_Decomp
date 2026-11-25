# Repository instructions

This is a matching PS2 decompilation of USA SLUS_202.67. See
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
- Work on `infection`. Fetch and integrate upstream before committing, then push each commit immediately.

## Repository layout

- `config/main.*`: main layouts, symbols, and checksum.
- `config/<overlay>/<overlay>.*`: the same files for `gcmn`, `demo`, `desktop`, and `toppage`.
- `config/iso.sha1`, `config/undefined_syms.txt`: shared input checksums and symbols.
- `src/`, `include/`: reconstructed source and declarations; `include/` also holds Sony's SDK 2.4.3 EE headers (KH1's copies, edits in the docs). `src/source` and `src/system` hold the game, `src/mw` and `src/msl` the Metrowerks runtime and MSL, and `src/sdk/<library>` the Sony libraries, newlib (`libc`, `libm`), and `libgcc`.
- `configure.py`: compilers and flags by source directory (`MWCC_UNITS`, `GCC_UNITS`), then the few files that differ. Prefer a directory setting to a per-file one.
- `iso/`: locally extracted retail files; ignored by Git.
- `asm/`, `assets/`, `build/`, `obj/`: generated files; ignored by Git.
- `tools/setup.py`: pinned tool downloads.
- `tools/buildtools/`: the compiler, VU assembler and linker wrappers and the ELF adapter.

## Code style

- Use four spaces, Stroustrup braces, no one-line function or control-statement bodies, and no cuddled `else`. Keep pointer `*` with the type.
- An `else` may share the preceding `}` line where comparison of the compiler object with retail verifies that spelling in the line table.
- A short guard and its action may share a line when the compiler object reproduces the retail row addresses with that layout.
- `.clang-format` uses the WebKit preset with Stroustrup brace placement. Use clang-format 18 or newer; it applies a conservative 170-column limit. Apply the wider single-line allowances below manually.
- Keep an `if` condition on one line up to 185 columns; wrap longer conditions within 170. Keep calls and ordinary statements within 170 columns. A readable statement without a function call may stay on one line up to 190.
- When a call wraps, put each argument on its own line, indent four spaces, and put the closing parenthesis on its own line. Apply the same layout to a nested call only when it needs to wrap.
- Preserve names, types, qualifiers, scope, include order, declaration order, and data order. Formatting is not a reason to rename recovered symbols or move declarations. Keep unknown `func_XXXXXXXX` / `D_XXXXXXXX` names until their purpose is established.
- Unless matching requires otherwise, keep declarations near the top in the established order: includes, macros/types, extern data, BSS/data/rodata, function declarations, functions. Keep data declarations in VRAM order.
- Recheck matching after comments, line layout, braces, types, or macros change. Preserve instruction boundaries inside Metrowerks assembly blocks.

```cpp
foo_bar = func_83123456(
    func_81123456(
        func_82123456(128, 256),
        actor.pos.x.whole,
        actor.pos.y.whole,
        actor.pos.z.whole + 1
    ),
    actor.pos.x.whole,
    actor.pos.y.whole,
    actor.pos.z.whole + 1
);
```

## Source comments

- Follow the concise approach used in [PaRappa 2](https://github.com/parappadev/parappa2/blob/main/src/main/cdctrl.c) and [KH1](https://github.com/ethteck/kh1/blob/main/src/disk.c): explain non-obvious behavior, data formats, units, ownership, hardware constraints, and unresolved assumptions.
- Use `//` for prose. Layout annotations are the exception: put `/* 0x00 */` or `/* 0x00 bit 0 */` before the field, and size/sizeof block comments after the struct/class declaration. Preserve their placement when cleaning comments. Keep required attribution.
- Remove comments that repeat the code, filename, retail source path, or DWARF provenance. Do not put match percentages, register-by-register diffs, experiment histories, or compiler-investigation transcripts in source. General compiler findings belong in `docs/decompilation.md`.
- Keep a necessary local caveat to one or two lines. Retain explicit `FAKEMATCH` labels on provisional matching constructs; comment cleanup must not disguise them as recovered source.

## Matching workflow

1. Find the owning file in the YAML, the target assembly, and its symbols. Check nearby code and matching archives for similar functions.
2. Build before editing to establish the current checksum status. Get the declarations, rodata ownership, and control flow right before chasing scheduling or registers.
3. Before writing or revising each function, generate [m2c pseudocode with its type context](docs/decompilation.md#starting-a-function-with-m2c) and use it as the base. Recover context declarations from the headers and retail DWARF; correct inferred types and restore inline APIs before tuning code generation.
4. Integrate, build, and diff compiler-only and mwccgap placeholder objects. Both
   must match before crediting source progress.
5. Check that the new code is actually linked.

Distinguish runtime-helper registers (`DroppedDouble` stand-ins) from literal `hascall` state (`#pragma stale_hascall`); see [File names and stale memory](docs/decompilation.md#file-names-and-stale-memory).

Label every provisional matching trick `// FAKEMATCH`, adding a few words only
when the trick is not evident. A function that needs one may be linked and counted once
ideas for a more natural match are exhausted; replace the trick when its
original form is recovered. Do not replace struct/class field access with
pointer arithmetic.

## Data migration

- Identify the section and type from references before migrating bytes: code, jump tables, strings, floats, etc.
- Preserve order, alignment, visibility, and ownership.
- Splat yaml: undotted `data`, `rodata`, and `bss` extract assembly. Dotted `.data`, `.rodata`, and `.bss` link the corresponding C++ object section; their names must match the owning C file.
- Pair rodata with its text first. Reconstruct the switch for jump tables; use float literals with the right precision.
- Use symbol metadata when supported by the disassembly: type, size, and ROM address. Check ownership before using `function_owner` or `force_migration`.
- If the checksum fails, check the first differing byte and map, section order/alignment, symbol coverage, and whether the dotted sections link the intended objects.
- Keep `decomp.yaml` and progress reports in sync with completed decomp/data work.

## Choosing the next file or function

Choose the next function within a TU by predicted difficulty:
`f_i = instruction_count + 3*branch_count + 2*jump_count + 2*label_count`

When choosing which TU to match next, use a similar formula:
`TU_score = Σ f_i * (f_i / k)^(p - 1)`
- p is the exponent controlling how much big functions are penalized relative to small ones. 1.5 probably works.
- k is a reference function size, such as the median function score.

Locks are per function. After selecting a function and before working on it, check that nobody else has an open `[LOCK]` issue naming it, then open an issue titled `[LOCK] <unit>: <function>` (for example `[LOCK] source/world: WORLD::MakeHill`) and assign it to yourself. A lock covers only the function it names; the rest of the translation unit stays open to everyone, so fetch and rebase before committing. Close the lock from the commit message when the function lands, or by hand when you stop working on it.

Translation-unit locks are retired. If you hold an open `[LOCK]` issue that names a whole file, close it and open function locks for the functions you are actively working on.

# References:

If you are ever in doubt, thoroughly check what the reference projects do, or rely on their knowledge and approaches for support.
Note that you can likely get a bunch of free SDK matched by borrowing already matched code from these.

## MWCC PS2 Decomps

- https://github.com/crowded-street/3s-decomp
- https://github.com/Daniel-McCarthy/SPPS
- https://github.com/dreamingmoths/memory-of-alessa
- https://github.com/2Tie/mh1j

## GCC PS2 Decomps

- https://github.com/parappadev/parappa2
- https://github.com/ethteck/kh1
