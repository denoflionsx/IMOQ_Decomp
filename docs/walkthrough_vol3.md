# Vol. 3 (Outbreak) minimal walkthrough and runner plan

The critical path through Volume 3, decoded from the event scripts, plus the story runner plan
(`tools/story_vol3.py`, one scenario per group, same conventions as Vols. 1 and 2). Full step
detail:

```
python3 tools/evdecode.py --vol 3 --main            # readable
python3 tools/evdecode.py --group 207               # one event
```

Mechanics are as in [walkthrough_vol1.md](walkthrough_vol1.md); the step rules from
[walkthrough_vol2.md](walkthrough_vol2.md) apply: every unflagged step is checked every frame, so
mail replies, per-member lines and "step repeats" nags are not required. Two things are new in
Vol. 3:

- **"Member in party −1"** means anyone at all. Two groups (G204, G206) refuse the gate unless
  Kite goes **alone**: the nag step registers the area code (blocking the words) while anyone is
  along. A party disbands on logging out, so a solo group just invites no one.
- **Spawn type 6** is a scene enemy (`ccEntryEventMng` → `entryObject`, entRoot 0), and spawning it
  closes the room's doors. The "no active objects" step after it waits for that fight to end.

## Groups

Vol. 3 main events are groups 200–219. Group 200 is not a script: answering Vol. 2's clear-data
prompt marks it complete, the same way group 100 opened Vol. 2. Group 219 is the ending, which
plays by itself on the desktop after G218, so it is folded into the G218 runner.

**Required runners: 18 (G201–G218).** As in Vol. 2, a transition step (G200) answers the previous
volume's clear-data prompt and saves the Vol. 3 start (`vol3_g200.psu`).

## Areas on the route

The new server is **Σ Fort Ouph** (town 3), opened in G203. Areas are on Σ unless marked otherwise.

