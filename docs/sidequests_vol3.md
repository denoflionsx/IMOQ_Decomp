# Vol. 3 (Outbreak) sidequests: data for a runner

The Vol. 3 sub events (groups 250–275), decoded from the event scripts, plus the runner plan
(`tools/side_vol3.py`, one scenario per group). Full step detail:

```
python3 tools/evdecode.py --group 257               # one event
python3 tools/evdecode.py --vol 3                   # every Vol. 3 event, main and sub
```

Mechanics are as in [walkthrough_vol1.md](walkthrough_vol1.md) and the step rules as in
[walkthrough_vol2.md](walkthrough_vol2.md) and [walkthrough_vol3.md](walkthrough_vol3.md): every
unflagged step is checked every frame, "step repeats" steps (party nags, re-talk lines) set no flag,
and an area's events name the town it is entered from (Σ areas: gate from Fort Ouph, town 3; Λ
areas: from Carmina Gadelica, town 2). Points specific to the sub events:

- **Partner gates.** Most groups name one partner: while that member is *not* in the party the
  script registers the area code, which blocks the words ("I have to go with Gardenia"). The
  Gambler fields (G250–G254) are the reverse: anyone along blocks them, so Kite goes alone. The
  partners' addresses come from earlier volumes (Vol. 2's G101 hands out every address; Terajima
  Ryoko's comes from G262). "Set party member flag" only keeps that member's data through a volume
  change; it is not the address.
- **"No active objects"** (condition 30) holds when no enemy or magic portal is active **and every
  Gott statue (`ItemIdol`, gimmick base type `0x100000`) in the loaded rooms has been opened**. Three
  groups end in a dungeon's statue room (G259, G260, G261): their last step waits for the statue to
  be opened, and the statue holds the item the step then takes (Tonosama Sword E283, Moon Knife
  E284; the room's `itemID` in `dungeon.cpp`).
- **"Event status [index, num]" as an action adds** `num` to the status (the SEARCH counters);
  "set event status" sets it.
- **Context order matters.** A step's context is built tag by tag; a later scene tag (`dungeon`,
  `town`) replaces the floor/block an earlier `event point` tag set. So G265's steps 3–8 (context
  "event point 1; …; dungeon") only need the condition's "at event point 2", and G262's steps 10–11
  (context "…; event point 3; town 3") run in Fort Ouph.
- **Prerequisites from Vol. 2.** Most headers name a Vol. 2 sub group (the same NPC's earlier
  quest) besides a Vol. 3 main group, and the SEARCH chain needs key items from Vol. 2's SIGN events.
  A run that skipped those Vol. 2 sidequests never sees these groups start.

### When the sub events run (no deadline at G218 on the Super-ROM)

`ccThEvent` (`src/source/evmng.cpp`) walks the sub banks 50–99, 150–199 and 250–299 **in every
volume**; only the main bank follows `volumeNum`. `ConvGame` does not touch `eventFlag`. So on the
Super-ROM a Vol. 3 sub group stays playable in Vol. 4 unless its own steps test the volume. Only
G265 does (`number compare [num=3]`: its finale needs `volumeNum == 3`). Two groups can **only** be
done in Vol. 4: G254 and G263 need G218 complete, and G218's ending (G219) converts the game to
Vol. 4 before the player gets control (the story runner stops G218 at the clear-data prompt, and
G300 answers it). The runner therefore plays them after G301 (G301 unlocks logging in).

## Groups

