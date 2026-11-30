# Build, Architecture, and Verification

Follow the setup commands in [README.md](../README.md). `python configure.py` extracts the font images from `quarantine.iso` (via [tools/buildtools/extract_images.py](../tools/buildtools/extract_images.py) and [config/layout.toml](../config/layout.toml)) and generates `build.ninja` using Python stdlib only (no third-party Python packages required). Re-run `python configure.py` whenever [config/layout.toml](../config/layout.toml) or [configure.py](../configure.py) changes.

## Modern PS2SDK Toolchain

The `IMOQ` branch drops Metrowerks CodeWarrior matching in favor of the modern `ps2dev` v2.0.0 Emotion Engine toolchain installed locally by [tools/setup.py](../tools/setup.py) into `tools/toolchain/ps2dev/`:

- **C/C++ Compiler**: `mips64r5900el-ps2-elf-gcc` / `g++` 15.2.0 (`-O3 -std=gnu++20 -fno-exceptions -fno-rtti -EL -march=r5900 -mtune=r5900 -mabi=n32 -mhard-float -msingle-float -fno-pic -G0 -mno-check-zero-division -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -ffunction-sections -fdata-sections`)
- **Assembler & VU1 Microcode**: GNU Binutils 2.45.1 (`mips64r5900el-ps2-elf-as -call_nonpic`) and `dvp-as` 2.45.1 (produces bit-exact 15,120-byte VU1 microcode from `src/system/ccInitDL.dsm`)
- **Precompiled Headers**: `include/prefix.pch` and `include/prefix_libcc3d.pch` built as GCC `.gch`

## Modifying the game

- Item and equipment IDs are indexes into the arrays in [itemtbl_text.inc](../include/source/itemtbl_text.inc) and [equiptbl_text.inc](../include/source/equiptbl_text.inc). Append records to preserve existing save IDs. Both character bags and shared storage sort the same catalog entries. Key items use the 320 quantity slots in the retail save layout. Their menu tabs are defined in [itemtbl.cpp](../src/source/itemtbl.cpp).
- To ship an uncompressed CCS, list its source path in `game.standalone_ccs` in [layout.toml](../config/layout.toml), for example `standalone_ccs = ["mods/FOREST.CCS"]`. Request `{ 19, "FOREST.CCS" }` in the scene's `ccFileList`. Run `python configure.py` after changing the list, then `ninja iso`. The disc builder installs the file in `DATA/` and the verifier compares its bytes with the source.
- Cutscene IDs follow the order in [strtbl.cpp](../src/source/strtbl.cpp). Keep existing IDs stable when adding streams. Playback takes its part and preload counts from the scene data. Subtitle and sequence tables can omit a new stream's optional tracks.
- Party members other than Kite are rows in `fellowDefs` in [fellow.cpp](../src/source/fellow.cpp): model prefix, motion set and optional overrides. Per-character tables are sized by `imoq::kTotalCharacterCount` / `kPartyMemberCount` in [constants.h](../include/source/constants.h); changing either makes the compiler flag each table that needs a row.
- Bosses are rows in `bossDefs` in [boss.cpp](../src/source/boss.cpp). Effect, particle and skill tables are unsized, and their loops, address tables and range checks follow the table length.
- Animation slots, model bindings, material substitutions, chunk-search results, combat targets, town and area models/lights, field key objects and hit results grow with the loaded scene. Target menus scroll through the eligible actors eight rows at a time.
- Effects, particles, AI messages, delayed heals, damage numbers, dungeon room lights and drain rewards grow on demand. Pools whose elements the game points at use [imoq::BlockPool](../include/imoq/pool.h), which adds blocks without moving existing objects.
- Generated fields and dungeon floors size their grids at runtime from `imoq::kFieldChipGrid` and `imoq::kDungeonLayoutCells` ([constants.h](../include/source/constants.h)); wrapping, placement ranges, magic portal sectors and world extents follow. Field minimaps scale the field into the 80-texel height image of the field CCS. Dungeon minimaps size to the `TEX_xdsmap02` texture. Dungeons have at least `imoq::kDungeonFloors` floors and `kDungeonRoomsPerFloor` rooms per floor, more when an event dungeon's room data uses more; room models can place any number of objects.
- Character limits are named in constants.h: level cap, HP, SP, stat and per-hit damage caps, and experience per level. Level-ups, items, equipment sums and the party AI use them, and the HP/SP displays size their digits to the values (all are stored in signed shorts).
- Saves keep the retail `ccSaveData` layout and add per-slot extension files ([savext.h](../include/source/savext.h)) for keyword IDs past 480, event steps past 62, shared storage past 99 slots (`imoq::kSharedStorageSlots`), and IDs past the other fixed save tables (enemy kills, event flags and statuses, desktop unlocks, mail, news, BBS read states, key items, trade counts). Each slot's extension is one file, `dhextNN`, written after the base save. Retail-layout saves load with an empty extension; an extension file this build cannot read (damaged, or in another format version) fails the load instead of being discarded. Saves from earlier volumes load with exactly their own size. Backing up saves is left to the player, as with the original game.
- Text written into fixed buffers goes through `imoq::CopyText`, `AppendText` and `FormatText` in [text.h](../include/imoq/text.h), which truncate instead of overflowing.
- Engine-owned lists use the freestanding [imoq::Vector](../include/imoq/vector.h). Catalog accessors return `std::span`. Save records, CCS wire structures, disc sectors and DMA buffers retain their format and alignment requirements.

