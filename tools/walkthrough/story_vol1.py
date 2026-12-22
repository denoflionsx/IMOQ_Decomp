"""Volume 1 main events."""
import time

from pcsx2 import wait

MENU_IDLE_IDS = (0xFFFFFFFF, 92)  # Unsigned -1 or kMenuIdle.
QUIET_FRAMES = 60  # Free frames before logout.
SCENE_OVER_FRAMES = 180  # Free frames before ending a scene.
STREAM_SLACK = 900  # Extra seconds for --play-streams.
ROOM_STEP = 2  # Entered the next room.
PORTAL_BUSY = 3  # Message or menu open.
ALL_PORTALS, SCENE_PORTALS = 1, 2  # Default 0 excludes story portals.
PORTALS_IN_EVENT_ROOMS = 8  # Include rooms that trigger events.
EVERY_CIRCLE = 16  # Include unloaded magic circles.
MENU_DATA_DRAIN = 66  # kMenuDataDrain
MENU_ITEM_BOX = 32  # kMenuItemBox
MENU_GET_ITEM = 29  # Pickup or exchange prompt.
MENU_REPLACE_ITEM = 30  # Exchange list and confirmation.
AREA_BAG_SLOTS = 30  # Reserve space for drops before entering an area.
MAKE_ROOM_EQUIPMENT = 0x10000  # Also discard equipment unavailable in shops.
MAKE_ROOM_ASK = 0x20000  # Query pickup capacity without discarding items.
BAG_SLOTS_FOR_A_PICKUP = 4
CHEST_APPROACH = 2
GIMMICK_ITEM_BOX = 0x4000
GIMMICK_ITEM_IDOL = 0x100000  # Gott Statue.
MENU_GATE_HACK = 62  # kMenuGtHack
STRAY_MENUS = (21, 22, 24, 28)  # kMenuSpc, kMenuPc, kMenuVender, kMenuGate.
GATE_HACK_MENU = 2  # chaos_gate returned a protected area.
ATTACK_BUSY = 2  # Target found, previous attack still in progress.
PORTAL_CLEAR_SECONDS = 600
MAX_EROSION = 100
PORTAL_SPAWN_FRAMES = 150
COMPLETE = 1 << 62
# The next scene change promotes FINISHED to COMPLETE and unlocks the next group.
FINISHED = 1 << 63
EVENT_FLAGS = 0x54F8  # ccSaveData::eventFlag
SCENE_TITLE, SCENE_DESKTOP, SCENE_TOPPAGE, SCENE_WORLD = 2, 3, 4, 6
TOPPAGE_MENU = 2
TOPPAGE_BACK = 2  # top page cursor rows: 0 log in, 1 BBS, 2 back
GATE_OUT_TO_TOPPAGE = 1  # log_out's arg for the personal menu's Gate Out
PAD_UP = 0x1000
PAD_DOWN = 0x4000

# Character IDs, target types and operations
MIA, ORCA, PIROS, ELK, BLACKROSE, MISTRAL = 1, 2, 8, 10, 15, 16
TARGET_PC, TARGET_GATE = 2, 13
GATE = 16  # the Chaos Gate's target code
MAC_ANU, DUN_LOIREAG = 0, 1  # towns (servers)
LAST_TOWN = 0x8426  # ccSaveData::lastTown
CLEAR_FLAG = 0x842A  # ccSaveData::clearFlag
TARGET_ITEM_SHOP = 8  # shop targets are types 8-12 (codes 0-4)


class StoryError(Exception):
    pass


