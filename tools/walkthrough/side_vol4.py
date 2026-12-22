"""Volume 4 sidequests."""
import gifts
from side_vol1 import quest_chain
from story_vol1 import BLACKROSE, ELK, StoryError
from story_vol3 import FORT_OUPH, to_town
from story_vol4 import LIA_FAIL

# Character IDs
MARLO, MOONSTONE, RACHEL, TERAJIMA_RYOKO = 3, 7, 12, 14

SCENE_START_FRAMES = 60  # frames for a step that fires on room arrival to take hold


# helpers

def clear_point(s, point, fired):
    """Clear the event room, including any unopened statue, until fired() reports completion."""
    s.goto_point(point)
    s.settle(SCENE_START_FRAMES)
    if fired():
        return
    if not s.finish_at_point(point, fired, f'point {point}'):
        raise StoryError(f'point {point}: its step did not fire with the room emptied')


def bbs_then_log_in(s, group, post, unlock_step):
    s.to_desktop()
    s.top_page()
    s.read_bbs(post)
    s.until(f'BBS {post[0]}/{post[1]} read', lambda: s.step_done(group, unlock_step))
    s.log_in()


def mail_then_log_in(s, group, mail, unlock_step):
    s.to_desktop()
    s.read_mail(mail)
    s.until(f'mail {mail} read', lambda: s.step_done(group, unlock_step))
    s.log_in()


# S350–S354 cover GOB4-1 through GOB4-5.

# Each entry lists the BBS post, gate words and goblin code (type 5).
GOBLIN_FIELDS = {
    350: ((28, 0), (130, 278, 151), 137),  # Detestable Elusive Sunny Demon: Stehoney X
    351: ((28, 1), (130, 278, 152), 138),  # Detestable Elusive Messenger: Jonue X
    352: ((28, 2), (130, 278, 153), 143),  # Detestable Elusive Scent: Zyan X
    353: ((28, 3), (130, 278, 154), 150),  # Detestable Elusive New Truth: Albert X
    354: ((28, 4), (130, 278, 155), 157),  # Detestable Elusive Gate: Martina X
}
GOBLIN_UNLOCK_STEP = 1  # BBS post read: the field's words, its gate mark, Lia Fail
GOBLIN_INTRO_STEP = 4  # the goblin's challenge on arrival


def golden_goblin(s, group):
    """Defeat the goblin and claim the reward in the field. Kite must leave manually."""
    post, words, code = GOBLIN_FIELDS[group]
    bbs_then_log_in(s, group, post, GOBLIN_UNLOCK_STEP)
    to_town(s, LIA_FAIL)
    s.gate(words)
    s.play_scene(lambda: s.step_done(group, GOBLIN_INTRO_STEP) and s.hook['playerReady'] == 1,
                 'the goblin\'s challenge')
    s.defeat(lambda: s.done(group), f'the golden goblin ({code})', timeout=600)
    s.play_scene(lambda: False, 'the goblin\'s farewell')
    s.end_at_desktop()


def s355(s):
    """MOON-3 takes Moonstone to Breezing Sage's Walkway to trade the Marine Spear to Aquamarine."""
    mail_then_log_in(s, 355, 262, 1)
    to_town(s, FORT_OUPH)
    s.invite(MOONSTONE)  # the gate refuses the words without him
    s.gate((264, 55, 65))
    s.enter_dungeon()
    s.goto_point(2)
    s.play_scene(lambda: s.step_done(355, 10) and s.hook['playerReady'] == 1, 'Moonstone at point 2')
    # Step 11 requires the Marine Spear (E281) from the statue at point 3.
    clear_point(s, 3, lambda: s.step_done(355, 11))
    # The scene returns to Aquamarine on B1.
    s.play_scene(lambda: s.done(355), 'the trade with Aquamarine', timeout=600)
    s.end_at_desktop()


def s356(s):
    """MARLOWE-3 ends at Marlo's treasure boxes in Collapsed Traveler's Fort. Kite must leave manually."""
    mail_then_log_in(s, 356, 247, 1)
    to_town(s, LIA_FAIL)
    s.invite(MARLO)
    s.gate((7, 279, 281))
    s.enter_dungeon()
    s.goto_point(1)
    s.play_scene(lambda: s.step_done(356, 5) and s.hook['playerReady'] == 1, 'Marlo at point 1')
    s.goto_point(2)
    s.play_scene(lambda: s.done(356), 'Marlo\'s treasure boxes')
    # The optional chests contain resurrection and power-up items.
    s.end_at_desktop()


# S357 lists the event point, NPC marker and step for each delivery.
RACHEL_DELIVERIES = (
    (2, 0, 8),  # B1: Taro hands over the Resurrect
    (4, 2, 11),  # B5: Jiro takes it and hands over his spare items
    (3, 1, 14),  # B3: Hanako takes them (5000 GP each) and the scene returns to Fort Ouph
)


def s357(s):
    """RACHEL-3 requires deliveries to Taro, Jiro and Hanako in that order at Nameless Pseudo Sea of Sand."""
    mail_then_log_in(s, 357, 248, 1)
    to_town(s, FORT_OUPH)
    s.invite(RACHEL)
    s.gate((41, 280, 28))
    s.enter_dungeon()
    s.goto_point(1)
    s.play_scene(lambda: s.step_done(357, 5) and s.hook['playerReady'] == 1, 'Rachel at point 1')
    for point, marker, step in RACHEL_DELIVERIES:
        s.goto_point(point)
        s.settle(SCENE_START_FRAMES)  # the NPC spawns on arrival
        s.goto_marker(marker)
        s.play_scene(lambda: s.step_done(357, step) or s.done(357), f'the delivery at point {point}', timeout=600)
    s.play_scene(lambda: s.done(357), 'back to Fort Ouph')
    s.end_at_desktop()


