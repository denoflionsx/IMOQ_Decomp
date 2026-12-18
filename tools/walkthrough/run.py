"""Play the IMOQ story and sidequests chronologically in PCSX2."""
import argparse
import json
import re
import sys
import time
from pathlib import Path

import mail
import pcsx2
import side_vol1
import side_vol2
import side_vol3
import side_vol4
import story_vol1
import story_vol2
import story_vol3
import story_vol4
from story_vol1 import Story, StoryError

MAIN = {**story_vol1.SCENARIOS, **story_vol2.SCENARIOS, **story_vol3.SCENARIOS, **story_vol4.SCENARIOS}
SIDE = {**side_vol1.SIDEQUESTS, **side_vol2.SIDEQUESTS, **side_vol3.SIDEQUESTS, **side_vol4.SIDEQUESTS}
# Wait out the desktop locks (mail 32, mails 35/36, news 28), the server shutdown
# and the opening sequences that temporarily remove member addresses.
QUESTS_RESUME_AFTER = {
    100: 102, 101: 102, 106: 108,
    200: 205, 201: 205, 202: 205, 203: 205, 204: 205,
    300: 304, 301: 304,
}
ENDINGS = {30: 31, 115: 116, 218: 219, 313: 314}
CONVERSIONS = {100, 200, 300}
# The return to Lia Fail starts G309. S264 also completes S361 without another visit.
AUTOMATIC = {309: (308, 6), 361: (264, 0)}


def route():
    for main, play in sorted(MAIN.items()):
        yield main, main, play
        for quest, (after, scenario) in sorted(SIDE.items()):
            if QUESTS_RESUME_AFTER.get(after, after) == main:
                yield quest, main, scenario


def event_tables():
    source = (pcsx2.ROOT / 'src/source/evtbl.cpp').read_text()
    events = {}
    for volume in range(4):
        for kind, offset in [('M', 0), ('S', 50)]:
            table = source.split(f'ccEvTbl eventTbl{kind}{volume + 1}[', 1)[1].split('};', 1)[0]
            for index, row in enumerate(re.findall(r'\{\s*(\w+),\s*(.*?)\s*\}', table)):
                if row[0] != '0':
                    events[volume * 100 + offset + index] = row[1].strip('"')
    planned = [group for group, _, _ in route()]
    expected = set(events) | CONVERSIONS
    covered = set(planned) | set(ENDINGS.values())
    if expected != covered or len(planned) != len(set(planned)) or not events:
        raise StoryError(f'Route differs from evtbl.cpp. Missing {sorted(expected - covered)}, extra {sorted(covered - expected)}')
    table = source.split('ccEvTbl eventTblM[', 1)[1].split('};', 1)[0]
    letters = {400 + index for index, row in enumerate(re.findall(r'\{\s*(\w+),', table)) if row != '0'}
    if letters != mail.THREADS.keys():
        raise StoryError(f'Mail groups differ from evtbl.cpp {sorted(letters ^ mail.THREADS.keys())}')
    return events


def check_flags(story, groups):
    missing = [group for group in sorted(groups) if not story.done(group)]
    if missing:
        raise StoryError(f'Missing event flags {missing}')


