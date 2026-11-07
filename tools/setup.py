#!/usr/bin/env python3
"""Install the pinned toolchain and tools."""
import hashlib
import io
import os
import shutil
import subprocess
import sys
import tarfile
import tempfile
from pathlib import Path
from urllib.request import urlopen

REFERENCE = 'https://raw.githubusercontent.com/parappadev/parappa2/45694de3b6ed8d8bb0514e27bcaf091198698faf/'
GCC_296_FRONTENDS = (
    'https://archive.org/download/ps2_sdks/SCE%20Tool-Libs%202.4.2%20-%20DTL-S2324_broken.zip/'
    'SCE%20Tool-Libs%202.4.2%20-%20DTL-S2324/tool_chain/tool_chain-2.96-ee-001003-1/'
    'sce/ee/gcc/lib/gcc-lib/ee/2.96-ee-001003/'
)
MWCC_TOOLCHAINS = {
    '3.0.1': {
        'compiler': 'tools/toolchain/mwcps2-3.0.1-020123/mwccps2.exe',
        'url': 'https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1-020123.tar.gz',
        'archive_hash': '72d823d85943c92ca13378e93d56ac1870298ccbfda0ef8a2efb9650692e968c',
        'compiler_hash': '488675890770ef9940a0db12ae2181e729bad55bccd8991e0d370754e4a021b8',
        # What compiles: the same exe with mwccps2-recomp's extensions merged in.
        'recomp': 'tools/toolchain/mwcps2-3.0.1-020123/recomp/mwccps2.exe',
    },
    '3.0': {
        'compiler': 'tools/toolchain/mwcps2-3.0-011126/mwccps2.exe',
        'url': 'https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0-011126.tar.gz',
        'archive_hash': 'b83fef398fd765aaeb48576dae0fa0751bf9c1496036d0d878e7a2a0e71c2a7f',
        'compiler_hash': '0e16a5d6205101f840f85c02664f21cd63b39a0dec2dff417b3a61b4477f0e00',
    },
}
GCC_SUPPORT_LIBRARY = 'tools/toolchain/ee-gcc2.96-support/libgcc.a'
GCC_SUPPORT_LIBRARY_HASH = 'ed2c63351ed9516907875ef8ef16c15503cd6ae5b844a6f3641a003ef06ca7a2'
GCC_TOOLCHAINS = {
    '2.96': {
        'cpp_defines': ['__GNUC__=2', '__GNUC_MINOR__=96', '__GNUC_PATCHLEVEL__=0'],
        'root': 'tools/toolchain/ee-gcc2.96',
        'assembler': 'tools/toolchain/ee-gcc2.96/ee/bin/as',
        'assembler_hash': 'b8cfdb6ecb6931642914020f92a62e653378f57230eed4895f69afa050d47b5e',
        'compiler': 'tools/toolchain/ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003/cc1',
        'cpp': 'tools/toolchain/ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003/cpp0',
        'frontend_url': GCC_296_FRONTENDS,
        'url': 'https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz',
        'archive_hash': '0590d2ca9da8f5903889d66761220d14b47a8d14ba987ca53db84a1650a1fd0a',
        'compiler_hash': '8d3c3452c64c06d592c6f988e8575da153c346c1a4e889a063cb9c96db55c6c8',
        'cpp_hash': 'ceca222329e6ebf32401898d9ed003bcbb060a6f531ab5678fc119bfa3d2ae68',
    },
    '2.9-dtls13010': {
        'cpp_defines': ['__GNUC__=2', '__GNUC_MINOR__=9'],
        'root': 'tools/toolchain/ee-gcc2.9-dtls13010',
        'assembler': 'tools/toolchain/ee-gcc2.9-dtls13010/ee/bin/as',
        'assembler_hash': '8690a5090a0c8f2ccb8e6ebe9d60131ed1f2214ab22962758a90fc4abcbeebbf',
        'compiler': 'tools/toolchain/ee-gcc2.9-dtls13010/lib/gcc-lib/ee/2.9-ee-991111-01/cc1',
        'compiler_hash': 'eb3608a32d9dfe42a033435d890c604095dff4ee8bb49c6c84e839fb82fa40d0',
        'cpp': 'tools/toolchain/ee-gcc2.9-dtls13010/lib/gcc-lib/ee/2.9-ee-991111-01/cpp',
        'cpp_hash': 'eb3608a32d9dfe42a033435d890c604095dff4ee8bb49c6c84e839fb82fa40d0',
        'url': 'https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111-01-dtls13010.tar.gz',
        'archive_hash': '3ab52a7ea962100f2a7df3e04d3e7a758aad669eb365251682e769b755d9d586',
        'support_hashes': {
            'ee/bin/as.bin': 'cb909465e826106e8ad11f11bb201476a0b64a5012829cd2a440ca3eaf732a03',
            'lib/gcc-lib/ee/2.9-ee-991111-01/cc1.bin': '67ccdce560770320a438d3a90d3bf1c3f5af7df27820dfb4b616b24840fa6c55',
            'lib/gcc-lib/ee/2.9-ee-991111-01/cpp.bin': 'e71400405b2aa36f2dfb345d323e3bf9afab29091d567f5df5c1173dac98f822',
            'lib/ld-2.3.6.so': 'd5a16aee4a04db7fa27a5c071a0bef62002ee679bf5ecce51e383003cf840fd8',
            'lib/libc.so.6': '7b091aee7173e3a7cbddc6630fa6b0d0106944b5618b0b27c2c058ea9c3d92eb',
        },
    },
    '2.9-991111': {
        'cpp_defines': ['__GNUC__=2', '__GNUC_MINOR__=9'],
        'root': 'tools/toolchain/ee-gcc2.9-991111',
        'assembler': 'tools/toolchain/ee-gcc2.9-991111/ee/bin/as',
        'assembler_hash': '82e98546816d6d97ede5cda29deff86bb0c93b9fa456dd6a50520475bee39ff3',
        'compiler': 'tools/toolchain/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111/cc1',
        'compiler_hash': '548c962776e6d01ea0e83a08dc8ea99b87eb7b77bcfd2350d5bce7dc9395398d',
        'cpp': 'tools/toolchain/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111/cpp',
        'cpp_hash': '260a2ae5d55d223539be9f4a09a9890a1bc12bcdccf50e015d95e581089df499',
        'url': 'https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111.tar.xz',
        'archive_hash': '99cb5db603cd985b50fc6851157020ad69489f2227309ccf825bd43ac7bc19dd',
    },
}
MW_ASSEMBLER = str(Path(MWCC_TOOLCHAINS['3.0.1']['compiler']).with_name('asm_r5900_elf.exe'))
MW_ASSEMBLER_HASH = '0553857c9391ba6f550c846869d1b7491c5c13c72e12812d75d59fe54d4316fb'
# The extensions: debug records take file names from `#line`; `#pragma stale_hascall` is obeyed.
RECOMP_URL = 'https://github.com/denoflionsx/mwccps2-recomp.git'
RECOMP_COMMIT = '59ab403e3bb18fcb63f47d577abcb7e068e66cb7'
RECOMP_ROOT = 'tools/toolchain/mwccps2-recomp'
# Stale hascall bytes read as clear unless a `#pragma stale_hascall` says otherwise.
RECOMP_ENVIRONMENT = 'MWRECOMP_EXT=line_path,stale_hascall,name_counter\nMWRECOMP_HASCALL=off\n'
LINKER = 'tools/toolchain/mwldps2-2.4-001213/mwldps2.exe'
LINKER_URL = 'https://github.com/decompme/compilers/releases/download/compilers/mwcps2-2.4-001213.tar.gz'
LINKER_HASH = '9d161412e67bb96d3b0c6f75b89eb9ebc2b7601215cbd2565c6cb814c40e2737'
JANUARY_LINKER = 'tools/toolchain/mwldps2-3.0.1-020115/mwldps2.exe'
JANUARY_LINKER_HASH = '4bb045bef33563885cdf6e996d1da57acedc815200b6a31978afd57938a07fca'
# The SDK's VU assembler, as parappa2 ships it; it runs on the DTL-S13010 package's loader.
DVP_ASSEMBLER = 'tools/toolchain/ee-gcc2.9-dtls13010/bin/ee-dvp-as'
# The disc's gzip members were made with GNU gzip -6; 1.2.4 reproduces all of them, later versions do not.
GZIP = 'tools/bin/gzip-1.2.4'
GZIP_URL = 'https://ftp.gnu.org/gnu/gzip/gzip-1.2.4.tar.gz'
GZIP_HASH = '1ca41818a23c9c59ef1d5e1d00c0d5eaa2285d931c0fb059637d7c0cc02ad967'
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
    (DVP_ASSEMBLER, REFERENCE + 'tools/toolchain/ee-gcc29/bin/ee-dvp-as',
     '56207e4adb2723fbad10d5c55d1787a842b90deb590d0eb3c204118a2d167ecd'),
    (DVP_ASSEMBLER + '.bin', REFERENCE + 'tools/toolchain/ee-gcc29/bin/ee-dvp-as.bin',
     '86bb0735236f462f218e3a97476d35e048d61afb79ba5006db0b2edfefdc0df9'),
]


