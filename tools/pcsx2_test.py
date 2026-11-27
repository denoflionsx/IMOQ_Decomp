#!/usr/bin/env python3
"""Boot build/IMOQ.iso in PCSX2 and run scripted checks through the game's test hook.

The game exposes `ccTestHook` (include/source/testhook.h). This script finds it in the ELF, launches
PCSX2, arms the hook over PINE so the game boots straight into a new game (no title menus, no
name entry), waits on the scene the game reports instead of fixed timings, and then runs commands.

usage:
  tools/pcsx2_test.py [--pcsx2 PATH] [--test desktop|saveext] [--keep]

PCSX2 must have PINE enabled (Settings > Advanced > PINE, slot 28011) and a formatted memory card in
port 1 for the saveext test. --pcsx2 defaults to $PCSX2_EXE.

Under WSL the PINE socket on Windows' 127.0.0.1 is not reachable from Linux, so the Linux side
resolves symbols and launches the emulator, then re-runs this file with Windows python.exe for the
PINE part ("--pine" mode).
"""
import argparse
import os
import shutil
import socket
import struct
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ELF = ROOT / 'build' / 'IMOQ_full.elf'
ISO = ROOT / 'build' / 'IMOQ.iso'
NM = ROOT / 'tools/toolchain/ps2dev/ps2dev/ee/bin/mips64r5900el-ps2-elf-nm'
LOG = ROOT / 'build' / 'pcsx2_test.log'
PINE_PORT = 28011

# Must match include/source/testhook.h
MAGIC = 0x54534554
HOOK_FIELDS = ('magic', 'boot', 'bootSlot', 'bootVolume', 'scene', 'frames', 'desktopIdle', 'playerReady', 'sceneSerial', 'desktopLaunch', 'toppageMode', 'toppageCursor', 'bbsReady', 'padOk', 'menuId', 'menuSelect', 'menuPage', 'bookOpen', 'command', 'arg', 'result', 'seq')
BOOT_NEW_GAME = 1
BOOT_LOAD_SLOT = 2
CMD_SAVE_EXT_CHECK = 3
CMD_WARP = 4
CMD_ENTER_WORLD = 5
CMD_ENTER_DUNGEON = 6
CMD_GOTO_ROOM = 7
CMD_CHECK_FLOOR = 8
CMD_GIVE_ITEM = 9
CMD_OPEN_MENU = 10
SCENES = {2: 'demo', 3: 'desktop', 4: 'top page', 5: 'log in', 6: 'The World'}
SAVE_EXT_ERRORS = {
    -1: 'no save directory on the memory card',
    -2: 'slot write failed',
    -3: 'extension not cleared before reload',
    -4: 'slot read failed',
    -5: 'extension keyword lost',
    -6: 'extension event bit lost',
    -7: 'extension storage slot lost',
    -8: 'extension enemy record lost',
    -9: 'extension event word or status lost',
    -10: 'extension table value lost',
    -11: 'key item count lost',
    -12: 'trade count lost',
}
LOG_ALARMS = ('TLB Miss', 'truncated', 'Unhandled', 'ccHalt')


# ---------------------------------------------------------------- Linux side

def elf_symbols():
    out = subprocess.run([str(NM), str(ELF)], capture_output=True, text=True, check=True).stdout
    syms = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) == 3:
            syms[p[2]] = int(p[0], 16)
    return syms


def elf_entry_word():
    """Entry point address and the instruction word stored there, to detect when the ELF is loaded."""
    data = ELF.read_bytes()
    entry, phoff = struct.unpack_from('<II', data, 24)[0], struct.unpack_from('<I', data, 28)[0]
    phentsize, phnum = struct.unpack_from('<HH', data, 42)
    for i in range(phnum):
        ptype, off, vaddr, _, filesz = struct.unpack_from('<IIIII', data, phoff + i * phentsize)
        if ptype == 1 and vaddr <= entry < vaddr + filesz:
            return entry, struct.unpack_from('<I', data, off + entry - vaddr)[0]
    raise SystemExit('entry point not in a loadable segment')


def winpath(p):
    return subprocess.run(['wslpath', '-w', str(p)], capture_output=True, text=True, check=True).stdout.strip()


def screenshot(out):
    """Capture the Windows screen (the emulator window must be visible) to a PNG."""
    out = out.resolve()
    out.parent.mkdir(parents=True, exist_ok=True)
    script = ('Add-Type -AssemblyName System.Windows.Forms,System.Drawing;'
              '$b=[System.Windows.Forms.Screen]::PrimaryScreen.Bounds;'
              '$bmp=New-Object System.Drawing.Bitmap $b.Width,$b.Height;'
              '[System.Drawing.Graphics]::FromImage($bmp).CopyFromScreen($b.Location,[System.Drawing.Point]::Empty,$b.Size);'
              f"$bmp.Save('{winpath(out.parent)}\\{out.name}')")
    subprocess.run(['powershell.exe', '-NoProfile', '-Command', script], check=False)


