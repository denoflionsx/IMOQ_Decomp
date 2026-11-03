# Notes on the compiler (CodeWarrior PS2 3.0.1, `mwccps2.exe`)

Findings from disassembling `mwccps2.exe` (build of Jan 23 2002, the compiler `configure.py` uses), plus experiments that confirm them. Addresses refer to that exe.

Reproduce the raw material with:

```bash
objdump -d -M intel --no-show-raw-insn tools/bin/compilers/mwcps2-3.0.1-020123/mwccps2.exe > build/mwcc/mwccps2.asm
```

```bash
python3 tools/pe_strings.py tools/bin/compilers/mwcps2-3.0.1-020123/mwccps2.exe > build/mwcc/strings.tsv
```

## Code generation pipeline

The back-end driver (around `0x436180`) runs these passes in order. The names are the compiler's own (from its dump labels):

1. code selection
2. coalesce registers (optimization level ≥ 1)
3. pipeline1, first CSE, peephole
4. macro expansion, CSE, loop-invariant code motion
5. coalesce registers again, scheduling (before register allocation)
6. second peephole, **register allocation**, peephole (after)
7. macro expansion, conditional-move optimization, `dividefix`
8. binary1, block optimization, scheduling (after register allocation)
9. **NOP insertion** (`0x4B2280`, level ≥ 3)

`0x437140` maps the optimization level to individual pass flags. Coalescing turns on at level 1; scheduling, the NOP pass and some loop passes at level 3.

The dump routine behind those labels (`0x4A64E0`) is an empty stub in the release build, so there is no hidden "print the IR" switch.

## Pragmas

The back-end pragma table (`0x534308`, a name pointer plus a 16-bit option id per entry) lists:

> little_endian, longlong, fp_library, debug_listing, interrupt, inline_intrinsics, far_call, **peephole, schedule, tailcall**, conditional_move, gencvtcheck, trunc, prefetch, sqrt, floatsp32, nofpregforblkmv, divbyzerocheck, nomacro, warn_inlineasm, cats, usefloatacc, **padloop**, dividefix, fast_fptosi, irocseglobaladdresses, fastmath, enable_vu0_registers, vu0_register_number, asmsemicolcomment, asmpoundcomment

The front end adds the usual Metrowerks set, including `opt_common_subs`, `opt_loop_invariants`, `opt_propagation`, `opt_unroll_loops`, `opt_lifetimes`, `opt_strength_reduction`, `opt_dead_code`, `opt_dead_assignments`, `optimize_for_size`, `global_optimizer`, `auto_inline` and `dumpir`.

Every pass can be switched per function with `#pragma <name> on|off|reset`. `tools/try_pragmas.py <file.cpp>` compiles a file with each pragma flipped and reports which functions get better or worse.

Result for `system/sysmem.cpp`: no single pragma fixes `InitFirst` or `_ccMalloc`, and every pragma that changes anything breaks matching functions. So the game was built with the defaults, and the remaining differences are in the source.

## NOP insertion

`0x4B1840` walks each block's instruction pairs and inserts `nop`s based on per-opcode flag bits (the table at `0x56E958`, built at startup by `0x48E800`; see `opcodes.tsv`). Notable rules:

- **Loads and HI/LO.** A load or `mfhi`/`mflo` result used too soon gets a `nop`. Most of these are already hidden by scheduling.
- **R5900 FPU erratum.** `mul.s`/`mul.d` followed by `mul.s`, `mul.d`, `mult` or `multu` gets one `nop` (option bit `0x2000`).
- **`padloop` is on by default.** It pads loops for the R5900 short-loop erratum, which explains the `nop`s at loop heads and exits in the game's code. Turning it off breaks matching functions.

The `nop` after the deliberate crash store (`sw $zero, 0($zero)`) is **not** produced by this pass. In source it needs an explicit `asm("nop")` (the `ccHalt()` macro in `sysmem.cpp`).

## Register coalescing (why two variables share a register or not)

`coalesceregisters` (`0x4A7310`) runs per register class: it builds the interference graph (`0x4A69C0`), then repeatedly merges copies (`0x4A6D10`) until nothing changes. For a copy `a = b` that survives to this point:

1. Simple copies are usually gone already: IR copy propagation removes a copy whose source is not used afterwards. Only copies where both sides stay alive reach this pass.
2. If `a` and `b` **interfere** (one is assigned while the other is still live), they are never merged. The copy instruction itself does not count as interference.
3. Copies to or from `$zero` are never merged.
4. Otherwise the **higher-numbered** virtual register is merged into the lower one, **unless the higher-numbered one is an operand of any call** in the function (an argument or a return value). Those registers sit in a "do not coalesce" set (`0x5535EC`), filled while scanning call instructions in `0x4A69C0`.

