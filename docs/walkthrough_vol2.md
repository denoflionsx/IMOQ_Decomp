# Vol. 2 (Mutation) minimal walkthrough and runner plan

The critical path through Volume 2, decoded from the event scripts, plus the story runner plan
(`tools/story_vol2.py`, one scenario per group, same conventions as Vol. 1). Full step detail:

```
python3 tools/evdecode.py --vol 2 --main            # readable
python3 tools/evdecode.py --group 107               # one event
```

Mechanics, reference values and target types are as in [walkthrough_vol1.md](walkthrough_vol1.md).
Two points matter more here than in Vol. 1:

- **Every unflagged step is evaluated every frame** (`ccEventProgress` walks the whole script), so
  a step whose condition is never met does not block the steps after it. The group completes when
  the step holding `set event flag -1` runs. Vol. 2 has many side steps a runner can ignore: mail
  replies (condition "mail status 5" = the first reply choice, which grants an address or
  friendship), and per-member lines ("member in party X" for every possible party member).
- **"Step repeats"** steps are the gate/party nags (BlackRose not in the party, gate words entered
  without her); they set no flag and are not required either.

## Groups

Vol. 2 main events are groups 100–116 (`eventTblM2xx`). Group 100 is not a script: the volume
conversion marks it complete. Group 116 is the ending and runs by itself on the desktop after 115,
so it is folded into the G115 runner the way G31 was folded into G30.

**Required runners: 15 (G101–G115).** The Vol. 1 → Vol. 2 transition is the first part of G101.

## Areas on the route

All Λ (Carmina Gadelica) except the two Θ areas from G101/G102.

