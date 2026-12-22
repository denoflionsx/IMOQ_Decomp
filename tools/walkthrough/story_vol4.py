"""Volume 4 main events."""
from story_vol1 import BLACKROSE, ORCA, PIROS
from story_vol2 import TARGET_NPC, answer_clear_prompt, answer_final_prompt, dungeon_points
from story_vol3 import BALMUNG, FORT_OUPH, MAC_ANU, to_town

LIA_FAIL = 4  # the Ω server's town


def g300(s):
    """Enter Quarantine. G301 starts with cutscenes 77 and 78 and mail 74, 75 and 372."""
    answer_clear_prompt(s, 4)


def g301(s):
    """Mail 74 and 75 unlock Lia Fail. Helba transfers the party to the real town."""
    s.to_desktop()
    s.read_mail(74, 75)
    s.until('mails 74 and 75 read', lambda: s.step_done(301, 4))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.play_scene(lambda: s.step_done(301, 6) and s.hook['playerReady'] == 1, 'Elk')
    to_town(s, LIA_FAIL)  # while event status 51 is set this is the overrun Lia Fail
    s.play_scene(lambda: s.done(301), 'Helba', timeout=600)


def g302(s):
    """Defeat the enemy at Bigoted Snowflake's Capsule to trigger mail 82."""
    s.to_desktop()
    s.log_in()
    to_town(s, LIA_FAIL)
    s.gate((89, 98, 107))
    s.enter_dungeon()
    s.leave_floor()  # point 1's scene ends the dungeon
    s.goto_point(1)
    s.defeat(lambda: s.step_done(302, 3) or s.done(302), 'the scene enemy', point=1)
    s.play_scene(lambda: s.done(302), 'back to Lia Fail', timeout=600)


def g303(s):
    """News 28 unlocks The World. The Lia Fail NPC opens Screaming Wind Sand's Fate Castle."""
    s.to_desktop()
    s.read_news(28)
    s.until('news 28 read', lambda: s.step_done(303, 3))
    s.log_in()
    to_town(s, LIA_FAIL)
    s.play_scene(lambda: s.step_done(303, 6) and s.hook['playerReady'] == 1, 'BlackRose')
    s.talk(104, TARGET_NPC)
    s.play_scene(lambda: s.done(303), 'the NPC')


def g304(s):
    """Visit Screaming Wind Sand's Fate Castle with BlackRose for key item 46 and Elk's mail 249."""
    s.to_desktop()
    s.log_in()
    to_town(s, FORT_OUPH)
    s.player_ready()
    s.invite(BLACKROSE)
    s.gate((90, 99, 108))
    dungeon_points(s, (1, 2, 3, 4, 5, 6), 304, 'Elk in Fort Ouph')


def g305(s):
    """Meet the NPC at Unmatched Worst Abyss with Piros for item (10, 20) and mail 76."""
    s.to_desktop()
    s.read_mail(249)
    s.until('mail 249 read', lambda: s.step_done(305, 0))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.player_ready()
    s.invite(PIROS)
    s.gate((265, 58, 297))
    dungeon_points(s, (1,), 305, 'back to Fort Ouph')


def g306(s):
    """Helba gives key item 12. Point 3 in Cruel Vindictive Scars opens Graceful Tempting Fallen Angel."""
    s.to_desktop()
    s.read_mail(76)
    s.until('mail 76 read', lambda: s.step_done(306, 1))
    s.log_in()
    to_town(s, LIA_FAIL)
    s.play_scene(lambda: s.step_done(306, 4) and s.hook['playerReady'] == 1, 'Helba', timeout=600)
    s.gate((91, 100, 109))
    dungeon_points(s, (3,), 306, 'back to Lia Fail')


def g307(s):
    """Point 1 at Graceful Tempting Fallen Angel leads to the boss in field 6."""
    s.to_desktop()
    s.log_in()
    to_town(s, FORT_OUPH)
    s.gate((96, 105, 114))
    s.enter_dungeon()
    s.leave_floor()  # point 1's boss scene ends the dungeon
    s.goto_point(1)
    s.defeat(lambda: s.step_done(307, 4), 'the boss', timeout=600, point=1)
    s.play_scene(lambda: s.done(307), 'back to Fort Ouph', timeout=600)


def g308(s):
    """Revisit Cruel Vindictive Scars. Point 3 now leads to the boss in field 11."""
    s.to_desktop()
    s.log_in()
    to_town(s, LIA_FAIL)
    s.play_scene(lambda: s.step_done(308, 1) and s.hook['playerReady'] == 1, 'Lia Fail')
    s.gate((91, 100, 109))
    s.enter_dungeon()
    s.goto_point(2)
    s.play_scene(lambda: False, 'point 2')
    s.leave_floor()  # point 3's boss scene ends the dungeon
    s.goto_point(3)
    s.defeat(lambda: s.step_done(308, 8), 'the boss', timeout=600, point=3)
    s.play_scene(lambda: s.done(308), 'back to Lia Fail', timeout=600)


def g309(s):
    """Returning to Lia Fail after G308 triggers Helba's scene and reloads the town."""
    s.to_desktop()
    s.log_in()
    to_town(s, LIA_FAIL)
    s.play_scene(lambda: s.done(309), 'Lia Fail', timeout=600)


