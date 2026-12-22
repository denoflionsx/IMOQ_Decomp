"""Volume 2 main events."""
from story_vol1 import BLACKROSE, DUN_LOIREAG, ELK, MIA, MISTRAL, PIROS, SCENE_DESKTOP, SCENE_WORLD, TARGET_ITEM_SHOP

CLEAR_PROMPT = 8  # desktop menu: "Data Flag for .hack//<volume>. Save?" (ccDtMenu::SaveSelMenu)
CARMINA_GADELICA = 2  # the Λ server's town
CARMINA_ITEM_SHOP = 11  # its item shop's target code (type 8)


def answer_clear_prompt(s, volume):
    """Decline the clear-data save. The runner checkpoints after conversion to the next volume."""
    s.until('the clear-data prompt', lambda: s.hook['dtMenuId'] == CLEAR_PROMPT, 900)
    while s.hook['dtMenuId'] == CLEAR_PROMPT:
        s.tap(s.hook['padCancel'])
        s.settle(10)
    s.until(f'Vol. {volume}', lambda: s.hook['volume'] == volume and s.done(100 * (volume - 1)), 600)
    s.until(f'the Vol. {volume} desktop', lambda: s.hook['scene'] == SCENE_DESKTOP and s.hook['desktopIdle'] == 1, 900)


def answer_final_prompt(s):
    """Dismiss the last clear-data prompt and stay in Quarantine."""
    s.until('the clear-data prompt', lambda: s.hook['dtMenuId'] == CLEAR_PROMPT, 900)
    while s.hook['dtMenuId'] == CLEAR_PROMPT:
        s.tap(s.hook['padCancel'])
        s.settle(10)
    s.desktop_idle()


def g100(s):
    """Enter Mutation. G101 starts with cutscenes 23 and 24 and mail 25."""
    answer_clear_prompt(s, 2)


def g101(s):
    """Return to Chosen Hopeless Nothingness with BlackRose. The bracelet changes from item 60 to 69."""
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
    """Enter Soaring Sky Bounded Abyss to trigger cutscene 27 and mail 33 in Dun Loireag."""
    s.to_desktop()
    s.read_mail(32)
    s.until('mail 32 read', lambda: s.step_done(102, 3))
    s.log_in()
    s.gate((39, 49, 297))
    s.play_scene(lambda: s.done(102), 'back to Dun Loireag')


def g103(s):
    """Open the Lambda server. The Carmina Gadelica shop gives key item 15 and marks Dolorous Evil-eyed Widow."""
    s.to_desktop()
    s.read_mail(33)
    s.until('mail 33 read', lambda: s.step_done(103, 1))
    s.log_in()
    s.change_server(CARMINA_GADELICA)
    s.play_scene(lambda: s.step_done(103, 4) and s.hook['playerReady'] == 1, 'Carmina Gadelica')
    s.talk(CARMINA_ITEM_SHOP, TARGET_ITEM_SHOP)
    s.play_scene(lambda: s.done(103), 'the item shop')


def g104(s):
    """Drain the Data Bug in Dolorous Evil-eyed Widow with Mia and Elk."""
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
    s.defeat(lambda: s.step_done(104, 12) or s.done(104), 'the Data Bug', point=1)
    s.play_scene(lambda: s.done(104), 'back to Carmina Gadelica')


def g105(s):
    """Any companion can join Sheraton's event at Nameless Seeker's Prairie. Clear the portal for mail 34."""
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
    s.defeat(lambda: s.step_done(105, 15) or s.done(105), 'the event portal', point=1)
    s.play_scene(lambda: s.done(105), 'back to Carmina Gadelica')


def g106(s):
    """Log in to Carmina Gadelica to mark Pulsating Worst Core and receive mail 35 and 36."""
    s.to_desktop()
    s.read_mail(34)
    s.until('mail 34 read', lambda: s.step_done(106, 3))
    s.log_in()
    s.play_scene(lambda: s.done(106), 'Carmina Gadelica')


def g107(s):
    """Defeat the boss at Resurrecting Confused Judgment. After Lios shuts down the server, only Back works."""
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
    """Bring Mistral to Merciless Grieving Furnace for Helba's scene and item (12, 21)."""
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


def dungeon_points(s, points, group, desc):
    """Visit the event points in order. The final scene returns the party to town."""
    s.enter_dungeon()
    for point in points[:-1]:
        s.goto_point(point)
        s.play_scene(lambda: False, f'point {point}')
    s.leave_floor()
    s.goto_point(points[-1])
    s.finish_at_point(points[-1], lambda: s.done(group), desc)


def g109(s):
    """Meet Mia at Shapeless Haunted Holy Ground with Piros to trigger mail 39."""
    s.to_desktop()
    s.read_mail(118)
    s.until('mail 118 read', lambda: s.step_done(109, 1))
    s.log_in()
    s.player_ready()
    s.invite(PIROS)
    s.gate((174, 15, 27))
    dungeon_points(s, (2, 1), 109, 'Mia')


