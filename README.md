# .hack//Infection

Matching decompilation of the USA PlayStation 2 release, **SLUS_202.67**.
Matching work continues on the `infection` branch.
The build links the main image and four overlays in one MWLD invocation. All five
load images and their Metrowerks function catalogs match the USA release byte for byte.

- [Build instructions](docs/build.md)
- [Decompilation notes](docs/decompilation.md)
- [Asset formats](docs/assets.md)

The build uses Splat, Ninja, MWCC, EE GCC, mwccgap, and MWLD, with objdiff and asm-differ for code comparisons.

| Image | Matched source bytes | Total code bytes | Source matched |
| --- | ---: | ---: | ---: |
| Main | 879,628 | 879,628 | 100% |
| GCMN | 1,888,136 | 1,888,136 | 100% |
| DEMO | 53,248 | 53,248 | 100% |
| DESKTOP | 108,672 | 108,672 | 100% |
| TOPPAGE | 16,300 | 16,300 | 100% |
| **Total** | **2,945,984** | **2,945,984** | **100%** |

Code progress includes libraries and excludes assembly fallbacks; it does not measure data reconstruction. Initializer code is verified separately and excluded from these totals.
All 5,228 C and C++ functions score 100% in objdiff's compiler-only fuzzy report.
Direct object diffs also compare relocation target names.

The linked data bytes match retail in all five images. Objdiff compares 418
units, including 54 data-only units, and reports 28 linker alignment gaps.
It gives exact section credit for 1,918,032 of 2,974,264 data bytes. A
relocatable link that applies the compiler's section alignments raises this
to 2,246,508 bytes. The per-unit matched code totals are identical in both reports.
For example, Splat names two anonymous constants in the `scalbn` reference
object. All 48 bytes of that section match retail, but objdiff gives it no
section credit.

Across all 403 C and C++ inputs, 28,029 initialized data fragments survive the
native link. All 2,050,832 bytes match both the compiler outputs and the retail
images after applying their 42,245 pointer relocations. Separately, 520
uninitialized fragments occupy 774,834 bytes, and `errno` occupies another
four bytes of COMMON storage. All 577 storage symbols match retail in address,
size field, binding and type. One private compiler number differs.
All 5,114 other named object symbols in the load images match in name,
address, size, binding, type and visibility.
Run `python tools/verify_data.py --list` after a native
build to see the remaining names and attributes.

The linker emits all 4,612 compilation units and 4,397 line tables in retail order.
With the January 2002 MWLD, all four overlay debug records match in size,
attribute order and form. All 3,283 member references identify the original
compilation units in order.
All 4,396 function units have their original paths and PC ranges. Decomp-toolkit
renders 4,392 identically. Direct comparison of the DWARF attributes agrees
after resolving references. All 4,396 stack-restore records match, including
where the attribute is absent. All 4,396 global-reference lists match in order.
Four function records differ in one local each.

| Function | Local | Retail DWARF | Build DWARF |
| --- | --- | --- | --- |
| `Audio_control::SimplePlayStream` | `tsmStrm` | `$v0` | `$s2` |
| `BOOK::Disp03` | `message` | Absent | `$s1` |
| `BOOK::Disp04` | `message` | Absent | `$s1` |
| `ccAI::ActInDungeon` | `bp` | `$s1` | `$v0` |

The ELF symbol table places all 5,411 named functions in the original image,
at the original address and size. All have the retail binding and visibility.
With the January linker, all 5,411 also retain their retail names. The `ccKanji`
constructors in DEMO and DESKTOP share their retail name, and each overlay
calls its own copy.
The twelve newlib string and memory routines also reproduce all 78 local branch
labels at their retail addresses. Four of those objects also match the complete
SDK 2.4.2 archive members, totaling 7,558 bytes. The retail ELF and the January build each
contain 969 named untyped symbols in allocated sections. Of these, 961 match
in image, address, size, name, binding and visibility. Eight VU source
locations account for the remaining names.

