"""Volume 3 main events."""
from story_vol1 import BLACKROSE, PIROS, SCENE_WORLD
from story_vol2 import answer_clear_prompt, dungeon_points

MAC_ANU, CARMINA_GADELICA, FORT_OUPH = 0, 2, 3  # towns (servers)
BALMUNG = 6


def to_town(s, town):
    """Area events require entry from the area's own server. The gate refuses the current server."""
    s.player_ready()
    serial = s.hook['sceneSerial']
    if s.cmd('change_server', town) == 1:
        s.until(f'server {town}', lambda: s.hook['sceneSerial'] != serial and s.hook['scene'] == SCENE_WORLD)


def g200(s):
    """Enter Outbreak. G201 starts with cutscenes 52 and 53 and mail 48 and 323."""
    answer_clear_prompt(s, 3)


def g201(s):
    """News 19 unlocks The World. Login triggers cutscene 54 and mail 50."""
    s.to_desktop()
    s.read_news(19)
    s.until('news 19 read', lambda: s.step_done(201, 2))
    s.log_in()
    s.play_scene(lambda: s.done(201), 'cutscene 54')


def g202(s):
    """Meet Mistral in Mac Anu to reach Carmina Gadelica and trigger cutscene 55."""
    s.to_desktop()
    s.read_mail(50)
    s.until('mail 50 read', lambda: s.step_done(202, 2))
    s.log_in()
    to_town(s, MAC_ANU)
    s.play_scene(lambda: s.done(202), 'Mistral', timeout=600)


def g203(s):
    """BBS 8/7 opens Fort Ouph and Chatting Snaring Twins. Help Balmung to obtain key item 44."""
    s.to_desktop()
    s.read_mail(52, 51)
    s.until('mails 51 and 52 read', lambda: s.step_done(203, 1) and s.step_done(203, 2))
    s.top_page()
    s.read_bbs((8, 7))
    s.until('the BBS step', lambda: s.step_done(203, 3))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.play_scene(lambda: s.step_done(203, 4) and s.hook['playerReady'] == 1, 'Fort Ouph')
    s.gate((68, 75, 82))
    s.enter_dungeon()
    for point in (1, 2, 3, 4):
        s.goto_point(point)
        s.play_scene(lambda: False, f'point {point}')
    s.goto_point(5)
    s.play_scene(lambda: s.step_done(203, 13), 'Balmung')
    s.defeat(lambda: s.step_done(203, 14) or s.done(203), 'the scene enemy', point=5)
    # Balmung can advance directly to the final scene at point 6.
    s.play_scene(lambda: s.done(203), 'after the fight')
    if not s.done(203):
        s.leave_floor()  # point 6's scene ends the dungeon
        s.goto_point(6)
    s.play_scene(lambda: s.done(203), 'back to Fort Ouph', timeout=600)


def g204(s):
    """Enter the cathedral at Hidden Forbidden Holy Ground alone for cutscene 58 and mail 54."""
    s.to_desktop()
    s.read_mail(53)
    s.until('mail 53 read', lambda: s.step_done(204, 1))
    s.log_in()
    to_town(s, MAC_ANU)
    s.play_scene(lambda: s.step_done(204, 3) and s.hook['playerReady'] == 1, 'Mac Anu')
    s.gate((1, 14, 27))  # alone: the event blocks the words while anyone is along
    s.play_scene(lambda: s.step_done(204, 8) and s.hook['playerReady'] == 1, 'Hidden Forbidden Holy Ground')
    s.enter_dungeon()  # the field's door leads into the cathedral (block 1), where cutscene 58 plays
    s.play_scene(lambda: s.done(204), 'the cathedral', timeout=600)


def g205(s):
    """Wiseman gives key item 14 and sends mail 64. Replying to mail 54 is optional."""
    s.to_desktop()
    s.read_mail(54)
    s.until('mail 54 read', lambda: s.step_done(205, 2))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.play_scene(lambda: s.done(205), 'Wiseman')


def back_in_town(s):
    return s.hook['scene'] == SCENE_WORLD and s.hook['playerReady'] == 1


