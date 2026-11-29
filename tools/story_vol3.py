"""Vol. 3 story scenarios for tools/pcsx2_test.py --test story (see docs/walkthrough_vol3.md).

Same conventions as tools/story_vol1.py and story_vol2.py, whose actions these use: one function
per main event group, every group starts and ends on the desktop, and the runner saves after each
one (vol3_gNNN.psu). Group 200 is the volume change from Vol. 2.
"""
import story_vol1
import story_vol2
from story_vol2 import answer_clear_prompt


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


SCENARIOS = {200: g200, 201: g201}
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