class Story:
    def __init__(self, hook, addresses, args):
        self.hook = hook
        self.r32 = hook.read
        self.save_data = addresses['saveData']
        self.save_data4 = addresses['saveData4']
        self.slack = STREAM_SLACK if args.play_streams else 0
        self.all_portals = args.all_portals
        self.floor = 0

    def word(self, group):
        base = self.r32(self.save_data) + EVENT_FLAGS + 8 * group
        return self.r32(base) | self.r32(base + 4) << 32

    def save_byte(self, offset):
        word = self.r32(self.r32(self.save_data) + (offset & ~3))
        return word >> (8 * (offset & 3)) & 0xFF

    def last_town(self):
        return self.save_byte(LAST_TOWN)

    def return_to_town(self, town):
        """Restore the login town after a sidequest on another server."""
        if self.last_town() == town:
            return
        self.to_desktop()
        self.log_in()
        self.player_ready()
        serial = self.hook['sceneSerial']
        if self.cmd('change_server', town) == 1:
            self.until(f'server {town}', lambda: self.hook['sceneSerial'] != serial and self.hook['scene'] == SCENE_WORLD)
        self.end_at_desktop()

    def done(self, group):
        return bool(self.word(group) & (COMPLETE | FINISHED))

    def save(self, group):
        self.settle(30)
        result = self.cmd('save')
        if result != 1:
            raise StoryError(f'save after G{group} failed ({result})')
        self.hook.checkpoint()
        print(f'SAVED {group}', flush=True)

    def play_scene(self, until, desc, timeout=300, quiet_frames=SCENE_OVER_FRAMES):
        """Advance dialogue until the condition fires or control returns to the player."""
        quiet_since = None

        def over():
            nonlocal quiet_since
            if until():
                return True
            if self.hook['playerReady'] != 1 or self.hook['menuId'] not in MENU_IDLE_IDS:
                quiet_since = None
                return False
            frame = self.hook['frames']
            if quiet_since is None:
                quiet_since = frame
            return frame - quiet_since >= quiet_frames

        self.tutorial_menus(over, desc, timeout=timeout, confirm_when_locked=True)
        return until()

    def end_at_desktop(self):
        # Saving during dialogue can replay a partially completed scene on reload.
        if self.hook['scene'] == SCENE_WORLD:
            self.play_scene(lambda: False, 'the scene to finish', quiet_frames=QUIET_FRAMES)
        if self.hook['scene'] != SCENE_DESKTOP:
            self.log_out()
        self.desktop_idle()

    def step_done(self, group, step):
        return bool(self.word(group) >> step & 1)

    def until(self, desc, cond, timeout=None):
        """Handle tutorial menus while waiting for cond."""
        def check():
            self.check_alive()
            self.finish_tutorial_menu()
            return cond()
        if not wait(desc, check, (timeout or 120) + self.slack, self.hook):
            raise StoryError(f'timed out: {desc} (menu {self.hook["menuId"]})')

    def check_alive(self):
        """Stop at the title screen before the test boot starts a fresh game."""
        if self.hook['scene'] == SCENE_TITLE:
            raise StoryError('game over: back at the title')

    def finish_tutorial_menu(self):
        """Handle tutorials, pickups and menus opened by a stray confirm press."""
        menu = self.hook['menuId']
        if menu in STRAY_MENUS:
            self.hook['padTap'] = self.hook['padCancel']
            wait('', lambda: self.hook['padTap'] == 0, 10, self.hook)
            if wait('', lambda: self.hook['menuId'] != menu, 3, self.hook):
                print(f'  closed menu {menu}')
                return True
            return False
        if menu in (MENU_GET_ITEM, MENU_REPLACE_ITEM):  # open over a statue even while the player counts as ready
            # Down declines an exchange and does nothing in a normal pickup window.
            # Set padTap directly because tap() calls until(), which handles menus here.
            buttons = (PAD_DOWN, self.hook['padOk'])
            # A full bag or a stack of 99 leaves the drop behind.
            declined = self.cmd('make_room', MAKE_ROOM_ASK) == 1
            if menu == MENU_REPLACE_ITEM:
                # Cancel opens the discard prompt with Yes selected. Down would return to the list.
                buttons = (self.hook['padCancel'], self.hook['padOk'])
            for button in buttons:
                self.hook['padTap'] = button
                wait('', lambda: self.hook['padTap'] == 0, 10, self.hook)
                self.settle(8)
            if self.hook['menuId'] not in (MENU_GET_ITEM, MENU_REPLACE_ITEM):
                print('  left a drop: the bag is full' if declined else '  took a pickup')
            return True
        if menu not in TUTORIAL_MENUS or self.cmd('finish_tutorial_menu') != 1:
            return False
        if not wait('', lambda: self.hook['menuId'] != menu, 30, self.hook):
            raise StoryError(f'tutorial menu {menu} did not close')
        print(f'  tutorial menu {menu} finished')
        return True

    def settle(self, frames=30):
        start = self.hook['frames']
        if not wait('', lambda: self.hook['frames'] > start + frames, 30, self.hook):
            raise StoryError('game frames stopped advancing')

    def cmd(self, name, arg=0, need=None):
        seq = self.hook['seq']
        self.hook['arg'] = arg
        self.hook['command'] = self.hook.commands[name]
        if not wait('', lambda: self.hook['seq'] != seq, 30, self.hook):
            raise StoryError(f'{name}({arg}): no response')
        result = self.hook['result']
        if result > 0x7FFFFFFF:
            result -= 1 << 32
        if need is not None and result != need:
            raise StoryError(f'{name}({arg:#x}) returned {result}, expected {need}')
        return result

    def player_ready(self):
        self.until('player can act', lambda: self.hook['playerReady'] == 1)

    def desktop_idle(self):
        self.until('desktop idle', lambda: self.hook['scene'] == SCENE_DESKTOP and self.hook['desktopIdle'] == 1)

    def read_mail(self, *mails):
        self.desktop_idle()
        for m in mails:
            self.until(f'mail {m} delivered', lambda: self.cmd('read_mail', m) == 1, 60)

    def read_news(self, *items):
        self.desktop_idle()
        for n in items:
            self.until(f'news {n} delivered', lambda: self.cmd('read_news', n) == 1, 60)

    def bbs_page(self, target):
        # An outgoing post needs OK twice. Returning from its message can start the next one.
        def reached():
            page = self.hook['bbsReady']
            if page == target:
                return True
            if page and self.hook['dtMenuId'] == 0xFFFFFFFF:
                self.tap(self.hook['padOk' if page == 3 else 'padCancel'])
                self.settle(10)
            return False
        self.until(f'BBS page {target}', reached, 30)

    def read_bbs(self, *posts):
        self.select_top_page(1)
        self.bbs_page(1)
        for thread, post in posts:
            self.until(f'BBS {thread}/{post} posted', lambda: self.cmd('read_bbs', thread << 16 | post) == 1, 60)
        self.bbs_page(0)

    def top_page(self):
        self.desktop_idle()
        self.hook['desktopLaunch'] = 1
        self.until('top page', lambda: self.hook['scene'] == SCENE_TOPPAGE and self.hook['toppageMode'] == TOPPAGE_MENU, 20)

    def gate_out(self):
        """Return to the top page to trigger pending scenes."""
        self.player_ready()
        self.cmd('log_out', GATE_OUT_TO_TOPPAGE, need=1)
        self.until('top page', lambda: self.hook['scene'] == SCENE_TOPPAGE and self.hook['toppageMode'] == TOPPAGE_MENU, 20)

    def select_top_page(self, row):
        self.until('top page menu', lambda: self.hook['toppageMode'] == TOPPAGE_MENU, 10)
        for _ in range(4):
            if self.hook['toppageCursor'] == row:
                self.tap(self.hook['padOk'])
                return
            self.tap(PAD_UP)
            self.settle(8)
        raise StoryError(f'Could not select top page row {row}')

    def top_page_back(self):
        self.select_top_page(TOPPAGE_BACK)
        self.until('desktop', lambda: self.hook['scene'] == SCENE_DESKTOP, 30)

    def log_in(self):
        if self.hook['scene'] == SCENE_DESKTOP:
            self.top_page()
        self.select_top_page(0)
        self.until('login', lambda: self.hook['scene'] == SCENE_WORLD, 30)

    def tap(self, buttons):
        """The game clears padTap after one frame. Allow time for release."""
        self.hook['padTap'] = buttons
        self.until('', lambda: self.hook['padTap'] == 0, 10)
        self.settle(2)

    def tutorial_menus(self, done, desc, timeout=120, confirm_when_locked=False):
        """Confirm during scripted attacks and prompts when confirm_when_locked is set."""
        end = time.monotonic() + timeout + self.slack
        while not done():
            if time.monotonic() > end:
                raise StoryError(f'timed out: {desc} (menu {self.hook["menuId"]})')
            self.check_alive()
            if self.finish_tutorial_menu():
                continue
            if confirm_when_locked and self.hook['playerReady'] != 1:
                self.tap(self.hook['padOk'])
                continue
            time.sleep(0.02)

    def log_out(self):
        serial = self.hook['sceneSerial']
        self.cmd('log_out', need=1)
        self.until('desktop', lambda: self.hook['sceneSerial'] != serial)
        self.desktop_idle()

    def to_desktop(self):
        if self.hook['scene'] != SCENE_DESKTOP:
            if self.hook['scene'] == SCENE_WORLD:
                # Direct logout skips top-page events.
                self.gate_out()
                self.top_page_back()
            else:
                self.log_out()
        self.desktop_idle()

    def goto_marker(self, num):
        self.player_ready()
        self.cmd('goto_marker', num, need=1)

    def change_server(self, town):
        self.player_ready()
        serial = self.hook['sceneSerial']
        self.cmd('change_server', town, need=1)
        self.until(f'server {town}', lambda: self.hook['sceneSerial'] != serial and self.hook['scene'] == SCENE_WORLD)

    def open_chest(self):
        """Open the nearest chest in the current room."""
        self.player_ready()
        self.make_room()
        self.until('a treasure box', lambda: self.cmd('open_gimmick', GIMMICK_ITEM_BOX) == 1, 30)  # 2: walked up to it first
        wait('', lambda: self.hook['menuId'] == MENU_ITEM_BOX, 10, self.hook)
        self.tutorial_menus(lambda: self.hook['menuId'] != MENU_ITEM_BOX and self.hook['playerReady'] == 1,
                            'the treasure box', confirm_when_locked=True)

    def make_room(self):
        """Free bag slots by discarding the cheapest items sold in shops."""
        self.cmd('make_room', BAG_SLOTS_FOR_A_PICKUP)

    def open_statue(self):
        """Collect each item from the room's Gott Statue."""
        self.player_ready()
        self.make_room()
        self.until('a statue', lambda: self.cmd('open_gimmick', GIMMICK_ITEM_IDOL) == 1, 30)  # 2: walked up first
        self.statue_menu()

    def statue_menu(self):
        wait('', lambda: self.hook['menuId'] not in MENU_IDLE_IDS, 10, self.hook)
        self.tutorial_menus(lambda: self.hook['menuId'] in MENU_IDLE_IDS and self.hook['playerReady'] == 1,
                            'the statue', confirm_when_locked=True)

    def take_statue(self):
        """Return whether the room had an unopened Gott Statue."""
        self.make_room()
        statue = self.cmd('open_gimmick', GIMMICK_ITEM_IDOL)
        if statue == 1:
            self.statue_menu()
        elif statue == CHEST_APPROACH:
            self.open_statue()
        return statue in (1, CHEST_APPROACH)

    def finish_at_point(self, point, done, desc, timeout=600):
        """Unclaimed statue items and active portals can block a dungeon event."""
        if self.play_scene(done, desc, timeout=timeout):
            return True
        if self.take_statue() and self.play_scene(done, desc, timeout=timeout):
            return True
        self.leave_floor()
        self.goto_point(point)
        return self.play_scene(done, desc, timeout=timeout)

    def hack_gate(self, words):
        """Require a protected area and spend virus cores to enter it."""
        self.player_ready()
        serial = self.hook['sceneSerial']
        self.cmd('chaos_gate', words[0] | words[1] << 10 | words[2] << 20, need=GATE_HACK_MENU)
        self.finish_gate_hack(serial)

    def finish_gate_hack(self, serial):
        self.until('the gate hack menu', lambda: self.cmd('fill_gate_hack') == 1, 60)
        end = time.monotonic() + 300 + self.slack
        while self.hook['sceneSerial'] == serial:
            if time.monotonic() > end:
                raise StoryError(f'timed out: the gate hack (menu {self.hook["menuId"]})')
            self.tap(self.hook['padOk'])
            time.sleep(0.3)
        self.player_ready()
        self.floor = 0

    def invite(self, *members):
        """Wait for each party member to load before inviting the next."""
        for member in members:
            self.player_ready()
            self.until(f'invite {member}', lambda: self.cmd('add_member', member) == 1, 60)  # busy: retried
        self.until('the party joined', lambda: self.cmd('add_member', members[-1]) != PORTAL_BUSY, 60)
        self.player_ready()

    def talk(self, code, type_=TARGET_PC, finished=None):
        self.player_ready()
        self.until(f'talk to {code}', lambda: (finished and finished()) or self.cmd('talk_to', type_ << 16 | code) == 1, 30)

    def gate(self, words, clear_bag=True):
        """Enter an area, hacking the gate if needed. Set clear_bag=False to keep purchases."""
        w0, w1, w2 = words
        self.player_ready()
        if clear_bag:
            # By Vol. 4, equipment drops alone can fill most of the bag.
            self.cmd('make_room', AREA_BAG_SLOTS | MAKE_ROOM_EQUIPMENT)
        serial = self.hook['sceneSerial']
        result = self.cmd('chaos_gate', w0 | w1 << 10 | w2 << 20)
        if result == GATE_HACK_MENU:
            self.finish_gate_hack(serial)
        elif result == 1:
            self.until(f'gate {words}', lambda: self.hook['sceneSerial'] != serial and self.hook['playerReady'] == 1)
        else:
            raise StoryError(f'gate {words} refused ({result})')
        self.floor = 0

    def enter_dungeon(self, timeout=180):
        """Retry entry when a field tutorial consumes the request."""
        self.player_ready()
        if self.all_portals:
            self.clear_enemies(desc='field portals', timeout=PORTAL_CLEAR_SECONDS)
        serial = self.hook['sceneSerial']
        end = time.monotonic() + timeout + self.slack
        while self.hook['sceneSerial'] == serial:
            if time.monotonic() > end:
                raise StoryError(f'timed out: dungeon (menu {self.hook["menuId"]})')
            if self.finish_tutorial_menu():
                continue
            if self.hook['playerReady'] == 1:
                self.cmd('enter_dungeon')
                self.settle(60)
                continue
            time.sleep(0.02)
        self.player_ready()
        self.floor = 0

    def take_stairs(self, up):
        name = 'ascend' if up else 'descend'
        while True:
            self.player_ready()
            serial = self.hook['sceneSerial']
            result = self.cmd(name)
            if result not in (1, ROOM_STEP):
                raise StoryError(f'{name} refused ({result})')
            self.until(f'{name} scene', lambda: self.hook['sceneSerial'] != serial and self.hook['playerReady'] == 1)
            if result == 1:
                print(f'  floor B{self.floor + (0 if up else 2)}')
                return

    def goto_point(self, num, *, if_present=False, until=None):
        self.player_ready()
        where = self.cmd('event_point', num)
        if where < 0:
            if if_present:
                return
            raise StoryError(f'no event point {num} in this dungeon')
        floor, room = where >> 16, where & 0xFFFF
        start = time.monotonic()
        self.goto_room(room, floor, until=until)
        print(f'  event point {num} (B{floor + 1} room {room}): {time.monotonic() - start:.1f}s')

    def goto_room(self, room, floor=None, *, until=None):
        """Follow doors to the target room. Some exits lead straight to a boss arena."""
        while floor is not None and self.floor != floor:
            self.leave_floor()
            up = self.floor > floor
            self.take_stairs(up)
            self.floor += -1 if up else 1
        steps = 0
        refused_until = None
        while True:  # room by room through the doors; 1 once in the room
            if not steps:
                self.player_ready()
            if until and until():  # The fight can send Kite back to town before the next door.
                return
            serial = self.hook['sceneSerial']
            result = self.cmd('goto_room', room)
            if result == 1:
                return
            if result != ROOM_STEP:
                if steps:  # the last door led out of the dungeon
                    return
                # The hook can report the previous floor briefly after a transition.
                refused_until = refused_until or time.monotonic() + 10 + self.slack
                if time.monotonic() < refused_until:
                    time.sleep(0.04)
                    continue
                raise StoryError(f'goto_room({room}) refused ({result})')
            steps += 1
            # An event can send Kite directly to the desktop.
            self.until(f'door toward room {room}', lambda: self.hook['sceneSerial'] != serial and
                       (self.hook['playerReady'] == 1 or self.hook['scene'] != SCENE_WORLD))
            if self.hook['scene'] != SCENE_WORLD:
                return

    def defeat(self, until, desc, timeout=300, point=None):
        """Fight until the event advances, draining surviving targets and triggering Cubia's glyphs."""
        end = time.monotonic() + timeout + self.slack
        drains = attacks = glyphs = 0
        while not until():
            if time.monotonic() > end:
                raise StoryError(f'timed out: {desc} ({drains} drains, {attacks} attacks)')
            self.check_alive()
            if self.finish_tutorial_menu() or self.hook['playerReady'] != 1:
                time.sleep(0.02)
                continue
            # The hook can drain a surviving target after three swings and a Protect Break.
            if self.drain(until):
                drains += 1
            elif self.cmd('attack') in (1, ATTACK_BUSY):
                attacks += 1
                time.sleep(0.04)
            elif self.cmd('goto_glyph') == 1:
                # Standing on a lit glyph summons Cubia's next core.
                glyphs += 1
                self.settle(60)
            else:
                # Approach the portal to spawn the next enemy.
                serial = self.hook['sceneSerial']
                portal = self.cmd('goto_portal', SCENE_PORTALS)
                if portal == PORTAL_BUSY:
                    time.sleep(0.03)
                elif portal == ROOM_STEP:
                    self.until('door toward the scene portal', lambda: self.hook['sceneSerial'] != serial and self.hook['playerReady'] == 1)
                    self.wait_for_enemy()
                elif portal:
                    self.wait_for_enemy()
                elif point is not None and not until():
                    # Chasing enemies can cross a door. Event checks run in the original room.
                    self.goto_point(point, if_present=True, until=until)
                    self.settle(60)
                else:
                    self.settle(8)
        print(f'  {desc}: {drains} drains, {attacks} attacks' + (f', {glyphs} glyphs' if glyphs else ''))

    def drain(self, until=lambda: False):
        """Drain surviving targets. At maximum erosion a drain can end the game."""
        if self.hook['erosion'] >= MAX_EROSION:
            raise StoryError(f'erosion at {self.hook["erosion"]}: a drain now could end the game')
        if self.cmd('data_drain') != 1:
            return False
        # The drain menu opens on the next menu frame.
        if not wait('drain menu open', lambda: self.hook['menuId'] == MENU_DATA_DRAIN, 10, self.hook):
            raise StoryError('Data Drain menu did not open')
        self.until('drain finished', lambda: self.hook['menuId'] != MENU_DATA_DRAIN and (self.hook['playerReady'] == 1 or until()), 120)
        self.settle(30)
        return True

    def wait_for_enemy(self):
        """Try to attack as the portal opens. Item portals spawn no enemies."""
        start = self.hook['frames']
        while self.hook['frames'] < start + PORTAL_SPAWN_FRAMES:
            if self.hook['playerReady'] == 1 and self.cmd('attack') in (1, ATTACK_BUSY):
                return True
            time.sleep(0.02)
        return False

    def leave_floor(self):
        self.player_ready()
        if self.all_portals:
            self.clear_enemies(desc=f'B{self.floor + 1} portals', timeout=PORTAL_CLEAR_SECONDS)

    def clear_enemies(self, ready=lambda: True, desc='enemies cleared', timeout=180, scene=False, event_rooms=False):
        # Some quests require every circle, including those in event rooms.
        """Clear enemies and portals, visiting rooms that trigger events last."""
        end = time.monotonic() + timeout + self.slack
        portals = attacks = 0
        while True:
            if time.monotonic() > end:
                raise StoryError(f'timed out: {desc} ({portals} portals, {attacks} attacks so far; menu {self.hook["menuId"]}, '
                                 f'player ready {self.hook["playerReady"]})')
            self.check_alive()
            if self.finish_tutorial_menu() or self.hook['playerReady'] != 1:
                time.sleep(0.02)
                continue
            if self.drain():  # only an enemy that outlasted a few swings: a portal's Data Bug
                continue
            if self.cmd('attack') in (1, ATTACK_BUSY):
                attacks += 1
                time.sleep(0.04)
                continue
            serial = self.hook['sceneSerial']
            portal = self.cmd('goto_portal', (ALL_PORTALS if scene else 0) | ((PORTALS_IN_EVENT_ROOMS | EVERY_CIRCLE) if event_rooms else 0))
            if portal == PORTAL_BUSY:
                time.sleep(0.03)
            elif portal == ROOM_STEP:
                self.until('door toward a portal', lambda: self.hook['sceneSerial'] != serial and self.hook['playerReady'] == 1)
                # Arriving in a small room can open the next portal.
                if self.wait_for_enemy():
                    attacks += 1
            elif portal:
                portals += 1
                if self.wait_for_enemy():
                    attacks += 1
            elif ready():
                print(f'  {desc}: {portals} portal visits, {attacks} attacks')
                return