## Debug mode

`python configure.py --debug-mode` (then `ninja` / `ninja iso`) builds with `IMOQ_DEBUG_MODE` defined. This is a cheat build for testing progression; run `python configure.py` without the flag to go back to a normal build.

- Kite and the party deal 9999 damage with every hit on an enemy or boss, and take no HP or SP damage (`ccChar::EntryAffect` in [common.cpp](../src/source/common.cpp)).
- Enemies that can be protect broken break once Kite has the bracelet and the player is in control (not during events, text boxes or menus), and stay broken, so Data Drain is always available on them. This covers drainable field enemies and bosses whose protect is up ([common.cpp](../src/source/common.cpp), `ccChar::CalcReal`).
- Data Drain does not raise the bracelet's virus erosion (`ccSaveData::AddLvErosion` in [sdmng.cpp](../src/source/sdmng.cpp)). At full erosion a drain can roll a forced game over that wipes the save, and late areas where every fight is a Data Bug need more drains than normal kills can offset.
- Kite has the maximum 9,999,999 GP, and 99 of every Virus Core (A–Z) once Mia's gate hacking tutorial has started (Vol. 1 main event 18, messages `evMsgM118`, at Closed Oblivious Twin Hills; or a game started in a later volume); hacking a gate before then softlocks the tutorial. Both refill on a new game, on every load and when the gate hacking menu opens (`ccDebugRefill` in [sdmng.cpp](../src/source/sdmng.cpp)).

## Overlay & Memory Layout

[configure.py](../configure.py) generates a GNU LD linker script (`build/link.ld`) from [config/layout.toml](../config/layout.toml) that links the resident main program (`0x00100000`) and all four `MWo3` overlays (`GCMN.PRG`, `DEMO.PRG`, `DESKTOP.PRG`, `TOPPAGE.PRG`) in one pass at a shared overlay base address:

- `source/mpeg`, `source/stfroll`, and `source/srdata` reside in `main` so Vol. 1–3 staff rolls and Vol. 2–4 opening FMVs can play during Desktop-to-Desktop volume transitions without overlay conflicts.
- [tools/buildtools/extract_images.py](../tools/buildtools/extract_images.py) validates every `MWo3` header, writes `build/DATA/*.PRG`, strips overlay/DVP sections via `objcopy`, and outputs the single-`PT_LOAD` bootable PS2 ELF (`build/SLUS_205.64`, leaving ~25 MiB of free `ccHeap` out of 32 MiB EE RAM).

## 4-in-1 Super-ROM Content, Cutscene Banks, & LZ4-HC Compression

