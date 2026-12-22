"""Volume 1 sidequests."""
from functools import partial

from story_vol1 import DUN_LOIREAG, MAC_ANU, StoryError
from story_vol2 import dungeon_points
from story_vol3 import back_in_town, to_town

# Party member IDs.
SANJURO, NATSUME, GARDENIA = 4, 11, 13

# Chaos Gate word IDs (src/source/world_man.cpp eventAreaInfo)
SOMEONES_GIANT = (119, 137, 149)  # 16, protected (Virus Core T)
TOUCHSTONE = (116, 132, 150)  # 29
FAR_THUNDER = (119, 135, 158)  # 32
TRI_PANSY = (120, 136, 159)  # 33, Θ, built as a dungeon: its events are in dungeon 1
TREASURE_GEM = (121, 137, 160)  # 34, Θ
MELODY = (122, 296, 146)  # 35

# GOB1-1 through GOB1-5 each unlock a Delta field via BBS thread 9.
GOBLIN_THREAD = 9
FIRST_GOBLIN = 50
GOBLIN_FIELDS = {
    50: (130, 145, 151),  # 28 Detestable Golden Sunny Demon
    51: (130, 145, 152),  # 39 Detestable Golden Messenger
    52: (130, 145, 153),  # 40 Detestable Golden Scent
    53: (130, 145, 154),  # 41 Detestable Golden New Truth
    54: (130, 145, 155),  # 42 Detestable Golden Gate
}
GOBLIN_UNLOCK_STEP = 1  # the BBS post read: the field's words
GOBLIN_CHALLENGE_STEP = 7  # the goblin's challenge on arrival
GOBLIN_TIMEOUT = 600  # the goblin runs from Kite across the whole field


def require(s, *groups):
    """Report missing prerequisites before waiting for a locked event."""
    missing = [g for g in groups if not s.done(g)]
    if missing:
        raise StoryError(f'needs sub events {missing} complete first')


def arrive(s, town):
    """Finish any login scene before switching to the event's server."""
    s.log_in()
    s.play_scene(lambda: False, 'arrival')
    to_town(s, town)
    s.play_scene(lambda: False, f'town {town}')


def bbs_unlock(s, group, thread, post, step=1):
    """Read the new post to unlock the area, then return to the desktop."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((thread, post))
    s.until(f'S{group}: the BBS step', lambda: s.step_done(group, step))
    s.log_out()


def quest_chain(play, unlocks):
    return {group: (after, partial(play, group=group)) for group, after in unlocks.items()}


def goblin(s, group):
    """Enter each Gob Kings field alone. Party members block the gate."""
    if group != FIRST_GOBLIN:
        require(s, group - 1)
    bbs_unlock(s, group, GOBLIN_THREAD, group - FIRST_GOBLIN, GOBLIN_UNLOCK_STEP)
    arrive(s, MAC_ANU)  # a party disbands on logging out: Kite is alone, as the event needs
    s.gate(GOBLIN_FIELDS[group])
    s.play_scene(lambda: s.step_done(group, GOBLIN_CHALLENGE_STEP) and s.hook['playerReady'] == 1,
                 "the goblin's challenge")
    s.defeat(lambda: s.done(group), 'the golden goblin', timeout=GOBLIN_TIMEOUT)


def s55(s):
    """LV UP ends on arrival at Discovered Primitive Touchstone."""
    bbs_unlock(s, 55, 10, 1)
    arrive(s, MAC_ANU)
    s.gate(TOUCHSTONE)
    s.until('Touchstone reached', lambda: s.done(55))


def s58(s):
    """SANJURO trades his address and item (12, 1) for the Kotetsu Sword at Hideous Destroyer's Far Thunder."""
    bbs_unlock(s, 58, 11, 4)
    arrive(s, MAC_ANU)
    s.gate(FAR_THUNDER)
    s.enter_dungeon()
    s.goto_point(1)
    s.play_scene(lambda: False, 'Sanjuro')
    s.goto_point(2)
    # Collecting the statue's sword on B3 returns Kite to Sanjuro on B1. Give is the default choice.
    s.open_statue()
    s.play_scene(lambda: s.done(58), 'the Kotetsu Sword for Sanjuro', timeout=600)
    if not s.done(58):
        s.floor = 0 if s.step_done(58, 5) else s.floor  # the room change put the party on B1
        s.goto_point(1)
        s.play_scene(lambda: s.done(58), 'the Kotetsu Sword for Sanjuro', timeout=300)
    s.until('back in Mac Anu', lambda: back_in_town(s), 300)


