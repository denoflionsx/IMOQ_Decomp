"""Volume 3 sidequests."""
from side_vol1 import quest_chain
from story_vol1 import DUN_LOIREAG, MAC_ANU, ROOM_STEP, StoryError
from story_vol2 import TARGET_NPC, dungeon_points
from story_vol3 import CARMINA_GADELICA, FORT_OUPH, to_town

# Party members' character IDs (evdecode's names)
MARLO, SANJURO, NUKE, MOONSTONE, RACHEL, GARDENIA, RYOKO = 3, 4, 5, 7, 12, 13, 14

GAMBLER_THREAD = 24  # Posts 0–4 open the fields for S250–S254.
GAMBLER_STEP_TALK, GAMBLER_STEP_DONE = 7, 8  # Stehoney T's dialogue and the reward.
# Each Gambler group's BBS post and Chaos Gate words (Detestable Gambler's ...)
GAMBLER_FIELDS = {
    250: (0, (130, 233, 151)),  # Sunny Demon
    251: (1, (130, 233, 152)),  # Messenger
    252: (2, (130, 233, 153)),  # Scent
    253: (3, (130, 233, 154)),  # New Truth
    254: (4, (130, 233, 155)),  # Gate
}
STEP_MAIL_READ = 1  # partner groups: the mail read, which opens the area

# S260 lists each question's event point, exit room and answer. Wrong doors return to B1 room 1.
# D0641_room uses one-based warpPoint indices. East (next2) reads 0x34 and west (next3) reads 0x30.
QUIZ_ANSWERS = (
    (2, 4, 'east'),  # B1 room 2: "A penny earned is a penny saved" (next2, warp 1 to room 7)
    (3, 10, 'north'),  # B1 room 7: "Patience is a virtue" (a plain door)
    (4, 4, 'west'),  # B2 room 2: "A friend in need is a friend indeed" (next3, warp 2 to room 5)
    (5, 6, 'west'),  # B2 room 5: "Two heads are better than one" (next3, warp 3 to room 8)
    (6, 11, 'north'),  # B2 room 8: "One man's junk is another man's treasure" (a plain door)
)

# SEARCH lists the NPC and six towns. Talk steps are even except for Tsukasa's odd steps.
SEARCHES = {
    267: ('Mimiru', 160, (MAC_ANU, DUN_LOIREAG, MAC_ANU, CARMINA_GADELICA, FORT_OUPH, DUN_LOIREAG)),
    268: ('BT', 165, (CARMINA_GADELICA, FORT_OUPH, DUN_LOIREAG, MAC_ANU, FORT_OUPH, CARMINA_GADELICA)),
    269: ('Bear', 161, (DUN_LOIREAG, MAC_ANU, CARMINA_GADELICA, FORT_OUPH, DUN_LOIREAG, CARMINA_GADELICA)),
    270: ('Sora', 166, (FORT_OUPH, MAC_ANU, CARMINA_GADELICA, FORT_OUPH, DUN_LOIREAG, FORT_OUPH)),
    271: ('Crim', 163, (CARMINA_GADELICA, FORT_OUPH, DUN_LOIREAG, MAC_ANU, CARMINA_GADELICA, FORT_OUPH)),
    272: ('Silver Knight', 164, (MAC_ANU, CARMINA_GADELICA, DUN_LOIREAG, FORT_OUPH, DUN_LOIREAG, MAC_ANU)),
    273: ('A-20', 167, (DUN_LOIREAG, MAC_ANU, FORT_OUPH, CARMINA_GADELICA, MAC_ANU, FORT_OUPH)),
    274: ('Subaru', 162, (FORT_OUPH, MAC_ANU, DUN_LOIREAG, FORT_OUPH, CARMINA_GADELICA, MAC_ANU)),
    275: ('Tsukasa', 159, (MAC_ANU, DUN_LOIREAG, CARMINA_GADELICA, FORT_OUPH, FORT_OUPH, DUN_LOIREAG)),
}
TSUKASA = 275


def take_exit(s, room, door):
    """Cross the adjacent door using player collision so warp exits trigger."""
    s.player_ready()
    serial = s.hook['sceneSerial']
    result = s.cmd('goto_room', room)
    if result != ROOM_STEP:
        raise StoryError(f'the {door} exit (room {room}) refused ({result})')
    s.until(f'the {door} exit', lambda: s.hook['sceneSerial'] != serial and s.hook['playerReady'] == 1)


def start_with_partner(s, group, mail, member, words):
    """Unlock the area by mail and invite the required partner in Fort Ouph."""
    s.to_desktop()
    s.read_mail(mail)
    s.until(f'mail {mail} read', lambda: s.step_done(group, STEP_MAIL_READ))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.player_ready()
    s.invite(member)
    s.gate(words)