def g206(s):
    """Clear Pulsating Truth's Core, then meet Helba alone in dungeon 1 of Tested Quicksilver Valkyrie."""
    s.to_desktop()
    s.read_mail(64)
    s.until('mail 64 read', lambda: s.step_done(206, 1))
    s.log_in()
    to_town(s, CARMINA_GADELICA)  # the events check the area as entered from its own server
    s.gate((48, 298, 67))
    s.play_scene(lambda: s.step_done(206, 3), "Truth's Core")
    s.defeat(lambda: s.step_done(206, 4), 'the scene enemy')
    s.play_scene(lambda: back_in_town(s), 'back to Carmina Gadelica', timeout=600)
    to_town(s, FORT_OUPH)
    s.play_scene(lambda: s.step_done(206, 6) and s.hook['playerReady'] == 1, 'Fort Ouph')
    s.gate((69, 76, 83))  # alone: the event blocks the words while anyone is along
    s.leave_floor()
    s.take_stairs(up=False)
    s.floor = 0
    s.goto_point(1)
    s.defeat(lambda: s.step_done(206, 11) or s.done(206), 'the event portal', point=1)
    s.play_scene(lambda: s.done(206), 'back to Fort Ouph', timeout=600)


def g207(s):
    """Take BlackRose to Turbulent Distrusting Ice Wall. Point 1 leads to the boss in field 4."""
    s.to_desktop()
    s.read_mail(61)
    s.until('mail 61 read', lambda: s.step_done(207, 1))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.play_scene(lambda: s.step_done(207, 3) and s.hook['playerReady'] == 1, 'Fort Ouph')
    s.invite(BLACKROSE)
    s.gate((70, 77, 84))
    s.enter_dungeon()
    s.leave_floor()  # point 1's boss scene ends the dungeon
    s.goto_point(1)
    s.defeat(lambda: s.step_done(207, 11), 'the boss', timeout=600, point=1)
    s.play_scene(lambda: s.done(207), 'back to Fort Ouph', timeout=600)


def g208(s):
    """News 20 through 22 unlock The World. Login triggers cutscene 61 and mail 66."""
    s.to_desktop()
    s.read_news(20, 21, 22)
    s.until('the news read', lambda: s.step_done(208, 3))
    s.log_in()
    s.play_scene(lambda: s.done(208), 'cutscene 61')


def g209(s):
    """Approach Balmung at marker 7 for key item 15 and access to Rising Implacable Sipping Bug."""
    s.to_desktop()
    s.read_mail(66)
    s.until('mail 66 read', lambda: s.step_done(209, 1))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.play_scene(lambda: s.step_done(209, 4) and s.hook['playerReady'] == 1, 'Fort Ouph')
    s.goto_marker(7)
    s.play_scene(lambda: s.step_done(209, 5) and s.hook['playerReady'] == 1, 'Balmung')
    s.invite(BALMUNG)
    s.gate((71, 78, 85))
    s.enter_dungeon()
    s.goto_point(1)
    s.play_scene(lambda: False, 'point 1')
    s.leave_floor()  # point 2's scene ends the dungeon
    s.goto_point(2)
    s.defeat(lambda: s.step_done(209, 16), 'the scene enemy', point=2)
    s.play_scene(lambda: s.done(209), 'back to Fort Ouph', timeout=600)


def g210(s):
    """Visit Dying Windmill's Neigh with Piros and read mail 72 to finish."""
    s.to_desktop()
    s.log_in()
    to_town(s, FORT_OUPH)
    s.play_scene(lambda: s.step_done(210, 2) and s.hook['playerReady'] == 1, 'Piros')
    s.invite(PIROS)
    s.gate((44, 235, 236))
    s.enter_dungeon()
    s.leave_floor()
    s.goto_point(1)
    s.play_scene(lambda: s.step_done(210, 6) and back_in_town(s), 'back to Fort Ouph', timeout=600)
    s.end_at_desktop()
    s.read_mail(72)
    s.until('mail 72 read', lambda: s.done(210))


def g211(s):
    """Bring Balmung and BlackRose to Merciless Grieving Furnace. Point 2 leads to the boss in field 10."""
    s.to_desktop()
    s.log_in()
    to_town(s, FORT_OUPH)
    s.play_scene(lambda: s.step_done(211, 2) and s.hook['playerReady'] == 1, 'Fort Ouph')
    to_town(s, CARMINA_GADELICA)
    s.play_scene(lambda: s.step_done(211, 4) and s.hook['playerReady'] == 1, 'Balmung and BlackRose')
    s.invite(BALMUNG, BLACKROSE)
    s.gate((43, 53, 62))
    s.enter_dungeon()
    s.leave_floor()  # the boss's field ends the dungeon
    s.goto_point(2)
    s.defeat(lambda: s.step_done(211, 13), 'the boss', timeout=600, point=2)
    s.play_scene(lambda: s.done(211), 'back to Carmina Gadelica', timeout=600)


