"""Run the walkthrough ISO with a disposable PCSX2 profile and its own test card."""
import configparser
import contextlib
import re
import shutil
import socket
import struct
import subprocess
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / 'build'
OUTPUT = BUILD / 'walkthrough'
NM = ROOT / 'tools/toolchain/ps2dev/ps2dev/ee/bin/mips64r5900el-ps2-elf-nm.exe'
ELF = BUILD / 'IMOQ_full.elf'
ISO = BUILD / 'IMOQ.iso'
MAGIC = 0x54534554


def symbols():
    if not ELF.is_file() or not ISO.is_file() or ISO.stat().st_mtime < ELF.stat().st_mtime:
        raise RuntimeError('Build the test ISO with python configure.py --walkthrough and ninja iso')
    table = subprocess.check_output([NM, ELF], text=True)
    found = {name: int(value, 16) for value, name in re.findall(r'^(\w+) \w (ccTestHook|saveData|saveDataEx)$', table, re.M)}
    if len(found) != 3:
        raise RuntimeError('Missing walkthrough hooks. Rebuild with python configure.py --walkthrough and ninja iso')
    return found


def wait(description, condition, timeout, hook=None):
    start = time.monotonic()
    next_check = start + 5
    frames = None
    while not condition():
        now = time.monotonic()
        if now - start >= timeout:
            return False
        if hook and now >= next_check:
            current = hook['frames']
            if current == frames:
                raise RuntimeError(f'Game stopped advancing while waiting for {description or "input"}')
            frames = current
            next_check = now + 5
        time.sleep(0.005)
    return True


class Hook:
    def __init__(self, connection, base, card):
        self.connection = connection
        self.card = card
        self.deadline = 0
        header = (ROOT / 'include/source/testhook.h').read_text()
        commands = header.split('enum class TestCommand : int {')[1].split('};')[0]
        self.commands = {re.sub(r'(?<!^)([A-Z])', r'_\1', name).lower(): int(value)
                         for name, value in re.findall(r'^\s+(\w+) = (\d+),', commands, re.M)}
        fields = header.split('struct TestHook {')[1].split('};')[0]
        names = re.findall(r'^\s*(?:unsigned )?(?:int|TestBoot|TestCommand) (\w+);', fields, re.M)
        self.address = {name: base + 4 * index for index, name in enumerate(names)}

    def checkpoint(self):
        # Keep the previous card intact if the emulator or the next game save fails.
        staging = self.card.with_suffix('.tmp')
        shutil.copyfile(self.card, staging)
        staging.replace(OUTPUT / self.card.name)

    def request(self, op, address, *args):
        if self.deadline and time.monotonic() > self.deadline:
            self.deadline = 0
            raise RuntimeError('Scenario exceeded its time limit')
        message = struct.pack('<B' + 'I' * (1 + len(args)), op, address, *args)
        self.connection.sendall(struct.pack('<I', len(message) + 4) + message)
        expected = 5 if args else 9
        reply = b''
        while len(reply) < expected:
            chunk = self.connection.recv(expected - len(reply))
            if not chunk:
                raise ConnectionError('PCSX2 disconnected')
            reply += chunk
            if len(reply) >= 5 and struct.unpack_from('<IB', reply) != (expected, 0):
                raise ConnectionError('PCSX2 rejected the PINE request')
        return reply[5:]

    def read(self, address):
        return struct.unpack('<I', self.request(2, address))[0]

    def __getitem__(self, key):
        return self.read(self.address[key])

    def __setitem__(self, key, value):
        self.request(6, self.address[key], value & 0xFFFFFFFF)


