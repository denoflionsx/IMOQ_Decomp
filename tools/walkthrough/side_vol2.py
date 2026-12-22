"""Volume 2 sidequests."""
import story_vol1
from side_vol1 import quest_chain
from story_vol1 import DUN_LOIREAG, TARGET_PC
from story_vol2 import TARGET_NPC
from story_vol3 import CARMINA_GADELICA, MAC_ANU, back_in_town, to_town

# Character IDs (party members and event PCs, type 2)
MARLO, SANJURO, NUKE, MOONSTONE, RACHEL, GARDENIA = 3, 4, 5, 7, 12, 13

# Chaos Gate word IDs (src/source/world_man.cpp eventAreaInfo)
GOBLIN_FIELDS = {  # Λ Detestable Vengeful ...: field only, the golden goblin runs in the field
    150: (130, 189, 151),  # Sunny Demon (53)
    151: (130, 189, 152),  # Messenger (54)
    152: (130, 189, 153),  # Scent (55)
    153: (130, 189, 154),  # New Truth (56)
    154: (130, 189, 155),  # Gate (57)
}
DEAD_LANDS = (173, 24, 191)  # Λ Lightless Distant Dead Lands (58)
SILENT_FOOTSTEP = (161, 23, 200)  # Λ Stalking Silent Footstep (59)
PAGAN_REMAINS = (7, 22, 201)  # Λ Collapsed Pagan Remains (60)
OBLIVIOUS_CABBAGE = (5, 17, 202)  # Λ Quiet Oblivious Cabbage (62)
SAND_TRAP = (162, 134, 203)  # Λ Bitter Hot-blooded Sand Trap (63)
HOPELESS_FOOTSTEP = (175, 25, 200)  # Λ Bottomless Hopeless Footstep (64)
RAW_ORE = (175, 176, 204)  # Λ Bottomless Guffawing Raw Ore (65)
MIRROR_WORLD = (162, 190, 205)  # Θ Bitter Fantasy Mirror World (66/67, protected)
GHOST_TOWN_EXIT = (2, 3)  # area 66's dungeon: B3 room 3 (D0471_room type 34) leads to area 67
WAVEMASTER = (125, 17, 299)  # Θ Rejecting Oblivious Wavemaster (120)
HOLY_GROUND = (1, 14, 27)  # Δ Hidden Forbidden Holy Ground (15); the church is its block 1

GOBLIN_THREAD = 14  # BBS thread of the golden goblin races: post N is GOB-(6 + N)
GOBLIN_CHALLENGE_STEP = 7  # the goblin's challenge (step 8, its defeat, completes the group)

# S157 records each trader's ID and the step for accepting the default Yes.
RACHEL_TRADES = ((101, 15), (98, 19), (100, 23), (99, 27))  # Dick, ANNE, Catherine, Bate
LOVE_ARCHERY_STEP = 31  # "This must be it. I'll take it to B1." (point 3, nothing active left)


def take_idol(s, done, desc):
    s.open_statue()
    s.play_scene(done, desc)


def town_arrival(s):
    """Enter Lambda areas from Carmina Gadelica."""
    s.log_in()
    s.player_ready()
    to_town(s, CARMINA_GADELICA)


def event_fight(s, group, point, step, desc):
    """Clear the event room to trigger the return to town."""
    s.goto_point(point)
    s.defeat(lambda: s.step_done(group, step) or s.done(group), desc, timeout=600, point=point)
    s.play_scene(lambda: s.done(group) and back_in_town(s), 'back to town', timeout=600)


def golden_goblin(s, group):
    """Race alone in GOB-6 through GOB-10. The next scene change finalizes the group."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((GOBLIN_THREAD, group - min(GOBLIN_FIELDS)))
    s.until('the race posted', lambda: s.step_done(group, 1))
    town_arrival(s)
    s.gate(GOBLIN_FIELDS[group])
    s.play_scene(lambda: s.step_done(group, GOBLIN_CHALLENGE_STEP) and s.hook['playerReady'] == 1, 'the challenge')
    s.defeat(lambda: s.done(group), 'the golden goblin', timeout=600)
    s.play_scene(lambda: False, 'the reward')


def s155(s):
    """NUKE-1 requires Kite alone at Lightless Distant Dead Lands. Point 2 counts toward Moonstone's three sightings."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((15, 0))
    s.until('the BBS step', lambda: s.step_done(155, 1))
    town_arrival(s)
    s.gate(DEAD_LANDS)
    s.enter_dungeon()
    for point in (1, 2):
        s.goto_point(point)
        s.play_scene(lambda: False, f'point {point}')
    s.leave_floor()
    event_fight(s, 155, 3, 11, "Nuke's battle show")