Interference is computed per live range (`opt_lifetimes` splits a variable into separate ranges when its assignments don't connect).

What this means when matching:

- **If the original keeps two variables in different registers and our code merges them:** the original has an overlap our code lacks. Usually one variable is reassigned while the other is still live, and those assignments are connected into one live range (some use is reachable from more than one assignment).
- **If ours keeps them apart and the original merges them:** the overlap in our code shouldn't be there, or one variable's assignments should be independent.
- **Declaration order didn't change which copies merge** in experiments (`build/exp`), but it does change which physical register each value gets. That's why reordering declarations fixed `AddTbl` and `ccMemReduce`. Try `tools/permute_decls.py` for register-*choice* differences, and rethink the data flow for *merge* differences.

Example: in `_ccMalloc` the original keeps `free` in `$s1` throughout and `now` in `$s2`, while a straightforward rewrite let the compiler split `free` and merge a piece into `now`. The fix was a source shape that connects `free`'s assignments. The top-down search's "out of memory" path jumps (`goto halt`) into the bottom-up path's halt block, which then falls through into code that uses `free`. With that in place the register allocation matched exactly; the last two instructions came from assigning `SearchFree`'s result inside the `if` condition.

## Register selection (the colorer)

The allocator (`0x4AF340`) runs build → coalesce → color → spill, up to 10 rounds per register class. The colorer (`0x4AED10`) is Chaitin-style:
- **Simplify** sweeps virtual registers in ascending number and pushes every node whose degree is below the number of available registers, repeating until none is left. When it gets stuck, it picks a spill candidate by cost ÷ degree.
- **Select** pops the stack, so **higher-numbered values pick first** and take the lowest free register.

Higher-numbered means created later. For named locals the number follows the order of **first assignment**, not declaration: in a test with two pointers, swapping the declarations changed nothing, but swapping the two assignments swapped their registers (the later-assigned one got the lower register). Compiler temporaries and split pieces of a variable get numbers as they are created.

Declaration order still changed the code in `AddTbl` and `ccMemReduce`, so it feeds in somewhere else as well (not yet understood). In `ccMemReduce` the original declaration order, known from the debug info, gives 15 differing instructions.

Practical consequences:
- When two named locals swap registers, change their declaration order (`tools/permute_decls.py`).
- When a temporary and a variable swap, change whether the value is a temporary inside an expression or assigned to a variable as its own statement. For `InitFirst`, writing the block end as `he = ht + heap_size;` followed by one expression for both 16-byte steps and the mask moved three values into the right registers.

## Inlining and address offsets

When a function is inlined, how it indexes a pointer decides whether the
caller's member offset gets folded into each load. `ccCmpChunkName(index->name,
...)` with `name` at offset 8:

- `((const u64*)name)[1]` keeps `index + 8` in its own register and loads
  `8(t1)`, `16(t1)`, ... (the standalone function is identical either way).
- `*(const u64*)(name + 8)` folds the offset: `16(a2)`, `24(a2)`, ... This is
  what the game has.

Locals of inlined functions are not in the debug info, so an inlined function's
body can be rewritten freely. For comparison, CodeWarrior 3.0.3 folds the offset
for both forms, but it drops the R5900 short-loop `nop` the game has, so it is
not the game's compiler.

## Hidden temporaries and parameters

Some functions use more values than the debug info lists locals for (sysdl's
GetWork has none at all). Two things explain it:

- **Inline helpers.** Locals of inlined functions are not in the debug info,
  so the extra values live in an inline function the caller calls
  (`GetWorkSub`, `Unify` in `sysdl.cpp`).
- **Reassigned parameters.** A value like `csize1 + 16` that is compared,
  tested and stored is often `csize1 += 16;` in the source. It also changes
  register choice: in `SearchFreeWork` only `size += 16` before computing
  `cadrs2` and `csize2` gives the game's registers.

`a == 0 && b == 0` compiles to two branches even when written as
`(a | b) == 0`. To get the game's single `or`, compute it into an int first:
`f = (int)a | (int)b; if (f == 0)`.

## Loop unrolling

Small constant-count loops are unrolled, so the loop structure in the game's
code shows how the source was nested. In `a2m` (`sysaxis.cpp`) the game keeps
an outer loop of 3 with three adds inside: that is a nested
`for (i) for (j) m[i][j] += xyz[i][j];` (the inner loop unrolled). Writing the
three adds out by hand unrolls the outer loop as well. Leftover register copies
inside a loop body (`move a0,a3`) are another sign of an unrolled inner loop.

## Checking locals against the debug info

Compile your version with `-g` and compare its debug-info locals with the game's (`docs/dwarf/<unit>.h`):
- MWCC lists locals in **reverse declaration order** (confirmed on our own objects).
- It lists locals of nested blocks and `for (int i…)` loops too.
- It does **not** list locals of inlined functions.

So if the game's debug info is missing a variable your version needs (like a loop counter), the original either reused another local or the code came from an inline function. `InitFirst`'s loop is written as `ccHeapFree::InitTbl()` for that reason.

## Opcode table

`opcodes.tsv` lists the 724 instruction forms the code generator knows:
- **index**: internal opcode number
- **mnemonic** and **operand format**
- **encoding**
- **flags**: used by the hazard and NOP logic
- **simulator name**
- **unit**: functional-unit class. `0xC000` is integer ALU, `0x8000` load/store, `0x10000`/`0x20000` are the HI/LO and HI1/LO1 pipes, `0x4003` the FPU.
- **latency**: the scheduler's latency. `lw`/`ld` 7, `mult` 4, `div` 36, `mul.s` 5, `mfhi` 3.

Regenerate it with `tools/mwcc_opcodes.py`. The latency column helps explain why the scheduler moved an instruction.

## Tools

- `tools/pe_strings.py <exe>`: strings with virtual addresses.
- `tools/pe_xref.py <exe> <addr>…`: find pointers to an address in the data sections.
- `tools/mwcc_opcodes.py <exe> <disassembly>`: rebuild `opcodes.tsv`.
- `tools/try_pragmas.py <file.cpp>`: flip each pragma and report match changes.
- `tools/permute_decls.py <file.cpp> <function>`: brute-force declaration order.
