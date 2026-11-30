# Vol. 4 (Quarantine) minimal walkthrough and runner plan

The critical path through Volume 4, decoded from the event scripts, plus the story runner plan
(`tools/story_vol4.py`, one scenario per group, same conventions as Vols. 1–3). Full step detail:

```
python3 tools/evdecode.py --vol 4 --main            # readable
python3 tools/evdecode.py --group 311               # one event
```

Mechanics are as in [walkthrough_vol1.md](walkthrough_vol1.md); the step rules and lessons from
Vols. 2 and 3 apply ([walkthrough_vol2.md](walkthrough_vol2.md),
[walkthrough_vol3.md](walkthrough_vol3.md)): every unflagged step is checked every frame (mail
replies, per-member lines and "step repeats" nags are not required), "member in party −1" means
anyone, spawn type 6 is a scene enemy, and **an area's event steps name the server it is entered
from**, so every gate is taken from the area's own server.

## Groups

Vol. 4 main events are groups 300–317. Group 300 is not a script: answering Vol. 3's clear-data
prompt marks it complete.

| Group | Name | Role |
|---|---|---|
| 301–313 | M401–M413 | the main story |
| 314 | Ending | plays on the desktop after G313's final battle; clears the volume |
| 315 | M415 | the epilogue: back in Mac Anu, then Aqua Field with Orca |
| 316, 317 | ADD SPC, ITEM COMPLETE | after the epilogue: one mail each, completed by reading it |

**Required runners: 14 (G301–G313 and G315),** plus the G300 transition. G314 is folded into the
G313 runner (as G31, G116 and G219 were). G316 and G317 are optional post-game rewards; one small
runner reads both mails.

Vol. 4 is the last volume, so its clear-data prompt does not convert the save: the game
(`evmng.cpp`, op 0x93) only moves to a next volume while `volumeNum < kMaxVolume`. After the
prompt the desktop stays in Vol. 4, and G315 starts there.

## Areas on the route

The new server is **Ω Lia Fail** (town 4), opened by G301's mails. Area types from
`eventAreaInfo` (`world_man.cpp`); type 4 means built as a dungeon (events in dungeon 1).

| Code | Server | Keywords | Word IDs | Notes |
|---|---|---|---|---|
| 100 | Ω | Bigoted Snowflake's Capsule | 89, 98, 107 | protected; G302 |
| 101 | Σ | Screaming Wind Sand's Fate Castle | 90, 99, 108 | protected; G304, points 1–6 |
| 117 | Σ | Unmatched Worst Abyss | 265, 58, 297 | G305 |
| 102 | Ω | Cruel Vindictive Scars | 91, 100, 109 | protected; G306, G308 (boss (7, 14), field 11), G310 (boss (7, 6), field 7) |
| 107 | Σ | Graceful Tempting Fallen Angel | 96, 105, 114 | protected; G307 (boss (7, 5), field 6) |
| 103 | Ω | Splendid Emerald Nobleman | 92, 101, 110 | protected; **built as a dungeon** (events in dungeon 1); G311 |
| 104 | Ω | Dreaming Moonlit Gravestone | 93, 102, 111 | protected; G311 |
| 105 | Ω | Muted Starving Dry Sea | 94, 103, 112 | protected; G311 |
| 106 | Ω | Rotting Countless Sacrifice | 95, 104, 113 | protected; G311; G313's gate mark |
| 108 | Δ | Reincarnated Purgatorial Altar | 97, 106, 115 | protected; G312: boss (7, 15) beyond the dungeon's exit door (field 12) |
| 14 | Δ | Bursting Passed Over Aqua Field | 0, 13, 26 | G315, with Orca |

## Critical path

0. **Transition** (end of the Vol. 3 runner's G218): answer the "Data Flag for .hack//OUTBREAK"
   prompt (No); the game converts to Vol. 4 (group 300), plays `opening4.pss` and lands on the
   desktop. Save there (`vol4_g300.psu`).
1. **G301** (M401). Desktop: cutscenes 77/78, mails 74/75/372; only the mailer works until the
   mails are read. Reading **mails 74 and 75** opens Lia Fail (event status 51 = 1). Log in to
   **Fort Ouph**: Elk asks about Mia (marker 6). Then **Lia Fail**: while status 51 is set it is
   the overrun Lia Fail (town 5): Helba, BlackRose and Balmung; Helba warps everyone to the real
   Lia Fail (town 4), where Wiseman joins them; Bigoted Snowflake's Capsule opens (mail 373). The
   group completes at once (flag −2).
2. **G302** (M402). From Lia Fail, **Bigoted Snowflake's Capsule** (100, protected). Dungeon point 1:
   a scene enemy (6, 110); once it is beaten, back to Lia Fail, mail 82.
3. **G303** (M403). Desktop: The World is locked until **news 28** is read. Lia Fail: BlackRose
   (marker 1) and an NPC (3, 104, marker 3). **Talk to the NPC**: opens Screaming Wind Sand's Fate
   Castle.
4. **G304** (M404). Fort Ouph. **Party: BlackRose.** **Screaming Wind Sand's Fate Castle** (101,
   protected). Dungeon points 1–6; point 6: key item (15, 46), back to Fort Ouph, where Elk waits
   (marker 6): mail 249.
