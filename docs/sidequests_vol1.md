# Vol. 1 (Infection) sidequests: data for a runner

The Vol. 1 sub events (groups 50–99; present: 50–55, 58–62), decoded from the event scripts, plus
the runner plan (`tools/side_vol1.py`, run by `tools/story_side.py` through
`tools/pcsx2_test.py --test story --side G[,G...]`). Full step detail:

```
python3 tools/evdecode.py --group 58                # one event
python3 /home/den/Claude/steptable.py 58            # compact step table
```

Mechanics, reference values and target types are as in [walkthrough_vol1.md](walkthrough_vol1.md);
the step rules from [walkthrough_vol2.md](walkthrough_vol2.md) and
[walkthrough_vol3.md](walkthrough_vol3.md) apply: every unflagged step is checked every frame,
"step repeats" steps (the party nags, talk-again lines) set no flag, "member in party −1" means
anyone, spawn type 5/6 is an enemy object, and an area's steps name the town it is entered from.

## Groups and when they open

A sub event's header ("runs when") only checks other groups' complete bits. **Vol. 1's sub events
do not end with the volume:** `ccThEvent` walks groups 50–99 (and 150–199, 250–299) in every
volume, and no Vol. 1 sub header checks the volume. So none has a "must be done before" limit in
the engine; the ones that need the ending (G54, G62) can only be played after the conversion to
Vol. 2, since G31's end converts the save at once. (A new game started directly in Vol. 2+ marks
G62 complete, `ccStartEvent`.)

| Group | Script | Name | Runs when | Start after main group | Chain |
|---|---|---|---|---|---|
| 50 | `eventTblS101` | GOB1-1 (Stehoney) | G11 | **11** | — |
| 51 | `eventTblS102` | GOB1-2 (Jonue) | G17, S50 | **17** | after S50 |
| 52 | `eventTblS103` | GOB1-3 | G21, S51 | **21** | after S51 |
| 53 | `eventTblS104` | GOB1-4 | G24, S52 | **24** | after S52 |
| 54 | `eventTblS105` | GOB1-5 | G31, S53 | **100** (Vol. 2 start) | after S53 |
| 55 | `eventTblS106` | LV UP | G12 | **12** | — |
| 58 | `eventTblS109` | SANJURO | G21 | **21** | — |
| 59 | `eventTblS110` | GALDE01 (Gardenia) | G21 | **21** | — |
| 60 | `eventTblS111` | GALDE02 (Gardenia) | G24, S59 | **24** | after S59 |
| 61 | `eventTblS112` | NATSUME | G17 | **17** | — |
| 62 | `eventTblS113` | SERVER1 | G30 (+ mail 84, delivered by G31) | **100** (Vol. 2 start) | — |

G62's header only needs G30, but its only real step reads mail 84, which the ending (G31) delivers
just before it converts the game, so the first save that can play it is the Vol. 2 start
(`vol2_g100.psu`). Groups 56, 57 and 63–99 have no script.

## Areas

All Δ (entered from Mac Anu) except the two Θ areas (from Dun Loireag). Event points: the rooms
with a nonzero `eventFlag` in the area's `EditDungeon` table (`src/source/dungeon.cpp`).

| Code | Server | Keywords | Word IDs | Group | Notes |
|---|---|---|---|---|---|
| 28 | Δ | Detestable Golden Sunny Demon | 130, 145, 151 | 50 | field only (no dungeon); **solo** |
| 39 | Δ | Detestable Golden Messenger | 130, 145, 152 | 51 | field only; **solo** |
| 40 | Δ | Detestable Golden Scent | 130, 145, 153 | 52 | field only; **solo** |
| 41 | Δ | Detestable Golden New Truth | 130, 145, 154 | 53 | field only; **solo** |
| 42 | Δ | Detestable Golden Gate | 130, 145, 155 | 54 | field only; **solo** |
| 29 | Δ | Discovered Primitive Touchstone | 116, 132, 150 | 55 | field arrival is enough |
| 32 | Δ | Hideous Destroyer's Far Thunder | 119, 135, 158 | 58 | P1 B1 room 0; P2 B3 room 5 (Gott Statue: Kotetsu Sword, itemID `0x330050`) |
| 33 | Θ | Soft Solitary Tri Pansy | 120, 136, 159 | 59 | built as a dungeon (type 4): events in **dungeon 1**: P1 B1 r0, P2 B1 r3, P3 B2 r3, P4 B3 r3, P5 B4 r2 |
| 34 | Θ | Beautiful Someone's Treasure Gem | 121, 137, 160 | 60 | **party: Gardenia (13)**; P1 B1 r0, P2 B3 r5 |
| 35 | Δ | Raging Passionate Melody | 122, 296, 146 | 61 | P1 B1 r0; P2 B3 r5 (Gott Statue: Spiral Edge, itemID `0x31003c`) |
| 16 | Δ | Hideous Someone's Giant | 119, 137, 149 | 62 | protected (Virus Core T ×1); special field model; P1 B2 room 3 |