def file_matches(path, expected):
    return path.is_file() and hashlib.sha256(path.read_bytes()).hexdigest() == expected


def compiler_matches(path, profile):
    """The pinned compiler, or the recomp build that setup stamped."""
    if str(path) != profile.get('recomp'):
        return file_matches(path, profile['compiler_hash'])
    stamp = path.with_suffix('.stamp')
    settings = path.parent / 'mwrecomp.env'
    return (stamp.is_file() and path.is_file() and stamp.read_text().split()[1:] == [hashlib.sha256(path.read_bytes()).hexdigest()]
            and settings.is_file() and settings.read_text() == RECOMP_ENVIRONMENT)


def build_recomp(profile):
    """Merge the recomp's extensions into a copy of the compiler. MWCCPS2_RECOMP names a checkout to
    build from instead of the pinned commit."""
    exe = Path(profile['recomp'])
    stamp = exe.with_suffix('.stamp')
    source = os.environ.get('MWCCPS2_RECOMP')
    wanted = 'local' if source else RECOMP_COMMIT
    if not source and compiler_matches(exe, profile) and stamp.read_text().split()[0] == wanted:
        return
    if not source:
        source = RECOMP_ROOT
        url = os.environ.get('MWCCPS2_RECOMP_URL', RECOMP_URL)
        if not Path(source, '.git').is_dir():
            print('Cloning mwccps2-recomp...')
            subprocess.run(['git', 'clone', '--quiet', '--no-checkout', url, source], check=True)
        if subprocess.run(['git', '-C', source, 'cat-file', '-e', RECOMP_COMMIT + '^{commit}'], capture_output=True).returncode:
            subprocess.run(['git', '-C', source, 'fetch', '--quiet', url, '+refs/heads/*:refs/remotes/origin/*'], check=True)
        subprocess.run(['git', '-C', source, 'checkout', '--quiet', '--detach', RECOMP_COMMIT], check=True)
    print('Building MWCC 3.0.1 with the recomp extensions...')
    environment = dict(os.environ, MWCC_ORIG=str(Path(profile['compiler']).parent.resolve()))
    subprocess.run([sys.executable, str(Path(source, 'tools/build.py')), '--ports', 'none', '-q', '--out', str(exe.parent.resolve())],
                   env=environment, check=True)
    (exe.parent / 'mwrecomp.env').write_text(RECOMP_ENVIRONMENT)
    stamp.write_text(f'{wanted} {hashlib.sha256(exe.read_bytes()).hexdigest()}\n')