5. **G305** (M405). Read mail 249 (opens Unmatched Worst Abyss). Fort Ouph. **Party: Piros.**
   **Unmatched Worst Abyss** (117). Dungeon point 1: an NPC (3, 119); item (10, 20), mail 76, back
   to Fort Ouph.
6. **G306** (M406). Read mail 76. Lia Fail: Helba and three NPCs; key item (15, 12), opens Cruel
   Vindictive Scars; the scene reloads the town. **Cruel Vindictive Scars** (102, protected): field,
   dungeon point 3 (any party; only the lines differ): opens Graceful Tempting Fallen Angel, back to
   Lia Fail.
7. **G307** (M407). Fort Ouph: **Graceful Tempting Fallen Angel** (107, protected). Dungeon point 1
   leads to field 6: boss **(7, 5)**, cutscenes 79/80/95; once it is gone, back to Fort Ouph,
   cutscenes 97/81.
8. **G308** (M408). Lia Fail: **Cruel Vindictive Scars** again. Dungeon points 2, then 3, which
   leads to field 11: boss **(7, 14)**, cutscene 82; once it is gone, cutscene 109 and back to Lia
   Fail (BlackRose in the party changes a status only).
9. **G309** (M409). Lia Fail: Helba and many NPCs; the arrival scene runs four dialogue steps in a
   row, reloads the town and completes the group (flag −2).
10. **G310** (M410). Lia Fail. **Party: BlackRose.** **Cruel Vindictive Scars** a third time. Dungeon
    point 4 leads to field 7: boss **(7, 6)**, cutscene 99; once it is gone, cutscene 101 and back to
    Lia Fail: five NPCs, mails 77/78/79.
11. **G311** (M411). Read **mails 77 and 79** (79 opens Reincarnated Purgatorial Altar). Top page:
    **BBS 27/0–27/3** open four Ω areas. In each, dungeon point 1 brings a magic portal; clear it
    (event statuses 28–31):
    - **Splendid Emerald Nobleman** (103): built as a dungeon; take its down stairs into dungeon 1.
    - **Dreaming Moonlit Gravestone** (104).
    - **Muted Starving Dry Sea** (105).
    - **Rotting Countless Sacrifice** (106): the portal appears once Kite stands on point 1.

    No scene sends Kite back, so after each area he leaves himself (Gate Out, then log in again at
    Lia Fail). The group completes once all four statuses are set.
12. **G312** (M412). Mac Anu: BlackRose (marker 6; her yes/no question only changes lines). **Party:
    BlackRose.** **Reincarnated Purgatorial Altar** (108, protected). Its event point 1 (B10, room 2)
    is the room with the door out of the dungeon (room type 24; `WORLD_MAN::Enter`, n = −255, area
    108 → field 12): boss **(7, 15)**, cutscenes 83/84; once it is gone, field 11 (Helba, cutscene
    86), then Lia Fail.
13. **G313** (M413) + **G314** (Ending). Lia Fail: BlackRose (marker 1). **Party: BlackRose and one
    more member.** Talk to BlackRose: "Are you ready?" → **Yes**. The town reloads with everyone, then
    field 8: the final boss **(7, 7)** in two rounds (cutscenes 105 and 87); change request 3 drops
    to the desktop. G314 then plays cutscenes 89/90/91/93, a short scene in Mac Anu's field 126, and
    back on the desktop clears the volume: the clear-data prompt (no next volume).
14. **G315** (M415). Desktop: only the mailer works until **mail 81** is read (opens Aqua Field).
    Mac Anu: Orca, BlackRose and five NPCs. **Talk to NPCs 135, 133, 131 and 134 and BlackRose**
    (statuses 17–21; the personal menu is locked meanwhile). Then **talk to Orca**. **Party: Orca**
    (server changes are locked). **Aqua Field** (14): dungeon point 3, an NPC (3, 137); back to Mac
    Anu.
15. *(Optional)* **G316/G317**: read mails 329 and 328 on the desktop.

## Runner plan (`tools/story_vol4.py`)