def s358(s):
    """SIGN-08 requires Subaru to stay behind. Find Crim at Obedient Someone's Knights for item (4, 71)."""
    bbs_then_log_in(s, 358, (60, 4), 1)
    to_town(s, LIA_FAIL)
    s.gate((167, 137, 301))
    s.enter_dungeon()
    clear_point(s, 1, lambda: s.step_done(358, 7))
    s.play_scene(lambda: s.done(358), 'Crim', timeout=600)
    s.end_at_desktop()


# At each fork (2/3, 5/6, 8/9), only the first room counts. The majority determines the reward.
RYOKO_POINTS = (1, 2, 4, 5, 7, 8, 10)
RYOKO_SCENE_STEP = 28  # point 10: cutscene 134, both leave the party, the room reloads
# Only points with scenes set step flags.
RYOKO_POINT_STEPS = {1: 18, 4: 21, 7: 24, 10: RYOKO_SCENE_STEP}
GIFT_FIELD = (0, 13, 26)  # Members follow Kite in the field, where he can give gifts.
RYOKO_REWARD_ROOM = 8  # B4 room 8: once nothing is left, the reward and back to Lia Fail


def s359(s):
    """RYOKO-03 requires max friendship with Ryoko and BlackRose. Read both messages to unlock Raging Facing Mirrors Virgin."""
    s.to_desktop()
    if not s.step_done(359, 0):
        # Both members need 1,000 friendship before the event can start.
        if not (s.done(310) and s.done(266)):
            raise StoryError('its header needs G310 and G266 complete')
        s.log_in()
        to_town(s, LIA_FAIL)
        gifts.raise_friendship(s, LIA_FAIL, (TERAJIMA_RYOKO, BLACKROSE), GIFT_FIELD)
        s.to_desktop()
        s.until('the header (mails 325 and 326)', lambda: s.step_done(359, 0), 30)
    s.read_mail(325, 326)
    s.until('mails 325 and 326 read', lambda: s.step_done(359, 9))
    s.log_in()
    to_town(s, LIA_FAIL)
    s.invite(TERAJIMA_RYOKO, BLACKROSE)
    s.gate((122, 303, 302))
    s.enter_dungeon()
    for point in RYOKO_POINTS:
        s.goto_point(point)
        step = RYOKO_POINT_STEPS.get(point)
        s.play_scene(lambda: step is not None and s.step_done(359, step) and s.hook['playerReady'] == 1,
                     f'point {point}')
    s.until('the party leaves', lambda: s.step_done(359, RYOKO_SCENE_STEP))
    s.player_ready()
    s.goto_room(RYOKO_REWARD_ROOM)
    s.settle(SCENE_START_FRAMES)
    if not s.done(359):
        # The statue item counts as an active object.
        s.take_statue()
        s.settle(SCENE_START_FRAMES)
    if not s.done(359):
        s.clear_enemies(desc='the reward room', timeout=600)
        if not s.done(359):
            s.goto_room(RYOKO_REWARD_ROOM)
    s.play_scene(lambda: s.done(359), 'the reward, back to Lia Fail', timeout=600)
    s.end_at_desktop()


def s360(s):
    """Bring Elk to Hidden Darkside Holy Ground. Defeat both enemies on B15 to recover Mia's address."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((61, 1))
    s.until('BBS 61/1 read', lambda: s.step_done(360, 1))
    s.to_desktop()  # step 1 shows a line on the top page
    s.read_mail(327)
    s.until('mail 327 read', lambda: s.step_done(360, 2))
    s.log_in()
    to_town(s, LIA_FAIL)
    s.play_scene(lambda: s.step_done(360, 4) and s.hook['playerReady'] == 1, 'Elk')
    s.invite(ELK)
    s.gate((1, 304, 27))
    s.enter_dungeon()
    s.goto_point(1)
    s.play_scene(lambda: s.step_done(360, 8) and s.hook['playerReady'] == 1, 'cutscene 135')
    s.goto_point(2)
    s.play_scene(lambda: s.step_done(360, 9) and s.hook['playerReady'] == 1, 'cutscene 136')
    s.goto_point(3)
    s.defeat(lambda: s.step_done(360, 12), 'the first form', timeout=600, point=3)
    s.defeat(lambda: s.step_done(360, 16), 'Mia', timeout=600, point=3)
    s.play_scene(lambda: s.done(360), 'cutscene 138', timeout=900)
    s.end_at_desktop()


def s361(s):
    s.until('S361 follows S264', lambda: s.done(361), 60)


# G315 releases the desktop and Mac Anu after the ending.
SIDEQUESTS = {
    **quest_chain(golden_goblin, {350: 304, 351: 304, 352: 310, 353: 310, 354: 315}),
    355: (304, s355),
    356: (310, s356),
    357: (310, s357),
    358: (310, s358),
    359: (310, s359),
    360: (315, s360),
    361: (304, s361),
}

REQUIRES = {
    350: (254,), 351: (350,), 352: (351,), 353: (352,), 354: (353,),
    355: (261,), 356: (256,), 357: (257,), 359: (266,), 361: (264,),
}