def g110(s):
    """Trigger BlackRose's arrival scene in Carmina Gadelica."""
    s.to_desktop()
    s.read_mail(39)
    s.until('mail 39 read', lambda: s.step_done(110, 1))
    s.top_page()
    s.read_bbs((13, 2))
    s.until('the BBS step', lambda: s.step_done(110, 3))
    s.log_in()
    s.play_scene(lambda: s.done(110), 'BlackRose')


def g111(s):
    """Meet Balmung at Dying Madness Haunted Land for key item 43 and mail 40 and 42."""
    s.to_desktop()
    s.read_mail(41)
    s.until('mail 41 read', lambda: s.step_done(111, 1))
    s.log_in()
    s.play_scene(lambda: s.step_done(111, 3) and s.hook['playerReady'] == 1, 'Carmina Gadelica')
    s.invite(BLACKROSE)
    s.gate((44, 54, 63))
    # Dungeon 0 replaces the field. Events start downstairs in dungeon 1.
    s.leave_floor()
    s.take_stairs(up=False)
    s.floor = 0
    s.goto_point(2)
    s.play_scene(lambda: False, 'point 2')
    s.leave_floor()
    s.goto_point(1)
    s.play_scene(lambda: s.done(111), 'Balmung', timeout=600)


def g112(s):
    """Find Wiseman with BlackRose at Dazzling Sage's Arctic."""
    s.to_desktop()
    s.read_mail(40)
    s.until('mail 40 read', lambda: s.step_done(112, 1))
    s.log_in()
    s.play_scene(lambda: s.step_done(112, 3) and s.hook['playerReady'] == 1, 'Carmina Gadelica')
    s.invite(BLACKROSE)
    s.gate((45, 55, 64))
    dungeon_points(s, (2, 1), 112, 'Wiseman')


def g113(s):
    """Take key item 62 from Blooming Promised Walkway to Wiseman at Dazzling Sage's Arctic for item (2, 81)."""
    s.to_desktop()
    s.read_mail(43)
    s.until('mail 43 read', lambda: s.step_done(113, 1))
    s.log_in()
    s.play_scene(lambda: s.step_done(113, 3) and s.hook['playerReady'] == 1, 'Carmina Gadelica')
    s.invite(BLACKROSE)
    s.gate((46, 56, 65))
    s.enter_dungeon()
    s.goto_point(2)
    s.play_scene(lambda: False, 'point 2')
    s.leave_floor()
    s.goto_point(1)
    s.defeat(lambda: s.step_done(113, 11), 'the event portal', point=1)
    s.play_scene(lambda: s.step_done(113, 13) and s.hook['scene'] == SCENE_WORLD and s.hook['playerReady'] == 1,
                 'Balmung in Carmina Gadelica', timeout=600)
    s.invite(BLACKROSE)
    s.gate((45, 55, 64))
    dungeon_points(s, (2, 1), 113, 'Wiseman')


def g114(s):
    """Visit Scattering Fossil's Milestone with BlackRose to unlock Pulsating Worst Core."""
    s.to_desktop()
    s.read_mail(44)
    s.until('mail 44 read', lambda: s.step_done(114, 1))
    s.top_page()
    s.read_bbs((3, 5))
    s.until('the BBS step', lambda: s.step_done(114, 2))
    s.log_in()
    s.play_scene(lambda: s.step_done(114, 4) and s.hook['playerReady'] == 1, 'BlackRose')
    s.invite(BLACKROSE)
    s.gate((47, 57, 66))
    dungeon_points(s, (2, 1), 114, 'back to Carmina Gadelica')


# Event NPCs in Pulsating Truth's Core.
TRUTHS_CORE_NPCS = (105, 140, 107, 103, 106, 104)
TARGET_NPC = 3


def g115(s):
    """Pulsating Worst Core leads to field 13. Speak to all six NPCs to reach the boss in field 3."""
    s.to_desktop()
    s.log_in()
    s.play_scene(lambda: s.step_done(115, 2) and s.hook['playerReady'] == 1, 'Balmung')
    s.invite(BLACKROSE)
    s.gate((48, 58, 67))
    s.enter_dungeon()
    for point in (1, 3):
        s.goto_point(point)
        s.play_scene(lambda: False, f'point {point}')
    s.leave_floor()
    s.goto_point(2)
    s.play_scene(lambda: s.step_done(115, 14) and s.hook['playerReady'] == 1, "Pulsating Truth's Core", timeout=600)
    for code in TRUTHS_CORE_NPCS:
        # Each NPC sets a separate flag.
        s.talk(code, TARGET_NPC)
        s.play_scene(lambda: False, f'NPC {code}')
    s.play_scene(lambda: s.step_done(115, 21), 'all six talked to', timeout=600)
    s.defeat(lambda: s.step_done(115, 24), 'the boss', timeout=900)
    s.until('back at the desktop', lambda: s.done(115), 900)
    # G116 plays cutscenes 45, 34 and 35 on the desktop.
    s.until('the ending', lambda: s.done(116), 900)


SCENARIOS = {100: g100, 101: g101, 102: g102, 103: g103, 104: g104, 105: g105, 106: g106, 107: g107, 108: g108,
             109: g109, 110: g110, 111: g111, 112: g112, 113: g113, 114: g114, 115: g115}