def s156(s):
    """MARLOWE-1 requires Kite alone at Stalking Silent Footstep. Help Marlo on B3 to get his address."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((18, 0))
    s.until('the BBS step', lambda: s.step_done(156, 1))
    town_arrival(s)
    s.gate(SILENT_FOOTSTEP)
    s.enter_dungeon()
    s.goto_point(1)
    s.play_scene(lambda: False, 'Marlo, Justice and Peace')
    s.leave_floor()
    event_fight(s, 156, 2, 12, 'Marlo')


def s157(s):
    """RACHEL-1 starts at Collapsed Pagan Remains. Meet Moonstone on B2 and trade the B3 statue's Love Archery."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((16, 0))
    s.until('the BBS step', lambda: s.step_done(157, 1))
    town_arrival(s)
    s.gate(PAGAN_REMAINS)
    s.enter_dungeon()
    s.goto_point(1)
    s.play_scene(lambda: s.step_done(157, 8) and s.hook['playerReady'] == 1, "Rachel's trading circle")
    s.goto_point(2)
    s.play_scene(lambda: False, 'Moonstone')
    s.leave_floor()
    s.goto_point(3)
    s.leave_floor()  # the step waits for nothing active on the floor
    s.goto_point(3)
    take_idol(s, lambda: s.step_done(157, LOVE_ARCHERY_STEP), 'the Love Archery')
    s.floor = 0  # "I'll take it to B1": the step moves the party to B1 room 1 (ccEvRoom)
    s.goto_point(1)
    s.play_scene(lambda: s.step_done(157, 9) and s.hook['playerReady'] == 1, 'Rachel sees the Love Archery')
    for code, step in RACHEL_TRADES:
        s.talk(code, TARGET_NPC)
        s.play_scene(lambda: s.step_done(157, step) and s.hook['playerReady'] == 1, f'trade with NPC {code}')
    # A pickup confirmation can also start Rachel's handoff as the last trade finishes.
    s.talk(RACHEL, TARGET_PC, finished=lambda: s.step_done(157, 12))
    s.until('Rachel returned the party to town', lambda: s.step_done(157, 12) and s.done(157) and back_in_town(s), 120)


def s159(s):
    """GALDE-3 requires Gardenia at Quiet Oblivious Cabbage. Point 1 has no room. Point 3 counts toward S162."""
    s.to_desktop()
    s.read_mail(119)
    s.until('mail 119 read', lambda: s.step_done(159, 1))
    town_arrival(s)
    s.invite(GARDENIA)
    s.gate(OBLIVIOUS_CABBAGE)
    s.enter_dungeon()
    for point in (2, 3):
        s.goto_point(point)
        s.play_scene(lambda: False, f'point {point}')
    s.leave_floor()
    event_fight(s, 159, 4, 11, 'the strong portal')


def s160(s):
    """SANJYURO-3 requires Sanjuro at Bitter Hot-blooded Sand Trap. Trade the Demonic Sword (key item 282) for item (0, 61)."""
    s.to_desktop()
    s.read_mail(120)
    s.until('mail 120 read', lambda: s.step_done(160, 1))
    town_arrival(s)
    s.invite(SANJURO)
    s.gate(SAND_TRAP)
    s.enter_dungeon()
    s.goto_point(1)
    s.leave_floor()
    s.goto_point(1)
    # The script takes the sword unconditionally, but the unclaimed statue item can block the scene.
    if not s.play_scene(lambda: s.done(160) and back_in_town(s), 'Sanjuro and the sword', timeout=600):
        take_idol(s, lambda: s.done(160) and back_in_town(s), 'the Demonic Sword')


def s161(s):
    """NATUME-3 withdraws Natsume's address. Rescue her on B3 of Bottomless Hopeless Footstep."""
    s.to_desktop()
    s.read_mail(121)
    s.until('mail 121 read', lambda: s.step_done(161, 1))
    s.top_page()
    s.read_bbs((17, 0))
    s.until('the BBS step', lambda: s.step_done(161, 2))
    town_arrival(s)
    s.gate(HOPELESS_FOOTSTEP)
    s.enter_dungeon()
    s.leave_floor()
    event_fight(s, 161, 1, 5, "Natsume's fight")


