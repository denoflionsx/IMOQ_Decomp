# Vol. 4 (Quarantine) sidequests and runner plan

The Vol. 4 sub events (groups 350–361), decoded from the event scripts, plus the sidequest runner
plan (`tools/side_vol4.py`, run through `tools/story_side.py` with `pcsx2_test.py --test story
--side G[,G...]`). Full step detail:

```
python3 tools/evdecode.py --group 357              # one event
python3 /home/den/Claude/steptable.py 350 351      # compact step table
```

Mechanics are as in [walkthrough_vol1.md](walkthrough_vol1.md); the step rules from
[walkthrough_vol2.md](walkthrough_vol2.md) to [walkthrough_vol4.md](walkthrough_vol4.md) apply:
every unflagged step is checked every frame, "step repeats" steps (the party/gate nags, the NPC's
repeat lines) set no flag and are not required, "member in party −1" means anyone, and **an area's
event steps name the server it is entered from**, so every gate is taken from that town.

## How sub events start

- **Header.** A sub group starts once every "runs when" condition holds (event complete,
  friendship). Its step 0 then runs on the desktop (status 2: delivers a mail) or the top page
  (status 3: unlocks BBS posts).
- **Every sub bank runs in every volume.** `ccEventMng` (`evmng.cpp`) walks groups 50–99, 150–199,
  250–299 and 350–399 every frame whatever the volume; only the main bank follows `volumeNum`. So a
  Vol. 3 sub event left undone can still be played in Vol. 4, and the Vol. 4 groups that need one
  (below) open as soon as it is done. (`story_side.start_group`'s note that "a volume's sub events
  end with it" does not hold for the event manager.)
- **Prerequisites from earlier volumes.** Ten of the twelve groups need a Vol. 3 sub event (or the
  previous Vol. 4 one) complete. Kept main-story saves hold none, so those runs need a save that
  already has them, or the earlier groups played first (`REQUIRES` in `side_vol4.py`).
- **After the ending.** No header asks for a main group to be *incomplete*, so every group stays
  open after G313/G314. Between G313 and G315, though, the epilogue locks The World until mail 81
  is read and locks server changes in Mac Anu, so post-ending groups start from the G315 save.

## Groups

| Group | Name | Opens after | Also needs | One line |
|---|---|---|---|---|
| 350 | GOB4-1 | G304 | G254 (GOB3-5) | golden goblin Stehoney X; item (6, 63) |
| 351 | GOB4-2 | G304 | G350 | golden goblin Jonue X; item (7, 63) |
| 352 | GOB4-3 | G310 | G351 | golden goblin Zyan X; item (8, 63) |
| 353 | GOB4-4 | G310 | G352 | golden goblin Albert X; item (9, 63) |
| 354 | GOB4-5 | G313 (runner: G315) | G353 | golden goblin Martina X; item (15, 53), the Gob Z hint |
| 355 | MOON-3 | G304 | G261 (MOON-2) | Moonstone trades the Marine Spear to Aquamarine; item (0, 79) |
| 356 | MARLOWE-3 | G310 | G256 (MARLOWE-2) | Marlo leads Kite to a room of treasure boxes |
| 357 | RACHEL-3 | G310 | G257 (RACHEL-2) | Rachel's "rescue" turns into a three-stop delivery; 5000 GP |
| 358 | SIGN-08 | G310 | — | Crim's visit in Obedient Someone's Knights; item (4, 71) |
| 359 | RYOKO-03 | G310 | G266 (RYOKO-2); friendship 1000 with Ryoko and BlackRose | the forked path; item (3, 72) or (2, 78) |
| 360 | MIA | G315 | — | Elk and Kite find Mia; her member address |
| 361 | Vol3-SIGN06 | G201 (runner: G300) | G264 (SIGN-6) | completes by itself once G264 is complete |

## Areas

Types from `eventAreaInfo` (`world_man.cpp`); none of these is built as a dungeon or protected.
Event points from the `EditDungeon` room tables (`dungeon.cpp`, `eventFlag`).

| Code | Server | Keywords | Word IDs | Group | Event points (floor, room) |
|---|---|---|---|---|---|
| 109 | Ω | Detestable Elusive Sunny Demon | 130, 278, 151 | 350 | field only |
| 110 | Ω | Detestable Elusive Messenger | 130, 278, 152 | 351 | field only |
| 111 | Ω | Detestable Elusive Scent | 130, 278, 153 | 352 | field only |
| 112 | Ω | Detestable Elusive New Truth | 130, 278, 154 | 353 | field only |
| 113 | Ω | Detestable Elusive Gate | 130, 278, 155 | 354 | field only |
| 114 | Σ | Breezing Sage's Walkway | 264, 55, 65 | 355 | 1: B1 r0 and r1; 2: B2 r0; 3: B4 r2 |
| 115 | Ω | Collapsed Traveler's Fort | 7, 279, 281 | 356 | 1: B1 r0; 2: B4 r2 (the boxes) |
| 116 | Σ | Nameless Pseudo Sea of Sand | 41, 280, 28 | 357 | 1: B1 r0; 2: B1 r1; 3: B3 r1; 4: B5 r2 |
| 122 | Ω | Obedient Someone's Knights | 167, 137, 301 | 358 | 1: B3 r4 (2: B1 r0, unused) |
| 124 | Ω | Raging Facing Mirrors Virgin | 122, 303, 302 | 359 | 1: B1 r1; 2: B1 r4; 3: B1 r2; 4: B2 r1; 5: B2 r5; 6: B2 r2; 7: B3 r4; 8: B3 r8; 9: B3 r10; 10: B4 r1; reward room B4 r8 |
| 125 | Ω | Hidden Darkside Holy Ground | 1, 304, 27 | 360 | 1: B1 r1; 2: B7 r0; 3: B15 r5 (15 floors) |
| 121 | Λ | Stalking Betrayed Nothingness | 161, 300, 38 | 264 (for 361) | 1: B3 r3 |

## Paths

1. **G350–G354** (golden goblins, one script each). Top page: step 0 unlocks **BBS 28/N** (N = 0–4);
   reading it opens the field (word IDs above) and sets its gate mark. **Lia Fail** (any party):
   the field. On arrival the goblin (spawn type 5, codes 137/138/143/150/157) appears beside Kite and
   challenges him ("Defeat the golden goblins running in the field"). Once it is gone ("target gone"
   type 5), its last lines and the reward; the group finishes (flag −1) but no scene sends Kite
   back. Each needs the previous one complete; G350 needs Vol. 3's GOB3-5 (G254, which needs
   G250–G253 and G218).
