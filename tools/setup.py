#!/usr/bin/env python3
"""Install the modern ps2dev (GCC 15.2 + Binutils 2.45 + dvp-as + PS2SDK) toolchain."""
import io
import os
import platform
import re
import shutil
import sys
import tarfile
from pathlib import Path
from urllib.request import urlopen

PS2DEV_VERSION = 'v2.0.0'
PS2DEV_ROOT = Path('tools/toolchain/ps2dev')
PS2DEV_PREFIX = PS2DEV_ROOT / 'ps2dev'
EE_BIN = PS2DEV_PREFIX / 'ee' / 'bin'
DVP_BIN = PS2DEV_PREFIX / 'dvp' / 'bin'

ARCHIVE_BY_SYSTEM = {
    'Windows': f'https://github.com/ps2dev/ps2dev/releases/download/{PS2DEV_VERSION}/ps2dev-windows-latest.tar.gz',
    'Linux': f'https://github.com/ps2dev/ps2dev/releases/download/{PS2DEV_VERSION}/ps2dev-ubuntu-latest.tar.gz',
    'Darwin': f'https://github.com/ps2dev/ps2dev/releases/download/{PS2DEV_VERSION}/ps2dev-macos-latest.tar.gz',
}

MSYS2_MINGW32_REPO = 'https://mirror.msys2.org/mingw/mingw32/'
MINGW32_RUNTIME_PACKAGES = (
    'mingw-w64-i686-libwinpthread',
    'mingw-w64-i686-libgcc',
    'mingw-w64-i686-libstdc++',
    'mingw-w64-i686-libiconv',
    'mingw-w64-i686-gmp',
    'mingw-w64-i686-mpfr',
    'mingw-w64-i686-mpc',
    'mingw-w64-i686-isl',
    'mingw-w64-i686-zstd',
    'mingw-w64-i686-zlib',
    'mingw-w64-i686-expat',
    'mingw-w64-i686-xz',
    'mingw-w64-i686-gettext-runtime',
)
MINGW32_NEEDED_DLLS = {
    'libwinpthread-1.dll',
    'libgcc_s_dw2-1.dll',
    'libstdc++-6.dll',
    'libiconv-2.dll',
    'libintl-8.dll',
    'libgmp-10.dll',
    'libmpfr-6.dll',
    'libmpc-3.dll',
    'libisl-23.dll',
    'libzstd.dll',
    'zlib1.dll',
    'libexpat-1.dll',
    'liblzma-5.dll',
}


def exe_suffix():
    return '.exe' if platform.system() == 'Windows' else ''


def toolchain_exe(tool, dvp=False):
    directory = DVP_BIN if dvp else EE_BIN
    return directory / (tool + exe_suffix())


def decompress_zstd(data):
    try:
        from compression import zstd
        return zstd.decompress(data)
    except ImportError:
        import zstandard
        return zstandard.ZstdDecompressor().decompress(data)


def install_windows_runtime_dlls():
    dest_dirs = [
        EE_BIN,
        DVP_BIN,
        PS2DEV_PREFIX / 'ee' / 'mips64r5900el-ps2-elf' / 'bin',
        *(PS2DEV_PREFIX / 'ee' / 'libexec' / 'gcc' / 'mips64r5900el-ps2-elf').glob('*'),
    ]
    dest_dirs = [d for d in dest_dirs if d.is_dir()]
    if all((EE_BIN / dll).is_file() for dll in MINGW32_NEEDED_DLLS):
        return

    print('Fetching MSYS2 mingw32 runtime DLLs for ps2dev...')
    db_raw = urlopen(MSYS2_MINGW32_REPO + 'mingw32.db', timeout=60).read()
    if db_raw[:4] == b'\x28\xb5\x2f\xfd':
        db_tar = tarfile.open(fileobj=io.BytesIO(decompress_zstd(db_raw)), mode='r:')
    else:
        db_tar = tarfile.open(fileobj=io.BytesIO(db_raw), mode='r:*')

    pkg_files = {}
    with db_tar:
        for member in db_tar.getmembers():
            if member.name.endswith('/desc'):
                desc = db_tar.extractfile(member).read().decode('utf-8', errors='replace')
                nm = re.search(r'%NAME%\n([^\n]+)', desc)
                fn = re.search(r'%FILENAME%\n([^\n]+)', desc)
                if nm and fn:
                    pkg_files[nm.group(1)] = fn.group(1)

    for pkg in MINGW32_RUNTIME_PACKAGES:
        fn = pkg_files.get(pkg)
        if not fn:
            continue
        raw = urlopen(MSYS2_MINGW32_REPO + fn, timeout=60).read()
        with tarfile.open(fileobj=io.BytesIO(decompress_zstd(raw)), mode='r:') as ptf:
            for member in ptf.getmembers():
                base = os.path.basename(member.name)
                if base in MINGW32_NEEDED_DLLS and member.isfile():
                    payload = ptf.extractfile(member).read()
                    for dest in dest_dirs:
                        (dest / base).write_bytes(payload)


def main():
    if not Path('configure.py').is_file():
        raise SystemExit('Run from the repository root.')

    system = platform.system()
    if system not in ARCHIVE_BY_SYSTEM:
        raise SystemExit(f'Unsupported host OS: {system}')

    gxx = toolchain_exe('mips64r5900el-ps2-elf-g++')
    dvp = toolchain_exe('dvp-as', dvp=True)
    if not (gxx.is_file() and dvp.is_file()):
        url = ARCHIVE_BY_SYSTEM[system]
        print(f'Downloading ps2dev {PS2DEV_VERSION} from {url}...')
        PS2DEV_ROOT.mkdir(parents=True, exist_ok=True)
        archive_path = PS2DEV_ROOT / f'ps2dev-{PS2DEV_VERSION}.tar.gz'
        with urlopen(url, timeout=300) as resp, open(archive_path, 'wb') as out:
            shutil.copyfileobj(resp, out)
        print(f'Extracting {archive_path}...')
        with tarfile.open(archive_path, 'r:gz') as tf:
            tf.extractall(PS2DEV_ROOT, filter='data')
        archive_path.unlink(missing_ok=True)

    if system == 'Windows':
        install_windows_runtime_dlls()

    if not (gxx.is_file() and dvp.is_file()):
        raise SystemExit('Toolchain installation failed: expected executables not found.')

    print(f'ps2dev {PS2DEV_VERSION} toolchain ready at {PS2DEV_PREFIX}.')


if __name__ == '__main__':
    main()