| Code | Server | Keywords | Word IDs | Notes |
|---|---|---|---|---|
| 71 | Σ | Chatting Snaring Twins | 68, 75, 82 | protected; G203 and G218 (boss (7, 4) in field 5) |
| 15 | Δ | Hidden Forbidden Holy Ground | 1, 14, 27 | **solo**; field arrival only |
| 13 | Λ | Pulsating Truth's Core | 48, 298, 67 | field; G206, G212, G216, G218 |
| 72 | Σ | Tested Quicksilver Valkyrie | 69, 76, 83 | **solo**; events in **dungeon 1** (built as a dungeon, like Vol. 2's area 48) |
| 73 | Σ | Turbulent Distrusting Ice Wall | 70, 77, 84 | protected; boss (7, 3) beyond the point 1 room's exit (field 4) |
| 74 | Σ | Rising Implacable Sipping Bug | 71, 78, 85 | protected |
| 86 | Σ | Dying Windmill's Neigh | 44, 235, 236 | |
| 47 | Λ | Merciless Grieving Furnace | 43, 53, 62 | boss (7, 13) in field 10, beyond the same exit door as Vol. 2's point 2 |
| 75 | Σ | Sorrowful Sweltering Arena | 72, 79, 86 | |
| 76 | Σ | Fleeting Fallow Chaos | 73, 80, 87 | protected |
| 77 | Σ | Resonating False Grasslands | 74, 81, 88 | protected |

## Critical path

0. **Transition** (end of the Vol. 2 runner's G115): answer the "Data Flag for .hack//MUTATION"
   prompt (No); the game converts to Vol. 3 (group 200), plays `opening3.pss` and lands on the
   desktop. Save there (`vol3_g200.psu`).
1. **G201** (M301). Desktop arrival: cutscenes 52/53, mails 48/323. **The World is locked** (desktop
   operation 0 forbidden) until **news 19** is read. Then log in: arriving plays cutscene 54 and
   completes the group (mail 50).
2. **G202** (M302). Read mail 50. Log in and **change server to Mac Anu**: Mistral waits (marker 6);
   the scene moves Kite to Carmina Gadelica, cutscene 55, mails 51/52.
3. **G203** (M303). Read mails 52 and 51. Top page: **BBS 8/7** (opens Fort Ouph and Chatting
   Snaring Twins). Log in, **change server to Fort Ouph**, gate to **Chatting Snaring Twins** (71,
   protected). Dungeon event points 1, 2, 3, 4, then 5: Balmung and a scene enemy (6, 164); defeat
   it ("no active objects"), cutscene 56; point 6: Balmung, cutscene 57, key item (15, 44), back to
   Fort Ouph, mail 53.
4. **G204** (M304). Read mail 53. Log in, **change server to Mac Anu**. **Alone**, gate to **Hidden
   Forbidden Holy Ground** (15). Arriving plays cutscene 58 and sends Kite back to Mac Anu (mail
   54). *Ignore:* steps 10–17 (address mails from members whose addresses Kite holds).
5. **G205** (M305). Read mail 54 (its reply is optional: Wiseman friendship). Log in, Fort Ouph:
   Wiseman (marker 6) gives key item (15, 14) and mail 64.
6. **G206** (M306). Read mail 64 (opens Pulsating Truth's Core). From Carmina Gadelica, gate to
   **Truth's Core** (13): an NPC (3, 102) and a scene enemy (6, 72) at marker 1; defeat it; item
   (12, 6), back to Carmina Gadelica. Change server to Fort Ouph. **Alone**, gate to **Tested
   Quicksilver Valkyrie** (72): its down stairs lead into dungeon 1, point 1: Helba and magic
   portal 64; once nothing is left, back to Fort Ouph, mails 61/65.
7. **G207** (M307). Read mail 61. Fort Ouph: an NPC (3, 80), key item (15, 14). **Party:
   BlackRose.** Gate to **Turbulent Distrusting Ice Wall** (73, protected). Field, dungeon point 1;
   its room's exit leads to field 4: boss **(7, 3)**, cutscenes 66/59; once it is gone, back to
   Fort Ouph, cutscene 60.
8. **G208** (M308). Desktop: The World is locked until **news 20, 21 and 22** are read. Log in:
   cutscene 61, mail 66.
9. **G209** (M309). Read mail 66. Fort Ouph: Balmung waits at marker 7; **walk up to him** ("near
   marker 7"): key item (15, 15), opens Rising Implacable Sipping Bug. **Party: Balmung.** Gate to
   **Rising Implacable Sipping Bug** (74, protected). Field, dungeon points 1, then 2: a scene enemy
   (6, 295); defeat it; back to Fort Ouph.
10. **G210** (M310). Fort Ouph: Piros waits (marker 6). **Party: Piros.** Gate to **Dying
    Windmill's Neigh** (86). Dungeon point 1 sends Kite back to Fort Ouph with mail 72. The group
    completes when **mail 72 is read on the desktop**.
11. **G211** (M311). Fort Ouph, then Carmina Gadelica: Balmung (marker 2) and BlackRose (marker 4). **Party: Balmung and
    BlackRose.** Gate to **Merciless Grieving Furnace** (47) from Carmina Gadelica, where the scene with
    the two plays. In the dungeon, the room
    with Vol. 2's point 2 has a door out of the dungeon (`WORLD_MAN::Enter`, n = −255, area 47 →
    field 10 in Vol. 3): through it, boss **(7, 13)** and cutscene 62; once it is gone, cutscene 74
    and back to Carmina Gadelica, mail 67.
12. **G212** (M312). Read mail 67. Top page: logging in is locked until **BBS 19/8** is read. Log
    in, Carmina Gadelica: BlackRose (marker 5). **Party: BlackRose.** Gate to **Truth's Core** (13):
    the arrival scene sends Kite back to Carmina Gadelica, cutscene 63, opens Sorrowful Sweltering
    Arena.
13. **G213** (M313). Fort Ouph. **Party: BlackRose** (Balmung optional: only his lines change). Gate
    to **Sorrowful Sweltering Arena** (75). Field, dungeon point 1: Helba and a scene enemy (6,
    265), a second one after it; defeat them; back to Fort Ouph, mail 68.
14. **G214** (M314). Top page: **BBS 23/1** (opens Fleeting Fallow Chaos). Gate to **Fleeting Fallow
    Chaos** (76, protected). Dungeon point 1 spawns magic portal 127; once nothing is left, back to
    Fort Ouph.
15. **G215** (M315). Top page: **BBS 3/6** (opens Resonating False Grasslands). Gate to
    **Resonating False Grasslands** (77, protected). Dungeon point 1: key item (15, 45), back to Fort
    Ouph, mail 69.
16. **G216** (M316). Read mail 69. Log in to Carmina Gadelica; gate to **Truth's Core** (13):
    Balmung, Wiseman, BlackRose and Helba wait; the scene sends Kite back to Carmina Gadelica.
17. **G217** (M317). Top page: **BBS 22/1, 22/2 and 22/3**. Log in to Carmina Gadelica: Elk's scene
    completes the group (mails 70/321).
18. **G218** (M318) + **G219** (ENDING). Read mail 70. Gate to **Truth's Core** (13): the scene
    sends Kite back to Carmina Gadelica. **Party: BlackRose.** Change server to Fort Ouph, gate to
    **Chatting Snaring Twins** (71). Dungeon points 1, then 5: the scene moves to field 5: boss
    **(7, 4)**, cutscene 64; once it is gone, change request 3 drops to the desktop, where G219
    plays cutscenes 70/65, delivers mails 71/182 and clears the volume (the clear-data prompt for
    Vol. 3).

## Runner plan (`tools/story_vol3.py`)

Same harness and rules as Vol. 2 (`story_vol2.py`'s helpers: `dungeon_points`, the drain-capable
`defeat`, `gate_out`/`top_page_back`). Saves are `vol3_gNNN.psu`; `run()` chains all three
volumes, with G115 and G218 as volume ends.

| Runner | Steps | New or changed |
|---|---|---|
| G200 | answer the clear-data prompt (No); wait for group 200 and the desktop; save | generalize Vol. 2's `g100` into a transition helper |
| G201 | `read_news(19)`; `log_in`; `play_scene` | **`ReadNews` hook command** (desktop: marks a delivered news item read, state 3, as the News app does) |
| G202 | `read_mail(50)`; `log_in`; `change_server(MAC_ANU)`; `play_scene` | — |
| G203 | `read_mail(52, 51)`; `read_bbs((8, 7))`; `log_in`; `change_server(FORT_OUPH)`; `gate(71)`; points 1–4, 5 with `defeat`, 6 | Fort Ouph constants |
| G204 | `read_mail(53)`; `log_in`; `change_server(MAC_ANU)`; `gate(15)` alone; `play_scene` | solo groups invite no one |
| G205 | `read_mail(54)`; `log_in`; `change_server(FORT_OUPH)`; `play_scene` | — |
| G206 | `read_mail(64)`; `log_in`; `change_server(CARMINA)`; `gate(13)`; `defeat` (6, 72); `change_server(FORT_OUPH)`; `gate(72)` alone; `leave_floor`; `take_stairs` into dungeon 1; point 1; `defeat` (portal 64) | second dungeon-built area (Vol. 2's `Descend` fix) |
| G207 | `read_mail(61)`; `log_in`; `invite(BLACKROSE)`; `gate(73)`; point 1; through the exit door; `defeat` (7, 3) | `goto_point` already accepts a door out of the dungeon |
| G208 | `read_news(20, 21, 22)`; `log_in`; `play_scene` | — |
| G209 | `read_mail(66)`; `log_in`; `goto_marker(7)`; `invite(BALMUNG)`; `gate(74)`; points 1, 2; `defeat` (6, 295) | Balmung's ID (6) |
| G210 | `log_in`; `invite(PIROS)`; `gate(86)`; point 1; `to_desktop`; `read_mail(72)` | the group completes on the desktop, after the town return |
| G211 | `log_in`; `change_server(FORT_OUPH)`; `change_server(CARMINA)`; `invite(BALMUNG, BLACKROSE)`; `gate(47)`; walk to the exit room (Vol. 2's point 2) and through its door; `defeat` (7, 13) | if the event point table has no point 2 in Vol. 3, a hook command to walk to the dungeon's exit door (the −255 room) |
| G212 | `read_mail(67)`; `read_bbs((19, 8))`; `log_in`; `change_server(CARMINA)`; `invite(BLACKROSE)`; `gate(13)`; `play_scene` | — |
| G213 | `log_in`; `change_server(FORT_OUPH)`; `invite(BLACKROSE)`; `gate(75)`; point 1; `defeat` until "no active objects" | — |
| G214 | `read_bbs((23, 1))`; `log_in`; `gate(76)`; point 1; `defeat` (portal 127) | — |
| G215 | `read_bbs((3, 6))`; `log_in`; `gate(77)`; point 1 | — |
| G216 | `read_mail(69)`; `log_in`; `change_server(CARMINA)`; `gate(13)`; `play_scene` | — |
| G217 | `read_bbs((22, 1), (22, 2), (22, 3))`; `log_in`; `change_server(CARMINA)`; `play_scene` | — |
| G218 | `read_mail(70)`; `log_in`; `change_server(CARMINA)`; `gate(13)`; `play_scene`; `invite(BLACKROSE)`; `change_server(FORT_OUPH)`; `gate(71)`; points 1, 5; `defeat` (7, 4); desktop; G219; stop at the prompt | — |

### Harness work before G201

1. **`ReadNews` command** in `testhook.cpp`, like `ReadMail`: desktop only, the news item must be
   delivered (state 1–2); sets state 3. The runner gets `read_news(*items)`.
2. **Vol. 3 saves and volume ends:** `story_save_path` names groups 200+ `vol3_gNNN.psu`;
   `NO_SCENARIO` covers 116–199 and 219; `VOLUME_ENDS` gains 218.
3. **Transition helper:** Vol. 2's `g100` becomes `answer_clear_prompt(volume)`, used by G100 and
   G200.
4. **Servers:** an area's event steps name the server it is entered from (`field [town=2, field=13]`
   is Truth's Core as entered at Carmina Gadelica's gate), so each runner changes server both for
   the town scenes and before gating: Mac Anu for G202 and G204; Carmina Gadelica for Truth's Core
   (G206, G212, G216, G218) and the Furnace (G211); Fort Ouph for the Σ areas.
5. **Unknowns to settle in the first run of each:** Fort Ouph's markers and gate; whether Tested
   Quicksilver Valkyrie is built like area 48 (dungeon 0 standing in for the field); the exit door
   in area 47 for G211; what forbidden operation 17 is in G213 (it does not block the path).

### Order of work

Harness work, then G200/G201 (transition and news), G202–G205 (servers, solo, Fort Ouph),
G206/G207 (dungeon 1 again, the first Vol. 3 boss), G208–G213, the short BBS groups G214–G217,
and G218 with the ending. Commit and push after each group, as before.
