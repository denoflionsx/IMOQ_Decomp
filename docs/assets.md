# Assets

How the game stores its data, and how to edit it. `tools/assets/assets.py` unpacks
the disc into editable files and packs them back.

## Editing and rebuilding

Extract the whole disc to `iso/disc/`, run `tools/setup.py` (which builds the pinned
GNU gzip 1.2.4), and unpack:

```sh
7z x "game.iso" -oiso/disc
cp "game.iso" iso/game.iso                # optional: enables the disc image
python tools/assets/assets.py unpack      # iso/disc (and iso/game.iso) -> disc/
python tools/assets/assets.py pack        # disc/ -> build/disc/
python tools/assets/assets.py check       # compare build/disc/ with config/disc.sha1
```

`disc/` mirrors the disc and is ignored by Git; `--src` selects another tree unpacked the
same way. Unedited files pack byte for byte.

The executables are code and build only through `configure.py` and `ninja`, which know
nothing of the disc. Edits that change them (text and parameter tables, `DATA.BIN` and
stream tables when files resize, fonts) reach them through their sources:
`pack --tables include` rewrites the tables under `include/`, and `pack --fonts
assets/main/vu` overwrites the build's extracted font sheets (after configuring, since
configuring extracts them again). Compile as usual, then build the image from the
compiled files:

```sh
python tools/assets/assets.py pack --tables include --fonts assets/main/vu
ninja build/SLUS_202.67.elf build/GCMN.PRG.rom build/DEMO.PRG.rom build/DESKTOP.PRG.rom build/TOPPAGE.PRG.rom
python tools/assets/assets.py image      # build/disc/ and the files in --programs (build/) -> build/game.iso
```

An unedited tree leaves `include/` unchanged and the image matches `config/image.sha1`.