def g1(s):
    """Read the opening messages from Orca and the operator."""
    s.read_mail(4, 5)


# MenuId entries kMenuPersonalT through kMenuItemBoxT2.
TUTORIAL_MENUS = tuple(range(75, 86))


def g2(s):
    """Invite Orca in Mac Anu and follow him to Aqua Field."""
    s.log_in()
    s.tutorial_menus(lambda: s.done(2), 'Orca\'s party and gate tutorial')


def g3(s):
    """G4 sets the completion flag for Orca's field tutorials."""
    s.tutorial_menus(lambda: s.step_done(3, 5), 'Orca\'s field tutorials', timeout=300, confirm_when_locked=True)
    s.player_ready()


def g4(s):
    """Clear the trap room and reach the statue before Orca is drained."""
    s.enter_dungeon()
    for point in (1, 6, 4, 2):
        s.goto_point(point)
        s.settle()
    s.clear_enemies(lambda: s.step_done(4, 6), 'trap room cleared', scene=True)  # the trap's portal
    s.goto_point(5)
    s.settle()
    s.leave_floor()  # point 3's scene ends the dungeon
    s.goto_point(3)
    s.until('tutorial over, back at the desktop', lambda: s.done(4), 300)


def g10(s):
    """Revisit the top page after the unreadable message about Kite's friend."""
    s.read_mail(6)
    s.top_page()
    s.read_bbs((2, 0))
    s.log_out()
    s.read_mail(7)
    s.top_page()


