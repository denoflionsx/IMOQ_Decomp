# IMOQ
This is a matching PS2 decomp. The target is `build/*.elf`. These instructions apply to the whole repo.

- Check `git status --short` before editing.
- Keep project changes out of submodules. Fix the project-owned source or build rules.
- Edit the source of generated files; don't patch split assembly, linker output, or `build/` by hand.

## Building
TODO: simple build instructions.

## Code style

- If not exposed by debug symbols, strings, DWARF, etc. keep unknown `func_XXXXXXXX` / `D_XXXXXXXX` names until their purpose is clear. Names and types need to fit all callers and overlays.
- Use four-space indentation, braces, keep pointer `*` with the type.
- Don't add fixed-address aliases or `volatile` just to force allocation. Introduce compound statement macros only when there is codegen evidence for them.
- Unless required for matching, keep declarations near the top in the established file order: includes, macros/types, extern data, BSS/data/rodata, function declarations, functions. Keep data declarations in VRAM order unless matching requires otherwise.

## Matching

After every instances of having just matched a function, open a console window and output the ␇ character.

1. Find the owning file in the YAML, the target assembly, and its symbols. Check nearby code and matching archives for similar functions. Investigate suspicious boundaries before trying to force the cpp to fit.
2. Build before editing to establish the current checksum status. Get the declarations, rodata ownership, and control flow right before chasing scheduling or registers.
3. If matching stalls, read the target instructions again and reconsider the locals and control flow. m2c can turn compiler-created temporaries into misleading source variables. Try a different source shape before spending more time permuting the same one. Changes to loop form, local lifetimes, or arm order need fresh comparisons; earlier gains may not carry over.

Use a standalone compile with the same declarations and game flags for quick experiments, then verify in the full owning file and normal ROM build.

## Nonmatching

```c
#ifdef NON_MATCHING
// nonmatching function body
#else
INCLUDE_ASM("asm/nonmatchings/path/function.s")
#endif
```

## Data and splits

- Identify the section and type from references before migrating bytes: code, jump tables, strings, floats, etc. Leave mixed/unknown blobs raw until size, alignment, and references agree.
- Preserve order, alignment, visibility, and ownership. Use uninitialized declarations for BSS.
- Undotted `data`, `rodata`, and `bss` extract assembly. Dotted `.data`, `.rodata`, and `.bss` link the corresponding C object section; their names must match the owning C file.
- Pair rodata with its text first. Reconstruct the switch for jump tables; use float literals with the right precision. Keep byte views of word data when needed instead of changing the stored layout.

## Choosing the next file or function

When matching TUs within a function, match them in predicted difficulty order using this formula:
`f_i = instruction_count + 3*branch_count + 2*jump_count + 2*label_count`

When choosing which TU to match next, use a similar formula:
`TU_score = Σ f_i * (f_i / k)^(p - 1)`
- p is the exponent controlling how much big functions are penalized relative to small ones. 1.5 probably works.
- k is a reference function size, such as the median function score.

After selecting a file but before proceeding with decomplication create an issue on the repo with the title containing "[LOCK]" and the name of the file. Before proceeding with a file make sure another user has not opened an issue with the lock tag for that file. Once you create the issue assign it to yourself and proceed with decomplication. Close the issue via commit message when committing the results.