## Critical path per group

1. **S50–S54, the Gob Kings' tag (GOB1-1 … GOB1-5).** Top page: step 0 posts **BBS 9/(g − 50)**;
   reading it unlocks the field's words (step 1). Mac Anu, **alone**: with anyone in the party,
   steps 2/4 register the area code ("Oh yeah, I have to go alone.") and the gate refuses. On
   arrival a golden goblin (spawn type 5: 131, 132, 140, 147, 154) appears beside Kite and runs
   (step 7: "Defeat the golden goblin running in the field."). Step 8, "target gone" for it, gives
   the reward and finishes: items (6, 60), (7, 60), (8, 60), (9, 60), then key item (15, 50) for
   GOB1-5. Each needs the previous one complete plus a main group (G11, G17, G21, G24, G31).
2. **S55, LV UP.** Top page: BBS **10/1** unlocks Discovered Primitive Touchstone (29). From Mac
   Anu, arriving in its field (phase 4) completes the group. Nothing else.
3. **S58, Sanjuro.** Top page: BBS **11/4** unlocks Hideous Destroyer's Far Thunder (32). Mac Anu,
   any party. Dungeon point 1 (B1 room 0): Sanjuro spawns and talks (talking again only repeats
   "If you get the Kotetsu Sword give it to me"). Point 2 (B3 room 5, the Gott Statue room): once
   no enemy is active, step 5 ("Sanjuro was looking for this.") **moves the party back to B1
   room 0** (`ccEvRoom` 0/0). The Kotetsu Sword, item (2, 80), is the statue's treasure (room
   itemID). With it, arriving at point 1 runs step 6: "Kotetsu Sword: Give / Keep". **Give**
   (choice 1) gives Sanjuro's address and item (12, 1), returns to Mac Anu and finishes (step 8;
   step 11 is the same via talking to him). Keep (choice 2) only repeats.
4. **S59, Gardenia I.** Top page: BBS **12/10** (step 0 posts 12/0–12) unlocks Soft Solitary Tri
   Pansy (33, Θ). From Dun Loireag. The area is built as a dungeon: its first part stands in for
   the field and its down stairs lead into dungeon 1. Point 1 (arrival): Heril and three fans; key
   item (15, 58) Love Letter (talking to the four is optional). Points 2, 3, 4 (the stair rooms of
   B1–B3): Gardenia runs on (each reloads the room). Point 5 (B4 room 2): Gardenia and a scene
   enemy (type 5, code 49); once nothing is active (step 16) the room reloads, Gardenia takes the
   letter, gives her address, and the game returns to Dun Loireag (step 18).
5. **S60, Gardenia II.** Needs G24 and S59. Desktop: mail **83** is delivered on a desktop arrival
   (step 0); reading it unlocks Beautiful Someone's Treasure Gem (34, Θ). Dun Loireag. **Party:
   Gardenia (13)** (without her, steps 2/4 block the words). Field arrival scene (step 6), dungeon
   point 1 (B1 room 0, step 7), point 2 (B3 room 5) with no enemy active: back to Dun Loireag
   (step 8).
6. **S61, Natsume.** Top page: BBS **11/1** (step 0 posts 11/0–2) unlocks Raging Passionate Melody
   (35). Mac Anu, any party. Dungeon point 1 (B1 room 0): Natsume; walking near marker 0 plays her
   lines (step 3, optional). Point 2 (B3 room 5): "Natsume was looking for this." (step 11, no room
   change). The Spiral Edge, item (0, 60), is the Gott Statue's treasure. With it, point 1 runs
   step 5: "Spiral Edge: Give / Keep". **Give** (choice 1) gives Natsume's address, returns to Mac
   Anu and finishes (step 7; step 10 via talking to her).
7. **S62, Server 1.** Needs the Vol. 1 ending's mail **84**. Desktop: reading it gives key item
   (15, 19) Virus Core T and unlocks Hideous Someone's Giant (16). From Mac Anu, its words open the
   gate hack menu (protect: 1 core 19). Dungeon point 1 (B2 room 3): a magic portal (code 214)
   spawns ("This is the cause of the accident."); once nothing is active (step 4) the game returns
   to Mac Anu and finishes. In the save this happens in Vol. 2.

**Optional steps** throughout: all "step repeats" steps (party nags, talk-again lines, the "Keep"
answers), the fans' lines in S59, Natsume's marker lines in S61.

## Runner plan (`tools/side_vol1.py`)

