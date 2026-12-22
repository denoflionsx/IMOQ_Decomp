"""Build the language banks and bind retail text to the existing IMOQ tables."""
import codecs
import hashlib
import json
import re
from pathlib import Path

from .build_iso import parse_iso9660_files
from .discs import DISCS, PROGRAMS
from .language_art import append_artwork
from .language_credits import credits
from .language_fonts import GLYPH_BYTES, Fonts


CONFIG = Path('config/languages')
BUILD = Path('build/languages')
BANK = 'build/DATA/LANG.BIN'
LANGUAGES = ('us', 'pal', 'french', 'german', 'italian', 'spanish', 'jp', 'kr')
NAMES = ('English (US)', 'English (PAL)', 'Français', 'Deutsch', 'Italiano', 'Español', '日本語', '한국어')
CODECS = {'jp': 'cp932', 'kr': 'cp949'}
STRING = r'"(?:[^"\\]|\\.)*"'
TOKENS = re.compile(r'//[^\n]*|/\*.*?\*/|;|' + STRING + r'(?:\s*' + STRING + r')*', re.S)
DECLARATION = re.compile(r'^[\w* ]+ (\w+)\s*(?:\[[^;\n]*?\]\s*)*=\s*', re.M)


def us_executable():
    path = Path('iso/SLUS_205.64')
    return path if path.is_file() else Path('quarantine.iso')


def language_names(sets):
    names = [lang for lang in LANGUAGES if ('pal' if lang in LANGUAGES[1:6] else lang) in sets]
    if names == ['jp', 'kr']:
        names.reverse()
    return names


def sources():
    inputs = {Path('include/source', name + '_text.inc'): None for name in ('bbsmsgP', 'mailtblp')}
    for manifest in sorted(CONFIG.glob('*.tsv')):
        name = manifest.stem
        if name == 'discs':
            continue
        path = Path('include/source', 'namemsg.h' if name == 'namemsg' else name + '_text.inc')
        if not path.is_file():
            path = Path('src/source', name + '.cpp')
        inputs[path] = manifest
    return inputs


def read_images(sets):
    if not sets:
        path = us_executable()
        data = parse_iso9660_files(path)['SLUS_205.64'].read() if path.suffix == '.iso' else path.read_bytes()
        return {'us': {'4m': data}}, {}

    files = {row['disc_bytes']: parse_iso9660_files(Path(path)) for region, paths in sets.items()
             for row, path in zip(PROGRAMS[region], paths, strict=True)}
    images = {lang: {} for lang in language_names(sets)}
    for row in DISCS:
        size = row['disc_bytes']
        if size not in files:
            continue
        path = row['path']
        source = files[size][path]
        data = source.read()
        if hashlib.sha1(data).hexdigest() != row['sha1']:
            raise ValueError(f'{source.iso_path} contains an unsupported {path}')
        images[row['language']][row['volume'] + row['bank']] = data
    artwork = {lang: [files[row['disc_bytes']] for row in PROGRAMS.get(lang, PROGRAMS['pal'])] for lang in images}
    return images, artwork


def extract(images, language, reference):
    if reference == '-':
        return b''
    if reference.startswith('!'):
        return reference[1:].replace(r'\0', '\0').replace(r'\n', '\n').encode(CODECS.get(language, 'cp1252'))
    lines = []
    for location in reference.split('+'):
        data = images[language][location[:2]]
        offset, _, length = location[2:].partition(':')
        start = int(offset, 16)
        end = start + int(length) if length else data.index(0, start)
        if data[end]:
            raise ValueError(f'Unterminated {language} string at {location}')
        lines.append(data[start:end])
    return b'\0'.join(lines)


def declarations(manifest):
    rows = iter(manifest.read_text(encoding='utf-8').splitlines())
    if next(rows).split('\t') != ['index', *LANGUAGES[1:]]:
        raise ValueError(f'Wrong language order in {manifest}')
    tables = {}
    for row in rows:
        key, *values = row.split('\t')
        if not key.isdecimal():
            entries = {}
            tables[key] = (int(values[0]), entries)
        else:
            entries[int(key)] = dict(zip(LANGUAGES[1:], values, strict=True))
    return tables