[tools/repack_assets.py](../tools/repack_assets.py) (with [tools/lz4_hc.c](../tools/lz4_hc.c)) and [tools/build_iso.py](../tools/build_iso.py) assemble the files of all four US discs plus `build/` into an ECMA-119 ISO9660 DVD-9 image (`build/IMOQ.iso`):

- **Cutscene streams at retail data rates**: cutscenes stream from disc while they play, and real hardware reading over USB (OPL on the PS2's USB 1.1 ports) sustains only about what retail needed (peak ~864 KB/s of playback, Outbreak's dual-audio `STR3E.BIN`). So every bank keeps retail's format and size per second:
  - Banks 0–5 (`ccCd->fpStreamP[0..5]`) are the retail files, byte for byte: Quarantine's `STRCMNE.BIN`, `STR1E.BIN`, `STR2E.BIN` (English Vol. 1/2), `STR4E.BIN`, `STRSUBE.BIN`, and Outbreak's dual-audio `STR3E.BIN`. Their catalog rows keep the retail offsets.
  - Banks 6 and 7 are the Japanese Vol. 1/2 cutscenes (`STREAM/STR1.BIN`, `STR2.BIN`), built by the repack: each is the English stream with its voice chunks replaced by Infection's/Mutation's (legacy 12-byte `0x2201` `CCSTRM_FSET_PCM` headers upgraded to the 16-byte `voice=0` format), gzipped like retail. `ccGetStreamData` picks `streamTblJp` for these streams when the voice setting is Japanese.
  - Muxing both languages into one stream doubled the voice data per frame (to ~1.19 MB/s), which played as noise during voiced lines and stalled the Data Drain animation on hardware; the verifier caps the Japanese banks' data rate.
  - All 16 event voice banks (`VOICE/EVVOL1..4{,S}.BIN` + `VOICE_E/EVVOL1..4{_E,SE}.BIN`) and all 4 opening FMVs (`PSS/OPENING{,2,3,4}.PSS`) are included.
- **LZ4 Frame compression for `DATA.BIN`**:
  - Every compressed entry in `DATA/DATA.BIN` (all 1,072 files) is recompressed with LZ4-HC into Standard LZ4 Frame (`0x184D2204`) using `32 KiB` (`0x8000`) independent blocks (matching `ccRingBufferTh::blockSize`) with uncompressed-block passthrough (`0x80000000`) for incompressible blocks. These files are loaded whole, not streamed during playback.
  - [src/system/ungzip.cpp](../src/system/ungzip.cpp) dispatches on magic bytes (`0x184D2204` → `DecodeLz4Frame()`, `0x1F8B` → gzip, used by the cutscene banks).
  - [config/retail_tables.json](../config/retail_tables.json) preserves the retail offset manifests so `ninja repack` is deterministic.
- **Seamless Progression & Saves**: `volumeNum` is mutable runtime state (`src/source/mother.cpp`) starting at Vol. 1 on a new game. Completing a volume's finale (`src/source/evmng.cpp`) runs its staff roll (`g_srDataGrpVol1` 28-page Infection roll for Vol. 1, 30-page Mutation/Outbreak rolls for Vol. 2–3, and 3D `ENDING.CCS` `ccStartStaffRoll4` for Vol. 4), prompts for Clear Save, converts the save in-place (`ccStartEventConvert` + `saveData->ConvGame`), plays the next volume's opening FMV, and transitions directly into the next volume's Desktop (`M202`/`M302`/`M402`). All four volumes share a single memory card directory (`/BASLUS-20564DOTHACK`), and loading any save automatically syncs `volumeNum` (and auto-converts Vol. 1–3 Clear Saves into the next volume).

## Verification

The host regression test exercises growth, aligned storage, save inventory ordering, and scenes beyond the retail lookup limits:

```sh
c++ -std=c++20 -O2 -iquote include tests/content.cpp -o /tmp/imoq-content-tests
/tmp/imoq-content-tests
```

To run the built ISO in PCSX2 (PINE enabled on port 28011, formatted card in port 1):

```sh
PCSX2_EXE=/path/to/pcsx2-qt.exe python tools/pcsx2_test.py --test saveext
```