def g11(s):
    """Accept BlackRose's request and obtain the bracelet at Hidden Forbidden Holy Ground."""
    s.log_in()
    s.tutorial_menus(lambda: s.hook['playerReady'] == 1, 'arrival scene', confirm_when_locked=True)
    s.talk(GATE, TARGET_GATE)  # she only brushes Kite off when talked to; she calls out at the gate
    s.tutorial_menus(lambda: s.step_done(11, 7), 'BlackRose\'s request', confirm_when_locked=True)
    s.player_ready()
    s.invite(BLACKROSE)
    s.gate((1, 14, 27))
    s.talk(BLACKROSE)
    s.tutorial_menus(lambda: s.hook['playerReady'] == 1, 'BlackRose at the church', confirm_when_locked=True)
    s.enter_dungeon()
    s.tutorial_menus(lambda: s.done(11), 'the book and the bracelet', timeout=600, confirm_when_locked=True)


def g12(s):
    s.to_desktop()
    s.read_mail(8, 9)
    s.top_page()
    s.read_bbs((2, 1))


def g13(s):
    """Trigger Mia and Elk's alley scene in Mac Anu (cutscene 13)."""
    s.log_in()
    s.goto_marker(31)
    s.tutorial_menus(lambda: s.done(13), 'the alley scene', timeout=300, confirm_when_locked=True)


