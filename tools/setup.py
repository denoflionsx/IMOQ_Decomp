#!/usr/bin/env python3
"""Install the pinned ps2dev toolchain and its Windows runtime."""
import hashlib
import io
import platform
import re
import shutil
import sys
import tarfile
import tempfile
from pathlib import Path
from urllib.request import urlopen

if not hasattr(tarfile, 'data_filter'):
    from backports import tarfile

PS2DEV_VERSION = 'v2.0.0'
PS2DEV_ROOT = Path('tools/toolchain/ps2dev')
PS2DEV_PREFIX = PS2DEV_ROOT / 'ps2dev'
EE_TARGET = 'mips64r5900el-ps2-elf'
EE_BIN = PS2DEV_PREFIX / 'ee' / 'bin'
DVP_BIN = PS2DEV_PREFIX / 'dvp' / 'bin'

ARCHIVES = {'Windows': 'windows', 'Linux': 'ubuntu', 'Darwin': 'macos'}
MSYS2_MINGW32_REPO = 'https://mirror.msys2.org/mingw/mingw32/'
RUNTIME_DLLS = {
    'libwinpthread': 'libwinpthread-1.dll',
    'libgcc': 'libgcc_s_dw2-1.dll',
    'libstdc++': 'libstdc++-6.dll',
    'libiconv': 'libiconv-2.dll',
    'gettext-runtime': 'libintl-8.dll',
    'gmp': 'libgmp-10.dll',
    'mpfr': 'libmpfr-6.dll',
    'mpc': 'libmpc-3.dll',
    'isl': 'libisl-23.dll',
    'zstd': 'libzstd.dll',
    'zlib': 'zlib1.dll',
    'expat': 'libexpat-1.dll',
    'xz': 'liblzma-5.dll',
}


def toolchain_exe(tool, dvp=False):
    directory = DVP_BIN if dvp else EE_BIN
    return directory / (tool + ('.exe' if platform.system() == 'Windows' else ''))


def tool_paths():
    executables = {'cc': 'gcc', 'cxx': 'g++', 'gas': 'as', 'ld': 'ld', 'objcopy': 'objcopy'}
    tools = {key: toolchain_exe(f'{EE_TARGET}-{name}') for key, name in executables.items()}
    tools['dvp_as'] = toolchain_exe('dvp-as', dvp=True)
    return tools


def runtime_archive(filename, checksum=None):
    with urlopen(MSYS2_MINGW32_REPO + filename, timeout=60) as source:
        data = source.read()
    if checksum is not None and hashlib.sha256(data).hexdigest() != checksum:
        raise SystemExit(f'Checksum mismatch for {filename}')
    if sys.version_info < (3, 14) and data.startswith(b'\x28\xb5\x2f\xfd'):
        import zstandard
        with zstandard.ZstdDecompressor().stream_reader(data) as reader:
            data = reader.read()
    return tarfile.open(fileobj=io.BytesIO(data))


def runtime_packages():
    with runtime_archive('mingw32.db') as db:
        for entry in db:
            if entry.isfile() and entry.name.endswith('/desc'):
                desc = db.extractfile(entry).read().decode('utf-8', errors='replace')
                fields = dict(re.findall(r'^%(\w+)%\n([^\n]+)', desc, re.MULTILINE))
                if {'NAME', 'FILENAME', 'SHA256SUM'} <= fields.keys():
                    yield fields['NAME'], fields['FILENAME'], fields['SHA256SUM']


def install_windows_runtime_dlls():
    ee = PS2DEV_PREFIX / 'ee'
    folders = [EE_BIN, DVP_BIN, ee / EE_TARGET / 'bin', *(ee / 'libexec/gcc' / EE_TARGET).glob('*')]
    folders = [path for path in folders if path.is_dir()]
    missing = {}
    for package, dll in RUNTIME_DLLS.items():
        copies = [path / dll for path in folders]
        source = next((path for path in copies if path.is_file()), None)
        if source is None:
            missing['mingw-w64-i686-' + package] = dll
        else:
            for path in copies:
                if not path.is_file():
                    shutil.copyfile(source, path)
    if not missing:
        return

    print('Fetching missing ps2dev runtime DLLs from MSYS2...')
    for name, filename, checksum in runtime_packages():
        if name not in missing:
            continue
        dll = missing.pop(name)
        with runtime_archive(filename, checksum) as archive:
            payload = archive.extractfile(f'mingw32/bin/{dll}').read()
        for path in folders:
            (path / dll).write_bytes(payload)
        if not missing:
            return
    raise SystemExit('Missing ps2dev runtime DLLs: ' + ', '.join(missing.values()))


def main():
    if not Path('configure.py').is_file():
        raise SystemExit('Run from the repository root.')

    system = platform.system()
    if system not in ARCHIVES:
        raise SystemExit(f'Unsupported host OS: {system}')

    required = [*tool_paths().values(), toolchain_exe(EE_TARGET + '-nm')]
    if not all(path.is_file() for path in required):
        archive = f'ps2dev-{ARCHIVES[system]}-latest.tar.gz'
        url = f'https://github.com/ps2dev/ps2dev/releases/download/{PS2DEV_VERSION}/{archive}'
        print(f'Downloading ps2dev {PS2DEV_VERSION} from {url}...')
        PS2DEV_ROOT.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryFile(dir=PS2DEV_ROOT) as out:
            with urlopen(url, timeout=300) as source:
                shutil.copyfileobj(source, out)
            out.seek(0)
            with tarfile.open(fileobj=out, mode='r:gz') as package:
                package.extractall(PS2DEV_ROOT, filter='data')

    for path in required:
        if not path.is_file():
            raise SystemExit(f'Toolchain installation failed: missing {path}')
    if system == 'Windows':
        install_windows_runtime_dlls()

    print(f'ps2dev {PS2DEV_VERSION} toolchain ready at {PS2DEV_PREFIX}.')


if __name__ == '__main__':
    main()
