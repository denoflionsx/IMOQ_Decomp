"""Vol. 2 story scenarios for tools/pcsx2_test.py --test story (see docs/walkthrough_vol2.md).

Same conventions as tools/story_vol1.py, whose Story actions these use: one function per main
event group, every group starts and ends on the desktop, and the runner saves after each one
(vol2_gNNN.psu). Group 100 is the volume change: Vol. 1's ending asks to save the clear data, and
answering it converts the game to Vol. 2.
"""
import story_vol1
from story_vol1 import BLACKROSE, DUN_LOIREAG, SCENE_DESKTOP

CLEAR_PROMPT = 8  # desktop menu: "Data Flag for .hack//<volume>. Save?" (ccDtMenu::SaveSelMenu)
NO_DT_MENU = 0xFFFFFFFF  # dtMenuId reads unsigned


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


SCENARIOS = {100: g100, 101: g101, 102: g102}
# Between the volumes' main events (Vol. 1 sub events and the unused range), and the Vol. 2 ending
# (116), which G115's return to the desktop plays
NO_SCENARIO = tuple(range(31, 100)) + (116,)


def run(story, first, last):
    """Both volumes' scenarios, in group order (Vol. 1's G30 runs into G100's prompt)."""
    return story_vol1.run(story, first, last, {**story_vol1.SCENARIOS, **SCENARIOS},
                          set(story_vol1.NO_SCENARIO) | set(NO_SCENARIO))