def g14(s):
    """Find the administrator's notice and drain the first Data Bug with Mistral at Expansive Haunted Sea of Sand."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((3, 0), (5, 0))
    s.log_in()
    s.gate((2, 15, 28))
    s.enter_dungeon()
    s.goto_point(1)
    s.settle()
    s.goto_point(2)
    s.defeat(lambda: s.step_done(14, 10), 'the Data Bug', point=2)
    s.until('back in Mac Anu', lambda: s.done(14), 300)


def g15(s):
    """Help Piros drain a Data Bug at Indiscreet Gluttonous Pilgrimage."""
    s.log_in()
    s.tutorial_menus(lambda: s.step_done(15, 2), 'Piros\'s request', confirm_when_locked=True)
    s.gate((117, 133, 156))
    s.enter_dungeon()
    s.goto_point(2)
    s.settle()
    s.goto_point(1)
    s.defeat(lambda: s.step_done(15, 8), 'the Data Bug', point=1)
    s.until('back in Mac Anu', lambda: s.done(15), 300)


def g16(s):
    """Using a Mac Anu shop grants the Book of Law."""
    s.to_desktop()
    s.read_mail(10, 11)
    s.until('mail 11 read', lambda: s.step_done(16, 4))
    s.log_in()
    s.talk(0, TARGET_ITEM_SHOP)
    s.tutorial_menus(lambda: s.done(16), 'the Book of Law', confirm_when_locked=True)


def g17(s):
    """Enter Boundless Corrupted Fort Walls alone. Draining the Data Bug summons Mia and Elk."""
    s.to_desktop()
    s.read_mail(12)
    s.log_in()
    s.gate((3, 16, 29))
    s.enter_dungeon()
    s.goto_point(1)
    s.settle()
    s.goto_point(4)
    s.goto_marker(1)
    s.defeat(lambda: s.step_done(17, 15), 'the Data Bug', point=4)
    s.until('back in Mac Anu', lambda: s.done(17), 300)


def g18(s):
    """Learn gate hacking from Mia at Closed Oblivious Twin Hills. The BBS replies finish the event."""
    words = (4, 17, 30)
    s.log_in()
    s.tutorial_menus(lambda: s.hook['playerReady'] == 1, 'Mia and Elk', confirm_when_locked=True)
    s.invite(MIA, ELK)
    s.talk(GATE, TARGET_GATE)
    s.tutorial_menus(lambda: s.step_done(18, 7), 'Mia\'s lesson', confirm_when_locked=True)
    s.player_ready()
    s.hack_gate(words)  # Mia explains the gauge while the menu is up
    s.enter_dungeon()
    s.goto_point(2)
    s.settle()
    s.goto_point(1)
    s.defeat(lambda: s.step_done(18, 20), 'the Data Bug', point=1)
    s.until('back in Mac Anu', lambda: s.hook['scene'] == SCENE_WORLD and s.hook['playerReady'] == 1, 300)
    s.to_desktop()
    s.top_page()
    s.read_bbs((5, 1), (5, 2))


def g19(s):
    """Arriving in Mac Anu triggers cutscene 16 and grants key item 14."""
    s.log_in()
    s.tutorial_menus(lambda: s.done(19), 'the arrival scene', confirm_when_locked=True)


def g20(s):
    """Unlock the Theta server and search Quiet Eternal White Devil with BlackRose."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((3, 1), (4, 2), (6, 0))
    s.log_out()
    s.read_mail(13, 14)
    s.until('the Theta server opened', lambda: s.step_done(20, 5))  # the desktop reacts to both mails
    s.log_in()
    s.tutorial_menus(lambda: s.step_done(20, 6) and s.hook['playerReady'] == 1, 'Mac Anu', confirm_when_locked=True)
    s.change_server(DUN_LOIREAG)
    s.tutorial_menus(lambda: s.step_done(20, 8) and s.hook['playerReady'] == 1, 'BlackRose', confirm_when_locked=True)
    s.invite(BLACKROSE)
    s.gate((5, 18, 31))
    s.enter_dungeon()
    s.goto_point(2)
    s.settle()
    s.goto_point(1)
    s.tutorial_menus(lambda: s.done(20), 'nobody there', timeout=300, confirm_when_locked=True)