def gambler(s, group):
    """Enter Stehoney T's Gambler field alone. Clearing the goblins grants the reward in the field."""
    post, words = GAMBLER_FIELDS[group]
    s.to_desktop()
    s.top_page()  # arriving posts the thread's next message
    s.read_bbs((GAMBLER_THREAD, post))
    s.until('the BBS step', lambda: s.step_done(group, 1))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.gate(words)
    s.play_scene(lambda: s.step_done(group, GAMBLER_STEP_TALK), 'Stehoney T')
    s.defeat(lambda: s.step_done(group, GAMBLER_STEP_DONE) or s.done(group), 'the golden goblins')
    s.end_at_desktop()


def search(s, group):
    """Visit the towns in order. Consecutive stops in the same town require a fresh login."""
    name, npc, towns = SEARCHES[group]
    first_talk = 1 if group == TSUKASA else 2
    s.to_desktop()
    s.log_in()
    here = None
    for stop, town in enumerate(towns):
        step = first_talk + 2 * stop
        if s.step_done(group, step):
            continue
        if town == here:
            s.to_desktop()
            s.log_in()  # back at the last town: a new arrival
        else:
            to_town(s, town)  # already there after logging in: that arrival counted
        here = town
        s.talk(npc, TARGET_NPC)
        s.play_scene(lambda: s.step_done(group, step), f'{name} in town {town}')
    s.until(f'{name} found everywhere', lambda: s.done(group))
    s.end_at_desktop()


def s255(s):
    """Defeat the enemy at Attracting Fated Ebb and Flow with Nuke."""
    start_with_partner(s, 255, 176, NUKE, (206, 221, 244))
    s.enter_dungeon()
    s.leave_floor()  # point 1's scene ends the dungeon
    s.goto_point(1)
    s.defeat(lambda: s.done(255), 'the enemy', point=1)
    s.play_scene(lambda: s.done(255), 'back to Fort Ouph', timeout=600)
    s.end_at_desktop()


def s256(s):
    """Defeat the Necrotic Eye at Spun Bloody Tragedy. Marlo's old party appears after the room reloads."""
    s.to_desktop()
    s.read_mail(177)
    s.until('mail 177 read', lambda: s.step_done(256, 1))
    s.top_page()
    s.read_bbs((1, 4))
    s.until('the BBS step', lambda: s.step_done(256, 2))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.player_ready()
    s.invite(MARLO)
    s.gate((207, 234, 245))
    s.enter_dungeon()
    s.leave_floor()  # point 1's scene ends the dungeon
    s.goto_point(1)
    s.defeat(lambda: s.step_done(256, 9) or s.done(256), 'the Necrotic Eye', point=1)
    s.play_scene(lambda: s.done(256), 'Tsutomu and Touru, then Fort Ouph', timeout=600)
    s.end_at_desktop()


def s257(s):
    """Approach each NPC's marker at Expansive Corrupted Ridgeline to deliver Rachel's items and collect Kida's payment."""
    start_with_partner(s, 257, 178, RACHEL, (2, 16, 246))
    s.enter_dungeon()
    for point, marker, step, who in ((1, 0, 6, 'Kida'), (3, 1, 12, 'Akai'), (4, 8, 15, 'Aoyama')):
        s.goto_point(point)
        s.goto_marker(marker)
        s.play_scene(lambda: s.step_done(257, step), who)
    s.floor = 0  # Aoyama's step ends with an event room change to Kida's room
    s.play_scene(lambda: s.done(257), 'Kida, then Fort Ouph', timeout=600)
    s.end_at_desktop()


def s259(s):
    """Open the Gott Statue at Dolorous Promised Clavicle for Gardenia's farewell."""
    start_with_partner(s, 259, 179, GARDENIA, (40, 56, 247))
    s.enter_dungeon()  # point 1 is the arrival room
    s.play_scene(lambda: s.step_done(259, 5), 'point 1')
    s.goto_point(2)
    s.play_scene(lambda: s.step_done(259, 6), 'point 2')
    s.leave_floor()
    s.goto_point(3)
    s.open_statue()  # the Gott statue (item U012): "no active objects" waits for it
    s.play_scene(lambda: s.done(259), 'back to Fort Ouph', timeout=600)
    s.end_at_desktop()


def s260(s):
    """Answer five questions by choosing exits at Soaring Sky Madness Compass to get Sanjuro's Tonosama Sword."""
    start_with_partner(s, 260, 180, SANJURO, (39, 54, 248))
    s.enter_dungeon()  # point 1, the quiz master, is the arrival room
    s.play_scene(lambda: False, 'the quiz master')
    s.goto_point(2)  # plain doors from the arrival room
    for point, room, door in QUIZ_ANSWERS:
        if point == 4:
            # Point 3's north exit leads to B1's stairs; B2's first question is past its arrival room
            s.goto_point(point)
        s.play_scene(lambda: False, f'the question at point {point}')
        take_exit(s, room, door)
    s.goto_point(7)  # point 6's north exit leads to B2's stairs
    s.open_statue()  # the Gott statue (Tonosama Sword, E283): "no active objects" waits for it
    s.play_scene(lambda: s.done(260), 'Sanjuro, then Fort Ouph', timeout=600)
    s.end_at_desktop()


