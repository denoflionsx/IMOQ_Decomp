"""Vol. 2 story scenarios for tools/pcsx2_test.py --test story (see docs/walkthrough_vol2.md).

Same conventions as tools/story_vol1.py, whose Story actions these use: one function per main
event group, every group starts and ends on the desktop, and the runner saves after each one
(vol2_gNNN.psu). Group 100 is the volume change: Vol. 1's ending asks to save the clear data, and
answering it converts the game to Vol. 2.
"""
import story_vol1
from story_vol1 import BLACKROSE, DUN_LOIREAG, ELK, MIA, MISTRAL, SCENE_DESKTOP, SCENE_WORLD, TARGET_ITEM_SHOP

CLEAR_PROMPT = 8  # desktop menu: "Data Flag for .hack//<volume>. Save?" (ccDtMenu::SaveSelMenu)
CARMINA_GADELICA = 2  # the Λ server's town
CARMINA_ITEM_SHOP = 11  # its item shop's target code (type 8)


def g100(s):
    """Vol. 1's ending stops on the clear-data save prompt. Answer No (the runner keeps its own
    save after this group instead): the game moves to Vol. 2, converts the save (group 100) and
    plays the Vol. 2 opening, ending on the desktop. G101's first step (cutscenes 23/24, mail 25)
    runs at once."""
    s.until('the clear-data prompt', lambda: s.hook['dtMenuId'] == CLEAR_PROMPT, 900)
    while s.hook['dtMenuId'] == CLEAR_PROMPT:
        s.tap(s.hook['padCancel'])
        s.settle(10)
    s.until('Vol. 2', lambda: s.hook['volume'] == 2 and s.done(100), 600)
    s.until('the Vol. 2 desktop', lambda: s.hook['scene'] == SCENE_DESKTOP and s.hook['desktopIdle'] == 1, 900)


def g101(s):
    """Desktop: mail 25. Dun Loireag: BlackRose waits and the event unlocks Chosen Hopeless
    Nothingness. With her in the party, its dungeon's points 2 to 7; point 7 sends the party back
    to Dun Loireag, where the bracelet changes (key item 60 to 69) and mails 31/32 arrive."""
    s.to_desktop()
    s.read_mail(25)
    s.log_in()
    s.player_ready()
    s.cmd('change_server', DUN_LOIREAG)  # refused when already on Dun Loireag's server
    s.tutorial_menus(lambda: s.step_done(101, 13) and s.hook['playerReady'] == 1, 'BlackRose', confirm_when_locked=True)
    s.invite(BLACKROSE)
    s.gate((12, 25, 38))
    s.enter_dungeon()
    for point in (2, 3, 4, 5, 6):
        s.goto_point(point)
        s.play_scene(lambda: False, f'point {point}')
    s.leave_floor()  # point 7's scene ends the dungeon
    s.goto_point(7)
    s.play_scene(lambda: s.done(101), 'back to Dun Loireag', timeout=600)


def g102(s):
    """Desktop: mail 32 gives Soaring Sky Bounded Abyss. Arriving in the field sends Kite back to
    Dun Loireag, where cutscene 27 plays and mail 33 arrives."""
    s.to_desktop()
    s.read_mail(32)
    s.until('mail 32 read', lambda: s.step_done(102, 3))
    s.log_in()
    s.gate((39, 49, 297))
    s.play_scene(lambda: s.done(102), 'back to Dun Loireag')


def g103(s):
    """Desktop: mail 33 opens the Λ server. Carmina Gadelica: the arrival scene, then the item
    shop (target 8, code 11) gives key item 15 and the gate mark on Dolorous Evil-eyed Widow."""
    s.to_desktop()
    s.read_mail(33)
    s.until('mail 33 read', lambda: s.step_done(103, 1))
    s.log_in()
    s.change_server(CARMINA_GADELICA)
    s.play_scene(lambda: s.step_done(103, 4) and s.hook['playerReady'] == 1, 'Carmina Gadelica')
    s.talk(CARMINA_ITEM_SHOP, TARGET_ITEM_SHOP)
    s.play_scene(lambda: s.done(103), 'the item shop')


