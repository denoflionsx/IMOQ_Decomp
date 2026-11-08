#!/usr/bin/env python3
"""Install the pinned Linux toolchain and analysis tools."""
import hashlib
import io
import tarfile
from pathlib import Path
from urllib.request import urlopen

REFERENCE = 'https://raw.githubusercontent.com/parappadev/parappa2/45694de3b6ed8d8bb0514e27bcaf091198698faf/'
COMPILER = 'tools/toolchain/mwcps2-3.0.1-020123/mwccps2.exe'
COMPILER_URL = 'https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1-020123.tar.gz'
COMPILER_HASH = '488675890770ef9940a0db12ae2181e729bad55bccd8991e0d370754e4a021b8'
GCC_ROOT = 'tools/toolchain/ee-gcc2.9-991111'
GCC = GCC_ROOT + '/lib/gcc-lib/ee/2.9-ee-991111/cc1.exe'
GCC_CPP = GCC_ROOT + '/lib/gcc-lib/ee/2.9-ee-991111/cpp.exe'
GCC_URL = 'https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111.tar.gz'
GCC_HASH = '124f7c6870b7facbaecbc51f0b87c0aad46db5f6ed491c21638e1da991e45be5'
GCC_CPP_HASH = '8f282abc89a6d2281e87617a7de7ebb0edbdc8dbb02d3e0a9ecc5d4825146a19'
LINKER = 'tools/toolchain/mwldps2-2.4-001213/mwldps2.exe'
LINKER_URL = 'https://github.com/decompme/compilers/releases/download/compilers/mwcps2-2.4-001213.tar.gz'
LINKER_HASH = '9d161412e67bb96d3b0c6f75b89eb9ebc2b7601215cbd2565c6cb814c40e2737'
DIFF_URL = 'https://raw.githubusercontent.com/simonlindholm/asm-differ/0dd09af8f8008f1f880327cf0aca3b26d2562ea2/'
DTK_URL = 'https://raw.githubusercontent.com/encounter/decomp-toolkit/v1.8.4/'
FILES = [
    ('tools/bin/dtk', 'https://github.com/encounter/decomp-toolkit/releases/download/v1.8.4/dtk-linux-x86_64',
     '7c86b1994401bde0cad1d308e6c04cccb65e85453ccc5062ac12baab3b03d320'),
    ('tools/bin/dtk.LICENSE-MIT', DTK_URL + 'LICENSE-MIT',
     '544ffe9befaefa6b59ab1fdde58789069ba7c1b65432bdea273a16b2117909b7'),
    ('tools/bin/dtk.LICENSE-APACHE', DTK_URL + 'LICENSE-APACHE',
     'fd363f1eb5135402a2e66f4a6173e6eff06daabe79d150acd7c669d33b985b4e'),
    ('tools/bin/binutils.tar.gz', 'https://github.com/decompals/binutils-mips-ps2-decompals/releases/download/v0.10/binutils-mips-ps2-decompals-linux-x86-64.tar.gz',
     '9fe31ea3ee1a37536f9f0e2e12c668e7c3cb99e59f5154bd2f1fc4762473094c'),
    ('tools/bin/mwccgap.tar.gz', 'https://codeload.github.com/mkst/mwccgap/tar.gz/147598b36b198f267e80adbe04dd5804d070dbb3',
     '8f369a064ac417af40f17cc51956ea1cbb5e8f8f85a31e3130499eca7fa2d634'),
    ('tools/toolchain/wibo', 'https://github.com/decompals/wibo/releases/download/1.2.0/wibo-x86_64',
     '13f86a2d618f0dbe67179d349625345eabf9b46450295cb4c904e49f6aff85af'),
    ('tools/objdiff/objdiff-cli', 'https://github.com/encounter/objdiff/releases/download/v3.8.3/objdiff-cli-linux-x86_64',
     'e823ae932a56c68dcd86b68d12f2268c953e0c027402162c8a6dfa6a00d65008'),
    ('tools/objdiff/objdiff-cli.LICENSE', REFERENCE + 'tools/objdiff/objdiff-cli.LICENSE',
     '7505194d6b1d6168f2a4a1082843f8c1636f0bdd357baa21ed1de575f318a6d6'),
    ('tools/diff/diff.py', DIFF_URL + 'diff.py',
     '10b8b1f21fba9ffe4294ecf21dc67d14a41473d9ec3ebf0bb60a6d50955d3873'),
    ('tools/diff/LICENSE', DIFF_URL + 'LICENSE',
     '88d9b4eb60579c191ec391ca04c16130572d7eedc4a86daa58bf28c6e14c9bcd'),
]