2. **G355** (MOON-3). Desktop: **mail 262** opens Breezing Sage's Walkway and Moonstone's address.
   **Fort Ouph. Party: Moonstone (7)** (without him the words are refused). Dungeon:
   - point 1 (B1): Aquamarine stands at marker 0 (walking near her only plays a line; optional);
   - point 2 (B2 r0): Moonstone mentions "another objective";
   - point 3 (B4 r2): once **no active objects** remain, Moonstone asks for the **Marine Spear**
     (take item (15, 281), not checked), event status 6 = 1, and the room warps to B1 r0 (point 1):
     Aquamarine reappears, the trade, item (0, 79), back to Fort Ouph, flag −1.
3. **G356** (MARLOWE-3). Desktop: **mail 247** opens Collapsed Traveler's Fort. **Lia Fail. Party:
   Marlo (3).** Dungeon point 1 (lines), point 2 (B4 r2): the treasure boxes; the group finishes
   there (flag −1, no return scene). Opening the boxes is optional.
4. **G357** (RACHEL-3). Desktop: **mail 248** (also BBS 30/0) opens Nameless Pseudo Sea of Sand.
   **Fort Ouph. Party: Rachel (12).** Dungeon: point 1 (lines); point 2 (B1 r1): walk near Taro
   (marker 0, 65 units) → status 7 = 1; point 4 (B5 r2): near Jiro (marker 2) → status 7 = 2; point 3
   (B3 r1): near Hanako (marker 1): 5000 GP each, back to Fort Ouph, flag −1. Talking to the NPCs
   only repeats a hint; the "near marker" steps are the real ones.
5. **G358** (SIGN-08). Top page: BBS 60/0–4 unlocked; reading **60/4** opens Obedient Someone's
   Knights. **Lia Fail, Subaru (19) not in the party** (with her the words are refused). Dungeon
   point 1 (B3 r4): once no active objects remain, Crim; item (4, 71); back to Lia Fail, flag −1.
