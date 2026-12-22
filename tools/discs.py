"""Select complete sets and identify the retail files used by the build."""
import csv
import json
from pathlib import Path


REGIONS = ('us', 'pal', 'kr', 'jp')
GAMES = ('infection', 'mutation', 'outbreak', 'quarantine')
CATALOG = Path(__file__).resolve().parents[1] / 'config/languages/discs.tsv'
DISCS = list(csv.DictReader(CATALOG.read_text(encoding='utf-8').splitlines(), delimiter='\t'))
PROGRAMS = {region: [row for row in DISCS if row['language'] == region and row['bank'] == 'm'] for region in REGIONS}

# Volumes and filenames in ccCdvd::fpStreamP order.
STREAMS = {
    'us': ((4, 'STRCMNE'), (4, 'STR1E'), (4, 'STR2E'), (3, 'STR3E'), (4, 'STR4E'), (4, 'STRSUBE')),
    'pal': ((4, 'STRCMN'), (1, 'STR1USJP'), (2, 'STR2USJP'), (3, 'STR3USJP'), (4, 'STR4USJP'), (4, 'STRSUB')),
    'kr': ((4, 'STRCMN'), (1, 'STR1E'), (2, 'STR2USJP'), (3, 'STR3USJP'), (4, 'STR4USJP'), (4, 'STRSUB'), (4, 'STRKR')),
    'jp': ((4, 'STRCMN'), (4, 'STR1'), (4, 'STR2'), (4, 'STR3'), (4, 'STR4'), (4, 'STRSUB')),
}


def stream_banks(region):
    return [(GAMES[volume - 1], f'STREAM/{name}.BIN') for volume, name in STREAMS[region]]


def discover(root, requested=None):
    files = {str(path.stat().st_size): path.name for path in root.iterdir() if path.suffix.lower() == '.iso' and path.is_file()}
    selected = {}
    for region in REGIONS:
        if requested and region not in requested:
            continue
        paths = [files.get(row['disc_bytes']) for row in PROGRAMS[region]]
        if all(paths):
            selected[region] = paths
        elif requested:
            missing = ', '.join(game for game, path in zip(GAMES, paths, strict=True) if not path)
            raise SystemExit(f'Missing {region.upper()} discs for {missing}')
        elif any(paths):
            print(f'Skipping incomplete {region.upper()} set ({sum(map(bool, paths))}/4)')
    return selected


def configured(root, build):
    path = build / 'languages/discs.json'
    sets = json.loads(path.read_text(encoding='utf-8')) if path.exists() else discover(root)
    if not sets:
        raise FileNotFoundError('Run configure.py with one complete four-disc set (US, PAL, JP or KR).')
    return next(iter(sets.items()))
