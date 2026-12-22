"""Read native staff-roll pages and the scrolling Quarantine credits."""
import csv
import re
import struct
from pathlib import Path


def credit_text(fonts, language, data, offset, width):
    raw = data[offset:data.index(0, offset)].replace(b'\x81@', b'  ')
    text = fonts.encode(language, raw).rstrip(b' ') or b' '
    # Keep both columns inside the 512-pixel frame.
    while len(text) > width:
        gap = max(re.findall(b' +', text), key=len, default=b'')
        if not gap or len(gap) == 1 and not text.startswith(b' '):
            raise ValueError(f'Overlong {language} credit at {offset:#x}')
        text = text.replace(gap, gap[1:], 1)
    fonts.remember(language, text)
    return '"' + ''.join(f'\\x{code:02x}' for code in text) + '"'


def credits(images, fonts, languages):
    pages = []
    scroll = []
    tables = {}

    def table(output, kind, rows):
        key = kind, tuple(rows)
        if key not in tables:
            name = f'sCredits{len(tables)}'
            output.append(f'static {kind} {name}[] = {{\n' + ''.join(rows) + '};\n')
            tables[key] = name
        return tables[key]

    groups = {lang: [] for lang in languages}
    endings = {lang: [] for lang in languages}
    if 'us' in images:
        groups['us'] = ['g_srDataGrpVol1', 'g_srDataGrpVol2', 'g_srDataGrp']
        endings['us'] = ['stfRoll4Credits', 'stfRoll4EndMsg']

    with Path('config/language_credits.tsv').open(encoding='utf-8') as file:
        for row in csv.DictReader(file, delimiter='\t'):
            lang = row['language']
            if lang not in images:
                continue
            data = images[lang][row['bank']]
            start = int(row['offset'], 16)
            base = int(row['base'], 16)
            if row['ending']:
                for offset in (start, int(row['ending'], 16)):
                    lines = []
                    for position in range(offset, len(data), 12):
                        x, y, pointer = struct.unpack_from('<ffI', data, position)
                        if not pointer:
                            break
                        text = credit_text(fonts, lang, data, pointer - base, 50)
                        lines.append(f'    {{ {x:g}, {y:g}, {text} }},\n')
                    lines.append('    { -1, -1, nullptr },\n')
                    endings[lang].append(table(scroll, 'StfRoll4Text', lines))
                continue

            volume = []
            for position in range(start, len(data), 12):
                pointer, count, background = struct.unpack_from('<III', data, position)
                if not background:
                    break
                offset = background - base
                texture = data[offset:data.index(0, offset)].decode('ascii')
                name = 'nullptr'
                if pointer:
                    offset = pointer - base
                    lines = []
                    for x, y, string in struct.iter_unpack('<iiI', data[offset:offset + count * 12]):
                        text = credit_text(fonts, lang, data, string - base, 41)
                        lines.append(f'    {{ {x}, {y}, {text} }},\n')
                    name = table(pages, 'ccSRData', lines)
                volume.append(f'    {{ {name}, {count}, "{texture}" }},\n')
            volume.append('    {},\n')
            groups[lang].append(table(pages, 'ccSRDataGrp', volume))

    for output, kind, name, rows, count in ((pages, 'ccSRDataGrp', 'gCreditPages', groups, 3), (scroll, 'StfRoll4Text', 'gClosingCredits', endings, 2)):
        output.append(f'{kind}* const {name}[][{count}] = {{\n')
        for lang in languages:
            output.append('    { ' + ', '.join(rows[lang]) + ' },\n')
        output.append('};\n')
    return ''.join(pages), ''.join(scroll)