Same harness and helpers as Vol. 3 (`to_town`, `back_in_town`, `dungeon_points`, the
drain-capable `defeat`, `gate_out`/`top_page_back`, `read_news`). Saves are `vol4_gNNN.psu`;
`run()` chains all four volumes.

| Runner | Steps | New or changed |
|---|---|---|
| G300 | `answer_clear_prompt(4)`; save | — |
| G301 | `read_mail(74, 75)`; `log_in`; `to_town(FORT_OUPH)`; `play_scene` (Elk); `to_town(LIA_FAIL)`; `play_scene` until `done(301)` | Lia Fail constant (town 4); confirm the overrun Lia Fail is what `change_server(4)` reaches while status 51 is set |
| G302 | `log_in`; `to_town(LIA_FAIL)`; `gate(100)`; `enter_dungeon`; point 1; `defeat` (6, 110) | — |
| G303 | `read_news(28)`; `log_in`; `to_town(LIA_FAIL)`; `play_scene`; `talk(104, TARGET_NPC)` | — |
| G304 | `log_in`; `to_town(FORT_OUPH)`; `invite(BLACKROSE)`; `gate(101)`; points 1–6; `play_scene` (Elk) | — |
| G305 | `read_mail(249)`; `log_in`; `to_town(FORT_OUPH)`; `invite(PIROS)`; `gate(117)`; point 1 | — |
| G306 | `read_mail(76)`; `log_in`; `to_town(LIA_FAIL)`; `play_scene` (reload); `gate(102)`; point 3 | — |
| G307 | `log_in`; `to_town(FORT_OUPH)`; `gate(107)`; point 1; `defeat` (7, 5) | — |
| G308 | `log_in`; `to_town(LIA_FAIL)`; `gate(102)`; points 2, 3; `defeat` (7, 14) | — |
| G309 | `log_in`; `to_town(LIA_FAIL)`; `play_scene` until `done(309)` | — |
| G310 | `log_in`; `to_town(LIA_FAIL)`; `invite(BLACKROSE)`; `gate(102)`; point 4; `defeat` (7, 6) | — |
| G311 | `read_mail(77, 79)`; `read_bbs((27, 0) … (27, 3))`; for each of 103 (stairs to dungeon 1), 104, 105, 106: `log_in`; `to_town(LIA_FAIL)`; gate; point 1; `defeat` until its status; `gate_out`; then wait for `done(311)` | event statuses 28–31 are not visible to the runner: wait on the step flags (steps 10, 13, 16, 19) instead |
| G312 | `log_in`; `to_town(MAC_ANU)`; `play_scene`; `invite(BLACKROSE)`; `gate(108)`; point 1 (the exit room, B10); `defeat` (7, 15); `play_scene` | — (the exit room carries event point 1) |
| G313 | `log_in`; `to_town(LIA_FAIL)`; `invite(BLACKROSE, BALMUNG)`; `talk(BLACKROSE)`; OK on "Yes" (the first choice); `play_scene`; `defeat` (7, 7) twice (wait on step 21); desktop; G314; `answer_final_prompt`; save | `answer_final_prompt`: no conversion, just the prompt closing and the desktop; G313 then saves like any group (`vol4_g313.psu` is the epilogue's start) |
| G315 | `read_mail(81)`; `log_in`; `to_town(MAC_ANU)`; `talk` to 135, 133, 131, 134, BlackRose; wait on step 13; `talk(ORCA)`; `invite(ORCA)`; `gate(14)`; `enter_dungeon`; point 3 | Orca's ID (2); invites while server change is locked |
| G316 | `read_mail(329, 328)` | optional |

### Harness work before G301

1. **Vol. 4 saves:** `story_save_path` names groups 300+ `vol4_gNNN.psu` (volume = 1 + min(group //
   100, 3)); `NO_SCENARIO` covers 220–299 and 314.
2. **Final clear prompt:** `answer_final_prompt` (`story_vol2.py`) closes the last volume's prompt
   and waits for the idle desktop; G313 calls it and then saves, so it is not a volume end.
3. **Unknowns to settle in the first run of each:** how the overrun Lia Fail (town 5) is entered in
   G301; Lia Fail's markers; the answer
   cursor's default in G313's "Are you ready?" (Yes must be chosen); whether Gate Out from a
   dungeon is the right way out of G311's areas (the personal menu's Gate Out works anywhere in The
   World).

### Order of work

Harness work, G300/G301 (transition and the warp to Lia Fail), G302–G306, the boss groups
G307/G308/G310 with G309 between them, the four-area G311, G312 (exit-door boss), G313 with the
ending, and the epilogue G315 (plus the optional G316). Commit and push after each group, as before.