def g21(s):
    """Only Elk can join Kite to find Mia at Plenteous Smiling Hypha (portal 235)."""
    s.log_in()  # at Dun Loireag, where G20 ended
    s.change_server(MAC_ANU)
    s.tutorial_menus(lambda: s.step_done(21, 4) and s.hook['playerReady'] == 1, 'Mia and Elk', confirm_when_locked=True)
    s.cmd('remove_member', BLACKROSE)  # the party must be Kite and Elk alone
    s.talk(ELK)
    s.tutorial_menus(lambda: s.hook['playerReady'] == 1, 'Elk\'s request', confirm_when_locked=True)
    s.invite(ELK)
    s.gate((6, 19, 32))
    s.enter_dungeon()
    s.goto_point(1)
    s.settle()
    s.goto_point(2)
    s.defeat(lambda: s.step_done(21, 15), 'the portal', point=2)
    s.until('back in Mac Anu', lambda: s.done(21), 300)


def g22(s):
    """Collect four remedies for Piros, one per floor of Putrid Hot-blooded Scaffold."""
    s.to_desktop()
    s.top_page()
    s.until('the top page step', lambda: s.step_done(22, 1))
    s.log_in()
    s.tutorial_menus(lambda: s.step_done(22, 4) and s.hook['playerReady'] == 1, 'the potion', confirm_when_locked=True)
    s.invite(PIROS)
    s.gate((118, 134, 157))
    s.enter_dungeon()
    for point in range(1, 5):
        s.goto_point(point)
        # Only one chest in each room holds the remedy.
        while not s.step_done(22, 20 + point):
            s.open_chest()
            s.settle(30)
            # Give Piros time to react before trying a second chest in this room.
            wait('', lambda: s.step_done(22, 20 + point), 1, s.hook)
            s.player_ready()
    if not s.play_scene(lambda: s.done(22), 'Piros recovers'):  # it usually plays as the last remedy is taken
        s.goto_point(5)
    s.tutorial_menus(lambda: s.done(22), 'Piros recovers', timeout=300, confirm_when_locked=True)
    s.player_ready()
    s.log_out()  # out of the dungeon (Sprite Ocarina, Gate Out, log out): G23 starts at the top page


