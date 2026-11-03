# How mwccps2 3.0.1 allocates registers

Read from the x86 code of `mwcps2-3.0.1-020123/mwccps2.exe` (SHA-256 `488675…21b8`) and checked with compile probes (`build/mwcc/ra/probe.cpp`). Addresses are virtual addresses in that exe. The allocator is a Chaitin/Briggs graph colorer with iterated coalescing, run once per register class.

## Driver (`0x4AF340`)

For each of the 7 register classes that has virtual registers:

1. Build the interference graph and coalesce copies (`0x4A72E0`).
2. Simplify the graph into a stack (`0x4AED10`).
3. Select registers from the stack (`0x4AF040`).
4. If any node got no register: rewrite it with stack spills (`0x50ADF0`) and start again from 1. More than 10 rounds is an internal error.
5. Otherwise rename every virtual register to its colour (`0x4AF1D0`).

Per class, `0x57C704` holds the number of physical registers and `0x57CAA4` the total including virtual registers. Virtual register numbers start right after the physical ones, in the order the code generator created them.

## Interference and coalescing (`0x4A72E0`)

This repeats until a round merges nothing:

- **Liveness and interference (`0x4A69C0`):** every pair of physical registers interferes. Each basic block is walked backwards from its live-out set. A defined register interferes with everything live at that point, except that a copy's destination doesn't interfere with its own source. The definition then leaves the live set, uses join it, and a use that wasn't already live is flagged as the value's last use. For a call, the trailing operands interfere with every allocatable caller-saved register and go into a "don't coalesce" set (`0x5535EC`).
- **Coalescing (`0x4A6D10`):** for every remaining copy `a = b` in this class, take each side's representative.
  - If they're the same, the copy is deleted.
  - Otherwise it's skipped when they interfere, or when the target check (`0x4B39E0`) refuses because one side is register 0 in class 0, or in class 5 under one option.
  - Otherwise the higher-numbered side becomes an alias of the lower one, unless the higher one is in the "don't coalesce" set. It takes over the higher side's edges, and the copy is deleted.

  Afterwards all operands are renamed to their representatives.

Edges are stored in a hash table keyed on the register pair. Each node keeps a degree and an adjacency list. A node flagged `0x200`, a value that needs a register pair, counts double toward degree.

## Simplify (`0x4AED10`)

K is the number of non-reserved registers in the class, saved ones included (`0x498D30`).

- **Passes:** each pass walks the virtual registers in increasing number. A node with degree below K is removed at once, its neighbours' degrees drop immediately (so later nodes in the same pass see the change), and it's pushed onto the stack. Passes repeat until one removes nothing.
- **Stuck graph:** if nodes remain, spill costs are computed once (`0x50A5E0`). The node with the lowest cost ÷ degree is pushed anyway (optimistic), and the passes resume.
  - **Cost:** the block's loop weight for every use or def, doubled when the value has no memory home.
  - **Fixed costs:** two operand flags give fixed costs instead (`0x80`, `0x400`).
  - **Ties:** go to the highest-numbered register.

## Select (`0x4AF040`)

Nodes are popped from the stack, last removed first.

- **Available set:** starts as the allocatable caller-saved registers (`0x498D60`). Every neighbour that already has a register removes its bit; a pair removes two bits.
- **Choice:** the lowest set bit, i.e. the lowest-numbered register. Pairs must start on an even register.
- **No register free:** the next callee-saved register is opened for the rest of the function (`0x498DA0`), and the same node is retried. If none are left, the node is flagged for spilling.

GPR class tables (built at startup around `0x4B3450`):

| | Registers |
|---|---|
| Reserved | `$zero $at $k0 $k1 $gp $sp $ra`; `$fp` with a frame pointer; `$s7` under one setting |
| Callee-saved, in opening order | `$s0 $s1 … $s7`, then `$fp` |
| Allocatable caller-saved, in preference order | `$v0 $v1 $a0 $a1 $a2 $a3 $t0 … $t7 $t8 $t9` |

## What this means when matching

- **Earlier-created values get higher registers.** In the first simplify pass, nodes come off in increasing number, so the last-created value is coloured first and takes the lowest free register. Probe `four`/`four_rev`: whichever of `a`/`d` is loaded first gets `$a2`, the other `$a3`.
- **Callee-saved registers go in reverse creation order.** Values live across calls are coloured highest number first, and each one opens the next saved register. Probe `across`: parameters `x, y, z` get `$s2, $s1, $s0`.
- **A shifted block of registers means a changed neighbourhood.** If a group of values all sit a couple of registers higher than ours, something in the original interferes with them and has already been coloured: values live at the same time that ours doesn't have, or a different removal order. Declaration order alone doesn't decide this; creation order in the code generator and coalescing do.
- **Coalescing is greedy and order-dependent.** It walks blocks and instructions in order and merges into the lower number. A copy whose higher side is a trailing call operand never merges.