| Group | Script name | Header (runs when) | Start after | Partner | Completes |
|---|---|---|---|---|---|
| 250 | SB0020 GOB3-1 | G154, G204 | 204 | alone | goblins beaten (step 8) |
| 251 | GOB3-2 | G250, G204 | 204 | alone | step 8 |
| 252 | GOB3-3 | G251, G210 | 210 | alone | step 8 |
| 253 | GOB3-4 | G252, G210 | 210 | alone | step 8 |
| 254 | GOB3-5 | G253, G218 | **301** (Vol. 4) | alone | step 8 |
| 255 | NUKE-2 | G155, G204 | 204 | Nuke Usagimaru (5) | step 7 |
| 256 | MARLOWE-2 | G156, G204 | 204 | Marlo (3) | step 11 |
| 257 | RACHEL-2 | G157, G210 | 210 | Rachel (12) | step 8 |
| 259 | GALDE-4 | G159, G204 | 204 | Gardenia (13) | step 7 (statue) |
| 260 | SANJYURO-4 | G160, G204 | 204 | Sanjuro (4) | step 23 (statue) |
| 261 | MOON-2 | G162, G210 | 210 | Moonstone (7) | step 6 (statue) |
| 262 | TERASHIMA-1 | G204 | 204 | — | step 11 |
| 263 | SERVER-3 | G218 (+ mail 182 from G219) | **301** (Vol. 4) | — | step 4 |
| 264 | SIGN-6 | G201 | 201 | — | step 3 |
| 265 | SIGN-7 | always | 203 (deadline: G218's ending) | — | step 8 |
| 266 | RYOKO-2 | G262 | 204 (after G262) | Terajima Ryoko (14) | step 5 |
| 267–275 | SEARCH … | G201, then the previous SEARCH | 203 | — | step 12 (275: step 11) |

Group 258 has no script. Vol. 2 prerequisites: G154 (GOB-10, itself after G115 and G153), G155
(NUKE-1), G156 (MARLOWE-1), G157 (RACHEL-1), G159 (GALDE-3), G160 (SANJYURO-3), G162
(GETUCHOUSEKI); key items 287–290 from G165–G168 (SIGN-02 to SIGN-05, Vol. 2 only: `number compare
[num=2]`).

## Areas

None of these areas is protected (`protect` all zero), and none is built as a dungeon (no
`type` 4). Event points are the `eventFlag` rooms of each area's `EditDungeon` table.

| Code | Server | Keywords | Word IDs | Event points (floor, room) | Group |
|---|---|---|---|---|---|
| 78 | Σ | Detestable Gambler's Sunny Demon | 130, 233, 151 | field only | 250 |
| 79 | Σ | Detestable Gambler's Messenger | 130, 233, 152 | field only | 251 |
| 80 | Σ | Detestable Gambler's Scent | 130, 233, 153 | field only | 252 |
| 81 | Σ | Detestable Gambler's New Truth | 130, 233, 154 | field only | 253 |
| 82 | Σ | Detestable Gambler's Gate | 130, 233, 155 | field only | 254 |
| 83 | Σ | Attracting Fated Ebb and Flow | 206, 221, 244 | 1: B3 r2 | 255 |
| 84 | Σ | Spun Bloody Tragedy | 207, 234, 245 | 1: B3 r2 | 256 |
| 85 | Σ | Expansive Corrupted Ridgeline | 2, 16, 246 | 1: B1 r1, 2: B2 r0, 3: B2 r1, 4: B3 r2 | 257 |
| 87 | Σ | Dolorous Promised Clavicle | 40, 56, 247 | 1: B1 r0, 2: B2 r0, 3: B3 r2 (statue) | 259 |
| 88 | Σ | Soaring Sky Madness Compass | 39, 54, 248 | 1: B1 r0, 2: B1 r2, 3: B1 r7, 4: B2 r2, 5: B2 r5, 6: B2 r8, 7: B3 r2 (statue, E283) | 260 |
| 89 | Σ | Dying Grieving Battlefield | 44, 53, 249 | 1: B1 r0, 2: B3 r2 (statue, E284) | 261 |
| 90 | Σ | Cracked Worst Milestone | 220, 58, 66 | 1: B1 r0, 2: B3 r8, 3: B5 r2 | 262 |
| 91 | Λ | Pulsating Sea of Cloud Whale | 48, 222, 250 | 1: B4 r2, 2: B1 r0 | 263 |
| 121 | Λ | Stalking Betrayed Nothingness | 161, 300, 38 | 1: B3 r3 | 264 |
| 99 | Σ | Abrasive False Tragedy | 172, 81, 245 | 1: B1 r0, 2: B4 r4, 3: B4 r8 | 265 |
| 123 | Σ | Generous Bemused Virgin | 166, 180, 302 | 1: B3 r7 | 266 |

## Paths

1. **G250–G254: Stehoney T's golden goblins** (Gambler fields). Top page: visiting it posts **BBS
   24/N** (N = 0–4 for G250–G254); reading it opens the field. Fort Ouph, **alone**, gate to the
   field. Arrival spawns Stehoney T's goblins (spawn type 5, an enemy entry); his lines (step 7);
   once nothing is left (step 8) the group completes in the field. Rewards: (6, 62), (7, 62),
   (8, 62), (9, 62), key item (15, 52). Each needs the previous one; G252/G253 also G210, G254 G218.
2. **G255: Nuke.** Desktop: mail **176** opens Ebb and Flow. **Party: Nuke (5).** Dungeon point 1
   (B3): an enemy entry (5, 93); once it is gone, the talk and back to Fort Ouph.
3. **G256: Marlo.** Desktop: mail **177**; top page: **BBS 1/4** opens Spun Bloody Tragedy.
   **Party: Marlo (3).** Field arrival lines (optional). Dungeon point 1 (B3): the Necrotic Eye
   (enemy entry 5, 103); once it is gone the room reloads (event status 4 = 1), Tsutomu and Touru
   appear, and the scene returns to Fort Ouph.
4. **G257: Rachel's courier job.** Desktop: mail **178** opens Expansive Corrupted Ridgeline.
   **Party: Rachel (12).** Dungeon point 1 (B1 r1): walk up to Kida (marker 0, 65 units): Red Sword
   (15, 71). Point 3 (B2 r1): Akai (marker 1) takes it and gives Blue Boots (15, 72). Point 4 (B3
   r2): Aoyama (marker 8) trades them for the Yellow Cap (15, 73). Back up to point 1: Kida takes
   the cap (5000 GP each) and the scene returns to Fort Ouph. Talking to the NPCs only repeats lines;
   standing near the marker is what counts.
5. **G259: Gardenia.** Desktop: mail **179** opens Dolorous Promised Clavicle. **Party: Gardenia
   (13).** Dungeon points 1 and 2 (lines), point 3 (B3 r2, the statue room): **open the Gott
   statue** (item U012), then her lines and back to Fort Ouph.
6. **G260: Sanjuro's quiz dungeon.** Desktop: mail **180** opens Soaring Sky Madness Compass.
   **Party: Sanjuro (4).** Point 1: the quiz master (event object 4, 158). Points 2–6 each pose a
   question; the answer is the exit to take. The exits are warp doors (`ROOMDATA` n/s/w/e flags are
   1-based `warpPoint` indices; `DUNGEON::Enter` warps only while G260 is incomplete): a wrong exit
   warps back to the floor's start (warp 10 on B1, 9 on B2).

   | Point | Room | Question | Answer | Exit |
   |---|---|---|---|---|
   | 2 | B1 r2 | "A BLANK earned is a BLANK saved" | penny | **east** (warp 1) |
   | 3 | B1 r7 | "Patience is a BLANK" | virtue | **north** (plain door, toward the stairs) |
   | 4 | B2 r2 | "A BLANK in need is a BLANK indeed" | friend | **west** (warp 2) |
   | 5 | B2 r5 | "Two heads are better than BLANK" | one | **west** (warp 3) |
   | 6 | B2 r8 | "One man's junk is another man's BLANK" | treasure | **north** (plain door, toward the stairs) |

   Point 7 (B3 r2): **open the Gott statue** (Tonosama Sword E283); Sanjuro takes the sword (item
   (2, 83) to him), Kite gets (12, 15), back to Fort Ouph.
7. **G261: Moonstone.** Desktop: mail **181** opens Dying Grieving Battlefield. **Party: Moonstone
   (7).** Point 1 (lines), point 2 (B3 r2): **open the Gott statue** (Moon Knife E284); Moonstone
   takes it, Kite gets (12, 16), back to Fort Ouph.
8. **G262: Terajima Ryoko.** Top page: visiting it posts **BBS 26/0**; reading it opens Cracked
   Worst Milestone. Dungeon points 1 (Hybnos, marker 0) and 2 (PINA, marker 1) are optional lines.
   Point 3 (B5 r2): walk up to Ryoko (**marker 2**): the scene returns to Fort Ouph (event status
   5 = 1), where she gives her address and the group completes.
9. **G263: the infection's root** (Vol. 4). Desktop: mail **182** (delivered by G219) opens
   Pulsating Sea of Cloud Whale (Λ). From Carmina Gadelica, dungeon point 1 (B4 r2): an enemy entry
   (5, 176); once it is gone the room is banned and the scene returns to Carmina Gadelica.
10. **G264: SIGN-6.** Top page: visiting it posts BBS 59/0–2; reading **59/0** opens Stalking
    Betrayed Nothingness (Λ). From Carmina Gadelica, dungeon point 1 (B3 r3): cutscene 126, item
    (0, 80), back to Carmina Gadelica.
11. **G265: SIGN-7.** No event opens Abrasive False Tragedy; its words are known by default
    (Abrasive) or from other areas (False, Tragedy), and the gate takes them. From Fort Ouph:
    arriving in the dungeon spawns A-20 (marker 0 in B1 r0); walking up to him gives a Crystal
    Stone and Grunty Food (optional). Point 2 (B4 r4), **Vol. 3 only**: a scene enemy (6, 258) with
    Elk, cutscene 131; once it is gone the room reloads (event status 32 = 2), cutscene 132, item
    (1, 73). The group completes in the dungeon.
12. **G266: Ryoko again.** Desktop: mail **322** opens Generous Bemused Virgin. **Party: Terajima
    Ryoko (14).** Dungeon point 1 (B3 r7): cutscene 133 completes the group in the dungeon.
13. **G267–G275: SEARCH.** One character appears in a town (event NPC at marker 0, on arrival);
    talking to them gives an item and moves them to the next town. Six stops each; finishing one
    adds 1 to event status 41, and Tsukasa (G275) appears only once it is 8. Stops (towns: 0 Mac
    Anu, 1 Dun Loireag, 2 Carmina Gadelica, 3 Fort Ouph):

    | Group | Who (NPC code) | Needs | Towns | Final reward |
    |---|---|---|---|---|
    | 267 | Mimiru (160) | key item 287 (G165) | 0, 1, 0, 2, 3, 1 | (12, 30) |
    | 268 | BT (165) | — | 2, 3, 1, 0, 3, 2 | (5, 73) |
    | 269 | Bear (161) | key item 288 (G166) | 1, 0, 2, 3, 1, 2 | (12, 31) |
    | 270 | Sora (166) | — | 3, 0, 2, 3, 1, 3 | (12, 30) |
    | 271 | Crim (163) | key item 290 (G168) | 2, 3, 1, 0, 2, 3 | (12, 31) |
    | 272 | Silver Knight (164) | — | 0, 2, 1, 3, 1, 0 | (1, 74) |
    | 273 | A-20 (167) | key item 289 (G167) | 1, 0, 3, 2, 0, 3 | (12, 30) |
    | 274 | Subaru (162) | — | 3, 0, 1, 3, 2, 0 | (12, 31) |
    | 275 | Tsukasa (159) | event status 41 = 8 | 0, 1, 2, 3, 3, 1 | (5, 72) |

    The talk steps are steps 2, 4, …, 12 (G275: 1, 3, …, 11). Tsukasa stops in Fort Ouph twice in a
    row: he reappears only on a new arrival, so the runner logs out and back in between.

## Results (first runs, 2026-12-01)

Every Vol. 3 sidequest that can run in Vol. 3 passes; G254 and G263 open after G301 and are left
for the Vol. 4 run. They ran inside the main chain (`--from-save 168 --town 2 --with-side --to 210`:
the G168 save holds G114 and Vol. 1-2's sidequests, which the SEARCH chain's key items and the
partner quests need), each right after the main group it opens after: S265 and S267-S275 after
G203, S250, S251, S255, S256, S259, S260, S262 and S266 after G204, S252, S253, S257 and S261 after
G210; S264 from the G201 save (`--side 264`). Times: the Gambler rounds 47-75 s, the partner
dungeons 182-405 s, the searches 97-143 s, S264 218 s. What the runs settled:

- **G260's warp exits.** Each answer is one door step into the neighbouring room (`goto_room` into
  it: the player's own door collision, so the warp applies): point 2 into room 4, point 3 into room
  10, point 4 into room 4, point 5 into room 6, point 6 into room 11. Every quiz room sets both side
  flags, where retail's crosswise lookup and the current `GotoNextRoom` agree. B1's portal walk did
  not stray through a warp exit.
- **A full bag (40 kinds) stops pickups.** A drop or statue item opens "Exchange with a current
  item?" (`kMenuGetItem`), which takes only OK, and steps waiting for "no menu" stall. The runner
  declines drops (Cancel, then OK), and before a statue or treasure box throws items away with the
  hook's `MakeRoom` (36: consumables first, then equipment), as a player would in the item menu.
  Over a statue the window is open while the player counts as ready.
- **G257's last hand-over needs no walk.** Aoyama's step ends with an event room change to Kida's
  room (B1 room 1), where the Yellow Cap ends the job.
- **Sidequests return to the main story's town.** A sidequest ending elsewhere left `lastTown`
  (`ccSaveData` 0x8426) at its own town, and G115 then entered its words from the wrong server (a
  random area). `story_side.play` now logs back in to the town it started from before saving.
- **G201 completes inside G200**, so the chain also plays sidequests after an already complete
  main group.

## Runner plan (`tools/side_vol3.py`)

`SIDEQUESTS = {group: (after_main_group, scenario)}`: `tools/story_side.py` runs each scenario
from a save where the main story has completed `after_main_group` (groups sharing a value run in
group order, which respects the chains). Each scenario starts and ends on the desktop and leaves its
group complete.

| Runner | Steps | Gap |
|---|---|---|
| G250–G254 | `top_page`; `read_bbs((24, N))`; `log_in`; `to_town(FORT_OUPH)`; `gate` alone; `play_scene` (Stehoney T); `defeat` until done | — |
| G255 | `read_mail(176)`; `log_in`; Fort Ouph; `invite(NUKE)`; `gate`; `enter_dungeon`; point 1; `defeat` | — |
| G256 | `read_mail(177)`; `read_bbs((1, 4))`; Fort Ouph; `invite(MARLO)`; `gate`; point 1; `defeat`; `play_scene` | — |
| G257 | `read_mail(178)`; Fort Ouph; `invite(RACHEL)`; `gate`; point 1 + `goto_marker(0)`; point 3 + marker 1; point 4 + marker 8; point 1 | — |
| G259 | `read_mail(179)`; Fort Ouph; `invite(GARDENIA)`; `gate`; points 1–3; `open_statue` | statue command (working tree) |
| G260 | `read_mail(180)`; Fort Ouph; `invite(SANJURO)`; `gate`; point 2; the five quiz exits (`take_exit`: one door step); point 7; `open_statue` | |
| G261 | `read_mail(181)`; Fort Ouph; `invite(MOONSTONE)`; `gate`; points 1, 2; `open_statue` | statue command (working tree) |
| G262 | `top_page`; `read_bbs((26, 0))`; Fort Ouph; `gate`; point 3 + `goto_marker(2)`; `play_scene` | — |
| G263 | `read_mail(182)`; Carmina Gadelica; `gate`; point 1; `defeat` | runs in Vol. 4 |
| G264 | `top_page`; `read_bbs((59, 0))`; Carmina Gadelica; `gate`; `dungeon_points((1,))` | — |
| G265 | Fort Ouph; `gate`; `enter_dungeon`; `goto_marker(0)`; point 2; `defeat`; `play_scene` | Vol. 3 only |
| G266 | `read_mail(322)`; Fort Ouph; `invite(RYOKO)`; `gate`; point 1 | — |
| G267–G275 | `log_in`; per stop: `to_town` (or log out and in for a repeat town); `talk(npc, TARGET_NPC)` | needs Vol. 2's SIGN items |

### Gaps as planned (all closed; see Results)

1. **Gott statue** (G259, G260, G261): uses `Story.open_statue()`, which comes from the
   uncommitted working-tree hook change (`open_gimmick`, command 35, `OpenGimmick(0x100000)` in
   `testworld.cpp`). `OpenChest` alone only takes item boxes (`0x4000`); if that change does not land,
   these three need it.
2. **Warp exits (G260).** `StepTowardRoom`/`FloorDoors` (`src/source/testworld.cpp`) route by the
   rooms' `next0..3` and the map's door cells; a quiz room's wrong exits are direct neighbours on
   paper but warp back to the start, and the right ones warp ahead. Either route by the warp
   target (`warpPoint[flag - 1].block`) or add a "take exit n/s/w/e" command. Without it
   `goto_point` loops between the start and the quiz rooms. `side_vol3.take_exit` raises until then.
3. **Vol. 2 sidequests.** No runner plays Vol. 2's sub events yet; without G154–G162 and
   G165–G168 complete, G250–G261 (except G258) and the SEARCH chain never start.
4. **Harness.** `tools/story_side.py` (working tree, `--test story --side G[,G...]`) starts a run
   from the kept save of the largest `after_main_group` among the chosen groups. Its docstring says
   "a volume's sub events end with it"; on the Super-ROM they do not (see above), which is why G254
   and G263 carry 301. `start_group` only checks `g // 100`, so that works as is.

### Unknowns as planned (settled by the runs)

- Whether `defeat` reaches Stehoney T's running goblins (spawn type 5 in an open field) and whether
  the Gambler fields hold other enemies that keep "no active objects" false.
- Whether `goto_marker` works for the dungeon markers G257, G262 and G265 walk to (65-unit radius).
- Whether `talk_to` reaches a SEARCH NPC anywhere in a town (param −1: its marker may be random).
- Whether "no active objects" also counts a floor's other rooms (an unopened statue elsewhere on
  B3 of Ebb and Flow, for G255) or only the loaded room.
- Sea of Cloud Whale (G263) has `model` 1 and `dungeonNum` 0 in `eventAreaInfo` but a four-floor
  `EditDungeon`: whether `enter_dungeon` reaches it from the field.
- In G260, whether `leave_floor`/`goto_point`'s portal walks stray through a warp exit.
- Whether Vol. 2's key items 287–290 survive into Vol. 3 (they should: `ConvGame` only resets
  members outside the party flag, not Kite).
