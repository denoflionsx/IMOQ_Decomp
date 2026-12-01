# Vol. 2 (Mutation) sidequests: data for a runner

The Vol. 2 sub events (groups 150–199; 150–157 and 159–168 are present), decoded from the event
scripts, plus the sidequest runner plan (`tools/side_vol2.py`, run by `tools/story_side.py` through
`tools/pcsx2_test.py --test story --side G[,G...]`). Full step detail:

```
python3 tools/evdecode.py --group 157               # one event
python3 /home/den/Claude/steptable.py 155 157 159   # compact step tables
```

Mechanics and reference values are as in [walkthrough_vol1.md](walkthrough_vol1.md); the step rules
from [walkthrough_vol2.md](walkthrough_vol2.md) and [walkthrough_vol3.md](walkthrough_vol3.md)
apply. Every unflagged step is checked every frame, so only the steps on the way to `set event flag
-1` matter; "step repeats" lines (gate nags, NPC chatter) and per-member lines are optional;
"member in party −1" means anyone, and a group whose nag says *"I was told to come alone"* blocks
the words while anyone is along. Spawn type 5 is an enemy entry (the golden goblins, the scene
enemies of G155/G156/G161). An area's steps name the town its gate is in, so gate from that server.

## Deadlines

The Super-ROM's event thread runs **every volume's sub bank in every volume** (`ccThEvent` in
`src/source/evmng.cpp` walks 50–99, 150–199, 250–299 and 350–399 before the active main bank), and
`ccSaveData::ConvGame` keeps event flags and mail. So a Vol. 2 sub event is not lost at the Vol. 3
conversion unless its own header says so:

- **SIGN-02 to SIGN-05 (165–168)** check `number compare [num=2]`, which is `volumeNum == 2`: they
  are lost once G115's ending converts the game.
- **GOB-10 (154) and SERVER2 (163)** need G115 complete. In Vol. 2 that is followed at once by the
  ending (G116), mail 123 and the clear-data prompt, whose answer converts the game, so there is no
  Vol. 2 window: they can only be played from a Vol. 3 save (the runner starts them at
  `vol3_g200.psu`). Whether the Vol. 3 BBS still shows thread 14's post 4 is unverified.
- The others have no volume check. The runner still plays them in Vol. 2.

## Prerequisites from Vol. 1's sub events