| Disc file | Editable form |
| --- | --- |
| `DATA/DATA.BIN` | `DATA/DATA.BIN.json` (categories, files, gzip names and times) and one folder per CCS file under `DATA/DATA.BIN/<category>/` |
| CCS file | `ccs.json` (chunk list, object names, objects, materials, clumps, dummies), `textures/*.png`, `palettes/*.png`, `models/*.json`, `collisions/*.json`, `animations/*.json`, `frames.json` and `audio.wav` (cutscenes) |
| `VOICE*/SPC*.BIN`, `BGM.BIN`, `FOOD*.BIN`, `PGUSO*`, `FOUNT*`, `PARTY*`, `SPCTALK*`, `PRESENT*`, `INU*` | `<bank>.json` and one WAV per line (48 kHz; `BGM` is stereo); `VOICE/seWavTbl.json` and `VOICE/voicetbl.json` map GCMN's line tables to the files |
| `EVVOL*` banks | one WAV per bank |
| `STREAM/*.BIN` | `STREAM/streams.json` (members, retail tables) and one CCS folder per member under `STREAM/<archive>/` |
| executable text | `TEXT/<unit>.json`: message tables decoded to UTF-8 (so far `strmsg`, the cutscene subtitles, `evmsg`, the event dialogue, GCMN's `msgtbl`, field, shop, and character messages, DESKTOP's mail (`mailtbl`, `mailtblp`), TOPPAGE's message board (`bbsmsg`, `bbsmsgP`), the menus' text (`menumsg`), the party members' chat (`spcchat`), the town players' speech bubbles (`rtownnpc`'s chat tables), and GCMN's parameter tables: items, equipment, skills, boss skills, level-up gains, enemies, bosses, town characters, and field objects (`itemtbl`, `equiptbl`, `skilltbl`, `BossSkilltbl`, `LvUpPar`, `enemytbl`, `bosstbl`, `npctbl`, `gimtbl`), DEMO's party characters (`chartbl`), DESKTOP's staff roll (`srdata`), the loading screen's town names (`loaddisp`), book messages and rewards (`book`), and world keywords and generation tables (`world_man`)) |
| `DATA/SNDDATA.BIN` | `DATA/SNDDATA/SNDDATA.json` (banks in file order, `snddtbl`'s tables) and one folder per bank: `bank.json`, one WAV per sample, one MIDI file per sequence |
| item and enemy lists | `TEXT/trapitemlist.json` and `TEXT/itemlist.json` (chest, trapped-chest, Suka box, and time idol drop lists), `TEXT/enelist.json` (enemy spawn lists by server and field attribute), `TEXT/shoplist.json` (shop stock), `TEXT/charitem.json` (starting items), `TEXT/tradelst.json` (trade rates and offers), and `TEXT/fetbl.json` (fountain equipment orders); items are written as a code and name (`R012 <name>`, stacks `R000 x5 <name>`), enemies as an `enemyTbl` index and name, empty slots as null |
| fonts in the executable | `FONT/<font>.png` (16-level glyph sheets, 16 cells wide) and `FONT/spacing.json` (the English fonts' per-glyph spacing) |
| `PSS`, `MODULES`, `ICON.BIN`, `OUTSIDE.BIN` | copied unchanged |

The pipeline lives in `tools/assets/`:

| Module | Handles |
| --- | --- |
| `assets.py` | the command line: unpack, pack, check, image, blender |
| `archive.py` | gzip members and `DATA.BIN` |
| `stream.py` | `STREAM/*.BIN` and the stream tables |
| `voice.py` | voice banks, `seWavTbl`, and `voicetbl` |
| `sound.py`, `adpcm.py`, `midi.py` | `SNDDATA.BIN`'s sound banks and `snddtbl`, SPU ADPCM, and SQ sequences as MIDI |
| `text.py`, `table_units.py` | executable text, parameter tables, and recovered mixed table layouts |
| `item_tables.py` | item, enemy, shop, starting-item, and trade lists, and fountain equipment orders |
| `font.py` | the executable's font sheets and English glyph spacing |
| `iso.py` | the disc image |
| `executable.py` | reading the retail executable and overlays by symbol, and writing generated includes |
| `ccs.py`, `chunks.py`, `setup_chunks.py` | CCS folders, chunk walking, and named setup records |
| `model.py`, `collision.py`, `animation.py`, `frames.py`, `frame_chunks.py` | model, collision, animation, and named frame/controller JSON |
| `gltf.py` | Blender export and import |
| `png.py`, `wav.py`, `f32.py`, `jsonfmt.py` | PNG and WAV files, shortest float32 decimals, and the editable JSON layout (one record per line) |

Models are JSON with one line per vertex, holding the stored integers: position
(multiply by `scale / 4096`), normal and strip flag (0 closes a triangle), colour, and
UV in 1/256ths of the texture; skinned parts list weights and joint words instead
(`tools/assets/model.py`). Animations are JSON: object controllers with position,
rotation (degrees, applied Z, Y, X), scale, and alpha tracks of `[frame, values...]`
keys, frame markers, and the other frame chunks as hex (`tools/assets/animation.py`).
Floats are written in their shortest form that keeps the same float32 bits. All 17,254
models and 4,091 animations rebuild byte for byte.

To edit models and animations in Blender, export a CCS folder to glTF:

```sh
python tools/assets/assets.py blender disc/DATA/DATA.BIN/field/FIELD_K.CCS
```

Without a folder, it exports every CCS folder under `disc/` (under a minute for all
1,189). Each export writes `<folder>/blender/<file>.gltf` with one mesh per model,
named after its `models/*.json`, with materials named `m<material id>_<name>` that
carry embedded copies of the folder's texture PNGs, so the file opens from anywhere.
Edit textures in `textures/`; importing reads only meshes and animations. Materials
are opaque unless their texture has see-through pixels. The renderer alpha-tests
against the texture's `aref` (`aref * t >> 7` in the GS TEST register; 0x80 is
opaque), so those materials are cut out at `aref / 128`. Translucent materials,
textures without a reference, and shadows blend. Materials are double-sided: strips
wind both ways and the game draws both faces, so Blender must not cull back faces. Import it into Blender, edit, and export glTF over the same file,
keeping mesh, material, and bone names, and including vertex colours, shape keys,
and skinning (the defaults). Packing then rebuilds each model whose triangles
changed (`tools/assets/gltf.py`): positions snap to the model's 16-bit grid, normals
to length 64, colours and UVs to their stored precision, and triangles are
restripped. Unchanged models keep their exact JSON, so an untouched export still
rebuilds the retail files.

| Model kind | In Blender |
| --- | --- |
| rigid | a mesh at its object's rest pose |
| morph target | a shape key of the rigid model it deforms (same materials, vertex counts, and strip flags), named after its JSON |
| shadow | a mesh with the material `shadow`, at the object that uses it |
| skinned | a mesh skinned to an armature built from the clump in its rest pose |

Rest poses are frame 0 of the first animation driving each node. A skinned model's
rigid parts follow one bone each and get their own material, `m<id>p<part>_<name>`,
so Blender keeps them apart; the skinned part uses `m<id>_<name>` and up to two
weights per vertex. The importer reads world positions through the exported skin
and converts them back to bone-local positions with the file's own pose, so bone
edits are ignored. Blender bones cannot mirror, so mirrored nodes (such as
`FIELD_K`'s right stone hand) are exported with their X axis flipped. Morph targets
whose rigid model is in another file (Kite's face shapes in `STR8000E` deform the
head in his character file) stay JSON only.

Each scene object is a node in the object hierarchy at its rest pose, and each
model's mesh sits under the object that owns it. Every `animations/*.json` exports as
a glTF animation of the same name, at 30 frames per second. Object controllers'
position, rotation, and scale keys export as stored: the runtime interpolates
positions and scales linearly and turns between rotation keys by the shortest
rotation (`ccAnmCtrlRot_Set` steps along each key-to-key axis-angle), which is what
glTF's linear rotation interpolation does, so Blender plays the game's motion. An
animation without a track holds that object at no translation or rotation and unit
scale, as the runtime does. Some retail tracks end with a key before the previous
one (frame 2 after frame 90, or -3 stored unsigned); the runtime steps between keys
by unsigned frame differences and never reaches such a key, so the export stops
there, and of two keys on one frame the later wins.

Importing compares each track's motion at every played frame and key with what its
JSON gives, allowing 0.1 mm, 0.06° of rotation, and 0.0001 of scale. A changed track
takes the glTF's keys when they fall on whole frames, and otherwise one key per frame;
rotations become Euler angles on the branch nearest the previous key. Edits can add a
track the animation did not have. Material, light, alpha, and per-frame records stay
JSON only. Evaluated at sampled frames (including half frames), the exported
hierarchy reproduces every animated object's world transform in four test files to
within 0.013 mm, mirrored bones included. Exporting and importing all 1,189 CCS
folders without Blender rewrites nothing. A bone turned 30° and an object moved 10 cm
in every key re-export with that motion, and the file packs. These animation checks
read the glTF directly; a round trip through Blender itself has not been tested yet.

Untouched exports from Blender 4.2 rebuild no models in the sampled folders, and an
export and import without Blender rebuilds none in all 1,189 CCS folders. Comparisons
allow for what Blender changes: colours within its 8-bit sRGB rounding, normals not
compared (it recomputes them where faces meet), and posed positions within a grid
step. Blender exports the mesh's colours as `COLOR_1` without alpha (beside a white
`COLOR_0`), so the importer uses the last non-white colour set and keeps each
vertex's original alpha. Vertices that coincide in a base model but part in a
shape key (closed lips, say) are told apart by their original positions. glTF is
Y-up in metres; 1 game unit is 1 cm, and the game's Z axis is glTF's Y.

Textures are indexed PNGs whose palettes are the texture's CLUT, so edits must keep
the image indexed. Palette alpha is the PS2 range (0x80 opaque) rescaled to 0–255.
Mip levels are separate PNGs. In `ccs.json`, a texture keeps the fields
`Decode_Texture` reads besides those its images give (mip count and size): its CLUT,
blit group, `flag`, `psm` (0x13 for 8-bit, 0x14 for 4-bit), alpha reference `aref`,
and VRAM position `x` and `y`. A CLUT keeps its blit group, `flag`, `cpsm`, and VRAM
position; its colour count follows its palette. Object references in `ccs.json` are
indices into its `objects` list; the `name` fields are for reading and are ignored
when packing.

`build/game.iso` rebuilds the disc image from `disc/iso/`: the retail system area,
volume descriptors, path tables, and directories (`header.bin`), the data after the
last file (`tail.bin`), and each file's directory record (`layout.json`). Files keep
the retail order and are packed contiguously; a file that grows moves the files
after it, and packing patches their directory records and the volume size. The game
opens files by path, so moved files still load. `SLUS_202.67` is the retail ELF with
its `main` section replaced by the built load image (see Text for edits that resize it); the
overlays build as complete files. An unedited build matches `config/image.sha1`.
A recoloured title logo (`demo/TITLE1.CCS`, `TEX_xgttit00.png`), which changes the
file's size and so its `datatbl` entry, boots and shows in PCSX2 2.8.2. The title
screen draws its menu and background from textures, not `TITLE1`'s models: changing
those models' positions, colours, or UVs left the screen unchanged. The first 3D scene
after New Game is the `str0001` cutscene, whose models are in
`STREAM/STR1.BIN/str0001e.tmp`. Scaling its egg meshes (`MDL_ngon01`, `MDL_ngon02`)
by 1.6 in Blender and rebuilding showed the larger egg in PCSX2 with the
tendrils unchanged. Doubling the egg's scale in every frame of
`STREAM/STR1E.BIN/str0001.tmp/frames.json` doubled it on screen; the game plays the
English cutscenes by default, so edits to `STR1.BIN`'s streamed members did not show.
Scaling the tendrils (`MDL_ribbon_a00` to `d00` and their 164 shape
keys) by 2.5 showed wider tendrils, still animating.

These edits were checked in PCSX2 2.8.2. To reach the cutscene, press Start at the
title, Up to select NEWGAME (the menu starts on DATALOAD when the memory card has a
save), and Cross; the egg is on screen about 18 seconds later. The company logos
cannot be skipped. Savestates do not carry over to a build whose tables changed,
because PCSX2 keys them by the executable.

Every member was compressed with GNU gzip 1.2.4 at level 6, which reproduces all
1,023; gzip 1.14 differs in the final bytes of 83 of them. Files and categories are
sector aligned and zero padded, so a file that grows moves everything after it.

The executable finds files through `datatbl.cpp`'s `FILEDATA` tables (name, offset in
the category, compressed size, decompressed size) and `filelib.cpp`'s category offsets.
Both include their data from `include/source/datatbl_*.inc`, which hold the retail
values. `pack --tables include` regenerates them alongside `DATA.BIN`, so the next
compile matches the packed files. The retail checksums then report which files changed. GCMN's voice line tables work the same way: `seWavTbl.cpp` and
`voicetbl.cpp` include `seWavTbl.inc` and `voicetbl.inc`, and packing regenerates
them from where each line lands. A line that grows pushes the following lines to the
next free sector.

## Text

`TEXT/<unit>.json` holds a unit's message tables with one line per message, decoded
from Shift-JIS (code page 932). Control codes stay as text: `#0` is the player's name,
and `#R`, `#W`, and the like set the colour. A byte or pair that Shift-JIS cannot
decode is written in guillemets as its hex value: the font's dot glyph in
".HACKERS" is `«81AD»`. Neither guillemet is in Shift-JIS, so they cannot clash
with real text. Older trees' `{"hex": ...}` strings still pack. Packing writes
`<unit>_text.inc` for `src/source/<unit>.cpp`.

Both units hold `ccEvMsgData` messages: a mode, a speaker, and three lines, because
`ccMessage::SetMsg` always reads three NUL-terminated lines. Unused lines are empty.
`strmsg` is the cutscene subtitles, listed by `evStrMsgTbl` (English) and
`evStrMsgTblp` (Japanese). `evmsg` is the event dialogue: 110 static tables, each group
followed by its `evMsgTbl` pointer table, which the JSON keeps as
`{"pointers": [...]}`. `msgtbl` is GCMN's 972 message tables (shops, NPCs, party members,
Kite's own lines) and the 70 pointer tables that list them; a table that lists pointer
tables, such as `spcMsgTbl`, holds `ccEvMsgData**`. Its pointer tables are recognised by
every word being zero or the start of a table. `msgtbl`'s `tpcMsg0`-`7` pointers sit in
the main image's small data and stay assembly there. Tables ending in `p` are Japanese.

The mail units hold the replies Kite can send (`ReMail`, `{"mailFlg", "title", "from",
"lines"}`) and the mails he receives (`MailTbl`, adding `"NO"`, `"reFlg"`, `"fromNO"`,
and `"replies"`). A body is its lines (the first usually empty); the line count stored
beside it comes from their number. A mail's two replies are indexes into the reply
table: the source initialises them from it, so the compiler copies them at start-up,
and unpacking reads the copies from `__sinit_mailtbl.cpp`. 127 retail bodies carry
extra NULs, kept as `"pad"`.

The board units hold posts (`bbsMsgTbl`: `"dateindex"`, `"title"`, `"transname"` (the
poster), `"lines"`) and threads (`bbsThreadTbl`: `"title"`, `"msgList"` (the index of the
thread's first post), `"msgNum"`). `menumsg`, `spcchat`, and `rtownnpc` hold arrays of strings and
single strings (`{"string": ...}`); a string with embedded NULs is a list of its lines,
and two-dimensional arrays are lists of rows. `menumsg`'s small objects sit in the
main image's small data, as the compiler places them. Strings are emitted in the order
the source first uses them, so the JSON keeps the objects in source order, which
unpacking recovers by taking next whichever object first uses the next string in the
retail layout. `menumsg` is in the main image, so its edits share main's 0x7C bytes of
room; the others are in overlays. Only `rtownnpc`'s chat tables are generated; its other
data (model and animation names) stays in `rtownnpc.cpp`. With their English text's case swapped, a full boot showed
the edited menu help ("sELECT A SKILL THAT CAN BE USED.") and logout prompt, Kite's
chat bubble ("wONDER IF THERE'S ANYTHING INTERESTING..."), and the board's thread and
post titles. `rtownnpc`'s bubbles were checked from the free-roam savestate
with their case swapped and written into RAM: the town players said "hELLO!" and
"wHAT'S UP!". With every mail title replaced by its table and index, the desktop's
Mailer listed `MailTbl[7]`, `MailTbl[6]`, `MailTbl[320]`, and so on. 31 `evmsg` messages carry
more empty lines after the three; the game never reads them, but they keep each
string's size, and unpacking recovers them from the retail layout (MWCC aligns
strings of 16 bytes or more to 16, shorter ones to 8). Lines after the third must
stay empty.

`itemtbl` and `equiptbl` are tables of `ccItemParam` and `ccEquipmentParam`, whose
strings sit among numbers; each row keeps every field under its DWARF name. An item
(`itemTblR`, `D`, `U`, `X`, `T`, and `E`, by category) has a `"name"`, `"code"`,
`"skillID"`, `"price"`, and description (`"str"`). A piece of equipment
(`equipmentHeadTbl`, `BodyTbl`, `ArmTbl`, `LegTbl`, and `Weapon1Tbl`-`Weapon6Tbl`, one
per weapon class) adds its model (`"ccsname"`, null for armour without its own),
`"auraSW"`, its stats (`"elm"`: `"battleAbility"`, `"attribute"`, `"tolerance"`), its
battle effects (`"beff"`), `"level"`, and three `"skillID"`s. Codes are four-character
constants such as `"R000"`, written to C as `'R000'`. Descriptions are lists of lines
when they have more than one. The last literal of a unit reaches the next object:
`equiptbl`'s last description keeps an extra NUL that places `gameover`'s 8-aligned
literals.

`skilltbl` (`skillTbl`), `bosstbl` (`bossTbl`), `enemytbl` (`ccEntryRaceTbl` and
`enemyTbl`), `npctbl` (`npcTbl`), and `gimtbl` (`gimmickTbl`) work the same way. Floats
are written as the shortest decimal that gives back the same value. Pointers name their
symbol: an entry function by its unmangled name (`"ccEntryRtownMerchant"`), a message
table in `msgtbl` (`"weaponMsg"`), or an enemy's animation table (`"e1x1AnmTbl"`); the
include declares each one it uses, so a pointer can name any of the same kind. `"clut"`
is a `char[30]` held in the entry, so it must stay under 30 bytes. Enemies' attacks
and skills (`"skill"`) are whole `ccSkillParam`s, with their own names.
With skill names and descriptions case-swapped and written into RAM from the free-roam
savestate, the Skills menu listed "tIGER cLAWS" ("sPIN LIKE A TOP AND SLASH AT HIGH SPEED.").
A name pooled with a model or file name must change with it, or the pool splits and the
rodata grows.

`chartbl` (`charTbl`, in DEMO) holds the 18 party characters' starting parameters:
name, model, size, stats, starting equipment, walking speed, class, and friendship.
Each character's `"msg"` names its chat table in `msgtbl` (`"spcMsg1"`, …); Kite's is
null. With every name case-swapped, a full boot to Mac Anu listed "oRCA" in
the party's member addresses; Kite's own name comes from the save.

`srdata` is the staff roll: each page's lines (`g_srData*`: `"x"`, `"y"`, `"str"`) and
the pages (`g_srDataGrp`: `"data"`, the page's line table by name, `"dataNum"`, and
`"bgName"`, its background texture). The DWARF also names `g_srDataTop` and
`g_srDataHomePage`, but they did not survive the link: the first page and the
`TEX_xds_url0` page point at null, and their lines are not in the game. An all-zero
page ends the list. `loaddisp` is a string unit like
`rtownnpc`: each town's title, name, and server letter, and the server letters, static
in `loaddisp.cpp`. With the titles and names case-swapped, a full boot to The World's
login showed "aQUA cAPITAL" and "mAC aNU" on the loading screen.

`TEXT/book.json` contains 159 declarations in their original source order: book
labels, four-slot `ccMsgData` messages and their chain pointers, numeric limits,
`BookOfs`, item categories, and reward tables. Message chains name another message
in the same unit. Keep reward sentinels and index relationships intact. Book data
spans main-image small data and GCMN strings; extraction follows both images.

`TEXT/world_man.json` contains 22 tables: 305 keyword records, dungeon limits,
126 event-area overrides, event CCS names, field/background records, and dungeon,
town, and town-object names. Fields retain their recovered names and values,
including flags, IDs, and protection arrays. Keep table names and runtime index
relationships intact. Neither unit includes literals written inside functions.
The generated includes preserve mixed declaration order and pooled string order.
Older editable trees missing these two JSON files use the bundled retail includes.

All text units were extracted and regenerated together; all five resulting image
hashes match retail. Changes to a book title, book limit, and keyword priority were
also verified in the linked images, then reverted. These new edits have not been
checked in the emulator.

The desktop's name-entry messages in `namemsg.h` still stay outside this pipeline:
each including unit keeps its own copy, and the screens that show them are still
assembly. Strings written in code, such as `sdmng`'s memory card messages, also
remain in their owning functions.

### Item drop lists and fountain orders

GCMN stores an item as `(category << 16) | index`. Categories 0-5 are the weapon
classes, 6-9 head, body, arm, and leg equipment, and 10-15 the item tables `R`, `D`,
`U`, `X`, `T`, and `E`. The item and equipment tables give each entry a code made of
its category's character (`1`-`6`, `H`, `A`, `G`, `B`, `R`, `D`, `U`, `X`, `T`, `E`)
and its index, such as `R012` or `H003`, which `TEXT/itemtbl.json` and
`TEXT/equiptbl.json` show as `code`.

`TEXT/trapitemlist.json` writes every entry as that code and the entry's name, such
as `"R000 Health Drink"`. Only the code is read back; unpacking refreshes the names.
`areaItemList` and `DangerItemBoxList` select one of 30 lists by server and field
attribute, and `SukaItemBoxList` one of five by server. `ccMenuCtrl::AreaItem`
reads entry `area level offset + floor + 1 + rand() % 5` of a list, capped at 129,
so every list keeps its 130 entries. The lookups list the arrays they select by name.

`TEXT/fetbl.json` holds the ten fountain equipment orders, one per category in
`feTbl`'s order (the six weapon classes, then head, body, arm, and leg). Every entry
must use its list's category; packing rejects any other code. Keep each list's
length: the fountain code's limits have not been traced. Unpacking and packing both units reproduces the retail includes, and all five
image hashes match.

With names and descriptions case-swapped and written into RAM from the free-roam
savestate, the Items menu listed "hEALTH dRINK" ("rESTORE 150 hp.") and Equipment showed
"sTEEL bLADES".

Edited text changes the size of the main image, which moves everything after it;
every image is linked together, so references follow. Main's memory ends at
`0x400784` and the overlays load at `0x400800`, so all edits together may grow main
by at most 0x7C bytes, while shrinking is unrestricted. When main keeps its retail
size, the image splices it into the retail ELF, as before. Otherwise the image uses
the linker's ELF (`build/SLUS_202.67.elf`), and refuses to build if main would run into
the overlays. The overlays load into their own region. The heap starts at `_end`, which
the link defines at the end of GCMN, the largest overlay (retail `0x730600`), so GCMN's
text may grow and the heap shrinks to match; `crt0`, the C library, and `ccHeap` all
read `_end`. A build whose GCMN grew to `0x730780` placed `_end` there, booted, and
played Orca's arrival at Mac Anu. The image refuses a build in which another overlay
would end past `_end`.
A build with the `str0110` subtitles shortened, which moved later data
by 0x120 bytes, booted and played the New Game cutscene in PCSX2.

The first `strmsg` messages (`strMsg0090`) are Orca's lines after the girl runs past
on the first login to The World. Reaching them takes minutes of play, so they were
checked from a savestate taken shortly before: on the retail image, load the state,
wait a moment (PINE's load returns before the state is in place), and write the
words in which the edited build's main image differs from retail into RAM. Orca's
box then showed the edited line. That requires the edit to keep `strmsg`'s layout, so
later data does not move.

`evmsg` was checked end to end: with every English event message replaced by its table
and index (which shrank main, so the image used the linker's ELF), loading a memory
card save on the desktop and logging in (THE WORLD, then LOG IN on The World's own
menu) showed Orca's `evMsgM102[0]` and Kite's `evMsgM102[1]` in Mac Anu.

Moving data is only safe when every reference to it is symbolic. The first build with
`msgtbl`'s text replaced moved GCMN's bss, and Orca appeared in the water at Mac Anu:
`mother`, `evmng`, and `camera` in main reached GCMN's `ccPartyManager`, `ccSpcManager`,
and `StartPos` through labels pinned to their retail addresses. `main.reloc_addrs.txt`
now binds them to GCMN's symbols, after which the same build placed Orca correctly. Main
still reaches other overlay addresses by number (`build/undefined_syms_auto_main.txt`),
but none in memory that text edits move. `msgtbl` was checked from a savestate in free roam
at Mac Anu: with every English line's case swapped (which keeps every string's length,
so the layout does not move) and the changed words written into RAM, the player
character BIG said "uH... WAIT A SEC... uM... UH... MAN, i FORGOT WHAT i WAS GOING TO
SAY!". Trade offers and the floating speech bubbles come from other tables.

## Fonts

The executable links six 4-bit bitmap fonts as raw data in main (splat's `vu/` segments,
named by the retail symbols). Each is a sheet 16 glyph cells wide, stored row by row with
the left pixel in the low nibble:

| Font | Cell | Glyphs | Sheet | Contents |
| --- | --- | --- | --- | --- |
| `ef8x16` | 8x16 | 112 | 128x112 | English, small |
| `ef12x20` | 12x20 | 112 | 192x140 | English, large |
| `kf14x16` | 14x16 | 3,440 | 224x3440 | JIS X 0208 symbols, kana, and kanji, small |
| `kf20x20` | 20x20 | 3,440 | 320x4300 | the same, large |
| `kfa14x16` | 14x16 | 176 | 224x176 | further kanji and emoticons, small |
| `kfa20x20` | 20x20 | 176 | 320x220 | the same, large |

`ccKanji::Extract` (`src/system/font.cpp`) draws text from the English fonts only: printable
ASCII selects cells from 0x20, and `%0`-`%9` and `%A` onward select the cells after 0x5F
(digits and letters in a second style). `englishFontOfsS` and `englishFontOfsL` give each cell
the pixels its advance is trimmed by in proportional text. The kanji fonts list JIS X 0208 in
code order with unassigned codes left out; no code in the executable or overlays references
them.

`FONT/<font>.png` is a 16-colour indexed image: index 0 is the background and 15 full ink.
The grey palette only previews the levels; the game's CLUT colours them. A greyscale or RGB
save keeps working if the levels stay grey values in steps of 17. `FONT/spacing.json` lists
each English cell with the text that selects it. `pack --fonts DIR` writes the sheets as
`<font>.databin.bin` to `DIR`; the build links them from splat's extraction in
`assets/main/vu/`. `pack --tables` regenerates `system/font_spacing.inc`.

## Disc layout

| Path | Size | Contents |
| --- | ---: | --- |
| `SLUS_202.67`, `DATA/*.PRG` | 3.8 MB | Main executable and overlays |
| `DATA/DATA.BIN` | 137 MB | 19 concatenated archives of gzip-compressed CCS files |
| `DATA/SNDDATA.BIN` | 42 MB | Sony HD/BD sound banks and SQ sequences |
| `DATA/ICON.BIN` | 1 MB | Memory card icon (standard PS2 icon format, magic `0x00010000`) |
| `STREAM/STR1{,E}.BIN`, `STRCMN{,E}.BIN` | 841 MB | gzip-compressed CCS cutscene streams; `E` is English |
| `VOICE/`, `VOICE_E/` | 1.36 GB | Headerless PCM voice and BGM banks; `_E` is English |
| `PSS/*.PSS` | 84 MB | Standard PS2 MPEG movies (logos, opening) |
| `MODULES/*.IRX` | 0.4 MB | IOP modules, including `SEWORDS.IRX` for streamed voice and BGM |
| `OUTSIDE.BIN` | 1 MB | All zeros, likely disc-layout padding |

## DATA.BIN

`filelib.cpp` loads files by category. `categoryPathTbl` names the categories
(`cmn`, `gcmn`, `demo`, `desktop`, `toppage`, `menu`, `effect`, `equip`, `skill`,
`spc`, `pc`, `npc`, `gimmick`, `enemy`, `boss`, `town`, `field`, `dungeon`,
`event`); category 19 opens loose files under `cdrom0:\DATA\`. `cateCDOfsTbl`
holds each category's byte offset in `DATA.BIN` as a 64-bit value, and
`categoryFDTbl` points to its file table. Each table entry is a `FILEDATA`:

| Offset | Type | Field |
| ---: | --- | --- |
| `0x00` | `char[32]` | File name; an empty name ends the table |
| `0x20` | `int` | Offset within the category |
| `0x24` | `int` | Stored size |
| `0x28` | `int` | Non-zero when gzip-compressed |

Files are streamed from sector `DATA.BIN + category offset / 0x800 + (offset + 0x7FF) / 0x800`.
All 1,023 files are gzip members and decompress to CCS files; the last ends at the
end of `DATA.BIN`.

## CCS

Every extracted file, including the decompressed streams, is a CCS chunk stream.
A chunk starts with a 16-bit type and a 16-bit tag, usually `0xCCCC`, followed by a
32-bit size in words. `ccStream` reads only the type. `Pcm`, `Frame`, and `Setup`
chunks in streams use tag `0x0000`.

The size field is wrong for `Texture` and `Model` chunks; their extents come from
their contents. With those two layouts, all 1,289 extracted CCS files parse to their
end without searching for the next chunk.

`ccs.json` names the `Header` fields as `ccStream::DecodeHeaderSection` reads them:
the file `name`, `version` (at least 0x90; 0x100 on the disc), the frame count
`frames`, and each scene's size in `scenes`. The empty `Setup` marker that follows
keeps its zero tag. No retail CCS file needs `other.bin` any more.

A file begins with `Header` (`CCSF` and the file name), `Index`, and `Setup`, then
setup chunks, then a `Frame` section of per-frame chunks, each frame starting with
`F_Top`. Types come from `DecodeSetupSection` and `DecodeFrameChunk` in
`libccs2`:

| Type | Setup chunk | | Type | Frame chunk |
| --- | --- | --- | --- | --- |
| `0x0001` | Header | | `0xFF01` | Top (frame start) |
| `0x0002` | Index | | `0x0101` | Obj |
| `0x0003` | Setup | | `0x0108` | Note |
| `0x0005` | Frame | | `0x0201` | Material |
| `0x0100` | Obj | | `0x0502` | Camera |
| `0x0200` | Material | | `0x0601` | Ambient |
| `0x0300` | Texture | | `0x0602` | DistantLight |
| `0x0400` | Clut | | `0x0604` | DirectLight |
| `0x0500` | Camera | | `0x0606` | SpotLight |
| `0x0600` | Light | | `0x0608` | OmniLight |
| `0x0700` | Anime | | `0x0802` | ModelVertex |
| `0x0800` | Model | | `0x0803` | ModelNormal |
| `0x0900` | Clump | | `0x1801` | Shadow |
| `0x0A00` | ExtObj | | `0x1901` | Morpher |
| `0x0B00` | Hit | | `0x2201` | Pcm |
| `0x0C00` | Bbox | | | |
| `0x0D00` | Particle | | | |
| `0x0E00` | Eff | | | |
| `0x1000` | BltGrp | | | |
| `0x1100` | FBRect | | | |
| `0x1200` | FBPage | | | |
| `0x1300` | DummyPos | | | |
| `0x1400` | DummyPosRot | | | |
| `0x1700` | Layer | | | |
| `0x1800` | Shadow | | | |
| `0x1900` | Morpher | | | |
| `0x2000` | Obj2 | | | |
| `0x2200` | Pcm | | | |

The `Index` chunk lists source file names (3ds Max scenes such as
`x\dummy\anm\cbu0ski2.max`) and 32-byte object names (`TEX_…`, `OBJ_…`,
`ANM_…`); object ids in other chunks index the object list.

Most setup chunks have a fixed size, in words:

| Chunk | Words | Contents |
| --- | ---: | --- |
| Obj | 4 or 3 | id, parent, model, shadow |
| Obj2 | 5 | Object id, inheritance flags, modifier, layer, and shadow-layer indices |
| Material | 4 | id, texture, alpha, UV offset |
| Clut | 21 or 261 | Five-word header and 16 or 256 colours |
| ExtObj | 3 | Object, flags, linked object of the same name |
| Clump | 2 + nodes | id, node count, then object ids of the hierarchy |
| Hit | variable | id, parent model, group count, padding, total vertex count; per group a vertex count, attribute word, and two blocks of XYZ vertices |
| Bbox | 8 | id, model id, then minimum and maximum corners |
| DummyPos, DummyPosRot | 4, 7 | id, position, and rotation |
| Camera, Light, Morpher | 1, 2, 2 | ids and kinds |
| Eff | variable | Effect/texture ids, flags, depth offset, rectangle and pattern dimensions, then UV/transparency patterns |

`Anime` holds an id, a frame count, and a size, then a nested chunk stream with the
same header: frame markers (`0xFF01`), object keyframes (`0x0101`) and controllers
(`0x0102`), notes (`0x0108`), and material, camera, light, and morph records. All
4,091 Anime chunks nest exactly.

### Models

A `Model` chunk holds an id, a float vertex scale, a kind, a primitive count, draw
flags, an unknown halfword, and four GIF bytes, then its primitives. Positions are
signed 16-bit triples multiplied by the scale and padded to a word; normals are three
signed bytes and a flag byte; colours and UVs are four bytes each. The kind's low bit
does not change the layout:

| Kind | Primitive layout |
| --- | --- |
| `0x0` rigid | parent, material, count; positions, normals, colours, UVs |
| `0x4` skinned | rigid parts (material, count, unknown, parent; positions, normals, UVs), then a skinned part (material, UV count, vertex count; weighted positions with a joint halfword, normals, UVs) when its vertex count is non-zero |
| `0x8` shadow | vertex count, index count; positions, indices |
| `0x600` morph target | parent, material, count; positions, normals |

All 32,000 model chunks end at the next chunk.

A position is the signed 16-bit value times the scale divided by 4096, as
`ccBbox_SetBox` computes it. Triangles come from strips: a vertex whose normal flag
byte is zero closes a triangle with the previous two, and any other flag restarts the
strip. UVs are signed 16-bit values in 1/256 of the texture.

The skinned part stores one entry per bone influence: a position in that bone's local
space and a word whose upper six bits index the model's clump nodes. Bit 9 marks a
vertex's last influence, and the low byte is the weight out of 255; bit 8 marks a
single full-weight influence. Vertices have one or two influences, and the skinned
part's UV count equals its vertex count in all 289 skinned parts. Rigid parts of a
skinned model also name a clump node as their parent. A model uses the clump that
contains its object.

### Controllers and frame records

Animation JSON now names material U/V controllers and distant, direct, spot, and
omni-light controllers. Tracks use the same fixed-value lists and keyed
`[frame, values...]` form as object controllers. Light colours are packed unsigned
32-bit words, preserving all four bytes. Rotation tracks retain stored degrees;
attenuation and cone tracks retain their stored floats. `flags` preserves unused
bits, while packing updates the three-bit modes for tracks that were changed.
Unsupported modes remain hex chunks.

Both `animations/*.json` and `frames.json` expose supported frame records under
`fields`: object transforms/display, conditional camera components and view range,
material U/V, ambient/light colour and attenuation, shadow rotation/transparency,
morph targets/weights, and note object/event/parameter words. The fourth stored
camera rotation component is called `rotation_w`; its purpose remains unresolved.
Optional component bits follow field presence when packing, with other flags kept.
Vertex frames hold per-mesh signed 16-bit XYZ triples and alignment bytes; normal
frames retain per-mesh packed words. List counts follow the edited lists. Existing
hex animation chunks and frame `v` word arrays remain accepted, and unsupported
layouts still use those forms. No resampling or runtime interpolation is applied.

Model headers now name the 16-bit `flags` (whose low two bits select blending),
signed `depth_offset`, and the remaining `reserved` word. Old `unknown`-pair
model JSON still packs. Other model flag bits remain uninterpreted.

### Setup records and effects

Recovered setup records appear under `fields` in their `ccs.json` entry. `Obj2`
keeps object inheritance (`succession`), modifier, layer, and shadow-layer links;
it is not a separate bone definition. `ExtObj` keeps its parent and linked-object
indices. Bounding boxes expose their parent model and minimum/maximum XYZ values.
Camera, light, particle, morpher, shadow-buffer, framebuffer-page/rectangle,
blit-group, and layer records keep their stored fields and object references.
Padding remains explicit, as integer words or hex bytes, even when the loader
ignores it. List counts are regenerated when packing.

`Eff` entries expose the texture reference, flags, signed depth offset, alpha
reference byte, rectangle, dimensions, and `patterns`: U, V, transparency, and a
preserved padding word per pattern. Pattern counts follow the list length.
The meaning of flag bits and the stored UV/transparency units is not inferred.
Material entries expose their two stored `crop_u` and `crop_v` words instead of a
packed `extra` word. Existing extra-word manifests and raw chunks still pack.
Unsupported layouts stay in `other.bin` instead of losing unrecognised bytes.

### Collision geometry

`Hit` chunks unpack to `collisions/<HIT name>.json`. Each file keeps the hit object
id (`hit`), parent model id (`parent`), the header's 16-bit `padding` word, and
`groups`. A group holds its unsigned `attribute` word and a list of `triangles`.
Each triangle has three XYZ `vertices` as float32 values and three more XYZ values
in `extra`. The retail `Decode_Hit` uses the first block for collision and reads
and discards the second; its meaning remains unknown. Packing writes the two
blocks separately in their original order and preserves both.

Edit `vertices` to change collision geometry, keeping the triangle's winding.
Coordinates are stored floats, without the visual model's integer vertex scale.
To add or remove geometry, add or remove whole triangle entries, including their
`extra` values. Packing derives each group's vertex count, the group count, and
the total vertex count. The game computes collision planes and bounds from the
vertices when loading. Attribute bit meanings remain unresolved, so preserve the
word unless deliberately changing it.

JSON uses the shortest decimal that preserves each float32 value. Unrecognised
or non-finite payloads stay as `.bin` files. Existing CCS folders that keep Hit
chunks in `other.bin` still pack unchanged; unpack again to expose their geometry.
Collision JSON is independent of the visual meshes exported to Blender.

All 2,505 Hit payloads on the disc, including the English and Japanese streams,
rebuild byte for byte. Full CCS round trips also match for the 69 DATA.BIN files
and 13 distinct streamed files containing collision geometry. Editing vertices
and attributes and adding a triangle preserve the paired data and update the
counts and following chunk boundaries.

### Hierarchy and animation

`Obj` chunks form the scene hierarchy: object, parent, attached model, and shadow
model. Characters are 3ds Max bipeds (`OBJ_t0 pelvis`, `OBJ_t0 l calf`). An `Anime`
chunk drives its own object entries, which have the same names as the scene objects
and are linked to them by `ExtObj`. An object controller (`0x0102`) holds the object
id and a word with three bits per track (position, rotation, scale, alpha): 1 is one
value and 2 is a count of `{frame, value}` keys. All 229,107 object controllers parse
exactly. Rotations are Euler angles in degrees applied Z, then Y, then X. Frame 0 of
a character's animation gives a skeleton about 140 units tall with Z up.

### Level placement

Town and event-area files do not link their meshes to the dummies that place them;
the game code does. `STATIC_MODEL_INFO` (`sobj.h`) is `{type, model name, postype,
position name, clip}` and `STATIC_OBJ_INFO` adds an animation name for clumps. The
GCMN tables `RT_MODELTABLE00`–`05`, `RT_OBJTABLE…`, `EA_MODELTABLE…`, and
`EA_OBJTABLE…` list 222 entries. `STATICMODEL` and `STATICOBJECT` in `sobj.cpp` copy
the position from a `DummyPos` chunk for `postype` 1, and position and rotation from
a `DummyPosRot` chunk for `postype` 2, then call `SetMatrix_PosRotZYX`. Town floors
use `DMY_floor_NNpos` dummies; models with `postype` 0 are already in world space.

The exporter applies the table whose names best match each file; it places models in
nine town files and two event areas.

### Generated areas

Fields and dungeons are generated at run time; the `field` and `dungeon` category
files hold only tiles, props, skies, and textures. All generation uses
`fieldrand(n)` (`world_man`), a linear congruential generator:
`seed = (seed * 109 + 1021) mod 0xFFFFFFFE` with 32-bit wrapping multiplication,
returning `seed mod n`.

`WORLD_MAN::SimGenerateCode(a, b, c)` seeds it from the area's three keyword IDs
as `1000000a + 1000b + c`. The next four draws become `fieldSeed` and `dungeonSeed[3]`.
It then rolls the field type (0–10), weather, dungeon size, ground, object density,
area level, and enemy, item, and circle offsets. Each keyword's `WORDPARAM` (`word_a1`–
`word_c4`) overrides those rolls in ascending priority, with 255 meaning "keep the
roll". An `eventAreaInfo` entry whose three words and server match overrides them again.
A weather table then limits the weather per field type.

On entering a field, `WORLD_MAN::GO` reseeds with `fieldSeed` and calls `WORLD::Init`
and `WORLD::Generate`. Only the number of draws matters, not their ranges. `Init` makes:

- 700 draws (100 `SNOW` of type 0) for light snow or 1,600 (200 of type 1) for heavy
  snow, as `GetWeather` reports from the field type and weather.
- 112 draws (16 fireflies, `SNOW` type 2) for field type 0.
- 21 draws (one `fieldrand(300)` and five `SetSmoke2d`) for field types 2, 3, 5, and 6.

`Generate` then:

1. Fills the 80×80 `FIELD::map` with `fieldrand(64)` (`MakeField(0)`).
2. When arriving through a gate, marks and flattens the start area at cell (20, 20).
3. Raises one large hill (size `20 + fieldrand(10)`) and three, five, or eight small
   ones (`10 + fieldrand(10)`) by ground type. `WORLD::MakeHill` makes a `FRACTAL2` patch
   and tries up to 100 positions free of hills. The patch replaces the heights there and
   marks the 40×40 `mnt` grid. `FRACTAL2::Generate` sets five spline keys per row
   (`fieldrand(128)` at the edges and `fieldrand(768)` inside), fits a natural cubic
   spline across each row and then down each column, and clamps negative heights to 0.
4. Places the dungeon entrance (`SetDungeonEnter`), at least 8,000 units from the start.
5. Places a lake (`SetLake`) for field types 2, 3, 8, 9, and 10.
6. Places up to 20 key, 30 sub, 35 base, and 35 tree objects from the GCMN
   `*ObjTABLE` lists, scaled by object density (×0.8, ×0.9, or ×1). Each object picks a
   random cell that is free in the `check` grid. Flag 2 or 4 also requires no hill, and
   flag 8 requires a quad height range of at most 64. A call gives up after 300 rejected
   cells. Flag 2 flattens a 3w×3h patch and hides the tile, since the object brings its
   own ground. Field type 1 places rows of three to five trees instead.
7. Lays a cover decal on one cell of each visible 40×40 tile (`SetCover`), picking a
   floor texture `TEX_sfXflo_2`–`8`; the base floor is `TEX_sfXflo_1`.

`FIELDINFO` names the field type's CCS (`FIELD_A` for type 0 through `FIELD_P`), which
holds the floor chip (`MDL_sfX5tur1`), the cover chips, and the object clumps.
Tiles are 1,200 units. A port of these steps that emulated float32 was not compared
with an in-game height grid, and the PS2 FPU rounds toward zero, so exact heights are
unconfirmed.

Dungeon floors are assembled in a similar way. `DUNGEON::Generate`, `MakeFloor`,
`MakeRoom`, and `MakeRealMap` lay out rooms on a 10-floor grid of 15 rooms, and
`SetRoom`, `SetDoor`, `SetObject`, and `SetLight` place each room's pieces.

### Characters

The main image's `spcCCSTbl`, `pcCCSTbl`, and `npcCCSTbl` list the files of three
DATA.BIN categories. `spc` holds the 18 party bodies, `pc` holds townspeople and
other player characters, and `npc` holds shopkeepers, Grunties, and other non-player
characters.

GCMN's `npcTbl` (`ccNpcTable[175]`) names each character. Each entry starts with a
`ccCharBaseParam`: a display name, a key, a type, and an id. A `ccEntry` follows at
`0x28`, and its file list at `0x68` holds the category and CCS name.
Party characters use the keys `EVSPC03`–
`EVSPC17`, matching the voice banks `SPC03`–`SPC17` and the order of `voiceData`,
which starts with Kite, Mia, and Orca. The other party members are:

| File | Character | File | Character |
| --- | --- | --- | --- |
| `CBU2BODY` | Marlo | `CWM1BODY` | Elk |
| `CHB2BODY` | Sanjuro | `CTU2BODY` | Natsume |
| `CLA1BODY` | Nuke Usagimaru | `CBU5BODY` | Rachel |
| `CBU1BODY` | Balmung | `CLA2BODY` | Gardenia |
| `CTU3BODY` | Moonstone | `CHA2BODY` | Terajima Ryoko |
| `CHA1BODY` | Piros | `CHB1BODY` | BlackRose |
| `CWM3BODY` | Wiseman | `CWM4BODY` | Mistral |
| `CWM2BODY` | Helba | | |

Kite, Mia, and Orca have no `npcTbl` entry. `mother.cpp` always loads `CTU1BODY`,
the player character, so it is Kite. `CBU3BODY` is Mia and `CBU4BODY` is Orca, as
identified from rendered models.
Townspeople share a few body files; for example, `CTH_K` serves Benkei, Nekoski,
Crest, and others. `RTPC1`–`3` (`cva2`, `cwi2`, `chk2`) are variants of the
`CTVAL`, `CTWIT`, and `CTH_K` bodies. No `npcTbl` entry uses them, so they are
probably generic town avatars. The `CSIG_*` files are the cast of the in-game TV
show (Tsukasa, Mimiru, Bear, Subaru, Crim, Silver Knight, BT, Sora, A-20).

### Textures and palettes

A `Texture` chunk holds texture, palette, and blit-group ids, then the fields of
`ccTexChunkDesc` (`dungeon.h`): flags, a GS pixel format (`0x13` 8-bit indexed,
`0x14` 4-bit indexed), a mip count, an alpha-test reference (usually `0x70`), and
base-2 width and height. Two bytes are always `0xCDCD`, MSVC's uninitialised fill.
A `ccBuffPos` gives the texture's position in GS memory in 1024-wide framebuffer
coordinates, such as (896, 0); a word count, the pixels, and any mip levels, each
with its own position and word count, follow. Of 4,306 textures,
4,046 are 8-bit and 260 are 4-bit. Rows are stored bottom-up, and 4-bit pixels put
the first pixel in the low nibble.

A `Clut` chunk holds its id, a blit-group id, two unknown words, a colour count,
and RGBA colours. Palettes are linear, not in the PS2 CSM1 block order, and alpha
uses the PS2 scale, where `0x80` is opaque.

### Streams

The `STREAM` archives are sequences of gzip members on sector boundaries, each
recording its file name (`str0001.tmp`, `title1_st1.tmp`) and padded with `0xFF`. A
cutscene is usually two members: `<name>e.tmp` with its models and textures, loaded
before it plays, and `<name>.tmp` with the streamed frames. `STR1` and `STRCMN` are
the Japanese-voice archives and the `E` files the English ones; 100 of the 133
English members are identical to the Japanese member of the same name and are
unpacked once, under the Japanese archive, so one edit changes both.

The executable finds members through `strtbl.cpp`'s and `strtblp.cpp`'s
`STREAMDATA` tables (`include/source/strtbl*_files.inc`). A cutscene's first entry
gives its byte offset in `STRCMN.BIN` (type 0) or `STR<type>.BIN`; the others give
each member's offset from there, compressed size, and decompressed size. The
`str7000` continuation tables share `str7000Tbl`'s base, and tables for the other
volumes point at files not on this disc. `streams.json` keeps each member's retail
offset and the retail tables, so packing moves every entry that pointed at a member
to where that member now lands. Gzip members are cached in `build/stream-cache/` by
their folder's file sizes and times, so repacking compresses only edited cutscenes.

A streamed member's setup chunks are followed by a `Frame` chunk and then every
frame's chunks to the end of the file; `ccs.py` writes those as `frames.json`, one
line per chunk (`tools/assets/frames.py`). `F_Top` lines are `{"frame": n}`, `F_Pcm`
lines `{"pcm": blocks}`, and the rest `{"type": name, "v": [words]}`, where a word is
written as a float when it reads as an ordinary float32 and as an integer otherwise.
An `F_Obj` line is the object, 0, position, rotation (degrees), scale, alpha, and a
flag. `F_Camera` repeats the position of a camera object's `F_Obj`; what its other
words do is not yet known. Most DATA.BIN files end with a `Frame` chunk and a single
end marker, which stays inline in `ccs.json`.

Cutscene audio is 16-bit stereo at 48 kHz in blocks of 256 samples per channel,
left and right alternating. The `Pcm` setup chunk holds the first 64 blocks per
channel and each frame's `F_Pcm` chunk 6 or 7 (about 1,600 samples per channel at 30
frames per second). `audio.wav` holds them all in order, so audio can be edited in
place; every chunk takes back as many samples as it held, so the length cannot
change. All 1,289 CCS files, including 144 frame streams and 132 with audio, rebuild
byte for byte.

## Sound

`SNDDATA.BIN` holds 79 Sony sound banks, each starting on a sector: an HD header, the
bank's SQ sequences (none to three, 150 in all), 0xFF fill to the next sector, then
the BD body of ADPCM samples, filled with 0xFF to the next sector. Chunk tags are two
byte-reversed words (`IECSsreV` is `SCEI` `Vers`). The header's Head chunk gives the
header and body sizes and where its four indexed chunks start: `Vagi` (each sample's
offset in the body, rate, and loop flag), `Smpl`, `Sset`, and `Prog` (0x24 bytes plus
0x14 per split). An indexed chunk is its last index, an offset table (-1 for an empty
slot), and its entries in order. `snddtbl`'s `SQ_LOAD` entries give each bank's
offset and the sizes of its header, three sequence slots, and body; `sndSYS` loads
the header and sequences as one block, a slot after the last, so an empty slot takes
no space. `commseTbl` gives the shared sound effect bank, the first.

Banks unpack to `DATA/SNDDATA/<bank>/`, named after the first table entry that loads
them (`commse` for the shared bank, `sqDataTitle0`, `sqDataTown3`, and so on), with
`bank.json` holding the `Smpl`, `Sset`, and `Prog` entries as hex.

Samples are WAVs at their own rate (44.1, 22.05, or 11.025 kHz, and some a few hertz
off 44.1 kHz). All 1,013 begin with a silent
block; a looped sample (314) flags its blocks 2, with 6 at the loop start and 3 on its
last block, and the others end with a block flagged 1 and a fixed end block. A WAV
keeps its loop in a standard `smpl` chunk and its blocks' filter and shift bytes in a
`vagh` chunk. Decoding keeps everything a nibble holds, so while a WAV's samples match
its `vagh` chunk, packing rebuilds its retail blocks; the few blocks where a decoded
value was clamped are kept whole in the chunk. Sound editors drop unknown chunks, so
a saved WAV is encoded afresh (choosing each block's filter and shift for the least
error) with the loop from its `smpl` chunk, rounded down to a 28-sample block.

Sequences are format 0 MIDI files at 480 ticks per quarter note. SQ streams differ
from MIDI tracks in that a note-off has only its key, and an event whose last data
byte has its top bit set is followed by the next with no delta time. Under running
status a one-byte event cannot carry that flag; the game's sequences also write
10,875 other zero deltas out, with no rule the events show, so `bank.json` records
them with a hash of the events, and they apply while the events are unchanged. A meta
event ends running status. Packing accepts format 0 and 1 files, merging tracks,
dropping note-off velocities, and keeping only tempo and end-of-track meta events,
the only ones the game's sequences use. The end of track's time is kept: sequences
loop on it.

Packing lays the banks out again and regenerates `snddtbl_tables.inc` for
`src/source/snddtbl.cpp`. An `SQ_LOAD` entry in `SNDDATA.json` names its bank and
which of the bank's sequences fills each slot, or is null (all -1) or 0 (all zero);
`typeI[2]` loads 57,280 bytes more body than its bank holds, kept as `bdExtra`. All
79 banks, 1,013 samples, and 150 sequences rebuild byte for byte.
With a `commse` sample lengthened by 3,200 bytes (moving every later bank by two
sectors) and the title music's tempo doubled, a full boot loaded the title, desktop,
and Mac Anu banks from their new offsets; `sndSYS` waits for each body transfer to
match its table size.

The voice banks are headerless 16-bit PCM. Character banks (`SPC00`–`SPC17`) are
mono; `BGM.BIN` is stereo with alternating samples. `SEWORDS.IRX` streams them by
SPU block transfer, which plays at 48 kHz: `_BgmRaw2SpuMono` copies each 512-byte
mono block to both channels without resampling. The EE sends it a file name, offset,
size, mode, and volume.

`spcVoiceData` in `sndlib` names the 18 character banks, and `voiceData` points to
each character's line table in GCMN's `seWavTbl` (`voiceKiteTbl`, `voiceMiaTbl`, …;
`voiceDataE` and `…TblE` for English). A table is a list of `{offset, size}` pairs;
offsets are sector-aligned. The tables describe 6,012 lines, each starting and ending
in silence, and the last line of each table ends at its bank's end.

`voicetbl` holds the message-voice tables that `sndlib`'s dispatcher plays through
`evVoiceFile` (`…E` for English): the eleven enemy tables (`chibigusoTbl` to
`woodTbl`) share `PGUSO.BIN`, then `fountainVoiceTbl` uses `FOUNTAIN.BIN`,
`partyInOutVoiceTbl` `PARTY.BIN`, `spcTalkVoiceTbl` `SPCTALK.BIN`, `presentVoiceTbl`
`PRESENT.BIN`, and the four `inu…VoiceTbl` tables `INU.BIN`. `{-1, -1}` marks no line.
Lines in a bank shared by several tables are named after their table, such as
`chibiguso_000.wav`. `fidhellVoiceTbl` points to `BOSSTALK.BIN`, which is not on the
disc, so `voicetbl.json` keeps its recorded values. Unpacking and packing every voice
bank reproduces the banks and both includes byte for byte.

## Open questions

- The texture flags (`0x1`, `0x5`, `0x9`, `0x10`, …) and blit groups.
- Model draw flags, the normal flag values other than 0, and vertex colours.
- Unresolved controller modes, the Hit attributes and unused vertex block, and Eff flag/UV units.
- Which town file each `RT_MODELTABLE` serves.
- A RAM dump of `FIELD::map` to verify generated fields, and the dungeon generator.
- Object rotation (`rotflag`), animated props beyond frame 0, and lake water surfaces.
- Materials whose textures are not in the same file, as in `TOWN03`.
- The code that loads `RTPC1`–`3`.
- Line tables for the `EVVOL` banks.
- The fields of the sound banks' `Smpl`, `Sset`, and `Prog` entries, and the play types in `snddtbl`.

[imoqReader](https://github.com/CharlesEnding/imoqReader),
[StudioCCS](https://github.com/NCDyson/StudioCCS), and the
[Blender CCS importer](https://dothack.org/files/file/127-blender-ccs-importer)
also document CCS. The texture and palette layout here agrees with imoqReader;
everything else was checked against the game's own decoders and the extracted files.