The script arms the game's test hook ([testhook.h](../include/source/testhook.h)) over PINE. The game then boots straight into a new game, skips cutscenes and movies (`--play-streams` lets cutscenes play; `--voice en|ja` sets their language), advances dialogue, and reports its scene. The script waits for the idle desktop and runs the requested check. `desktop` stops there; `town` logs in from a loaded save; `bbs` launches The World from the desktop and opens the World Board through the top page menu; `saveext` round-trips extension data through the memory card. `--load VOL:SLOT` boots from a save instead (VOL 1–3 for a retail volume's directory, 4 for the IMOQ directory). `field` logs in to The World from the desktop if needed, then warps through a Chaos Gate code (`--words`, default Bursting Passed Over Aqua Field) and waits until the player can act there; `dungeon` then enters the field's dungeon and visits several rooms. Each step proceeds as soon as the game reports the player ready. `--shot FILE` saves a screenshot at the end. `relogin` logs out and back in (`--cycles`, default 6), checks that GCMN frees its globals' memory each time, and tracks allocations by caller: anything allocated during the middle logins that is still alive at the end fails the test and is reported with the function that allocated it. `saveext` also runs encoding checks and checks that an extension file from a newer build fails the load. Tests that save (`saveext`) write to a separate card directory, `BASLUS-20564IMOQTEST`, never the game's own. The runner refuses to start while another emulator serves PINE on its port, waits for PCSX2 to finish writing the memory card files, and closes only the PCSX2 process it started (`--keep` leaves it open). The script fails on timeouts, on a halted game, or on TLB misses and truncation in the emulator log.

Run `python tools/verify_superrom.py` after `ninja iso`. It verifies:

1. Bootable ELF header, entry point, `PT_LOAD` layout, mutable `volumeNum`, ~25 MiB free `ccHeap`, `ccUngzip::DecodeLz4Frame`, all merged 4-volume symbols, bit-exact 15,120-byte VU1 microcode, and all four `MWo3` overlays.
2. ECMA-119 ISO9660 compliance (PVD, terminator, sorted directory records, sector alignment, DVD-9 size cap, `SYSTEM.CNF`, byte-exact match of every built file on the ISO, the 6 retail cutscene banks byte-identical to the retail discs, and all 42 critical 4-volume assets).
3. In-bounds + Standard LZ4 Frame magic verification across all 1,072 `DATA.BIN` entries, full LZ4 decompression + CCS magic checks on `TITLE1..4.CCS`, `STFROLL1..3.CCS`, and `ENDING.CCS`, all 8 `STREAM/*.BIN` banks as gzip members (including Gate Hacking `str7000Tbl*`), each bank's voice language (English, Japanese or both), and the Japanese banks' data rate within retail's.
4. In-bounds verification of all 16 `VOICE`/`VOICE_E` banks across Vol. 1–4 plus full population of all Vol. 1–4 dialogue (`evMsgTbl*`) and subtitle (`evStrMsgTbl`) tables.
5. Modern C++20 codebase cleanliness (zero `#line`, zero `__MWERKS__`, zero `DroppedDouble`, zero obsolete `#pragma`, zero `FAKEMATCH` comments, zero function-local struct/class definitions).

In addition to static verification, `build/IMOQ.iso` has been tested live end-to-end in an instrumented PCSX2 fork (`scph39001.bin` BIOS) covering cold boot, LZ4-HC `DATA.BIN` + the `STREAM/*.BIN` cutscene banks (including DVD-9 high-LBA reads past the 2,298,496-sector DVD-5 boundary), 3D Mac Anu (`GCMN.PRG`), memory card format/save/load, all four volume TOPPAGEs (`ver. 2.75`, `2.90`, `3.02`, `3.65`), all four finales and staff rolls (`STFROLL1..3.CCS` + 3D `ENDING.CCS`), all three automatic volume transitions (`OPENING2..4.PSS` + `ConvGame`), Vol. 1–4 Clear Save reload auto-conversion, and Vol. 4 post-game (`M416`).