def literal(token):
    return b''.join(codecs.escape_decode(s[1:-1].encode())[0] for s in re.findall(STRING, token))


def menu_cells(name, text, original, language):
    # Repack the retail rows that the US menus index in 16-byte steps.
    codec = CODECS[language]
    if name == 'equipChangeStr' and language == 'jp':
        # Equipped and available items each occupy two independently positioned cells.
        return b''.join(text[a:b].decode(codec).rstrip().encode(codec).ljust(16) for a, b in ((0, 12), (12, 36), (36, 46), (46, 72)))

    width = 12 if name == 'gtHackStr' else 18
    lines = []
    for row, base in zip(text.split(b'\0'), original.split(b'\0')):
        if len(base) % 16 or len(row) < width or not base:
            lines.append(row)
            continue
        cells = []
        for index in range(len(base) // 16):
            cell = row[width * index:width * (index + 1)]
            if cell:
                cell = cell.decode(codec).rstrip().encode(codec)
            else:
                cell = base[16 * index:16 * (index + 1)]
            if len(cell) > 16:
                if name == 'statusMenuStr' and len(base) == 16:
                    return text
                raise ValueError(f'Overlong {language} menu row in {name}')
            cells.append(cell.ljust(16))
        lines.append(b''.join(cells))
    return b'\0'.join(lines)


def item_formats(language, text):
    if b'%' in text:
        raise ValueError(f'Unexpected {language} item format')
    parts = text.split(b'\0')
    if language in CODECS:
        parts[9:] = [parts[0], parts[9], parts[5], parts[10]]
    elif language == 'german':
        parts[4:6] = [b' wurde aufgegeben.', b' wurde weggeworfen.']
        parts[10:] = [b' aufgeben?', b' wegwerfen und', b' einpacken?']

    # The member address uses the acquisition text on a separate line.
    parts.append(parts[0].removesuffix(b'\xa1'))
    if language in ('french', 'german', 'spanish'):
        parts[6] = b'#Y' + parts[6] + (b'%s!' if language == 'spanish' else b'%s')
    else:
        parts[6] = b'#Y%s' + parts[6]

    for line, ending in ((0, b'!'), (1, b'.'), (4, b'.'), (5, b''), (9, b'!'), (10, b'?'), (11, b''), (12, b'?')):
        if language in CODECS:
            parts[line] = b'#G%s' + parts[line]
        elif language == 'german' and line in (4, 5, 10, 11, 12):
            parts[line] = b'#G%s#W' + parts[line]
        else:
            parts[line] += b'#G%s#W' + ending
    return b'\0'.join(parts)


def menu_format(name, index, language, text):
    # Some translations supply a printf format, others store its parts separately.
    if name == 'getItemMenuStr':
        return item_formats(language, text)
    if name == 'itemCompleteMenuHelp' and index:
        lines = text.split(b'\0')
        if b'%' not in text:
            if index == 3:
                lines[0] += b'%d'
                lines[1] = lines[1] + b'%d' if language in CODECS else b'%d' + lines[1]
            elif language in CODECS:
                lines = [lines[0] + b'%d' + lines[1], lines[2]]
            else:
                lines[0] = b'%d' + lines[0]
        text = b'\0'.join(lines).replace(b'%i', b'%d')
        if text.replace(b'%d', b'').count(b'%') or text.count(b'%d') != (2 if index == 3 else 1):
            raise ValueError(f'Invalid {language} item count format')
    elif not index and name in ('getSkillMenuStr', 'partyInMenuInfo', 'partyOutMenuInfo'):
        if language != 'german':
            if name == 'getSkillMenuStr':
                text = b'#Y%s' + text if language in CODECS else text + (b'%s#W' if language == 'spanish' else b'%s#W!')
            else:
                text = b'%s' + text if language in CODECS else text.replace(b'\0', b'%s', 1)
        if text.count(b'%') != 1 or b'%s' not in text:
            raise ValueError(f'Invalid {language} format in {name}')
    return text


class Banks:
    def __init__(self, images):
        self.images = images
        self.languages = list(images)
        fonts = {lang: images[lang]['4m'] for lang in ('us', 'pal', 'jp', 'kr') if lang in images}
        self.fonts = Fonts(fonts)
        self.banks = {language: bytearray() for language in self.languages}
        self.offsets = {}

    def translate(self, name, base, language, ref):
        if ref == '.':
            return base
        text = extract(self.images, language, ref)
        if language != 'jp':
            text = text.replace(b'\\0', b'\0')
        elif name == 'pcMsg25_26':
            text = text.replace(b'0', b'\0')  # Literal zero at the second line break.
        if name.startswith('saveSysMsg'):
            text = text.replace(b'683', b'701')
            if language in CODECS:
                codec = CODECS[language]
                text = text.replace('６８３'.encode(codec), '７０１'.encode(codec))
        if name == 'tradeMenuStr' and language in CODECS:
            text = base[:24] + text[18:34]
        if name == 'statusBeffStr' and language in CODECS:
            description, label = text.rsplit(b'\0', 1)
            text = description + b'\0\0' + label
        if name == 'dialogPgRace' and language == 'italian':
            text = text[:8].ljust(16) + text[8:].ljust(16)
        if name.endswith('Messages') and re.search(rb'#(?![01ab])', text):
            raise ValueError(f'Invalid {language} chat substitution in {name}')
        if language in CODECS and name in FIXED_MENUS:
            text = menu_cells(name, text, base, language)
        text = self.fonts.encode(language, text).replace(b'\v', b'\0')
        if language in CODECS:
            self.fonts.remember(language, text)
        return text

    def add(self, name, index, base, refs):
        values = tuple(menu_format(name, index, lang, self.translate(name, base, lang, refs.get(lang, '.')).rstrip(b'\0')) for lang in self.languages)
        if values not in self.offsets:
            self.offsets[values] = len(self.banks[self.languages[0]]) + 1
            size = max(map(len, values)) + 5
            for bank, value in zip(self.banks.values(), values):
                bank.append(value.count(b'\0') + 1)
                bank.extend(value.ljust(size, b'\0'))
        return self.offsets[values]

    def localize(self, path, manifest):
        tables = declarations(manifest) if manifest else {}
        source = path.read_text(encoding='utf-8')
        output = ['#include "imoq/language.h"\n']
        position = 0
        for decl in DECLARATION.finditer(source):
            name = decl[1]
            parody = 'jp' in self.images and (name.startswith(('evMsg', 'strMsg', 'out_strMsg', 'str0710mes')) and name.endswith('p')
                                              or name in ('bbsMsgTblP', 'bbsThreadTblP', 'ReMailp', 'MailTblp'))
            if name not in tables and not parody:
                continue
            count, entries = tables.pop(name, (None, {}))
            index = 0
            for token in TOKENS.finditer(source, decl.end()):
                if token[0] == ';':
                    break
                if not token[0].startswith('"'):
                    continue
                refs = entries.pop(index, None)
                index += 1
                if not refs and not parody:
                    continue
                raw = literal(token[0])
                if parody:
                    encoded = self.fonts.encode('jp', raw)
                    self.fonts.remember('shared', encoded)
                    if encoded == raw:
                        continue
                    replacement = '"' + ''.join(f'\\x{c:02x}' for c in encoded) + '"'
                else:
                    offset = self.add(name, index - 1, raw, refs)
                    replacement = f'(imoq::gText + {offset})'
                output.extend((source[position:token.start()], replacement))
                position = token.end()
            if entries or count is not None and count != index:
                raise ValueError(f'{path} no longer matches {manifest} for {name} ({index} vs {count})')
        if tables:
            raise ValueError(f'Missing tables in {path}: {list(tables)}')
        output.append(source[position:])
        return ''.join(output)

    def write(self, artwork):
        names = []
        keyboards = []
        for key, keys in self.fonts.keyboards.items():
            if key in self.languages:
                escaped = ''.join(f'\\x{code:02x}' for code in keys)
                keyboards.append(f'static const char keys_{key}[] = "{escaped}";\n')
        for language in self.languages:
            index = LANGUAGES.index(language)
            name = self.fonts.encode(language, NAMES[index].encode(CODECS.get(language, 'cp1252')))
            if language in CODECS:
                self.fonts.remember('shared', name)
            escaped = ''.join(f'\\x{code:02x}' for code in name)
            key = language if language in CODECS else 'pal'
            keyboard = 'nullptr, 1'
            if language != 'us':
                keyboard = f'keys_{key}, {1 + len(self.fonts.keyboards[key]) // 180}'
            names.append(f'    {{ {index}, "{escaped}", {keyboard} }},\n')

        text_size = (len(self.banks[self.languages[0]]) + 3) & ~3
        banks = [data.ljust(text_size, b'\0') + self.fonts.resident(lang) for lang, data in self.banks.items()]
        size = (max(map(len, banks)) + 2047) & ~2047
        banks = [bank.ljust(size, b'\0') for bank in banks]
        data = bytearray().join(banks)
        keyboard_sector = len(data) // 2048
        data.extend(self.fonts.pixels[256 * GLYPH_BYTES:])
        data.extend(bytes(-len(data) % 2048))
        keyboard_sectors = len(data) // 2048 - keyboard_sector
        records, files = append_artwork(data, artwork)
        write(Path(BANK), data)
        write(BUILD / 'languages.inc', f'constexpr int kTextBytes = {text_size};\nconstexpr int kBankSize = {size};\n'
              f'constexpr int kLanguageBytes = {len(data)};\nconstexpr int kGlyphCount = {len(self.fonts.glyphs)};\n'
              f'constexpr int kKeyboardSector = {keyboard_sector};\nconstexpr int kKeyboardSectors = {keyboard_sectors};\n'
              + ''.join(keyboards) + 'static const Language sLanguages[] = {\n' + ''.join(names) + '};\n'
              'static const LocalFile sFiles[] = {\n' + ''.join(files) + '    {},\n};\n'
              'static const Artwork sArtwork[] = {\n' + ''.join(records) + '    {},\n};\n')
        assembly = []
        for symbol, section, data in [('gText', 'data', banks[0]), ('gGlyphs', 'rodata', self.fonts.pixels[:256 * GLYPH_BYTES])]:
            path = BUILD / (symbol + '.bin')
            write(path, data)
            assembly.append(f'.section .{section}\n.balign 64\n.globl {symbol}\n{symbol}:\n.incbin "{path.as_posix()}"\n')
        write(BUILD / 'languages.s', ''.join(assembly))
        print(f'{len(self.languages)} languages, {size} bytes per bank, {len(self.fonts.glyphs)} double-byte glyphs')


FIXED_MENUS = {
    'ctrlMenuStr', 'soundMenuStr', 'ctrlMenuStrCam', 'ctrlMenuStrMov',
    'dialogDefault', 'dialogOnOff', 'dialogVoice', 'chatMenuTag', 'skillMenuTag',
    'itemMenuTag', 'impItemMenuTag', 'statusMenuStr', 'equipChangeStr', 'fountainMenuStr',
    'breedingMenuStr', 'shopStr', 'recordMenuStr', 'gtNewStr0', 'gtHackStr', 'pgRaceStatusStr',
    'itemCompleteMenuStr', 'itemCompleteMenuTag',
}


def write(path, content):
    data = content.encode('utf-8') if isinstance(content, str) else content
    if not path.exists() or path.read_bytes() != data:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)


def main():
    discs = json.loads((BUILD / 'discs.json').read_text(encoding='utf-8'))
    images, artwork = read_images(discs)
    banks = Banks(images)
    for path, manifest in sources().items():
        write(BUILD / path, banks.localize(path, manifest))
    pages, scroll = credits(images, banks.fonts, LANGUAGES)
    write(BUILD / 'credits.inc', pages)
    write(BUILD / 'credits4.inc', scroll)
    banks.write(artwork)


if __name__ == '__main__':
    main()