All 23,104 compiler-generated literal objects have their retail addresses and sizes.
23,097 also have their original compiler numbers. The remaining seven literal-name
differences belong to the January iostream profile. With the
original librarian, all nine reconstructed Metrowerks runtime objects reproduce
their complete period archive members, totaling 49,496 bytes. These include both
exception handlers, RTTI, the array routines and the static initializer and
destructor chains. Twenty-nine Sony SDK objects also match their complete
archive members, including ECOFF debug data, for another 162,711 bytes.
Built at the SDK's recorded working directory, the EE GCC runtime source reproduces
19 floating-point and nine integer archive members in full, totaling 152,396 bytes.
The tenth integer member, `__fixsfdi`, matches all 68 instruction bytes and all
7,440 ECOFF bytes. Its assembler omits an empty relocation section, making the
object 52 bytes smaller than the SDK member.
All 7,917 file-scope variables have their retail names, types, linkage and storage,
and all 215 files emit them in retail order. MSL's
iostream has all 153 retail types and emits all 63 file-scope variables,
including RTTI and vtables, in retail order. Of its 153 types, 54 retain
their relative order by signature and 41 by complete definition. Of the 52
types identified by the variables that use them, 14 retain their relative
order. All 120 named class, struct, union and
enum definitions in that file also match. Against the period MSL archive, the compiler emits
all 146 function debug records with their original source paths. Of those, 137
match in every attribute after resolving references. Machine code and
relocations match for 140 of 163 functions in `.text` and for the separate
initializer in `.init`. Of the archive's 146 line tables, 107 match every row
address and 73 also match every column and relative source line.
Every file-scope type reference maps to its retail counterpart when
the comparison ignores type emission order and the compiler's numbering of
anonymous types.

All 26,494 named class, struct, union and enum definitions in the 213 game and
engine files match, including repeated names, member types and layouts. All 213
files reproduce every file-scope type and variable, including which entries
share a type reference, under the same comparison. Six files keep retail's 14
unreferenced array types through locals of `DroppedArrays` stand-ins that the
link removes. Thirteen files, including the fountain, item,
level-up, party-chat and both mail tables, emit every type in retail order with the same
references between entries. Across the 213 files, 9,562 of 50,846 type entries
retain their relative order, measured by the longest common subsequence per file.
Comparing the full definitions of the types they reference gives 9,534 of
50,846 in order, with 1,547 definitions at their original position in the file.
Each comparison counts duplicate declarations separately.
When each type is identified by the file variables that refer to it, 2,139 of
the 6,121 directly referenced types retain their relative order. This comparison
distinguishes arrays with identical bounds and elements used by different variables.
Across all 215 files, the same declaration mappings preserve all 18,062 retail
references from functions to file-scope types and variables. Two extra references
come from a reconstructed message-slot local in each of the character and monster
book displays.
`AIRSHIP::AIRSHIP` reproduces the source coordinates of all 26 retained real rows;
one row between its fourth marker lookup and vector copy remains missing.

`ccGimSymbol::setFire` reproduces all 21 retained real rows with no extra rows;
one inner-loop exit row remains missing.

`ccMerchan::main` reproduces 20 of 21 real rows exactly, with no extra rows;
its remaining NPC dispatch row starts four bytes early.

`ccGimIdol::ccGimIdol` reproduces its complete retail line table and function
attributes using the same base-parameter API sequence as the matched symbol constructor.
All four owned `gmidol.cpp` line tables and function attributes now match retail exactly.

`ccChatMsg::Disp` reproduces all 37 retained real rows with no extras;
one row within the party-member comparison remains missing.

All eight owned `town01.cpp` line tables and function attributes now match
retail exactly. All 16 native functions in the unit remain exact.

All 13 owned `fobject.cpp` line tables and function attributes now match retail
exactly, retaining all 13 native matches in the unit.

`ccThStaffRollLine::StopChar` reproduces all 15 real row addresses;
13 rows have exact source coordinates, and two remain one line late.

All 24 owned `stfroll.cpp` line tables have exact row addresses, and all function
attributes match. Twenty-three tables are byte-exact, including the controller constructor,
`ChangePage`, `DrawBackShadow` and `ccThStaffRoll`.