def linux_main(args):
    exe = args.pcsx2 or os.environ.get('PCSX2_EXE')
    if not exe:
        raise SystemExit('set --pcsx2 or PCSX2_EXE to pcsx2-qt.exe')
    exe = Path(exe)
    syms = elf_symbols()
    hook = syms.get('ccTestHook')
    pad = syms.get('ccPadInject')
    if hook is None:
        raise SystemExit('ccTestHook not in the ELF; rebuild')
    entry, word = elf_entry_word()

    subprocess.run(['taskkill.exe', '/IM', exe.name, '/F'], capture_output=True)
    time.sleep(1)
    LOG.unlink(missing_ok=True)
    subprocess.Popen([str(exe), '-batch', '-fastboot', '-nofullscreen', '-logfile', winpath(LOG), '--', winpath(ISO)],
                     cwd=exe.parent, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                     start_new_session=True)

    py = shutil.which('python.exe')
    if not py:
        raise SystemExit('python.exe (Windows Python) not found on PATH')
    cmd = [py, winpath(Path(__file__).resolve()), '--pine', '--hook', hex(hook), '--pad', hex(pad), '--entry', hex(entry), '--entry-word', hex(word),
           '--test', args.test, '--timeout', str(args.timeout), '--words', args.words] + (['--load', args.load] if args.load else [])
    rc = subprocess.run(cmd).returncode
    if args.shot:
        screenshot(Path(args.shot))

    alarms = [l.rstrip() for l in LOG.read_text(errors='replace').splitlines() if any(a in l for a in LOG_ALARMS)] if LOG.exists() else []
    for line in alarms[:20]:
        print('log:', line)
    if alarms:
        rc = rc or 1
    if not args.keep:
        subprocess.run(['taskkill.exe', '/IM', exe.name, '/F'], capture_output=True)
    print('PASS' if rc == 0 else 'FAIL')
    return rc


# ---------------------------------------------------------------- PINE side (Windows python)

def pine(op, payload=b''):
    with socket.create_connection(('127.0.0.1', PINE_PORT), timeout=5) as s:
        msg = struct.pack('<B', op) + payload
        s.sendall(struct.pack('<I', len(msg) + 4) + msg)
        hdr = b''
        while len(hdr) < 4:
            hdr += s.recv(4 - len(hdr))
        body = b''
        while len(body) < struct.unpack('<I', hdr)[0] - 4:
            body += s.recv(4096)
    if body[0] != 0:
        raise OSError(f'PINE error {body[0]}')
    return body[1:]


def r32(addr):
    return struct.unpack('<I', pine(2, struct.pack('<I', addr)))[0]


def w32(addr, value):
    pine(6, struct.pack('<II', addr, value & 0xFFFFFFFF))


class Hook:
    def __init__(self, base):
        self.base = base

    def addr(self, field):
        return self.base + 4 * HOOK_FIELDS.index(field)

    def __getitem__(self, field):
        v = r32(self.addr(field))
        return v - (1 << 32) if field == 'result' and v & 0x80000000 else v

    def __setitem__(self, field, value):
        w32(self.addr(field), value)


def wait(desc, cond, timeout, hook=None):
    """Poll cond() until true. With a hook, fail early when the game's frame counter stops."""
    start = time.time()
    last_frames, last_change = None, time.time()
    while time.time() - start < timeout:
        try:
            if cond():
                if desc:
                    print(f'  {desc}: {time.time() - start:.1f}s')
                return True
            if hook is not None:
                f = hook['frames']
                if f != last_frames:
                    last_frames, last_change = f, time.time()
                elif last_frames and time.time() - last_change > 15:
                    print(f'  {desc}: game stopped advancing at frame {f} (scene {hook["scene"]})')
                    return False
        except OSError:
            pass  # PINE not up yet, or emulator busy
        time.sleep(0.1)
    if desc:
        print(f'  {desc}: timed out after {timeout}s')
    return False