| Vol. 2 group | Needs | Vol. 1 group |
|---|---|---|
| 150 GOB-6 | G54 complete | GOB1-5 (itself needs G31, the Vol. 1 ending, so it is a Vol. 2+ event too) |
| 159 GALDE-3 | G60 complete | GALDE02 (Gardenia's address) |
| 160 SANJYURO-3 | G58 complete | SANJURO (Sanjuro's address) |
| 161 NATUME-3 | G61 complete | NATSUME |

## Groups

Each entry: **G** group (name) — *starts after main group N* (with any other condition) — what the
player does — how it completes.

1. **G150** (GOB-6). *After G103* and G54. Top page: read **BBS 14/0** (unlocks **Detestable
   Vengeful Sunny Demon**, 53). Carmina Gadelica, **alone**. In the field the golden goblin
   **Stehoney R** (spawn type 5, code 133) challenges Kite; defeat it ("target gone" type 5 code
   133). Item (6, 61); flag −1 (completes at the next scene change, the log out).
2. **G151** (GOB-7). *After G103* and G150. BBS **14/1**, **Detestable Vengeful Messenger** (54),
   alone: **Jonue R** (code 134). Item (7, 61).
3. **G152** (GOB-8). *After G108* and G151. BBS **14/2**, **Detestable Vengeful Scent** (55),
   alone: **Zyan R** (code 141). Item (8, 61).
4. **G153** (GOB-9). *After G108* and G152. BBS **14/3**, **Detestable Vengeful New Truth** (56),
   alone: **Albert R** (code 148). Item (9, 61).
5. **G154** (GOB-10). *After G115* and G153 (Vol. 3 save only, see Deadlines). BBS **14/4**,
   **Detestable Vengeful Gate** (57), alone: **Martina R** (code 155). Key item (15, 51); she says
   equipping the whole Gob R set does something.
6. **G155** (NUKE-1). *After G103.* Top page: **BBS 15/0** (unlocks **Lightless Distant Dead
   Lands**, 58). Carmina Gadelica, **alone**. Dungeon: point 1 (B1 room 1) Nuke Usagimaru's talk
   show with five NPCs (the scene reloads in place); point 2 (B2 room 2) **Moonstone** (event status
   3 + 1, needed for G162; event status 25 makes it once only); point 3 (B3 room 3) Nuke and a scene
   enemy (type 5, code 284): beat it ("no active objects"). Nuke's member address, back to Carmina
   Gadelica, flag −1.
7. **G156** (MARLOWE-1). *After G108.* **BBS 18/0** (unlocks **Stalking Silent Footstep**, 59).
   **Alone.** Dungeon: point 1 (B1 room 1) Marlo, Justice and Peace (talking to NPCs 96/97 only
   repeats lines); point 2 (B3 room 3) Marlo and a scene enemy (type 5, code 173): beat it. Marlo's
   address, back to town.
8. **G157** (RACHEL-1). *After G103.* **BBS 16/0** (unlocks **Collapsed Pagan Remains**, 60; sets
   event status 2 = 4). Any party. Dungeon: point 1 (B1 room 1) Rachel and four traders (NPCs 98
   ANNE, 99 Bate, 100 Catherine, 101 Dick); point 2 (B2 room 2) **Moonstone** (event status 3 + 1);
   point 3 (B3 room 5, the **statue room**: its room table's item is `0x450042`, key item 66, the
   **Love Archery**): take the statue's item; "no active objects" then gives Kite's line. Back at
   point 1 trade in this order, answering each "Trade with …?" **Yes** (the first choice): Dick
   (66 → 63 Paper Cloak), ANNE (63 → 65 Basin Shield), Catherine (65 → 64 Mad Opener), Bate (64 →
   67 Plastic Sword). Each trade lowers event status 2 by one; at 0, talk to **Rachel** (type 2,
   code 12): her address, back to town.
9. **G159** (GALDE-3). *After G103* and G60. Desktop: **mail 119** (unlocks **Quiet Oblivious
   Cabbage**, 62; Gardenia becomes invitable). **Party: Gardenia (13)** — the words are refused
   without her. Dungeon: point 2 (B2 room 0) a talk; point 3 (B2 room 2) **Moonstone** (event status
   3 + 1); point 4 (B3 room 3) a strong magic portal (code 98): clear it. Item (14, 7), back to
   town. Point 1 (a line of hers) has no room in the dungeon's table and is skipped.
10. **G160** (SANJYURO-3). *After G108* and G58. Desktop: **mail 120** (unlocks **Bitter
    Hot-blooded Sand Trap**, 63). **Party: Sanjuro (4).** Dungeon point 1 is the B3 statue room
    (room 3, item `0x45011A` = key item 282, the **Demonic Sword**). Once nothing is active there,
    Sanjuro takes the sword (the script does not check Kite holds it) and gives item (0, 61).
11. **G161** (NATUME-3). *After G108* and G61. Desktop: **mail 121** (Natsume's address is
    withdrawn); top page: **BBS 17/0** (17/1 and 17/2 are optional), unlocking **Bottomless Hopeless
    Footstep** (64). Any party. Dungeon point 1 (B3 room 3): Natsume fights a scene enemy (type 5,
    code 227); beat it. Back to town.
12. **G162** (GETUCHOUSEKI, Moonstone). *After G103* and **event status 3 = 3** (all three Moonstone
    sightings: G155 point 2, G157 point 2, G159 point 3; nothing else touches status 3). Desktop:
    **mail 122** gives Moonstone's address and **Bottomless Guffawing Raw Ore** (65). **Party:
    Moonstone (7).** Field: his "annihilate all monsters" line. Dungeon: clear every enemy and portal
    on the floor of point 1 ("no enemies or portals" is `enNum == 0 && mcNum == 0`, the loaded
    floor's counts) and stand at point 1. Back to town.
13. **G163** (SERVER2). *After G115* (Vol. 3 save only), needs **mail 123** (delivered by G116)
    read: unlocks **Bitter Fantasy Mirror World** (66; the steps name field 67, same words, Θ). Dun
    Loireag. Through area 66's dungeon to B3 room 3, which leads into field 67 (the ghost town).
    There a magic portal (code 262) brings the ghost town's boss; once nothing is
    active, item (9, 64), back to Dun Loireag.
14. **G164** (SIGN-01). *After G110.* Top page: **BBS 58/0–2** (58/2 unlocks **Rejecting Oblivious
    Wavemaster**, 120, Θ). Dun Loireag. Dungeon: point 2 is the arrival room (B1 room 0; A-20's
    lines on arrival); point 1 is the B3 statue room (room 6): Mimiru appears, and once nothing is
    active gives item (2, 94). Back to Dun Loireag.
15. **G165** (SIGN-02). *After G100* (Vol. 2 only; the runner uses G101). Mac Anu: **Hidden
    Forbidden Holy Ground** (15), the church (block 1): stream 127, key item 287, item (12, 30).
16. **G166** (SIGN-03). *After G106* and G165 (Vol. 2 only). Same place: stream 128, key item 288,
    item (12, 31).
17. **G167** (SIGN-04). *After G110* and G166 (Vol. 2 only). Stream 129, key item 289, item (12, 30).
18. **G168** (SIGN-05). *After G114* and G167 (Vol. 2 only). Stream 130, key item 290, item (12, 31).

## Areas

| Code | Server | Keywords | Word IDs | Event points (`EditDungeon` rooms) | Group |
|---|---|---|---|---|---|
| 53 | Λ | Detestable Vengeful Sunny Demon | 130, 189, 151 | field only | G150 |
| 54 | Λ | Detestable Vengeful Messenger | 130, 189, 152 | field only | G151 |
| 55 | Λ | Detestable Vengeful Scent | 130, 189, 153 | field only | G152 |
| 56 | Λ | Detestable Vengeful New Truth | 130, 189, 154 | field only | G153 |
| 57 | Λ | Detestable Vengeful Gate | 130, 189, 155 | field only | G154 |
| 58 | Λ | Lightless Distant Dead Lands | 173, 24, 191 | 1 B1 r1, 2 B2 r2, 3 B3 r3 (4 arrival) | G155 |
| 59 | Λ | Stalking Silent Footstep | 161, 23, 200 | 1 B1 r1, 2 B3 r3 (3 arrival) | G156 |
| 60 | Λ | Collapsed Pagan Remains | 7, 22, 201 | 1 B1 r1, 2 B2 r2, 3 B3 r5 (statue: Love Archery) | G157 |
| 62 | Λ | Quiet Oblivious Cabbage | 5, 17, 202 | 2 B2 r0, 3 B2 r2, 4 B3 r3 (5 arrival; no 1) | G159 |
| 63 | Λ | Bitter Hot-blooded Sand Trap | 162, 134, 203 | 1 B3 r3 (statue: Demonic Sword) (2 arrival) | G160 |
| 64 | Λ | Bottomless Hopeless Footstep | 175, 25, 200 | 1 B3 r3 (2 arrival) | G161 |
| 65 | Λ | Bottomless Guffawing Raw Ore | 175, 176, 204 | 1 in two rooms: B1 r0 (arrival) and B3 r3 | G162 |
| 66/67 | Θ | Bitter Fantasy Mirror World | 162, 190, 205 | field; protected (gate hack) | G163 |
| 120 | Θ | Rejecting Oblivious Wavemaster | 125, 17, 299 | 2 B1 r0 (arrival), 1 B3 r6 (statue) | G164 |
| 15 | Δ | Hidden Forbidden Holy Ground | 1, 14, 27 | church = field block 1 | G165–G168 |

All dungeons have three floors; type 13 rooms are the stair rooms and the one type 14 room (B3) is
the statue room. Room table field 9 is `eventFlag`, field 19 `itemID` (an edit code, `0x45xxxx` =
key item `xxxx`), which `DUNGEON::SetIDOL` puts in the statue's item.

## Runner (`tools/side_vol2.py`)

Each scenario starts on the desktop of the kept save of its *start after* group and leaves its group
complete; `story_side.run` then settles, logs out and saves (`vol2_gNNN.psu`). Helpers: `town_arrival`
(log in, `to_town(CARMINA_GADELICA)`), `event_fight` (point, `defeat`, ride back to town),
`golden_goblin` (G150–G154), `left_behind_memory` (G165–G168), `take_idol` (see NEEDS).

| Runner | Start after | Steps | Party |
|---|---|---|---|
| S150–S153 | 103, 103, 108, 108 | `top_page`; `read_bbs((14, N))`; `town_arrival`; `gate`; challenge scene; `defeat` the goblin | alone |
| S154 | 200 (Vol. 3) | as above with 14/4 | alone |
| S155 | 103 | `read_bbs((15, 0))`; `town_arrival`; `gate(58)`; points 1, 2; `event_fight` at 3 | alone |
| S156 | 108 | `read_bbs((18, 0))`; `gate(59)`; point 1; `event_fight` at 2 | alone |
| S157 | 103 | `read_bbs((16, 0))`; `gate(60)`; points 1, 2, 3; `take_idol`; point 1; `talk` 101, 98, 100, 99 (Yes); `talk(12, TARGET_PC)` | any |
| S159 | 103 | `read_mail(119)`; `invite(13)`; `gate(62)`; points 2, 3; `event_fight` at 4 | Gardenia |
| S160 | 108 | `read_mail(120)`; `invite(4)`; `gate(63)`; point 1 (floor cleared); scene (`take_idol` fallback) | Sanjuro |
| S161 | 108 | `read_mail(121)`; `read_bbs((17, 0))`; `gate(64)`; `event_fight` at 1 | any |
| S162 | 103 (after S155, S157, S159) | `read_mail(122)`; `invite(7)`; `gate(65)`; `leave_floor` on point 1's floor; point 1 | Moonstone |
| S163 | 200 (Vol. 3) | `read_mail(123)`; `to_town(DUN_LOIREAG)`; `gate(66)` (hack); `clear_enemies(scene=True)` | any |
| S164 | 110 | `read_bbs((58, 0..2))`; `to_town(DUN_LOIREAG)`; `gate(120)`; point 1 (floor cleared) | any |
| S165–S168 | 101, 106, 110, 114 | `to_town(MAC_ANU)`; `gate(15)`; `enter_dungeon` (church); scene | any |

### NEEDS (harness capabilities missing)

1. **`take_idol`**: the action button on a statue room's item idol (base type `0x100000`, opens
   `kMenuItemIdol`, `gamectrl.cpp`). `open_chest` only finds item boxes (`0x4000`). Required by
   **G157** (the Love Archery is the statue's item and the trades need it); a fallback for **G160**
   if Sanjuro's scene waits for the Demonic Sword. `side_vol2.take_idol` calls the command once
   `story_vol1.CMD` has it and raises `StoryError` until then.
2. **A Vol. 3 start for G154 and G163**: `story_side.start_group` takes the latest *start after*
   group, so they load `vol3_g200.psu`; that save must exist (the Vol. 3 runner makes it). They
   must not share a run with Vol. 2-only groups (165–168).
3. **Message choices** are answered by OK taps (`play_scene`), which pick the default first choice.
   G157's trades want "Yes", the first choice; no other choice is needed in these groups.

No group needs buying, a minigame or the player trading menu.

## Results (first runs, 2026-12-01)

Every Vol. 2 sidequest passes. From the G114 save: S150–S153 (49–54 s), S155 313 s, S156 298 s,
S157 384 s, S159 221 s, S160 227 s, S161 199 s, S162 246 s, S164 352 s, S165–S168 (47–56 s). From
the G200 save (Vol. 3): S154 51 s, S163 194 s. What the runs settled:

- **Event room changes move the party between floors.** S157's `LOVE_ARCHERY_STEP` puts the party
  on B1 (`s.floor = 0`), as S58 did in Vol. 1.
- **S162 needs every magic portal in the dungeon opened**, empty ones included (they fizzle out and
  count as cleared); "Dungeon Complete" then runs the event. `GotoPortal | 8 | 16` walks into event
  rooms and visits every circle still in the list; `Descend` refuses on the bottom floor instead of
  unloading its rooms.
- **S164's point 1 is the statue room**: `finish_at_point` takes the statue's item, then clears the
  floor.
- **S163's ghost town** is field 67, entered from area 66's dungeon (B3 room 3), not by the words;
  see below.

## Unknowns (as planned; G163 settled by the runs)

- **Statue rooms and "no active objects".** The condition also fails while an item idol is unused
  (`lobj->base->type & 0x100000`, `cmndFlag != 1`), yet main G104's point 1 shares B3 with an idol
  and completed without one. Whether G160 and G164 (point 1 *is* the statue room) wait for the
  idol decides whether `take_idol` is needed beyond G157.
- **G162's point 1** appears in two rooms (B1 room 0 and B3 room 3); which one the hook's
  `event_point` returns decides which floor must be cleared.
- **G159's point 1** has no room; the runner skips it (only lines).
- **Golden goblins** run: `attack` reaches the nearest enemy from anywhere in the debug build, but
  the field's own portals may be fought first; give `defeat` its 600 s.
- **G165–G168:** whether `enter_dungeon` at Holy Ground still means the church door in Vol. 2 (it
  did in Vol. 1's G11), and whether the step 0 desktop line (keywords for area 15) has run before
  logging in (the keywords are already open since Vol. 1, so it should not matter).
- **G163:** settled: the words always pick code 66 (`ccCheckEventAreaNum` returns the first
  match). Area 67 is reached only through area 66's dungeon: B3 room 3 (`D0471_room`, type 34) is an
  event room, and walking into it changes the area (`DUNGEON::GotoNextRoom` returns -255, and
  `WORLD_MAN` sends 66 to field 67). The room is banned afterwards (`SetAreaBan`).
- **G154:** whether BBS thread 14 post 4 is shown in Vol. 3's board.