def g104(s):
    """Top page: BBS 3/2. Carmina Gadelica: Mia and Elk wait; with both in the party, Dolorous
    Evil-eyed Widow (protected: the gate hack menu). Dungeon points 2, then 1, where a magic portal
    brings a Data Bug; once it is drained the party returns to Carmina Gadelica."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((3, 2))
    s.until('the BBS step', lambda: s.step_done(104, 1))
    s.log_in()
    s.play_scene(lambda: s.step_done(104, 3) and s.hook['playerReady'] == 1, 'Mia and Elk')
    s.invite(MIA, ELK)
    s.gate((40, 50, 59))
    s.enter_dungeon()
    s.goto_point(2)
    s.play_scene(lambda: False, 'point 2')
    s.leave_floor()
    s.goto_point(1)
    s.play_scene(lambda: s.step_done(104, 11), 'point 1')
    # The point's portal brings a Data Bug: only a Data Drain beats it
    s.defeat(lambda: s.step_done(104, 12) or s.done(104), 'the Data Bug', point=1)
    s.play_scene(lambda: s.done(104), 'back to Carmina Gadelica')


def g105(s):
    """Top page: BBS 5/3. With a party member (any of them has lines; BlackRose here), Nameless
    Seeker's Prairie (protected). Dungeon points 2, then 1: Sheraton and a magic portal; once
    nothing is left, back to Carmina Gadelica and mail 34."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((5, 3))
    s.until('the BBS step', lambda: s.step_done(105, 1))
    s.log_in()
    s.player_ready()
    s.invite(BLACKROSE)
    s.gate((41, 51, 60))
    s.enter_dungeon()
    s.goto_point(2)
    s.play_scene(lambda: False, 'point 2')
    s.leave_floor()
    s.goto_point(1)
    s.play_scene(lambda: s.step_done(105, 4), 'Sheraton')
    # Drains what a drain beats, attacks the rest, and opens the point's portal
    s.defeat(lambda: s.step_done(105, 15) or s.done(105), 'the event portal', point=1)
    s.play_scene(lambda: s.done(105), 'back to Carmina Gadelica')


def g106(s):
    """Desktop: mail 34. Logging in to Carmina Gadelica plays a short scene; mails 35/36 and the
    gate mark on Pulsating Worst Core follow."""
    s.to_desktop()
    s.read_mail(34)
    s.until('mail 34 read', lambda: s.step_done(106, 3))
    s.log_in()
    s.play_scene(lambda: s.done(106), 'Carmina Gadelica')


def g107(s):
    """Desktop: mails 35 and 36. Carmina Gadelica: BlackRose waits (key item 12). With her,
    Resurrecting Confused Judgment (protected). Dungeon points 4, 1, 2 (cutscenes 28, 29), then 3:
    a boss; once it is gone, cutscenes 36/38 and back to Carmina Gadelica, where Lios has shut the
    server down. Gate Out: on the top page only "back" works, which completes the group."""
    s.to_desktop()
    s.read_mail(35, 36)
    s.until('mail 35 read', lambda: s.step_done(107, 4))
    s.log_in()
    s.play_scene(lambda: s.step_done(107, 7) and s.hook['playerReady'] == 1, 'BlackRose')
    s.invite(BLACKROSE)
    s.gate((42, 52, 61))
    s.enter_dungeon()
    for point in (4, 1, 2):
        s.goto_point(point)
        s.play_scene(lambda: False, f'point {point}')
    s.leave_floor()  # point 3's boss scene ends the dungeon
    s.goto_point(3)
    s.defeat(lambda: s.step_done(107, 20), 'the boss', timeout=600, point=3)
    s.play_scene(lambda: s.step_done(107, 24) and s.hook['scene'] == SCENE_WORLD and s.hook['playerReady'] == 1,
                 'back to Carmina Gadelica', timeout=600)
    s.gate_out()
    s.until('the top page scene', lambda: s.step_done(107, 26))
    s.top_page_back()


def g108(s):
    """Desktop: mail 38. Carmina Gadelica: Mistral asks to come along (six event NPCs there only
    talk). With her, Merciless Grieving Furnace. Dungeon points 4, 1, then 2: a boss; once it is
    gone, cutscene 30, Helba (cutscene 49) and back to Carmina Gadelica with item (12, 21)."""
    s.to_desktop()
    s.read_mail(38)
    s.until('mail 38 read', lambda: s.step_done(108, 1))
    s.log_in()
    s.play_scene(lambda: s.step_done(108, 7) and s.hook['playerReady'] == 1, 'Mistral')
    s.invite(MISTRAL)
    s.gate((43, 53, 62))
    s.enter_dungeon()
    for point in (4, 1):
        s.goto_point(point)
        s.play_scene(lambda: False, f'point {point}')
    s.leave_floor()  # point 2's boss scene ends the dungeon
    s.goto_point(2)
    s.defeat(lambda: s.step_done(108, 23), 'the boss', timeout=600, point=2)
    s.play_scene(lambda: s.done(108), 'Helba, then Carmina Gadelica', timeout=600)


SCENARIOS = {100: g100, 101: g101, 102: g102, 103: g103, 104: g104, 105: g105, 106: g106, 107: g107, 108: g108}
# Between the volumes' main events (Vol. 1 sub events and the unused range), and the Vol. 2 ending
# (116), which G115's return to the desktop plays
NO_SCENARIO = tuple(range(31, 100)) + (116,)


def run(story, first, last):
    """Both volumes' scenarios, in group order (Vol. 1's G30 runs into G100's prompt)."""
    return story_vol1.run(story, first, last, {**story_vol1.SCENARIOS, **SCENARIOS},
                          set(story_vol1.NO_SCENARIO) | set(NO_SCENARIO))