All 29 owned `boss06.cpp` line tables and function attributes match retail
exactly. All 29 native functions remain exact.

Thirty-one of the 32 owned `boss07.cpp` line tables are byte-exact, and all
function attributes match. The spike callback retains two extra rows;
all 32 native functions remain exact.

All eight owned `BreakMirror.cpp` line tables and function attributes match
retail exactly, retaining all eight native matches.

All 41 owned `boss08.cpp` line tables and function attributes match retail
exactly. All 41 native functions remain exact.

`ccMenuWindow::DispLine` reproduces all 140 real rows and its complete retail
line table exactly.

`ccSkill::UpheavalSystem` reproduces all 72 retained real rows at their
retail source coordinates. Seven rows inside the generator-index helper
remain missing. All 54 native functions and owned function attributes match;
53 of the 54 owned `skill.cpp` tables are byte-exact.

`ccFacePanel::Draw` reproduces all 79 retained real rows at their retail
source coordinates. The call row at `+0x50` (source line 1681) remains missing.
All 30 native `menuwin.cpp` functions and owned function attributes match;
29 of its 30 owned line tables are byte-exact.

`ccScFade::SendPacket` reproduces all 104 retained real rows at their retail
source coordinates. Its line-193 row starts four bytes late, at `+0x478`
instead of `+0x474`; native code and function attributes remain exact.

`FIELD::SetSmallMESH` reproduces all six retained real rows at their retail
source coordinates; sixteen rows inside the mesh-height helper expansions
remain missing. Native code and function attributes remain exact.

All 62 owned `enesub.cpp` line tables and function attributes match retail
exactly. All 63 native functions remain exact.

All seventeen owned `pgrider.cpp` line tables and function attributes match
retail exactly. All seventeen native functions remain exact.

All eleven owned `mcard.cpp` line tables and function attributes match retail
exactly. All eleven native functions remain exact.

All 22 owned `audio.cpp` line tables match retail exactly. All 22 native
functions remain exact; the existing `SimplePlayStream` local-register
attribute difference remains.

All 16 owned `filelib.cpp` line tables and function attributes match retail
exactly. All 16 native functions remain exact.

All 29 owned `camera.cpp` line tables and function attributes match retail
exactly. All 29 native functions remain exact.

All 55 native `sndlib.cpp` functions and their function attributes remain exact.
Its `ccSeSetParamPC` now reproduces all twelve retained source rows; seven rows
inside the note-selection helper remain missing. `calcVel` reproduces all fourteen
retained rows and has no extra rows; its attenuation subtraction row remains missing.
Fifty-two of the unit's 55 owned line tables are byte-exact.

All 34 owned `mother.cpp` line tables and function attributes now match retail
exactly. All 34 native functions remain exact, including all 117 source rows in
`ccSetupGameCtrl`.

All fourteen owned `sprite.cpp` line tables match retail byte for byte,
including all 328 source rows in `ccSprite::MakePacketStr`. All fourteen
native functions and their function attributes remain exact.

Twenty-six of the 27 owned `libhit.cpp` line tables match retail byte for byte,
including all 69 rows in `collisionLM`. `collisionQM` reproduces all 141 retained
rows with none extra; three edge-test rows remain missing. All 27 native functions
and their function attributes remain exact.