def profile(directory, emulator, bios, port):
    if not bios:
        config = configparser.ConfigParser(interpolation=None, strict=False)
        config.read(emulator.parent / 'inis/PCSX2.ini', encoding='utf-8-sig')
        bios = emulator.parent / 'bios' / config.get('Filenames', 'BIOS', fallback='')
    if not bios.is_file():
        raise RuntimeError('Specify the PS2 BIOS file with --bios')
    for path in [emulator, emulator.parent / 'qt.conf', *emulator.parent.glob('*.dll')]:
        shutil.copy2(path, directory)
    for name in ('resources', 'QtPlugins', 'translations', 'D3D12'):
        if (emulator.parent / name).is_dir():
            shutil.copytree(emulator.parent / name, directory / name)
    (directory / 'portable.ini').touch()
    (directory / 'bios').mkdir()
    for path in (bios, bios.with_suffix('.MEC'), bios.with_suffix('.NVM')):
        if path.is_file():
            shutil.copy2(path, directory / 'bios')
    (directory / 'inis').mkdir()
    (directory / 'inis/PCSX2.ini').write_text(f"""[UI]
SettingsVersion = 1
ConfirmShutdown = false
PauseOnFocusLoss = false
[EmuCore]
EnablePINE = true
PINESlot = {port}
EnableCheats = false
[EmuCore/GS]
Renderer = 11
FrameLimitEnable = false
VsyncEnable = false
[SPU2/Mixing]
FinalVolume = 0
[SPU2/Output]
OutputMuted = true
[Filenames]
BIOS = {bios.name}
[MemoryCards]
Slot1_Enable = true
Slot1_Filename = walkthrough.ps2
Slot2_Enable = false
[AutoUpdater]
CheckAtStartup = false
""", encoding='utf8')


@contextlib.contextmanager
def launch(args):
    addresses = symbols()
    OUTPUT.mkdir(parents=True, exist_ok=True)
    checkpoint = OUTPUT / 'walkthrough.ps2'
    with tempfile.TemporaryDirectory(dir=OUTPUT) as tmp:
        directory = Path(tmp)
        with socket.socket() as probe:
            probe.bind(('127.0.0.1', 0))
            port = probe.getsockname()[1]
        profile(directory, args.pcsx2.resolve(), args.bios, port)
        card = directory / 'memcards/walkthrough.ps2'
        card.parent.mkdir()
        if args.resume:
            shutil.copyfile(checkpoint, card)
        else:
            card.write_bytes(b'\xff' * (528 * 16384))
        log = OUTPUT / 'pcsx2.log'
        command = [directory / args.pcsx2.name, '-portable', '-batch', '-nogui', '-fastboot',
                   '-unlimited', '-logfile', log, '--', ISO]
        process = subprocess.Popen(command, cwd=directory, creationflags=subprocess.CREATE_NO_WINDOW)
        try:
            deadline = time.monotonic() + 40
            while True:
                if process.poll() is not None or time.monotonic() >= deadline:
                    raise RuntimeError(f'PCSX2 did not start PINE. See {log}')
                try:
                    connection = socket.create_connection(('127.0.0.1', port), timeout=5)
                    break
                except ConnectionRefusedError:
                    time.sleep(0.1)
            with connection:
                connection.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
                hook = Hook(connection, addresses['ccTestHook'], card)

                def ready():
                    try:
                        return hook['magic'] == (MAGIC ^ 0xFFFFFFFF) and hook['scene'] == 2
                    except ConnectionError:
                        return False

                if not wait('test boot', ready, 60):
                    raise RuntimeError(f'Expected the walkthrough title screen. See {log}')
                hook['playStreams'] = int(args.play_streams)
                hook['boot'] = 2 if args.resume else 1
                hook['magic'] = MAGIC

                def desktop():
                    if args.resume and hook['result'] == 0xFFFFFFFC:
                        raise RuntimeError('The game could not read the test card')
                    return hook['scene'] == 3 and hook['desktopIdle']

                if not wait('desktop', desktop, 990 if args.play_streams else 90):
                    raise RuntimeError(f'Could not reach the desktop (scene {hook["scene"]}, result {hook["result"]:#x})')
                yield hook, addresses
        finally:
            if process.poll() is None:
                # Ask only this test process to close so PCSX2 flushes the memory card.
                subprocess.run(['taskkill', '/PID', str(process.pid)], capture_output=True, creationflags=subprocess.CREATE_NO_WINDOW)
                try:
                    process.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    process.terminate()
                    process.wait()