def g212(s):
    """BBS 19/8 unlocks login. Visit Pulsating Truth's Core with BlackRose to open Sorrowful Sweltering Arena."""
    s.to_desktop()
    s.read_mail(67)
    s.until('mail 67 read', lambda: s.step_done(212, 1))
    s.top_page()
    s.read_bbs((19, 8))
    s.until('the BBS step', lambda: s.step_done(212, 4))
    s.log_in()
    to_town(s, CARMINA_GADELICA)
    s.play_scene(lambda: s.step_done(212, 7) and s.hook['playerReady'] == 1, 'BlackRose')
    s.invite(BLACKROSE)
    s.gate((48, 298, 67))
    s.play_scene(lambda: s.done(212), 'back to Carmina Gadelica', timeout=600)


def g213(s):
    """Help Helba at Sorrowful Sweltering Arena to trigger mail 68."""
    s.to_desktop()
    s.log_in()
    to_town(s, FORT_OUPH)
    s.player_ready()
    s.invite(BLACKROSE)
    s.gate((72, 79, 86))
    s.enter_dungeon()
    s.leave_floor()  # point 1's scene ends the dungeon
    s.goto_point(1)
    s.defeat(lambda: s.step_done(213, 14) or s.done(213), 'the scene enemies', point=1)
    s.play_scene(lambda: s.done(213), 'back to Fort Ouph', timeout=600)


def g214(s):
    """BBS 23/1 opens Fleeting Fallow Chaos. Clear the portal at point 1."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((23, 1))
    s.until('the BBS step', lambda: s.step_done(214, 2))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.gate((73, 80, 87))
    s.enter_dungeon()
    s.leave_floor()
    s.goto_point(1)
    s.defeat(lambda: s.done(214), 'the event portal', point=1)
    s.play_scene(lambda: s.done(214), 'back to Fort Ouph', timeout=600)


def g215(s):
    """Visit Resonating False Grasslands for key item 45 and mail 69."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((3, 6))
    s.until('the BBS step', lambda: s.step_done(215, 1))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.gate((74, 81, 88))
    dungeon_points(s, (1,), 215, 'back to Fort Ouph')


def g216(s):
    """Return to Pulsating Truth's Core for the meeting with Balmung, Wiseman, BlackRose and Helba."""
    s.to_desktop()
    s.read_mail(69)
    s.until('mail 69 read', lambda: s.step_done(216, 1))
    s.log_in()
    to_town(s, CARMINA_GADELICA)
    s.play_scene(lambda: s.step_done(216, 3) and s.hook['playerReady'] == 1, 'Carmina Gadelica')
    s.gate((48, 298, 67))
    s.play_scene(lambda: s.done(216), 'back to Carmina Gadelica', timeout=600)


def g217(s):
    """Trigger Elk's scene in Carmina Gadelica for mail 70 and 321."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((22, 1), (22, 2), (22, 3))
    s.until('the BBS step', lambda: s.step_done(217, 2))
    s.log_in()
    to_town(s, CARMINA_GADELICA)
    s.play_scene(lambda: s.done(217), 'Elk')


def g218(s):
    """Visit Pulsating Truth's Core, then Chatting Snaring Twins with BlackRose. Point 5 leads to the boss in field 5."""
    s.to_desktop()
    s.read_mail(70)
    s.until('mail 70 read', lambda: s.step_done(218, 1))
    s.log_in()
    to_town(s, CARMINA_GADELICA)
    s.gate((48, 298, 67))
    s.play_scene(lambda: s.step_done(218, 3) and back_in_town(s), 'back to Carmina Gadelica', timeout=600)
    to_town(s, FORT_OUPH)
    s.invite(BLACKROSE)
    s.gate((68, 75, 82))
    s.enter_dungeon()
    s.goto_point(1)
    s.play_scene(lambda: False, 'point 1')
    s.leave_floor()  # point 5's scene ends the dungeon
    s.goto_point(5)
    s.defeat(lambda: s.done(218), 'the boss', timeout=900, point=5)
    s.until('back at the desktop', lambda: s.done(218), 900)
    # G219 plays cutscenes 70 and 65 on the desktop.
    s.until('the ending', lambda: s.done(219), 900)


SCENARIOS = {200: g200, 201: g201, 202: g202, 203: g203, 204: g204, 205: g205, 206: g206, 207: g207, 208: g208,
             209: g209, 210: g210, 211: g211, 212: g212, 213: g213, 214: g214, 215: g215, 216: g216, 217: g217,
             218: g218}