def s59(s):
    """GALDE01 starts downstairs in Soft Solitary Tri Pansy. Deliver Heril's letter (key item 58) to Gardenia."""
    bbs_unlock(s, 59, 12, 10)
    arrive(s, DUN_LOIREAG)
    s.gate(TRI_PANSY)
    s.leave_floor()
    s.take_stairs(up=False)
    s.floor = 0
    s.play_scene(lambda: s.step_done(59, 3) and s.hook['playerReady'] == 1, 'the love letter')
    for point in (2, 3, 4):
        s.goto_point(point)
        s.play_scene(lambda: False, f'Gardenia at point {point}')
    s.goto_point(5)
    s.defeat(lambda: s.step_done(59, 16) or s.done(59), 'the scene enemy', point=5)
    s.play_scene(lambda: s.done(59), 'Gardenia takes the letter', timeout=600)
    s.until('back in Dun Loireag', lambda: back_in_town(s), 300)


def s60(s):
    """GALDE02 requires Gardenia at Beautiful Someone's Treasure Gem."""
    require(s, 59)
    s.to_desktop()
    s.read_mail(83)
    s.until('mail 83 read', lambda: s.step_done(60, 1))
    arrive(s, DUN_LOIREAG)
    s.invite(GARDENIA)
    s.gate(TREASURE_GEM)
    s.play_scene(lambda: s.step_done(60, 6) and s.hook['playerReady'] == 1, 'Gardenia in the field')
    dungeon_points(s, (1, 2), 60, 'back to Dun Loireag')


def s61(s):
    """NATSUME gives her address for the Spiral Edge from the B3 statue at Raging Passionate Melody."""
    bbs_unlock(s, 61, 11, 1)
    arrive(s, MAC_ANU)
    s.gate(MELODY)
    s.enter_dungeon()
    s.goto_point(1)
    s.goto_marker(0)  # optional lines (step 3)
    s.play_scene(lambda: False, 'Natsume')
    s.goto_point(2)
    s.play_scene(lambda: False, 'the statue room')
    s.open_statue()
    # The Give prompt can appear in the statue room or back at point 1.
    s.play_scene(lambda: s.done(61), 'the Spiral Edge for Natsume', timeout=300)
    if not s.done(61):
        s.goto_point(1)
        s.play_scene(lambda: s.done(61), 'the Spiral Edge for Natsume', timeout=300)
    s.until('back in Mac Anu', lambda: back_in_town(s), 300)


def s62(s):
    """SERVER1 runs after conversion to Mutation. Mail 84 gives Virus Core T for Hideous Someone's Giant."""
    s.to_desktop()
    s.read_mail(84)
    s.until('mail 84 read', lambda: s.step_done(62, 1))
    arrive(s, MAC_ANU)
    s.gate(SOMEONES_GIANT)  # opens the gate hack menu, filled with Virus Core T
    s.enter_dungeon()
    s.goto_point(1)
    s.defeat(lambda: s.step_done(62, 4) or s.done(62), "the airship's monster", point=1)
    s.until('back in Mac Anu', lambda: s.done(62) and back_in_town(s), 300)


# Quest -> (play after main event, scenario). Mail 32 locks the desktop until G102.
SIDEQUESTS = {
    **quest_chain(goblin, {50: 11, 51: 17, 52: 21, 53: 24, 54: 102}),
    55: (12, s55),
    58: (21, s58),
    59: (21, s59),
    60: (24, s60),
    61: (17, s61),
    62: (102, s62),
}
