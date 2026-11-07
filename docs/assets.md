# Assets

Research notes on how the game stores its data. `tools/assets/extract.py` extracts
and checks the formats described here from an extracted disc:

```sh
7z x "game.iso" -odump/disc
python tools/assets/extract.py data       # DATA.BIN -> dump/data/<category>/*.CCS
python tools/assets/extract.py stream     # STREAM/*.BIN -> dump/stream/<archive>/*
python tools/assets/extract.py textures   # CCS textures -> dump/png/
python tools/assets/extract.py walk       # parse every extracted CCS file
```

`dump/` is ignored by Git.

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

The size field is wrong for `Texture` and `Model` chunks. Texture size comes from its
header; models are skipped to the next recognised chunk until their layout is
decoded. With those exceptions all 1,289 extracted CCS files parse to their end.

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

### Textures and palettes

A `Texture` chunk holds texture, palette, and blit-group ids, then flags, a GS
pixel format (`0x13` 8-bit indexed, `0x14` 4-bit indexed), a mip count, base-2
width and height, a word count, the pixels, and any mip levels. Of 4,306 textures,
4,046 are 8-bit and 260 are 4-bit. Rows are stored bottom-up, and 4-bit pixels put
the first pixel in the low nibble.

A `Clut` chunk holds its id, a blit-group id, two unknown words, a colour count,
and RGBA colours. Palettes are linear, not in the PS2 CSM1 block order, and alpha
uses the PS2 scale, where `0x80` is opaque.

### Streams

The `STREAM` archives are sequences of gzip members on sector boundaries, each
recording its file name (`str0001.tmp`, `title1_st1.tmp`). Each decompresses to a
CCS file with camera, light, object, and morph animation per frame. Cutscene audio
is interleaved as `F_Pcm` chunks: 16-bit stereo at about 48 kHz, 30 frames per
second, in alternating 256-sample channel blocks.

## Sound

`SNDDATA.BIN` holds 79 Sony sound banks (an HD header with `Vers`, `Head`,
`Prog`, `Sset`, `Smpl`, and `Vagi` chunks, then a VAG body) and 150 SQ
sequences (`Sequ`, `Midi`). The tags are stored byte-reversed (`IECSdaeH`).
`snddtbl` gives each bank's offset and header and body sizes; `commseTbl` matches
the first bank.

The voice banks are headerless 16-bit PCM. Character banks (`SPC00`–`SPC17`) are
mono; `BGM.BIN` is stereo with alternating samples. `spcVoiceData` in `sndlib`
names the character banks, and `SEWORDS.IRX` streams them.

## Open questions

- Model chunk layout and its true size.
- Voice and BGM sample rates, and how lines are located within a voice bank.
  `voiceData` holds 18 values such as `0x625A10` whose meaning is unknown.
- The texture header's flags, blit groups, and second unknown byte.
- Anime, Clump, Hit, and Eff chunk contents.

[imoqReader](https://github.com/CharlesEnding/imoqReader),
[StudioCCS](https://github.com/NCDyson/StudioCCS), and the
[Blender CCS importer](https://dothack.org/files/file/127-blender-ccs-importer)
also document CCS. The texture and palette layout here agrees with imoqReader;
everything else was checked against the game's own decoders and the extracted files.
