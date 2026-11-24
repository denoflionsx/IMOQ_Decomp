# Decompilation

See [build.md](build.md) for setup, comparisons, and progress reports.

## Starting a function with m2c

Before writing or revising each function, generate [m2c](https://github.com/matt-kempster/m2c)
pseudocode with its type context and use that output as the base. The setup commands
initialize the pinned `tools/m2c` submodule and install its Python dependencies.

For `ccMask::MakePacketS`, run from the repository root in the activated environment:

```sh
mkdir -p build/m2c
symbol=MakePacketS__6ccMaskFii
cpp -P -Iinclude tools/m2c_context/sprite.c -o build/m2c/sprite.ctx.c
sed -E -e 's/\$t0\b/$8/g; s/\$t1\b/$9/g; s/\$t2\b/$10/g; s/\$t3\b/$11/g' \
    -e 's/\$t4\b/$12/g; s/\$t5\b/$13/g; s/\$t6\b/$14/g; s/\$t7\b/$15/g' \
    "asm/main/nonmatchings/system/sprite/$symbol.s" > "build/m2c/$symbol.s"
python tools/m2c/m2c.py -t mipsee-mwcc-c++ \
    --context build/m2c/sprite.ctx.c --knr --pointer-style left --comment-style oneline \
    -f "$symbol" "build/m2c/$symbol.s" > "build/m2c/$symbol.cpp"
```

The pseudocode and expanded context stay together in ignored `build/m2c/`.
Use `mipsee-mwcc-c++` for the EE ABI and Metrowerks C++ symbols.
The analysis copy uses physical register numbers for Splat's O32 `t0`-`t7`
aliases. Without this conversion, m2c mistakes EE arguments in registers 8-11
for temporaries and can report unset arguments after `$a3`.

For another function, prepare a small C context from its headers and retail DWARF,
then substitute its assembly path, symbol, and context in the command. Include
the relevant types, globals, and mangled function prototypes. Preserve field
offsets and alignment. Use fixed-width types for MWCC's 64-bit `long` fields:
m2c's context model treats `long` as 32-bit even with this target.

EE software-double calls pass and return their 64-bit values in general-purpose
registers. Represent `fptodp`, `dpadd`, `dpmul`, and related helper values as
`unsigned long long` bit patterns in m2c contexts. Native `double` declarations
can incorrectly route those analysis calls through floating-point registers.
Restore the ordinary double-precision math APIs in the reconstructed C++.

If Splat names a switch table `litNNN`, rename it to `jtbl_NNN` in the ignored
analysis copy, including its references. m2c recognizes jump tables by name;
leaving the literal name can prevent it from resolving an indirect jump.
Keep the generated assembly and project symbols unchanged.

m2c parses C declarations. The [sprite context](../tools/m2c_context/sprite.c)
embeds `ccSprite` as `ccMask`'s base and represents whole GS registers as `u64`.
The example's opaque-pointer warnings are expected.
Restore the C++ inheritance and inline method calls when lifting the output.
Check inferred types, unknown accesses, and control flow against the assembly and
DWARF, then apply the repository's source style and matching checks below.

## Permuting a function

[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) works with
these C++ sources when the function and its context fit pycparser's C subset:
use `struct` types and plain declarations, and wrap C++-only text in `PERM_IGNORE`
with a C stand-in in `PERM_PRETEND` (for example `extern "C"` blocks,
`__attribute__` typedefs and `u_long128`). Set `func_name` to the source name.
Point `objdump_command` at `tools/binutils/mips-ps2-decompals-objdump -drz -m mips:5900`.

`compile.sh` copies the input to a `.cpp` file and compiles it with the build's
MWCC flags and `-lang c++`, as `tools/buildtools/mwcc.py` does.
Assemble `target.o` from the function's `.s` with `include/macro.inc` and the build's
`asflags`. Keep the permuter outside the repository.

Treat its output as a hint. `SetFloatRockParam` matched once the permuter showed that
reusing `i` for `fieldrand(15)` gives retail's coloring. Its other change, an extra
float temporary, was not needed and has no DWARF support.

## Completing a translation unit

1. Find its code and data boundaries in `config/main.yaml` or
   `config/<overlay>/<overlay>.yaml`. Compare the reference in `obj/<target>/`
   with the compiler output in `build/<target>/src/`.
2. Recover declarations, ownership, and control flow before tuning allocation.
   Compiler flags are in `configure.py`; preserve source filename case.
3. Change the code segment to `c` or `cpp`. In an MWCC unit,
   `INCLUDE_ASM("asm/<target>/nonmatchings/<unit>", symbol);` links an unfinished
   function from assembly. EE GCC units have no fallbacks, and every source file
   must be linked by its layout.
4. Use dotted data entries (`.data`, `.rodata`, etc.) for sections owned by the
   compiled unit. Data stored in main by an overlay unit needs an `o` entry and a
   `linker_entry: false` extraction reference. Put BSS and small-BSS `o` entries
   before their references so Splat retains the full extraction range.
5. Run `python configure.py --objdiff` and `ninja`. Check raw compiler output,
   relocation targets, BSS addresses, and image hashes. Remove all fallbacks
   before marking the unit complete.

MWCC emits individually aligned data fragments. Objdiff's section comparison
can omit padding between them. For example, `dungeon.cpp` emits 440 `.data`
fragments containing 252,720 bytes. The target section is 254,512 bytes. A
relocatable link with the bundled `mips-ps2-decompals-ld -EL -r` consumes the
compiler object alone and reproduces all 254,512 bytes. Comparing the 365 units
with that alignment applied to the game and Metrowerks compiler objects gives
exact data-section credit for five additional sections, totalling 263,248
bytes. Each unit retains its original matched code count.

Declare a class, variable or function once, in the header of the unit that defines
it, and include headers at the top of the file. A `.cpp` keeps a declaration of its
own only when the owner has no header or the type is not visible there. Per-unit
copies of a class, guards that give units different views of one class, split-out
headers and mid-file includes are not needed for matching: with the lists of
[File names and stale memory](#file-names-and-stale-memory), what a unit sees does not
change its code. `LIBCC3D_IMPL` keeps libcc3d's view for its records: a `ccCam` without
constructors (`sysview.h`) and no inline `ccDrawPacketCtrl` destructor (`sysdl.h`).

Assembly includes must start in column one, as upstream mwccgap's parser requires.
For fallback string pools, explicit `u8` symbol types retain byte padding and
prevent ASCII words from becoming false pointer relocations. `char` emits
`.asciz` and alignment directives; mwccgap ignores those alignments when sizing
its placeholders, so mixed string lengths can corrupt the transplanted pool.
Configuration pairs function fallbacks with their rodata when the compiled
unit owns that block. A block still linked from assembly remains external to
the source and its function fallbacks. `INCLUDE_RODATA` supplies
standalone literals and initializer pools in source order, retaining `.data`,
`.sdata`, and NOBITS `.bss`/`.sbss` ownership. A shared fallback literal binds
to one live compiler literal in the same TU, using Splat's symbol extents and
retail bytes. Explicit symbol sizes take precedence over disassembly extents,
so embedded NUL bytes are retained and alignment is excluded.
The match must be unique; ambiguous or relocated data and unused pools are
excluded. Identical ASCII strings can share a unique assembly placeholder,
retaining its pool position and validated zero padding; the duplicate compiler
section is discarded. These aliases stay local and relocatable.

mwccgap gives data placeholders fresh undefined references, so a table that
points at a literal or another table defined by `INCLUDE_RODATA` in the same TU
binds to that placeholder instead. Calls from C/C++ to an exported assembly
fallback stay undefined and resolve at link time, so other images can still
reach it. Fallback references to named local writable data and static functions
also bind to their compiled definitions through the retail symbol-name map.
A static function still in assembly keeps its address-suffixed name, so C
callers must wait until it is compiled. Only unique local definitions and
address-suffixed assembler spellings qualify; the aliases retain local binding
and relocatable section offsets. Standalone rodata fallbacks carry their retail
symbol alignment, just like writable data fallbacks. Configuration omits
Splat's zero-filled "unreferenced pad" blocks from writable data fallbacks;
compiler alignment recreates them.

A compiled member call can also leave an undefined symbol beside a same-named
function fallback. Keep the function exported and let MWLD resolve that reference;
localizing both symbols breaks callers in other units. The ELF adapter's local
placeholder binding does not localize exported function definitions.

## Layout and ownership

Event-area and town classes have shared headers with their recovered layouts.
Their base destructors are nonvirtual, so world management selects concrete
derived types when deleting them. Sharing the declarations preserves those
destructor bindings without duplicating class layouts in the manager.

`configure.py` generates one Metrowerks linker command file (LCF) from Splat's
entries. `ld_legacy_generation` keeps ROM order, including initializer code after
rodata. A normal `c` or `cpp` entry links the TU's `.text` sections in compiler
order. Explicit function selectors handle remaining emission-order differences,
including weak inline bodies. These overrides remain provisional until the
source emits retail order.

Fifty text boundaries mark the end of the preceding function for Splat. MWLD
aligns the next input section. Growing `mwLoadOverlay` from 168 to 176 bytes in
a trial build consumed the eight-byte gap and preserved the addresses of the
following code and the end of the image. The same alignment rule separates the
17 halfwords of ungzip's `mask_bits` from the next unit's data.

Main's disassembler needs the addresses of overlay symbols referenced by
main and of the runtime boundary aliases. Its separate symbol list gives
Splat those addresses. The native and modern links resolve the overlay symbols
from their owners and derive the exception bounds from their sections.

`mwInit`'s reference object names the initializer start as `__static_init`
and distinguishes the empty exception table's start and end. Relocation
overrides preserve those boundary names where they share addresses with
the first constructor pointer or each other. All three startup utility
functions then compare exactly against their compiler-only objects.

That list also names GCMN's 72-byte `spcMsgTbl`, which the save manager uses
to initialize party message pointers. The reference object then uses the
table's retail name in `SetSpcBaseMsg`'s two address relocations. The native
link resolves the table from its GCMN definition.

The save manager's references also name DEMO's `charTbl` and GCMN's three
starting-inventory tables and ten fountain rank arrays. Main's symbol-name
map restores fifteen GCMN item and equipment function names, including the
job-weapon lookup and level initializer. Their names, addresses, sizes and
image ownership agree with the retail ELF and the owning layouts. All 78
save-manager functions compare exactly against their compiler-only objects.

The sixteen `SQ_LOAD` arrays in `snddtbl.cpp` contain 261 sound-bank records.
Each record holds a file offset and five integer sizes. Retail has no relocations
in those 6,264 bytes. Marking `typeE`, `typeG`, `sqDataDungeon` and `sqDataTown`
as numeric data keeps Splat from interpreting ten offsets or sizes as addresses.
The separate `sqDataField` directory retains all twelve of its retail pointers.

The three `strBgm` arrays in `sndtbl.cpp` store six signed shorts per row.
Two rows have adjacent `fadeTime` and `vol1` values of `-1, 0`. Describing the
rows as signed shorts preserves those values and the fifteen pointers in the
file's two sound directories. In `efftblB.cpp`, fifteen particle-generator
definitions contain forty-one `pLife` and `pTex` pairs and one `pDircRR` and
`pRangeRR` pair that Splat read as addresses. Retail has no relocations in the
13,360 bytes of generator and force-field data. With the numeric fields
identified, all 52 objects match the GCMN image at their original offsets.
The thirteen generators in `effect2.cpp` use the same layout. Their 728 bytes
match the image, including two packed lifetime and texture pairs and one
fade-in and fade-out pair. The file retains all 51 of its retail data pointers.

The cutscene stream tables store the `type` and `flag` fields in adjacent
halfwords. The pairs `0, 16` and `-1, 0` produce the words `0x00100000` and
`0x0000FFFF`. The former value also occurs in a stream file offset. Retail
uses neither value as a relocated pointer. Keeping them literal removes 187
false references from the two stream tables and one from linker data. The
entry symbol and its callers retain their original addresses.

The LCF writes the 64-byte `MWo3` headers from `OVERLAYID`, `ADDR`, and linked
boundaries. Text size excludes the header and includes padding; data includes
rodata, initializer code, and the initializer pointer table. Data, BSS, and image
ends align to `0x80`. Initializer bounds use the table and its end label, or both
equal the data end for an empty table. YAML header entries are extraction references.

Retail places overlay units' small data and vtables in main. Small-data references
must stay within the signed 16-bit displacement range of the shared GP; vtables
follow the observed layout, not a GP requirement. The joint link lets an overlay
unit own file-local data in main without exporting or renaming those statics.

Compiler-only references follow that ownership across image layouts. Adding
the main-resident fragments resolves missing-literal differences in eleven
functions across the entry controller, boss 07, effects, dungeon, movie and
name-entry units. Their comparisons become exact without changing
the compiler objects or native ELF. Vtables keep their `.vtables` section,
and the comparison link preserves the unlinked objects' GP-relative addends
and explicit imports of `_gp`.

The boss-effect unit's 24-byte small-data input has a separate extraction
entry beside its compiled placement. It contains two palette-name pointer
pairs and the five-byte `"abcd"` literal. Four explicit word relocations
retain the GCMN palette strings as targets. All 214 boss-effect functions
then compare exactly; the compiled input remains the native owner.

The boss 02 and slave constructors share the `"x21"` CCS-name literal.
Retail calls this object `@1132`; the reference symbol-name map restores
that private name from the extraction label `boss02CcsName`. This lets
objdiff pair it with the compiler's literal by contents while preserving
the native local symbol and both retail address pairs.

Newlib's decimal conversion indexes `__mprec_tens` with `ilim - 1` at
two sites. The folded base is eight bytes before the double array.
Explicit reference relocations retain retail's powers-of-ten target
instead of assigning that address to the preceding power-of-five table.

The shared kernel-library header is the 16-byte `"PsIIlibkernl2430"`
object in `klib.s`. File-service and module-loader checks compare its
last four bytes at offset 12. Recording the header's complete extraction
extent preserves those references instead of inventing a separate version
object. The native assembly and its symbol metadata are unchanged.

The module loader's `_senddata` is a 512-byte RPC buffer. Its path begins
eight bytes in, after the two request words. Its declaration, 512-byte
RPC transfers and the next object's address agree on the extent. The
extraction symbol retains these path references as `_senddata + 8`;
the native symbol keeps its recorded zero size.

The memory-card client's `buffFileInfo` and `sifParamFname` span 64 and
1,044 bytes. Their filename fields begin at offsets 32 and 20. The source
copies, RPC sizes and adjacent object boundaries support those extents.
Recording them in extraction metadata preserves the containing objects
in the open, delete and rename references; native symbols keep zero sizes.

The SDK SIF command unit's `_data_table` spans 32 bytes. Its IOP buffer,
system-handler and user-handler pointers are fields at offsets 8, 12 and
20. Giving the extraction symbol its full extent retains these field
references instead of inventing separate objects inside the structure.
The native GCC symbol retains its recorded zero size.

The data-drain menu indexes four-pointer rows with `dn - 1`, and the
breeder menu indexes teaching-message pointers with `select - 1`.
Their folded bases are sixteen and four bytes before the respective arrays.
GCMN's overrides retain retail's `dataDrainEvolutionStr` and
`breedTeachMsgTbl` targets instead of the neighboring help tables.

Retail aligns every small-data object to at least four bytes: `spcOpnCnt`, a `short`,
sits two bytes past the six-byte `DamActuTbl` that precedes it. MWCC gives such an
object its natural alignment, so the ELF adapter raises `.sdata` sections to four when
it prepares the link copy.

`sdk/libc/impure.c` and `sdk/libc/ctype.c` hold only data. EE GCC still defines `gcc2_compiled.` in their
empty `.text`, which the linker cannot place, so the ELF adapter removes an empty `.text` from the link copy.
Retail pads `impure_data` and `_impure_ptr` (0x2F4 bytes, eight-byte aligned) to 0x2F8 ahead of the four-byte
`__mb_cur_max`; the assembler here does not pad sections, so a `pad` entry records the gap.

The GCMN relocation overrides reproduce retail ELF records for
`elgSkillTbl[elgType - 1]`. Its negative addend falls inside the preceding jump
table; retaining the array symbol lets the two tables relocate independently.

Collision grouping reads `hitResult[hitNum - 1].temp`. The 96-byte record
and the field at byte 44 produce a folded base 52 bytes before `hitResult`.
Main's relocation overrides retain that array symbol, as retail's relocations
do, instead of the preceding object's name. All 27 collision functions then
compare exactly against their compiler-only objects.

The memory-card directory builder reads `mcTitleName[volumeNum - 1]`.
Its relocation overrides retain retail's title-array target with a four-byte
negative addend instead of naming the final directory-name pointer.

The random generator's second twist loop reads `mt[kk + (M - N)]`.
With 624 eight-byte elements and a period offset of 397, the folded base
is 0x718 bytes before `mt`. Its relocation overrides preserve retail's `mt` target
instead of the unrelated object preceding the array. All 23 functions in
`calc.cpp` then compare exactly against their compiler-only objects.

The sequence-bank loader calls GCMN's `checkPartyMenberNum` twice to find
party character 8. Main's symbol-name map preserves that function's retail
name at both call sites. All 32 functions in `sndSYS.CPP` then compare
exactly against their compiler-only objects.

The critical-hit particle routine calls GCMN's `ccChar::CheckCharAttribute`.
Main's symbol-name map retains that retail callee name, matching its
reconstructed definition in `common.cpp`. All 42 particle functions then
compare exactly against their compiler-only objects.

The chat-message display's reference names GCMN's
`ccCalcTagPosChar` using its retail symbol and shared `gamectrl.h` declaration.

The event executor's references name DESKTOP's staff-roll callback and
the name-entry controller's constructor, main method and destructor.
Retail's relocations identify those DESKTOP definitions; the overlapping
TOPPAGE addresses hold unrelated literals. Main's symbol-name map retains
the established callee names without introducing native definitions.

The startup controller names eighteen overlay callbacks, helpers and data
targets from their retail definitions. DEMO and TOPPAGE each export a
different file-list routine at `0x400880`; per-site call relocations retain
both names. The native joint link continues to resolve each call from its
owning overlay.

The world manager's references name 68 reconstructed GCMN functions across
105 call sites. These include town and event-area construction and teardown,
world and dungeon generation, room selection, map drawing and coordinate
updates. Each call's target name agrees with its retail relocation record;
the native link continues to resolve the definitions from their owning units.

Camera references retain the retail names of GCMN's party-annihilation check,
`ccTransPosW2M` and `ccSetGroundHeight`. The latter two helpers supply the
map-coordinate conversion and ground-height lookup in obstacle avoidance.
All eight call sites use the names of their reconstructed definitions.

The material decoder's four VU draw-model references retain their retail
`mc03b` and `mc03m` label names. The symbol-name map replaces anonymous
reference labels at offsets `0x20c8`, `0x2198`, `0x26f0` and `0x27d0`.
The assembled VU input defines all four at those offsets; the native link
continues to resolve them from that input.

Heap initialization's reference uses the linker's `_end` boundary. DMA
refresh uses the VU1 end label `ccInitDL_dsmE`, which coincides with
`mcVu0_Top`. Reference metadata preserves both distinctions; the native
link derives the heap boundary and resolves the VU label from its owner.

The rendering references also name fifteen VU draw, setup and bounding-box
labels at their assembled program offsets. `mc_SetMatrix` and
`mc0_CheckBoundingBoxShadow` each begin at offset zero in separate VU
programs. Retail references them in two pairs of instructions. Restricting
their disassembler names to explicit relocations also keeps 19,673 zero words
in main's data sections literal. The native link resolves both entries from
the assembled VU input.

Effect references retain nine reconstructed GCMN callee names for the element
manager, thunderbolt rendering, land collision, object sizing and skill-type
checks. Both tornado-position overloads index 32-byte force-field records
with `level - 1`. Their `rotate` and `force[2]` reads fold to bases 28 and
eight bytes before their arrays. Explicit relocations retain the two retail
array names instead of the neighboring force-field objects.

The skill fall system indexes the short arrays `FallSystemLevelTbl` and
`fsDelay` by `level - 1`. Four GP-relative references fold the decrement
into a two-byte negative base. GCMN's overrides retain the retail target
names rather than naming the preceding table's last element.

The landmark search returns the matching index on the same source row as
its name test. This reproduces all six retail row addresses, columns and
relative source lines. The unit retains its instructions, data and function
records. One type definition moves away from its original index; all relative
type-order counts and the complete declaration graph are unchanged.

The two menu face-name helpers keep their colour-fallback assignments on
the guards' source rows. `ccGetParamColor` does the same for its clamps and
joins the first closing brace with the following `else if`. All three
address tables match retail, covering 21 rows. Code, data and function
records are unchanged. One more type definition has its retail index;
relative type order is unchanged, and relative source-line spacing differs.

The skill cost check, three request-result setters, damage wrapper and
`_ccSkillCheckType` keep their short returns and writes on the guards'
source rows. Their six address tables match retail, covering 36 rows.
The skill thread's conditional delete also shares its guard's row,
reproducing all seventeen retail row addresses.
Code, data, function records and type-order counts are unchanged; relative
source-line spacing still differs.

SPC's chat-command dispatch, SP-regeneration-speed check and registry lookup
keep their guarded calls or returns on one source row. Their three address
tables match retail, covering fourteen rows. The regeneration check and
registry lookup also match every column and relative source line. Code,
data, function records and declaration graphs are unchanged. Both relative
type-order scores decrease by one; exact type positions are unchanged.

`ccSpcChar::SetBootStatus` keeps its optional AI manual-mode call and
living-character hit-enable call with their inner guards. All twenty retail
row addresses match, retaining independent command-bit checks, transfer state
and the character-hit APIs. Relative source-line spacing remains different.
The compiler also retains one more type entry and full definition in relative
retail order; exact type positions and declaration graphs are unchanged.

`ccSPC::EntrySpc` keeps its full-registry rejection and existing-entry return
with their guards. All nine retail row addresses match, preserving the inline
registry lookup, free-slot search, entry count and character-ID truncation.
Relative source-line spacing remains different; only line-table sections change.

`expulsionSpc` keeps its conditional party-removal call on the guard's
source row, reproducing all five retail row addresses. Code, data,
declaration records and type-order counts are unchanged; relative
source-line spacing still differs.

The `ccSpcChar` destructor keeps each of its five weapon-model,
weapon-effect and AI deletes on its null guard's source row, on consecutive
lines as in retail. All eight retail row addresses match.

`ccThSpcDelete` clears the five registry boot parameters in a one-line
loop, as the lens flare destructor deletes its sprites. Retail has rows
only at the loop start and the return, offsets 0 and 0x44; all three retail
row addresses match.

`ccSPC::ChangeWeapon` keeps the unchanged-weapon return and the saved-weapon
assignment on their guards' source rows. All twenty-six retail row
addresses match, preserving the reserve-weapon branches, the weapon file
unload and reload and the `weaponChangeSW` updates.

`ccSPC::SetParty` reads each party member ID into `n` before testing it and
continues past empty slots, leaving the registry search unnested. Retail
starts separate rows at the load and the `-1` test, offsets 0xc and 0x20,
and one row at 0xa4 covers the skipped-slot target and the loop increment.
All twelve retail row addresses match. The search compares
`ccPartyManager.memberID[i]` rather than `n`: retail records `n` in `r2`,
and a second use of `n` keeps it live in `t0`.

`ccSpcCheckLevelUp` tests party membership, pending experience and
active-party absence in three nested guards rather than one `&&` chain.
Retail starts a row at each test, offsets 0x34, 0x50 and 0x60; all
twenty-five retail row addresses match. The membership and experience tests
share the `saveData` pointer and member bit.

These five functions keep their instructions, data and function records;
relative source-line spacing still differs. `spc.cpp` has one fewer type
definition in relative retail order and two more at their retail index; the
destructor's unbraced guards account for the relative-order change.
Declaration graphs are unchanged.

`ccParty::DelMember` tests the list index and the slot's member ID in two
nested guards rather than one `&&` chain. Retail starts a row at each test,
offsets 0x14 and 0x1c; all nine retail row addresses match.

`ccGetStartPositions` skips unregistered slots with a one-line `continue`
guard. Its no-party branch clears the start position and continues, and the
party-member copy follows it without an `else`. Retail ends that branch with
its own row at the branch, offset 0x100, and one row at 0x144 covers the
skipped-slot target and the loop increment. All thirty retail row addresses
match.

`ccSPC::Reboot` clears each registry entry's character, body and weapon
pointers as three statements, with retail rows at offsets 0x54, 0x5c and
0x60. `LoadRegistry` then loads the body, equipment and weapon on one row
at 0x64. The `AttachAI` inline stores the new AI, links it to the character,
copies the level, sets the initial mode and applies the manual-mode boot bit;
retail gives that whole sequence one row, from 0x140 to the loop increment
at 0x1b0. All sixteen retail row addresses match.

`inviteSpc` attaches its AI through the same inline, on one retail row from
0x4bc to the `Invite` call at 0x52c. It assigns the new registry entry
inside the equipment-load guard and returns on the failure guard's row;
retail has one row from 0x84 to 0x2d8 and none at the return, 0x2e4. Both
`else if` tests share the preceding closing brace's line: retail's rows at
0x5d0 and 0x61c, on the branches out of the earlier blocks, continue
through the tests at 0x5d8 and 0x624, which verifies the cuddled spelling.
All thirty-two retail row addresses match.

`ccSPC::Wakeup` resets its weapon-effect lattices through `ResetArmsEffect`,
an inline that mirrors `ccSpcChar::ClearArmsEffect`. Retail gives the
weapon-point test and job switch a single row, from 0x114 to the command
entry at 0x1c0. All twenty-five retail row addresses match.

These four functions keep their instructions, data and function records;
relative source-line spacing still differs. Two `spc.cpp` type definitions
lose their retail index; relative type order and declaration graphs are
unchanged.

`ccSpcChar::EquipWeapon` keeps each of its six weapon-model deletes and six
lattice creations on its guard's source row. All fifty-nine retail row
addresses match.

`ccSpcChar::ArmsEffect` keeps its four trail-colour calls on their guards'
source rows. All seventy-four retail row addresses match.

`ccSpcChar::HitCheck` keeps its distance-cull return, both collision result
bits and the control-mode mask restore on their guards' source rows. The
run-speed choice is an unbraced `if`/`else` pair: retail starts rows at the
test, offset 0x424, and at the walking speed, 0x448, with none at the running
speed or the branch past it, 0x438 and 0x440. All seventy-one retail row
addresses match.

`ccSpcChar::CheckAction` tests the skill slot, skill status and action
number in nested guards, each `return 1` sharing its guard's line. Retail
starts a row at each test: offsets 0x28 and 0x34 in case 0, 0x108, 0x118
and 0x124 in case 1, and 0x18c, 0x19c and 0x1a8 in case 4. Case 2's
five-way comparison has a single row from 0x140. All twenty-three retail
row addresses match.

These four functions keep their instructions, data and function records;
relative source-line spacing still differs. One more `spc.cpp` type
definition loses its retail index, and one more type referenced by a
file-scope variable takes its retail index. Relative type order and
declaration graphs are unchanged.

`ccAddRequestFileListSpc` reads the field number into `evn` on the same line
as the gate-hacking `switch (evn)`. Retail has one row at offset 0xfc that
covers the field load and the whole compare chain; on separate lines the
`switch` starts another row at the chain's first comparison, 0x104. Writing
`switch (evn = game->field)` moves `evn`'s record from `r2` to `r4`, and
`switch (game->field)` drops `evn` from the debug record, which retail
keeps. All sixty retail row addresses match; instructions, data and the
function record are unchanged.

`ccNavi::LinkNum` counts each valid neighboring cell on the same source row
as its validity test. The four guarded increments reproduce all fifteen
retail row addresses. Relative source-line spacing still differs. Instructions,
data, function records and type-order comparisons retain their previous results.

The navigation destructor's beacon-buffer check and free share one retail
source row, as in the engine's other guarded resource releases. All four
row addresses match; relative source-line spacing still differs. The unit's
instructions, data, function records and type-order counts are unchanged.

`SetBeacon` resets its two counters on one row, checks and frees the old
buffer on one row, and updates the beacon count and step together.
`CheckCommonMainLine` tests equality and appends the matching line ID on one
row. Both functions reproduce every retail row address, covering sixteen
and twelve rows respectively. Their relative source-line spacing still differs.
Instructions, data, function records and type-order counts are unchanged.

The identical `SetRouteP2M` and `SetRouteM2P` wrappers separate their two
route-byte stores from the pointer return by one empty line. Both reproduce
all five row addresses, columns and relative source lines. Their instructions,
function records and the unit's type-order counts remain unchanged.

`SetRouteL2L` stores the successful main-line builder's result in its existing
`rt` parameter before returning it. The separate return supplies retail's
missing stop after the call, completing all nineteen row addresses without
changing instructions or function records. One type definition returns to
its original index; relative type-order counts are unchanged.

`ShortPath` checks for a visited cell in an `else if` whose `else` shares
the success block's closing-brace line. This reproduces all twenty-five
retail row addresses. Instructions, data, function records and type-order
counts are unchanged; relative source-line spacing still differs.

`SetPathFindingMap` assigns its map pointer before testing it and reads
the cell byte in the outer nonzero guard, followed by a separate value-four
test. These layouts recover two missing retail rows and remove one extra
stop. Twenty of its forty rows now agree, with no extra row addresses.
The raw object changes only in `.line`. The other twenty rows lie inside
the neighbor-bit calculation, which currently uses inline helpers.
Replacing those calls with nested conditional expressions changes branch
directions and adds jumps, including when the inner tests select zero
first; those forms do not preserve retail instructions.

The float-coordinate `PathFindingInDungeon` wrapper separates its two
coordinate conversions from the delegated return with a blank line. Its
six rows then match every address, column and relative source line.
Only `.line` changes in the native ELF; all other sections are identical.

`MakeBeaconTbl` reads the cell byte into `i` before its mask guard, which
shares a source row with the invalid-cell write. Both direction calls
also assign `i` before their switches. This reproduces all 67 retail row
addresses. Instructions, data, function records and type-order counts are
unchanged; relative source-line spacing still differs.

The integer `PathFindingInDungeon` overload assigns the map pointer and
heuristic result before testing them. Its initial failure guard shares its
return row, and its success path assigns `result` before returning it.
These layouts reproduce all 45 retail row addresses. Instructions, data,
function records and type-order counts are unchanged; relative source-line
spacing still differs.

`HeuristicType1` assigns the link count inside its return guard, retaining
the recorded `result` local. Each of its four neighbor writes also shares
its guard's source row. This removes six extra stops and reproduces all 33
retail row addresses. Instructions, data, function records and type-order
counts are unchanged; relative source-line spacing still differs.

`RouteSearchByMap` keeps its failed-hit result assignment and three
conditional route-builder calls on their guards' source rows. This removes
four extra stops and reproduces all 52 retail row addresses. Instructions,
data, function records and type-order counts are unchanged; relative
source-line spacing still differs.

`SetRouteMainLine` reads the header count into `k` before indexing the
junction list and advancing past the header. The goal test and its flag
assignment share a source row. This reproduces all 23 retail row addresses
without changing instructions, data, function records or type-order counts.
Relative source-line spacing still differs.

`CheckDistMainLine` returns on the equal-endpoint guard's source row. It
reads the header count into `j` before doubling it and advancing past the
four-byte header. This supplies the missing stop on the shift and removes
an extra return stop. All 26 retail row addresses are present, with one
additional stop at the second endpoint test. Instructions and function records
are unchanged. One type definition loses its original index; relative type
order and declaration graphs are unchanged.

The navigation heuristic reads neighboring cells in its byte buffer. Its
negative one-cell and one-column offsets fold to bases one and 256 bytes
before `buf`. GCMN's relocation overrides retain retail's buffer target
instead of the preceding registration table or an anonymous address label.

English glyph-width lookups subtract the first printable character, `0x20`,
before indexing short tables. Twelve address pairs in the font renderer and
string-width routine fold this into a negative 64-byte base. Reference
overrides retain retail's `englishFontOfsL` and `englishFontOfsS` targets
instead of naming the preceding color table or the other font table.

Dotted data entries select compiled sections; `disassemble_all` retains assembly
references. `pad` entries describe verified zero ranges, and input-section alignment
supplies BSS gaps. `system/system.cpp` and its included implementations form one TU.

The CD/DVD unit's rodata reference includes the complete final word holding
the three-byte `";1"` module suffix. Ending the segment immediately after
the terminator made the extractor omit that partial word and leave the
literal undefined. The remaining four zero bytes are a separate padding
segment. All eight CD/DVD functions compare exactly; linked bytes are unchanged.

Fifteen other read-only sections end with a string in a partial word, including
`ungzip`'s final distance-tree diagnostic and the `StreamGzip` thread name.
The retail symbol sizes identify 24 string bytes in those final words. Including
the complete words in the references also accounts for 36 bytes of zero
alignment. Seven sections end at the next input and eight retain a separate
padding range. All fifteen sections compare exactly.

In GCMN, `foodAnimTbl` holds sixteen 30-byte chunk names and
`puccigusoAnimTbl` holds seven 21-byte animation names. The source initializers
and retail bytes agree across the full arrays. Nine words within the names
resemble addresses. Splitting both arrays as bytes preserves the literal
characters in the reference objects.

`ccCmpChunkName` compares the first 24 name bytes as three full words, then
masks the last word to compare the remaining six bytes. In a chunk index or
search key, the next two bytes belong to other fields. The separate tail test
reproduces all five source stops and their relative lines. In
`ccSetSearchChunkName`, the wildcard guard and its assignment occupy two
lines. All source stops in that function also match.

`ccCmpChunkPathName` keeps the full-word path mismatch return with its guard.
All fourteen retail row addresses match, preserving the inline name comparison,
four path modes and packed field accesses. Relative source-line spacing remains
different.

`ccMatchIndex` assigns the resolved external index inside its null check.
All fifteen retail row addresses match, preserving external-tag rejection,
resolver expansion and both name-matching APIs. Relative source-line spacing
remains different.
The compiler retains two fewer type entries and three fewer full definitions
in relative retail order, with one fewer definition at its original position.
Variable-owned type order gains one entry but loses one original position;
definitions and reference graphs remain equivalent.

Twenty enemy dust arrays hold 68 `ccEnemyDustInfo` records. Each record
stores its two frame numbers as adjacent shorts. In 33 records the two
frame numbers form a word that the disassembler reads as an address.
The retail relocations and the compiler's initializers identify all 33
as frame values. The other 1,739 relocations in the eleven reference
objects keep their sites and targets.

Code-free units use explicit `o` entries. Their data placement determines the owning
image; small data may still reside in main. They do not count toward code progress.

Each overlay is split with its own and main's symbols in a fresh context.
[`exclusive_ram_id`](https://github.com/ethteck/splat/blob/main/src/splat/util/metadata/segment_manager.py)
isolates mutually exclusive overlays in a shared context; it does not recover TU
data ownership or resolve cross-image imports. Overlapping addresses alone do
not establish an overlay-to-overlay dependency.

EE GCC units take their toolchain and flags from their directory (`GCC_UNITS` in
`configure.py`), each a pinned Linux preprocessor, frontend, and EE assembler.
Sony's libraries (the Sony profile) build with the DTL-S13010 SDK's GCC
2.9-ee-991111-01 and its assembler at `-O2 -G0`. newlib's `libc` and `libm`
(the newlib profile) build with GCC 2.96-ee-001003 at
`-O2 -G0 -g -fno-builtin`, newlib's own flags, and the assembler of the earlier
`ee-gcc2.9-991111` release. Six files differ: `diei`, `tlbfunc`, `abort`,
`_free_r` and `fabsf` add a flag, and `modff` takes the 2.96 assembler with R4000
scheduling. The earlier per-file compiler/assembler matrix found that the
three 2.9 frontends agreed on every Sony unit except `libvu0.c`, and only
2.96 reproduced newlib and the reconstructed libgcc bodies. The shared libgcc
source profiles below use their own recipe. Among the assemblers, the
DTL-S13010 one is the only one that reproduces every Sony unit (it fills return
and call delay slots and keeps the floating-compare hazard nop), and the
991111 one the only one that reproduces every newlib unit but `modff` (it keeps
software floating-point call slots and FPU transfer delays).
The period GCC drivers pass the C source directly to `cc1`, with the input
before `-o`. Both the C frontend and the assembly preprocessor write their header
dependencies while compiling the input. The 178 C objects record their source filenames in `.mdebug`.
All 190 EE GCC objects, including the twelve preprocessed assembly files, are
byte-identical on repeat builds in the same checkout. With the recorded SDK
working directory available, 109 also match byte for byte across two checkouts,
including all 29 libgcc modules. Only the `.mdebug` section payload differs
in the other 81 objects, which come from libm (43) and libc (38).
The assembler takes `-mabi=eabi`, as in all three pinned GCC drivers. Thirty-two
source files in libdev, libipu, libkernl, libmpeg, libpad and libvu0 use the basenames
recorded in their Sony SDK 2.4.2 archive members. Compiling them in their source
directories reproduces the archive filenames. Twenty-nine objects reproduce their
entire archive members, including the symbol tables, relocations and ECOFF debug
data. These cover 162,711 bytes. In `initsys.c` and `libosd.c` the syscall
tables follow their private handlers. In `libpad.c` the controller state names
and request state names each precede the function that converts that state to
a string. In `kprintf.c` the output callback follows the serial routine that
initializes it. In `eeloadfile.c` the version wildcard precedes its comparison
routine. Both objects have four-byte data alignment in the SDK archive. The
game linker places each data contribution on an eight-byte boundary.
In `tlbfunc.c` the debug handler array, syscall table and three TLB entry arrays
appear with the routines that use them.

The 29,624-byte `filestub.o` differs from the SDK member in three bytes.
EE GCC names a local pointer in `sceIoctl` `ip0.58`, where the archive has
`ip0.55`. Its name occurs once in the ELF string table and twice in ECOFF
debug data. The receive pointer in `sceFsInit` has its original name
`rcv_adr.30` when the no-wait predicate precedes its first caller, `sceLseek`.
EE GCC units have no assembly fallbacks.
Comparison copies normalize GCC's ELF ABI flags; link copies omit `.mdebug` and
`.mdebug.eabi64`, which MWLD cannot place. Compiler-only raw objects stay untouched.

`__errno` matches with `-O2 -G0`; MWCC retains a different address register even
when instruction scheduling recovers its delay slot. This match does not establish
the historical compiler version for other SDK units. GCC 2.96 also retains
the stack-frame tail call in `acosf`; the tested 2.9 frontend emits a normal call.

`abort` disables sibling-call optimization to retain the non-returning `_exit`
call and live stack frame shown in retail.
`fabsf` uses generic MIPS III scheduling (`-mcpu=r4000`) to retain the retail
ordering of its sign-mask construction and word load.
`fabs` uses the scoped word-conversion macros from
[fdlibm](https://github.com/mirror/newlib-cygwin/blob/master/newlib/libm/common/fdlibm.h).
Their `do` scopes affect GCC's instruction ordering. The profile's `-g` also reaches
the assembler, which then retains the final move before the return instead
of moving it into the delay slot.
Sony's DTL-S2324 SDK includes the October 3 frontend, GCC 2.96-ee-001003.
It rounds fdlibm's decimal `1.0e-300` and `1.0e+300` to the retail bit patterns.
With those constants, `scalbn` reproduces its 484 instruction bytes, four named
constants and two anonymous constant-pool entries. The later 001003-1 frontend
rounds both values one ULP toward zero. Before restoring the decimal source,
the two frontends reproduced all 109 newlib and libgcc raw objects byte for byte.

The EE GCC 2.96 source package contains `gcc/config/fp-bit.c`, `fp-bit.h` and
the MIPS build rules in `mips/t-r5900`. The two source files under
`src/sdk/libgcc/period` retain their original contents and linking exception.
The package's GPL text is in `licenses/GPL-2.0.txt`. Selecting the original
fine-grained modules produces 20 linked functions and the shared NaN record.
At `/usr/local/sce/ee/gcc/build/gcc`, all 19 compiler and assembler outputs
match their SDK archive members byte for byte, including the ECOFF records.
The relocatable link inputs also match when compiled from the local source
directory. [SCE Tool-Libs 2.4.2 source archive](https://archive.org/download/ps2_sdks/SCE%20Tool-Libs%202.4.2%20-%20DTL-S2324_broken.zip)

Ten integer modules share `libgcc2.c`, `libgcc2.h` and `longlong.h` from
the October 3, 2000 GCC tree, before `__clz_tab` became a separate module.
The November 6 compiler headers supply the machine modes recorded in the SDK
objects. Native builds use Sony's target headers and `-O2 -G0 -g1`. The
assembler takes `-EL -mcpu=5900 -mips3 -G0 -mabi=eabi -g`.
[GCC runtime source](https://github.com/gcc-mirror/gcc/tree/7e51098e709b1248a2334b7a19b6d27e6ce88cfc/gcc)
and [compiler headers](https://github.com/gcc-mirror/gcc/tree/f34c06e547edb048d9c5be8a2c019027da03da5f/gcc).

Nine integer modules reproduce their complete archive members, totaling
84,866 bytes. The DTL-S13010 assembler reproduces all 68 bytes of `__fixsfdi`
and its 7,440-byte ECOFF section. It emits two `.rel.text` entries. The SDK
object also has an empty `.rela.text` section, accounting for the difference
between the 8,364-byte build and the 8,416-byte archive member. All 29 prepared
libgcc link inputs and the complete native ELF are byte-identical to the previous build.

The current GNU build uses the generic arithmetic in `longlong.h` and R5900
ABI declarations. It adds 128 bytes to the modern main image. The exported
ABI and external dependencies agree with the earlier build, as do the result
bits in 111,085 host comparisons. All 29 Clang compilation database entries
pass their syntax checks. Clang warns about the signedness of the remainder
pointer in the historical `__moddi3` source.

The four 64-bit division and remainder routines inline `__udivmoddi4`.
Each object owns its 256-byte leading-zero table. `longlong.h` splits the
operands into 32-bit words, uses an unsigned 32-bit halfword base and supplies
the native MIPS multiply. The source retains the quotient correction and the
divide-by-zero trap. Passing a null remainder pointer in the quotient routines
lets the compiler remove the remainder calculation. Both signed routines
negate the operands a word at a time, carrying the borrow from the low word.
`__divdi3` negates the quotient when the operand signs differ. `__moddi3`
gives the remainder the dividend's sign. The compiled sizes of `__udivdi3`,
`__moddi3` and `__divdi3` are `0x57C`, `0x690` and `0x694` bytes.

`fp-bit.h` declares the soft-float parts layout.
Retail `__make_dp`, `__pack_d`, and `fptodp` confirm the classification, sign,
exponent, and 64-bit fraction at offsets `0`, `4`, `8`, and `0x10`.
The single-precision variant uses a 32-bit fraction at `0xC`, confirmed by
`__make_fp` and `__pack_f`.

The historical EE assembler expands `move` to `daddu`; current binutils use `or`.
Both perform a move, but `abs` needs the former for an instruction-exact match.

The 2.96 assembler reproduces both complete unsigned floating-point conversion
objects, `__fixunsdfdi` and `__fixunssfdi`. In `__fixsfdi` the DTL-S13010
assembler inserts a hazard `nop` between the floating-point comparison and
its branch. This also gives the branch target its original alignment.

`sceGsResetPath` depends on the Sony profile's assembler, which places the final
GIF reset store in the return delay slot; the 991111 releases leave a nop. Its local `init_vif_regs.3` owns two
aligned quadwords of VIF commands. The VU reset assembly's disposable zero-valued
input operand is inferred from retail's scratch-register initialization; its
overwritten value is never used by the surrounding C code.

`__muldi3` uses the word-union algorithm in the shared period `libgcc2.c`
and the `umul_ppmm` primitive in `longlong.h`. Their original notices are
retained, with the GPL text in `licenses/GPL-2.0.txt`.

`srand` and `rand` confirm newlib's 64-bit `_new._reent._rand_next` at `0xA8`.
The record in `newlib_reent.h` follows the
[newlib 1.9 layout](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/include/sys/reent.h),
including its compatibility storage and stream glue.

Retail `__unpack_f` flushes exponent-zero inputs to `CLASS_ZERO`, including
nonzero subnormal fractions. Every nonzero exponent follows the normal-number
path; the fraction gains seven guard bits and an implicit one at bit 30.

`sdk/libkernl/diei.c` reconstructs both interrupt-control entry points with the Sony profile
at `-Os -G0`. All 96 compiler-emitted bytes match.
`DIntr` preserves the initial masked status, computes its return flag inside
the enabled branch, and polls CP0 through a separate block-local value.
The status-mask order and loop alignment follow
[ps2sdk's kernel glue](https://github.com/ps2dev/ps2sdk/blob/master/ee/kernel/src/glue.c),
with its notices retained and the license in `licenses/AFL-2.0.txt`.

`_read_r` widens the syscall's `int` return to newlib's `long` result, which is
64-bit under EE GCC. Declaring `read` itself as returning `long` changes the
error-check and return scheduling, despite using the same return register.

The EE GCC wrapper supplies the compiler identity macros shown by each pinned
driver's `-v -E` command. Direct `cpp` invocation does not define `__GNUC__` by
itself. `strlwr` needs that identity to select newlib's scoped `tolower` macro
instead of an out-of-line function call.

`sceGsSwapDBuff` returns the selected draw-environment
call's result through a local. `libgraph_c.h` preserves the named double-buffer
members and SDK record sizes, with named fields as needed and opaque unused registers;
the detailed C++ bitfields remain in `libgraph.h`. `sceGsPutDispEnv` returns `void`.

`mw/gcc_wrapper` uses MWCC 3.0.1 in C++ mode with C linkage and `-O3,p`.
Its nine unsigned-conversion and comparison definitions follow the MIT-licensed
CodeWarrior bridge. MWLD retains four. Their instruction offsets, line numbers
and columns match retail, including the gaps occupied by the five dropped functions.
Each comparison tests the integer result of `dpcmp`.
[CodeWarrior bridge in recvx-decomp](https://github.com/AshfordFamily/recvx-decomp/blob/23bc6cb06c1b0e1093eeba0abca566dadec69a64/src/ps2/veronica/prog/gcc_wrapper.c).

`sceGsSetHalfOffset` uses the named scissor and XY-offset
fields in the C SDK view. Its coordinates use 16 subpixels per pixel, with an
eight-subpixel half-field adjustment. Keeping the Y subpixel conversion before
the branch preserves the retail allocation and packing order, as the permuter
showed. The SDK entry point returns `void`; both header views declare it that way.

`_printf_r` forwards its explicit reentrancy pointer to `_vfprintf_r`. The plain
`printf` wrapper first stores `_impure_ptr` in stdout's `_data` at `0x54`, then
calls `vfprintf`. The stream record in `newlib_reent.h` follows the same newlib
1.9 layout as the reentrancy prefix.

`fptosi` uses libgcc's inline `iszero` predicate. Replacing it with a direct enum
comparison changes the branch-register setup. The predicate is defined in
`fp-bit.c` and emits no separate function.

`fprintf` uses EE's single-float EABI `va_list`, a pointer into the saved GPR
arguments. `ee_stdarg.h` restores the compiler builtins used by
[GCC's MIPS variadic interface](https://github.com/gcc-mirror/gcc/blob/releases/gcc-2.95.3/gcc/ginclude/va-mips.h).
The compiler supplies the GPR and FPR spills; they are not explicit source locals.

The default MPEG DMA callbacks use EE GCC 2.9-ee-991111-01; 2.96 adds a stack
frame to those calls. Their partial `MpegSys` type names the saved DMA
environment at offset `0x4C`, confirmed by both callbacks and the IPU register
saves. The callbacks have no defined return value even though the public
callback type returns `int`; the [IPU entry points return `void`](https://github.com/ethteck/kh1/blob/0df3b6586d2d0b4dab39d1eb7e9859c464934e19/include/sdk/ee/libipu.h#L476).

m2c's signed-shift folding assumes 32 bits: `dsll32` followed by `bltz` can fail
with a negative shift count. Skipping that fold for an analysis invocation avoids
the crash, but the generated signed test still needs its 64-bit width restored
from the retail instruction. The installed m2c source remains unchanged.

`__floatdidf` uses frontend `-g1` and assembler `-g`. The 2.96 assembler
fills additional delay slots with its debug mode disabled. The low-word mask
precedes the unsigned conversion in the retail instruction stream.

`_sysbitInit` depends on the Sony profile's assembler, which places
`_sysbitNext`'s final signed narrowing in the return delay slot; the 991111
releases leave a separate nop. The private bit-reader record is reconstructed
from the SDK's field accesses; no corresponding retail DWARF type was found.

`modff` uses the 2.96 assembler's R4000 scheduling, the one per-file assembler
selection. This preserves the FPU transfer delays and their effect on local
branch alignment; that assembler's R5900 scheduling omits those delays.
`__kernel_sinf` and `__kernel_cosf` need the same delays, which the newlib
profile's assembler also emits; with it `modff` differs in one branch target.

`sdk/libkernl/initsys.c` restores the seven startup-supplement functions with
EE GCC 2.9. Each semaphore has its own chained count initialization. The syscall
gates bind operands to their kernel ABI registers; `_setup` supplies its call
number as a register input, allowing that register to hold the table base after
the syscall. Retail's local `SysEntry`, `kFindAddress`, and `setup` are declared
static.
Compiled data owns the handler record and semaphore/table globals, including the
relocatable `kFindAddress` pointer. The kernel scan's fixed base and word stride
are constants, so symbol metadata suppresses their false image relocations.
All seven compiler-only functions match without assembly fallbacks.

`_fwalk` confirms `__sglue` at `0x1D8` and the `0x58` stream stride.
`newlib_reent.h` includes the compatibility allocator union, atexit table,
signal table, and initial streams from newlib 1.9. Its `0x2F0` full-state size
agrees with the retail `impure_data` symbol.

The DECI2 wrappers follow the argument-block interface in
[ps2sdk's DECI2 implementation](https://github.com/ps2dev/ps2sdk/blob/d41ea62946e53d9a0c8788bb9eb8c8faf488b559/ee/kernel/src/deci2.c).
Their AFL 2.0 attribution is retained, with the license in
`licenses/AFL-2.0.txt`. The original SDK archive member reserves 36 bytes for
`userarea`. The next member, `tty.o`, requires 64-byte alignment for its
BSS. At the retail addresses that leaves 12 bytes between the two objects.

`sdk/libkernl/libosd` owns the early-kernel patch image `osdsrc` as a byte array.
It is copied to the fixed kernel execution address `0x80074000`; the kernel
addresses inside it belong to that separate image. The SDK exports the 24-byte
`SysExecPS2Entry` table with a linked pointer to the `kCopy` handler. The
`PsIIlibsdr` marker after it opens libsdr's data section, so `sceSdRemoteInit.c`
owns it. The syscall gates retain file scope; the link adapter preserves local
functions whose names collide with another SDK copy instead of exporting them.
Compiler-only objects retain their native scope.
`PatchIsNeeded` preserves and restores the OSD configuration around its
version-field probe. The four-byte `ConfigParam` layout follows
[ps2sdk's OSD configuration header](https://github.com/ps2dev/ps2sdk/blob/d41ea62946e53d9a0c8788bb9eb8c8faf488b559/ee/kernel/include/osd_config.h),
with its AFL 2.0 attribution retained in `include/osd_config.h`.

The retail `memchr`, `memcmp`, `memcpy`, `memmove`, `memset`, `strcat`, `strchr`,
`strcmp`, `strcpy`, `strlen`, `strncmp` and `strncpy` are not compiled C. They are
newlib's hand-written quadword assembly for the R5900 (`libc/machine/r5900/*.S`,
Cygnus Solutions, 1999), linked from `src/sdk/libc/<name>.S` with the Cygnus notice intact.
The same files ship with
[PaRappa 2's toolchain](https://github.com/polybiusproxy/parappa2_gcc/tree/main/newlib/libc/machine/r5900),
and [KH1's toolchain](https://github.com/ethteck/gcc-kh1/tree/master/newlib/libc/machine/r5900);
retail keeps the source's unusual `pcpyud` operands and placeholder `nop`s.
They build as `gas` units with the DTL-S13010 preprocessor and assembler (`GAS_VERSION`;
`-EL -mcpu=5900 -mips3 -G0`); `strcat`'s `jal strcpy` stays a relocation. The 991111
assembler encodes `memset`, `strcat`, `strlen` and `strncpy` differently.
`memcpy`, `memmove`, `memset`, `strcpy` and `strncpy` use a revision of their short
byte-tail loops: retail places the loop's last instruction before the branch with a
`nop` in the slot, which none of nine tested assemblers produces from the Cygnus
text, so the sources move that instruction out of the `noreorder` block. The `2.96`
assembler rejects these loops as problematic short loops. Every pinned assembler
records the `.align 2` text as 4-byte aligned, but retail places each object on an
8-byte boundary, so the layout sets `align: 0x8`.

The SDK 2.4.2 members record a relative path six directories up from the build
directory to `src/newlib/libc/machine/r5900`. The native build gives the
preprocessor that path to the checked-in assembly. Four complete objects match
the archive, including the compressed ECOFF line tables. They are `memcmp`
(1,623 bytes), `strchr` (2,047), `strcmp` (2,075) and `strlen` (1,813).
The other eight retain the code and local labels found in the game.

In `sceGszbufaddr`, EE GCC 2.9 combines the named `sceGsInterMode` and
`sceGsFFMode` comparisons into one 64-bit masked load. The source retains the
separate field comparisons and signed division for page rounding.

`__unpack_d` and `__pack_d` use packed IEEE fraction, exponent, and sign fields.
Expressing the unpacker's field reads as raw 64-bit shifts adds redundant exponent
narrowing in EE GCC 2.96. The packed fields preserve its extraction and class
paths, and the packer's sequence of masked updates.

`_calloc_r` restores dlmalloc's scoped `MALLOC_ZERO` macro, rather than flattening
its small-block clearing into the caller. The macro's local byte count affects
EE GCC 2.96 register allocation and `memset` argument preparation. The chunk
fields and macro follow Doug Lea's public-domain malloc 2.6.4 in
[newlib 1.9](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdlib/mallocr.c).

`sdk/libm/__ieee754_sqrtf.c` matches the complete trial-subtraction root,
exponent-zero passthrough, negative input operation, and guard-bit rounding.
It retains fdlibm's subnormal-normalization branch under the shared EE
`FLT_UWORD_*` classification macros, as `__ieee754_fmodf` does. Although the
EE configuration removes that branch, its presence recovers the native
mantissa-mask and exponent-halving scheduling. EE GCC 2.96 emits the final
constant addition as an `la` macro; the `ee-gcc2.9-991111` assembler targeting
the R5900 expands it with retail's `addu` and keeps the initial FPU transfer
delay. R4000 targets expand it with `daddu`.

`sdk/libm/floorf.c` matches all 240 bytes with EE GCC 2.96 and the assembler from
`ee-gcc2.9-991111`. This vendor build preserves the FPU transfer delays while
encoding EE's ordered `c.lt.s` comparison. The later 991111a and DTL-S13010
assemblers omit those transfer delays; assembler 2.96 with R4000 scheduling
retains the delays but uses the different `0x3C` compare encoding. No
function-body changes or instruction padding are needed. The complete C unit
preserves exponent-zero negative passthrough and the exact single-precision
huge constant.

`scalbnf` spells the nearest single-precision values of `1e30` and `1e-30`
as exact hexadecimal float literals. The October 3 frontend also accepts the
decimal spellings. The modern R5900 GCC rounds those spellings one ULP toward
zero. The hexadecimal form gives both builds the original values. Keeping the
constants local preserves the retail read-only section size.

The stream callbacks in `__sread` narrow `_read_r` and `_write_r` results to
32-bit `int`. `__sseek` retains the 64-bit `_lseek_r` result while caching only
its low 32 bits in `__sFILE._offset`; the `__SOFF` flag tracks cache validity.

`fflush` and `__swsetup` restore the scoped `CHECK_INIT` macro from
[newlib 1.9's private stdio header](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdio/local.h).
It binds an uninitialized stream to `_REENT` before testing `__sdidinit`.
`sdk/libc/impure.c` defines `impure_data` with newlib 1.9's `_REENT_INIT` and
`_impure_ptr`, following
[newlib's impure.c](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/reent/impure.c);
`__mb_cur_max` is in `_setlocale_r.c`, following
[newlib's locale.c](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/locale/locale.c).
`sdk/libc/ctype.c` defines `_ctype_`.
Buffer state is reset before invoking the write callback so callback buffering
changes or a `longjmp` do not leave stale output state. This stdio software was
developed by the University of California, Berkeley; its copyright notice and
terms are retained in `licenses/BSD-UC-1990.txt`. `__swsetup` also restores
`HASUB` and `FREEUB` so its read-to-write transition releases an allocated ungetc
buffer while preserving the stream's inline `_ubuf`.

## Native startup assembly

`source/crt0` is a handwritten bootstrap, maintained as `src/source/crt0.s` with
Splat's `hasm` type. It clears BSS from `_fbss` through `_end`, sets GP and the stack
through the kernel setup syscalls, initializes the runtime, and enters `main`.
Its `_exit` stub discards the status and calls `Exit(0)`; `_root` exits the thread.
The native source keeps its actual instructions and alignment, including the
reserved leading label. It receives no C/C++ matched-source progress credit.
The assembler defines `_root` and `_args` as local, unsized labels. Defining
`_args` after the text gives the retail order of all eleven startup relocations.
Its 128-aligned BSS section occupies 324 bytes. The following object's alignment
accounts for the twelve bytes before the heap free table. The argument count,
sixteen pointers and 256 bytes of strings also agree with the
[EE startup argument block](https://github.com/ps2dev/ps2sdk/blob/master/ee/startup/include/startup.h).

## Metrowerks compatibility

`mwcc.py` runs the pinned compiler under Wibo. `configure.py`'s `MWCC_UNITS` gives
the compiler version and flags by directory, then the files that differ;
game code is MWCC 3.0.1 at `-O2,p -inline auto,level=8`.

PaRappa's `macro.inc`, `labels.inc`, and `gte_macros.inc` are unchanged, with Splat
macro regeneration disabled. MWCC 3.0.1 rejects GCC's global assembly syntax and
native assembly `.include` directives. The header therefore keeps PaRappa's
`(folder, name)` interface with empty MWCC macros for
[mwccgap](https://github.com/mkst/mwccgap/tree/147598b36b198f267e80adbe04dd5804d070dbb3).

The unmodified mwccgap package replaces explicit assembly placeholders. The wrapper
supplies C++ mode, Wibo paths, and included implementations while
preserving data alignment, ownership, and relocation targets. Configuration and the
wrapper share source expansion and dependency discovery.

`elf_patcher.py` adapts vendor section types, ABI flags, and binding 13 for comparison
copies. Link copies retain native metadata, export statics referenced by assembly,
and remove sections owned by assembly. Referenced file-local definitions cannot be
discarded. Unused inline copies and unowned vtables are removed; retained calls
resolve to their owner. GNU objcopy demotes binding 13, so copying and renaming restore it.
The December 2000 linker needs an image suffix on duplicate overlay definitions.
The January 2002 linker accepts the input objects in one overlay group with a
separate `-overlay` option for each overlay. Both copies of `__ct__7ccKanjiFv`
then retain their original name and multiple-definition binding. The DEMO copy
is at `0x403600` and the DESKTOP copy is at `0x404380`.

January MWLD also emits four DWARF overlay records with the retail IDs, names,
address ranges and compilation-unit references. In order, GCMN has 2,871
references, DEMO has 132, DESKTOP has 227 and TOPPAGE has 53. Each reference
selects its original compilation unit. The December linker emits input object
filenames in those records.

With the January linker, the retail `.debug` section contains 13,319,143 bytes
and the reconstruction contains 13,318,708. Fourteen unreferenced array entries
account for 517 missing bytes. Four belong to `system.cpp`, six to `fractal.cpp`
and one each to `libccs2.cpp`, `menuwin.cpp`, `effect.cpp` and `effect2.cpp`.
The extra `message` locals in `BOOK::Disp03` and `BOOK::Disp04` add 41 bytes
each. Every other compilation unit has the retail record count and byte length.

The link copy preserves compiler-local functions unless linked assembly refers to
them by name. This restores the retail binding of 331 function symbols across the
five images.

The generated `KEEP_SECTION` directive lists the input sections placed by the
five image layouts. Both supported MWLD versions use `-dead` with these sections
as roots. The SDK's linker templates also keep the VU program sections this way. Link copies
omit unused functions with their private literals, catalogs, debug and line sections.
MWLD links the surviving DWARF and line tables with `-g`. The adapter preserves the
native catalog section's link to its code section across GNU objcopy. File-level
declarations for stripped data retain the compiler's location expression with
address zero. Unselected `.ctor` entries are discarded. Explicit `.ctor` ownership retains the compiler's
initializer pointers and their relocations; GCMN selects its three entries in
retail order. The LCF writes `_overlay_group_addresses` after the empty exception
table and places `errno`, a common symbol that `sdk/libc/errno.c` defines, after the
last `.bss`. The LCF aligns `__static_init` to the table's 16 bytes because
effect's compiled `.init` ends eight bytes short of it.

The period CodeWarrior PS2 linker command files use `_align_segment` for the
segment-end alignment and define `end` and `_end` at the same location.
The game uses a 128-byte alignment and places both names at the start of the
heap at `0x730600`. Raising the alignment to 4 KiB moves the native overlay
load address from `0x400800` to `0x401000` and the heap to `0x731000`.
The GNU link also moves its overlays and both heap symbols to 4 KiB boundaries.

`-mno-branch-relocs` avoids MWLD 2.4's one-instruction error on GNU `R_MIPS_PC16`
addends; `-mno-pdr` disables procedure descriptors. `mwld.py` removes GNU-only metadata
and empty sections, and stages flat filenames for the LCF. The linked inputs
and linker-defined boundaries supply every live relocation target.
The three EE startup settings in `config/undefined_syms.txt` are absolute.
`_stack_size` sets the initial stack size to 32 KiB. The `0xFFFFFFFF` defaults
for `_stack` and `_heap_size` let the kernel select the bounds. Sony's SDK 2.4.2
startup assembly loads all three settings through HI16/LO16 pairs. Relinking
with a stack address of `0x01FE8000` and a heap size of `0x00100000` changes
only the four intended instruction operands in both native and GNU builds.
The linker also supplies the stack size to the game's accessor. Splat reads
the retail stack-size value from the main symbol map so changing the startup
settings leaves the reference disassembly intact.
Splat's `undefined_*_auto` lists are excluded from the link.
Unknown references, address conflicts, and linker warnings fail.
Main resolves overlay code and data through the joint link.

`src/system/ccInitDL.dsm` contains the VU1 programs and their `BASE`/`OFFSET`
setup (`ccInitDL_dsmS` to `ccInitDL_dsmE`, at the head of every frame's DMA
chain), followed by the VU0 programs (`mcVu0_Top`, DMAed at startup). Each
has an `MPG 0, *` block. `ee-dvp-as` splits the transfers at 256 instructions
and reproduces the retail bytes and the `.vif.N`, `.vu.N`, `.dma.N` and
`_$label` symbols. EE code declares the 21 VU entry points it references as
`extern unsigned int name[]`. The VU program also exports `mc_DrawTri`,
`mc_DrawTriC`, `mc_DrawTriS`, `mc04b_DrawModel0` and `mc04b_DrawModel1`.
All five appear in the retail ELF symbol table. The ten `R_MIPS_DVP_U15_S3` relocations supply
clip routine addresses to `IADDIU VI14, VI00, label`.

The assembler also names debugger sections using a hash of the logical input
filename, the source line and a counter. The assembler generates nine debugger
sections from the reconstructed source. One has no exported label or incoming
program relocation. MWLD discards it and its nine private labels while keeping
the full microcode in `.vutext`. Both linked ELFs contain eight zero-valued
`__start_.DVP.overlay..` symbols. Retail records four distinct filename hashes
and the reconstruction records one. No relocation references these start symbols.
The original filenames are unknown.

The native linker merges the MIPS register usage masks from the EE objects.
The kernel TLB exception handler uses `$k0`. Preserving the assembler's
`.reginfo` section gives the retail general-register mask, `0xF7FFFFFE`.
GNU objcopy gives the original assembler's anonymous register-section symbol
the name `.reginfo`. The staging step removes that unreferenced local label
while keeping its section and masks. Linking the original EE compiler object
for `abs` also leaves the label out of the final ELF.

Both period linkers also read the register masks of unselected members of
the hard-float EE GCC 2.96 `libgcc.a`. Its exception code accounts for
floating-point registers 27 through 31. With this archive, the entire
24-byte `.reginfo` record matches retail. All 30 source-built functions in
`src/sdk/libgcc` match this archive in instructions and relocation targets.
The data-only member also reproduces its 24 bytes.

The linker stages the library after the main objects. Its four ordinary
code and data sections get distinct names. MWLD's `KEEP_SECTION` roots
retain the game sections, and `REF_INCLUDE` places a referenced archive
routine in the corresponding main region. The unused GNU startup routine
stays in the archive. A separate link of a C caller pulled in its 160-byte
`__ffsdi2` routine and its call followed a 64 KiB rebase.

The two former GCMN voice-table bindings to
private fellow14 and areab0 literals were false pointer detections: the words
are voice-file offsets, as the `VOICE_DATA` fields and sound consumers show.
The source-owned integer tables retain those offsets without relocations.

GCMN's assembly-owned player BSS exports `plw`, which main resolves through the
joint link. The 14 HI16/LO16 pairs in retail `.relmain` retain `plw + 0x20` for
`PLWORK::pw`. Main's relocation overrides reproduce those records for camera,
sound, and event code. GCMN also exports `ccPartyManager` and `ccSpcManager`
from its reconstructed party/SPC units. All 89 retail HI16/LO16 pairs to those
objects are preserved; their member addends stay within the retail object
sizes, and main adds no definitions.

Two alignment adjustments remain explicit:

- mwccgap writes `sh_addralign = 2` as though the ELF field were an exponent.
  The adapter restores compiler alignment for C/C++ literals and assembly alignment
  for imported writable data. Imported literals use eight-byte alignment; jump
  tables and objects of sixteen bytes or more use MWCC's sixteen-byte alignment.
  Extracted blocks preserve raw padding and use their own origin for assembly
  alignment directives.
- Small literal sections receive an eight-byte minimum alignment in the link copy.
  This is an inferred retail layout requirement, not a proven MWLD default:
  MWLD 2.4 places `ungzip`'s three-byte literals at four-byte alignment.

## Verified compiler observations

The fixed-color path in `ccAnmCtrlColor_Set` reads its work record directly.
Introducing a local fixed-work pointer swaps the pointer and unity-constant
registers. The direct expression matches retail and adds no caller local absent
from its debug records.

Dtmenu has no assembly fallbacks. Its two fades write the full-screen rectangle
(origin `(0, 0)`, size `(512, 448)`); `FadeMenu`'s first case qualifies its members
with `this->`, which puts the four literals on zero bytes. Its constructor scopes the layer pointer,
origin, and horizontal frame values before `SetFrame`, and the vibration cursor
assigns its x coordinate before the row coordinate is converted for the draw
call. These locals preserve retail setup through the inline APIs.

Compare both compiler-only and fallback-placeholder compilations for partial
units. Dtmenu's direct-literal cursor draft matched the former while its linked
call setup still differed; retail image hashes exposed the discrepancy.

Town01 owns all eight empty `ROOTTOWN` drawing virtuals. The derived vtable emits
three inline no-argument methods. The other five are defined in town01 rather
than inline in the shared header, so they remain available to the base vtable
in main. Explicit text-section groups retain retail order after the derived
methods; no town01 assembly fallbacks remain.

EnemyL's scale animation combines double-precision trigonometry with float spring
motion. Texture animation retains distinct sine inputs and outputs, and its
second mesh loop loads the unsigned texture coordinate before evaluating the
scroll factor. The color routine sets its blend type through the inferred
`SetModelBlendType` inline, which writes the packed GS alpha word. `moveELG` passes
its movement and stopping rates through block-scoped float locals. EnemyL has no
assembly fallbacks; its helper names are inferred.

Boss07 has no assembly fallbacks. Its defense-mode update copies the complete
parameter element; sacrifice and data-drain handlers share an inferred menu-opening
API. The spike handler tests the low byte of the effect-manager result. Escape's
positive-angle branch writes its wrap to `d` instead of `md`, as in the Boss05,
Boss06 and Boss08 siblings: retail keeps that branch with an empty body, and `d` is
the only other float local.

`ccBoss07::Main` combines its lock, epitaph and positive-PP tests in one
short-circuit condition, keeping the increment separate. Its seven retail
row addresses match while preserving the virtual check, base call and hold
reset. Relative source-line spacing remains different.

The boss06 wrapper uses the same combined PP guard, preserving its
`lockPlayer || m_bEraseTarget` grouping before the virtual epitaph test.
All seven retail row addresses match, with the base call, hold reset and
increment unchanged. Relative source-line spacing remains different.

Boss01's wrapper uses the same combined guard after `DrawCross`, preserving
the call order and separate PP increment. All eight retail row addresses
match. Relative source-line spacing remains different.

Boss03's wave functions emit their own animation-name string and
`ExecPatternIndex` its skill-ID initializer, so the object carries neither
rodata fallback. `ExecPatternIndex` keeps retail's empty pattern-9 case.
`SetupLaserShock` declares its locals in the retail
debug-record order and reuses `li`: it first holds the frame index's parity, then
the paired leaf index. That evaluates the parity test before the shock address,
as retail does; a fresh conditional evaluates it afterward.

`ccBoss05Brother::Main` combines the parent-lock and positive-PP tests in
one short-circuit guard, keeping the increment separate. All seven retail
row addresses match while preserving the base `Main` call and hold reset.
Relative source-line spacing remains different.

Boss05 copies the complete `ccCharParamElement` in `CalcRealEx`; assigning its
three members separately changes the copy loops. The brother's `OnThinkTornade`
reads its angle through the inferred `TornadeAngleOf` reference accessor. This
keeps the rotation call's
large-offset load in its argument expression instead of sharing an address
temporary with the later angle store. A value-returning accessor loads the angle
ahead of the matrix arguments. `SendMessage` uses a value-returning `AffectTypeOf`
accessor to preserve the signed-short load through the nested switch. Its dynamic
`ChangeAction` argument narrows to `unsigned char`, as in `ccBoss::Affect`, and the
other-brother selection follows retail's branch order. The recorded `shp` local
supplies the six 6000-HP reset stores. Casting `br->personality` directly in the
`PPcount` copy reloads the pointer instead of sharing an address temporary; the
`BossParamOf` inline there also reorders the later fly-font float arguments. The
inferred `SendMsgFlagOf(brother, msg)` accessor loads each brother pointer before
the flag-table offset, and the `(int*)` cast on the super-action table evaluates
`SetPatternTbl`'s argument before `this`.

Fellow's inferred `MaxSPOf`, `CharacterIDOf` and `Param1Of` accessors preserve the
saved-register allocation in `Influence`. Its `p0` local is a signed short and its
condition pointer is `cd`, as in retail DWARF. Omitting the fly-font call's
unit-scale defaults preserves argument evaluation order.

The `sysblt` packet builders compile inside the combined `system` TU at
optimization level 4 and expand both the `GetWork` wrapper and its allocator
helper. The recovered `ccLoadImageDL` is a 0x90-byte DMA/GIF transfer chain. Its
front/after insertion helpers follow DMA tag IDs when finding the link field,
rather than assuming every tag stores it directly.

Enesub's weapon destructor expands the derived destructor, base destructor, and
light removal.
The inferred `insertCell` helper groups linking and lifetime interpolation.
`interpolateCell` caches all four source positions before transforming them; MWCC
eliminates the fixed-index array and preserves the retail locals and debug locations.

A member object with a user-declared destructor makes the enclosing constructor
keep `this` in a stack slot and reload it for every access. Enesub's empty
`ccPrimPacket` destructor reproduces this in the `ccPrimRadiate` constructor.

A `__asm__ volatile` statement anywhere in a function stops constant folding
through inlined helpers. `ccSpadAlloc(sizeof(S))` then emits `li`/`addiu 15`/`and`
instead of a folded size, as in `ccLandHitCheck` and enesub's `ccSetMat2Rot`.

`ccLandHitCheck2` tests the field area and the event-area check in nested `if`s
(retail rows at +0x98 and +0xac). Its three ground-height results and the final
line-hit result are written on their test lines: retail has no rows at the
assignments (+0xfc, +0x12c, +0x15c, +0x1ac) or at the `else if` branch (+0x130). The
closing brace of the `d == -1.0f` block keeps its own row at +0x100. All 22 retail
row addresses match.

The POD vector's reference-returning `begin()` is inferred from pointer-vector
iteration. The pointer wrapper calls that accessor, and the base's `end()` uses
its accessors, preserving the shared data-pointer address in audio's movie list.
The hierarchy follows retail's records: `vector` derives privately from `__vector_imp`,
which derives privately from `__vector_pod` and `compile_assert`, and `capacity_` is
a `compressed_pair` over the empty allocator. The pair takes its size by value, as
MSL's `call_traits` does; a `const&` parameter stores the literal 0. Its constructor
nests five deep under a class constructor.
The list and mode displays use `ccKanji::Disp`'s defaults to preserve literal-copy order.

NameEntry's `FillName`, `SetLayer`, `NameCount`, and `SetRealName` are inferred
inline helpers; fonts go through font.h's `SetKanjiType`. In
`NameEntry_Control::Init`, the fill helper keeps its counter separate from the
caller's; the setters evaluate their arguments
before loading fields. `NameCount` and `SetRealName` restore the repeated
name-length calculation and real-name setter; their inline boundaries retain
argument and result temporaries. The inferred `SetPosition` helpers in NameEntry
and Mailer evaluate integer coordinates before converting them to sprite floats.
`KanjiDraw`'s `pointX` and `pointY` locals also hold the column and row quotients.

`PlayKana`, `PlayHira`, `PlayEigo` and `PlayKigou` reserve a keyboard change
when the requested mode differs from the current one. Putting the test and
call on one line reproduces every retail row address in all four methods.
`PlayHira` and `PlayKigou` also match the relative source lines. In `PlayKana`
the return still has its retail address, but its line is now one after the
test. Retail records a gap of three. The file's type and function records
are byte-identical before and after the change.

`SetKana`, `SetHira`, `SetEigo` and `SetKigou` reset the keyboard lock on
their guards' source rows. Each then reproduces all eight retail row
addresses. `SetKana` also separates mode selection from cursor bounds,
matching every column and relative source line. Only `.line` changes in
the raw object; instructions, data and declaration records are identical.

`SetKanji` uses the same lock-reset row. `SubSetKanji` resets its negative
cursor bound on its guard's row; `NameSelSet` keeps its initial return with
the lock test. `CheckSpace` keeps three conditional comparisons and its
success return on their guards' rows. All four address tables then match
retail, covering 81 rows. Relative source-line spacing still differs.

NameEntry's `Main` keeps its early completion return and two state-reset
writes on their guards' source rows. All 61 retail row addresses agree.
Instructions, data, declaration records and type-order counts are
unchanged; relative source-line spacing still differs.

`SelName` keeps three conditional character erases and its name-length
clamp on their guards' source rows. All 56 retail row addresses agree.
Instructions, data, declaration records and type-order counts are
unchanged; relative source-line spacing still differs.

`JudgmentProcess` keeps its paired error reset, guarded transition choice
and four short conditional writes on their guards' source rows. Removing
nine extra stops reproduces all 71 retail row addresses. Instructions,
data, declaration records and type-order counts are unchanged; relative
source-line spacing still differs.

`DrawWindow` initializes each position and size pair on one source row.
Its two first-choice confirmation-cursor calls also share their guards'
rows. This removes six extra stops and reproduces all 71 retail row
addresses. Instructions, data, declaration records and type-order counts
are unchanged; relative source-line spacing still differs.

`SetNameOne`, `PlayNameOne`, `SetNameTwo` and `PlayNameTwo` reset their
cursor through `InitCurXY`, as the matched `PlayNameThree` does. Their
next-name count assignment captures the result in `num` and `m_NameNum`
in one expression. All four row-address tables then match, covering 98
rows. Instructions, data, declaration records and type-order counts are
unchanged. Private numbers shift without changing data-verification
totals; relative source-line spacing still differs.

`EXMoveCur` stores `CheckSpace`'s result in `FLG` before testing it. Retail
records that local in `$v0`, matching the call's result. Reusing it for the
later position difference adds a register move; comparing the difference
directly preserves the code. The paired vertical-wrap updates share a row,
and short wrap/clamp guards retain their actions on the same rows. All 36
retail row addresses agree. Instructions, data and function records are
unchanged. One more type definition has its retail index; relative type
order is unchanged, and relative source-line spacing still differs.

`NormalMoveCur` separates menu-button eligibility from the button call
and each vertical boundary test from its Kanji-mode gate. Short cursor
placements and wrap resets share their guards' rows. This recovers three
missing stops and removes twelve extras, reproducing all 64 retail row
addresses. Instructions, data, declaration records and type-order counts
are unchanged. Private numbers shift without changing the data verifier's
counts; relative source-line spacing still differs.

`MenuMoveCUr` keeps six conditional cursor placements, two menu-wrap
resets and two mode-wrap resets on their guards' source rows. Removing
those ten extra stops reproduces all 55 retail row addresses. Instructions,
data, declaration records and type-order counts are unchanged; relative
source-line spacing still differs.

`MoveCur` tests the play lock, movement lock and transition state in nested
gates. Each condition has its own source row, reproducing all 19 retail
row addresses. Instructions, data, declaration records and type-order
counts are unchanged. The compiler renumbers private objects, but data
verification retains the existing compiler-number differences. Relative
source-line spacing still differs.

`CheckName` initializes both copy indices in its loop header, advances the
output index in the character copy, and keeps the empty-name return with
its guard. `CutInBlock` keeps its three conditional writes on their guards'
source rows. Both reproduce all 23 retail row addresses. Instructions,
data, declaration records and type-order counts are unchanged; relative
source-line spacing still differs.

Boss04's inferred pi constant preserves angle-expression evaluation order.
An unused definition does not reproduce that effect.
Its prediction-layer constructor uses inferred screen-size constants and derives
the center from half the dimensions; unused definitions still mismatch.
The inferred `ChangePatternTbl` helper shares normal, super, and epitaph pattern
setup between the constructor, `Affect`, and `OnThinkDrain`, keeping the table
pointer inside the inline call.
`OnThinkTransfer` reuses its `t` opacity local across both fades and shares the
radius assignment between `genR` and `outR`. Its unused afterimage setup remains
because retail code and DWARF retain it.
Boss04's float-argument orders come from its `stale_hascall` lists.

MWCC accepts assignment between fixed-size arrays. NameEntry's 38-byte character
row copy uses this extension and emits an inline two-byte copy loop; `memcpy`
emits a library call with the current headers and flags.

`ccLayer::GetActive()`, `ccTscb::SetParam()`, and `ccLight::GetNext()` are inferred
SDK accessor names. Their calls preserve inline expression temporaries in sprite
text rendering, file loading, and lighting. Unused definitions do not resolve
those register mismatches.

`ccGame::SetInBattleDist()` is also inferred. Calling it captures the game pointer
before loading the distance constant in `thinkGold`.

World management's `FindEventAreaInfo()`, `FindEventAreaCCS()`, and
`GetLastRoom()` are inferred inline helpers. The lookup captures the event code
before scanning the table; the room accessor evaluates the destination before
loading the scene-change receiver.

The inferred inline `DUNGEON::GetLevel` and `GetDownRoom` accessors preserve
argument evaluation in `WORLD_MAN::Enter`; the latter selects `DownRoom[level]`.
Their names are inferred from the accessed fields and existing getter conventions.

`SetDungeonTexClut` retains an event lookup whose result is unused. Its `flag`
local first supplies the default palette value, then receives the unused event
flag. The first server's field switch includes empty cases 2 to 7 and 9; those labels
preserve the eleven-entry jump table rather than a four-case comparison chain.

The desktopMode notification predicates, active-camera selection, reset setter,
and full-screen fade helper are inferred inline APIs; their names are ours.
They preserve the expression temporaries and fixed fade bounds seen in callers.
Flattening the fade helper changes float-argument scheduling.

The mailer's `ResKanji()` accessor and stream/name `ccClump` constructor overload
are inferred inline APIs. The accessor preserves the array-base temporary in
kanji draw arguments; the constructor performs the stream lookup after base
initialization. Their declarations are scoped to avoid changing other TUs' compiler state.

`ccSaveData::GetMailOrder()` is inferred. Its `int` return preserves the order-table
load's temporary in `AddMailList`.
`GetMailStatus()` is also inferred; it reads status without `CheckMail()`'s
new-mail transition.

`ccKanji::Disp()`'s default color (`-1`) and unit scales are inferred. Omitting
them preserves `WriteMail`'s argument-copy order.

Retail `PreviewMail` and `ReplyMail` repeat the state-7 test after dispatch.
Those checks have distinct source-line records (1077 and 1153).
`PreviewRes` likewise repeats its state-19 check at source line 1691.
`MailList_control::ReplyMailDel` keeps its unread-count decrement with the
mail-flag guard. All 17 retail row addresses match, preserving the lock check,
flag updates and array cleanup. Relative source-line spacing remains different.
`MailList_control::PreviewMail` uses the same short unread-count guard during
preview cleanup. All thirty-three retail row addresses match, preserving the
repeated state check, mail-status update and array cleanup. Relative source-line
spacing remains different.
`MailList_control::MailList` keeps its optional photo-update call with the guard.
All 17 retail row addresses match, preserving list movement, scrollbar and title
updates, selection feedback and cancellation. Relative source-line spacing still
differs; only line-table sections change.
`ccSoilUpheavalMngrElement::Main` and `ccWaterSummonsElement::Main` use the
same two-line single-statement dispatch as the tree manager. All eight retail
row addresses match in each, preserving their different skill-pointer and
target-position offsets and level-specific calls. Relative source-line spacing
still differs; native sections remain unchanged. The type-entry subsequence gains
two entries; exact entry indices decrease from 1,527 to 1,525 and exact definition
indices from 1,522 to 1,519. The full-definition subsequence is unchanged.
All three `MailList_control::SetLength` overloads keep their height-clamp
assignment with its guard. Their 48 retail row addresses match, preserving the
floating-point comparisons, scrollbar calculations and sprite APIs. Relative
source-line spacing remains different; only line-table sections change.
`Web_control::SetLength` uses the same short height-clamp layout and reproduces
all 16 retail row addresses. Its comparison, news-list position calculation
and sprite APIs remain unchanged; relative source-line spacing still differs.
`Audio_control::SetLength` groups the height load with its dependent length
calculation and keeps the height clamp with its guard. All sixteen retail
row addresses match, preserving the local variables, multiply operands and
sprite APIs. Relative source-line spacing remains different.
`Web_control::DeleteWeb` likewise keeps its unread-news decrement with the
HTML-flag guard. All 16 retail row addresses match, preserving news state,
view setup and mask cleanup. Relative source-line spacing remains different;
only line-table sections change in the compiler object.
`Web_control::MainWebNews` keeps its empty-list cancellation assignment and
optional list-length update with their guards. All twenty-two retail row
addresses match, preserving the state transitions, list APIs and cleanup
sequence. Relative source-line spacing remains different; native sections
are unchanged.
`Web_control::WebList` likewise keeps its cancellation assignment with the
guard. All fourteen retail row addresses match, preserving cancel priority,
the menu-gated selection, HTML-list access and reset suppression. Relative
source-line spacing remains different; native sections are unchanged.
`Web_control::~Web_control` and `ResetWebNews` write each array delete with
its pointer reset on one line: retail's rows at +0x2c and +0x1c cover the
`__dla` call and the store. The destructor's last three deletes, and the reset's
page-background delete and reset, are one-line guards (+0x58, +0x70 and +0x88;
+0x30). `ResetWebNews` also pairs the mask delete and reset (+0x58). All ten and
fifteen retail row addresses match.
`Web_control::DrawBack` nests the mask-presence test under the mode test (rows at
+0x10 and +0x20) and keeps the final packet send with its guard (+0x40). All
eight retail row addresses match.
`Web_control::SetWebLength` stores the page-height divisor in `Len` before the
`Div` call: retail's rows at +0x30 and +0x5c split the divisor from the
dividend, and retail's DWARF places `Len` in `$f2`, the divisor's register. It
assigns `h` and `Temp` on one line (+0x78), and writes the short-page clamp,
the break offset and both scroll positions as one-line guards and branches
(+0x80, +0x148, +0x170 and +0x1a4). All nineteen retail row addresses match.
`Web_control::MoveCur` and `WebMove` write their cancel resets, clamps and
direction settings as one-line guards (for example `WebMove` at +0x10, +0x3c,
+0x60 and +0x74). `MoveCur` splits each scroll adjustment into a nested pair:
retail has rows at the outer tests (+0x240, +0x274) and at the inner tests with
their updates (+0x258, +0x28c). All twenty-six and twenty-seven retail row
addresses match. Relative source-line spacing still differs in all six; only
line-table sections change.
`ResWindow_Control` repeats its state-15 check at line 1548. Its inferred
`SetMailStatus` helper retains the saved-data pointer after `A_Point` is read.

A switch compiled as a compare chain tests its cases in reverse source order,
while the case bodies follow source order: `ccOpening_Control::MOVEcount` tests 3
before 14 because its source lists 14 first, and `Main` places cases 10 and 11
before 8 and 9. With 2 as the lowest case, `Main`'s and `AllDraw`'s jump tables
start at 0; `AllDraw` needs its empty `case 2: case 3:` for that, and
`AllAnimate` needs an empty `case 3:` that retail tests.

Small inlines that take an object or value as an argument evaluate it before the
callee's own loads, which recovers retail's order where a direct expression does
not: toppage's and opening's `SetActiveView` and opening's `GetObjCoord`.

An argument that contains an inline call is evaluated before the other arguments,
including the receiver. Mailer's `ResWindow` computes its last `SetPos` y value before
loading `resmask`; `BottomRowY(hi, Sety)` reproduces that, while the same arithmetic
written in place does not, and no float node's `hascall` byte changes it.

`ccEnemy::main` keeps its conditional display call with the guard. All
forty-three retail row addresses match, preserving lifecycle checks, kill
bookkeeping and the order of AI, movement, animation and display updates.
Relative source-line spacing remains different.

When call arguments repeat, check the inline wrappers before tuning order. In enemy's
`actEscape`, `actMove(dirc[2], p, t, p, ...)` is `actSlide(t, p, ...)`; only the wrapper
reproduces retail's argument order. `actFollow` likewise expands to `actMove(t, p, t, p, ...)`.
`kyviaCore::Action` similarly supplies the zero minimum speed inside the inferred
`StopMotion` wrapper, so the caller binds the slowdown rate first.
`GetGomoraState` reuses `GomoraActNum` for the action number and the `CheckExit`
results; limiting it to the first loop changes register allocation.
`kyviaGomora::Action` uses an inferred slowdown constant and `ChangeActionAndSlow`
wrapper. Unused definitions alone do not reproduce retail's argument order.

`Kyvia_HellE_Damage` uses an inferred `HellDamageOf` inline; its name is ours.
It preserves the double-precision HP calculation and the caller's retail local
records.

`ccBossKyvia01::Think`, `ccBossKyvia02::Think` and `ccBossKyvia03::Think` keep
their counter resets with the timing guards. All ten retail row addresses match
in each, preserving the counter increments, disc-movement checks and action
switches, including the first two stages' jump tables. Relative source-line
spacing still differs; native code, data and relocations remain unchanged.

`ccChgate::gateAnm` keeps its delayed sound call with the counter guard.
All twenty-three retail row addresses match, preserving animation states,
frame-end handling and the existing stream and animation APIs. Relative
source-line spacing remains different; only line-table sections change.

`ccBossKyvia04::SwitchGateON` keeps its optional wall-particle pause write
with the null guard. All twenty-seven retail row addresses match, preserving
gate selection, particle groups and the existing pause setters. Relative
source-line spacing remains different; only line-table sections change.

`ccBossKyvia04::SwitchGateOFF` keeps its optional final wall-particle cleanup
with the null guard. All twenty-one retail row addresses match, preserving
gate selection, pause flags and the event-area and particle APIs. Relative
source-line spacing remains different; only line-table sections change.

A dead copy can keep a branch MWCC would otherwise fold. In `ccEnemy::selectAttack`,
`i = lsi; goto found;` (with `found` using `i`) gives retail's `bc1f` plus `b`; a bare
`goto found` becomes `bc1t`. A redundant `(char*)` cast on `strcpy`'s destination array
likewise makes `animEnemy` compute the destination before the source.
A self-copy after an inner `if` (`lraise = lraise;` in `actEscapeGold`) keeps the `bnez`
over that `if`'s dead body. An empty `case` has its jump-table entry threaded straight to
the switch end. In `MainAudio_control`, a dead local copy in `case 3`, which case 1 falls
into, keeps the entry on the shared `b`.

An inline helper's literals are created once, at its definition, and every expansion
reuses their `hascall` bytes, so a helper's list stands in its body. A helper argument
that is a loaded value is loaded before the helper's literals; a plain variable such as
`this` is not.

`ccBoss08Seed::OnThinkDead` uses the existing `SetTransparencyOf` inline
for its paired transparency writes, as the matched boss-five and boss-eight
siblings do. All fourteen retail row addresses match, preserving the fade,
exit callback and phase transitions. Relative source-line spacing still
differs; only line-table sections change.

`ccBoss08Root::Think` likewise uses `SetTransparencyOf` for its fade writes.
All seventeen retail row addresses match, preserving the separate scoped
locals, radiate call, phase change and inclusive zero check. Relative
source-line spacing still differs; only line-table sections change.

`ccBoss08KillerEye::OnThinkDead` uses the same transparency inline and
keeps its zero clamp with the guard. All sixteen retail row addresses match,
preserving movement reset, drain-effect creation and the delayed exit. Relative
source-line spacing still differs; only line-table sections change.

`ccBoss08Seed::OnThinkFly` keeps four damping assignments with their
guards and uses `SetTransparencyOf` for fading. Each collision-probe endpoint is
copied and offset on one line, `sceVu0CopyVector(sp, pos); sp[2] += 100.0f;`, because
retail has no rows at the offsets (+0x8c and +0xb4). All 37 retail row addresses match.
`ccBoss08Seed::ccBoss08Seed` sets each after-image scale vector's `w` on the line of its
other lanes; retail has no rows at those stores (+0x268 and +0x27c). All 28 retail row
addresses match.
`_calcJumpPos` computes `T` and its square on one line, `T = 1.0f - t; TT = T * T;` (no
retail row at +0x2c). All 17 retail row addresses match.
`ccBoss08::OnThinkBodyPress` sets the summon-ring parameters on one line and raises both
spline control points on one line; retail has no rows at the second and third parameter
stores (+0x13c, +0x148) or the second raise (+0x1b0). All 29 retail row addresses match.
`ccBoss08::Affect` tests the action lock and the player lock in nested `if`s, because
retail starts a row at each (+0x1c and +0x2c). The seed-exit loop's action call is a
two-line single-statement `if` body (no row at +0x1c4), and the healing cap stays on its
guard line (none at +0x2ec). All 38 retail row addresses match.
`ccBoss08::OnThinkEscape` uses `ccBoss06::OnThinkEscape`'s layout: `d` holds the
absolute heading difference (retail's test row starts at +0x80, after the conversion
calls), the side choice is a two-line single-statement `if`/`else` (no row at +0x88), and
both wrap corrections stay on their guard lines (none at +0xb8 or +0xe0). All 32 retail
row addresses match.
`ccBoss08::OnThinkDie`, `OnThinkMagic` and `OnThinkFlash` remove and restore the boss's
and its seeds' command targets through the file-local `HideCommandTargets` and
`ShowCommandTargets` inlines (the names are ours), because retail gives each pair one row
(no rows at the seed calls, +0x50 in `OnThinkDie`, +0x10c and +0x46c in `OnThinkMagic`,
+0x2b0 in `OnThinkFlash`). `OnThinkDie` returns to the boss or field camera through the
file-local `ReturnCamera` inline (the name is ours); retail has no rows at either
`changeCamera` call or the jump between them (+0x3a0, +0x3ac and +0x3b4). `OnThinkMagic`
keeps its camera-sway cutoff on its guard line (no row at +0x440), and `OnThinkFlash` sets
each energy-grow parameter vector on one line (no rows at +0x60 through +0xb8). All 38, 51
and 35 retail row addresses match.

`ccBoss06::OnThinkEpitaphWave` clears its HP and SP drain fields in one
chained assignment, preserving the HP-then-SP store order. All twenty-nine
retail row addresses match, retaining wave timing, damage, animation and
camera behavior. Relative source-line spacing still differs; native sections
remain unchanged.

`WORLD::SetCover` clears both case-zero grid offsets in one chained
assignment. The other cases retain their separate assignments. All thirty-nine
retail row addresses match, preserving cover placement, randomized mesh
selection, height queries and field registration. Relative source-line spacing
still differs; only line-table sections change.

`ccMatchStr2` keeps its mismatch failure return with the guard. It sets the
pattern pointer before the inner loop and compares in a `for` loop that
initializes the text pointer and advances both pointers in its increment: retail
has rows at the pattern pointer (+0x20) and the loop's entry test (+0x24), and one
row for both increments and the bottom test (+0x48 through +0x54). All twelve
retail row addresses match.

`ccChunkSearchResult::Reset` writes the table reset in place rather than through
`Reset_Search_Table`: retail has rows at the old-table test (+0x14), the size test
(+0x28) and default (+0x34), the allocation (+0x38) and the three stores (+0x48,
+0x4c, +0x50). The old-table guard and its `delete[]` share one line (no row at
+0x20). All nine retail row addresses match.

`Data_Control::TimeAlphaCurDraw` keeps both result-flag alpha assignments
with their guards. All twenty-seven retail row addresses match, preserving
the independent flag tests, frame-rate pulse and cursor drawing APIs. Relative
source-line spacing still differs; native sections remain unchanged.

`ccBoss03::Main` decrements the attack wait and clamps it at zero on one line,
`m_atkWait--; if (m_atkWait < 0) m_atkWait = 0;`, because retail has no row at the test
(+0x6c). A pre-decrement inside the test changes native code. All nine retail row
addresses match.

The two-argument `ccRandF` keeps its negative and positive clamps with
their guards. All eight retail row addresses match, preserving the nested
sign test, random generation and software-double helper sequence. Columns
and relative source-line spacing also match; native sections remain unchanged.
One more type entry keeps its original index; other type-order metrics are
unchanged.

`EVENTAREA02::DrawObj2` keeps its index-two no-fog draw call with the
guard. All eleven retail row addresses match, preserving model-type filtering,
the ordinary draw branch and texture lock/unlock/load order. Relative
source-line spacing still differs; only line-table sections change.

`EVENTAREA02::Draw` likewise keeps its ordinary-model draw and optional
lens-flare call with their guards. All twenty-two retail row addresses match,
preserving layer switches, reverse animation, local vectors and draw order.
Relative source-line spacing still differs; only line-table sections change.

`EVENTAREA01::Draw` keeps its ordinary-model draw and effect-frame reset
with their guards. All twenty-five retail row addresses match, preserving
effect lifetimes, random call order, counter advancement and layer order.
Relative source-line spacing still differs; only line-table sections change.

`EVENTAREA03::Draw` keeps its camera-interpolation clamp and ordinary-model draw with
their guards: retail's rows at +0x100 and +0x2bc cover the clamp store (+0x11c) and the
draw call and loop branch (+0x2d4, +0x2dc). All 42 retail row addresses match; only
line-table sections change.

`ccBoss02::Pattern02` keeps the negative camera-relative direction
assignment with its random-choice guard. All twenty retail row addresses match,
preserving the alternate offset, local records, speed and range handling.
Relative source-line spacing still differs; only line-table sections change.

`effRemoveTrap` keeps its two texture-ID override assignments with their
guards. All seventeen retail row addresses match, preserving default IDs,
effect creation, position copies and particle-generator setup. Relative
source-line spacing still differs; only line-table sections change.

`FIELD_MESH::draw` keeps its near-distance opacity assignment with the
guard. All twenty retail row addresses match, preserving far-distance fading,
transforms, draw parameters and scratchpad restoration. Relative source-line
spacing still differs; native sections remain unchanged.

`FCOVER::Draw` likewise keeps its near-distance opacity assignment with the
guard. All sixteen retail row addresses match, preserving the outer distance
cutoff, far-distance fade, draw parameters and scratchpad restoration. Relative
source-line spacing still differs; only the line-table section changes.

`effSummonsElement` keeps its two special effect-ID assignments with their
guards in the default switch branch. All twenty-nine retail row addresses
match, preserving the ordinary IDs, allocation, lifetime, vector copies and
rotation conversion. Relative source-line spacing still differs; only
line-table sections change.

`ccLoadDisp::allDisp` keeps its upper and lower alpha clamps with their
guards. All thirty-four retail row addresses match, preserving the eight-step
fades, the distinct `alpha` and `ld->alpha` accesses, stream checks and mask
packet setup. Relative source-line spacing still differs; only line-table
sections change.

`ccLoadDispInit` keeps each `strPtr` and field-8 `return 0` on its guard's line
(single rows at +0x1b4, +0x1cc and +0x4dc) and cuddles `} else if` for the
area-2 test, which has no row of its own at +0x350. All thirty-eight retail
row addresses match, preserving the null-game check, the area switch, the
three display types and the thread start. Relative source-line spacing still
differs; only line-table sections change.

`ccLoadDisp::townSetup` scales `towntype` by the table's three names per town
in its assignment: retail's row at +0x94 covers the multiply, and the first
`strcpy` row starts at the table address at +0xa8. All sixteen retail row
addresses match, preserving the kanji setup loop, both town-name copies and
the centred positions. Relative source-line spacing still differs; only
line-table sections change.

`startParticleEffect2` keeps the generator kill-flag assignment with its
validation guard. All eighteen retail row addresses match, preserving the
synchronization APIs, vector-copy path, switch pointer and generator insertion
order. Relative source-line spacing still differs; only line-table sections
change.

`startParticleEffect` keeps both height-offset additions with their sync-type
guards. All twenty-three retail row addresses match, preserving the generator
table lookup, the synchronized and copied position paths and generator insertion.
Relative source-line spacing still differs.

`ccParticleExplode` copies the velocity and derives the particle speed on
one source row. Retail's `effSmoke` and `effSmokeN` record the same pair on
one row. All fifteen retail row addresses match, preserving the particle-ID
switch, setup call and shared scale store. Relative source-line spacing still
differs.

`ccCheckParticleGenerator` tests each particle system before searching it,
keeping each successful return with its search guard. All seven retail row
addresses and relative source lines match, preserving the inline
`SearchGenerator` calls and search order.

`ccParticleCtrl::DelGenerator` copies the list head into `gp`, returns
early when `gTop` is null, joins the head-removal block's closing brace with
its `else` and keeps both tail updates with their guards. All thirteen retail
row addresses and relative source lines match. Testing `gTop` rather than `gp`
keeps retail's register record for `gp`; testing `gp` records the variable's
own register.

`ccConditionEffect::~ccConditionEffect` keeps the generator kill and delete
calls with their mode guards and tests `eff` before assigning `ep` and
comparing serial numbers. All fourteen retail row addresses match, preserving
the five-generator loop, the slot reset and the effect end flag. Relative
source-line spacing still differs. In all five particle functions, instructions,
data, function records and type-order counts are unchanged.

`ccParticleCtrl::FreeParticleCtrl` walks the generator list with a `while`
loop that assigns `gp` before it and advances to `gpNext` at the end of the
body. The particle loop assigns `p2` before the `for` and tests the texture ID
and model pointer in nested guards. All twenty-five retail row addresses match,
preserving generator deletion and the three model-type deletions.

`ccParticleCtrl::Main` uses the same generator `while` loop and `p2`
assignment. Its layer and `Main`/`MainStr` selections are unbraced two-line
branches, and the generator count decrement shares its guard's row. All
twenty-six retail row addresses match, preserving the layer save and restore,
generator cleanup and particle counters.

`ccParticleGenerator::Main` keeps its kill call, end flag, age increment and
both single-call generation loops with their guards. The age increment tests
the generator lifetime and age in nested guards. All forty-four retail row
addresses match, preserving synchronization, matrix setup, rate accumulation
and the three generation types.

`ccParticleGenerator::ccParticleGenerator` uses unbraced two-line branches for
its rate and rate-counter defaults and keeps the force-field reset loop on one
line. A table force field is chosen in a nested guard after the explicit field
test. All sixty-seven retail row addresses match, preserving the explicit field
switch, force-field allocation and field defaults.

`ccParticle::MainStr` joins the generator kill-mode `} else if`, uses unbraced
two-line branches for the fade and pattern-end selections, and keeps the three
synchronized position offsets and the animation end flag with their guards.
The age, force-field and pattern tests use nested guards. All ninety-two retail
row addresses match, preserving the model selection, drawing and fade states.
Relative source-line spacing still differs in these five functions. Instructions,
data and function records are unchanged; one more type entry and full definition
in `particle.cpp` retain their original indices, and type-order subsequences
are unchanged.

`ccParticle::Setup` keeps the three CLUT-replacement calls with their
`orgCLUT` guards and joins the random-pattern offset's `else` and its action
to the closing brace of the style test. All 166 retail row addresses match,
preserving the texture table, the retry path and the three model setups.

`ccParticleGenerator::Generate` keeps its failed-allocation return with the
guard and assigns the texture override inside its `-1` test, as `ccNavi`'s
link-count test does. All 176 retail row addresses match.

`ccParticleForceField::Calc` joins seven `} else if` boundaries in the
calculation-type, scale-type and transparency chains, uses an unbraced two-line
branch for the zero-vector selection and keeps the scale clamp and triangle-wave
reflection on their guards' rows. The
spiral case computes `ss` and `f1` on one row, while the rotation case stores the
summed angle in `ss` before converting it. The relative-target case and the
deceleration stop test their two conditions in nested guards. The approach test
stores the velocity length in `rr`, the otherwise unused stack local, before
comparing. A use of `f2` instead adds a register move. All 141 retail row
addresses match, and the record for `rr` keeps its stack slot.

`ccParticle::Main` follows `MainStr` and also keeps the camera-visibility
selections as unbraced two-line branches, the transparency-rate clamps on their
guards' rows, and both `dispSW` fallbacks on the closing-brace rows of their
tests. All 142 retail row addresses match, preserving the camera distance fade
of all three model types.

`ccConditionEffect::ccConditionEffect` keeps its generator reset loop, the
thirteen generator kill-flag writes, the sync-height addition and both effect
serial-number copies with their guards. All 229 retail row addresses match,
preserving every condition case, its texture overrides and the generator
order. Relative source-line spacing still differs in these five functions;
instructions, data, function records and type-order counts are unchanged.

`SaveData_control::SlotStateData` keeps its slot-zero mode assignment
with the guard. All forty-five retail row addresses match, preserving mode
selection, dialog resets, sound and save-system call order, and both local
records. Relative source-line spacing still differs; native sections and
measured type ordering remain unchanged.

`LEAF::LEAF` keeps its positive roll-speed assignment with the random
choice guard. All thirteen retail row addresses match, preserving both random
integer calls, random pitch, model creation and position initialization.
Relative source-line spacing still differs; native sections remain unchanged.

`ccRtownPC::main` keeps each early return with its mode-result guard.
All thirty retail row addresses match, preserving normal/event dispatch,
collision response, animation APIs and chained transparency assignment.
Relative source-line spacing still differs; native sections remain unchanged.
The type-entry and full-definition ordered subsequences each lose one entry;
their exact-index counts each gain one. Declaration mappings and paired
function references remain unchanged.

`ccPlayer::AttackCancel` keeps its action-25 restraint reset with the
guard. All twelve retail row addresses match, preserving the alternate
restraint value, action calls and bitfield-store order. Relative source-line
spacing still differs; native sections remain unchanged.

`setDog` keeps its even-ID marker increment with the guard. All
twenty-nine retail row addresses match, preserving the alternate marker,
entry parameters, unused growth pointer, marker lookup API and vector copies.
Relative source-line spacing still differs; only line-table sections change.

`STATICMODEL::STATICMODEL` keeps the inner hit-enable call with its
guard. All twenty retail row addresses remain; one extra row at offset 172
remains for the duplicate hit-pointer test, down from two. The existing
`ccModel::HitEnable` inline also stores the hit type, which this retail path
does not, so both tests and the direct hit API remain. Only line-table
sections change.

`ccOpening_Control::Main` keeps its animation and transparency calls
with their mask guards. All thirty-seven retail row addresses match, preserving
state dispatch, the start-mode return, drawing, movement counting and mask
reset. Relative source-line spacing still differs; native sections remain
unchanged. The type-entry and full-definition ordered subsequences each
lose one entry; exact-index counts and declaration mappings remain unchanged.

`kyviaCore::ChangeAttribute` keeps its death-state save and restore
assignments with their guards. All thirteen retail row addresses match,
preserving the `TempDead` local, attribute toggle, parameter reload and HP
restoration. Relative source-line spacing still differs; only line-table
sections change.

`ccEvent::MenuClr` chains its skill-state resets and keeps the leader
manual-mode reset with its guard. All thirty-five retail row addresses match,
preserving the reset store order, scoped character locals, condition APIs,
party-mode restoration and effect restart. Relative source-line spacing still
differs; only line-table sections change.

`vblankHandler` keeps each thread-suspension call with its nonzero-ID
guard. All thirty-one retail row addresses match, preserving DMA and buffer
state, interrupt exits, both local records and thread-call order. Relative
source-line spacing still differs; native sections remain unchanged.

`ccFireElement::Draw` keeps its animation restart and umbrella-angle
wrap with their guards. All twenty-six retail row addresses match, preserving
`fire`, `kasa`, `anmEnd` and `mat`, the matrix APIs, draw order and transparency
handling. Relative source-line spacing still differs; native sections remain
unchanged.

`ccLightBallElement::Init` leaves the default-texture assignment
unbraced and keeps its negative-attribute clamp with the guard. All sixteen
retail row addresses match, preserving texture IDs, `tex`, `gen` and `ff`,
position synchronization and generator setup. Relative source-line spacing
still differs; native sections remain unchanged. The full-definition ordered
subsequence and the type-entry exact-index count each gain one.

The two-argument `STATICOBJECT` constructor keeps its optional animation
and clump matrix calls with their guards. All twenty-six retail row addresses
match, preserving allocations, dummy-position handling, local records and
transform APIs. Relative source-line spacing still differs; native sections
remain unchanged.

The three-argument `STATICOBJECT` constructor uses the same guarded
matrix-call layout as its two-argument sibling. All twenty-seven retail row
addresses match, preserving `LIGHT_ENV_GLOBAL`, allocation paths, dummy
positions and local records. Relative source-line spacing still differs;
native sections remain unchanged.

`ccSkill::~ccSkill` keeps each list-tail update with its guard. All
fifteen retail row addresses match, preserving `sp`, track cleanup, traversal,
link updates and the entry-count decrement. Relative source-line spacing
still differs; native sections remain unchanged.

`WORLD_MAN::GetFieldAttrb` keeps the low-weather returns in cases 9
and 10 with their guards. All thirteen retail row addresses match, preserving
the complete field-type switch, weather thresholds and conditional return
values. Relative source-line spacing still differs; only line-table sections
change.

`MoveTexture` keeps each texture-coordinate wrap with its guard. All
ten retail row addresses match, preserving U/V increments, material lookup,
`Ftoi12` conversions, crop offsets and the `mat` local. Relative source-line
spacing still differs; native sections remain unchanged.

`WORLD_MAN::GetHeight` keeps both field-height returns with their
guards. All nine retail row addresses match, preserving both world calls,
the `else if`, town and dungeon dispatch, arguments and zero fallback.
Relative source-line spacing still differs; only line-table sections change.

`ccAI::CheckSchedule` keeps all three result returns with their
guards. All nine retail row addresses match, preserving `m` and `n`, healing
priority, both message-search APIs and order, and the zero fallback. Relative
source-line spacing still differs; only line-table sections change.

`ROOTTOWN05::DrawBG` keeps all three scroll-coordinate wraps with
their guards. All twenty-two retail row addresses match, preserving static
initialization, `v`, `v2`, `pos` and `rot`, position stores, transform APIs and
layer changes. Relative source-line spacing still differs; native sections
remain unchanged.

`ccEnemyBrPart::anim` keeps both frame clamps and the transparency
cutoff with their guards. All twenty-one retail row addresses match,
preserving the four separate frame increments, scale updates, `ccSetDist`
calls and final transparency stores. Relative source-line spacing still
differs; native sections remain unchanged.

`ccSkill::NoteEventAffect` keeps target damage and affect calls with
their guards and leaves the fallback damage call unbraced. All twelve retail
row addresses match, preserving `p1`, `p2` and `p3`, both damage overloads,
case dispatch and hold-state updates. Relative source-line spacing still
differs; native sections remain unchanged.

The parameter-pointer `ccSkillHold` overload keeps its caster-position
copy with the range-type guard and joins the command-list `else if` to the
preceding brace. All thirty-two retail row addresses match, preserving the
scratchpad structure and restoration, local records, range checks and affect
order. Relative source-line spacing still differs; native sections remain
unchanged.

`EVENTAREA04::Draw` keeps ordinary model and animation draw calls with
their guards. All twenty-three retail row addresses match, preserving cloud
initialization and updates, lens flare, layer order and the `i` local.
Relative source-line spacing still differs; only line-table sections change.

`EVENTAREA06::Draw` likewise keeps ordinary model and animation draw
calls with their guards. All twenty-four retail row addresses match,
preserving cloud variant 3, initialization and updates, every layer switch
and the `i` local. Relative source-line spacing still differs; only line-table
sections change.

`EVENTAREA05::Draw` uses the same guarded ordinary-model and animation
draw layout. All twenty-five retail row addresses match, preserving cloud
initialization and updates, lens flare, every layer switch and the `i` local.
Relative source-line spacing still differs; only line-table sections change.

`ccOpening_Control::PlayDataLoad` keeps its failed-load assignment
and loaded-game transition with their guards. All twenty-eight retail row
addresses match, preserving `sw`, the flash sequence, retry path, flags and
transition calls. Relative source-line spacing still differs; native sections
remain unchanged. The type-entry and full-definition ordered subsequences
each lose one entry; exact-index counts and declaration mappings stay fixed.

`ccOpening_Control::PlayNextData` uses the same short failed-load and
loaded-game transition guards as `PlayDataLoad`. All twenty-nine retail row
addresses match, preserving `sw`, its distinct flags, flash sequence and
start-mode assignment. Relative source-line spacing still differs; native
sections remain unchanged.

`ccThDemo` initializes `flg` and `ExitFlg` in one declaration (one row at +0x18,
the `str` row at +0x20) and keeps the logo-exit `SetDispFlag(1)` with its guard
(+0x150 to the loop's next row at +0x164). The menu loop assigns `open->Main()`
through `cnt` into `flg` in one chained statement (one row from +0x198 to
+0x1a8), and the final idle loop is one line, `for (;;) tsm->Breath(1);`, with no
row at its back branch (+0x2b4). All 55 retail row addresses match.

`ccThDfCompDelete` writes its null guard, `Delete` call and deletion on one line:
retail has one row at the test (+0x10) that covers both calls (+0x18, +0x20). All five
retail row addresses match.

`ccDfComp::Main` reads `m_n2` and derives the fade-out start on one line (retail's row at
+0x14 covers the subtraction at +0x18), assigns `cou0` inside the first test, as
`mailer.cpp` and `webnews.cpp` do (one row at +0x1c through the compare at +0x20), and
cuddles the `} else if` and `} else` of the fade branches (no rows at +0x78 or at the
closing braces). All 45 retail row addresses match; native sections remain unchanged.

`ccBossKyvia04::Think` keeps the animation-counter reset and Kyvia
fight-pattern call with their guards. All fifteen retail row addresses match,
preserving wall setup, disc and death checks, state dispatch, the alternate
pattern and virtual action change. Relative source-line spacing still differs;
native sections remain unchanged. One type identified by its file-variable
owner leaves its original index; type subsequences, declaration mappings and
function records remain unchanged.

`WakeThread` keeps both thread-resume calls with their nonzero-ID
guards, matching the vblank suspension layout. All six retail row addresses
match, preserving resume order, the infinite loop and one-frame yield.
Relative source-line spacing still differs; native sections remain unchanged.

`WORLD_MAN::SetGenerateCode` keeps both area-change calls with their
guards. All seven retail row addresses match, preserving simulated generation,
field-type and event selection, both area calls and scene-change arguments.
Relative source-line spacing still differs; native sections remain unchanged.

`WORLD_MAN::SetCenter` keeps the guarded field and event center calls
with their conditions. All thirteen retail row addresses match, preserving
center-position writes, the default field path, town and dungeon dispatch
and arguments. Relative source-line spacing still differs; native sections
remain unchanged.

`WORLD_MAN::AddCenter` uses the same guarded field/event layout as
`SetCenter`. All thirteen retail row addresses match, preserving additive
center updates, the default field path, town and dungeon dispatch and
arguments. Relative source-line spacing still differs; native sections remain
unchanged.

`ccParticleCtrl::GenerateParticle` keeps both successful search returns
with their guards. All fifteen retail row addresses match, preserving `i`
and `p2`, alternating search direction, loop bounds, pointer stepping and
the null fallback. Relative source-line spacing still differs; native
sections remain unchanged.

`ccEnemy::checkCrisisRate` keeps all four clamp assignments with their
guards. All twelve retail row addresses match, preserving the range division,
puppet handling, comparison order, inversion and distinct clamp limits.
Relative source-line spacing still differs; only line-table sections change.

`ccFellow::UseSkill` keeps all four failure returns with their guards.
All twelve retail row addresses match, preserving `cp`, condition order,
action and skill checks, target selection, distance calculation and distinct
zero/-1 results. Relative source-line spacing still differs; only line-table
sections change.

`ccMcPart::fade` keeps the three guarded RGB decrements and the alpha
clamp with their conditions. All fourteen retail row addresses match,
preserving the four-frame color cadence, post-incremented alpha comparison
and packed color write. Relative source-line spacing still differs; native
sections remain unchanged.

`ccMcPart::main` keeps each scale, speed-wrap, sign, life and animation-pattern
update on its guard's line, with no rows at offsets 0x1a8, 0x2dc, 0x318,
0x5a0, 0x5dc, 0x690, 0x6cc, 0x8ec, 0x928, 0xb3c, 0xb78, 0xbb8 or 0xbf4. The
fourth part type sets its two effect scales in separate statements, as
retail's rows at 0x95c and 0x968 show. All 141 retail row addresses match.

`ccMagicCircle::setPart` keeps both index wraps on their guards' lines, with
no rows at 0x64, 0x1b4 or 0x1bc, and advances `j` after the `next` label:
retail starts separate rows at the increment, 0x1c0, and at the loop test,
0x1c4. All nineteen retail row addresses match.

`ccMagicCircle::main` keeps the part initialization on its guard's line, with
no row at 0xc0, and `DrawCircle` advances the animation and checks camera
visibility before drawing: retail covers the whole display step with one row
from 0x4f4, and none at 0x520, 0x534, 0x560 or 0x574. All fifty-one retail row
addresses match.

`FIELD::GetColor` keeps its four coordinate-wrap updates with their guards.
All eight retail row addresses match, preserving independent positive and
negative corrections by 80 and the vector-copy API. Relative source-line
spacing still differs; only line-table sections change.

`ccAI::CheckNeedHealing` keeps its null-target fallback, dead-condition
return and healing-result assignment with their guards. The healing-rate
expression indexes `spcAIParam` through `CharacterIDOf(bodyPtr)` directly.
All ten retail row addresses match; native sections and local records remain
unchanged.

`FIELD::GetHeight` groups each axis's positive and negative corrections
without an intervening blank line. All eleven rows match retail addresses,
columns and relative source-line spacing, retaining the negative-coordinate
adjustment by 79. Only line-table sections change.

`DUNGEON::GetBanRoom` keeps all four neighbor assignments with their
guards. All seventeen retail row addresses match, retaining `i`, the room
search, ban check, independent neighbor overwrites and missing-room fallback.
Relative source-line spacing still differs; native sections remain unchanged.
Both type-order subsequences gain one entry.

`ccBoss02Slave::SetLotate` keeps all six angle-wrap assignments with
their guards. All thirteen retail row addresses match, preserving X/Z spin
updates, comparison forms, axis order and the copied position offset.
Relative source-line spacing still differs; only line-table sections change.

`ccAddTolerance` keeps both spirit and body bounds assignments with
their guards. All eight rows match retail addresses, columns and relative
source-line spacing, preserving signed-short sum stores, upper-before-lower
checks and caller-supplied bounds. Native sections remain unchanged.

`ccSkillCheckTypeAttribute` keeps its five early returns and final result
assignment with their guards. All nine retail row addresses match, retaining
the recorded `result` local, first-set-bit priority and zero fallback. Native
sections remain unchanged. The two type-order subsequences each lose three
entries, while both exact-position type counts gain one; type definitions
and references remain unchanged. Relative source-line spacing still differs.

`ccSkillAttributeCheck(ccSkillParam*)` keeps all six independent result
assignments with their guards. All nine retail row addresses match, retaining
`result`, later-bit overwrite priority and the minus-one fallback. Native
sections remain unchanged. Both type-order subsequences gain one entry,
while both exact-position type counts lose two; definitions and references
remain unchanged. Relative source-line spacing still differs.

`ccEnemyWeapon::checkWeapon` keeps each attack-mask result assignment
with its guard. All sixteen retail row addresses match, retaining the action
gate, six switch cases, boolean `ret` and shared return. Relative source-line
spacing still differs; native sections remain unchanged.

`ccGame::ChangeScene` keeps its guarded server, field, dungeon, floor,
block and area assignments with their conditions. All twenty-four retail row
addresses match, retaining previous-state snapshots, the two-write town/save
block, local lookup table, battle reset and change request. Relative source-line
spacing still differs; only line-table sections change.

`ccSpcChar::CheckChangeEquip` keeps its five condition returns and skill
return with their guards. All eleven retail row addresses match, preserving
rejection priority, the later action checks and zero fallback. Relative
source-line spacing still differs; only line-table sections change.

`ccChar::LevelDown` keeps its four maximum-stat clamps and two current-stat
clamps with their guards. All thirty-nine retail row addresses match,
preserving the level-one exit, table lookup, aggregate locals, stat subtraction
and maximum-stat copies. Native sections remain unchanged. Both type-order
subsequences and both exact-position type counts lose one entry, while
definitions and references remain unchanged. Relative source-line spacing
still differs.

`kyviaCore::CoreVoice` keeps its six conditional voice calls with their
guards. All twelve retail row addresses match, preserving the counter
increment, mode branches, trigger counts and sound-code/note combinations.
Relative source-line spacing still differs; only line-table sections change.

`ChooseRoomSize` keeps its four size assignments with their guards.
All twelve retail row addresses match, retaining `exit`, unsigned `s`, the
single random sample, volume/server special case and distinct thresholds.
Relative source-line spacing still differs; native sections remain unchanged.

`ccChar::CheckLevelUp` keeps its four maximum-stat clamps and two current-stat
caps with their guards, like `LevelDown`. All thirty-two retail row addresses
match, preserving experience consumption, stat additions, maximum-stat copies,
level count and the level-99 cap. Relative source-line spacing still differs;
native sections remain unchanged.

`ccFractionalRgba` keeps all eight channel-bound assignments with their
guards. All sixty retail row addresses match, preserving interpolation order,
float-to-integer conversions, recorded locals and packed result. The green
and blue checks still overwrite red, as retail does. Native sections remain
unchanged. The full-definition type-order subsequence loses one entry;
definitions and references remain unchanged. Relative source-line spacing
still differs.

`ccAI::HealPlzNormalMode` keeps its first seven successful returns with
their guards. All eleven retail row addresses match, retaining healing
priority, arguments, party-member lookup, final guard and zero fallback.
Relative source-line spacing still differs; only line-table sections change.

`ccAI::HealPlzBattleMode` keeps its first eight successful returns with
their guards, like its normal-mode sibling. All twelve retail row addresses
match, retaining battle priority, the chat-command threshold choice, party
lookup, final heal guard and zero fallback. Relative source-line spacing
still differs; only line-table sections change.

`ccLoadStreamOnMemDelete` keeps its six resource releases with their
guards. All sixteen retail row addresses match, preserving the outer null
check, delete/thread/allocator APIs, release order and reset writes, including
the repeated `rb0` clear. Native sections remain unchanged. Both type-order
subsequences and both exact-position type counts lose one entry, while
definitions and references remain unchanged. Relative source-line spacing
still differs.

`SaveData_control::DelData` keeps its seven guarded deletes with their
conditions. All twenty-four retail row addresses match, preserving scalar
and array delete forms, menu-window destruction, release order and resets.
Relative source-line spacing still differs; native sections remain unchanged.

`Data_Control::Main` keeps its six masked sound calls and four cursor/dialog
corrections with their guards. All thirty-four retail row addresses match,
preserving direction and confirm/cancel priority, mask handling, short-field
writes and wrap limits. Native sections remain unchanged. Both type-order
subsequences lose three entries, while definitions and references remain
unchanged. Relative source-line spacing still differs.

`Data_Control::LoadData` sets the slot cursor limits `m_Max` and `m_Min` on
one row and keeps the load-flag assignment with its result-code guard. All 39
retail row addresses match, preserving the slot-select reset, both
`NextProccess` paths and the parameter refreshes. Relative source-line spacing
still differs; native sections remain unchanged.

`Data_Control::DispButton` stores the pulse value `16 + 112 * spd / sp0` in
`spd` before converting it to `bn`. The `fptosi` call then starts its own
source row, as retail's row at `+0x144` requires; the old single assignment
gave the conversion no stop. All 29 retail row addresses match without
changing instructions or locals. The identical `SaveData_control::DispButton`
lacks the same row. Native sections remain unchanged.

`Data_Control::InfoMessage` keeps the button-mask and five-line guards with
their assignments. Its message loop displays each non-empty line on the
`strcmp` test's row and leaves through `else break;`. A `break` guard
followed by a separate `Disp` line keeps an extra stop at `+0x17c`. All 18
retail row addresses match, preserving the inline `SetPosII`, both
`ccKanjiStrSeparate` calls and the button placement. Relative source-line
spacing still differs; native sections remain unchanged.

`Data_Control::YesNoDialogue` sets both choice-line indices `Y` and `Y2` on
one row, in the default and five-line layouts. All 25 retail row addresses
match, preserving both highlighted-choice paths and the cursor position.
Relative source-line spacing still differs; native sections remain unchanged.

`Data_Control::WriteDataList` tests the two excluded result codes in
nested `if` statements, which gives the second compare its retail row at
`+0x2c`. Both list buffers are initialized on one row, and the current-entry
`sprintf` and its `else` alternative each share their branch's row. All 17
retail row addresses match, preserving the single masked result, the
twelve-entry list and the cursor draw. Retail's two code-free lines between
the cursor draw and the function's closing brace also fit the nested blocks.
Native sections remain unchanged.

`Data_Control::Slot_Select` sets the data-list limits `m_Max` and `m_Min`
on one row. Its info request for the chosen slot calls `LoadInfoPrevReq`
on the `m_PrevFlg` guard's row, with the `LoadInfoReq` alternative on the
`else` row. All 38 retail row addresses match, preserving the highlighted
titles, the two-slot drawing loop and the cursor draw. Relative source-line
spacing still differs; native sections remain unchanged.

`Data_Control::SlotStateData` uses the same limit row and info-request pair
in its reset and reload branches. All 39 retail row addresses match,
preserving the result-code branches, the delayed confirmation sound and the
yes/no dialog. Relative source-line spacing still differs; native sections
remain unchanged.

`Data_Control::Data_Select` applies these layouts to both limit resets and
both info requests, and selects the current or previous-volume info record
with the same guard-and-`else` pair. The result-code slot reset and the
final parameter refresh share their guards' rows. All 62 retail row
addresses match, preserving the cancel and confirm paths and both load
requests. Relative source-line spacing still differs; native sections remain
unchanged.

`Data_Control::SetLoadPar` initializes its ten-byte buffers `LV`, `H`, `M`,
`S` and `VOLNUM` in one declaration and `Str_LV` and `Str_TIME` in another;
`NO` and `Str_Par` keep their own rows. Its five colour loops each occupy one
row. The parody test joins the cleared-volume block's closing brace as
`} else if`; separate lines leave an extra stop at `+0x2e4`. The previous-volume
status message and its `else` alternative each share their branch's row. All
60 retail row addresses match without changing the declaration order.
Relative source-line spacing still differs; native sections remain unchanged.

`Data_Control::Init` chooses the kanji layer in a one-line `if`, `else if`
and `else` chain, matching retail's single row for each `ccLayer` choice.
All 70 retail row addresses match, preserving the field resets, cursor
texture switch, layout constants and the six kanji arrays. Relative
source-line spacing still differs; native sections remain unchanged. With
these layouts every `DataControl.cpp` line table has retail's row addresses.

`skillVoicePlay` keeps the six non-skill-type index assignments with
their guards. All fifty-three retail row addresses match, preserving character
groups, offsets, both equal-offset paths, local declarations, bank selection
and voice queue reset. Native sections remain unchanged. Both exact-position
type counts and the variable-owned type-order subsequence gain one entry.
Relative source-line spacing still differs.

`ccThSpc` keeps all six guarded battle-condition assignments with their
tests. All thirty-one retail row addresses match, preserving previous-state
checks, equal-valued fallback paths, thread setup, frame calls and one-frame
breath. Relative source-line spacing still differs; only line-table sections
change.

`ccAddAttribute` keeps all twelve bounds assignments with their guards,
like `ccAddTolerance`. All twenty rows match retail addresses, columns and
relative source-line spacing, preserving signed-short sum stores, element
order, upper-before-lower tests and supplied bounds. Both exact-position
type counts gain two entries; native sections remain unchanged.

`ccAddBattleAbility` keeps all sixteen bounds assignments with their
guards, like its attribute and tolerance siblings. All twenty-six rows match
retail addresses, columns and relative source-line spacing, preserving
signed-short sum stores, field order, upper-before-lower tests and supplied
bounds. Native sections remain unchanged.

`ccMulAttribute` keeps all twelve bounds assignments with their guards,
like `ccAddAttribute`. All twenty rows match retail addresses, columns and
relative source-line spacing, preserving multiply/add order, signed-short
result stores, element order and the 0–999 bounds. Native sections remain
unchanged.

`ccMulBattleAbility` keeps all sixteen bounds assignments with their
guards, like `ccMulAttribute`. All twenty-six rows match retail addresses,
columns and relative source-line spacing, preserving multiply/add order,
signed-short result stores, field order and the 0–999 bounds. Both exact-position
type counts lose one entry; definitions, references and native sections
remain unchanged.

`ccSetBeffToCondition` groups its five guarded assignments without blank
lines between them. All twelve rows match retail addresses, columns and
relative source-line spacing, preserving the signed-short comparisons,
conditional copies and field order. Only line-table sections change.

`CheckBossEffect` keeps all fourteen event-flag returns with their guards.
All twenty retail row addresses match, preserving field-to-flag mapping,
64-bit mask tests, shared field cases, unconditional exclusions and default
result. Native sections remain unchanged. Both exact-position type counts lose
three entries, while definitions and references remain unchanged. Relative
source-line spacing still differs.

`ccSetRad` keeps twelve single-action clamps, wraps and sign changes with
their guards, and joins both shortest-path `else if` boundaries. All forty-three
retail row addresses match, preserving arithmetic order, negative-parameter
handling, flag writes, local declarations and the conditional output write.
The type-entry subsequence gains three entries and the full-definition
subsequence gains one. Relative source-line spacing still differs; native
sections remain unchanged.

`WORLD_MAN::SetDungeonTypeFromField` keeps its eight event/crisis type
assignments with their guards. All sixty-two retail row addresses match,
preserving the `info` lookup, special events, field mappings, secondary type
update and fallback branches. Native sections remain unchanged. Both type-order
subsequences lose one entry, while definitions and references remain
unchanged. Relative source-line spacing still differs.

`ccEnemy::checkSkillList` keeps its four successful-target range writes
with their guards and joins the three skill-type `else if` boundaries. All
seventy retail row addresses match, preserving locals, bit-field accesses,
lookup and targeting APIs, range/cost checks and attack-list updates. Native
sections remain unchanged. The variable-owned type-order subsequence and
exact-position count each lose one entry; definitions and references remain
unchanged. Relative source-line spacing still differs.

`ccPrimPart::setAlphaPart` keeps both alpha clamp assignments with their
guards. All thirteen retail row addresses match, preserving alternating source
alpha, float scaling/conversion, the four-vertex loop, locals and RGB-preserving
color writes. Native sections remain unchanged. The type-entry subsequence
and exact-position count gain one, as does the variable-owned exact-position
count; the variable-owned subsequence loses one. Definitions and references
remain unchanged. Relative source-line spacing still differs.

`ccFractionalHsv` keeps its four saturation/alpha clamp assignments with
their guards. All nineteen retail row addresses remain in order, reducing
five extra rows to one at the packed-result boundary. The recorded locals,
conversion API and arithmetic remain intact; native sections are unchanged.
The type-entry subsequence gains one entry and its exact-position count
loses one; definitions and references remain unchanged.

`ROOTTOWN01::DrawObj` keeps its twelve conditional model draws with
their guards and joins the `clip[1]` branch boundary. All thirty retail row
addresses match, preserving camera culling, exclusions, model 29/30
substitutions, loop order and texture-group flow. Relative source-line spacing
still differs; only line-table sections change. The shorter source shifts the
absolute lines of `Draw` and `DrawFloor`, removing their byte-exact table
status while retaining their exact relative lines and row addresses.

`ccEnemy::actMove` keeps its two angle wraps, magnitude conversion and
speed floor with their guards. All twenty-two retail row addresses match,
preserving locals, negative steering parameter handling, speed-reduction
arithmetic and the three final steering guards. Relative source-line spacing
still differs; only line-table sections change.

`ccSndCmd3` keeps its two busy-state returns and two receive-size
assignments with their guards. All thirty-six retail row addresses match,
preserving locals, RPC arguments, buffers, command history and synchronization
loop. Relative source-line spacing still differs; only line-table sections
change.

`ccBossCam::CamMain` keeps the guarded distance ratio, zero floor and
unmodified X-rotation assignments with their conditions. All fifty-six retail
row addresses match, preserving locals, matrix/vector APIs, lock handling,
quake paths and camera calls. Relative source-line spacing still differs;
native sections remain unchanged.

`ccBoss02Slave::SetTan` keeps its two angle wraps and faster-speed
assignment with their guards. All fifteen retail row addresses match,
preserving negated comparisons, local declarations, vector clearing, matrix
order and movement-vector output. Relative source-line spacing still differs;
only line-table sections change.

`ccEnemyG::exclusive` keeps both optional-controller calls with their
guards and joins its two speed-threshold `else if` boundaries. All thirty-four
retail row addresses match, preserving locals, gold-mode gating, sound checks,
dust cadence and APIs. Relative source-line spacing still differs; only
line-table sections change.

`ccAI::ChatMessageReencounter` keeps its first two weighted message choices
with their guards. All ten retail row addresses match, preserving the single
random sample, 60/90 thresholds, party gate, message-index accessor and chat API.
Relative source-line spacing still differs; only line-table sections change.

`ccBoss02::Pattern05` keeps its camera-direction choice and both angle wraps
with their guards, as its matched `Pattern02` sibling does for the direction
choice. All twenty-one retail row addresses match, preserving locals, negated
comparison, speed call, range check and reset paths. Relative source-line
spacing still differs; only line-table sections change.

`ccBoss08_c::SetupSlave` keeps both eye-angle clamps with their guards.
All twenty-five retail row addresses match, preserving allocation, locals,
virtual initialization calls, vector clearing and the matrix pipeline. Relative
source-line spacing still differs. Native sections remain unchanged; compiler
type ordering raises the retail-position entry and full-definition counts by one
each, with both ordered subsequences unchanged.

`ccEnemyL::animTexture` keeps all three guarded texture-coordinate wraps
on one line. All thirty-eight retail row addresses match, preserving locals,
material access, degree conversion, arithmetic and both vertex loops. Relative
source-line spacing still differs. Native sections and all function scores remain
unchanged, including the documented `setExtendSkill` reference-name difference.
Both type-order subsequences and both retail-position type counts increase by one.

`ccEnemyG::moveEGG` keeps both zero-valued escape choices with their
guards. All forty-nine retail row addresses match, preserving the `le`, `ls`
and `dd` locals, bit fields, escape parameters, movement calls and steering
calculation. Its matched `moveEG` sibling uses the same movement APIs and action
switch structure. Relative source-line spacing still differs; native sections
and all other comparison metrics remain unchanged.

`ccEnemyD::moveEDD` sets the escape speed and calls `actEscape` on one line
in each escape-direction case. Retail starts one row at each speed load,
offsets 0x1bc and 0x1e0, and none at the calls' argument setup, 0x1c8 and
0x1ec. All thirty-six retail row addresses match.

`ccDog::move` writes its two body-hit `else if` tests on the preceding closing
braces' lines, as `ccRtownPC::move` does: retail has no rows at those tests,
offsets 0x124 and 0x154. Each of the three drift checks keeps its `posCnt`
reset on the guard's line, with no rows at 0x3cc, 0x414 or 0x45c. All
sixty-two retail row addresses match.

`ccEnemy1::action` draws its escape option with `lrnd = ccRand();` and
`optFlag0 = lrnd & 1;` on one line, as retail's single row from 0x1f4 to the
switch shows. The animation-number test is nested inside the enemy-type
test, which gives the second test its own retail row at 0x508. All
seventy-eight retail row addresses match.

`ccEntryCtrl::entryObject(ccEntryParam*, int)` keeps both circular-entry
angle wraps with their guards. All fifty-eight retail row addresses match,
preserving local declarations, matrix/vector APIs, land checks, registration
and entry dispatch. The matched overload uses the same typed entry data and
registration APIs. Relative source-line spacing still differs. Native sections
remain unchanged; the retail-position entry and full-definition counts each
increase by one, with both type-order subsequences unchanged.

`ccEntryObj::routine` keeps both player-angle wraps with their guards and
uses the existing `SetTransparencyOf` API for each paired fade-output store.
All fifty retail row addresses match, preserving the local scratchpad structure,
rotation, distance gates, command handling and fade arithmetic. The same
transparency API is used by matched character code. Relative source-line spacing
still differs. Native sections and data verification remain unchanged; four
compiler-private names are renumbered with identical symbol attributes. The
retail-position entry and full-definition counts each decrease by one; both
type-order subsequences and declaration mappings remain unchanged.

`WORLD::DrawBG` keeps its two UV scroll wraps and two background-rotation
resets with their guards. All forty-three retail row addresses match, preserving
static animation state, material/UV APIs, matrix calls and layer order. The
matched world drawing code uses the same material and UV APIs. Relative
source-line spacing still differs. Native sections remain unchanged; the
retail-position entry and full-definition counts each increase by one, with
both type-order subsequences unchanged.

`ccRtownPC::move` joins its two body-hit `else if` boundaries and keeps
the guarded chat call and counter reset on one line. All sixty-two retail row
addresses match, preserving local declarations, steering, navigation APIs,
collision recovery and chat suppression. Its matched route helpers use the
same navigation structure and APIs. Relative source-line spacing still differs.
Native sections remain unchanged; the retail-position entry and full-definition
counts each decrease by one, with both type-order subsequences and declaration
mappings unchanged.

`ccSystem::SetDisplayOffset` keeps all four X/Y clamp assignments with
their guards. All twenty-seven retail row addresses match, preserving signed
offsets, GS display bit fields and the full-height/FSAA paths shared with
`SetScreenModeMain`. Relative source-line spacing still differs; native sections
and all other comparison metrics remain unchanged.

`ccSystem::SetScreenModeMain` stores the color buffer's page count in `adrs`
before scaling it into `buffer.adrs`: retail has a row at the inlined
`ccGetFramePageNum` call (+0x1bc) and another where its switch paths join for
the multiply (+0x250). The two non-low-resolution `sceGsResetGraph` calls assign
`interMode` in their argument, as the low-resolution call does: retail has one
row for each assignment and call (+0x45c and +0x47c). All 85 retail row
addresses match.

`InitCCSys` installs its DMAC and INTC handlers on one line: retail has one
row from the inlined `ccAddDmacHandlers` (+0x108) through the inlined
`ccAddIntcHandlers` loop, with none at the second call (+0x11c) and the next at
`new ccSystem` (+0x14c). The three display-list sort buffer stores sit under
one retail row at +0x9e4, with none at +0x9fc, +0xa00 or +0xa04; they are a
file-local inline, `InitDLSortBuff` (the name is ours). All 50 retail row
addresses match.

`ccSystem::Init` resets the scratchpad cursor and initializes both pads through
two file-local inlines, `ResetSpad` and `InitPadAll` (the names are ours):
retail has one row over the three scratchpad stores (+0x4 through +0x30, none
at +0x34 or +0x3c) and one from the first pad's `Init` (+0xbc) through the
`padDeviceFlag` clear, with none at the second `Init` (+0xd8) or the clear
(+0xec). All 43 retail row addresses match.

`ccSystem::Ctrl` updates and reads both pads through a file-local inline,
`ReadPadAll` (the name is ours): retail has one row from the first inlined
`ccPadActTimer` (+0x140) through the second pad's `Read`, with none at +0x1c0,
+0x240 or +0x24c and the next at `ccRefrashDL` (+0x258). All 41 retail row
addresses match.

`cameraSet` keeps its sub-280-unit distance attenuation assignment with
its guard. All twenty-nine retail row addresses match, preserving local
vectors/matrix, shake composition, coordinate conversion and `SetSysView`.
Relative source-line spacing still differs; only line-table sections change
and all other comparison metrics remain unchanged.

`cameraSoftResetParam` keeps its three distance clamps and its pitch clamp with
their guards on one line (no rows at +0x3c, +0x64, +0x88, +0xc4). It starts the
distance fraction from the far limit, `df = 1950.0f;`, then divides the
remaining span: retail's row at +0xc8 holds only the constant load, and the
next row starts at the subtraction (+0xd8). The minimum pitch is assigned in
the final test, `if (dx < (dd = ...)) dx = dd;`, so retail's row at +0xf0 covers
the comparison (+0x104) and the clamp (+0x120). All 18 retail row addresses
match. `checkCameraDistModValue` cuddles both full-press tests as
`} else if (...) {`, so retail's rows at the `b` before each test cover the
test (+0x78, +0xe8). It writes the dead-zone shift as `if (x) a;` with
`else b;` on the next line (no rows at +0x1ac or +0x1bc) and keeps the
reversal with its guard (+0x1f4). All 27 retail row addresses match; only
line-table sections change.

`ROOTTOWN01::DrawBG` keeps both UV-scroll resets with their guards.
All thirty-two retail row addresses match, preserving static animation state,
texture locking, material APIs, crisis gating and background-layer order. The
other towns use the same UV-animation structure. Relative source-line spacing
still differs; native sections and all other comparison metrics remain unchanged.

`ROOTTOWN03::DrawBG` keeps both UV-scroll resets with their guards,
matching the recovered layout in its town 01 sibling. All thirty-two retail
row addresses match, preserving static animation state, locals, the four-clump
draw loop, material updates and crisis layers. Relative source-line spacing
still differs; native sections and all other comparison metrics remain unchanged.

`ROOTTOWN04::DrawBG` keeps both UV-scroll resets with their guards,
as in its matched town siblings. All forty-eight retail row addresses match,
preserving statics, local declarations, dummy-position lookup, material calls
and background/crisis layer order. Relative source-line spacing still differs.
Native sections remain unchanged; the retail-position entry and full-definition
counts each increase by one, with both type-order subsequences unchanged.

`ROOTTOWN02::DrawBG` keeps all three UV-scroll resets with their guards,
as in its matched town siblings. All forty-nine retail row addresses match,
preserving independent rates and static state, local declarations, `GetLightPoint`,
material updates and layer order. Relative source-line spacing still differs;
only line-table sections change and all other comparison metrics remain unchanged.

`ccEnemyC::moveECS` keeps both drift-angle wraps with their guards.
All fifty-three retail row addresses match, preserving its local, bit fields,
drift choice, movement parameters and sound cadence. Its matched `moveEC`
sibling uses the same action-switch structure and movement APIs. Relative
source-line spacing still differs. Native sections remain unchanged; the
retail-position entry and full-definition counts each increase by one, with
both type-order subsequences unchanged.

`ccBossEffMeteo2::Init` keeps both pitch-angle wraps with their guards.
All thirty-five retail row addresses match, preserving locals, callback state,
velocity/acceleration setup, matrix order and resource creation. Its matched
draw routine uses the stored pitch and yaw in the same rotation sequence.
Relative source-line spacing still differs; only line-table sections change
and all other comparison metrics remain unchanged.

`ccBoss02Slave::SetStartPosition` keeps both camera-relative angle wraps
with their guards, as in its matched tangent/rotation siblings. All fifty-seven
retail row addresses match, preserving locals, matrix APIs, slave offsets, spin
rates, scales and start counts. Relative source-line spacing still differs;
native sections and all other comparison metrics remain unchanged.

`ccEntryCtrl::deleteEnemy` keeps both guarded list-link resets on one
line. All seventeen retail row addresses match, preserving locals, head/tail
updates, count decrement and deletion. Its matched magic-circle, gimmick and NPC
cleanup siblings share the unlinking structure. Relative source-line spacing
still differs; only line-table sections change and all other comparison metrics
remain unchanged.

`ccEntryCtrl::deleteMagicCircle` uses the same guarded list-link reset
layout as its verified `deleteEnemy` sibling. All seventeen retail row addresses
match, preserving locals, head/tail updates, count decrement and deletion.
Relative source-line spacing still differs; only line-table sections change
and all other comparison metrics remain unchanged.

`ccEntryCtrl::deleteGimmick` uses the same guarded list-link reset layout
as its verified enemy and magic-circle siblings. All seventeen retail row
addresses match, preserving locals, head/tail updates, count decrement and
deletion. Relative source-line spacing still differs. Native sections remain
unchanged; the retail-position entry and full-definition counts each decrease
by one, with both type-order subsequences and declaration mappings unchanged.

`ccEntryCtrl::deleteNpc` uses the same guarded list-link reset layout
as its three verified cleanup siblings. All seventeen retail row addresses
match, preserving locals, head/tail updates, count decrement and deletion.
Relative source-line spacing still differs; only line-table sections change
and all other comparison metrics remain unchanged.

`ccBoss05::OnThinkDead` keeps both brother-flank angle wraps with their
guards. All thirty-five retail row addresses match, preserving locals, brother
commands, mirrored placement, `SetBrotherPos`/`TransPosB2W` and event-camera
setup. Relative source-line spacing still differs; native sections and all
other comparison metrics remain unchanged.

`ccBoss08::OnThinkWave` keeps both 120-degree jump-angle wraps with
their guards. All thirty retail row addresses match, preserving scoped locals,
target selection, command handling, jump timing, `BeginJump`/`_calcJumpPos` and
wave effects. Relative source-line spacing still differs; only line-table
sections change and all other comparison metrics remain unchanged.

`ccBoss05::OnThinkKerse` uses `SetTransparencyOf` for both paired
boss-local stores, as its brother fades already do. All ninety-five retail
row addresses match, preserving locals, fade state, effects and animation
timing. Relative source-line spacing still differs. Native sections and data
verification remain unchanged; eight compiler-private names are renumbered
with identical symbol attributes. Both type-order subsequences increase by
one and both retail-position type counts increase by three; declaration
mappings remain unchanged.

`kyviaGomora::FadeGomora` keeps its two terminal alpha clamps with their
guards. All twenty-nine retail row addresses match, preserving the distinct
comparisons, state transitions, fade flags and command entry. Relative
source-line spacing still differs; only line-table sections change and all
other comparison metrics remain unchanged.

`DUNGEON::DrawBG` keeps both UV-scroll wraps with their guards, as in
the verified world background code. All fifty-six retail row addresses match,
preserving static state, locals, negated comparisons, room scaling, material
selection and layer order. Relative source-line spacing still differs; only
line-table sections change and all other comparison metrics remain unchanged.

`ccPGuso::adultSetup` keeps all three guarded existence assignments
on one line. All twenty-eight retail row addresses match, preserving the local,
adult-type selection, base parameters, resource creation, animation/note APIs
and save updates. Relative source-line spacing still differs; only line-table
sections change and all other comparison metrics remain unchanged.

`ccMenuCtrl::ChatMenu2` keeps both page-clamp assignments with their
guards. All eighty retail row addresses match, preserving scoped locals,
party/skill APIs, input handling, skill validation and the message state machine.
Relative source-line spacing still differs. Native sections remain unchanged;
both type-order subsequences decrease by three while both retail-position type
counts increase by one. Declaration mappings remain unchanged.

`ccMenuCtrl::GateoutMenu` joins its cancel `else if` boundary and keeps
the negative-town clamp with its guard, consistent with the matched logout
dialog. All forty-three retail row addresses match, preserving locals, battle
rejection, confirmation/fade APIs and area change. Relative source-line spacing
still differs. Native sections remain unchanged; both type-order subsequences
increase by two while both retail-position type counts decrease by one.
Declaration mappings remain unchanged.

`ccMenuCtrl::TimeIdolMenu` keeps its displayed-hour and previous-rank
clamps with their guards. All seventy-six retail row addresses match, preserving
locals, formatted time strings, ranking/save APIs, prizes and dialog state.
Relative source-line spacing still differs. Native sections remain unchanged;
both retail-position type counts decrease by two, with both type-order
subsequences and declaration mappings unchanged.

`ccBossCam::SetTransfer` keeps both guarded range assignments on one
line. All forty-five retail row addresses match, preserving locals, float/integer
conversions, comparisons, transfer state and reset flags consumed by `CamMain`.
Relative source-line spacing still differs; only line-table sections change
and all other comparison metrics remain unchanged.

`ccBossCam::Pad_Control` computes the lock flag in two statements, the masked
`ExLock` bits first and the `^ 1` inversion second, because retail starts a row at the
`xori` (+0x3c). Its short guards keep their actions on the guard line: the direction
tests, the distance clamps, the reset-button `if`/`else if`, the four
`CameraType` rotation pairs (`if` with its action, `else` with its action on the next
line) and both rotation clamps. Retail has no rows at those actions or closing braces
(for example +0xd0 and +0xd4 in the first direction test). All 69 retail row addresses
match.

`ccBossCam::CheckMoveCamera` assigns `cou` from `count` before masking `FLG` with
`count`. Retail records `cou` and starts rows at the `count` load (+0x4) and at the
`and` (+0x8), so the load belongs to the `cou` assignment. All five retail row addresses
match.

`ccBossCam::CamZRotDeg2Dad` tests `InitLock` and the rotation limit in nested `if`s,
because retail starts a row at each test (+0x58 and +0x64). Both sign choices are an
`if` with its action followed by an `else` with its action, with no rows at the
then-branch store or the jump over the `else` (+0x84 and +0x8c in the first). The
`count > 20` doubling and the `deg += dv >> 2` step keep their actions on the guard line,
and the `else` branch puts `deg = memDircZ; InitLock = 0;` on one line, as retail's
single row at +0x160 shows (none at +0x168). All 25 retail row addresses match.

`ccMessage::Open(ccMsgData*, char*, int, int)` uses the existing
`SetDispPos` inline for its two coordinate stores, as the matched display
routines do. All eighteen retail row addresses match; relative source-line
spacing still differs. Native sections and symbol entries remain unchanged;
two private constant names are renumbered. Both retail-position type counts
decrease by two, with type-order subsequences and declaration mappings unchanged.

`ccMessage::Change(ccMsgData*, char*, int, int)` likewise restores
`SetDispPos` for the coordinate pair, preserving window-state checks, fade
values and voice requests. All eighteen retail row addresses match; relative
source-line spacing still differs. Native sections and symbol entries remain
unchanged, with two private constant names renumbered. Both type-order
subsequences and both retail-position type counts increase by one; declaration
mappings remain unchanged.

The `ccMessage::Open` and `Change` overloads taking `ccEvMsgData*`
also use `SetDispPos`, preserving the missing-message fallback, voice requests
and window-state handling. Each reproduces all nineteen retail row addresses;
relative source-line spacing still differs. Only debug sections change. Both
type-order subsequences decrease by one and both retail-position counts increase
by two; declaration mappings remain unchanged.

`ccMessage::OpenInfo` and `ChangeInfo` restore `SetDispPos` with the
same position as `DispInfo`. Their four-entry message arrays, voice requests
and window-state handling are unchanged. Each reproduces all twenty-one retail
row addresses; relative source-line spacing still differs. Only debug sections
change and all other comparison metrics remain unchanged.

`ccChatMsg::OpenChat` writes its free-slot search as a brace-less `for` around
the slot `if`: retail's row at +0xf4 covers the `if`'s fall-through, the
increment and the loop test, with no row of its own at +0xf8. The speaker
search above keeps its braces. All seventeen retail row addresses match,
preserving the speaker reset, the first free slot's text, timer, width and
speaker, and the unconditional -1 result. Relative source-line spacing still
differs; only line-table sections change.

`ccMessage::Check` writes its two wait-counter clamps, the close-counter
clamp and the group message increment as one-line guards; the selection-wrap
guards keep their braces, since retail has rows at both `select = 1` (+0x3a4)
and `select = 0` (+0x3e8). The input branch closes with a cuddled
`} else if (strLine >= 4)`: retail's row at +0x2ec covers the brace and the
line test, and its next row, at +0x304, is the switch. All seventy-two retail
row addresses match. Relative source-line spacing still differs; only
line-table sections change.

`ccPucciguso::Main` uses `SetTransparencyOf` in both visibility branches
and keeps its positive collision-distance adjustment with its guard. All
seventy-three retail row addresses match, preserving vectors, collision APIs,
player synchronization, camera updates and animation order. Relative source-line
spacing still differs. Native sections and symbol entries remain unchanged;
four private constant names are renumbered and data verification passes. Both
retail-position type counts decrease by one, with type-order subsequences
and declaration mappings unchanged.

`ccBoss07::OnThinkEscape` uses unbraced angle-selection branches and
keeps each angle-correction action with its guard. The ineffective upper
correction to `d`, rather than `md`, remains as in retail. All thirty-two
retail row addresses match; relative source-line spacing still differs. Only
line-table sections change and all other comparison metrics remain unchanged.

`ccBoss05::OnThinkEscape` follows its matched Boss07 sibling: `d`
holds the absolute target/center difference before the angle-selection test,
with unbraced selection branches and short correction guards. The original
upper correction still writes `d`, not `md`. All thirty-three retail row
addresses match; relative source-line spacing still differs. Native sections
and symbol entries remain unchanged; eight private constant names are renumbered
and data verification passes. Both type-order subsequences decrease by one,
with retail-position counts and declaration mappings unchanged.

`SaveData_control::TimeAlphaCurDraw` keeps each result-flag alpha
assignment with its guard. The three checks remain independent, preserving
frame-rate timing, mode-dependent alpha selection and sprite APIs. All twenty-nine
retail row addresses match; relative source-line spacing still differs. Only
debug sections change. Both retail-position type counts increase by one,
with type-order subsequences and declaration mappings unchanged.

`SaveData_control::SlotSelect` keeps both slot-wrap assignments with
their guards. The independent checks, key-repeat inline, confirmation/cancellation
handling and save-system APIs are preserved. All twenty-eight retail row addresses
match; relative source-line spacing still differs. Only debug sections change.
Both retail-position type counts decrease by one, with type-order subsequences
and declaration mappings unchanged.

`ccEnemy::actEscape` keeps both random-direction sign flips with their
guards and joins the middle crisis-rate branch to the preceding brace. All
thirty retail row addresses match, preserving random choice, crisis-speed
calculations, damping and the `actSlide` inline. Relative source-line spacing
still differs. Only line-table sections change and all other comparison
metrics remain unchanged.

`ccBossAfterImageEx::Draw` keeps its two color-alpha clamps with their
guards and uses an unbraced per-axis scale check inside the loop. All fifty-seven
retail row addresses match, preserving fade arithmetic, vectors, fog/shadow
state, animation and callback order. Relative source-line spacing still differs.
Only debug sections change; both type-order subsequences and both retail-position
type counts increase by one, with declaration mappings unchanged.

`FIELD::MakeField` uses unbraced inner loops for the two single-action
height-generation paths, with each body on a separate line. All twenty-four
retail row addresses match, preserving random height generation, `SetHeight`
and the repeated check-array stores. Relative source-line spacing still differs.
Only debug sections change and all other comparison metrics remain unchanged.

`ccNaviSearchNearLandmarkN` shifts entries with ordinary `list`
assignment instead of separate `num` and `dist` stores. MWCC emits the same
byte and float accesses. The shift loop sits on one line: retail has no row at
its body (+0x140). All twenty-five retail row addresses match.
`ccNavi::ccNavi` clears its route in a one-line loop and keeps the dungeon-map
call with its area guard, with no rows at the store (+0x40), the loop end
(+0x48) or the call (+0x7c). All 14 retail row addresses match.
`ccNavi::CheckDistMainLine` cuddles `} else if (b == gjct) {` after the first
junction match: retail's row at +0x84 covers the join and the second test
(+0x88), which has no row of its own. All 26 retail row addresses match; only
line-table sections change.

`SaveData_control::DiaWindow` keeps both dialog-wrap assignments and
the final alpha clamp with their guards. All thirty-five retail row addresses
match, preserving key repeat, text, positioning and rendering APIs. Relative
source-line spacing still differs. Only debug sections change. Both type-order
subsequences decrease by one, with retail-position type counts and declaration
mappings unchanged.

`ccMenuCtrl::NorainuMenu` keeps its random-talk clamp with its guard
and joins the confirmation branch to the preceding brace. All forty-four
retail row addresses match, preserving target validation, messages, menu
transitions and pause/resume APIs. Relative source-line spacing still differs.
Only debug sections change and all other comparison metrics remain unchanged.

`BOOK::PadControl01`, `PadControl02`, `PadControl06` and `PadControl07`
join their second input branch to the preceding brace and keep the short
wait-countdown action with its `else` branch. Each reproduces all sixteen
retail row addresses, preserving selection limits, message gating, key delays
and sounds. Relative source-line spacing still differs. Only debug sections
change. Both type-order subsequences decrease by two, with retail-position
counts and declaration mappings unchanged.

`BOOK::PadControl03`, `PadControl04` and `PadControl05` use the same
short countdown branch as their matched siblings. They reproduce all forty-nine,
fifty-three and forty-two retail row addresses respectively, preserving character/
enemy filtering, scrolling, subwindow state and input handling. All seven
selection handlers now reproduce 208 retail row addresses. Relative source-line
spacing still differs. Only debug sections change. Both type-order subsequences
increase by one and both retail-position counts decrease by one; declaration
mappings remain unchanged.

`itoa` and `itoa_ns` write each digit's already-printing increment as a one-line
`if (flag == 1) i++;` before its `else if`: retail's rows at +0x9c and +0x120 in
`itoa`, and at +0x88 and +0xf8 in `itoa_ns`, cover the test, the increment and
the branch past the `else`. `BOOK::CheckBookLimit` folds the volume load into
its zero guard, `if (!(vol = volumeNum)) vol = 1;`: retail's row at +0x4 covers
the load, the test and the default, then +0x18. `BOOK::Draw` clears
`checkValue` with a one-line `for`, whose single row at +0x10 covers the
store, increment and test. The `BOOK` constructor sets up each book's scroll
counts with `InitScroll`, defined before the constructor, so each case has a
single row for all five stores (+0x330, +0x35c and +0x388). All 28, 19, 31, 71 and 45 retail row addresses match, and the
DWARF locals are unchanged. Relative source-line spacing still differs; only
line-table sections change.

`ccMenuWindow::DispScrollBar` keeps its negative-length clamp with its
guard. All forty retail row addresses match when the middle-thumb position
update uses `dx = x; dy = y = 20.0f + y;` on one line, following the direct
paired stores in the matched divider drawing routines. Separate position-update
statements add two rows. Using `SetPos`, either after advancing `y` or with
the assignment inside its argument, changes register allocation. Only line-table
sections change; native code, data, relocations, debug attributes, and all other
aggregate comparison metrics remain unchanged. Relative source-line spacing
still differs.
`ccMenuWindow::DispSelectCursol` writes its fade-in step floor, fade-out step
floor and blink-alpha cap as one-line guards, like `DispScrollBar`'s clamp:
retail's rows at +0x248, +0x2b0 and +0x5e0 each cover the test and the store.
All one hundred retail row addresses match. Relative source-line spacing still
differs; only line-table sections change.

`ccBoss01::OnThinkWander` uses an unbraced single-action target
fallback and keeps both angle corrections with their guards. All twenty-one
retail row addresses match, preserving target selection, movement speed,
pattern transitions and the original comparisons, including the lower test
against positive pi. Relative source-line spacing still differs. Only debug
sections change and all other comparison metrics remain unchanged.

`SaveData_control::ListMove` keeps its repeat-state reset and both
list-wrap assignments with their guards. The chained zero assignment retains
the `pushflg`-then-`pushcnt` store order. All fifteen retail row addresses match,
preserving key repeat, list navigation, sounds and page flags. Relative source-line
spacing still differs. Only line-table sections change and all other comparison
metrics remain unchanged.

`CLOUD::Move` keeps its pattern wrap, rotation wrap and negative-height
clamp with their guards, and stores the terrain height with
`pos[2] = l = worldman->GetHeight(...)`: retail's row at +0x200 covers the
`pos[2]` store at +0x214. All thirty-one retail row addresses match.
`CLOUD::SetPos` draws each starting rotation into `p` and then assigns it, as it
does for the coordinates: retail's rows at +0x12c, +0x1dc, +0x27c and +0x3d8
start at the integer-to-float move after each `fieldrand(360)` call. All 60
retail row addresses match.

`SNOW::SNOW` picks its snowflake effects with unbraced two-line `if`/`else if`
arms: retail has a row at each arm and each `else if` test but none at the `b`
before the next test (+0x1b0, +0x21c, +0x288, +0x344, +0x3b0, +0x41c). Its
spark-or-fire choice is `if (x) a;` with `else b;` on the next line, with no rows
at the first arm (+0x5a4) or the `b` (+0x5ec). All 51 retail row addresses match.
`SNOW::Move` keeps its two screen-transform calls with their `type != 3` guards
and writes both effect-position choices as `if (x) a;` with `else b;` on the next
line (no rows at +0x40, +0x1a4, +0x1b8, +0x3f0, +0x410, +0x424). All 47 retail
row addresses match. `SNOW::Draw` cuddles `} else SetTransp(eff, 1.0f);`:
retail's row at +0x5c covers the `b` and the `else` store (+0x64), which has no
row of its own. All eight retail row addresses match.
`LEAF::Draw` writes its roll-speed flip as `if (x) a;` with `else b;` on the next
line (no rows at +0xd8 or +0xe4) and fills its draw parameters through a
file-local `SetStaticDrawParam`, the same helper `sobj.cpp` uses (the name is
ours): retail's row at +0xf8 covers all eight parameter stores, through +0x130.
All 18 retail row addresses match; only line-table sections change.

`FIELD::CheckAreaHeight` declares its two initial bounds together, in
the original order, and keeps each bound update with its comparison. All twelve
retail row addresses match, preserving the nested loops, vertex sampling and
64-unit height threshold. Relative source-line spacing still differs. Only
line-table sections change and all other comparison metrics remain unchanged.

The `ccDrawEnv` constructor retains the retail row offsets `0`, `20`,
`28` and `48`, with an extra initialization row at `12`. Chaining its light-group
reset as `lightGrp.end = lightGrp.begin = 0` preserves every native section
and the begin-then-end store order, but retains that extra row. The separate
stores remain; ordinary assignment chaining does not account for this
constructor boundary.
An inline `ccLightGrp` constructor would put both stores under the opening row,
as retail shows here and in `ccAnm::ccAnm`, but it reorders the type graphs of
eight units that include `libcc3d.h`, so the header keeps none.

`ccDrawEnv::Reset` writes its shadow setup on one line,
`sceVu0CopyVector(shadowVector, lightVector); shadowLength = 1000.0f; shadowAlpha =
0x80;`: retail's last body row starts at the copy's argument setup (+0xa0, again at
+0xa8 after the `localLightGrp` store at +0xa4) and covers the length and alpha
stores through +0xc4, with the closing row at +0xc8. All 17 retail row addresses
match.

`ccDrawEnv::SetLightMatrix` clears the color matrix with one asm line holding all
four `sq zero` stores, one row at +0x60. It sets the three `ptbl` values on one
line, one row at +0x7c over the interleaved stores through +0x90. Both light walks
are `for` loops: the `GetNext` advance and the loop test share the closing brace's
row (+0x190 and +0x290), with no row at the test (+0x198 and +0x298). All 28 retail
row addresses match.

`ccBossEffIceMissile::~ccBossEffIceMissile` keeps its four resource
deletes with their null guards on consecutive lines, as the matched `ccSpcChar`
destructor does. All seven retail row addresses and relative source lines match,
preserving clump/animation destruction order, base destruction and conditional
deallocation. Native sections remain unchanged. Both type-order subsequences
decrease by one, with retail-position counts and declaration mappings unchanged.

`ccBossEffCinemaFade::~ccBossEffCinemaFade` uses its existing `Clear`
API, already used by the constructor, and keeps the layer/fade-array deletion
guards on one source line. All six retail row addresses match; a separate
fade-array guard adds a row at `+0x44`. Removing that explicit guard changes
native code and function attributes, so retain both tests. Cleanup order,
reset stores, base destruction and deallocation remain unchanged. All 214
compiler-only functions remain exact; only debug sections change. Type-entry
and full-definition subsequences each increase by one, while their
exact-position counts each decrease by one. Variable-owned type order and
declaration mappings remain unchanged. Relative source-line spacing still
differs.

`ccBossEffBrightMagicSquare::~ccBossEffBrightMagicSquare` advances
`foton` at the end of the loop body and leaves `i++` as the loop increment,
as the matched afterimage loop does. Its array delete shares the size guard
and the scalar-delete alternative is unbraced. All twelve retail row addresses
match, preserving pointer/index order, per-effect cleanup, the allocation-form
choice and base destruction. Relative source-line spacing still differs.
Native sections remain unchanged. The full-definition type-order subsequence
decreases by one, with other type metrics and declaration mappings unchanged.

`ccEntryObj::~ccEntryObj` keeps each resource delete with its null
guard. All ten retail row addresses match, preserving the destruction callback,
secondary-resource gate, animation/clump order and hit-member/base destruction.
Relative source-line spacing still differs. Native sections remain unchanged.
Both retail-position type counts increase by one, with type-order subsequences
and declaration mappings unchanged.

`ccFireSummonElement::~ccFireSummonElement` leaves its per-element virtual-delete
loop unbraced, following the matched `ccFallElement` destructor. Its scalar
table delete shares the size guard, and the array-delete alternative is
unbraced. All seven retail row addresses match, preserving element order,
allocation-form selection, base destruction and final deallocation. Relative
source-line spacing still differs. Native sections remain unchanged. The
type-entry order subsequence increases by two; the type-entry and full-definition
retail-position counts decrease by two and one respectively. Other type metrics
and declaration mappings remain unchanged.

`ccLattice::NextVertex` keeps the full-ring flag and both signed-short wrap
updates with their guards, following the matched message-history circular-index
updates. Its recorded local `n` captures `++iNum` inside the saturation test,
and the flag store shares that guard. All nine retail row addresses match,
preserving head/tail update order, signed narrowing, vertex count and the
initialization threshold. Relative source-line spacing still differs. Only
the raw object's `.line` section changes; all other top-level debug comparison
metrics remain unchanged.

`WORLD::SetRainEffect` leaves each weather-selected effect allocation in an
unbraced multiline branch. All 31 retail row addresses match, preserving
the four switch cases, weather queries, resource names, constructor sequence
and per-drop initialization. Relative source-line spacing still differs.
Native sections remain unchanged. Both type-order subsequences increase by
one, while both retail-position type counts decrease by two; other type
metrics and declaration mappings remain unchanged.

`ccLattice::Disp` keeps both horizontal-index wraps and the signed-short
tail wrap with their guards, following the matched `NextVertex` and message
history updates. Its traversal increment belongs inside the second wrap
test. The first-use packet allocation goes through a file-local inline,
`AllocPacket` (the name is ours), under its `packetTop` guard on one line:
retail's row at +0x30 covers the test and the four stores (+0x3c, +0x40,
+0x44, +0x60), which have no rows of their own. All 36 retail row addresses
match.

`ccLattice::SendPacket` tests `iFlag` before a nested `num >= 2` gate,
as typed m2c and retail's separate row at the second test show. All 32
retail row addresses match, preserving packet contents, sort submission,
layer restoration and the unconditional counter/flag reset. Relative source-
line spacing still differs. Only the raw object's `.line` section changes;
all other top-level debug comparison metrics remain unchanged.

`getAttributeStr` keeps each index clamp with its guard and selects the
second attribute-string table with a short guarded assignment, leaving the
first-table alternative unbraced. All six retail row addresses match,
preserving the recorded `i` and `result`, both table lookups and the original
index ranges. Relative source-line spacing still differs. Native sections
remain unchanged; type metrics and declaration mappings remain unchanged.

`WORLD_MAN::SetStartPos` keeps the event-position copy with its flag guard
and the outer field-position fallback with its preceding branch boundary.
The inner alternative remains an unbraced multiline copy, as in matched
weather-selection branches. All eight retail row addresses match, preserving
the manager flag dispatch, game-field check, event-area test and all three
vector-copy paths. Relative source-line spacing still differs. Native
sections remain unchanged; type metrics and declaration mappings remain
unchanged.

`ccThEffectDelete` keeps the effect-element manager delete with its null
guard, following the matched resource-delete guards. All five retail row
addresses remain in order, with one extra singleton-reset row instead of
two extras. Controller deletion, conditional manager destruction and the
unconditional singleton reset are preserved. No existing cleanup API was
found to explain retail's shared deletion/reset row. Native sections remain
unchanged. Compared with the integrated main report, both type-order
subsequences decrease by two and the full-definition retail-position count
increases by one; declaration mappings remain unchanged.

`ccSaveData::GetPlItemSlot` and `GetPlItemNum` advance `il` at the end of
the scan body and leave `i++` as the loop increment, following the matched
bright-magic-square pointer/index loop. Retail starts separate rows at the
pointer advance (+0x38) and index advance (+0x3c). All ten retail row addresses
match in each function, preserving entry order, signed item fields, first-match
exit and default return. Relative source-line spacing still differs. Native
sections remain unchanged. Both type-order subsequences increase by one and
both retail-position type counts decrease by one; other type metrics and
declaration mappings remain unchanged.

`ccSaveData::GetItemSlot` and `GetItemNum` use the same body-end `il++`
and loop-increment `i++` as their matched player-inventory siblings. Retail
starts separate rows at +0x48/+0x4c in the slot scan and +0x70/+0x74 in the
quantity scan. All ten and fifteen retail row addresses match respectively,
preserving the 40-entry scan, first-match exit, defaults and important-item
direct lookup. Relative source-line spacing still differs. Native sections
remain unchanged; all other top-level debug metrics remain unchanged.

`ccSaveData::DelItem` and `DelPlItem` advance `il` at the end of the loop
body, leaving `i++` in the header as their matched lookup siblings do. The
important-item path in `DelItem` loads its count into `n0` before a separate
`n0 -= n`; retail starts rows at the load (+0x14) and subtraction (+0x20).
All 22 and 14 retail row addresses match respectively, preserving the lower
clamp, signed quantity comparisons, partial subtraction, full slot clearing
and first-match exit. Relative source-line spacing still differs. Native
sections remain unchanged. Both type-order subsequences decrease by two and
both retail-position type counts decrease by one; other type metrics and
declaration mappings remain unchanged.

`ccSaveData::CheckEventEntry` and `ClearEventEntry` test the nonzero field,
field bound and mask-word bound in three nested guards, following the matched
packet-eligibility checks. Retail starts a row at each test. All ten and seven
retail row addresses match respectively, preserving `GetField`, signed
division/remainder, mask normalization and the clear operation. Relative
source-line spacing still differs. Native sections and symbol entries remain
unchanged; eight private constants are renumbered, and data verification
passes. Both type-order subsequences increase by one; other type metrics and
declaration mappings remain unchanged.

`ccSaveData::InitTradeItem` advances `tl` and then `il` at the end of each
copy-loop body, leaving `j++` in the header as its matched inventory scans
do. Retail gives the source pointer, destination pointer and index separate
rows. All 29 retail row addresses match, preserving record copies, table
order, local scopes and the final loop's repeated list-zero category test.
Relative source-line spacing still differs. Native sections remain unchanged.
Both type-order subsequences decrease by one; other type metrics and
declaration mappings remain unchanged.

`ccSaveData::AddLvErosion` reuses `n` for the table result, scales `f` in a
separate statement and then narrows it for the signed-short erosion update.
Retail starts rows at the table lookup (+0x68), float scaling (+0x78) and
conversion (+0x80). Both index clamps and the erosion cap share their guards
with their stores, following matched clamp helpers. All ten retail row
addresses, columns and relative source lines match. Keep the existing explicit
`int` index cast: without it MWCC folds the five-element offset into the load
and removes an instruction. Table values, clamp boundaries and conversion
order are preserved; native sections remain unchanged. Both type-order
subsequences increase by one; other type metrics and declaration mappings
remain unchanged.

`ccSaveData::ConvGame` copies the common `ccCharBaseParam` through
`d->base = s->base`, following its adjacent element/equipment aggregate
copies. Retail gives all ten base members one row. Its inventory and skill
clears advance `il` and `sl` at the ends of their loop bodies, leaving `j++`
in the headers as matched scan siblings do. All 32 retail row addresses
match, preserving member-copy order, party-member gating, cleared entries,
load/trade initialization and the final flag. Relative source-line spacing
still differs. Native sections and symbol entries remain unchanged; fifteen
private constants are renumbered, and data verification passes. The
variable-owned retail-position type count increases by one; other type
metrics and declaration mappings remain unchanged.

`ccSaveData::NewGame` copies the common base through `d->base = s->base`,
as the matched `ConvGame` does. Retail gives all ten members one row. All
54 retail row addresses match, preserving parameter order, bounded name
copies and null fallbacks, parody-level selection and the play-time, word,
trade, camera, vibration, display and sound setup. Relative source-line
spacing still differs. Native sections and symbol entries remain unchanged;
fifteen private constants are renumbered, and data verification passes. Both
type-order subsequences increase by one and both retail-position counts
increase by two; the variable-owned retail-position count decreases by one.
Other type metrics and declaration mappings remain unchanged.

`ccSaveData::AddPlItem` advances `il0` at the copy-loop body's end and
leaves `i++` in the header, following matched inventory scans. Its fallback
slot `else if` shares the preceding brace's line, the sort candidate tests
category before a nested ID bound, and successful insertion is inside
`if (ix >= 0)` with `break` in the alternative. That closing block supplies
retail's row at +0x1cc before the outer index increment. All 50 retail row
addresses match, preserving copied records, slot choice, the signed-byte
quantity cap, category/ID ordering and insertion behavior. Relative source-
line spacing still differs. Native sections and symbol entries remain
unchanged; nine private constants are renumbered, and data verification
passes. All other top-level debug comparison metrics remain unchanged.

`ccSaveData::AddItem` follows matched `AddPlItem`: the copy loop advances
`il0` in its body, the fallback-slot `else if` shares the preceding brace's
line, category and ID tests are nested, and successful insertion is inside
`if (ix >= 0)` with `break` in the alternative. Its recorded `in` loads the
slot quantity before a separate `in += n`, giving retail's rows at +0x104
and +0x108. All 58 retail row addresses match, preserving important-item
handling, quantity caps, slot choice and sorted reinsertion. Relative source-
line spacing still differs. Native sections and symbol entries remain
unchanged; nine private constants are renumbered, and data verification
passes. All other top-level debug comparison metrics remain unchanged.

`ccSaveData::InitSpcParam` advances `il1` and each `il` at the ends of
their default-item loop bodies, leaving `j++` and `i++` in the headers as
matched inventory scans do. Retail starts separate pointer/index rows at
+0x150/+0x154, +0x240/+0x244 and +0x284/+0x288. All 62 retail row addresses
match, preserving new-game/party gating, equipment order, item additions
and parody-level setup. Relative source-line spacing still differs. Native
sections remain unchanged; all other top-level debug comparison metrics
remain unchanged.

`ccChangeEquipment` leaves the outer skill-removal loop unbraced around
its single `if`, following the matched free-slot search. Retail's row at
+0x19c covers the conditional fall-through and outer index increment, with
no separate row at +0x1a0. All 58 retail row addresses match, preserving
removal order, equipment dispatch, replacement skills and set bonuses.
Relative source-line spacing still differs. Only the raw object's `.line`
section changes; all other top-level debug metrics remain unchanged.

`ccGetItemEditCode` advances its item and equipment pointers at the ends
of their scan bodies, leaving `i++` in each header as matched inventory
lookups do. Retail gives those pointer/index advances separate rows at
+0x310/+0x314 and +0x358/+0x35c. Its equipment fallback `else if` shares the
preceding brace's line, removing the extra row at +0x32c. All 97 retail row
addresses match, preserving category dispatch, table limits, first-match
indices, fallback behavior and code packing. Relative source-line spacing
still differs. Only the raw object's `.line` section changes; all other
top-level debug metrics remain unchanged.

`ccSaveData::SetTradeItemTown` advances `tl` then `il` at both copy-loop
body ends, following matched `InitTradeItem`, and advances `ilt` at the end
of the duplicate scan. The loop headers retain only their index increments.
Its random equipment-index clamp joins `} else if` on one line, as matched
clamp branches do. All 112 retail row addresses match, preserving record
order, enabled-entry tests, random calls, category/table selection, index
bounds, duplicate detection and the final slot writes. Relative source-line
spacing still differs. Native sections remain unchanged; all other
top-level debug comparison metrics remain unchanged.

`ccSaveData::SetSpcItemTown` advances the count/restock pointers in their
loop bodies, following matched inventory scans. The sale counter is initialized
before a `while` and incremented at its body's end, reproducing separate
retail initialization, increment and test rows. Protected-item exclusions are
explicit skip guards, with the character-one exception nested separately;
the third exclusion retains its closing-brace row at +0x1ac. The positive
`vpn` guard contains the sale, and both gold clamps share their guards
with their stores. All 58 retail row addresses match, preserving membership
gating, protected items, minimum-price tie handling, sale/restock order and
pricing. Relative source-line spacing still differs. Native sections and
symbol entries remain unchanged; fifteen private constants are renumbered,
and data verification passes. All other top-level debug metrics remain
unchanged.

`ccSaveData::Init` advances the player-item, ordinary-item and skill
pointers at their loop-body ends, leaving index increments in the headers
as matched inventory/reset siblings do. Its growth-type reset is one chain,
`g->type[0] = g->type[1] = g->type[2] = 0`, preserving retail's right-to-left
store order under one row. All 198 retail row addresses match, preserving
all reset values, optional sound/display settings, loops and the documented
32-entry `protectArea` clear. Relative source-line spacing still differs.
Native sections remain unchanged; all other top-level debug metrics remain
unchanged.

`ccSound::initBeforeLoad` clears its two local fade flags through
`fade[0].fadeSw = fade[1].fadeSw = 0`, following matched reset chains.
The right-hand assignment preserves retail's fade-one then fade-zero store
order under its first row, with no separate row at +0x4. All nine retail
row addresses match, preserving the later separate `ccSnd` writes and all
other flag resets. Relative source-line spacing still differs. Only the
raw object's `.line` section changes; all other top-level debug metrics
remain unchanged.

`ccSound::ccFade` and `ccSceneFade` keep their stop calls and volume
clamps with their guards, following matched clamp helpers. The second-sequence
gate in `ccFade` and third-sequence gate in `ccSceneFade` test `sqNum` before
a nested fade-enabled test, matching retail's separate rows. All 32 and 44
retail row addresses match respectively, preserving the nonnegative versus
strictly positive rate tests, end volumes, per-sequence timing, alternating
volume updates in `ccFade`, and countdowns. Relative source-line spacing
still differs. Native sections and symbol entries remain unchanged; six
private constants are renumbered, and data verification passes. All other
top-level debug metrics remain unchanged.

`ccSound::bgmChange` tests readiness, battle-field availability, sequence
count and ride state in nested gates, giving each its retail row. The two
change-flag tests each contain their battle-state test; the first successful
transition returns after its crossfade, as its native branch to the shared
exit shows, before the separate return-to-field check. All 24 retail row
addresses match, preserving command order, status writes, play-type gates
and both fade directions. Relative source-line spacing still differs. Native
sections and symbol entries remain unchanged; two private constants are
renumbered, and data verification passes. All other top-level debug metrics
remain unchanged.

`ccSound::ccSound` clears its three fade flags in one chain, following
matched `initBeforeLoad`, and sets both voice-command sentinels through
`voiceCmdBuf[0] = voiceCmdBuf[1] = -1`. The right-hand assignments preserve
retail's fade-two/one/zero and voice-one/zero store order under one row each.
All 47 retail row addresses match, preserving all defaults, loops and flag
initialization. Relative source-line spacing still differs. Native sections
remain unchanged; all other top-level debug metrics remain unchanged.

`ccSndCmd` keeps its load-in-progress rejection and both receive-size
assignments with their guards, following matched short return/clamp guards.
Retail has single rows at +0x18, +0xb8 and +0xc8, with none at their actions
(+0x28, +0xc4 and +0xd4). All 29 retail row addresses match, preserving
the separate busy-RPC rejection, command mode list, receive sizes, buffer
selection, SIF arguments, wrapped wait counter and return value. Relative
source-line spacing still differs. Only the raw object's `.line` section
changes; all other top-level debug metrics remain unchanged.

`ccTransToIOP` increments its timeout counter separately from the limit
test, following the separate counter update in `ccSndCmd`, and keeps its
zero-DMA-ID error return with its guard. Retail has distinct rows at +0x6c
and +0x70 for the increment and test, and no separate return row at +0x90.
All 17 retail row addresses match, preserving the DMA descriptor, polling,
timeout flag and return values. Relative source-line spacing still differs.
Only raw `.line` sections change; all other top-level debug metrics remain
unchanged.

`sewordCmd2` polls in a `do` loop, with `sceSifCheckStatRpc` assigned to
`sifCheck` in the body and the nonzero test at the tail. This follows the
call-then-condition layout in `ccSndSQLoad` and the RPC initialization loops.
Retail records the call at +0x60 and the condition at +0x70; assigning in an
empty `while` condition omitted the latter row. All 11 retail row addresses
match, preserving the busy guard, RPC arguments, polling and return value.
Relative source-line spacing still differs. Only raw `.line` sections change;
all other top-level debug metrics remain unchanged.

`rpcInit`, `rpcInit2` and `rpcInit3` write the bind-failure hang and the
settle delay as one-line empty loops, `while (1) { }` and `while (i--) { }`.
Retail has one row for each delay loop from its counter test through the back
branch (+0x44 in `rpcInit` and `rpcInit2`, +0x44 and +0xac in `rpcInit3`) and
one row over the second hang's `nop` and branch in `rpcInit3` (+0x9c). All 10,
10 and 16 retail row addresses match.

`ccSoundRpc` waits for the sound manager's standby flag in a one-line `while`
loop: retail has one row from the jump to the test (+0x30) through the
`Breath` call and the test itself, with the next at `cmdOld` (+0x58). All 43
retail row addresses match.

`ccSndSQLoad` cuddles the town-type `} else if`: retail has a row at the
branch over it (+0x244) and none at the second `GetTownType` test (+0x24c).
Both four-entry `free` clears are one-line `for` loops, with one row each from
the initializer through the bottom test (+0x26c and +0x34c, none at +0x278,
+0x288, +0x358 or +0x368). The two fade-switch clears share one line (row at
+0x548, none at +0x550). The port-volume loop skips the muted port with
`continue` and stores the table volume after the guard, without an `else`:
retail has a row at the guard's jump (+0x9a8), one at the table store (+0x9b0)
and a single row from the jump target through the increment and bottom test
(+0x9d4, none at +0x9d8). All 173 retail row addresses match.

`ccSoundRpc` nests its skill-voice area test inside the game-start gate,
following the nested gates in matched `ccSound::bgmChange`, and leaves its
single-call standby loop unbraced. The area test regains retail's +0x168 row;
the loop loses its extra closing row at +0x48. All 43 retail row addresses
remain, with one extra at the standby `Breath` call (+0x38), instead of two
extras and one missing row. Keep the loop body on its own line under the
repository style rule. Native sections and symbol entries remain unchanged;
three private constants are renumbered, and data verification passes. All
other top-level debug metrics remain unchanged.

`ccInitRecoveryReq` and `ccInitFlyFont` assign their array pointers before
the `for` headers. Retail records pointer setup at +0x00 and the separate
index initialization at +0x08; combining both in the header omitted the
latter row. Both six-row tables now match every row address, column and
relative source-line spacing, preserving the 16-entry loops and their
interleaved index/pointer increments. Only raw `.line` sections change; all
other top-level debug metrics remain unchanged.

`ccEntryRecoveryReq`, `ccCtrlRecoveryReq` and `ccEntryFlyFontNum` use the
same separate array-pointer setup as their matched initialization siblings.
Their missing index-initialization rows (+0x08, +0x18 and +0x34) return
without changing native sections. All 10, 15 and 21 retail row addresses
match; the entry-recovery table also matches columns and relative source
lines. The other two retain different source-line spacing. Only raw debug
sections change. Type-entry and full-definition relative-order LCS each gain
one entry; all other top-level debug metrics remain unchanged.

`ccCheckTarget` traverses the player, enemy and object command lists with
separate pointer setup, `while` tests and body-end link advancement. Retail
records both each setup/test boundary and each advance/loop-end boundary;
combining them into `for` headers omitted six rows. Its null rejection uses
a short guard, removing an extra return row at +0x08. All 23 retail rows
now match addresses, columns and relative source-line spacing, preserving
list order and early returns. Native sections and symbol entries remain
unchanged; three private constants are renumbered, and data verification
passes. All other top-level debug metrics remain unchanged.

`ccCheckTargetTypeId` follows matched `ccCheckTarget` with separate root
assignments, `while` tests and body-end link advancement. Within each list
loop, the type test assigns `base` through `GetBaseParam`, then a nested ID
test controls the return. Retail DWARF retains three `base` locals, and the
rows put each base load with its type test (+0x18, +0x68 and +0xbc), followed
by distinct ID tests (+0x2c, +0x7c and +0xd0). All 28 retail row addresses
match, preserving list masks, lookup order and early returns. Relative
source-line spacing still differs. Only raw debug sections change; all other
top-level debug metrics remain unchanged.

`ccEntryFlyFontNew` assigns `sx` and `sy` separately in each numeric-size
branch. Retail records the horizontal constant load and the vertical copy
on distinct rows; chained assignments omitted the latter at +0x7c, +0xa4
and +0xbc. All 17 retail row addresses match, preserving the miss return,
number conversion, size thresholds and string arguments. Relative
source-line spacing still differs. Native sections and symbol entries
remain unchanged; two private constants are renumbered, and data
verification passes. Type-entry LCS gains one entry, and type-entry and
full-definition exact-position counts each gain one; all other top-level
debug metrics remain unchanged.

`ccSortCmnd` assigns its player lookup in the nonnull guard, then traverses
commands with a `while` loop, processing only nonplayer entries before
advancing the link. This restores the separate advance and loop-end rows
at +0x198 and +0x1a0. Its root insertion and inner insertion comparisons use
`else if`, sharing the preceding closing brace where retail omits separate
comparison rows at +0x118 and +0x160. Combining the player lookup and guard
removes the extra +0x20 row. All 42 retail row addresses match, preserving
the distance calculations, sort order, insertion exits and scratchpad
allocation/restoration. Relative source-line spacing still differs. Only
raw debug sections change; all other top-level debug metrics remain unchanged.

`ccCtrlFlyFont` sets its array pointer before the `for` header, following
matched font initialization and entry, and shares the preceding brace line
for both numeric-width `else if` tests. The separate index initialization
restores +0x38; the brace layout removes extra rows at +0x318 and +0x330.
All 35 retail row addresses match, preserving countdown, projection,
visibility, scaling, color, alpha, numeric width and scratchpad handling.
Relative source-line spacing still differs. Only raw debug sections change.
Type-entry and full-definition relative-order LCS each lose one entry; all
other top-level debug metrics remain unchanged.

`ccThGameCtrl` leaves the game-over thread-deletion wait loop unbraced,
with its `Breath` call on the next line, and shares the preceding brace line
for the -2.0 battle-distance and fixed-target `else if` tests. This removes
the three extra rows at +0x3e8, +0x498 and +0x7a8. All 335 retail row
addresses match, preserving game-over coordination, battle detection,
target selection, input dispatch and menu state. Relative source-line
spacing still differs. Only raw debug sections change; all other top-level
debug metrics remain unchanged.

`ccSelectTarget` separates its candidate pointer/count setup, traverses with
a `while` loop and advances each candidate count after storing its entry.
The type test assigns `fn`; a nested nonzero-type gate and shared brace
lines for the type and range `else if` tests recover their boundaries.
The cycling wraparound reset uses a short guard. The field-range test
assigns `game->field` to `cn`, which is otherwise first set for the candidate
count after the loop, and tests `cn`: retail starts a row at the field load
(+0x118) and another at the range test (+0x11c), and `cn` keeps retail's `r3`
record. Assigning the field to the outer `i` instead moves `i` from `$v1` to
`$v0`. All 103 retail row addresses match.
Keep the combined field test until its original form is established.
Candidate filters, the provisional `cset` assignment, cycling and the
selection order remain unchanged. Only raw `.line` sections change; all
top-level debug metrics remain unchanged.

`ccSearchNearPerson` uses three `while` traversals with separate root setup
and body-end link advancement, following matched command-list checks.
Its type/self filters assign `b`, then nested death-state tests control the
distance calculations. The player lookup belongs in its nonnull guard;
the party-list guard checks `cmndPcRoot` before assigning `cmnd` inside.
Assigning that root in the guard instead rotates three saved-register
allocations, despite identical control flow. All 71 retail row addresses
match, preserving list order, limits, nearest-distance tie handling and the
charm/confusion self fallback. Relative source-line spacing still differs.
Native sections and symbol entries remain unchanged; three private
constants are renumbered, and data verification passes. All other top-level
debug metrics remain unchanged.

`ccCheckInAreaCmnd` follows matched nearest-person traversal with separate
root setup, `while` tests, body-end advancement and nested death-state
eligibility after the type/self filters. The first party lookup belongs
in its nonnull guard; the secondary party traversal keeps separate type
and root guards before starting at `cmndPcRoot->cmndLink`. All 73 retail
row addresses match, preserving the skipped party head, negative-limit
behavior, early returns and scratchpad restoration. Relative source-line
spacing still differs. Native sections and symbol entries remain unchanged;
three private constants are renumbered, and data verification passes. All
other top-level debug metrics remain unchanged.

`WORLD_MAN::CheckLensFlare` uses a short hack-flag rejection and nests its
time-of-day short return under an unbraced weather gate, following matched
short guards in `SetStartPos`. This removes extra return rows at +0x20 and
+0x98 and restores the separate time test at +0x6c. All seven retail row
addresses match, preserving the weather/time calls and short-circuit order.
Relative source-line spacing still differs. Native sections and symbol
entries remain unchanged. Fifteen anonymous constants and the numeric
suffixes of local `fogflag$1918`/`init$1919` advance by one; their source
names and static data remain unchanged, and data verification passes. All
other top-level debug metrics remain unchanged.

`ccEnemy::affectSkill` nests its range check under target validation,
retaining the existing `checkSkillTarget` inline rather than expanding its
ID/death-state rules. Retail records the range call at +0x74, separately
from validation at +0x14. All six retail row addresses match, preserving
the validation order and damage arguments. Relative source-line spacing
still differs. Native sections and symbol entries remain unchanged; two
private constants are renumbered, and data verification passes. All other
top-level debug metrics remain unchanged.

`ccEnemy::routineEnemy` converts HP and maximum HP through the existing
`GetHP()`/`GetMaxHP()` inlines into `lhp` and `lmh`, then divides them.
Separate direct field assignments hoist both integer loads ahead of the
conversions; the inlines preserve retail's load/convert/load/convert order
and its separate +0x1c, +0x2c and +0x3c rows. The attack-delay decrements
use short guards, with the puppet-show gate nested separately at +0x78/
+0x88. All 13 retail row addresses match, preserving both decrements,
movement speed and damage countdown. Relative source-line spacing still
differs. Native sections and symbol entries remain unchanged; three private
constants are renumbered, and data verification passes. All other top-level
debug metrics remain unchanged.

`ccEnemy::actEscapeX` uses short guards for both random-direction sign
flips and shares the preceding brace line for its 0.8 crisis-rate test.
`escapeParam` holds the computed escape factor; `crisisRaise` supplies the
final call's 0.2 turn rate. This replaces an unused chain assignment and
preserves retail's local records: `escapeParam` in `$f2`, `crisisRaise` at
`$sp+0x30`. Retail records the turn-rate load at +0x21c and the remaining
call setup at +0x228. The call's existing `stale_hascall` list becomes
`(0, 1)` for its remaining 0.5 and 2.0 literals, preserving their load order.
All 26 retail row addresses match, preserving random calls, crisis speed,
angle limits and movement arguments. Relative source-line spacing still
differs. Only raw `.line` sections change; all other top-level debug
metrics remain unchanged.

`ccEnemy::dispEnemy` multiplies the camera-derived `ltrans` by
`setTransparency` before assigning `anm2->localtp`. Retail records the
multiply at +0x194 and the animation lookup/store at +0x19c, separately.
All 31 retail row addresses match, preserving matrix work, transparency,
secondary-layer draw order and scratchpad restoration. Relative source-line
spacing still differs. Only raw debug sections change; all other top-level
debug metrics remain unchanged.

`ccEnemy::moveEnemy` keeps its 600-unit radius clamp, negative steering
sign flip and unit speed-ratio clamp with their short guards, following
matched routine/escape guards. This removes extra action rows at +0x90,
+0x480 and +0x4b8. All 98 retail row addresses match, preserving collision
retries, correction rates, terrain checks, damping and position updates.
Relative source-line spacing still differs. Only raw debug sections change;
all other top-level debug metrics remain unchanged.

`ccEnemy::animEnemy` assigns base animation speed to `lcr` in the unit-speed
test and computes each branch's floating speed in `lspf` before converting
it to `lspd`. This preserves the base/ratio value in `$f2` and restores
separate conversion rows at +0x154, +0x188 and +0x22c. Using `lspf` for both
base speed and conversion input instead moves the base value to `$f12`.
The ratio clamps and minimum speed use short guards. All 40 retail row
addresses match, retaining the local records and all animation/note calls.
The recovered `lspf` uses also retain its retail record without the old
`UNUSED: for DWARF` zero initializer, which is removed. Relative source-line
spacing still differs. Only raw debug sections change; all other top-level
debug metrics remain unchanged.

`ccEnemy::affectEnemy` nests its party-flag check under the attacker type
gate and uses short guards for five HP/SP clamps. Virus damage promotes
`afp` to `int`, divides by ten, narrows back to `short`, then subtracts it
from HP. This restores the separate +0x1e0 subtraction row while retaining
retail's input/output sign-extension pairs; `afp /= 10` removes those pairs.
All 60 retail row addresses match, preserving damage/recovery limits,
party exclusions, revival and resistance effects. Relative source-line
spacing still differs. Native sections and symbol entries remain unchanged;
three private constants are renumbered, and data verification passes. All
other top-level debug metrics remain unchanged.

`ccEnemy::selectSkillTarget` uses three `while` traversals with separate
root setup and body-end `GetCmndLink` calls. The healing threshold, current
condition and condition-success tests are nested at their retail boundaries,
and both skill-type `else if` tests share the preceding brace line. The
invalid-skill return uses a short guard. All 44 retail row addresses match,
preserving skill-type priority, range checks, minimum-percentage selection,
tolerance scoring and early return. Relative source-line spacing still
differs. Only raw debug sections change; all other top-level debug metrics
remain unchanged.

`ccEnemy::selectTarget(int)` counts candidates with a `while` traversal
and body-end advancement, calls existing `clearTarget` and
`clearConditionEnemy` for its empty-list cleanup, and assigns `fart` in the
nonzero-distance gate before a nested minimum test. These restore +0x64
and +0x308 and remove extras at +0xb4, +0xd0 and +0x2f0. All 99 retail row
addresses match, preserving candidate limits, charm/confusion handling,
HP/level selection and fallback order. The labeled `fart` initializer stays:
removing it changes its retail stack record to `$f2` despite identical code.
Relative source-line spacing still differs. Only raw `.line` sections change;
all other top-level debug metrics remain unchanged.

`ccEnemy::interruptThink` reproduces all 71 retail row addresses with separate
condition and action-number guards, a short attack-delay decrement, and the
existing `clearConditionEnemy` cleanup helper. Keep the action-type test separate
from its attack-delay test. These structures preserve the instructions and
function attributes; the only private symbol changes are compiler literal numbers.

`ccEnemy::defaultThink` reproduces all 121 retail row addresses with nested
random-choice and skill-range guards, a short damage-counter guard, and verified
cuddled branches. Keep the periodic counter tests separate from their random
calls. All 38 linked line tables owned by `enemy.cpp` now reproduce their retail
row addresses, with instruction bytes and function attributes preserved.

`ccEnemyG::actEscapeGold` reproduces all 49 retail row addresses with a verified
cuddled crisis-rate branch and short guards for the periodic `goldDirc` and
`goldRotate` assignments. These spelling changes affect only line tables; all
instruction, data, symbol, and DWARF section bytes remain unchanged.

`ccEnemyG::moveGold` reproduces all 66 retail row addresses with short clamps,
separate action-counter and hold-flag guards, and a scoped `lep` calculation in
the unheld escape branch. The constant escape case passes `-0.8f` directly.
This preserves the four retail `lep` records and their storage, all instructions,
and every other project-wide debug comparison metric.

`ccEnemyG::thinkGold` reproduces all 141 retail row addresses with short
status clamps and escape-counter updates, separate periodic random checks, a
separate `goldDisHold` guard, and a verified cuddled target-distance branch.
All 15 linked `enemyG.cpp` line tables now reproduce their retail row addresses.
Instructions, function attributes, and all other debug comparison metrics agree
with the preceding build; only compiler-private literal numbers change.

`ccEnemyL::exclELW` reproduces all nine retail row addresses when the breath
pointer guard is nested inside the display guard, as in its `exclELD` sibling.
Raw instructions, data, and relocation bytes remain unchanged; five private
literal names advance by one. The direct objdiff table-alias discrepancy in
`setExtendSkill` also occurs in the baseline object and is unrelated to this
source structure. Data verification confirms its linked target.

`ccEnemyL::animScale` reproduces all 41 retail row addresses when each initial
scale component computes its float displacement through `lzm` before adding
`1.0f`, matching the third component. The intermediate assignments preserve
the original double arithmetic, conversion, instruction bytes, and local debug
records. Only debug sections change, with all other comparison metrics preserved.

`ccEnemyL::setLight` reproduces all 28 retail row addresses with its three
per-axis jitter calculations written directly in the function. Removing the
local `AddLightJitter` wrapper recovers the two missing call boundaries while
preserving instructions, data, relocations, and function attributes. Five
compiler-private literal numbers decrease by four. Type-entry and full-definition
LCS each decrease by one (9,795 and 9,765), and exact-position counts each decrease
by three (1,517 and 1,511); the remaining debug comparison metrics are unchanged.

`ccEnemyL::setExtendSkill` reproduces all 34 retail row addresses with short
negative-ID corrections and the lower-range adjustment, followed by separate
ID-range and skill-level guards. The raw object changes only line tables and
five compiler-private literal numbers. Instructions, data, relocations, and
all other debug comparison metrics remain unchanged, including the existing
direct objdiff table alias documented above.

`ccEnemyA::action` reproduces all 77 retail row addresses with short `if`
assignments for the three escape-type selections, retaining their ordinary
`else` blocks. Conditional expressions generate conditional moves instead of
the retail branches. All seven linked `enemyA.cpp` line tables now reproduce
their row addresses; only debug sections change and other metrics are unchanged.

`ccEnemyU::moveEU` reproduces all 88 retail row addresses when `lrnd` holds
the two random low bits and both shifts use `lrnd + 18`, followed by a short
negative escape-offset guard. The compiler shares the shift-count addition.
All eight linked `enemyU.cpp` line tables now reproduce their retail row
addresses, with instructions, data, local records, and other debug metrics
preserved; only debug sections change.

`ccBoss02::EntrySlave` reproduces all 15 retail row addresses with the slave
pointer advance at the end of the loop body and only the index increment in
the `for` clause, matching the sibling slave traversal. Only debug sections
change. Variable-owned type LCS increases to 2,226 and exact positions to 476;
ordinary type-entry and full-definition exact positions decrease to 1,515 and
1,509. Their LCS counts and the other debug comparison metrics are unchanged.

`ccBoss05::EntrySlave` likewise reproduces all 15 retail row addresses with
the slave pointer increment in the loop body, as in the matched boss02 method.
Only debug sections change. Type-entry and full-definition exact-position
counts each increase by one, to 1,516 and 1,510; their LCS counts and all
other debug comparison metrics are unchanged.

`ccBoss07::OnThinkReturn` reproduces all 16 retail row addresses with separate
`moveDirc = centerDirc` and `dirc[2] = moveDirc` assignments. The compiler retains
the single direction load and both stores; only the raw line table changes.
All other debug comparison metrics remain unchanged.

`ccRtownPC::changeRoute` reproduces all 15 retail row addresses with the random
call assigned to unsigned `randomize`, followed by `randomize %= 4` and the
landmark lookup. The unsigned remainder emits the same mask instruction while
preserving its own row; `randomize &= 3` folds that row into the lookup. Only
the raw line table changes, preserving instructions, data, and debug records.

`ccAddRtpcWeapon` tests the lower weapon bound and the excluded range in
nested `if`s, which gives the range test its own retail row at offset 0x14.
The ordinary-weapon branch's closing brace shares its line with the
`else if` excluded-range return: retail starts one row at the branch, 0x50,
and none at the test, 0x58. All fourteen retail row addresses match.

`ccRtownPC::normalMode` stores each landmark distance to `dist` and `ds` with
one chained assignment, as retail has no rows at the `dist` stores, offsets
0x7c and 0x2b0. In the chat-group countdown, the reset branch's closing brace
shares its line with the `else if` test for count 120: retail starts a row at
the branch, 0x61c, and none at the test, 0x624. The chat-number wrap keeps its
reset on the guard's line, with no rows at 0x64c or 0x650. All 148 retail row
addresses match.

`rtpcCheckNote` reads the town NPC's base parameters into its unused `bp`
local, a FAKEMATCH that keeps the record retail lists for `bp`. Retail starts
a row at the `rtpcPtr` load, offset 0x2c, before the sound call's row at 0x30.
All seven retail row addresses match.

`ccMenuCtrl::OpenMenu` reproduces all 20 retail row addresses with separate
`menuNext = t` and `menu = t` assignments, as in `OpenMenuNWD`. Only debug
sections change. Type-entry and full-definition LCS decrease by one to 9,794
and 9,764; their exact-position counts increase by two to 1,518 and 1,512.
Other debug comparison metrics remain unchanged.

`ccEventFlagSet` reproduces all 19 retail row addresses when `ev = 0` precedes
the `for` loop, leaving its initializer empty. This separates the index store
from the initial branch to the loop condition. Only the raw line table changes;
instructions, data, function attributes, and other debug metrics are unchanged.

`eventSub` likewise reproduces all 25 retail row addresses when `ev = 0`
precedes its `for` loop, matching the verified structure in `ccEventFlagSet`.
Only the raw line table changes; all instructions, data, function attributes,
and other debug comparison metrics remain unchanged.

`ccEvent::CheckOperate` reproduces all 22 retail row addresses with separate
flag and `operateSet` guards, separate nonzero and bit-mask checks on `operate`,
and separate command-number and `cmndTarget` guards. Raw changes are limited to
line tables and eight private literal numbers advancing by three. Instructions,
data, function attributes, and other debug comparison metrics remain unchanged.

`ccEvent::CamzMovMain` reproduces all 32 retail row addresses with short
counter and rate-clamp guards and the rate snapshot assignment within the
progress-ratio expression. The snapshot remains labelled `FAKEMATCH`: its
original type is unresolved. Only debug sections change. Type-entry and
full-definition LCS each decrease by one to 9,793 and 9,763; instructions,
data, function attributes, and the remaining debug metrics are unchanged.

`ccEvent::CamzInpMain` reproduces all 41 retail row addresses with short
counter and spline-index clamp guards and the verified cuddled upper-end
spline branch. Only the raw line table changes; instructions, data, function
attributes, and other debug comparison metrics remain unchanged.

`ccEvent::CheckAreaCode` reproduces all 29 retail row addresses with the
shared reset `sv = cc = bc = ac = -1` and a verified cuddled exception branch.
The assignment order matters: `ac = bc = cc = sv = -1` changes register
allocation. Only the raw line table changes in the matching form; instructions,
data, function attributes, and other debug metrics remain unchanged.

`ccRegisterEventMng` reproduces all 53 retail row addresses with separate
valid-type and mask guards, a loaded `t` before the regular-entry validity
check, and the gimmick entry code passed directly in its verified cuddled
branch. The existing `lid` remains for enemy registration. Raw changes are
limited to line tables and four private literal numbers advancing by one;
instructions, data, function attributes, and other debug metrics are unchanged.

`ccRegisterDifficultyEnemy` retains 30 of 31 retail row addresses with no
extras after making the negative rank and both floor clamps short guards.
The rank-selection exit at offset `0x70` remains missing. An explicit switch
default adds no row, while the empty-arm `if` inferred by m2c changes native
instructions; retain the existing switch. Only debug sections change, and all
project-wide debug comparison metrics remain unchanged.

`ccThEvent` reproduces all 72 retail row addresses with a separate forced-game-
over check, the filtered event-group loop containing one unbraced `if` body,
and a short menu-pointer guard nested in the hack-state check. Only line tables
and five private literal numbers advancing by two change; instructions, data,
function attributes, and other debug comparison metrics remain unchanged.

`ccEvent::GetSpc` reproduces all 20 retail row addresses with the existing
`GetMemberID` API and the negated index assigned to `n` in its argument.
Passing `-code` directly drops the retail `n` record, while assigning `n` in
a separate statement adds a lookup row. Instructions, data, and all function
attributes are preserved; eight private literal numbers advance by two and
all other debug comparison metrics remain unchanged.

`ccEvent::CheckCurrentOpen` reproduces all 53 retail row addresses with short
count-mismatch rejection guards and the flag-number assignment in its validity
test. Only debug sections change. Type-entry LCS increases to 9,794 and full-
definition LCS to 9,765; exact-position counts increase to 1,520 and 1,514.
Instructions, data, function attributes, and other debug metrics are unchanged.

`ccBoss04::OnThinkEscape` keeps a separate action-count guard around the area-validity
test and writes both escape-angle wraps on their guard lines, `if (d > sPi) d -= 2.0f *
sPi;` followed by `else if (d < -sPi) d += 2.0f * sPi;`. Retail has no row at the first
wrap (+0x54) and starts one at the second test (+0x5c). All 23 retail row addresses
match.

`ccBossKyvia02::CheckDmgSmokeEff` reproduces all 23 retail row addresses
with short rejection guards for the disc-level mismatch and existing damage
generator. Its kyvia03 and kyvia04 siblings have the same guard structure.
Only debug sections change; instructions, data, function attributes, and other
debug comparison metrics remain unchanged.

`ccBossKyvia03::CheckDmgSmokeEff` likewise reproduces all 23 retail row
addresses with the two short rejection guards verified in kyvia02. Account
for its four-byte shift in the HP threshold fields when preparing analysis
context. Only debug sections change; all other comparison metrics are unchanged.

`ccBossKyvia04::CheckDmgSmokeEff` also reproduces all 23 retail row addresses
with the short rejection guards verified in kyvia02 and kyvia03. Preserve
its distinct vertical offsets and force-field selection. Only debug sections
change; instructions, data, attributes, and other debug metrics are unchanged.

`ccBoss08_c::CalcLaserTurningPoints` reproduces all 18 retail row addresses
with the output-pointer store and increment in separate statements. The
compiler retains the same store and increment instructions. Only debug
sections change; all other debug comparison metrics remain unchanged.

`ccBossEffTransform` construction reproduces all 22 retail row addresses
with the layer pointer advanced at the end of the loop body and only the
index increment in the `for` clause. Only debug sections change. Type-entry
and full-definition LCS increase to 9,795 and 9,766; exact-position counts
decrease to 1,518 and 1,512. Other debug metrics remain unchanged.

`ccBossEffThunderStorm` construction likewise reproduces all 23 retail row
addresses with its table pointer advance in the loop body and only the index
increment in the `for` clause. Only the raw line table changes; all other
debug comparison metrics remain unchanged.

`ccBossEffNeedle` construction reproduces all 26 retail row addresses with
the needle pointer advanced after the direction copy and only the index
increment in the `for` clause. Only debug sections change; instructions, data,
function attributes, and other debug comparison metrics remain unchanged.

`ccBossEffThunder2` construction reproduces all 30 retail row addresses with
the connection pointer advanced after assigning its index, leaving only the
loop index increment in the `for` clause. Only debug sections change. Type-
entry and full-definition LCS become 9,794 and 9,764; their exact-position
counts increase to 1,519 and 1,513. Other debug metrics remain unchanged.

`ccBossEffRockTower` construction reproduces all 36 retail row addresses
with the tower pointer advanced after its status initialization and only the
index increment in the `for` clause. Only debug sections change. Type-entry
and full-definition LCS each increase by one, to 9,795 and 9,765; other debug
comparison metrics remain unchanged.

`ccBossEffThunderStorm::Draw` reproduces all 34 retail row addresses with
the table pointer advanced at the end of the loop body and the verified
cuddled status branch. Only the raw line table changes; instructions, data,
function attributes, and other debug comparison metrics remain unchanged.

`ccBossEffRockTower::Draw` reproduces all 46 retail row addresses with the
transparency load and fade subtraction in separate statements and a short
completion guard. Only debug sections change. Type-entry and full-definition
LCS each decrease by one to 9,794 and 9,764; instructions, data, function
attributes, and other debug metrics remain unchanged.

`ccBoss05::OnThinkChase` reproduces all 27 retail row addresses with the
move-direction update and its copy to `dirc[2]` in separate statements,
as in `ccBoss07::OnThinkReturn`. Only debug sections change. Type-entry
and full-definition exact-position counts decrease to 1,518 and 1,512;
instructions, data, function attributes, and other debug metrics remain unchanged.

`ccBossEffMeteoSworm` construction retains all 46 retail row addresses
with the meteor pointer advanced after its padding initialization and only
the index increment in the `for` clause. One extra row remains at the squared
light-range assignment. All 214 compiler-only functions remain exact, and
only debug sections change. Aggregate debug comparison metrics are unchanged.

`ccBossEffRefrectionLaser` construction reproduces all 34 retail row
addresses with a short transparency clamp and the connection pointer advanced
after its status initialization, leaving only the index increment in the
`for` clause. Only raw line tables change; instructions, data, function
attributes, and all other debug comparison metrics remain unchanged.

`ccBossEffStarDustFlash` construction reproduces all 56 retail row
addresses with the star-table pointer advanced after its velocity initialization
and only the index increment in the `for` clause. Only debug sections change.
Type-entry and full-definition LCS decrease to 9,793 and 9,763, while their
exact-position counts increase to 1,519 and 1,513. Instructions, data,
function attributes, and other debug comparison metrics remain unchanged.

`ccBossEffLightBallShock::Draw` reproduces all 34 retail row addresses
with the transparency load and fade subtraction in separate statements and
a short completion guard, as in `ccBossEffRockTower::Draw`. Only debug
sections change. Type-entry and full-definition exact-position counts decrease
to 1,517 and 1,511; instructions, data, function attributes, and other debug
comparison metrics remain unchanged.

`ccBossEffStarDustFlash::_CameraDown` reproduces all 35 retail row
addresses with the camera-height load and velocity addition in separate
statements and a short angle-wrap guard. Only debug sections change;
instructions, data, function attributes, and all other debug comparison
metrics remain unchanged.

`ccBossEffSpikeRain` construction reproduces all 48 retail row addresses
with a short angle-normalization guard and the spike pointer advanced after
the velocity transform, leaving only the index increment in the `for` clause.
Only debug sections change. Type-entry and full-definition LCS increase to
9,794 and 9,764, and their exact-position counts increase to 1,518 and 1,512;
instructions, data, function attributes, and other debug metrics remain unchanged.

`ccBossEffNeedle::Draw` reproduces all 44 retail row addresses with the
needle pointer advanced after its draw call and only the index increment
in the `for` clause. The `t1` and `t3` fade-rate loads share a source line,
and the negative-length clamp keeps its assignment with the guard. Separate
fade-rate loads add a row at `+0x40`; a braced clamp adds one at `+0x88`.
Keep the length division and fog setup on their own lines: joining them with
the preceding setup statements removes required rows at `+0x44` and `+0x90`.
All 214 compiler-only functions remain exact; only debug sections change.
Instructions, data, relocations, function attributes and all other aggregate
comparison metrics remain unchanged. Relative source-line spacing still differs.

`ccBossEffMeteoSworm::Draw` reproduces all 37 retail row addresses with the
meteor pointer advanced in the loop body and the final-meteor and light
checks combined in the cleanup branch. The `alldie` and `unborn`
initializations share a source line; separating them adds a row at `+0x34`.
All 214 compiler-only functions remain exact. Only debug sections change;
instructions, data, relocations, raw symbol entries and function attributes
remain unchanged. Type-entry and full-definition exact-position counts each
increase by two, while the full-definition subsequence decreases by one.
Type-entry subsequence, variable-owned type order and declaration mappings
remain unchanged. Relative source-line spacing still differs.

`ccBossEffTransform::Draw` reproduces all 45 retail row addresses with
a single-statement flash branch, a combined no-generator/count completion
guard, the verified cuddled layer-status branch, and the layer pointer advanced
in the loop body. Instructions, data, relocations, and raw symbol entries stay
exact; 25 compiler-private numbers change. Type-entry LCS decreases to 9,794,
while type-entry and full-definition exact-position counts increase to 1,519
and 1,513. Full-definition LCS and other debug metrics remain unchanged.

`ccBossEffPhantom::ChangePtclGenerator` reproduces all 24 retail row
addresses with both element pointers advanced in their loop bodies and the
existing `ccParticleGenerator::SyncPos` API replacing its two direct field
assignments. Instructions, data, relocations, and raw symbol entries stay
exact; two compiler-private numbers change. Type-entry and full-definition
exact-position counts decrease to 1,518 and 1,512. Other debug comparison
metrics remain unchanged.

`ccBossEffMeteo2::Draw` reproduces all 20 retail row addresses with
short guards for the animation restart and both light-angle wraps. Only
debug sections change. Type-entry LCS increases to 9,795; instructions,
data, function attributes, and other debug comparison metrics remain unchanged.

`ccBossEffThunder3` construction reproduces all 30 retail row addresses
with short lower and upper type-clamp guards. Only debug sections change.
Type-entry and full-definition LCS decrease to 9,794 and 9,764; instructions,
data, function attributes, and other debug comparison metrics remain unchanged.

`ccBossEffStarDustFlash::_Concentrate` retains all 37 retail row
addresses with short angle-wrap guards. Three extra rows remain in the
zero-distance branch and effect-parameter setup. Shortening the transparency
clamp instead drops its required row, so that guard retains its block.
Only debug sections change. Full-definition LCS increases to 9,765;
instructions, data, function attributes, and other debug metrics remain unchanged.

`ccBossEffMagicalBall::InitData` reproduces all 53 retail row addresses
with short guards for its optional callback and blur assignments. Only debug
sections change. Type-entry and full-definition LCS decrease to 9,793 and
9,763, with exact-position counts of 1,517 and 1,511; instructions, data,
function attributes, and other debug comparison metrics remain unchanged.

`ccBossEffNeedle` destruction reproduces all 10 retail row addresses
with the needle pointer advanced after deletion in the loop body and only
the index increment in the `for` clause. Only debug sections change.
Type-entry and full-definition LCS increase to 9,796 and 9,766; instructions,
data, function attributes, and other debug comparison metrics remain unchanged.

`ccBossEffThunder2` destruction reproduces all nine retail row addresses
with the connection pointer advanced after both deletions in the loop body
and only the index increment in the `for` clause. Only debug sections change.
Type-entry and full-definition LCS decrease to 9,795 and 9,765; instructions,
data, function attributes, and other debug comparison metrics remain unchanged.

`ccBossEffThunderStorm` destruction reproduces all 10 retail row
addresses with the table pointer advanced after deletion in the loop body
and only the index increment in the `for` clause. Only debug sections change.
Type-entry and full-definition exact-position counts decrease to 1,516 and
1,510; instructions, data, function attributes, and other debug metrics remain unchanged.

`ccBossEffTransform::EntryLay` reproduces all 12 retail row addresses
with the layer pointer advanced at the end of the loop body and only the
index increment in the `for` clause. Only debug sections change. Type-entry
LCS decreases to 9,794, while type-entry and full-definition exact-position
counts increase to 1,517 and 1,511. Full-definition LCS, instructions, data,
function attributes, and other debug metrics remain unchanged.

`ccBossEffStarDustFlash::_Generate` retains all 74 retail row addresses
with shared completion-flag initialization, a short camera-view guard, a
combined energy/count guard, and both star-table pointers advanced in their
loop bodies. One extra row remains in the unused `allGen` completion check;
shortening that guard drops its required row. Instructions, data, relocations,
and raw symbol entries stay exact; 20 compiler-private numbers change.
All aggregate debug comparison metrics remain unchanged.

`ccAnalyzeEnemyList` reproduces all 22 retail row addresses with the
rank increment in a separate statement before its end-of-list comparison.
Only debug sections change, and all 56 compiler-only functions remain exact.
Type-entry and full-definition exact-position counts increase to 1,520 and
1,514; instructions, data, function attributes, and other debug metrics remain unchanged.

`ccAI::Greeting` reproduces all 11 retail row addresses with separate
body movement and run-flag assignments in place of the local `SetMoveRun`
wrapper, as in the neighboring follow routine. All 170 compiler-only functions,
instructions, data, relocations, and raw symbol entries remain exact; 23
compiler-private numbers decrease by one. Type-entry and full-definition LCS
increase to 9,796 and 9,767, while exact-position counts decrease to 1,517 and
1,511. Other debug comparison metrics remain unchanged.

`ccAI::FollowTargetTown` reproduces all 24 retail row addresses with
separate body movement and run-flag assignments in place of `SetMoveRun`,
as in the matched `Greeting` sibling. All 170 compiler-only functions,
instructions, data, relocations, and raw symbol entries remain exact; 23
compiler-private numbers change. Type-entry and full-definition LCS decrease
to 9,794 and 9,765, with exact-position counts of 1,512 and 1,506.
Variable-owned type LCS increases to 2,228, with 477 at the original index.
Other debug comparison metrics remain unchanged.

`ccBoss08_b::_EntryElement` reproduces all 33 retail row addresses with
the element pointer advanced at the end of the loop body and only the index
increment in the `for` clause. Only raw line tables change. All 40 compiler-
only functions, instructions, data, function attributes, and other debug
comparison metrics remain unchanged.

`ccEnemyWeapon::setCell` reproduces all 37 retail row addresses with
the weapon-type test enclosing a separate active-cell threshold guard.
All 63 compiler-only functions, instructions, data, relocations, and raw
symbol entries remain exact; two compiler-private numbers change. Type-entry
LCS decreases to 9,793. Other debug comparison metrics remain unchanged.

`ccGimBoxRad::ctrl` reproduces all 42 retail row addresses with the
length and bank damping initializations in separate statements, preserving
the original store order. All 63 compiler-only functions, instructions, data,
relocations, and raw symbol entries remain exact; two compiler-private
numbers increase by one. Other debug comparison metrics remain unchanged.

`SaveData_control::DispButton` reproduces all 29 retail row addresses
with the floating-point brightness calculation assigned to the existing
`spd` local before its conversion to `bn`. All 20 compiler-only functions
remain exact, and only debug sections change. Type-entry and full-definition
LCS increase to 9,794 and 9,766, with exact-position counts of 1,513 and 1,507;
instructions, data, function attributes, and other debug metrics remain unchanged.

`ccBoss07::Affect` reproduces all 28 retail row addresses with the
affect-type test enclosing a separate action-forbid/player-lock guard.
All 32 compiler-only functions, instructions, data, relocations, and raw
symbol entries remain exact; five compiler-private numbers change. Only raw
line tables and those names change, and other debug metrics remain unchanged.

`ccFractionalHsv` reproduces all 19 retail row addresses with the
converted RGB and alpha composed in the assignment to `col`, followed by
returning that local. Only debug sections change. All 63 compiler-only
functions, instructions, data, function attributes, and other debug
comparison metrics remain unchanged.

`ccAnimateObject::AnimateScale` reproduces all 26 retail row addresses
with a short completion guard and both scale-pointer assignments on one source
line. A separate end-scale pointer assignment adds a row at `+0x30`.
All 195 compiler-only functions remain exact; only debug sections change.
Instructions, data, relocations and function attributes remain unchanged.
Type-entry subsequence and full-definition exact-position counts each increase
by one, while the full-definition subsequence decreases by one. Type-entry
exact positions, variable-owned type order and declaration mappings remain
unchanged. Relative source-line spacing still differs.

`ccMagicCircleElement::Draw` reproduces all 35 retail row addresses
with the scale load and speed addition in separate statements, matching the
fade-ramp structure in the same function. All 195 compiler-only functions
remain exact, and only debug sections change. Type-entry LCS decreases to
9,793, while type-entry and full-definition exact-position counts increase
to 1,514 and 1,510. Other debug comparison metrics remain unchanged.

`WORLD::Quit` reproduces all 73 retail row addresses with the time/hack
condition enclosing a separate field-type guard for firefly cleanup.
All 40 compiler-only functions, instructions, data, relocations, and raw
symbol entries remain exact; 155 compiler-private suffix numbers increase
by one. Type-entry and full-definition LCS decrease to 9,792 and 9,765,
while exact-position counts increase to 1,516 and 1,512. Other debug
comparison metrics remain unchanged.

`WORLD_MAN::EntryGimmick` reproduces all 23 retail row addresses
with the event-area test enclosing a separate entry-flag guard, matching
the non-event branch structure. All 74 compiler-only functions, instructions,
data, relocations, and raw symbol entries remain exact; five compiler-private
numbers change. Other debug comparison metrics remain unchanged.

`ccCheckEventAreaNum` reproduces all 13 retail row addresses with the
word-presence guard enclosing the server and three string comparisons.
Short-circuit lookup order is unchanged. All 74 compiler-only functions,
instructions, data, relocations, and raw symbol entries remain exact; one
compiler-private number changes. Other debug comparison metrics remain unchanged.

`ccMenuCtrl::FountainMenuDisp2` reproduces all 36 retail row addresses
with the item pointer advanced at the end of the loop body and only the
index increment in the `for` clause. The early display-limit break still
skips that advance. All 172 compiler-only functions remain exact, and only
debug sections change. Other debug comparison metrics remain unchanged.

`ccMenuCtrl::GtTownMenuDisp` reproduces all 23 retail row addresses
with the unlocked-town guard enclosing a separate current-town exclusion.
The sibling town-selection routine uses the same two tests and list-building
order. All 172 compiler-only functions, instructions, data, relocations, and
raw symbol entries remain exact; 105 compiler-private numbers increase by one.
Type-entry and full-definition exact-position counts increase to 1,517 and
1,513, while variable-owned type LCS decreases to 2,227. Other debug comparison
metrics remain unchanged.

`ccThPucciguso` reproduces all 18 retail row addresses with an explicit
loop and nested cancel-button and ride-flag exit checks. The combined
`do`/`while` condition omits the row at the ride-flag load. All 17 compiler-only
functions, instructions, data, relocations, and raw symbol entries remain
exact; seven compiler-private numbers increase. The resulting source-line
shift also makes `ccThPuccigusoDelete`'s existing line table byte-exact.
Other debug comparison metrics remain unchanged.

`ccBoss08_b::Slave` reproduces all 13 retail row addresses with the root
pointer advanced at the end of the body and only the index advanced in the
`for` clause, matching `_EntryElement`'s traversal structure in the same file.
Only the raw line-table section changes. All 40 compiler-only functions remain
exact, and other debug comparison metrics remain unchanged.

`ccBoss08_b::_DrawElement` reproduces all 53 retail row addresses with
element drawing inside a nonzero-status guard and the element pointer advanced
at the end of the loop body. The early `continue` form with both advances in
the `for` clause omits the two advance rows. This follows the same explicit
pointer traversal as `_EntryElement` and `Slave`. Only the raw line-table
section changes. All 40 compiler-only functions remain exact, and other debug
comparison metrics remain unchanged.

`ccAI::CheckItemList2` reproduces all 43 retail row addresses with separate
usability and nonempty-ID guards, then `m |= il[i].id` before the item-parameter
lookup. The existing `m` holds the category bits and assembled item ID without
changing its retail debug declaration. All 170 compiler-only functions,
instructions, data, relocations, and raw symbol entries remain exact;
18 compiler-private numbers change. Type-entry, full-definition, and
variable-owned type LCS decrease to 9,791, 9,764, and 2,226. Other debug
comparison metrics remain unchanged.

`WORLD_MAN::SetEventData` reproduces all 41 retail row addresses with
an outer dungeon-pointer guard and an inner area test combined with the
retained second pointer test. Retail contains both pointer branches; combining
the first with the area test instead moves the row from the area load to the
second pointer branch. Only the raw line-table section changes. All 74
compiler-only functions remain exact, and other debug comparison metrics
remain unchanged.

`ccBoss03::ExecPatternIndex` reproduces all 37 retail row addresses with
`index = 1;` followed by `_index = index;`, and an unbraced first arm in
the epitaph action branch. The chained reset omits the parameter-copy row;
sharing the `else` line with the first arm's closing brace still retains the
extra branch row. All 75 compiler-only functions remain exact, and only debug
sections change. Other debug comparison metrics remain unchanged.

`ccBoss08Seed::Affect` reproduces all 37 retail row addresses with the
non-drain guard enclosing separate action-forbid and player-lock returns,
as in the matched boss affect siblings. A short half-HP clamp removes the
extra clamp-assignment row. Only the raw line-table section changes. All 41
compiler-only functions remain exact, and other debug comparison metrics
remain unchanged.

`ccBoss08KillerEye::Affect` reproduces all 33 retail row addresses with
the seed sibling's nested eligibility returns and short half-HP clamp.
Its HP and affect-parameter loads remain before the guards. All 58 compiler-only
functions, instructions, data, relocations, and raw symbol entries remain
exact; three compiler-private numbers change. Type-entry and full-definition
exact-position counts increase to 1,518 and 1,514. Other debug comparison
metrics remain unchanged.

`ccBoss01::Affect` reproduces all 14 retail row addresses with separate
`maxHP = 4500;` and `HP = 4500;` statements in the drain case. The chained
assignment preserves the stores but omits the current-HP store's row.
All 26 compiler-only functions remain exact, and only debug sections change.
Other debug comparison metrics remain unchanged.

`ccBoss03LaserShock::Draw` reproduces all 37 retail row addresses with
the postincremented count test enclosing a separate modulo-three guard.
The combined condition omits the row at the index load. The effect-speed
local remains inside the modulo guard, and the counter reset remains after
the smoke call. Only the raw line-table section changes. All 75 compiler-only
functions remain exact, and other debug comparison metrics remain unchanged.

`ccBoss03LeafExplode::Init` reproduces all 10 retail row addresses with
separate base-alpha and alpha assignments to `0.8f`, in retail store order.
The chained assignment omits the second store's row. All 75 compiler-only
functions, instructions, data, relocations, and raw symbol entries remain
exact; only line tables and one compiler-private number change. Other debug
comparison metrics remain unchanged.

`ccEnemyWeapon::dispCell` reproduces all 38 retail row addresses with
`c_edge` initialized before the edge loop and incremented at the end of its
body, leaving `i` in the `for` clause. Sharing both initializations and
increments in the clause omits the two index-operation rows. All 63 compiler-only
functions remain exact, and only debug sections change. Other debug comparison
metrics remain unchanged.

`ccGimIdol::main` reproduces all 49 retail row addresses with the timed
dust guard enclosing a short even-frame guard and `IdolDust` call. The
separate guard recovers the bit-test row, and its short layout removes the
extra inlined setup row. The literal pragma includes the newly covered
bit-mask `1` before retaining the dust arguments' recorded `hascall` values.
Only the raw line-table section changes. All four compiler-only functions
remain exact, and other debug comparison metrics remain unchanged.

`ccWaterSummonsElement::Level4` advances the element pointer at the end of
the loop body and only the index in the `for` clause. A shared increment
clause omits retail's index-advance row. Both original sound calls share
line 5673; separate call lines add a row at `+0xE0`. That pairing and the
recorded statement gaps reproduce the complete 32-row table byte for byte
at lines 5642 through 5697. All 195 compiler-only functions and the function
attributes remain exact, and raw changes are confined to debug sections.

`ccThMother` reproduces all 82 retail row addresses with nested event-phase,
game-pause, and pad-connection guards around the disconnected-pad pause path.
The combined condition omits the game and pad load rows. The existing
pause/reconnect loop and its literal pragma remain unchanged. All 34
compiler-only functions, instructions, data, relocations, and raw symbol
entries remain exact; only line tables and 49 compiler-private numbers
change. Other debug comparison metrics remain unchanged.

`ccGoblinSummonsElement` construction reproduces all 76 retail row
addresses with separate star speed and acceleration stores and the star
pointer advanced in the loop body. Both stores retain retail order, and only
the index advances in the `for` clause. All 195 compiler-only functions remain
exact, and only debug sections change. Full-definition LCS increases to
9,765; type-entry and full-definition exact-position counts decrease to
1,516 and 1,511. Other debug comparison metrics remain unchanged.

`ccThunderElement::Draw` reproduces all 66 retail row addresses with
`nco = (co = m_connection) + 1` and an explicit animation-index increment
inside the nonterminal guard, followed by the terminal-index test. Separate
pointer setup adds a row, while the combined increment/test omits two rows.
All 195 compiler-only functions, instructions, data, relocations, and raw
symbol entries remain exact; 93 compiler-private numbers change. Full-definition
LCS decreases to 9,763. Other debug comparison metrics remain unchanged.

`ccGimBox::boxMain` reproduces all 59 retail row addresses with the
non-battle guard enclosing the postincremented idle-counter test, and a
short trap-type guard with its `invokeTrap` call. The separate idle test
recovers the counter-load row; the short trap guard removes the extra call
row. All nine compiler-only functions, instructions, data, relocations, and
raw symbol entries remain exact; only line tables and one compiler-private
number change. Other debug comparison metrics remain unchanged.

`ccGimBox::main` computes the shadow length into its `limit` local before
storing it to the active draw environment, as `ccBoss::Draw`'s shadow update
does. Retail starts one row at the height computation, offset 0x1c8, and a
second at the draw-environment load and store, 0x1e4. All thirty-three retail
row addresses match.

`ccGimBox::ccGimBox` assigns its scene and clump locals and members with
chained assignments, and both transparencies with one chained assignment.
Retail has no rows at the member stores, offsets 0x39c and 0x3f0, or at the
second transparency store, 0x5ac. All eighty-one retail row addresses match.

`ccGimFood::ccGimFood` passes the gimmick parameters straight to
`SetBaseParam` and writes the body-hit setup in place after
`bParam = GetBaseParam()`, as `ccGimBox::ccGimBox` does: retail starts rows at
each setup statement, offsets 0x180, 0x188, 0x198, 0x1a4, 0x1bc and 0x1c8.
Chained scene and clump assignments leave no rows at the member stores, 0x1e0
and 0x238. All thirty-four retail row addresses match.

`ccGimFood::actRolling` keeps each yaw wrap on its guard's line, with no rows
at 0xec or 0x128, and clears both roll and both direction angles with one
chained assignment: retail has one row from 0x15c and none at 0x160, 0x164 or
0x168. All sixteen retail row addresses match.

`ccGimFood::main` advances a running spring in the `StepSpring` member inline
and starts a roll in the `SetRoll` member inline; the names are ours. Retail
covers the spring step, offsets 0x150 through 0x1c8, with one row, and each
roll start with one row from its stability store, 0x334 and 0x3ac, with none
at 0x338, 0x33c, 0x344, 0x364, 0x3b0, 0x3b4, 0x3b8 or 0x3d8. Each spring
start writes its four assignments on one line, as retail's single rows from
0x214 and 0x28c show, with none at 0x224, 0x230, 0x23c, 0x29c, 0x2a8 or
0x2b4; an inline with a zoom parameter materializes the zoom constant before
the count store. The idle spring draw assigns `spr_loop` in its test, with no
row at 0x200, and the sine sign flip keeps its negation on the guard's line,
with no row at 0x5b0. All eighty-two retail row addresses match.

`ccBoss03::Affect` reproduces all 38 retail row addresses with a short
half-HP clamp, as in the matched seed and killer-eye affect routines, and
the high-drive eligibility and PP threshold on one combined guard. The
original test order and the two flag stores remain unchanged. All 75
compiler-only functions, instructions, data, relocations, and raw symbol
entries remain exact; 18 compiler-private numbers change. Type-entry and
full-definition LCS increase to 9,792 and 9,764. Other debug comparison
metrics remain unchanged.

`Audio_control::SetData` reproduces all 28 retail row addresses with
short guards around the waveform and movie Kanji-array allocations. The
braced guards add rows at each array-length load. All 22 compiler-only
functions remain exact, and only debug sections change. Other debug
comparison metrics remain unchanged.

`SaveData_control::MainSaveData_control` reproduces all 23 retail row
addresses with a short negative-count increment arm, cleanup in its `else`,
and the switch break after the conditional. The early-break form adds rows
at the increment and branch. All 20 compiler-only functions, instructions,
data, relocations, and raw symbol entries remain exact; 26 compiler-private
numbers change. Type-entry and full-definition exact-position counts decrease
to 1,515 and 1,510. Other debug comparison metrics remain unchanged.

`SaveData_control::Slot_control` reproduces all 62 retail row addresses
with a short first arm in the slot-background selection, retaining the
braced `else`. The braced first arm adds rows at the background address
and branch. All 20 compiler-only functions remain exact, and only debug
sections change. Type-entry and full-definition exact-position counts
increase to 1,516 and 1,511. Other debug comparison metrics remain unchanged.

`SaveData_control::InfoWindow` reproduces all 22 retail row addresses
with a short nonempty-line display guard and an `else` break. A short
empty-line break alone retains the extra display-call row. The two string
lookups and loop termination remain unchanged. All 20 compiler-only functions,
instructions, data, relocations, and raw symbol entries remain exact;
only line tables and one compiler-private number change. Other debug
comparison metrics remain unchanged.

`ccThBBSCtrl::DrawWritingMsgPage` reproduces all 74 retail row addresses
with both text counters initialized in the `for` clause. A separate
`nkanji = 0` statement adds a row at the line-counter initialization.
The line counter still advances on every iteration, while the Kanji counter
advances only for populated entries. All 35 compiler-only functions,
instructions, data, relocations, and raw symbol entries remain exact;
only debug sections change. Other debug comparison metrics remain unchanged.

`Audio_control::StartStream` reproduces all 14 retail row addresses with
short guards around the preview-counter increment and access-mode assignment,
as with the matched short allocation guards in `SetData`. Braced bodies add
rows at the increment and mode constant. The threshold, increment order, and
independent tests remain unchanged. All 22 compiler-only functions,
instructions, data, relocations, and raw symbol entries remain exact;
only debug sections change. Other debug comparison metrics remain unchanged.

`SaveData_control::ResWindow` reproduces all 28 retail row addresses
with short texture-selection arms for the left, middle, and right border
pieces in each of its three drawing loops. Braced arms add 13 rows.
The loop counters, texture coordinates, and packet order remain unchanged.
All 20 compiler-only functions remain exact, and the raw object differs
only in its line table. Other debug comparison metrics remain unchanged.

`SaveData_control::~SaveData_control` writes each of its ten guarded deletes
on one line: retail has one row per member from +0x24 to +0x10c, and the
`menuWindow` delete's destructor call shares that row, with the closing brace
at +0x15c. All thirteen retail row addresses match. Relative source-line
spacing still differs; only line-table sections change.

`SaveData_control::SaveData` clears `pushflg` and `pushcnt` on one line
(retail's row at +0x64 covers both stores, then +0x6c), and writes the
`PacketFlg` set (+0x190) and the `SubCh` store (+0x320) as one-line guards.
All forty-nine retail row addresses match. Relative source-line spacing still
differs; only line-table sections change.

`SaveData_control::SetSavePar` declares its five ten-byte buffers in one
comma-separated declaration (retail's row at +0x2c covers all five
initializations, then +0xb8) and pairs `Str_LV` with `Str_TIME` (+0xd4, then
+0x114). Its four colour loops are one-line `for` statements, at +0x28c,
+0x364, +0x418 and +0x6b4, and the parody test is a cuddled `} else if`, whose
brace row at +0x304 also covers the test. The DWARF locals are unchanged. All
fifty-two retail row addresses match. Relative source-line spacing still
differs; only line-table sections change.

`ccBoss02::Pattern06` reproduces all 12 retail row addresses with a
cuddled `else if` chain for its mutually exclusive reset and acceleration
cases. Separate guards after early returns add rows at the later tests.
The distance thresholds, counter updates, and speed calls remain unchanged.
All 54 compiler-only functions, instructions, data, relocations, and raw
symbol entries remain exact; only line tables and five compiler-private
numbers change. Other debug comparison metrics remain unchanged.

`DUNGEON::DrawEff` reproduces all 26 retail row addresses with the
combined firefly eligibility guard already used by `SetRoom`. The nested
form adds a row at the time lookup. Type checks still precede the time
lookup, and the hack-state check still follows it when needed. All 54
compiler-only functions, instructions, data, relocations, and raw symbol
entries remain exact; only line tables and 27 compiler-private numbers
change. Other debug comparison metrics remain unchanged.

`ccBoss08::OnMagicCamera` reproduces all 19 retail row addresses with
the cuddled `else if` selection used by both matched boss08 sibling helpers.
The early-return form adds a row at the boss-camera guard. All 41
compiler-only functions remain exact, and only debug sections change.
Type-entry and full-definition LCS decrease to 9,789 and 9,761;
variable-owned type LCS and exact-position counts decrease to 2,225 and 475.
Other debug comparison metrics remain unchanged.

`WORLD::SetKeyObject` reproduces all 32 retail row addresses with
cuddled terrain-selection `else if` arms and a short final free-area break
guard. The separated layout adds rows at the later tests and branch.
The terrain-query order, 300-attempt limit, and object setup remain unchanged.
All 40 compiler-only functions remain exact, and only line-table sections
change. Other debug comparison metrics remain unchanged.

`WORLD::SetSubObject` reproduces all 33 retail row addresses with the
terrain-selection branch layout verified in `SetKeyObject`: cuddled
`else if` arms and a short final free-area break guard. The sub-object
flag tests and its hide-before-flatten order remain unchanged. All 40
compiler-only functions remain exact, and only line-table sections change.
Other debug comparison metrics remain unchanged.

`WORLD::SetBaseObject` reproduces all 31 retail row addresses with
the terrain-selection layout verified in the key- and sub-object routines:
cuddled `else if` arms and a short final free-area break guard. The terrain
queries, retry limit, `FOBJECT` allocation, and grid storage remain unchanged.
All 40 compiler-only functions remain exact, and only line-table sections
change. Other debug comparison metrics remain unchanged.

`WORLD::SetTreeObject` reproduces all 31 retail row addresses with
the terrain-selection layout verified in the other three placement routines:
cuddled `else if` arms and a short final free-area break guard. The terrain
queries, retry limit, tree object type, and grid storage remain unchanged.
All 40 compiler-only functions remain exact, and only line-table sections
change. Other debug comparison metrics remain unchanged.

`ccObjPartCreate0580::Ctrl` retains all 44 retail row addresses with
`return time < timeEnd ? 0 : 1` after the separate lifetime increment.
The conditional return removes two extra return-path rows, leaving one
extra at the comparison. Folding the increment into the expression changes
native instructions. All 39 compiler-only functions, instructions, data,
relocations, and raw symbol entries remain exact; only debug sections and
92 compiler-private numbers change. Type-entry and definition LCS increase
to 9,790 and 9,762, with exact-position counts of 1,517 and 1,512.
Variable-owned type LCS and exact-position counts increase to 2,226 and 476.
Other debug comparison metrics remain unchanged.

`ccMenuCtrl::PartyInMenuDisp` reproduces all 31 retail row addresses
with the face-name lookup assigned in its null guard, and `cnum` assigned
in the dependent character-parameter lookup. Both locals retain their
retail attributes. All 172 compiler-only functions, instructions, data,
relocations, and raw symbol entries remain exact; only debug sections and
138 compiler-private numbers change. Type-entry and definition LCS increase
to 9,793 and 9,765; exact-position counts decrease to 1,515 and 1,510.
Other debug comparison metrics remain unchanged.

`ccMenuCtrl::ItemStatusMenu` reproduces all 42 retail row addresses
with the member-assignment guard used by matched `ItemStatusMenuDisp`,
and short independent page clamps. The separate lookup test and braced
clamps add three rows. All 172 compiler-only functions, instructions,
data, relocations, and raw symbol entries remain exact; only line tables
and 128 compiler-private numbers change. Other debug comparison metrics
remain unchanged.

`ccMenuCtrl::ItemMenu` reproduces all 152 retail row addresses with
the short independent page clamps verified in `ItemStatusMenu`, and a
cuddled confirmation-handler `else if`. The braced clamps and separated
input branch add three rows. All 172 compiler-only functions remain exact,
and only debug sections change. Variable-owned type LCS decreases to 2,225;
other debug comparison metrics remain unchanged.

The float-position `ccSkillDamage` overload reproduces all 38 retail
row addresses with the position-copy guard and command-list `else if`
layout used by the matched float-position `ccSkillHold` overload. The
expanded first arm and separated list branch add three rows. All 54
compiler-only functions remain exact, and only debug sections change.
Other debug comparison metrics remain unchanged.

The character-target `ccSkillHold` overload reproduces all 36 retail
row addresses with the position-copy guard and command-list `else if`
layout verified in the float-position hold and damage overloads. Its direct
target effect for nonpositive ranges remains unchanged. All 54 compiler-only
functions remain exact, and only debug sections change. Other debug
comparison metrics remain unchanged.

The float-position `ccSkillRecovery` overload reproduces all 49
retail row addresses with the position-copy guard and command-list branch
layout verified in the matched hold and damage overloads. Recovery amounts,
heal effects, and scratchpad handling remain unchanged. All 54 compiler-only
functions remain exact, and only debug sections change. Type-entry and
definition LCS decrease to 9,792 and 9,764, while exact-position counts
increase to 1,516 and 1,511. Other debug comparison metrics remain unchanged.

The character-target `ccSkillRecovery` overload reproduces all 61
retail row addresses with the position-copy guard and command-list branch
layout verified in its float-position sibling. The direct-target fallback,
recovery amounts, heal effects, and scratchpad handling remain unchanged.
All 54 compiler-only functions remain exact, and only debug sections change.
Other debug comparison metrics remain unchanged.

The character-target `ccSkillModifyCondition` overload reproduces all
48 retail row addresses with the command-list `else if` layout verified in
its skill siblings, and a short area-condition bypass guard and `goto`.
The bypass order, common application block, failure feedback, and direct-target
path remain unchanged. All 54 compiler-only functions remain exact, and
only debug sections change. Other debug comparison metrics remain unchanged.

The character-target `ccSkillDamage` overload with an `acFlag`
reference reproduces all 70 retail row addresses with the position-copy and
command-list layouts verified in its skill siblings, plus a cuddled damage-rate
`else if`. Critical-hit handling, chat calls, declarations, and locals remain
unchanged. All 54 compiler-only functions remain exact, and only debug
sections change. Type-entry and definition LCS increase to 9,794 and 9,766;
variable-owned type LCS and exact-position counts decrease to 2,224 and 474.
Other debug comparison metrics remain unchanged.

`ccSkillDamage2` with an `acFlag` reference reproduces all 69 retail
row addresses with the position-copy, command-list, and damage-rate layouts
verified in its damage sibling, plus a cuddled direct-target fallback
`else if`. Target validation, critical-hit handling, chat calls, declarations,
and locals remain unchanged. All 54 compiler-only functions remain exact,
and only debug sections change. Type-entry and definition exact-position
counts increase to 1,519 and 1,514. Other debug comparison metrics remain
unchanged.

`ccCheckTargetConditionBySkill` reproduces all 50 retail row addresses
with short guarded returns in its 32 conditional cases and cuddled
parameter-type `else if` arms. The expanded layout adds 34 rows. Every
comparison, including the unordered floating-point speed tests, remains
unchanged, as do the class-specific parameter accesses and switch cases.
All 54 compiler-only functions remain exact, and only debug sections change.
Other debug comparison metrics remain unchanged.

`ccSkill::HealingSystem` reproduces all 21 retail row addresses with
short guarded character-target recovery calls and a short SP clamp. The
expanded arms add five rows. Both repeated target checks, parameterized
and normal recovery paths, SP use, and completion flags remain unchanged.
All 54 compiler-only functions remain exact, and only debug sections change.
Other debug comparison metrics remain unchanged.

`ccSkill::RecoverySystem` reproduces all 113 retail row addresses with
separate target-validity and dead-state guards, cuddled parameter-type
`else if` arms, short affect-call guards, and a short SP clamp. The separate
guards recover the target reload row; the compact arms remove five extras.
Condition resets, cure and sanity effects, resurrection checks, SP use, and
completion flags remain unchanged. All 54 compiler-only functions, instructions,
data, relocations, and raw symbol entries remain exact; only debug sections
and six compiler-private numbers change. Other debug comparison metrics
remain unchanged.

`ccSkill::ConditionModifySystem` reproduces all 20 retail row addresses with
separate target-validity, dead-state, count, and creator-eligibility guards.
These recover three missing rows. A short character-target affect-call guard,
a combined SP-eligibility guard, and a short SP clamp remove four extra rows,
following the matched healing and recovery systems. Both target checks, check
order, condition modification, SP use, and completion flags remain unchanged.
All 54 compiler-only functions, instructions, data, relocations, and raw symbol
entries remain exact; only debug sections and six compiler-private numbers
change. Other debug comparison metrics remain unchanged.

`ccSkill::ConvergenceSystem` reproduces all 85 retail row addresses with
cuddled timing and charge-state `else if` arms, unbraced multiline element
and sound calls, and a short guarded charge-effect update. These remove seven
extra rows. Putting the element and sound calls on their guard lines also
removes two retail call rows; their separate lines retain both. Timing,
repeated target checks, fragment tables, damage, and completion flags remain
unchanged. All 54 compiler-only functions remain exact, and only debug sections
change. Type-entry and full-definition exact-position counts each increase by
one, to 1,520 and 1,515; other debug comparison metrics remain unchanged.

`ccSkillEntryCheck` reproduces all eight retail row addresses with a
separate list-head assignment, a `while` traversal, and a short successful-match
return guard. This follows the traversal layout in `ccThSkillDelete` and
`ccSkillCheck`. The `for` form loses the initial branch and loop-condition rows;
the expanded return adds another. List order, pointer comparison, and return
values remain unchanged. All 54 compiler-only functions, instructions, data,
relocations, and raw symbol entries remain exact; only debug sections and nine
compiler-private numbers change. Other debug comparison metrics remain unchanged.

`ccSkill::FallSystem` reproduces all 70 retail row addresses with a
combined count/step guard and a short radius clamp, plus separate height/world
and effect-presence/deletion guards. The combined and short guards remove two
extra rows; the separate guards recover the world lookup and deletion-flag
load rows. The unordered floating-point height comparison, random trajectory,
spawn timing, damage, and completion flags remain unchanged. All 54
compiler-only functions, instructions, data, relocations, and raw symbol entries
remain exact; only line tables and five compiler-private numbers change.
Other debug comparison metrics remain unchanged.

`ccSkill::SummonsSystem` retains all 94 retail row addresses in order,
with two extra sound-switch `break` rows at +0x438/+0x454. Paired initialized
`DAMAGE`/`END` and `sp`/`FREE` declarations reproduce retail's shared initializer
rows while retaining local order. A short default-level guard, cuddled start
branch, short summon-variant selector and first camera arm remove six further
extra rows;
separate effect-presence and deletion guards recover the missing deletion-flag
load row. A conditional-expression level fallback changes native stores and
branches, so the two assignment arms remain. Summon timing, target checks,
effect generation, damage, and completion flags remain unchanged. All 54
compiler-only functions, instructions, data, relocations, and raw symbol entries
remain exact; only line tables and one compiler-private number change. All
aggregate debug comparison metrics remain unchanged because this table still
contains the two extra rows.

`ccSkill::TornadoSystem` reproduces all 59 retail row addresses with
initialized timing declarations, grouping `TC1` through `TC9` in three
consecutive triples. Each initializer retains the preceding timing value and
`LAG` dependency, and all local names, types, and declaration order remain
unchanged. This removes six extra initializer rows. Cuddled start/damage
`else if` arms remove two more extras, and separate blur-time and camera-range
guards recover the missing camera-call row. Target checks, effects, damage,
and completion flags remain unchanged. All 54 compiler-only functions,
instructions, data, relocations, and raw symbol entries remain exact; only
debug sections and five compiler-private numbers change. Other debug
comparison metrics remain unchanged.

`ccSkill::UpheavalSystem` retains 73 of 80 retail row addresses in order,
with none extra. One initialized declaration groups the timing variables,
retaining their order and dependencies. This removes six extra initialization
rows. A cuddled start branch, four short pillar-index guards, and three short
radius-selection arms remove eleven further extras. Separate first-stage and
creator-cleanup guards recover the missing creator-load row. The seven missing
rows at +0x1e0/+0x1e4/+0x1ec/+0x1f0/+0x1f8/+0x1fc/+0x204 remain in the
`UpheavalGeneratorIndex` inline call. Replacing that call with m2c's direct
switch changes native code (99.57386% compiler-only comparison), so the helper
remains. Timing, target checks, pillar placement, damage, and completion flags
remain unchanged. All 54 compiler-only functions, instructions, data,
relocations, and raw symbol entries remain exact; only line tables and one
compiler-private number change. All aggregate debug comparison metrics remain
unchanged because this table still lacks the seven inline-call rows.

`ccSkill::Main` reproduces all 89 retail row addresses with a short
initial end-flag return, a separate type-eligibility guard before the creator
check, cuddled dispatcher `else if` arms, and a combined default creator-cleanup
guard. The separate guard recovers the creator-check row; the short and
combined guards and branch layout remove four extras. The signed end-flag
cast, check order, repeated target validation, animation processing, skill
selection, hold application, and completion behavior remain unchanged.
All 54 compiler-only functions remain exact, and only debug sections change.
Other debug comparison metrics remain unchanged.

`_ccSkillRequest` reproduces all 74 retail row addresses with separate
physical- and magic-defense rejection guards using the existing exit label,
nested attribute/random checks, a combined target-type eligibility guard,
and a cuddled boss-type branch. Short word-play and affect-flag guards remove
extra action rows. The existing `sf` local holds the target-effect flag before
`effSkillStart`; its later creator-status value is selected as `type == 2 ? 9 : 1`
only in the branch that uses it. Moving a default initializer to the declaration
changes native code, while merely wrapping the effect call does not recover its
missing row. Request order, target checks, SP consumption, effects, resistance
comparisons, and random sampling remain unchanged. All 54 compiler-only
functions, instructions, data, relocations, and raw symbol entries remain exact;
only debug sections and ten compiler-private numbers change. Type-entry and
full-definition LCS each decrease by one, to 9,793 and 9,765; their exact-position
counts each decrease by six, to 1,514 and 1,509. Variable-owned type LCS increases
by two, to 2,226, and its exact-position count increases by four, to 478. Other
debug comparison metrics remain unchanged.

`ccSkill::ccSkill` reproduces all 37 retail row addresses with a short
eight-entry effect-pointer clear loop and short list-head/tail guards. The
expanded loop adds separate store and closing rows, and the expanded list
guards each add a store row. The short loop layout follows the verified
single-line loops in `ccThDemo` and `ccThToppage`; retail row comparison verifies
it here as well. Initialization order, vector operations, list insertion, entry
count, and effect-element setup remain unchanged. All 54 compiler-only functions
remain exact, and only debug sections change. Other debug comparison metrics
remain unchanged.

`ROOTTOWN03::~ROOTTOWN03` reproduces all ten retail row addresses with
a short three-entry water-animation deletion loop. The expanded loop adds
rows at +0x7c for deletion and +0x94 for the closing boundary. The town01 and
town02 destructors confirm the same three-animation ownership and deletion
order; their source layouts remain separate. Background clumps, texture chunk,
airship cleanup, and base destruction remain unchanged. All ten compiler-only
functions remain exact, and only debug sections change. Other debug comparison
metrics remain unchanged.

`UngzipTh` reproduces all eleven retail row addresses with a short
parameter-polling wait loop and its `Breath(1)` call on the same row. The expanded
loop adds rows at +0x30 for the call and +0x40 for the closing boundary. The
decode guard keeps its separate rows. Thread name and mask setup, repeated
parameter reads, decoder selection, and completion reset remain unchanged.
All sixteen compiler-only functions remain exact, and only debug sections change.
Other debug comparison metrics remain unchanged.

`ccAI::CheckItemList` reproduces all eleven retail row addresses with
separate category and item-ID guards, an unbraced lookup loop, and an unbraced
successful-return arm. The separate ID check recovers the missing row at +0x4c;
the unbraced layout removes the extra loop-closing row at +0x68 while preserving
the return row at +0x58. Item-ID decoding, character inventory selection,
forty-entry traversal, category/ID check order, signed quantity return, and
zero fallback remain unchanged. All 170 compiler-only functions, instructions,
data, relocations, and raw symbol entries remain exact; only debug sections
and eighteen compiler-private numbers change. Type-entry and full-definition
LCS each increase by two, to 9,795 and 9,767; their exact-position counts each
increase by two, to 1,516 and 1,511. Other debug comparison metrics remain unchanged.

`ccAI::SearchItemListBySkill` reproduces all twelve retail row addresses
with the shifted category assigned to `m` inside `CheckUsableItem`, followed by
a separate item-presence guard. The result combines `m` directly with the item ID,
following the category-assignment pattern in `CheckItemList2`. This removes the
extra shift row at +0x58 and recovers the item-presence row at +0xa8. Assigning
the unshifted category inside the argument changes the inlined check's code;
the shifted-category spelling retains all native instructions, including the
existing handwritten instruction. Inventory selection, forty-entry traversal,
usable categories, presence checks, skill comparison, first-match return, and
failure value remain unchanged. All 170 compiler-only functions, instructions,
data, relocations, and raw symbol entries remain exact; only debug sections and
sixteen compiler-private numbers change. Type-entry and full-definition LCS each
decrease by one, to 9,794 and 9,766; other debug comparison metrics remain unchanged.

`ccAI::CheckBuffSkillListNum` reproduces all twelve retail row addresses
with the skill-list read assigned to `j` in the nonempty-entry guard, followed
by a separate 178–180 exclusion guard. The combined read/guard removes the
extra row at +0x54; the separate exclusion recovers the missing row at +0x60.
The existing unsigned range test, skill-type check, count increment, twenty-entry
traversal, inventory selection, and local declarations remain unchanged.
All 170 compiler-only functions, instructions, data, relocations, and raw symbol
entries remain exact; only debug sections and twenty-one compiler-private
numbers change. Type-entry and full-definition LCS each decrease by two, to
9,792 and 9,764; their exact-position counts each increase by five, to 1,521 and
1,516. Other debug comparison metrics remain unchanged.

`ccAI::SearchItemListByDebuff` retains eleven of twelve retail row
addresses with a separate item-presence guard after usable-category validation.
This recovers +0xa0; +0xc4 at the item-parameter lookup remains missing, and the
extra category-shift row at +0x4c remains. Assigning the shifted category to `m`
and then combining the item ID into that local, either inside the usability
argument or through a standalone assignment, swaps argument registers and
reduces compiler-only matching to 99.45946%. The original category computation
and encoded-ID expression therefore remain. Inventory selection, forty-entry
traversal, category and presence checks, skill-type mask, and return values remain
unchanged. All 170 compiler-only functions, instructions, data, relocations, and
raw symbol entries remain exact; only debug sections and thirteen compiler-private
numbers change. All aggregate debug comparison metrics remain unchanged because
this table still has one missing and one extra row.

`ccAI::CheckHealingSchedule` reproduces all twelve retail row addresses
with eight short guarded returns, following the matched `CheckSchedule` sibling.
The expanded arms add one return row per lookup. Receiver ID handling, each
sixteen-message search, the eight request classes and their priority order,
and the zero fallback remain unchanged. All 170 compiler-only functions remain
exact, and only line tables change. Other debug comparison metrics remain unchanged.

`ccAISystem::AddEntry` reproduces all 25 retail row addresses with a
short capacity return and separate entry-presence and ID-equality guards.
The short return removes the extra row at +0x10; the nested ID check recovers
+0x70. Empty-slot selection, retry-label behavior, 15-bit ID wrapping, message
buffer initialization, entry ordering, counters, and return values remain
unchanged. All 170 compiler-only functions, instructions, data, relocations,
and raw symbol entries remain exact; only debug sections and eight
compiler-private numbers change. Other debug comparison metrics remain unchanged.

`ccAI::CheckBossEntry` reproduces all fourteen retail row addresses
with a short first target-mask arm and a separate list-head assignment followed
by a `while` traversal. The short arm removes extra assignment/closing rows
at +0x0c/+0x10; the traversal recovers initial and repeated test rows at
+0x20/+0x70. Target-mask values, command-list order, boss and entry-root tests,
first-match break, next-command lookup, and result remain unchanged.
All 170 compiler-only functions, instructions, data, relocations, and raw symbol
entries remain exact; only line tables and one compiler-private number change.
Other debug comparison metrics remain unchanged.

`ccAISystem::CalcEstimateDamage` reproduces all nineteen retail row
addresses with an unbraced first accumulation arm, a short initial index clamp,
and dependent `--i`/wraparound and `++c`/limit guards. These remove five extra
closing, clamp, and counter-check rows. The full-history and time-window paths,
message and pointer comparisons, signed accumulation, unsigned delivery-time
comparison, backward scan order, wraparound, and sixteen-entry bound remain
unchanged. All 170 compiler-only functions remain exact, and only debug sections
change. Type-entry and full-definition LCS each decrease by one, to 9,791 and
9,763; their exact-position counts each decrease by one, to 1,520 and 1,515.
Other debug comparison metrics remain unchanged.

`ccAISystem::SearchHistoryMessage` reproduces all seventeen retail row
addresses with short successful-return guards, a short initial index clamp,
and dependent `--i`/wraparound and `++c`/limit guards. These remove six extra
return, clamp, and counter-check rows, following the matched damage-estimate
scan. Full-history and time-window selection, unsigned delivery-time comparison,
first-match behavior, backward traversal, wraparound, and sixteen-entry limit
remain unchanged. All 170 compiler-only functions remain exact, and only debug
sections change. Type-entry and full-definition exact-position counts each
increase by two, to 1,522 and 1,517; other debug comparison metrics remain unchanged.

`ccAISystem::SearchHistoryMessageP` reproduces all nineteen retail row
addresses with separate name/parameter and optional-pointer guards in both
scan paths, short successful returns and initial clamp, and dependent
`--i`/wraparound and `++c`/limit guards. These recover the pointer checks at
+0x40/+0xc8 and remove six extra return, clamp, and counter-check rows, following
the matched unfiltered history search. Null-pointer wildcard behavior, lookup
order, unsigned delivery-time comparison, backward traversal, wraparound,
sixteen-entry limit, and return pointers remain unchanged. All 170 compiler-only
functions, instructions, data, relocations, and raw symbol entries remain exact;
only line tables and eight compiler-private numbers change. Other debug comparison
metrics remain unchanged.

`ccAI::ChatMessageAccept`, `ChatMessageEnteredField`, and
`ChatMessageVictory` each reproduce all eleven retail row addresses with
separate party/random guards and short first two weighted-choice arms. The
choices follow the matched `ChatMessageReencounter` sibling. Each separate
random gate recovers +0x2c; the short choices remove four extra assignment and
closing rows. Random-call order, the distinct seven-of-eight acceptance/field
and one-of-four victory gates, 60/90 thresholds, message-index accessor, and
chat APIs remain unchanged. All 170 compiler-only functions, instructions,
data, relocations, and raw symbol entries remain exact; only debug sections
and seven compiler-private numbers change. Type-entry and full-definition
exact-position counts each decrease by two, to 1,520 and 1,515; other debug
comparison metrics remain unchanged.

`ccAI::CheckHealHpSkill` reproduces all 23 retail row addresses with
separate nonempty-entry, healing-range, and cost guards. The existing `j`
read belongs in the nonempty-entry guard, followed by the retained
`sid = SkillAt(sl, i)` access. This removes the extra comparison row at +0x64
and recovers the range/cost rows at +0x70/+0x90. `j` now participates in the
guard, so its old unused comment is removed; all local declarations and debug
records remain intact. The unsigned range test, switch values, cost check,
maximum-healing selection, and twenty-entry traversal remain unchanged.
All 170 compiler-only functions, instructions, data, relocations, and raw symbol
entries remain exact; only debug sections and twenty-one compiler-private
numbers change. Type-entry and full-definition exact-position counts each
decrease by one, to 1,519 and 1,514; other debug comparison metrics remain unchanged.

`ccAI::FollowBeacon` reproduces all 22 retail row addresses with a short
unfinished-route landmark guard and separate `moveFlag`/`runFlag` stores in
place of the combined `SetBodyMoveRun` call. The short guard removes +0x78;
the separate stores recover +0x10c. Both native bitfield updates remain exact.
Arrival-distance comparison, destination lookup, route completion, marker
selection, area test, random wait calculation, and action-state updates remain
unchanged. All 170 compiler-only functions, instructions, data, relocations,
and raw symbol entries remain exact; only debug sections and twenty-three
compiler-private numbers change. Type-entry and full-definition LCS each
increase by two, to 9,793 and 9,765; their exact-position counts increase by
one, to 1,520 and 1,515. Variable-owned type LCS and exact-position counts each
decrease by one, to 2,225 and 477. Other debug comparison metrics remain unchanged.

`ccAI::CheckHealSkillOtherSPC` reproduces all 21 retail row addresses
with separate dead-state/condition and skill-mask/schedule guards, plus short
initial failure and item-fallback returns. The nested checks recover +0x9c/+0xec;
the short returns remove +0x3c/+0x144. Party-size gating, self exclusion,
condition-check order, scheduled-healing exclusion, HP threshold, item fallback,
shared result flag, and candidate traversal remain unchanged. All 170
compiler-only functions, instructions, data, relocations, and raw symbol entries
remain exact; only line tables and one compiler-private number change.
Other debug comparison metrics remain unchanged.

`ccAI::AttackTarget` reproduces all 39 retail row addresses with short
normal-attack-stop and target-clear guards, plus cuddled beacon-retry and
fellow-attack `else if` arms. These remove five extra action and branch rows.
Confusion/charm target rules, party return commands, delayed-message order,
virtual action checks, navigation, distance tests, and player/fellow attack
dispatch remain unchanged. All 170 compiler-only functions remain exact, and
only debug sections change. Type-entry and full-definition exact-position
counts each decrease by one, to 1,519 and 1,514; other debug comparison metrics
remain unchanged.

`ccAI::SearchDebuffUnusedEnemy` and `ccAI::SearchBuffUnusedFellow` recover
+0x1c8 by separating the caution-range guard from the nearest-distance guard.
They retain 30 of 31 and 31 of 32 retail row addresses, respectively; both
still lack the repeated traversal-test row at +0x208 and have extra rows at
+0x7c (position update) and +0x94 (initial null guard). Comparison with their
shared traversal and position setup preserves the existing scratch allocator,
local layout, candidate links, line-of-sight rejection, and distinct dead-state
checks. Combining `zOfst` assignment with its position update removes +0x7c
without changing instructions, but loses the retail stack-location record for
`zOfst`; retain the separate statements. Combining root assignment with the
initial guard changes pointer registers. A `while` traversal with explicit
advances also changes native code; wrapping the existing `for` header does
not recover +0x208. All 170 compiler-only functions, native sections,
relocations, and raw symbol entries remain exact. Only debug sections and
21 compiler-private numbers change, and the data audit passes. Type-entry
and full-definition exact-position counts each increase by one, to 1,520
and 1,515; every other top-level debug comparison metric remains unchanged.

`ccAI::SearchItemListByBuff` recovers +0xa0 and +0xf0 with separate
item-presence and skill-ID exclusion guards. It retains thirteen of fourteen
retail row addresses, lacking the item-parameter lookup row at +0xc4 and
keeping an extra category-shift row at +0x50. The adjacent
`ccAI::SearchItemListByMagicAttack` recovers +0xa0 with the same separate
item-presence guard, following the matched skill search and the improved
debuff search. It retains eleven of twelve retail rows, lacking +0xc4 and
keeping extra rows at +0x4c and +0x100. A short magic-success guard loses the
retail +0xf0 row, while an unbraced return adds no benefit; retain the ordinary
braced success guard. Inventory lookup, forty-entry traversal, category and
presence tests, buff exclusions, magic classification, and return values stay
unchanged. All 170 compiler-only functions, native sections, relocations, and
raw symbol entries remain exact. Only debug sections and fourteen
compiler-private numbers change, and the data audit passes. Every top-level
debug comparison metric remains unchanged because both tables remain partial.

`ccAI::DebuffForUnusedEnemy` and `ccAI::BuffForUnusedFellow` each
reproduce all 22 retail row addresses with short skill/item-selection guards,
short missing-target and duplicate-message returns, and a cuddled item-dispatch
`else if`. These remove the same six extra rows in each function: +0xac,
+0x1a4, +0x1cc, +0x288, +0x358, and +0x408. The short guards follow the
verified layout in the matched AI chat and scheduling routines. Skill-cost
eligibility, item precedence, target selection, history/queue suppression,
message classes, delay, sender/receiver IDs, and return values remain unchanged.
All 170 compiler-only functions remain exact, and only debug sections change;
native data, relocations, raw symbol entries, and private names remain exact.
Row-PC agreement rises to 3,444 of 4,397 tables. Type-entry and full-definition
exact-position counts each decrease by one, to 1,519 and 1,514; every other
top-level debug comparison metric remains unchanged.

`ccAI::ChatMessageAttack` reproduces all 33 retail row addresses with
separate skill/type and attribute-validity guards, short attack-counter and
minimum-damage clamps, and a cuddled fatal/small-damage `else if`. The nested
guards recover +0x78/+0xa8; the clamps and branch layout remove
+0x50/+0x148/+0x230. The other random-choice `else if` arms retain their
separate lines. Negative-damage rejection, counter cycling, party gating,
attribute-guard suppression, HP-derived thresholds, random-call order, message
selection, and return behavior remain unchanged. All 170 compiler-only
functions, native sections, relocations, and raw symbol entries remain exact.
Only debug sections and six compiler-private numbers change, and the data
audit passes. After integrating the concurrent list-node destructor recovery,
row-PC agreement rises to 3,446 of 4,397 tables. The attack-message change
reduces type-entry and full-definition LCS by one, to 9,784 and 9,758; their
exact-position counts each decrease by one, to 1,524 and 1,519. Every other
top-level debug comparison metric remains unchanged from that upstream state.

`ccAI::ChatMessageAttackTarget` reproduces all 37 retail row addresses
with short initial rejection and fallback-target guards, the fallback assignment
inside its null test, a separate character-ID guard after the skill-count test,
and a cuddled level-gap `else if`. These recover +0x1a8 and remove the extra
+0x64/+0x214/+0x21c/+0x314 rows. The matched attack-message routine provides
the short-guard and branch-layout comparison. Party gating, target-type checks,
attribute-follow choice, crowd and condition-message priorities, fallback target,
level-gap comparisons, random-call order, and message/result selection remain
unchanged. All 170 compiler-only functions, native sections, relocations, and
raw symbol entries remain exact. Only debug sections and seven compiler-private
numbers change, and the data audit passes. Row-PC agreement rises to 3,447 of
4,397 tables; every other top-level debug comparison metric remains unchanged.

`ccAI::ChatMessageDamage` retains all 25 retail row addresses with one
extra row at +0x36c between the final max-HP assignment and low-HP threshold
test. Separate party/counter guards recover +0x60. Short counter and minimum-
damage clamps and cuddled fatal/small-damage and cancellation `else if` arms
remove +0x44/+0xb4/+0x19c/+0x53c, following the matched attack-message routine.
The ordinary-damage `else if` must retain its separate line: cuddling it loses
retail +0x28c without removing +0x36c. Moving the final `max` assignment into
its dependent threshold expression changes native code to 99.42077%; retain
the standalone assignment. Counter cycling, party eligibility, damage tiers,
random-call order, message choices, low-HP scheduling, and cancellation remain
unchanged. All 170 compiler-only functions, native sections, relocations, and
raw symbol entries remain exact. Only debug sections and six compiler-private
numbers change, and the data audit passes. This partial improvement leaves
all top-level debug comparison metrics unchanged. After integrating the
concurrent layer, message, save-data, enemy and boss recoveries, 3,458 of
4,397 row-PC tables agree.

`ccAI::CheckSkillOtherSPC` reproduces all 34 retail row addresses with
separate dead-state, condition, skill-mask, and scheduling guards, plus short
party-size, skill-success, and item-fallback returns. The matched
`CheckHealSkillOtherSPC` sibling provides the eligibility structure. Nested
guards recover +0xb8/+0xf4/+0x1a4; short returns remove the extra
+0x48/+0x240/+0x24c/+0x358 rows. Party iteration, self exclusion, the special
dead-state value 5, condition-check order, skill-type/mask mapping, healing
schedule exclusion, skill-cost test, item fallback, and shared result flag
remain unchanged. All 170 compiler-only functions, native sections,
relocations, and raw symbol entries remain exact. Only debug sections and
two compiler-private numbers change, and the data audit passes. Row-PC
agreement rises to 3,459 of 4,397 tables; every other top-level debug
comparison metric remains unchanged.

`ccAI::SearchHealSkill` reproduces all 34 retail row addresses with
paired initialized declarations for `thp`/`mhp` and `m`/`n`/`result`, a
separate healing-amount guard before the cost check, a cuddled insufficient-
healing `else if`, and short final selection guards. The `n` initializer
still reads the initialized `m`, preserving the stack dependency and recorded
declaration order. The declarations remove +0x38/+0x4c; the cost guard
recovers +0x110; the branch and final guards remove
+0x150/+0x18c/+0x190/+0x1a4. Skill-list traversal, healing tiers, SP cost
eligibility, tie handling, sufficient-heal priority, fallback selection, and
return values remain unchanged. All 170 compiler-only functions, native
sections, relocations, raw symbol entries, and this function's complete retail
local records remain exact. Only debug sections and twenty compiler-private
numbers change, and the data audit passes. This healing-selection change adds
one matching row-PC table without changing any other top-level metric. After
integrating the concurrent area, lattice, model, enemy, gimmick-box and boss
recoveries, 3,473 of 4,397 row-PC tables agree. The model recovery also places
`STATICMODEL::GetPos` at its retail source lines, raising byte-exact tables to 42.

`ccAI::UseItem` reproduces all 31 retail row addresses with short failure
guards sharing the cancellation block, following the matched `UseSkill`
sibling. Separate usable-category, inventory, target, and revival checks
recover +0x78/+0xc0/+0x138/+0x14c. A short action/target-clear guard removes
+0x2f0. Merely wrapping the compound eligibility condition or cuddling its
`else` changes none of these row addresses. Condition order, item consumption,
revival exception, category/result switch, command cancellation, target reset,
and virtual action test remain unchanged. All 170 compiler-only functions,
native sections, relocations, raw symbol entries, and this function's complete
retail local records remain exact. Only debug sections and eleven compiler-
private numbers change, and the data audit passes. With the concurrent system
and boss recoveries integrated, row-PC agreement reaches 3,479 of 4,397 tables.
Type-entry/full-definition LCS are 9,786/9,759, with 1,528/1,523 at their
original positions; variable-owned type LCS/position counts are 2,224/476.
The system source edits shift both mipmap setters' absolute source lines,
reducing byte-exact tables to 40; their row addresses and relative lines
remain exact. Other top-level metrics remain unchanged from the preceding
verified contribution.

`ccAI::ChatMessageModify` reproduces all 47 retail row addresses with
cuddled placeholder `else if` arms and short guards for the supplied name,
first argument, and second argument copies. The branch boundaries remove
+0xb8/+0x138/+0x1b0; the short copy guards remove
+0xcc/+0xdc/+0x14c/+0x15c/+0x1c4/+0x1d4. Placeholder recognition, party-name
fallbacks, space fallbacks, pointer/count traversal, the 79-character stop test,
and final terminator remain unchanged. All 170 compiler-only functions, native
sections, relocations, raw symbol entries, and private names remain exact;
only debug sections change. The integrated build and data audit pass. With
the concurrent target-selector and boss-eight recoveries, row-PC agreement
reaches 3,487 of 4,397 tables. Variable-owned type LCS decreases by one, to
2,223; all other top-level debug metrics remain unchanged from the preceding
verified contribution.

`ccAI::Brains` reproduces all 44 retail row addresses with short mode,
body-pointer, target-direction, party-command, and detour-counter guards. The
existing `GetBodyPtr` assignment stays inside its null test. The dead-state
4/5 branch tests `GhostOf` separately and sends non-ghosts to the existing
`skip` path, recovering +0x1b8. The short guards remove
+0x24/+0x34/+0x3c/+0x88/+0x14c/+0x158/+0x2d4. Movement measurements,
talking override, message registration/reading, party command/default skill
mask, alive/ghost mode transitions, manual/area dispatch, message sending,
counters, and the existing result behavior remain unchanged. All 170
compiler-only functions, native sections, relocations, raw symbol entries,
and this function's complete retail local records remain exact. Only debug
sections and twenty-six compiler-private numbers change, and the data audit
passes. Row-PC agreement rises to 3,488 of 4,397 tables; every other top-level
debug comparison metric remains unchanged.

`ccAI::LeavePlayer` reproduces all 49 retail row addresses with separate
move/run stores at all three stop sites, as in matched `FollowBeacon`, and a
separate action guard after the start-distance test. The existing `dd` first
holds the `atan2f` result before conversion through `angle`, preserving both
retail local records. These recover +0x64/+0x110/+0x254/+0x320/+0x35c. A short
final direction-copy guard removes +0x3a8. Target validation, duplicate position
copy, heading arithmetic, movement-distance thresholds, dungeon pathfinding,
stop/start decisions, and direction writes remain unchanged. All 170 compiler-
only functions, native sections, relocations, raw symbol entries, and this
function's complete retail local records remain exact. Only debug sections
and twenty-three compiler-private numbers change, and the data audit passes.
After integrating the concurrent movie and boss-one recoveries, row-PC
agreement reaches 3,496 of 4,397 tables. Combined type-entry/full-definition
LCS are 9,786/9,759, with 1,526/1,521 at their original positions; relative to
the preceding verified contribution, order counts are unchanged and position
counts decrease by two. Other top-level metrics remain unchanged.

`ccAI::ChatCommandHealPlz` reproduces all 21 retail row addresses with
short skill-mask, condition, active-skill, scheduling, and first-time guards.
The existing `InBattle(game)` accessor separates its load from the battle-mode
comparison, recovering +0xc4; the short guards remove
+0x24/+0x7c/+0x98/+0xb0/+0x18c. Eligibility order, normal/battle healing
dispatch, self/skill flags, command reset, first-time clear, and result behavior
remain unchanged. All 170 compiler-only functions, native sections, relocations,
raw symbol entries, and this function's complete retail local records remain
exact. Only debug sections and one compiler-private number change, and the
data audit passes. Row-PC agreement rises to 3,497 of 4,397 tables. Type-entry
and full-definition LCS each increase by one, to 9,787 and 9,760; exact-position
counts each decrease by five, to 1,521 and 1,516. Other top-level debug metrics
remain unchanged.

`ccAI::SearchItemListByHeal` reproduces all 33 retail row addresses with
a separate item-presence guard, short healing-tier returns, a separate special-
item ID guard after the category test, and an unbraced traversal body following
matched `CheckItemList`. The nested guards recover +0xc0/+0x250; the returns
and traversal remove +0x18c/+0x1c0/+0x1cc/+0x1ec/+0x220/+0x22c/+0x27c/+0x290.
Inventory selection, forty-entry order, usable-category/presence tests, encoded
item ID, healing-type mask, tier thresholds, special-item fallback, and last-
item result remain unchanged. All 170 compiler-only functions, native sections,
relocations, raw symbol entries, and this function's complete retail local
records remain exact. Only debug sections and fifteen compiler-private numbers
change, and the data audit passes. Row-PC agreement rises to 3,498 of 4,397
tables. Type-entry and full-definition LCS each increase by one, to 9,788 and
9,761; every other top-level debug metric remains unchanged.

`ccAI::UseSkill` reproduces all 35 retail row addresses with separate
player/fellow type guards and result/command guards in both alive and revival
paths. These recover +0xb8/+0x114/+0x180/+0x1dc. Short skill-range, action,
follow-up, strategy-cancellation, and target-clear guards, plus the cuddled
revival `else if`, remove
+0x40/+0x70/+0xf0/+0x100/+0x14c/+0x1b8/+0x1c8/+0x254/+0x2a0. Target validation,
revival exception, virtual skill calls, follow-up behavior, command reset,
strategy update, cancellation, and result handling remain unchanged. All 170
compiler-only functions, native sections, relocations, raw symbol entries,
and this function's complete retail local records remain exact. Only debug
sections and eleven compiler-private numbers change, and the data audit passes.
Row-PC agreement rises to 3,499 of 4,397 tables. Type-entry and full-definition
exact-position counts each increase by three, to 1,524 and 1,519; every other
top-level debug metric remains unchanged.

`ccAISystem::SendMessage` retains all 34 retail row addresses with one
extra sender-load row at +0x24. Short receive-success guards and the history
wrap reset, plus an unbraced normal-priority broadcast traversal, remove
+0xfc/+0x1d8/+0x228/+0x230/+0x308/+0x388. The priority broadcast keeps its
braced loop because retail retains that boundary. A short due-time return
loses retail +0x38 without removing +0x24. Moving the sender assignment into
the lookup argument changes native code to 99.14226%; retain its original
position and the existing labelled provisional sender-slot lookup. Delivery
time gating, sender validation, priority/broadcast routing, receive order,
history copy/wrap, message clearing, and result handling remain unchanged.
All 170 compiler-only functions, native sections, relocations, raw symbol
entries, private names, and this function's complete retail local records
remain exact; only debug sections change. The integrated build and data audit
pass. After the concurrent packet-allocator recovery, 3,503 of 4,397 row-PC
tables agree. Combined type-entry/full-definition exact-position counts are
1,525/1,520, each up one from the preceding verified contribution; variable-
owned exact positions increase by two, to 478. Other top-level metrics remain
unchanged.

`ccAI::ChatMessageNeutral` reproduces all 67 retail row addresses with
a short initial rejection, a cuddled low-HP cancellation `else if`, preincrement
inside each retry-limit guard, and short 60/90 message-choice arms following
matched `ChatMessageReencounter`. These remove
+0x40/+0x234/+0x348/+0x4f4/+0x764/+0x768/+0x77c/+0x780. Battle/manual/party
gating, healing-message scheduling, character-specific choices, random-call
order, retry limit, fallback member, level/equipment comparisons, turn vectors,
message selection, and returns remain unchanged. All 170 compiler-only
functions, native sections, relocations, raw symbol entries, private names,
and this function's complete retail local records remain exact; only debug
sections change. The combined build and data audit pass. The neutral-chat
change reduces type-entry/full-definition LCS by two and exact positions by
one. After integrating the concurrent animation-controller recovery, 3,507 of
4,397 row-PC tables agree, with LCS counts 9,784/9,757 and exact positions
1,523/1,518. Other top-level metrics remain unchanged from the preceding
verified contribution.

`ccSkillDamageValue` reproduces all 66 retail row addresses with a short
invalid/dead-target return and cuddled attribute, job-multiplier, and magic-type
`else if` arms. These remove
+0x5c/+0xdc/+0x198/+0x1b8/+0x1e8/+0x21c/+0x26c/+0x284/+0x29c. Attribute
critical/guard flags, damage-rate selection, base-damage calculation, job masks,
multiplier priority, skill-ID cases, and arithmetic remain unchanged. All 170
compiler-only functions, native sections, relocations, raw symbol entries,
private names, and this function's complete retail local records remain exact;
only debug sections change. Row-PC agreement rises to 3,508 of 4,397 tables.
Type-entry and full-definition LCS each increase by one, to 9,785 and 9,758;
exact-position counts each increase by two, to 1,525 and 1,520. Every other
top-level debug metric remains unchanged.

`ccAI::ManualControl` reproduces all 88 retail row addresses with separate
move/run stores at all three stop sites, following matched `LeavePlayer`.
These recover +0x84/+0x1c8/+0x2d8. The first `MoveP2P` result is assigned to the
existing `dd` inside its distance guard, removing +0x190 while keeping its
retail record. A short landmark increment, cuddled transfer `else if` arms,
and a short party-removal guard remove +0x28c/+0x35c/+0x3ec/+0x484/+0x494.
Remote-command dispatch, heading conversion, path markers, distance thresholds,
transfer and party actions, transparency/cloak changes, collision enabling,
and remote flags remain unchanged. All 170 compiler-only functions, native
sections, relocations, raw symbol entries, and this function's complete retail
local records remain exact. Only debug sections and twenty-four compiler-
private numbers change, and the data audit passes. Row-PC agreement rises to
3,509 of 4,397 tables. Type-entry and full-definition LCS each decrease by four,
to 9,781 and 9,754; exact-position counts each increase by two, to 1,527 and
1,522. Other top-level metrics remain unchanged.

`ccAI::ResurrectSPC` retains all 33 retail row addresses with one extra
row at +0x4f8 for the return after delegated message sending. Separate dead-
state/solution and helper-presence/result-choice guards recover +0x240/+0x3c0.
Short self/eligibility returns, first-time clears and message-class selection,
plus an unbraced party traversal, remove
+0x34/+0x1d0/+0x35c/+0x374/+0x408/+0x410/+0x5fc/+0x614/+0x628. The existing
independent delegation return remains pending source evidence for its boundary.
Skill/item eligibility, party order and self exclusion, revival-state tests,
solution suppression, skill precedence, delegation/random choice, message
classes and IDs, item fallback, first-time handling, and result behavior remain
unchanged. All 170 compiler-only functions, native sections, relocations, raw
symbol entries, and this function's complete retail local records remain exact.
Only debug sections and one compiler-private number change, and the data audit
passes. Every top-level debug comparison metric remains unchanged because the
table still has one extra row.

`ccAI::FollowTarget` retains all 63 retail row addresses with one extra
row at +0x3b4 for the territory-distance call. Separate move/run stores at four
stop sites recover +0x214/+0x390/+0x408/+0x54c, following matched `LeavePlayer`
and `FollowBeacon`. A separate skill-ID guard and short nested detour/direction
copy recover +0x314 and remove +0x320. Short inner detour assignments and
cuddled outer detour `else if` tests remove +0x298/+0x2a0/+0x2b4/+0x2c4/+0x2e0.
Making the territory stop a cuddled `else if` after the earlier stop/return
changes no row addresses, so the independent early-return checks remain.
Target validation, coordinate transforms, heading and distance calculations,
pathfinding, obstacle detours, counter thresholds, direction writes, and
mode-specific stop/start/run decisions remain unchanged. All 170 compiler-only
functions, native sections, relocations, raw symbol entries, and this function's
complete retail local records remain exact. Only debug sections and twenty-three
compiler-private numbers change, and the data audit passes. Type-entry and
full-definition LCS each increase by four, to 9,784 and 9,757; exact-position
counts each decrease by one, to 1,527 and 1,522. Other top-level metrics remain
unchanged because the table still has one extra row.

`ccAI::ChatCommandFulfilCheck` reproduces all 96 retail row addresses
with the existing `cp` assigned from `GetCondition` inside the dead-state test,
a short ghost-message guard, cuddled outer command `else if` arms, and a
separate command-zero gate before its skill checks. The nested gate recovers
+0x254; the other changes remove +0x18/+0x3c/+0x178/+0x2c0/+0x354/+0x3b8/+0x44c.
A standalone accessor assignment still retains +0x18; using its result in the
first test removes that boundary while preserving `cp`'s retail record.
Condition rejection, skill/item fallback, battle and command checks, healing
responses, ocarina gating, first-time flags, and the existing ok/deny/cancel
paths remain unchanged. All 170 compiler-only functions, native sections,
relocations, raw symbol entries, and this function's complete retail local
records remain exact. Only debug sections and twenty-two compiler-private
numbers change, and the data audit passes. Row-PC agreement rises to 3,511 of
4,397 tables. Type-entry/full-definition LCS decrease by one, to 9,783/9,756;
exact positions increase by one, to 1,528/1,523. Variable-owned type LCS and
positions increase by one, to 2,223/478. Other top-level metrics remain unchanged.

`ccAI::CheckNeedHealing` removes its last extra row at +0x88 by using
`CharacterIDOf(bodyPtr)` directly in the healing-rate table index, rather than
first assigning that ID to the threshold local `n`. The existing accessor and
dependent calculation share one retail row. All ten retail row addresses now
match. The table still uses the body's ID, and null fallback, dead-state
rejection, battle/strategy gating, target max HP, integer percentage arithmetic,
and result test remain unchanged. All 170 compiler-only functions, native
sections, relocations, raw symbol entries, and this function's complete retail
local records remain exact. Only debug sections and ten compiler-private
numbers change, and the data audit passes. Row-PC agreement rises to 3,512 of
4,397 tables. Type-entry/full-definition exact positions decrease by two, to
1,526/1,521; variable-owned type LCS and positions decrease by one, to 2,222/477.
Other top-level metrics remain unchanged.

`ccAI::ChatCommandDeBuffPlz` reproduces all 56 retail row addresses when the
first-time and retry-period checks are nested, the initial failure guards are
short, and the skill count is assigned in its availability test. The field
attribute is assigned to `si` in the priority-table index. Its fallback loop
has an unbraced outer body with separate attribute and scheduling checks, while
the `sid == -2` arm uses a cuddled `else if`. Keep the four success-path
`firstTime` clears braced: shortening them removes retail rows. Only the final
command-close clear is short. These forms preserve all native sections,
relocations, and function debug attributes; private compiler numbers change.

`ccAI::ChatCommandBuffPlz` uses the same verified initial guards, nested
retry-period check, skill-count assignment, field-attribute index assignment,
and unbraced fallback loop as `ChatCommandDeBuffPlz`. These forms recover all
62 retail row addresses while preserving the buff handler's shared command-close
path, four braced success-path flag clears, native sections, relocations, and
function debug records. Only the final command-close flag clear is short.

`ccAI::CurePoisonSPC` reproduces all 43 retail row addresses with separate
party-member, party-state, dead-state, poison, existing-solution, and HP-ranking
checks. Its own-poison and missing-target/item guards and both `firstTime`
clears are short. The delegation path separates the self, battle, delegate,
and random-choice gates; only the first message-class assignment shares its
condition's line. These layouts preserve native sections, relocations, and
function debug records while changing private compiler numbers.

`ccAI::ChatCommand` reproduces all 73 retail row addresses with a nested
strategy-reset guard, separate command-state and return-distance gates, and
separate battle-state and strategy/victory guards. The command-state and
battle-state `else if` arms are cuddled. Assigning `cp` through `GetCondition()`
in the dead-state condition removes the extra condition-load row; keep the
following condition-minus `else if` on a separate line. The ghost-message and
strategy-mask guards are short. All native sections, relocations, and function
debug attributes remain exact; private compiler numbers and type order change.

`ccAI::FollowPlayer` reproduces all 83 retail row addresses when its three
movement clears use direct move/run stores, as in `LeavePlayer`. The inner
detour assignments and final direction-copy guard are short; the outer detour
arms and run-stop assignment stay braced. Cuddling the detour and run-start
`else if` arms removes their extra transition rows. The run-start branch checks
its distance and own run state before a separate leader move/run-state check.
All native sections, relocations, and function debug records remain exact;
private compiler numbers and type order change.

`ccAI::CountTargetInArea` retains all 58 retail row addresses with two extra
rows: the initial position update at `+0x84` and the character-root null check
at `+0xEC`. Separate dead-state gates and entry-count checks, short charm-side
assignments and count increments, and explicit `while` traversals recover the
missing retail rows. Line-of-sight failures jump to each traversal's pointer
advance. Keep the root assignment separate: assigning it in the null check
removes `+0xEC` but changes `cmnd`'s retail debug register from `v0` to `s0`.
The retained layout preserves all native sections, relocations, and function
debug records; private compiler numbers and type order change.

`ccAI::Reconnoiter` reproduces all 120 retail row addresses with its initial
strategy choices and final territory-distance choice flattened into their
surrounding `else if` chains. Cuddled branch layout removes transition rows,
except the leader's stop-count and final `mode != 2` arms must retain a separate
`else if` line. The normal-attack stop, target assignment after an action check,
and action-failure return are short guards. Native sections, relocations, and
function debug records remain exact; only debug sections change in the raw
object, while file-scope type emission order shifts.

`ccAI::SearchTargetNear` retains all 64 retail row addresses with three extra
rows: the initial position update at `+0x84` and list-root null checks at
`+0xF4` and `+0x2A8`. Like `CountTargetInArea`, it uses explicit `while`
traversals with line-of-sight failures jumping to the pointer advance. Separate
dead/party-state and range/nearest-distance gates recover the candidate-check
rows. The boss exception branches to the shared enemy-selection block before
ordinary range and nearest-distance checks. Charm-side assignments are short.
All native sections, relocations, and function debug records remain exact;
private compiler numbers and file-scope type order change.

`ccAI::CureOtherSPC` reproduces all 46 retail row addresses with separate
party-pointer/party-state and self/battle/delegate/random-choice checks, short
self and no-condition guards, short message-class assignments, and short
`firstTime` clears. Keep its condition-pointer local and assignment in their
retail order even though later checks read the character directly. Native
sections, relocations, and function debug records remain exact; private compiler
numbers and file-scope type order change.

`ccAI::CureOnlyCharmConfusionOtherSPC` and
`CureOnlyParalysisSleepOtherSPC` each reproduce all 46 retail row addresses.
Their condition-ID choices, message-class assignments, self guard, and
`firstTime` clears are short. Party-pointer and party-state checks are separate,
as are the delegate pointer and random-choice gates. Preserve each handler's
condition preference and existing delegation eligibility. Both layouts preserve
native sections, relocations, and function debug records; private compiler
numbers and file-scope type order change.

`ccAI::CureSPC` reproduces all 47 retail row addresses with short failure
guards, message-class assignments, and `firstTime` clears, plus separate self,
battle, and delegate-pointer gates. In the skill-delegation arm, keep the
`checkSkillOtherSPCFlag == -1` and random-choice tests together: separating them
adds a row at `+0x18C`. The item-delegation arm retains its flag-or-random-choice
condition. These forms preserve native sections, relocations, and function
debug records; private compiler numbers and file-scope type order change.

`ccAI::HealSPC` retains all 50 retail row addresses with one extra party-loop
increment row at `+0x180`. Separate party-pointer, party-state, dead-state,
HP-threshold, existing-request, and HP-ranking gates recover its selection rows.
The self assignment, failure guards, `firstTime` clears, and first item-message
class assignment are short. Assigning `CheckHealHpSkill()` to `result` in its
condition removes `+0x284` while preserving the local's `v0` record. Keep the
party-member assignment separate: combining it with its guard and unbracing
the loop changes native code and loses the retail row at `+0x7C`. The retained
layout changes only debug sections in the raw object; all function attributes
remain exact.

`ccAI::CheckHealParty` retains all 49 retail row addresses with extra rows at
`+0xF8` (party-loop increment), `+0x164` (skill-presence guard), and `+0x280`
(skill-loop increment). Short need-bit, skill-cost, and item-availability updates,
separate item usability/presence checks, an unbraced item loop, and short result
choices recover the retail rows. Keep the category/ID item check braced. Keep
the party-member assignment separate: combining it with its guard and unbracing
the party loop changes native code and loses `+0x54`. All native sections,
relocations, and function debug records remain exact in the retained layout;
private compiler numbers and file-scope type order change.

`ccAI::ChatCommandExecute` reproduces all 85 retail row addresses with short
failure/action guards and direct movement clears. Keep the item-success
`firstTime` clear braced and separate its skill-id and `UseItem` checks. The
ocarina path uses four rejection guards leading to the shared command-cancel
block, then retains its combined menu/skill/action gate. Its manual-mode call
uses a short guard. Splitting that combined menu gate adds rows at `+0x708`
and `+0x714`; shortening the success flag clear loses `+0x600`. Native sections,
relocations, and function debug records remain exact; private compiler numbers
and file-scope type order change.

`ccAI::CheckConditionMinus` reproduces all 97 retail row addresses with
short null/dead-state guards and short result-assignment guards throughout
its condition groups and switch. The personality-type and negative-selector
`else if` arms are cuddled. Preserve the independent condition-test order:
later matches overwrite earlier results, including the groups' differing
poison/paralysis/curse preferences. Native sections, jump-table relocations,
and function debug records remain exact; only debug sections change in the
raw object, while file-scope type emission order shifts.

`ccEffObj::ChangeClut` reproduces all four retail rows and their relative
source layout when it directly compares `chunk` with `eff.tex.clutChunk` and
conditionally stores `clutChunk`. Delegating to the otherwise equivalent
`ccEff::ChangeClut` omits the store row at `+0xC`. The explicit member access
preserves all native sections, relocations, and function debug records;
private compiler numbers and file-scope type order change.

`ccSprite::CopyTex` reproduces all four retail rows and their relative source
layout with direct `tex0` and `tex1` member assignments. The retail function has
no copy temporaries. Calling the existing `CopyTexTo` helper omits the second
load row at `+0x8`. Keep `ccMask::MakePacketS` on that helper directly: inlining
the revised `CopyTex` into it changes the register choices for the texture-copy
sequence. With the caller retained this way, both functions' rows and debug
attributes match, all 14 unit functions remain native matches, and only debug
sections change in the raw object.

`ccThBBSCtrl::CheckThreadData` reproduces all four retail row addresses when
its condition reads `SaveOf()->parodyFlag`, using the existing save-data
accessor. Direct global access, including a conditional return selecting the
tables, omits the flag-read row at `+0x4`. The accessor preserves regular/parody
table selection, all native sections, relocations, and function debug records.
Private compiler numbers change; aggregate type metrics and declaration mappings
remain unchanged. Relative source-line spacing remains different.

`ccSetFileListGcmn` reproduces all six retail row addresses when its initial
file-list reset and common-file registration use the existing
`ccSetFileListCmn()` routine. The compiler expands that call into the same two
native calls while removing the extra parameter-load row at `+0x10`. GCMN and
stream-common registration retain their order. Only line-table sections change;
all native code, data, relocations, debug attributes, and aggregate type metrics
remain unchanged. Relative source-line spacing still differs.

`ccSetFileListTownDel`, `ccSetFileListFieldDel`, `ccSetFileListDemo` and
`ccSetFileListToppage` start with a `ccSetFileListGcmn()` call, which the
compiler expands into the four common registrations. Retail covers them with
one row from offset 0x8 and none at 0x10, 0x20 or 0x30. All eight, eight, five
and five retail row addresses match.

`ccRegisterGimmick` and `ccRegisterNpc` each reproduce all nine retail row
addresses when the table store and registration-count increment are separate
statements. A post-increment in the array index omits the count-update row at
`+0x74`. The explicit sequence retains the existing duplicate scan, existence
flag, store order, native sections, relocations, and local debug records. Only
debug sections change; aggregate type metrics and declaration mappings remain
unchanged. Relative source-line spacing still differs.

`Audio_control::ResetData` reproduces all nine retail row addresses when
its existing conditional sentinel write is a short guard. Keep the six reset
stores in order and preserve the `NowNum == -1` test and its `NowNum = -1`
store. The braced form adds a store row at `+0x28`. Only debug sections change;
all native code, data, relocations, function attributes, and aggregate type
metrics remain unchanged. Relative source-line spacing still differs.

The extra delay-loop row at `+0x48` in `rpcInit` and `rpcInit2` survives
multiline empty-statement bodies, including an equivalent empty `for` loop.
Those forms provide no row improvement, so the existing braced loops remain.
In `ccStartEventConvert`, an empty explicit default arm does not recover the
missing row at `+0x30`. Moving the zero initialization from `grp`'s declaration
to that default arm changes native code and its local debug record; retain the
initialized declaration.

`ccThStaffRollLine::Init` reproduces all eleven retail row addresses when
the transparency assignment precedes `SetKanjiTransp(m_kanji, 1.0f)` as a
separate statement. Assigning inside the call omits the row at `+0x18`.
Only debug sections change; native code, data, relocations, function attributes,
and aggregate type metrics remain unchanged. Relative source-line spacing
still differs.

In `ccThStaffRollLine::StopChar`, moving the explicit retry-count decrement
and break into the loop condition changes native code. An empty-condition
`for` loop preserves native code and debug attributes but retains the extra
row at `+0x84`. Keep the existing `while (1)` loop and explicit exit test.

`WORLD_MAN::RoomSelect` still omits the background-color store row at
`+0x24`. Expanding `SetClearColor` into its background and framebuffer stores
changes native register allocation; moving `bgcol = 0` into the helper's
argument also changes native code and function debug attributes. Retain the
separate local assignment and existing helper call.

`ccMenuWindow::DispLineH` reproduces all sixteen retail row addresses when
its middle-divider position uses `dx = x = 14.0f + x; dy = y;` on one line,
following the direct position-store style in `DispLineV`. Advancing `x` before
`SetPos` adds a row at `+0x94`; splitting the direct stores adds one at
`+0x98`. Assigning `x` inside the `SetPos` argument recovers the rows but
changes register allocation and a local debug record. The direct paired stores
preserve all native sections, relocations, and debug attributes. Private compiler
numbers change; the data audit and all other aggregate comparison metrics remain
unchanged. Relative source-line spacing still differs.

`ccBoss05Brother::OnThinkNeutral` and `OnThinkEpitaph` each reproduce all
fifteen retail row addresses when the stopped/held message flag store and
parent notification share a source line. Separate statements on separate lines
add a parent-load row at `+0x40` and `+0x74`, respectively. The statement order,
stop and hold tests, parent selection, facing update and orbit rotation remain
unchanged. Only line-table sections change; native sections, relocations, debug
attributes, and all other aggregate comparison metrics remain unchanged.
Relative source-line spacing still differs.

`Web_control::AddHtmlList` reproduces all eighteen retail row addresses
when HTML-list insertion and the cached `htmlnumber` update share a source
line. A separate line for the size update adds the read row at `+0xE4`.
The sentinel scan, saved-news-state dispatch, insertion order and cached count
remain unchanged. Only debug sections change; native code, data, relocations,
function attributes, and all other aggregate comparison metrics remain
unchanged. Relative source-line spacing still differs.

`effEvolvePG` reproduces all eight retail row addresses when target binding
uses the existing `SetTarget` inline, as neighboring effect spawners do. The
direct target assignment followed by `GetPos` adds a target-read row at `+0x94`.
The lifetime store, allocation search, target store and position copy retain
their order, native sections, relocations and function debug attributes.
Private compiler numbers change; the data audit passes. Type-entry and full
definition exact-position counts each increase by two; their subsequences,
variable-owned type order and declaration mappings remain unchanged. Relative
source-line spacing still differs.

`ccConvergenceElement::ShockSE` reproduces all sixteen retail row
addresses when the final two level-three sound calls share a source line.
Separating those calls adds the row at `+0x8C`. The one-shot flag, playback
order, sound IDs, notes, position sources and attribute dispatch remain
unchanged. Only debug sections change; native sections, relocations and
function attributes remain exact. Type-entry and full-definition subsequence
counts each decrease by one; exact-position counts, variable-owned type order
and declaration mappings remain unchanged. Relative source-line spacing still
differs.

`kyviaCore::KillGomora` reproduces all twenty-two retail row addresses
when the initial `DeadCou` and `voiceFlg` assignments share a source line.
Putting the voice flag on its own line adds a row at `+0x24`. The reset stores,
slave traversal, exit and state checks, death action and one-shot voice retain
their original order. Only line-table sections change; native sections,
relocations, function attributes, and all other aggregate comparison metrics
remain unchanged. Relative source-line spacing still differs.

`ccThBBSCtrl::Release` reproduces all twenty-five retail row addresses
when each initial mask/layer deletion and its pointer clear share a source
line. Separate clear statements add rows at `+0x34` and `+0x48`. The
initialization guard, destructor calls, four cleanup loops and final state
resets retain their order. Only debug sections change; native sections,
relocations, function attributes, and all other aggregate comparison metrics
remain unchanged. Relative source-line spacing still differs.

`ccModel::SetUseMaterialTbl` reproduces all twenty-seven retail row
addresses when the old-table deletion uses a short guard and a newly found
material is stored with `create[matNum++].mat = mat`. The braced deletion
adds a row at `+0x24`; a separate count increment adds one at `+0x9C`.
The uniqueness scan, insertion order, final table copy and temporary cleanup
retain their native sections, relocations and function debug attributes. Only
debug sections change. Type-entry subsequence and exact-position counts each
increase by two, and the full-definition exact-position count increases by one;
full-definition subsequence, variable-owned type order and declaration mappings
remain unchanged. Relative source-line spacing still differs.

`ccBoss05::OnThinkDataDrainAtk` and `OnThinkTalk` each reproduce all
twenty-one retail row addresses when each pair of brother command-target
calls shares a source line. Separate calls add rows at `+0xF4` and `+0x1CC`
in the drain handler and `+0x138` and `+0x1E8` in the talk handler. Keep the
positive brother before the negative brother for both erasure and re-entry.
The target checks, menu requests, player locking, effects and pattern changes
retain their order. Only debug sections change; native sections, relocations,
function attributes, and all other aggregate comparison metrics remain
unchanged. Relative source-line spacing still differs.

`MailList_control::SetPhot` and `SetResPhot` each reproduce all sixteen
retail row addresses when old-photo deletion and pointer reset stay on the
null guard's line, following the matched access-control cleanup guards.
Separate lines add rows at `+0x3C` and `+0x48` in `SetPhot`, and `+0x38` and
`+0x44` in `SetResPhot`. Keep the reset inside the guard. The mail lookup,
photo selection, old/current transition and position setup retain their order,
native sections, relocations and function attributes. Only debug sections
change. Type-entry and full-definition subsequence and exact-position counts
each decrease by one; variable-owned type order and declaration mappings remain
unchanged. Relative source-line spacing still differs.

`ccIceUpheavalMngrElement::Delete` reproduces all twenty-five retail row
addresses when both successful effect allocations copy their scale on the
null guard's line. Braced copies add rows at `+0xD0` and `+0x1A0`. The
three breakup loops, random draws, double-precision scale calculation,
radiation calls, ring emissions and deletion flag retain their order. Only
debug sections change; native sections, relocations and function attributes
remain exact. Type-entry and full-definition subsequence counts decrease by
three and one, respectively; their exact-position counts each increase by one.
Variable-owned type order and declaration mappings remain unchanged. Relative
source-line spacing still differs.

`ccBossEffStarDustFlash::_Fall` reproduces all eight retail row addresses
when the shake vector's three equal components and homogeneous component
are assigned on one source line. A separate `v[3] = 1.0f` adds a row at
`+0x50`. The rain draw, enabled-state test, process increment, four vector
values and camera-shake call retain their order. Only line-table sections
change; native sections, relocations, function attributes, and all other
aggregate comparison metrics remain unchanged. Relative source-line spacing
still differs.

`ccBossEffAutoSamonRing::Draw` reproduces all ten retail row addresses
when the three scale-speed components and homogeneous component are assigned
on one source line, as in the matched stardust fall vector setup. A separate
`s[3] = 1.0f` adds a row at `+0x20`. The burst-scale update, ring draw,
enabled-state test, destruction and pointer reset retain their order. Only
debug sections change; native sections, relocations, function attributes, and
all other aggregate comparison metrics remain unchanged. Relative source-line
spacing still differs.

`ccBoss08Root::~ccBoss08Root` reproduces all four retail row addresses
when animation deletion and pointer reset share a source line. A separate
`anm = 0` adds a row at `+0x44`. Keep deletion before reset, followed by the
implicit base destruction and conditional object release. Only line-table
sections change; native sections, relocations, function attributes, and all
other aggregate comparison metrics remain unchanged. Relative source-line
spacing still differs.

`ccShadowPacket::GetPacketList` reproduces all twenty-four retail row
addresses when the next-node guard encloses a separate alpha-distance
comparison. Combining them with `&&` omits the comparison's row at `+0xFC`.
Keep the strict comparison, alpha promotion, list insertion and full-table
fallback unchanged. `shadow.cpp` is compiled through `libcc3d.cpp`; all 158
compiler-only functions remain exact. Only debug sections change; native
sections, relocations and function attributes remain unchanged. Relative
source-line spacing still differs.

`ccBoss08_c::TeraLaserDamageCB` reproduces its complete retail line table
when the damage call and constant success return share a source line.
A separate `return 1` adds a row at `+0x1C`. Its existing position in the
file gives the four rows their retail source lines, 696 through 698.
Keep the return independent of the damage routine's result. Only line-table
sections change; all 58 compiler-only functions, native sections, relocations
and function attributes remain exact. All other aggregate debug metrics are
unchanged.

`ccBoss05Brother::~ccBoss05Brother` puts each animation deletion and its
pointer reset on one source line, as in `ccBoss08Root`'s destructor. Separate
resets add rows at `+0x50` and `+0x6C`. With the opening brace at retail line
3449, the complete five-row line table matches byte for byte. Only the raw
object's line table changes; all 50 compiler-only functions, native sections,
relocations and function attributes remain exact.

`ccBoss08KillerEye::~ccBoss08KillerEye` keeps its explicit null guard, unlike
`ccBoss08Root`'s destructor. The guarded deletion and unconditional pointer
reset share retail line 2901. Separate lines add rows at `+0x40` and `+0x4C`;
the paired layout reproduces the complete four-row table. All 58 compiler-only
functions remain exact, and raw object changes are confined to debug sections.
Type emission order shifts: the counts of type entries and full definitions
at their retail positions each fall by one; their order-based LCS counts and
all other aggregate debug metrics remain unchanged.

`Web_control::DrawPage` puts the one-frame close-delay guard, `subkill++`
and `break` on retail line 848. Separate body lines add rows at `+0xB4` and
`+0xBC`. Restoring that layout and the gaps between the other statements
reproduces the complete fourteen-row table at lines 821 through 861. All 22
compiler-only functions remain exact; only the raw object's line table changes.

`ccBoss05Brother::OnThinkDead` shares the message-flag assignment's source
line with `SendMessage`, as in its neutral and epitaph handlers. A separate
call line adds a row at `+0xB0`. Pairing the statements and restoring the
recorded gaps reproduces the complete thirteen-row table at lines 4256 through
4285. All 50 compiler-only functions remain exact, and only the raw line table
changes.

`ccShadowPacket::SetBuffer` uses consecutive one-line empty loops to find
the width and height exponents. Multiline bodies add rows at `+0x44` and
`+0x68`, as in the RPC and packet-list empty-loop cases. Declaring `tw` and
`th` together immediately before the loops preserves their scope, order and
debug locations while fitting the gap after the buffer-address assignment.
The complete fourteen-row table matches retail at lines 3839 through 3846.
All 158 compiler-only functions in `libcc3d.cpp` remain exact, and only the
raw object's line table changes.

`WORLD_MAN::GoField` writes the event-area choice as a short guarded call
and a short fallback on consecutive lines. Separate body and closing-brace
lines add rows at `+0x84` and `+0x94`. The outer field-type `else` shares
the closing brace's line. With the recorded statement gaps, all eleven rows
match byte for byte at lines 1364 through 1381. All 74 compiler-only functions
remain exact, and raw changes are confined to debug sections.

`loadCheck` now assigns every retained retail row its original source line
and column at lines 1345 through 1367. The extra outer-loop increment row at
`+0xC8` remains. An unbraced missing-file return preserves native code but
removes retail's closing-guard row at `+0xC4`, so keep the braced guard.
All 16 compiler-only functions remain exact; only the raw line table changes.

`effCrushBarrel`, `effCrushEgg`, `effCrushPot` and `effCrushCorpse` declare
the radius and speed together on one source line. A separate speed initializer
adds a row at `+0x30`. The two vector declarations also share a line, keeping
their order and fitting the gap before the fragment-count initializer.
The four complete twelve-row tables now match byte for byte, beginning at
lines 7401, 7420, 7439 and 7458. Keep the unused raised position, original
fragment calls and table-generator inline unchanged. All 113 compiler-only
functions remain exact; only the raw object's line table changes.

`kyviaCore::FadeCheck` separates the two slave-state comparisons from a short
inner fade-flag guard. Combining all three tests with `&&` omits the inner
condition's row at `+0x40` and adds a return row at `+0x48`. The nested form
reproduces the complete eleven-row table at lines 1756 through 1772. Keep the
fade-flag load before the state tests and preserve the slave stride. All 46
compiler-only functions, native sections, relocations and function attributes
remain exact. Raw changes are limited to debug sections and one private literal
number advancing by one; the linked-data verifier passes.

`ccBossKyvia04::CheckCorePoint` separates level eligibility from the short
distance-and-success guard. Combining both conditions with `&&` omits the
distance row at `+0x2C` and adds a return row at `+0x70`. The nested form
reproduces the complete six-row table at lines 1943 through 1951. Keep the
strict comparison and its operand order. All 40 compiler-only functions,
native sections, relocations and function attributes remain exact. Only the
line table and four private literal numbers change; the linked-data verifier
passes.

`Audio_control::AddWaveList` pairs each vector insertion with its cached
`WaveNumber` update, as in `Web_control::AddHtmlList`. Separate size updates
add rows at `+0xD8` and `+0x134`. The short sentinel-break guard and recorded
statement gaps reproduce the complete eleven-row table at lines 374 through
400. Keep both insertions and both size reads. All 22 compiler-only functions
remain exact, and raw changes are confined to debug sections.
Type-entry and full-definition order LCS counts each fall by one; all other
aggregate debug metrics remain unchanged.

`ccStream::DecodeF_OmniLight` puts the attenuation end-distance store and its
squared-distance cache on one source line. A separate square assignment adds
a row at `+0x128`. Restoring the statement gaps reproduces all thirty-two rows
byte for byte at lines 4823 through 4886, including scheduled instructions
whose source lines run backward. Keep the stream reads, local record and light
APIs unchanged. All 77 compiler-only functions remain exact, and raw changes
are confined to debug sections.

`ccBoss02::EnemyAttack` keeps the random test nested inside the PP guard.
Flattening the tests into one `&&` condition, even while preserving the unused
byte flag and both values, changes native branches: the compiler-only function
scores 96.61% and the GCMN checksum fails. The original nested form is restored
byte for byte. Its extra source rows at `+0x50` and `+0xA8` remain unresolved;
the combined condition inferred by m2c is not a native match.

`kyviaCore::InitData` and `ResetData` clear the five Gomora flags with an
empty loop whose increment expression is `GomoraFlg[no++] = 0`. A separate
body and index increment add rows at `+0x1FC`/`+0x20C` in the initializer and
`+0x154`/`+0x164` in the reset. The empty-loop form and recorded statement
spacing reproduce their complete 45-row and 30-row tables byte for byte.
The reset's index declaration sits immediately before the loop, preserving
its scope and debug location. All 46 compiler-only functions and both function
attribute records remain exact; raw changes are confined to debug sections.

`MailList_control::MainMailer` places the cancel guard, mode change and early
return together on line 45. Separate action lines add rows at `+0xA0` and
`+0xA8`. That short guard and the recorded statement gaps reproduce the
complete 28-row table at lines 32 through 99. Keep the menu-type check,
constructor call, case fallthrough and unused reply flag unchanged. All 35
compiler-only functions and the function attributes remain exact; raw changes
are confined to debug sections.
Type-entry and full-definition order LCS counts each fall by one; all other
aggregate debug metrics remain unchanged.

`ccStream::DecodeF_DirectLight` pairs the falloff store and squared-falloff
cache on line 4701, following the omni-light attenuation-store pattern. A
separate square assignment adds a row at `+0x1E4`. The pairing and recorded
statement gaps reproduce the complete 44-row table at lines 4648 through
4730. Keep the read order, local record and light APIs unchanged. All 77
compiler-only functions and the function attributes remain exact; raw changes
are confined to debug sections.
The type-entry order LCS count falls by one; all other aggregate debug metrics
remain unchanged.

`FOBJECT2::SetPosition2` uses the matched `FOBJECT` sibling's clump-creation
layout: the `else` and creation share the animation branch's closing-brace
line. A separate creation line adds a row at `+0xD4`. The two coordinate
temporaries share a declaration line, preserving their order and fitting the
gap before the flag reset. The complete 21-row table matches byte for byte
at lines 173 through 200. All 13 compiler-only functions remain exact; only
the raw object's line table changes.

`ccAddRequestFileListEntry` puts the boss-file category copy, filename
conversion and repeated category copy on line 1470. Separate conversion and
second-copy lines add rows at `+0x104` and `+0x12C`. Keeping all three
statements and restoring the recorded gaps reproduces the complete 31-row
table at lines 1423 through 1494. Preserve both stores and the existing
conversion helper. All 56 compiler-only functions remain exact; only the raw
object's line table changes.

`ccPlayer::CheckNote` uses short guards for note sounds and attack smoke.
Separate action lines add rows at `+0x200` and `+0x220`. The damage fallback
shares its `else` with the preceding closing brace, keeping the branch and
fallback call on consecutive source lines. Those layouts and the recorded
gaps reproduce the complete fourteen-row table at lines 3667 through 3723.
Keep the target checks, distance inline and damage calls unchanged. All 34
compiler-only functions remain exact; only the raw object's line table changes.

`ccBoss08_c::OnThinkWave` puts the quake vector's three equal components and
homogeneous component on line 1373, as in the stardust setup. A separate
`v[3]` store adds a row at `+0x1B8`. The local declarations share the first
switch line to preserve their function scope within retail's one-line opening
gap. The last case falls out of the switch without a redundant `break`.
Those layouts and the recorded gaps reproduce the complete 29-row table at
lines 1343 through 1387. All 58 compiler-only functions remain exact; only
the raw object's line table changes.

`ccSndGateHackCtrl` pairs each sequence play-volume call with its fade call
on one source line. Separate fade lines add rows at `+0x64` and `+0x12C`.
The pairing and recorded source position reproduce the complete eleven-row
table at lines 3324 through 3341. Keep both original APIs and their argument
order. All 55 compiler-only functions remain exact; only the raw object's
line table changes.

`_ccHitCheckLM` loads the first model before a `while` traversal and calls
`GetNext` at the end of the body. A shared `for` clause omits retail's initial
test row at `+0x34` and bottom-test row at `+0x88`. The tail break uses a short
guard. This structure and recorded statement gaps reproduce the complete
sixteen-row table at lines 915 through 963. Keep the `GetNext` inline rather
than a direct link read, and preserve collision and nearest-hit calls. All 27
compiler-only functions and the function attributes remain exact; raw changes
are confined to debug sections.

`_RefrectLaserCB` puts all three summon-ring parameter assignments on line
581. Separate second and fourth components add rows at `+0x90` and `+0x98`.
Its grouped declarations preserve their order while fitting the single line
between the opening brace and first vector copy. The complete fourteen-row
table now matches byte for byte at lines 563 through 589. Keep both vector
clears, random calls, loop count and final eye order unchanged. All 58
compiler-only functions and the function attributes remain exact; raw changes
are confined to debug sections.

`FIREFLY` and `FIREFLY2` clear pointer arrays with empty loops whose increment
expression performs the store, as in the core flag initializers. Separate
spark stores and index increments add rows at `+0x44`/`+0x50` in `FIREFLY`
and `+0x68`/`+0x74` in `FIREFLY2`; the blur loop adds `+0x70`/`+0x7C` in
`FIREFLY`. The empty loops and recorded gaps reproduce the complete 18-row
and 20-row constructor tables. Keep the three-entry spark limit, sixteen-entry
blur limit, random calls and initializer order. All 23 compiler-only functions
and both function attribute records remain exact; raw changes are confined to
debug sections.

`ccPrimRadiate::init` initializes `scale`, `lscale` and `alpha` with separate
assignments in native store order. Chaining the three omits retail rows at
`+0x74` and `+0x78`. The separate stores and recorded statement gaps reproduce
the complete 23-row table at lines 1355 through 1404. Keep the vector clears,
color setup and later chained integer and parameter resets unchanged. All 63
compiler-only functions and the function attributes remain exact; raw changes
are confined to debug sections.

`ccThunderFallElement::Main` keeps the camera-range guard, noise call and
shake call on one source line, as in matched short effect guards. Separate
call lines add rows at `+0x1B0` and `+0x1C4`. The recorded statement gaps
reproduce all 39 retail rows at lines 2835 through 2912. The damage-block and
particle-block declarations share their opening guard lines to keep the first
stores on the following source lines, retaining their original scope and order.
Keep `DAMAGE` after the element loop, the existing `GetCreator` inline, and
the particle force-field post-increment. All 195 compiler-only functions and
the function attributes remain exact; raw changes are confined to debug sections.

`ccFallElement::Shock` keeps each attribute assignment and its switch-arm
`break` on one source line. Separate breaks add rows at `+0xB0`, `+0xBC`,
`+0xC8`, `+0xD4` and `+0xE0`. The six consecutive arms and recorded gaps
reproduce the complete 25-row table at lines 2666 through 2759. Declare the
two vectors together, preserving their order before `attr`; keep the absence
of a default arm, vector clears, camera guard and sound logic unchanged. All 195
compiler-only functions and the function attributes remain exact; raw changes
are confined to debug sections.

`ccDarkHandElement`'s constructor uses the existing `SetFade(0.0f, 1.0f, 6.0f)`
API. The constant arguments inline and fold to the five original stores;
spelling them separately adds rows at `+0x144`, `+0x150`, `+0x160` and `+0x168`.
The call and recorded gaps reproduce the complete eight-row table at lines
8127 through 8136. Keep the animation setup, derived offset clear and base
constructor chain unchanged. All 195 compiler-only functions and the function
attributes remain exact. Raw changes are confined to debug sections and private
literal numbers; the complete data audit passes.

`ccFireSummonElement::Main` keeps `elements++` at the end of the loop body
and `i++` in the `for` clause. Combining them in the clause omits the retail
index-increment row at `+0x12C`. Its camera-range guard, noise call and shake
call share one line, removing extra rows at `+0x98`, `+0xAC` and `+0xC4`.
The recorded gaps and unbraced final flag guard reproduce the complete 22-row
table at lines 5429 through 5455. Keep the interval pre-decrement, first-element
damage guard and existing `SkillDamage` inline unchanged. All 195 compiler-only
functions and the function attributes remain exact; raw changes are confined
to debug sections.

`ccDarkSummonsElement::CalcSplinePoint` uses its recorded `o` local for each
random offset: assign 300, apply a short negative-value multiplication guard,
then add `r + o` to the coordinate. The inferred `SignOf` helper hides retail
rows at `+0x134`, `+0x15C`, `+0x184` and `+0x1AC`; it is no longer needed.
In the target-centered arm, pass `radTbl[index]` directly to both trigonometric
calls. Assigning it to `o` first gives the later offsets an `$f12` preference
instead of retail's `$f2`. Direct table use preserves the shared `$f20` load,
removes the extra `+0xB4` row and reproduces the complete 23-row table at lines
6602 through 6647. Keep the initializer after both position conversions and
the recorded declaration order. All 195 compiler-only functions and the
function attributes remain exact. Raw changes are confined to debug sections
and private literal numbers; the complete data audit passes.

`ccSoilUpheavalMngrElement::_Level4` uses unbraced pillar-entry branches with
the recorded `s` assignment inside `_Entry(...)`. Separate assignments and
braced bodies add rows at `+0x6C`, `+0x78`, `+0xCC`, `+0xD8`, `+0x12C`,
`+0x138` and `+0x18C`. The four two-line branches and recorded gaps reproduce
the complete 21-row table at lines 5218 through 5284. Keep the signed division,
all timing tests, existing `SkillDamage` inline, sound and camera guards, and
the unused recorded `level` initializer. All 195 compiler-only functions and
the function attributes remain exact; raw changes are confined to debug sections.

`ccDarkUpheavalMngrElement::Main` also assigns `s` inside each `_Entry(...)`
call, with four independent unbraced timing guards. Separate call statements
add rows at `+0xB8`, `+0x110`, `+0x168` and `+0x1CC`. The four two-line guards
and recorded gaps reproduce the complete 23-row table at lines 4126 through
4214. Declare `count`, `level` and `s` together in their original order to keep
the initial skill check two lines after the opening brace. Keep the level-four
restriction, damage beats, existing `SkillDamage` inline, sound and final
deletion tests unchanged. All 195 compiler-only functions and the function
attributes remain exact; raw changes are confined to debug sections.

`ccTreeUpheavalMngrElement::_EntryLevel4` and
`ccDarkUpheavalMngrElement::_Entry` keep each radius assignment on its short
guard line. Separate assignment and closing-brace lines add six rows per
function: `+0x84`, `+0x8C`, `+0xA0`, `+0xA8`, `+0xBC`, `+0xC4` in the tree
helper and `+0x78`, `+0x80`, `+0x94`, `+0x9C`, `+0xB0`, `+0xB8` in the dark
helper. The three short guards, one-line fallback and recorded gaps reproduce
the complete 26-row tree table at lines 4990 through 5056 and 24-row dark
table at lines 4217 through 4284. Group the dark helper's float and vector
declarations in their original order so the pillar-table initializer remains
five lines after the opening brace. Keep both helpers' allocation behavior,
placement, facing and manager inlines, and the dark helper's double-precision
random scale and unused recorded `sc`. All 195 compiler-only functions and
both function attribute records remain exact; raw changes are confined to
debug sections.

`ccSoilUpheavalMngrElement::_Entry` keeps both radius and scale assignments
on each short guard line, including the fallback pair. Splitting them adds
rows at `+0x88`, `+0x90`, `+0x98`, `+0xAC`, `+0xB4`, `+0xBC`, `+0xD0`,
`+0xD8`, `+0xE0` and `+0xF0`. The four paired selections and recorded gaps
reproduce the complete 26-row table at lines 5287 through 5357. Declare `pp`
and `rr` together in their original order to leave the pillar-table initializer
six lines after the opening brace. Keep the allocation guard, four parameter
pairs, coordinate conversions, scale stores, facing and manager inlines unchanged.
All 195 compiler-only functions and the function attributes remain exact;
raw changes are confined to debug sections.

`checkEffAbilityColor` keeps its `col = 6` declaration and `switch (ab)` on
one source line. Separating them adds a dispatch row at `+0x4`. The paired
initialization and recorded case gaps reproduce the complete 14-row table at
lines 11283 through 11327. The final `jr` takes the closing brace's line, so
keep the return one line before it. Preserve the case order, separate assignment
and break rows, default color and final `col` return. All 113 compiler-only
functions and the function attributes remain exact; raw changes are confined
to debug sections.

`effSkillBreakSE` keeps each sound-ID assignment and switch-arm `break` on
one line, following the matched `ccFallElement::Shock` layout. Separate breaks
add rows at `+0x68`, `+0x74`, `+0x80`, `+0x8C` and `+0x98`. The paired arms,
recorded gaps and unbraced final sound guard reproduce the complete 13-row
table at lines 11505 through 11525. Keep the default `-1`, case order, attribute
mask, six sound IDs and existing `ccSeOn3D` call. All 113 compiler-only functions
and the function attributes remain exact; only the raw `.line` section changes.

`ccMenuCtrl::InitMenuList` and `ccDtMenu::InitMenuList` share the
`INIT_MENU_LIST_ENTRY` macro; the name is ours. Each entry binds its element
and data pointers, then reads `disp`, `x` and `y` while advancing the stored
short pointer three times. The main menu's retail table attributes all five
stores to one source row, as a macro invocation does. Separate statements add
rows at `+0x38`, `+0x58`, `+0x78` and `+0x98`. The shared expansion reproduces
the complete five-row table at lines 637 through 640, preserving the 89-entry
main loop and 13-entry desktop loop. The desktop sibling is built with `-sym off`
and has no retail line table. All 172 main-menu and 32 desktop-menu compiler-only
functions remain exact. Main-menu function attributes are unchanged; raw object
changes are confined to debug sections and private literal numbers, and the
complete data audit passes.

`Audio_control::DelData` follows `Acces_control::DelData` with one-line
delete/reset guards for its six owned members. Separate deletes and resets add
rows at `+0x1C`, `+0x2C`, `+0x3C`, `+0x4C`, `+0x5C`, `+0x6C`, `+0x7C`,
`+0x88`, `+0x98`, `+0xA4`, `+0xB4` and `+0xC0`. The six consecutive guards
and recorded gaps reproduce the complete nine-row table at lines 312 through
330. Keep the three Kanji array deletions, scalar mask and layer deletions,
null checks and member order unchanged. All 22 compiler-only functions and
the function attributes remain exact; raw changes are confined to debug sections.

`MailList_control::Resetmail` uses one-line delete/reset guards for `OldPhot`
and `NowPhot`, following the matched photo helpers. Separate actions add rows
at `+0xA4`, `+0xB0`, `+0xC0` and `+0xCC`. The short photo guards and recorded
reset-statement gaps reproduce the complete 28-row table at lines 468 through
506. Keep the `mailnumber`-guarded Kanji deletion and unconditional `Mailview`
deletion/reset on separate lines: retail records those actions separately.
All initial values, reset order and ownership checks remain unchanged. All 35
compiler-only functions and the function attributes remain exact; raw changes
are confined to debug sections.

`ccBossEffCinemaFade::SetupSkillName` starts with a short null return and
keeps each field-specific name assignment with its switch-arm `break`.
Separate breaks add rows at `+0x68`, `+0x78`, `+0x88` and `+0x98`.
Declare `ccsName` and `field` before the short guard on the same line, keeping
both in function scope and their original order. The early return leaves the
final name-pointer store immediately before the function's closing brace;
these layouts and recorded gaps reproduce the complete 15-row table at lines
4790 through 4815. Keep the four field overrides, fallback names, texture call
and remaining store order. All 214 compiler-only functions and the function
attributes remain exact; raw changes are confined to debug sections.

`ccMatchStr` keeps its empty-pattern return with the guard and scans to the
next `*` or terminator with an empty one-line `for` loop. The separate return
adds a row at `+0x14`; the braced `while` scan adds rows at `+0x70` and `+0x74`.
Declare `f` and `p1` in their original order and initialize `f` on the line
before the first guard. The short guard, empty scan and recorded gaps reproduce
the complete 16-row table at lines 940 through 976. Keep the wildcard branches,
`ccMatchStr2` call, text-pointer result and flag resets unchanged. All 145
compiler-only functions in the owning system unit and the function attributes
remain exact. Raw changes are confined to `.line` and private literal numbers;
the complete data audit passes.

Both `ccChunkSearchResult::SetTbl` and `ccSubstSearchResult::SetTbl` keep
the capacity check, `ccHalt()` and doubling directly in the growth branch.
The inferred `Grow_Search_Table_Capacity` helper hides rows at `+0x70` and
`+0x78` in the chunk caller and `+0x78` and `+0x80` in the substitution caller;
it is no longer needed. Short duplicate-entry returns and the recorded gaps
reproduce the complete 19-row chunk table at lines 396 through 423 and 20-row
substitution table at lines 463 through 491. Preserve the unsigned-short
capacity, overflow threshold, allocation size, typed copy loop, old-array
deletion and final entry stores. All 145 compiler-only functions in the owning
system unit and both function attribute records remain exact. Raw changes are
confined to debug sections and private literal numbers; the complete data audit
passes.

`ccSubstSearchResult::Reset` follows the matched chunk reset with its own
guarded old-array deletion, default size, allocation and three stores. The
inferred `Reset_Search_Table` template hides rows at `+0x28`, `+0x34`,
`+0x38`, `+0x48` and `+0x4C`; it is no longer needed. The direct statements
reproduce the complete nine-row table at lines 448 through 457. Keep the
one-line delete guard, unsigned-short size parameter, zero-size default of 64,
typed eight-byte entries and reset order. The chunk sibling's complete table
also remains exact. All 145 compiler-only functions in the owning system unit
and the function attributes remain exact. Raw changes are confined to debug
sections and private literal numbers; the complete data audit passes.

`Acces_control::MainAcces_control` keeps the cancel-mode assignment on its
guard line and the shutdown flag increment and `break` on another short guard
line. Separate actions add rows at `+0x78`, `+0xBC` and `+0xC4`. The short
guards and recorded case gaps reproduce the complete 17-row table at lines
29 through 68. Keep the empty-list return, mode-one fallthrough, `Idle` call,
cleanup order and final mode return unchanged. All 20 compiler-only functions
and the function attributes remain exact; raw changes are confined to debug
sections.

`ccBoss02::MagicDamage` returns from its completion branch, then assigns and
returns zero on the remaining path. Pair each assignment to the recorded `flg`
local with its return on one source line; a shared trailing return adds a row
at `+0xF8`. The branch layout and gaps reproduce all 14 rows at lines 3324
through 3351. Preserve the static callback ABI, initial damage call, counter
increment, camera timing and completion calls. All 54 compiler-only functions
and the function attributes remain exact, as do all five image hashes. Raw
changes are confined to the line table and private literal numbers; the complete
data audit passes.

`Audio_control::~Audio_control` uses the same short guarded delete/reset
pairs as its matched `DelData` sibling, in the destructor's own field order.
Keeping the final guard immediately before the closing brace also attributes
the automatic vector destruction correctly, without an extra row at `+0xD4`.
The complete eight-row table matches at lines 206 through 216. Preserve array
deletion for the three kanji buffers, scalar deletion for the masks and layer,
and automatic destruction of all three vector members. All 22 compiler-only
functions and the function attributes remain exact, as do all five image
hashes; raw changes are confined to debug sections.

`ccOpening_Control::Delete` follows the matched audio cleanup guards: keep
each guarded deletion and optional pointer reset on one source line. The final
boot-memory guard deletes without resetting its pointer. Preserve separate rows
for unconditional cursor, layer and data-loader deletion, light-group removal
and light deletion. Those guards and recorded gaps reproduce the complete
17-row table at lines 940 through 969. All 31 compiler-only functions and the
function attributes remain exact, as do all five image hashes; raw changes are
confined to debug sections.

`MailList_control::MoveLine(int&, int)` keeps the input-enable assignment,
cancel resets, position clamps and overflow decrement on their short guard
lines. Each sound-only `else` branch occupies one source line as well. Separate
action lines add nine rows without changing native code. The compact guards
and recorded gaps reproduce all 14 rows at lines 2036 through 2109, including
the final epilogue after the large source gap. Preserve the reference parameter,
repeat-key order, unsigned-byte repeat result and sound calls only after valid
movement. All 35 compiler-only functions and the function attributes remain
exact, as do all five image hashes; raw changes are confined to debug sections.

`MailList_control::MoveLine()` follows the position overload's short input
and clamp guards. The down-scroll limit and its direction/remaining-count test
are nested guards, as are the up-scroll direction/range test and its position
comparison. Flattening them hides the rows at `+0x18C` and `+0x1C0`. The
`SW = 1` and photo-change stores share a line. These forms and recorded gaps
reproduce all 28 rows at lines 1900 through 2034. Preserve `SW` and `Listremit`
in their recorded order and scope, wraparound arithmetic and sound timing.
All 35 compiler-only functions and the function attributes remain exact, as do
all five image hashes. Raw changes are confined to the line table and private
literal numbers; the complete data audit passes.

`tobjSeLoopStart` constructs its two seven-byte messages with the existing
SDK `sceMSIn_MakeHsNoteOn` and `sceMSIn_MakeHsExpression` macros. Expanding
their stores onto separate source lines adds twelve rows. The macros require
the constants from [the reference SDK `cslmidi.h`](https://github.com/parappadev/parappa2/blob/main/include/rtl/common/cslmidi.h);
`include/cslmidi.h` restores that constants subset without adding unused SDK
types. Keep the final flag assignment on its success guard and the last-slot
return unbraced so the loop-closing row lands on line 1577. Together these
forms and recorded gaps reproduce all 19 rows at lines 1558 through 1589.
Preserve message order, the original function-scope locals, eight-slot scan and
exhaustion return. All 55 compiler-only functions and the function attributes
remain exact, as do all five image hashes; raw changes are confined to debug
sections.

`ccSeOn3D` uses the SDK `sceMSIn_MakeHsPrePanpot`,
`sceMSIn_MakeHsPrePitchBend` and `sceMSIn_MakeHsNoteOn` constructors. They
preserve the five-, five- and seven-byte store sequences and restore their
single source rows. A short velocity-cap guard removes the extra branch row
at `+0x5C`. Together with the recorded gaps, these forms reproduce all 17 rows
at lines 521 through 558. Keep the function-scope locals in their recorded
order, velocity calculation and debug store, negative-velocity return, packed
pan calculation and rear-source pitch range unchanged. All 55 compiler-only
functions and the function attributes remain exact, as do all five image
hashes; raw changes are confined to debug sections.

`ccSeOffLoop` builds its zero-velocity note control message with the SDK
`sceMSIn_MakeHsNoteOff` macro. The seven stores then occupy the single retail
source row rather than adding six intermediate rows. The constructor and
recorded gaps reproduce all six rows at lines 742 through 753. Keep the
message submission before releasing `loopID[id]`, the function-scope message
and table-pointer locals, and the original unguarded index accesses. All 55
compiler-only functions and the function attributes remain exact, as do all
five image hashes; raw changes are confined to debug sections.

`ccSeOn3DNote` follows its matched `ccSeOn3D` sibling with SDK pre-panpot,
pre-pitch-bend and note-on constructors. Keep the explicit note argument in
the last constructor and preserve its range check before calculating velocity.
The short note-range and velocity-cap guards remove rows at `+0x5C` and
`+0x88`; the message constructors remove fourteen expanded-store rows. Those
forms and recorded gaps reproduce all 17 rows at lines 561 through 593.
Preserve the recorded local order, negative-velocity return, packed pan and
rear-source pitch range. All 55 compiler-only functions and the function
attributes remain exact, as do all five image hashes; raw changes are confined
to debug sections.

`ccSeOn3DLoop` combines the matched spatial-sound message constructors
with its original loop-slot scan. Short guards for velocity failure and slot
exhaustion remove the rows at `+0x5C`, `+0xBC` and `+0xC4`; SDK pre-panpot,
pre-pitch-bend and note-on constructors remove fourteen expanded-store rows.
Those forms and recorded gaps reproduce all 23 rows at lines 596 through 639.
Keep the scan, first-free-slot store, local `id`, packed pan and final slot-ID
return unchanged. The velocity check is equality with minus one, without the
non-looped siblings' cap. All 55 compiler-only functions and the function
attributes remain exact, as do all five image hashes; raw changes are confined
to debug sections.

`tobjSeLoop` uses the SDK panpot, pitch-bend and expression constructors
for its seven-byte messages. Short flag, decay and velocity guards remove four
other rows. All 22 extra rows disappear, and all 26 retained retail rows match
their source lines and columns. The subtraction row at `+0xEC` remains missing.
Keep the original `dist` result followed by its copy into `decay`: calculating
the range in `decay` and subtracting in place changes float registers and debug
attributes; calculating the range there before assigning the subtraction to
`dist` and copying back adds a move. A line break inside the original expression
does not create the missing row. Preserve vector math, float operation order,
alpha scaling, packed pan and local declaration order. All 55 compiler-only
functions and the function attributes remain exact, as do all five image
hashes; raw changes are confined to debug sections.

`ccPgBgmEnd` places its play-type guard and switch dispatch on one source
line, then pairs `ccSqPlayVol` and `ccSqFade` on each case's action line.
Separate lines add rows at `+0x54`, `+0x80` and `+0x150`. These forms and
recorded gaps reproduce all nine rows at lines 3260 through 3284. Preserve
both distinct cases, their identical channel-zero calls, the existing inlined
fade implementation, unconditional BGM stop and final change-flag reset.
All 55 compiler-only functions and the function attributes remain exact, as do
all five image hashes; raw changes are confined to debug sections.

`waterTest` checks the root-town pointer, town type and active camera in
separate nested guards, restoring rows at `+0x44` and `+0x54`. SDK note-on,
expression and panpot constructors replace its four expanded seven-byte
messages. Keep the distance fallback on its `else` line, the decay and volume
clamps on their guard lines, and the last-slot return unbraced. Those forms
and recorded gaps reproduce the complete table at lines 1421 through 1539,
removing all 31 extra rows. Preserve local names, types and order, the repeated
`pos1[2]` stores, distance arithmetic, area overrides, slot selection and water
flag timing. All 55 compiler-only functions and the function attributes remain
exact, as do all five image hashes. Raw changes are confined to debug sections
and private literal numbers; the complete data audit passes.

`seHitAttr` reuses the recorded `code` local for each switch result, with
a separate `break`, then returns it after the switch. Direct returns hide
nineteen branch rows. Keep the mask assignment and switch dispatch on one
source line to avoid an extra row at `+0xC`. The result assignments, breaks
and recorded gaps reproduce the complete table at lines 938 through 1005.
Preserve every case value, result and the three-label group, including the
separate cases with equal results. All 55 compiler-only functions and the
function attributes remain exact, as do all five image hashes. Raw changes
are confined to debug sections and private literal numbers; the complete
data audit passes.

`ccVoiceRequest` checks `vdRequest` and then its `ofs` in separate nested
guards for all twenty voice groups, following the matched `ccVoicePgFood`
shape. Combining each pair hides one row at its offset load. The nested
guards restore all 182 retail row addresses with none extra; source-line
spacing still differs. Preserve every voice-table pair, language selection,
file number, case order and call to the existing auto-inlined playback API.
All 55 compiler-only functions and the function attributes remain exact, as
do all five image hashes. Raw changes are confined to the line table and
private literal numbers; the complete data audit passes.

The remaining town, field, dungeon, dungeon-deletion and desktop file-list
builders also start with `ccSetFileListGcmn()`, following their matched
siblings. Its inline expansion preserves all four common registration calls
while removing three extra parameter-load rows per builder. Recorded gaps
and function anchors reproduce all five complete tables: town lines 1422
through 1431, field 1444 through 1452, dungeon 1464 through 1472, dungeon
deletion 1474 through 1482 and desktop 1490 through 1496. Preserve each
subsequent registration, overlay request, mode and file order, including the
desktop's repeated stream-common registration. All 34 compiler-only functions
and function attributes remain exact, as do all five image hashes. Only line
tables change.

`ccSprite::ccSprite` initializes its coordinate and size pairs with chained
assignments: `cx = cy`, `dx = dy`, `sx = sy`, `su = sv` and `wu = wv`.
Each retains the original right-field-then-left-field store order while
removing one extra source row. The chains and recorded gaps reproduce the
complete 22-row table at lines 82 through 114. Preserve the independent
rotation reset, default texture width, eight-color chain, transparency and
remaining pointer resets. All 14 compiler-only functions and the function
attributes remain exact, as do all five image hashes; raw changes are confined
to debug sections.

`MailList_control::TempResDataDel` keeps each array deletion, pointer reset
and `flg = 1` on the guard line. Separate actions add six source rows. The
short guards and recorded gaps reproduce the complete five-row table at
lines 771 through 785. Preserve the unsigned-byte result local, conditional
flag updates, kanji-array destruction and pointer-array deletion. All 35
compiler-only functions and the function attributes remain exact, as do all
five image hashes; raw changes are confined to debug sections.

`ccEffObj::DrawNoAnm` uses the existing `UpdateLWMatrix()` API rather than
expanding its parent test, matrix copy, flag reset and parented update. The
inline call removes three extra source rows. A short inactive-pattern return
lets the update, effect draw and closing brace occupy retail's final three
lines. Together these forms reproduce the complete seven-row table at lines
4667 through 4673. Preserve the inactive pattern, matrix behavior and existing
positioned effect-draw API. All 158 compiler-only functions and the function
attributes remain exact, as do all five image hashes. Raw changes are confined
to debug sections and private literal numbers; the complete data audit passes.

`ccBoss02::Pattern03` keeps its body-hit restoration, command-target entry
and entry-flag reset on the erased-target guard line. Separate actions add
rows at `+0x3C`, `+0x54` and `+0x60`. The short guard and recorded gaps
reproduce the complete six-row table at lines 2128 through 2138. Preserve the
virtual body-hit call, action order, counter increment and strictly-greater
timeout. All 54 compiler-only functions and the function attributes remain
exact, as do all five image hashes. Only the line table changes.

Moving `ccBoss07::_SpikeShotCB` into its class does not explain retail's
single row at source line 200. With the existing hit helper defined before
the class, all 32 compiler-only functions and callback attributes remain
exact, but rows at `+0x24` and `+0x9C` remain. A forward declaration alone
leaves an actual helper call because MWCC has not seen the inline body. The
trial is reverted; retain the existing callback and helper until stronger
evidence explains its source form. Do not infer a one-line table merely from
a member being defined inside its class.

`SetAnalogStick` keeps each dead-zone assignment and both magnitude/angle
clamps on their guard lines. Its square-root calculation and magnitude scale
share one source line. Keep the angle branch's closing brace separate from
its zero-angle `else`: joining them removes the row at `+0x130` and shifts
the preceding store's source attribution. These forms and recorded gaps
reproduce all 21 rows at lines 85 through 119. Preserve the integer squares,
float operation order, dead-zone thresholds, saturation, output stores and
return values. The owning system unit includes this source; all 145
compiler-only functions and the function attributes remain exact, as do all
five image hashes. Raw changes are confined to debug sections.

`ccModelDmaTag_GetUseSize` does not recover its five missing rows by
wrapping the final `0x400` conditional term onto another source line. MWCC
keeps the entire return expression attributed to its first line. Retail
records only the `n` local, matching its existing quotient register. Reusing
`vertexNum` for the preceding per-block terms restores some row boundaries
but changes native code in both this function and its inlined
`ccSetModelPacket` caller. Both trials are reverted; retain the original
expression until its source structure is supported by stronger evidence.

`kyviaCore::StartInit` follows its matched `ActionStart` sibling through
the particle generator's existing `SyncPos(pos)` API. Its inline expansion
keeps the sync-type bit reset and position-pointer store together, removing
the row at `+0x120`. Short height-selection guards remove rows at `+0x3C`
and `+0x44`. These forms and recorded gaps reproduce the complete 17-row
table at lines 926 through 956. Preserve local names, types and order, random
rotation, vector operations, virtual draw enable, generator allocation and
startup, flag updates and special-point setup. All 46 compiler-only functions
and the function attributes remain exact, as do all five image hashes. Raw
changes are confined to debug sections and private literal numbers; the complete
data audit passes.

`WORLD_MAN::WORLD_MAN` follows the matched constructor array-clear form:
empty loops with `entryFlag[i++] = 0` and `dungeon[i++] = 0` as their
increment expressions. Separate stores and index increments add four rows.
The empty loops and recorded gaps reproduce all 23 rows at lines 550 through
600. Preserve the recorded `i` local, array bounds, clear order, both buffer
sampling allocations and shade configurations, word-parameter allocation and
zeroing, and final transition-mode reset. All 74 compiler-only functions and
the function attributes remain exact, as do all five image hashes; raw changes
are confined to debug sections.

`ccRtownPC::whatShop` keeps each merchant-name copy and `break` on its
case line, removing five extra branch rows. The search's match-and-break
guard fits on one line before the loop-closing row. These forms and recorded
gaps reproduce all 18 rows at lines 2172 through 2195. Preserve the five
merchant names and their order, town-index lookup, default failure return,
chunk lookup, position copy, direction calculation and final shop index. All
15 compiler-only functions and the function attributes remain exact, as do
all five image hashes. Only the line table changes.

`Audio_control::AddStrList` follows the matched wave-list builder by pairing
vector insertion with its cached-size update. Keep the four stream-number
assignments on their guards and the two zero-initialized index/number locals
on one source line, preserving declaration order. These forms remove ten
extra rows and, with recorded gaps, reproduce all 16 rows at lines 413 through
448. Preserve the stream-unlock test, sentinel, threshold table, final
greater-or-equal guard, both vector insertions and index increment. All 22
compiler-only functions and the function attributes remain exact, as do all
five image hashes; raw changes are confined to debug sections.

`ccOpening_Control::PlayBootMemCard` keeps state/error assignments and
boot-animation deletion/reset on their short guard lines. Assign the
`AnimateForward` result to recorded `checkSW` in its completion guard, with
the state increment on that line. These forms remove nine extra rows and,
with recorded gaps, reproduce all 26 rows at lines 1083 through 1128.
Preserve the zero initializer needed by the inlined animation path, independent
result tests, state transitions, animation/draw order and completion returns.
All 31 compiler-only functions and the function attributes remain exact, as do
all five image hashes; raw changes are confined to debug sections.

`ccOpening_Control::PlayOpeningStream` pairs each selected stream number
and frame limit on its volume/parody guard line, removing sixteen extra
rows. Initialize `tsmStrm` in its declaration, then retain the other locals
in their recorded order and function scope on the following line. These
forms and recorded gaps reproduce all 34 rows at lines 1009 through 1078.
Preserve every stream/frame pair, both readiness waits, one-shot flash flag,
cancel and timed flashes, completion test and final thread deletion. All 31
compiler-only functions and the function attributes remain exact, as do all
five image hashes; raw changes are confined to debug sections.

`ccOpening_Control::MoveCurNut` keeps the lower cursor clamp and both
assignments on its guard line. The upper clamp retains a separate test row
but pairs the cursor assignment and `SW` reset on the following line.
These forms remove three extra rows and, with recorded gaps, reproduce all
17 rows at lines 1326 through 1354. Preserve both input-repeat calls, cursor
changes, inactivity resets, selection update and sound. All 31 compiler-only
functions and the function attributes remain exact, as do all five image
hashes; raw changes are confined to debug sections.

`MailList_control::ReplyMail` places its redraw-delay assignment and break
on the `Redel` guard line. Its initial sound and alpha saturation also use
short guards, removing four extra rows. Retain the separate confirmation
reset stores, switch fallthrough and both early breaks; the last case needs
no trailing break. With recorded gaps, all 24 rows at lines 1124 through
1182 match retail. All 35 compiler-only functions and the function attributes
remain exact, as do all five image hashes; raw changes are confined to
debug sections.

`MailList_control::~MailList_control` retains the separate `kanji` test
and array-delete rows, while the following eight guarded deletes occupy
their guard lines. Keep the `OldPhot` and `NowPhot` resets on their respective
guards. This removes ten extra rows and, with recorded gaps, reproduces all
18 rows at lines 224 through 255. Preserve ownership, deletion order, the
unconditional final deletes and the compiler's vector-member destruction.
All 35 compiler-only functions and the function attributes remain exact,
as do all five image hashes; raw changes are confined to debug sections.

`MailList_control::AddMailList` keeps each vector insertion and cached
mail count on its parody-selection guard or else line, removing four extra
rows. The zero-status continue is also a short guard, placing switch dispatch
on the following recorded line. Keep the five locals in their original order
and scope; their declarations and `NewFlg` initialization share the first
statement row. With recorded gaps, all 26 rows at lines 567 through 640 match
retail. Preserve `GetMailOrder`, the status transition, unread counts, table
selection and insertion order. All 35 compiler-only functions and the function
attributes remain exact, as do all five image hashes; raw changes are confined
to debug sections.

`MailList_control::SubReplyMail` nests `Resflg != 2` after the existing
state, pad and menu checks. Its comparison owns the missing row at `+0x164`.
Six short state guards remove the six extra assignment/call rows. Preserve
the case-13 redraw block and its separate else-if path, switch fallthrough,
all recorded locals and the unused initializer. With recorded gaps, all 31
rows at lines 1222 through 1295 match retail. All 35 compiler-only functions
and the function attributes remain exact, as do all five image hashes.
Raw changes are confined to debug sections and normalized private numeric
suffixes; the data audit passes.

`MailList_control::PreviewRes` puts the scroll-offset assignment, guarded
preview draw and two flag-dependent state assignments on their guard lines,
removing four extra rows. Its case-16 break uses a short else arm; the
fallthrough `case 17` label shares the `MoveLine` call row. With recorded
gaps, all 37 rows at lines 1617 through 1716 match retail. Preserve both
inlined `WriteMail` paths, the repeated state-19 test, pointer transfers,
response flags and recorded locals. All 35 compiler-only functions and the
function attributes remain exact, as do all five image hashes; raw changes
are confined to debug sections.

`MailList_control::ResWindow` keeps each selected height/width pair on its
size-selection branch line. Its tile-texture choices and right-edge overrides
also use short guard/else arms, removing fourteen extra rows. With recorded
gaps, all 28 rows at lines 1741 through 1789 match retail. Preserve the three
drawing loops, inclusive width bounds, negated float comparisons, packet
calls and `BottomRowY` evaluation. All 35 compiler-only functions and the
function attributes remain exact, as do all five image hashes; the raw
object changes only in `.line`.

`ccEntryCtrl::entryCircleObject` chains its four `-1` parameter assignments
as `param[0] = param[1] = param[2] = param[3] = -1`. Evaluation retains the
original stores to indices 3, 2, 1 and 0 while removing three extra rows.
With recorded gaps, all 33 rows at lines 2039 through 2168 match retail.
Preserve both random-selection switches, `ccRandomRegisterEnemy`, the
parameter-copy and direction helpers, root override and entry overloads.
All 56 compiler-only functions and the function attributes remain exact,
as do all five image hashes; raw changes are confined to debug sections.

`ccBoss02Slave::ccBoss02Slave` pairs `n = 10` with its parameter-setup
call and `CMPSTR = "x21"` with its CCS lookup. The two setup/call rows remove
two extra entries and, with recorded gaps, reproduce all 22 rows at lines
3911 through 3962. Preserve the recorded locals and their order, base
construction, draw disable, allocations, mirror backlink and quake vector.
All 54 compiler-only functions and the function attributes remain exact,
as do all five image hashes; the raw object changes only in `.line`.

`ccBoss02::Pattern11` uses short direction-selection arms and angle clamps,
and keeps `ResetData` plus the return on the camera-completion guard line.
These forms remove six extra rows and, with recorded gaps, reproduce all
25 rows at lines 2589 through 2638. Preserve the initial range check and
separate distance exits, camera-derived angle, negated upper comparison,
character hold and virtual speed-up call. All 54 compiler-only functions
and the function attributes remain exact, as do all five image hashes;
the raw object changes only in `.line`.

`ccBoss02::Pattern07` uses short target-copy, orbit-direction and angle-clamp
guards, removing five extra rows. With recorded gaps, all 29 rows at lines
2268 through 2332 match retail. Preserve local declaration order, signed
random remainder and absolute value, vector clears, the negated upper-angle
comparison, separate reset-test/call rows and the final matrix/vector calls.
All 54 compiler-only functions and the function attributes remain exact,
as do all five image hashes; the raw object changes only in `.line`.

`ccBoss02::Main` leaves its single party-affect call under an unbraced
conditional. Bracing that call gives the loop's following nop an extra row
at `+0xe4`; the unbraced form retains the separate target-test and call rows.
Pair the two reserve-menu reset stores on each path and use a short stage-draw
guard to remove the other three extra rows. All 47 retail row addresses now
match; relative source-line spacing still differs. Preserve the menu predicates,
party loop, stop handling, virtual dispatch, animation path and final hold reset.
All 54 compiler-only functions and the function attributes remain exact,
as do all five image hashes; raw changes are confined to debug sections.

`ccBoss02::ResetData` keeps `!lockPlayer` as an outer guard and the target
test as a short nested guard containing `OnBodyHit`, `EntryCmndTarget` and
the `EntryFlg` reset, matching `Pattern03`'s three-action guard. This restores
the missing `+0x1c` test row and removes three extra action rows. With recorded
gaps, all 18 rows at lines 1577 through 1598 match retail. Preserve every
subsequent state store, virtual speed-up call and HP snapshot. All 54
compiler-only functions and the function attributes remain exact, as do all
five image hashes. Raw changes are confined to debug sections and normalized
private numeric suffixes; the data audit passes.

`ccBoss02::GetRndSkill_INIS` initializes its recorded `NUM` local to the
default skill ID 1, assigns the selected table value in each switch arm,
and returns `NUM` after dispatch. Keep the signed remainder and `abs` inside
the table index. This restores the initializer/dispatch and first-arm break
rows while removing the separate index/return rows. With recorded gaps,
all seven rows at lines 2739 through 2757 match retail. All 54 compiler-only
functions and the function attributes remain exact, as do all five image
hashes. Raw changes are confined to `.line` and normalized private numeric
suffixes; the data audit passes.

`ccBoss02::RndTarget` counts the party list with a separate root assignment
and a `while` loop whose body advances `pc`. This restores the two missing
loop rows at `+0x24` and `+0x38`. Pair the initial zero stores and keep the
retry decrement, random reseed and goto on their guard line to remove four
extra rows. With recorded gaps, all 22 rows at lines 2866 through 2903 match
retail. Preserve local order and scope, signed random selection, retry value,
fallback HP scan and `GetCmndLink` accessor. All 54 compiler-only functions
and the function attributes remain exact, as do all five image hashes.
Raw changes are confined to `.line` and normalized private numeric suffixes;
the data audit passes.

`ccBoss02::Pattern08` nests its initial range test under `cou == 0`, with
the `ActionFlg` store on the range-test line. This restores the missing
`+0x28` row. Short alternating-direction arms pair each angle update and
`EnyFlg` store; short angle clamps remove the remaining extra rows. With
recorded gaps, all 25 rows at lines 2339 through 2399 match retail. Preserve
the later combined range test, distance timeout, sound, camera-angle order,
float comparisons and random fallback decision. All 54 compiler-only functions
and the function attributes remain exact, as do all five image hashes.
Raw changes are confined to `.line` and normalized private numeric suffixes;
the data audit passes.

`ccBoss02::Pattern10` pairs each `RotPoint` division and following `Rot`
addition on one line. Short particle-distance, lower-angle, final-alpha and
pattern-number guards remove the other extra rows. With recorded gaps, all
80 rows at lines 2425 through 2583 match retail. Preserve the six-state switch,
particle construction and null-check order, vector/matrix calls, upper-angle
sounds, explicit double comparison and every transition. All 54 compiler-only
functions and the function attributes remain exact, as do all five image
hashes; the raw object changes only in `.line`.

`ccBoss02::Think` pairs its affect-counter increment and short wrap guard.
Both action paths use short completion/decision and switch/return guards;
the fallback direction store is also a short guard. Each following target
guard keeps its `PosA` store on the test line and its return on a separate
row. These layouts remove fourteen extra rows. Recorded gaps require the
two cuddled fallback `else` clauses, case labels paired with `ParticularCount`,
and grouped empty-case labels. All 39 rows at lines 1431 through 1568 match
retail. Preserve repeated target tests, float truth tests, both state paths,
returns and dispatch. All 54 compiler-only functions and function attributes
remain exact, as do all five image hashes; raw changes are confined to debug
sections.

`ccBoss02::ActionDecision` uses short guards for pattern-table selection,
the movement counter, repeated target direction/distance updates, the lock
state, target-position pointer and escape flag. These remove thirteen extra
rows. With recorded gaps, all 48 rows at lines 1617 through 1721 match retail.
Preserve the double-precision PP thresholds and branch order, repeated target
tests, target acquisition, recorded unused local, final state stores and
pointer fallback. All 54 compiler-only functions and function attributes
remain exact, as do all five image hashes; raw changes are confined to debug
sections.

`ccBoss02::AllAttack` uses short descent, particle-distance, height and
completion-transition guards, removing five extra rows. Pair the `Trot` and
`Tsca` declarations without changing local order or scope. The flash pragma
sits before the `actCount == 3` test so the following call can occupy its
recorded line; prepend a zero entry for that intervening integer constant.
Moving the original five-entry pragma across the test without that entry
changes flash-argument scheduling. With recorded gaps and the six-entry
sequence, all 53 rows at lines 3373 through 3488 match retail. Preserve the
inlined party-range hold, effect setup, null-check order, animation/draw path
and completion stores. All 54 compiler-only functions and function attributes
remain exact, as do all five image hashes; raw changes are confined to debug
sections.

`ccBoss02::IceAttack` uses a short upper-angle guard, pairs `Rot2` setup
with its matrix call, and keeps each missile-launch arm on its guard/else
line. These remove five extra rows. Pair the `Y, Z` and `Rot, Rot2`
declarations without changing local order or scope. With recorded gaps,
all 54 rows at lines 3494 through 3588 match retail. Preserve the initial
angle calculation, signed random conversions, double scaling expression,
three vector paths, matrix order and callback distinction. All 54 compiler-only
functions and function attributes remain exact, as do all five image hashes;
the raw object changes only in `.line`.

`ccBoss02::ThunderAttack` uses short upper/lower angle clamps and missile
launch arms, removing five extra rows. Pair the float declarations as in
`IceAttack`; the retained unused `Rot2` assignment shares the following
vector-transform row. With recorded gaps, all 53 rows at lines 3594 through
3684 match retail. Preserve thunder's signed lateral formulas, random-angle
reuse, case-2 direction reset, double scaling, single matrix rotation and
callback distinction. All 54 compiler-only functions and function attributes
remain exact, as do all five image hashes; raw changes are confined to debug
sections.

`ccBoss02::BlazeAttack` uses the same short angle clamps and launch arms
verified in `ThunderAttack`, removing five extra rows. Pair its float
declarations and retain the unused `Rot2` assignment on the second vector
transform's row. With recorded gaps, all 53 rows at lines 3689 through 3780
match retail. Preserve blaze's absolute-value lateral formulas and 400-unit
offsets, double scaling, case-2 direction reset, single matrix rotation and
callback distinction. All 54 compiler-only functions and function attributes
remain exact, as do all five image hashes; the raw object changes only in
`.line`.

`ccBoss02::Affect` follows the matched base-class handler's nested lock
rejection: affect type 21 bypasses separate action-lock and player-lock
returns. Use short HP clamps and put the shield call on its guard line,
retaining the separate return row. Case 21 writes `mhp / 10` to `HP` and
`maxHP` in separate statements, as in the base class; copying `HP` would
reload it. These restore three missing rows and remove three extra rows.
Pair the short declarations and use the verified cuddled cheat-HP `else`;
with recorded gaps, all 47 rows at lines 1103 through 1235 match retail.
Preserve all damage/recovery branches, skill checks and PP stores. All 54
compiler-only functions and function attributes remain exact, as do all five
image hashes. Raw changes are confined to debug sections and normalized
private numeric suffixes; the data audit passes.

`ccBoss02Slave::EnemyBurst` uses short summon-ring guards and both pairs of
angle clamps, as in the matched boss02 attack handlers. These remove six
extra rows. With recorded gaps, all 41 rows at lines 4344 through 4436 match
retail. Preserve the two independent ring checks, particle setup and vector
calls, mixed float/double angles, late local declarations, ring lookup table,
both ring effects and both sounds. All 54 compiler-only functions and function
attributes remain exact, as do all five image hashes; the raw object changes
only in `.line`.

`ccBoss02Slave::Think` uses short angle clamps, start-sound, ring-position
and post-decrement quake guards. These remove five extra rows, following the
matched slave burst and boss02 attack guards. With recorded gaps, all 56 rows
at lines 4172 through 4308 match retail. Preserve the separate start-count
decrement, both state paths, target calculations, virtual draw/action calls,
mirror completion and every final state store. All 54 compiler-only functions
and function attributes remain exact, as do all five image hashes; raw changes
are confined to debug sections.

`ccBoss02::SwitchActionPattern` uses short entry-flag, after-image and
back-step guards. Pair `endFlg` and `ActionStartFlg` only in case 16 and the
default arm; the corresponding case-29 stores retain separate rows. Keep
both final target-cleanup actions on their guard line. These remove 28 extra
rows and, with recorded gaps, reproduce all 134 rows at lines 1743 through
2057. Preserve both independent particle-setup paths and their local scopes,
all dispatch arms, repeated state tests, separate epitaph transitions, blur
accessors and lock/unlock order. All 54 compiler-only functions and function
attributes remain exact, as do all five image hashes; raw changes are confined
to debug sections.

`ccBoss02::Action` pairs each random-direction assignment with its sound
call and uses short epitaph, completion-flag and monster-wrap guards. Both
rotation guards keep their three stores on the test line and the return on
its own row, as in the matched `Think` and `Affect` handlers. These remove
fifteen extra rows. The slave-completion scan uses an early zero-end-flag
break, retaining the repeated accessor test and pointer advance on successive
rows. Drop empty case wrappers and redundant last-arm breaks; keep the
recorded case-label/action pairs, grouped empty cases and switch-closing
brace/break pairs. The two rotation fallback `else` clauses share their
preceding brace lines. Move case 5's speed pragma before `SetCameraEyes`;
that call introduces no intervening literals, so the sequence stays unchanged.
With recorded gaps, all 176 rows at lines 604 through 1001 match retail.
Preserve all loops and local declarations/scopes, both animation paths,
float/double comparisons, camera APIs, virtual calls and return paths.
All 54 compiler-only functions and function attributes remain exact, as do
all five image hashes. Raw changes are confined to debug sections and
normalized private numeric suffixes; the data audit passes.

`kyviaGomora::RndTarget` follows the matched boss02 sibling: assign the
party-list root before a `while` loop that counts and advances the link,
pair the initial zero stores, and keep retry decrement, reseed and goto on
the guard line. This restores two missing rows and removes four extra rows.
Group the six declarations onto two lines without changing their order or
scope. With recorded gaps, all 22 rows at lines 1794 through 1831 match
retail. Preserve signed random selection, the retry value, first-living-player
fallback and link accessor. All 32 compiler-only functions and function
attributes remain exact, as do all five image hashes; only `.line` changes.

`ccBossKyvia04::KyviaRndTarget` uses the same separate root assignment,
counting `while` loop, paired zero stores and short retry guard as the
matched boss02 and Gomora siblings. Its fallback also separates root setup
from the `for` initializer and advances the link in the body. These restore
four missing rows and remove four extra rows. Group the recorded declarations
onto two lines without changing order or scope. With recorded gaps, all 21
rows at lines 1902 through 1939 match retail. Preserve Kyvia04's additional
zero-HP predicate, its short-circuit order, both link accessors, signed random
selection and living-player fallback. All 40 compiler-only functions and
function attributes remain exact, as do all five image hashes. Raw changes
are confined to `.line` and normalized private numeric suffixes; the data
audit passes.

`ccPGuso::burpEff` keeps each growth-stage case label, two offset stores,
scale assignment and break on one row. These remove eleven extra rows.
Pair the `p` and `s` declarations without changing local order or scope;
with recorded gaps, all 21 rows at lines 2431 through 2459 match retail.
Preserve the separate vector-component rows, vector clears, matrix order,
all stage constants, uninitialized out-of-range scale behavior and smoke
arguments. All 30 compiler-only functions and function attributes remain
exact, as do all five image hashes; only the raw `.line` section changes.

`ccPGuso::evoEff` keeps each growth-stage case label, both offset stores
and break on one row, as in the matched `burpEff` sibling. This removes
seven extra rows. With recorded gaps and its own source anchor, all 22 rows
at lines 2464 through 2498 match retail. Preserve the four local declarations,
random lateral offset, separate component updates, vector clears, matrix
order and evolution-specific smoke arguments. All 30 compiler-only functions
and function attributes remain exact, as do all five image hashes; only the
raw `.line` section changes.

`ccPgAdultCheck` uses short validation returns and keeps each inner type
case's assignment and break on its label row, following the neighboring
effect switches. These remove ten extra rows. The four town fallback `else`
clauses share their preceding brace lines. With recorded gaps, all 35 rows
at lines 2567 through 2624 match retail. This leaf function's first row belongs
to `result = -1`, so its declarations precede that row. Preserve local order
and scope, both save-data accessors, all town/type IDs, early `-1` returns
and the final ID subtraction. All 30 compiler-only functions and function
attributes remain exact, as do all five image hashes; raw changes are confined
to debug sections.

`ccPGuso::move` uses short marker-wrap and position-counter guards and
cuddles the collision-angle `else if` clauses. These remove seven extra rows.
Group the recorded locals onto three lines without changing declaration order
or scope; the remaining movement/marker `else` clauses also share their
preceding brace lines. With recorded gaps, all 51 rows at lines 951 through
1027 match retail. Preserve the nonempty marker loop, both movement speeds,
angle conversions and narrowing, float comparisons, marker accessor, terrain
query, old-position copy and final counter increment. All 30 compiler-only
functions and function attributes remain exact, as do all five image hashes;
raw changes are confined to debug sections.

`ccSetChibiGuso` keeps each spawn case's label, `setDog` call and break on
one row, following the matched adult-check and effect switches. This removes
eighteen extra rows. The area and town rejection returns use short guards;
with recorded gaps, all 38 rows at lines 2051 through 2111 match retail.
Preserve both local declarations, the three-type loop, town-specific adult
IDs, growth/save accessors, complete-type early return, seven separate growth
resets and four young-form IDs. All 30 compiler-only functions and function
attributes remain exact, as do all five image hashes; only the raw `.line`
section changes.

`dogAction` uses short level/size message-selection arms and a short adult
message-reset guard, removing five extra rows. Pair the first three guarded
case bodies' closing braces with their breaks and omit the redundant final-arm
break. With recorded gaps, all 50 rows at lines 2116 through 2239 match retail.
Preserve all action locks and state stores, message fallbacks, chat calls,
both camera paths, `SetDiscPos` and the guarded deletion. All 30 compiler-only
functions and function attributes remain exact, as do all five image hashes;
only the raw `.line` section changes.

`ccPGuso::evoActChibi2` assigns `1.5f` separately to `pgScale` and
`scale[0]`, recovering the missing store row at `+0xd4`. Retain the following
`pgScale` reads and growth-struct copy. The inner scale-animation `else`
shares its brace line, and case 1's closing brace shares its break line.
All 33 source-line/column pairs at lines 1230 through 1282 now agree, but the
frame-30 test still starts at `+0x1e0` instead of retail's `+0x1e8`. The existing
frame accessor and reversed comparison do not move that row; a single-case
switch changes native code. Keep the original conditional pending stronger
evidence. All 30 compiler-only functions, function attributes and five image
hashes remain exact. Raw changes are confined to debug sections and normalized
private numeric suffixes; the data audit passes.

`ccRegisterInu` keeps each inner type/growth case's label, NPC registration
and break on one row, as in the matched spawn helper. This removes 31 extra
rows. With recorded gaps, all 75 rows at lines 381 through 520 match retail.
Preserve both locals, all four nonempty type loops, town-specific adult IDs,
separate level-4 guards, young-form registration switches, the first town's
four initial registrations and each town's final NPC. All 30 compiler-only
functions and function attributes remain exact, as do all five image hashes;
raw changes are confined to debug sections.

`ccPGuso::ccPGuso` keeps each growth-scale and town/disc case's label,
assignment and break on one row, removing six extra rows. The three fallback
`else` clauses share their preceding brace lines. With recorded gaps, all
84 rows at lines 535 through 667 match retail. Preserve both locals, base
construction, entry copy, affect callbacks, collision setup, growth copy,
resource allocations, animation note callbacks, marker setup, chained action
stores, trait differences and destruction callback. All 30 compiler-only
functions and function attributes remain exact, as do all five image hashes;
raw changes are confined to debug sections.

`ccCheckSkillUseful` assigns the party member in its outer condition and
leaves the party `for` and outer test unbraced. The nested skill/dead-state
check retains its own row. Combining both tests loses `+0x6c`; bracing the
loop adds `+0xa0`. The command-list scan combines its type, range and dead-state
predicates in their original short-circuit order. These recover all 35 row
addresses and remove four extra rows. Keep the five declarations and initial
zero store on one row, and cuddle the boss-personality `else if`; with recorded
gaps, the complete table at lines 110 through 163 matches retail. Preserve
the character accessors, both typed `ep` scopes, PP traversal/continue paths,
camera test and return behavior. All four compiler-only functions and function
attributes remain exact, as do all five image hashes. Raw changes are confined
to debug sections and normalized private numeric suffixes; the data audit passes.

`ccTransCode2Name` retains its infinite name-copy loops with compound
capacity/end-of-name exit guards. Keep each copy and its explicit read/write
index increments on one row; literal-copy branches likewise pair the store
and write-index increment. These remove eight extra rows. Initialize each
scoped `readIndex` at declaration. With recorded gaps, all 26 rows at lines
361 through 405 match retail; the first row is the `writeIndex` initializer.
Preserve the outer bounds disjunction, name accessors, signed name bytes,
both local scopes and two-character substitution advance. A bounded `while`
with post-incremented copies changes native loop scheduling. All 24 compiler-only
functions and function attributes remain exact, as do all five image hashes.
Raw changes are confined to debug sections and normalized private numeric
suffixes; the data audit passes.

`searchFname` scans both extensions with `for` headers containing index
initialization and increment. Pair the error loop's `SetLocate` and
`MakePacketStr` calls on one row. These remove five extra rows. Use short
comparison/break guards and cuddle the category `else`; with recorded gaps,
all 32 rows at lines 1240 through 1289 match retail. Preserve all four locals,
category-19 handling, sentinel comparisons, candidate-only uppercase conversion,
font APIs and the nonempty missing-file loop. All 16 compiler-only functions
and function attributes remain exact, as do all five image hashes. Raw changes
are confined to `.line` and normalized private numeric suffixes; the data
audit passes.

`ccSoundMain` keeps each stage-dispatch case label, sound-update call and
break on one row, removing three extra rows. With recorded gaps, all 27 rows
at lines 321 through 417 match retail. Preserve all three locals, thread
name/mask setup, sound allocation, command order, output-mode wrapper,
standby store, RPC-thread launch, global resets and the nonempty service loop.
Retain its `gameStart` gate and all three stage branches. All 32 compiler-only
functions and function attributes remain exact, as do all five image hashes;
raw changes are confined to debug sections.

`ccEntryCtrl::entryEnemyObject` separates the parameter gate from its
nested random test, recovering `+0x28`, and chains all four parameter sentinel
assignments as in the matched `entryCircleObject` sibling. The right-to-left
assignment order preserves the original stores while removing three extra
rows. Leave the outer gate unbraced; with recorded gaps, all 17 rows at lines
1962 through 2017 match retail. Preserve both locals, random ID dispatch,
entry-copy/vector APIs, root/land fields, entry call, trap effect and sound.
All 56 compiler-only functions and function attributes remain exact, as do
all five image hashes. Raw changes are confined to debug sections and
normalized private numeric suffixes; the data audit passes.

`DUNGEON::Generate` initializes its sole local as `int k = 10;`, keeping
retail's adjacent prologue and initializer rows. Its forced four-floor,
single-floor, and room-count clamp assignments share their guard rows, as do
the neighboring dungeon entry guards. The previous-room branch keeps both
statements and its closing-brace row; `} else SetRoom(0, 0);` on that row
removes a separate fallback-call row. All 21 rows reproduce retail lines
3560–3592 byte for byte. Both generation loops retain multiline bodies, and
the native object, local records, and all five image hashes remain exact.

`DUNGEON::CheckEntryCircle` tests the room's event flag separately from
its floor/index pair. The nested short return restores retail's row at
`+0x124` without adding a return row at `+0x13C`. Its no-edit return shares
the initial guard's row. Keep the four type-switch returns on separate rows:
retail records both the case labels and their exits. All 21 rows reproduce
lines 7346–7379 byte for byte, with the raw object's only change in `.line`.

`DUNGEON::CheckEntryItemBox` uses the same nested event-flag and
floor/index guards as `CheckEntryCircle`. Its short inner return restores
`+0x14C` and removes the separate return row at `+0x164`. Keep both random
checks as explicit integer returns; the final fallback is `} else return 1;`
to fit the closing row without changing code or local records. All 25 rows
reproduce retail lines 7383–7425 byte for byte; only `.line` changes in the
raw object, and all 54 dungeon functions and five image hashes remain exact.

`DUNGEON::EntryBreakObject` keeps its type-eight/type-nine return on
the guard row. Like `CheckEntryCircle` and `CheckEntryItemBox`, it separates
the event-flag gate from the room level/block test, restoring `+0xA0` without
an extra return row. Nesting only the block comparison starts at `+0xB0`
instead. Preserve `GetBlock`, the four-element object-type local and every
switch store and entry call. All 35 rows reproduce lines 3144–3201 byte for
byte, preserving native code and local records. Raw changes are `.line` and
compiler-number suffixes in `.strtab`; the data audit and five image hashes pass.

`DUNGEON::GetRoom2DPos` keeps its event-room size fallback on the
preceding brace row: `} else size = 80;` removes the separate `+0x134` row,
as in the short fallback of `Generate`. Preserve the inferred `EventRoomType`
call, the three normal minimap sizes, both integer coordinate conversions,
and the two signed half-size adjustments. All 18 rows reproduce retail lines
7239–7272 byte for byte; the raw object's only change is `.line`.

`DUNGEON::MakeRealMap` pairs `door` and `roomsize` assignments on each
of the three size cases' rows. This removes the extra `+0x74`, `+0x84` and
`+0x94` rows while retaining the following break rows. The nested fill loops,
four directional exit updates, declaration order and documented repeated
`k` read remain intact. All 39 rows reproduce retail lines 2498–2554 byte for
byte; native code, data, relocations and local records remain exact.

`DUNGEON::SetWater` keeps the two magma palette changes with their
`clutType` guards, removing the separate call rows at `+0x4E4` and `+0x514`.
The tests remain independent. Preserve the three water animations, texture
replacement, coordinate helpers, search-result lifetime and magma effect
loop. All 51 rows reproduce retail lines 4814–4922 byte for byte, with only
`.line` changed in the raw object.

`DUNGEON::CloseDoor` keeps each `ChangeDungeonAnmClut` call with its
`clutType` guard, as in `SetWater`. This removes the separate call and closing
rows at `+0x520`/`+0x584` and `+0x59C`/`+0x5FC`, preserving both independent
tests and the helper's type exclusion and palette traversal. The animation
switch, matrix transforms, hit setup and search-result lifetime remain intact.
All 63 rows reproduce retail lines 5716–5813 byte for byte; only `.line`
changes in the raw object.

`DUNGEON::SetAnmObject` keeps its type and capacity returns on their
guard rows and both independent palette calls on their `clutType` rows, as
in `CloseDoor`. This removes six extra rows without changing search-result
cleanup or palette traversal. `int i; int k = 0;` shares a row, followed by
`sceVu0FVECTOR p, dmy, rot;` and the matrix declaration, preserving every
local's scope and order within retail's initializer gaps. Retain the distinct
`anmobj2[i]` matrix-copy destination and `anmobj2[k]` setup accesses.
All 37 rows reproduce retail lines 4749–4808 byte for byte, with native code,
data, relocations and local records unchanged.

`FOOT::Move` keeps its six guard returns on the test rows: the blocked
exit, two destination bounds, per-cell bounds, occupied-cell rejection and
validation-only success. This removes seven extra rows, including the
per-cell bounds guard's closing row. Preserve all six locals in order, both
nested validation loops, the size/offset switches and four directional exit
writes. The first row is the exit test, not the function brace. All 66 rows
reproduce retail lines 1121–1246 byte for byte, preserving the native object
outside debug sections.

`FOOT::CheckDirection` combines each bounds test with the current
room's door bit, then checks the two neighboring door bits in a nested
condition. This restores rows at `+0xB0`, `+0x174`, `+0x224` and `+0x2D4`
and removes the earlier rows at `+0x68`, `+0x12C`, `+0x1DC` and `+0x28C`.
Keep all link sources, including the first direction's repeated source cell,
and the three locals in their original order. The first row is `d = 0;`.
All 32 rows reproduce retail lines 1252–1312 byte for byte; only `.line`
changes in the raw object.

`DUNGEON::SetObject` uses short type/capacity returns and keeps both
independent palette calls with their guards in each animation path, like
`SetAnmObject`. These remove nine extra rows. Group `int i, k;` and
`sceVu0FVECTOR p, dmy, rot;` to fit the constructor gap without moving locals.
The two matrix copies still index `anmobj[i]`, with the indexing caveat on
the statement row; setup continues to use `anmobj[k]`. Preserve all five
registration loops, the random object switch and both animation paths.
All 118 rows reproduce retail lines 5232–5376 byte for byte, preserving
native code, data, relocations and local records.

`DUNGEON::SetLight` places its three initialized integer declarations
on one row, preserving `i`, `j`, `cnt` order, and keeps seven capacity returns
on their guard rows. These remove eight extra rows. Pair each `ROOMLIGHT`
allocation with its color assignment to fit the following setup-call row;
the multi-light cases have no separate color row. Preserve the dead `j`
initialization and per-iteration `coord` reads documented below, all setup
helpers, effect variants and light registration. All 87 rows reproduce
retail lines 5037–5198 byte for byte, preserving native code, data,
relocations and local records.

`ccEffectCtrl::Main` keeps the active-layer assignment with its null
guard, as in `MainStr`, and the secondary-effect update with its status
guard. This removes extra rows at `+0x60`, `+0x64` and `+0xE0`. Preserve
both multiline effect loops, the three layer-three selections, fallback
selection and unused saved `alp`. All 13 rows reproduce retail lines
1465–1636 byte for byte, including the trailing gap before the closing brace;
native code, data, relocations and local records remain unchanged.

`effOpenTrapBox` keeps `r` and `v` initializers on one row and spells
the `sc` choice as short `if (sc == 0) m = 1;` / `else m = 0;` arms.
This removes the separate speed, true assignment and branch-closing rows
at `+0x3C`, `+0xD8` and `+0xDC`. Group `pp, tt` and the following `n`/`m`
declarations without changing their order or scope. Preserve the existing
`NewEffect`, vector helpers, `effWoodFragment`, `StartTableGenerator` and
sound call. All 20 rows reproduce retail lines 7477–7512 byte for byte,
preserving native code, data, relocations and local records.

`effAttributeGuard` keeps both failed target-validity returns on their
guard rows, removing `+0x30` and `+0x50`. Group the five vector declarations
in their original order, and cuddle the rotation fallback's `else` to fit
the gap before its first vector copy. Preserve `SetTarget`, both rotation
paths, the object-size switch and final scale/sound setup. All 33 rows
reproduce retail lines 5737–5806 byte for byte, with only `.line` changed in
the raw object.

`ccEffect::InitEffect` keeps `sn = effectSerialNum; effectSerialNum++;`
on one row, removing `+0x128`. Preserve the separate statements: retail
loads the global, stores `sn`, then reloads the global for its increment.
The table-selection `else` shares the preceding brace row to fit the gap
before the normal table lookup. Keep the vector helpers, bitfield writes,
local order, temporary-clear loop and effect-type allocation switch.
All 50 rows reproduce retail lines 1793–1873 byte for byte, preserving
native code, data, relocations and local records.

`effSmokeRock` keeps the fallback particle initialization and dispatch
on one row, `tf = -1; switch (c) {`, removing `+0x21C`. Group the four
integer declarations in their original order to fit the first-loop gap.
Preserve the particle-ID choices, random sequence, vector/matrix helpers,
`NewEffect`, `SyncPos`, and both generator paths. All 42 rows reproduce
retail lines 6380–6453 byte for byte; only `.line` changes in the raw object.

`effUpheavalFlash` keeps its palette sentinel initializers on one row
and the optional palette replacement with its guard, removing `+0x48` and
`+0x268`. Group `rn, i` and the `p1`/`p2`/`p3` declarations while retaining
all locals' order and scope. Preserve both `-1` initializers, every attribute
palette choice, the random sequence and movement setup. All 48 rows reproduce
retail lines 7885–7952 byte for byte; only `.line` changes in the raw object.

`effUpheavalFragment` pairs its palette sentinel initializers as in
`effUpheavalFlash`, and keeps the palette, fog and primitive-state updates
with their guards. These remove six extra rows. Group the initial integer
declarations without changing local order or scope. Preserve every effect,
life and palette choice, the separate scale branches, texture rotation and
random sequence. All 61 rows reproduce retail lines 7787–7879 byte for byte;
only `.line` changes in the raw object.

`effSmmonsFragment` keeps its optional palette and pattern writes on
their `t == 1` and `t == 2` guard rows, removing four extra call/write and
closing rows. Group `rn, i, t` in their original order to fit the first-loop
gap. Preserve every attribute choice, separate scale branch, texture
rotation, fog switch and random call. All 68 rows reproduce retail lines
8225–8338 byte for byte; only `.line` changes in the raw object.

`effMeteoFireBall2` uses the existing `SetTarget` helper, like the
matched target effects, removing the separate target-position copy row at
`+0x180`. Group the three sentinel initializers and keep the default fog
call and terrain-height choice on their guard rows. These remove six extra
rows. Group preceding declarations without moving any local, preserving
the assertion, every meteor variant, secondary-effect link and particle
sync fields. All 71 rows reproduce retail lines 6245–6374 byte for byte,
preserving native code, data, relocations and local records.

`effSkillStartEffect` uses short `if`/`else` arms for both effect-ID
choices and keeps the optional particle height on its guard row. The final
sound `else if` shares the preceding brace line. These remove six extra
rows while preserving the attribute-offset switch, particle offset/sync,
three ring calls and `SetTarget`. All 43 rows reproduce retail lines
8999–9089 byte for byte; only `.line` changes in the raw object.

The `ccSkillParam` overload of `effSkillStart` uses the same short
choices and height guard as `effSkillStartEffect`; its non-skill `else if`
keeps its own row, while the sound `else if` shares the preceding brace.
These remove eight extra rows. Preserve both skill-type checks, the
item-dependent force-ring gate, particle synchronization and `SetTarget`.
All 49 rows reproduce retail lines 8887–8993 byte for byte, with only `.line`
changed in the raw object.

`ccEffectCtrl::~ccEffectCtrl` keeps each of its five guarded deletes on
its condition row and shares the two table-selection/cleanup `else` braces.
These remove five extra rows. Preserve both nonempty deletion loops, local
order, and the retail bug that tests `ff[0]` before deleting `ff[1]` in both
force-field branches. All 42 rows reproduce retail lines 1385–1458 byte for
byte, preserving native code, data, relocations and local records.

`effSkillTornadeObjPos` keeps its selector assignment and `switch` on
one row, following the matched `effSmokeRock` dispatch. This removes the
extra row at `+0x54`. The texture branch shares its `else` brace to fit the
retail spacing. Preserve all seven locals in order, every effect/scale
choice, `TexOf`, fog selection and `SetOffset`. All 34 rows reproduce retail
lines 10380–10481 byte for byte; only `.line` changes in the raw object.

`ccBossEffIceMissile` construction keeps the model palette call and
particle-distance write with their null guards, following its matched
resource-delete guards. These remove two extra rows while preserving the
palette loop, stream/animation allocation order, synchronization helpers,
quake vector and all local declarations. All 47 rows reproduce retail
lines 1840–1933 byte for byte; native code, data, relocations and function
records remain unchanged. The full-definition type subsequence loses one entry,
while both type-position counts gain one; declaration mappings remain unchanged.

`ccBossEffLightningMissile` construction keeps the second generator
distance update and first generator start with their null guards, following
the matched ice-missile constructor. These remove two extra rows. Preserve
both generator allocations and synchronization helpers, the unconditional
first distance update and second start, quake vector and unused `ANMSTR`
local. All 39 rows reproduce retail lines 2148–2214 byte for byte, preserving
native code, data, relocations and function records. Both type-order
subsequences lose one entry and both position counts lose three; declaration
mappings remain unchanged.

`ccBossEffMeteoSworm` construction pairs the light range and squared
range writes, as in `ccBoss06` light setup, removing the extra row at
`+0x320`. Its declarations share the single row between the opening brace
and first stream call, retaining every type, order and scope. Keep the
meteor pointer advance after its padding write and the index increment in
the nonempty loop. All 45 rows reproduce retail lines 5632–5697 byte for
byte; native code, data, relocations and function records remain unchanged.

`ccBossEffThunderbolt` construction keeps its `PlaStr` assignment and
stream lookup on one row, removing the extra row at `+0x23C`. The six local
declarations occupy the two rows before the first member write, preserving
their types, order and scope. Keep both configuration branches, the palette
switch and both chunk lookups, breakpoint allocation and setup calls. All
55 rows reproduce retail lines 3058–3165 byte for byte; native code, data,
relocations and function records remain unchanged.

`ccBossEffFinalPhotonFlash::Explode` pairs its two sound calls on one
row, removing the extra row at `+0x4C`. Keep the generator-pointer
declarations together after `offset`, preserving every local in order and
scope. Retain the one-shot sound flag, all five generator/force-field
combinations, offset updates and final dust call. All 26 rows reproduce
retail lines 7276–7330 byte for byte; native code, data, relocations and
function records remain unchanged.

`ccBossEffBlazeMissile` construction shares its stream-name assignment
and lookup row, as in the matched thunderbolt constructor, and keeps both
particle-distance writes with their null guards, as in ice missile. These
remove three extra rows. Preserve animation setup, both generator/force-field
combinations, synchronization helpers, start order and quake vector. All 38
rows reproduce retail lines 2439–2515 byte for byte; native code, data,
relocations and function records remain unchanged. Type-entry and
full-definition subsequences lose one and two entries respectively, while
both position counts gain five; declaration mappings remain unchanged.

`ccBossEffStarDustFlash::_Concentrate` uses short `if`/`else` arms
for the zero-distance choice and groups its three effect-parameter writes.
These remove the three remaining extra rows without changing the block-form
transparency clamp. All 36 retail row addresses now agree; every source
line/column pair also agrees except the status increment at `+0x20C`, which
is on build line 8383 instead of retail 8382. Keep the separate closing brace
after the early return. Only `.line` changes in the raw object; native code,
data, relocations and function records remain unchanged.

`ccBossEffIceBreak::Draw` groups the four rotation-table writes,
removing three extra rows. Group both vector declaration blocks without
changing local order or scope, and retain the nonempty debris loop and all
three `effIceRock` calls. All 36 retail row addresses agree. The rows at
`+0x40`, `+0x70`, `+0x74` and `+0x104` remain one source line late; every
other source-line/column pair matches. Keep each flash `stale_hascall` list
at its verified call position: moving the first list before the function
and the second before its case guard changes native instructions and
function records. The retained layout preserves code, data, relocations
and function records. Both type-position counts lose three entries;
type-order subsequences and declaration mappings remain unchanged.

`ccBossEffThunderbolt::Draw` uses short radius-choice arms and keeps
both particle-distance writes with their null guards, removing four extra
rows. Group same-type outer declarations without changing order; each scoped
generator declaration shares its block-opening row to fit the following
setup row. Preserve both nonempty geometry loops, every matrix/vector
helper and random call, and the final lifetime/flag checks. All 76 rows
reproduce retail lines 3215–3362 byte for byte; native code, data,
relocations and function records remain unchanged. Both type-order
subsequences gain two entries, both position counts lose five, and the
variable-owned type-position count gains two; declaration mappings remain
unchanged.

`ccBossEffLightningMissile::Draw` keeps its start sound, particle
cleanup, three distance writes and camera shake with their guards, removing
six extra rows. Group same-type locals in order. The callback-result `if`
keeps its action on the next line without braces, while the outer `else`
shares its preceding brace; its controlling condition remains unchanged.
Preserve the double-precision impact threshold, all generator setup and
start calls, and the unused `Spoint` local. All 53 rows reproduce retail
lines 2219–2319 byte for byte; native code, data, relocations and function
records remain unchanged.

`ccBossEffBlazeMissile::Draw` keeps the start sound, scale clamp,
animation restart, five particle-distance writes and camera shake with
their guards, removing nine extra rows. Use the matched lightning-missile
callback layout, retaining the outer `else` and the inner action on its
own line. Group vectors, integer locals and scoped generator declarations
without changing order or scope. Preserve the scale loop, animation frame
lookup, double-precision impact threshold and all five generator sequences.
All 78 rows reproduce retail lines 2520–2668 byte for byte; native code,
data, relocations and function records remain unchanged. Both type-order
subsequences gain two entries. Type-entry and definition position counts
lose seven and six respectively, while the variable-owned position count
gains one; declaration mappings remain unchanged.

`ccBossEffIceMissile::Draw` keeps the scale clamp, two object calls,
three particle-distance writes, camera shake and final time adjustment with
their guards, removing nine extra rows. Use the matched missile callback
layout and group same-type outer locals without moving their order or scope.
Retain both sound blocks, the scale loop, two distinct transparency updates,
animation/particle order and both double-precision thresholds. All 87 rows
reproduce retail lines 1939–2099 byte for byte; native code, data,
relocations and function records remain unchanged. Both type-order
subsequences lose three entries and both position counts gain four. The
variable-owned subsequence gains one and its position count loses three;
declaration mappings remain unchanged.

`HellSpecialExpress::Init` keeps its direction choice, six angle
wraps, two height adjustments and optional data copy with their guards,
removing ten extra rows. Group the locals into the two rows before the
first vector copy, preserving every type, order and scope. Retain each
camera-angle read before its RNG call, both nonempty setup loops, palette
lookups, particle synchronization and final blur/camera calls. All 94 rows
reproduce retail lines 4248–4393 byte for byte; native code, data,
relocations and function records remain unchanged.

`ccBoss08_b::OnThinkWave` groups all four quake-vector components
on one row, as in the matched `ccBoss08_c` wave routine, removing the extra
row at `+0x1E4`. Like that sibling, the final switch case needs no redundant
`break`. Its two locals share the opening-brace row so the following switch
retains its retail line, preserving their order and scope. Keep both frame
checks, target validation, damage call, animation/layer sequence and final
completion guard. All 30 rows reproduce retail lines 1612–1659 byte for
byte; native code, data, relocations and function records remain unchanged.

`ccBoss08_b::OnThinkSybly` clears the camera direction and assigns
its yaw on one row, following the matched boss06 skill/charm setup,
removing the extra row at `+0x158`. Group locals into the two rows before
the switch without changing order or scope. Like the matched wave routine,
its final case needs no redundant `break`; preserve the other exits, party
loop, skill calls, stage timing and camera/layer sequence. All 41 rows
reproduce retail lines 1535–1609 byte for byte; only `.line` changes in the
raw object.

`ccBoss08_b::OnThinkStarDust` pairs the camera-position copy and
height write, as in the matched boss04 meteor camera setup, and pairs the
direction clear and yaw write, as in its matched Sybly routine. Keep the
optional camera-mode call on its guard row. These remove three extra rows
while preserving target validation, stage/damage timing, animation-effect
tracking and both blur calls. All 40 rows reproduce retail lines
1662–1770 byte for byte; native code, data, relocations and function
records remain unchanged.

`ccBoss08_b::OnThinkSetupBarrier` pairs each camera-position copy
with its height adjustment and keeps the optional camera-mode call with
its guard, following the matched StarDust setup. These remove three extra
rows. The 30-frame wait keeps `break` on its guard row so the next layer
switch follows immediately. Preserve the barrier effect, parameter/base
copy, completion checks, player lock and camera/layer sequence. All 32 rows
reproduce retail lines 2261–2327 byte for byte; only `.line` changes in the
raw object.

`ccBoss08_b::OnThinkDie` pairs its camera-position copy and height
write and keeps fade deletion and optional camera-mode calls with their
guards, removing three extra rows. Like the matched wave routine, locals
share the opening-brace row; their order and scope stay unchanged. Keep
`break` with the hold/menu wait guard, preserving short-circuit order, the
stream-menu request, draw/exit calls and command deletion. All 25 rows
reproduce retail lines 2129–2181 byte for byte; only `.line` changes in the
raw object.

`ccBoss08_b::Main` uses the matched boss02/Kyvia party-affect and
menu-reservation layouts: the affect call follows an unbraced condition,
both reservation resets share each path’s row, and stage drawing shares
its guard. These remove four extra rows. Its exit test is a short early
return; the equivalent outer `if (!exit)` block adds a closing-brace line
that does not fit retail’s final hold/reset rows. Both forms preserve
native code and function records. Locals share the opening-brace row and
the stop-handling `else` shares its preceding brace. Preserve menu
predicates, stop handling and virtual-call order. All 44 rows reproduce
retail lines 824–928 byte for byte; code, data and relocations remain
unchanged.

`ccBoss02::Main` follows the verified boss08_b short exit-return
layout, preserving its already-matched 47 row addresses while recovering
the source-line spacing. Locals share the opening-brace row, and the
stop-handling `else` shares its preceding brace. Keep the boss02 party-affect
argument `0x7FFF`, menu predicates, Alpha stores and distinct animation/draw
sequence. All rows reproduce retail lines 1005–1097 byte for byte; only
`.line` changes in the raw object. Remove the obsolete intermediate line
anchor before the existing `Affect` anchor at 1102.

`ccBoss08Seed::Main` uses the matched boss08_b/boss02 party-affect,
reservation-reset and stage-draw layouts, removing four extra rows. Its
short exit return, opening-row locals and shared stop `else` brace preserve
code and function records. All 43 retained retail rows reproduce their
source lines/columns at 2351–2439; one extra epilogue row remains at
`+0x344`, build line 2440. A separate or grouped explicit final `return`
does not remove it, so retain the ordinary function ending. Preserve menu
predicates, virtual dispatch and the final hold reset. Only `.line` changes
in the raw object.

`ccBoss08_c::ExecPatternIndex` shares the otherwise unused `af = 1` row
with its pattern switch, removing the extra row at `+0x74`. Its opening
brace row keeps the recorded locals in order and the existing unused `an`
assignment, leaving the next row for the initial index copy. Preserve the
retry label, killer-eye scan, pause calls and base-class fallback. All 35
retail rows reproduce lines 958–1032 byte for byte, with unchanged function
records and native object sections. The following camera anchor stays at 1034.

`ccBoss08_c::OnThinkDataDrain` groups each eye-group command-target
update with the boss's corresponding call, following the matched boss05
drain/talk layouts. Separate boss calls add rows at `+0x14C` and `+0x294`.
Keep `pn` on the opening-brace row to leave the next row for the switch.
All 22 retail rows reproduce source lines 1214–1252 byte for byte. Preserve
the target/death checks, inline eye scans, pause writes, stream-menu request,
player locking and pattern transitions. Native sections and function records
remain unchanged; the following entry-eye comment keeps its original line
1281 through a forward anchor.

`ccBoss08KillerEye::OnThinkBodyPress` keeps each movement-vector clear and
its X-component speed write on one row, as matched boss06/boss08_b direction
setups do. Separate writes add rows at `+0x154` and `+0x318`. Group the
matrix, projected position and counter declarations on one row in each case,
retaining their order and scopes. All 54 retail rows reproduce source lines
3437–3542 byte for byte. Preserve the distinct outgoing/return matrix order,
alternating after-images, repeated return-position projection, sound calls,
damage and target registration. Only `.line` changes in the raw object;
the existing death handler keeps its original line 3473 through a forward anchor.

`ccBoss08_c::EntryKiller` keeps its three recorded locals and existing
unused `alivedNum` initialization on the opening-brace row, leaving the
next row for the eye-table pointer. Preserve the short exit/generate guard,
three-eye loop and separate pointer increment. All seven retail rows
reproduce source lines 2273–2306 byte for byte. Only `.line` changes in the
raw object; the following animation table retains its original line 2287.

`ccBoss08Eye::PreDrawAnm` uses an unbraced two-line color-blend clamp
and shares the outer `else` with the preceding brace. The condition and
zero assignment retain separate rows at `+0xB8` and `+0xD0`; the shared
brace/else row is at `+0xDC`. All twelve rows reproduce retail lines
2704–2717 byte for byte. Keep the float truth test, fog blend, both
animation advances, XYZ matrix calls and fade decrement unchanged.
Only `.line` changes in the raw object; the following `Think` anchor stays at 2719.

`ccBoss08KillerEye::OnThinkDead` keeps `t` on the opening-brace row and
lets its final switch case fall through the closing braces, as matched
boss08_b handlers do. Preserve the short nonpositive fade clamp, both
transparency stores through their existing inline, root-drain creation,
command deletion and effect-completion exit. All fifteen rows reproduce
retail lines 3545–3565 byte for byte; only `.line` changes in the raw object.
Replace the old immediate line anchor rather than retaining it beside the new one.

`ccBoss08_c::CalcLaserTurningPoints` groups its four locals into two
declaration rows without changing their order, and uses a short
`if (!indexTbl[index]) break;` in the fallback scan, like matched boss02
scan guards. All seventeen rows reproduce retail lines 2554–2581 byte for
byte. Preserve `abs(ccRand()) % 3` for the count, `abs(ccRand() % 16)` for
the candidate, the first-free fallback and separate output-pointer increment.
Only `.line` changes in the raw object; the following eye constructor keeps
its existing anchor at 2583.

`ccBoss08_c::OnThinkNeutral` uses a short invalid-target return before
the final target-info, pattern and heading updates. This preserves native
control flow and leaves the function-closing row immediately after the
heading call at line 1205. Keep both locals on the opening-brace row,
share the stop-mode `else` braces and use an unbraced two-line return guard
inside the killer-eye scan. Preserve the postincremented stop counter,
all four stop modes and virtual-check order. All 24 rows reproduce retail
lines 1121–1206 byte for byte; only `.line` changes in the raw object.
The following damage-handler anchor stays at 1208.

`ccBoss08_c::ChangeAction` keeps its three locals on the opening-brace
row and retains separate forbid cases two and three. All 28 rows reproduce
retail lines 2157–2197 byte for byte. Preserve the action/process/count stores,
16-eye order loop, conditional animation lookup and epitaph update. Only
`.line` changes in the raw object; the following `Slave` anchor stays at 2199.

`ccBoss08KillerEye::ExecPatternIndex` keeps its four recorded locals
and existing unused `an` initialization on the opening-brace row. All 26
rows reproduce retail lines 3157–3211 byte for byte. Preserve both local
skill tables and their separate `num` initializers, remainder-before-absolute
random selection, request/compel distinction, case order and base fallback.
Only `.line` changes in the raw object. The following neutral-handler comment
retains its original line 3205 through a forward anchor.

A float truth test and an explicit zero compare differ in `c.eq.s` operand order:
retail's `!springCnt` and `if (springCnt)` compare the variable first, while
`springCnt == 0.0f` and `springCnt != 0.0f` put the constant first.

The graph colorer pushes simplifiable nodes in ascending virtual-register index and colors
them in reverse, so within a pass a higher index gets the lower register. Indices rise
from CSE and other optimizer temporaries, through inline-call results and declared locals
(the first declared is highest), to plain code-generation temporaries. A coalesced group
keeps its lowest member's index. An inline accessor (`selectTarget`'s `NextPc`
or `ccSelectTarget`'s `InBattle`/`TypeOf`) moves the value down that order.
Retail records `selectTarget`'s `tt` in `r2`, as `NextPc` does; a direct link read
records it in `s3`. The same holds for `SetTimeIdolRank`'s `GetTimeIdolRank`, `ccDLSort::Add`'s
`GetBack`/`GetFront`, `_ccHitCheckLM`'s `ccModelHit::GetNext` and `ccSetMaterialPacket`'s
`ccTex::GetTexChunk`. A one-line inline whose argument is a plain variable is substituted and
adds no temporary. An inline that writes the variable through a reference keeps its record
while still blocking the scheduler, as `ccSetupGameCtrl`'s `FadeScreen(fn, ...)` does.
A demoted node can also leave the graph a pass earlier, changing which saved
register its neighbors get.
Spill candidates are chosen by cost over degree; on a tie the higher index is spilled.
Each reference is weighted by its
statement's lexical loop depth, so a `do { ... } while (0);` around a few statements
raises their nodes' costs without emitting code. `ROOTTOWN03::DrawMap` needs its
alpha-pointer temp to cost more than the loop counter, so the counter spills second;
`AddIconAlpha` uses the same indexed icon for the increase and decrease. Its
expansion gives the observed register order and preserves the separate rows
for the increment and saturation check.
A selected spill candidate can still receive a register during coloring. Removing
it can make neighboring nodes simplifiable in a new pass, rotating several saved
registers without adding stack spills. Trace both candidate selection and ordinary
simplification before attributing such a rotation to declaration order alone.
An anonymous GPR spill can reserve a 16-byte integer slot even when its accesses
use `lw` and `sw`; a spill backed by a named pointer object can use four bytes.
Inspect the spill object's type and allocation alignment before inferring its
size from the emitted accesses or changing a fixed local's layout.

Some switches, including one inside an inlined helper, leave the basic blocks'
predecessor lists empty for the whole function. The delay-slot filler then copies a
branch target's first instruction into the slot and retargets the branch past it,
instead of moving the instruction out of a single-predecessor block. Retail code with
`beqz x, L+4` plus an unreachable copy before `L+4` therefore came from such a function;
in `SetScreenModeMain` it is the inlined `ccGetFramePageNum`. A `default:` written before
the cases puts the default body on the fall-through path after the compare chain.
The effect depends on the switch's exits. At `-O4,p`, libcc3d's `SetRenderState`
methods retain the copies with case breaks and `default: return;`, or with returns
from their cases. Case breaks without a default remove the copies.

An unconditional branch to an empty block keeps a `nop` in its delay slot: the filler
looks only at the target block's first instruction. A coalesced `?:` arm leaves such a
block. `ccMaterial::Init`'s inlined `ccTex::Set` matches with `GetChunk` instead of a
ternary, and with `dupFlag = 0;` after its if/else. The then-arm's `b` then carries a copy
of that store, and the original store stays at the join.

`sceVu0InversMatrix2`'s pivot test loads the current maximum's element before the
candidate with `ccAbs` written as `return x < 0.0f ? -x : x;`. The equivalent `if`
form changes operand evaluation order.

A cast in an inline helper's argument path can stop the IR optimizer from sharing a
load while still sharing its base. `ccEnemyL::animColor` passes its `ccObj` to a helper
taking `ccCoord*` and casts back. The 8/9 case then reloads `model` through the shared
`bobj0`, while the default case reuses the first load.

When one local is reused for unrelated live ranges, the use-def pass splits it. The local
keeps its first range, and later ranges become new low-index temporaries that are colored
after the declared locals. Retail DWARF records the register of the first range only. If
DWARF puts a loop bound in a saved register, that local was not used earlier in the
function (`SetScreenModeMain`'s `tailAdrs`).

A local recorded as `r2` (a float: the frame-size stack slot) that our code never reads is a
dead retail store. An unused declaration gets no record, and neither does a single assignment
the optimizer forwards into its uses. A dead store before a live one is usually deleted first
and leaves the record alone. Where no sibling shows the statement, the source writes
`name = 0; // UNUSED: for DWARF` after the scope's declarations, one chained store per type for
several. A `0.0f` store changed code in five functions where a sibling's value did not. Check
siblings first: the statement is often a copy of one there, or a value the caller passes to an
inline. Of 109 such stores, 96 change no code and only keep the local's record; the other 13
change code, one only through the lines it keeps, and stay `// FAKEMATCH`.

A chained store can preserve the local's register: `_AnimateForward` uses
`frameNow = (fdec >>= 8)`. Separate assignments put the shifted value in a
temporary instead.

The compiler fixes the operand order of commutative `mult`, `addu`, and `mul.s`
instructions, so swapping source operands changes nothing. If retail keeps every
intermediate of an expression in its destination's register while ours uses
temporaries, and the operands of those instructions come out swapped, the source
assigned each step to the destination. `CalcBattleDamage` matched only with
`dmg = d0 * d0 / (d1 * 2); dmg *= hit; dmg /= 100;` and with its sums and rate
scaling as separate assignments.

That order comes from the parser's expression cost: 1 for an object, 0 for a
literal, the larger of two unequal operand costs, and one more than two equal
ones. A commutative operator whose left operand costs more is swapped; equal
costs keep the written order. The optimizer then visits the right operand first
unless the left one costs more, which fixes the order in which
common-subexpression temporaries are created and so their registers. A
subscript that names a `const int` object folds to the literal's offset but, from
index 2 up, costs one more than the literal subscript does.
`ccQuaternionToMatrix` matched only with such indices: `x*x + y*y + z*z + w*w`
keeps `(x*x + y*y) + z*z` for its `adda.s`, `w*x` and `w*y` swap while `w*z`
does not, and the component loads take `$f4`, `$f3`, `$f2`, `$f5`. An enumerator,
a cast literal or a struct member costs the same as a literal.

`-inline auto` expands a function of at most 14 statements, labels excluded. An
initialized declaration counts like an assignment, assignments joined by the
comma operator count as one statement and compile to the same code, a switch
costs about four and each case two, and early returns count. `inline_max_size`,
`inline_max_total_size`, `always_inline`, `auto_inline` and `inline_bottom_up`
do not raise the limit.

The recovered default `ccDistantLight` constructor calls `ccLight(1, 0)` and
`Init(0)`.

`DUNGEON::CheckEntryItemBox` returns integer 0 and 1 through explicit `if`
statements. Returning the comparison directly adds byte zero-extension after
its random check; an integer ternary changes the branch layout. The explicit
returns reproduce both retail random-check exits without those differences.

Retail DWARF lists a block's locals in reverse declaration order. Drafts that copy
the DWARF order get registers and stack slots in the opposite rotation; reversing the
declarations fixed sndlib's `ccSeOn3D`, `calcVel` and `ccSqFade`, player's `P2WPos`
and `SetTargetDist`, skill's `ccThSkill` and `ccSkillCheck`, and personal's
`CheckSkillOtherSPC`, `CurePoisonSPC` and `MoveP2P`, which matched on the first build
that way. Keep an initialized declaration after any declaration its initializer reads.
The list is flat and runs over the whole function, nested blocks included, so it gives
the order in which every local was created. A local listed after a nested block's
variable was declared where it is first used, not at the top: `ccMenuCtrl::ChatMenu1`
declares `y` and `pn` after its first statements, its second `y` after the three `chk`
blocks, and `strc` and `m` where the help text is built; `FountainMenu3`, `ChatMenu2` and
`ItemStatusMenu` declare their `ccMsgData m` the same way, and the Kyvia `ThunderboltAtk`
functions declare `i` and `Gp` inside the last case.
A used `const int` cache initialized from a record field still appears as a local
in this toolchain's DWARF. The qualifier alone does not explain a missing cache name.

`x > N` compiles to `slti $at, x, N + 1` with a `bnez`/`beqz` on `$at`, while
`x >= N + 1` compiles to `slti` into a temporary. `0 < x` gives `slt $at, $zero, x`
where `x > 0` gives `blez`, and `x > -1` gives `slti $at, x, 0` where `x >= 0` gives
`bltz`. Read retail's `$at` compares back to these spellings: `GtHackMenu` needs the
`>` forms, and `ccHackMenu::Draw` needs `req <= num0` rather than `num0 >= req`.

Per-call inline locals can separate live ranges, but byte agreement does not
establish an inline boundary.

A local reassigned in each `switch` case splits into low-index temporaries whose
declaration position no longer matters. In `ccConditionEffect`'s constructor, passing the
texture locals through a value-parameter inline (`SetTexMod`) instead of testing them
inline restored retail's saved-register rotation.

Particle, like libcc3d, has no `DroppedDouble` stand-in. With `a0` and `a1` set,
temporaries ahead of `fptosi` calls avoid `a1`: `ccParticleForceField::Calc`'s jump table
base, `Generate`'s cached `param`, and `Main`'s `killFlag`/`gLife` each move one
register higher than retail.

MWCC records `bool` and `unsigned char` bitfields with the same DWARF type.
`ccParticle::endFlag` needs Boolean conversion; `bool` preserves its layout and
reproduces animation completion without an extra comparison. The distance locals
and `ccSpadAlloc` also reproduce both routines' retail local records. `Calc` keeps
the recorded `ff` total, `nf` remainder, and discarded `rr` result.

MWCC's block assembler resolves bare ABI register names before C locals.
The morph blend uses explicit read/write operands for `v0` and `v1`,
early-clobber constraints, and scratch-register and memory clobbers. MWCC requires
its GCC-style assembly body to be one string token.

Preserve the local scope supported by retail evidence.

An inline argument built only from variable reads, constants and arithmetic is substituted
into the body; element 0 of a local array (`lc[0]`) counts as a variable read. Other
arguments become parameter temps, assigned right to left before the body. A common
subexpression's definition is chained into its first occurrence (`p = (@cse = e)`) unless
two occurrences share one expression tree; then it moves to their common ancestor as a
comma. Coalescing then runs in rounds over copies in program order. After `@cse` absorbs
the chained copy's source in round 1, `p` interferes with it. A `p` that dies at the next
call is coalesced into the argument register instead, which leaves an early `move a0` and a
`move a1, a0`. In a test build, a dead store of the expression placed earlier became the
first occurrence and was removed after CSE, which avoided the copy.

Loading a constant through an otherwise eliminated local (`lp = 2.0f; lp = 10.0f *
crisisRate * lp;`) evaluates it first and gives it its own register. Under `#pragma
opt_lifetimes on`, the local's later webs keep their own colors (`actEscapeGold`).

In `ccFacePanel::Draw`, assigning each label to the retail `name` local before
`MakePacketStr()` keeps the string address ahead of the font-pointer load.

Lighting clears its four vectors in one native asm block. Separate C stores let
the scheduler move call-argument setup between the stores.

`ccView::GetScreenClip(int*)` fills its vector by calling the float overload,
which `-inline auto` expands under the call's row: retail's row at +0x08 covers
the four clip loads and stores (again at +0x28), and the `sceVu0FTOI4Vector`
call starts rows at +0x24 and +0x2c. All seven retail row addresses match.

`ccView::ApplyLayerScreenMatrix` writes its VU0 macro sequence as an asm block in
the function body. Retail starts a row at every instruction from +0x00 to +0x28,
beginning with the `addiu` that forms the `layer_screen` address (`this + 0x190`),
and records no local, so the block computes the address itself rather than
naming a C variable; asm expanded from an inline helper gets no per-instruction
rows. All 13 retail row addresses match.

`EigenVector` subtracts the identity from its copy with a one-line loop, which
the compiler unrolls under one row (retail +0x34, +0x44, +0x50 and +0x60, between
the `maxf` and outer-loop rows). It stores the 2x2 minor in `f` and takes
`f = fabs(f)` as its own statement: retail starts that row at the `fptodp` call
(+0xec), after the minor's row at +0x70. All 37 retail row addresses match.

`m2a` clears the degenerate axis with one chained assignment, `a[3] = a[2] =
a[1] = a[0] = 0.0f`: retail has one row at +0x2c for the stores and the next at
the branch (+0x38), whose delay slot holds the last store. All 11 retail row
addresses match.

`ccDLSort::Add` writes each child read and its null test on one line,
`nxt = nxt->GetBack(); if (nxt == 0) {` and its `GetFront` twin: retail has one row
for the read and the test (+0x50 and +0x64) and the next at the `return` (+0x5c and
+0x70), with the child-link store in the branch delay slot. Reading the child inside
the condition gives the same rows but records `nxt` in `r5`; retail records it in
`r2`, as the separate `GetBack` statement does. All 17 retail row addresses match.

`ccLayer::~ccLayer` writes both guards on one line, `if (active == this) active =
&sysLayer;` and `if (viewFlag) delete view;`: retail has one row for each (+0x24 and
+0x38), with no row at the store (+0x30) or inside the `ccView` deletion (+0x44,
+0xa0). All six retail row addresses match.

`ccLayer::AddAll` writes the sort-tree guard and the draw-group guard on one line
each: retail has no row at the `StoreDLNode` call (+0x28) or the `AddPacketAfter`
call and its join (+0x228, +0x294). It stores both GIF tag doublewords on one line,
`((ulong*)&pk->d0.gifTag)[1] = 14; *(ulong*)&pk->d0.gifTag = ...;`: retail gives
the interleaved halves one source line at +0x104, +0x124 and +0x13c, with no row
between them at +0x128 or +0x12c. All 23 retail row addresses match.

`ccDrawPacket::Init` walks to the last packet with an empty one-line loop,
`for (p = root; p->next; p = p->next) { }`: retail has one row from the loop at
+0x64 to the link store at +0x88, with no closing-brace row at +0x6c. All 19
retail row addresses match.

`ccDrawPacket::UnifyFreeWorkAll` clears each deleted group's owners with a
one-line loop (one row at +0x14, none at +0x30 or +0x34). It returns the checked
block's tail in place rather than through `ReturnCheck`, reusing `i` for the
block size and `ntag` for the returned header: retail has rows at the size update
(+0x6c), the header load (+0x80), the header stores (+0x84, with the owner store
at +0x88 on the same line), and the two clears (+0x8c and +0x90), and keeps the
size in `a1` and the header in `v1`, the registers retail records for `i` and
`ntag`. Block-scoped locals give the same rows but add two records. `ReturnCheck`
stays defined: removing it moves four sysdl type entries out of retail order. All
15 retail row addresses match.

`ccDrawPacket::GetFreeWork` initializes `ctag` in its declaration (retail's row at
+0x04 lies five lines before the `stag` row at +0x00) and scans with two `while`
loops: each advance has its own row (+0x38 and +0x78) and each loop test takes the
closing brace's row (+0x3c and +0x7c). The found block stores the next tag in
`stag` before choosing the new search start: retail has one row for the next-tag
load (+0x90) and one for the test and both stores (+0x98). All 16 retail row
addresses match.

`ccDrawPacket::SearchFreeWork` takes the tag in its null test,
`if ((tag = now->GetFreeWork(...)))`, with no row at the test (+0x3c). It links
the tag into the group on one line, `tag->grpRootPtr = &grpRoot; tag->next =
grpRoot; grpRoot = tag;`: retail's rows at +0x44, +0x4c and +0x54 all carry that
line, with no row at the last store (+0x58). The front remainder's two header
stores share one line (one row at +0xac, none at +0xb0). All 28 retail row
addresses match.

`ccSysMenu::MenuFunc` tests the item result and the blocked-event mask in nested
`if`s, one row each (+0xc0 and +0xc8), and writes both wraparound resets as one-line
guards (rows at +0xec and +0x120, none at the stores at +0xf8 and +0x138). All 16
retail row addresses match.

The debug-menu items share two file-local inlines (the names are ours):
`SetItemColor` picks the font color for the item's status, and `DrawItemName`
calls it and draws the name at the item's position. `ccSysMenuItem::MenuFunc` and
`ccSysSubMenu::MenuFunc` call `DrawItemName`: retail has one row from the status
switch through the `MakePacketStr` call (+0x0c to +0x134 in the base item). The
on/off, push and select items call `SetItemColor` and then position and draw the
name themselves: retail has one row for the switch and rows at `SetPos` (+0x104)
and `MakePacketStr` (+0x12c). `ccSysSubMenu::MenuFunc` tests the `ItemFunc` result
directly (no row at +0x260; retail records no `ret`) and writes its wraparound reset
as a one-line guard (no row at +0x2a8). All 8, 13, 14, 17 and 32 retail row
addresses match. The system unit's type-entry subsequence loses three entries.

snow's `CloudRad` truncates its 16-bit angle through a stack short (`sh`/`lh`)
after one `fptosi`, as libccs `ccAnmCtrlRot_SetCtrl` does. A plain, array, union,
struct, or reference-parameter short is promoted to a register and truncated with
`dsll32`/`dsra32`; with copy propagation on, it also repeats the `fptosi`. Writing
and reading the short through a pointer to it keeps it in memory.

`== 0` on the inlined unsigned-byte result of
`ccThStaffRollLine::IsAllStop()` and `f == false` in
`ccAnm::GetSubstAdrsF` retain byte masks that `!` omits. `_Random` also reads
generated character bytes as unsigned before comparing ASCII format markers.

`ccThStaffRollLine::SetLink` uses a two-line traversal and keeps the tail
assignment with its guard, followed by a two-line root assignment. All fifteen
retail row addresses match, preserving node construction, both kanji layer
setters and list ordering. Relative source-line spacing still differs; only
line-table sections change.

The compiler reports **3.0.1**, runtime built **Jan 23 2002 19:54:36**; its checksum
is pinned in `tools/setup.py`. Both it and retail contain
`MW MIPS C Compiler (2.4.1.01)`, which identifies the backend, not the product version.
Game units use `-RTTI off` and still emit class definitions in DWARF. The
Metrowerks `mw` and `msl` units use `-RTTI on` to emit runtime type information.
The compiler flags come from comparisons with retail.

`ccEnemy::moveEnemy` reuses `lf` for the line-collision result. The 21 retail
local names, types, and locations agree.

`-inline auto` expands a small, earlier-defined member such as
`ccEnemy::checkCrisisRate` into its caller, but retail `checkEnemy` calls it with
`jal`. `#pragma dont_inline on` around the callee's definition reproduces the call,
as in syslayer's `StoreDLNode`; switching the unit to `-inline on` breaks other images.

Because of the 14-statement limit, a callee's spelling decides whether its
callers inline it: sndlib's `ccSqPlayVol` is called because its early returns
put it over the limit, while `ccSqPlay` is expanded. A callee that is still an
`INCLUDE_ASM` placeholder is never expanded, so match same-TU callees first:
`ccVoiceRequest` matched only once its callees were compiled.

The combined system unit's headers define the packet-controller cleanup inlines
ahead of its `#pragma optimization_level 4`, so they compile at `-O2` (`sysdl.h`).
This preserves alignment NOPs in the layer destructor and packet-group cleanup loops.
The view destructor is parsed later, at `-O4`, and has different loop alignment.

Four functions compile at `#pragma optimization_level 1`, which runs no
common-subexpression pass: `ccNavi::CheckBeaconPos`, `CheckBeaconPos2D`,
`FIELD_MESH::SetMESH2` and `ccMask::SendPacketS`. No level reproduces the other
optimizer regions (`global_optimizer off`, `opt_lifetimes on`, `opt_propagation off`),
so those keep their switch.

The game compiles at inline depth 8 (`-inline auto,level=8`). At the default
`smart` depth, calls inside auto-inlined bodies stay calls where retail expanded
them: `ccFacePanel`'s constructor expands `ccMenuWindow`'s constructor together
with its `InitCursol(0)` call, which the out-of-line constructor still calls;
`_ccHitCheckQM`, inlined into `ccModelHitCheckQ` and `ccModelHitCheckQZ`, expands
`setNearest`; strdemo's scene effect-controller constructor expands its noise,
sampling, shade, and skill-name updates.

`setNearest` initializes its bounded hit count directly from the global count
in the conditional expression. All ten retail row addresses match, preserving
the nearest-hit loop, equal-distance tie handling and result copy. Relative
source-line spacing remains different.
The compiler retains one more full type definition in relative retail order,
but one fewer type entry and one fewer original-position definition. Type
definitions and reference graphs remain equivalent.

At `-O2,p`, labels inside structured loops receive eight-byte alignment
(`0x49ADC0`). A backward `goto` does not establish the same loop context;
rewriting it as `do`/`while` can add alignment NOPs, as in `HeuristicType1` and
`EXMoveCur`. A copy at the top of an `else` that only feeds the following loop
leaves an empty block once coalesced; its alignment NOP then sits before the loop
label, and the back edge branches past it. `ccSortCmnd` matches with the copy
hoisted above the `if` chain, where retail's back edge lands on the NOP.

Leaving a `for (;;)` loop by `return` keeps the labels that follow it in loop context.
Book's inferred `ScrollTo` helper needs that form: the equivalent `do`/`while` loops
drop the alignment NOPs before the next `if` and `else` blocks in `PadControl03`,
`04`, `05` and `08`.

A function that every caller expands still emits its string literals where it is
defined, and the linker then strips the unused copy. Book's two time formats sit
between `itoa_ns` and `CheckBookLimit`'s jump table for that reason, although only
`Disp01` and `GetBook01Item` use them; the reconstructed `SetTimeStr3` and `SetTimeStr`
are plain functions at that position. A callee marked `inline` emits its literals at
the first expansion instead.

MWCC tracks which registers a `static` callee in the same unit leaves alone. After
`itoa_ns(s0, n)`, retail copies `$a0` into `$a1` for the following `strcpy`, and
`Disp04` passes `$v0` to a second `itoa` call.

A local that only ever holds zero is propagated in the back end, not the front end:
`Disp03`'s `x + ccKanjiStrWidth(...) + num` keeps a `move` where a literal `+ 0` folds
away. Retail records `x` and `y` there as `v0`
while their values live in `s2`/`s3` (the matched pages record them as `s0`/`s1`
or `s1`/`s2`), so the list pages take their origin through inlines:
`x = ListX(type); y = ListY(type);`. The merged group takes the index of its
latest handover: with `x` handed over again in the sub-window branch and `y`
only at the top and after the list loop, `x` is colored after `y` and lands in
`s2` as in retail, with all records equal. The remaining difference is the first
list loop's `&msg[i]` IroCSE temporary. It is pushed in the same final scan as
`this`, `x`, `y` and `i`, in index order, and inline handovers always index
above IroCSE temporaries: retail has it above `x` and `y` (`s1`), ours below
(`s3`), which then also gives `y` `s1`. Range splitting (`opt_lifetimes on`) is
not retail's mechanism: it changes the length and takes `i` out of `s0`. Element
accessors for `msg[]`, reference-output origin helpers and title helpers change
the code, and `y + i * 20` rows are not strength-reduced to retail's form.
`Disp04`'s nested block declares `wordparam` before `id`. Its empty five-digit
SP test leaves a bare `slti at` in retail, the mark of an arm whose only
statement the back end deleted.
Both pages take the message array through `ListMessages`. Each first-column
slot is held by reference across the draw calls. This reproduces the register
and operand order. Each reference adds one local to DWARF (`FAKEMATCH`).
The slot binding and first `SetDrawPos` call occupy the same source line.
The character page emits all 160 retail row addresses in order and the monster
page emits all 198. Moving the first column of each page into an inline helper
recovers both local-variable records and the same instructions. That version
loses nine of the character page's retail addresses and seven of the monster
page's.
The last sub-window origin is spelled `BOOK_WIN_X(type) + 28` in `Disp03` and
`ListY(type)` in `Disp04`. `Disp04`'s five-digit arm keeps a dead store
(`FAKEMATCH`) for the bare compare.

Across all eight Ryu Book pages, 34 help-message displays put the flag check and
the call to `DispMsg` on one retail line. `DispBookHelp` reproduces those
boundaries. The help and selection checks have separate line addresses where
the pages nest those conditions. `Disp04` masks the high half of the item word
into `category` and shifts it when passing it to `ccGetItemName`. A short
color check and its `SetColor` call share a line at the affected sites. All eight displays
reproduce the ordered retail addresses and columns for all 1,033 rows.
Their source line numbers still differ. The implementation gets the font and
layer definitions from `book.h`. Together with removing an unused skill
header, this places seven more variable-referenced types in retail order.

`GetBook02Item` records completion in `hyProccess` when `BookAddItem` returns
one. The check and the save update occupy one retail source line. The method
reproduces all 32 line entries at their original instruction addresses.
`GetBook01Item` uses the same guarded progress write after a successful item
grant. All twenty-seven retail row addresses match, preserving reward messages,
wait loops and the item grant. Relative source-line spacing remains different.
The compiler retains two fewer type entries and full definitions in relative
retail order, and one fewer original-position definition. One more variable-owned
type has its original position; definitions and reference graphs remain equivalent.

`ccFont::MakeNum` leaves a byte for the terminator in its 128-byte buffer.
`MakeSignedNum` also leaves room for the sign. Each width check and assignment
shares a source line. Both functions reproduce every retail line address,
column and relative line number. The enemy dust and weapon controller
destructors also reproduce their relative line tables when traversal starts
on the line immediately after the local declarations.

`ccBossEffIceBreak::~ccBossEffIceBreak` keeps its optional particle kill
with the null guard. All five retail row addresses match, preserving clump
destruction, generator cleanup and base destruction. Columns and relative
source-line spacing also match; native sections remain unchanged. Exact-index
type-entry and full-definition counts each increase by one; their subsequences
and variable-owned type-order metrics are unchanged.

`EVENTAREA01::~EVENTAREA01` deletes its seven effects in a one-line loop,
as the snow destructor does: retail starts one row at the loop (+0x30) and
none at the delete (+0x3c). All four retail row addresses match, with the local
index and base destructor preserved; only line-table sections change.

`EVENTAREA04::~EVENTAREA04` deletes the lens flare, then its 25 clouds in a
one-line loop. Retail rows at the flare delete (+0x30) and the loop (+0x40),
with none at the cloud delete (+0x4c) or the increment (+0x64); all five retail
row addresses match. Only line-table sections change.

`EVENTAREA05::~EVENTAREA05` uses the same one-line cloud loop before its
lens-flare delete: retail rows at the loop (+0x30) and the flare delete
(+0x64), with none at +0x3c or +0x54. All five retail row addresses match; only
line-table sections change.

`EVENTAREA06::~EVENTAREA06` writes its cloud-deletion loop on one line: retail's
row at +0x30 covers the loop and the delete (+0x3c), which has no row of its own.
All four retail row addresses match; only line-table sections change.

`EVENTAREA06::EVENTAREA06` selects the start marker with `if (x) a;` and
`else b;` on the next line, each arm fetching its chunk through the existing
`GetChunk` inline. Retail has a row at the test (+0x618) that runs through the
first arm's call, and the second arm's own row at +0x650. Written with
`GetChunkAdrsF` directly, MWCC folds the two assignments to `dmy` into one
statement on the `else` line and drops the row at +0x650. All 80 retail row
addresses match; only line-table sections change.

`EVENTAREA07::~EVENTAREA07` uses the same one-line cloud loop before its
lens-flare delete: retail rows at the loop (+0x30) and the flare delete
(+0x64), with none at +0x3c or +0x54. All five retail row addresses match.
`EVENTAREA07::ChangeBlock` selects its start marker the same way as
`EVENTAREA06::EVENTAREA06`, through `GetChunk` in both arms, which keeps the
second arm's row at +0x634. All 133 retail row addresses match; only line-table
sections change.

`ccBossEffLaserRain2::~ccBossEffLaserRain2` uses two-line single-statement
branches for array or single laser-storage deletion. All ten retail row
addresses match, preserving the preceding cleanup, both delete forms and base
destruction. Relative source-line spacing still differs; native sections
remain unchanged.

Retail's `FIREFLY2` destructor contains nine copies of its recursive body before
the remaining destructor call, as depth 8 produces (`smart` gives two), without an
explicit `inline` on its definition.

`FIREFLY2::Draw` keeps the lifetime-fade assignment and optional spark draw
with their guards. All eighteen retail row addresses match, preserving the
nested lifetime test, distance calculation, effect API and three-spark
traversal. Relative source-line spacing still differs; native sections are
unchanged.

Initialized function-local `static int` and `static float` variables generate a
one-byte `init$...` guard, even for constants. Reconstruct the initializer rather
than declaring the compiler's flag in C++.

Stock 3.0.1 never clears the argument-register masks it emits runtime-helper calls
with (`0x53CA50` general, `0x53CA54` floating): the loop at `0x4A5390` that should
has no body. They grow across functions and across the files of one run. Each unit is
compiled alone, and the units that need them set get them from double arithmetic the
link dropped (see [File names and stale memory](#file-names-and-stale-memory)).

Float-node entropy is separate. The parser's literal cases (`0x4694B0`) leave byte +5 of
a node, its `hascall` flag, unset, and call lowering loads an argument whose flag is
nonzero ahead of the others. Nodes come from a bump arena (`0x433320`) that `0x433410`
rewinds after each top-level declaration without clearing, so the byte is whatever the
unit's earlier parsing left at that address: often the second byte of a pointer into the
compiler's permanent heap, which every earlier declaration moves. MWCC zeroes fresh blocks
itself, so nothing outside the unit contributes. The supplied `MQCompiler_Decomp.zip` study
attributes literal ordering to earlier declarations in the same way; the archive was
inspected, not imported
(SHA-256 `98c147284700373bfd88ccd283265afcfafe4856ffca9caddfb87482f031143a`).

Retail's bytes follow from source text we do not have, so the build makes every such byte
read clear and the sources list the ones retail found set
([File names and stale memory](#file-names-and-stale-memory)). What used to stand in for
them is gone, or goes when found: padding statements, header visibility guards, neutral
spellings (`this->`, `!= 0`), inline helpers that only hold a call's constants, and names
for constant arguments. After removing one, make the unit's lists again;
`MWRECOMP_HASCALL_TRACE=1` prints each literal's byte. Optimizer-created float nodes are
cleared by the compiler: check the allocation path before attributing an argument order
to a stale byte.

A default argument's node is created once, where its declaration is parsed, and every
call that uses the default takes that node's byte, so its list stands ahead of the
declaration (`EntryFlash` and `EntryFade` in `fade.h`). An inline function's literals are
created where its definition is parsed, a macro's at each use, and those of functions
defined in a class when the class ends.

The checkout path's length reached the code the same way: MWCC keeps the full path of
every file it opens, and of each function's debug record, in that heap. Naming every
file on its first line ended that; the units compile the same at every checkout path
length from 10 to 110.

Inline assembly inhibits Global CSE in `cameraShockAbsorber`. Clearing its
vector offset with `sq` preserves the separate old-angle conversions and retail
register allocation; a C quadword store shares the conversions instead.

`ccEnemyL`'s inferred far-down setter defaults to a radius of 1500 and derives
the squared bound. This preserves `initELG` after reconstructing `animColor`.
`setLight` uses an inferred jitter helper for its three random offsets and
includes the texture header for the complete `ccClutChunk` type.

`ccBoss08_b::OnThinkRootDrain` uses an inferred root-transparency getter; direct
field access changes its saved floating-point registers. RootDrain preserves
retail local names and types; optimized debug-record order and root-cursor
locations differ.

All eight debug records of `ccBoss08_b::OnThinkRandomDrive` retain retail names,
types, and locations.

`ccBoss08_c::OnThinkSlaveAttack` uses an inferred attack-mode getter.
`ccBoss08KillerEye::OnThinkGenerate` uses a transparency getter and inlined
pattern selection; retail records no caller-local table pointer. The recovered
locals retain retail names and types. Optimized record order and the slave-type
debug location differ.

In the boss08 eye helpers, `Order` uses a short guarded `ChangeAction` call
followed by the color-blend branch, and `EntryKiller` keeps `Generate` with
its exit-state guard. All 13 retail row addresses match; `Order` also
reproduces relative source lines. The virtual calls and recorded unused
`alivedNum` local remain unchanged.

A file-scope `static const float` is not interchangeable with its literal. In
`cameraMain`, `0.25f * (970.0f - d)` evaluates the multiplier first, while
`0.25f * (camResetDist - d)` evaluates the subtraction first, as retail does; both
fold to the same immediates. A same-TU caller compiled earlier with copy propagation
on can substitute the literal before the callee is compiled; `ccThCamera` sits in an
`opt_propagation off` region for that reason.

An inline helper nested inside another inlined function keeps its own arithmetic.
`ccDrawEnv::SetLightColor` compiles the same with `ccSpadAlloc(sizeof(S))` or a direct
`spadAdrs` bump. Inlined into `InitCCSys`, though, only `ccSpadAlloc` reproduces
retail's run-time `(0x30 + 0xF) & ~0xF`.

Changed literal order can also change hazard NOPs and function size: the right
flags recovered two NOPs that an earlier `moveELG` draft lacked.

In a scheduled function, MWCC also reorders instructions inside an `asm` block;
libcc3d's VU0 bounding-box test moved `vcallmsr` above a load until the block
began with `.set noreorder`. Under `noreorder`, the six COP2 wait NOPs and the
second NOP after each `bc2t` are written explicitly. MWCC drops the instruction
after a `b` pseudo-op, so `_SetLWMatrix` uses `beq zero, zero`. A trailing NOP
becomes the return's delay slot, so retail's final branch NOP needs a second one.

libcc3d switches on `CC_RENDER_STATE_TYPE` as a byte (`andi 0xff`): every MWCC unit
compiles with `-enum min`, and retail records all ten of its enums at their minimum size
(`fmtflags` two bytes, the rest one). The render-state setters use case breaks and
`default: return;`; the forwarding methods and `SetBlendType` inline them.

A value-parameter inline gets its own virtual registers, so nesting one changes
saved-register coloring. `ccModel::Draw` matches only when each material is passed to
a nested inline (`LoadMaterial(useMatTbl[i], layer, tag)`) and when the front-insert
links the tail through `LinkTag(tail, dtag0)`. The same effect makes MWCC unroll
`ccMmat::Duplicate`'s copy loops by eight: their bound is an inline's value parameter.
Retail calls `ccSetModelPacket` from `Draw`, so its definition sits under
`#pragma auto_inline off`; `dont_inline` would also stop its own helper inlines.

Retail places the modifier and light destructors at the end of shadow's text, the end of
the unit: `libcc3d.cpp` includes `shadow.cpp`. The unit inlines `~ccLight` and
`ccLightGrp::DelGrp` into the light destructors by itself. Five are defined in their
classes and are unscheduled because `libcc3d.h` defines them ahead of the unit's
`#pragma optimization_level 4`; `ccMorpher`'s is implicit, which the compiler generates at
the end of the unit, scheduled. `ccCam`'s unscheduled destructor stands after
`SetMatrix_PosTarget`, where no linked function needs it; it is still written out under a
labeled pragma.

`ccLightGrp::DelGrp` clears `before` and `next` through the chained assignment
`light->next = light->before = 0`. This preserves their retail store order
and reproduces all 14 row addresses; relative source-line spacing remains
different.

`ccObj::SetRenderState` keeps the nullable-model guard and its forwarding call
on one row. The existing inline `ccModel::SetRenderState` expansion then reproduces
the retail row addresses and relative source-line spacing.

`ccModel::SetUV` keeps each masked coordinate assignment with its guard.
All nine retail row addresses match, preserving material filtering, signed crop
offsets and loop structure. Relative source-line spacing remains different.
Definition order gains two entries and one exact position; variable-owned type
order gains one entry while losing one exact position.

`ccCam::SetMatrix_PosRotXYZDebug` keeps the optional matrix multiplication
with its null guard. All 21 retail row addresses match, preserving transform
order and the scratchpad save/restore shared with `SetMatrix_PosRotXYZ`.
Relative source-line spacing remains different.

`ccBossCam::SetMode` keeps the optional height assignment with its null guard.
All 34 retail row addresses match, preserving float-to-integer conversions,
the mode switch and saved camera vectors. Relative source-line spacing remains
different; only line-table sections change in the compiler object.

`ccCam` has an empty destructor: libcc3d keeps its weak `__dt__5ccCamFv` copy.
`ccStream::~ccStream` null-checks the camera both explicitly and inside `delete`, which
only an inline destructor produces. With the destructor visible to every unit, both
`DeleteAnmIndex` functions and camera's `ccThCameraDelete` use a plain `delete`, as the
light cases do. Only libcc3d sees another `ccCam` (`LIBCC3D_IMPL` in `sysview.h`): its
`defaultCamera` is never constructed, and it defines the destructor.

A unit expands a small function that an earlier part of the same file defines. The
combined system unit defines `ccMalloc`, `ccMemalign`, `ccFree` and the global
`operator new` and `operator delete` in `sysmem.cpp`, ahead of everything else, so its
calls to sysmem's static `_ccMalloc` and `_ccFree` are those expansions: the sources call
the public names, and no class has an `operator delete` of its own.

When an inline member's object is a cast expression, a compound assignment in its body
takes the member's address first. libccs's `ccStreamDrawLayerList::SetTransparency` sets
the flag through `addiu $t2, $t1, 0x8C` and `sb $v1, 0($t2)` because it calls
`((ccObj*)coord)->SetTransparency(t)` and `((ccEffObj*)coord)->SetTransparency(t)`; with
`coord->SetTransparency(t)` the store carries the offset. `ccCoord::SetTransparency` has
one definition for every unit.

Two overloads that differ in a pointer parameter make a bare `0` ambiguous. With both
`ccModel::ChangeClut` overloads declared for every unit, bosseff and effect2 pass
`static_cast<ccClutChunk*>(0)`. A class that declares a non-inline virtual has a key
function, and a unit that constructs it refers to the one vtable; without the declaration
the unit emits a weak copy with the inline destructor, which the link drops (dungeon and
`ccDistantLight::CheckRange`).

`ccAnmChunk::ConvLCNum2ALCNum` inlines per-tag conversion helpers two levels deep.
The end-of-animation `frame` is the function's only stack value. Retail spills it
to the bottom of its 16-byte slot only when it is assigned from an inline that
returns the copied word (`return *dp++ = Read()`). A direct chained assignment
spills it to the top of the slot.

`ccStream::InitScene` matches all 38 parameter and local records and all 205
line-table addresses. Both clump loops use `coord` in a saved register. The first
casts it to `obj` or `eff` and calls the appropriate `SetTransparency`. Each loop
has its own `index`, and the outer `index` serves both external chunk lookups.
The draw-layer search and insertion share one retail source line. Its inline
helper jumps past allocation when the layer already exists. Material
substitution and table naming are value-parameter inlines. The camera fallback's
all-zero rotation is a `.bss` literal, so libccs now owns its `.bss`, including
`ALCNumTbl`.

`ccStream::Decode_Mmat02` writes three halfwords per bone weight, adds a zero
halfword when needed and resumes writing word commands. The inline alignment
helper returns the new word cursor and reproduces `d16`'s retail location.
Rounding the packet size after the ten-percent allowance and initializing
each vertex count before its loop reproduce all eight missing line addresses.
All 426 retail row addresses are present. Eighteen extra rows remain in the
vertex bounding-box updates.

`ccTexChunk::SetBltData` initializes its width and height before the flags.
Its `new[]` emits the empty `ccBltData` constructor after the function; retail
places it before `AddBltGrp`. Two text selectors reorder that three-function
group in the link copy, preserving instruction bytes and symbolic relocations.
The texture-upload helper binds the mip count before checking the upload lock.

The model-packet initializer and DMA-chain helper interfaces are inferred. They
bind data and tail pointers before tag writes, pass the anchor last, and advance
in `_sceDmaTag` elements. Retail has no caller-local packed UV value.
`SetFogSw` uses an inferred `FogPrim(int, int)` inline to update the GS fog bit.
Its result binding preserves the invariant setup and the retail field types.
Optimized debug locations still differ for the fog-depth locals and the material's
texture pointer; their code matches.

`ccAnm::SetFogSw` uses an inferred `SetEffectFog` inline and unsigned 64-bit
operands in `FogPrim`. These retain the unsigned primitive load while preserving
the caller's `int` flag and the stored `unsigned short` primitive.

`objdump -d` prints runs of zero words as `...`; use `-dz` when comparing
NOP-heavy functions.

To inspect the compiler and retail metadata:

```sh
tools/toolchain/wibo tools/toolchain/mwcps2-3.0.1-020123/mwccps2.exe -version
objdump -d -M intel --start-address=0x4a5390 --stop-address=0x4a53f0 tools/toolchain/mwcps2-3.0.1-020123/mwccps2.exe
tools/binutils/mips-ps2-decompals-readelf -p .comment -l -S iso/SLUS_202.67
```

`ds += 0x4000` on a `short` local passed to `DEG2RAD(short)` sign-extends only
the `RAD2DEG` result, where `DEG2RAD(ds + 0x4000)` extends only the sum and
`DEG2RAD(RAD2DEG(x) + 0x4000)` extends both. `ccAI::FollowTargetDirc` uses the
first form and `LeavePlayer` the last.

`-inline auto` also expands a small callee defined later in the unit:
`ccAISysMsgSendP` and `ccAISysMsgDeleteDelay` appear expanded in callers that
precede them. Their `unsigned short` parameters turn a `short` argument into an
`lhu`; passing the ID through an inline that returns `int` keeps it in the
register retail uses.

`ccAI::ChangeMode` and `ConsumeItemList` are called, not expanded, once they
are spelled with the early returns and `continue` their retail callers imply.

A `void` function's `return;` after a call compiles to a branch straight to the
epilogue, while a trailing `break` is threaded. `LeavePlayer` and `FollowTarget`
need `if (path) { return; } ...; return;` to keep the inner branch on the jump.

An inline predicate that returns 0 or 1 materialises the value before the
caller tests it, so retail's direct branches rule out helpers such as a
`BodyCanAct()` wrapper in `ccAI::ChatCommand`.

A string literal cast to `char*` is evaluated before the object pointer of the
call it is passed to: `font->MakePacketStr((char*)"GP", 0)` loads the literal's
address ahead of `font`, where the bare literal loads `font` first.

Integer locals passed to `float` parameters fold to the same constants but move
the float loads after the integer arguments, as in `PartyInMenuDisp`'s
`x = 220; y = 96; FacePanelDisp(x, y, ...)`.

Call arguments are evaluated right to left, but an argument that is pure arithmetic on a
named local is deferred until after the other arguments' loads. `ccMenuCtrl::SpcMenu`
and `TalkMenu` need `base->id * 2` written out in the call, not a copy held in `i`, for
the shift to land before the name load.

A struct copied in its declaration (`ccEquipment eq = b->equipment;`) uses the block-copy
loop; assigning to it afterwards copies member by member (`ccEquipChangeMenuSub`).

Loop counters declared in their own nested blocks take scratch registers independently;
one function-level `i` shared by several loops allocates differently
(`ccEquipChangeMenuSub`, `ccMenuCtrl::TalkMenu`).

When a function matches except for which saved registers its locals use, permute the
declaration order before changing statements. `TimeIdolMenu` and `TalkMenu` matched on
orders that differ from the reverse of the DWARF listing.

`ItemMenuDisp` declares its locals where its records place them: the item array after the
member lookup, the key-item count block inside the bag count block, and late `n0`, `my`,
`x` and `y`. Its skill lookup packs the item key through an inferred `ItemCode` inline,
which evaluates the id before the shifted category as retail does. Compiled from source,
it moves the first `39.0f` node of `ImportantItemMenuDisp` and of `ItemDrawMenuDisp`.
`++ins` in its key-item count (-0x30) fits its own first window call and the following
function's; `ItemDrawMenuDisp` writes its bag count's increment out as `in = in + 1`.
`ImportantItemMenuDisp` also declares the `n0`, `my`, `x` and `y` its records list.

`ChatMenu` follows its records: each pad case declares `eq` and `y` once, for the
equipment report and the member count, and `strH` and `m` belong to the help block.
The party count goes through an inferred `int` accessor, which keeps retail's word load
before the narrowing store. `cmnd` starts at zero and is the first case's target
argument, which places that zero in `$a0` ahead of the dispatch as in retail; the
member loops read the party slot through `cmnd`. Party parameters are read through
the inferred `SpcParamOf` accessor. At the initial equipment copy this keeps the
array offset in `$a2` and the parameter pointer in `$a3`; at both change-report
checks it keeps `eq` in `$a3` and the parameter pointer in `$t0`. Reading the
personality member directly swaps those registers.

`TargetMenu` follows its records (function-level `i` and `tr`, `pos1` and `dist` after the
drain checks, `m` after the area block, and a block-scoped counter in each use path).
Stepping the in-view search with `GetCmndSort()` and clearing `tr` with `tt` in case 1 give
retail's `cmnd` and `tr` records and make its old `opt_lifetimes` region unnecessary.
Its item-only scans jump to `targets_ready`, skipping the skill scan, and cancel
uses the existing return block. The inferred `WidthOf` accessor returns a reference:
the base pointer is evaluated before either comparison's float loads, but the
field itself is read in the caller. A value result reverses the load order.
Compiler-only and placeholder bodies match, with `StreamMenu` adjusted as above.
`FacePanelDisp` counts each gauge's digit columns through the inferred `Digits` inline,
takes the name length through `NameLength`, and compiles under `opt_lifetimes`: retail
records `n0` in `r2`, and its two inline result webs are then colored after the shifted
alpha temporary. Open-coded chains swap
those two saved registers. `ConditionIconDisp` and `ccConditionIconNum` share
`GetCondition` and one `IconNo` switch for the 21 status checks.
`IconNo` reads the condition, battle ability and attribute. It compares speed
against 1.0 to distinguish slow and fast. Passing the condition pointer by
reference preserves the instructions in both callers. In `menu.cpp`, four more
types retain their relative order, and three more match when their variables
identify them. `ConditionIconDisp` holds the type mask in `n0` before the icon
loop. That keeps `n0` out of
`MakePacket`'s `$a1` argument register, so `this` keeps 25 neighbours in the deciding
simplify scan and is colored first, as in retail. `Disp` still colors `this` last.
`Disp` follows its records: retail records `n1`, `cmnd`, `tbt` and `n0` in `r2`, the mark of
nodes coalesced into inline results or common subexpressions. The cursor block computes
`(31 - cursolAlpha) * 6` directly, the second panel loop tests the slot before reading it,
`n1` carries the fade colors and gauges, `ela` is the blink counter, `ofsy` holds the shake
source, and `tbt` comes from inferred `EnemyAbility`/`BossAbility` accessors, which moves
the spill tie onto `tbtElm` as in retail. Its six drain-alpha calls go through a labeled
`DrainAlpha4` wrapper (`FAKEMATCH`) that loads the alpha before the sprite. `DataDrainMenu`
rolls both drains in `fn` through the `DrainRoll(int&)` inline and counts nearby enemies
in `sn`. Case 0 declares `tsmEne` immediately after `sn`, passes the stream number through
`SetParam` and advances the last enemy scan through `GetCmndLink()`. All function
attributes, all 10,020 instruction bytes and all 625 retail line addresses match. The
compiler emits 25 extra line addresses. The menu unit links every function from C.

Each of the 11 drain evolutions displays five pages from a four-pointer row.
For the fifth page, the retail code reads the next pointer in memory. The
first ten rows reach the first entry of the next row. The last reaches
`statusBeffStr[0]`, which immediately follows the table. The modern build
selects those entries explicitly. All 55 selections agree with the retail ELF.

`GateMenu` uses `y` for the ordered destinations and counts saved gate records
and reachable towns separately. MWCC keeps the two inferred array elements in
registers. The function reproduces all six parameter and local records, with
`y` in `$a1` and `i` in `$v0`. Its 58 line-table rows match in address, column
and relative source line. The message locals enter scope after the menu switch.
In both town and field, `ChatMenu` reads `chatEquipStatus[i - 1]` when cancelling
and uses `y` to count party members when selecting one. MWCC uses `$a1` for
each value and records both selection counters there. All 4,220 code bytes and
all 192 retail line addresses match. The compiler emits two extra line addresses.
`StatusMenu` and `StatusMenuDisp` declare `cmnd` last among their function-level locals;
a long-lived local declared last is colored ahead of `this`, as retail's `$s0` requires.
`StatusMenuDisp`'s party loop increments with `++y`, and `EquipmentMenuDisp` then counts
its items with `++num` to keep its `ParameterDisp` constants in order. `FountainMenu3`
reuses `inp` for the result message number, which keeps it in `$s4` as recorded, and
reads the player name through the `PlName` accessor that font and staff roll use.
`FountainMenuDisp2` declares its recorded `il0`, `x` and `y`, and its first window
position is spelled `this->menuWindow->SetPos`.

Float constant order also depends on locals that generate no code. Deleting the unused `x`
from `ccMenuCtrl::BreedingMenuDisp`, which retail's DWARF still lists, moved its
`DispSelectCursol` constant load. Declaring DWARF locals that the reconstruction had left out
(`my` and `n0` in `ItemDrawMenuDisp`, `my` in `SkillMenuDisp`, `in` in `ImportantItemMenu`,
`sn` in `ControllerMenuDisp`) fixed the same float-order difference in each, so compare a
draft's declarations against its DWARF listing before treating float order as compiler state.

`SkillMenuDisp` also restores the recorded `n0` and second `x`, with `i`, `x` and
`y` scoped to the list-rendering branch. With `this->menu` on the party-member
test, its cursor constant loads in retail order in both compiler-only and
placeholder compilations. The earlier draft matched only the placeholder body.

The unit defines `menuList` as its recorded 89-element array. Its existing
constructor generates the exact `__construct_array` initializer in both
compiler-only and placeholder builds, with 32-byte elements and no destructor
callback. The array owns GCMN's menu BSS; its initializer references the linked
array and main's existing `ccMenuList` constructor. All three GCMN global
initializers now link from compiler output, separately from the text totals.

A short `if`/`else if` chain on one value compares in source order; the equivalent `switch`
is laid out as a search tree. `BreedingMenu`'s message timing (`waitCount` 0, 60, 120) is a
chain, while the surrounding `growthNum` switch keeps an empty `case 1` that retail tests.

`ccHackMenu` is allocated as 0xA0 bytes: its `mat` member is 16-byte aligned, which pads the
class past its last field at 0x90.

`ccMenuCtrl::GtHackMenu` deletes its thread from inside the wait loop
(`if (!tscb->param[0]) { ccDeleteThread(tscb); break; }`), which keeps retail's block order;
deleting after a `while` loop reloads the thread pointer.
Its closing fade wait is also tested at the top (`for (;;) { if (!CheckFade) break; ... }`),
and `setupMode` is stored through an inferred setter, which loads `game` before the constant.
Its records list `bgcol`, `ccs`, `hm` and `d` after the first noise block's `r`, so they are
declared after the opening wait loop in a braced `case 2`. With those declarations the first
flash and the first scene flash each need one more nonzero node; `proccess = proccess + 1`
in the first case (+0x1c0) and `this->` on its first three stores (-0x30) place both, and
the compiler-only and placeholder bodies match.

`GtNewMenuDisp` records `wi` and `ltp` in `r2`, as values carried by temporaries. The area
level is computed in `ltp`, and each chosen word's index passes through `wi`. With the level
block out of `i`, `i` keeps one variable across its loops and takes `s1` ahead of `ml`, as
in retail. Its kanji type stores go through an inferred `SetKanjiType` inline, which loads
the kanji pointer before the constant.


MWCC writes each string literal to its own `.rodata` section when a compiled function first
uses it, so shared literals follow the first user in compile order, not the function where
Splat placed them. Retail's "#B" and " " sit after `GtNewMenuDisp` only because `GtRandomMenu`,
their first user, and the functions after it emit no rodata of their own; compiling
`GtRandomMenu` reproduces that order. `GtNewMenuDisp` is the first user of "WORD", which
it places ahead of `GtListMenu`'s data.

MWCC folds a run of consecutive equality tests in an `||` chain into one unsigned range test:
`fn == 36 || fn == 37 || fn == 38` compiles to `addiu v1, v0, -36; sltiu at, v1, 3`
(`GtNewMenu`). An explicit `(unsigned)(fn - 36) <= 2` gives the same code but is not needed.

`ccEff::Draw` reserves its packet through an inferred `zzGetWork` inline, as fade and
shadow do; `dl` coalesces into the inline's result, giving retail's saved-register order
and its `r2` record. Texture and CLUT uploads use `MakePacketLoadData`, and the locals
follow the DWARF order. Inline getters for the two depth bounds preserve the load
of `bboxClipMin[3]` ahead of `s->m0[3][3]`, keep the depth in `$f0` and reproduce
the complete retail local record.

MWCC treats an inline-asm `ldl`/`ldr` destination as an input. A register that such an
instruction reads before any visible definition stays live from function entry, so no
C value may use it. `ccMorpher::Modify`'s blend asm opens with `ldl $t0`, yet retail
uses `$t0` in C: the rate conversion asm before it also packs the halfwords with `$t0`
as scratch (`dsll`/`or`, unscheduled in retail), which defines `$t0` and ends that live
range. `$t5`, loaded only by `ldl`, stays unused in retail. Clobber lists, empty asm
statements, and `asm {}` blocks do not define a register. The vertex-buffer setup is an
inline that returns the source vertices and reserves work through the layer; it gives
retail's saved registers, and `vertexScale` is tested in a nested `if` after loading
`modelChunk`. Its `ok` flag is not in the DWARF.

## File names and stale memory

MWCC 3.0.1 runs as mwccps2-recomp's extension build ([build.md](build.md)). Two
things in the sources depend on it.

**The first line of every file MWCC 3.0.1 opens is its name:**

```cpp
#line 2 "D:\\usr\\RpgUS\\prog\\source\\world.cpp"
```

Game sources and headers (`source`, `system`) carry the path retail's debug records
hold for their folder. Other headers and C includes carry their path in this
repository (`include/libgraph.h`): retail has no record of where they were. The
directive keeps line numbers as they are and names the file in debug records.
The compiler also allocates its working-directory path. Rebuilding the same
prefix from two checkout paths produced different PCHs and reordered type
records despite identical code. Both the prefix and ordinary compilation now run
from a fixed-length temporary working-directory name with links into the checkout.
Two independent builds in different directories produced byte-identical complete
ELFs. Compiler messages still identify the source. A new file needs the
line too; without it the unit's code can change with the checkout path again.
`mw/gcc_wrapper.c` also uses the 3.0.1 extension to record its CodeWarrior
installation path. The November 2001 compiler opens `msl/iostream.cpp` and
its headers at their recorded MSL installation paths in a private Wine prefix.
Other Metrowerks runtime sources use stock 3.0 and the SDK uses EE GCC. An earlier
trial of main-file path directives with the unmodified compiler changed code in 24 units.

**Source lines.** Line tables store absolute source lines. A bare `#line N` between
functions puts the next function at retail's first row; inside a body, where a
directive is not allowed, runs of blank lines take the place of retail's comments
or disabled code and reproduce the gaps between rows. `.clang-format` keeps up to
400 blank lines so formatting does not close those gaps.

Statements keep their source lines through scheduling, so a table whose rows run
out of source order shows statements written in a different order or on one line.
A `for` loop's increment and bottom test take the row of its closing brace: rows
that put a loop counter update on that line recover `for (...; num > 0; num -= 48, i++)`
in place of a `while` loop that updates at the end of its body. A chained
assignment adds a type entry for its intermediate value; where retail's types lack
it, two statements share the line instead.

Where retail has fewer lines between a function's `{` and its first statement than
our declarations take, the last declarations merge into their variables' first
assignments, or move to just before the top-level statement that first uses them.
Locals keep their order, which retail's records follow. A declaration's position
can change the register its debug record names (`tsmStrm` in `audio.cpp` moves
from r2 to r18), so a move stays only where every function record still matches.
Where rows put two plain statements on one retail line, they share a line here too.

**`#pragma stale_hascall`** states what a numeric literal's node found in reused
memory. MWCC never sets a float constant's `hascall` byte, and loads a constant
argument whose byte is nonzero before the other arguments, so that order comes from
whatever the node's memory held. The build makes every such byte read clear
(`MWRECOMP_HASCALL=off`, from `tools/setup.py`), and the sources say where retail's
compiler found one set:

```cpp
#pragma stale_hascall(0, 1)
    SpdDown(0.0f, 5.0f);
```

The list gives the next numeric literals, integer or floating, in source order: `1`
set, `0` clear, `_` as found. Here `5.0f` is loaded before `0.0f`. A list ahead of a
declaration covers its default arguments (`EntryFlash` in `fade.h`); the literals of
functions defined inside a class are created when the class ends, so their list
stands there. Each list was found by recording every literal's byte in the matching
build and reducing to the ones the unit's object needs (310 lists in 75 files).
`MWRECOMP_HASCALL_TRACE=1` in the compiler's environment prints each literal's byte.

`on`, `off` and `reset` set what every node finds from there on; `reset` means as
found, and under it padding and neutral spellings steer the byte again. No unit
uses them.

A name for a constant argument does not record anything retail had: `boss05` and
`kyviaGomora` passed `sSlowdownRate`, and `boss04` named the screen size, where
lists now stand ahead of the literals.

Every list is still needed: at `46567760`, deleting any one of the unit-local lists
changes that unit's code. They go only when the source around them reproduces the
memory the compiler reused. Without any list, bytes read as found leave 183 functions
in 80 units different, cleared bytes 180, and found bytes with all SDK 2.4.3 headers in
the prefix 184: retail's bytes come from memory a one-file compile never holds, not from
the headers.

**Runtime-helper registers.** MWCC emits each runtime-helper call (float to int, double
arithmetic) with the argument registers of every helper call compiled before it in the
unit, because it never clears them; values computed ahead of such a call stay out of
those registers. Adding two doubles leaves `a0` and `a1`. 58 functions in 32 units match
only with both set ahead of the first of them, and no linked function sets them, so
retail compiled double arithmetic there that the link dropped. Each of those units has a
labelled stand-in ahead of its first dependent function, which the link drops in turn:

```cpp
// FAKEMATCH
static double DroppedDouble(double a, double b)
{
    return a + b;
}
```

Six units match only with the registers clear (`evmng`, `mailer`, `menu`, `webnews`,
`particle`, `libcc3d`): in menu they keep `ccMenuCtrl::TradeMenuDisp`'s font pointer out
of `a0` next to its `(int)x` conversions.

Retail's file-level records keep what dropped functions referenced and the types they
used, so stand-ins where those records sit restore them. Names the records give are kept
(`ccThkyviaCoreDelete`, `ccThDrainBossDelete`, `ccStream_DebugPlaySceneThread`), and a
class only one unit's records hold is defined in that unit from its record
(`ccDispDrainBoss`, `ccSpriteZbuf`, `FRACTAL`, `QWORD`); the rest is ours and labelled.
Within a function the references are met from the end back: `font->SetColor(n)` records
`ccSpriteColorTable` before `font`, and a later `font->SetType(0)` puts `font` first.
`audio` called `std::vector::at`, whose `fprintf(stderr, ...)` records `_impure_ptr` and
newlib's types. A local that is only stored to records nothing; pass it to a call.

Retail's units did hold functions that the link dropped. The restore-sp record of a
function that never returns repeats the frame size of the function compiled
immediately before it, and is absent after a frameless one; functions are compiled in
the order they are defined. Retail has eleven such records and each names a frame that
the function before it in the image does not have:

| Function | Retail | Function before it in the image |
| --- | --- | --- |
| `ccThCamera`, `ccThParticle`, `ccThGameCtrl`, `main` | 0x10, 0x30, 0x20, 0x10 | none: first in the file |
| `ccThAISystem` | 0x10 | `DeleteDelayMessage`, frameless |
| `Func_str8000`, `Func_str8800` | 0x40, 0x40 | `ccGetStreamDemoMsg`, frameless; a destructor copy, 0x20 |
| `ccThEffect` | 0x90 | `ccQuaternionToMatrix`, 0x50 |
| `ccStream_PlaySceneThread` | 0x30 | a destructor copy, 0x20 |
| `ccThBoss06` | 0x40 | `ccBoss06BlurParamFuncCB`, 0x30 |
| `ccThMenu` | 0x30 | `AddSpcItemSub`, 0xC0 |

`Func_str9001`, which follows the linked `Func_str9001sub`, agrees with ours. MWCC
compiles and emits an unused `static` function and a small function it has inlined
into its only caller, so either leaves this trace and nothing in the image; an `inline`
function that is only expanded leaves none. The debug records hold no entry for a
function without code, so only its place and frame size are known.

The camera thread, `Func_str8000` and the stream playback thread recover their
stack-restore expressions when the compiler first emits `SetSysView`,
`GetSceneStream` and `ccStream::NoteProcess`, respectively. The linker drops
those out-of-line bodies. Their calls, where present, still inline. Passing
the target layer to `SetSysView` keeps `sysLayer` at its retail position in the
file's variable records. In the menu thread a single retail source-line entry
covers applying the menu change. An ordinary helper recovers the thread's
0x30 restore expression. Its cursor-reset mode parameter is provisional.
`ccThSaveSys` has no restore-SP attribute in retail. Compiling the existing
dropped double helper after the thread preserves that omission and the helper
register state required by later code. In `main`, an ordinary helper for waking
the controller thread reproduces the preceding 0x10 frame, all 18 line addresses
and the order of the five file variables. Creating the AI system through an
ordinary factory also recovers its thread's preceding 0x10 frame. The original
names and boundaries of both helpers are unknown. Defining the scene-effects
controller constructor outside its class makes MWCC emit its packet-controller
destructor before `GetSceneStream`. Both `Func_str8000` and `Func_str8800`
then inherit the same 0x40 restore expression. The scene threads still inline
the constructor. The hit-mark and healing effects initialize their generator
through a shared factory. Its discarded copy has a 0x30 frame, which
`ccThParticle` records. Both effects and the thread retain every instruction
and line address. The factory's signature is provisional. Eight compiler
literal names change, all at addresses where the names already differed from retail.
The command sorter and the two proximity searches compute nine vector lengths.
They share an ordinary helper that writes the length through a reference.
MWCC inlines every call and emits a separate copy with a 0x20 frame. The game
control thread inherits that frame description. The helper's original signature
is unknown. All three functions keep their instruction bytes and line
addresses. Five existing compiler literal numbers move closer to retail.
Boss 06 uses the same three calls as several other bosses to select the
event camera and set its position and view. Passing the camera ID to a
shared helper gives its discarded copy a 0x40 frame. The five inlined
camera setups retain their instructions and line addresses, and
`ccThBoss06` records the retail frame. The original helper signature is
unknown. Twelve existing literal numbers change at already differing sites.
The paw-smoke helper generates one particle, sets its speed, scale and fade,
and reports whether allocation succeeded. Compiling the existing helper before
`ccThEffect` gives its discarded copy a 0x90 frame. Its call still inlines,
and the thread records the retail stack-restore expression. The placement is
provisional. All retained functions keep their instructions and line addresses.
Seventy-four literal numbers change at sites where the numbers already differed.
The linked build now reproduces the stack-restore attributes for all 4,396
functions, including the functions where retail omits the attribute.
In a two-input control, changing link order made MWLD select the inline or
template function's code and its own debug descriptor together.

In an earlier comparison of 16 functions, the original January 2002 compiler
reproduced the same local-variable differences with the same sources, flags and
serialized prefix. Fifteen also retained the same instructions. The unextended
compiler changed instruction placement in `GateMenu`, whose float literals
use the recorded `stale_hascall` settings in the normal build.

All 7,917 file-scope variables have
their retail names, linkage, types and storage locations, including stripped
locations. All 215 files emit them in retail order.
Attribute `0x230` lists each function's references to those variables in order.
Register scheduling can preserve the instructions for two independent stores
while reversing their source order changes this list. The draw-packet allocator
and its callers preserve both by updating `checkTag` before `checkRoot`. In
`ccFellow::Initialize`, the existing `ZeroVector` clears `diskOffset` with the
retail quadword store. Its inline assembly also makes MWCC read `game` again
later in the function. This restores the final file-variable and function
reference ordering differences. All 4,396 reference lists agree with retail.

`ccFellow::Move` keeps its conditional skill request with the guard. All
sixteen retail row addresses match, preserving the death check, movement and
run flags, and floating-point speed calculations. Relative source-line spacing
remains different.

The menu and desktop menu both used `SetDeleteFunc` and `SetInstantFunc` to
store a thread callback and its parameter together. At 52 other call sites,
retail gives both stores one line entry. Sharing the same setters removes
all 52 extra line entries and reproduces the complete row-address sequence in
28 more functions. The setters' original header name is unknown.

`BOOK::BookAddItem` uses the same wallpaper, BGM and movie flag setters as
the event manager. Keeping the reward index in `num` during the increment
and returning success through `flag` reproduces both locals and all 27 line
addresses. Those uses of the two locals are inferred.

The reward checks for Books III, IV and VIII test the subwindow state and
wait counter on separate branches. All three reproduce every row address.
The first two also reproduce the relative source lines. In four book input
handlers the button press and selection have separate rows. Book VIII sets up
the scroll counts and resets the selection in a single row when opening its
16-entry list. The name `InitScroll` is inferred.

Twenty-two enemy teardown functions keep the null check before deleting a
resource. A shared scalar-delete helper removes 44 extra line rows and
reproduces every row address in all 22 functions. The source lines are
consistent with either a helper call or a guard and delete on the same line.
The helper name and its header are inferred.

The effect system's existing `SetTarget` stores the target character and
copies its position. Eighteen more sites in 17 functions have a single retail
line entry for both operations. Calling the helper recovers ten complete
row-address tables.

The skill-circle and summon-circle routines assign a texture palette only
when the effect specifies one. The palette test and assignment share a
retail source row in both functions and in `effRadiateSomething` and
`effRadiateSomething2`. The latter two initialize the animation pattern and
palette together. These four functions reproduce all 172 retail debugger
stops in order.

In `ccMessage::Disp`, `line` holds the bound for drawing the first group of
text lines. The later pixel coordinate lives in `iy`. The BBS message viewer
uses `tx` and `ty` for the scrollbar's first texture coordinates and `i`
to walk the sentences from `startLine`. These uses reproduce both functions'
retail records. All 52 row addresses in `ccThBBSCtrl::ShowMessage` also match.
Both `DispMsg` overloads and `DispInfo` set their final coordinates through
the existing `SetDispPos` inline API. This accounts for both stores sharing
one retail row. All 31 row addresses match; the two `DispMsg` overloads also
reproduce their relative source lines with the joined `else` layout.
`ccScrollBar::SetRange` assigns the range difference inside its condition.
Two-line single-statement branches reproduce all seven retail row addresses,
preserving the full-length case and proportional integer calculation. Relative
source-line spacing still differs; only line-table sections change.
`ccScrollBar::SetPos` uses the same branch layout for its zero-position case
and proportional calculation. All six retail row addresses match, preserving
the range and page-length arithmetic. Relative source-line spacing still
differs; only line-table sections change.
The fountain lookup and both `ccCheckActiveObject` overloads keep each early
return with its guard. All 34 retail row addresses match across these three
functions; the fountain lookup also reproduces the relative source lines.
Type definitions and reference graphs remain equivalent, although this layout
reduces the type-order subsequences by two entries and the exact definition
positions by one.
`ccCheckDrainEnemy` likewise keeps the successful return with its guard,
immediately followed by the fallback return. Its five row addresses and relative
source lines match with the existing inline `ccGetEnemyRace` expansion.
The three `ccEffect` fade helpers keep their time and transparency clamps
with the corresponding guards. `FadeInOut` joins both `else` boundaries,
and `FadeOut` joins its final `else`. Together with the short return in
`effCheckAttributeGuardEntry`, all 29 retail row addresses match; the latter
lookup, `FadeOut` and `FadeInOut` also reproduce relative source lines.
The size-based `effResistantShield` overload keeps its fallback object-size
lookup with the negative-size guard. All 35 retail row addresses match,
preserving character-type branches, vector setup and the scale-based creation
API. Relative source-line spacing remains different; only line-table sections
change in the compiler object.
`effProtect` keeps its optional sound call with the switch guard. All 23 retail
row addresses match, preserving size selection, controller allocation, target
binding and position setup. Relative source-line spacing remains different;
only line-table sections change in the compiler object.
`ccGameOverNoise::StretchTV_X` and `StretchTV_Y` keep the minimum-step
assignment with its zero guard. Their 30 retail row addresses match, preserving
the separate state transitions, flash calls and view-frame calculations.
Relative source-line spacing remains different; only line-table sections change.
`ccThGameOver` writes its 180-frame opening wait as a one-line `for` loop:
retail's row at +0x70 covers the test, the `Breath` call and the increment.
All thirty-six retail row addresses match, preserving the task name and mask,
the noise object and delete hook, both main loops and the menu return.
Relative source-line spacing remains different; only line-table sections change.
`ccGameOverNoise::NOISE` keeps each stage change (`NoiseAct` and the counter
reset) on its count guard's line (single rows at +0xa0 and +0x118), writes the
dungeon fog reset in place with `game->GetDungeon()` (rows at the pointer test
at +0x188 and the store at +0x1a8), tests the frame and `S_Sw` in nested `if`s
(rows at +0x228 and +0x248, the sound on the second) and keeps the
`SetNoizRn` call with its guard at +0x2c8. All forty-one retail row addresses
match, preserving the four noise stages, the dungeon-area check, the frame
sound and the random rain and bar counters. Relative source-line spacing
remains different; only line-table sections change.
`ccGameOverNoise::~ccGameOverNoise` deletes the fade and the noise on one line:
retail's row at +0x4c covers both destructor calls, and its next row, at
+0x8c, is the closing brace. All five retail row addresses match. Relative
source-line spacing remains different; only line-table sections change.
`BreakMirror::SetStream` keeps the five-model index wrap with its guard.
All 28 retail row addresses match, preserving model-name selection and the
60-clump allocation loop. Relative source-line spacing remains different;
only line-table sections change in the compiler object.
`BreakMirror::MainMirror` keeps each state call with its guard. All six retail
row addresses match, preserving independent checks so a call may advance the
state before the next check. Relative source-line spacing remains different.
`kyviaGomora::TargetSetting` keeps target selection and timer activation with
their guards. `SwitchActionPattern` does the same for its attack-flag copy and
action call, retaining the outer state guard. Their eleven retail row addresses
match; relative source-line spacing remains different.
`kyviaGomora::NextGList` keeps its list-index increment with the nonempty-entry
guard and retains the separate reset branch. All four retail row addresses
match; relative source-line spacing remains different.
`ccThEffectStr` keeps the `MainStr` call with its stop-flag guard. Its eight
retail row addresses match while preserving thread setup, the cleanup API
and the infinite-loop structure. Relative source-line spacing remains different.
The party member-ID lookup, failed-invitation return in `AddMember`, and
guarded removal in `resignParty` use the same short-guard layout. Their 23
row addresses match retail, with complete relative line tables for the
lookup and removal helper. The removal call retains its inline expansion.
`ccPlayerMenuCheck` keeps its party-annihilation and skill-busy returns with
their guards, while the action-state return stays separate. All eight retail
row addresses match; relative source-line spacing remains different.
`ccPlayer::MapLoopAdjustPos` keeps the existing `CollisionTest` inline call
with its `W2MPos` guard. All five retail row addresses match without changing
the center update or collision expansion. Relative source-line spacing
remains different.
The rider's `ccPucciguso::MapLoopAdjustPos` uses the same guarded-call layout
with its existing `ccTransPosW2M` API. Its five retail row addresses also
match, preserving the rider-specific `pgR` and `pgDIN` updates in the
collision expansion. Relative source-line spacing remains different.

`ccPuccigusoExit` tests each party slot's pointer and party flag in nested
`if`s, which gives the flag test its own retail row at offset 0x12c, and keeps
the living member's hit re-enable on its guard's line, with no rows at 0x150 or
0x15c. All fifty-two retail row addresses match.

The BGM and sound-effect volume setters keep both clamp assignments with
their guards. All 16 retail row addresses match, retaining the comparison
against the original request and the existing volume accessors. Relative
source-line spacing remains different.
`WORLD_MAN::ChangeMapMode` keeps each mode wrap with its guard, and
`IsProtectArea` does the same for its first two rejection returns. The final
protection-byte branch stays separate. Both helpers reproduce all 17 retail
row addresses while retaining the event lookup and switch structure; relative
source-line spacing remains different.
`ccAI::SetRemoteCmd` joins its `else if` boundary and party-flag guard;
`CheckDebuffSkillListNum` assigns the skill-type result to `j` inside the
condition. `ccAISysMsgReceiveTail` keeps its tail-wrap assignment with the
guard. Together they reproduce all 31 retail row addresses while retaining
the recorded locals, vector and skill-list APIs, and message copy. Relative
source-line spacing remains different.
`ccAISysMsgReceiveTop` keeps both backward-wrap assignments with their guards,
matching the short-wrap structure of tail insertion. All eleven retail row
addresses match, preserving queue counts, overwrite handling and the complete
message copy. Relative source-line spacing remains different; only line-table
sections change.
`ccAI::ReadSysMsg2` keeps its forward tail and head wrap assignments with
their guards. All thirteen retail row addresses match, preserving the queue
drain, sender lookup and recorded locals. Relative source-line spacing remains
different. The compiler's file-scope type ordering loses one entry and full
definition from the relative-order comparison, and one original-position
definition; definitions and reference graphs remain equivalent.
`ccAI::CheckFrontObstacle` keeps its collision-hit return with the comparison.
All nineteen retail row addresses match, preserving ray construction, character
radius and speed, vector APIs and the collision query. Relative source-line
spacing remains different.
`ccAI::CheckGoalBeaconPos` keeps the successful coordinate-mismatch return
with its guard. All eleven retail row addresses match, preserving the four
signed-short coordinates and the world and beacon calls. Relative source-line
spacing remains different; only line-table sections change.
`checkCameraShakeRange` keeps its distance-hit return with the comparison,
while computing `dist` separately through the vector and square-root APIs.
All eight retail row addresses match; relative source-line spacing remains
different.
`cameraShake` keeps its early priority-rejection return with the comparison.
All 24 retail row addresses match, preserving both slot scans, bitfield writes
and shake setup. Relative source-line spacing remains different; only line-table
sections change in the compiler object.
`ccAddFileListOne` and `ccAddFileListName` keep the invalid-entry return with
the category/name guard. Both reproduce every retail row address, preserving
conflict checks, filename normalization and direct-file capacity handling.
Relative source-line spacing remains different. Type and definition order
subsequences each lose one entry, with exact definition positions unchanged.
`ccFileListDeleteOne` keeps its invalid-entry return with the category/name
guard (+0x24, then +0x4c) and the direct-file count decrement with its category
test. Both entry matches are nested `if`s: retail has rows at the category test
(+0xb0) and at the name comparison (+0xd8), and inside the scene-list search
at +0x188 and +0x1b0. All forty-seven retail row addresses match. Relative
source-line spacing still differs; only line-table sections change.
`ccMcard::DataWrite`, `SaveSys`, `DataRead` and `ReadSys` write each
`sceMcSync` wait as a one-line `while` around `ccBreathThread(1)`: retail
has one row per wait, covering the call, the test and the loop branch
(`DataWrite` at +0xe4, +0x140, +0x1b4 and +0x248), with no row at the
closing brace. Their argument-range and error-code returns are one-line guards
(`DataWrite` at +0x40 and +0x28c). All 37, 34, 35 and 32 retail row addresses
match. Relative source-line spacing still differs; only line-table sections
change.
`DUNGEON::ChangeClut` keeps its type-8/type-9 rejection return with the guard.
All 26 retail row addresses match, preserving the palette arrays, stream lookups
and CLUT replacement call. Relative source-line spacing remains different.
`inuCheckNote` keeps the dog-effect call with its parameter guard, while the
sound call remains on a separate row. All seven retail row addresses match,
preserving the switch and callback calls. Relative source-line spacing
remains different.
The demo's `handler_endimage` keeps its positive-count decrement with the
guard, then clears `isFrameEnd` and exits the interrupt handler. All seven
retail row addresses and relative source lines match, preserving the volatile
buffer count and existing `ExitHandler` expansion.
`ccGetDirc` keeps its two independent angle-wrap assignments with their
guards. All eleven retail row addresses match, preserving the scratchpad
record, position differences, angle calculation and scratchpad restoration.
Relative source-line spacing still differs; native sections remain unchanged.

`ccSetRadDisperse` uses the same short angle-wrap guards as `ccGetDirc`.
All eight retail row addresses match, preserving random generation, the
software-double conversion sequence and the final angle write. Relative
source-line spacing still differs; native sections remain unchanged. One more
type entry retains its original index; other type-order metrics are unchanged.

`ccGetDircPL` likewise keeps both angle-wrap assignments with their guards.
All twelve retail row addresses match, preserving projection, vector
negation, scratchpad allocation and restoration, and the direction result.
Relative source-line spacing still differs; native sections remain unchanged.
One fewer type entry retains its exact index; other type-order metrics are
unchanged.

`ccBoss02::SetCameraEyes` uses the same short independent wrap guards.
All nine retail row addresses match, preserving the explicit upper comparison,
camera rotation query and bounded direction update. Relative source-line
spacing still differs; only line-table sections change.

`ccBoss03::OnThinkWander` keeps its lower and upper direction wraps with
their guards. All twenty-five retail row addresses match, preserving random
call order, area validation, stopping and pattern changes. Relative source-line
spacing still differs; native sections remain unchanged.

`ccBossEffEnergyGrow2::Draw` keeps its pitch and yaw wrap assignments
with their guards. All thirty-one retail row addresses match, preserving
fade-state handling, both photon effects, shock-animation drawing and axis
update order. Relative source-line spacing still differs; only line-table
sections change.

Both `ccPiLimit` overloads keep the two independent angle-wrap assignments
with their guards on consecutive lines. Their nine retail row addresses and
relative source lines match, preserving the original floating-point constants.
The position-based `ccEnemyEffDustRing` keeps its angle-wrap subtraction with
the guard. All twenty-seven retail row addresses match, preserving scratchpad
allocation and restoration, vector operations and particle parameters. Relative
source-line spacing remains different.
`ccDarkElement::Draw` uses the same short angle-wrap guard inside its two-axis
rotation loop. All 11 retail row addresses match, preserving matrix setup,
transparency and drawing. Relative source-line spacing still differs; native
sections remain unchanged. The type-entry and full-definition subsequences each
lose one entry, and one fewer definition retains its original index; structural
type mappings remain unchanged.
`ccStarElement::Draw` likewise keeps its angle-wrap subtraction with the guard.
All 12 retail row addresses match, preserving sprite scale, transparency,
rotation and drawing before the angle advances. Relative source-line spacing
still differs; only line-table sections change.
`ccRingElement::Draw` keeps its fade-completion flag write with the negative
transparency guard. All 14 retail row addresses match, preserving scale growth,
the two matrix paths, transparency updates and the final draw. Relative source-line
spacing still differs; native sections remain unchanged.
`ccBossEffWave::Draw` keeps its disable write with the animation-completion
guard. All eight retail row addresses match, preserving animation advancement,
the translation-matrix API, drawing and the final callback. Relative source-line
spacing still differs; native sections remain unchanged.
`ccBossEffWaveShock::Draw` uses the same short completion guard. All nine retail
row addresses match, preserving the scale vector, animation advancement, matrix
setup and drawing. Relative source-line spacing still differs; native sections
remain unchanged.
`ccBossEffAutoSamonRing::~ccBossEffAutoSamonRing` keeps its optional virtual
ring deletion with the null guard. All four retail row addresses, columns and
relative source lines match, preserving both null checks and base destruction.
Native sections remain unchanged.
`ccSummonsSystemElement::~ccSummonsSystemElement` uses the same short virtual
deletion guard. All four retail row addresses match, preserving both null checks,
the virtual call and both base destructors. Relative source-line spacing still
differs; native sections remain unchanged. Its full-definition subsequence gains
one entry, while four fewer type entries and three fewer definitions retain their
original indices; structural type mappings remain unchanged.
`ccWaterSummonsElement::~ccWaterSummonsElement` keeps its array and virtual
ice-effect deletions with consecutive short guards. All five retail row addresses,
columns and relative source lines match, preserving the array callback and both
base destructors. Native sections remain unchanged. The type-entry subsequence
gains one entry, the full-definition subsequence loses two, and one fewer type entry
and two fewer definitions retain their original indices; structural mappings remain
unchanged.
`ccDarkSummonsElement::~ccDarkSummonsElement` uses consecutive short guards
for its two array deletions after the dark-ball deletion. All six retail row
addresses, columns and relative source lines match, preserving both array callbacks
and base destruction. Native sections remain unchanged. Two more full definitions
retain their relative order and original indices.
`ccTreeUpheavalMngrElement::~ccTreeUpheavalMngrElement` keeps consecutive
short guards for clump and root-animation deletion after the particle shutdown
block. All eight retail row addresses match, preserving pause clearing, particle
kill and base destruction. Relative source-line spacing still differs; native
sections remain unchanged. The type-entry subsequence and exact-index count each
gain one entry, while one fewer full definition retains its original index.
`ccIceUpheavalMngrElement::~ccIceUpheavalMngrElement` keeps each optional
element deletion with its guard inside the 128-entry loop. All seven retail row
addresses match, preserving the large-ice deletion, both null checks per element,
virtual calls and base destruction. Relative source-line spacing still differs;
native sections remain unchanged. The type-entry subsequence loses one entry,
while two more type entries and three more full definitions retain their original
indices.
`ccBossEffLightningMissile::~ccBossEffLightningMissile` uses consecutive short
guards for both clumps and its animation. All six retail row addresses, columns
and relative source lines match, preserving deletion order and base destruction.
Native sections remain unchanged. Type-entry and full-definition subsequences each
lose two entries; three fewer type entries and full definitions retain their exact
indices. Variable-owned type order gains two entries but loses one exact index;
structural mappings remain unchanged.
`ccBossEffBlazeMissile::~ccBossEffBlazeMissile` uses the same three consecutive
deletion guards as the lightning missile. All six retail row addresses, columns
and relative source lines match, preserving the different member offsets, deletion
order and base destruction. Native sections remain unchanged. The type-entry and
full-definition subsequences each gain one entry.
`ccDarkSummonsElement::EntryBall` keeps particle-generator resume with its
null guard. All 42 retail row addresses match, preserving slot selection,
random-call order, both spline-time resets, spline setup and one-time sound.
Relative source-line spacing still differs; only line-table sections change.
`ccEnemy::selectAttack` keeps the no-eligible-skill return with its count
guard. All 59 retail row addresses match, preserving condition overrides,
interrupt priority, weighted selection and attack assignments. Relative
source-line spacing still differs; only line-table sections change.
`ccPrimRadiate::createRing` uses an unbraced two-line guard for the second
optional bank transform. All 53 retail row addresses match: the call retains
its own row without an extra block-ending row. Both edge calculations, random
calls, matrix order and alpha writes remain intact. Relative source-line spacing
still differs; native sections remain unchanged. One more type entry retains
its original file index.
`ccThStaffRollCtrl::~ccThStaffRollCtrl` uses an unbraced two-line guard for
shadow-mask deletion. All eight retail row addresses match, retaining the mask
destructor's row without an extra block-ending row. Sampling-buffer, background
mask and layer cleanup and destruction of all 19 line objects remain intact.
Relative source-line spacing still differs; native sections remain unchanged.
`ccEffectElementManager::~ccEffectElementManager` keeps each optional
virtual deletion with its null guard and advances the table pointer on the next
line. All eight retail row addresses, columns and relative source lines match,
preserving both null checks and cleanup of all 1,024 entries. Native sections
remain unchanged.
`ccTreeUpheavalMngrElement::Main` uses two-line single-statement branches
for level dispatch. All eight retail row addresses match, retaining both call
rows without an extra block-ending row after `_Level3`. Skill validation and
target-position copying remain intact. Relative source-line spacing still
differs; only line-table sections change.
`ccThBoss01` uses a two-line single-statement loop for its final thread wait,
as in boss four. All 11 retail row addresses match, preserving allocation,
deletion callback, thread parameters, virtual main/exit calls and one-frame
waits. Relative source-line spacing still differs; only line-table sections
change.
`ccThBoss02` uses the same two-line final wait loop as boss one. All 11
retail row addresses match, preserving allocation, deletion callback, thread
parameters, virtual main/exit calls and one-frame waits. Relative source-line
spacing still differs; only line-table sections change.
`ccThBoss03` uses the same two-line final wait loop as bosses one and two.
All 11 retail row addresses match, preserving allocation, deletion callback,
thread parameters, virtual main/exit calls and one-frame waits. Relative
source-line spacing still differs; only line-table sections change.
`ccThBoss04` uses a two-line single-statement loop for its final thread wait.
All 12 retail row addresses match, preserving allocation, deletion callback,
thread parameters, the main/exit loop and one-frame waits. Relative source-line
spacing still differs; only line-table sections change.
`ccThBoss05` uses the same two-line final wait loop as boss four. All 12
retail row addresses match, preserving allocation, deletion callback, thread
parameters, font update, virtual main/exit calls and one-frame waits. Relative
source-line spacing still differs; only line-table sections change.
`ccThBoss06` uses the same two-line final wait loop as bosses four and five.
All 12 retail row addresses match, preserving allocation, deletion callback,
thread parameters, font update, virtual main/exit calls and one-frame waits.
Relative source-line spacing still differs; only line-table sections change.
`ccThBoss07` uses the same two-line final wait loop as boss six. All 12
retail row addresses match, preserving allocation, deletion callback, thread
parameters, font update, virtual main/exit calls and one-frame waits. Relative
source-line spacing still differs; only line-table sections change.
`ccThBoss08` uses the same two-line final wait loop as the other boss entries.
All 20 retail row addresses match, preserving the first boss's main/exit loop,
menu and chat resets, flash, deletion, later-stage handoffs and final thread
parameter. Relative source-line spacing still differs; only line-table sections
change.
`ccThKyvia01` uses the same two-line final wait loop as the boss entries.
All 11 retail row addresses match, preserving level-one construction, deletion
callback, thread parameters, virtual main/exit calls and one-frame waits.
Relative source-line spacing still differs; native sections and type-order
metrics remain unchanged.
`ccThKyvia02` uses the same two-line final wait loop as Kyvia one. All 11
retail row addresses match, preserving level-two construction, deletion callback,
thread parameters, virtual main/exit calls and one-frame waits. Relative
source-line spacing still differs; native sections and type-order metrics remain
unchanged.
`ccThKyvia03` uses the same two-line final wait loop as the other Kyvia entries.
All 11 retail row addresses match, preserving level-three construction, deletion
callback, thread parameters, virtual main/exit calls and one-frame waits.
Relative source-line spacing still differs; native sections and type-order
metrics remain unchanged.
`ccThKyvia04` uses the same two-line final wait loop as the other Kyvia entries.
All 11 retail row addresses match, preserving level-four construction, deletion
callback, thread parameters, virtual main/exit calls and one-frame waits.
Relative source-line spacing still differs; native sections remain unchanged.
One more type identified by its file-variable owners retains its original index;
the type-entry and full-definition subsequences and indices remain unchanged.
`ccThGtHackMenu`, `ccThEquipMenu` and `ccThPartyAdd` use two-line final
wait loops. All 23 retail row addresses match across the three functions,
preserving thread masks and names, the gate-hack file-list request, equipment
arguments, party addition, sleep request and final thread parameters. Relative
source-line spacing still differs; native sections remain unchanged. Type-entry
and full-definition subsequences each gain one entry, while each exact-index
count decreases by one. Variable-owned type-order metrics remain unchanged.
`ccThLoadOverlay` and `ccThExecuteStream` use two-line single-statement
final wait loops. All 19 retail row addresses match across the two functions,
preserving overlay retries and results, gate-hack versus normal stream requests,
and thread completion parameters. Relative source-line spacing still differs;
native sections and type-order metrics remain unchanged.
`ccLoadStreamOnMemReadTh` and `ccLoadStreamOnMemGzipTh` use two-line
single-statement final wait loops. All 43 retail row addresses match across
the two functions, preserving ring-buffer selection and block accounting, CD
reads and stop, decode dispatch and completion flags. Relative source-line
spacing still differs; native sections remain unchanged. One more type entry
and full definition retain their original indices; subsequences and
variable-owned type-order metrics remain unchanged.
`FileReadTh` uses a two-line single-statement loop while waiting for a read
request. All 23 retail row addresses match, preserving thread flags, parameter
reads, block-size validation, clipped CD reads and request completion. Relative
source-line spacing still differs; native sections and type-order metrics remain
unchanged.
`Func_str9001` uses a two-line single-statement final wait loop. All 14
retail row addresses match, preserving effect-controller allocation and setup,
event processing, frame updates, cleanup and thread-deletion order. Relative
source-line spacing still differs; native sections and type-order metrics remain
unchanged.
`Func_str9000` uses the same two-line final wait loop as `Func_str9001`.
All 54 retail row addresses match, preserving frame setup and reset, fog,
effect-controller and skill-name setup, event dispatch, frame updates, cleanup
and thread-deletion order. Relative source-line spacing still differs; only
line-table sections change. Its typed m2c analysis uses retail's nine-entry
`lit3383` jump table for the event-code remainder switch.
`ccEffectElementManager::ccEffectElementManager` uses a two-line
single-statement loop to clear its 1,024 effect pointers, preserving the index's
loop scope. All four retail row addresses, columns and relative source lines
match; native sections remain unchanged. One fewer type entry retains its
original index; type subsequences, full-definition indices and variable-owned
type-order metrics remain unchanged.
`Acces_control::ccThWallLoad` uses a two-line single-statement final wait
loop. All seven retail row addresses match, preserving the thread name,
file-list request and completion flag. Relative source-line spacing still
differs; native sections and type-order metrics remain unchanged.
`Web_control::LoadHtml` uses the same two-line final wait loop as the wall
loader. All seven retail row addresses match, preserving the page-load thread
name, file-list request and completion flag. Relative source-line spacing still
differs; only line-table sections change.
`BgmRead` uses a two-line single-statement final wait loop. All seven retail
row addresses match, preserving the BGM-load thread name, wave-data and old-bank
arguments, and completion parameter. Relative source-line spacing still differs;
native sections and type-order metrics remain unchanged.
`ccPlayer::ResultOfConditions` uses two-line single-statement branches for
its inactive flag. All five retail row addresses match, preserving sleep,
paralysis, hold and both death-state checks, plus the bitfield stores. Relative
source-line spacing still differs; only line-table sections change.
`ccStream_PlaySceneThread` uses a two-line single-statement final wait loop.
All ten retail row addresses match, including the reordered rows around the
scene call. Stream, callback and flag arguments, the stream-derived thread name
and thread-deletion order remain intact. Relative source-line spacing still
differs; only line-table sections change.
`ccLightGrp::AddGrp` advances its previous and current pointers together in
the `for` increment. All eight retail row addresses match, preserving the
membership guard, insertion after equal-priority lights and `AddNext` arguments.
Relative source-line spacing still differs; native sections remain unchanged.
The type-entry subsequence stays fixed, but exact entry indices decrease by
two, full-definition subsequence by two and exact definition indices by three.
The variable-owned type subsequence decreases by one while its exact-index
count increases by one; type definitions and reference graphs remain equivalent.
`ccFallElement::~ccFallElement` uses a two-line single-statement element-delete
loop, preserving the index's loop scope. All six retail row addresses match,
retaining virtual element deletes, the array delete and base cleanup. Relative
source-line spacing still differs; native sections remain unchanged. Type-entry
and full-definition subsequences decrease by three and one respectively, while
each exact-index count increases by two. Variable-owned type-order metrics,
type definitions and reference graphs remain unchanged.
`ccThToppageCtrl::_SetCommand` uses two-line single-statement branches for
the unread-message animation choice. All 11 retail row addresses match,
preserving command storage, the login/BBS/quit switch and unknown-command
behavior. Relative source-line spacing still differs; only line-table sections
change.
`ccThToppageCtrl::_Enter` uses the same two-line single-statement layout
for the sounds at frames 1 and 60. All thirteen retail row addresses match,
preserving animation advancement, sound priority and the completion/cancel
transition. Relative source-line spacing still differs; only line-table
sections change.
`ccThToppage` ends with a one-line `for (;;) tsm->Breath(1);` wait loop:
retail's last row at +0xbc covers the loop's `nop`, the call and the back
branch. All twelve retail row addresses match, preserving the task name,
layer selection, controller creation, delete hook, clear colour and the
breath-then-main loop. Relative source-line spacing still differs; only
line-table sections change.
`ccThToppageCtrl::_ChangeMode` writes the unread-message test as a brace-less
`if`/`else` (no row at the branch at +0xa8) and loads the command into `cmnd`
before testing it: retail starts a row at the load at +0xc8 and another at the
compare at +0xcc. All nineteen retail row addresses match, preserving the
mode and counter resets, the volume-indexed neutral animation, the BBS check,
the fade-out skipped for the BBS command and the exit flash. Relative
source-line spacing still differs; only line-table sections change.
`ccThToppageCtrl::Main` keeps the camera load and `SetActiveView` on one line:
retail's row at +0x10 covers both, with no row at the inline's argument load at
+0x14. All twelve retail row addresses match, preserving the active view and
the mode switch. Relative source-line spacing still differs; only line-table
sections change.
`ccThToppageCtrl::_Normal` keeps each selection wrap and each confirmation
sound on its guard's line (single rows at +0x94, +0xa8, +0x184 and +0x1a0) and
tests the pad before the two event checks, which share a row at +0x14c. All
twenty-eight retail row addresses match, preserving the repeat-key selection,
wraparound, command update, event gating, sounds, mode change and reset
suppression for login and quit. Relative source-line spacing still differs;
only line-table sections change.
GCMN's `ccThControllerMenu` uses the same two-line final wait loop as the
other menu workers. All seven retail row addresses match, preserving the thread
mask and name, controller file-list request and completion parameter. Relative
source-line spacing still differs; only line-table sections change. Its reference
symbol has the `_53D500` suffix to distinguish the main-image namesake.
`ccThunderFallElement::~ccThunderFallElement` and
`ccConvergenceElement::~ccConvergenceElement` use the same two-line element-delete
loops as `ccFallElement`. All 12 retail row addresses match across the two,
preserving loop scope, virtual element deletes, array deletes and base cleanup.
Relative source-line spacing still differs; native sections remain unchanged.
Type-entry and full-definition subsequences and exact-index counts each gain
one entry; variable-owned type-order metrics remain unchanged.
`ccBltGrpChunk::DelChunk(ccTexChunk*)` advances its previous and current
nodes together in the `for` increment, as in `ccLightGrp::AddGrp`. All 14 retail
row addresses match, preserving unlinking, node deletion, early exit and empty
group cleanup. Relative source-line spacing still differs; native sections
remain unchanged. Type-entry and full-definition subsequences each decrease
by four, and exact type-entry indices decrease by one. The variable-owned
type subsequence decreases by one while its exact-index count increases by
four; exact definition indices, type definitions and reference graphs remain
unchanged.
The palette overload, `ccBltGrpChunk::DelChunk(ccClutChunk*)`, uses the same
paired traversal increment. All 14 retail row addresses match with native
sections unchanged. Relative source-line spacing still differs. Type-entry
and full-definition subsequences increase by two and seven respectively;
exact variable-owned type indices decrease by two. Other type-order metrics,
type definitions and reference graphs remain unchanged.
`ccCoord::_GetTransparency` advances to the parent in its `do`/`while`
condition. All 31 retail row addresses match, preserving the parent-flag
early exit, scratchpad allocation and release, and transparency propagation.
Relative source-line spacing still differs; native sections remain unchanged.
Exact type-entry indices decrease by one; other type-order metrics, type
definitions and reference graphs remain unchanged.
`ccAnm::_AnimateFrame` keeps the missing-animation guard and zero return on
one line. All 20 retail row addresses match, preserving note cleanup, rewind
state reset, controller traversal and callback save/restore. Relative source-line
spacing still differs; only line-table sections change.
`ROOMLIGHT::~ROOMLIGHT` keeps the light-presence guard and group-removal
call on one line. All eight retail row addresses match, preserving effect
deletion order, guarded group removal and virtual light deletion. Relative
source-line spacing still differs; native sections remain unchanged. Exact
type-entry and definition indices each gain one; other type-order metrics,
type definitions and reference graphs remain unchanged.
`ccBossAfterImageManager::ccBossAfterImageManager` uses a two-line
single-statement manager-assignment loop. All eight retail row addresses match,
preserving array construction, field initialization and all 256 manager stores.
Relative source-line spacing still differs; native sections and type-order
metrics remain unchanged.
`ccSpcMessagePresentOtherFellow` uses an unbraced loop around its single
fellow-filtering `if`. All 12 retail row addresses match, preserving party
validation, member exclusions, message-ID lookup and all eight send arguments.
Relative source-line spacing still differs; only line-table sections change.
`Data_Control::CurRepeat` keeps the confirm/cancel repeat exclusion and
zero return on one line. All 17 retail row addresses match, preserving push
and release handling, configurable button masks and repeat timer updates.
Relative source-line spacing still differs; only line-table sections change.
`ccStream::Decode_Bbox` initializes both vertex homogeneous components with
a chained assignment, retaining the vertex-1 then vertex-0 store order. All
40 retail row addresses match; native sections remain unchanged. Relative
source-line spacing still differs. Type-entry subsequence and exact indices
decrease by one and two; full-definition subsequence and exact indices decrease
by two and one. Variable-owned type-order metrics, type definitions and reference
graphs remain unchanged.
`ccThStaffRollCtrl::BuildPage` uses two-line single-statement branches for
the special line indices. All 27 retail row addresses match, preserving the
`-1` to 9 and `-2` to 18 mappings, line initialization, linking and building.
Relative source-line spacing still differs; only line-table sections change.
`ccThStaffRoll` sets the thread's delete callback and manager pointer on one
line (+0x90, then +0xa0) and ends with a one-line `for (;;)` wait (+0xf4).
`ccThStaffRollLine::Build` writes the empty-list return as a one-line guard
(+0x3c) and its column mapping as a brace-less `else if` chain: retail has rows
at each assignment (+0xac, +0xdc, +0xf8) and at each later test (+0xd0, +0xf0,
+0x108), with no closing-brace rows. It pairs the pixel-column store with its
link write (+0x160). `ccThStaffRollCtrl::_End` writes its two axis clamps and
the background-fade clamp as one-line guards (+0xc8, +0xe8, +0x16c).
`ccThStaffRollCtrl::_Random` copies the frame size, centre and scale in pairs
(+0x30, +0x38, +0x40), clamps both scales with one-line guards (+0x64, +0x84),
and joins the fade-in stop branch to the preceding brace: retail's row at
+0x274 covers the brace and the `else if` test. `SetRandomStr` fills the 44
random characters and its caller writes the terminator, which retail gives its
own row at +0x194 after the inlined loop. All 16, 33, 41 and 56 retail row
addresses match. Relative source-line spacing still differs; only line-table
sections change.
`ccBossEffManager::ccBossEffManager` uses the same two-line table-clearing
loop as `ccEffectManager`. All nine retail row addresses match, preserving
blur construction, initialization of all 1,024 effect slots, cinema allocation
and `Init`. Relative source-line spacing still differs; native sections and
type-order metrics remain unchanged.
`ccBossEffManager::Init` uses the same two-line clearing loop as its
constructor. All seven retail row addresses match, preserving release,
the initialized flag and all 1,024 table entries. Relative source-line spacing
still differs; only line-table sections change.
`ccBossEffThunder2::Shock` uses a two-line single-statement radiate loop,
preserving its local index scope separately from the particle loop's index.
All 21 retail row addresses match, retaining four radiate calls, five particle
spawns and their arguments. Relative source-line spacing still differs; native
sections and type-order metrics remain unchanged.
`ccSummonsSystemElement::Main` uses two-line single-statement final branches
for summon dispatch and deletion. All 22 retail row addresses match, preserving
the fade state machine, frame threshold, virtual summon call and circle check.
Relative source-line spacing still differs; only line-table sections change.
`ccMenuCtrl::ItemStatusMenuDisp` combines member lookup with its null guard,
as another menu member traversal does. All 20 retail row addresses match;
native bytes, relocations and symbol attributes remain unchanged. The compiler
renumbers 128 private objects in the raw string table; full data verification
retains the same counts and matches. Relative source-line spacing still differs.
Exact type-entry and definition indices each decrease by four; other type-order
metrics, type definitions and reference graphs remain unchanged.
`ccParticleAttributeCritical` assigns the character attribute in the switch
expression, retaining its local and all color cases. All 29 retail row addresses
match, preserving particle setup and conditional camera shake. Native sections
remain unchanged; relative source-line spacing still differs. Type-entry and
full-definition subsequences each decrease by two; other type-order metrics,
type definitions and reference graphs remain unchanged.
`ccBossAfterImageEx::Init` uses a two-line single-statement first-frame
branch. All 23 retail row addresses match, preserving animation seeking and
fallback, blend selection, entry copying and transform setup. Relative source-line
spacing still differs; native sections and type-order metrics remain unchanged.
`ccBoss03Leaf::OnThinkDrop` uses two-line single-statement branches for
the parity-selected leaf animation. All 14 retail row addresses match,
preserving countdown setup, drop positioning, dust and sound, marker state and
command entry. Relative source-line spacing still differs; only line-table
sections change.
`ccBoss06::OnThinkTransfer` uses a two-line single-statement blur-disable
branch. All 37 retail row addresses match, preserving fade transitions, the
command-entry fallback, blur callback restoration and facing update. Relative
source-line spacing still differs; only line-table sections change.
`ccBoss06::ExecPatternIndex` writes the stop-time and target-selection branches as
two-line single-statement `if`/`else` bodies, as `ccBoss07::ExecPatternIndex` does, so
the jumps over each `else` share the preceding statement's row (none at +0x184 or
+0x584), and keeps the case-1 action calls on the `if` and `else` lines (one row at
+0x240, none at +0x264 or +0x28c). All 70 retail row addresses match.
`ccBoss06::OnThinkLightBall` sets both far fade distances of its light on one line (no
row at +0x200) and keeps its three angle wraps on their guard lines (none at +0x4d0,
+0x674 or +0x6a8). All 114 retail row addresses match.
`ccBoss03::OnThinkWave` uses two-line single-statement branches for its
initial and frame-30 sound calls, as in the matched boss-four wave routines.
All 26 retail row addresses match, preserving animation setup, frame-25 damage,
draw-layer changes and the speed-down pragma. Relative source-line spacing
still differs; native sections and type-order metrics remain unchanged.
`ccBoss03::OnThinkFall` uses a two-line single-statement leaf-reset loop.
All 27 retail row addresses match, preserving the twelve-leaf count check,
drop-flag clearing, camera change, player unlock and next-action selection.
Relative source-line spacing still differs; native sections and type-order
metrics remain unchanged.
`ccBoss03::OnThinkDestroyLeaf` tests the frame and the first-call count in nested `if`s
(rows at +0x24 and +0x34) and writes its leaf-spawn loop as a two-line single-statement
`for`, so the loop step has no row of its own (none at +0x108). All 10 retail row
addresses match.
`ccBoss03::OnThinkStop` keeps the stop-time decrement on its guard line inside the
countdown test (row at +0x30, none at +0x44) and writes the epitaph action choice as a
two-line single-statement `if`/`else` (no row at +0xc4). All 12 retail row addresses
match.
`ccBoss03Leaf::DeadEffect` sets the summon-ring parameters on one line; retail has no
rows at the second and third stores (+0xa8 and +0xb0). All 15 retail row addresses
match.
`ccBoss03::OnThinkDie` tests the dead effect and its enabled flag in nested `if`s (rows at
+0xb8 and +0xcc) and keeps the exit call on its fade guard line (no row at +0x128). All 19
retail row addresses match.
`ccBoss03::SetupLeafObjPtr` declares its three search results with comma declarators,
since retail constructs them under one row (none at +0x30 or +0x44), and writes both
clearing loops as two-line single-statement `for`s (no rows at +0xf8 or +0x1f4). All 28
retail row addresses match.
`ccBoss03::CalcCamera` keeps its four camera-angle wraps on their guard lines (no rows at
+0x94, +0xc8, +0x5f0 or +0x624) and cuddles the `else if` for the second laser phase
(none at +0x3a0). All 88 retail row addresses match.
`ccBoss03::SetupLaserShock` keeps its action guard's return on the guard line (no row at
+0x6c) and writes the suffix-to-index tests as two-line single-statement `else if`
branches, so no jump has a row of its own (+0xe4 through +0x29c). The final `else` stays
braced, because retail starts a row at its closing brace, where the branches join
(+0x2ac). All 44 retail row addresses match.
`ccBoss03::OnThinkNeutral` writes the explode-all order loop as a two-line
single-statement `for` (no row at its step, +0x110) and the laser-or-drop choice as a
two-line single-statement `if`/`else` (no row at +0x490). All 56 retail row addresses
match.
`ccBoss03::OnThinkEscape` sets the new heading before copying it into the first action
angle, as retail's row at the copy (+0xac) shows, and writes both heading wraps and the
alternating heading as two-line single-statement branches (no rows at +0xf4, +0x184 or
+0x1d8). All 36 retail row addresses match.
`ccBoss03::OnThinkLeafDrop` keeps the post-incremented action count in `proccess` and the
leaf count's remainder in `ln` before testing them, because retail starts rows at both
stores and both tests (+0x84 and +0x90, +0x38c and +0x3a8). Every sixth leaf's action
change and the fifth leaf's target choice form a two-line single-statement `if` and an
`else if` (no row at +0x3d8), and the laser-or-drop choice is a two-line single-statement
`if`/`else` (none at +0x344). All 40 retail row addresses match.
`ccBoss03Leaf::ccBoss03Leaf` clears the blink scale lanes in one chained assignment and
the blink transparency in the next statement, as retail's row at +0x5a4 shows. It sets the
after-image start scales in one chain and the end scales on one line (row at +0x610, none
at +0x614 through +0x624). All 39 retail row addresses match.
`ccBoss03LeafExplode::Draw` keeps both alpha clamps' actions on their guard lines (no rows
at +0x70, +0x74, +0x94, +0x1d8, +0x1dc or +0x1fc) and returns `m_stExp.alpha ? 0 : 1`,
since retail has no rows at either result (+0x2d0 and +0x2dc). All 30 retail row
addresses match.
`ccBoss03Leaf::Order` plays an exploding leaf's two sound cues through the file-local
`PlayLeafBurstSound` inline (the name is ours), since retail has no row at the second cue
(+0x358). It sets the fade-out transparency and speed in place rather than through the
class's `SetFadeOut` member, because retail starts a row at the speed store (+0x458). All 43 retail row addresses match.
`ccBoss03Leaf::OnThinkCountDown` starts the boss's explosion through the file-local
`StartBossExplosion` inline (the name is ours), because retail gives the whole block one
row at its action test (+0x390, none from +0x3b8 through +0x470). The explode-alpha clamp
is a two-line single-statement `if`/`else if` (no row at +0x324). All 52 retail row
addresses match.
`LENSFLARE::Draw` combines the flag and camera-angle early-return guards,
preserving short-circuit evaluation. All 43 retail row addresses match; native
bytes, relocations and symbol attributes remain unchanged. The compiler renumbers
14 private objects; full data verification retains the same counts and matches.
Relative source-line spacing still differs. The two-line reduction shifts the
later `CLOUD` constructor/destructor absolute line numbers, reducing byte-exact
tables by two; their row addresses and relative spacing remain exact. Type-order
metrics, type definitions and reference graphs remain unchanged.
`ccMessage::SetMsg(ccEvMsgData*, char*)` stores the name in its null-guard
condition. All 45 retail row addresses match, preserving line-mode selection,
name and message copying, width checks and cursor reset. Relative source-line
spacing still differs; native sections and type-order metrics remain unchanged.
`BreakMirror::SetData` clears each `X`/`Z` pair with a chained assignment,
retaining the X-then-Z store order. All 34 retail row addresses match, preserving
random draws, rotation initialization, software-double velocity calculations and
the final flag. Relative source-line spacing still differs; native sections and
type-order metrics remain unchanged.
`ccEnergyGrowElement::ccEnergyGrowElement` keeps its optional CLUT lookup
with the guard on one line. All 34 retail row addresses match, preserving energy
allocation, parameter copies, palette selection and effect setup, including the
existing unset CLUT value outside the palette range. Relative source-line spacing
still differs; only line-table sections change.
`ccBossEffEnergyGrow::ccBossEffEnergyGrow` uses the same compact optional
CLUT guard as `ccEnergyGrowElement`. All 37 retail row addresses match,
preserving lifetime and parameter setup, palette selection, registration and
enabled state, including the labelled unset-CLUT bug. Relative source-line
spacing still differs; native sections and type-order metrics remain unchanged.
`ccLattice::MakePacket` keeps the explicit kick flag and its guard on one
line. All 49 retail row addresses match, preserving clipping checks, color and
alpha setup, both packet vertices and scratchpad release. The bound-assignment
FAKEMATCH remains labelled. Relative source-line spacing still differs; native
sections and type-order metrics remain unchanged.
`ccBoss06::Affect` keeps the protected-HP half-maximum clamp with its guard
on one line. All 33 retail row addresses match, preserving signed damage
arithmetic, defeat handling, stop-timer restoration and pattern changes.
Relative source-line spacing still differs; only line-table sections change.
`ccBoss03Leaf::Affect` uses the same compact half-maximum HP clamp as the
boss-six damage handler. All 25 retail row addresses match, preserving the
player-lock gate, signed damage arithmetic, defeat and hit reactions, and HP
storage. Relative source-line spacing still differs; only line-table sections
change.
`ccMenuCtrl::SkillDisp` uses an unbraced loop around its single valid-skill
`if`. All 35 retail row addresses match, preserving colors, alpha, eight-row
columns, the column limit and final text extraction. Native sections remain
unchanged; relative source-line spacing still differs. Type-entry and definition
subsequences each decrease by two while their exact-index counts each gain three;
variable-owned type-order metrics, type definitions and reference graphs remain
unchanged.
`ccThBook` uses the same two-line final wait loop as the matched menu and
stream workers. All 50 retail row addresses match, preserving fades, streaming,
cover palette selection, book interaction, sound and completion parameters.
Relative source-line spacing still differs; only line-table sections change.
`ccMerchan::sysopeAct` keeps the state-five success return with its guard
on one line. All 70 retail row addresses match, preserving animation and fade
state transitions, countdowns, transfer effects and menu signaling. Relative
source-line spacing still differs; only line-table sections change.
`ccRtownPC::eventMode` uses the same compact state-five success guard as
`ccMerchan::sysopeAct`. All 98 retail row addresses match, preserving event
states, movement, fade and countdown handling, hit and command registration,
and the final ground check. Relative source-line spacing still differs; native
sections and type-order metrics remain unchanged.
`ccMenuCtrl::SellMenuDisp` keeps the sale-proceeds cap with its guard on
one line. All 45 retail row addresses match, preserving item pricing, quantity
and currency rendering, and confirmation layout. Native sections remain unchanged;
relative source-line spacing still differs. Type-entry and definition subsequences
each gain one while exact-index counts each decrease by two; variable-owned
type-order metrics, type definitions and reference graphs remain unchanged.
`effPhysicalSkillHitShockWave` keeps the optional radiation call with its
guard on one line. All 80 retail row addresses match, preserving attribute smoke,
camera shake, sound, effect allocation and palette changes. Relative source-line
spacing still differs; only line-table sections change.
`WORLD_MAN::Quit` keeps the case-two world deletion with its null guard
on one line. All 108 retail row addresses match, preserving layer teardown,
town-specific deletion, event cleanup and dungeon retention. Relative source-line
spacing still differs; only line-table sections change.
`DUNGEON::EntryBreakObjectMain` keeps the optional gimmick-ID override
with its guard on one line. All 44 retail row addresses match, preserving
random default IDs, coordinate updates and object-entry parameters. Relative
source-line spacing still differs; only line-table sections change.
`ccSpcChar::ManualModeAI` keeps the final AI call with its null guard on
one line, like the matched `RequestChatCmd` beside it. All 13 retail row
addresses match, preserving party checks, revival state, hit enabling and
action transitions. Relative source-line spacing still differs; only
line-table sections change.
`ccSpcChar::TransferOut` keeps command deletion with its manual-mode
guard on one line. All 19 retail row addresses match, preserving condition
adjustment, transfer actions, hit disabling and the separate no-AI branch.
Relative source-line spacing still differs; only line-table sections change.
`ccBoss01::OnCrossAtk` uses the same two-line sound-cue branches as the
matched boss-three and boss-four wave handlers. All 18 retail row addresses
match, preserving frame timing, target validation, damage and affect calls,
pattern changes and direction adjustment. Relative source-line spacing still
differs; only line-table sections change.
`ccBoss01::OnThinkEpitaphNeutral` cuddles the `else if` tests of its stop-time chain,
because retail's row at the jump over the first `else` (+0x94) also covers the `-1` test
(none at +0x9c). It keeps the pattern-8 hold as an early return under nested `if`s, one
test each, since retail starts a row at each (+0x12c, +0x13c and +0x148). All 21 retail
row addresses match.
`ccBoss01::OnThinkEpitaphWave` and `ccBoss01::OnWaveAtk` write their frame sound cues as
two-line single-statement branches (no rows at the jumps, +0xa0 and +0xfc), and set the
quake vector's first two lanes in one statement and the third in the next, as retail's
rows at the `v[2]` store (+0x19c and +0x164) show. All 27 and 28 retail row addresses
match.
`ccBoss01::OnDataDrainAtk` tests the menu type and the post-drain delay in nested `if`s
(rows at +0x1a8 and +0x1c0) and keeps both cinema-mode calls on their guard lines (no
rows at +0x124 or +0x224). All 30 retail row addresses match.
`ccBoss01::OnThinkChase`, `OnThinkEscape`, `OnThinkReturn` and `OnThinkDash` remove and
restore their command targets through the file-local static `HideCommandTarget` and
`ShowCommandTarget` inlines (the names are ours), which also toggle the menu cursor.
Retail gives each command-target call and its cursor guard one row (for example +0x30
through +0x4c in `OnThinkReturn`). `OnThinkEscape` also writes its alternating heading
as an `if` with its action followed by an `else` with its action, and keeps both heading
wraps on their guard lines (no rows at +0xb4, +0x140 or +0x170). All 35, 24, 14 and 29
retail row addresses match.
`ccBoss01::ExecPatternIndex` tests the stop time and the party check in nested `if`s
(rows at +0xf0 and +0xfc), and writes both epitaph action choices and the skill target
choice as two-line single-statement `if`/`else` branches (no rows at the jumps, +0x178 and
+0x1fc; rows at each target store, +0x468 and +0x474). All 52 retail row addresses match.
`ccBoss01::OnMagicAtk` removes and restores its command target through
`HideCommandTarget` and `ShowCommandTarget` (no rows at the cursor guards, +0x198, +0x1a4,
+0x684 and +0x690), keeps both cinema-mode calls on their guard lines (none at +0x1f4 or
+0x74c) and sets the ice direction's yaw and `w` on one line (none at +0x258). All 97
retail row addresses match.
`ccBoss01::OnThinkRandDrive` clears its drive state through the file-local
`ClearRandDrive` inline (the name is ours), because retail gives the seven clears one row
(none from +0xbc through +0xfc). It keeps the three heading wraps and the camera unlock on
their guard lines (no rows at +0x274, +0x2a8, +0x354 or +0x584). All 69 retail row
addresses match.
`ccTornadeElement::ccTornadeElement` keeps its angle wrap with its guard
on one line, like the matched effect rotation helpers. All 19 retail row
addresses match, preserving three offsets at 120-degree intervals, their
radius and the cleared fourth offset. Relative source-line spacing still
differs; native sections and type-order metrics remain unchanged.
`ccFallElement::ccFallElement` uses the same short angle-wrap layout
inside its level-two spiral loop. All 111 retail row addresses match,
preserving the attribute-specific allocations, scoped locals, element
intervals and higher-level trajectories. Relative source-line spacing still
differs; native sections remain unchanged.
`ccBoss02::SkillAttack` keeps the particle-generator distance-flag write
with its null guard on one line. All 59 retail row addresses match, preserving
skill timing, camera setup, pattern selection and particle and sound calls.
Relative source-line spacing still differs; only line-table sections change.
`ccBossKyvia04::HellE_Atk` keeps the state-five core transition with its
fight-mode guard on one line. All 46 retail row addresses match, preserving
the two effect-data scopes, target selection, player locking and fade handling.
Relative source-line spacing still differs; only line-table sections change.
`ccEnemyG::ccEnemyG` keeps the optional gold-mode initialization call with
its guard on one line. All 78 retail row addresses match, preserving enemy-ID
classification, material changes, weapon and dust controllers, skill weights
and deletion callback. Relative source-line spacing still differs; native
sections and type-order metrics remain unchanged.
`ccSndStreamBGM` keeps the optional second-sequence stop with its guard on
one line. All 23 retail row addresses match, preserving sequence-state checks,
port volume changes, fades and stream-table advancement. Relative source-line
spacing still differs; only line-table sections change.
`DUNGEON::RoomSelect` keeps its empty-search-result return with the guard
on one line, like the matched `GetNearDoorPosition` beside it. All 50 retail
row addresses match, preserving special-room entry, fallback object searches,
coordinate transforms and search-result cleanup. Relative source-line spacing
still differs; only line-table sections change.
`ccStream::DecodeF_Shadow` keeps the default-shadow fallback with its null
guard on one line. All 30 retail row addresses match, preserving substitution
lookup, degree-to-radian conversion, direction transformation and alpha storage.
Relative source-line spacing still differs; native sections remain unchanged.
Type-entry and definition exact-index counts each decrease by one; their
subsequence counts, variable-owned type ordering and reference graphs stay fixed.
`sceVu0InversMatrix2` keeps pivot-row selection with its magnitude guard
on one line. All 63 retail row addresses match, preserving matrix indexing,
floating-point comparisons, row swaps, normalization and elimination. Relative
source-line spacing still differs; native sections remain unchanged. Type-entry
and definition subsequences decrease by two and three, while their exact-index
counts each gain two. Variable-owned type subsequences lose one and exact-index
matches gain one; type definitions and reference graphs remain unchanged.
`ccAI::ChatMessageWalkingTalk` increments its attempt counter inside the
escape condition. All 17 retail row addresses match, preserving five random
draws at most, the fallback party member, message selection and all five recorded
locals. Relative source-line spacing still differs; only line-table sections
change.
`checkHitResultAttlibute` initializes its bounded hit count with the same
conditional expression as matched `setNearest`. All 13 retail row addresses
match, preserving distance selection, attribute masks and the five recorded
locals. Relative source-line spacing still differs; native sections and
type-order metrics remain unchanged.
`ccModelHitCheckQ` uses the same direct bounded-count expression after
grouping hit results. All 21 retail row addresses match, preserving nearest-hit
selection, planar offset correction, scratchpad lifetime and recorded locals.
Relative source-line spacing still differs; only line-table sections change.
`ccModelHitCheckQZ` uses the same count expression as its matched planar
sibling. All 21 retail row addresses match, preserving full-vector offset
correction, grouping, nearest-hit selection and scratchpad lifetime. Relative
source-line spacing still differs; only line-table sections change.
`ccShadowPacket::~ccShadowPacket` advances both list iterators in the
`for` increment, like the matched texture and palette deletion routines.
All 11 retail row addresses match, preserving head and interior unlinking,
layer teardown and both recorded locals. Relative source-line spacing still
differs; only line-table sections change.
`ccUprollStr::Ctrl` decrements its line pointer inside the wrap condition.
All 39 retail row addresses match, preserving circular traversal, scroll
increments, alpha timing and distance fading. Relative source-line spacing
still differs; only line-table sections change.
`ccUprollStr::AddStr` copies the string with a `for` loop whose increments sit
in its header: retail's row at +0xbc covers both increments and the loop test,
with no row of its own for the test at +0xc4. The font's two size fields load
on one line (one row at +0x110). All 29 retail row addresses match, preserving
the circular line advance, the 15-character limit, the scaled centring and the
previous line's spacing. Relative source-line spacing still differs; only
line-table sections change.
`ccUprollStr::Draw` decrements its line pointer inside the wrap condition, as
`Ctrl` does, and stores the font's `sy` in `sy` before `SetPos`: retail starts
a row at that load at +0x130 and another at the line offset at +0x138. All 22
retail row addresses match, preserving the per-line type, scale, colour,
position, alpha and packet calls. Relative source-line spacing still differs;
only line-table sections change.
`ccDamUprStr::CtrlAll` places party members' meters with `uproll.SetPos` (one
row at +0x104 for both coordinates), projects other targets with
`ccCalcTagPos`, which `gamectrl.cpp` defines before including this file (one
row at +0x1f4 over the whole projection), and cuddles both clamps' `} else if`
(no rows at +0x2e8 and +0x320). All 46 retail row addresses match, preserving
list traversal, target checks, the camera-dependent meter placement, the
clamps and per-entry `Ctrl`. Relative source-line spacing still differs; only
line-table sections change.
`ccStream::CompleteChunkAdrs` loads its chunk pointer inside the external
chunk sentinel guard. All 17 retail row addresses match, preserving index
traversal, material and bone-link resolution and all recorded locals. Relative
source-line spacing still differs; native sections and type-order metrics
remain unchanged.
`ccDarkSummonsElement::ccDarkSummonsElement` keeps each light-ball pause
assignment with its generator guard on one line. All 52 retail row addresses
match, preserving level-specific arrays, scaling, timing, ring generation and
random calls. Relative source-line spacing still differs; only line-table
sections change.
`sqStatusGet` joins its first `else if` to the preceding closing brace.
All 13 retail row addresses match, preserving the repeated-state store,
sequence-port tests and status transitions. Relative source-line spacing still
differs; only line-table sections change.
`ROOTTOWN04::ROOTTOWN04` uses two-line single-statement branches for its
crisis-dependent stream selection. All 99 retail row addresses match,
preserving both lookups, fog and lighting, models, map layers and cloud effects.
Relative source-line spacing still differs; native sections and type-order
metrics remain unchanged.
`ROOTTOWN05::ROOTTOWN05` uses the same stream-selection branch layout as
town four, retaining both crisis branches and their identical stream names.
All 82 retail row addresses match, preserving fog, lighting, models, map layers
and effects. Relative source-line spacing still differs; native sections and
type-order metrics remain unchanged.
`ROOTTOWN04::~ROOTTOWN04` deletes its five backgrounds and the lens flare on
separate lines, then its 25 clouds in a one-line loop. Retail rows at the loop
(+0x90) and none at the cloud delete (+0x9c) or the increment (+0xb4); all ten
retail row addresses match. Only line-table sections change.
`ROOTTOWN05::~ROOTTOWN05` deletes its four backgrounds on separate lines and
its six lens flares in a one-line loop: retail rows at the loop (+0x70) and
none at +0x7c or +0x90. All eight retail row addresses match; only line-table
sections change.
`ccCharHit::~ccCharHit` keeps hit disabling with its active-hit guard on
one line. All four retail row addresses match, preserving conditional list
removal and destructor deletion handling. Relative source-line spacing still
differs; native sections and type-order metrics remain unchanged.
`ccModelHit::~ccModelHit` uses the same guarded-disable layout as its
matched character-hit sibling. All four retail row addresses match, preserving
model-hit deregistration and destructor deletion handling. Relative source-line
spacing still differs; native sections and type-order metrics remain unchanged.
`ccMask::~ccMask` keeps secondary-sprite deletion with its null guard on
one line. All four retail row addresses, columns and relative source lines
match, preserving both native null checks and conditional deallocation.
Native sections and type-order metrics remain unchanged.
`ccLayerChunkTbl::~ccLayerChunkTbl` keeps both default-chunk deletions
with their null guards on one line. All five retail row addresses match,
preserving layer and shadow ownership and conditional deallocation. Relative
source-line spacing still differs; native sections remain unchanged. Type-entry
and definition subsequences each gain one; exact-index counts, variable-owned
type ordering and reference graphs stay fixed.
`ccGame::CheckSceneReplace` keeps its area, town and field success returns
with their guards on one line. All seven retail row addresses match,
preserving check order and the final dungeon result. Relative source-line
spacing still differs; only line-table sections change.
`FIELD::CheckArea` uses an unbraced inner loop and keeps its nonzero-cell
return with the guard on one line. All six retail row addresses, columns and
relative source lines match, preserving grid traversal, signed cell values
and the empty-area result. Only line-table sections change.
`FIELD::CheckMount` uses the same loop and return layout as matched
`CheckArea`. All six retail row addresses, columns and relative source lines
match, preserving traversal order, signed mount values and the empty-area
result. Only line-table sections change.
`Acces_control::DrawBack` keeps both optional sprite-packet calls with
their null guards on one line. All five retail row addresses match,
preserving packet order and null handling. Relative source-line spacing
still differs; native sections and type-order metrics remain unchanged.
`Audio_control::DrawBack` uses the same guarded packet-call layout as
its matched access-menu sibling. All five retail row addresses match,
preserving packet order and null handling. Relative source-line spacing
still differs; native sections and type-order metrics remain unchanged.
`ccModel::~ccModel` keeps the final material-array deletion with its
null guard on one line. All 12 retail row addresses match, preserving ownership
flags, object and bounding-box cleanup, hit removal and array destruction.
Relative source-line spacing still differs; native sections and type-order
metrics remain unchanged.
`DataLoad_Control::Main_Control` keeps cancellation and load-completion
returns with their guards on one line. All 16 retail row addresses match,
preserving main dispatch, slot selection, list rendering and load calls.
Relative source-line spacing still differs; native sections and type-order
metrics remain unchanged.
`NextDataLoad_Control::Main_Control` uses the same guarded-return layout
as its matched load-control sibling. All 16 retail row addresses match,
preserving dispatch, slot selection, list rendering and load results. Relative
source-line spacing still differs; native sections and type-order metrics
remain unchanged.
`Acces_control::WallList` keeps optional list movement and the change-start
assignment with their guards on one line. All 20 retail row addresses match,
preserving input tests, reset gating and change-state progression. Relative
source-line spacing still differs; native sections remain unchanged. Type-entry
and definition subsequences each lose one; exact-index counts, variable-owned
type ordering and reference graphs stay fixed.
`Acces_control::DelData` writes each delete and its pointer reset in a one-line
guard. Retail has one row per member, at +0x10, +0x30, +0x4c and +0x68, then the
closing brace at +0x84. All seven retail row addresses match. Relative
source-line spacing still differs; only line-table sections change.
`Acces_control::PhantomDrawBack` sets the phantom index before a `for` with an
empty initializer. Retail's row at +0x18 is the index store alone, and the
branch to the loop test has its own row at +0x1c; the increment and test share
the closing-brace row at +0x60. All eight retail row addresses match. Relative
source-line spacing still differs; only line-table sections change.
`Acces_control::SetLength` converts the wall count into `moveY` before dividing
the remaining count by it, matching retail's rows at +0x10 and +0x24 and
retail's DWARF record of `moveY` in `$f1`, the divisor's register. It assigns `h`
and `Len` on one line (+0x3c, then +0x44) and keeps the length clamp with its
guard (+0x44, then +0x58). All twenty-one retail row addresses match, and
function attributes are unchanged. Relative source-line spacing still differs;
only line-table sections change.
`Acces_control::~Acces_control` writes each delete and pointer reset in a
one-line guard, as `DelData` does: retail has one row per member from +0x20 to
+0x98, then the closing brace at +0x100. `Acces_control::AddWallList` zeroes
both counters on one line (+0x1c) and pairs each `push_back` with its
`WallNumber` update, as `Web_control` does for its HTML list (+0xd0, +0x118,
+0x164 and +0x1b0). `Acces_control::ListMove` uses the same one-line cancel
reset, clamp guard and nested scroll tests as `Web_control::MoveCur` (rows at
+0x14, +0x12c, +0x238/+0x250 and +0x26c/+0x284). All eight, seventeen and
twenty-six retail row addresses match. Relative source-line spacing still
differs; only line-table sections change.
`ccAnm::HitEnable()` keeps the direct hit-enable calls with compact
guards, combining the object-model and model-hit null checks. All 12 retail
row addresses match, preserving index traversal and zero-type hit enabling.
Relative source-line spacing still differs; only line-table sections change.
`ccAnm::HitDisable` uses the same compact direct-call guards and combined
object-model/model-hit null check as matched `HitEnable()`. All 12 retail row
addresses match, preserving traversal and hit removal. Relative source-line
spacing still differs; native sections remain unchanged. The type-entry
subsequence gains one; other type-order metrics and reference graphs stay fixed.
`SaveData_control::DrawBack` keeps the optional background draws in modes
zero, two and one with their null guards on one line. All 23 retail row
addresses match, preserving dispatch and cursor/background call order. Relative
source-line spacing still differs; native sections remain unchanged. Type-entry
and definition exact-index counts each lose two; their subsequence counts,
variable-owned type ordering and reference graphs stay fixed.
`ccBoss04::OnThinkDmg` uses two-line single-statement branches for its
epitaph-dependent action change. All seven retail row addresses match,
preserving virtual dispatch, action arguments, speed reduction and the
compiler-state pragma. Relative source-line spacing still differs; only
line-table sections change.
`ccBoss04::OnMagicCamera(ccChar*)` uses two-line single-statement branches
for choosing the target vector. All 17 retail row addresses match, preserving
the null-target fallback, target validation, vector copies, camera calls and
prediction-state initialization. Relative source-line spacing still differs;
only line-table sections change.
`ccBoss04::OnThunderStorm` uses a two-line single-statement opening branch
for the magic-square effect. All 29 retail row addresses match, preserving
the post-increment test, thunder effect, virtual draw calls, flash pragma and
camera setup. Relative source-line spacing still differs; only line-table
sections change.
`ccBoss04::OnThinkWave` uses two-line single-statement branches for its
frame-25 and frame-42 sound cues. All 31 retail row addresses match, preserving
animation setup and timing, wave damage, camera shake, rendering and pattern
transition. Relative source-line spacing still differs; native sections and
type-order metrics remain unchanged.
`ccBoss04::OnThinkEpitaphWave` uses the same sound-cue branch layout, keeping
its frame-25/frame-35 cues and frame-40/frame-55 effect and damage timing.
All 31 retail row addresses match, preserving animation, camera shake, rendering
and pattern transition. Relative source-line spacing still differs; only
line-table sections change.
`ccBoss04::OnGroundQuake` sets both shake-vector components through
`v[0] = v[1] = 35.0f`, retaining the component-one then component-zero store
order. All 28 retail row addresses match, preserving vector initialization,
camera setup and shake, effect completion and damage dispatch. Relative
source-line spacing still differs; only line-table sections change.
`ccBoss04::Affect` returns early when the affect is not type 21 and the action is
forbidden or the player is locked, one guard per test, because retail starts a row at each
(+0x14, +0x24 and +0x34). It sets `HP` and `maxHP` in separate statements (rows at +0x7c
and +0x84) and nests the pattern-mode and PP tests of the super-pattern switch (rows at
+0x90 and +0xa8). All 14 retail row addresses match.
`ccBoss04::OnMeteoSworm` reads each camera vector and raises it on one line, and
`ccBoss04::OnThinkSkill` clears the camera direction and sets its yaw on one line; retail
has no rows at the raises (+0x124 and +0x14c) or the yaw store (+0xfc). All 28 and 41
retail row addresses match.
`ccBoss04::OnThinkBackDash` keeps each heading wrap and both alternating headings on
their guard lines, because retail has no rows at those actions or the jumps over their
`else`s (+0xc8 through +0xf8 and +0x180 through +0x22c). All 30 retail row addresses
match.
`ccBoss04::ExecPatternIndex` writes the skill-target choice and the epitaph action choice
as two-line single-statement `if`/`else` branches (no rows at the jumps, +0x418 and
+0x4b4). All 66 retail row addresses match.
`ccBoss05::OnThinkDmg` uses the same branch structure as boss four. All
seven retail row addresses match, preserving the epitaph-dependent action
arguments, virtual calls, speed reduction and compiler-state pragma. Relative
source-line spacing still differs; only line-table sections change.
`ccBoss::ChangeNextPattern` uses two-line single-statement branches for
its epitaph-dependent action change. All 13 retail row addresses match,
preserving pattern-terminator handling, movement reset and virtual pattern-index
advancement. Relative source-line spacing still differs; only line-table
sections change.
`ccBoss03Leaf::Init` uses two-line single-statement branches for odd/even
slave animation selection. All 19 retail row addresses match, preserving
animation names, transform setup, HP restoration and state initialization.
Relative source-line spacing still differs; native sections remain unchanged.
`ccBoss08Root::ccBoss08Root` uses two-line single-statement branches for
its random animation-table choice. All 14 retail row addresses match,
preserving base parameters, allocation and virtual state initialization order.
Relative source-line spacing still differs; only line-table sections change.
`ccBoss05::OnThinkWander` uses an unbraced two-line branch for stopping
movement while retaining the steering block. All 17 retail row addresses match,
preserving area validation, stop/hold checks, direction updates and action-counter
transition. Relative source-line spacing still differs; only line-table sections
change.
`ccThBBSCtrl::CheckNewMessage` uses an unbraced two-line guard for the
unread-message return. All ten retail row addresses match, preserving the
normal/parody thread-table selection and nested thread/message scan. Relative
source-line spacing still differs; only line-table sections change.
`ccBBSThreadObj::ccBBSThreadObj` uses a two-line single-statement loop to
clear all 128 message pointers. All four retail row addresses, columns and
relative source lines match; native sections and type-order metrics remain
unchanged.
`ccBBSThreadObj::CreateViewTbl` uses the same clear-loop layout and keeps
the state-seven normalization with its short guard. All 16 retail row addresses
match, preserving saved-flag filtering, allocation and initialization order,
logical message indices and visible-count updates. Relative source-line spacing
still differs; native sections and type-order metrics remain unchanged.
`ccThBBSCtrl::InitThreadPage` uses a two-line single-statement loop for its
thread read-status assignments. All ten retail row addresses match, preserving
the writing-page branch, state reset and `BbsCheck` call order. Relative
source-line spacing still differs; native sections and type-order metrics remain
unchanged.
`ccBBSThreadObj::BbsCheck` uses the same two-line return guard in its visible
message scan. All eight retail row addresses match, preserving the saved-flag
lookup, logical message indices and return values. Relative source-line spacing
still differs; native sections and type-order metrics remain unchanged.
`ccBBSMsgObj::GetLineText` advances the delimiter pointer and records the next
line start with `start = ++tmp`. All 12 retail row addresses match, preserving
the NUL-delimited scan, line counter and returned pointer. Relative source-line
spacing still differs; native sections and type-order metrics remain unchanged.
`ccBBSMsgObj::GetLineLengthNoColor` initializes its scan index in the `for`
header, retaining the separate NUL check and all increments inside the body.
All 21 retail row addresses match, preserving the five recognized color codes,
ordinary character counting and scan bounds. Relative source-line spacing still
differs; native sections and type-order metrics remain unchanged.
`ccStrRangeCopy` likewise initializes its output index in a `for` header with
an empty increment: retail's row at +0xc covers the store and the branch to the
loop test. It writes each copied byte with its index increment on one line
(+0x28 and +0xa0). All twenty retail row addresses match.
`ccBBSMsgObj::Init` adds the terminator byte to `buffsize` before the
allocation: retail's row at +0x4c ends after the `+ 1`, and the `new[]` call
starts its own row at +0x78. It clears the sentence table with the file's
two-line loop (+0xac, +0xb8). All twenty-five retail row addresses match, and
`buffsize` keeps its DWARF record. Relative source-line spacing still differs;
only line-table sections change.
`ccBossEffMeteoriteMissile::~ccBossEffMeteoriteMissile` keeps consecutive short
guards for both clumps and its animation array. All 15 retail row addresses match,
preserving the animation-array callback, nine remaining array deletions and base
destruction. Relative source-line spacing still differs; native sections remain
unchanged. Type-entry and full-definition subsequences and exact indices each
gain one entry.
`ccBossEffMagicalBall::~ccBossEffMagicalBall` keeps consecutive short guards
for animation, scalar plasma-effect and clump deletion. All 20 retail row addresses
match, preserving all 14 subsequent array deletions and base destruction. Relative
source-line spacing still differs; native sections remain unchanged. One more type
entry and full definition retain their original indices.
`ccBoss02Slave::~ccBoss02Slave` keeps consecutive short guards for its effect
animation and clump deletions. All eight retail row addresses, columns and relative
source lines match, preserving mirror, main clump and animation cleanup before
the optional effects and base destruction. Only line-table sections change.
`Data_Control::Delete` keeps the optional memory-card kanji-array deletion
with its null guard. All 11 retail row addresses match, preserving the cursor
and layer destructors, five preceding kanji-array deletions and the array
destructor callback. Relative source-line spacing still differs; native sections
and the aggregate type-order comparisons remain unchanged.
`ccBossEffMeteoSworm::~ccBossEffMeteoSworm` keeps the scalar meteor-record
deletion with its count guard. All ten retail row addresses match, preserving
the embedded meteor destructor, array-deletion alternative, light removal and
base destruction. Relative source-line spacing still differs; native sections
remain unchanged.
`ccEffSamonRing::Draw` keeps the negative-transparency completion flag with
its guard, as in the wave effects. All 14 retail row addresses match, preserving
the optional scale updates, fade subtraction and final draw. Relative source-line
spacing still differs; native sections remain unchanged.
`ccBossEffExplode::Draw` keeps the zero-transparency clamp with its negative
guard. All 19 retail row addresses match, preserving animation advancement,
scale growth, draw order and the existing read of the uninitialized direction
vector. Relative source-line spacing still differs; only line-table sections
change.
`ccBossEffRootDrainCreate` keeps failed-registration deletion with its null
guard. All seven retail row addresses match, preserving the inlined constructor
and registration loop, both null checks before virtual destruction, and the null
return on failure. Relative source-line spacing still differs; only line-table
sections change.
`effDungeonEntrance` keeps the texture-index override with its `-1` sentinel
guard. All 11 retail row addresses match, preserving the generator allocation
check, position copy, sync pointer and particle start. Relative source-line
spacing still differs; native sections remain unchanged.
`ccPGuso::runAway` keeps its phase-angle clamp with the upper-bound guard.
All 16 retail row addresses match, preserving the unsigned `0x40` increment,
`0x8000` cap, direction conversion, movement and collision-attribute query.
Relative source-line spacing still differs; only line-table sections change.
`WORLD_MAN::ShowMap` keeps the event-area model early return with its guard.
All ten retail row addresses match, preserving the inlined area lookup and
world/dungeon map dispatch. Relative source-line spacing still differs; only
line-table sections change.
`ccIceUpheavalMngrElement::_Entry` keeps the no-free-slot return with its
sentinel guard. All 14 retail row addresses match, preserving the decrementing
claim count, slot scan, earlier successful claims and final index return.
Relative source-line spacing still differs; only line-table sections change.
`ccBoss08_b::EntryRoot` keeps the no-exited-root return with its sentinel
guard. All 14 retail row addresses match, preserving the five-root scan,
virtual `CheckExit` and `Order(3)` calls, and selected-index return. Relative
source-line spacing still differs; only line-table sections change.
`ccEnemy::checkSkillRange` keeps its in-range result flag with the distance
guard. All 18 retail row addresses match, preserving the dead/self checks,
planar distance calculation, scratchpad allocation and reset, and local `S0`
type. Relative source-line spacing still differs; only line-table sections change.
`ROOTTOWN05::Draw` keeps each type-zero model draw with its guard, as in
town two. All 13 retail row addresses match, preserving the seven-model loop,
render order and active-layer switches. Relative source-line spacing still
differs; only line-table sections change.
`kyviaCore::CharHoldON` keeps the target-affect call with its rectangular
range guard. All 12 retail row addresses match, preserving the three-member
party traversal, target validation, double-precision absolute-value helpers and
affect arguments. Relative source-line spacing still differs; only line-table
sections change.
`ccAI::SearchTarget` keeps the nearest-target fallback with its null guard.
All 21 retail row addresses match, preserving strategy dispatch, party-target
validation, same-type rejection and both search arguments. Relative source-line
spacing still differs; native sections remain unchanged.
`ccSymFire::main` keeps the effect draw with its switch guard. All 26 retail
row addresses match, preserving status and fade transitions and advancing the
active effect's animation counter even when drawing is disabled. Relative
source-line spacing still differs; only line-table sections change.

`ccGimSymbol::ccGimSymbol` assigns its scene and clump locals and members with
chained assignments, as `ccGimBox::ccGimBox` does: retail has no rows at the
member stores, offsets 0x2d4 and 0x32c. All forty-one retail row addresses
match.

`ccSymFire::fade` raises or lowers each colour channel in the file-local
`FadeUp` and `FadeDown` inlines, which take the channel by reference; the
names are ours. Retail gives each channel's step and clamp one row, from
offsets 0x44, 0x58, 0x6c, 0x80, 0x9c, 0xac, 0xbc and 0xcc, on consecutive
lines. All nineteen retail row addresses match.

`ccGimSymbol::objMain` and `ccGimSymbol::symMain` play the use sound, start the
symbol effect and request the item skill in the file-local `UseSymbol` inline;
the name is ours. Retail covers the three calls with one row, from offset
0x168 in `objMain` and 0x210 in `symMain`, with none at 0x178, 0x184, 0x220 or
0x22c. All thirty-nine and forty-one retail row addresses match.

`ccBoss03Leaf::PreDrawAnm` keeps the disappearing leaf's zero-transparency
clamp with its negative guard. All 22 retail row addresses match, preserving
action dispatch, rendering-field assignments, animation advancement and matrix
updates. Relative source-line spacing still differs; only line-table sections
change.
`ccBubbleElement::Draw` keeps the final deletion flag with its combined
fade-and-scale completion guard. All 20 retail row addresses match, preserving
pattern wrapping, both animation results and the two-phase fade/scale setup.
Relative source-line spacing still differs; only line-table sections change.
`DUNGEON::DrawWater` keeps the scrolling texture-coordinate reset with its
wrap guard. All 19 retail row addresses match, preserving static initialization,
animation advancement, VU coordinate conversion, water-object update and draw
order across layers 1 and 6. Relative source-line spacing still differs; only
line-table sections change.
`kyviaGomora::DepartureMove` keeps the departure-time update with its mode
guard. All 19 retail row addresses match, preserving the three spline segments,
exception-state alpha check, mode transitions and completion returns. Relative
source-line spacing still differs; only line-table sections change.
`ccBossKyvia01::CheckDmgSmokeEff` keeps the existing-generator return with
its null guard. All 19 retail row addresses match, preserving the HP threshold,
separate threshold-failure return, random offset calculations, particle setup
and progress increment. Relative source-line spacing still differs; only
line-table sections change.
`ccBossKyvia01::Main` writes the party-lock affect as a two-line single-statement `if`
inside its loop (no row at the loop step, +0xe4), clears both menu reservations on one
line (none at +0x188 or +0x204) and keeps the stage- and boss-effect draws on their guard
lines (none at +0x2d8 or +0x338). All 45 retail row addresses match.
`ccBossKyvia01::CheckDiscMove` keeps both camera quakes and the frame-20/60 sound cue on
their guard lines (no rows at +0x1a8, +0x3a4 or +0x528), and the constructor clears its
damage generators in a one-line `for` (none at +0x77c or +0x794). All 74 and 79 retail row
addresses match.
`ccMenuCtrl::AreaItem` keeps the item-table offset cap with its upper-bound
guard. All 30 retail row addresses match, preserving all six table selections,
area/word offsets, floor and random contributions, and the final lookup.
Relative source-line spacing still differs; native sections remain unchanged.
`BIRD::Move` keeps its clipping flag with the distance guard. All 31 retail
row addresses match, preserving the existing `x*x + y + y` expression,
double-precision square root and comparison, movement, rotations and reversal
behavior. Relative source-line spacing still differs; only line-table sections
change.
`TOBJ::Init` keeps looping-sound startup with the type-zero-or-two guard.
All 40 retail row addresses match, preserving animation allocations, random-call
order and type-dependent initialization. Relative source-line spacing still
differs; native sections remain unchanged.
`ccBoss03::_GetLeafIndex` keeps the short-name return with its length guard.
All 47 retail row addresses match, preserving tag dispatch, the existing
provisional tag branch and suffix-to-slot mapping. Relative source-line spacing
still differs; native sections remain unchanged. The type-entry and
full-definition subsequences each gain one entry.
`HellSpecialExpress::~HellSpecialExpress` uses the same short guard for its
animation deletion. All four retail row addresses, columns and relative source
lines match, preserving the destructor call and base destruction. Only line-table
sections change.
`FIELD_MESH::FIELD_MESH` clears the map indices, offsets, position and rotation with
chained assignments, which store the right-most member first as retail does
(`pos[2]` at +0x1c before `pos[1]` and `pos[0]`). Retail gives each chain one row
(+0xc, +0x14, +0x1c, +0x28) and the `this` result its own row at +0x34 before the
closing brace's at +0x38, which an explicit `return;` reproduces. All nine retail row
addresses, columns and relative source lines match; native sections remain unchanged.
`STATICMODEL::STATICMODEL` enables the model's hit through a file-local inline,
`EnableModelHit` (the name is ours), under its own `model->hit` guard on one line. The
inline repeats the null test, as `ccModel::HitEnable` does without storing the hit type:
retail's row at +0x9c covers the reload, both tests (+0xa4, +0xac) and the call, with no
row at the inner test. All 20 retail row addresses match.
`STATICMODEL::Draw` and `STATICMODEL::DrawWithOutFog` fill their draw parameters
through a file-local inline, `SetStaticDrawParam` (the name is ours), which takes the
primitive flags (0x2C in `Draw`, 0xC in `DrawWithOutFog`). Retail gives the eight
parameter stores one row, at +0x98 in `Draw` and +0xb0 in `DrawWithOutFog`, with no rows
at the later stores (+0x9c to +0xd0 and +0xb4 to +0xe8). All 12 retail row addresses
match in each.
`FIELD_MESH::~FIELD_MESH` and `STATICMODEL::~STATICMODEL` keep their optional
model deletions with the null guards. All four retail row addresses, columns and
relative source lines match in each, preserving the model-destructor calls.
Native sections remain unchanged.
`STATICOBJECT::~STATICOBJECT` keeps its optional animation and clump deletions
with their null guards on consecutive lines. All five retail row addresses,
columns and relative source lines match, preserving animation-before-clump
cleanup. Native sections remain unchanged.
`FOBJECT::~FOBJECT` uses consecutive short guards too, retaining its opposite
clump-before-animation order. All five retail row addresses, columns and relative
source lines match; native sections remain unchanged. The source-line shift makes
`FOBJECT::Draw` lose its byte-for-byte line-table match while preserving its row
addresses, columns and relative source lines.
`FOBJECT::SetPosition2` cuddles its `else` and writes the clump creation on that
line: retail's row at +0xc4 covers the branch over the `else` and the whole
clump allocation (+0xcc to +0x118), with no row of its own at the creation. All
16 retail row addresses match.
`FOBJECT2::~FOBJECT2` tests the clump and the sharing flag in nested `if`s, with
the flag test and its delete on one line, and deletes the animation with its
guard on one line. Retail has a row at the flag test (+0x44) but none at the
clump delete (+0x50), and its row at the animation test (+0x5c) covers the delete
and the guard's end (+0x68, +0x74). All eight retail row addresses match.
`ccLattice::~ccLattice` keeps its optional packet deletion with the null guard.
All four retail row addresses match, preserving the packet pointer type and scalar
deletion. Relative source-line spacing still differs; native sections remain unchanged.
`ccChar::~ccChar` keeps its optional condition-effect deletion with the null guard.
All five retail row addresses match, preserving command removal and scalar deletion
of the recorded `void*`. Relative source-line spacing still differs; native sections
remain unchanged. Type-entry and full-definition subsequences and exact indices
each gain one entry.
`ccParticleGenerator::~ccParticleGenerator` keeps each optional force-field
deletion with its null guard inside the four-entry loop. All six retail row
addresses match, preserving scalar deletion and iteration order. Relative
source-line spacing still differs; native sections remain unchanged. One more
type entry and full definition retain their original indices.
`ccDrawElement::Main` keeps its lifetime-expiry flag write with the inner guard,
inside the nonnegative-lifetime test. All six retail row addresses match,
preserving the post-decrement and unconditional virtual draw. Relative source-line
spacing still differs; native sections remain unchanged. Three more type entries
and two more full definitions retain their original indices.
`ccLattice::SetPos` keeps its optional tail-position copy with the `nFlag` guard.
All five retail row addresses match, preserving the unconditional head update,
vertex indexing and vector-copy API. Relative source-line spacing still differs;
only line-table sections change.
`ccAI::ChangeStrategyCMD` uses the constructor's shared assignment form,
`strategy = strategyCMD = n`. All three retail row addresses match, preserving
both short-field stores in command-then-active order. Relative source-line spacing
still differs; native sections remain unchanged.
`ccEnemyBreath::setBreath` combines visibility, transparency and animation-count
eligibility into one short-circuit guard. All six retail row addresses match,
preserving check order and the existing `entryPart` inline expansion. Relative
source-line spacing remains different.
The boss06 blur callback likewise keeps its angle-wrap subtraction with the
guard, followed by the saved rotation and a gap before the sine calculation.
All nine retail row addresses and relative source lines match.
`ccBoss06::OnThinkChase` keeps its conditional sound call with the counter
guard. All 25 retail row addresses match, preserving the enclosing after-image
block, target checks and both chase states. Relative source-line spacing remains
different; only line-table sections change in the compiler object.
`ccBoss06::OnThinkSkill` and `ccBoss06::OnThinkCharm` clear the magic-camera direction
and set its yaw on one line, `ClearVector(d); d[2] = targetDirc;`: retail's row at the
clear covers the yaw load and store (none at +0x160 in `OnThinkSkill`, +0x1d4 in
`OnThinkCharm`). All 44 and 55 retail row addresses match.
`ccBoss06::OnThinkWave` resets both drain fields on one line, as
`OnThinkEpitaphWave` does, and writes the scale vector's `w` with its other lanes; retail
has no rows at the second drain store (+0x128) or the `w` store (+0x19c). All 32 retail
row addresses match.
`ccBoss06::OnThinkEscape` stores `fabs(targetDirc - centerDirc)` in `d` before testing
it, because retail's row for the test starts after the conversion calls (+0x80). It
writes the side choice as a two-line single-statement `if`/`else` (rows at +0x80, +0x90
and none at the +0x88 jump) and keeps both wrap corrections on their guard lines (none
at +0xb8 or +0xe0). All 32 retail row addresses match.
`ccBoss06::OnThinkBackDash` keeps both heading wraps and the alternating heading choice
on their guard lines, with each `else` action on the next line. Retail has no rows at
those actions or the jumps over each `else` (for example +0xc8, +0xe0 and +0xf8). All 35
retail row addresses match.
`ccBoss07::OnThinkChase` uses the same short sound-call guard and also reproduces
all 25 retail row addresses. Its after-image block, target-state tracking and
area-validity test remain unchanged; relative source-line spacing still differs.
`ccBoss07::OnThinkSacrifice` keeps its optional camera-reset call with its guard.
All 40 retail row addresses match, preserving all four attack states and cleanup
order. Relative source-line spacing still differs; only line-table sections change
in the compiler object.
`ccBoss07::OnThinkDrain` switches to its third defence mode through `SetDefMode(2)`,
whose inlined store and parameter load share retail's row at +0x3c, and stores `HP` and
`maxHP` in separate statements, as retail's rows at +0x6c and +0x74 show. Its aura
disable stays on the guard line (no row at +0x10c). All 12 retail row addresses match.
`ccBoss07::OnThinkTransfer` toggles the defence mode through `SetDefMode(1)` and
`SetDefMode(0)`, each a single retail row (+0x374 and +0x410) with none at the inlined
parameter loads, and tests the transfer quake's count and state in nested `if`s
(rows at +0x28c and +0x29c). All 60 retail row addresses match.
`ccBoss07::ExecPatternIndex` writes the stop-time and target-selection branches as
two-line single-statement `if`/`else` bodies, so the jumps over each `else` share the
preceding statement's row (none at +0x280 or +0x5fc), and keeps the case-1 action calls
on the `if` and `else` lines (one row at +0x2b8, none at +0x2dc or +0x304). All 72
retail row addresses match.
`ccBoss03::OnThinkDash` uses the same short sound-call layout and reproduces
all 25 retail row addresses. Its state fallthrough, after-image entry and
movement calculations remain unchanged; relative source-line spacing differs.
`ccBoss03BlurParamCB` uses the same short angle-wrap guard, with no gap between
the static angle declaration and its increment. All nine retail row addresses
and relative source lines match, preserving static initialization and both sine
calls. Type and definition subsequences each grow by two entries; the
variable-owned type subsequence loses two, while one more definition and one
more variable-owned type occupy their exact emission positions.
The identical `boss08BBlurParamCB` uses the same layout and also reproduces
all nine retail row addresses and relative source lines. Its compiler object
changes only in line-table sections.
`ccDestGimSymbol` keeps its optional-light `delete` with the null guard,
while retaining the separately recorded fire-cleanup call. All eight retail
row addresses match, preserving both null checks and the virtual
destructor expansion. Relative source-line spacing remains different.
`ccDestRtpc` likewise keeps each optional weapon-model deletion with its null
guard. All ten retail row addresses match, preserving the animation and clump
cleanup, pointer clears and model-destructor calls. Relative source-line spacing
remains different.
`ccPlayer::~ccPlayer` keeps its optional camera deletion with the null guard.
All 13 retail row addresses match, preserving animation and clump deletion,
SPC and party registry cleanup, and base destruction. Relative source-line
spacing still differs; only line-table sections change.
`BreakMirror::~BreakMirror` keeps each optional clump deletion with its null
guard inside the 60-entry loop. All six retail row addresses match, preserving
the loop and destructor calls. Relative source-line spacing still differs;
native sections remain unchanged.
`kyviaGomora::~kyviaGomora` keeps its optional clump deletion with the null
guard too. All six retail row addresses match, preserving both animation deletions
and base destruction. Relative source-line spacing still differs; native sections
remain unchanged.
All four `ccBossKyvia01` through `ccBossKyvia04` destructors use the same short
clump-deletion guard. All seven retail row addresses match in each, preserving
both animation deletions, the subordinate-core array cleanup and base destruction.
The fourth stage retains its different `anmw` member offset. Relative source-line
spacing still differs; native sections remain unchanged.
`kyviaCore::~kyviaCore` uses the same short clump-deletion guard and reproduces
all seven retail row addresses, retaining its Gomora array-destructor callback,
both animation deletions and base destruction. Relative source-line spacing still
differs; only line-table sections change.
`ccGoblinSummonsElement::~ccGoblinSummonsElement` likewise keeps its optional
star-table deletion with the null guard. All 11 retail row addresses match,
preserving particle cleanup, both array-destructor callbacks and base destruction.
Relative source-line spacing still differs; native sections remain unchanged.
`ccTreeSummonsElement::~ccTreeSummonsElement` uses the same short guard for
its needle-table deletion. All eight retail row addresses match, preserving
the array-destructor callback, clump and animation deletion, particle cleanup
and base destruction. Relative source-line spacing still differs; native
sections remain unchanged.
`ccGimEtc::delLight` keeps its guarded light-group removal on one line,
and `ccDestGimEtc` does the same for each light's deletion. Their 18 retail
row addresses match, preserving both loops, the group call and the separately
recorded radiator deletion. Relative source-line spacing remains different.
`ccGimEtc::ctrlGimRadiator` assigns the radiator user inside its null check.
All 13 retail row addresses match, retaining the `GetUser` and `setGimRadPos`
inline APIs and the inactive-user deletion path. Relative source-line spacing
still differs; native code, data and relocations remain unchanged.
The enemy sibling `ccEnemyL::delLight` uses the same guarded group-removal
layout and reproduces all eight retail row addresses. Its flag reset and
list call remain unchanged, as does the unit's existing `setExtendSkill`
reference-name difference. Relative source-line spacing remains different.

`ccGimEtc::initFountain` assigns its scene and clump locals and members with
chained assignments, as `ccGimBox::ccGimBox` does: retail has no rows at the
member stores, offsets 0xd8, 0x158 and 0x244. All thirty-seven retail row
addresses match.

`ccGimEtc::ctrlFountain` clears and restores both transparencies with chained
assignments, with no rows at 0x1a0 or 0x9a4, and keeps each yaw wrap on its
guard's line, with no rows at 0x3ec or 0x760. The idle spring test nests its
random draw under the zero-count test, which gives the draw its own retail row
at 0x44c, and starts the spring with the class's `SetSpring` inline, with no
rows at 0x480 or 0x498. The open-box test keeps its frame range in one
condition and nests the four-frame cadence, as retail's rows at 0xaf4 and
0xb10 show. The bounce and running-spring updates are in the file-local
`Bounce` and `StepSpring` inlines; the names are ours. Retail covers the bounce
with one row from 0xd48 and the spring step with one row from 0xed4, with none
at 0xd64 through 0xe80 or 0xef4 through 0xf60. All 174 retail row addresses
match.
`ccRotate` likewise keeps both angle-wrap assignments with their guards,
while preserving its sign-dependent branch structure and reference parameter.
All nine retail row addresses match; relative source-line spacing remains
different.
In `ccParticle::Setup`, the effect pointer `tex` receives the final
transparency write. The retry and animation-pattern checks have separate tests
for their enable flags. All 166 retail row addresses are present, with four
extra rows.

The desktop's new-icon draw routine stores the new-mail and new-web query
results in `tp0` and `tp1`. Computing the pulse color directly preserves
both notification records and removes two extra line rows.
Keeping the animation-flag reset with its guard reproduces all thirty-nine
retail row addresses, preserving rotation, pulse color and both notification
predicates. Relative source-line spacing remains different; only line-table
sections change.

`ccMenuCtrl::RecordMenu` keeps the full save result in `pn` for comparison
with the previous result. It uses `pns` first for the low twelve result bits,
then for the prompt flags in bits 12 and 13. This reproduces all twelve local
records and all 179 retail row addresses. Seven extra row addresses remain.

`ccMenuCtrl::StatusMenuDisp` initializes the party slot and page counter
separately. It reuses the typed party-member parameter and the equipment
lookup result for the four armor slots. The level display uses `n0` and `n1`
as its coordinates, and the cursor uses its computed selection directly.
All function records and all 169 retail row addresses match. Three additional
rows mark cursor conditions.

Nine area-skill routines test the target type before checking whether the
target is alive. In the two condition modifiers, a forced success or a
guaranteed item skips the success roll. Those branches and the character
type check in `ccSkillCheck` account for 20 previously missing line
addresses. The ten functions emit all 456 retail row addresses in order
and 27 additional rows. Both damage overloads declare `result`, `halfDmgFlag`
and `hitRate` in that order. Their two initial register loads share a retail
source line. Writing the single-target count through a reference reproduces
the register assignment and the complete parameter and local records in both
functions. The helper boundary is provisional. It changes six compiler-generated
literal names that already differed from retail. Their addresses and sizes match.
Of the skill file's 426 type entries, 55 retain their relative order, down from 56.

In scene decoding and draw setup, calls to `SetTransparency`, `SetTransMatrix`
and `GetWorldPos` account for 24 excess row addresses across eleven functions.
Each call covers the operations retail associates with a single source line.
The game's `vector::at` uses the MSL exception setting. With exceptions off,
the diagnostic print and abort in `__msl_error` share one call-site row. With
exceptions on, the bounds check throws `out_of_range`. The linked word-vector
instantiation reproduces the addresses, columns and line spacing of all six rows.

`MailList_control::ResWindow` takes its tile dimensions from the supplied
`RECT` or the reply window's saved rectangle. MWCC splits the selected width
and height into scalars. Its debug record retains `X`, `Y` and an unread
`na`. The initializer value for `na` is unknown.

The color and float animation controllers store the fixed value through their
recorded `val` local. The color controller reads the input key count into the
linear header before calculating the output count, as the float controller
does. Both functions now reproduce their complete native attributes.

`ccStream::CompleteChunk` checks the loaded chunk before testing its model type.
The two tests have distinct retail line entries. In `ccSystem::SetScreenModeMain`,
the Z and shadow buffers each have separate line entries for their base address
and the following increment. A `ccFBTex` address and size reproduce both pairs.
The temporary descriptor and the assignment of the first framebuffer address
to `adrs` are inferred.

The CD stream reader yields while waiting for drive status, stopping a stream,
and restarting it. In `ccCdStRead`, each optional yield shares its retail
source row with the `breath` test. The retry-counter reset in `ccCdvd::StStart`
likewise shares a row with its limit check. All eight functions in `cdvd.cpp`
reproduce every retail row address.

MWCC replaces some local records and fixed arrays with their scalar fields.
`ccStream::DecodeF_Note` reads three words of one frame note before allocation.
`WORLD_MAN::SimGenerateCode` looks up three words before copying them into a
separate sort array. `skillVoicePlay` reads one two-short `SELECTSE` queue entry,
and `ccKanji::Disp` reads a pair of colors. Using the records and arrays preserves
the instructions and each function's retail local list. The vector animation
decoder likewise reads a count header and a three-float value. The material
controller reads a packed flag word, stores all 32 bits and uses the same word
to select the U and V animation controllers. The float and color decoders also
reproduce the debug locations of their values.

All 26 linked functions in `ringbuff.cpp` emit their 259 retail row addresses
in order. The constructor and reset routine clear each pair of buffer pointers
together. A full block has state 1 and the final block has state 2. Both
readers and writers advance to the first block when they reach the end of
the block array. The block routines restore interrupts only when the preceding
`DIntr` call returned nonzero. They read a buffer pointer only when the caller
supplies an output slot. In `ReadStruct`, the copy advances the source and
destination by the width of each word, halfword or byte. The helper names
are inferred.

`ccMenuWindow::DispSquareTag` writes the frame commands and advances the two
buffer indexes on separate source lines. Its 85 line addresses, columns and
relative source lines match. `DispSquareName` and `DispSquareSB` restore the
two position coordinates on separate lines. In `ccKanji::Disp`, the sprite
size and texture setters each account for one row. Negative or oversized
column counts use the number of columns extracted. `ccKanjiStrcat` advances
the source and destination pointers separately after copying a name character.
The six revised font routines reproduce every retail row address. Five boss 07
routines also reproduce their full row sequences when an `else` shares the
preceding brace line.

The heap allocator and PCM driver use the same interrupt restoration as the
ring buffer. All 238 retail row addresses match in the thirteen functions
attributed to `sysmem.cpp`. The PCM start, end, and next-data calls reset
the write count. Their line-address sequences and the write-block setter's
also match retail. `GetWriteBlock` keeps its inactive-thread guard and return
on one line, reproducing all nine retail row addresses without changing
instructions or debug declarations.

In `ccBufferSampling::MakePacket`, the two packet branches declare
separate scratchpad types named `S`. Each has the same eight members.
Retail's two local pointers reference different type entries, which identifies
the owner of both definitions. The DMA tag and callback setup in this function
also appears in the two framebuffer transfer routines. The transfers reproduce
all 103 and 101 retail row addresses respectively. The sampling routine sets a
minimum texture width of one block. The check and assignment share a source
row, giving all 436 retail row addresses.

The raster-noise and reversed-framebuffer packet builders use the same DMA
tag initializer. They reproduce all 96 and 50 retail row addresses. The raster
noise height is limited to the 32 entries in its amplitude array. Both height
setters reproduce the relative source lines. The layer list's insert and
remove loops advance their previous and current pointers together. Both
reproduce every row address, column and relative source line.

The on-memory stream reader selects its ring buffer with the gzip flag, gets
the block size from that buffer and clips each read to the remaining length.
Writing both selections as conditional expressions preserves the full local
record, including the ring-buffer pointer's position and register.

All 4,612 compilation units and 4,397 line tables appear in retail order, and
each line table starts at its retail PC. Forty-four tables match byte for byte.
The relative source-line comparison holds every PC and column fixed and allows
one constant offset for the nonzero line numbers in each table. It preserves
the zero end marker. Under that comparison, 738 tables match.
`FIELD::CalcVertexColor` has seven source rows at lines 357 through 367,
each 186 lines earlier than retail. Its nested loops and those in
`DUNGEON::ClearRoom` emit every retail row address.

`FIELD::SetHeight` keeps each coordinate wrap with its guard while retaining
the separate negative-height clamp. `Hide` keeps the bounds guard with its
existing `CC_HALT` call. Both reproduce all 15 retail row addresses; their
function-ending source-line gaps remain different.
`FIELD::SetObjectPosition2` uses the same compact bounds guard and `CC_HALT`
layout. All 11 retail row addresses, columns and relative source-line gaps
match, preserving the four repeated cell stores and nested loops. Only line
tables change; native sections and type-order metrics remain unchanged.
`Lambert` keeps its negative-intensity clamp with the guard on one line, as
retail's row at +0xc0 covers the store (+0xd8). Each lit component is clamped
through a file-local inline, `ClampColor` (the name is ours): retail's row at
+0x114 covers both bounds tests (+0x114, +0x138) and both stores (+0x12c, +0x154),
with no row at the branch over the `else` (+0x130). All 16 retail row addresses match.

`CLOUD::Draw` keeps the distance-guarded draw call on the condition line.
All seven retail row addresses match, preserving the double-precision
square-root path, coordinate conversion and draw API. Relative source-line
spacing remains different.

The four `ccGame` methods that compare the current area, town, field and dungeon
with their previous values share the same five-row layout. The four animation
controller size queries return zero immediately after the `switch`. The NPC and
gimmick initializers reset the registration count immediately after clearing
the corresponding table. All ten functions reproduce the retail row addresses,
columns and relative source lines.

`ccEvent::SetEventPos`, `ccEntryRandomNpc`, `ccStoreSpcCondition` and
`ccAnm::SetRenderState` declare their indices in the loops that use them.
In `ccEntryCtrl::deleteAllGimmick` and `deleteAllNpc`, the list head and
count are loaded on consecutive lines. All six functions reproduce their
complete relative line tables and their original local-variable records.

`ccRegisterRandomNpc` keeps its negative-index correction with the guard.
All twenty-seven retail row addresses match, preserving the duplicate-search
loop, registry writes and NPC registration call. Relative source-line spacing
remains different; only line-table sections change.
The single-argument `ccEntryCtrl::entryObject` overload uses the same short
guard for its negative random-count correction. All 24 retail row addresses
match, preserving the entry-type and group-size switches. Relative source-line
spacing still differs; only line-table sections change.

The movie read buffer's begin and end routines for both reads and writes
reproduce every retail row address, column and relative source line. The end
routines clamp the requested size when initializing `size_ok`, then update
the buffer count and return the accepted byte count.
`audioDecEndPut` likewise initializes `hdr_add` with the unsigned minimum of
the remaining header space and incoming size. All 11 retail row addresses match,
preserving header completion, ring-buffer arithmetic and byte counters. Relative
source-line spacing still differs; native sections remain unchanged. The type-entry
and full-definition subsequences each gain one entry.
The video decoder's delete routine and the input buffer's `viBufBeginPut`
also match under this comparison. In `viBufBeginPut`, the rows separate the
semaphore wait, the free-region calculation, the writable-region calculation
and the split into one or two writable spans.
The two ring-buffer copy helpers, `copy2area` and `cpy2area`, each match
all seventeen retail debugger stops and their relative source lines.

`voBufCreate` clears the output buffer's `count` and then `write` in two
statements: retail has a row at each store (+0x7c and +0x80) before the loop's
row at +0x84. All 11 retail row addresses match.

`audioDecSendToIOP` takes the first span size `s0` as the minimum of the space
to the buffer end and `countAdj` in one conditional expression, the form the
read-buffer routines use for `size_ok`: retail has one row from the span
computation at +0x138 through the clamp at +0x14c, with the next at `s1`
(+0x150). All 25 retail row addresses match.

`strFileOpen` stores the host-file rewind result in `ret` before testing it:
retail starts a row at the `sceLseek` call (+0x1a8) and another at the
sign test (+0x1bc). `ret` keeps its retail `r2` record. All 34 retail row
addresses match.

`ccDecodeMpeg` writes each scratchpad switch as a one-line guard: retail has
one row from the `spadSw` test at +0xa4 through the work allocation and flag
clear, with the next at `initAll` (+0xd8), and one row from the restore test
at +0x128 through the free, the two address stores and the flag set, with the
next at `zbuffSw` (+0x168). All 23 retail row addresses match.

The stream-demo particle classes `ccStrPart` and `ccPartCreate` have empty
destructors and default `Ctrl` methods that return one, defined in the class
bodies: retail's line tables put each on its own row at lines 711, 712, 743 and
744, inside the two class definitions. In-class definition also gives all six
symbols, with both vtables, Metrowerks' multiple-definition binding.
Retail emits the four bodies after `ccEventObj::SetObj`, where only a call that
was not inlined would request them; the caller did not survive the link. The
labeled `DroppedPartCalls` stand-in calls them under `#pragma dont_inline`, which
emits them there in retail order (the reverse of the calls). Its signature and
the original caller are unknown. All 39 bodies, function attributes and line
tables match.

`ccBltGrpChunk` walks the texture list before the palette list when locking,
unlocking or queuing an upload. The upload calls the two existing
`ccBltData::MakePacketLoadData` overloads. Both check the lock flag.
Declaring each list cursor at its traversal and keeping the guarded action
on one line reproduces every row address, column and relative line in all
three methods.

`ccSprite::Trans` uses the same upload overloads for an individual texture
and palette. It uses the sprite's draw layer when set and the active layer
otherwise. All 12 debugger stops match in address, column and relative line.

`ccUngzip` initializes its two window pointers and its two input counters in
four separate stores. Its constructor now reproduces all 14 line rows,
including separate stops at the resets of `window` and `inptr`.
`updcrc` uses the guarded `do` loop from gzip 1.2.4. All 11 CRC rows match
in address, column and relative source line.

`ccUngzip::inflate_fixed` builds its fixed Huffman tables with the five
single-statement loops found in gzip 1.2.4. Four set the literal and length
code lengths, and the fifth sets the distance code lengths. The compiler
emits all 25 retail row addresses in order. All eight Huffman-table and inflate
routines reproduce every retail row address and column. The table builder
links each allocation through a dummy entry before the first usable entry.
`huft_free` follows that link before freeing the allocation. The table builder,
fixed-table decoder and cleanup routine also reproduce every relative source
line, covering 103, 25 and nine rows respectively. The block dispatcher reads
the final flag and block type, then saves the remaining bits for the payload
reader. Its three decoder calls and reserved-type return follow Mark Adler's
layout. All 17 relative source lines agree. [gzip 1.2.4 source](https://ftp.gnu.org/pub/gnu/gzip/gzip-1.2.4.tar.gz)

`ccNeedleElement::Draw` and `ccThunderBoltElement::SetBreakPoint` each load
a member pointer on the line after its declaration. This matches the layout
of `ccThunderElement::Draw` and `ccThunderBoltElement::Draw`. It reproduces
all seven row addresses, columns and relative source lines in each method.

Five enemy and boss methods set the current and target transparency together.
The web controller resets its key-repeat flag and counter on one row, and
the name-entry controller calls its existing `InitCurXY` to reset the cursor.
The staff roll line constructor sets both coordinates of its origin together.
The CLUT decoder sets both coordinates to zero before reading the optional
position from the stream. These nine methods reproduce every retail row
address and column.

The wallpaper controller resets its key-repeat flag and counter on the same
source line. Boss 06 resets current and maximum HP on consecutive lines.
The opening screen restores its icon and screen transparency on consecutive
lines as well. All three methods reproduce the retail row addresses.
The direct and spot light initializers set both axial attenuation limits on
one line before setting the hotspot and falloff. Every relative source line
matches retail in both light initializers and the opening screen method.
The omni light initializer uses the same paired attenuation reset, preserving
the end-before-start store order. All 12 retail row addresses match; relative
source-line spacing remains different. The type-entry subsequence grows by one
and the definition subsequence by two, while three definitions lose their exact
emission positions. Type definitions and reference graphs remain equivalent.

The `ccEnemyWeapon` constructor and destructor clear the head and tail of
the active-cell list with the same assignment as `ccEnemyWeapon::init(int)`.
All 34 constructor row addresses and all 15 destructor row addresses match.

The three snow position helpers end with an explicit return after setting the
direction vector. The height clamp in `calcPos` occupies one source row. All
three helpers reproduce every row address, column and relative line number.
The `CLOUD` and `LENSFLARE` constructors and destructors also reproduce the
absolute source lines. The lens flare constructor creates all six sprites
before setting their render state. The destructor deletes them in a one-line
loop.

All nine `EVENTAREAB0` methods reproduce their complete retail line tables,
covering 309 rows. In the constructor, one assignment clears two movement
flags. In `DrawBG`, the two local vectors precede the static texture offset
in the source. Initializing that offset to zero lets MWCC generate the
one-byte guard recorded in retail. The two vector literals, the offset and
its guard now receive their compiler names in retail order. Thirteen literals
whose numbers already differed from retail receive new numbers. All 497
relocations in the object's allocated sections retain their targets and offsets.

The floor renderers in `EVENTAREA01`, `EVENTAREA02`, `EVENTAREA03`,
`EVENTAREAB0` and `EVENTAREAB8` have identical 156-byte bodies. Each selects
the type 1 models, then submits their floor texture group to the active layer.
All five reproduce the ten retail row addresses, columns and relative source
lines. The fireball renderer restarts its animation when it finishes. Its guard
and restart share a source line, which recovers all nine relative rows.

`SetFloatRockParam` and `EVENTAREAB8::EVENTAREAB8` fill and clear the rock grid
with unbraced nested loops, each `for` and the store on its own line: retail has
rows at both loop heads and the store but none at either loop end (+0xec and
+0xfc, +0x1ec and +0x1fc in `SetFloatRockParam`; +0x98 and +0xac in the
constructor). `SetFloatRockParam` scales each grid coordinate as `if (x) a;`
with `else b;` on the next line (no rows at +0x43c, +0x454, +0x4d8, +0x4f0), and
the constructor clears its body slots in a one-line loop (no rows at +0xae4 or
+0xaf4). All 43 and all 155 retail row addresses match.
`EVENTAREAB8::~EVENTAREAB8` writes its cloud and body deletion loops on one
line each (no rows at +0x90, +0xa8, +0xc8, +0xe0). `EVENTAREAB8::Move` tests
the field and the disc counter in nested `if`s, with each counter test and its
store on one line: retail's rows at +0x34 and +0x60 start at the counter loads
and cover the stores (+0x44, +0x70). `EVENTAREAB8::Draw` keeps the rock draw and
its three end-of-animation stores with their guards on one line and writes each
of its five frame checks as `if (x) a;` with `else b;` on the next line, with no
rows at the first arm or the `b` over the second. All 11, 8 and 65 retail row
addresses match; only line-table sections change.

`WORLD_MAN::SetActiveLayer`, `Get3DPos` and `Get2DMapInfo` each return after
their switch. Their complete line tables match up to a constant source-line
offset. The dungeon minimap stores the current room's corner and side length
in cells of 300 world units.

Retail places the five empty `EVENTAREA` drawing methods on consecutive header
lines 54 through 58 and `ccFellow::Brains` and `Privately` on lines 27 and 29.
All seven methods reproduce their complete line tables. In `area.cpp`, the
constructor and destructor traverse the fixed-size pointer arrays. The loop
bounds now come from the arrays themselves. The original helper name is unknown.
`SetCenter` and `AddCenter` each update both coordinates on one source line.
All four functions reproduce their full tables, including the absolute lines.

The `TOBJ` constructor clears its animation pointer and the destructor deletes
the three owned animations. Their line tables start on retail lines 19 and 22.
The shadow-packet setter sits beside `TOBJ::Draw`, its only caller. This source
gets `syshelper.h` from the rendering headers and drops the obsolete
`include_asm.h` dependency.

`TOBJ::Draw` keeps its sleep return and its three alpha clamps with their
guards on one line: retail has no rows at the guarded stores (+0x4c, +0x16c,
+0x18c, +0x208). All 63 retail row addresses match.
`TOBJ::Move` keeps its clip store and both UV-scroll wraps with their guards,
and writes each of its four height placements as `if (h > 0.0f) a;` with
`else b;` on the next line: retail has a row at each test and at each `else`
arm, none at the first arm or at the `b` over the second (+0x198 and +0x1ac,
+0x31c and +0x330, +0x398 and +0x3b0, +0x4c0 and +0x4d4). The respawn angle
goes through `tmp`, as in `TOBJ::Init`: retail's row at +0x3ec starts at the
integer-to-float move of the random offset. All 73 retail row addresses match;
only line-table sections change.

In `roottown.cpp` the destructor's loop over the three background clumps
occupies one source row. Each center setter also writes both coordinates on
one row. The destructor, both setters and `GetHeight` now reproduce their
complete retail line tables.

`ROOTTOWN01::Draw` reproduces its complete 42-row table, beginning on line
681. MWCC generates the guard for its static water texture offset. The two
scrolling water animations each update one texture coordinate and preserve
the other through the material mask. The draw methods in towns 02, 03 and 04
also reproduce all 45, 37 and 27 row addresses respectively. In town 03,
the type test and the model-index limit start at separate instructions.

All five towns reproduce the 711 row addresses in their minimap renderers.
In town 03 the same icon update adds four while fading in and subtracts four
while fading out. Its callers test the upper and lower limits. Town 01 also
reproduces all 16 rows of its floor renderer, including the absolute source
lines from 438 through 460. The clip flags select which floor sections to draw.

The four Kyvia death-voice routines each test the frame counter for 19 sound
cues. Three thunder routines flash at frames 10, 25, 30, 50 and 80, with a
sound on the first flash. Each frame test and its actions share a retail row.
In the mail and web cursors, the two arms
that select the optional mask each occupy one row. All nine functions now
emit every retail row address and six also reproduce the relative source lines.

The enemies' `exclusive` and `note` methods check their optional weapon and
dust controllers before dispatching updates and animation events. In 29
methods across 19 source files, each check and its call share one source row.
The compiler reproduces all 188 retail row addresses for these methods.

In the gzip header reader, the timestamp guard and the two loops that skip
the extra field and original filename each occupy one source row. These
forms also appear in gzip 1.2.4. `GetMethod` reads the four timestamp bytes
and the two extra-field length bytes in little-endian order. An inline helper
combines each subsequent byte with the field accumulated so far. Its name
is inferred. Each read has its own debugger stop, and `stamp` and `len` keep
their retail register locations. All 28 row addresses and columns match,
including the four missing from the earlier whole-field reads. All 15 functions
in `ungzip.cpp` now reproduce their retail row addresses and function records.

The outer inflate loop keeps the peak number of Huffman table entries used by
one block. Gzip 1.2.4 prints this count in `DEBUG` builds. Restoring that
diagnostic reproduces all 20 relative line rows in `ccUngzip::inflate`.
The stored-block header reproduces the first 11 source rows in `inflate_stored`.
Reading the three alphabet counts reproduces the first 12 in `inflate_dynamic`.

The animation chunk destructor frees keyed channels and leaves fixed values
in the frame data. Each of its 30 channel checks shares a source row with
the corresponding free. All 50 row addresses match. The first 45 rows also
have the original spacing. Retail has a further 72 source lines before the
final cleanup. The material animation loader uses the same ownership rule
when it discards a duplicate controller. Its complete 20-row table matches
up to a constant source-line offset.

The name-entry screen initializes its text and windows through
`ccSprite::SetDrawLayer`. Its initializer emits all 121 retail row addresses.
`SetBufBlock` copies the selected character block and calls `CutInBlock`
in normal cursor mode. Its six guards and their calls each occupy a
single row. All 28 addresses match.

`ccStreamLoadPlay::WaitEnd` has 35 matching row addresses. The four playback
speeds share a table. The static speed index initializes when status 7 first
reaches the speed controls. For ordinary playback, one flag selects whether
Start or the configured cancel button skips the scene.

`ccDrawEnv::SetLightColor` uses three scratchpad vectors to build the light
color matrix. Declaring their 48-byte work area inside the function recovers
all its relative line numbers. Both mipmap setters reproduce the complete
retail tables, including their alternating source lines for bit-field writes.

## The prefix header

Retail compiled the game against a precompiled header that held the engine's headers.
Three things show it:

- No inline function of a `system/` header has a debug unit, although their copies are
  linked (`ccKanji`'s constructor, `ccBltData`'s constructor and destructor, the light
  destructors, `ccModifier::Modify`); the 48 inline functions with a unit are all from
  `source/` headers (`boss.h`, `roottown.h`, `eventarea.h`, `enemy.h`, ...). MWCC writes
  no debug unit for a function defined in a precompiled header and one for the same
  function from an included header.
- Every unit's compiler names start high: retail's pure table units begin at `@662` to
  `@1018`, where a file that includes nothing begins at `@1`. A precompiled header hands
  its name counter to the unit.
- The engine's classes are complete in the records of nearly every unit (`ccBltData` in
  105 units, `ccAnmCtrlWork` in 104), whatever the unit includes.

The build precompiles `include/prefix.pch` with the game's settings and passes the result
to every game unit with `-prefix`. The file holds Sony's EE headers ahead of the 24 engine
headers, `anmctrl.h` last because it needs `libccs.h`'s chunk classes. The Sony headers
are SDK 2.4.3's (retail links `PsIIlibkernl2430`), from
[KH1's copies](https://github.com/ethteck/kh1/tree/master/include/sdk), with these edits:
MWCC's 128-bit types in `eetypes.h`, 64-bit integers spelled `u_long` and `slong` (from
`types.h`, so the modern build's 32-bit `long` keeps their layout), `ThreadParam::entry`
as retail records it (`void*`), `libvu0.h` without KH1's `f32` and static-helper
declaration, and no `isceSifSetDChain` prototype in `sif.h` (retail's library calls it
undeclared). `libgp.h` is left out: the
game never links libgp, and it alone would add 449 names. `libmc.h` enters through
`source/mcard.h`. Putting it in the prefix merges the three independent
`char[64]` filename types and the two matrix types in `sceMcIconSys` that retail
keeps separate. Current table units can begin at `@314`, against retail's
`@662` to `@1018`. Missing declarations and inline definitions in the engine headers
still affect the compiler's name counter. By-value DMA tags are `sceDmaTag`,
since the SDK aligns that typedef, not `struct _sceDmaTag`. The EE GCC library units take
the SDK's prototypes; the SIF command unit keeps its own packet structs, whose signed
function code its interrupt handler's registers need. Retail's libcc3d saw other headers: its `ccCam` has no
constructors, and it emits no copy of `ccDrawPacketCtrl`'s inline destructor, which every
other unit that builds a `ccLayer` emits (their records then list `delGrpNum` and
`delGrpTbl`). Its header inlines have no debug units either, so it had a precompiled
header of its own: `include/prefix_libcc3d.pch` is the shared one under `LIBCC3D_IMPL`.

Array type entries record how an array was spelled. A typedef's array is one entry wherever
the typedef is used, every array declarator outside the prefix makes an entry of its own,
and equal declarators inside the prefix share one. Retail's units put most vectors,
matrices and chunk names on the entries of `sceVu0FVECTOR`, `sceVu0FMATRIX`,
`sceVu0IVECTOR` and `ccChunkName`, so a member, local or parameter that our record gives
its own entry was spelled with the typedef: `float pos[4]` is `sceVu0FVECTOR pos`,
`float (*p)[4]` is `sceVu0FVECTOR* p`, a matrix parameter `sceVu0FMATRIX m`, and
`ccCalcTagPos` takes `sceVu0FVECTOR&`. The spellings change no code. A retail entry with a
single user is a declarator (boss02's `sceVu0FVECTOR Vec[4]`, libhit's `float
FloatZeroVector[4]`). Function types follow the same rule: members and parameters that
share one entry were declared with one typedef (`ccBossBlurFunc`, the bosseff callback
families, `StaticInitializer`).

A retail entry that nothing refers to belongs to a function the link dropped. Only a local
whose address is used records its array type. A helper retail compiled as an ordinary
function leaves its locals' types even when the compiler inlined every call and the link
dropped the copy: `BOOK::GetBook05Item` and strdemo's `GetSceneStream` are plain functions
for that reason.

Type entries come out in the order of MWCC's type table (`0x500cd0`): 1,024 buckets keyed by
the type object's address, `(address >> 2) & 0x3FF`, with new entries put first in their
bucket. A unit's order therefore follows where each type sits in the compiler's heap modulo
4 KB. Prefix types are built when the unit first uses them, and every declaration ahead of a
type moves it (each debug entry alone takes 0x4D0 bytes). The `@anonN` names of
unnamed types follow the same order. The spelling of an include can move later
allocations even when `#line` supplies the same debug filename. Using basename
includes with project search paths changed 171 of 213 ordered file graphs in an
isolated build. The same five units still reproduced the complete retail graph.
For `spcchat`, `LvUpPar` and `fetbl`, the bucket offsets that would reproduce
each unit's retail order have no common value. The original source command-line
paths also leave those three type sequences unchanged.

Thirteen of the 213 files emit the complete retail type order. Two more emit
every type and reference in the right circular order. In a diagnostic
comparison, moving the first 59 type entries of `evWav1.cpp` to the end aligns
all 77 records and all 76 variable references. Moving the first eight entries
of `snddtbl.cpp` to the end aligns all 31 records and all 30 variable references.
For 192 files, testing every possible starting point still leaves differences
in the records or references. The other six files have missing types.

The detailed comparator measures emission order by signature, by complete
type definition and by the file variables that use a type. For the definition
comparison it follows references through array elements, class members and
recursive types in both files. This distinguishes, for example, two arrays
whose element classes share a name and have different members. Repeated
definitions keep their multiplicity. The separate graph comparison also
checks which declarations share each reference target.

The 19 `DATA.BIN` file directories in `datatbl.cpp` use the declarations
in `datatbl.h`. With that header, the 44-byte `FILEDATA` class occupies its
original byte offset within the compilation unit. All 19 array types point to
that offset. The unit has 166 more matching bytes after rebasing its debug
references. Eight of its 21 type definitions retain their relative order, down
from nine. When the variables identify the types, seven of 19 retain their
relative order, up from six.

The party-chat table has 19 character rows and up to three wordings per row.
`ccAI::MessageIndex` uses the last row for character 1's alternate dialogue.
Naming both dimensions in `spcchat` reproduces all 94 type entries in retail
order, including the references from its 78 variables. The 1,804 string
literals keep their compiler names, contents and relocations. The January
2002 IDE compiler independently produced the same object byte for byte from
the original numeric bounds at the recorded game path, with the project's
serialized prefix. Compiling the table alone or in a batch gave the same object.

The level-up table and the save data each have 18 entries indexed by party
character. Checking the table length against `saveData->spcParam` in
`LvUpPar.cpp` reproduces all five type entries and their reference targets.
Only `.debug` and its relocations change in the compiler object.

`ccGetItemEditCode` looks up a four-character item code and returns a packed
category and index. Its six item-category limits bound the search. The arrays in
`itemtbl.cpp` take their sizes from their initializers and check them against
those limits. Declaring `ccItemParam` in the table header and including its
definition from `common.h` in the source reproduces all seven item-table
types in retail order. Each of the six variables references its own array
type. The character, equipment and sound-effect tables also include the
complete row type where they define their arrays.

Each of the 18 party characters has 13 sound-effect slots in `setbl.cpp`.
The player and fellow controllers use the animation note parameter to index
the character's table. The character directory has a final null pointer,
the enemy directory has 19 categories, and Inu has six sound slots of its own.
With those lengths, 38 of the 42 type definitions retain their retail order.
Including the `SE_NT` definition before the table declarations places 30
of those definitions at their retail indices. Among the 41 types identified
by their file variables, 32 occupy their retail positions, up from zero.
Only the linked `.debug` section changes.

Each sequence volume row in `sndtbl.cpp` holds the three ports that `sndSYS.CPP`
copies into `ccSnd->sqtbl`. Naming that dimension across its 15 tables restores
three of the file's type definitions to relative retail order. In the same file,
entries 105 through 158 of `seData` assign three notes to each of the 18 party characters.
Slots 10, 11 and 5 in each character's sound table select notes 60, 61 and 62
respectively. Only the program number and the velocity of note 60 vary between
characters. Grouping the three notes by program raises the number of complete
definitions in retail order from 28 to 30 of 42, and the number identified by
their variables from 16 to 17. Six definitions occupy their original index,
down from eight. Comparing each type together with the declarations that use it
gives zero exact indices in both builds. Only the linked `.debug` section changes.

`snddtbl.cpp` starts with the three integers for the common sound-effect bank
in `SNDDATA.BIN`. The sequence banks that follow use `SQ_LOAD`, which holds
a file offset and five byte counts. The 136 unused entries have an offset of
`-1`, which `ccSndSQLoad` checks before loading the bank. Defining the common
bank before including the sequence layout puts
`SQ_LOAD` between the `typeK` and `sqDataField` arrays in the compiler's type
list, as in retail. The loader's common-bank fields occupy indices 0 through 2
for the file offset, header size and sample size. At the recorded game path,
the unmodified January 2002 command-line compiler reproduces the configured
table object byte for byte, including its eight-entry rotation.

The event manager divides a group number by 50 to select a script bank and uses
the remainder to index it. `evtbl.cpp` uses that capacity for the eight main
and sub-event banks. Its final table holds two banks, which the manager
addresses separately. The definitions recover two more types in relative retail
order and three more when the variables identify the types.

The four event voice directories in `evWav1.cpp` each allocate 51 pointers.
Giving them a common bound puts 59 of the file's 77 type records in relative
retail order, up from 54. The game's event-number divisor remains 50.
The event and character voice tables keep a slot for each unvoiced line so
the message index still selects the correct recording. The offset and size
are both `-1` in 140 event slots and 52 character slots. The playback code
checks the offset before submitting a voice request.

The enemy directory contains five servers and seven area categories. Servers
3 and 4 have the same sequence of 130 enemy codes for each category. The
seven shared initializer files supply those sequences to both servers. All 35
arrays have separate writable storage. Thirteen of the 36 types referenced by
variables now retain their relative order, up from ten. The named directory
bounds also put five more types in relative order in `entctrl.cpp`.

The item, equipment and magic shops each have one stock list per server.
`BuyMenu` scans at most 24 entries. The first two magic lists contain a 25th
entry, also `-1`. The item number holds its category in the upper 16 bits and
its index in the lower 16. All five item shops sell the same twelve recovery
items and tools, and four magic shops share the six Bane scrolls. With the
common stock and the menu's scan limit named, all fifteen stock arrays retain
their relative type order. Three directory types are still out of place.

Fourteen game sources include their own header first. This reproduces 41 more
entries in relative retail order, including eight in `effect.cpp` and six in
`desktop.cpp`. For each of the fourteen compiler objects, every section except
`.debug` and its relocations has identical contents, including the symbol table
and all line tables. The complete ordered type graphs still differ in these files.
Putting `acces.h` first in `acces.cpp` raises its count from 35 to 47 of 317.
Thirteen linked string literals receive new compiler numbers. Their addresses,
sizes and contents match retail, and their names already differed.

The entry controller includes its own header first and groups the enemy-list
and event declarations with the other game headers. It gets `syslayer.h` from
`system.h` and uses no declarations from `stdlib.h`. This puts 69 types in
relative retail order in `entctrl.cpp`, up from 63. Across its 517 compiler
object sections, only `.debug` and `.rel.debug` change.

The 22 functions in `ccEntryRaceTbl` take `ccEntry* ent` and return `ccChar*`.
The table and all 22 implementations include `enemy_entry.h`,
the inferred header for those declarations. The implementations get the
enemy subroutine and skill parameter declarations from `enemy.h`. Across
the 23 compiler objects this restores 33 types to relative retail order,
and 53 when file variables identify the types. Of 3,405 sections, only
`.debug`, `.rel.debug` and `.line` change. Every function keeps its row
addresses, columns and relative source lines.

The town NPC table uses 50 arrays of message pointers and 16 arrays of message
records from `msgtbl.cpp`. Both files include `npcmsg.h`. Six merchant tables
have five pointers each, one per server. The NPC object now records their
20-byte sizes, and all 29 relocations to them keep their target and offset.
Across both files, three more types retain their relative order. The count by
variable identity also rises by three.

Retail records two other declarations differently in their defining and consuming
files. `menumsg.cpp` defines `chatActionStr` as a one-element array of `char*`.
`menu.cpp` and `spc.cpp` declare it as `char*` and load its first word.
`efftblB.cpp` defines `g_leafDeadGen` as one `ccParticleGeneratorParam`.
`boss03.cpp` declares an array of unknown bound and passes its address to the
particle generator. The source preserves the type recorded in each file.

Twenty-five source files get 34 dependencies from their own public headers.
Removing the repeated includes restores 73 more type entries to relative retail
order, including 13 in `area03` and nine in `world`. In all 25 compiler objects,
the symbol tables, allocated sections and machine-code relocations are identical
before and after the cleanup. Every function keeps its line-row addresses and relative source lines.
The event manager gets its town, event-area and gimmick declarations through
the world and object headers it uses. `gamectrl` and `sobj` get `sysview.h`
from `syslayer.h`. Removing those five duplicate includes restores seven more
entries across the three files under the same checks.

The second and third phases of boss 08 use the same coordinate calculation
at nineteen call sites. `GetOffsetPos` rotates the offset, adds it to the
target in player coordinates and converts the result back to world coordinates.
The two phases include one definition in `boss08.h`. The header name is
inferred. Together the files retain two more types in relative retail order
and three more when their variables identify them.

Eighteen game sources group their own header, gameplay headers, engine headers
and platform headers in that order. Together with the `EVENTAREA` and `ccFellow`
changes, 35 more type entries retain their relative retail order across the game
and engine. When file variables identify the types, the gain is 29. The linked
literal names and all 4,396 function attribute comparisons retain their results.

Fourteen more game sources and the engine's gzip reader use the same header
grouping. Together they add 34 entries in relative retail order. The town
object changes add seven more. Across these sixteen files, two more entries
match when their variables identify them.

Eleven game sources and the engine entry point order the headers within each
dependency group by name. The compiler emits 31 more types in relative retail
order across those twelve files, including six in `town03.cpp`. Seven more
types match when identified by their file variables. Every function retains
its row addresses and relative source lines.

`boss05.cpp` needs `skillparam.h` for the complete `ccEffectElement`, `ccSkillParam`
and `ccSkill` definitions in its debug records. `desktop.cpp` needs `MediaTbl.h`
for `StrData`, and `desktopMode.cpp` needs `htmltbl.h` for `HtmlData`. The desktop
controllers refer to those table types through their members. Comparing member
definitions detects these dependencies even when the list of type names matches retail.

`boss.cpp` includes its own declaration first and needs neither `cchalt.h` nor
`stdlib.h`. With those dependencies removed, 69 of its 516 types occur in
retail order, up from 52. Removing `sobj.h` from `roottown.cpp` restores
one further entry. The desktop sources still need `wavetbl.h`, and the title
page needs `bbsmsg.h`, to reproduce member definitions in their debug records.

`useitem.cpp` and `fellow.cpp` get the AI message signatures from `personal.h`.
Their local declarations named the second argument `sender`, a name the function
definitions give to the third argument. Using the shared declarations puts nine
more types in retail order in `useitem.cpp`. `menu.cpp` gets `effHeal` and
`effAfterDrain` from `effect.h`. The same header declares `effSkillStartEffect`
alongside the two `effSkillStart` overloads, so the menu and the skill effect
implementation share one declaration.

The original January 23, 2002 MWCC 3.0.1 executable produced three distinct
type orders in three fresh Windows 11 processes compiling the same `world.cpp`.
They used the same working directory, flags and serialized prefix. All 2,064
symbols stayed in the same order. All 1,742 allocated sections, relocation
targets, 41 line tables and 207 named type definitions agreed. The order of
the file's type records changed, along with references to those records in
40 function units. Three runs under Wine 8 reproduced one order.

The unmodified CodeWarrior `MSLstring.cpp` provides a control with a vendor
reference object. Rebuilding it with the original compiler and MSL C++ headers
reproduced all eight allocated sections, all three functions and their
relocations and line rows. All eight file type entries have the archive's
signatures and multiplicities. The stable Wibo build reproduces six entries
in relative order. Three Windows builds with identical arguments and output
paths produced two different type orders, each different from the archive's.

Read-only traces of the original January compiler locate each type within a
backing allocation obtained from `GlobalAlloc`. Only address bits 2 through 11
select the bucket, so shifting an allocation by a whole page preserves its
buckets. Replaying the writer with the observed offsets and alias references
shows that moving a single allocation could produce the full retail order in
`evWav1` and `ringbuff`. The two units require different offsets modulo 4 KiB.
The eight `MSLstring` types span three allocations and require more than a
common shift. In `voicetbl`, all 41 types occupy one allocation and have no
aliases. The 40 arrays occur in the correct circular order, but `VOICE_DATA`
sits between different arrays in retail. Recovering that order also requires
a change in the placement of types *within* the allocation.

In 16 data-only files, hardware breakpoints on the configured compiler's
allocator and type writer reproduced each normal compiler object byte for byte.
Each file's types occupied one allocation. In 15 files, three distinct types
from that allocation occurred in a different circular order in retail. In
`shoplist.cpp`, for example, the types of `magicShopItemList_04`,
`equipShopItemList_05` and `itemShopItemList` occur in that order in the build.
Retail exchanges the last two. Moving the allocation as a whole preserves
their circular order. Only `snddtbl.cpp` among the 16 could reproduce retail
by moving the allocation alone.

The four draw-packet classes in `sysdl.h` occur together in 163 files. Starting
at `ccDrawPacket` and following the type list around the end of each file,
the order of `ccDrawPacketTag` and `ccDrawPacketCtrl` is reversed between
retail and the build in all 163. The same holds for `ccDrawPacketTag` and
`ccDrawPacketGrp`. In `camera.cpp` and `system.cpp`, the compiler allocated the
four class records at identical offsets within a single block. Replaying all
341 emitted types in `camera.cpp` shows that moving that block to any of its
1,024 possible hash positions preserves the discrepancy. In `system.cpp`,
aliases in two additional blocks affect emission. Moving the first block alone
can reproduce the four-class order there.

Nineteen US files contain the same six arrays from `namemsg.h`. Each variable
refers to its own array type, including the pairs with identical bounds and
element types. In all 19 builds, the types for `ModeBlock`, `NameInfoBlock` and
`MenuBlock` occur in that circular order. In every retail file, `MenuBlock`
comes between `ModeBlock` and `NameInfoBlock`. The US executable retains the
declarations of `ModeBlock` and `MenuBlock` without addresses. The four live
menu pointers in `NameEntry_Control::KanjiDraw` belong to its local `MenuBlockE`.

The original January and November IDE compiler plug-ins also compiled all 213
game and engine files in project order, using each file's configured options
and precompiled prefix. On the same source revision, the command-line build
reproduced 12 complete file type graphs and 9,781 entries in relative order.
The January plug-in reproduced five graphs and 9,152 entries, and the November
plug-in reproduced five graphs and 9,155 entries. The four outstanding
function records still differed in both sets of compiler objects.

An isolated build omitted the 493 reconstructed `check_size_` assertions in
159 source files and headers while preserving the source line numbers. All five
image hashes and the function and line-table match counts held. Complete ordered
file graphs fell from 13 to six and type entries in relative order fell from
9,798 to 9,293 on that revision.

The fountain ranks (`fetbl`), item parameters (`itemtbl`), `itemlist` and
`trapitemlist` include the public declarations for the tables they define.
The compiler emits a separate type record for each fountain rank array, even
for the nine arrays of 59 shorts. Including the public headers brought the
number of variable-referenced types in relative retail order from 83 to 108
of 153 across the four files. At that step, the fountain tables accounted
for eight entries, up from six.

The head, body, arm and leg fountain tables use the same 59 equipment IDs in
rank order. Four weapon classes use consecutive IDs 0 through 58, and the
third weapon class continues that sequence through 78. Shared initializer
fragments supply both sequences, and each table keeps its own writable storage.
The lookup directory contains six weapon classes followed by four armor slots.
The compiler emits all eleven type records in retail order. Each variable
references its original type entry, including all nine arrays of 59 shorts.

`camera.cpp` and `snow.cpp` include their own headers first. `area07.cpp`,
`dungeon.cpp`, `libcc3d.cpp` and `system.cpp` get six dependencies directly
from their public headers. These changes put seven more variable-referenced
types and four more structural type entries in relative retail order. Every
function keeps its line addresses, columns and relative line numbers. One
additional row also matches retail's absolute source line.

The particle table in `ptcltbl.cpp` gets its parameter records and vector
types from `particle.h`. With that header as the table's sole dependency,
four of its 13 type definitions occupy their retail positions. Including
`libvu0.h` separately placed two there. Both forms preserve seven definitions
in relative order.

`ccTornadeElement::Main` dispatches to `_Level3` or `_Level4` after updating
its target. Each arm is a single call. With both arms unbraced, MWCC emits
the original debugger stops and five type definitions in `effect2.cpp`
occupy their retail positions, up from two.

The item and trap-item directories, trade tables, pet food table, particle
force fields and world tables omit the outer bounds on 55 initialized array
definitions. The initializers supply every entry, and public declarations
retain their existing dimensions. This restores thirteen entries to relative
order by variable identity and three by type structure. Only the linked
`.debug` section changes.

Of the 213 linked game and engine file units, 207 have the retail multiset of
type signatures, including multiplicities. Named types compare by tag and name,
arrays by bounds and element type, and anonymous types by structure. The ordered
graph check also compares the member records and their reference targets. Thirteen units
reproduce the ordered records and their type-reference targets. They are
`oakdebug`, `evWav2`, `evWav3`, `evWav4`, `skilltbl`, `charitem`,
`BossSkilltbl`, `mailtbl`, `mailtblp`, `spcchat`, `LvUpPar`, `itemtbl` and `fetbl`.
`evWav3` includes its public table declarations and infers each array's
size from its single null initializer. This makes each of its three variables
reference the correct one-element array type. `charitem.cpp` and `BossSkilltbl.cpp` get their declarations through
their own headers. Both mail sources infer their 294 reply and 326 message
entries from their initializers. Declaring `ReMail` directly after `ccReMailData`
and keeping the parody tables `ReMailp` and `MailTblp` together reproduces the
order and reference targets of all four types in each file.

The regular and parody boards each contain 341 posts grouped into the same 63
thread ranges. `CheckThreadData` selects the table using the save's `parodyFlag`.
The save records a post's state by thread number and index within the thread
in `bbsList[128][48]`. Three of the parody board's four type entries retain
their relative order.

In `pgbreed.cpp`, `paramCalc` passes its six-element result array to an ordinary
`JudgeGrowth` method by reference. The compiler inlines the five trait comparisons
and the method, and the discarded out-of-line method accounts for the third
retail `short[6]` record. In `boss07`, two callers select from the same three
skill IDs. A file-local helper taking a reference to the three-element array
reproduces the missing `int[3]` record. Retail's line table covers the entire
selection and assignment in one source statement. The original helper names
are unknown. The save manager also has an unreferenced `ccSaveDataInfo[12]`.
Initializing the twelve temporary slots to `-1` through a file-local helper
reproduces it. The helper boundary is provisional because only one fill survives.
In `enesub`, the polygon and line GIF tags each contain two 64-bit words.
`ccPrimPacket::sendPacket` copies each word on its own source row. A shared
word-copy function taking the tag by array reference accounts for the missing
`unsigned long[2]`. Its name is inferred. Updating `cczEffGSprim[4]` before
writing that word to the packet reproduces the last of the function's 28 row
addresses. All 390 file-scope type entries and their reference targets match
when compared independently of emission order.

In `ccSprite::SetPrim`, primitive types 0 and 4 share one GIF tag across a
batch. The other six types allocate a tag per primitive. The division between
those cases reproduces the relative source lines at all 52 retail stops.

Sixteen fellow deletion routines put the party check and `DelSpc` call on one
source line. Fourteen enemy routines do the same for a weapon controller's
`ctrl` or `note` call. In the parameterless `ccClump::HitEnable` and
`HitDisable`, the model and hit-object checks share a line with the operation.
All 32 routines emit every retail row address in order. Their compiler objects
retain every byte of the original build's type and function records.

`ccThFellow09Delete` uses the same guarded manager-call layout as its fellow
siblings. All eight retail row addresses match, preserving the three locals,
signed party bitfield and destructor expansion. Relative source-line spacing
remains different; only line-table sections change in the compiler object.

`ccAnm::NoteProcess` assigns `noteRoot` to `note` in the initial null guard,
then advances `note` in the existing `do` loop's condition. This reproduces
all seven retail row addresses while preserving callback dispatch and the
recorded local. Relative source-line spacing remains different.

`ccBoss::ReleaseAfterImage` uses the existing `ccBossAfterImageManager::Release`
API for the count and initialization resets, as its initializer already does.
The inline expansion preserves both stores and reproduces all six retail row
addresses and relative source lines. The two following drawing flags remain
separate assignments.

`ccBoss::InitAfterImage` resets and configures its manager through an inferred
file-local `InitAfterImageManager` inline; its name is ours. The helper takes the
manager and its owner and reads the owner's height after the count and
initialization stores, as retail does; passing the height itself loads it before
them. All eight retail row addresses and relative source lines match. Member
declarations in `boss.h` reproduce the same rows but move type order in every unit
that includes the header.

`ccBossAfterImageManager::EntryAfterImageAnm` advances `img` at the end of the
free-slot loop body and keeps `i++` as the loop increment, giving each its own
retail stop. All twenty-six retail row addresses match, preserving the slot search,
the full-manager return and both `Init` paths. Relative source-line spacing still
differs.

`ccBoss::ExecPattern` initializes its five-entry pattern table from the four
arguments and the terminator in one declaration. The compiler still copies the
template before storing the arguments, and all five retail row addresses match.
Relative source-line spacing still differs.

`ccBoss::InitBossCamera` enables the new boss camera and makes its guarded
camera switch on one line: retail has one row from the enable store through the
`changeCamera` call. All eleven retail row addresses match, preserving the camera
replacement and the effect-camera pointer. Relative source-line spacing still
differs.

`ccBoss::LockPlayer` sets both reserved menu-lock fields on one line, as
`ccNavi::SetBeacon` does for its paired counters; retail has one row for both
stores. All five retail row addresses match; relative source-line spacing still
differs. Across these five functions native sections and data verification are
unchanged. In `boss.cpp`, two more type entries and definitions keep their retail
index and one more variable-owned type is in relative order; other type-order
metrics are unchanged.

`ccBoss::Main` makes the party-lock affect call an unbraced two-line `if` inside
its loop, so the increment shares the call's row as in retail. Both branches
clear the two reserved menu-lock fields on one line, matching retail's single row
for each pair and `LockPlayer`'s layout, and the stage-effect call shares its
guard's line. All 45 retail row addresses match; relative source-line spacing
still differs.

`ccBoss::ccBoss` copies the boss position into `dashPos` and `dashPrevPos` on one
line and clears both reserved menu-lock fields on one line; retail has one row for
each pair. All 52 retail row addresses match; relative source-line spacing still
differs.

`ccBoss::Affect` rejects locked actions with the nested early returns that
`ccBoss01::Affect` already uses, which give the affect-type, action-lock and
player-lock tests their own retail rows. Both HP clamps share their guards' lines.
Case 21 stores `mhp / 10` to `HP` and then to `maxHP` as two statements: retail
has a row at the second store, and copying `HP` instead reloads it. All 45 retail
row addresses match; relative source-line spacing still differs.

The character-target `_ccBossSkillDamage` reads the skill type and derives
`halfDmgFlag` on one line (retail has one row for both, and records `rType`),
folds the non-negative-range target check into one condition, and skips
unusable party members in the area loop with two `continue` guards, which retail
gives separate rows. The half-damage scaling shares its guard's line, and the
single-target branch passes the damage call directly to `EntryAffect`, whose
`short` parameter performs the same truncation. The area branch's `else if`
shares the closing brace's line; retail has no row at that test. All 44 retail
row addresses match. The position-based overload uses the same `continue` guards,
half-damage line and `} else if`, and keeps the attacker-origin copy on its
guard's line, reproducing all 42 retail row addresses. Relative source-line
spacing still differs in both. Across these five functions only line-table
sections change; native sections, data verification and type-order metrics are
unchanged.

`ccBoss::ExecPatternIndex` writes its three epitaph-dependent action changes and
the skill-target choice as unbraced two-line if/else branches, as
`ChangeNextPattern` does: retail has rows at each test and each arm but none at
the jump between the arms (0xd8, 0xfc and 0x12c in pattern 2). Both party loops
use unbraced two-line `if`s; retail's row for the body runs through the
increment (0x510 to 0x518 and 0x574 to 0x590). The dash target and start copies
share one line, as in the constructor; retail has one row for both, from 0x2b0.
All 78 retail row addresses match; relative source-line spacing still differs.

`ccBoss::Draw` places five `else if` tests on the preceding closing brace's line;
retail's rows at 0x58, 0x80, 0xc0, 0xf4 and 0x23c run through those tests. The
erase-target exception is a nested `if`, which has its own retail row at 0x90.
MWCC folds an if/else that assigns `rate` in both arms into one statement on the
else arm's line, and a direct `game->area` load joins it. The condition reads the
area through the existing `ccGame::GetArea` inline, whose expansion stays on the
`if` row: retail has rows at the load (0x29c) and at the branch (0x2a4), and none
at either call. The shadow length is computed into the recorded `limit` local
before the store, matching retail's separate row at 0x41c. All 77 retail row
addresses match. `ccChar::Draw` and `ccPucciguso::DrawPG` miss the same two rows.

`ccBoss::SelectTarget` counts the party in place: retail has rows at 0x28, 0x2c,
0x34, 0x38 and 0x40 for the reset, loop jump, increment, advance and test.
Retail counts through a copy of the root and keeps the root itself in a saved
register, which the stat-ranking loop then advances. MWCC gives each variable one
register, so the count walks `pc` and the stat-ranking loop walks its recorded
`tt`, starting again from `PcRoot`; the one-party check also reads `PcRoot`. The
nearest-target loop advances `pc` as the last statement of a `while` body, giving
the advance (0x118) and the test (0x120) separate rows. `minChar` and `maxChar`
clear in one chained assignment (one row at 0x13c), case 12 tests the slow-speed
exception in the status condition (one row from 0x370), and the status counters
and the fallback choice share their guards' lines (rows only at the tests, such as
0x404 and 0x618). All 131 retail row addresses match; relative source-line
spacing still differs. Across these three functions one `boss.cpp` type
definition and type entry lose their original index; relative type order and
declaration graphs are unchanged.

The position-based `ccBossSkillDamage` wrapper keeps the guarded
`EraseCmndTarget` call on one row. Its eight retail row addresses match,
preserving both target-state inline expansions and the saved result and erase
flag. Relative source-line spacing remains different; only line-table sections
change in the compiler object.

The character-hit and model-hit registration helpers keep their guarded
head and tail updates on the condition lines. Both removal helpers do the
same for tail repairs, and `ccCharHit::SetHitSW` keeps its enable call with
the branch. These five functions reproduce all 58 retail row addresses
without changing list traversal, unlink structure or inline calls. Relative
source-line spacing remains different.

`ccKanji::SetClm` uses the existing `SetTexPos` API for its three final
texture writes and keeps the negative-column assignment with its guard.
`sjis2dec` keeps both digit-rejection returns with their guards, while
`ccKanjiStrSeparate` uses joined `else if` and `else` boundaries in its
character-width selection. All 30 retail row addresses match across these
helpers, including the separator's relative source lines.

`ccFont::SetType` also sets each type's texture origin and column count with
`SetTexPos`: retail has one row per case for the three writes (+0x54, +0x88,
+0xc8, +0x104), between the `SetSize` and `break` rows. All 14 retail row
addresses match.

`ccKanji::Init` keeps the level clamp with its guard (`if (l > 3) { l = 3; }`,
no row at +0x50). Retail starts a row at +0xf4 for the `li a0, 8` and another at
the `operator new` call (+0xf8), so the size constant comes from an earlier
statement: the dead `scw = 8;` feeds it, as common-subexpression elimination
keeps a constant on the line of the variable it first fed. The store changes no
code and keeps `scw`'s record; `sch` keeps its dead zero store. All 22 retail row
addresses match.

Both `ccStream::GetCCSAdrs` overloads and `GetCCSAdrsNE` return the matching
stream on the comparison's source line. All three reproduce the retail row
addresses, columns and relative lines. The name searches use `strcmp(...) == 0`,
as in the engine's thread search. All 467 references in the file still reach
their retail declarations. After rebasing references within the file, 224 more
bytes occupy their retail positions. Two type definitions gain their retail
index and one loses it. One type identified by its file variable also moves
away from its retail index. The relative-order counts stay the same.

`ccObj::SetModel` first checks for an existing model, then checks who owns
it before deleting it. Separate conditions restore the retail debugger stop at
offset `0x20`. Three `ccClump` hit methods and four `ccAnm` methods put each
guarded model call on one source line. All eight address tables match. The
animation methods and `SetModel` also reproduce every relative line and column.
`ccDma` in `libcc3d.cpp` and `ccStream` in `libccs2.cpp` each move away from
their retail type index. Both files retain their counts of complete definitions
in relative order.

`filelib.cpp` records three live 64-byte buffers and a fourth `char[64]` with
no surviving reference. The delete and conflict checks each build an uppercase
lookup name in a 64-byte buffer. Three comparisons against stored file-list
entries now use a shared function that takes this buffer by reference. The
compiler inlines all three calls. The discarded function supplies the fourth
array record. Its original name and interface are unknown.

`town05.cpp` allocates the same six flare sprites in the same order as
`EVENTAREA02`. The event-area and shared flare renderers both read `camID`
and position the sprites with the same six-float distance table. Town 05 has
a reference to `camID`, an unreferenced `float[6]` and 64 source lines
between the destructor and `DrawBG`. The provisional renderer in that gap
reproduces the missing type. It takes the light marker as an argument because
the original marker and function signature are unknown. The native linker
discards the renderer and its constants. In both files, all surviving
functions keep their instructions, debug attributes and relative line rows.

Both overloads of `DUNGEON::MakeRoom` look up `OBJ_0ppp` for the two room
start positions. All eighteen dungeon CCS packages define this marker as an
object chunk (tag `0x100`). The animation system constructs a `ccObj` for
that tag. A shared lookup takes the 128-byte name buffer and returns this
object as the coordinate used by the room builder. The lookup name and
signature are provisional. Its discarded definition accounts for the extra
`char[128]` in retail. Both room builders retain their instructions, local
registers and relative line rows.

The menu frame uses five-byte tile commands for its edges and sides, and two
32-byte command buffers for the tabs. Passing the arrays by reference to the
drawing functions recovers two `char[5]` entries and one `char[32]`.
`DispSquareTag` terminates both tab rows with the `-1` command that stops
`DispLine`. A shared function for that write recovers the second `char[32]`
and preserves all 85 row addresses. The original interfaces are unknown.
One `char[3]` is still missing from `menuwin.cpp`.

`DispSquareW2` and `DispLineV` draw the same divider. Its top, middle and
bottom tiles are 10, 22 and 18. The window writes these IDs into its frame
commands, and the vertical line passes them directly to the sprite renderer.
Both functions reproduce the retail row addresses, columns and relative lines.

Four enemy subroutines and thirteen boss methods reproduce every retail line
address when the affected `else` clauses share a line with the preceding brace.
These include the neutral and Epitaph handlers in bosses 04, 05 and 06.
The compiler otherwise emits nineteen additional row addresses. In
`ccBoss08_c::OnThinkWander`, initializing `count` at its declaration also
recovers the spacing of all fourteen rows. All seventeen functions keep their
instructions, relocations and local-variable records.

Boss 02 and the first Kyvia boss traverse subordinate controllers the same
way as `kyviaCore`. The controller pointer and both loop indices are
declared where their values are first assigned. All ten executable source
rows in each function reproduce the retail addresses and relative lines.
The other three Kyvia bosses declare the outer index separately. Nine of
their ten executable rows reproduce the relative lines. The remaining
difference is the source line of the closing brace.

The player and rider versions of `PadLeverPower` truncate the stick magnitude
before applying the dead zone. Both reproduce every relative source line, as
do `ccPlayer::W2MPos` and `ccAI::ChangeMode`. These four functions and five
other player, rider and AI methods reproduce every retail line address.

The two world minimap object renderers, `WORLD::AddCenter` and three save-data
methods also reproduce every retail line address. In `ccSaveData::AddFriendship`
and `ccSaveData::CheckTradeCount`, the columns and relative source lines agree
as well. Together these six functions lose ten extra row addresses.

`ccSaveData::AddTradeCount` joins both `else if` boundaries and keeps its
count-clamp assignment with the guard. All twelve retail row addresses match,
preserving the two ID ranges, signed-byte increment and saturation at 99.
Relative source-line spacing remains different; only line-table sections change.

`ccSaveData::SetTimeIdolRank` assigns the current rank inside its comparison
and keeps invalid-rank rejection and the missing-rank fallback with their
guards. All fourteen retail row addresses match, preserving the inline getter,
rank-shifting loop and string copies. Relative source-line spacing remains
different; only line-table sections change.

In `menu.cpp`, the same branch spelling removes 47 extra line addresses
across 31 functions. Ten also reproduce every column and relative source
line, including `SelectXY`, the three item-list builders and
`ccGetNowMaxColor`. Including the menu's public declarations and UI
dependencies first places 119 of the file's types in relative retail order.
The compiler keeps its previous names for every linked literal. Of the types identified
by their file variables, 30 retain their relative order.

In fourteen more functions, retail puts a closing brace and the following
`else` on the same source row. That layout recovers all fourteen row-address
sequences. `ccBoss::DrawParts`
and `ccStream::PrtDebugStatus` also reproduce the relative source lines.
The spike-rain constructor and draw routine share four states. A spike waits
for its interval, flies toward its target, fades, and then stops drawing.
The state names are inferred from these transitions.

All four Kyvia forms check the party member's validity before testing its
HP for magic damage. The two tests occupy separate retail source rows.
All four damage routines reproduce the full row addresses, columns and
relative lines. Separate tests also recover the row addresses in each
form's attack selection and death check, fourteen party AI functions,
`ccEffect2::Main` and both CCS frame decoders. Together these changes
reproduce 29 complete row-address sequences.

The target checks in `ccChar::EntryAffect`, `ccRestoreSpcCondition`,
`ccParticleAttributeGuard` and `ccPlayer::SetTargetDirc` occupy distinct
source rows. Nesting the checks recovers six retail row addresses and completes
all four tables. Each function retains its retail instructions and locals.

The rider and player check for a ground hit before testing the entrance bit
on its nearest face. The dog and grunty test visibility before emitting dust.
All four functions reproduce their retail row addresses. The running grunty
also reproduces every column and relative source line.

In the stream reader, bit 0 requests a pause and bit 5 stays set until playback
resumes. The reader and the waiting thread test the same flag. The pause check
and the sound output mode setter match every row address, column and relative
line. The movie skip test, stream-demo note queue and food voice request also
match every retail row address. The note queue takes its capacity from the
array it writes.

The ice missile and bright magic square constructors both build a palette name
in a 32-byte buffer and look up a `ccClutChunk` in their effect stream. The
shared lookup accepts the buffer by reference and recovers the unreferenced
`char[32]` in `bosseff.cpp`. The transform and Tera Laser constructors load
`CMP_ex8efc2` and `CMP_ex8efc3` from the same `x81` stream. Its retail CCS
package identifies both as clumps (tag `0x900`). Each name occupies 12 bytes
including its terminator. Passing the names by array reference to a shared
clump constructor wrapper recovers the final `char[12]`. Both interfaces are
provisional. The file now reproduces every file-scope declaration and its
reference targets independently of emission order.

The six remaining files lack 14 retail array entries. No type or variable in
the linked retail debug data references those entries:

| File | Unreferenced retail arrays |
| --- | --- |
| `effect.cpp` | `int[5]` |
| `effect2.cpp` | `short[4]` |
| `fractal.cpp` | Four `int[3]`, two `float[3]` |
| `menuwin.cpp` | `char[3]` |
| `libccs2.cpp` | `short[64]` |
| `system.cpp` | `char[256]`, `char*[3]`, `sceDmaTag*[4]`, `sceDmaTag*[6]` |

Local arrays in discarded functions can leave exactly this kind of record.
In an isolated `fractal.cpp` compilation, two `int[3]` locals and one
`float[3]` local each emitted a separate file-level array type. The normal
link-copy adapter removed their function, its symbol and its private debug
unit, retaining all three array types. Unused array typedefs, `sizeof`-only
declarations and unused array-parameter prototypes emitted no extra entries
in separate probes. This establishes a possible origin for the missing types;
their original declarations remain unknown.

`NSPLINE::PreCalc` and `FRACTAL2::InitNaturalSpline` set the first spline key
to frame zero and the last key to the requested size. In each function retail
assigns the endpoint test and its assignment to one source row. Writing the
guards that way reproduces all 35 and 34 line-table entries respectively,
including the end of each function.

In `WORLD::MakeHill`,
retaining the allocation result until the call to
`Generate` recovers the `fractal` local and its `FRACTAL2` definition. Allocation
and generation have separate retail line entries. The intermediate pointer is
provisional. The function reproduces all 660 bytes and all 21 line addresses.

Across the 213 files, the 26,184 distinct combinations of file, tag and normalized
type name cover 26,494 aggregate and enum definitions. All 26,494 match when
compared independently of emission order. The comparison follows recursive
type references, compares repeated definitions as a multiset, and retains member
order, names, access, offsets, bit fields and qualifiers. The ordered graph check
also distinguishes references to separate entries of the same shape.

The file type-reference comparison pairs declarations across the two files.
It keeps file-variable order and storage, nested member order, and the identity
of every reference target. It allows types to appear in different positions
and normalizes the numeric suffix on compiler-generated `@anon` names.
The verifier checks every declaration and edge under a one-to-one mapping.
All 207 game and engine files with complete type inventories pass, as does MSL iostream.
The remaining six pass after excluding exactly 14 surplus retail arrays.
No file or function in the retail DWARF refers to those arrays.
`tools/compare_debug.py --detail --list` lists their retail debug offsets.
When unreferenced copies have identical definitions and target offsets, any
one can stand for the missing copy. The report lists a representative offset.
The comparison also pairs each function's type references and ordered
global-variable references. It identifies repeated local names by occurrence
within the function. All 18,068 retail reference sites agree with the same
file declaration mappings. The build has two additional sites for locals
in the two book displays.

The boss 06 constructor's only recorded parameter or local is `this`.
The instruction at offset `0x50` reloads it. Retail assigns the table-address
load at `0x54` to the following source statement. An unused call to
`GetCondition()` preserves both rows and the complete parameter record.
The source labels the call `FAKEMATCH` because the receiver load is the
only surviving operation from that statement.

## Retail evidence

The ELF contains DWARF 1, symbols, relocations, and `D:\usr\RpgUS\prog` paths.
Use decomp-toolkit for DWARF inspection; PaRappa's CCC v2.1 does not support this format.

MWLD writes a six-byte `TAG_padding` entry in both US debug executables and a
seven-byte entry in the Japanese Infection, Mutation and Outbreak executables
and the Korean Infection executable. The reader keeps the entry and skips its
payload using the recorded length. The tag and payload are described in
[DWARF 1.1, section 4.3](https://dwarfstd.org/doc/dwarf_1_1_0.pdf).

The earlier US build and all four regional builds omit the `message` local in
both Book III and Book IV. The US preview, Japanese Infection and Japanese
Mutation also preserve the separate debugger stops for choosing and drawing
the list entries. Japanese Infection and Mutation have the same ordered 153
iostream types as each other. Against US retail, their type and variable
references still agree, but only 36 of the 153 types retain their relative
order when identified by the declarations that use them. The executables are
listed in the [PlayStation 2 debug archive](https://www.debugging.games/PlayStation%202/).

The ELF records one Metrowerks link: sections `main`, `gcmn.prg`, `demo.prg`,
`desktop.prg`, and `toppage.prg`, each with relocations and a `.mwcats` catalog, and
an empty `heap` section. Overlay sections are empty in the ELF; MWLD wrote their
contents to the PRG files.

The main load image is `0x278880` bytes at `0x100000`; BSS ends at `0x400800`.
Overlays start there with a 64-byte `MWo3` header: ID (+4), load address (+8),
text/data/BSS sizes (+12/+16/+20), initializer bounds (+24/+28), and name (+32).
`src/source/mwUtils_PS2.c` clears BSS and runs the initializer table.

The overlay loader calls `MWNotifyOverlayLoaded` before starting the overlay
in a debugger build. The release macro expands to an empty statement. This
layout reproduces all nine retail rows of `mwLoadOverlay`, including their
relative source lines. The VIF debugger reads a 32-bit marker when the status
register is nonzero. It stops on marker `0x1234`, clears it and releases the
stall. The DMA handler checks the tag's IRQ bit and restarts the transfer for
tags other than REFE and END. Both handlers use the SDK interrupt exit.

Under the period utility's C compiler settings, all four VIF routines and all
four DMA routines reproduce the archive's instructions and relocations. Its
nine handler IDs start at -1 and its five state variables start at zero.
The game's DWARF retains all fourteen variables and the C++ callback name
`mwDbgVifHandler(int)`. MWLD discards all eight routines from the game.

Sony markers include `libkernl2430`, `libmc 2430`, `libcdvd 2420`, `libpad 2410`,
`libdma 2400`, `libsdr 2400`, and `libgraph2400`. They support a 2.4.x SDK family,
not one version for every library member.

Retail's symbol table keeps the compiler's own names for the literal objects it emits
(`@N`: strings, tables, aggregate images; 23,104 of them), and our linked ELF keeps ours
at the same addresses. N comes from one counter per unit that also numbers labels and
every temporary, so retail's N minus ours at a literal is how many more names retail's
compiler had made by then. An unnamed struct, union or enum uses one name when it is
parsed, a destructor defined in its class two, and the control flow of an inline or
in-class body its labels (an `if` two or three, a loop five) whether or not the function
is used. Named types, prototypes, typedefs and bodies without control flow use none; a
compiled function uses four and more.

Before the prefix was reconstructed, table units began at `@1` against retail's
`@663` in `spcchat` and `@1019` in `mailtbl`. System units began 630 to 660 names
higher in retail and most game units began 930 to 1,000 higher. This gave the
initial estimate of about 650 names from common headers and 300 from game headers.
The current prefix accounts for part of that gap. Within a unit the difference
changes wherever the two sources create different temporaries between two literals.

The debug records name ten headers that own functions (`eventarea.h`, `roottown.h`,
`fellow.h`, `entctrl.h`, `enemy.h`, `enesub.h`, `boss.h`, `bosseff.h`, `effect2.h`,
`uprollstr.h`) and give every class's data members and every function's return and
parameter types. They give neither member functions nor declaration order (types come
out in hash order). A class or function that several units use is declared once, in the
defining unit's header; private class copies and local prototypes in `.cpp` files are
left over from matching units one at a time. When merging one, take the types from the
records: a member recorded as returning `unsigned char` was declared `int` in some
callers to avoid a mask, and with the real type `!f()` needs none while `f() == 0` gets
one. Retail loading a call's argument before its receiver pointer means the call sat in
an inline function that took the argument as a parameter. A variable's record takes the
type of the first declaration its unit sees: `extern const ulong alphaBlendTbl[];` in
`system.h` would make `system.cpp` record its `[9]` definition as `[]`, so retail's
`system.cpp` and `syslayer.cpp` never saw the unsized declaration the five other users
spell. A caller's return type can matter too: `particle.cpp` needs `int RAD2DEG(float)`
where `calc.h`'s `short` adds a sign extension.

Both angle conversions have bodies in `calc.cpp`. MWCC retains out-of-line
copies of these inline functions for calls from other units. Their native
symbol bindings, addresses and instructions match retail. The GCC build
uses ordinary definitions so the same calls can link.

`ccGetDircChg` assigns the difference to `rd` and `d` inside its zero test, with the
early return on the same line: retail's row at +0xc runs through the test (+0x28) and
the return (+0x30). The final clamp and negation are one-line guards (rows at +0x14c and
+0x15c, none at +0x158 or +0x164). All 33 retail row addresses match.

`ccSetDist` reads `*ndp` into `nd` first and repeats the read in its difference test,
`if (d = td - *ndp)`, as `message.cpp` and `menu.cpp` assign in a test. The shared load
keeps `nd`'s row at +0x0 and the subtraction starts the test's row at +0x4, with none at
the compare (+0x8). All seven retail row addresses match.

`ccCheckCameraDeg` writes its range test with `ret = 1` on one line and `else ret = 0;`
on the next: retail's row at +0x114 runs through the assignment (+0x130) and the branch
(+0x134), and the `else` assignment starts its own row at +0x13c. All 18 retail row
addresses match.

Retail's line table gives the source line of every instruction. When one line covers a
loop, an auto-inlined callee and an assignment (`ccModelHitCheckQ`), it was one statement
that called an inline function, whose locals get no records. Two field copies on one line
were one structure assignment (`m_tempCur = m_CurPos` in `SubSetKanji`).

`ccBoss::CheckStageEffect` places its range guard and early return on one
line, followed immediately by the fade query. This reproduces every row
address and relative source line without changing instructions or debug
declarations.

`ccIBossEff::~ccIBossEff` is an empty destructor spelled `{}` on its declaration line in
`bosseff.h`, like the empty virtual bodies in `fellow.h` and `eventarea.h`. Retail's 84-byte
destructor has one row at +0x0 and none at the +0x40 epilogue, and both retail row
addresses match.

`ccEffectElement::~ccEffectElement` in `effect2.h` is spelled the same way: retail's
84-byte destructor has one row at +0x0 and none at the +0x40 epilogue, and both retail
row addresses match.

An inlined body takes the call's line, so a retail row that starts inside one of our calls
marks statements retail wrote in place (the vector divisions in `CamCtrl`, the disc camera
in the kyvia `CheckDiscMove`s, the list unlinking in `ccDeleteCmnd`, whose own `cmndt` then
carries the record, and the buffer setup in both stream requests). A row that starts at a
call, or at the compare after one, marks a value retail stored in a named local first
(`dd = ccHitCheckLM2(...);` before `if (dd != -1.0f)`, `b = saveData->GetSpcParam(...)`
before `EquipmentMenu`'s job switch); such locals are often the ones only retail records. A
float local eliminated this way is recorded at the frame size (`sp+0x120` in a 0x120-byte
frame). A pointer or integer recorded in `r2` that ours keeps in a register was assigned
from an inline accessor (`saveData->GetCircleCount()`, `GetTransparency()`, a `GetGold`
beside `menu.cpp`'s `SetGold`, `libccs.h`'s `GetChunk` for chunk lookups, a `NameLength`
beside `Digits`) or a conditional expression where ours has an if/else
(`texp`, `mlist`). The reverse also holds: when a copy and the local it copies share a
register, an if/else gives the record to the copy where a `?:` merges it (`sid` in
`EquipmentMenu`).

A retail-only local means retail assigned it and never read it: MWCC records no local
that is only declared. When retail's record also references a global ours does not
(`menuList`, `skillTbl`, `enemyTbl`), that dead read is the statement; a sibling that
assigns the same names gives the rest (`boss03`'s HP prologue in `ccBoss07::Affect`).
Such statements are kept under an `// Unused` comment.

Compare the whole retail and compiled local lists, not just the differing entries. The
list is reverse creation order, so it fixes each block's declaration order; a location
that stays with its list position while the names trade places means the source named
the roles the other way round (`count`/`cnt` in `ccBoss04::OnThinkExecPrediction`,
`thunder`/`tbl` in `ccThunderSummonsElement::Main`, `Z`/`Zrot` in `kyviaGomora::StartInit`).
Retail's records keep all of a function's locals in one block, so nesting shows only in
the order: a name recorded twice was declared in a second scope (a nested block or a
loop-scoped `for (int i ...)`, which may shadow a function-level one, as `v` does in
`ccBossEffStarDustFlash::_Generate`), and locals created after a block's own were
declared after that block, mid-function or straight after a `case` label
(`ItemDrawMenuDisp` in `ItemMenuDisp`'s layout, `BuyMenu`'s case-1 `i`). A float named
for one step (`v = (3000.0f - z) / 60.0f; z += v;`) keeps a frame-size record though the
optimizer forwards it. A float local retail records
at the frame size where ours holds a register was read in place by some uses: the spline
tangents read `localVal[i]` while the coefficients use `r0`, and `ccSetFogBlendColor`
tests `fogNear`/`fogFar` on the draw environment. A sibling overload that matches is
usually the spelling to copy (`ccSpadAlloc`, `GetBaseParam()`).

A hole in a recorded layout is alignment, not a member: `ccChunkName` (`char[30]`,
aligned 8) puts `ccEntry::clut` at 0x20, `ccEntry` at 0x28 in the gimmick and NPC tables,
and `ccBltGrpChunk` at size 0x38. A placeholder member for such a hole gets a record that
retail lacks; the vtable pointer and unnamed bit-fields are the only members without one.

A class that one unit uses can still belong to a header: the records place the empty
`ccBossEffEruption::Draw()` in `bosseff.h` although only `bosseff.cpp` uses the class,
so `bosseff.h` holds every boss-effect class. Declarations added to a shared header leave
the other units' code alone; inline function bodies do not, because later bodies' float
constants read what they leave behind. Constructors that only `bosseff.cpp` calls are
ordinary definitions next to their classes' other members.

A string literal is emitted once per unit, where the first function that uses it is
compiled, even when the link drops that function; a string stored in a local that is
never read is emitted too. So a string that sits ahead of its first linked user marks a
function that retail compiled there. In `bosseff` eight constructors are such functions
(`ANM_xx11wave`, used by `ccBossEffWave`'s, sits between `ccBossEffRefrectionLaser`'s
strings and `ccBossEffEnergyGrow2`'s): the `Create` functions at the end of the file
inline them, and the link dropped the copies. Three more first users belong to classes
that only retail's records still hold. The records of `bosseff.cpp` name fifteen types
that no linked code uses (`ccBossEffThunder` with an effect object, `ccBossEffNeedleShot`
with an object per needle, `ccBossEffSample`, `ccBossEffMeteo`, `ccBossEffPhotonShot`,
...); their functions are gone, and three labelled stand-ins keep the names they used
first in place. libcc3d's `~ccCam` is an inline whose copy retail places after the camera
methods; only code that takes its address emits it there, so a labelled stand-in with a
camera array does, its used `ccDebugCam*` parameter writing that retail type's record.

A unit's file-level record lists its variables, vtables and address-taken functions in
the order the compiler met them: a definition where it stands in the file, anything else
where compiled code first uses it. An inline body counts where it is expanded and an
unused static function where it is defined; an address in an initializer, a `sizeof` and
a discarded branch do not count. The sequence therefore places every definition among
the unit's functions (`lastRnd` ahead of `ccRandS`, a class's static members ahead of the
unit's tables, `tpcMsgN` after `tpcMsgN_01`), and names the unit that defines a variable:
`partyStrategy` is `party.cpp`'s and `strEffectStopFlag` `effect.cpp`'s. Each section
keeps definition order, so definitions of different sections change places without
moving data. Within a function the compiler meets references from the end of its code
back, and a function-local static gets no entry. An entry ahead of its first linked use
marks code compiled there that the link dropped: `personal.cpp`'s `ccAI` accept-line
functions, which `ChatMessageChatCmdAccept` inlines, sit around `ChatMessageAccept`,
and the out-of-line constructors of `ccGimRadiator` and `ccGimBoxRad` precede the
parameter tables their only callers pass.

The order also tells ordinary helpers from inline ones: an ordinary function that every
caller inlines still meets its references where it is defined, so `ccModel::CheckBoundingBox`
sits ahead of `ccEff::Draw`, `Data_Control`'s constructor and destructor after `SetLoadPar`,
and `InitCCSys`'s handler installers after `VSyncCallBack`. A constructor or destructor
meets its class's vtable, a destructor its own before its base's (met base first, as
`ccNoize`'s are). A static member is defined at the start of its class's code in the file
that owns it (`ccDrawPacket`'s in `sysdl.cpp`, `ccShadowPacket::root` where its methods
begin). A gap in retail's line table is where dropped code sat, and a labelled stand-in
there restores the references it met.

One retail row over several statements is an inlined call: its parameters and locals get
no record in the caller, while an ordinary helper still records their types where it is
defined. `mwLoadOverlay`'s header pointer is such a local, and its helper advances the
caller's address through a pointer, which keeps retail's register copy.

An entry at address 0 is a definition the link stripped because nothing used it, and
the link copy strips it again. A header's statics appear in every unit that includes the
header (`namemsg.h`, `kyviaGomora.h`). A stripped definition keeps its retail name and
type; when no unit's copy survives, its contents are unknown and it has no initializer.
A name listed twice, `static` and then external, is two objects: a local `extern` compiled
before the static definition stays external, as `boss08_b`'s in-class `HitBarrier` is,
and the functions that inline it meet that entry.

Statements at the top of a constructor, or inside a block, that repeat a class's
constructor are that constructor inlined: nine for `ENTRYAFTERIMAGE_T`, twenty-one for
`ccAnimateObject`. Use the class's constructor and declare a local object in the block
where the statements stood. The records list a function's locals in reverse textual
order with nested blocks flattened, and stack slots follow textual order, so when the
frame moves the other locals belong to their own blocks too
(`ccBoss06::OnThinkLightBall`). A member written first in a constructor body
(`ff.param = 0;` in `kyviaCore`) is a member constructed in the initializer list: members
construct in declaration order, so it has to go there before a later member can use its
own constructor.

When a unit drops a private class copy for the header's class and a float order changes,
make the unit's lists again; where the header is included no longer matters.

A local gets a record only if it survives to the back end. One the optimizer forwards
into its uses leaves none, nor does a bare declaration; one that is merged or dead is
recorded in `r2` (a float at `r29` plus the frame size). Reversing a function's list
gives the textual position of every declaration, so a local listed between two block
locals was declared between those blocks: at its point of use in a `case` body, in a
`for` header, or mid-function. When retail records a local that the source has and the
object lacks, respell its definition: a C-style cast for `static_cast`, two assignments
for one (`size = n * 4; size = (size + 15) & ~15;`), the call result held in the local
(`T* p = new T(...)`, `int count = actCount++;`), named constants (`n0 = 214;`), or an
accessor for a table load (`ccPartyManager.GetMemberChar(i)`). A merged local that nothing
reads held a call's result (`aws = anmw->AnimateForward();`, `flg = ccBossSkillDamage(...)`);
any dead store gives the same record, so take the call whose type and meaning fit the
name. A local we record and retail does not was an inline function's (the boss's seed
loops, a generator start) or a member read at each use, through an `int` accessor where the
member is narrower (`ccStreamLoadTbl::GetType()` in `DecodeThread`: a bare `short` read is
sign-extended again at its second test). Most merged locals point to an
accessor the class lacked (`GetPersonality()`, `GetType()`, `GetResult()`,
`GetMemberID(n)`, `GetTransparency()`): add it beside the class's other accessors and
keep each caller only where the object stays the same. Functions in a `.cpp` file that a
unit includes (`system.cpp`, `libccs.cpp`, `gamectrl.cpp`, `libcc3d.cpp`) are compared
under the including unit. Fix storage before order:
reordering alone moves registers where the accessor is still missing. A local that retail
records merged (`r2`) where ours keeps a register usually took its value from an inline
function's return: `ccSpadAlloc` for scratchpad structures, `ccLayer::GetActive()`,
`ccChar::GetCondition()` and `GetCmndLink()`, `ccTscb::GetLink()` for the thread list,
`ccThStaffRollCtrl::LineTbl()` for the staff-roll lines. The reverse, a merged local in ours
that retail keeps in a register, means our helper returns the value: retail wrote the local
by reference (`IconX(px, x)` in the town `DrawMap`s, which also gives `px` the extra cost
that breaks its spill tie with `py`) or in a separate step (`lip++; llp = (ulong*)lip;` in
`ccEnemyL::animColor`, where `llp = (ulong*)(lip + 1)` lets the optimizer substitute `lip`).

`ccWakeAllThread` assigns the next link inside the null guard of its infinite
loop. A `while` traversal changes the branch layout; the combined guard in
the existing `for` loop preserves instructions and reproduces every row
address and relative source line.

`ccSleepThread` tests the caller's thread ID and the no-sleep mask bit in
nested `if`s and writes the sleep sequence in place: set the waiting bit,
call `SleepThread`, clear the bit. Retail's rows start at both mask writes
and at the kernel call inside what our `ccTscb::Sleep()` expansion covered,
and an inlined body takes the call's line. All ten retail row addresses match.

`ccSleepAllThread` and `ccSleepNoSleepThread` write the same sequence in
place after looking up the current thread, reproducing all fourteen and
fifteen retail row addresses.

`ccCheckThreadMoving` and `ccCheckThreadMovingName` assign the list head to
`tscb` before testing it, giving the load and the null branch separate rows.
All eleven and thirteen retail row addresses match. In all five functions
instructions, data and function records are unchanged, and relative
source-line spacing still differs. The unit's type-entry and type-definition
ordered subsequences each gain one; exact type positions are unchanged.

The thread constructor stores `size` in its own statement and passes
`s + 0x400` to `ccMalloc`, giving the call its own retail row; the repeated
sum reuses the stored register, where passing `size` reloads the member. All
nineteen retail row addresses match.

`ccTscb::Breath` writes the sleep sequence in place in both loops: retail has
rows at the kernel call and at the bit clear inside each of our two `Sleep()`
expansions. All thirteen retail row addresses match. `ccBreathThread` writes
the same sequence after its search, where retail also has those two rows, and
assigns the list head before a `while` traversal, which gives the loop's entry
branch its own row. Its inlined `Breath` keeps the single row retail records.
All thirteen retail row addresses match.

`ccDeleteThread` and `ccDeleteAllThread` test the no-delete mask bit and the
delete flag in nested `if`s, with the flag write on its guard's row, and
write the sleep sequence in place, where retail has rows at all three steps
inside our `Sleep()` expansion. `ccDeleteThread` nests its thread-ID test as
`ccSleepThread` does; `ccDeleteAllThread` assigns the next link inside its
null guard as `ccWakeAllThread` does. All ten and thirteen retail row
addresses match. In these five functions instructions, data and function
records are unchanged, and relative source-line spacing still differs. The
unit's type-entry and type-definition ordered subsequences each lose one,
while one more type entry and one more definition keep their retail index.

`ccThControl` advances a deleting thread through the file-local inline
`AdvanceDelete`, which increments a nonzero delete stage and returns the
reloaded stage. Retail records a single row from the stage test through the
reloaded zero test, which marks one inlined call; the helper's name is
inferred. The start-request branch closes with `} else {`: retail has no row
at that label, which our `continue` gave the closing brace. The stage-three
`else if` shares the stage-two block's `}` line, the two callback calls share
their guards' rows, and the link fetch sits in its null guard as in
`ccWakeAllThread`. All thirty retail row addresses match, completing the
unit's line tables. Instructions, data and function records are unchanged;
relative source-line spacing still differs.

A sibling class's accessor is often the missing one (`kyviaCore::GetGomoraTbl()` after
`ccBoss08_c::GetEyeTbl()`), as is a helper the file already has (`StartTableGenerator` in
`effOpenTrapBox`). A parameter type that needs a conversion gives its argument a temporary,
so the caller's copy merges: `ccAISystem::SearchQueued(unsigned int)`, typed like its sibling
`SearchHistoryMessage`, gives `CheckSolution`'s `nm`/`nm2` their records.
A record in the register of a value derived from the local names that value: SetIDOL's `id`
is the edit ID's number part, written back by `ItemCodeFromEditID(roomdata->itemID, id)`;
RequestStrPlayGH's `outTbl` and `offset` come back from `GetAfterArea` the same way.
A field or dungeon AI executing a queued skill passes `chatCmdSkill` and
`targetPtr` to `UseSkill`. Both callers keep its status in their existing `n`
through `UseCommandSkill`. This recovers the full `ActInField` function record
and removes the extra `result` local from `ActInDungeon`. Both retain their
instructions and line addresses. The helper name is inferred.

After `Reconnoiter` succeeds, both AI routines check charm or confusion,
party membership and strategy before switching to follow behavior. Stopping
movement writes `moveFlag` and `runFlag` separately. The walking message uses
the same sender and receiver ID across the call to `rand`. Field AI reads
the body pointer from the AI object when it sends the message. Dungeon AI
passes the body it captured on entry. The shared helper's name and signature
are inferred. Together these changes recover all 180 field and 216 dungeon
line addresses, with all 2,644 instruction words identical to retail.

The AI's `SysMsgEntry` and `SysMsgWithdrawal` wrappers, `ccThAISystemDelete`,
`ccAISysMsgEntry` and `ccAISysMsgDeleteDelay` each put an empty line between
the opening brace and the first statement. Each complete line table
reproduces the retail row addresses, columns and relative source lines.

`ccAISysMsgSend` and `ccAISysMsgSendP` separate the name and payload fields
from the sender, receiver, priority and delivery time. Both helpers reproduce
their complete relative line tables, including the gap after the opening brace.

`ccAI::DirectionOfTarget`, `SetTargetPosDirc` and `CheckEyeLineToTarget`
also reproduce their complete relative line tables. The direction helper's
nested `else` shares the preceding closing brace; the vector setup and
return retain the spacing recorded in retail.

`ccAI::SetGoalPos` separates the two navigation cases, and
`SysMsgFromMeToMe` separates the sender-ID setup from the send call. Both
functions reproduce every retail row address, column and relative source line.

In `ActInDungeon`, the code keeps the body in `$s1` and its condition in
`$s0`. MWCC merges the virtual register for the named `bp` with a temporary
before register coloring. Its debugger entry still refers to the unused
virtual register and records `$v0`. Retail records `bp` in `$s1`.
Reading the initial condition through `bp->GetCondition()` exchanges the two
saved registers in 81 of the 1,382 instructions. MWCC still records `bp`
in `$v0`. Both builds emit the same 216 line rows.

A merged `flag` holding an extern call's result came through an inline (SetDoor's
`CheckActiveDoor`); ccSoilSummonsElement's `speed` uses the file's `ElementSpeedX`.

Retail records no locals or parameters of an inline, so a block of locals only ours records
was usually an inline's body. Its arguments evaluate right to left; when retail evaluates in
statement order, the values were computed inside the inline, whose locals may need reverse
declaration to take retail's registers (`ccPGuso::JudgeGrowth`, `SoilBurst`). A value
retail keeps across calls without a name was an inline's parameter (ccModel::Duplicate's old
bounding box). Locals that only feed one call's arguments belong
to a helper: ccPuccigusoExit's zero offsets are the
locals of a by-reference `FadeScreen(fd, ...)`, whose `stale_hascall` list moves into its body.
A `?:` into a local merges it (`tmp = x < 0 ? (short)-x : x`); an if/else keeps its record:
SetDoor's `minA = 0;` ahead of an if/else that stores 0 again gives retail's empty then-arm.
A local tested in a condition (`(data = material)`) keeps its own register, while a copy made
inside the block (`if (material) { data = material; ...`) merges as in `ccMmat::Duplicate`.
Literal arguments retail recorded through locals were assigned in the argument list
(`ccBossEffNeedleCreate(npos, 0.0f, v = 50.0f, vr = 0.3f, ...)`); assigning them first
loads those literals ahead of the call's own. In effects 7 and 171,
`ccEffect::Main` calculates the zoom factor in `sc` before applying it to the
scale vector. The two applications recover individual retail line entries at
offsets 0x550 and 0x5C8. All 304 parameter and local records in the function
now match in order, type and location.

Locals that inline assembly reads are recorded in `r2` when they are operands of a
GCC-style `__asm__` statement; an MWCC `asm {}` block that names them gives them registers,
with the same code. Retail used the statement, written as `ccMorpher::Modify` writes it
(one string, `;` separators, `$` registers): `_ccCheckBoundingBoxEx`, and
`ccCoord::_SetLWMatrix`, which passes `this` as an operand its template never names.
`(int)` casts on a parameter at every compare stand for a signed local copy of it:
`ccModelDmaTag_Set*` count `num = vertexNum` down and clamp each block into `n`, so `num`
merges with the parameter (`r2`) and the forwarded clamp leaves no record. A merged record
also comes from a test that reads the source rather than the copy: `if (eff && ...)` after
`ep = (ccEffect*)eff`, `if (i % 8 == 0)` ahead of `n1 = i % 8`, `CheckUsableItem(m = ...)`,
`&param` where the code has an alias `setP = this`. A merged local that only retail records
and that shares a callee's parameter name held that argument (`s = ...; _Entry(s);`). A list
walk recorded merged is `GetCmndLink()`; with it the declarations often take the reverse of
our order, and only the two together keep the code. The same holds where a dead store gave
such a local its record: when the local shares a same-typed callee parameter's name, the
argument stored in it (`x = 221; font->SetPos(x, y);`) gives the record with identical code.

Type records compare local classes by member name too (`ccSetColor`'s scratch `S` holds
`ivec` and `fvec`). MSL saw newlib 1.8's `_reent`, with a 32-bit `_rand_next` first and
0x2EC bytes, so its directory compiles with `-DNEWLIB_1_8`. A type that only our unit
records came from a static helper's out-of-line copy where retail's helper was `inline`
(`ccAnmCtrlRotLiner_Init`).

A `static inline` helper that several units repeat is a class member written out per
unit: `SetScale(sprite, x, y)` is `sprite->SetDrawSize(x, y)`. Call the member and delete
the helper wherever the object is unchanged. A value-first helper (`SetForbid(1, menu)`)
stands for a member call, which evaluates the object before the arguments; a
pointer-first helper evaluates the arguments first, and the sites that depend on that
keep it. A new member must not take the name of a helper that some unit still defines:
that unit's code changes whatever the member's spelling or position. Add members one at
a time and compile every unit that includes the header; one in ten disturbs an unrelated
float order and needs another spelling or has to wait.

## References

- [PaRappa 2](https://github.com/parappadev/parappa2/tree/45694de3b6ed8d8bb0514e27bcaf091198698faf): Splat/Ninja structure and assembly macros.
- [3s-decomp](https://github.com/crowded-street/3s-decomp/blob/main/tools/lcf/generate_lcf.py) and [mh1j](https://github.com/2Tie/mh1j/blob/main/tools/lcf/generate_lcf.py): LCF generation from Splat entries and overlay headers.
- [SPPS](https://github.com/Daniel-McCarthy/SPPS/blob/main/Makefile) and [memory-of-alessa](https://github.com/dreamingmoths/memory-of-alessa/blob/main/Makefile): native MWLD integration.

Progress includes SDK code that PaRappa excludes, so percentages are not directly comparable.

## Firefly motion reconstruction

`source/fractal` reconstructs the firefly effects and natural-spline helpers.
The spline advances its integer frame by a float step, wraps to key zero after
the last key, and evaluates the current cubic segment. The firefly retains a
position trail and spawns short-lived child effects with randomized directions.
Signed random temporaries in the motion routines differ from the unsigned
conversion used to choose a new base position.

The stream/name overload of `ccEff`'s constructor is inferred. It performs the
stream lookup before initializing the effect. Its inline boundary preserves the
argument evaluation order at the two allocations in `FIREFLY2::Move`; flattening
the lookup into the caller changes the stream/name load order. The declaration
is scoped to this unit to preserve compiler state in other units. Recursive child
destruction uses the verified inline-depth setting above.

## World initialization reconstruction

`WORLD_MAN::GO` reconstructs layer allocation, town and field selection, dungeon
generation, and shadow setup. The inferred four-argument `ccLayer::SetFrame`
overload centers its view at half its dimensions. The shadow setters and
`ccDrawEnv::SetShadowPacket` preserve receiver evaluation before stores and
buffer-address calculation. Their names are inferred from the fields.

The invalid event-area case uses `ccHalt`, retaining the trap's explicit `nop`.
Compiled small BSS owns `worldman`, `randcnt`, and the local fog initialization
state. `worldman`'s `new WORLD_MAN` initializer produces `__sinit_world_man.cpp`.

## Shadow normal reconstruction

Four shadow packet builders initialize a DMA NEXT tag and prepend that single
tag to the drawing list. One inline operation reproduces all 441 retail line
addresses across `SetShadowGSReg`, `TransFrameBuffer`, `TransShadowTex` and
`FillShadowBuff`. Each packet starts with its DMA tag. Passing the packet
address as the tag pointer also reproduces the register used to read the tag's
quadword count. The helper name is inferred.

`ccShadowModel::Draw` allocates its `Spad01` work area through `ccSpadAlloc`.
The packet and view accessors, the typed transfer-packet allocation and the
bounding-box near-clip accessor reproduce the compiler's recorded locations for
the draw parameters and locals. The names of these four inlines are inferred.
The shadow-packet lookup and transfer-packet allocation each share a source line
with their null check. All 1,712 instruction bytes and all 207 retail row addresses match.

`SetShadowNormal2` uses the retail `Spad00` scratchpad layout. The helper
subtracts the first vertex from the other two, forms an integer cross product,
and normalizes it to find an existing direction whose dot product exceeds
`0.99609375f`. New directions retain the integer normal and a floating-point
copy scaled by `1 / 16777216`; the latter comes from VU0 `vitof12` followed by
division by 4096. Its fourth component is cleared after conversion.

The inferred integer-vector cross-product helper computes three 64-bit components
before writing its output, allowing in-place use. The in-function VU conversion
inhibits Global CSE; moving it into an inline helper changes widening multiplication
and loop induction. The caller's local names, types, order, and debug locations
match retail.

`DecodeShadowModel` computes the polygon count once. It uses `pNum` to size
the tables and `cnt` as the bound for the polygon loop. Both the polygon and
normal-copy loops use `i`. The side-edge block is nested inside the polygon
packet block after `sv0`'s declaration. Advancing the packet cursor `dp`
through the side header gives `sv0` and `sv1` their typed views. These
inferred roles reproduce the retail `r2` locations for both pointers and
`cnt`, and the complete function record agrees with retail.

`ccStream::Decode_Shadow` uses `GetChunkIndex` for the current entry and
the engine's assembly halt when the default layer table is missing. This
recovers the retail local names and removes two extra line rows. Its
`chunk` location still differs.

## Shiftability

The images match at retail addresses and relink consistently when shifted; behaviour
after a shift is untested on hardware.
The retail ELF keeps MWLD's relocation records for all five images (`.relmain`,
`.relgcmn.prg`, and so on). They say which words and instruction fields are
addresses, and of which symbol; MWLD omits only the references to symbols that
its linker script defines. A layout change is checked by padding one image,
relinking, and comparing every record's site with its target's new address.
This does not establish runtime correctness.

The LCF places every overlay with `ORIGIN = AFTER(main)` and the heap after all
five images, which reproduces retail's empty `heap` section; `_end` belongs to it.
The LCF writes retail's `_overlay_group_addresses` itself: main's address, then the
overlays' (`_gcmn_segment_start`), which `mother` reads; `__data_end` follows it.
Main's `_fbss` starts its small BSS at a 128-byte boundary. Growing the final
small-data input by four bytes and exchanging the first two heap variables in a
trial link kept the startup clear at `_fbss`. The symbol `__bss_start` follows
small BSS, before the argument block's alignment.

Three SDK object boundaries also affect relocation targets. The kernel syscall
assembly owns the 16-byte library marker, the MPEG decoder references the
default quantization matrices externally, and the sound RPC client references a
separate callback-data object. The MPEG archive places the matrices in `var.o`,
immediately after the default callbacks' object. In a trial link, the marker grew by 16 bytes,
the matrices exchanged places and two sound interrupt variables exchanged
places. The three unchanged consumer objects resolved all eight moved addresses.

Main is split without the overlays' symbols, so its assembly-owned vtables and
small data for overlay units would hold overlay addresses as numbers.
`main.reloc_addrs.txt` reproduces those retail `R_MIPS_32` records by name. A
word that retail does not relocate takes `MIPS_NONE` instead: short strings,
colors, and TLB entries can read as addresses.

An earlier check padded main by 0x100 ahead of `system/main.cpp` and verified
113,230 EE relocation sites across the five images. It covered words, jumps,
GP-relative offsets and HI16/LO16 pairs by pairing each low half with the `lui`
that writes its base register. The ten VU addresses from `ccInitDL.dsm` stayed fixed.

A second check inserted 64 KiB directly after `_root` and compared all five
rebuilt images against all 125,833 relocation entries in the retail ELF. All
entries passed, including ten VU address records and 44 references with undefined
retail symbol slots. The check also covered 66 linker boundary symbols, the overlay
headers and 17 address fields that have no retail relocation. Every changed byte
outside the inserted padding was accounted for. Relinking the same objects checked
26,386 DWARF PC bounds, 7,029 storage addresses, 991 stripped locations at zero,
every row in all 4,397 line tables and all 4,519 catalog entries.

A 32 KiB shift at the same point also verifies low address halves and the carry
into their paired high halves. All 125,833 retail relocation sites passed.
Of those, 107,596 changed value, including 12,859 low halves and 5,876 high
halves. Outside the relocation tables, the check resolved both instructions
in fifteen linker-boundary address pairs and two standalone pointer words.
All five images, their headers, the debug addresses and the catalogs moved as
expected.

Four independent relinks inserted a gap after the text-start symbol of one
overlay at a time, with all five load addresses fixed. TOPPAGE, DEMO and GCMN
each grew by 128 bytes. DESKTOP grew by 256 bytes. Each control first rebuilt
the unshifted ELF and five images byte for byte from the same 425 input objects.
All 125,833 relocation sites, every symbol and linker boundary, and every byte
in the five images followed the selected layout. Four distinct functions
share address `0x400880`, one per overlay. Only the function in the selected
overlay moved. Growing GCMN moved the heap start and `_end` from `0x730600`
to `0x730680`. The other three cases preserved both addresses. Each relink also
verified 26,386 debug PC fields, 8,020 storage locations, every row in the
4,397 line tables and all 4,519 catalog entries against their owning images.

The order of relocations also records where MWCC encountered initialized data.
For example, `bossFunc` follows `ccSetFileListBoss`, and `StreamDemoFuncTbl`
precedes `ccInitStreamDemoThread`. These positions let the compiler emit the
table references on the correct side of the neighboring functions. The CD/DVD
library shares three semaphore IDs between command handlers, an interrupt
callback and a worker thread. Declaring the IDs volatile makes EE GCC emit the
address fixups for each semaphore load in SDK order. The assembler schedules
the loads into the same branch delay slots. The compiled sections and relocation
sequences agree with the corresponding objects in the Sony SDK archive. All
35,752 main relocations and all four overlay sequences now match retail order.

Nineteen SDK helpers have file-local linkage both in the game and in the
corresponding Sony archive members. They include the controller RPC helpers,
kernel initialization routines and VIF, VU and IPU register helpers. Three
desktop menu callbacks are also file-local. Their addresses, sizes and
relocation targets agree across the five linked images.

The file directories hold a 32-byte inline filename and three integers per entry.
Voice directories hold pairs of offsets and sizes. Declaring those tables
pointer-free in Splat, and declaring the fountain equipment lists as signed
shorts, removes 279 inferred pointers from the disassembly. The ten pointers in
the fountain list directory still resolve to their respective lists.

The movie, music and wallpaper lists all end at a title spelled `"NULL"`.
Their readers compare all five bytes, including the string terminator.
Movies 24 through 31 store three NUL-separated caption strings. The media
player displays the first two. The music list always adds `Original 01`
after the unlocked tracks.

The retail symbol sizes distinguish the end of a string literal from alignment
between literals. Item and equipment help contains three NUL-terminated lines,
including empty ones. Mail and bulletin-board bodies explicitly terminate the
last counted line. Short labels such as `YES` use the implicit C terminator.
The menu reads three lines from item and equipment help, and the mail reader
advances through the counted lines with `strchr`. Restoring those boundaries
places all 23,104 compiler-generated literal objects at their retail addresses
with their retail sizes.

The January 2002 MWLD reproduces the retail overlay debug format. `_gp`, overlay headers,
initializer table starts, the empty exception table and the overlay address table are
layout-derived. The initializer tables use compiler-owned `.ctor` entries, with each
table's start and end derived from the first and last selected entries; layout padding
supplies the trailing zero words.
Keep unknown references fatal and check every image byte.

The six `sdk/libkernl/cache` cache functions use EE GCC 2.9. Small inline wrappers
express cache operations, `sync`, and CP0 tag reads; the index loops and
inclusive physical-address checks remain C. Each 64-byte index visits both
cache ways. The interrupt-safe entry points preserve the original interrupt
enable state, while the `i` variants only align the endpoints and tail-call
the cache loop. Compiler-only objects match all six functions without assembly
fallbacks.

`sdk/libkernl/tlbtrap.s` contains the native TLB and debug exception handlers.
The 4 KiB handler stack ends at `hstack`. The saved registers start at the same
address under the name `EEREG`. The saved exception PC occupies four bytes.
The object's 860 text bytes, 4,652 BSS bytes, alignments and all 56 relocation
sites and targets match the SDK archive. `_xlaunch` is a global, zero-size
object symbol at text offset `0x100`. The two instructions that set the
exception return address refer to the local text section at that offset.
`tlbfunc.c` owns the handler pointers, three TLB entry tables and `TLBInfo`.
The kernel patch images `srcfile`, `eenull`, `tlbsrc` and `osdsrc` are static
byte arrays. Each is linked for its own kernel address.
The native exception handlers are excluded from C/C++ code progress.

`sdk/libm/cos.c` and `sdk/libm/sin.c` restore the double-precision fdlibm wrappers,
including the nonfinite `x - x` path and the reduced-angle quadrant dispatch.
Their EE GCC 2.96 output needs the newlib profile's older assembler to preserve the retail helper-call delay slots. Both sources use
the original scoped high-word macro and ordinary double arithmetic; neither has
assembly fallbacks.

`sdk/libc/std.c` restores the six newlib FILE initialization/allocation functions
with EE GCC 2.96. The private `std` helper installs the existing stream
callbacks; `__sfmoreglue` allocates four-record batches for `__sfp`, and cleanup
walks the streams through `fflush`. The typed m2c result agrees with newlib
1.9.0's [`findfp.c`](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdio/findfp.c).
This software was developed by the University of California, Berkeley; its
redistribution terms remain in `licenses/BSD-UC-1990.txt`. All six compiler-only
functions match without assembly fallbacks.

`__fpcmp_parts_d` uses the libgcc classification predicates.
Its paired-infinity and paired-zero checks precede the individual-operand
checks, as in [GCC's fp-bit comparator](https://github.com/gcc-mirror/gcc/blob/releases/gcc-2.95.3/gcc/config/fp-bit.c#L1059).
That control flow preserves separate conditional moves for infinity and zero
results. EE GCC 2.96 matches the complete function. The original source retains
GCC's notice and runtime linking exception; GPL text is in
`licenses/GPL-2.0.txt`.

`sdk/libc/__smakebuf.c` restores newlib's stream-buffer allocation and terminal
line-buffering path with EE GCC 2.96. `newlib_stat.h` follows the non-SVR4
[newlib stat layout](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/include/sys/stat.h),
with the [underlying types](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/include/sys/types.h)
using 64-bit EE `long` for file sizes, times, and block fields. Its `0x68`-byte
extent and mode at `0x4` reproduce the retail stack frame and access. Retail
uses the fixed `BUFSIZ`/block size of 1024 rather than `HAVE_BLKSIZE` handling.
The [original makebuf source](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdio/makebuf.c)
was developed by the University of California, Berkeley; redistribution terms
remain in `licenses/BSD-UC-1990.txt`.

`sceGsExecLoadImage` uses EE GCC 2.9 and the existing typed GS packet layout.
It submits six setup quadwords before the image data described by
`giftag1.NLOOP`. Both DMA waits share one timeout counter; the image transfer
itself remains asynchronous. Restored C GS register records mirror the existing
C++ declarations. The timeout string is owned by this unit's compiled rodata,
and scratchpad DMA addresses retain the retail low-address mask and SPR flag.

`sdk/libgraph/sceGsSetDefLoadImage.c` matches with EE GCC 2.9. The pixel-format switch
computes quadword counts for 32-, 24-, 16-, 8-, and 4-bit transfers;
unsupported formats retain the retail zero count. The initializer uses typed
GIF tag fields and GS register packing macros, then synchronizes before
returning the six-quadword packet size. Writing the packet in memory order,
the image tag last and each address after its register value, fixes
short-parameter conversion order, register allocation, and tag-store
scheduling. The switch table and size-error string link from C.

`sdk/libgraph/sceGsResetGraph.c` restores the reset/mode-change switch and
`sceGsGetGParam` with EE GCC 2.9. The latter owns its initialized, aligned
function-local `gp` record, emitted as the retail `gp.6`; the data is linked
from C with no absolute alias. Full reset masks GS interrupts, removes an
installed VSync callback, and updates the CRT mode. Mode 1 only writes the GS
flush bit, while mode 5 updates parameters and CRT mode without resetting the
GS. The kernel declarations follow the PS2SDK interfaces for `SetGsCrt` and
64-bit `GsPutIMR`. Both compiler-only functions match without fallbacks.

`sdk/libgraph/sceGsSetDefDrawEnv.c` restores the eight-quadword drawing environment
with EE GCC 2.9. The C header mirrors the existing primitive-mode,
color-clamp, and dithering bitfields, preserving their unused bits on updates.
Frame, Z-buffer, scissor, test, and XY offset packing use the original GS
macros. The typed short return from `sceGszbufaddr` and short half-dimensions
preserve the retail sign extensions before 64-bit register packing. The
compiler-only function matches without assembly fallbacks.

`sdk/libkernl/klib.s` restores the 138 native kernel syscall gates as an
ordered `EE_SYSCALL` table. Every gate loads its signed selector into `v1`,
executes `syscall`, and returns through the original `jr ra`/`nop` sequence
without changing the argument/result ABI. The patched alarm selectors (`0xFC`,
`0xFD`, `-0xFE`, `-0xFF`), duplicate-selector gates, and existing RFU names
remain unchanged. Typed m2c identifies the syscall as unsupported, so the
gates stay native source with no C/C++ progress credit.

`sdk/libkernl/intr.c` restores the 14 interrupt-control/alarm functions
with EE GCC 2.9. CP0 status reads and `sync` remain hardware primitives;
ordinary wrappers preserve the previous EIE state and the syscall result.
The four private setup/copy gates retain their actual register-bound ABI,
and the host `SysEntry` table owns a relocatable pointer to its private `kCopy`.
Declaring that table just after `kCopy` reproduces the SDK's symbol order.
The game also links the 16-byte `QueryIntrContext` routine at the beginning
of this object. Compiling the same source without that routine reproduces
the complete 6,908-byte `intr.o` in the SDK 2.4.2 archive, including ECOFF.

`intr.c` owns the alarm patch images as byte arrays: `srcfile` is
copied to kernel address `0x80076000`, and `eenull` to `0x82000`. Their kernel
addresses belong to those separate images, so the arrays carry no relocations.
`InitAlarm` preserves the retail Timer 3 mode-bit `0x100` check, cache flushes,
and dynamic syscall-handler installation. All 14 compiler-only functions match
without fallbacks.

`dpdiv` uses libgcc's inline `_fpdiv_parts` and NaN accessor.
The typed m2c flow agrees with fp-bit's classification,
sign/exponent handling, bitwise quotient construction, and remainder-aware
guard-byte rounding. The NaN accessor refers to `__thenan_df`,
which is linked from its own data module.

`sdk/libdev/devvif0.c` restores all eight VIF0 control functions with the
Sony profile. The local `Vif0Condition`
layout is inferred from register reads and stores, rather than a recovered
DWARF type name. It retains the cycle read before the sync-state check and
the mixed word/halfword/byte snapshot fields. FIFO submission uses the retail
signed decrement loop and returns the quadwords written when the retail
status-bit check stops submission; error setup returns the value retained in
`v0`. Local interface declarations avoid shared-header MWCC state changes. All
eight compiler-only functions match without fallbacks.

`sdk/libc/_init_signal_r.c` restores all eight newlib signal functions with EE GCC
2.96. Typed function-pointer array indexing replaces m2c's inferred byte-offset
arithmetic; callbacks take one signal argument. The 32-entry allocation,
invalid-signal errno handling, sentinel results, and reset-to-default before
callbacks agree with [newlib's signal implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/signal/signal.c),
originally by G. Haley. GCC reverses the source's forward initialization loop
into the descending retail stores. Interface declarations remain local to this
C unit. All eight compiler-only functions match without fallbacks.

`sdk/libkernl/iopheap.c` restores the six IOP heap RPC functions with EE GCC
2.9. The requests retain the size/mode/address word order and the load request's
252-byte, explicitly terminated filename. The binding retry uses an empty
countdown loop; the compiler inserts its retail pipeline-delay NOPs. Splat's
inferred `D_FFFFF` address is a counter constant, so symbol metadata suppresses
that false relocation. The RPC client, request and reply buffers, load request
and initialized binding flag are file-local. The four uninitialized objects
retain their 64-byte alignment. EE GCC emits each as a local BSS symbol with
the zero size field present in retail.

`sdk/libdev/devvu0.c` restores the thirteen VU0 control functions with
EE GCC 2.9. Local COP2 accessors implement the control-register operations.
The condition getter leaves the vector-register area unchanged; its distinct
COP2 reads share one C temporary. The setter keeps a separate vector-area
pointer and restores each vector register through its own load primitive before
writing the control and integer registers through a shared temporary. This
preserves both saved base pointers without binding C locals to hardware registers.
The inferred condition record has a 16-byte-aligned vector area, six control
words at `0x200`, and 16 halfwords at `0x218`. The pause switch owns its compiled
jump table in rodata.

`sdk/libipu/libipu.c` restores five IPU DMA-control functions with EE GCC 2.9.
The channel-control writers disable CPU interrupts, suspend DMA through the
separate enable read/write registers, update CHCR, clear the suspend bit, and
reenable interrupts. Stop/restart preserve the existing `sceIpuDmaEnv` layout;
restart rewinds input MADR and increases QWC by the buffered quadwords recorded
in IPU_BP before restoring the bit position. Declaring the adjusted MADR before
QWC preserves the restart routine's temporary allocation. `sceIpuSync` retains
its unused timeout argument and its blocking/polling mode distinction. All five
compiler-only functions match without fallbacks.

`sdk/libm/scalbn.c` restores double-precision exponent scaling with the newlib
profile, including subnormal normalization, signed overflow and
underflow, and NaN/infinity propagation. Typed m2c uses integer bit patterns for
the soft-double call ABI; the source restores the double signature and IEEE
word macros. The unit owns newlib's four private constants `two54`, `twom54`,
`huge`, and `tiny`, followed by retail's two-entry constant pool. The compiler
emits both pooled copies and the relocatable loads from the decimal constants
in [fdlibm's scaling routine](https://netlib.org/fdlibm/s_scalbn.c).

`sdk/libipu/ipuinit.c` restores IPU initialization and its private channel-control
writer with EE GCC 2.9. Typed m2c recovers the command/poll sequence and FIFO
uploads. The two quadword tables `iqval` and `vqval` are local to this file.
Their alignment and mutable-data placement match the archive. Volatile table
reads preserve the retail reload before every FIFO submission, including four
reads of the flat non-intra matrix. A word/quadword
union initializes those tables without unsupported 128-bit constant arithmetic.
Its data opens with the `PsIIlibipu` marker. The kernel syscall object exports
`__ps2_klibinfo__`, which `_lf_bind` and `_sceFsIobSemaMK` read.
An explicit YAML pad preserves the zero-filled `0x30` bytes before the syscall
block. Both compiler-only functions match without fallbacks.

`sdk/libcdvd/sceCdRead.c` restores asynchronous read RPC submission with the Sony
profile. Typed m2c supplies the 24-byte request layout,
mode flags, cache writebacks, callback-state updates, and failure semaphore
release. A typed view covers the shared 4096-byte command buffer's request
prefix without migrating its ownership. Sector patterns 1 and 2 select
2328 and 2340 bytes; other values use 2048.

The read-mode and failure semaphore accesses use volatile views of the
shared globals. This preserves the common format-switch load and orders
the semaphore-ID read after both callback flags are cleared, as retail
does; their storage declarations remain unchanged. The profile's assembler
places the semaphore load in the call delay slot. `scePrintf` retains its
void SDK interface. Compiler-only code matches all 480 bytes, and the two
private diagnostics are compiler-owned.

`sdk/libgraph/sceGsSetDefDBuff.c` restores double-buffer environment setup with EE GCC
2.9. Typed m2c recovers the two display/draw environments, optional clear packets,
GIF-tag fields, and mode-dependent second framebuffer offset. The C frame record
exposes the existing C++ FBP/FBW/PSM/FBMSK bitfields alongside its packed-word
view. Assigning each GIF tag's fields together preserves retail temporary
allocation; the second display FBP is assigned before the first draw FBP.
The existing integer API is retained, but retail leaves its return value
unspecified. Compiler-only code matches without fallbacks.

`sdk/libm/__ieee754_fmodf.c` matches with EE GCC 2.96 and the `ee-gcc2.9-991111`
assembler, which preserves the FPU-transfer delay. It follows the
[newlib float implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/ef_fmod.c)
with the later `FLT_UWORD_*` classification for an EE float unit without
denormals or infinities: zero and subnormal divisors are rejected first, the
nonfinite checks fold away, and the dead subnormal `ilogb` loops still keep
retail's exponent-instruction ordering. Retail omits the final `x *= one`, but
the unused `one` remains in the unit's rodata before the signed-zero table.
The Sun notice and Ian Lance Taylor conversion attribution are retained.

`sdk/libkernl/iopreset.c` links the IOP reset, two status queries, and reboot
command builder from C with EE GCC 2.9. Typed m2c supplies the reset packet,
DMA descriptor, register handshake, status queries, and reboot command construction. The packet model covers only the known
`0x68`-byte prefix; the larger BSS allocation and its following region remain
assembly. Its explicit assembler-safe reference avoids binding to another SDK
member's `rdata`. The reset copy is counted and does not append a NUL. Reboot
reserves space for `rom0:UDNL ` and the terminator, so its 80-byte command
accepts image arguments up to 69 bytes. The three low-level functions match in
compiler-only and placeholder comparisons. Reboot's capacity expression adds
the prefix size to the scan-end address before subtracting the original
address. This unsigned address-distance association keeps the invariant
subtraction before the scan and retains both loop exits; the usual
`(end - img) + size` form moves the addition after the loop. The expression
is labeled `FAKEMATCH` because the original spelling is unknown. Reboot's
compiler-only comparison is exact and owns the compiled prefix and error
message. The reset function's 64-byte-aligned static `rdata` packet is the
unit's compiled BSS, and all image hashes pass. No function
fallbacks remain. Link staging removes unused empty sections from compiler
objects as well as assembly objects: the now-complete unit otherwise leaves
an empty `.bss` section that MWLD rejects. Raw objects remain untouched.

`sdk/libkernl/glue.c` restores sixteen terminal, VSync, heap-growth, and
syscall-shim functions. Typed m2c recovers lazy TTY initialization, supported
descriptors, error results, and the interrupt-preserving heap update. The
VSync flag and 64-bit timestamp are volatile interrupt mailboxes; this keeps
the final timestamp read after interrupt restoration. `open` and `ioctl` use
fixed arguments, preserving their retail prologues. Heap initialization uses
the linked `_end` symbol, and reading the previous heap pointer only on the
successful branch preserves the return-register allocation. Pointer locals
precede interrupt-state locals. `sbrk` keeps DI and SYNC.P in separate inline
assembly statements: the compiler counts a bundled pair as one instruction
when checking short-loop spacing and adds an unnecessary NOP. All sixteen
compiler-only functions match with EE GCC 2.9; compiled data owns `ttyinit`
and the relocatable heap pointer. No assembly fallbacks remain.

`sdk/libmsin/sceMSIn_Init.c` restores seven MIDI input functions with EE GCC 2.9.
Typed m2c and the retail context/buffer-group layouts recover buffer
validation, packed channel messages, terminated exclusive messages, and the
five- or seven-byte high-speed messages. The public signatures agree with the
[reference SDK header](https://github.com/parappadev/parappa2/blob/main/include/rtl/common/modmsin.h).
The reference `sceCslMidiStream` layout confirms the eight-byte
allocation/used-length header; `put_message` updates the queued length before
copying bytes. The initializer loads the group pointer after checking the
context, before the remaining validation. Its explicit positive-count check
and `do` loop preserve the distinct outer-validation and per-buffer error
exits and the retail register allocation. All seven compiler-only functions
match, and the unit links from C without assembly fallbacks.

`sdk/libm/__kernel_sin.c` restores the fdlibm double-precision sine kernel, including
the tiny-input conversion and optional tail correction. Typed m2c agrees with
the [newlib reference](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/k_sin.c).
Exact hexadecimal coefficients preserve the retail double words. The newlib
profile's assembler preserves software floating-point call delay slots
and the seven literal-pool entries, including the repeated `S1` coefficient.
The following `init_jk_349C28` table belongs to `__kernel_rem_pio2f` and links
from that unit's rodata.

`sdk/libm/__ieee754_atan2f.c` restores the float quadrant reduction and tail
correction from typed m2c. The
[newlib reference](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/ef_atan2.c)
confirms the quadrant logic and sign-bit flip. Retail treats subnormals
as zero and omits the general NaN/infinity cases. Exact hexadecimal constants
retain its quadrant results, including the rounded half-pi correction used
when the exponent difference exceeds 60. `-fno-builtin` retains
the `fabsf` call, and the newlib profile's assembler preserves the FPU-transfer
delays. The complete function links from C.

`sdk/libkernl/thread.c` restores the kernel's deferred interrupt requests. Typed m2c
recovers the 512-entry ring, two-byte operation/argument records, worker
dispatch, and initialization failure paths. Wake and suspend requests for the
interrupted thread are queued; requests for another thread use the low-level
syscalls directly. Rotate requests accept priorities below 128. The syscall
unsupported by m2c is the inline interrupt-context thread-ID query, with the
result in `v0` and signed syscall number `-0x2F` in `v1`.

EE GCC 2.9 reproduces all five functions. The worker and its queue, semaphore,
1 KiB local static stack, initial thread ID, and diagnostic literal link from
C. EE GCC places the uninitialized statics in BSS and emits their retail
symbol types and size fields. The queue retains its eight-byte alignment.
Only the semaphore fields and thread fields written by retail are initialized.

`sdk/libm/__kernel_tanf.c` restores the float tangent kernel and its thirteen
coefficients. Typed m2c agrees with the
[newlib reference](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/kf_tan.c),
including the quarter-pi reduction and compensated reciprocal. The reciprocal
path clears twelve low significand bits in both operands before evaluating
the correction. Exact hexadecimal coefficients preserve the retail table.
`-fno-builtin` retains the tiny-input `fabsf` call, and the newlib profile's
assembler preserves FPU-transfer delays. The complete function
and coefficient table link from C.

`sdk/libm/floor.c` restores fdlibm's double-precision integer rounding from typed
m2c and the
[newlib reference](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/s_floor.c).
The low word remains signed during extraction, while the carry comparison uses
unsigned arithmetic. The final `INSERT_WORDS` union reconstructs the double
without fixed-address references. Keeping `x` before the large constant in the
inexact-raising additions preserves the retail helper argument order.

The newlib profile matches the complete function. The
constant at `D_00349D78` links with this function rather than with the `atan`
data. The following unreferenced scaling constants stay in a separate assembly
segment.

`sdk/libm/atanf.c` restores float arctangent from typed m2c and the
[newlib reference](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/sf_atan.c):
four range reductions, the split polynomial, and high/low angle tables.
Retail omits the general NaN branch. Exact hexadecimal values recover all
nineteen table entries and the two scalar constants. `-fno-builtin` preserves
the `fabsf` call.

The pinned `2.9-991111` assembler preserves both FPU-transfer delays,
the consequent branch alignment, EE compare encoding, and indexed-address
expansion. The complete function matches with EE GCC 2.96. Read-only data owns
all 84 constant bytes, with the retail ELF's local `atanhi`, `atanlo`, `aT`,
`one`, and `huge` names restored. No assembly fallbacks remain.

`sdk/libsdr/sceSdRemoteInit.c` links four EE GCC 2.9 sound RPC functions from C. Typed m2c recovers binding, DMA submission and polling, callback
replacement, and command-specific transfer layouts. The
[reference SDK header](https://github.com/parappadev/parappa2/blob/main/include/rtl/ee/libsdr.h)
confirms one fixed `sceSdRemote` argument followed by varargs. The dispatcher
reads the function and six words from eight-byte EE argument slots. Its integer
vararg reader remains local to this unit. The existing two-fixed-argument
caller declaration is ABI-compatible for these integer calls.

The binding delay is an empty counted loop; explicit NOP assembly adds
instructions absent from retail. DMA and callback functions match exactly,
and binding agrees apart from its string relocation name. The dispatcher
retains callback registration order and an unspecified return on the `0x8140`
receive path. Copying the six words with an ascending counter gives retail's
prologue scheduling. Retail reserves 16 more bytes of local frame; an unused
`int pad[4]` (`FAKEMATCH`) reproduces them. An address-taken `va_list`, a reader
taking `va_list*`, structured argument lists and offset indexing do not. The
full-EABI structured argument-list variant from
[GCC's header](https://github.com/gcc-mirror/gcc/blob/releases/gcc-2.95.3/gcc/ginclude/va-mips.h)
changes the frame size but also adds stores absent from retail. Text, rodata,
data, and BSS link from C. The callback words follow `sceSd_gEnd_func` 8-aligned,
the start of another library object's data. The DMA descriptor is
`sceSdTransToIOP`'s function-local static, which GCC names `transData.6` as retail
does. The unused `stack` keeps its retail place before the 64-aligned `sbuff`; its
size is unknown beyond filling that gap.

`sdk/libgraph/sceGsSetDefDispEnv.c` restores default display setup with EE GCC 2.9,
following the [ICO reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libgraph/graph003.c).
NTSC/PAL origins, interlace and frame-mode handling, horizontal magnification,
framebuffer width, and background clearing are packed as whole register words
with retail's explicit coordinate masks. The packing uses a local `long long`
typedef: plain `long`, `long long`, or `u_long` casts change OR association and
register allocation, presumably because GCC 2.9 builds the typedef as a
distinct type variant. In both interlaced arms the vertical offset sum passes
through an empty asm, labeled `FAKEMATCH`, which places the divide-by-zero trap
before the shift. The closest form without it, plain `long` packing with a
ternary field height in the interlaced arms, schedules the trap correctly but
differs in four register choices per interlaced arm. The
[reference SDK declaration](https://github.com/parappadev/parappa2/blob/main/include/rtl/ee/libgraph.h)
returns `void`; the existing double-buffer caller's unused `int` declaration
is ABI-compatible. The function and diagnostic literal link from C.

`sdk/libm/__kernel_cos.c` restores the double-precision cosine kernel, its tail
correction, and the word-based quarter-argument split from typed m2c and the
[newlib reference](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/k_cos.c).
The `INSERT_WORDS` macro is shared with `floor` through `ieee_words.h`; both
words are assigned before reading the union's double value. Exact hexadecimal
coefficients preserve all six retail literal-pool entries. The newlib
profile's assembler retains the software floating-point call delay slots.
The complete kernel, its file-scope `one` and `C1`..`C6`, and its literal pool link from C. The following `init_jk`
table belongs to `__kernel_rem_pio2` and links from that unit's rodata.

`dpmul` implements software double multiplication in `fp-bit.c`.
The four products of 32-bit significand halves, cross-product carry, normalization,
and guard-byte tie handling match with EE GCC 2.96. The low accumulator retains
the reference implementation's conditional right shift during normalization.
The shared read-only `__thenan_df` record has its own data-only module,
matching GCC 2.96 libgcc's `_thenan_df.o`. Multiplication, division and addition
refer to that external object; this retains the original three typed relocation
targets in `dpmul`. The complete function and record link from C.
The GNU notice and linking exception are retained.

`dpadd` and `dpsub` in `fp-bit.c` both call `_fpadd_parts`.
The signed fraction difference remains 64-bit; narrower m2c temporaries do
not describe the retail `dsubu` and signed test. Sticky shifts retain discarded
low bits while aligning exponents. The two-zero case copies the whole parts
record before combining signs. Normalization after cancellation preserves zero
and the shared NaN reference resolves to `__thenan_df.c`'s read-only record. All three
functions match with EE GCC 2.96 and link from C. The GNU notice and linking
exception are retained.

`sdk/libkernl/tlbfunc.c` links eighteen of nineteen TLB and debug functions
from C with the Sony profile and exception flags. Typed m2c supplies vector
registration, index validation, syscall installation, and the 32 MB mapping
phases. The
[PS2SDK interface](https://github.com/ps2dev/ps2sdk/blob/master/ee/kernel/include/kernel.h)
confirms the gate arguments, including the four-argument probe and five-argument
get-entry calls. Register-bound assembly describes only the actual syscall and
CP0 Wired primitives. The installer copies the relocatable `tlbsrc` payload to
the kernel's fixed execution address. The private eight-entry syscall table
links from C in its original writable-data position and retains linked
function pointers; the full kernel payload and mapping tables remain assembly.

`InitTLB` uses `-fexceptions -fsjlj-exceptions` to retain ordinary calls and
its shared epilogue. This inferred profile preserves the other seventeen
native bodies and the unit's data.

`InitTLB32MB` retains a labeled `FAKEMATCH`: its counter is bound to `t9`,
which the syscall wrappers preserve. Strength reduction reuses that register
for the last loop's shifted index, so `return i` produces a byte offset.
Ordinary C would return the unshifted index; this form depends on compiler
register reuse and does not recover the source-level return expression.
Counts are signed as in retail. Unlike the
[modern implementation](https://github.com/ps2dev/ps2sdk/blob/master/ee/kernel/src/tlbfunc.c),
retail updates `NumWiredEntries` before the extended mappings.

`sdk/libcdvd/sceCdStInit.c` restores the ten streaming entry points with EE GCC 2.9.
Typed m2c restores the command buffer's 20-byte prefix and mode-byte
copy, cache writeback, command semaphore, and uncached reply read. The mode
record's padding byte remains untouched. Blocking reads issue at least one
request, retain the last nonzero error, and retry an empty successful reply
after an eight-unit delay. An inactive stream returns without writing the
caller's error word.

All ten routines link from C, including their diagnostic-string relocations;
the C object owns the `.rodata` string pool. `sceCdStRead` retains two labeled
`FAKEMATCH` register bindings: `error` in `s0` and `saved_error` in `s7`. Its
original lifetime form remains unresolved. `scePrintf` and `sceCdDelayThread`
follow their owning units' void return and unsigned-short delay declarations.
`stm_status` and the dummy mode are local to the CD streaming unit. The libpad marker at ROM
`0x1FA938` opens `_send_to_iop`'s data, keeping the library boundary.

`sdk/libm/__ieee754_asinf.c` reconstructs inverse sine from typed m2c and the
[fdlibm float implementation](https://github.com/mirror/newlib-cygwin/blob/master/newlib/libm/math/ef_asin.c).
The retail split pi/2 uses `0x3FC90FDA` and `0x33A22168`, rather than the
newer reference's split. Exact hexadecimal floats preserve these and the
rational approximation's coefficients. The compensated large-input path
truncates the square root's low twelve mantissa bits before computing its
residual. The original Sun notice and float-conversion attribution remain.

EE GCC 2.96 with the `2.9-991111` assembler matches the complete function
without C-body changes. That vendor assembler preserves the native FPU
transfer delays and ordered `c.lt.s` encoding together. The complete unit
links from C without assembly fallbacks or separate read-only data.

`sdk/libm/__ieee754_acosf.c` restores inverse cosine from typed m2c and the
[fdlibm float implementation](https://github.com/mirror/newlib-cygwin/blob/master/newlib/libm/math/ef_acos.c).
The three approximation regions preserve the split pi/2 correction and
positive-input square-root residual, including truncation of the root's
low twelve mantissa bits. The nearest-float endpoint sums are explicit
hexadecimal constants. GCC 2.96-ee-001003 folds the original sums
`pi + 2 * pio2_lo` and `pio2_hi + pio2_lo` to the retail values. The
modern R5900 GCC rounds both one ULP lower, so the source gives both
compilers the rounded endpoints.

The newlib profile matches the complete function,
which links from C. This unit has no separate read-only data to migrate.
The Sun notice and float-conversion attribution remain.

`sdk/libgraph/sceGsSyncPath.c` reconstructs all five graphics-path waits from typed
m2c, restoring volatile MMIO reads and the VPU status `cfc2` primitive.
The public timeout argument is unused in retail; the waits share one
post-incrementing counter with a fixed `0x01000000` limit. A timeout prints
the failing stage and ten live DMA/VIF/GIF registers before returning -1.
Nonblocking mode reports five independent busy bits in pipeline order.
The [SDK reconstruction](https://github.com/nathanialf/ico-pc/blob/master/sce/libgraph/graph012.c)
corroborates the interface and repeated diagnostic macro.

The Sony profile reproduces every instruction,
including the conditional busy-bit updates. Pairing the fifteen diagnostic
strings with the function resolves the raw diff's string-relocation names.
Their 400 bytes match retail; the following object's 16-byte alignment
supplies the remaining eight bytes of section padding. Code and strings
link from C without assembly fallbacks.

`sdk/libkernl/tty.c` restores the DECI2 terminal unit from typed m2c. The
256-byte ring, twelve-byte packet header, and 28-byte control record follow
their retail accesses; the
[matching SDK reconstruction](https://github.com/denzi-gh/crashwoc-decomp-ps2/blob/main/src/sdk/sce/tty.c)
corroborates the layouts and protocol. Queue helpers and the handler retain
their retail private scope. The ring count and four shared control words
are volatile because the DECI2 handler runs at interrupt level. The writer
inserts CR before LF and counts consumed source bytes separately from
packet bytes; the reader includes the terminating CR or LF in its result.
Receive-size diagnostics preserve the retail continuation behavior.

The Sony profile reproduces the instruction stream,
including the four NOPs emitted for the empty receive-queue wait. No NOPs
are inserted in source. Six functions have exact raw comparisons;
`sceTtyRead` still reports two HI16 name/addend differences when objdiff
interprets the assembler's backward-loop relocation pairing. The typed
`tinfo.queue` access and original relocation records remain intact. All
seven functions link from C.

BSS owns the function-local `q.3`, `tinfo`, and both 320-byte packet buffers
in retail order. The buffers retain 64-byte alignment and uncached aliases
remain derived from their linked symbols. `tinfo`'s size and addend metadata
identify its queue pointer at offset `0x18`. The four diagnostic strings
also link from C. `0x0037A800` is the `FILEDATA.ofs` value for
`CW2HSW04.CCS`, not a pointer into `wbuf`; marking that inferred symbol
ignored prevents an analysis-only file table from exporting private TTY
data. The file table already stores the archive offset as an integer.

`sdk/libm/__ieee754_sqrt.c` restores the software double square root from typed
m2c and the
[fdlibm implementation](https://github.com/mirror/newlib-cygwin/blob/master/newlib/libm/math/e_sqrt.c).
The analysis context represents software-double arguments and results as
64-bit GPR values so m2c can follow the `dpadd`, `dpsub`, `dpmul`, `dpdiv`,
and `dpcmp` ABI; production source retains ordinary double operations.
Normalization, both trial-subtraction loops, cross-word carries, and final
rounding follow the retail word arithmetic. `INSERT_WORDS` reconstructs
the result without an uninitialized value or an absolute data binding.
The Sun notice remains.

The newlib profile reproduces the complete instruction
stream. The nonvolatile local rounding constants fold to immediate one
while the software comparison calls remain, as in retail. Splat had paired
the high-word trial-bit load with a much later increment and invented
`D_00200001`; ignoring that false symbol keeps `0x00200000` and `1` as
independent integer constants. The complete function links from C and
has no separately owned data.

`sdk/libm/__ieee754_rem_pio2f.c` restores range reduction from typed m2c and the
[fdlibm float implementation](https://github.com/mirror/newlib-cygwin/blob/master/newlib/libm/math/ef_rem_pio2.c):
the one-step signed pi/2 cases, cancellation-driven second and third
corrections, and three base-256 chunks passed to the kernel reducer. The
modern reference's nonfinite-input guard is absent from retail and is not
added. Exact hexadecimal floats retain all ten scalar constants. The Sun
notice and float-conversion attribution remain.

EE GCC 2.96 with `-fno-builtin` preserves the `fabsf` call. The pinned
`2.9-991111` assembler retains both retail FPU-transfer delays and the indexed
`lw` macro's 32-bit `addu`. The normal typed array access remains unchanged.
The complete function links from C without assembly fallbacks.

Compiled read-only data owns 198 base-256 digits of 2/pi, 32 cancellation keys,
and ten floats: 960 bytes ending at `0x00349AE0`. Retail ELF section symbols
identify the following 56 bytes (`one` and `C1` through `C6`) as the next cosine
object's static constants, distinct from its later literal pool. They link from
`sdk/libm/__kernel_cos.c` as file-scope statics, outside this unit's C data.

`sdk/libvu0/libvu0.c` reconstructs all 42 VU0 library
functions, starting from individually generated typed m2c. Interfaces
follow `libvu0.h` and the
[SDK declarations](https://github.com/parappadev/parappa2/blob/main/include/rtl/ee/libvu0.h);
the [archive reconstruction](https://github.com/nathanialf/ico-pc/blob/master/sce/libvu0/libvu0.c)
corroborates the matrix setup and hardware sequences. VU macro primitives
retain VF channel masks, ACC arithmetic, Q reciprocal/square-root waits,
and clip-status latency. CPU/FPU transfers retain the native caller-saved
scratch registers with compiler operands and clobbers. Scalar matrix
construction, vector iteration, and conditionals are C; packed transpose
and rigid affine inversion use typed quadwords and MMI primitives.

Vector operations preserve their retail W behavior: XYZ interpolation, scaling,
and division retain the input W, normalization and cross product clear W,
and CopyVectorXYZ leaves the destination W untouched. Projection converts
all lanes to four fractional bits, then optionally converts Z/W to
integers. ClipAll retains its next-vector prefetch, even after the last
requested vector, before reading sticky clip flags. Batched projection
and clipping preserve the native first-iteration behavior for their
positive-count interfaces.

The unit needs both the compiler and the assembler of the Sony profile's
`2.9-dtls13010` toolchain, and all 42 functions are exact. That assembler encodes `vsqrt` without bit 21 and still
fills the reset routine's return delay slot; the 2.96 assembler sets the bit and
the 991111a assembler leaves the slot empty. Its compiler pads each FPU divide
with the two `nop`s retail has in the projection and shadow matrices, which the
991111a compiler omits.

The assembler declares the four sine coefficients at the local label `S5432`.
The VIF0 reset packet occupies the following two quadwords. Both are
16-byte aligned. The 48 data bytes and all seventeen named branch labels
match retail. Compiling from the source directory, as the SDK makefile does,
reproduces the entire 13,532-byte `libvu0.o` archive member. On modern GCC,
inline assembly uses unique label suffixes where a caller can inline a
second copy of the loop.

The unit links as a complete C unit. The vector and matrix copies, the
translation and the transpose hold their quadwords in the fixed registers
retail uses (`$6` through `$15`), as SDK inline-assembly blocks do. The clip
tests assign their packed bound after the first `vsub`, which places GCC's
constant sequence where retail has it. The matrix product, the rigid inverse,
the batched projection, `ClipAll`, the sine helper and the three axis rotations
are single assembly statements: their loops count down with trapping `addi`,
branch with `bne $0, reg`, and leave the delay slots to the assembler, as
retail's code shows. Each rotation saves its return address in `$6`, calls
`_sceVu0ecossin` from inside the statement with the sign flag in `$7`, and
jumps over its negative-angle arm to a local label, so the helper takes no C
arguments and the alternate entry points are ordinary labels.
`sceVu0ViewScreenMatrix` computes the Z offset before the Z scale and stores
the unit rows in index order; `sceVu0DropShadowMatrix` fills the matrix one
formula row at a time.
MWLD 2.4 cannot open an object whose staged name is longer
than 63 characters, so `configure.py` shortens longer names with a hash prefix.

`sdk/libkernl/sifcmd.c` reconstructs all sixteen SIF command functions from typed
m2c and links without function fallbacks. Existing DMA and kernel interfaces provide the surrounding
context; the
[SDK reconstruction](https://github.com/denzi-gh/crashwoc-decomp-ps2/blob/main/src/sdk/sce/sifcmd.c)
corroborates the packet, handler, and control-record layouts. The 16-byte
header retains its 8-bit command size and 24-bit data size. Data DMA
precedes command DMA; command sizes are limited to 16 through 112 bytes,
optional data writeback follows the mode flag, and the caller's option
word remains intact. Callback registration keeps EE's wrapped eight-byte
indexing of system command IDs. Dispatch clears that system bit explicitly
and checks table limits before invoking a nonnull handler.

The four local targets in `sceSifWriteBackDCache` are `loop1`, `eight`,
`loop8` and `last`. The full 7,944-byte `sifcmd.o` matches its archive
member. The routine returns directly through the link register, so modern
GCC must call it out of line.

The receive header is volatile because DMA publishes it through an
uncached alias. The interrupt handler clears the receive-size byte before
copying complete quadwords to its 112-byte local packet, restarts the DMA
chain before dispatch, and retains the final sync/EI sequence. The cleared
size byte is also present in the callback's packet. Initialization retains
its interrupt-enable behavior, both IOP handshake paths, and relocatable
callback/data bindings.

EE GCC 2.9 reproduces twelve compiler-only functions exactly. Handler registration/removal
and the packet builder differ only in names for control-record interior
references. The private receive-buffer field is an untyped DMA address;
using `void*` reproduces initialization store ordering while the interrupt
handler reads it through a typed volatile header. Initialization matches in
both partial-unit compilations. In the complete object, objdiff names its
callback-address HI16 after the text-section base rather than the handler;
the section-relative pair still resolves to `_sceSifCmdIntrHdlr`, and its
instructions and linked bytes match retail. The interrupt
handler loads the command id into `v1` after `isceSifSetDChain` because that
call has an unused `int` result, the form an undeclared call takes, which keeps
`v0` busy at the load. Cache writeback is one
`noreorder` assembly statement, as the kernel routine is written: the first
instruction of its eight-line loop sits in the delay slot of the branch that
skips the loop, and it returns by itself. The compiler's own return follows
without a delay slot because `noreorder` stays in effect, which is retail's
unreachable trailing `jr`; the routine therefore has to remain the unit's
last function.

Private BSS types cover the complete 640-byte region: receive/send
buffers, address-change packet, handler ID, 32-byte control record,
64-byte-aligned system handler table, and soft registers. The initialized
check word remains private data. All file-local pointers derive from
linked symbols.

The complete unit owns its `.data` and `.bss`, with no function fallbacks.
The original `sifrpc.o` has four-byte data alignment. The retail layout starts
its data at an eight-byte boundary after the preceding check word.

`sdk/libc/_free_r.c` reconstructs free-list consolidation and heap trimming from
typed m2c and Doug Lea's public-domain
[malloc 2.6.4 in newlib 1.9](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdlib/mallocr.c).
The existing 32-bit chunk header is retained alongside EE's 64-bit long
arithmetic for thresholds, bin-block masks, and page trimming. Bin sentinels
use the allocator's original overlapping chunk-header layout. Consolidation
preserves the last-remainder bin, and failed negative sbrk calls remeasure
the current break before repairing the top size and arena accounting.

EE GCC 2.96 with `-fargument-noalias-global` reproduces both functions
exactly. Free's input chunk must be heap memory, distinct from the allocator's
global bookkeeping. That alias contract allows the trim-threshold load before
the merged-top stores, recovering their scheduling and the trim-call argument
setup without changing the C body. The reentrancy pointer is only forwarded to
other functions. The complete unit links from C without assembly fallbacks;
allocator state remains owned by `sdk/libc/malloc_extend_top`.

`sdk/libm/__ieee754_atan2.c` restores double-precision quadrant reduction from
typed m2c and Sun's
[fdlibm implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/e_atan2.c),
with its notice preserved. The software-double interface retains NaN
propagation through addition, signed-zero and infinity cases, exponent-gap
shortcuts, and the high-word sign change. Unlike the EE single-precision
variant, the double implementation tests both words and retains the
standard special-value paths.

The newlib profile reproduces the entire
function and its 176-byte read-only section. Disabling builtins retains
the explicit `fabs` call. Six file-local constants remain in retail order,
followed by compiler-generated literal pools, including repeated values.
ELF section symbols put the section start at `tiny` and its end before
`sdk/libm/__ieee754_fmod`'s `one`; the YAML follows those translation-unit
boundaries.

`sdk/libmpeg/csc.c` restores all five IPU color-conversion and DMA feeder
routines from typed m2c. Partial decoder/reference-image types
cover the observed buffer, callback-owner, and macroblock-dimension fields.
The [SDK reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libmpeg/csc.c)
corroborates the channel roles and chunk sizes; retail here passes decoder
and per-transfer state explicitly instead of using that version's globals.
The four helper functions retain file-local scope.

Channel 3 transfers RGB output in 1,023-macroblock chunks, each containing
64 quadwords per macroblock. Channel 4 feeds reference-image data in
65,535-quadword chunks. Physical addresses retain the native 28-bit wrap.
The transfer records are stack-owned and registered with `AddDmacHandler2`;
channel-3 completion is volatile because its handler publishes each count.
The error word is nonvolatile: retail reads it before the completion poll.
Exact multiples of 1,023 also retain the native extra final conversion
rather than adding a new guard. Stop/restart callbacks bracket
reference-image conversion, and background callbacks run after conversion
starts. DMA setup retains interrupt masking, and the channel-3 handler ends
with the hardware sync/EI primitives.

The Sony profile reproduces all five functions. The
callback dispatcher returns `int`, as confirmed by its matched definition in
`mpeg.c`. Declaring it `void` changes the following IPU-control test's
register allocation even though the caller discards the result. The scoped
initial quadword count preserves channel-3 setup allocation. Compiled rodata
owns the private error string; no assembly fallbacks remain.

`msl/iostream.cpp` reconstructs the four surviving text functions from typed
m2c and the retail MSL DWARF: unsigned-int POD-vector insertion, the
`length_error` and `logic_error` destructors, and `logic_error::what()`.
The vector retains its capacity/size/data layout, alias adjustment before
backward shifting, saturating capacity doubling, and allocation/copy/free
order. The exception declarations restore `_MSLstring` and its nested
`_RefCountedPtr<char>`, including reference-counted release and cleanup if
allocating the reference count throws. These are partial declarations of
the methods used here, not a replacement public MSL implementation.

With the labeled assembly below, optimization level 4 and an inline depth of at
least 4 reproduce all four methods with MWCC 3.0 (3.0.1 gives the same linked code),
without assembly fallbacks.
Insertion's reference-counted
constructor's `try` covers the pointer test, and inline MSL-style `copy_backward`,
`fill_n` and `copy` helpers give retail's loop shapes. `logic_error` and `length_error`
leave their destructors to the compiler, as retail's records show; MWCC emits both after
the instantiation, which gives retail's function order. The `msl` profile turns on
exceptions and the built-in `wchar_t`.

The period MSL header initializes the capacity with `cap() != 0 ? cap() : 1`.
Retail implements that expression with a branch-likely and sets the empty
vector's capacity to one in the delay slot. The pinned compilers duplicate the
comparison for the following loop. A labelled `FAKEMATCH` keeps the branch and
its delay slot together on the expression's source row. This is the only
branch-likely instruction in the five images' MWCC-compiled code.

The period growth loop doubles the capacity below half of `max_size()` and
saturates it at `max_size()` otherwise. Keeping those as the two arms of an
`if` makes MWCC emit the alignment `nop` at the loop join. The linked
insertion function reproduces all 872 code bytes and all 30 line-row addresses.

All 21 CodeWarrior PS2 builds on decomp.me (2.3.3-000906 through 3.0.1b210-060308)
were tried on the unit. MWCC 3.0 and 3.0.1 come closest. The 3.0.3 release
and the 2003-2006 betas differ throughout. None emits retail's `beqzl` there. 2.3.3 and
2.4 emit one branch-likely, but on the capacity loop's compare, and their code generator
differs systematically: they copy registers with `paddub` and save `ra` with `sq`, where
retail's destructors use `move` and `sd` exactly as 3.0 and 3.0.1 do. No flag or
optimization level tried with 2.4 brings the destructors closer than 11 lines.
A different 3.0-family compiler build remains likely; the survey does not identify it.

The unit owns its data. It compiles with type information (`-RTTI on`) but, unlike the
runtime, not deferred: deferred, `__nInit`, `__wInit` and `Init` meet their records last
first, and retail's record has them in source order. Retail's rodata opens with
`std::exception`'s type record (`@2915`), ahead of insertion's two literals (`@5005`,
`@5006`); the records of `length_error` and `logic_error` follow them (`@5606` to
`@5609`). `ios_base::clear` throws `failure` and so creates `exception`'s record before
`__locale_imp`'s `push_back` instantiates insertion. A `failure::what()` defined out of
line would emit `failure`'s vtable at parse time, ahead of every function's references.
Compiled exception tables are discarded: retail's exception table and index are empty.

When the last initializer goes away, the narrow and wide initialization
destructors each flush their three output streams. Under CodeWarrior they
explicitly destroy all four streams because `suppress_init_code` transfers
that responsibility to the initializers. GCC registers the global destructors
with `__cxa_atexit`.
The base stream classes inherit a virtual destructor. Leaving their destructors
implicit preserves the period compiler's order for creating class metadata.
Both 224-byte initializer destructors and their relocations match the
corresponding functions in the CodeWarrior 3.01 library archive.
The narrow destructor also reproduces every row address, column and relative
source line in the archive.

The rest of the unit is MSL's iostream, rebuilt from the records: the streams, file
buffers, classic facets and the `__nInit`/`__wInit` counters, in headers named after
MSL's at the library install's path. Retail's link kept none of it. The eight streams are
defined under `suppress_init_code`, which every MWCC build supports. `__sinit` stays the
facet id's guard. The record meets the definitions where they stand, then each function
from the end of its code back. `basic_filebuf`'s constructor is out of line: inlined, it
meets `filebuf`'s vtable before `stdin`. `basic_istream` declares `gcount_` before its
virtuals, which puts the vptr after it and `basic_ios` at 0x18. The `sentry`
constructor contributes its class type through its out-of-line definition.
`__vector_deleter`
clears and frees out of class, as SOCOM 1's
MSL records place them; `clear`'s pointer arithmetic completes the `range_map` entries.
`basic_string` allocates its `CharArray` through a rebound allocator, retail's fifth
`allocator`. Stream initialization obtains the fill character from the locale facet.
The narrow and wide file-buffer specializations contribute `ios_base::openmode`,
`ios_base::seekdir`, six `char[12]` entries and two `char[4]` entries. The
`ctype<char>` specialization also has its recorded base and members.
These complete the five previously missing type signatures. The surviving four
functions still occupy their original 1,232 bytes. The reconstructed file-buffer
virtuals cover unbuffered character I/O and stateful conversion. The game
discarded these functions. The period CodeWarrior archive retains them, and
related MSL implementations also show the seek, read and unshift operations.
[PS2 file-buffer seek](https://github.com/Dorgengoa/RGDecomp/blob/main/src/main/libc/FilebufSeekoff_104750.c),
[PS2 file-buffer read](https://github.com/Dorgengoa/RGDecomp/blob/main/src/main/libc/FilebufReadChar_105fe0.c),
[MSL unshift](https://github.com/ThemeParkWorldDecomp/tpw-decomp/blob/6b920ac65382a7285522adea2dfde9b5597c6b7d/src/game/MslSupport.cpp).

CodeWarrior for PlayStation 2 releases 3.0 and 3.01 contain byte-identical
copies of `ANSICPP_PS2.LIB`. Its iostream member reproduces retail's complete
ordered file graph, all 153 types, all 63 variables and the four functions
the game retained. The reconstructed source reproduces the shapes and references
of all 463 file entries, all 153 type signatures, and the code and relocations
of all four retained functions. The vector insertion and `logic_error::what`
also reproduce their function records. Both implicit destructors appear as
text symbols and have no separate function record in either object.
Both MSL compiler profiles emit all 63 file-scope variables in retail order.
The configured November compiler preserves 54 of 153 type signatures in
relative order, 41 by complete definition, and 14 of the 52 types identified
by their file variables. Compiling the same source with the January compiler
gives 50, 39 and 12 respectively. Both builds match all five retail images.

The final five types in retail's iostream file all have matching definitions
and owners. The indices below count from zero.

| Retail index | Build index | Type | Use in the original debug data |
| ---: | ---: | --- | --- |
| 148 | 138 | `Metrowerks::compressed_pair<std::allocator<unsigned int>, unsigned int>` | `std::__vector_pod` stores its capacity in `capacity_`. |
| 149 | 98 | `std::ctype_base` | Base of both `std::ctype<char>` and `std::ctype<wchar_t>`. |
| 150 | 101 | `std::vector<std::locale::facet*>` | `std::__locale_imp` stores its facets in `facets_`. |
| 151 | 63 | `int(void*)` | Function type of the `__sFILE::_close` callback. |
| 152 | 94 | `unsigned char*[30]` | The `_reent::_new._unused._nextf` array. |

The SDK declares `_nextf` immediately before `_nmalloc`. Their member order
and offsets agree in both files. Retail emits their array types at indices 152
and 1 respectively, while the build emits them at 94 and 97.

`copy` and `copy_backward` use `!=` to compare iterators. The Metrowerks
pointer overloads accept mutable and const input. Small, nonvolatile POD
elements use `memmove`, preserving overlapping ranges when copying left or
copying backward to the right. Other elements use assignment, preserving
volatile accesses and the source's const qualification. The allocator uses
global placement new to construct elements, including types with their own
allocation functions. `fill_n` advances the output iterator before decrementing
the count, as the period header does. All three calls discard the returned
iterator. The period header declares a `void` return. On the revision that
restored the iterator advancement, that declaration reduced the number of
iostream types in retail order by complete definition from 40 to 39 and by
file-variable identity from 16 to 13.
The locale implementation and its character
and conversion facets are defined in `localeimp`, `ctype` and `codecvt`.
As in the period header, `locale` declares `facet` and `id` and defines both
classes immediately after its own definition.
The compiler emits all 146 function debug records with their original source
paths. Declaring `ctype` in `localeimp` before `range_map` makes MWCC emit
the two const-iterator `lower_bound` instantiations after `logic_error::what`.
The four stream destructor thunks then inherit `algorithm` as their source
header, as they do in the archive. After resolving type and symbol references,
137 of the 146 records match in every attribute. All 163 `.text` function
symbols are present, and 140 have identical machine code and relocations.
The 24-byte `.init` function and both relocations to the facet guard also match. Of the
archive's line tables, 107 reproduce every row address and 73 also reproduce
the column numbers and relative source lines. These include `basic_streambuf`'s
`xsgetn` and `uflow` for both narrow and wide characters. Their line layout
follows the period header, including the loop that calls `sbumpc` after the
buffered characters have been copied.

The generic `ctype` facet exposes its static `locale::id` publicly. Its
destructor, virtual character operations and three range maps are protected,
as in the period header. Spelling the empty destructor on one line reproduces
both archive rows of the 212-byte `ctype<wchar_t>` destructor.

`basic_filebuf` exposes `char_type` and uses its traits' `int_type` for character I/O.
`seekoff` explicitly constructs its result as `pos_type(ftell(file_))`.
In `read2`, a successful conversion continues
with the converted character, while `noconv` takes the first character from the
external buffer. The narrow and wide `seekoff` bodies have the archive's
588- and 604-byte ranges, and both `read2` bodies have its 388-byte range.
All four function debug records match. Their machine code still differs in
instruction scheduling.

In `underflow` and `uflow`, the file buffer selects a read method according
to the character conversion in use. In `seekpos`, a failed `unshift` returns
from inside the output-state check. Both character specializations of all
three methods reproduce the archive's complete ordered row addresses.

In `write2`, the file buffer handles `noconv` first. Both the narrow and wide
specializations have the archive's 440-byte range and complete function record.
The output-stream sentry and `flush` guard exception handling with
`_MSL_NO_EXCEPTIONS`, as in the period header. Both narrow and wide
instantiations of the sentry destructor and `flush` reproduce every archive
row address, column and relative source line.

The public two-argument `compressed_pair` constructor takes its scalar
capacity by value. Its parameter type accounts for the remaining local
differences in both instantiations of the range-map vector insertion.

The narrow and wide `ctype` and `codecvt` lookups use the vector subscript
operators. The pointer specialization indexes its underlying word storage and
returns a reference to the facet pointer. All four `__use_facet`
instantiations reproduce the archive's instructions and relocations.

The file buffers use newlib's buffered `getc` and `putc` paths, including
the newline check for line-buffered output. The wide stream-buffer copies
assign each character through `char_traits`. The vectors destroy constructed
elements through their allocator, and the locale's range maps search through
`lower_bound`. These paths account for code and debug records that survive
in the library archive even though the game discarded the functions.

MSL's `iosfwd` declares the narrow and wide stream types and
forward-declares `basic_istream` before `basic_ostream`. MWCC visits template
classes in declaration order when it emits their deferred functions. With that
order, the narrow input stream constructor first references the `ios_base`
vtable. The `failure` destructor reference and the `failure` and `exception`
vtables follow. Reversing the declarations moves `ios_base` past all three.

The locale uses a scalar-delete reference-counted pointer for its
implementation and an array-delete specialization for exception strings.
If allocating the reference count fails, the constructor destroys the owned
object. With exceptions enabled it rethrows. The no-exceptions configuration
uses the MSL error handler. The constructor, both emitted destructors and the
locale pointer's copy constructor and assignment operator reproduce all five
archive tables through the relative source lines. The two non-POD range-map
vector insertions use the same error handler for a length overflow when
exceptions are disabled. Each construction loop has one allocator call in its
body. This removes six extra row addresses from each instantiation. Both still
differ at six addresses in the branch that uses existing capacity.
`RefCountedPtrArray.h` owns both policies. `MSLstring.h` owns the exception
string and its `c_str()` accessor. The period headers make the string's
reference-counted data and `logic_error`'s message private. They define
the implicit C-string constructor and `c_str()` inline outside the class.
MSL's `stringfwd` declares the narrow and wide string types so `stdexcept`
can take a `const string&` before the full `basic_string` definition.
The period library defines `_MSLstring(const string&)` in a separate object.
The retained `logic_error::what() const throw()` calls `c_str()` and emits
the same two instructions and complete line table as retail, at line 46.
The narrow and wide stream constructors initialize their base, tie streams
and configure their buffers. Restoring the facet replacement and stream
flush paths recovers the compiler's interleaving of RTTI and vtables. The
default facet path, the sentry and the two reference-counted ownership forms
all contribute discarded code to the original library member.
The narrow and wide file buffers start buffered, retain their locale's
conversion facet and refresh it on `imbue`. Their `sync` methods compare an
overflow result with the character traits' end-of-file value before flushing
the file. Both 328-byte constructors, both 172-byte `sync` methods and both
208-byte `imbue` methods match the corresponding library functions and
relocations.

On a failed write, `basic_filebuf::overflow` moves the unwritten characters
to the front of its buffer. Both specializations call the PS2 library's
forward-copying `memcpy` at both failure sites, including when the source
and destination overlap. Hosted builds use `memmove` for this operation.
Restoring the four archive relocation targets puts three individually
identifiable iostream types at their exact retail indices, up from one.
The number in relative order by complete definition changes from 40 to 38.

The vector keeps its allocator and capacity in a compressed pair. On growth,
insertion records the old position and data pointer, allocates through the
stored allocator, copies both ranges and releases the old allocation with its
old capacity. This puts `olddata` and `newsize` in their recorded register
`r2`. All 872 instruction bytes, relocation targets and native function
attributes agree with the shipped MSL member. With the capacity growth loop in
C++, insertion emits all 30 retail line-row addresses. The branch-likely that
gives an empty vector its initial capacity still uses inline assembly.

The release vector header checks the insertion length before choosing whether
to grow. It throws `length_error` with exceptions enabled and calls
`std::__msl_error` when `_MSL_NO_EXCEPTIONS` is defined. Restoring this guard
recovers the relative source lines of 12 more rows in the linked insert
function. Fifteen of its 29 nonzero rows now match in address, column and
relative source line. The terminal row also matches.

Compiling the complete period MSL headers with the released 3.0.1 compiler
matches machine code and relocations for 130 of the 163 archive functions.
Applying the same initial-capacity branch to that source raises the count to
131. The additional match over the reconstructed source is
`ios_base::Init::Init()`. Its 136 instruction bytes agree in both builds.
The period headers also reproduce the compiler numbers on its two local
statics and their two guards, which its six small-data relocations name.
With the recorded source paths, this build reproduces all four linked
bodies, the row addresses of 124 archive line tables and the complete
contents of 119 tables. Its wide `read2` loses the matching function record.

The 3.0 disc dates `ANSICPP_PS2.LIB` to November 13, 2001. Its compiler
release notes record a branch-delay-slot fix on November 21, and the shipped
compiler plug-in dates to November 26. Rebuilding the seven library sources
in archive order with that plug-in, the original `MSL C++.PS2.mcp` release
settings and the recorded source paths reproduces all 146 iostream paths,
132 function records and 128 complete line tables. Machine code and relocations
match for 140 of 163 `.text` functions and the `.init` function. Compiling
the same iostream source alone puts 58 of 153 types in retail order. Compiling
it after `complex.cpp` and `ios.cpp` raises that to 62. The function and
line-table results agree in both builds.

The release project lists the seven library sources in the same order as
the archive. All seven share the same per-file options. Passing the rebuilt
iostream object through the January librarian changes section alignment
headers and preserves every section's contents, including the type order.
In a separate November compile using the untouched `iostream.cpp` and 101
untouched MSL C++ headers, 43 complete type definitions and 11 types identified
by file variables retain their relative retail order. The shipped object
reproduces all 153 definitions and all 52 variable-referenced types in order.

Compiling the reconstructed iostream at its recorded installation paths with
the November 2001 MWCC 3.0 reproduces 140 of the 163 `.text` bodies and their
relocations. The ten additional matches are the narrow and wide versions of
`basic_streambuf::uflow` and `basic_filebuf`'s `uflow`, `pbackfail`, `read1` and
`unshift`. The two compiler releases schedule branches and their delay slots
differently in these functions. Both reproduce all four bodies linked into the
game and all 146 function source paths. The November compiler reproduces
137 complete function records and all row addresses in 107 tables. The January
compiler reproduces 134 records and 103 row-address tables. Both reproduce
every column and relative source line in 73 tables.

The nine remaining archive function records differ only in their end address.
They belong to the two stream initializers, both `basic_filebuf::overflow`
specializations, both output-stream sentry constructors, `ctype<wchar_t>::do_narrow`
and the two `range_map` subscript operators. In each of `__nInit` and `__wInit`,
the archive leaves a `nop` in the branch delay slot at offsets `0xf4`, `0x130`
and `0x16c` when constructing the first three streams. The configured compiler
fills each slot with the next argument setup. Accounting for those three words
and the resulting four branch displacements reconciles all 159 generated words
and all 78 relocation sites and targets in each constructor.
Running stock November MWCC through Wibo records the host paths for the
two linked function records. In Wine the compiler opens the actual files
at the paths under its SDK's `MSL_Common/Src` and `MSL_Common/Include`
directories. A fixed guest environment also reproduces the same complete compiler
object from checkouts with different path lengths, including concurrent builds.
The December 2000 compiler emits a branch-likely instruction in a freestanding
narrowing function and in a small loop. The November 2001 and January 2002
compilers emit ordinary branches in both controls. The December compiler rejects
the period vector header's call to `compressed_pair::first()` while instantiating
iostream.

The static initializer comes from the explicit `ctype<wchar_t>` instantiation, whose
facet id has an empty inline constructor, so `__sinit_iostream.cpp` only sets the
template guard. `wchar_type` gives the DWARF's `ctype<w>` mangling. Retail dead-stripped
the unreferenced id (the DWARF records it and its `id_`, the symbol table does not). The
adapter discards it likewise: the unit's extracted `.sbss` does not name it.

`sdk/libmpeg/init.c` reconstructs all nineteen MPEG sequence, reset,
error, and DMA helpers from typed m2c. The partial decoder records cover
only identified members and explicitly padded unknown ranges. The
[SDK reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libmpeg/init.c)
corroborates the sequence parser and frame/field views; retail here keeps
that state per decoder and additionally accepts profile/level `0x44`.
Frame dimensions are rounded to macroblocks, with paired field rows for
interlaced MPEG-2 sequences. Frame buffers are reallocated only when the
rounded dimensions change, and nine reference-image records retain their
frame/top/bottom layout and accelerated uncached aliases.

The bitstream feeder aligns the decoder's tag storage to 16 bytes, splits
input into at most `0xFFF40` bytes, rounds each quadword count upward, and
uses REF tags followed by a REFE tag. Each 64-bit header store retains the
native sync; the tag's upper quadword half stays untouched. Cache flushing
precedes the interrupt-masked channel-4 chain start. Nonpositive sizes
retain the native chain-start behavior without initializing any tag.
Error reporting preserves the owner load before the decoder-null check,
callback fallback, and fixed 256-byte formatting buffer. Unsupported
extensions report errors without inventing bitstream skipping behavior.

The Sony profile reproduces all nineteen functions.
`_initSeq` keeps signed `height / 2` expressions in its six field-initializer
calls. The compiler reduces these even dimensions to one arithmetic shift;
precomputing a half-height or spelling it as a shift changes the branch
scheduling, reference lifetimes, and argument moves. The dispatcher declaration
uses the matched implementation's `int` return, with the error record passed
through its callback-union view. The uncached-address helper's inline boundary
retains the native repeated field-offset multiplications; a macro folds them
into one. Initializing the scratchpad base before `_ipuSetMPEG1` also preserves
the native saved register while the scheduler places its load after the call.

The two 64-byte quantizer tables are defined in `var.c`. Both its compiler object
and the separate default DMA callbacks' object reproduce their complete SDK
2.4.2 archive members, including ECOFF records. The first table uses a 64-byte boundary, consistent with the
[reference DMA table](https://github.com/nathanialf/ico-pc/blob/main/sce/libmpeg/var.c).
This alignment supplies the gap after the preceding stream table. Their data
section ends before the following IPU library-info record, as the retail ELF
section symbols establish; that record opens `setD4_CHCR`'s data. The nine
strings match all 323 emitted bytes; the
native span includes five additional alignment bytes. Compiled data owns both
tables and the string pool; no assembly fallbacks remain.

`sdk/libdma/memclr.c` reconstructs all seventeen libdma controller routines from
typed m2c, the shared channel layout, and the
[SDK declarations](https://github.com/ethteck/kh1/blob/master/include/sdk/ee/libdma.h).
The [archive reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libdma/libdma.c)
corroborates the word-level control masks and timeout flow, although its
derived environment-field names and pause interface differ from retail
here. The environment retains the SDK's STS/STD/MFD byte order, the
four halfwords, and the ring-buffer address/mask, totaling twenty bytes.
All five global control registers are read before validation, and invalid
selectors return distinct negative codes without writing the environment.
Reset leaves the three SIF channels alone and preserves the DMA-enable
return value. Stall-address queries use `(void*)-1` as their sentinel.

CHCR polling reads a complete volatile word. A volatile bitfield access
instead generates a byte load under this compiler, so it is unsuitable
for that hardware register. Updates use local `tD_CHCR` copies and retain
the native single-word write. Address setters test the channel's existing
address against the sentinel; they do not test the new argument. Blocking
sync/watch retain the default countdown, repeated diagnostic behavior,
and start-bit clearing rather than adding a timeout-error return. Watch
polls MADR against the requested limit. Pause retains the DMA-enable
register sequence and returns the previous full CHCR; restart reports
its previous start bit.

The Sony profile reproduces all seventeen functions.
The timeout helper keeps separate current and updated CHCR copies: it
clears the updated start bit, copies that value back for the loop test,
and publishes the updated word. Keeping that shared operation inline
also restores sync's countdown/channel allocation. The SDK header's
`setCHCR` comma expression updates MOD, DIR, and STR on the channel
lvalue itself; replacing it with three statements or a separate local
copy changes transfer-count store scheduling. m2c's analysis copy combines
unsupported unaligned doubleword pairs for typing; the C environment
assignments reproduce the original LDL/LDR and SDL/SDR pairs themselves.

The 172 data bytes and 22 diagnostic-string bytes match retail, with
four and two trailing alignment bytes respectively supplied by the next
section. Channel/debug/current-environment globals and private lookup
arrays/library info retain their original scope. The disassembler's
`D_FFFFFF` is the countdown's immediate `0x00FFFFFF`, not a pointer; symbol
metadata ignores that false address. Text, writable data, and the private
diagnostic pool are compiler-owned, with no assembly fallbacks.

`sdk/libc/__sfvwrite.c` restores newlib's vector stream writer from typed m2c
and the [newlib 1.9 implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdio/fvwrite.c).
The BSD notice is retained. `newlib_fvwrite.h` supplies the eight-byte
`__siov` and twelve-byte `__suio` records, including the signed residual
count. The original `GETIOV`, `COPY`, and write-setup macros preserve empty
vector skipping, overlap-safe buffer copies, and the existing stream ABI.

Unbuffered streams cap each write at `BUFSIZ`. Fully buffered streams
fill/flush a partial buffer or write a whole buffer-sized chunk directly.
String streams copy only the prefix that fits but consume the entire
input count, preserving bounded-formatting length behavior. Line-buffered
streams retain the newline-distance state across partial writes and flush
when the newline is consumed. Write/flush failures preserve the remaining
residual and set `__SERR`. The newlib profile reproduces the
entire function exactly; it owns no separate data or read-only section.

`sdk/libmpeg/mpeg.c` reconstructs all thirty-five MPEG public-control,
callback, arena-allocation, and picture-dispatch routines from typed m2c.
The [SDK declarations](https://github.com/ethteck/kh1/blob/master/include/sdk/ee/libmpeg.h)
confirm that callback registration returns the previous callback pointer;
`libmpeg.h` declares that interface. The
[archive reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libmpeg/mpeg.c)
corroborates the arena and decoder flow, although retail here stores state
per decoder, clears the work area before alignment, and requires `0x10C0`
bytes before the dynamic arena. The decoder layout includes the nine
reference-image views and the complete IPU tag workspace.

The file-local library marker `PsIIlibmpeg 2420` reproduces the complete
11,576-byte SDK 2.4.2 `mpeg.o`. The game link discards the marker, so the
retail load images themselves provide no version string for this member.

Picture dispatch preserves frame/field skipping, second-field retries,
reference flushing, callback ordering, and termination when either a
picture is output or end-of-stream is reached. Both display-offset getters
return the X-offset array in retail. Initialization, successful creation,
and reset leave their declared integer results unspecified; the draft
does not invent success values. Arena alignment uses unsigned division,
including its native division-by-zero trap, rather than assuming a
power-of-two alignment.

The decoder's PTS gap, last-shown time, and PTM are `long`, like the
`sceMpeg` time stamps. Under the default type-based aliasing, sharing that
alias set keeps creation's caller stores ahead of the decoder's PTM store.
Arena allocation tests the fitting case first. Picture selection is a
pretested loop. Frame decoding keeps the reference-update result separate
from the decoded flag, and field decoding returns early when the stream ends
or the second field does not match the expected picture structure.

The Sony profile reproduces all thirty-five
functions. Compiled rodata owns the three strings and the switch table, and
its 16-byte section alignment opens the unit's rodata at its retail boundary.
No assembly fallbacks remain.

`sdk/libm/__ieee754_fmod.c` restores double-precision remainder from typed m2c
and Sun's [fdlibm implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/e_fmod.c),
with its notice preserved. The high/low-word shift-and-subtract reduction
retains subnormal normalization, borrow propagation, signed-zero returns,
and the exceptional multiply/divide path. The shared word macros rebuild
the result without introducing an uninitialized C value; the temporary
register reads in retail arise from the compiler's union-field updates.

The newlib profile reproduces all `0x41C` code bytes and
the 24-byte read-only section. The file-local `one` and signed `Zero`
array retain retail order and scope. The assembler profile preserves the
indexed-load expansion used by the signed-zero lookup. The whole unit
links from C.

`sdk/libm/atan.c` restores double-precision arctangent from typed m2c and Sun's
[fdlibm implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/s_atan.c),
with its notice preserved. The four reduction intervals, separate odd/even
polynomials, high/low correction tables, NaN propagation, and signed
large-input limits follow retail. Exact hexadecimal constants avoid the
historical compiler's decimal conversion differences.

The newlib profile reproduces the
instruction stream; the raw comparison retains only a name difference
for the generated `huge` literal pool. `-fno-builtin` preserves the explicit
`fabs` call. All 176 read-only bytes match, including the three private
tables, `one`, `huge`, and the repeated compiler literal. Retail ELF
section symbols put the next object's private `huge` at `0x00349D70`;
that constant belongs to `sdk/libm/floor.c`, ahead of its literal. Both units
link from C.

`sdk/libm/__ieee754_rem_pio2.c` links double-precision range reduction
reconstructed from typed m2c and Sun's
[fdlibm implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/e_rem_pio2.c),
with its notice preserved. It retains the direct small-input result,
signed one-step reductions, cancellation-driven second/third corrections,
nonfinite-input handling, and three base-`2^24` chunks for the kernel
reducer. The scaled double is rebuilt with newlib's `GET_LOW_WORD`,
`SET_LOW_WORD`, and `SET_HIGH_WORD` macros; each macro's full union round trip
fixes the word masking and scheduling.

The newlib profile matches the unit. The
two integer tables, ten scalar doubles, and repeated literal pools cover 592
bytes ending at `0x00349710` and link from C. Their constants retain exact
hexadecimal encodings. Retail ELF section symbols assign the following
four-byte `one`, padding, and `Zero` array to the float remainder unit, whose
rodata now starts there.

`sdk/libkernl/eeloadfile.c` reconstructs all eighteen SIF loadfile routines from typed
m2c and the shared RPC interface. The
[SDK reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libkernl/eeloadfile.c)
corroborates the global request buffer and version-stamp protocol; retail
here also has stop/unload and module-search calls. A 512-byte buffer is
shared between requests and replies. Its 252-byte argument block uses a
record assignment when clamped, reproducing the aligned/unaligned copy
paths without handwritten CPU assembly. Shorter copies retain `memcpy`.

Binding retains the empty retry delay, publishes the bound state before
querying the server stamp, and propagates that query's failure. Version
checks accept either matching stamps or the four-dot wildcard. Module
result pointers remain unconditional writes; wrapper calls supply their
own local result slot. ELF loading copies only entry point and GP, and
IOP memory access retains byte/halfword/word widths and distinct invalid-
type errors. Negative argument lengths retain retail's unchecked copy
behavior rather than adding validation.

EE GCC 2.9 reproduces the instruction stream. Initializing the local
library-stamp pointer before the server-stamp pointer restores version-
check address scheduling. Raw comparisons retain private-buffer interior
and string-pool relocation-name differences; linked verification covers
the actual addresses. The private buffer/client retain 64-byte alignment,
followed by the four-byte server stamp. Their `0x22C` BSS bytes precede
next-section alignment; the eight data bytes and twelve string bytes
retain order and ownership. The state word retains eight-byte alignment.
The following IOP reset packet needs 64-byte alignment, corroborated by
its DMA/cache-line role and the SDK reconstruction; its extraction
metadata carries that boundary rather than relying on the preceding BSS
span to supply the gap. All text and data link from C.

`sdk/libc/_Balloc.c` restores all seventeen multiple-precision conversion
helpers from typed m2c and David M. Gay's
[newlib 1.9 implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdlib/mprec.c).
The AT&T notice is retained in the source/header and
[`licenses/AT&T-dtoa.txt`](../licenses/AT&T-dtoa.txt).
`newlib_mprec.h` restores the 24-byte `_Bigint`, the reentrant freelist
and cached powers-of-five interfaces, and the original packed-word,
union-word, and copy macros. Limbs and carry/borrow temporaries are
explicitly 32-bit, independently of EE's 64-bit `long`.

The newlib profile reproduces all
seventeen instruction streams. Its older assembler retains the shift
scheduling in `_ulp` and `_ratio`. The raw power-of-five comparison has
only the name difference for `p05[i - 1]`'s negative table addend; the
source retains the indexed array access and the function-local table.
The subtraction helper preserves signed halfword borrow propagation,
and the double helpers reconstruct both union words before returning.

The private three-integer table and three global power-of-ten tables
own 296 read-only bytes. Exact hexadecimal doubles preserve every retail
encoding. ELF section symbols put the start at `p05.0`, `0x0034A8B8`;
the preceding zero belongs to the locale object's alignment gap, and the
YAML follows that boundary. There is no separately owned writable
state: freelists and cached powers remain in `_reent`. Text and the
constant tables link from C.

`sdk/libkernl/sifrpc.c` reconstructs all twenty-two SIF RPC routines from
typed m2c and links all twenty-two from C, without function fallbacks.
`sifrpc.h` carries the receive, server, queue, and callback declarations from the
[SDK interfaces](https://github.com/ethteck/kh1/blob/master/include/sdk/ee/sifrpc.h).
Private 64-byte packet slots, bind/call/data/reply views, and the runtime
table cover the observed layouts. The
[SDK reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libkernl/sifrpc.c)
corroborates the protocol. Typed packet and record fields retain the SDK
interfaces. `SifRpcTransferWire` holds transported addresses as 32-bit words;
its named payload union represents data addresses, bind IDs, call arguments,
and reply fields without raw word indexing. Pointers are decoded only where
the handler consumes them.
All four command handlers use the command interface's `void*, void*`
signature and recover typed packet/runtime views inside the handler.
Registration therefore needs no incompatible function-pointer casts, and
the signature leaves the compiler-only instructions unchanged.

The draft preserves interrupt masking around allocation and queue edits,
uncached buffer aliases, packet-ID rollover behavior, semaphore cleanup
on submission failures, asynchronous callbacks, FIFO server requests,
and both command and direct-DMA replies. Shared send/receive buffers
write back the larger range. Direct DMA retries retain the native empty
delay, without inserting NOPs or introducing volatile loop counters.
Server removal retains the predecessor/head return behavior.

EE GCC 2.9 reproduces all twenty-two compiler-only functions. Before removing
the last fallback, all twenty-one recovered bodies also matched in the
placeholder compilation. Data and bind replies snapshot their packet address
and receiver before writing the reply. The shared wire view preserves the
native aliasing between a request's source-address word and a reply's command
word. Completion uses `sceSifRpcData`, the common prefix of client and receive
records, rather than treating every recipient as a complete client.

Registration uses two empty compiler barriers, labeled `FAKEMATCH`, between
the link clears, command store, and queue-head read. The call callback uses
one after updating the queue tail, retaining that store before packet reads.
The barriers emit no instructions. `sceSifCallRpc` uses labeled volatile views
for its slot-ID read and four client publication stores; ordinary typed
accesses swap the packet-pointer and packet-ID stores. These ordering boundaries
remain provisional. Public SDK field and callback types stay unchanged.

Three private 2,048-byte DMA tables retain 64-byte alignment, followed by
the 44-byte runtime record. The split labels inside `_free_buffer` are
interior references, not additional allocations. The initialized check
word remains `.data`. C owns the complete runtime state. The following
file-I/O BSS section retains 64-byte input alignment, established by its
recovered cache-aligned buffers and verified compiler section header; its
first pointer is not itself an independently aligned DMA buffer. Explicit
segment alignment in the layout preserves that boundary after the RPC
runtime's 44 bytes, rather than extending the record with artificial padding.

This unit's private `_data_table` and the preceding SIF command unit's object
of the same name remain distinct. Native references retain their local,
section-relative binding.

`sdk/libpad/libpad.c` reconstructs all thirty libpad routines from typed
m2c and the [SDK reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libpad/libpad.c).
The retail command record is 32 bytes, with eight command buffers rather
than the reference's 64-byte slots. The 128-byte input frame includes the
actuator, combination, mode, and button-mask fields; frame selection first
invalidates both DMA frames and compares their signed sequence numbers.

The send helper skips polling a zero DMA ID, retains the previous ID on
submission failure, and returns success to `scePadSetActDirect`. Its local
DMA array contains sixteen records although only one is submitted. Mode,
alignment, button, and reference-voltage RPCs reload their reply word after
`scePadSetReqState`; m2c incorrectly collapses those reloads, so the native
assembly remains authoritative. `scePadSetWarningLevel` returns the RPC
result rather than void, matching the SDK interface and retail code.

EE GCC 2.9 reproduces all thirty routines; the `D_FFFF` countdown symbol is
spimdisasm's reading of `lui 1; addiu -1`, and the bytes are identical.
Port-open reads the reply's IOP buffer address through a pointer lvalue, not
through the `int` buffer. An `int` load shares the alias set of the `opened`
store; after reload, when no base addresses are known, that makes the store
wait on the load, raises the load's priority, and schedules it ahead of the
address arithmetic. The slot is filled as opened, IOP buffer, DMA area, and
command buffer before the command frame and DMA ID are cleared; the second
scheduling pass orders the stores by alias set from there.

The orphan `tPadDma Structure Invalid` literal comes from a folded
`sizeof(PadDmaFrame) != 128` check at the top of `scePadInit`. GCC 2.9 emits a
literal when it expands the statement, before jump optimization deletes the
branch. The state-name tables are defined after port-open, because their
initializer strings follow its diagnostics in retail `.rodata`. The unit links
from C with its data, string pool, and BSS.

`sdk/libkernl/kprintf.c` reconstructs all eight kernel-printing routines from
scoped, typed m2c and the
[SDK reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libkernl/kprintf.c).
The UART polls its transmit status through volatile MMIO; serial output
inserts CR before LF. DECI2 retains the 128-byte line buffer, flush limit,
and shared output-sink swap around `scePrintf`. The EE varargs macros
preserve eight-byte argument-save slots without hardcoding stack offsets.

The formatter preserves its limited zero-padding, signed/unsigned
integer widths, lowercase hexadecimal, and native string behavior:
`%s` tests the first character rather than the pointer before printing
`(null)`. `%e` and `%f` read a float from each argument slot, promote it
for software-double formatting, and special-case zero. The floating
helper retains its conversion to unsigned integer before calling `ftoi`;
that surprising conversion is present in retail. Analysis uses 64-bit
bit-pattern prototypes for software-double helpers; production uses C
math expressions and the ordinary float-to-double conversion.

The Sony profile reproduces all eight routines, and this unit fixes the profile's
assembler: only the DTL-S13010 SDK's preserves the floating-compare hazard NOP
and the resulting branch alignment while filling the UART store and integer
conversion return delay slots. The 991111a assembler leaves those
return slots empty; assembler 2.96 omits the floating-compare delay. The source
needs no instruction padding or scheduling assembly.

Setup checks the DTL-S13010 archive, executable wrappers, binaries, and bundled Linux
loader/runtime; the build wrapper also checks those runtime files. Compiled data
owns the relocatable output-sink pointer and count; the first data object keeps
the eight-byte boundary observed between SDK units. It also owns the floating
constants, format strings and switch table, and the 128-byte BSS line buffer.

`sdk/libcdvd/CB_DelayTh.c` reconstructs all twenty-one libcdvd core routines
from typed m2c and the
[SDK reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libcdvd/cdvd000.c).
The retail library is version 2420. Its power-off setup only installs
command handler `0x80000012`, clears the initialization flag, and marks
that setup complete; the older reference's power-off RPC client and
binding loop do not belong in this version.

The source retains callback-thread shutdown, semaphore cleanup on RPC
failure, short polling delays, version checks, and uncached DMA replies.
Callbacks use their function-pointer types. Shared callback numbers and
the pending-callback flag retain volatile declarations. Semaphore handles,
the initialization guard, and shutdown flags use ordered access views at
publication and handoff sites while retaining their original storage types.
These accesses preserve callback flag clearing before signaling, semaphore
publication before the next creation, and the initialization guard around
power-off interrupt handling. The read-mode reset is also ordered, matching
its use in the asynchronous read unit. The read completion record describes
two byte counts, two destinations, and two 64-byte bounce buffers. Search
replies copy the complete byte-aligned 36-byte wire entry before using typed
file fields. The native search diagnostic checks are nested.

The Sony profile reproduces all twenty-one routines,
including the delay handler. Its `sync`/`ei` hardware primitive follows
the C semaphore call; no handwritten prologue or copied function body is
needed. The read interrupt's two low-half `D_20000010`/`D_20000050`
references are uncached-record offsets, not separate allocations. Text
and the private diagnostic pool are compiler-owned.

Twenty functions compare at 100% with default objdiff settings.
`sceCdDiskReady` shows a single HI16 comparison difference: two control-flow
paths load the same high half and converge on one `_sceCd_scmdrdata` low-half
reference. The compiler's section-relative relocations are intact, but
[objdiff's MIPS pairing](https://github.com/encounter/objdiff/blob/main/objdiff-core/src/arch/mips.rs)
keeps only one pending HI16 and displays the other as the data-section marker.
The linked instruction bytes match retail and progress credits the complete
linked unit; a direct object diff still shows this comparison limitation.

The reconstructed writable data matches all `0x1a70` retail bytes from
`0x2f8ec0`, including the library stamp, flags, function-local `c_cnt`,
and DMA buffers. Buffer sizes follow retail symbols: ncmd receive 96,
ncmd send 4096, read completion 144, read position 16, scmd receive 1056,
and scmd send 1032 bytes. The data interval starts at the library stamp,
which belongs to this unit rather than the preceding sound unit.
The `0x294` BSS bytes end at `0x37f414`; the following stream-mode object
retains its separate owner and four-byte alignment gap. All code and
owned data link from C, with no assembly fallbacks.

`sdk/libc/malloc_extend_top.c` restores both `malloc_extend_top` and
`_malloc_r` from typed m2c and newlib's public-domain
[dlmalloc 2.6.4](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdlib/mallocr.c).
The allocator retains 32-bit chunk words, 16-byte alignment, 4,096-byte
heap pages, and EE's 64-bit `long` accounting. The original
`SIZE_T_SMALLER_THAN_LONG` subtraction avoids unsigned wrap when a bin
chunk is smaller than the request. The 16-byte alignment configuration
also skips adjacent small bins that cannot contain aligned chunk sizes.

The extension helper preserves foreign-sbrk detection, alignment
correction, double fenceposts, old-top release, and both high-water
marks. Allocation retains exact-bin selection, last-remainder splitting,
ordered large bins, block-bit scanning, and top-chunk fallback. The bin
initializer uses the original relocatable self-references rather than
fixed addresses.

The newlib profile reproduces both routines exactly:
`0x258` and `0x728` instruction bytes. The complete unit, including the
128 bin heads and all allocator configuration/statistics data, links
from C.

`sdk/libmpeg/pack.c` reconstructs all eight PSS stream-mapping, demultiplexing,
and packet-header routines from typed m2c and the
[SDK reconstruction](https://github.com/nathanialf/ico-pc/blob/main/sce/libmpeg/pack.c).
It retains the ten stream templates, ring-relative bit positions,
stream-specific and fallback callbacks, 33-bit timestamps, scrambling
flags, extension lengths, and private-stream payload adjustments.
`_PES_packet` takes the decoder as its first argument for `_Error`;
that argument is missing from the reference reconstruction.

The [SDK header](https://github.com/ethteck/kh1/blob/master/include/sdk/ee/libmpeg.h)
confirms `sceMpegCbData` is a 32-byte union and
`sceMpegAddStrCallback` returns the previous callback pointer; the public
header declares both. The other MPEG units use that one union record where
they once reserved eight four-byte callback records. This keeps the native
stack space, leaves the init and sequence units' text and data identical,
and restores `_doCSC2`'s callback stack layout. Existing game callers ignore
the registration return value. The native registration behavior increments
the callback count even when replacing an existing entry; it is retained.

EE GCC 2.9 reproduces all eight routines. The packet's PTS/DTS members use
EE's 64-bit `long`, matching `sceMpegCbDataStr`. Using `long long` keeps their
widths but changes alias analysis and callback-record load/store scheduling.
The 16-byte header-length table remains a local initialized array copied from
rodata on entry. Compiled data owns the 160-byte stream table, parser
initializer, and error string, with no assembly fallbacks.

`sdk/libm/__kernel_rem_pio2f.c` reconstructs the float large-argument
pi/2 reduction kernel from typed m2c and
[newlib's fdlibm float conversion](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/kf_rem_pio2.c).
It retains base-256 input digits, quotient reduction modulo eight,
carry/complement handling, extra-term recomputation after cancellation,
and compensated output compression. The Sun notice and Ian Lance Taylor
float-conversion attribution are preserved.

EE GCC 2.96 with the pinned `2.9-991111` assembler reproduces the complete
function, including floating-point transfer hazards, branch alignment, and EE
conditional moves. The original C body links without assembly fallbacks.

Compiled read-only data owns the 76-byte region beginning at `0x349C28`: three
initial precision counts, alignment, eleven pi/2 chunks, and four scalar
constants. The next object's alignment supplies the four-byte gap before
`0x349C78`. Retail section and local symbols identify the following `one`,
`pio4`, and `pio4lo` as tangent constants; they link from
`sdk/libm/__kernel_tanf.c` as file-scope statics ahead of its coefficient table.

`sdk/libmc/sceMcInit.c` reconstructs the complete memory-card RPC library from
retail assembly, typed m2c, and the
[ICO libmc reference](https://github.com/nathanialf/ico-pc/blob/main/sce/libmc/libmc.c).
Retail identifies this release as `PsIIlibmc   2430`; it includes
`sceMcEnd` and `sceMcUdCheckNewCard`, and requires mcserv 0x20A and
mcman 0x20E. EE GCC 2.9 reproduces all 28 routines. The compiler-only
comparison's remaining differences are private string/interior-buffer
references and disassembler-inferred uncached-offset symbols.

The command and filename requests are typed 48- and 1044-byte records.
The file-information copy uses a byte-aligned 64-byte record, preserving
retail's unaligned transfers. Read completion copies the two partial
cache lines through the uncached alias; get-info completion interprets
the same 192-byte reply storage with its own layout. The asynchronous
request keeps its semaphore until `sceMcSync` observes completion.
`_lmcGetClientPtr` uses pointer output parameters, without the reference's
integer-alias workaround. Its instructions still match retail.

The source owns the library stamp at `0x2fa980`, its two state words,
the four diagnostic strings, and the full BSS interval
`0x37f700..0x380d00`. The stamp belongs to libmc, not to the preceding
libpad data interval. The following `_ctype_` table at `0x34a708` belongs to
`sdk/libc/ctype.c`, not to libmc.

`sdk/libm/__kernel_rem_pio2.c` reconstructs the double large-argument pi/2
reduction kernel from typed m2c and
[newlib's fdlibm source](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libm/math/k_rem_pio2.c).
It retains the 24-bit digit products, quotient modulo eight, complement
and carry handling, recomputation after cancellation, and all four
precision compression paths. Software-double helper prototypes are used
only for m2c analysis; production source uses ordinary double arithmetic.
The Sun permission notice is preserved.

The newlib profile reproduces the complete 0xB4C-byte
function. The 112 constant bytes from `0x349b48` also match retail,
including the initial precision table and eight pi/2 chunks. The next
`half` and `S1` through `S6` constants belong to the sine kernel, as
confirmed by retail local symbols; `sdk/libm/__kernel_sin` owns them ahead of
its literal pool.

The Metrowerks runtime has nine units under `src/mw`. In retail link order they are
`arrcondes` (array construction and destruction), `delarrop`, `MWRTTI`, `newarrop`,
`NMWException` (termination, unexpected exceptions and catch-type matching),
`StaticInitializers` (static initialization and the global destructor chain),
`__DecodeNumber`, `ExceptionHandler` (table
search and unwind actions) and `ExceptionHandlerTS` (frame restoration and the two
assembly entry points). Retail's symbol table groups the library's local symbols by
object. The period PS2 archive places `__register_global_object` and
`__initialize_cpp_rts` in one member. These functions appear consecutively
in the game, each at 16-byte alignment, and retain the same code and relocations.
Each unit is in Metrowerks' source order, which is the
reverse of retail's address order: the library was compiled with `-inline deferred`,
which generates a unit's functions last-defined-first once the whole unit is parsed.
Nothing has to be declared ahead or kept from inlining: `dthandler` precedes its use,
the handler's static functions precede their callers, and `std::terminate` and the
number decoders stay out of line because other units define them. Assembly functions
come out first, in source order. In the exception handler, `CurrentAction`
belongs between `FindExceptionRecord` and `NextAction`. With the action
decoders and the period standard-library declarations in scope, all four
switch tables have the retail names `@408`, `@510`, `@748` and `@1008`.

The handler's 17 functions, all 81 symbol entries and all 124 section
payloads reproduce the period object in order. The November command-line
compiler gives 55 non-allocated section headers an alignment of zero.
The January 2002 Metrowerks librarian writes one in those fields. Feeding
the reconstructed object to that librarian reproduces the complete 20,080-byte
archive member. The same archive check reproduces `nmwexception.o` (4,512
bytes), the array new and delete members (888 bytes each), the compressed
number decoder (1,240 bytes), `arraycondes.o` (5,592 bytes) and the target
exception handler (5,200 bytes). The complete static initializer member adds
3,232 bytes. The 7,864-byte RTTI member brings the total to 49,496 bytes
across all nine runtime members. The static initializer member also contains
an overlay initializer, the destructor-chain walker and the null pointer-to-member
object. The native link retains the main initializer, the registration function
and the chain head. The GNU build exports the overlay initializer, chain walker
and null pointer-to-member object as well.

The target handler defines a ten-entry image table. Registration stores pointers
to the first and last 12-byte entries in the next free slot and returns its
number. The caller supplies a one-past-the-end pointer. The archive also
contains the function that clears the slot. The PS2 lookup uses fixed linker
boundaries. The runtime declares those text boundaries as C functions and
takes their addresses. The game utility declares them as arrays of exception
indices, as recorded in the DWARF for `mwInit`. The native link discards the
registration functions and image table.

The units are reconstructed from typed m2c and retail ABI evidence. The
array-construction guard and catch-type matcher agree with the
[Metrowerks runtime reconstruction in TP](https://github.com/zeldaret/tp/blob/main/libs/PowerPC_EABI_Support/Runtime/Src/NMWException.cp).
That reference is CC0. The six array routines preserve the 16-byte allocation
header and destroy elements in reverse order. The construction guard keeps
its completed-element count in memory for cleanup. `__destroy_new_array2`
returns the allocation header to the caller after destruction.
`__destroy_new_array3` calls the supplied deallocator, passing the full
allocation size when the callback takes a size argument. These two entries
account for the final 396 bytes of code in the archive member.
The exception-table search and shared action decoders follow the CC0
[TWEWY runtime reconstruction](https://github.com/Yotona/twewy/blob/3f916f1a2d31f29bd7ec6fd89f3a87b696e79b9b/libs/runtime/src/ExceptionHandler.cpp),
with PS2 integer widths and signed return-address adjustment.
`__throw` and `__TransferControl` are whole-function `asm` bodies under
`.set noreorder`; MWCC adds no frame to them. The MIPS assembler rejects
`nofralloc`, and the `jal` target is written with its C++ name
(`__ThrowHandler`).

The runtime uses the November 26, 2001 MWCC 3.0 compiler with level-three
optimization, automatic deferred inlining, exceptions and RTTI enabled,
and small-data addressing and tail calls disabled. The action handler uses
level four. The common settings reproduce eleven archive exception and
exception-index sections across the array routines and frame helpers.
The unmodified released compiler reproduces `__end__catch` and
`__throw_catch_compare` directly; 3.0.1 differs in their delay slots.
This supports the runtime profile without establishing the compiler for
other units. `mw/gcc_wrapper` and `msl/iostream` compile their surviving
functions identically with 3.0 and 3.0.1. The wrapper uses 3.0.1 to emit its
recorded main-file path. The MSL build uses 3.0 at the original SDK paths.
`gcc_wrapper` is the game project's
own file, ahead of `system` in the link, and keeps source order. `__SetupFrameInfo` returns void;
treating its incidental final register value as a pointer changes
call-argument scheduling. Catch offsets are 64-bit `long` on EE.
The context models 32 full-width general registers and 32 floating-point
register bit patterns in a nested register context. Retail copies that
aggregate as 21 pairs of quadwords. The saved GPR count is signed.
`ExceptionInfo` ends with a four-byte `TargetExceptionInfo`. The period
interface defines one dummy integer in this record. The compiler can copy
that word with `lwc1` and `swc1`.
The two assembly register-transfer entry points retain the same field offsets.

The game retains 26 C++ routines and two assembly routines from these units.
The companion library object also supplies `std::set_terminate`,
`std::set_unexpected`, `std::unexpected` and its default handler. In the
Metrowerks runtime, the default unexpected handler calls the installed
terminate handler. The action decoder and overlay startup now use the same
12-byte exception index declaration. The loader and the main game controller
together gain eight entries in relative type order and one by variable identity.

The game keeps `std::exception`'s inline destructor, `what()`, vtable and type
record between `operator delete[]` and `operator new[]`. Their original owner is
`MWRTTI.cpp`. The `mwrtti.o` member of the period `MSLGCC_PS2.LIB` emits the
two retained strings under their retail names `@196` and `@204`. The game
discards the member's `strequal`, `__get_typeid` and `__dynamic_cast` functions.
The latter two implement type lookup and base-class adjustment, including the
`std::bad_typeid` and `std::bad_cast` exception paths.

With the November 2001 compiler, automatic deferred inlining, exceptions and
built-in `wchar_t`, the reconstructed member reproduces all three function
bodies, all 32 allocated sections and their relocation targets by symbol
identity. The shared `stdexcept` header declares `runtime_error`,
`range_error`, `overflow_error` and `underflow_error`. With that family in
declaration order, all 21 named symbols and all eleven compiler-generated names
agree with the archive. The January 2002 librarian reproduces the complete
7,864-byte member. In the game, `@196` names `std::exception` at `0x3485e0`
and `@204` names `exception` at `0x3485f8`.

The period newlib string header includes the reentrancy structure and declares
`strtok_r` and `_strdup_r` outside strict ANSI mode. Seven newlib source files
and MSL's `type_info` comparisons share that interface. Including the
reentrancy types accounts for three positions in all eleven names. The narrow
and wide `char_traits` specializations also follow the period member order.
The iostream compiler object is byte-identical after both changes.

The shared runtime declaration for a pointer to member function has a
12-byte representation. The constructor and destructor callbacks take a
signed short flag. The catch decoder checks for a null type before invoking
the target's address relocation macro. PS2 exception tables use addresses
resolved by the linker, so that macro returns its operand.

The leading 12 bytes at `0x10b624` are alignment padding, with no retail
function symbol or return instruction; the layout models them as padding
rather than a one-NOP function. Exception-table start and end are distinct
linker symbols even though the retail table is empty; relocation metadata
identifies the start references explicitly.
The runtime's and iostream's `std::exception` type records are file-local and
separate, as in retail: the vtable uses the runtime's, iostream's base lists its own.
The following `PsIIlibgraph2400` stamp belongs to `sceGsResetGraph`, as
confirmed by its retail section symbols; it precedes that source's
`gp` data, with the intervening alignment gap kept in the layout.

`sdk/libkernl/filestub.c` reconstructs the complete 40-routine EE file-I/O
RPC unit from typed m2c, retail assembly, and the
[ICO filestub reference](https://github.com/nathanialf/ico-pc/blob/main/sce/libkernl/filestub.c).
Named request views replace the reference's word-indexed command buffer.
The shared send allocation is 0xC40 bytes; the 0x440-byte reply packet
models its unaligned wire words, read-alignment tails, directory/stat
records, and bounded control replies. The interrupt-shared no-wait slot
table is volatile; no per-access volatile casts are needed.

Retail adds power-off callback registration and its interrupt wrapper,
guards the initial reply copy for negative request identifiers, keeps
the open flag mask `0x6fffffff`, and releases the FS semaphore on invalid
`Ioctl2`/`Devctl` lengths. These differences from the reference are
retained. `sceDopen` initializes the library before reserving a descriptor.
The `sceDread` RPC-error semaphore wait and `sceReadlink`'s oversized
transfer length also follow the native implementation. `sceOpen` uses
the shared EE varargs macros instead of a fixed stack displacement.

The function-local `rcv_adr` in `sceFsInit` and `ip0` in `sceIoctl` precede
the file's tentative BSS definitions. The resulting 0x13C0-byte BSS layout
matches every native object offset, including the 32-entry descriptor table,
RPC buffers, client, version word, and command-handler data. The named
no-wait helper retains the unsigned-short mode test; its compiler static
suffixes differ from retail without changing those objects' offsets.
The wildcard definition follows the reply handler, preserving the native
jump-table/string order. All non-pointer initialized state bytes match;
the wildcard pointer and jump-table entries remain relocatable.

With EE GCC 2.9, the complete unit links all forty routines without function
fallbacks. Its remaining comparison differences are private/interior addresses
and shared HI16 names; the linked instructions retain the retail addresses.

The receive handler copies each wire word into a named scalar through the
byte-aligned `FsWordBytes` record. Scalar request-ID assignment preserves the
native temporary and scan cache without the earlier register binding. The
inferred `D_20000140` is the directory-copy loop's 320-byte bound after selecting
the uncached alias, not an address; retail has no relocation there, and symbol
metadata suppresses that false pointer.

`sceIoctl` retains an overwritten `rc = 1` initializer, labeled `FAKEMATCH`.
It preserves the shared constant across dispatch and the native saved-register
and initialization-load scheduling. Moving semaphore setup, introducing a used
constant local, or changing compiler optimizations does not recover that
sequence. The original initializer remains unproven.

The unit owns its `.data`, `.rodata` and `.bss`. `_fs_init` is a plain
zero-initialized static: GCC 2.9 keeps an explicit `= 0` in `.data`, and an
explicit section attribute would emit it ahead of `_sceFs_q`. The receive
packet retains its `0x440` symbol size for interior references.
The `iopheap.o` archive member also has four-byte data alignment. The retail
layout places its data at an eight-byte boundary after `_fswildcard`.

## Decimal conversion

`sdk/libc/quorem.c` restores the bigint quotient helper and `_dtoa_r` from typed
m2c and [newlib 1.9.0's dtoa implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdlib/dtoa.c).
The AT&T notice is retained in the source and
[`licenses/AT&T-dtoa.txt`](../licenses/AT&T-dtoa.txt).
The shared bigint layout uses 32-bit limbs; EE `long` is 64-bit and would
change the packed-halfword subtraction and digit rounding. Analysis contexts
represent software-double arguments and return values as 64-bit integer bits;
production uses ordinary double arithmetic.

Modes 0/1 select a shortest representation, 2/4 cap significant digits, and
3/5 cap decimal places. Modes 6-9 use the corresponding digit limits without
the floating-point fast path. The reentrant result allocation is reused on
subsequent calls. The reconstruction retains subnormal normalization,
signed zero, infinity/NaN strings, decimal exponent correction, and ties-to-even
rounding.

The newlib profile reproduces both instruction sequences.
Exact hexadecimal literals preserve the two logarithm coefficients that its
decimal parser otherwise rounds one bit below retail. Both routines link from
C, including their strings, coefficients, and switch table.
The native rodata ends after the six-entry switch table at `0x34A868`.
Retail section symbols place the following `"C"` string with `impure_data`:
it is `_REENT_INIT`'s locale name, in `impure.c`'s rodata.

## Motion compensation and picture decoding

`sdk/libmpeg/mpc.c` reconstructs all 65 entry points from typed m2c, retail
assembly, and the [ICO MPEG reference](https://github.com/nathanialf/ico-pc/blob/main/sce/libmpeg/mpc.c).
The game passes a decoder pointer where the reference uses globals. Typed
records recover the `0x10C0` decoder, `0x68` reference image, `0x140`
macroblock record, and `0x1C` interpolation descriptor. The 16 luma/chroma
variants are hand-written `noreorder` MMI assembly (fixed registers, trapping
`addi` row counters, hand-filled delay slots) inside C functions that supply
only the return; each is one assembly statement transcribed from retail. They
retain zero-row handling for vertical interpolation,
macroblock boundary skips, and the different signed-positive rounding biases.
The `_rix_111` kernel changes its interpolation bias from two to one after
the first output row, reusing the register for the averaging bias, including
across the macroblock boundary. The two pixel-pack
routines retain wrapping halfword addition and signed clamping to `0..255`;
they are hand-written assembly statements too. Retail keeps the eight-halfword
clamp mask in `_copyRefImage`'s text, after two alignment `nop`s and ahead of
the compiler's return, and `_copyAddRefImage` addresses it there, so the mask
is a label inside that statement rather than a C object. Its `.align 4`
retains the mask's 16-byte alignment and the complete text section's alignment.

EE timestamps use `long`, matching the public MPEG declarations. Substituting
`long long` changes alias analysis despite the identical 64-bit size: the
presentation-timestamp store must precede the subsequent `ptsGap` reload.
The native `_markOutput` has no consumed return value and matches as `void`.
`_updateTempTackData` initializes its tracking locals on every call in this
version; the reference's persistent locals would change behavior. DMA setup
retains interrupt exclusion, and the reference-image chain keeps its `sync`
before starting channel 9. Callback payloads use the shared typed union.

The 168-byte writable data section retains the two private dispatch tables
and the global `_isDirty` and `_showCount` arrays. Its 104 non-pointer bytes
match retail, and all 16 pointers remain section-relative relocations. The
function-local DMA tag buffer retains 512 bytes with 64-byte alignment; it is
the unit's whole `.bss`, which the C object owns. `dmaRefImage` reads the second
source address into a local ahead of the last-row test: the loop pass hoists
invariants in the order the body first mentions them, and retail hoists the
second address base before `cnt - 1`.

The sixteen interpolation kernels share the archive's seven assembler names
for the byte offsets in `MCRefDesc`. The reference-image and IPU receive helpers
use the DMA channel registers and the same uncached-address conversion as the
sequence initializer. EE GCC emits both helpers out of line at the end of the
object. All 65 procedure descriptors, all instruction and data sections, and
their relocations match the SDK archive. One private name differs in the ELF
and ECOFF symbol tables. EE GCC calls the DMA tag array `_sprtagdata.6` and the
archive calls it `_sprtagdata.24`.

Splat's inferred `D_20000020` is a tag stride or reply-member offset after
selecting an uncached alias, rather than a linked address; symbol metadata
ignores that false pointer alongside the adjacent offsets.

The Sony profile matches the complete translation unit.
Earlier C versions of the vector kernels left a persistent GCC
register-precision mask that saved later `s7` values as quadwords; the
assembly-statement kernels do not, so the motion-vector and timestamp routines
save `s7` as retail does.

All 65 entry points and the unit's text, literals, writable data, and BSS link
from C. Splat emits `_copyRefImage` as raw words and omits its two mask-address
relocations, so objdiff leaves that function below 100%. Linked-byte and native
relocation checks establish its match. `_updateRefImage` clears the selected
image's validity before copying its metadata; preserve this order for GCC's
alias scheduling. A skipped
macroblock marks its record before the decoder's DC reset flag, and the slice
loop advances the macroblock address and record index before the remaining
increment. Bit reads compute the result before resetting the cached length.
Motion-vector decoding follows the reference decoder's conditional residual
reads. `_getAllRefs` keeps one variable for the field-line flag
passed to frame-picture references and for the reference-set selector of
field pictures, with the field parity as a separate local; retail holds the
first two in one register and the allocator's priority order needs their
combined reference count. `_getRef0` and `_cpr8` spill several values, and GCC
hands out stack slots in pseudo-register order: variables in declaration order,
expression temporaries as their statements are expanded. `_cpr8` declares `n`
first. `_getRef0` declares its count and descriptor pointers without
initializers and assigns them after the declarations; initializers would
create their temporaries ahead of the later variables and swap two slots.
Variable-length decoding and the block-decoder wait read BP before taking a
nonvolatile TOP snapshot once decoding stops, as in the ICO reference. Their
busy-waits retain volatile accesses.

## Buffered formatted output

`sdk/libc/__sprint.c` reconstructs the vector flush helper, buffered-stream wrapper,
`vfprintf`, `_vfprintf_r`, decimal conversion adapter, and exponent formatter
from typed m2c and [newlib 1.9.0](https://github.com/mirror/newlib-cygwin/blob/newlib-1_9_0/newlib/libc/stdio/vfprintf.c).
The Berkeley notice is retained in the source and
[`licenses/BSD-UC-1990.txt`](../licenses/BSD-UC-1990.txt).
The shared stream and I/O-vector records retain their native layouts.
The temporary unbuffered-stream wrapper copies the owning reentrant state,
write callback, and cookie before using its 1024-byte stack buffer.

The local variadic reader advances eight bytes for every argument, including
32-bit integers and pointers; EE `long` arguments use the full 64-bit slot.
This build parses `ll` and `q` flags without enabling the separate quad-integer
extraction path. The float path retains locale decimal-point selection,
negative zero, infinity/NaN text, exponent choice, and `_dtoa_r`'s trailing-zero
handling. The exponent helper uses a 308-byte scratch buffer in retail,
rather than the reference's 40 bytes. Its function size and frame match with
that native bound. Floating state, exponent size, and hexadecimal digit
pointers are assigned on their consuming paths; no speculative initializers
are added to the native data flow.

The 160-byte padding/string prefix of rodata matches retail exactly; the
switch table retains compiler-generated relocatable branch targets.
EE GCC 2.96 with assembler 2.9 reproduces all six routines, and the unit links
from C with its rodata. `_vfprintf_r` keeps the floating argument in a plain
`double` local, as older newlib does, not in 1.9.0's `int`/`double` union: the
union lives in memory and is loaded into a temporary before each call, where
retail reloads a spilled value straight into the argument register. Its
`PRINT` macro stores the vector length before the base, so a length loaded
for a preceding comparison is still valid when it is stored. The argument
reader copies the cursor, advances it, then loads through the copy, which is
what `__builtin_va_arg` expands to; va-mips.h's advance-then-read-at-`-8` form
does not match. newlib's default `long` for `_POINTER_INT` makes `%p`
sign-extend the pointer, as retail's `lw` does. The function-static `blanks.0`
and `zeroes.1` tables use assembler-safe names mapped back through the name
table.

### Field center updates

`WORLD::AddCenter` wraps each axis against `FIELD`'s minimum and maximum.
Its upper bound tests preserve retail's behavior for NaNs. The `ls` and
`le` initializers are source-owned writable data; earlier data fallbacks
precede function definitions to retain their order.

`SetCenter` stores `field->mx` and `field->my` through offsets formed as values
(`lui`/`ori`, load `field`, `addu`, `sw 0(reg)`) where `AddCenter` uses `$at`
addressing for the neighbouring members. MWCC emits that form for the first
access to a member beyond the 16-bit range whenever the function accesses the
same member address again later; a lone access always folds into `lui $at`.
Matched boss code shows both halves: `stageLayer = new ccLayer` followed by
`stageLayer->Init(...)`, and `ccBoss::Main`'s tests of
`bReserveForbidMenu` ahead of its clears. A stand-alone model reproduces it for
`this`-relative and pointer-relative members, for stores and loads alike, and
keeps the form when the later access is dead. Arena position (25 shifts), 24
optimizer pragmas, pointer, reference, setter, array and chained-assignment
spellings never produce it.

`SetCenter` has no second access in retail, so the original read both members
again into values that were discarded. Retail's debug records list float
`addx` and `addy` without a location, which fits dead receivers. Reading the
two members into them after both stores is exact in the compiler-only and
placeholder objects with identical debug records; so are the forms that scale
or subtract the values first, so the discarded expression cannot be recovered.
The retained receivers are marked `UNUSED: for DWARF` in the linked function.

`WORLD::SetCenter` keeps both `ofs_x` and `ofs_y` stores on one source line
and leaves the outer mesh loop unbraced around the braced inner loop. Separate
stores and an outer closing brace add rows at `+0x24` and `+0xEC`. Group the
existing integer and float declarations in their original order on the line
before the coordinate stores, and keep both unused field reads together before
the loops. These layouts and the recorded gaps reproduce the complete ten-row
table at lines 3164 through 3179. All 40 compiler-only functions and the function
attributes remain exact; raw changes are confined to debug sections.

A debug record that gives a local register 2 does not mean `$v0`. `this` has
it in leaf methods where the pointer never leaves `$a0`, and so do locals whose
value a compiler temporary carries: the record is what remains when the
variable's own node was merged into another or never coloured.

`WORLD::DrawMiniMap` divides each player coordinate by the 300-unit cell size.
`MiniMapCellIndices` converts both results to integers on one source line.
With the unit's normal optimizer settings, indexing `xpos[1]` and `ypos[1]`
directly keeps both far-edge addresses live through their wrap checks. The
compiler emits the retail local records, including the shared default stack
location for `x` and `y`.

Retail recomputes `subx * 2` and `(suby - 80) * 2` at each of six draw calls.
`MiniMapDrawCoordinate` returns a volatile-qualified reference to keep MWCC
from sharing those calculations. That qualifier is marked `FAKEMATCH` because
the original source spelling is unknown. All 1,576 instruction bytes, the
function's DWARF attributes and all 60 retail row addresses match. Seven
additional row addresses remain.

`WORLD::Init`'s two `SetFog` calls take their order from one byte. Each passes
`0.0f` between table loads, and the optimizer replaces both constants with
clones of the function's first `0.0f`, the one in `ofs_x = 0.0f`; forcing that
node's byte makes the function exact, while the calls' own nodes do nothing.
With the byte set, `0.0f` is loaded before the row index is added to the row
pointer. The node's position depends on the statements parsed ahead of it:
a `this->` on a member moves it 0x10 lower and each link of a chained
assignment 0x60 lower. `mountNum = KeyObjNum = dungeonNum = 0;` stores in
retail's order and lands the node on a set byte in both the compiler-only and
placeholder objects. The function's initializer images (`rot`, `pos`, the
aurora name table and its six strings) are emitted by the compiler in place
of their fallbacks.

`DUNGEON::MakeRealMap`'s records give `k` register 2 with the inner counter
and the first exit-bit read sharing `$t2`, after `door`, `roomsize` and the row
offset. Range splitting is not how retail got there: `k` is one node for the
counter and the read, and it is colored late because it merged with a
common-subexpression temporary. The function links with the size switched on
directly, no pragma, and the exit-bit read written twice (labeled
`FAKEMATCH`): the second read is the first one's common subexpression, `k`
takes that temporary's index, below the row offset's, and its record loses
the register as in retail. A single read, with or without the pragma or a
size accessor, leaves `k` either ahead of `door` or split from the counter.

`SetCover` uses `SmallMeshName`, a C definition of typed `NAME_TABLE` rows.
The `SmallCoverMesh_*` arrays are source-owned `char*[7]` model-name tables.

`DrawObject` and `DrawMesh` wrap a chip index into the 40-cell field through an
inferred `WrapChip` inline. Retail's debug records give `k` and `l` no register
in either function, which the open-coded wrap cannot produce. `DrawMesh` passes
the wrapped indices straight to its first lookup and assigns `k` and `l` only in
the cover loop: assigning in both loops merges each pair into one register
candidate, and the cover loop's temporaries then keep the first loop's index out
of `v1`. `lp` is declared last, as the debug records list it.

`DrawCircleOnMiniMap` sets the dot texture inside the field-map test; the
test's branch lands after those stores. Its icon position goes through
`MiniMapPos` after both raw cell values are read, which leaves `circleX` and
`circleY` without registers as in retail. `x` is doubled and then mirrored in
two statements, as `DrawLakeOnMiniMap` does: the extra definition and use raise
its spill cost above the map-table pointers, so `ypos` is spilled in its place
and `x` keeps the first saved register. The function's `posofs` initializer is
emitted by the compiler, so the later initializer fallbacks sit after it.

`DrawLakeOnMiniMap` and `DrawDungeonOnMiniMap` write the player-relative x as
`x + (int)(subx - 80) - 9`. Retail subtracts 80 and the icon offset in separate
instructions; without the cast the parser folds every spelling of the sum into
one constant. The dungeon icon repeats that expression for its second sprite
instead of holding it in `circleX`, which the debug records leave without a
register, and its table branch reads both raw cells before mapping them, as the
circle does. It also sets the alpha again for the second sprite of that branch,
and declares `circleX`, `circleY`, `pos` ahead of `x`, `y`, `i`.

`WORLD::MakeHill` keeps `x / 2 * 2 / 2` and `y / 2 * 2 / 2` from the placement
test in `s4` and `s7` through the fill loops but recomputes `x / 2 * 2` and
`y / 2 * 2` for `SetHeight` on every pass. The optimizer shares any product
computed on the same object, and only assignment-class operators (assignments,
compound assignments, increments) keep an expression out of the
common-subexpression pass. The `SetHeight` coordinates therefore go through
an inline that halves and doubles its parameter in two compound steps; the
propagation passes after that pass fold the steps back onto `x` and `y`.
The placement test goes through an inline that takes the chip coordinates and
half the size: its parameters put the coordinate on the left of both sums and
evaluate the half size first. The retry loop is a `do`/`while` on
`++cnt != 100` that jumps to the fill loops on success; a `while (1)` with a
`break` compiles the same instructions but pads the loop-exit block instead of
the inner loop body.

The stepwise inline leaves a dead copy of `x` and of `y` into its parameter.
The coalescer merges a copy into the lower-numbered node, and inline
temporaries rank below declared locals, so `x` and `y` drop behind `i` and `j`
and trade saved registers with them. `MakeHill` is compiled with
`#pragma opt_dead_assignments on`, labeled `FAKEMATCH`, which removes those
copies. Retail did not run that pass here: it keeps the dead `fractal` copy
in its debug records (location `r2`), and ours drops that record. The other
locals' records match. The pass is not a unit setting either; unit-wide it
changes 13 other functions. Still open is a hidden form whose leftover copy
is not merged with `x`: self-assignments fold early, a reference or pointer
scratch, `cnt` as the scratch and a helper that takes all four coordinates
leave 39 to 72 rows.

### Player virtual methods and literal fallbacks

The retail `ccSpcChar` and `ccPlayer` vtables contain only `CheckAction` after
their two header words. `ccFellow` adds the eight hooks from `Brains` through
`UseSkill`. Those hooks are nonvirtual on `ccSpcChar` and explicitly virtual on
`ccFellow`; declaring them virtual on the base incorrectly turns the player
note callback into an indirect call. The corrected declarations preserve the
retail class sizes and the fellow's existing virtual slots.

The player's animation-name array and literal pools contain character bytes,
including words that resemble addresses. Explicit byte symbol types keep the
extracted reference from relocating those words, and the literal strings name
their referencing function as `function_owner` with forced migration, keeping
their padding and jump tables in retail order. The compiled unit owns its
rodata; linking the extracted assembly rodata alongside it would define the
same literal symbols twice.

`ccEnemyL::initELG`'s light-colour setup uses the declared
`ccOmniLight::SetColor` inline API; passing the light object preserves the load
before its rate argument. `moveELG` uses scoped float parameters for its
movement and stopping rates. Both compiler-only and linked objects match;
`source/enemyL` has no remaining assembly fallbacks.

`ccEnemyL::dispELG` positions and draws the model on one line in its plain
cases 0 and 3. Retail starts one row at each `SetMatrix_PosRotZYX` setup,
offsets 0xa8 and 0x11c, and none at the `Draw` calls, 0xbc and 0x130. All
thirteen retail row addresses match.

`ccEnemyL::initELG` sets up the type-3 lights' colour and falloff in the
file-local `InitELGLights` inline; the name is ours. Retail covers the colour
switch and the second light loop, offsets 0x1ec through 0x284, with a single
row, and the first loop's rows at 0x160, 0x170, 0x17c and 0x1dc stay in place.
All twenty-seven retail row addresses match.

`ccPlayer::Attack` retains the trailing integer parameter present in its retail
mangled name, although DWARF omits it and the body does not read it. Its item
and skill notifications pass eight arguments in registers; retain the signed
sender and four unsigned-short message fields from the native linkage.

`ccCheckTargetRange` checks `plw.pw` and the target before assigning the player
local. It obtains both base pointers through `GetBaseParam()`. MWCC keeps the
player in `$s3` and the two bases in `$s1` and `$s2`, while all three locals
have retail's unallocated debug location. Both camera paths assign `rd` inside
the distance comparison. All 1,008 code bytes and all 55 retail row addresses
match. The compiler emits four extra row addresses. Three private symbols in
`gamectrl.cpp` receive new compiler numbers. Their addresses and sizes match
retail, which assigns different numbers to all three.

`ccAISystem::SendMessage` loads the sender ID before checking the delivery
time. Its five-entry lookup keeps that ID in `a2`, and `i` occupies `s0`
in the broadcast loops. The lookup writes the matching slot to `i`, an
inferred output parameter. This reproduces all 956 code bytes, all 34 retail
line addresses and the complete function debug record. Seven extra line
addresses remain.

The player's static `Influence` callback performs HP/SP arithmetic through signed
short locals, including narrowing before clamping. Its zero-HP branch also tests
`base->exp >= 1000` before choosing the hit reaction or death state. Preserve
that field access rather than substituting a health or level test. The main
update uses `cnt-- < 0` for the death delay and invokes `effOpenBox` twice when
that delay expires.

`ControlMove` retains double `fabs` calls: the steering dead-zone comparison
promotes `0.4f` to the double bits `0x3fd99999a0000000`, and the speed ratio uses
double division before narrowing to float. Its turning and free-control paths
update both `pos` and `movePos`; the main update subsequently applies `movePos`.
The gate-hacking sequence retains the exact `0.029296875f` speed snap threshold
and `1.25f` camera-offset interpolation gain.

The player animation names form a flat read-only `char[26][21]` table, including
zero-filled row tails. Its C initializer preserves all 546 bytes. The player's
alternate-colour setup uses `ccClump::ChangeClut(ccClutChunk*, ccClutChunk*)`;
this is a separate native overload from the material-based replacement API.

`AnimCtrl` retains the retail movement-start sequence: when stopped movement
resumes under restraint, it calls `SetActNum(5)` and then unconditionally
`SetActNum(6)`. The latter call is not an `else` branch. Transfer-out opacity
starts falling at frame 22, reaches zero at frame 41, and completes at frame
141. Transfer-in timing differs for warp and ordinary entry, and ghost opacity
is capped at one half. Animation playback speed converts through an unsigned
integer before the halfword store.

### Sound command and voice selection

`sndlib` links sequence playback, MIDI messages, spatial attenuation, loop slots,
stream transitions, voice requests, and their data and BSS from source.
The compiler emits both `ccSndBgmCtrl` and `ccSndEvRequest` from their C++ bodies.

`ccSndBgmCtrl` sets `sqReadyFlag` once after its outer `switch`; the jump table sends
cases 6 and 7 straight there, and case 4 returns without it when the scene cannot be
replaced. Its town-type, play-type and `dtBgm` tests are compare
chains, so their cases are listed in the reverse of retail's test order. Case 2's
town-switch constants 3, 1 and 2 each interfere with the inlined `ccPortVolSet`
volume webs, which are live from entry; with 25 or more neighbours they are deferred
and colored first. Both crisis tests read the flag through the inferred `GetCrisis`
accessor; its result temporaries leave the constants under the limit, giving
retail's registers.

`ccSeSetParamInu` auto-inlines `ccSeSetParamPC` and returns after the footstep
path. `SeStepNote` is an inferred inline helper; its name is ours. Factoring
note selection preserves the standalone PC function and permits auto-inlining
without forcing compiler flags. `inuSeData` remains owned by GCMN; main's
disassembly-only overlay declarations retain its retail name, along with
the sound-effect, BGM and character-voice tables used by this unit.

Event voice tables use the volume's event-number origin, such as
`evVoiceDataVol2M[evNum - 100]`. Retail address folding can make the disassembly
label the adjusted table base as an unrelated nearby object. Recover the
actual table and index from DWARF ownership and the linked address, rather than
carrying those misleading names into C++. Main's relocation overrides retain
the table symbols and negative addends at all 22 affected address sites.
Negative voice-group requests use
the named per-character voice arrays in GCMN.

With the overlay reference names and folded addends restored, all 55 sound
functions compare exactly against their compiler-only objects. `ccBgmPlay`
and `ccBgmStop` also reproduce their complete relative line tables.

`voicetbl` owns 40 `VOICE_DATA` arrays in retail declaration order, using the
shared type from `seWavTbl.h`. Their 1,108 records contain signed integer byte
offsets and sizes, including the recorded `-1` sentinels; their 8,864 bytes of
payload and compiler alignment reproduce the complete data range. Splat had
mistaken 75 integer words for pointers, including the two formerly imported
private literals. Native and linked data have no relocations. Configuration
collects assembly references only from selected link objects, so extraction-only
files cannot force data exports. `enemyH`'s `ehx1WpInfo` consequently retains
its recorded static linkage instead of exporting it for a false voice offset.

The stream sound dispatcher reads `STREAMDATA::size` at offset 8 for its two
control bits, despite the separate `flag` member at offset 14. Water ambience
also preserves the reference-position initialization that writes z first as
zero and then as one. Both accesses are present in the retail instructions.
Spatial pan results pack the MIDI pan value into the high halfword and the
camera-relative angle into the low halfword; rear-facing sounds additionally
send the retail filter message.

`ccSound::strSeInit` copies `strSndTbl[code]` into `strsndtbl` as a whole
`ccSndStrTbl`. The compiler preserves the two pointer load/store sequences
and reproduces all seven retail row addresses, including the loop reset.
Relative source-line spacing remains different; only line-table sections change.

`ccWordsPlay` keeps its scene and code rejection returns with their guards,
and assigns `bp` inside the character-type condition. Its twelve retail row
addresses match, preserving the separate type-rejection return and voice-count
clamp. Relative source-line spacing differs. Type and definition order
subsequences each lose one entry, as do exact definition and variable-owned
type positions; definitions and reference graphs remain equivalent.

`ccSeOnNote` keeps each note-clamp assignment with its guard. All seven retail
row addresses match, preserving signed-byte handling, packed MIDI messages and
the conditional second send. Relative source-line spacing remains different.

The six-argument `ccGetCameraTransparency` assigns the near, far and fallback
results to `trans` and shares the final return. The far-distance branch joins
the preceding `else if` boundary. All thirty retail row addresses match,
preserving zero-transparency early returns, interpolation and near-state
updates. Relative source-line spacing remains different; only line-table
sections change.

`waterUVModifi2` keeps its failed-bounds return with the guard. Every retail
row address matches, preserving the UV loop, screen projection and scratchpad
allocation and restoration. Relative source-line spacing remains different;
only line-table sections change.

`ccAddPlayTime` keeps its saved-play-time saturation assignment with the
guard. All ten retail row addresses match, preserving the four game-timer
updates, frame-rate reads and saved counter limit. Relative source-line
spacing remains different; only line-table sections change.

`calcPan` keeps its missing-camera return with the signed pointer guard.
All eighteen retail row addresses match, preserving camera vectors, angle
conversions and packed panning output. Relative source-line spacing remains
different.

`bgmChurch` keeps its distance-fade clamp assignment with the guard. All
thirty-six retail row addresses match, preserving sequence transitions,
distance scaling and sound helper expansions. Relative source-line spacing
remains different; only line-table sections change.

`ccSqPlay` likewise keeps its active-sequence rejection with its guard,
matching all eleven retail row addresses without changing its nested playback
path or inline expansion. Relative source-line spacing remains different.

`ccSqPlayVol` keeps its active-sequence rejection and both volume-clamp
assignments with their guards. All thirteen retail row addresses match,
preserving the unsigned parameter, local ports and playback commands.
Relative source-line spacing remains different.

The two voice-filename pools are referenced by static pointer tables in data,
so function fallback migration alone does not retain them. Explicit rodata
fallbacks preserve their positions between the event-request jump table and
skill-voice literals, and between the WAV literals and voice-group jump table.
Their symbol types are bytes, preventing ASCII words from becoming pointer
relocations during fallback transplantation.

### Boss02 master, slaves, and effect callbacks

`boss02` restores the master and slave class layouts at sizes `0x295C0` and
`0x29410`. The master owns a three-element slave array. Its thread lifecycle
follows the reconstructed boss siblings; slave cleanup additionally owns the
mirror and optional effect animation/clump. Fixed-array assignment in
`GetPosRot` reproduces the native float loads and stores, unlike `memcpy` or
interleaved element assignments.

`Affect` shares the base boss's inferred HP/affect accessors and PP setter.
Its fly-font calls omit the unit-scale defaults, as in player and fellow code.

`CheckRange` keeps its out-of-bounds flag assignment with the guard. All ten
retail row addresses match, preserving double-precision absolute values and
range additions, float comparisons and the byte result. Relative source-line
spacing remains different; only line-table sections change.

`ActionEnd` keeps its guarded updates with their conditions and pairs the
completion flag with the action-start reset on one source line. `Checkstate`
keeps its distance-based pattern adjustment with the guard. Both reproduce
all 10 retail row addresses while preserving field types, store order and
the existing `ResetData` call. Relative source-line spacing remains different.

The master constructor uses `PAT_NUM` as the pattern-table bound. Its
character-copy/parameter accessors and blur setters are inferred. The
constructors share the source-owned, file-local `boss02CcsName` string.

The slave constructor retains the retail `n`, `CMPSTR`, and `setP` locals.
`setP`'s native DWARF location is `$s0`; retail reports `$v0`.

`ccBoss02::MagicDamage(float*, int)` is a static member callback. It receives
no implicit object argument and uses the static `THIS` pointer. The two
explicit arguments agree with the missile factory callback ABI, although the
DWARF function description omits the unused vector parameter.

`ccBoss02::Action` follows retail's records and code. Retail lists
`pn, i, i, Z, tempPos, slv, dirCou, check`, the reverse of declaration order,
so the declarations run `check, dirCou, slv, tempPos, Z`, the two loop
counters, and `pn` inside the drain branch. Three tests of `actProccess` are
single-case `switch` statements (retail branches to the body and jumps over
it). The first slave is taken into `slv` before `EnemyAttackStream`. The zoom
setup clears `ZoomVec` and `tempPos`, not `ZoomView`. The drain menu, the
slave's target copy and its end flag go through inlines: retail loads `ccMenu`
once for five stores, loads the copy's source before forming the destination
address, and tests the end flag twice without masking it again, which is how
an inline's parameter and `int` return behave. Two exits are `break` rather
than `return` (retail branches straight to the epilogue), and the jump table
sends 0, 8 and 12 to the end instead of `default`, so those cases exist and
are empty.

`Z` is recorded although unallocated: it holds the direction passed to
`sceVu0RotMatrixZ`. `dirCou` is `v0`, a handover from an inline (`RandDir()`).
Retail keeps `this` in `$s2` and the first slave loop's counter in `$s3`. With
the camera store written directly the two are reversed: the counter starts
with degree 25 against the limit of 25 (its neighbors are `this`, `slv`,
`check`, the scratch registers and four plain temporaries of the loop body,
which index above it), so it is skipped in the first simplify scan, pushed
after `this` in the next and colored before it. Writing the store as a setter
inline, `SetSlaveCamera(slv, bossCam)`, makes the loaded pointer an inline
temporary with a lower index; it is pushed first, the counter's degree is 24
when the scan reaches it, and it is colored last (`$s3`).

Retail loads the constants of the first two `SpdDown(0.0f, 5.0f)` calls in source
order and those of the other four reversed; the lists state that.

The normal and epitaph pattern arrays drive separate action modes. Range
checks retain double `fabs`, while burst-ring rotations retain double additions
of float-derived pi constants. The main movement routine follows `ccBoss::Move`
but restores `Hipos` after collision handling rather than clearing the collision
offset's vertical component.

The skill camera sequence initializes only the height of its temporary view
vector before adding the boss position; the other components are left as in
retail. The magic-square camera's frame-50 vector clear targets `ZoomVec`.
The animation-name and pattern tables retain their native order, alignment,
and static versus external scope. Their C++ definitions and the master
constructor own their string data. The burst routine's local integer
initializer is source-owned in `.data`. Character bytes use byte-symbol
metadata to prevent pointer relocation.

The unit links all 54 functions as compiler-exact source, with no function
fallback left. Retail debug information retains `EnemyAttack`'s unused byte
flag.

`Pattern10` passes the random warp angle straight to the rotation call.
Assigning it to `Zrot` first merges that local with the return register, so
the zero it holds in the first state leaves `f2` and the debug record loses its
register.

### Skill dispatch, conditions, and effect systems

`skill` restores all 54 C++ bodies and the native `ccSkill` layout (`0xB0`),
including its signed type/end bitfields and separate hold/success flags. The
unit links all of them as compiler-exact source.

The character-target and position-target overloads use the same native
scratchpad traversal: allocate a local `S`, compare planar distance minus target
width, and restore `spadAdrs` on every exit. Damage routines preserve critical
state across the primary target and neighboring targets, including the shared
hit-rate override and the half-damage flag. Condition application uses the
native enemy, boss, and party parameter layouts rather than offset aliases.

`ccSkill::UpheavalSystem` derives the four stage times from `START` and
computes the end time as `TS * 3 + 30`. The native object keeps `TE` on the
stack. Each stage advances by `TS`, and its pillar index divides elapsed
frames by two. `UpheavalGeneratorIndex` writes the particle-generator index
to `s1` through a reference, which preserves the register shared with `gp`.

The damage check runs 14 frames after the first or second stage. Both `sc`
and `dmg` have register 2 in the retail records. Saving the status from
`effMagicAttackSign` in `sc` reproduces its record. A file-local `ccSkillDamage2`
overload forwards its six inputs and writes the return value to `dmg`. The output
parameter is provisional. A direct assignment changes the four registers
that carry arguments across `ccGetSkillParam`. All 2,112 bytes, relocations
and function debug attributes now match retail.

Falling effects index `FallSystemLevelTbl` and `fsDelay` by `level - 1`. The
extracted instructions name the preceding symbols plus six bytes; the C++
indices preserve those addresses while retaining relocatable table references.
The tables remain assembly-owned. The C++ object owns the local-array
initializers of `TornadoSystem`, `ConvergenceSystem` and `UpheavalSystem`.
Explicit byte types and function ownership retain the thread/request strings
and their native rodata padding.

The upheaval routine's final lifetime checks are a sequence of level tests.
m2c structures them as a switch containing only level 1, which would lose the
level-2 and higher-level completion paths. The draft follows the native branch
destinations directly. Vector clears also distinguish stores of VU `vf0`
(`0,0,0,1`) from a zero quadword; treating either as one scalar store loses the
remaining components.

### Particle controller data

`particleCcsAnmTbl` is a read-only `P_CCS[245]` table with 215 unique string
literals. C++ owns the table and its strings; remaining assembly references
bind to those literals. All 490 table pointers retain relocations.

`ccParticleCtrl::DelGenerator` stays out of line because retail `Main` calls
it. The initializer retains separate CCS and chunk lookups and the original
particle-pool limits.

The impact effects use the full retail `ccEffect` layout, including its bitfields
and `FreeTemp` union. Vector clearing uses `sq $zero`; an ordinary 128-bit C++
store causes MWCC to retain extra addresses across calls. The inferred `PosOf`
accessor preserves argument evaluation before the synchronization setter.

### CCS chunk and animation decoding

`system/libccs.cpp` links all 62 functions as source, without assembly fallbacks.
`system/anmctrl.cpp`'s `ccAnmCtrlRot_SetCtrl` quantizes each angle through a
`volatile` stack short (`FAKEMATCH`). Retail stores and reloads the short at `sp`,
but no plain, aggregate, parameter, or pragma form of it at `-O4,p` stays in memory,
and snow's pointer idiom adds an address register. `CompleteChunkAdrs`
resolves the model's encoded material and bone index words into pointers.
`ccModelChunk` has a `0x60`-byte header followed by `mmat[0]`, matching retail
and the decoder TU's layout.

`ccAnmCtrlColor_SetCtrl`, `ccAnmCtrlFloat_SetCtrl` and `ccAnmCtrlFVec3_SetCtrl`
size their linear-key tables from `inputHeader.keyNum + tf + 1`, as
`ccAnmCtrlRot_SetCtrl` does, and set `outputHeader.keyNum` after taking the first
key pointer. CSE then keeps the key-count sum on the allocation's row: retail's row
at the sum (+0xa4, +0xa0 and +0xf0) runs through the `ccMalloc` call, with no row at
the size computation (+0xa8, +0xa4 and +0xf4). All 36, 40 and 57 retail row
addresses match.

`ConvALCNum_Obj` uses an inferred `GetObjectALCNum` inline. It encodes raw local
numbers as `lcnum * 4 + 1` before lookup; the modified-parameter temporary
preserves retail's register allocation. Retail records only the converter's
parameters; its source locals are inferred.

`system/libccs2.cpp` reconstructs all 77 native bodies, and all of them are
compiler-exact without assembly fallbacks. It sets `#pragma optimization_level 4`
after its includes, as the matched `libccs` and `libcc3d` siblings do: the project's
flags apply to what the headers define ahead of it, so in-class functions of shared
classes (`ccCam`'s and the lights' destructors) are unscheduled among libcc3d's
scheduled code. Their chunk layouts,
`ccCoord::SetTransparency`, model hit helpers, and animation-controller
interfaces restore the shared structure. Stream data and small BSS remain
assembly-owned; the C object owns its rodata and, in `.bss`, `SetAnm`'s static
model table.

`Decode_Texture` owns its four-entry fallback VRAM-position table. `TextureDataOf`
is an inferred inline getter; its name is ours. Width and height are computed
before the mip loop, and `dataSize` is reused for transfer sizes and input words.

`ccAnm::SetAnmCtrlWork`'s direct and spot light cases need their intensity
call's `1.0f` flagged (and the distant light's clear), as their lists state.
Without that, the flag and constant temporaries swap `$v0` and `$v1`.

The control-work list is freed through an inferred inline, `FreeCtrlWork`.
Retail records one `now`/`next` pair in the `ccAnm` destructor (the clump
list's) and none in `SetAnm`, so the second loop's locals belong to an inline
in both. The destructor is unchanged by it. In `SetAnm`, both material
loops count with `j`, which retail records in a register: the first loop is
`j`'s own range, and the second is a later range that MWCC colors like a
temporary. The substitution counter in the `0x200` case is a separate local
that strength reduction removes completely, so it gets no DWARF record; its
name, `matNo`, is ours. MWCC drops fully eliminated locals from DWARF, so a
counter missing from the records can still be real source.

`ccAnmOption` has the native local/global values and byte-sized enum ABI.
Controller reset/evaluation retain the member receiver even though their DWARF
function records omit it. DWARF also omits unused parameters in `ccSetHitData`,
the material-mesh decoders, and animation binding; the mangled signatures and
argument registers establish those parameters. Decode tail calls need their
delay-slot receiver loads restored before interpreting m2c output.

The bodies cover versioned chunks, forward/reverse frame scanning, sparse seeks,
PCM uploads, collision polygons, shared materials, and bone/parent binding.
The skinned-model decoder constructs VIF/GIF packets in batches constrained by
VU memory. Its VU1 entry points (`mc03b_DrawModel0` to `mc03m_DrawModel1`) are VU
addresses from `ccInitDL.dsm`, as libcc3d's are; they are not main-memory pointers.
The match depends on grouping each packet-size sum as retail evaluates it.

EnemyD's `moveED`, `moveEDD` and `exclusive` differ from plain source only in float
argument order, which their lists state.

### Shared character parameters and damage

`source/common.cpp` reconstructs all 59 native bodies and links each as
compiler-exact source. Parameter layouts agree with the matched enemy, boss,
player, skill, and party callers. The native experience table and
saved-condition BSS remain assembly-owned. The object retains its seven switch
jump tables in retail order.

`ccExpDistributor` keeps separate locals for active and saved party members.
Its erosion update, party-member/mask accessors, and experience adder are
inferred inline APIs; their names are ours. Experience arithmetic stays in
`int` until the signed-short store. All ten retail parameter/local debug
records agree.

Stat additions and multiplications narrow through their signed-short destination
before clamping. Whole parameter-element assignments preserve the separate
battle-ability, attribute, and tolerance copies. Saved conditions use a table-base
pointer with the character ID as an index, rather than a precomputed element
pointer; the native debug records and address formation support that distinction.

`CalcBattleDamage` retains separate physical and magical paths, exceptional-defense
checks, elemental recovery, protection break timers, and physical-hit effects.
Base, total, and protection damage accumulate in their destination one step at a
time, and the hit-effect block reads the attacker's conditions through
`ConditionOf`. Retail debug records put `con` in `$v0`, which matches an
accessor result that copy propagation removes.
Physical boss protection damage clamps before the floating-point multiplier;
the other protection paths clamp afterward. The invincibility path tests the
target's flag but compares the attacker's chance, as retail does.

Condition effects keep an existing effect while its condition remains active;
otherwise the first eligible condition supplies its replacement. Item lookup
uses categories 10 through 15 from the high halfword. m2c loses the item-table
assignments when the switch's uninitialized default reaches its join, so those
assignments are restored from the native branches. The AI remote-command call
retains its native member symbol pending a shared AI interface declaration.

### SPC spawning

`ccSPC::Reboot` and `inviteSpc` retain the low 16 bits of the character ID
across spawning and AI allocation. `ccAIEntry` and `ccAI` occupy `0xFC` and
`0x260` bytes. `ccSpcGetCharPtr` returns `ccChar*`; SPC callers downcast it.

`LoadRegistry`, `RegistryIDOf`, `LoadSpcEquipment`, and `ccAI::SetLevelOld`
are inferred inline APIs; their names are ours. The scoped `auto_inline off`
on `SetParty` preserves its out-of-line call while its explicit helpers still
inline. Both spawning functions reproduce all ten retail parameter/local records.

`pgrider` links every function as compiler-exact source. `ccPuccigusoStart`
matches without the unused struct that influenced floating-point scheduling.
Its ride guard tests `!pgR`; the `pgR == 0` spelling moves the fade call's 512.0
load into the `mtc1` hazard slot. `DrawPG` tests `affectColorRate` without
`!= 0`; the explicit comparison reorders the first camera-distance call's
constant arguments.

### Saved games, inventory, and town trades

The save-system constructor and `LoadInfoPrevReq` separate `InitInfo` from
the request-state stores. `InitInfo` groups the current and previous records,
and `SetSpcBaseMsg` leaves a gap before the loop's first store. All four
functions reproduce their complete relative line tables.

`fetbl` owns the fountain equipment ordering data: ten recorded signed-short
arrays containing 610 IDs, followed by the ten-entry category lookup. Each
array is a permutation of its ID range; `feTbl3` retains its longer
79-entry range. The lookup uses symbolic pointers to the six weapon lists,
then the head, body, arm and leg lists. This preserves ten real relocations
and removes 57 false pointer detections from packed pairs of short IDs.
Native data, linked symbol bounds and the complete data range agree with retail.

`trapitemlist` owns 65 private arrays of 130 packed item codes each, retaining
retail names, declaration order and static linkage. The public `areaItemList`
and `DangerItemBoxList` lookups each select six field attributes per server;
`SukaItemBoxList` selects one list per server. Their 65 pointers remain symbolic
relocations to the private arrays. Native payload, all 68 linked symbol bounds
and bindings, and the complete aligned data range agree with retail.
The companion `itemlist` has the same arrangement. In each file, comparing
array definitions puts 62 of the 68 types at their retail indices. Identifying
the arrays by their owning variables gives 50 in relative order and none at
its original index. The 65 individual item rows appear in the same circular
order with a displacement of 17 rows. A directory type also crosses a row
type, so rotating the complete list cannot reproduce retail.
Three effect-generator words formerly read as references into
`DangerItemBoxList23`: they are the adjacent short `pLife`/`pTex` fields in
`BurstSmokeGenerator`, `MagicSquareGenerator` and `g_energyOutGenerator`.
Their `MIPS_NONE` annotations preserve these numeric fields without exporting
the unrelated private item array.

Thirteen further data-only units define their tables in C++: `setbl`, `itemlist`,
`navitbl`, `enelist`, `efftblB`, `shoplist`, `charitem` and `LvUpPar` in GCMN, and
`ptcltbl`, `sndtbl`, `evWav1`, `evWav2` and `tradelst` in main. Each keeps the retail DWARF's declaration order,
names, linkage and types, with the record classes defined in the unit. Pointers are
symbolic: a pointer into a two-dimensional table names its element (`sqVoltypeA[0]`).
Bitfields pack from the low bit within storage units of their declared type, as in
`particle.h`. Members whose offsets show 16-byte alignment, such as particle
force fields' `force` and landmarks' `pos`, are `sceVu0FVECTOR`; the dump records them
as `float[4]`. `navitbl`'s eight-byte `mainLine26` and the voice tables' small pointers
live in main's small data, which main's layout places from the compiled objects.
Every declaration links at its DWARF address, and all five image hashes pass.

The 52 compiler inputs with an empty `.text` include 51 with initialized
data and one that provides the four-byte COMMON symbol `errno`. The native
maps place each input section in its actual image. Within that section, the
compiler fragments' sizes and alignments locate the individual payloads.
Their scalar bytes and 25,800 relocated pointer words reproduce 1,485,713
bytes in the five retail images. Inter-fragment alignment accounts for
another 105,811 bytes. The payload count also excludes discarded fragments,
COMMON storage and seven executable initializer bodies.

The ten equipment tables contain 1,987 relocated pointer fields. Each points
to the beginning of its target symbol. Splitting `equipmentHeadTbl` into
words preserves both pointers in each of its 69 records. Six packed
level-and-skill pairs have the same numeric values as symbol addresses. Both
the retail and compiler relocation tables skip those six words. These
declarations reproduce the 54,256-byte writable
equipment section in objdiff.

`evtbl` (main) and `BossSkilltbl` (GCMN) also own their string literals, whose pool
order follows the tables' first uses; MWCC shares the two strings `evtbl` repeats.
Six boss-skill strings carry trailing NULs that keep their retail spans, as other
retail strings do (see the asset notes on text); without them later literals start
16 bytes early.

Code units define their remaining initialized tables in C++ as well: `sndlib`'s voice
tables and bank paths (its last `INCLUDE_RODATA` fallbacks), `libccs2`'s
`clut256Tbl`, GCMN's `entctrl`, `enesub` and `common` data, and the small data of
`gamectrl`, `menu`, `msgtbl`, `skill`, `personal`, `area04` and `area06`, along with
the empty `evWav3` and `evWav4` voice sets. `enesub`'s `unsigned long` tables are
64-bit GIF tags and A+D register writes; one tag's `0x8000` word is the EOP bit, not
`_stack_size`. DWARF places `townChatAct` in `menu.cpp`, so `skill`'s small data starts
at `0x378260`. `player`'s `tsp` and `DamActuTbl` stay in assembly: retail rounds the
6-byte, 8-aligned `DamActuTbl` section to 8, so `spc`'s 2-aligned `spcOpnCnt` starts at
`0x3782C0`, while GNU ld places it 2 bytes early.

`dungeon` and `world` define their tables and string literals in C++: `dungeon`'s 383
room-object, room, and gimmick tables and 812 literals, and `world`'s 105 field tables,
1,378 literals, and the `BaseMesh_*` and `mapmsg` pointers in main's small data. Each
table sits where its fallback did, with its strings written in place, and MWCC emits
the pool in retail order from first use. `BaseMesh_X` precedes `SmallCoverMesh_X`, as
the DWARF lists it: its literal opens that field type's mesh names. A literal keeps
trailing NULs only where the next object's retail address needs them (MWCC aligns
literals of 16 bytes or more to 16, shorter ones to 8). `effect2`'s 58 literal
fallbacks were left from before its functions compiled and are gone.

Uninitialised data follows definition order: MWCC gives each object its own `.bss` or
`.sbss` section (naturally aligned, 8-byte objects to 8, arrays of 16 bytes or more to 16)
and the linker keeps them in order. Retail gives 1- and 2-byte objects 4-byte slots; the
adapter gives small data and small bss that minimum alignment. Units define their `.bss`/`.sbss`
variables in DWARF address order where their `extern`s were, static class members
(`ccBoss02::THIS`) before the class's first member function; this covers `particle`'s
pools and 27 other units' pieces. `sndSYS` defines its small and large uninitialised data
in one DWARF-ordered list. Buffers that cross the SIF are 64-byte aligned in retail:
`sndlib`'s `vBank` sits 40 bytes past `sdmng`'s `spcNameList`, and `sndSYS`'s 8-byte
`sndAddr` sits 8 bytes past `sifRpcFalse`, so both take `__attribute__((aligned(64)))`
like `sndSYS`'s other SIF buffers.
Splat's `dtmenu` `.sbss` piece spans two units in link order: `dtmenu` defines `dtMenu`,
and `sdmng` defines `saveSys` and `saveData`. `sdmng`'s `.bss` holds its two static name lists.
`crt0.s` defines `_args` in a 128-aligned `.bss`, which places it 92 bytes after
`__bss_start`, the end of `toppage`'s small data. `iostream`'s `.sbss` holds only the guard
`__init__id__Q23std8ctype<w>`: retail has no storage for `ctype<wchar_t>::id`, which MWCC
emits beside its guard. Where a layout keeps a unit's extracted `.sbss` beside the compiled
one, the adapter discards the global definitions that copy does not name.

MWCC emits a class's vtable where its key function, the first virtual that is not defined
inline, is defined, and the linked `.vtables` of a unit run in reverse order of emission.
Declaring `ccLightBallElement::Draw` inline at its first declaration gives the
vtable its retail global binding. The out-of-class inline definition supplies
the weak draw method at its original address. This declaration changes only
the vtable's ELF symbol binding byte in the complete native link.
The first declaration of `ccBoss08Seed::OnExit` is also inline. With that
declaration the compiler gives the seed vtable its original global binding
and emits the out-of-line method with its original multiple-definition binding.
Within a derived vtable, MWCC emits the relocations for the class's overrides
in reverse declaration order. The inherited slots keep their ABI offsets. This
recovers the declaration order of overrides in 86 area, boss and effect classes.
A class with no key function gets a weak vtable where generated code first uses it, and its
inline virtuals and implicit destructors follow the unit's text, last referenced first.
Retail's DWARF lists each unit's vtables in emission order, stripped ones included, and has
no record for an implicit destructor. These rules place the remaining vtables:
- `strdemo`: the three `0580` part classes define their destructors inline, so `Ctrl` is the key.
- `EVENTAREA` and `ROOTTOWN` define every virtual inline, as the DWARF's `eventarea.h` and
  `roottown.h` units record. `area` and `town01` then emit the vtables and the other
  virtuals in retail order, and `world_man` keeps the two `Draw` copies. Retail has those
  after `WORLD_MAN::GO`, where `WORLD_MAN::Draw` is defined: it calls both, `ccThFieldDisp`
  inlines it, and the link drops its copy.
- `effect2`: `ccEffectElement::Main` and `ccDrawElement::Draw` are pure (retail's slots are
  null). `ccDrawElement` has an implicit destructor and declares `Main` inline, with the
  body in its original source position. This emits the base and derived vtables in
  retail order and accounts for the absence of a destructor debug unit.
  `ccMoveElement::Main`, `ccLightBallElement::Draw` and `ccEnergyGrowElement::Main` are
  `inline` definitions in `effect2.cpp`, the file retail's records name for them.
  `ccMoveElement` declares `Main` inline before its destructor. On Metrowerks,
  the out-of-class destructor definition is also inline. The destructor and
  its vtable acquire their retail bindings at the original addresses, as do
  all 63 relocation targets that name them. GCC keeps its exported out-of-line
  destructor. The native compiler places two fewer complete type definitions
  in relative order in this file and one more variable-referenced type at its
  exact retail index.
- `entctrl`: `ccEntryObj::main` is inline and follows `deleteEnemy`, so the first function
  that calls it stood there: `ccEntryCtrl::routineEnemy`, which `ccThEntryCtrl` inlines.
- `gimmick`: `ccGimmick` declares its destructor; `gimmick.cpp` defines it and the link
  drops it. A derived constructor makes the compiler write a copy of an implicit or
  in-class base destructor, which refers to the base vtable, and retail's records of the
  eleven gimmick units have no entry for `__vt__9ccGimmick`.
- `bosseff`: `ccBossEffDrain`, `ccBossEffSpikeRain` and `ccBossEffEruption` have implicit destructors, which
  the compiler writes at the end of the unit, so `Draw` is the key function of the first two and their vtables
  sit with their classes. `ccBossEffEruption::Draw` is inline: that class has no key function, and its vtable
  is emitted where it is first used, by its constructor, which retail compiled ahead of `ccEffSamonRing` and
  the link dropped.
- `libcc3d`: its seven vtables follow the order of `CheckRange` and `Modify` in libcc3d's
  text and link from C++. The six destructors after shadow's text, the end of the unit,
  have no DWARF record.
- The library vtables carry type-record pointers: `mw` and `msl` compile with `-RTTI on`.
  `std::exception`'s is the runtime's (`MWRTTI.cpp`), `length_error`'s and
  `logic_error`'s are iostream's; all three are shared copies of classes without a key
  function.

The out-of-line copy of an inline function follows the first function whose code needs
it: a call left as a call (a virtual one included), a `new` of a class whose members have
destructors, or a local object. A global object's registration alone leaves its
destructor to the end of the unit. A copy standing where no linked function needs it
therefore marks a function the link dropped. `ccList2`'s destructor follows
`ccUprollStr::Ctrl` because `ccDamUprStr`'s constructor is defined there: `AddStr` inlines
it and the link drops its copy. Pending copies come out after the next function with C++
linkage, last needed first; an `extern "C"` function does not release them.

The texture and palette `AddBltGrp` methods both call `ccBltGrpChunk::SearchChunk`
before its definition in `libcc3d.cpp`. Declaring the definition inline for
Metrowerks keeps both calls and the 172-byte body and reproduces the retail
binding on the function and its two call relocations. The GNU build keeps its
out-of-line definition.

With `-inline deferred` (the Metrowerks libraries) a unit's functions are generated after
the whole unit is parsed, last-defined-first; assembly functions are not deferred and come
first. A copy then follows the function that needs it whatever its linkage. The type
records of classes with a key function are created before any code, and the vtables, type
records and inline virtuals of the other classes after all of it; without deferral every
type record is created at the end of the unit.

Retail's records name the unit that compiled each function. `uprollstr.cpp` was compiled
as part of `gamectrl.cpp` and `shadow.cpp` as part of `libcc3d.cpp`; each host includes
the other file at its end.

Main's initializer table links the nine units' `.ctor` pointers. The LCF aligns the start
of small data, and so `_gp`, to 16 bytes after the last vtable.

No unit keeps a literal fallback. MWCC numbers and places a literal when it generates
code that uses it, in a function the link then drops as well; an inline function that is
never called creates none. Where retail has a literal ahead of every linked use, a
dropped function used it first, and a labelled `static` stand-in holds its place:
- `bosseff`: `"particle"` and `"EFF_x011"` (`@1514`, `@1515`) precede
  `ccEffSamonRing::SetModel`'s literals, `"OBJ_ex31les0"` (`@3866`) sits near
  `ccBossEffStarDustFlash`, and `"EFF_x000"` ahead of `ccBossEffBrightMagicSquare`.
  Retail's records keep classes whose functions are gone (`ccBossEffThunder`,
  `ccBossEffNeedleShot`), which names two of the three users.
- `strdemo`: `""` (`@2153`) is created ahead of `Func_str8000`, whose code never uses it;
  `StreamDemoFuncTbl` and the scripts' fog lists reuse it.
- `MWRTTI.cpp` supplies the runtime's `std::exception` type record and name.

`source/sdmng.cpp` links all 78 native functions; `NextProccess` keeps its
zero-selection branch pair with a labeled `FAKEMATCH` dead store. The
memory-card manager and save-menu callers agree on the slot information,
request states, and save-data layouts.

The object owns its rodata, including 53 message-string fallbacks, and the
local-array initializers for `AddFriendship` and `AddLvErosion`. The request
thread name and reconstructed switches retain their native ordering. Message
pointers, message-table initialization, inventory-category tables, and name-buffer
BSS remain assembly-owned.

`MainProccess` copies loaded data through typed `ccSaveData` assignments; their
field and array expansion accounts for most of its native instruction count.
Checksums sum unsigned bytes into an unsigned short. The current-volume and
previous-volume paths retain separate slot information and error handling.

`MainProccess` tests each request-state condition with its own early return,
as the zero-state guard does: retail has one row per test (+0x44, +0x50, +0x60
and +0x6c before the port check, +0xc8 through +0x100 after it), each branching
straight to the exit. The error-filter conditions nest in three `if`s, with one
row each at +0x108, +0x120 and +0x158. The `ReadSys` and `DataRead` results are
assigned in their `== 5` tests (rows at +0x3b0, +0x5d4, +0x840 and +0x1450, none
at +0x3d4, +0x5f4, +0x868 or +0x1474). Each `gameCntStop` update is a one-line
guard (no rows at +0x800, +0x13cc, +0x13ec, +0x1fdc, +0x20ec or +0x2264). The
checksum loops read each byte into `im` before adding it: retail has rows at the
load (+0x8ac, +0x14bc, +0x2130) and at the add (+0x8b4, +0x14c4, +0x2138), and
`im` keeps its retail `r2` record. The stored checksum is read into `sum1` and
tested on one line (rows at +0x8d0 and +0x14e0, none at +0x8d4 or +0x14e4). The
save path's `DataWrite` takes `saveData` through `sd`, assigned in its own
`else` block: retail has a row at the `saveData` load (+0x2214) and another at
the call (+0x2218). All 264 retail row addresses match.

Inventory additions copy and clear the existing list, merge the requested item,
then restore items by category and increasing ID. `ccAddSkill` reuses its `n` and
`ix` locals while sorting rather than introducing separate minimum temporaries.
Equipment changes retain skills supplied by another equipped item and update
full-set bonuses. Town replenishment sells eligible low-price items before
restoring the default consumables.

Two retail behaviors are retained: `InitTradeItem` checks the first trade-list
entry for all three switches, and `Init` clears 32 entries through the
five-entry `protectArea` declaration, overwriting the start of the adjacent
fountain records.

### Boss effect integration

`source/bosseff.cpp` links all 214 native bodies from C.

The manager's `IsEnabledEffect` null return and both `IsValidAdrs` early
returns share their guard lines. The enabled-result return remains separate.
Both helpers reproduce all 15 retail row addresses and relative source lines,
while retaining the inferred `BossEffectTable` accessor.
The type graphs remain equivalent. This layout loses six entries from the
type-entry order subsequence and four from the definition subsequence, while
placing one more definition at its original index.

`ccBossEffMagicalBall::Spline` and `HellSpecialExpress::Spline` each compute
the square and cube of the interpolation parameter on one line. MWCC shares the
square between the two multiplications. Both functions reproduce all 11 retail
debugger stops, columns and relative source lines, and keep the recorded
locations of `T2` and `T3`. In this build the file also emits `ccBossEffDead`
before `ccBossEffFinalPhotonFlash`, as in retail.
`kyviaGomora::MoveSpline` uses its stored time when the argument is zero.
The test and assignment share a source line. Its 13 debugger stops, columns
and relative source lines match retail.

`ccBossEffCinemaFade::Init` sets its frame through `ccLayer::SetFrame` at the call
site; the bare `m_layer->view->SetFrame` loads the view before the constants and does
not match under any bytes. `ccBossEffIceBreak::Draw` and `ccBossEffCinemaFade::Draw`
take their `EntryFlash` argument orders from lists. Retail tests the ice break's state
against 2, 1 and 0 in that order, which is a `switch` and rules out an `if` chain.

The 72-entry cinema-name table and its strings are source-owned with relocatable
pointers. Cinema setup also owns its three field-specific CCS names. The compiler emits the initializer
tables, strings and switch tables from source.

`SetThreadCleanup` and `BossEffectTable` are inferred inline APIs; their names are
ours. The thread-name literal follows the cinema-name strings in retail order. These
functions reproduce all eight retail parameter/local records.

`CinemaSkillName` is an inferred inline lookup; its name is ours. `CinemaOn` and
the StarDustFlash and LaserRain2 destructors reproduce their retail bodies and
parameter/local records. `ccEffectElement` retains its `0x130` base, recovered
fields, and virtual destructor, giving it the retail `0x190` layout.

The thunder factory, cinema setup, light destructor, and final-photon draw
reproduce all 13 retail parameter/local records. The thunder constructor retains
the particle setup's
`ff++, ff` idiom; MWCC passes adjacent force-field addresses in order.

`ccBossEffLight::Draw` links with two self-copies of `CamRot[2]` labeled
`FAKEMATCH`. In cases 1 and 2 retail loads `CamRot[2]`
and stores it back right after `cameraGetRot`, where case 0 has
`Enyfloat = CamRot[2];`. `+= 0.0f`, `-= 0.0f`, `*= 1.0f`, `/= 1.0f` and `+= 0`
fold away and widening through `double` adds conversions. A copy of the element
to itself, in any spelling, emits the pair, and so does the written-out
`CamRot[2] = CamRot[2] + 0.0f`. The likeliest origin is
case 0's line with `Enyfloat` replaced, as it is throughout case 1; that
possibility does not establish the original source.

`ccBossEffTeraLaser::Draw` differed only in constant-argument order; even its extra
saved `$f21` came from `4.0f` being evaluated ahead of the `ccRandF` argument.
Constants whose byte is set are loaded first, in argument order, then the rest in
argument order: `EntryFlash` needs its first `0.0f` and `512.0f` set,
`SetScaleAnm(0.0f, 4.0f, 15.0f)` its `4.0f` and `15.0f`, and the random-length call
none.

`ccEffSamonRing::SetEnyFlg` is an inferred setter; its name is ours. The recovered
model selector and wave factory share the source-owned asset-name pool through
relocatable literal symbols.

The inferred stream constructors take `const char*` asset names, consistent
with `GetChunkAdrsF` and their inlined callers. Both laser-rain constructors
and the final-photon and flush factories then reproduce retail argument setup.
The transfer factory reuses `gp2` for its first and third generators.

The light constructor uses an inferred position-only `ccCoord::SetMatrix_Pos`
inline; its name is ours. Reflection-laser locals are declared near first use,
preserving retail's two distinct loop indices.

`GetVelocityToward` is an inferred movement-vector inline; its name is ours.
It keeps the reflection draw's temporary vectors inside the callee and preserves
retail's caller records.

`BindEffectClut` and Hell's blur-fade inlines are inferred; their names are ours.
The blur operations take color and scale by value, preserving retail's caller records. `HellSpecialExpress::Init` captures the camera angle before
each RNG call and uses the particle setters; all 11 parameter/local records agree.

`FadeToZero` is an inferred inline; its name is ours. MagicalBall's `trans` supplies
the phase-one alpha; phase three fades the field in place.
The inferred `ccBossBlur::SetLayer` selects the default layer for null. Its definition
follows the constructor, preserving retail's branch layout. Phantom's stream and view
vector declarations follow its two particle loops, preserving retail's declaration order.

`SetDistSW` is an inferred setter; its name is ours. The lightning missile
constructor retains the unused `ANMSTR` declaration, which MWCC omits from debug
records.

The manager pointer, shared boss camera pointer, and blur callback's local static
state are source-owned small BSS in main, in retail order. The recovered light,
ice, and transform initializer pools are source data. Both thunder CLUT-name
pools and RockTower's type-name pool are source small data in main, with
relocatable pointers to the shared overlay strings. Vtables remain assembly-owned.

### Stream demo integration

`source/strdemo.cpp` reconstructs all 39 native bodies and links them as exact
source. `str9000`'s name table is readonly source data at its fallback position
with its strings.

`ccEffPart0580::Create`'s callers in `str0580` and `str0581` read the coordinate
and parameter through inferred `GetCoord` and `GetObjParam` accessors on
`ccEventObj`, which load them first as retail does. The `ccEventObj`
constructor forwards to an inferred `Init(stream, table)` inline; created that
way, its temporaries give `str0580`'s `evobj` and `part` retail's registers and
keep `str0090` and `str0110` exact. `str0581` updates its noise through an
inferred `CtrlRn` inline, which places the noise temporary's spill slot after
`ectrl`'s. The 0580 particle parameters and `str0581Fog` are source data after
`Func_str0570`; both event tables are read-only source data after their
strings, though retail's records omit `const`.

The scene wrappers share particle, noise, blur, shade, fade, and reversal controls.
Their inferred inline APIs, including `ccObjPartCreate0580::Create`, retain the
native layouts; names absent from the retail records are ours.

The `str0580` event table has 104 records, including its sentinel. Its particle
parameters and the sibling `str0581` event table are reconstructed in source. `str0580` destroys particles before waiting for thread parameter 2,
then draws three more effect frames before deleting its controller.
Its frame-number `switch` lists each case group in ascending order, since MWCC
emits a compare chain in reverse source order, and its remaining notes go
through `switch (eventExNoteParam)` with `case 999` first. The retail debug
records place the chunk-search block's `i` and `res` between `rockChunk` and
`evobj` and add a second `i` last, so the script declares its locals at the
point of use. The draft has retail's length; register allocation remains.
The shared scene-stream lookup copies the name into a 16-byte buffer, which
gives `str0580` and `str0581` retail's frame size. `str0581` lists its frame
cases as 1050, 1155, 2 and tests the event-object type with a one-case
`switch`; that draft has retail's length too. With its control calls
written out as in `str0001`, its shade loop gets retail's registers. Two
differences remain: the `ccStrEffectCtrl` pointer and the noise controller's
pointer take each other's spill slots, and the `Create` call loads its
coordinate argument last instead of second. The event-object constructor
reads the first record's name through its `table` parameter; reading it back
through the member reloads the pointer where retail addresses the table.

`str0001` writes its per-frame control calls out instead of going through
`ccStrEffectCtrl::Ctrl()`: the shade loop's counter and controller pointer
differed by one point of spill cost, and one inline level less tips it the way
retail's registers need. Linking it changed the float argument order of the
fog call in `Func_str0150` and a blur call in `Func_str0300`, which had been
exact against its placeholder. Three spellings in `str0001` restore both while
keeping its own blur calls: `ccs` and `obj` declared with initializers, as
`str7100` does, the layer lookup through `static_cast`, and `*fogt` for the
first fog bound. They were found by compiling the unit as the build does and
scoring every function; each changes only the parse nodes ahead of those calls.
`str0610` and `str0120` set the effect layer's view through `SetEffLayerView`, as
`str0150` does. `str0350` writes its fog call directly and checks
`strEffLayer != 0`. These forms preserve both native and placeholder float
argument order. The `str0350` name table is compiler-owned; asm-differ
reports its renumbered `$` suffix as a symbol difference even when the pointer
relocations and linked data match.
`str0570` and the first frame loop of `str0580` take the same written-out
control calls. In `str0581`, `ectrl->Ctrl()` gives retail's spill slots but
swaps the shade loop's counter and pointer registers.

`ccObjPartCreate0580::Ctrl` clears its work vectors through an inline-assembly
`sq` helper, as enesub and effect do. That statement keeps `ccSpadAlloc`'s size
arithmetic unfolded inside the birth loop and settles the saved registers; the
128-bit cast assignment folds the size and differs in most rows. The new part
joins its group through `ccPartList::Link`, which loads the group once.
`ccEffPart0580::Create` keeps the four list statements written out: using the
helper there still matches but changes `str0090`'s later float order.
`str0120` deliberately uses its three-entry hit rotation table for both event
ranges; the second counter can advance beyond that table, as in retail.

Main owns the particle scratch vectors, note queues, counters, and thread
pointers as source BSS and small BSS. Its `.data`, `.sdata`, strings and vtables
are compiler-owned too, including `eventMsg` and the guarded scripts' writable
data. No assembly fallbacks remain.
A script's function-static sits right before that script, and the `str0580`
parameter block sits before the first `str0580` function, because retail emits
the block between `str0001`'s and `str0581`'s statics. Splat's two unreferenced
pad blocks are omitted. During partial integration, vtables and readonly pools
used assembly fallbacks. A separate layout name retained the vtable extraction,
and explicit byte types prevented false pointer relocations in fallback strings.

`StreamDemoFuncTbl` and its scene-name strings are source rodata at the retail
position alongside the other readonly definitions. The linked
`ccSetStreamDemoThread` uses the table. That function names its thread through
an inferred wrapper taking the new thread and its table entry, which stores the
name through the start call's result as retail does. `ccEventObj::SetObj` spells
its backward-search test `eventNum > l_tbl->eventNum`, which compares through
`$at`.

During partial integration, each readonly fallback sat immediately before the
first function that owned it or anything after it, so a newly linked function
emitted its literals and tables at the retail position. A table moved from the
guarded data block to its fallback's position when its function linked. This
included `hitRot0240`, `hitRot0301`, `hitRot0120a`, and `charHeightTbl` (for
`str0305`). A script with a
writable function-static (`str0001`, `str0150`, `str0350`, `str0581`,
`str0610`) dropped that static's fallback when it linked, and the compiler emitted
it in place. `str0001` reads both fog distances from its static `fogt` table
and clears the blur wrapper after its main loop like `str0570`.

The scripts drain the note queue with
`while ((eventExNote = GetEventExNote(eventExNoteParam)) != 0)`; retail rotates
that test to the loop bottom. They read the stream through the `GetParam`
accessor, which leaves `ccs` in `$v0` in the debug records as retail has it.
The noise wrapper's base class owns every loop: `Init`, `SetTex`, `Setup`,
`Move`, and `MakePacket`. The derived wrapper only tests its flag and the
stream's pause bit before calling them. MWCC creates an inline expansion's
locals before its `this` and argument temporaries, so a loop written directly in
the derived `Ctrl` or `Enable` colors its counter before the wrapper pointer;
calling a base-class method creates the wrapper temporary first, which is
retail's order in `str9001`, `str0300`, and `str0120` as well as `str8000` and
`str7100`. Its countdown returns through explicit branches, and `py` takes
`rand() % 50` before adding the row offset. The noise methods call `rand`
directly: the `StrRand` helper selects with `?:`, and that result temporary
joins the destination's coloring group.

`Func_str9001sub` writes every wrapper flag through an inline `SetFlag`; retail
loads the wrapper pointer before the constant. The remaining frame count is
`tim = FrameEnd(ccs) - FrameNow(ccs)` with an unsigned duration parameter on the
fade wrapper. Inline calls in one expression expand right to left, so `frameNow`
loads first, and `tim` stays a live local in the saved register the retail debug
records name; an inline that returns the difference makes it a dead copy. The
records also list the wrapper locals each script assigns from its controller,
used or not, and the drafts assign the same set. `str0350` and `str0130` test
their single note with a one-case `switch`, which keeps retail's branch pair.

Constant-argument order in these scripts is what their lists state. `str0150` sets
the effect layer's view through the inferred `SetEffLayerView(ccs)` helper. `str0250`'s
inner note `switch` has only cases 1 through 4 and 6, which retail compiles
as a compare chain rather than a table, and like `str0570` it clears the blur
wrapper after the main loop. `str9000`'s
`BossSkillName` constructor places the null-initializing block directly
after the `game` test and branches back into it from the status tests. MWCC
does not merge duplicate blocks, so `else if` chains, a `switch` and inline
predicates all lay the block out twice or after the tests. Retail's layout is
a `goto` from the status test back to a label at the start of the null
block.

`str8800` dispatches its notes through a
`switch` whose `default` arm precedes `case 999`; retail aligns the default
label, which an `if`/`else` does not. The fade wrapper reads the view
rectangle into locals before choosing the duration. The blur wrapper passes its
layer through an accessor and reads the alpha byte before clearing
`fadeAlpha0`. The hit and transfer helpers take the effect layer as their last
argument. The transfer helper takes the character-height index and reads
`charHeightTbl` at the effect call: retail loads the height there for every
index, whereas a by-value float is preloaded into `$f20` for index 17.

### Effect controller integration

`ccEffectCtrl::MainStr` keeps the optional layer assignment with its guard.
All ten retail row addresses match, preserving effect iteration and the saved
active-layer restoration. Relative source-line spacing remains different;
only line-table sections change in the compiler object.

`source/effect.cpp` links from C++. Allocation callers inline
`ccEffectCtrl::NewEffect` directly: an auto-inlined `ccNewEffect` does not expand
the nested member, and retail hoists the controller pointer as the inline's `this`.
The flare-ring, transfer and level-up spawners instead clear their result before
loading the controller; a second inline, `AllocEffect`, reproduces that order.
`InitFragment` is an inferred inline shared by the wood, eggshell, pot, and bone
spawners. Their recorded `x` declarations remain unused in the reconstruction.
`OverrideEffectLayer` is inferred and shared by the stream allocation paths.
`MainStr`'s six-entry switch table is emitted with relocations; its three unused
retail display/range declarations are retained.
The controller pointers and stop flag remain assembly-owned small BSS. The unit's
`.bss` is compiled: the effect pools, the guard-entry table, and the smoke and
hit-photon force fields and generators. Their constructor calls and destructor
registrations form `__sinit_effect.cpp`; each generator's 12-byte destructor chain
record follows it. The unit owns its `.data`, `.sdata` and `.rodata` with no
fallbacks left: `oneVector`, the effect tables, the ability texture tables,
`effDungeonEntranceColor` and the file-local `effSR`, `panelCamDist` and `effIV`
are source definitions, and the compiler emits the local initializer pools.
`effDungeonEntranceColor` is defined directly ahead of `effDungeonEntrance`,
which places it behind the earlier functions' pools as in retail.

`ccEffect::Main` expands `ccQuaternionToMatrix` in its homing branch, which caps that
function at 14 statements. Its products and matrix elements are written three to a
statement to fit; the grouping is ours, as are its `const int` component indices
(see the operand-cost note under the compiler observations). The effect tables' string
initializers regenerate retail's pooled readonly strings, sharing `"particle"`.
DWARF places `particleTbl` and `particleGeneratorTbl` in the code-free `ptcltbl`
unit, so its extraction starts at `particleTbl` rather than `particleForceFieldTbl`.

The four crush helpers keep their fragment count, radius and speed in saved registers
across calls; an `opt_propagation off` region reproduces that, as in `ccThCamera`.
Their direction and the cure offsets clear with an inline-asm `sq $0` store. A
`*(u_long128*)` store colors the cure and critical spawners' allocation loop
differently, and an aggregate initializer copies a zero pool from a compiler static.
The cure spawners pass `SetSyncPos(gp, PosOf(tp))`, as particle.cpp does; a direct
`tp->pos` argument computes the address after the bitfield store.
The upheaval spawners declare their spilled vector parameters as `sceVu0FVECTOR`; the
aligned array type gives each spill a 16-byte slot, reproducing retail's frame size.
`ccCheckTarget` returns `unsigned char`, as in `gamectrl.h`; the meteor spawner's
`andi 0xFF` comes from passing it to a byte-sized assertion inline, and its trailing
`nop` from an asm halt block.
`effSmokeLeaf` sets the PRIM fog bit through `ccEff::SetPrim(GetPrim() & ~0x20 | 0x20)`;
an unsigned-short bitfield view narrows the update to a byte access.

`effSkillTornadeObjPos` keeps the debug records' `tn` (`atr & 0xFC`, switched on
first) and reads the texture effect through a `TexOf` accessor, which leaves
`tex` without a register as in retail. Its parameters' saved registers follow
from spill cost: a use inside an inline expansion is weighted one level deeper,
so copying `offset` through an inferred `SetOffset` inline raises that
parameter's cost to the level of `v` and `atr`. The cheapest candidate is then
`tpos`, the tie among the other three falls to the highest index, `atr`, and
`offset` is colored with `v` as retail has it. The inline names are ours.
`effSmokeLeaf` declares `gp`, `eff`, `tex` first, as its debug records list
them, and reads `tex` through the same accessor.

`effMeteoFireBall2` copies the target position through `ccChar::GetPos`, the inline
`effEvolvePG` already used. The spill-cost weight of an inline expansion belongs
to the block that follows a call made inside it, so the statements after each
copy weigh one level deeper; that raises the cost of `p` and puts the
parameters' saved registers in declaration order. Retail's recorded `z2` is
declared and left unused.
`effDrainCtrl` binds its target through `SetTarget`, an inline that stores the
pointer and copies the position with `GetPos`. The copy's call then sits
two expansions deep, the block after it weighs three, and `type` becomes the
second spill candidate as in retail; the flat two-statement form leaves `num`
there. Both inline names are ours.
`effDrain` uses the same two inlines. An expanded statement weighs its own
lexical weight plus that of the statement that calls it, so the selector passed
to `NewEffect`'s search loop inside the spawn loop costs 2 + 2·16; with the
position copies expanded, `bp` costs more than that and the selector is spilled
fourth, ahead of both characters.
`effUpheavalFragment` assigns `tex` from `TexOf` in its pattern block only and
writes the cast out in the fog-bit block, as `ccEffect`'s own code does. One
`tex` shared by both blocks is a single node costing twice as much; kept apart,
the pattern block's holder is cheap enough to be spilled before `i`, and `p1`
keeps its place among the unspilled locals. Retail's recorded `x` is declared
and left unused, as in the other fragment spawners.

Both `effSkillTornadeRingsPos` overloads keep their CLUT and texture selectors
in a local `TornadeClut` struct. Retail's debug records list only `eff`, `gp`,
`p` and `i` there: a local struct whose members the optimizer scalarises leaves
no record, and its members are optimizer temporaries, which are assigned
registers after every declared local. As separate `int` locals the last
selector took the effect pointer's saved register. The struct and member names
are ours; the member order does not matter.

### Effect element integration

Both overloads of `ccAnimateObject::SetScaleAnm` and the `AnimateSpeed` and
`AnimatePos` endpoint clamps reproduce every retail line address. In the
scalar overload the three scale components and the homogeneous coordinate
are set on one source line per vector. All six rows also match in column
and relative source line.

`source/effect2.cpp`'s element constructors expand the `ccDrawElement`,
`ccEffectElement` and `ccAnimateObject` constructor chain. Arrays on the stack
take ascending addresses in declaration order; the debug records list a block's
locals in reverse and flatten nested blocks into the function's block. A
mid-function C++ declaration, such as `ccThunderFallElement::Main`'s `DAMAGE` pool
after its element loop, keeps both the retail copy position and the retail stack slot.

`effThunderShock` inlines `effExplode3` and `effSummonRingElement`, and the inlined
`attrTbl` reuses `effExplode3`'s initializer pool. The two functions convert
together, because literal binding covers only `.rodata` and cannot share a `.data`
pool with a fallback. `ccIceUpheavalMngrElement::_Level3` owns its `GENERATE`
initializer in GCMN's writable data and its eight-byte `DAMAGE` initializer in
main's small data. The main layout selects the C++ object's `.sdata` explicitly.
The arrays are declared inside process 1 after the element pass, with `count`
last, preserving their copy positions and stack slots at `0x70` and `0x88`.
Generation frames are 8, 16, 24 and 32; damage frames are 12 and 24.
`ccIceUpheavalMngrElement::_Level4` declares `fadeEnd = 1` and initializes
`allEnd` from it, preserving the initial register copy. These explicit seed
declarations also preserve the later flash call's float-argument order in both
compiler-only and placeholder builds; the chained assignment form copies the
second zero argument ahead of the width instead. The full rectangle arguments
remain explicit.
An aggregate zero initializer emits
a `.bss` template that retail lacks; `*(u_long128*)rr = 0` gives retail's single
`sq $zero`.

`ccSummonsSystemElement::Main` increments `m_proccess` only when the circle's
fade completes, alongside clearing `m_effCircle`. Its debug locals are declared
`eff`, `fadeEnd`, then `scaleEnd`. Retail's lone load of `m_status[1]` and the
`nop` after it are what is left of `if (eff->m_status[1]) { scaleEnd = 1; }`:
`scaleEnd` is never read, so the back end deletes the store and the branch over
it but keeps the test's load and the branch's delay slot.

The summons and upheaval damage paths call the inferred `SkillDamage` inline. It
loads the skill ID into a local before the other arguments, matching retail's
argument order, while the falling elements keep their recorded `creator`, `tPos`,
`tType` and `ID` locals. `ccFallElement::Main` assigns `allEnd` at the top of
its first case: the compiler hoists the constant next to the case compare and
keeps the case's branch into the loop test.
The constructor's drop case gives its recorded but unread `drad` case 2's angle step
as an initializer (`FAKEMATCH`): the back end deletes the division but keeps the
reload of `this` ahead of `rad = 0.0f`, as retail schedules it.

The weak tail is ordered `ccThunderBoltElement::Main`, `ccTornadeElement`'s
implicit destructor, `ccEnergyGrowElement::Main`, `ccSoilUpheavalElement`'s
implicit destructor and `ccLightBallElement::Draw`. Their key functions (the
thunderbolt, energy-grow and light-ball destructors, `ccTornadeElement::Main` and
`ccSoilUpheavalElement::Draw`) converted together; once all five are compiled,
the compiler emits the tail in retail order. `ccTreeUpheavalElement`'s
constructor follows `ccTreeSummonsElement`'s constructor, which first emits
the shared `CMP_x401b_1` literal. Splat read the tail of each `CMP_x401?_1` name as
a pointer, so those literals are typed `u8` in the symbol list; binding skips
relocated data.

Inline arguments are bound right to left before the body runs. A value that retail
loads ahead of an unrelated load often marks an inline boundary: `GetSubst`
computes `nameTbl[i]` before reloading `m_anm`, and `SetGeneratorPos` puts the
spilled `this` in `$v0` ahead of the generator pointer. The same register order
identifies `PauseGenerator`, `EnableGeneratorSync` and `DisableGeneratorDist`
around single bit-field writes, and `ccTornadeElement`'s `EntryRings` and
`EntrySmoke`, which take the parameter block so it loads before `m_index`. A
constant passed as an inline parameter is rematerialized after an intervening
call, which is why the tree summons' `GroundPos` takes its 1000-unit ray height
as `h`.

Splitting a float update keeps the running value in the register retail uses:
`float t = m_transparency; t -= ...;` in `ccThunderElement::Draw` and the
magic circle's fade, and `FadeOut` reusing its `limit` parameter for the
remaining distance.

### Dungeon integration

`source/dungeon.cpp` links all 54 native bodies and their data from source.
During partial integration, both the compiler-only object and the mwccgap
placeholder compilation preserved the function matches. Menu's `panelFlashTbl`
color words are marked non-referencing; one aliased the address of a
palette-list initializer the compiler now emits. The 31
room catalogs (`ROOM_INFO x[23]`) and the 13 fog tables (`float x[36]`) are C
definitions generated from the retail words; linked code needs their type, and a
cast from a fallback's byte-array placeholder reorders the call's arguments. The
room-object name tables, literals, and switch tables are source-owned in retail
section order, with relocatable references from the catalogs. Generated padding
is supplied by symbol alignment.

The 88-entry `EditDungeon` table uses its recovered record layout and relocatable
pointers to the room and gimmick arrays. The catalogs share the compiled object's
data ownership with their string definitions. The unit also owns its small-data
and small-BSS ranges in main's layout, including the two-entry room-object catalogs,
short initializer literals and the map, water, and backdrop statics. During partial
integration, initializer fallbacks sat ahead of their owning functions and string
placeholders kept their pool positions as those definitions moved to source.
The unit owns its GCMN `.bss`, which holds the constructor's zero-vector initializer.

`GetEditDungeonPtr` keeps its successful table return with the event-number
guard. Its eight row addresses and relative source lines match retail,
preserving the outer event-ID gate and array-derived loop bound.

The position, palette, matrix-angle, room-light setup, and gimmick registration
helpers are inferred inline APIs; their names are ours. The default distant-light
constructor's inline definition is kept separate from the shared class declaration.

The constructor declares `amb`, `r`/`g`/`b`, `color`, `rot`, and `texc` at first use,
the order retail's DWARF lists them; `texc` is a dead copy of the null texture chunk.
The edit-table lookup, frame clear color, and sprite layer stores go through inline
helpers. Lists state the constant order of its fog and map-frame calls.

`DUNGEON::Draw` keeps its discarded block indices in `xp` and `yp` through a
reference-output inline whose arguments, the two map-space offsets, are both
evaluated before the first conversion; the cell lookup then reuses the locals.
Its `bgcol` is the current clear color, read before `fog` and compared with it,
and `ret` and `texp` are dead copies of the minimap result and the texture data.
A zero-valued float argument takes its `hascall` byte from the first `0.0f`
constant of the same value earlier in the block, which the optimizer clones into
the call; in `SetRoom` each arm's fog call follows its `rpos[2] = 0.0f` node.
Its nine constant fog calls differ only in argument order, each taking the zero's
byte from the arm's `rpos[2]` node and the other three from its own nodes. The `amb` image, the `symroom` table and its strings
are emitted by the function instead of fallbacks.

A local assigned straight from a call result is coalesced into `v0` and leaves the
interference graph. `ShowMap` converts its second cell index with the `ToBlock`
inline inside the cell expression, so the declared `i` is only the pixel-loop
counter and stays a node; `this` then keeps 25 neighbors through the last
simplify pass and is colored first, taking `s0` as in retail.

`GotoNextRoom` reads its cell through a reference-output inline that takes the
dungeon and the two converted indices, y before x: the x conversion runs first,
the level loads after both, and one cell address serves the three byte loads.
Its shared event-area case group is written `27, 46, 66, 47, 73, 108`, the reverse
of retail's compare order, since the compare chain is emitted back to front.

`GetNearDoorPosition` keeps its empty-search return with the guard. All
twenty-five retail row addresses match, preserving fallback door-name lookup,
scoped search-result cleanup and the nearest-door calculation. Relative
source-line spacing remains different; only line-table sections change.

`SetDoor` reads `coord` at the top of both block-object passes, which raises its
spill cost above the inlined palette helper's animation temporary; retail keeps
`coord` in `s6` and that temporary on the stack. The door matrix is written with
two statements that each reload `door[i]`, the active-object result passes
through the `flag` byte, and the count tests are `>= N`. In its nearest-door
selection retail keeps `bc1f` over an unconditional `b` at the first and last
tests, the shape left when a then-arm copy is removed after branch layout. The
last test is the conditional written in the subscript,
`result.tbl[(gDist[minA] < gDist[minB]) ? minA : minB]`: its true arm copies
`minA` into the result temporary, which coalesces with `minA`'s own register.
The first is a running minimum, `minA = 0; minA = (gDist[minA] < gDist[1]) ?
minA : 1;`, which sets the zero ahead of the comparison and leaves the same
kind of copy in its true arm. On its own that form swaps the two index
registers: a conditional's result temporary merges with its target and the
group is coloured by the temporary's later index, so `minB`, assigned in an
`if`/`else`, was coloured first. With the second selection written
`minB = (gDist[2] < gDist[3]) ? 2 : 3;` its group follows `minA`'s and the
indices take `v1` and `a0` as in retail. The debug records still differ:
retail lists `minA` and `minB` in those registers, where this form lists them
without one because the temporaries carry the values, and retail lists `flag`
without a register where this form has `v1`.

`ccSaveSys::NextProccess` (`sdmng.cpp`) keeps retail's zero-selection branch
pair only with a dead store to its parameter ahead of the early return,
labelled `FAKEMATCH` in the linked function. The arm written with
`return`, `break`, a `goto` to the exit, an empty `if` with the stores in its
`else`, the inverted test, or a one-case `switch` all fold to the single
branch.

`DrawMap` builds its marker coordinates stepwise: `x = tx / 300; x = 200 - x;
y = ty / 300; x *= 2; y *= 2; x -= 1;`, and every `200 - (int)(...)` is a
conversion followed by the subtraction, which also settles `sx` and `sy` in
retail's saved registers. Its gimmick test is `id <= 5` (the `slti at` form).
The floor label table `levelstr` is a C definition that points at the string
placeholders through byte-array declarations. `if (mapHideFlag != 0)` places the
label call's second `1.0f` on a clear flag in the linked build; the bare truth
test compiles to the same code but copies that argument one step early.

`#pragma opt_lifetimes on` runs the optimizer's range split (`0x4CEA50`, driven from
`0x4CEBC0`): a local's webs are visited from its last definition back, each one
becomes a new temporary, and only the earliest keeps the variable. Those
temporaries are created after the common-subexpression temporaries, so they are
colored after them and after every declared local. A unit cut down to its declarations and one
function reproduces these decisions and makes the optimizer log practical.

`MakeRoom(ROOMDATA*, ...)` traps a bad room index with an asm block; a C null store
makes the inlined event-room lookup reload `level`, which retail reuses from the
floor test. Retail also computes the room center into `f20`/`f21` ahead of the
loop and stores it only at the two `pos` writes, and its DWARF lists no local
for it: a vector local that is never passed by address stays in registers and
out of the debug records. The two zero-angle tests load the angle into `f1` and
zero into `f0`. The common-subexpression pass pairs a test's `0.0f` with the
later `startpos` zero store and embeds the shared temporary in the compare,
which swaps those registers, unless an earlier `0.0f` already owns the constant.
Filling the vector's third component, as `SetRoom` does for the same vector,
supplies it and makes the function exact. That component is never read in this
function; the store is kept as recovered source on the strength of the sibling
idiom and the compare it explains.

`EntryBreakObjectMain` has the same kind of evidence. Retail colors the room row
address before the scaled room index, so the scaled index was an optimizer
temporary: a second `idx * 4` existed when common subexpressions were collected
and left no code. An unread `rot[2] = rotate[level][idx];` into a vector that is
never passed by address, placed anywhere from the lookup onward, makes the
function exact with matching debug records. A one-byte or 16-byte per-room read,
a bare expression statement, and the same read ahead of the `type` switch do
not; a scalar `float` local does but would appear in the debug records. The
statement is the unit's usual rotation read and is kept on the same grounds.

`SetAllGim` saves four registers in retail and recomputes every member address,
where a body without inline assembly shares them in nine. The cause is one
statement: its matrix-angle helper clears a vector with the inline-assembly
quadword store, and inline assembly anywhere in a function stops MWCC from
sharing address computations across its statements. A `memset` emits the same
`sq` but leaves the sharing on, and `global_optimizer off` removes it while
also reversing the address operands.
The helper writes the whole direction vector, so the angle is computed before
the zero stores, and declares the vector ahead of the matrix copy, which sets
their stack order. The position-store helper takes the dungeon: retail reloads
`gimPos` at each use and reads `level` as a byte at the store.

`DUNGEON::SetLight` reproduces retail's DWARF locals. Its retail-only locals are dead
stores: `coord` is read from the search table at the top of each iteration, which
leaves the scaled index in a saved register ahead of the switch, while the setup
calls pass the table entry directly; `color` holds each light's color and `j` is
only initialized. The setup helper takes the stream ahead of the coordinate frame,
so the frame loads first. Its PRIM update goes through an inline whose flag
parameter is `unsigned long`: a single use narrows to a 32-bit `and`, and the first
of two uses in one block keeps the 64-bit mask, as retail does in its multi-light
cases. The far-start store, far range, world position, and light registration use
the sibling units' inline shapes, and the altar loop is a two-case switch.
The setup helper places the light through its frame parameter
(`coord = static_cast<ccCoord*>(roomlight->light)`): retail colors the frame and
the light as one variable.

The allocator's spill cost adds a block's weight for a definition and twice that
for a use. A statement's weight is 8 inside one loop plus one per inline level.
Blocks end at calls, and the block after a call keeps the weight of the inline
depth the call was made at. Candidates are pushed in ascending cost over current
degree, so the saved-register order between a caller-level temporary and an
inlined body's temporary depends on inline depth and on each one's neighbors.

In the arms that add a secondary effect, the slot-address temporary of
`roomlight[cnt]` costs 28 (definition 8, one use in the weight-10 block after the
light registration) and the primary's stream parameter 26. With the light in a
variable of its own the slot has 31 neighbors against the stream's 28, is pushed
first, colored last and takes `fp`; retail has the stream there. One variable
for the frame and the light removes a neighbor from the slot (28/30 above 26/28)
and from the altar loop's scaled index, which then outlasts that loop's effect
temporaries and takes `s5`. A slot followed by another light in the same arm
still ends in `fp`: its secondary's stream is colored ahead of it. Forcing the
spill costs in the tracer (slot 29, altar index 83) gives the same code, which
is how the two requirements were separated. A deeper inline around the light
registration also raises the slot's cost, and re-weights the second loop's
scaled index past the frame temporaries (532 register differences).

### Party AI chat routines

`source/personal.cpp` links every function from source. In the recovered chat routines, `ChatMessageAttackTarget`
counts an enemy's skills of one type through a file-local inline that takes the
character and downcasts inside. The enemy pointer and the loaded type are locals
of that helper and `i` is declared before `n`: retail colors the count and the
index before the type and adds the scaled index to the pointer index-first. A
`ccEnemy` member form would need a unit-private declaration in `enemy.h`.

`ChatMessageNeutral` declares `mep` and `tep` inside case 12, where retail's
DWARF lists them between the block vectors. An inline call's result is computed
ahead of the expression that uses it, so `bp->HP < MaxHPOf(bp) / 3` loads the
maximum first and `LevelOf(bp) + 1 < LevelOf(tp)` loads both levels before the
increment; `CharName(tp)` then shares the base-parameter load with the level
read.

`ChatCommandExecute` declares `tp`, `bp`, `cp` in DWARF order at function
level, with `tp` and `cp` assigned through the target and condition accessors
so the named locals go dead as in retail. The saved registers followed from one
accessor: `TypeOf(tp)` makes the type load an inline temporary, which is
simplified ahead of the target pointer; the pointer then drops below the
register limit in the first pass and `this` is colored before it. The accessor
names are ours and follow the matched siblings' `TypeOf` and `MaxHPOf`.

`SelectAttackSkill` keeps four ranked candidates in scratchpad memory, with
`max` as the capacity. Its two damage/SP comparisons use the recorded block
locals `dmm` and `spm` and branch back to their insertion paths. An inferred
maximum-SP accessor preserves the independent budget calculations. The item
path retains retail's index choices and byte-sized `firstTime` test.

`CheckFrontObstacleF`'s two 64-bit argument loads at three of its six
`atan2(2.0, 1.0)` calls follow stale float-node bytes. Qualifying every angle
conversion as `::DEG2RAD` and testing the third probe as `tt[3]` place the
third probe's and the second branch's `1.0` nodes on nonzero bytes, giving
retail's order without changing the instructions. The initial heading is stored through the recorded
signed-short `d` before conversion back to radians. Integer, float and double
spellings of the constant arguments leave the remaining mismatch unchanged;
inline angle wrappers change register allocation without resolving it.

### Game control thread

The unit owns its command-list roots, target state and damage-string list root
in main's small BSS. The small-BSS boundary before `menu` is at `ccMenu`, not
`cmndTarget`; retail DWARF assigns the intervening globals to `gamectrl`.
Defining `ccDamUprStr::root` invokes the existing `ccList2` constructor and
emits the exact global initializer, including destructor registration. The
recovery and fly-font arrays and the compiler's registration record are
source-owned GCMN BSS. Their addresses and alignments agree with retail; the
initializer's relocations reference the linked root, destructor and record.
The initializer is outside the text-progress denominator.
`ccList2::~ccList2` unlinks the node with both pointer stores on one line in
`uprollstr.h`: retail's row at +0x18 covers both stores and the delete-flag
test, and its next row, at +0x4c, is the closing brace. All four retail row
addresses match. Relative source-line spacing still differs; only line-table
sections change.

`ccThGameCtrl`'s retail records were the guide. `cmnd`, `pl`, both `ch` locals,
`tscbG` and `con` are located `v0` while their values live in saved registers,
which is the mark of a value handed over by an inline: `LeaderOf(&ccPartyManager)`,
`SpcChar(i)`, a thread start that also clears `param[0]`, and the
sleep/paralysis/confusion/charm test taking `con = &cmnd->condition` as its
argument (which also puts the first OR's operands in source order). With the
thread start inline, `i` is colored ahead of the thread pointer as in retail.

A store that loads its base pointer before the constant is a setter inline with
the value first (`SetForbid(1, ccMenu)`, `SetStatus(6, game)`), and a float
argument loaded ahead of the integer arguments is an accessor
(`InBattleDist(game)`). Reads and writes of `saveData->mapMode[n]` go through
accessors on both sides, which loads the base before the far offset.

`slti at, x, 13; bnez at` is `x <= 12`; `x < 13` branching on true computes the
flag into `v0`. `beq body; b top` at the loop's end is a one-case `switch` on the
menu type, held in the `ct` local that retail records after the command block.
`an` holds the area number when saving the map mode and the field number when
selecting the personal menu. The input checks test the button and event
permission separately and leave the command case after handling the input.
This recovers all 335 retail row addresses. Three extra rows remain at the
parking loop and two `else if` boundaries.

`ccDeleteCmnd` differs from its plain form only in a register swap between the
list cursor and the unlink's loads (`v1`/`a0`): the cursor is one virtual
register across the three lists and is colored after the plain load
temporaries of the found branch (the stored link and its reload). Accessor and
setter inlines for those links, including a setter that returns the stored
link, are substituted and leave the order unchanged. The linked function
unlinks through a per-list helper, `ccUnlinkCmnd(root, last, cmnd)`, whose own
cursor is created before the helper temporaries of `SetCmndLink` and
`NextCmnd`; `NextCmnd`'s local and the helper are labeled `FAKEMATCH`, since
retail records `cmndt` as a local of `ccDeleteCmnd` itself.

`ccSelectTarget` assigns `con`, `fn` and `spc` from the inferred `ConditionOf`,
`TypeOf` and `SpcCharOf` accessors. Retail records all three in `r2`; direct
member reads record them in `v1`, `a0` and `s2`. Both battle tests read through
`InBattle`.

### Entry controller teardown

`ccThEntryCtrlDelete` tests the controller pointer before deleting it; retail
has that branch and a bare `delete` omits it. `entc` is declared before
`gameSta`, and the status is read through the `GameStatus` accessor the event
manager and desktop menu already use, which leaves `gameSta` without a register
as in retail's debug records.

`ccRegisterEnemyOne` assigns the middle-boss check to `mid` before testing it.
Expanded into `ccRegisterEnemyList`, that value and the drain id are then one
long-lived node, which outranks the entry pointer and takes `$t3` as in retail;
tested as a bare call the result is a short temporary and the pointer gets
`$t3`. Retail records no `ent` local in `ccRegisterEnemyOne`, so the entry flag
is set through an inferred inline, `ccSetEntryExist`, that `ccRegisterDrain`
shares. `ccRegisterEnemyList` declares its locals in the recorded order.

The stream-name conversions are inline functions with reference parameters.
Retail records every block's locals in one flat list per function, and neither
`ccAddRequestFileListEntry` nor `initEntryCCS` lists a conversion buffer or
pointer, which block-local macro variables would be. A value parameter is
loaded once ahead of the helper's calls and costs a saved register; a
reference parameter is read at each use, as retail reads the file name and
reloads `bossFileList.name` through its address. `initEntryCCS` declares what
retail records: one function-level `ccsName`, `ctype`, `bossFileList` and an
inner `ccsName`. With that the draft is instruction for instruction retail's
and differs only in frame offsets. MWCC lays out objects of 16 bytes or more
from the bottom of the frame in the order they were created and smaller ones
on top in declaration order; an inline's buffers are created when it is
expanded, after the caller's own arrays, so the caller's arrays come first.
Retail has the five buffers first and then `ccsName`, `bossFileList` and the
inner `ccsName` together, eight-byte aligned, as if the two 30-byte arrays
were small objects. No declaration of them (typedef, class or union wrapper,
size spelling, storage class), helper kind or position, alignment pragma or
optimizer setting reproduces that.

`ccThDrainEnemy` shows the same layout with one buffer: retail puts
`ccGetNameBossAnm`'s inlined buffer at `0xF0` and the caller's `cname` at
`0x110`. A static, `inline` or deferred callee, a nested inline, a block-scoped
or earlier-declared `cname` and a pointer argument all keep the caller's array
below. Its records settle the rest of the draft. `tsm` and `ene` are declared
first. The sibling threads record `data` dead and `tsm` in a register; here
`data` holds `s4` and `tsm`, `ene` and `strmccs` are `v0`. `data` is still read
after the first call, which gives the parameter its own register for `tsm` to
merge into, and the parameter reads are handovers: one accessor over the
untyped block, `ThreadParam(data, n)`, reproduces all of it (any single later
read of `data` moves the registers). The layer test is `flipFlag > 0 ? 0 : 1`.
The two `anm[6]` chunk lookups go through a `GetChunk(ccs, name)` inline like
`enemy.cpp`'s, which forms the name address before the stream argument as
retail does; the `CMP_trall` and boss-name lookups stay direct calls. The
first CLUT change calls `DrainChangeCLUT`, a labeled `FAKEMATCH` copy of
`ccEntryChangeCLUT` that reads its material through an inferred `ClutMaterial`
inline; that gives `mater` a 16-byte spill slot and the clump and stream
retail's `s5`/`s2`. `cname` is declared `__attribute__((aligned(4)))`
(`FAKEMATCH`), which lays it out with the small objects above the inlined
buffer as in retail.

### Event manager integration

`source/evmng.cpp` links all 51 functions from source, including the event
condition reader and the 166-command execution loop, without assembly fallbacks.
The inline helpers called inferred below are absent from the retail records;
their names are ours. Labeled `FAKEMATCH` constructs remain provisional.

`DispInfo` differs from a plain draft only in the order of its frame arguments:
its list states the two constants retail found set (the second `0.0f` and
`0.85714287f`).

`ccEventStream` passes `ccThExecuteStream` to the `ccStartThread` overload
for `void (*)(ccTscb*)` in `system/thread.h`. It passes the stream number
through `tsmStrm->SetParam(0, num)`. When the playback thread writes `-1`
to that slot, the event loop closes any open message and exits. The caller
then deletes the thread. The compiler records the named thread pointer in
`$v0` and keeps a temporary live until deletion. All 1,000 instruction bytes,
the function record and all 57 line-table addresses match retail.

`Audio_control::SimplePlayStream` uses the same callback. The typed overload
recovers the `$v0` record for `tsmStrm`, but it exchanges the saved registers
for the thread and stream number in seven instructions. In a separate build,
returning the thread from an inline parameter setter gives every local its
retail register. That build stores the stream number before copying the thread
pointer to `$s2`. Retail makes the copy first. Those are the only two instruction
words that differ in the 328-byte function.

The US preview, Japanese Infection and Japanese Mutation executables also
record `tsmStrm` in `$v0`. Each records a 324-byte function and the same 19
relative source-line rows as US retail. The first 15 row offsets agree; the
last four offsets, including the end marker, are four bytes later in US retail.
The offset difference starts after the playback-wait loop, before thread
deletion. These debug executables have empty overlay code sections, so they
do not identify the extra instruction. Japanese Mutation also records
`ActInDungeon`'s `bp` in `$s1`, as US retail does; its function occupies
5,464 bytes and 215 line rows rather than 5,528 bytes and 216 rows.

`effPhysicalSkillHitShockWave` and the `ROOTTOWN02` constructor are plain source
whose constant-argument orders their lists state. The constructor's map frame goes
through `SetMapFrame(ccLayer*)`, as in the other towns, and its fog call is written
at the call site: a helper taking the environment loads `cc3d` before the constants.
Its `pos` initializer is `{ 0, 4200, 0, 1 }`; the image fallback had hidden a zero
in the draft.

`ROOTTOWN02::ROOTTOWN02` picks its crisis stream with two-line single-statement
branches: retail has rows at the test (+0x140) and at each arm (+0x150, +0x170),
but none at the `b` over the second arm (+0x168), where a closing brace or a
cuddled `} else {` adds one. The water texture's six format fields are set
through `SetWaterTexDesc`, a file-local inline whose name is ours: retail's row at
+0xe30 covers all six stores, through +0xe68. The VRAM position pair sits on one
line (row +0xe6c covering the store at +0xe78), and the chunk is created with
`texChunk = texc = new ccTexChunk(...)`, so retail's row at +0xe80 covers the
`texChunk` store at +0xebc. All 124 retail row addresses match.
`ROOTTOWN02::~ROOTTOWN02` writes its cloud and water-animation deletion loops on
one line each, with no rows at the deletes (+0x8c, +0xc0) or the loop ends
(+0xa4, +0xd8). All 11 retail row addresses match; only line-table sections
change.

`ROOTTOWN01::ROOTTOWN01` uses the same layout: two-line crisis-stream branches
(rows at the test +0x134 and the arms +0x144 and +0x164, none at the `b` at
+0x15c), its own file-local `SetWaterTexDesc` (name ours; retail's row at +0x774
covers the six format stores through +0x7ac), the VRAM position pair on one
line (row +0x7b0 covering +0x7bc) and `texChunk = texc = new ccTexChunk(...)`
(row +0x7c4 covering the `texChunk` store at +0x800). All 112 retail row
addresses match. `ROOTTOWN01::~ROOTTOWN01` writes its water-animation deletion
loop on one line, with no rows at the delete (+0x3c) or the loop end (+0x54).
All five retail row addresses match; only line-table sections change.

`ROOTTOWN03::ROOTTOWN03` uses the same layout: two-line crisis-stream branches
(rows at the test +0x168 and the arms +0x178 and +0x198, none at the `b` at
+0x190), its own file-local `SetWaterTexDesc` (name ours; retail's row at +0xd60
covers the six format stores through +0xd98), the VRAM position pair on one
line (row +0xd9c covering +0xda8) and `texChunk = texc = new ccTexChunk(...)`
(row +0xdb0 covering the `texChunk` store at +0xdec). All 117 retail row
addresses match; only line-table sections change.
`AIRSHIP::Move` keeps its six end-of-turn rotation stores and the turn wrap with
their guards on one line (no rows at +0xcc, +0x100, +0x13c, +0x178, +0x1ac,
+0x1e8 or +0x4f4). Both smoke countdowns cuddle `} else smokeSleep--;`: retail's
rows at the `b` over the `else` (+0x46c, +0x884) cover the decrements (+0x474,
+0x88c), which have no rows of their own. The second one ends the function, so
it needs no `return`. All 117 retail row addresses match; only line-table
sections change.

`DelAreaCode` tests each entry through the array and takes `ent` only inside
the match block. The optimizer does not unify an explicitly taken address with
the address of a member access, and a pointer assigned and used within one
block is folded into its stores, so no element address is kept in a register
and `ent` has none, as retail records. Taking the pointer at the top of the
loop keeps it live across the tests and costs one instruction.

The manager, chat/message pointers, and gate-hack flag are source-owned small
BSS in retail order. `Execute`'s literals and shared switch tables are
emitted by the compiler with its C++ body.
The shared `namemsg.h` header, also used by matched desktop siblings, owns the message
strings, small-data pointers, writable message arrays, and static initializer.
The marker, event, and two event-message pointer tables are source-owned
writable data in retail order. The marker table keeps its native
local linkage and owns its marker-name string literals. The final event
table entry points 50 records into `eventTblM`, using the recovered record
type rather than a byte offset. The camera, hold, and event threads own their
name literals, and the jump tables of gimmick registration, the registration
manager, `SetCurrentOpen`, and `CheckOpen` are emitted by the compiled
functions. The native shift verifier checks the linked overlay and cross-image
references at their relocation sites, including the VU entries.

The event-position and event-point insertion loops leave through `break`,
which preserves their trailing branch target. Both camera controllers test
the interpolation rate directly; an explicit comparison against `0.0f`
changes the second test's floating-point register assignment.

The AI uses the recovered `source/personal.h` declarations. The unit's local
merchant and town-NPC views retain the full field layouts shared with matched
`merchan` and `rtownnpc` code and retail DWARF: the town NPC embeds the
existing `ccNavi` and the two-short `ccRtpcGroup`, and size checks hold the
native `0x210` and `0x2f0` layouts. The shared event and menu declarations are
scoped to this unit. `SetEnablePhase` is an inferred inline API.

The menu ban/clear wrappers use small field-specific inline setters, following
matched boss and item-use siblings. Main's symbol-name TSV maps 55 previously
anonymous call targets to their GCMN owners, checked against the callee names
and retail function addresses.
The standard link staging resolves these aliases to visible definitions
without fixed-address imports, which also removes call-name-only differences
from compiler comparisons of the event manager drafts.

Regular gimmick registration leaves its nested field-type switch through
`break`, preserving the shared exit without a redundant default return.
Regular NPC registration also dispatches through a switch on the area; an
early-return spelling threads away the retail default branch.

The area-code check and enemy registration use the existing `GetServer`
accessor, as matched world-manager siblings do. Its inline boundary preserves
retail temporary lifetimes. Enemy registration's area cases appear in the
order zero, one, two; a separate switch handles the 255 enemy-rank sentinel.

`CheckCurrentOpen` uses the existing scene accessors, plus `GameStatus` and
`EventStatus` inline APIs from matched desktop-menu and accessory siblings.
It forms the scene pointer after counting the active condition. The inferred
`CheckEventFlag` helper follows `CheckPartyMemberFlag` and preserves the full
64-bit event mask. The flag-number temporary is reused for the later
event-status read.

`CamzMovMain` retains the rate across vector calls, as the native saved float
and typed pseudocode require. The cache's local name is inferred; retail DWARF
lists only `lper` and the scratch pointer, so an original inline parameter may
have supplied it. Speed types zero and one share the linear movement arm.

`eventSub` and `ccEventFlagSet` leave through separate early returns, which
retail's exit branches show by landing after the loop's alignment pad instead
of on it. Their table walk tests the terminator as the else of an empty arm,
`if (*eot != -1) { } else { break; }`: retail branches over a separate jump
there, and every other spelling of the test folds the two into one branch.

The hold thread uses the `GetParam` inline from matched audio and stream-demo
siblings and an inferred `BossEntry` field accessor. Main's player-work
references retain the retail relocations to GCMN's BSS owner throughout the
compiled event manager. The target predicate uses the shared
`gamectrl.h` declaration with its recovered unsigned-byte return type.

`CamzInpMain` clamps the first interval's index to 0 and indexes from it like
the other intervals; the shared input-point addresses are compiler temporaries,
which DWARF does not record.
The operation-mask helpers select between signed-byte range bounds before
promoting to their recorded `int` locals. Those constant declarations and names
are inferred from the native narrowing; the constants emit no data storage.

`ccBossKyvia01::LightAtk` writes each beam's Catmull-Rom evaluation as its own call;
MWCC does not unroll the three-beam loop retail shows. The spline inline's zero-time
fallback reads `*base` (`&Btime`) in its branch, which leaves the dead `c.eq.s` on the
`Btime` calls. A member `Spline` declaration also matches kyvia01 and kyvia02, but in
kyvia03 it moves `ThunderDmg`'s float-argument copies, so the inline is file-static.
`effEvolvePG` and `ccEffect::InitEffect` matched once the copy went through a
value-parameter inline and the vector clears used `ZeroVector`.

`ccStartEvent` uses the existing `SaveOf` accessor for saved-state updates,
following the matched BBS controller. Its inline boundary preserves the native
temporary lifetimes in the clear-count loop and crisis flag write.

Random NPC registration uses an inferred indexed `SetRegistNpc` setter; the
inline boundary preserves the manager/value evaluation order for both clearing
slots and storing a selected NPC.

The registration manager uses inferred indexed event-record accessors and a
registration-count updater. The monster code is read inside each type branch,
retaining the native load position. The final count update consumes the SPC
count before reading the event manager count, as in the native code.

The entry manager uses the matched SPC registry-ID accessor and the town-marker
lookup pattern shared by dog, personal, and breeding code. Its typed marker
lookup returns a position/rotation chunk. Event-position access and entry-type
and boss-ID setters are inferred APIs. Enemy setup clears
`ccEntryParam::param[2]`, and monster entry tests the unused sentinel before
accepting types zero or one.

The operation check uses the existing `ccChar::GetBaseParam` inline from matched
player, personal, and SPC code, together with an inferred indexed target
accessor; both inline boundaries are needed to preserve the native
base-parameter and loop-index temporary lifetimes.

`SetCurrentOpen` starts its cursor at `tbl + 1` and advances from each typed
record with `eos + 1`. Assigning then incrementing the original cursor coalesces
it with the argument; advancing the short cursor by `sizeof` instead of the
record pointer also changes the native cursor source register.

`CheckOpen`, the condition reader, uses the game-scene, event-status, and flag
accessors from `CheckCurrentOpen`, the `SaveOf` and `BbsFlag` inline APIs from
the matched BBS controller for its BBS state check, and the shared mail-status,
marker, registry-ID, base-parameter, party-flag, and item-list APIs. News,
party-count, friendship, and remaining party-mask readers are inferred
counterparts. The inferred `TargetTypeOf` and `OperateExceptOf` readers promote
script fields without adding named caches. Item counts are explicitly promoted to
`int` at their comparisons. The root `i` first holds the phase and is reused by
the point, target, active-object, and item scans; only the
marker and party scans retain separate indices. Point and position scans use
inferred indexed record accessors, following the matched entry manager; their
returned pointer aliases retain the retail local debug locations. The inferred
phase reader keeps its result's inline lifetime, following the game-status
reader. Party member IDs and important-item lists use inferred counterparts of
the existing party-member and item-list accessors. The friendship reader binds
its saved character record as in the matched friendship updater. All 78 local
names, declaration order, and recorded locations agree with retail.
Its distance comparison cases appear in order zero, two, one. The second case
uses `!(bounds < dist)`, preserving the native unordered result. Important-item
presence leaves the condition case directly, and `ccCheckActiveObject() == 0`
retains the native byte mask. Item scans advance the inventory pointer before
the loop index. Important items use indexed list access in both presence and
amount checks, keeping the list base independent of the cached item address.

The event thread uses inferred operation/area reset and party-time update
inlines. The time updater reads the frame rate internally, keeping its
saved-data receiver across that call and preserving the native cap. The thread
reuses its recorded `grp` variable across the group ranges, and its phase
writes use `SetEnablePhase`.

The information display reuses its recorded `i` for the phase and game status
before the display loops. It uses `GameStatus`, the BBS frame-forwarding pattern,
and an inferred desktop-menu external-flag setter. Its frame setup matches in
both linked-source comparisons.

The camera, `CamCtrl`, includes the explicit direct-position case in
its orbit switch, retaining retail's jump table. Its inferred three-component
divider captures each rate once, and its inferred angle-delta writer wraps
pitch and yaw before interpolation; these boundaries account for the absent
caller caches. All 18 local names, declaration order, and recorded locations
agree with retail, while the angle-temporary scopes remain inferred.
Directional pad input accumulates into the short `pow`, and vertical rotation
is assigned to the recorded short `r` before subtracting power. The enemy lookup
uses the shared `GetBaseParam` API. Its standalone body is exact; its expansion
in the camera shares a base-pointer load that retail repeats.

The standalone enemy lookup already shares that base pointer before the
machine-level local CSE passes. The camera expansion still has both loads at
that stage: its first local CSE pass replaces the second with a copy, and the
second pass can do the same when the first is skipped. Disabling both restores
the load but loses other required optimizations. Setting the second load's
internal `0x80` flag to bypass CSE gives the exact camera body under the
debugger, which is diagnostic only. The retail records for `ccChar::base`,
`ccCharBaseParam::type`, and `id` have no volatile qualifiers, so what is
missing is a CSE eligibility boundary, which is not yet recovered. Until it is,
the camera calls a `CamGetEnemy` copy of the lookup whose id test reads the base
pointer through a `volatile` view (`FAKEMATCH`), which keeps the second load.

The command executor, `Execute`, links from source. Its registry searches read
characters through an inferred `RegistryCharOf(&ccSpcManager, i)` accessor,
which merges `ch` into the inline's
low-numbered result node and gives retail's `i`/`ch`/`eos` coloring; party, save-data,
menu and AI stores go through small setters as their matched callers do. Retail
records no `m0`-`m2` in cases 8 and 9, and its stack homes follow inline creation
order, so their displays are inlines (`ShowInfo8`, and `ShowInfo9` one level deeper
through a labeled `FAKEMATCH` wrapper). The ten flashes call
`EntryFlash` with its default rectangle, and message
changes go through an inferred `ChangeMessage` forwarder. Case 9's frame call loads
`x`, `w`, `cx`, `sx` first, as its list states.
The executor uses the shared
saved-state, marker, registry, and character accessors used by matched siblings.
It and the camera read party
characters through `ccParty::GetMemberChar`, whose
inline boundary preserves the direct load into a saved register when a
movement command uses a negative member reference. Field and dungeon marker
lookups use `GetChunk`, following the matched area and town helper; the battle
reset uses the shared `ccGame::SetInBattleDist` inline already used by enemy
code; menu forbid, target, panel, and map writes use the setters proven in
`MenuBan` and `MenuClr`; the hold and staff-roll threads use the shared
parameter setters and reader; and the desktop-list checks use the matched
access and audio readers, keeping their signed quotient and remainder
calculations separate from the write. The executor also shares the event
thread's inferred state-clearing helpers. These shared
boundaries preserve the generated instructions.

Its own inferred helpers are an event-status writer with integer arguments
beside the shared reader, a party-call clear helper, an integer-rate color
setter shared with the Piros updates, and save-data setters for the word and
desktop reward bits, which keep the save-data receiver ahead of the index
arithmetic as retail does. The item and general menu commands share
`RequestMenu`, following the matched callers' request, mode, and first-time
stores; each command retains its own wait behavior. The indexed
`ChangeInfoInstant`, used by three script paths, follows the matched
`ChangeEpitaph` inline: change the message, then clear its window status and
alpha through the same receiver. The info-message commands read their lines
through `MessageLineOrNull`, which binds the message record before loading its
string pointer and retains the empty-line handling from matched `useitem`
code.

Informational-message mode checks examine the low byte, as the native loads
do. Target removal uses an ordered conditional chain rather than switch
dispatch. Invalid event flags, failed entries, and invalid field markers
retain the native `sw zero, 0(zero)` fault followed by its `nop`, using the
same assembly form as matched assertion helpers. The group-flag command
preserves the incoming integer group when its script group is negative. The
book and Piros message paths select the message table first, then compute the
row once after the parody branch. Message-table selection keeps the
conditional row pointer inside its expression, then indexes the selected
group, so the recorded `sm` needs no separate named table pointer in each
message path. The book camera starts inside the successful-input branch of the
wait loop before leaving that loop. Typed script records advance with
`eos + 1`, following matched `SetCurrentOpen`. The item-grant command includes
the lookup in the grant condition before falling back to saved inventory. The
virus command uses `ccEvVirus` and the last-town command `ccEvTown`; both
records contain the native single short.

The fixed-color command converts the script's short rate to float and back to
integer before packing the color, matching retail's conversion call; the root
`ret` carries that result. Adding the conversion restores the native operation
but also changes register allocation elsewhere in the executor.

The executor tests its execution level with `lv > 1`, following the positive
level-test form used by `CheckOpen`. This has the same signed boundary as
`lv >= 2`, but the two forms can allocate different registers in MWCC even
when their branch instructions agree.

All 359 recorded caller locals retain their names, types, and declaration order.
The six inferred `m0`/`m1`/`m2` line caches live inside `ShowInfo8` and `ShowInfo9`;
their matching constraints are described above. The root `i` serves the message
commands, party removal, call-mask clearing, party saving, the SPC color set and clear
commands, and the registry and target-deletion searches; all-party loops use
`j`. Message commands also reuse the root `ret` and preserve the recorded
desktop-menu type and request caches, and book-camera messages reuse `sm` for
their selected message row before choosing the normal or alternate message
index. The SPC action, boot-parameter, and command-entry paths retain their
recorded `code` locals in the all-party and selected-party branches; the
action command shares one `ch` across its direct, all-party, and
selected-party paths and initializes it before testing the script's character
code. Gate-mark commands retain `EVENTAREA_INFO* info`, the item grant
`ccChar* spc`, marker searches `ccEvPos* ep`, and the sound-control pointer
`snd`. Status arithmetic, fades, dungeon marker selection, and volume-gated
mail retain `num`, `fd`, `fn`, `dn`, and `vol`.

NPC rotation commands retain the generic `ccChar* ch`, with a separate
`ccEntryObj* lo` for object rotation fields and an integer `p` for the
promoted change value. Color commands retain the generic `ccChar*` too.
Enemy positioning and condition application also retain it, and the alternate
party-position command retains `ccSpcChar*`, like its marker counterpart;
those three types leave the instructions unchanged. Movement and rotation
commands use the recorded `tch`, `pos`, `post`, `rot`, `td`, and `dirc`
locals, and both character-relative movement paths use the `post` vector,
which the NPC path creates after finding its target. Piros coloring shares one
`cnt` across its four repeated pulses, with the four outer `i` scopes and ten
inner `j` scopes retained.

The five camera-control commands declare their `lzp` and optional `lvec`
before the command record, rather than inside the execution-level test.
Camera-path setup retains `lzp` as it switches between the view and camera
paths and uses `lvec` for its temporary vector. Camera target lookups declare
`ch` before their type mask, the midpoint camera command declares its `pos`
vector before both, and boss-smoke creation retains its parameter object
across the lookup and optional creation branch; these three declaration
orders leave the instructions unchanged. Radiator creation initializes its
character pointer and declares its parameter object before reading the script
record. Retail's executor debug information flattens its locals into one
lexical block, so declaration ordering alone does not establish the remaining
camera case scopes.