def g23(s):
    """Cancel the hack at Cursed Despaired Paradise to trigger mail 16. Debug mode supplies the missing cores."""
    words = (8, 21, 34)
    s.to_desktop()
    s.top_page()
    s.read_bbs((4, 3), (4, 4), (4, 5), (7, 0))
    s.log_out()
    s.read_mail(15)
    s.until('Paradise\'s keywords', lambda: s.step_done(23, 2))
    s.log_in()
    s.player_ready()
    s.cmd('change_server', DUN_LOIREAG)
    s.tutorial_menus(lambda: s.step_done(23, 5) and s.hook['playerReady'] == 1, 'BlackRose', confirm_when_locked=True)
    s.invite(BLACKROSE)
    s.settle()  # let the event update the gate restrictions
    s.cmd('chaos_gate', words[0] | words[1] << 10 | words[2] << 20, need=GATE_HACK_MENU)
    end = time.monotonic() + 300 + s.slack
    while not s.done(23):  # cancel the hack menu; OK only for the message boxes around it
        if time.monotonic() > end:
            raise StoryError(f'timed out: not enough virus cores (menu {s.hook["menuId"]})')
        if s.hook['menuId'] == MENU_GATE_HACK:
            s.tap(s.hook['padCancel'])
        elif s.hook['playerReady'] != 1:
            s.tap(s.hook['padOk'])
        time.sleep(0.3)


def g24(s):
    """Mistral gives key item 61 and opens Collapsed Momentary Spiral (portal 224)."""
    s.to_desktop()
    s.read_mail(16)
    s.until('mail 16 read', lambda: s.step_done(24, 3))
    s.log_in()
    s.player_ready()
    s.cmd('change_server', DUN_LOIREAG)
    s.tutorial_menus(lambda: s.step_done(24, 6) and s.hook['playerReady'] == 1, 'Mistral', confirm_when_locked=True)
    s.invite(MISTRAL)
    s.hack_gate((7, 20, 33))
    s.enter_dungeon()
    s.goto_point(1)
    s.settle()
    s.goto_point(2)
    s.defeat(lambda: s.step_done(24, 13), 'the Data Bug', point=2)
    s.until('back in Dun Loireag', lambda: s.done(24), 300)


