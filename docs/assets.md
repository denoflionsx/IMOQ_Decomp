# Assets

How the game stores its data, and how `tools/assets/assets.py` unpacks it into editable
files and packs it back.

## Editing and rebuilding

Extract the disc to `iso/disc/` and run `tools/setup.py`, which builds the pinned GNU
gzip 1.2.4. Then:

```sh
7z x "game.iso" -oiso/disc
cp "game.iso" iso/game.iso                # optional: enables the disc image
python tools/assets/assets.py unpack      # iso/disc (and iso/game.iso) -> disc/
python tools/assets/assets.py pack        # disc/ -> build/disc/
python tools/assets/assets.py check       # compare build/disc/ with config/disc.sha1
```

`disc/` is ignored by Git; `--src` selects another tree. Unedited files pack byte for
byte.

The executables build only through `configure.py` and `ninja`. Edits that change them
(text and parameter tables, file tables when files resize, fonts) go through their
sources: `pack --tables include` writes the changed values into the files that define
each table (under `include/` and `src/`), and `pack --fonts assets/main/vu` overwrites
the extracted font sheets (configuring extracts them again). Then compile and build the
image:

```sh
python tools/assets/assets.py pack --tables include --fonts assets/main/vu
ninja build/SLUS_202.67.elf build/GCMN.PRG.rom build/DEMO.PRG.rom build/DESKTOP.PRG.rom build/TOPPAGE.PRG.rom
python tools/assets/assets.py image       # build/disc/ and --programs (build/) -> build/game.iso
```

An unedited tree leaves `include/` unchanged and the image matches `config/image.sha1`.

