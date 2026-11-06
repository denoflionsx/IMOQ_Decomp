# Matching guide: what MWCC 3.0.1 does and how to steer it

What we've learned about getting this game's code to match, from the compiler-decomp project
(`MQCompiler_Decomp`: `docs/QUIRKS.md`, `docs/DECOMP.md`, `decomp/`, and the answers to this
project's questions in `answers/`) and from matching files here. Each rule names a function where
it decided a match, so it can be re-checked. For how a rule was found (probes, decompiled compiler
code), see QUIRKS.md; this page is about what to do.

Most game files are `-O2,p -inline auto`: unscheduled code (a `nop` in every delay slot), every
float constant built inline, label-alignment `nop`s in loops. `system.cpp` runs at level 4.

## Start here

1. Get the types from `docs/dwarf/<unit>.h` (`tools/dwarf_class.py` turns them into C++) and the
   function's locals from the same dump. **Declare locals in the reverse of the dump's order.**
2. Get the control flow right before registers. Then fix evaluation order, then registers.
3. Diff with `tools/asmdiff.py <function>`. `r` lines (registers only) usually mean declaration
   order, an inline, or a copy of a temp. `i` lines on float constants mean the stale-byte
   problem (below).
4. `tools/matchfunc.py` skips `static` functions; check those with a byte compare of the built
   binary (`ninja`'s `.ok` files, `tools/bindiff.py`).

## Registers

- **Locals are coloured in declaration order** (lowest free register first): `v0 v1 a0…t9`,
  then `s0…s7` one at a time. Values live across a call take `s0, s1, …` in order of first
  definition; parameters come after them, the last parameter lowest.
- **Expression temps go before locals; values from an inline, CSE temps and copies of temps go
  after every local.** A local assigned from an inline (`d = DamUprOf(p);`) is coloured last
  (acces `CtrlAll`).
- **A local the game's debug info has in `$v0` was a copy of a temp**: usually an inline's
  result, or a value the optimizer shared (an expression written twice, `x = f->a; x = f->a;`).
  Route it through a one-line inline (mpeg `viBufRestartDMA`, `tools/imoq/dwv0.py` lists all
  such locals). The float version is a location of `sp + frame size` (bosscam `SetTransfer`).
- **At `-O2` the first-used local moves to the end of the order**; at `-O3`/`-O4` to the front.
  If one value's register is off by a rotation, look at which local is *used* first.
- `void` functions never use `v0` on a path to the exit that passes no call (enemyT `action`).
- Narrow returns: the caller re-extends `signed char`/`short` results (`dsll32/dsra32` right
  after a `jal`) and masks unsigned ones (`andi`). **`f() == 0` on an `unsigned char` result
  gives the game's `andi 0xFF`; `!f()` doesn't** (boss07 `ExecPatternIndex`, pgrider `AnimCtrl`).
- **Merge vs no merge.** If two values share a register in our build but not in the game's (or
  the other way round), it's data flow, not declaration order: coalescing merges a copy into its
  source whenever the two don't interfere ([mwcc/README.md](mwcc/README.md), "Register
  allocation").
- A constant repeated in two places can sit in a register chosen before both (`li a3, 1` reused
  as an argument after a compare). Don't add a local for it; the compare constant is shared.

## Evaluation order and inlines

- **Inline arguments are bound right to left**, and a side-effect-free argument is substituted
  into the body. So the shape of a small inline decides what loads first:
  - `game->x = v` loads `v` first. An object-first setter, `inline void Set(ccGame* g, int v)`
    or an inline member, loads the object first (acces `WallList`, stfroll, boss07 `SetBlurFunc`,
    `SetPP`).
  - An inline that takes the object **last** loads it before the constant arguments
    (`SetFrameOf(0, 0, 512, 384, …, m_layer)`, stfroll).
  - Passing the *object* instead of its member (`CopyPosOf(pos, plw.pw)` doing
    `sceVu0CopyVector(d, c->pos)`) loads the object before the destination (boss07 constructor).
  - Several stores through one load of a global (`ccMenu->a = …; ccMenu->b = …` with one `lw`)
    mean an inline that took the pointer (boss07 `OpenTransferMenu`). A global cached in a saved
    register with no debug-info local is an inline's parameter.
- **`-inline auto` inlines only functions of at most 15 statements, defined earlier in the
  file.** A helper the game calls but we inline needs a 16th, code-free statement: `(void)0;`
  (system `EigenVec2Mat`). A recursive function inlines into itself: wrap it in
  `#pragma dont_inline on` / `reset` (syslayer `StoreDLNode`).
- Default inline depth is 4 levels (`smart`), but an explicit `#pragma inline_depth(4)` reaches
  one level deeper in template destructor chains (acces).
- `(void)` on a discarded inline call keeps its branches (sprite `SendPacketS`, boss07 `Wave`'s
  `AnimateForward`); a plain statement drops them.
- A binary operator evaluates its right side first only when the right is more than 2 "heavier"
  (instruction-selection cost) than the left. A no-op cast (`(float)` on a float) adds weight
  without moving a load (savedata `DrawCur`). Commutative operators are reordered by the front
  end: int constants right, float constants left, the heavier operand right. Swapping a `*` and
  a `<<`, not the operands, is what changes the order.
- Call arguments: those containing a call go first; a conversion forces its operand early
  (`strcpy(buf, tbl[i])` with `char* tbl[]` vs `const char* tbl[]`, mcard).

## Float constants: the stale-byte problem

The order in which float-constant arguments are loaded depends on an **uninitialized byte** in
the compiler's parse nodes (the "contains a call" flag of a float literal). Its value is whatever
an earlier top-level declaration in the same file left at that heap address. Consequences:

- An edit anywhere earlier in a file, or in a header it includes, can change a later function's
  float order. **After any header change, run the full check**: one added member declaration in
  `common.h` broke gmcircle's `main`. If a declaration is only needed by some files, guard it
  (`CCCHAR_BOSS_PARAM` in `common.h`, defined by boss07.cpp before its includes).
- **Knobs** fix it: code-free declarations placed before the call (`enum { zzEq_0 = 1 };`,
  `typedef int zzT0;`, `{}` blocks) shift the heap. The compiler decomp sweeps knob sizes with
  `vvar.py`; only one size may work (bbs `Init`: 0x158).
- A literal inside an inline's body takes its byte from where the **inline is defined**; move the
  definition (gmcircle `DrawCircle`), not the call.
- Not affected by: other files compiled in the same run, path lengths (tested). Only the file's own
  parse matters.
- A case no knob reaches (town05's constructor, camera `cameraMain`) reads memory nothing has used
  yet: the original parsed more before that point. An unused `static` function before the first
  function can change it, but it adds code.

## Control flow

- Use the real types and loop forms: `while` and `for` compile differently, and pointer compares
  need the right types (`&list <= ltop->next` vs `ltop->next >= &list`, sysmem).
- `switch` becomes a jump table only when `ncases >= 6 && ncases / (max - min) > 0.7`; otherwise
  a compare chain that tests cases in **reverse source order**, bodies in source order. So the
  last test in a chain is the first `case`. Use this to recover case order (boss07, every
  `switch (actProccess)`), including the order of labels sharing a body (`case 9: case 11:
  case 10:`).
- `beq A; beq B; b default` for a two-value test is a `switch`, not `||` (boss07 `Magic`'s `wt`).
- `x > N` folds into `slti $at` with the branch; `x >= N+1` or `< N` puts the result in a normal
  register (`slti v1`), which also shifts the colouring (`> 0x7E` vs `>= 0x7F` in syslayer
  `OffFlipExcept`, boss07 `Transfer`'s `> 45`).
- `if (c) break;` becomes one branch; any statement before the `break` (even a dead one) keeps a
  separate block (`beqz; b exit`). A dead store in a block keeps a branch from being threaded
  (`delete p; p = 0; continue;`).
- `while (c) {…}` is rotated (`b test; body; test: bnez`); `while (1) { if (!c) break; … }` stays
  tested at the top.
- An `if` whose only outcome is to skip the rest of a `switch` arm is often the rest of the
  function nested inside the arm (boss07 `Affect`: `default: return;` produced extra branches,
  moving the tail into `case 1: case 3:` matched).
- A crash store `sw zero, 0(zero)` is followed by a `nop` on the same line: `ccHalt()`
  (`include/cchalt.h`), or a non-volatile `asm { sw zero, 0(zero); nop }`.

## Optimization levels inside a file

- Delay slots are filled only at level 3+. In system.cpp (`-O2,p` on the command line, then
  `#pragma optimization_level 4`), header inlines parsed before the pragma keep `-O2`
  (`ccLight::CheckRange`, `ccDrawPacketCtrl::AddPacketBack` in `sysdl.h`). An unscheduled
  function in a scheduled file is a header inline from before the pragma.
- The game compiled those early headers under `#pragma sym off` (they have no debug-info entry).

## Data, literals and `NON_MATCHING` attempts

- A function's `NON_MATCHING` C body still emits the literals and jump tables it owns, and the
  graft pairs them with the game's by first use. **A function that owns literals (a local array's
  initializer, a string, a jump table) needs a C attempt that uses the same literals**; a bare
  `INCLUDE_ASM` can only refer to literals another attempt emits. Inlined copies share the
  literal (boss07: `SetPatternMode`'s table, used by `Affect` and `OnThinkDrain`).
- A local initialized array is copied from an `@N` literal where it's declared: declare it in the
  block where the game copies it (boss07 `OnThinkSkill`'s `s[3]`).
- Identical strings are pooled into one literal.
- Initialized data is emitted in declaration order, `.bss`/`.sbss` in reverse.
- Overlay files: static data is made global so `INCLUDE_ASM` functions can reach it, except
  statics named like a main symbol or like a name the game used in several files (`boss0xAnmTbl`
  in each boss file; `configure.py`'s `keep_local_names`).

## C++

- The vtable pointer goes after the data members of the first class that declares a virtual
  (ccBoss: `0x29324`). Slots are in declaration order from `+8`; get the order from the vtable
  data (`asm/main/data/<unit>.vt.data.s`) and the symbol file.
- A constructor keeps `this` in a stack slot (`sw a0, 0x1C(sp)`, reloaded everywhere) when the
  class has a member or base with a destructor. Declaring the destructor in the header gives it.
- `new T` checks for null before the inlined constructor; the result is the constructor's
  `this`. A `new` result the game copies to `v0` before storing may need a real constructor
  rather than hand-written construction (syslayer `ccLayer::Init`, still open).
- Destructors take a `short` flag (`> 0`: also delete). `delete p` on a class with a virtual
  destructor calls through the vtable and has its own null check: don't add another.
- Struct assignment of a class with array-like members compiles to member-by-member copy loops
  (boss07 `param.real = b->elm;`).

## Debug info

- `-g` doesn't change code. `tools/dwarfcmp.py` compares parameters and locals.
- Locals are listed in reverse declaration order, nested blocks flattened. A local only assigned
  and never read stays (in `$v0`, or `sp + frame` for floats); one only declared is dropped. A
  block-local the dump lists twice was declared in two blocks.
- Inlined functions' locals don't appear in the caller. If the game's dump lacks a local your
  code needs, it came from an inline.
- A function with code but no debug-info entry is an implicit member, an inline virtual's vtable
  copy, or was defined under `#pragma sym off`.
- The order of file-level type entries is a hash-table order of the compiler's heap: it only
  matches once the headers declare the same types. The game's headers reached far more types than
  ours (the compiler decomp's `IMOQ_header_gap.md`).

## Compiler versions

- The game is 3.0.1 (3.0 gives the same code except one switch-chain delay slot). `source/entctrl`,
  `source/personal` and `system/ungzip` show 3.0.3's 7-word loop padding; build those with 3.0.3.
- The Japanese release (`baseroms/jp`) is an older compiler (probably 2.4: `paddub` moves,
  branch-likely). Use it as a debug-info cross-reference only.
