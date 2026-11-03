# CodeWarrior PS2 3.0.1: matching rules

Verified against `mwcps2-3.0.1-020123/mwccps2.exe` (Jan 23 2002), using x86 disassembly and controlled MIPS compilation probes. Addresses are executable virtual addresses. Source-shape observations below are examples, not universal rewrite rules.

SHA-256: `488675890770ef9940a0db12ae2181e729bad55bccd8991e0d370754e4a021b8`.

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

The allocator works by register class (`0x4AF340`): build/coalesce the interference graph, simplify it, select physical registers, then rewrite spills and retry if selection fails.

- **Coalescing:** interfering values cannot merge. For an eligible copy, the higher virtual-register representative merges into the lower one (`0x4A6DF1–0x4A6E6B`). Register zero and a special trailing-call-operand constraint set restrict merging; this does not cover every call argument or return operand.
- **Simplification:** scan virtual IDs upward, removing nodes whose current degree is below the register budget and updating neighbors immediately. Repeat; spill candidates normally minimize cost/degree (`0x4AED10`). Selection uses reverse removal order, not a universal descending-ID order.
- **Physical choice:** remove colored neighbors from the available mask, then choose its lowest available bit. Paired values require aligned adjacent registers (`0x4AF080–0x4AF174`).
- **Saved registers:** the initial mask uses allocatable non-saved registers (`0x498D60`). If none fits, enable the next saved register and retry that node (`0x4AF17D`). Call-live values can require saved registers; prologue saves alone do not indicate allocator spills.
- **Spills:** uncolored nodes trigger rewriting at `0x50ADF0`, then another allocation attempt. The retry-counter diagnostic at `0x4AF3C0` is not a simple ten-round loop limit.

There is no reliable source-local-to-register formula. Declaration order, assignment order, lifetime splitting, folding and coalescing interact. A pointer probe emitted identical code after either declaration-order or assignment-order swaps. Preserve order recovered from DWARF; investigate live ranges, calls and expressions before trying permutations.

## Scheduling and NOPs

- When enabled, scheduling runs before and after allocation (`0x436310`, `0x4366A3`). Disabling it in the loop probe exposed empty branch delay slots and changed instruction ordering.
- Final NOP processing is called unconditionally at `0x436717` (`0x4B2280`), including below `-O3`; scheduling state changes its strategy. The hazard walker is `0x4B1840`.
- `padloop` is separate: `0x4B0770` pads selected short-loop paths to an internal instruction count of eight. Non-size initialization enables `padloop` and `dividefix` (`0x437029`). A NOP near a loop need not be padding: the probe retained a loop-exit NOP with `padloop off`.
- `ccHalt()` explicitly emits its NOP through `__I_nop()` in `include/cchalt.h`; inline assembly is unnecessary.

The internal opcode table records instruction flags, execution-unit classes and scheduling latencies; see [opcodes.tsv](opcodes.tsv) and `tools/mwcc_opcodes.py`.

## Source shape and debug information

- **Inlining:** in `ccCmpChunkName`, byte-offset casts let caller member offsets fold into loads where indexed `u64*` arithmetic did not. Check both standalone functions and inlined callers. Narrow argument conversions are context-dependent: the probe's inline `u16` addition compiled identically by value and by reference.
- **Booleans:** the integer probe emitted two branches for `a == 0 && b == 0`, but one `or` and one branch for `(a | b) == 0`. Assigning the `or` to a local produced identical code; a temporary is not generally required.
- **Locals:** in project samples, ordinary locals appear in reverse declaration order, scoped locals retain nesting, and inline-helper locals are omitted from caller DWARF. Reassigned parameters and inline helpers can explain values absent from that local list.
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

Use `objdump --start-address=0x... --stop-address=0x...` for individual functions: a linear x86 dump can misdecode entries after padding. The backend pragma table at `0x534308` uses six-byte entries (name pointer, 16-bit option ID). Recognition alone does not prove target behavior. The backend dump hook at `0x4A64E0` is a bare `ret`; other dump facilities were not ruled out.

Probe sources, objects, disassembly and `.text` hashes are in `build/mwcc/probes/`; rerun `.venv/bin/python build/mwcc/probes/run_probes.py` in this workspace. Existing tools: `pe_xref.py` finds data references, `try_pragmas.py` compares pragma variants, and `mwcc_opcodes.py` extracts the opcode table. Change one source or flag variable at a time.