| Disc file | Editable form |
| --- | --- |
| `DATA/DATA.BIN` | `DATA/DATA.BIN.json` and one CCS folder per file under `DATA/DATA.BIN/<category>/` |
| CCS file | `ccs.json`, `textures/*.png`, `palettes/*.png`, `models/*.json`, `collisions/*.json`, `animations/*.json`, and for cutscenes `frames.json` and `audio.wav` |
| `STREAM/*.BIN` | `STREAM/streams.json` and one CCS folder per member |
| `DATA/SNDDATA.BIN` | `DATA/SNDDATA/SNDDATA.json` and per bank `bank.json`, WAV samples, and MIDI sequences |
| `VOICE/`, `VOICE_E/` | one WAV per line (or per bank) with `<bank>.json`; `VOICE/seWavTbl.json` and `VOICE/voicetbl.json` |
| executable text and tables | `TEXT/<unit>.json` (see [Text](#text) and [Item lists](#item-lists)) |
| executable fonts | `FONT/<font>.png` and `FONT/spacing.json` |
| `PSS`, `MODULES`, `ICON.BIN`, `OUTSIDE.BIN` | copied unchanged |

JSON keeps one record per line. Floats are written in the shortest form that keeps
their float32 bits.

| Module | Handles |
| --- | --- |
| `assets.py` | command line |
| `archive.py`, `stream.py` | gzip members, `DATA.BIN`, `STREAM` |
| `sound.py`, `adpcm.py`, `midi.py`, `voice.py` | sound banks, SPU ADPCM, SQ sequences, voice banks |
| `text.py`, `table_units.py`, `item_tables.py`, `font.py` | executable text, tables, item lists, fonts |
| `executable.py` | reading the executable and overlays; generated includes |
| `ccs.py`, `chunks.py`, `setup_chunks.py`, `frame_chunks.py` | CCS folders and chunk records |
| `model.py`, `collision.py`, `animation.py`, `frames.py` | models, collision, animations, frame streams |
| `gltf.py` | Blender export and import |
| `iso.py` | disc image |
| `png.py`, `wav.py`, `f32.py`, `jsonfmt.py` | file formats and JSON layout |

## Disc

| Path | Size | Contents |
| --- | ---: | --- |
| `SLUS_202.67`, `DATA/*.PRG` | 3.8 MB | Main executable and overlays |
| `DATA/DATA.BIN` | 137 MB | 19 categories of gzip CCS files |
| `DATA/SNDDATA.BIN` | 42 MB | Sony HD/BD sound banks and SQ sequences |
| `DATA/ICON.BIN` | 1 MB | Memory card icon |
| `STREAM/STR1{,E}.BIN`, `STRCMN{,E}.BIN` | 841 MB | gzip CCS cutscenes; `E` is English |
| `VOICE/`, `VOICE_E/` | 1.36 GB | Headerless PCM voice and BGM banks; `_E` is English |
| `PSS/*.PSS` | 84 MB | MPEG movies |
| `MODULES/*.IRX` | 0.4 MB | IOP modules, including `SEWORDS.IRX` for streamed voice and BGM |
| `OUTSIDE.BIN` | 1 MB | Zeros |

The image (`iso.py`) is ISO 9660. `iso/header.bin` holds everything before the first
file (system area, descriptors, path tables, directories), `iso/tail.bin` the data
after the last, and `iso/layout.json` each file's directory record. Files stay in
retail order and are packed contiguously; a file that grows moves later files, and
packing patches their records and the volume size. The game opens files by path.

`SLUS_202.67` is the retail ELF with its `main` section replaced by the built load
image, or the linker's ELF if main's size changed. The overlays link after main and
the heap after the largest overlay, so edits may resize any image.

## DATA.BIN

`filelib.cpp` loads files by category. `categoryPathTbl` names the categories (`cmn`,
`gcmn`, `demo`, `desktop`, `toppage`, `menu`, `effect`, `equip`, `skill`, `spc`, `pc`,
`npc`, `gimmick`, `enemy`, `boss`, `town`, `field`, `dungeon`, `event`); category 19
opens loose files under `cdrom0:\DATA\`. `cateCDOfsTbl` gives each category's byte
offset as a 64-bit value and `categoryFDTbl` its file table of `FILEDATA`:

| Offset | Type | Field |
| ---: | --- | --- |
| `0x00` | `char[32]` | File name; an empty name ends the table |
| `0x20` | `int` | Offset within the category |
| `0x24` | `int` | Compressed size |
| `0x28` | `int` | Decompressed size |

Every file is a gzip member recording its name and time, compressed by GNU gzip 1.2.4
at level 6 (newer gzip differs in the final bytes of some). Files and categories are
sector aligned and zero padded. `DATA.BIN.json` keeps each member's gzip header, and
packing regenerates `include/source/datatbl_*.inc` from the new layout.

## Streams

The `STREAM` archives are gzip members on sector boundaries, padded with `0xFF`. A
cutscene is usually two members: `<name>e.tmp` (models, textures, setup) and
`<name>.tmp` (streamed frames). English members identical to the Japanese member of
the same name are unpacked once, under the Japanese archive.

`strtbl.cpp` and `strtblp.cpp` find members through `STREAMDATA` tables. A cutscene's
first entry gives its offset in `STRCMN.BIN` (type 0) or `STR<type>.BIN`; the others
give each member's offset from there and its sizes. `streams.json` keeps each member's
retail offset and the retail tables, and packing moves every entry that pointed at a
member to where it lands. Entries for other volumes' files are kept. Gzip members are
cached in `build/stream-cache/`, so repacking compresses only edited cutscenes.

## CCS

A CCS file is a chunk stream: a 16-bit type, a 16-bit tag (usually `0xCCCC`; `0x0000`
for stream `Pcm`, `Frame`, and `Setup`), a size in words, and the payload. `ccStream`
reads only the type. The size is wrong for `Texture` and `Model`; their extents come
from their contents.

A file starts with `Header`, `Index`, and `Setup`, then setup chunks, then a `Frame`
section whose frames each start with `F_Top`. Types come from `DecodeSetupSection` and
`DecodeFrameChunk` in `libccs2`:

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

`ccs.json` lists the chunks in order. `Header` gives the file `name`, `version`,
`frames`, and per-scene sizes. `Index` lists the source 3ds Max scenes and the 32-byte
object names (`TEX_…`, `OBJ_…`, `ANM_…`); object references elsewhere are indices into
it, and `name` fields are labels ignored when packing. Setup records are decoded into
named `fields` (`setup_chunks.py`), with padding kept and list counts derived. Chunks
no codec reads stay as hex.

| Chunk | Contents |
| --- | --- |
| Obj | object, parent, model, shadow |
| Obj2 | object, inheritance, modifier, layer, shadow layer |
| ExtObj | object, parent, linked object of the same name |
| Material | material, texture, alpha, `crop_u`/`crop_v` |
| Clump | clump, then the object ids of its hierarchy |
| Bbox | bbox, model, minimum and maximum |
| DummyPos, DummyPosRot | object, position, rotation |
| Eff | texture, flags, depth offset, alpha reference, rectangle, then U/V/transparency patterns |

### Textures and palettes

A `Texture` holds texture, palette, and blit-group ids, then `ccTexChunkDesc`
(`dungeon.h`): flags, GS format (`0x13` 8-bit, `0x14` 4-bit indexed), mip count, alpha
reference `aref` (usually `0x70`), and base-2 width and height. Two bytes are always
`0xCDCD`, MSVC's uninitialised fill. A `ccBuffPos` gives its GS memory position, then a
word count, the pixels, and each mip level. Rows are stored bottom-up; 4-bit pixels put
the first pixel in the low nibble. A `Clut` holds its id, blit group, two unknown words,
a colour count, and linear RGBA colours with `0x80` as opaque alpha.

`textures/*.png` are indexed images whose palette is the texture's CLUT, so edits must
stay indexed; PNG alpha is the PS2 alpha rescaled to 0–255. Mip levels are separate
PNGs. Palettes no texture uses go to `palettes/`. `ccs.json` keeps the remaining
texture fields (CLUT, blit group, `flag`, `psm`, `aref`, VRAM `x` and `y`) and CLUT
fields (blit group, `flag`, `cpsm`, VRAM position).

### Models

`models/*.json` (`model.py`) has one line per vertex with the stored integers. A
`Model` holds an id, a scale, a kind, a part count, `flags` (low two bits select
blending), a signed `depth_offset`, and a `reserved` word, then its parts:

| Kind | Part layout |
| --- | --- |
| `0x0` rigid | parent, material; position, normal, colour, UV per vertex |
| `0x4` skinned | rigid parts, then a skinned part: weights (bone-local position and joint word), normals, UVs |
| `0x8` shadow | positions and index words |
| `0x600` morph target | parent, material; position and normal per vertex |

The kind's low bit is a flag. A position is a signed 16-bit triple times
`scale / 4096`, padded to a word. A normal is three signed bytes and a strip flag: 0
closes a triangle with the previous two, any other value restarts the strip. UVs are
signed 16-bit values in 1/256 of the texture. A joint word's upper six bits index the
model's clump nodes; bit 9 ends a vertex, bit 8 marks a single full weight, and the low
byte is the weight out of 255. Vertices have one or two weights. A model uses the clump
that contains its object.

### Hierarchy and animation

`Obj` chunks form the scene hierarchy. Characters are 3ds Max bipeds (`OBJ_t0 pelvis`)
about 140 units tall with Z up. An `Anime` holds an id, a frame count, and a size, then
a nested chunk stream of controllers and frame records. `ExtObj` links its objects to
the scene objects of the same name.

`animations/*.json` (`animation.py`) names each controller's tracks. An object
controller (`0x0102`) has position, rotation (degrees, applied Z, Y, X), scale, and
alpha; material controllers have U/V; light controllers have transform, packed colour,
intensity, and attenuation or cone. Its mode word has three bits per track: 1 is one
value and 2 a list of `[frame, values...]` keys. Packing updates the modes of edited
tracks and keeps other bits.

Frame records (`frame_chunks.py`) appear under `fields` in animations and
`frames.json`: object transforms, camera components (`rotation_w` is unidentified),
material U/V, light colour and attenuation, shadow, morph weights, and notes. Optional
components follow field presence. Vertex frames hold signed 16-bit triples per mesh.

### Collision

`collisions/*.json` (`collision.py`) holds `hit`, `parent`, `padding`, and groups of an
`attribute` word and triangles. Each triangle has three `vertices` and three `extra`
points; `Decode_Hit` uses the first block and discards the second, whose meaning is
unknown. Add or remove whole triangles; packing derives the counts. The game computes
planes and bounds when loading.

### Frame streams

A streamed member has every frame's chunks after its `Frame` chunk. `frames.json`
(`frames.py`) has one line per chunk: `{"frame": n}` for `F_Top`, `{"pcm": blocks}` for
`F_Pcm`, named `fields` where known, and `{"type", "v"}` words otherwise. Short streams
without audio stay inline in `ccs.json`.

Cutscene audio is 16-bit stereo at 48 kHz in blocks of 256 samples per channel, left
and right alternating. The `Pcm` setup chunk holds the first 64 blocks per channel and
each `F_Pcm` 6 or 7. `audio.wav` holds them in order; its length cannot change.

### Level placement

Town and event-area meshes are placed by code, not by the file. `STATIC_MODEL_INFO`
(`sobj.h`) is `{type, model name, postype, position name, clip}`, and
`STATIC_OBJ_INFO` adds an animation name. GCMN's `RT_MODELTABLE00`–`05`,
`RT_OBJTABLE…`, `EA_MODELTABLE…`, and `EA_OBJTABLE…` hold 222 entries. `postype` 1
takes the position from a `DummyPos`, 2 position and rotation from a `DummyPosRot`;
0 is already in world space.

### Generated areas

Fields and dungeons are generated at run time; the `field` and `dungeon` files hold
tiles, props, skies, and textures. Generation draws from `fieldrand(n)` (`world_man`):
`seed = (seed * 109 + 1021) mod 0xFFFFFFFE` with 32-bit wrapping, returning `seed mod n`.

`WORLD_MAN::SimGenerateCode(a, b, c)` seeds it with `1000000a + 1000b + c` from the
area's keyword IDs. The next four draws are `fieldSeed` and `dungeonSeed[3]`. It then
rolls the field type (0–10), weather, dungeon size, ground, object density, area
level, and enemy, item, and circle offsets. Each keyword's `WORDPARAM` overrides them
in ascending priority (255 keeps the roll), then a matching `eventAreaInfo` entry. A
weather table limits the weather per field type.

`WORLD_MAN::GO` reseeds with `fieldSeed` and calls `WORLD::Init` and
`WORLD::Generate`. `Init` draws 700 (light snow) or 1,600 (heavy snow) times, 112 for
field type 0's fireflies, and 21 for field types 2, 3, 5, and 6. `Generate` then:

1. Fills the 80×80 `FIELD::map` with `fieldrand(64)`.
2. When arriving through a gate, flattens the start area at cell (20, 20).
3. Raises one large hill (`20 + fieldrand(10)`) and three, five, or eight small ones
   (`10 + fieldrand(10)`) by ground type, each a `FRACTAL2` patch at one of up to 100
   free positions. `FRACTAL2::Generate` sets five spline keys per row
   (`fieldrand(128)` at the edges, `fieldrand(768)` inside), fits natural cubic splines
   across rows and then columns, and clamps negative heights to 0.
4. Places the dungeon entrance at least 8,000 units from the start.
5. Places a lake for field types 2, 3, 8, 9, and 10.
6. Places up to 20 key, 30 sub, 35 base, and 35 tree objects from GCMN's `*ObjTABLE`
   lists, scaled by density (×0.8, ×0.9, ×1), each on a random free cell (flags 2 and
   4 also need no hill, flag 8 a height range of at most 64; 300 tries). Flag 2
   flattens and hides the tile. Field type 1 places rows of three to five trees.
7. Lays a cover decal (`TEX_sfXflo_2`–`8`) on one cell of each visible 40×40 tile.

`FIELDINFO` names each field type's CCS (`FIELD_A` through `FIELD_P`). Tiles are 1,200
units. Dungeon floors come from `DUNGEON::Generate`, `MakeFloor`, `MakeRoom`, and
`MakeRealMap` on a 10-floor grid of 15 rooms.

### Characters

`spcCCSTbl`, `pcCCSTbl`, and `npcCCSTbl` list the `spc` (party), `pc` (townspeople and
other players), and `npc` (shopkeepers, Grunties) files. GCMN's `npcTbl` names each
character: a `ccCharBaseParam` (name, key, type, id), then a `ccEntry` whose file list
gives the category and CCS name. Party keys `EVSPC03`–`EVSPC17` follow the voice banks
and `voiceData`, which starts with Kite, Mia, and Orca:

| File | Character | File | Character |
| --- | --- | --- | --- |
| `CTU1BODY` | Kite | `CBU3BODY` | Mia |
| `CBU4BODY` | Orca | `CBU2BODY` | Marlo |
| `CWM1BODY` | Elk | `CHB2BODY` | Sanjuro |
| `CTU2BODY` | Natsume | `CLA1BODY` | Nuke Usagimaru |
| `CBU5BODY` | Rachel | `CBU1BODY` | Balmung |
| `CLA2BODY` | Gardenia | `CTU3BODY` | Moonstone |
| `CHA2BODY` | Terajima Ryoko | `CHA1BODY` | Piros |
| `CHB1BODY` | BlackRose | `CWM3BODY` | Wiseman |
| `CWM4BODY` | Mistral | `CWM2BODY` | Helba |

Kite, Mia, and Orca have no `npcTbl` entry; `mother.cpp` always loads `CTU1BODY`.
Townspeople share bodies (`CTH_K` serves Benkei, Nekoski, Crest, and others). `RTPC1`–`3`
are variants of `CTVAL`, `CTWIT`, and `CTH_K` that no `npcTbl` entry uses. `CSIG_*` is the cast of the
in-game TV show.

## Blender

```sh
python tools/assets/assets.py blender disc/DATA/DATA.BIN/field/FIELD_K.CCS
```

With no folder, every CCS folder is exported. Each export writes
`<folder>/blender/<file>.gltf` (`gltf.py`): a node per object at its rest pose (frame 0
of the first animation driving it), a mesh per model under its object, materials
`m<id>_<name>` with the textures embedded, and an animation per `animations/*.json`
at 30 frames per second. Edit in Blender and export glTF over the same file, keeping
names, vertex colours, shape keys, and skinning; packing imports it.

| Model kind | In Blender |
| --- | --- |
| rigid | a mesh |
| morph target | a shape key of the rigid model it deforms |
| shadow | a mesh with the material `shadow` |
| skinned | a mesh skinned to an armature built from its clump |

A skinned model's rigid parts follow one bone each and use `m<id>p<part>_<name>`.
Meshes import at the rest pose (`<file>.basis.json`); posed bones and object nodes are
animation, and only a mesh's own node transform moves its vertices. Blender drops a
bone's rest scale and rebinds the skin around it, so each joint converts through its rest
times the glTF's inverse bind, and a vertex blended over several joints through the
inverse of its blended inverses. Rebuilt keys keep a mirrored track's scale signs where
Blender moved them to another axis. Mirrored nodes are exported with X flipped. Morph targets whose base is in another file stay
JSON only.

Materials are opaque, alpha-tested at `aref / 128` (the GS TEST register compares
against `aref * t >> 7`), or blended for translucent materials, textures without a
reference, and shadows. They are double-sided because strips wind both ways. Textures
are edited in `textures/`, not through Blender.

Importing rebuilds only models whose triangles changed: positions snap to the 16-bit
grid, normals to length 64, colours and UVs to their stored precision, and triangles
are restripped. Comparisons allow for Blender's 8-bit sRGB colours and recomputed
normals. Blender writes colours as `COLOR_1`, so the last non-white colour set is used
and alpha is kept from the original.

Object controllers export as stored: the runtime interpolates positions and scales
linearly and rotations along the shortest arc, as glTF does. Out-of-order retail keys
the runtime never reaches are dropped. Importing compares each track at every played
frame and key, allowing 0.2 mm, 0.06°, and 0.0002 of scale (Blender holds a channel
that varies by less than 0.0001 as constant). Blender resamples every frame of its scene
(24 per second by default) and interpolates quaternions component-wise, so a linear or
step track keyed off our frames or at even steps is compared at its own keys, against
either interpolation. Cubic tracks are compared at every frame. A changed track takes the
glTF's keys on whole frames, or one key per frame. Material, light, alpha, and frame
records stay JSON only.

glTF is Y-up in metres: a game vertex (x, y, z) is (x, z, -y), and 1 unit is 1 cm.

## Text

`TEXT/<unit>.json` (`text.py`) decodes a unit's strings from Shift-JIS to UTF-8.
Control codes stay as text (`#0` is the player's name, `#R` and `#W` set colours). A
byte Shift-JIS cannot decode is written `«81AD»`; guillemets are not in Shift-JIS.
Tables ending in `p` are Japanese. Packing writes changed values into the unit's
tables, wherever its source defines them.

Retail strings may carry extra NULs that keep their size (MWCC aligns strings of 16
bytes or more to 16, shorter ones to 8). Unpacking recovers them: messages get extra
empty lines, mail bodies a `pad` count.

| Unit | Contents |
| --- | --- |
| `strmsg` | cutscene subtitles (`ccEvMsgData`: mode, speaker, three lines) |
| `evmsg` | event dialogue, each group followed by its `evMsgTbl` pointer table (`{"pointers": [...]}`) |
| `msgtbl` (GCMN) | field, shop, and character messages and their pointer tables |
| `mailtbl`, `mailtblp` (DESKTOP) | replies (`ReMail`) and mails (`MailTbl`) |
| `bbsmsg`, `bbsmsgP` (TOPPAGE) | message board posts and threads |
| `menumsg`, `spcchat` (GCMN), `rtownnpc` (GCMN), `loaddisp` | strings and string arrays |
| `itemtbl`, `equiptbl`, `skilltbl`, `BossSkilltbl`, `LvUpPar`, `enemytbl`, `bosstbl`, `npctbl`, `gimtbl` (GCMN) | parameter tables |
| `chartbl` (DEMO) | party characters' starting parameters |
| `srdata` (DESKTOP) | staff roll |
| `book` (GCMN), `world_man` | book messages and rewards; world keywords and generation tables |

`ccMessage::SetMsg` reads three NUL-terminated lines, so lines after the third must
stay empty. A mail's replies are indexes into the reply table; the compiler copies
them at start-up, so unpacking reads them from `__sinit_mailtbl.cpp`.

String units keep objects in source order, since strings are emitted in order of first
use. A string with embedded NULs is a list of lines. Only `rtownnpc`'s chat tables are
generated.

Parameter rows keep every field under its DWARF name. Codes such as `"R000"` are
four-character constants. Pointers name their symbol: an entry function by its
unmangled name, a message table, or an animation table. `"clut"` is a `char[30]`. A
string pooled with another must change with it, or the pool splits.

Packing keeps each table's spelling in source (`splice.py`): the generators produce the
whole declaration, and only literals whose value changed are replaced, in the file that
spells them, including an included `.inc` piece. Braces, comments, padding NULs, number
style, and macros stay as written. An initializer whose shape changed, or an edit to a
value a macro supplies, replaces that initializer whole. Unedited data writes nothing.

`book` and `world_man` keep their declarations in source order (`table_units.py`);
message chains name another message in the same unit. `srdata`'s first page and the
`TEX_xds_url0` page point at null: `g_srDataTop` and `g_srDataHomePage` did not survive
the link.

Moving data is safe only where every reference is symbolic. Main still reaches some
overlay addresses by number (`build/undefined_syms_auto_main.txt`), none in data that
text edits move. `msgtbl`'s `tpcMsg0`–`7`, the desktop's name-entry messages
(`namemsg.h`), and strings written in code stay outside the pipeline.

## Item lists

GCMN stores an item as `(category << 16) | index`: categories 0–5 are weapon classes,
6–9 head, body, arm, and leg equipment, and 10–15 the item tables `R`, `D`, `U`, `X`,
`T`, and `E`. `item_tables.py` writes items as a code and name (`"R012 <name>"`), item
stacks with a count (`"R000 x5 <name>"`), and enemies as an `enemyTbl` index and name.
Only the code is read back. Empty slots are null.

| Unit | Contents |
| --- | --- |
| `trapitemlist`, `itemlist` | chest, trapped-chest, Suka box, and time idol drop lists |
| `enelist` | enemy spawn lists by server and field attribute |
| `shoplist` | shop stock |
| `charitem` | starting items |
| `tradelst` | trade rates and offers |
| `fetbl` | fountain equipment orders, one category per list |

`ccMenuCtrl::AreaItem` reads entry `area level offset + floor + 1 + rand() % 5`,
capped at 129, so drop lists keep 130 entries. Lists keep their lengths.

## Fonts

Main links six 4-bit fonts (splat's `vu/` segments). Each is a sheet 16 cells wide,
stored row by row with the left pixel in the low nibble:

| Font | Cell | Glyphs | Contents |
| --- | --- | --- | --- |
| `ef8x16`, `ef12x20` | 8x16, 12x20 | 112 | English |
| `kf14x16`, `kf20x20` | 14x16, 20x20 | 3,440 | JIS X 0208 symbols, kana, and kanji |
| `kfa14x16`, `kfa20x20` | 14x16, 20x20 | 176 | further kanji and emoticons |

`ccKanji::Extract` draws only the English fonts: printable ASCII selects cells from
0x20, and `%0`–`%9` and `%A` onward the cells after 0x5F. `englishFontOfsS` and
`englishFontOfsL` trim each cell's advance; `FONT/spacing.json` holds them. Nothing
references the kanji fonts.

`FONT/<font>.png` holds each pixel's level as a grey value in steps of 17 (black is
background, white full ink), in any PNG mode.

## Sound

`SNDDATA.BIN` holds 79 banks, each on a sector: an HD header, its SQ sequences (none to
three), `0xFF` fill, then the BD body of ADPCM samples, filled to a sector. Chunk tags
are byte-reversed (`IECSsreV` is `SCEI` `Vers`). The Head chunk gives the header and
body sizes and the offsets of `Vagi` (each sample's offset, rate, and loop flag),
`Smpl`, `Sset`, and `Prog`. An indexed chunk is its last index, an offset table (-1
for empty), and its entries. `snddtbl`'s `SQ_LOAD` entries give each bank's offset
and the sizes of its header, three sequence slots, and body; an empty slot takes no
space.

Banks unpack to `DATA/SNDDATA/<bank>/`, named after the first entry that loads them,
with `Smpl`, `Sset`, and `Prog` as hex in `bank.json`. `SNDDATA.json` names each
`SQ_LOAD` entry's bank and slot sequences, or null (all -1) or 0 (all zero);
`bdExtra` keeps the one entry that loads more body than its bank holds. Packing
regenerates `snddtbl_tables.inc`.

Samples are WAVs at their own rate. Each begins with a silent block; a looped sample
flags its blocks 2, with 6 at the loop start and 3 at its end; others end with a block
flagged 1 and a fixed end block. A WAV keeps its loop in a `smpl` chunk and each
block's filter and shift in a `vagh` chunk. While its samples match, packing
reproduces the retail blocks (`adpcm.py`); a WAV saved without the chunk is encoded
afresh, its loop rounded down to a 28-sample block.

Sequences are format 0 MIDI files (`midi.py`). In SQ, a note-off has only its key, and
an event whose last data byte has its top bit set is followed by the next with no
delta; other explicit zero deltas are recorded in `bank.json` and apply while the
events are unchanged. A meta event ends running status. Packing accepts format 0 and 1,
merging tracks and keeping only tempo and end-of-track meta events. Sequences loop on
the end of track.

Voice banks are headerless 16-bit PCM at 48 kHz; `BGM.BIN` is stereo, interleaved.
`SEWORDS.IRX` streams them. `sndlib`'s `spcVoiceData` names the 18 character banks, and
`voiceData` points to each character's line table in GCMN's `seWavTbl` (`…E` for
English): `{offset, size}` pairs at sector-aligned offsets. `voicetbl` holds the tables
`sndlib` plays through `evVoiceFile`; `{-1, -1}` is no line. `fidhellVoiceTbl` points
at `BOSSTALK.BIN`, which is not on the disc. Banks with tables unpack to one WAV per
line; packing moves later lines when one grows and updates `seWavTbl.inc` and
`voicetbl`'s tables.

## Open questions

- Texture flags and blit groups.
- Model draw flags, normal flag values other than 0, and vertex colours.
- Unresolved controller modes, Hit attributes and the unused vertex block, and `Eff` flags and units.
- Which town file each `RT_MODELTABLE` serves.
- Object rotation (`rotflag`), animated props beyond frame 0, and lake surfaces.
- Materials whose textures are in another file, as in `TOWN03`.
- The code that loads `RTPC1`–`3`.
- Line tables for the `EVVOL` banks.
- The fields of `Smpl`, `Sset`, and `Prog` entries, and `snddtbl`'s play types.

[imoqReader](https://github.com/CharlesEnding/imoqReader),
[StudioCCS](https://github.com/NCDyson/StudioCCS), and the
[Blender CCS importer](https://dothack.org/files/file/127-blender-ccs-importer)
also document CCS.