def g25(s):
    """Return to Cursed Despaired Paradise with BlackRose for Aura's scene and key items 48 and 42."""
    s.to_desktop()
    s.read_mail(17)
    s.until('mail 17 read', lambda: s.step_done(25, 1))
    s.log_in()
    s.player_ready()
    s.cmd('change_server', DUN_LOIREAG)
    s.tutorial_menus(lambda: s.step_done(25, 8) and s.hook['playerReady'] == 1, 'BlackRose', confirm_when_locked=True)
    s.invite(BLACKROSE)
    s.hack_gate((8, 21, 34))
    s.enter_dungeon()
    s.goto_point(2)
    if not s.play_scene(lambda: s.done(25), 'point 2'):
        s.goto_point(1)
        s.tutorial_menus(lambda: s.done(25), 'the Aura scene', timeout=300, confirm_when_locked=True)


def g26(s):
    """Reopen Aqua Field via the BBS. Bob gives Buried Pagan Fiery Sands and item (12, 15)."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((6, 1), (6, 2), (6, 3), (6, 4))
    s.log_out()
    s.read_mail(18)
    s.until('mail 18 read', lambda: s.step_done(26, 2))
    s.top_page()
    s.read_bbs((8, 0))
    s.until('Aqua Field\'s keywords', lambda: s.step_done(26, 3))
    s.log_in()
    s.player_ready()
    s.cmd('change_server', MAC_ANU)
    s.gate((0, 13, 26))
    s.tutorial_menus(lambda: s.done(26), 'Bob', timeout=300, confirm_when_locked=True)


def g27(s):
    """Find Linda at Buried Pagan Fiery Sands to unlock Lonely Silent Great Seal."""
    s.log_in()
    s.player_ready()
    s.cmd('change_server', MAC_ANU)
    s.gate((9, 22, 35))
    s.enter_dungeon()
    s.goto_point(2)
    s.settle()
    s.goto_point(1)
    s.tutorial_menus(lambda: s.done(27), 'Linda', timeout=300, confirm_when_locked=True)


def g28(s):
    """Take key item 47 from the gouged room at Lonely Silent Great Seal to trigger mail 19."""
    s.log_in()
    s.player_ready()
    s.cmd('change_server', MAC_ANU)
    s.gate((10, 23, 36))
    s.enter_dungeon()
    s.goto_point(2)
    s.settle()
    s.goto_point(1)
    s.tutorial_menus(lambda: s.done(28), 'the gouged room', timeout=300, confirm_when_locked=True)


def g29(s):
    """Find Meg with BlackRose at Great Distant Fertile Land."""
    s.to_desktop()
    s.read_mail(19)
    s.until('mail 19 read', lambda: s.step_done(29, 3))
    s.log_in()
    s.player_ready()
    s.cmd('change_server', DUN_LOIREAG)
    s.tutorial_menus(lambda: s.step_done(29, 6) and s.hook['playerReady'] == 1, 'BlackRose', confirm_when_locked=True)
    s.invite(BLACKROSE)
    s.gate((11, 24, 37))
    s.enter_dungeon()
    s.goto_point(2)
    s.settle()
    s.goto_point(1)
    s.tutorial_menus(lambda: s.done(29), 'Meg', timeout=300, confirm_when_locked=True)


def g30(s):
    """Mail 21 opens Chosen Hopeless Nothingness. Bring BlackRose and drain Skeith."""
    s.to_desktop()
    s.top_page()
    s.read_bbs((6, 5), (6, 6))
    s.until('the BBS step', lambda: s.step_done(30, 1))
    s.log_out()  # the desktop arrival delivers mail 20
    s.read_mail(20)
    s.until('mail 20 read', lambda: s.step_done(30, 5))
    s.top_page()
    s.log_out()  # the next arrival delivers mails 21 and 22
    s.read_mail(21)
    s.until('Nothingness\'s keywords', lambda: s.step_done(30, 8))
    s.log_in()
    s.player_ready()
    s.cmd('change_server', DUN_LOIREAG)
    s.tutorial_menus(lambda: s.step_done(30, 11) and s.hook['playerReady'] == 1, 'BlackRose', confirm_when_locked=True)
    s.invite(BLACKROSE)
    s.gate((12, 25, 38))
    s.enter_dungeon()
    s.goto_point(2)
    s.tutorial_menus(lambda: s.hook['playerReady'] == 1, 'the bracelet', confirm_when_locked=True)
    s.goto_point(1)
    s.defeat(lambda: s.done(30) or s.step_done(30, 22), 'Skeith', timeout=600)
    s.until('back at the desktop', lambda: s.done(30), 300)
    # The hook advances G31's ending text. An extra tap can skip cutscene 15.
    s.until('the ending', lambda: s.done(31), 900)


SCENARIOS = {1: g1, 2: g2, 3: g3, 4: g4, 10: g10, 11: g11, 12: g12, 13: g13, 14: g14, 15: g15, 16: g16, 17: g17, 18: g18, 19: g19, 20: g20, 21: g21, 22: g22, 23: g23, 24: g24, 25: g25, 26: g26, 27: g27, 28: g28, 29: g29, 30: g30}
# G3 ends before its completion flag is set.
SCENARIO_DONE = {3: lambda s: s.step_done(3, 5)}
# The Aqua Field tutorials continue without a desktop save.
CONTINUES_IN_FIELD = (2, 3)