All row addresses agree in 4,201 of 4,397 line tables. Of those, 4,190 also
reproduce every column and the spacing between source lines, and 4,187 match
byte for byte. Bare `#line` directives between functions put those functions at
their retail source lines, and blank lines inside bodies stand in for retail's
removed comments and code. Statements that share a retail row share a line, and
conditions and chained assignments that span several retail rows are written as
nested `if` blocks and separate assignments. Three tables differ only in their absolute source lines, and eleven more in
line spacing. The other 196 lack 1,018 retail rows and have 63 extra rows.
`boss08_b.cpp` reproduces all 38 retail line tables byte for byte, with every
associated function attribute matching.
`boss02.cpp` likewise reproduces all 54 owned retail line tables byte for byte,
with every associated function attribute matching.
`boss03.cpp` reproduces 73 of its 75 owned retail line tables byte for byte;
all associated function attributes match. `CheckEpitaph` and `InitAtOnce`
retain one extra and one missing row, respectively.
`ccLeafMark::InitAtOnce` reproduces all 16 retained rows at their retail source
lines; the second pause-store row at `+0x16C` remains missing.
`loadCheck` reproduces every retail row's source line and column, with one
extra outer-loop increment row at `+0xC8`.
`tobjSeLoop` reproduces all 26 retained retail rows with no extra rows;
the attenuation subtraction row at `+0xEC` remains missing.
`ccVoiceRequest` reproduces all 182 retail row addresses with separate
request-pointer and offset guards; source-line spacing still differs.
`ccBossEffStarDustFlash::_Concentrate` reproduces all 36 retail row addresses;
only the status increment at `+0x20C` is one source line late.
`ccBossEffIceBreak::Draw` reproduces all 36 retail row addresses; four
source rows remain one line late around the flash compiler-state pragmas.
`ccBoss08Seed::Main` reproduces all 43 retained retail rows, with one extra
epilogue row at `+0x344`.
`ccBoss08_c::OnThinkTeraLaser` reproduces all 204 retained rows with no extra
rows; the frame-15 comparison row at `+0x878` remains missing.
`ccPGuso::evoActChibi2` reproduces all 33 source-line/column pairs; one frame-test
row starts at `+0x1E0` instead of retail's `+0x1E8`.
All 43 owned `book.cpp` line tables now match retail byte for byte, including
all 93 source rows in `SetCharInfo`. All 43 native functions remain exact;
the existing `Disp03` and `Disp04` local-register differences remain.

All eight Ryu Book displays reproduce every retail row address and column in
order, covering 1,033 rows.
All seven Ryu Book selection handlers reproduce their 208 retail row addresses.
`ccAI::CheckHealParty` retains all 49 retail row addresses, with three extra party/skill traversal and skill-presence rows.
`ccAI::HealSPC` retains all 50 retail row addresses, with one extra party-loop increment row.
`ccAI::SearchTargetNear` retains all 64 retail row addresses, with three extra position-update and list-root-check rows.
`ccAI::CountTargetInArea` retains all 58 retail row addresses, with two extra position-update and root-null-check rows.
`ccAI::SearchDebuffUnusedEnemy` retains 30 of 31 retail row addresses, with two extra position-update and traversal-guard rows.
`ccAI::SearchBuffUnusedFellow` retains 31 of 32 retail row addresses, with the same two extra rows.
`ccAI::FollowTarget` retains all 63 retail row addresses, with one extra territory-distance call row.
`ccAI::ResurrectSPC` retains all 33 retail row addresses, with one extra delegation-return row.
`ccAISystem::SendMessage` retains all 34 retail row addresses, with one extra sender-load row.
`ccAI::ChatMessageDamage` retains all 25 retail row addresses, with one extra low-HP threshold-transition row.
`ccAI::SearchItemListByDebuff` retains 11 of 12 retail row addresses, with one extra category-shift row.
`ccAI::SearchItemListByBuff` retains 13 of 14 retail row addresses, with one extra category-shift row.
`ccAI::SearchItemListByMagicAttack` retains 11 of 12 retail row addresses, with two extra category-shift and branch rows.
`ccSkill::UpheavalSystem` retains 73 of 80 retail row addresses, with none extra.
`ccSkill::SummonsSystem` retains all 94 retail rows, with two extra sound-switch break rows.
`ccSoundRpc` retains all 43 retail row addresses, with one extra at its standby call.
`ccObjPartCreate0580::Ctrl` retains all 44 retail rows, with one extra at the lifetime comparison.
`ccRegisterDifficultyEnemy` retains 30 of 31 retail row addresses, with none extra.
`ccBoss04::OnThinkEscape` retains all 23 retail row addresses, with one extra angle-branch row.
`ccBossEffMeteoSworm` construction retains all 46 retail rows, with one extra light-range row.
`ccBossEffStarDustFlash::_Concentrate` retains all 37 retail rows, with three extra distance-branch and effect-parameter rows.
`ccBossEffStarDustFlash::_Generate` retains all 74 retail rows, with one extra completion-check row.
The `ccDrawEnv` constructor retains all four retail rows, with one extra initialization row.
`CLOUD::Move` retains all thirty-one retail rows, with one extra terrain-assignment row.
`ccNaviSearchNearLandmarkN` retains all twenty-five retail rows, with one extra loop-body row.
`ccMatchStr2` retains all twelve retail rows, with one extra loop-boundary row.
`ccBoss03::Main` retains all nine retail rows, with one extra clamp-test row.
Run `python tools/compare_debug.py --detail --list` to see the differing
function declarations and register locations alongside the `.debug` and `.line` counts.