Same harness conventions as the main story: each scenario starts on the desktop, ends with its
group complete, and the side runner logs out and saves (`vol1_gNN.psu`). `require()` fails a
chained group at once when its predecessor is not complete.

| Runner | Start save | Steps | Gaps |
|---|---|---|---|
| S50–S54 | G11/17/21/24/100 | `top_page`; `read_bbs(9, g−50)`; `log_out`; `log_in`; `to_town(Mac Anu)`; `gate` (alone); `defeat` until done | the goblin flees: see unknowns |
| S55 | G12 | `read_bbs(10, 1)`; `log_in`; `to_town(Mac Anu)`; `gate(29)` | — |
| S58 | G21 | `read_bbs(11, 4)`; Mac Anu; `gate(32)`; `enter_dungeon`; point 1; point 2 (sent back to B1); point 2 again; **open the Gott Statue**; point 1; OK on "Give" | `open_statue` |
| S59 | G21 | `read_bbs(12, 10)`; Dun Loireag; `gate(33)`; `leave_floor`; `take_stairs(up=False)` into dungeon 1; points 2, 3, 4; point 5 `defeat` | — |
| S60 | G24 (+S59) | `read_mail(83)`; Dun Loireag; `invite(13)`; `gate(34)`; `dungeon_points(1, 2)` | — |
| S61 | G17 | `read_bbs(11, 1)`; Mac Anu; `gate(35)`; point 1, `goto_marker(0)`; point 2; **open the Gott Statue**; point 1; OK on "Give" | `open_statue` |
| S62 | G100 | `read_mail(84)`; `log_in` (Dun Loireag, G101's arrival); `to_town(Mac Anu)`; `gate(16)` (hack); `enter_dungeon`; point 1; `defeat` | — |

**Suggested runs** (`--side` starts from the latest start save of its list; the main-story saves
carry no sidequest progress, so a chain must be in one run):

- `--side 50,55,61,51,58,59,52,60,53` from the G24 save (every header holds there);
- `--side 50,51,52,53,54,62` from the G100 save (Vol. 2 start: the whole goblin chain and Server 1).

### Results (first runs, 2026-11-30)

Every Vol. 1 sidequest passes: S50–S53 (61–73 s each, from the G24 save and again from G100),
S54 63 s, S55 49 s, S58 193 s, S59 225 s, S60 222 s, S61 251 s, S62 146 s. What the runs settled:

- **Gott Statues** are gimmicks of `base->type & 0x100000` (the action button opens
  `kMenuItemIdol`); the hook's `OpenGimmick` (35) and `Story.open_statue()` take their items.
- **"No active objects" counts an untaken statue item and the floor's open portals.** S58's room
  change to point 1 (step 5) only runs once the Kotetsu Sword is taken, and S60's point 2 once the
  statue is emptied; `Story.finish_at_point` (used by `dungeon_points`) takes the room's statue,
  then clears the floor, when a final point's scene does not come.
- **The quest item ends the quest at once.** With the Spiral Edge or the Kotetsu Sword in hand,
  the "Give" step runs right away (in the statue room for Natsume, after the room change for
  Sanjuro), and OK through the prompt picks "Give".
- **The golden goblins** are caught and beaten by `defeat` as it is.
- **S62 in Vol. 2** works from the G100 save (Mac Anu is still a server choice).
### Original unknowns (now settled, kept for reference)

- **The golden goblin runs away.** `attack` takes the nearest enemy in `cmndEneRoot` (registered
  by `ccEntryCmnd`); whether the goblin stays registered and `ccSkillRequest` chases it far enough
  is untested. If `defeat` idles with no target, the harness needs a "walk to the nearest enemy"
  step (another possible gap).
- **Sanjuro's room change.** Step 5 moves the party to B1 room 0 as soon as the statue room has no
  active enemy, before the statue can be opened; the scenario resets `s.floor = 0` and walks back.
  If the sword is somehow taken first, the second visit is harmless.
- **"Give" is the default choice.** As in G11, OK through the prompt is assumed to pick choice 1.
- **S62 in Vol. 2.** G101 is pending in the G100 save: logging in lands in Dun Loireag with its
  BlackRose arrival scene. That Mac Anu is still a server choice there, that G101 does not block
  the Chaos Gate, and that field 16 (a special field model, like Holy Ground) has a door into its
  dungeon are untested. `enter_dungeon` may need the block-change path instead.
- **Mail 83 delivery** (S60) happens on a desktop *arrival* after S59 completes; the side runner's
  log-out after S59 gives one when both run in one list. Started alone from a save that already
  has S59, the desktop at load should run step 0 too.
- **Arrival scenes from the main story.** Starting from G17 plays G18's Mac Anu scene; from G21,
  G22's potion scene (the S-runner's top page visit also sets G22 step 1). `arrive()` lets any such
  scene play out; none blocks the gate words.