| Code | Server | Keywords | Word IDs | Notes |
|---|---|---|---|---|
| 27 | Θ | Chosen Hopeless Nothingness | 12, 25, 38 | protected (G101 unlocks the gate itself) |
| 43 | Θ | Soaring Sky Bounded Abyss | 39, 49, 297 | field only |
| 44 | Λ | Dolorous Evil-eyed Widow | 40, 50, 59 | protected |
| 45 | Λ | Nameless Seeker's Prairie | 41, 51, 60 | protected |
| 46 | Λ | Resurrecting Confused Judgment | 42, 52, 61 | protected; boss (7, 1) |
| 47 | Λ | Merciless Grieving Furnace | 43, 53, 62 | boss (7, 12) |
| 61 | Λ | Shapeless Haunted Holy Ground | 174, 15, 27 | |
| 48 | Λ | Dying Madness Haunted Land | 44, 54, 63 | protected; **events in dungeon 1** |
| 49 | Λ | Dazzling Sage's Arctic | 45, 55, 64 | visited in G112 and G113 |
| 50 | Λ | Blooming Promised Walkway | 46, 56, 65 | protected |
| 51 | Λ | Scattering Fossil's Milestone | 47, 57, 66 | |
| 52 | Λ | Pulsating Worst Core | 48, 58, 67 | protected; leads to field 13 (Truth's Core), boss (7, 2) |

## Critical path

0. **Transition** (end of the Vol. 1 runner's G30): the staff roll ends on desktop menu 8, "Data
   Flag for .hack//INFECTION. Save?". Answer it; the game then increments `volumeNum`, runs
   `ccStartEventConvert` (group 100 complete), plays `opening2.pss` and lands on the desktop in
   Vol. 2. Saving the clear data also gives a resumable start: loading a clear save
   (`clearFlag` 1, group 100 not complete) converts it the same way.
1. **G101** (M201). Step 0 on the desktop: name entry (it did not stop the runner in testing),
   streams 23/24, every member address, mail 25. Log in to **Dun Loireag**: BlackRose waits (spawn,
   marker 6). Invite her, gate to **Chosen Hopeless Nothingness** (27), enter the dungeon, event
   points 2, 3, 4, 5, 6, 7 in order (point 7 runs three phases: arrival, setup, act). Streams 25/26,
   back to Dun Loireag; key item (15, 60) becomes (15, 69); mails 31/32.
   *Ignore:* steps 1–11 (replies to mails 25–30 for Mistral/Piros/Sanjuro/Gardenia/Natsume).
2. **G102** (M202). Desktop: read mail 32 (unlocks **Soaring Sky Bounded Abyss**, 43). Log in, gate
   to 43; arriving in the field is enough (the event sends Kite back to Dun Loireag). Stream 27,
   mail 33.
3. **G103** (M203). Read mail 33. Log in and **change server to Carmina Gadelica** (town 2, newly
   allowed). Act on the item shop (target 8, code 11). Key item (15, 15), mail 47; gate mark on 44.
4. **G104** (M204). Top page: read **BBS 3/2**. Log in to Carmina Gadelica: Mia (marker 1) and Elk
   (marker 2) wait. **Party: Mia and Elk.** Gate to **Dolorous Evil-eyed Widow** (44, protected:
   hack it in the gate menu). Dungeon points 2 → 1. Point 1 spawns scene portal 59; clear it
   ("no active objects"); back to town.
5. **G105** (M205). Top page: read **BBS 5/3**. Gate to **Nameless Seeker's Prairie** (45,
   protected). Dungeon points 2 → 1; point 1 spawns scene portal 88 and an NPC (3, 138). Clear the
   portal; back to town, mail 34. *Any party:* steps 5–13 and 17–25 are per-member lines.
6. **G106** (M206). Desktop: read mail 34. Log in to Carmina Gadelica (an event object spawns,
   (4, 29), nothing to do). Mails 35/36; gate mark on 52.
7. **G107** (M207). Read mails 35 and 36 (step 4 needs 35). Log in: BlackRose (marker 5), key item
   (15, 12). **Party: BlackRose.** Gate to **Resurrecting Confused Judgment** (46, protected).
   Field, dungeon, event points 4, 1, 2, 3 (streams 28 and 29 on the way). Point 3: boss **(7, 1)**
   spawns; defeat it (stream 36), scene change, stream 38, back to Carmina Gadelica. Then **act on
   the Chaos Gate** (target 13, code 16; Lios has shut it, so this only talks), Gate Out to the top
   page, where log in and BBS are forbidden: "back" (operation 8) completes the group.
   *Ignore:* step 5 (reply to mail 36: BlackRose friendship).
8. **G108** (M208). Desktop: read mail 38. Log in: Mistral (marker 5) plus six NPCs (3, 122–127,
   talking optional). **Party: Mistral.** Gate to **Merciless Grieving Furnace** (47). Dungeon event
   points 4, 1, 2. Point 2: boss **(7, 12)**; defeat it, stream 30, scene change to field 9 (Helba,
   stream 49), back to town. Item (12, 21), mail 118.
9. **G109** (M209). Read mail 118. **Party: Piros.** Gate to **Shapeless Haunted Holy Ground** (61).
   Dungeon points 2 → 1 (Mia appears); back to town, mail 39.
10. **G110** (M210). Read mail 39. Top page: read **BBS 13/2**. Log in: BlackRose spawns (marker 5)
    and the arrival step completes the group. Mail 41.
11. **G111** (M211). Read mail 41. Log in, then **Dying Madness Haunted Land** (48, protected).
    The area is built as a dungeon (field type 4): its dungeon 0 stands in for the field, and its
    down stairs lead into **dungeon 1** (`WORLD_MAN::Enter`), where the events are: event points
    2 → 1 (Balmung). Key item (15, 43), back to town, mails 40/42.
12. **G112** (M212). Read mail 40. **Party: BlackRose.** Gate to **Dazzling Sage's Arctic** (49).
    Dungeon points 2 → 1 (Wiseman, NPCs 80/81); back to town, mail 43.
13. **G113** (M213). Read mail 43. **Party: BlackRose.** Gate to **Blooming Promised Walkway** (50,
    protected). Dungeon: the event point spawns scene portal 213; clear it; key item (15, 62), back
    to town. Then Balmung's scene in the Walkway dungeon (steps 12–13), then **Dazzling Sage's
    Arctic again** (49, dungeon): Wiseman takes (15, 62) and gives (2, 81). Mails 44/45, Wiseman's
    address.
14. **G114** (M214). Read mail 44. Top page: read **BBS 3/5**. Log in: BlackRose (marker 2).
    **Party: BlackRose.** Gate to **Scattering Fossil's Milestone** (51). Dungeon event points
    (NPC (3, 139), event object (4, 29)); back to town. Unlocks **Pulsating Worst Core** (52).
    *Any second member:* steps 12–20 are per-member lines.
15. **G115** (M215) + **G116** (ENDING). Log in: Balmung (marker 5), key item (15, 16).
    **Party: BlackRose.** Gate to **Pulsating Worst Core** (52, protected). Field, dungeon, event
    point 1, 3, 2. Point 2 changes scene to **field 13 (Pulsating Truth's Core)**: six NPCs spawn
    (3, 103–107 and 140). **Talk to all six** (each sets event status 10–15; step 21 needs all of
    them). Key item (15, 68), scene change to field 3: boss **(7, 2)**. Defeat it; streams 31, 32,
    33, 43; change request 3 drops to the desktop, where G116 plays streams 45/34/35, delivers mails
    46/123 and clears the volume (expect the clear-data save prompt again, now for Vol. 2).

## Runner plan (`tools/story_vol2.py`)

Same harness as Vol. 1 (`tools/pcsx2_test.py --test story`, a new `story2` entry or a `--vol 2`
switch), with the Vol. 1 rules carried over: every group starts and ends on the desktop; each
group saves as `story_saves/vol2_gNNN.psu`; field portals are cleared before the dungeon, floor
portals before leaving a floor, event rooms last, scene portals skipped unless the step needs
them; the party is made through invites as a player would.

| Runner | Steps (helpers from `story_vol1.py`) | New or changed |
|---|---|---|
| G101 | `answer_clear_prompt`; `read_mail(25)`; `log_in` (Dun Loireag); `invite(15)`; `gate(27)` (hack); `enter_dungeon`; `goto_point` 2…7 with `play_scene`; `log_out` | answer menu 8 and wait for group 100 + desktop; save the clear data as `vol1_clear.psu` |
| G102 | `read_mail(32)`; `log_in`; `gate(43)`; `play_scene` (sent back to town) | — |
| G103 | `read_mail(33)`; `log_in`; `change_server(2)`; `talk` to the item shop (8, 11) | Carmina Gadelica marker/shop positions |
| G104 | `read_bbs(3, 2)`; `log_in`; `invite(1, 10)`; `gate(44)` (hack); dungeon 2 → 1; `clear_enemies(scene=True)` | — |
| G105 | `read_bbs(5, 3)`; `log_in`; `gate(45)` (hack); dungeon 2 → 1; `clear_enemies(scene=True)` | — |
| G106 | `read_mail(34)`; `log_in`; `log_out` | — |
| G107 | `read_mail(35, 36)`; `log_in`; `invite(15)`; `gate(46)` (hack); dungeon 4, 1, 2, 3; `defeat` boss (7, 1); `play_scene`; `gate_out`; `top_page_back` | the gate is shut (step 25 only talks); Gate Out to the top page and "back" (operation 8) end the group |
| G108 | `read_mail(38)`; `log_in`; `invite(16)`; `gate(47)`; dungeon 4, 1, 2; `defeat` (7, 12); `play_scene` (field 9) | — |
| G109 | `read_mail(118)`; `log_in`; `invite(8)`; `gate(61)`; dungeon 2 → 1 | — |
| G110 | `read_mail(39)`; `read_bbs(13, 2)`; `log_in` | — |
| G111 | `read_mail(41)`; `log_in`; `gate(48)` (hack); `leave_floor`; `take_stairs(up=False)` into dungeon 1; 2 → 1 | `Descend` follows a field-type-4 area's stairs from dungeon 0 into dungeon 1 |
| G112 | `read_mail(40)`; `log_in`; `invite(15)`; `gate(49)`; dungeon 2 → 1 | — |
| G113 | `read_mail(43)`; `log_in`; `invite(15)`; `gate(50)` (hack); dungeon point; `clear_enemies(scene=True)`; `play_scene`; `gate(49)`; dungeon to Wiseman's point | first runner that needs two areas in one group |
| G114 | `read_mail(44)`; `read_bbs(3, 5)`; `log_in`; `invite(15)` + any second member; `gate(51)`; dungeon points | — |
| G115 | `log_in`; `invite(15)`; `gate(52)` (hack); dungeon 1, 3, 2; `talk` to (3, 103–107, 140) in field 13; `defeat` (7, 2); `until` desktop; G116 ending; stop at the clear prompt | NPCs spawn at marker −1 (their own positions): `talk` must find event NPCs by code, not by marker |

### Harness work before G101

1. **Vol. 2 boot and resume.** `--resume --from 101` must load a Vol. 2 save. Keep the save
   directory and the `vol2_gNNN.psu` naming separate from Vol. 1 (`vol1_gNN.psu`), so both volumes'
   saves sit side by side.
2. **Transition helper.** Move the end of Vol. 1 G30 (stop at menu 8) and the start of Vol. 2 into
   one `answer_clear_prompt` step: confirm the save, wait for `ccEventWordValue(100)` complete and
   game status 2. When the Vol. 1 chain runs into Vol. 2 it calls this; on its own, G101 resumes
   from `vol1_clear.psu`.
3. **Volume-aware constants.** Group numbers (`done(101)`), `NO_SCENARIO`/`LAST_GROUP`, and the
   Λ word IDs come from the table above. `TARGET_ITEM_SHOP` and `GATE` are unchanged.
4. **Unknowns to settle in the first run of each:** the Carmina Gadelica layout (shop, gate,
   marker 5), whether area 48's door enters dungeon 1 directly (field type 4 areas treat dungeon 0
   as the field), and whether the six Truth's Core NPCs can all be reached on foot from where
   field 13 starts.

### Order of work

G101 (transition + Θ dungeon, reuses everything), then G102–G106 (mail/BBS/town and two simple Λ
dungeons, which shake out Carmina Gadelica), then the boss groups G107/G108, then G109–G112, the
two-area G113, G114, and finally G115 with the ending. Commit and push after each group, as in
Vol. 1.
