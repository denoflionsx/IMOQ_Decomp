"""Vol. 3 story scenarios for tools/pcsx2_test.py --test story (see docs/walkthrough_vol3.md).

Same conventions as tools/story_vol1.py and story_vol2.py, whose actions these use: one function
per main event group, every group starts and ends on the desktop, and the runner saves after each
one (vol3_gNNN.psu). Group 200 is the volume change from Vol. 2.
"""
import story_vol1
import story_vol2
from story_vol1 import BLACKROSE, PIROS, SCENE_WORLD
from story_vol2 import answer_clear_prompt

MAC_ANU, CARMINA_GADELICA, FORT_OUPH = 0, 2, 3  # towns (servers)
BALMUNG = 6


def to_town(s, town):
    """Chaos Gate "Other Servers" to town's server, unless Kite is already there (the gate refuses
    the server it is on)."""
    s.player_ready()
    serial = s.hook['sceneSerial']
    if s.cmd('change_server', town) == 1:
        s.until(f'server {town}', lambda: s.hook['sceneSerial'] != serial and s.hook['scene'] == SCENE_WORLD)


def g200(s):
    """Vol. 2's clear-data prompt: on to Vol. 3. G201's first step (cutscenes 52/53, mails 48/323)
    runs at once."""
    answer_clear_prompt(s, 3)


def g201(s):
    """Desktop: The World stays locked until news 19 is read. Logging in plays cutscene 54 (mail
    50)."""
    s.to_desktop()
    s.read_news(19)
    s.until('news 19 read', lambda: s.step_done(201, 2))
    s.log_in()
    s.play_scene(lambda: s.done(201), 'cutscene 54')


def g202(s):
    """Desktop: mail 50. Mac Anu: Mistral waits; the scene moves Kite to Carmina Gadelica, cutscene
    55, mails 51/52."""
    s.to_desktop()
    s.read_mail(50)
    s.until('mail 50 read', lambda: s.step_done(202, 2))
    s.log_in()
    to_town(s, MAC_ANU)
    s.play_scene(lambda: s.done(202), 'Mistral', timeout=600)


def back_in_town(s):
    """True once a story's return to town has handed control back."""
    return s.hook['scene'] == SCENE_WORLD and s.hook['playerReady'] == 1


SCENARIOS = {200: g200, 201: g201, 202: g202}
VOLUME_ENDS = {**story_vol2.VOLUME_ENDS, 218: 'Vol. 3 cleared: the game asks to save the clear data'}
# Between Vol. 2's and Vol. 3's main events, and the Vol. 3 ending (219), which G218's return to
# the desktop plays
NO_SCENARIO = tuple(range(117, 200)) + (219,)


def run(story, first, last):
    """All three volumes' scenarios, in group order (each volume's last group runs into the next
    volume's prompt group)."""
    scenarios = {**story_vol1.SCENARIOS, **story_vol2.SCENARIOS, **SCENARIOS}
    no_scenario = set(story_vol1.NO_SCENARIO) | set(story_vol2.NO_SCENARIO) | set(NO_SCENARIO)
    return story_vol1.run(story, first, last, scenarios, no_scenario, VOLUME_ENDS)
