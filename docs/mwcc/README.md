# CodeWarrior PS2 3.0.1: matching rules

Verified against `mwcps2-3.0.1-020123/mwccps2.exe` (Jan 23 2002), using x86 disassembly and controlled MIPS compilation probes. Addresses are executable virtual addresses. Source-shape observations below are examples, not universal rewrite rules.

SHA-256: `488675890770ef9940a0db12ae2181e729bad55bccd8991e0d370754e4a021b8`.

## Intermediate representations and tracing

The compiler has two useful internal IR layers: typed expression/statement IR, optimized as a linear-node control-flow graph by the frontend IRO, and target instruction IR with virtual registers, consumed by backend optimization and allocation. These are in-process representations, not a separate bytecode file.

The path is parsed trees → frontend IRO graph → regenerated trees → `expandIR32` → target instruction IR → register allocation/scheduling → machine code. Useful frontend entry points:

| Address | Role |
|---|---|
| `0x43A7F0` | Optimize a function and return its rewritten statement tree. |
| `0x4C38F0` / `0x4C0BA0` | Linearize statements / build the flowgraph. |
| `0x4C3E40` / `0x4BA140` | Regenerate trees / expand IR32. |
| `0x4C6520` / `0x4C6570` | Stage dump wrapper / graph printer. |

The frontend graph dumper survives in this executable behind two disabled gates. [tools/mwcc_ir.py](../../tools/mwcc_ir.py) verifies the compiler hash and instructions, then creates a private copy: it enables log initialization at `0x43AE19` and bypasses the stage-dump gate at `0x4C6525`. The original executable is preserved. `#pragma dumpir on` alone did not activate these dumps.

Run from the repository root in WSL Ubuntu Preview, using a source copy so the generated log stays under `build/`:

```bash
.venv/bin/python tools/mwcc_ir.py
mkdir -p build/mwcc/ir/sysmem
cp src/system/sysmem.cpp build/mwcc/ir/sysmem/sysmem.cpp
MWCIncludes=include tools/bin/wibo build/mwcc/mwccps2-ir.exe \
  -c -g -Cpp_exceptions off -O4,p -Iinclude \
  -o build/mwcc/ir/sysmem/sysmem.o build/mwcc/ir/sysmem/sysmem.cpp
```

This writes `build/mwcc/ir/sysmem/sysmem.log`, replacing the previous log. Dumps include named passes, expression operators, predecessor/successor edges, dominators and loop depths. A `sysmem.cpp` validation captured 798 stage dumps across 13 functions (6.7 MB); the complete 23,784-byte object was byte-identical to the stock compiler's output, including debug information.

Compare the earliest differing stage when investigating source shape. In the boolean probes, `&&` already has two branches at `IRO_BuildflowGraph`, while bitwise OR has one comparison. The OR temporary disappears during propagation/use-def cleanup, before backend allocation. These logs expose frontend transformations; physical-register allocation still needs separate backend instrumentation. The backend dump hook at `0x4A64E0` is a bare `ret`.

## Optimization levels

The level setters are `0x437140` (backend) and `0x43AE70` (frontend). The compiler's `-help all` describes the command-line presets; individual pragmas can override them.

| Setting | Relevant behavior |
|---|---|
| `-O0` | Clears level-controlled optimization flags; register allocation and target handling still run. |
| `-O1` | Enables dead-code elimination, peephole optimization and early coalescing. |
| `-O2` | Adds common-subexpression elimination and propagation. |
| `-O3` | Enables scheduling, tail calls, loop invariants, lifetime splitting, strength reduction, dead assignments and unrolling options. Passes still need applicable input. |
| `-O4` | Runs two outer frontend optimizer rounds instead of one (`0x43AA36`, `0x43AD59`); the command-line preset also enables intrinsics. |
| `,p` / `,s` | Select speed / space mode. Speed mode permits loop unrolling at level 3 or higher; `-O4,p` differs from plain `-O4`. |