def g310(s):
    """Bring BlackRose to Cruel Vindictive Scars. Point 4 leads to the boss in field 7."""
    s.to_desktop()
    s.log_in()
    to_town(s, LIA_FAIL)
    s.player_ready()
    s.invite(BLACKROSE)
    s.gate((91, 100, 109))
    s.enter_dungeon()
    s.leave_floor()  # point 4's boss scene ends the dungeon
    s.goto_point(4)
    s.defeat(lambda: s.step_done(310, 10), 'the boss', timeout=600, point=4)
    s.play_scene(lambda: s.done(310), 'back to Lia Fail', timeout=600)


# Each area lists gate words, whether it starts in a dungeon, and the portal clear step.
G311_AREAS = (
    ((92, 101, 110), True, 10),  # Splendid Emerald Nobleman
    ((93, 102, 111), False, 13),  # Dreaming Moonlit Gravestone
    ((94, 103, 112), False, 16),  # Muted Starving Dry Sea
    ((95, 104, 113), False, 19),  # Rotting Countless Sacrifice
)


def g311(s):
    """Clear all four Omega portals from BBS 27. Use Gate Out after each fight."""
    s.to_desktop()
    s.read_mail(77, 79)
    s.until('mails 77 and 79 read', lambda: s.step_done(311, 1) and s.step_done(311, 2))
    s.top_page()
    s.read_bbs((27, 0), (27, 1), (27, 2), (27, 3))
    s.until('the BBS steps', lambda: s.step_done(311, 7))
    for words, dungeon_built, step in G311_AREAS:
        s.log_in()
        to_town(s, LIA_FAIL)
        s.gate(words)
        if dungeon_built:
            s.leave_floor()
            s.take_stairs(up=False)
            s.floor = 0
        else:
            s.enter_dungeon()
            s.leave_floor()
        s.goto_point(1)
        s.defeat(lambda: s.step_done(311, step), f'the portal in {words}', point=1)
        s.player_ready()
        if s.done(311):
            break
        s.gate_out()


def g312(s):
    """Follow the B10 exit at Reincarnated Purgatorial Altar to Cubia's last form in field 12, then Helba in field 11."""
    s.to_desktop()
    s.log_in()
    to_town(s, MAC_ANU)
    s.play_scene(lambda: s.step_done(312, 3) and s.hook['playerReady'] == 1, 'BlackRose')
    s.invite(BLACKROSE)
    s.gate((97, 106, 115))
    s.enter_dungeon()
    s.leave_floor()  # the boss's field ends the dungeon
    s.goto_point(1)
    s.defeat(lambda: s.step_done(312, 12), 'the boss', timeout=600, point=1)
    s.play_scene(lambda: s.done(312), 'Helba, then Lia Fail', timeout=900)


def g313(s):
    """Answer Yes to BlackRose with Balmung present. Both rounds of the final boss take place in field 8."""
    s.to_desktop()
    s.log_in()
    to_town(s, LIA_FAIL)
    s.player_ready()
    s.invite(BLACKROSE, BALMUNG)  # step 10 needs BlackRose and someone else along
    s.talk(BLACKROSE)
    s.play_scene(lambda: s.step_done(313, 10), '"Are you ready?"')  # confirm taps choose Yes
    s.defeat(lambda: s.step_done(313, 21), 'the final boss', timeout=1200)
    s.until('back at the desktop', lambda: s.done(313), 900)
    # G314 plays cutscenes 89 through 93 and the Mac Anu epilogue.
    s.until('the ending', lambda: s.done(314), 900)
    answer_final_prompt(s)


# Speak to these event NPCs before BlackRose and Orca.
EPILOGUE_NPCS = (135, 133, 131, 134)


def g315(s):
    """Mail 81 reopens Aqua Field. Talk to four NPCs and BlackRose before inviting Orca."""
    s.to_desktop()
    s.read_mail(81)
    s.until('mail 81 read', lambda: s.step_done(315, 3))
    s.log_in()
    to_town(s, MAC_ANU)
    s.play_scene(lambda: s.step_done(315, 5) and s.hook['playerReady'] == 1, 'Mac Anu')
    for code in EPILOGUE_NPCS:
        s.talk(code, TARGET_NPC)
        s.play_scene(lambda: False, f'NPC {code}')
    s.talk(BLACKROSE)
    s.play_scene(lambda: s.step_done(315, 13), 'everyone talked to')
    s.talk(ORCA)
    s.play_scene(lambda: s.step_done(315, 17) and s.hook['playerReady'] == 1, 'Orca')
    s.invite(ORCA)
    s.gate((0, 13, 26))
    dungeon_points(s, (3,), 315, 'back to Mac Anu')


def g316(s):
    """Claim the optional reward from mail 329."""
    s.to_desktop()
    s.read_mail(329)
    s.until('mail 329 read', lambda: s.done(316))


def g317(s):
    """Claim the optional reward from mail 328."""
    s.to_desktop()
    s.read_mail(328)
    s.until('mail 328 read', lambda: s.done(317))


SCENARIOS = {300: g300, 301: g301, 302: g302, 303: g303, 304: g304, 305: g305, 306: g306, 307: g307, 308: g308,
             309: g309, 310: g310, 311: g311, 312: g312, 313: g313, 315: g315, 316: g316, 317: g317}