def download(url, expected):
    with urlopen(url, timeout=60) as response:
        data = response.read()
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError(f'SHA-256 mismatch: {url}')
    return data


def install_file(path, url, expected, executable):
    if not file_matches(path, expected):
        print(f'Downloading {path}...')
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(download(url, expected))
    if executable:
        path.chmod(0o755)


def extract_changed(archive, directory, members=None):
    for member in archive.getmembers() if members is None else members:
        path = Path(directory, member.name)
        if member.isfile() and path.is_file() and path.read_bytes() == archive.extractfile(member).read():
            path.chmod(member.mode)
        elif not member.isdir() or not path.is_dir():
            archive.extract(member, directory, filter='data')


def build_gzip():
    """Build gzip 1.2.4 from the pinned source; asset packing uses it to recompress DATA.BIN members."""
    if Path(GZIP).is_file():
        return
    print('Building gzip 1.2.4...')
    data = download(GZIP_URL, GZIP_HASH)
    with tempfile.TemporaryDirectory() as directory:
        with tarfile.open(fileobj=io.BytesIO(data), mode='r:gz') as archive:
            archive.extractall(directory, filter='data')
        source = Path(directory, 'gzip-1.2.4')
        subprocess.run(['./configure'], cwd=source, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        subprocess.run(['make', 'gzip', 'CFLAGS=-O2 -w -std=gnu89'], cwd=source, check=True, stdout=subprocess.DEVNULL)
        Path(GZIP).parent.mkdir(parents=True, exist_ok=True)
        shutil.copy(source / 'gzip', GZIP)


def main():
    if not Path('configure.py').is_file():
        raise SystemExit('Run from the repository root.')
    january = os.environ.get('MWLDPS2_JANUARY')
    if january:
        if not file_matches(Path(january), JANUARY_LINKER_HASH):
            raise ValueError('MWLDPS2_JANUARY must name the January 15, 2002 mwldps2.exe from CodeWarrior 3.01')
        destination = Path(JANUARY_LINKER)
        if not file_matches(destination, JANUARY_LINKER_HASH):
            destination.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(january, destination)
    packages = [(profile['compiler'], profile['url'], profile['archive_hash'], profile['compiler_hash'], f'MWCC {version}')
                for version, profile in MWCC_TOOLCHAINS.items()]
    package = MWCC_TOOLCHAINS['3.0.1']
    packages.append((MW_ASSEMBLER, package['url'], package['archive_hash'], MW_ASSEMBLER_HASH, 'MW R5900 assembler'))
    packages.append(
        (LINKER, LINKER_URL,
         '0ebe09436b4163c3a109b0431517281501d2de1bd5a0b049d33057710a943e3e', LINKER_HASH, 'MWLD 2.4')
    )
    for executable, url, package_hash, expected, label in packages:
        path = Path(executable)
        if not file_matches(path, expected):
            print(f'Downloading {label}...')
            data = download(url, package_hash)
            path.parent.mkdir(parents=True, exist_ok=True)
            with tarfile.open(fileobj=io.BytesIO(data), mode='r:gz') as archive:
                extract_changed(archive, path.parent)
            if not file_matches(path, expected):
                raise ValueError(f'{label} executable checksum mismatch')
    for profile in MWCC_TOOLCHAINS.values():
        if 'recomp' in profile:
            build_recomp(profile)
    install_file(Path(GCC_SUPPORT_LIBRARY), GCC_296_FRONTENDS + 'libgcc.a', GCC_SUPPORT_LIBRARY_HASH, executable=False)
    for version, profile in GCC_TOOLCHAINS.items():
        if 'frontend_url' in profile:
            for tool in ('compiler', 'cpp'):
                path = Path(profile[tool])
                install_file(path, profile['frontend_url'] + path.name, profile[tool + '_hash'], executable=True)
        gcc_tools = tuple((profile[tool], profile[tool + '_hash']) for tool in ('compiler', 'cpp', 'assembler'))
        gcc_tools += tuple((Path(profile['root'], path), expected) for path, expected in profile.get('support_hashes', {}).items())
        if not all(file_matches(Path(path), expected) for path, expected in gcc_tools):
            print(f'Downloading EE GCC {version}...')
            data = download(profile['url'], profile['archive_hash'])
            with tarfile.open(fileobj=io.BytesIO(data), mode='r:*') as archive:
                extract_changed(archive, profile['root'])
            if not all(file_matches(Path(path), expected) for path, expected in gcc_tools):
                raise ValueError(f'EE GCC {version} executable checksum mismatch')
    for name, url, expected in FILES:
        path = Path(name)
        install_file(path, url, expected, path.name in ('wibo', 'objdiff-cli', 'dtk', 'ee-dvp-as', 'ee-dvp-as.bin'))
    with tarfile.open('tools/bin/mwccgap.tar.gz') as archive:
        members = []
        for member in archive.getmembers():
            member.name = member.name.partition('/')[2]
            if member.isfile() and (member.name.startswith('mwccgap/') or member.name in ('mwccgap.py', 'LICENSE', 'README.md')):
                members.append(member)
        extract_changed(archive, 'tools/mwccgap', members)
    with tarfile.open('tools/bin/binutils.tar.gz') as archive:
        extract_changed(archive, 'tools/binutils')
    build_gzip()
    print('Tools ready.')


if __name__ == '__main__':
    main()