def s261(s):
    """Collect the Moon Knife for Moonstone from the statue at Dying Grieving Battlefield."""
    start_with_partner(s, 261, 181, MOONSTONE, (44, 53, 249))
    s.enter_dungeon()  # point 1 is the arrival room
    s.play_scene(lambda: s.step_done(261, 5), 'point 1')
    s.leave_floor()
    s.goto_point(2)
    s.open_statue()  # the Gott statue (Moon Knife, E284): "no active objects" waits for it
    s.play_scene(lambda: s.done(261), 'Moonstone, then Fort Ouph', timeout=600)
    s.end_at_desktop()


def s262(s):
    """Approach Terajima Ryoko on B5 of Cracked Worst Milestone to receive her address in Fort Ouph."""
    s.to_desktop()
    s.top_page()  # arriving posts 26/0
    s.read_bbs((26, 0))
    s.until('the BBS step', lambda: s.step_done(262, 1))
    s.log_in()
    to_town(s, FORT_OUPH)
    s.gate((220, 58, 66))
    s.enter_dungeon()
    for point, step in ((1, 3), (2, 6)):
        s.goto_point(point)
        s.goto_marker(point - 1)
        s.play_scene(lambda: s.step_done(262, step), f'point {point}')
    s.leave_floor()  # point 3's scene ends the dungeon
    s.goto_point(3)
    s.goto_marker(2)
    s.play_scene(lambda: s.done(262), 'Terajima Ryoko, then Fort Ouph', timeout=600)
    s.end_at_desktop()


def s263(s):
    """In Quarantine, G219's mail 182 opens Pulsating Sea of Cloud Whale. Clear the infection on B4."""
    s.to_desktop()
    s.read_mail(182)
    s.until('mail 182 read', lambda: s.step_done(263, 1))
    s.log_in()
    to_town(s, CARMINA_GADELICA)
    s.gate((48, 222, 250))
    s.enter_dungeon()
    s.leave_floor()  # point 1's scene ends the dungeon
    s.goto_point(1)
    s.defeat(lambda: s.done(263), 'the root of the infection', timeout=600, point=1)
    s.play_scene(lambda: s.done(263), 'back to Carmina Gadelica', timeout=600)
    s.end_at_desktop()


def s264(s):
    """Stalking Betrayed Nothingness grants item (0, 80) after cutscene 126 and also completes S361."""
    s.to_desktop()
    s.top_page()  # arriving posts 59/0-2
    s.read_bbs((59, 0))
    s.until('the BBS step', lambda: s.step_done(264, 1))
    s.log_in()
    to_town(s, CARMINA_GADELICA)
    s.gate((161, 300, 38))
    dungeon_points(s, (1,), 264, 'back to Carmina Gadelica')
    s.end_at_desktop()


def s265(s):
    """Only in Outbreak, enter Abrasive False Tragedy directly. Help Elk on B4 for cutscenes 131 and 132 and item (1, 73)."""
    s.to_desktop()
    s.log_in()
    to_town(s, FORT_OUPH)
    s.gate((172, 81, 245))
    s.enter_dungeon()
    s.goto_marker(0)  # optional: A-20's gifts
    s.play_scene(lambda: s.step_done(265, 2), 'A-20')
    s.leave_floor()  # point 2's scene reloads the room
    s.goto_point(2)
    s.defeat(lambda: s.step_done(265, 6) or s.done(265), 'the scene enemy', point=2)
    s.play_scene(lambda: s.done(265), 'cutscene 132', timeout=600)
    s.end_at_desktop()


def s266(s):
    """Cutscene 133 with Terajima Ryoko ends the quest inside Generous Bemused Virgin."""
    start_with_partner(s, 266, 322, RYOKO, (166, 180, 302))
    s.enter_dungeon()
    s.leave_floor()
    s.goto_point(1)
    s.play_scene(lambda: s.done(266), 'cutscene 133', timeout=600)
    s.end_at_desktop()


# Wait for the server at G205 and for news 28 before G304.
SIDEQUESTS = {
    **quest_chain(gambler, {250: 205, 251: 205, 252: 210, 253: 210, 254: 304}),
    255: (205, s255),
    256: (205, s256),
    257: (210, s257),
    259: (205, s259),
    260: (205, s260),
    261: (210, s261),
    262: (205, s262),
    263: (304, s263),
    264: (205, s264),
    265: (205, s265),
    266: (205, s266),
    **quest_chain(search, dict.fromkeys(SEARCHES, 205)),
}