def pine_main(args):
    hook = Hook(int(args.hook, 16))
    entry, word = int(args.entry, 16), int(args.entry_word, 16)

    if not wait('PINE connected', lambda: pine(15) is not None, 60):
        return 1
    if not wait('ELF loaded', lambda: r32(entry) == word, 60):
        return 1

    # crt0 clears .bss after the load, so keep arming until the scene loop has reported a scene
    def arm():
        hook['magic'] = MAGIC
        if args.load:
            vol, slot = (int(x) for x in args.load.split(':'))
            hook['bootVolume'] = vol
            hook['bootSlot'] = slot - 1
            hook['boot'] = BOOT_LOAD_SLOT
        else:
            hook['boot'] = BOOT_NEW_GAME
        return hook['scene'] != 0 and hook['magic'] == MAGIC
    if not wait('hook armed', arm, 60):
        return 1
    # A new game ends at the desktop; a loaded save resumes at the desktop or in The World
    if not wait('desktop or The World', lambda: hook['scene'] in (3, 6) or (args.load and hook['boot'] == 0), args.timeout, hook):
        print(f'  last scene: {SCENES.get(hook["scene"], hook["scene"])}')
        return 1
    if args.load and hook['boot'] == 0:
        print(f'  could not load save {args.load}')
        return 1
    if hook['scene'] == 3 and not wait('desktop idle', lambda: hook['desktopIdle'] == 1, args.timeout, hook):
        print(f'  scene {SCENES.get(hook["scene"], hook["scene"])}, frame {hook["frames"]}')
        return 1
    in_world = hook['scene'] == 6

    if args.test == 'bbs':
        pad = int(args.pad, 16)

        def press(mask, until, desc):
            """Hold a button until the game shows the expected state, then release it."""
            w32(pad, mask)
            ok = wait(desc, until, 10, hook)
            w32(pad, 0)
            return ok

        hook['desktopLaunch'] = 1  # The World
        if not wait('top page menu', lambda: hook['scene'] == 4 and hook['toppageMode'] == 2, args.timeout, hook):
            return 1
        while hook['toppageCursor'] != 1:
            cursor = hook['toppageCursor']
            if not press(0x4000, lambda: hook['toppageCursor'] != cursor, ''):  # down
                print('  top page cursor did not move')
                return 1
            time.sleep(0.1)  # let the release register before the next press
        if not press(hook['padOk'], lambda: hook['toppageMode'] != 2, 'BBS selected'):
            return 1
        if not wait('BBS ready', lambda: hook['bbsReady'] == 1, 30, hook):
            return 1
        return 0

    if args.test == 'saveext':
        seq = hook['seq']
        hook['arg'] = 11
        hook['command'] = CMD_SAVE_EXT_CHECK
        if not wait('save extension round trip', lambda: hook['seq'] != seq, 120):
            return 1
        result = hook['result']
        if result != 1:
            print(f'  save extension check failed: {SAVE_EXT_ERRORS.get(result, result)}')
            return 1
        print('  save extension check passed')
    elif args.test in ('town', 'field', 'dungeon'):
        def run(command, arg=0):
            """Run a command that does not change the scene and return its result."""
            seq = hook['seq']
            hook['arg'] = arg
            hook['command'] = command
            if not wait('', lambda: hook['seq'] != seq, 10, hook):
                return None
            return hook['result']

        def enter(desc, command, arg=0):
            """Issue an area change and wait until the player can act in the new area."""
            serial = hook['sceneSerial']
            hook['arg'] = arg
            hook['command'] = command
            return wait(desc, lambda: hook['sceneSerial'] != serial and hook['playerReady'] == 1, args.timeout, hook)

        if not in_world and not enter('town ready', CMD_ENTER_WORLD):
            return 1
        if in_world and not wait('town ready', lambda: hook['playerReady'] == 1, args.timeout, hook):
            return 1
        if args.test == 'town':
            return 0
        w = [int(x) for x in args.words.split(',')]
        if not enter('field ready', CMD_WARP, w[0] | w[1] << 10 | w[2] << 20):
            return 1
        if args.test == 'dungeon':
            if not enter('dungeon ready', CMD_ENTER_DUNGEON):
                return 1
            # Visit further rooms on the first floor: room setup, teardown and minimap updates
            for room in (1, 2, 3):
                if not enter(f'room {room} ready', CMD_GOTO_ROOM, room):
                    return 1
                if run(CMD_CHECK_FLOOR) != 1:
                    print(f'  room {room}: no floor under the player')
                    return 1
        # Short soak in the final area to catch halts right after it loads
        frames = hook['frames']
        if not wait('1s in area', lambda: hook['frames'] > frames + 60, 30, hook):
            return 1
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--pcsx2')
    ap.add_argument('--test', choices=('desktop', 'saveext', 'town', 'field', 'dungeon', 'bbs'), default='desktop')
    ap.add_argument('--timeout', type=int, default=180)
    ap.add_argument('--load', metavar='VOL:SLOT', help='boot from a save instead of a new game; VOL 1-3 retail directories, 4 IMOQ; SLOT 1-12')
    ap.add_argument('--words', default='0,13,26', help='Chaos Gate word IDs for --test field')
    ap.add_argument('--keep', action='store_true', help='leave the emulator running')
    ap.add_argument('--shot', metavar='PNG', help='save a screenshot of the screen when the test ends')
    ap.add_argument('--pine', action='store_true', help=argparse.SUPPRESS)
    ap.add_argument('--hook', help=argparse.SUPPRESS)
    ap.add_argument('--pad', help=argparse.SUPPRESS)
    ap.add_argument('--entry', help=argparse.SUPPRESS)
    ap.add_argument('--entry-word', help=argparse.SUPPRESS)
    args = ap.parse_args()
    sys.exit(pine_main(args) if args.pine else linux_main(args))


if __name__ == '__main__':
    main()