def run(story, args, events, report):
    start = time.monotonic()
    frames = story.hook['frames']
    loaded = {group for group in events.keys() | CONVERSIONS if story.done(group)} if args.resume else set()
    completed = set()
    for group, main, play in route():
        story.hook.deadline = time.monotonic() + 900 + story.slack
        side = group in SIDE
        name = f'{"S" if side else "G"}{group}'
        volume = main // 100 + 1
        finished = story_vol1.SCENARIO_DONE.get(group, lambda s: s.done(group))
        row = dict(id=group, volume=volume, event=events.get(group, 'Volume conversion'), status='running')
        report['route'].append(row)
        if group in loaded:
            row['status'] = 'loaded'
        else:
            print(f'Playing {name} {row["event"]}', flush=True)
            if finished(story):
                if group not in AUTOMATIC:
                    raise StoryError(f'{name} finished ahead of the walkthrough')
                row['status'] = 'automatic'
            else:
                if group in side_vol4.REQUIRES:
                    missing = side_vol4.missing_requirements(story, group)
                    if missing:
                        raise StoryError(f'{name} requires {missing}')
                town = story.last_town()
                play(story)
                story.until(f'{name} complete', lambda: finished(story), 120)
                if group not in (30, 115, 218) and group not in story_vol1.CONTINUES_IN_FIELD:
                    story.end_at_desktop()
                    if side:
                        story.return_to_town(town)
                    story.save(group)
                row['status'] = 'played'
            if story.hook['volume'] != volume:
                raise StoryError(f'{name} expected volume {volume}, got {story.hook["volume"]}')
            elapsed = time.monotonic() - start
            print(f'{name} {row["status"]} at {elapsed:.1f}s, {(story.hook["frames"] - frames) / elapsed:.0f} frames/s', flush=True)
        if group in AUTOMATIC:
            prerequisite, final_step = AUTOMATIC[group]
            if not story.done(prerequisite) or not story.step_done(group, final_step):
                raise StoryError(f'{name} missing prerequisite {prerequisite} or step {final_step}')
        row['flags'] = hex(story.word(group))
        completed.add(group)
        if group in ENDINGS:
            ending = ENDINGS[group]
            check_flags(story, [ending])
            completed.add(ending)
            row['ending'] = ending
        # G3's last tutorial step runs in the field. G4 marks it complete in the dungeon.
        if group == 4 or group in CONVERSIONS or group in ENDINGS:
            check_flags(story, completed)
        if group in CONVERSIONS and group not in loaded:
            if story.save_byte(story_vol1.CLEAR_FLAG) != volume - 1:
                raise StoryError(f'Incorrect clear count at volume {volume}')
        if group == args.until and group != 317:
            report['status'] = 'partial'
            return
    check_flags(story, events.keys() | CONVERSIONS)
    if story.save_byte(story_vol1.CLEAR_FLAG) != 4 or story.hook['volume'] != 4:
        raise StoryError('Expected all four clears in Quarantine')
    report['story'] = 'passed'
    if args.until == 317:
        report['status'] = 'partial'
        return
    story.hook.deadline = time.monotonic() + 3600
    mail.play(story, report)
    check_flags(story, events.keys() | CONVERSIONS | mail.THREADS.keys())
    report['status'] = 'reloading'


def verify_reload(args, events, report):
    args.resume = True
    with pcsx2.launch(args) as (hook, addresses):
        story = Story(hook, addresses, args)
        if story.save_byte(story_vol1.CLEAR_FLAG) != 4 or hook['volume'] != 4:
            raise StoryError('The final card did not reload all four clears')
        expected = events.keys() | CONVERSIONS | mail.THREADS.keys()
        pending = [group for group in sorted(expected) if not story.word(group) & story_vol1.COMPLETE]
        if pending:
            raise StoryError(f'Missing finalized flags on reload {pending}')
        report['verified_on_reload'] = sorted(expected)
    report['status'] = 'passed'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--pcsx2', type=Path, help='path to the Windows pcsx2-qt.exe')
    parser.add_argument('--bios', type=Path, help='BIOS file (defaults to the portable configuration)')
    parser.add_argument('--resume', action='store_true', help='load the last test card')
    parser.add_argument('--play-streams', action='store_true', help='play video streams')
    parser.add_argument('--all-portals', action='store_true', help='also fight optional encounters')
    parser.add_argument('--until', type=int, metavar='GROUP', help='stop after a main event or sidequest')
    parser.add_argument('--check', action='store_true', help='check event coverage without launching PCSX2')
    args = parser.parse_args()
    events = event_tables()
    print(f'{len(events) - len(SIDE)} story events, {len(SIDE)} sidequests, {len(CONVERSIONS)} conversions, {len(mail.THREADS)} mail threads')
    if args.check:
        return 0
    if not args.pcsx2:
        parser.error('specify --pcsx2')
    if args.until is not None and args.until not in MAIN and args.until not in SIDE:
        parser.error(f'no scenario for group {args.until}')
    start = time.monotonic()
    report = dict(status='running', route=[], mail=[])
    result = pcsx2.OUTPUT / 'report.json'
    pcsx2.OUTPUT.mkdir(parents=True, exist_ok=True)
    try:
        with pcsx2.launch(args) as (hook, addresses):
            story = Story(hook, addresses, args)
            try:
                run(story, args, events, report)
            except (StoryError, RuntimeError) as error:
                group = report.get('current_mail') or report['route'][-1]['id']
                state = {key: hook[key] for key in ('volume', 'scene', 'sceneSerial', 'frames', 'menuId', 'playerReady')}
                report['state'] = state
                raise StoryError(f'Group {group} (flags {story.word(group):#x}, {state}) {error}') from error
        if report['status'] == 'reloading':
            print('Checking the final card in a fresh PCSX2 process', flush=True)
            verify_reload(args, events, report)
    except (OSError, RuntimeError, StoryError) as error:
        report.update(status='failed', error=str(error))
        print(error, file=sys.stderr)
        return 1
    finally:
        report['elapsed_seconds'] = round(time.monotonic() - start, 2)
        result.write_text(json.dumps(report, indent=2) + '\n')
    print(f'{report["status"]} - {result}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