6. **G359** (RYOKO-03). Header: G310, G266 and **friendship ≥ 1000** (Vol. 4's maximum) with both
   Terajima Ryoko (14) and BlackRose (15). Desktop: mails **325 and 326**; reading only one
   forbids operation 19 and nags "Maybe I should read my mail..."; with both read the area (and both
   addresses) are open. **Lia Fail. Party: Ryoko and BlackRose** (anything else is refused).
   Dungeon: point 1 (lines); three forks — point 2 or 3 (B1), 5 or 6 (B2), 8 or 9 (B3) — where
   the first room reached adds 1 to BlackRose's (status 36) or Ryoko's (status 35) count and 1 to
   status 37; points 4 and 7 are lines. Point 10 (B4 r1): cutscene 134, both leave the party, status
   37 = 4, the room reloads. Then **B4 room 8**, once no active objects remain: item (3, 72) if Ryoko
   got two forks, (2, 78) if BlackRose did, desktop items 97/98, back to Lia Fail, flag −1. Any route
   completes it.
7. **G360** (MIA). Top page: BBS 61/0–2 unlocked; reading **61/1** shows "A cat? Can it be?!" and
   delivers **mail 327**. Desktop: mail 327 opens Hidden Darkside Holy Ground. **Lia Fail**: Elk
   (marker 1) asks to come at once (status 38 = 2). **Party: Elk (10).** Dungeon (15 floors): point 1
   (B1 r1) cutscene 135, point 2 (B7 r0) cutscene 136, point 3 (B15 r5): enemy (5, 205); once no
   active objects remain the room reloads with enemy (5, 206), cutscene 137; once it is gone, Elk
   leaves the party, a scene change towards Lia Fail, cutscene 138, **Mia's member address**,
   desktop items and wallpapers, flag −1.
8. **G361** (Vol3-SIGN06). Its step 0 has no context: it finishes the group the moment **G264**
   (Vol. 3's SIGN-6) is complete. Its other steps only refuse Stalking Betrayed Nothingness while
   Sora (20) is along. G264 itself: top page, **BBS 59/0**; **Carmina Gadelica**: Stalking Betrayed
   Nothingness, point 1 (B3 r3): cutscene 126, item (0, 80), back to Carmina Gadelica.

## Results (first runs, 2026-12-01)

Every Vol. 4 sidequest passes, and so do Vol. 3's S254 and S263 (they open after G301). They ran
inside the main chain from the S261 save (G210 and every Vol. 1-3 sidequest but S264) to G317,
each right after the main group it opens after (`--from-save 261 --with-side --to 317`, later
picked up with `--from-save <last good group>`): S361 (with S264 played inline) after G300, S254
and S263 after G301, S350, S351 and S355 after G304, S352, S353 and S356-S359 after G310, S354
and S360 after G315. Times: the golden goblins 50-82 s, S355 232 s, S356 207 s, S357 265 s, S358
291 s, S359 560 s (the gift loop included), S360 1540 s (15 floors, with a full bag declining
every drop), S361 253 s, S254 76 s, S263 173 s. What the runs settled:

- **The Marine Spear exists**: it is S355's point 3 Gott Statue item (edit code `E281`; statue
  rooms store their item as an edit code, `ItemCodeFromEditID`). Step 11's "no active objects"
  waits for the statue to be emptied, so `clear_point` now takes a room's statue first
  (`Story.take_statue`, used by `finish_at_point` too).
- **S359's reward room (B4 room 8) is a statue room** too: the runner takes its statue before
  the reward step can run.
- **S359's friendship 1000 comes from gifts** (`tools/gifts.py`): the plan is made from the
  running game (Kite's bag, both members' bags and equipment, PresentMenu's value rules), the
  rest is bought at Lia Fail's weapon shop (the hook's `ActionButton`, 37, opens a shop's or a
  member's menu as the action button does), and each gift goes through the member's Present
  menu in a field (members walk with Kite only there), cleared of enemies first: a member's menu
  closes in battle. From the chain's save: 23 gifts, 7 items bought (51000 GP).
- **Clearing the bag before an area**: `gate()` now frees 30 bag slots with `MakeRoom` (36),
  which only throws away items a shop sells (the cheapest first), so rare drops, quest rewards
  and gift-worthy gear stay; S359's gift field keeps what was just bought.

## Runner plan (`tools/side_vol4.py`)

`SIDEQUESTS = {group: (after_main_group, scenario)}`: a run starts from the kept save of
`after_main_group` (`story_side.start_group`). `REQUIRES` lists the sub events each header also
needs; `missing_requirements(s, group)` reports which the running game lacks.

| Runner | Start save | Steps | Gaps |
|---|---|---|---|
| S350–S354 | G304, G304, G310, G310, G315 | `golden_goblin`: top page, `read_bbs((28, N))`; `log_in`; `to_town(LIA_FAIL)`; `gate`; `play_scene` (challenge, step 4); `defeat` until `done`; `end_at_desktop` | prerequisite G254 chain |
| S355 | G304 | `read_mail(262)`; `to_town(FORT_OUPH)`; `invite(MOONSTONE)`; `gate((264, 55, 65))`; `enter_dungeon`; point 2; `clear_point(3)`; `play_scene` until `done` | G261; point 3's Gott Statue holds the Marine Spear |
| S356 | G310 | `read_mail(247)`; `to_town(LIA_FAIL)`; `invite(MARLO)`; `gate((7, 279, 281))`; points 1, 2 | G256 |
| S357 | G310 | `read_mail(248)`; `to_town(FORT_OUPH)`; `invite(RACHEL)`; `gate((41, 280, 28))`; point 1; for (2, marker 0), (4, marker 2), (3, marker 1): `goto_point`, `goto_marker` | G257 |
| S358 | G310 | top page, `read_bbs((60, 4))`; `to_town(LIA_FAIL)`; `gate((167, 137, 301))`; `clear_point(1)` | — |
| S359 | G310 | `read_mail(325, 326)`; `to_town(LIA_FAIL)`; `invite(TERAJIMA_RYOKO, BLACKROSE)`; `gate((122, 303, 302))`; points 1, 2, 4, 5, 7, 8, 10; `goto_room(8)`; clear; `play_scene` until `done` | G266; friendship 1000 with both: `gifts.raise_friendship` |
| S360 | G315 | top page, `read_bbs((61, 1))`; `to_desktop`; `read_mail(327)`; `to_town(LIA_FAIL)`; `play_scene` (Elk); `invite(ELK)`; `gate((1, 304, 27))`; points 1, 2, 3; `defeat` twice (steps 12, 16); `play_scene` until `done` | — |
| S361 | G300 | if G264 is not done: top page, `read_bbs((59, 0))`; `to_town(CARMINA_GADELICA)`; `gate((161, 300, 38))`; point 1; then wait for `done(361)` | — |

New helpers in `side_vol4.py` (built on existing actions only): `goto_room` (the `goto_room` hook
command's room-by-room walk, for G359's reward room, which is not an event point), `clear_point`
(walk to a point, and unless its "no active objects" step fires, `clear_enemies` and walk back),
`bbs_then_log_in`, `mail_then_log_in`, `golden_goblin`.

### Gaps as planned (closed; see Results)

1. **Prerequisite sub events from Vol. 3** (G254 for the goblins, G256, G257, G261, G266): kept main
   saves hold none of them, and `story_side` refuses to mix volumes in one run. Either a kept save
   with them done, or let a run chain Vol. 3 sub groups before Vol. 4 ones (the event manager allows
   it in any volume). Only G264 (for G361) is played inline.
2. **Friendship 1000** with Terajima Ryoko and BlackRose (G359's header): it rises by 1 every 7560
   frames a member spends in the party, and through gifts and mail replies; there is no hook command
   to set it.
3. **The Marine Spear** (category 15, item 281) for G355: point 3's room (B4 r2) is a statue room
   whose `ROOMDATA::itemID` 0x450119 decodes (`ItemCodeFromEditID`) to edit code `E281`, the Marine
   Spear. Step 11's "no active objects" waits for the statue to be emptied, so `clear_point` takes
   it (`finish_at_point`) before Moonstone asks for it.

### Unknowns as planned (settled by the runs)

- Whether `attack` targets a golden goblin (spawn type 5 goes through the enemy entry path, like
  type 6) and keeps up with it as it runs; if not, the hook needs to chase it.
- Whether `goto_marker` lands within 65 units of G357's NPCs in a dungeon (`ccEventMarkerPos` uses
  `evPos` outside towns) and whether G355's B4 warp hands control back before the B1 scene.
- `clear_point`'s `clear_enemies` walks the whole floor; whether the "no active objects" step then
  fires on the walk back (G355 point 3, G358 point 1, G359 room 8).
- G360: whether the line "A cat? Can it be?!" on the top page needs an OK before `to_desktop`; whether
  cutscene 138 (step 17, dungeon context) plays after step 16's change towards Lia Fail or needs
  the dungeon re-entered.
- G359: whether the room reload after point 10 leaves Kite on B4 (the runner's floor count assumes
  so) and whether `goto_room(8)` from room 1 works after the reload.
- G356 and the goblins finish without a return scene: confirm `end_at_desktop` logging out from the
  dungeon/field turns the pending flag complete.
- G361: whether G264 also needs G361's Sora check (Sora must not be in the party; the runner invites
  no one).
