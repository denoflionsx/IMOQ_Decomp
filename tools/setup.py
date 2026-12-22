#!/usr/bin/env python3
"""Install the pinned toolchain and tools."""
import hashlib
import io
import os
import shutil
import subprocess
import sys
import tarfile
from pathlib import Path
from urllib.request import urlopen

if not hasattr(tarfile, "data_filter"):
    from backports import tarfile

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
        'recomp': 'tools/toolchain/mwcps2-3.0.1-020123/recomp/mwccps2.exe',
    },
    '3.0': {
        'compiler': 'tools/toolchain/mwcps2-3.0-011126/mwccps2.exe',
        'url': 'https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0-011126.tar.gz',
        'archive_hash': 'b83fef398fd765aaeb48576dae0fa0751bf9c1496036d0d878e7a2a0e71c2a7f',
        'compiler_hash': '0e16a5d6205101f840f85c02664f21cd63b39a0dec2dff417b3a61b4477f0e00',
    },
    '3.0b52': {
        'compiler': 'tools/toolchain/mwcps2-3.0b52-030722/mwccps2.exe',
        'url': 'https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0b52-030722.tar.gz',
        'archive_hash': '5c2f5f96c0a360cc6d4fc866226768f7ab9b290777bcd5cadeeba030b1d596a5',
        'compiler_hash': '4a9d1289d2b444e240d79dd7f579eb2c0179f15d191fe51c0ac7d387e6de646c',
    },
    '3.0b38': {
        'compiler': 'tools/toolchain/mwcps2-3.0b38-030307/mwccps2.exe',
        'url': 'https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0b38-030307.tar.gz',
        'archive_hash': 'db3d0606c77d4335d2ad884a1285a4bc3b9e68cdd6161dd46d6e2a2cd3313276',
        'compiler_hash': 'acf1088553362dddef7eee2d269848b03208e29fd26caa441848e57b6299786a',
        # Restore the 020926 64-bit constant loader on 3.0b38.
        'patched': 'tools/toolchain/mwcps2-3.0b38-030307/patched/mwccps2.exe',
        'patched_hash': 'd530144fc609c2e6924675ffcc1575bdb346c76b8d2db148831788688d4655ce',
        'patches': [
            (0xA068E, '7440', '9090'),
            (0xA06DE, '7447', '9090'),
            (0xA07B1, '85ed752b83', 'e990000000'),
            (0xA088A, '751a', 'eb39'),
        ],
    },
}
GCC_296 = {
    'cpp_defines': ['__GNUC__=2', '__GNUC_MINOR__=96', '__GNUC_PATCHLEVEL__=0'],
    'root': 'tools/toolchain/ee-gcc2.96',
    'assembler': 'tools/toolchain/ee-gcc2.96/ee/bin/as',
    'assembler_hash': 'b8cfdb6ecb6931642914020f92a62e653378f57230eed4895f69afa050d47b5e',
    'url': 'https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz',
    'archive_hash': '0590d2ca9da8f5903889d66761220d14b47a8d14ba987ca53db84a1650a1fd0a',
}
GCC_TOOLCHAINS = {
    '2.96': {
        **GCC_296,
        'compiler': 'tools/toolchain/ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003/cc1',
        'cpp': 'tools/toolchain/ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003/cpp0',
        'frontend_url': GCC_296_FRONTENDS,
        'compiler_hash': '8d3c3452c64c06d592c6f988e8575da153c346c1a4e889a063cb9c96db55c6c8',
        'cpp_hash': 'ceca222329e6ebf32401898d9ed003bcbb060a6f531ab5678fc119bfa3d2ae68',
    },
    '2.96-1': {
        **GCC_296,
        'compiler': 'tools/toolchain/ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003-1/cc1',
        'cpp': 'tools/toolchain/ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003-1/cpp0',
        'compiler_hash': '59ec92b3f9f3513e0633331af304733e3094de30884e662a8cb584a51c1c42b5',
        'cpp_hash': 'f6f6b598f39649edfe171d6da8c7f91d07f2b87c2aeeffffbc5f566bfb1a39a9',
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
MW_ASSEMBLER = str(Path(MWCC_TOOLCHAINS['3.0b38']['compiler']).with_name('asm_r5900_elf.exe'))
MW_ASSEMBLER_HASH = '0553857c9391ba6f550c846869d1b7491c5c13c72e12812d75d59fe54d4316fb'
RECOMP_URL = 'https://github.com/denoflionsx/mwccps2-recomp.git'
RECOMP_COMMIT = '59ab403e3bb18fcb63f47d577abcb7e068e66cb7'
RECOMP_ROOT = 'tools/toolchain/mwccps2-recomp'
RECOMP_ENVIRONMENT = 'MWRECOMP_EXT=line_path,stale_hascall,stale_helper_args,name_counter\nMWRECOMP_HASCALL=off\n'
LINKER = 'tools/toolchain/mwldps2-2.4-001213/mwldps2.exe'
LINKER_URL = 'https://github.com/decompme/compilers/releases/download/compilers/mwcps2-2.4-001213.tar.gz'
LINKER_ARCHIVE_HASH = '0ebe09436b4163c3a109b0431517281501d2de1bd5a0b049d33057710a943e3e'
LINKER_HASH = '9d161412e67bb96d3b0c6f75b89eb9ebc2b7601215cbd2565c6cb814c40e2737'
JANUARY_LINKER = 'tools/toolchain/mwldps2-3.0.1-020115/mwldps2.exe'
JANUARY_LINKER_HASH = '4bb045bef33563885cdf6e996d1da57acedc815200b6a31978afd57938a07fca'

MWCC_TOOLCHAINS['2.4'] = {
    'compiler': 'tools/toolchain/mwldps2-2.4-001213/mwccps2.exe',
    'url': LINKER_URL,
    'archive_hash': LINKER_ARCHIVE_HASH,
    'compiler_hash': '98d3fb6fc362c6b28208e1cc05ff25e32b7c78ffca0c3114cde5392a67c06294',
    # The early JP ABI saves $ra with SD/LD but keeps 16-byte slots and SQ/LQ for other registers.
    'patched': 'tools/toolchain/mwldps2-2.4-001213/early-jp/mwccps2.exe',
    'patched_hash': '95a12d8a8a9c0e8cdfacbefb2b68f9e8956a4dd2eda2575a6f9273e21190cb5f',
    'patches': [
        # Preserve array member types in generated assignments. MWCC 2.4 otherwise uses a word copy
        # or calls __copy on odd offsets or lengths. Its typed path emits the early JP element loops.
        (0x52EC6, '803b0c757f', '803b0ceb7f'),
        # Pack SD/SQ and LD/LQ instruction IDs in the high/low halfwords.
        (0xA3E72, 'a9010000', 'a901c300'),
        (0xA3EA5, 'a8010000', 'a8019300'),
        # Select the high half only for GPR 31. Preserve the 0xc0ff0000 mask, stack stride and emitter arguments.
        (0xA3EDE, '89e9ba01000000d3e2a1300557002350047467b801000000d3e0250000ffc0745983eb106a1d536a005589f050',
         'a130055700 8b5004 81e20000ffc0 0fa3ea 7367 '  # test saved register bit
         '89f0 83fd1f 7503 c1e810 0fb7c0 '              # choose opcode for $ra or other GPR
         '83eb10 6a1d 53 6a00 55 50 909090'),
    ],
}
DVP_ASSEMBLER = 'tools/toolchain/ee-gcc2.9-dtls13010/bin/ee-dvp-as'
FILES = [
    ('tools/bin/binutils.tar.gz', 'https://github.com/decompals/binutils-mips-ps2-decompals/releases/download/v0.10/binutils-mips-ps2-decompals-linux-x86-64.tar.gz',
     '9fe31ea3ee1a37536f9f0e2e12c668e7c3cb99e59f5154bd2f1fc4762473094c'),
    ('tools/toolchain/wibo', 'https://github.com/decompals/wibo/releases/download/1.2.0/wibo-x86_64',
     '13f86a2d618f0dbe67179d349625345eabf9b46450295cb4c904e49f6aff85af'),
    (DVP_ASSEMBLER, REFERENCE + 'tools/toolchain/ee-gcc29/bin/ee-dvp-as',
     '56207e4adb2723fbad10d5c55d1787a842b90deb590d0eb3c204118a2d167ecd'),
    (DVP_ASSEMBLER + '.bin', REFERENCE + 'tools/toolchain/ee-gcc29/bin/ee-dvp-as.bin',
     '86bb0735236f462f218e3a97476d35e048d61afb79ba5006db0b2edfefdc0df9'),
]


def file_matches(path, expected):
    return path.is_file() and hashlib.sha256(path.read_bytes()).hexdigest() == expected


def compiler_path(profile):
    return profile.get('recomp') or profile.get('patched') or profile['compiler']


def compiler_matches(path, profile):
    if str(path) == profile.get('patched'):
        return file_matches(path, profile['patched_hash'])
    if str(path) != profile.get('recomp'):
        return file_matches(path, profile['compiler_hash'])
    stamp = path.with_suffix('.stamp')
    settings = path.parent / 'mwrecomp.env'
    return (stamp.is_file() and path.is_file() and stamp.read_text().split()[1:] == [hashlib.sha256(path.read_bytes()).hexdigest()]
            and settings.is_file() and settings.read_text() == RECOMP_ENVIRONMENT)


def build_recomp(profile):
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


def build_patched(profile):
    """Copy the compiler's directory and apply the profile's byte patches to the copy."""
    exe = Path(profile['patched'])
    if file_matches(exe, profile['patched_hash']):
        return
    original = Path(profile['compiler'])
    exe.parent.mkdir(parents=True, exist_ok=True)
    for path in original.parent.iterdir():
        if path.is_file():
            shutil.copyfile(path, exe.parent / path.name)
    data = bytearray(original.read_bytes())
    for offset, old, new in profile['patches']:
        old, new = bytes.fromhex(old), bytes.fromhex(new)
        if data[offset:offset + len(old)] != old:
            raise ValueError(f'{original}: unexpected bytes at {offset:#x}')
        data[offset:offset + len(new)] = new
    exe.write_bytes(data)
    if not file_matches(exe, profile['patched_hash']):
        raise ValueError(f'{exe}: patched checksum mismatch')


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


def extract_changed(archive, directory):
    for member in archive:
        path = Path(directory, member.name)
        if member.isfile() and path.is_file() and path.read_bytes() == archive.extractfile(member).read():
            path.chmod(member.mode)
        elif not member.isdir() or not path.is_dir():
            archive.extract(member, directory, filter='data')


def install_archive(label, url, digest, directory, files):
    if all(file_matches(path, expected) for path, expected in files.items()):
        return
    print(f'Downloading {label}...')
    with tarfile.open(fileobj=io.BytesIO(download(url, digest))) as archive:
        extract_changed(archive, directory)
    for path, expected in files.items():
        if not file_matches(path, expected):
            raise ValueError(f'{label} checksum mismatch: {path}')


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
    for version, profile in MWCC_TOOLCHAINS.items():
        path = Path(profile['compiler'])
        files = {path: profile['compiler_hash']}
        if version == '3.0b38':
            files[Path(MW_ASSEMBLER)] = MW_ASSEMBLER_HASH
        if version == '2.4':
            files[Path(LINKER)] = LINKER_HASH
        install_archive(f'MWCC {version}', profile['url'], profile['archive_hash'], path.parent, files)
        if 'recomp' in profile:
            build_recomp(profile)
        if 'patched' in profile:
            build_patched(profile)
    for version, profile in GCC_TOOLCHAINS.items():
        if 'frontend_url' in profile:
            for tool in ('compiler', 'cpp'):
                path = Path(profile[tool])
                install_file(path, profile['frontend_url'] + path.name, profile[tool + '_hash'], executable=True)
        root = Path(profile['root'])
        files = {Path(profile[tool]): profile[tool + '_hash'] for tool in ('compiler', 'cpp', 'assembler')}
        files.update((root / path, expected) for path, expected in profile.get('support_hashes', {}).items())
        install_archive(f'EE GCC {version}', profile['url'], profile['archive_hash'], root, files)
    for name, url, expected in FILES:
        path = Path(name)
        install_file(path, url, expected, path.name in ('wibo', 'ee-dvp-as', 'ee-dvp-as.bin'))
    with tarfile.open('tools/bin/binutils.tar.gz') as archive:
        extract_changed(archive, 'tools/binutils')
    print('Tools ready.')


if __name__ == '__main__':
    main()