The backend driver (`0x435FD0`) performs instruction selection, early coalescing/peephole/CSE/loop work, then scheduling before register allocation. Allocation is followed by further peephole and expansion work, conditional moves, divide fixes, block optimization, scheduling and final NOP handling. Instructions can change after registers are chosen.

A sum-loop probe produced 60 bytes with `-O4` and 280 bytes with `-O4,p`, including eight-way unrolling. Disabling only `opt_unroll_loops` produced 72 bytes: speed mode changes more than unrolling. Equal output for one function does not establish equivalent flags.

## Register allocation

A step-by-step description with the target's register tables and probe results is in [regalloc.md](regalloc.md).

The allocator works by register class (`0x4AF340`): build/coalesce the interference graph, simplify it, select physical registers, then rewrite spills and retry if selection fails.

- **Coalescing:** interfering values cannot merge. For an eligible copy, the higher virtual-register representative merges into the lower one (`0x4A6DF1–0x4A6E6B`). Register zero and a special trailing-call-operand constraint set restrict merging; this does not cover every call argument or return operand.
- **Simplification:** scan virtual IDs upward, removing nodes whose current degree is below the register budget and updating neighbors immediately. Repeat; spill candidates normally minimize cost/degree (`0x4AED10`). Selection uses reverse removal order, not a universal descending-ID order.
- **Physical choice:** remove colored neighbors from the available mask, then choose its lowest available bit. Paired values require aligned adjacent registers (`0x4AF080–0x4AF174`).
- **Saved registers:** the initial mask uses allocatable non-saved registers (`0x498D60`). If none fits, enable the next saved register and retry that node (`0x4AF17D`). Call-live values can require saved registers; prologue saves alone do not indicate allocator spills.
- **Spills:** uncolored nodes trigger rewriting at `0x50ADF0`, then another allocation attempt. The retry-counter diagnostic at `0x4AF3C0` is not a simple ten-round loop limit.