The five linked relocation tables reproduce all 125,833 retail entries in their
original order, including each site's address and relocation type.
All 125,789 sites with defined retail targets reference the same section and
symbol base address. The remaining 44 references encode 22 instruction pairs.
Each pair resolves to the original target offset in the assembled VU program.
Every target also has the retail size, binding, type and visibility. At
89,490 sites the target name agrees exactly. The remaining 36,343 names
differ only in a compiler-assigned number.
Startup loads its stack address, stack size and heap size from the linker.
The native and GNU builds pass the configured values to the EE kernel.
Both linkers use `_align_segment` for the segment ends and place `end` and
`_end` together at the start of the heap. The January ELF reproduces all 30
named undefined entries in the retail symbol table.
The ELF's complete 24-byte MIPS register-information record matches retail.
It includes the kernel exception handler's use of `$k0`, all 32 floating-point
registers and the linked value of `_gp`. MWLD obtains the high floating-point
registers from the EE GCC 2.96 support library.
Run `python tools/verify_shift.py --delta 0x8000` to
repeat a native shift. Gaps of 128 bytes, 32 KiB and 64 KiB pass every site,
including the ten VU relocations. A separate 16-byte relink passes all five
images and their debug records as alignment moves different inputs by 16, 64
and 128 bytes. Moving SDK data independently also resolves all eight tested addresses
from the original consumer objects.

Relinking the same 425 objects and support library with main based at `0xF8000`, `0x108000` and
`0x200000` also moves startup and the ELF entry point. Run
`python tools/verify_shift.py --base 0x108000` to repeat this check.
All 125,833 relocation sites, the
ELF and four overlay headers, all five function catalogs and all 4,397 line
tables follow the new addresses. The verifier also checks every native symbol
record. The link maps were checked at both higher bases.

Each overlay also passes an independent relink with its load address fixed.
Growing TOPPAGE, DEMO or GCMN by 128 bytes, or DESKTOP by 256 bytes, preserves
all five images after accounting for the expected address changes. In each
case all 125,833 relocations and all 4,397 line tables follow their owning
images, including references between overlays that share an address range.
Growing all four overlays in one link also passes. TOPPAGE grows by 128
bytes, DESKTOP by 256, DEMO by 384 and GCMN by 512. The heap moves from
`0x730600` to `0x730800`. All six ELF program headers, 35,383 symbols,
125,833 relocations and 136,901 source-line entries follow the new layout.

Hand-written assembly is excluded from both columns. That is 6,708 bytes of main's code: the game's native assembly (crt0, the kernel syscall gates in `klib.s`, and the TLB and debug exception entries; 3,212 bytes) and newlib's R5900 `mem*` and `str*` routines, linked from their original assembly sources (3,496 bytes). objdiff's own report counts them: it gives main 883,124 of 886,336 bytes, with only the native assembly unmatched.

The VU microcode is not EE code and is outside these totals: `src/system/ccInitDL.dsm` holds the VU0 and VU1 programs (15,872 bytes with their VIF and DMA framing), which the SDK's `ee-dvp-as` reassembles exactly.
