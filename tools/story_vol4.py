"""Vol. 4 story scenarios for tools/pcsx2_test.py --test story (see docs/walkthrough_vol4.md).

Same conventions as tools/story_vol1.py to story_vol3.py, whose actions these use: one function
per main event group, every group starts and ends on the desktop, and the runner saves after each
one (vol4_gNNN.psu). Group 300 is the volume change from Vol. 3. Vol. 4 is the last volume: its
ending's clear-data prompt converts nothing, and the epilogue (G315) follows on the same desktop.
"""
import story_vol1
import story_vol2
import story_vol3
from story_vol1 import BLACKROSE, ORCA, PIROS
from story_vol2 import TARGET_NPC, answer_clear_prompt, answer_final_prompt, dungeon_points
from story_vol3 import BALMUNG, FORT_OUPH, MAC_ANU, back_in_town, to_town

LIA_FAIL = 4  # the Ω server's town


def g300(s):
    """Vol. 3's clear-data prompt: on to Vol. 4. G301's first step (cutscenes 77/78, mails
    74/75/372) runs at once."""
    answer_clear_prompt(s, 4)


# G311's four areas: words, whether it is built as a dungeon (events in dungeon 1), and the step
# whose flag marks its portal cleared
G311_AREAS = (
    ((92, 101, 110), True, 10),  # Splendid Emerald Nobleman
    ((93, 102, 111), False, 13),  # Dreaming Moonlit Gravestone
    ((94, 103, 112), False, 16),  # Muted Starving Dry Sea
    ((95, 104, 113), False, 19),  # Rotting Countless Sacrifice
)


# Mac Anu's epilogue NPCs to talk to before Orca: four event NPCs (type 3), then BlackRose
EPILOGUE_NPCS = (135, 133, 131, 134)


SCENARIOS = {300: g300}
# Between Vol. 3's and Vol. 4's main events, and the Vol. 4 ending (314), which G313 plays through
NO_SCENARIO = tuple(range(220, 300)) + (314,)


def run(story, first, last):
    """All four volumes' scenarios, in group order (each volume's last group runs into the next
    volume's prompt group; Vol. 4's G313 answers the final prompt itself)."""
    scenarios = {**story_vol1.SCENARIOS, **story_vol2.SCENARIOS, **story_vol3.SCENARIOS, **SCENARIOS}
    no_scenario = (set(story_vol1.NO_SCENARIO) | set(story_vol2.NO_SCENARIO) | set(story_vol3.NO_SCENARIO)
                   | set(NO_SCENARIO))
    return story_vol1.run(story, first, last, scenarios, no_scenario, story_vol3.VOLUME_ENDS)