Rules measured by the compiler decomp (`MQCompiler_Decomp`, `docs/QUIRKS.md` and `answers/`; the practical summary is [../MATCHING.md](../MATCHING.md)):
- A function's own locals are coloured in **declaration order**, before its parameters. An **inlined** function's locals, its unsubstituted parameters and its return value are numbered below every caller local, so they're coloured after them (QUIRKS §10, "Numbering with inlines"). DWARF always lists locals in reverse declaration order and leaves out inlined functions' locals.
- A constructor keeps `this` in a stack slot when a base class or a member has a destructor (the `ccFellow` constructors need `~ccSpcChar()` declared; `ccLayer`'s member `ccDrawPacketCtrl` has an inline one).
- Evaluation order: in `p->f = v` with a constant or simple `v`, the value is evaluated first. In a call, arguments that are expressions (including a cast) are evaluated before the simple ones, so `Initialize((char**)tbl)` loads `tbl` before `this`. Inline calls bind their arguments right to left, `this` last.
- **Leaked helper-call state:** the compiler never clears the argument-register mask of its runtime-helper calls (`fptodp`, `dpadd`, ...), so register choices around them depend on earlier files compiled in the same run. The game was built many files per run. Every file is compiled after `tools/mwcc_warmup.cpp` in the same command, which recreates that state (it changes only `EigenVector`). Earlier files in a run do **not** change the float-constant stale bytes (tested).

There is no reliable source-local-to-register formula. Declaration order, assignment order, lifetime splitting, folding and coalescing interact. A pointer probe emitted identical code after either declaration-order or assignment-order swaps. Preserve order recovered from DWARF; investigate live ranges, calls and expressions before trying permutations.

## Scheduling and NOPs

- When enabled, scheduling runs before and after allocation (`0x436310`, `0x4366A3`). Disabling it in the loop probe exposed empty branch delay slots and changed instruction ordering.
- Final NOP processing is called unconditionally at `0x436717` (`0x4B2280`), including below `-O3`; scheduling state changes its strategy. The hazard walker is `0x4B1840`.
- `padloop` is separate: `0x4B0770` pads selected short-loop paths to an internal instruction count of eight. Non-size initialization enables `padloop` and `dividefix` (`0x437029`). A NOP near a loop need not be padding: the probe retained a loop-exit NOP with `padloop off`.
- In practice: a lone `nop` just before a loop's condition (`addiu; nop; slti; bnez`) in otherwise unscheduled code means speed mode (`-O2,p`), not a source difference. The gcmn files (`source/area`, `party`, `roottown`, `gimmick`) are `-O2,p -inline auto`; `party` needs `-inline auto` for its inlined member calls.
- `ccHalt()` explicitly emits its NOP through `__I_nop()` in `include/cchalt.h`; inline assembly is unnecessary.

The internal opcode table records instruction flags, execution-unit classes and scheduling latencies; see [opcodes.tsv](opcodes.tsv) and `tools/mwcc_opcodes.py`.

## Source shape and debug information

- **Inlining:** in `ccCmpChunkName`, byte-offset casts let caller member offsets fold into loads where indexed `u64*` arithmetic did not. Check both standalone functions and inlined callers. Narrow argument conversions are context-dependent: the probe's inline `u16` addition compiled identically by value and by reference.
- **Booleans:** the integer probe emitted two branches for `a == 0 && b == 0`, but one `or` and one branch for `(a | b) == 0`. Assigning the `or` to a local produced identical code; a temporary is not generally required.
- **Locals:** in project samples, ordinary locals appear in reverse declaration order, scoped locals retain nesting, and inline-helper locals are omitted from caller DWARF. Reassigned parameters and inline helpers can explain values absent from that local list.
- **RTTI:** the game is built with `-RTTI off` (in `MWCC_FLAGS`): its vtables start with two zero words and no `__RTTI__` records exist. With RTTI on, each class with virtual functions adds type-name strings and an `__RTTI__` record in `.rodata`, and the vtable's first word points at it.
- **String literals:** the game is built with `-str readonly` (in `MWCC_FLAGS`), which puts literals in `.rodata` (`"PCM"` in `syspcm.cpp`). Without it, short literals go to `.sdata` and are addressed through `$gp`.
- **Loop nesting:** small constant-count loops unroll, so the surviving loop structure shows the source nesting. `a2m` (`sysaxis.cpp`) keeps an outer loop of three adds: a nested `for (i) for (j)` with only the inner loop unrolled. Writing the three adds by hand unrolls the outer loop too.
- **Debug fidelity:** code equality does not establish debug equality. Preserve names, types, order and scopes, and check locations/block ranges separately. Unsigned gap arithmetic fixed code or location matches in `ccMemReduce`, `_ccMalloc` and `_ccFree`. `tools/dwarfcmp.py` checks names/order/nesting and coarse types, not full location/type fidelity.

## Reproducing the analysis

Run from the repository root in WSL:

```bash
mkdir -p build/mwcc
objdump -d -M intel --no-show-raw-insn tools/bin/compilers/mwcps2-3.0.1-020123/mwccps2.exe > build/mwcc/mwccps2.asm
.venv/bin/python tools/pe_strings.py tools/bin/compilers/mwcps2-3.0.1-020123/mwccps2.exe > build/mwcc/strings.tsv
```

Use `objdump --start-address=0x... --stop-address=0x...` for individual functions: a linear x86 dump can misdecode entries after padding. The backend pragma table at `0x534308` uses six-byte entries (name pointer, 16-bit option ID). Recognition alone does not prove target behavior.

Probe sources, objects, disassembly and `.text` hashes are in `build/mwcc/probes/`; rerun `.venv/bin/python build/mwcc/probes/run_probes.py` in this workspace. Existing tools: `pe_xref.py` finds data references, `try_pragmas.py` compares pragma variants, and `mwcc_opcodes.py` extracts the opcode table. Change one source or flag variable at a time.
