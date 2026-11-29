# Vol. 1 (Infection) minimal walkthrough: data for a runner

The critical path from a new game to the end of Volume 1, decoded from the event scripts. Every
step below names the game state a runner has to reach (area, party, menu action) and the flag that
proves it happened. Full per-step detail, including all dialogue, comes from:

```
python3 tools/evdecode.py --vol 1 --main            # readable
python3 tools/evdecode.py --vol 1 --main --json     # for a runner
python3 tools/evdecode.py --group 18                # one event
```

## How the story is driven

- **Event groups.** Vol. 1 main events are groups 0–49 (`eventTblM1` in `src/source/evtbl.cpp`),
  sub events 50–99. Each group is a script of steps; each step is one bit of
  `saveData->eventFlag[group]` (bits 0–61, later steps in the save extension). Bit 62 marks the
  group complete, bit 63 that it started. The main story is a strict chain: group N+1's header
  requires group N complete (G1 needs G0 … G31 needs G30).
- **Names are off by one.** Script tables are named one higher than their group (`eventTblM120`
  is group 19), message tables match the group (`evMsgM119` is group 19's dialogue). Group numbers
  are what the save and `ccEventWordValue` use.
- **When a step runs.** A step runs when its "context" holds (game status, town, field, dungeon,
  event point, phase) and its own conditions hold. Steps run in order; a step whose flag is set is
  skipped. Most story beats run on area arrival (phase 0) or once the player can act (phase 4).
- **Completion signal for a runner.** `eventFlag[g] & (1 << 62)` (`ccEventWordValue(g)` with
  `imoq::kEventCompleteBit`). The next group's first steps then run on the next qualifying arrival.

### Reference values

| Thing | Values |
|---|---|
| Game status (`game->GetStatus()`) | 2 desktop, 3 top page (The World portal: BBS, news), 5 in The World |
| Phase | 0 on area arrival, 2 area setup, 4 player can act |
| Towns | 0 Mac Anu (Δ), 1 Dun Loireag (Θ), 2 Carmina Gadelica (Λ), 3 Fort Ouph (Σ), 4 Lia Fail (Ω) |
| Fields | numbered by event area code (field 15 = Δ Hidden Forbidden Holy Ground) |
| Target types (`acted on target`) | 2 player character (code = character ID), 3 event NPC, 4 event object, 7 boss, 8–12 the five shop types, 13 Chaos Gate (code 16) |
| Operations | 9 action button, 10 chat, 11 personal menu, 12 options, 13 map, 14 Gate Out, 6/7 top page entries, 0–5 desktop icons |
| Character IDs | 0 Kite, 1 Mia, 2 Orca, 8 Piros, 10 Elk, 15 BlackRose, 16 Mistral |

### Areas on the route (Chaos Gate words and word IDs)

| Code | Server | Keywords | Word IDs (`TestCommand::Warp`) |
|---|---|---|---|
| 14 | Δ | Bursting Passed Over Aqua Field | 0, 13, 26 |
| 15 | Δ | Hidden Forbidden Holy Ground | 1, 14, 27 |
| 17 | Δ | Expansive Haunted Sea of Sand | 2, 15, 28 |
| 18 | Δ | Boundless Corrupted Fort Walls | 3, 16, 29 |
| 19 | Δ | Closed Oblivious Twin Hills (protected) | 4, 17, 30 |
| 20 | Θ | Quiet Eternal White Devil | 5, 18, 31 |
| 21 | Δ | Plenteous Smiling Hypha | 6, 19, 32 |
| 22 | Θ | Collapsed Momentary Spiral (protected) | 7, 20, 33 |
| 23 | Θ | Cursed Despaired Paradise (protected) | 8, 21, 34 |
| 24 | Δ | Buried Pagan Fiery Sands | 9, 22, 35 |
| 25 | Δ | Lonely Silent Great Seal (protected) | 10, 23, 36 |
| 26 | Θ | Great Distant Fertile Land | 11, 24, 37 |
| 27 | Θ | Chosen Hopeless Nothingness (protected) | 12, 25, 38 |
| 30 | Δ | Indiscreet Gluttonous Pilgrimage | 117, 133, 156 |
| 31 | Δ | Putrid Hot-blooded Scaffold | 118, 134, 157 |

The protected areas on the route are opened by the script itself (opcode `0x7c`) once the right
party enters the words; group 18 is the gate hacking tutorial.

## Critical path

Each entry: **G** group (`script`, messages) — where — what the player does — what the group
hands out. "Party: X" means X must be added to the party (from Member Addresses) before entering
the words; scripts check the party at the Chaos Gate and refuse otherwise.

1. **G1** (`eventTblM102` OPENING) — desktop, new game. Cutscenes, name entry. Read mails **4** and
   **5** in the mail app. Unlocks the first BBS posts.
2. **G2** (TEACH_T) — log in to Mac Anu (Δ). Orca appears; the scene moves to Aqua Field.
3. **G3** (TEACH-F) — Δ Bursting Passed Over Aqua Field (code 14). Talk to Orca (action button).
   Trying to Gate Out makes Orca send you to the dungeon. Defeat the tutorial portals.
4. **G4** (TEACH-D) — Aqua Field's dungeon. Walk the event points in order (1, 6, 4, 2, 5, 3):
   trap room at point 2 (clear the spawned portal), statue room at point 5, then point 3 ends the
   tutorial. Cutscenes 4–6 (Orca is Data Drained) play and the game returns to the desktop.
5. **G10** (ML0040) — desktop / top page. Read mail **6**; on the top page select the first entry
   (maintenance notice, operation 6) and read BBS post **thread 2 / post 0**. Then read mail **7**
   (desktop), and visit the top page once more to complete.
6. **G11** (MG0150) — Mac Anu. Use the **Chaos Gate** (target type 13, code 16): BlackRose calls
   out (talking to her first only gets "I'm busy"); answer **"Yes, by all means"** (choice 1 of
   message 4; "Yeah, I'll go" if asked again). Add BlackRose (ID 15) to the
   party and enter **Hidden Forbidden Holy Ground** (code 15). At the field's block 1 the book scene
   plays: **Kite gets the bracelet** (Data Drain, Gate Hacking) and returns to Mac Anu.
7. **G12** (ML0070) — read mails **8** and **9** (desktop) and BBS **thread 2 / post 1** (top page).
8. **G13** (MG0340) — Mac Anu. Walk to within 800 units of town marker 31 (the alley; cutscene 13).
9. **G14** (MB0030) — top page: read BBS **thread 3 / post 0** (unlocks Sea of Sand) and **thread 5
   / post 0** (unlocks Twin Hills). Go to **Expansive Haunted Sea of Sand** (code 17); in its
   dungeon reach event point 1 (administrator, talk to the event object), then point 2: the first
   Data Bug. Defeat/clear it (condition "no active objects").
10. **G15** (PIRO01) — Mac Anu: Piros appears and asks for help; agree. Go to **Indiscreet
    Gluttonous Pilgrimage** (code 30), dungeon event points 2 then 1. Reward: item (11, 4).
11. **G16** (ML0100) — desktop: read mails **10** and **11**. In Mac Anu, visit a shop (any of the
    five shop types); receive key item 60 (Book of Law).
12. **G17** (ML0110) — desktop: read mail **12** (unlocks Fort Walls). Mac Anu: enter **Boundless
    Corrupted Fort Walls** (code 18) **alone** (the party must be only Kite). Dungeon event points
    1 → 4: Mia; go near marker 1 (250 units) and Data Drain the bug she points to.
13. **G18** (MG0510, gate hacking tutorial) — Mac Anu: Mia and Elk give their addresses. **Party:
    Mia (1) and Elk (10).** Examine the Chaos Gate (type 13, code 16) for Mia's lesson, then enter
    **Closed Oblivious Twin Hills** (code 19): the script hacks the gate. Field, then dungeon event
    points 2 → 1.
14. **G19** (MG0610) — Mac Anu, area setup: cutscene 16, key item 14. Completes on arrival.
15. **G20** (ML0111) — top page: read BBS **thread 3 / post 1**, **thread 4 / post 2**, **thread 6 /
    post 0**. Desktop: read mails **13** and **14** (Θ server opens). Change server to **Θ Dun
    Loireag**: BlackRose waits. **Party: BlackRose (15).** Enter **Quiet Eternal White Devil**
    (code 20); dungeon event points 2 → 1 (empty: "Was that a hoax?"). Back to Dun Loireag.
16. **G21** (MG0520) — return to **Mac Anu**: Mia/Elk scene, then Elk asks for help. **Party: Kite
    and Elk only (10).** Enter **Plenteous Smiling Hypha** (code 21); dungeon event points 1 → 2;
    clear the spawned portal (code 235).
17. **G22** (PIRO02) — Mac Anu: Mia gives Piros the potion. **Party: Piros (8).** Enter **Putrid
    Hot-blooded Scaffold** (code 31). In the dungeon, at event point 5, collect the remedies (key
    items 54–57) and give them to Piros (talk to him) until event status 1 reaches 9. Reward:
    item (12, 24). Remedy chests: key item 54 in B1 room 9, 55 in B2 room 11, 56 in B3 room 7,
    57 in B4 room 11 (event points 1–4); Piros takes each as soon as Kite holds it, and the reward
    plays back at event point 5, B1 room 0 (the arrival room).
18. **G23** (ML0140) — top page: read BBS **thread 4 / posts 3, 4, 5** and **thread 7 / post 0**.
    Desktop: read mail **15** (unlocks Paradise). Dun Loireag: BlackRose. **Party: BlackRose**;
    enter **Cursed Despaired Paradise** (code 23): "I don't have enough virus cores" — that is the
    expected beat. Mail 16 arrives.
19. **G24** (ML0130) — desktop: read mail **16**. Dun Loireag: Mistral (gives key item 61, unlocks
    Collapsed Momentary Spiral). **Party: Mistral (16).** Enter **Collapsed Momentary Spiral**
    (code 22, protected: its words open the gate hack menu, filled with the cores already held); dungeon point 1, then point 2: clear the portal (code 224)
    and Data Drain its bug (Virus Core for Paradise).
20. **G25** (ML0150) — desktop: read mail **17**. Dun Loireag: BlackRose. **Party: BlackRose.**
    Enter **Cursed Despaired Paradise** (code 23, protected: hack it in the gate hack menu); dungeon
    event points 2 → 1:
    the Aura scene; key items 48 and 42.
21. **G26** (MB0115) — top page: read BBS **thread 6 / posts 1–4**, then mail **18**, then BBS
    **thread 8 / post 0**. Go to **Bursting Passed Over Aqua Field** (code 14): Bob (unlocks Fiery
    Sands, item (12, 15)).
22. **G27** (MG0612) — **Buried Pagan Fiery Sands** (code 24) dungeon, event points 2 → 1: Linda
    (unlocks Great Seal).
23. **G28** (MG0613) — **Lonely Silent Great Seal** (code 25, protected: hack it in the gate hack
    menu) dungeon, points
    2 → 1: the gouged room; key item 47.
24. **G29** (ML0170) — desktop: read mail **19** (unlocks Fertile Land). Dun Loireag: BlackRose.
    **Party: BlackRose.** **Great Distant Fertile Land** (code 26) dungeon, points 2 → 1: Meg.
25. **G30** (ML0180) — top page: read BBS **thread 6 / posts 5, 6** (and thread 8 posts 1–4);
    desktop: read mail **20**, then mails **21**/**22** (unlocks Nothingness). Dun Loireag:
    BlackRose. **Party: BlackRose.** **Chosen Hopeless Nothingness** (code 27, protected: hack it in the gate hack menu)
    dungeon, points 2 → 1: the bracelet shines; **boss 0 (Skeith)** spawns (cutscenes 14, 17).
    Defeat it ("target gone" type 7 code 0). The game returns to the desktop.
26. **G31** (ENDING) — desktop: cutscene 15, ending text, mails 23 and 84. Sets
    `saveData->clearFlag` (opcode `0x94`): Vol. 1 is cleared and the Clear Save / Vol. 2 transition
    follows.

## Runner notes

- **Primitives needed.** Boot a new game (test hook); read mail N on the desktop; select top page
  entries and read BBS posts (thread/post); log in/out; change server; add and remove party
  members via Member Addresses; enter Chaos Gate words *through the Chaos Gate menu*; talk to a
  character (action button on a target); walk to a marker; reach dungeon event points; clear
  spawned enemies; Data Drain; fight a boss; answer message choices.
- **Chaos Gate words must go through the menu.** Condition 12 checks `ccEvent::areaCodeSet`, which
  the Chaos Gate menu fills. `TestCommand::Warp` calls `worldman->SetGenerateCode` directly and
  will not satisfy it; a runner needs a command that sets the words as the menu does (or drives
  the menu).
- **Event points** come from the event dungeon's data at run time (`eventMng->evPoint`, floor and
  block per point), not from the scripts. A runner can read them from the game once the dungeon
  loads and walk the rooms in the order listed (the test hook's `GotoRoom` takes a room index).
- **Mail and BBS** conditions use "read" states: mail status 4, 5 or 6 (`GetMailStatus`), BBS state
  3 (`ccBbsState`). Mail is read on the desktop (status 2), BBS on the top page (status 3).
- **Completion check per group:** `eventFlag[g]` bit 62. Partial progress: the step bits.
- **Event points per dungeon** are the rooms with a nonzero `eventFlag` in the area's
  `EditDungeon` room table (`src/source/dungeon.cpp`, `{floor, index, x, y, type, …, eventFlag}`);
  item chests are its type-0 gimmicks, whose `flag` is an item edit code (`0x450036` = `E054`).
- **Debug build:** 9999 damage and no damage taken make every fight trivial; protect breaks wait
  for player control; virus cores arrive once group 18 starts (`debugmode.h`).

## Fixed on this route

- **Piros's remedies (G22).** Retail Quarantine replaces the preset items of every chest in field
  31 (Δ Putrid Hot-blooded Scaffold) with random ones, since its Vol. 4 has no Piros quest; on the
  Super-ROM that left Vol. 1 with no way to get the remedies. The override now applies from Vol. 2
  on (`ccMenuCtrl::ItemBoxMenu`).