def s162(s):
    """GETUCHOUSEKI unlocks after sightings in S155, S157 and S159. Bring Moonstone to Bottomless Guffawing Raw Ore."""
    s.to_desktop()
    s.read_mail(122)
    s.until('mail 122 read', lambda: s.step_done(162, 1))
    town_arrival(s)
    s.invite(MOONSTONE)
    s.gate(RAW_ORE)
    s.play_scene(lambda: s.step_done(162, 5) and s.hook['playerReady'] == 1, 'Moonstone in the field')
    # Open even empty circles (entRoot 0) and circles in event rooms. Normal floor clearing skips them.
    s.enter_dungeon()
    while True:
        s.clear_enemies(desc=f'B{s.floor + 1} portals, empty ones too', timeout=story_vol1.PORTAL_CLEAR_SECONDS,
                        scene=True, event_rooms=True)
        s.player_ready()
        serial = s.hook['sceneSerial']
        if s.cmd('descend') != 1:
            break  # the bottom floor
        s.until('descend scene', lambda: s.hook['sceneSerial'] != serial and s.hook['playerReady'] == 1)
        s.floor += 1
    # The last circle can trigger the scene before Kite reaches point 1.
    if not s.play_scene(lambda: s.done(162), 'Moonstone satisfied'):
        s.goto_point(1)
        s.play_scene(lambda: s.done(162), 'Moonstone satisfied', timeout=600)


def s163(s):
    """SERVER2 requires an Outbreak save. Reach the ghost town through Bitter Fantasy Mirror World for item (9, 64)."""
    s.to_desktop()
    s.read_mail(123)
    s.until('mail 123 read', lambda: s.step_done(163, 1))
    s.log_in()
    s.player_ready()
    to_town(s, DUN_LOIREAG)
    s.gate(MIRROR_WORLD)
    s.enter_dungeon()
    while s.floor < GHOST_TOWN_EXIT[0]:
        s.leave_floor()
        s.take_stairs(False)
        s.floor += 1
    s.leave_floor()
    s.goto_room(GHOST_TOWN_EXIT[1])
    s.until('the ghost town', lambda: s.step_done(163, 2), 120)
    s.clear_enemies(lambda: s.done(163), 'the ghost town', timeout=story_vol1.PORTAL_CLEAR_SECONDS, scene=True)
    s.play_scene(lambda: s.done(163) and back_in_town(s), 'back to Dun Loireag', timeout=600)


def s164(s):
    """SIGN-01 leads to Mimiru on B3 of Rejecting Oblivious Wavemaster for item (2, 94)."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((58, 0), (58, 1), (58, 2))
    s.until('the BBS step', lambda: s.step_done(164, 1))
    s.log_in()
    s.player_ready()
    to_town(s, DUN_LOIREAG)
    s.gate(WAVEMASTER)
    s.enter_dungeon()
    s.play_scene(lambda: False, 'A-20')
    s.goto_point(1)
    # Empty the statue before clearing the rest of the floor.
    s.finish_at_point(1, lambda: s.done(164), 'Mimiru')


def left_behind_memory(s, group):
    """SIGN-02 through SIGN-05 play streams 127–130 in the church at Hidden Forbidden Holy Ground during Mutation."""
    s.to_desktop()
    s.log_in()
    s.player_ready()
    to_town(s, MAC_ANU)
    s.gate(HOLY_GROUND)
    s.enter_dungeon()  # the church door: the field's other block
    s.play_scene(lambda: s.done(group) and back_in_town(s), 'the memory', timeout=600)


# Wait for mails 35/36 at G108 and the server reopening at G205.
SIDEQUESTS = {
    **quest_chain(golden_goblin, {150: 103, 151: 103, 152: 108, 153: 108, 154: 205}),
    155: (103, s155),
    156: (108, s156),
    157: (103, s157),
    159: (103, s159),
    160: (108, s160),
    161: (108, s161),
    162: (103, s162),
    163: (205, s163),
    164: (110, s164),
    **quest_chain(left_behind_memory, {165: 102, 166: 108, 167: 110, 168: 114}),
}
