"""Prepare one MWCC view of the UTF-8 sources, preserving the original include paths."""
import re
import sys
from pathlib import Path


def escape(data, encoding):
    """MWCC reads bytes. Escape each character in the disc's code page, including multibyte trail bytes."""
    def encode(match):
        return ''.join(f'\\{byte:03o}' for byte in match[0].encode(encoding))

    lines = data.decode().split('\n')
    for index, line in enumerate(lines):
        if line.isascii():
            continue
        try:
            lines[index] = re.sub(r'[^\x00-\x7f]+', encode, line)
        except UnicodeEncodeError:
            # Let MWCC ignore other regions' alphabets only in inactive branches.
            lines[index] = f'#error Text outside the selected code page ({encoding})'
    return '\n'.join(lines).encode()


def prepare(version, root, paths):
    encoding = {'jp': 'cp932', 'kr': 'cp949'}.get(version, 'cp1252')
    directory = Path('build/mwcc')
    selected = set()
    for path in paths:
        if path.parts[0] not in ('src', 'include') or '..' in path.parts:
            raise ValueError(f'Unexpected source path: {path}')
        output = directory / path
        data = path.read_bytes()
        if version == 'jp' and root:
            data = data.replace(rb'#line 2 "C:\\CodeWarrior\\PS2 Support\\', rb'#line 2 "C:\\Program Files\\Metrowerks\\CodeWarrior\\PS2 Support\\')
        if 'source' in path.parts or 'system' in path.parts:
            if root:
                data = data.replace(rb'#line 2 "D:\\usr\\RpgUS\\prog\\', b'#line 2 "' + root.replace('\\', '\\\\').encode() + b'\\\\')
            if not data.isascii():
                data = escape(data, encoding)
        if not output.exists() or output.read_bytes() != data:
            output.parent.mkdir(exist_ok=True, parents=True)
            output.write_bytes(data)
        selected.add(output)
    # When an input is renamed, MWCC must not find its previous name.
    for folder in ('src', 'include'):
        for path in (directory / folder).rglob('*'):
            if path.is_file() and path not in selected:
                path.unlink()


if __name__ == '__main__':
    prepare(sys.argv[1], sys.argv[2], map(Path, sys.argv[3:]))