def file_matches(path, expected):
    return path.is_file() and hashlib.sha256(path.read_bytes()).hexdigest() == expected


def download(url, expected):
    with urlopen(url, timeout=60) as response:
        data = response.read()
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError(f'SHA-256 mismatch: {url}')
    return data


def extract_changed(archive, directory, members=None):
    for member in archive.getmembers() if members is None else members:
        path = Path(directory, member.name)
        if member.isfile() and path.is_file() and path.read_bytes() == archive.extractfile(member).read():
            path.chmod(member.mode)
        elif not member.isdir() or not path.is_dir():
            archive.extract(member, directory, filter='data')


def main():
    if not Path('configure.py').is_file():
        raise SystemExit('Run from the repository root.')
    for executable, url, package_hash, expected, label in (
        (COMPILER, COMPILER_URL,
         '72d823d85943c92ca13378e93d56ac1870298ccbfda0ef8a2efb9650692e968c', COMPILER_HASH, 'MWCC 3.0.1'),
        (LINKER, LINKER_URL,
         '0ebe09436b4163c3a109b0431517281501d2de1bd5a0b049d33057710a943e3e', LINKER_HASH, 'MWLD 2.4'),
    ):
        path = Path(executable)
        if not file_matches(path, expected):
            print(f'Downloading {label}...')
            data = download(url, package_hash)
            path.parent.mkdir(parents=True, exist_ok=True)
            with tarfile.open(fileobj=io.BytesIO(data), mode='r:gz') as archive:
                extract_changed(archive, path.parent)
            if not file_matches(path, expected):
                raise ValueError(f'{label} executable checksum mismatch')
    gcc_tools = ((GCC, GCC_HASH), (GCC_CPP, GCC_CPP_HASH))
    if not all(file_matches(Path(path), expected) for path, expected in gcc_tools):
        print('Downloading EE GCC 2.9-ee-991111...')
        data = download(GCC_URL, '9ebbb042eb1e5d33d772293c5e9286a54dbec29865a3d7fbb398c97436f33583')
        with tarfile.open(fileobj=io.BytesIO(data), mode='r:gz') as archive:
            extract_changed(archive, GCC_ROOT)
        if not all(file_matches(Path(path), expected) for path, expected in gcc_tools):
            raise ValueError('EE GCC executable checksum mismatch')
    for name, url, expected in FILES:
        path = Path(name)
        if not file_matches(path, expected):
            print(f'Downloading {name}...')
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(download(url, expected))
        if path.name in ('wibo', 'objdiff-cli', 'dtk'):
            path.chmod(0o755)
    with tarfile.open('tools/bin/mwccgap.tar.gz') as archive:
        members = []
        for member in archive.getmembers():
            member.name = member.name.partition('/')[2]
            if member.isfile() and (member.name.startswith('mwccgap/') or member.name in ('mwccgap.py', 'LICENSE', 'README.md')):
                members.append(member)
        extract_changed(archive, 'tools/mwccgap', members)
    with tarfile.open('tools/bin/binutils.tar.gz') as archive:
        extract_changed(archive, 'tools/binutils')
    print('Tools ready.')


if __name__ == '__main__':
    main()
