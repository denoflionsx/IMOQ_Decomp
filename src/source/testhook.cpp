#include "source/testhook.h"
#include <algorithm>
#include "imoq/text.h"

#include "math.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "source/boss.h"
#include "source/dungeon.h"
#include "source/enemy.h"
#include "source/entctrl.h"
#include "source/gimmick.h"
#include "source/event.h"
#include "source/party.h"
#include "source/skill.h"
#include "source/spcchar.h"
#include "system/thread.h"
#include "source/gamectrl.h"
#include "source/mcard.h"
#include "system/sysmem.h"
#include "source/menu.h"
#include "system/libhit.h"
#include "source/player.h"
#include "source/mother.h"
#include "source/savext.h"
#include "source/sdmng.h"
#include "source/world_man.h"

volatile imoq::TestHook ccTestHook;

namespace {

// Memory card port the test commands and boot load use (the driver's choice, slot 1 by default)
int TestPort()
{
    return ccTestHook.cardPort == 1 ? 1 : 0;
}
constexpr int kResultOk = 1;

// Result codes for TestCommand::SaveExtCheck; each names the step that failed.
enum SaveExtCheckError : int {
    kNoSaveDirectory = -1,
    kWriteFailed = -2,
    kNotCleared = -3,
    kReadFailed = -4,
    kKeywordLost = -5,
    kEventBitLost = -6,
    kStorageLost = -7,
    kEnemyRecordLost = -8,
    kEventRecordLost = -9,
    kTableValueLost = -10,
    kKeyItemLost = -11,
    kTradeCountLost = -12,
    kNoTestSlot = -13,
    kEventStepLost = -14,
    kBbsKeysCollide = -15,
    kRoundTripFailed = -16,
    kNewFormatAccepted = -18,
    kOverflowAccepted = -19,
    kUnreadableExtensionLoaded = -22,
    kGameChangedByFailedLoad = -23,
    kNotSavePoint = -24,
};

// Live allocations while the driver tracks them (TestHook::trackAllocs), by address
struct AllocRecord {
    void* adrs; // nullptr: empty; kFreed: a freed entry probing must pass over
    unsigned int size;
    void* caller;
    int cycle;
};
constexpr int kAllocSlots = 16384;
void* const kFreed = reinterpret_cast<void*>(1);
AllocRecord allocRecords[kAllocSlots];

unsigned int AllocSlot(void* adrs)
{
    return static_cast<unsigned int>(reinterpret_cast<upointer>(adrs) >> 4) * 2654435761u % kAllocSlots;
}

void ObserveAlloc(void* adrs, unsigned int size, void* caller)
{
    unsigned int slot = AllocSlot(adrs);
    for (int probe = 0; probe < kAllocSlots; probe++, slot = (slot + 1) % kAllocSlots) {
        AllocRecord& r = allocRecords[slot];
        if (r.adrs == nullptr || r.adrs == kFreed || r.adrs == adrs) {
            r = { adrs, size, caller, ccTestHook.allocCycle };
            return;
        }
    }
    ccTestHook.allocOverflow = 1;
}

void ObserveFree(void* adrs)
{
    unsigned int slot = AllocSlot(adrs);
    for (int probe = 0; probe < kAllocSlots; probe++, slot = (slot + 1) % kAllocSlots) {
        AllocRecord& r = allocRecords[slot];
        if (r.adrs == nullptr) {
            return;
        }
        if (r.adrs == adrs) {
            r.adrs = kFreed;
            return;
        }
    }
}

// Groups live allocations made in tracking cycles first..last by caller and reports the callers
// holding the most bytes
int AllocCensus(int first, int last)
{
    constexpr int kCallers = 64;
    unsigned int callers[kCallers] = {};
    int counts[kCallers] = {};
    int bytes[kCallers] = {};
    for (const AllocRecord& r : allocRecords) {
        if (r.adrs == nullptr || r.adrs == kFreed || r.cycle < first || r.cycle > last) {
            continue;
        }
        const unsigned int caller = static_cast<unsigned int>(reinterpret_cast<upointer>(r.caller));
        int row = 0;
        while (row < kCallers && callers[row] != caller && callers[row] != 0) {
            row++;
        }
        if (row == kCallers) {
            continue;
        }
        callers[row] = caller;
        counts[row]++;
        bytes[row] += r.size;
    }
    for (int out = 0; out < imoq::kAllocCensusRows; out++) {
        int best = -1;
        for (int row = 0; row < kCallers; row++) {
            if (callers[row] && (best < 0 || bytes[row] > bytes[best])) {
                best = row;
            }
        }
        ccTestHook.censusCaller[out] = best >= 0 ? callers[best] : 0;
        ccTestHook.censusCount[out] = best >= 0 ? counts[best] : 0;
        ccTestHook.censusBytes[out] = best >= 0 ? bytes[best] : 0;
        if (best >= 0) {
            callers[best] = 0;
        }
    }
    return kResultOk;
}

// Selects slot on the test port and reads its directory's slot table. With create set, prepares
// the card for saving as the save menu does; otherwise a missing directory just fails.
bool OpenCard(int slot, bool create)
{
    saveSys->port = TestPort();
    saveSys->fileNum = slot;
    if (!create) {
        return saveSys->ReadInfo();
    }
    // As the save menu does: acknowledges a newly inserted card. An unformatted card (a new
    // emulator card) holds no data, so it is formatted, as the menu would offer to.
    if (ccMc->CheckPort(TestPort(), 0) == 2 && ccMc->Format(TestPort(), 0) == 8) {
        return false;
    }
    if (saveSys->ReadInfo()) {
        return true;
    }
    const int made = ccMc->MakeDir(TestPort(), 0);
    return made != 9 && made != 6;
}

// Saving checks use slot 1 of the test-only save directory (ccTestSaveDirActive), never the
// player's; without that directory they refuse to run.
bool OpenTestSlot()
{
    return ccTestSaveDirActive() && OpenCard(0, true);
}

int WriteTestSave()
{
    return saveSys->WriteSlot();
}

int SaveExtCheck()
{
    const int keyword = ccKeywordIdLimit() + 5;
    const int grp = 7;
    const int bit = ccEventStepBit(imoq::kEventStepMax + 3);
    const int storageSlot = std::ssize(saveData->plItemList) + 10;
    const ccItemList stored = { 3, 10, 7 };
    const int enemy = static_cast<int>(sizeof(saveData->enemyKillCount)) + 4; // past the retail table
    const int lateEvent = static_cast<int>(sizeof(saveData->eventFlag) / sizeof(slong)) + 88;
    const int lateStatus = static_cast<int>(sizeof(saveData->eventStatus)) + 10;

    if (!OpenTestSlot()) {
        return kNoTestSlot;
    }
    ccLearnKeyword(keyword);
    ccSetEventBit(grp, bit, true);
    ccSharedStorage()[storageSlot] = stored;
    saveData->AddEnemyKill(enemy);
    saveData->AddEnemyKill(enemy);
    saveData->SetEnemyKillArea(enemy, 1, 2, 3, 4);
    ccSetEventBit(lateEvent, 5, true);
    ccSetEventBit(lateEvent, 62, true); // complete
    ccSetEventStatus(lateStatus, 3);
    const int lateWallpaper = static_cast<int>(sizeof(saveData->dtWallpaperList) * 8) + 7;
    SetDesktopUnlocked(saveData, saveData->dtWallpaperList, SaveTable::Wallpaper, lateWallpaper);
    ccSetBbsState(saveData, 2, static_cast<int>(std::size(saveData->bbsList[0])) + 12, 3);
    const int keyItem = std::ssize(saveData->KeyItems()) - 1; // the last key item, past the retail table when there are more than 320
    saveData->AddItem(0, 15, keyItem, 2);
    saveData->AddTradeCount(4, 25); // party member past the retail slots
    saveData->AddTradeCount(4, 25);
    saveData->SetTradeCount(8, 300, 7); // NPC without a retail slot
    // Counters, quantities and earlier event steps carry over from the loaded slot, so compare
    // against what is being saved
    const int kills = ccEnemyKills(enemy);
    const int keyCount = saveData->GetItemNum(0, 15, keyItem);
    const slong lateEventWord = ccEventWordValue(lateEvent);
    const int memberTrades = saveData->CheckTradeCount(4, 25);

    if (WriteTestSave() != 0x101C) {
        return kWriteFailed;
    }

    saveExt.Clear();
    ccSyncExtensionFromSave();
    if (ccKeywordKnown(keyword) || ccCheckEventBit(grp, bit) || ccSharedStorage()[storageSlot].id >= 0 || ccEnemyKills(enemy) || ccEventWordValue(lateEvent)
        || ccEventStatus(lateStatus) || WallOn(saveData, lateWallpaper)) {
        return kNotCleared;
    }

    // Reload the slot table from the card so the checksum comparison uses what was written
    if (!saveSys->ReadInfo() || saveSys->ReadSlot() != 0x1017) {
        return kReadFailed;
    }
    if (!ccKeywordKnown(keyword)) {
        return kKeywordLost;
    }
    if (!ccCheckEventBit(grp, bit)) {
        return kEventBitLost;
    }
    const ccItemList& back = ccSharedStorage()[storageSlot];
    if (back.id != stored.id || back.category != stored.category || back.num != stored.num) {
        return kStorageLost;
    }
    const short* area = saveData->GetEnemyKillArea(enemy);
    if (ccEnemyKills(enemy) != kills || area[0] != 1 || area[1] != 2 || area[2] != 3 || area[3] != 4) {
        return kEnemyRecordLost;
    }
    if (ccEventWordValue(lateEvent) != lateEventWord || ccEventStatus(lateStatus) != 3) {
        return kEventRecordLost;
    }
    if (saveData->CheckTradeCount(4, 25) != memberTrades || saveData->CheckTradeCount(8, 300) != 7) {
        return kTradeCountLost;
    }
    if (saveData->GetItemNum(0, 15, keyItem) != keyCount) {
        return kKeyItemLost;
    }
    if (!WallOn(saveData, lateWallpaper) || ccBbsState(saveData, 2, static_cast<int>(std::size(saveData->bbsList[0])) + 12) != 3) {
        return kTableValueLost;
    }

    // An extension file from a newer build fails the load and leaves the game as it was; saving
    // again replaces it
    const unsigned int future[] = { 0x58514D49, 99, 0 };
    if (ccMc->SlotWrite(TestPort(), saveSys->fileNum, ccMcard::kSlotExt, future, sizeof(future)) != 0) {
        return kWriteFailed;
    }
    ccSetEventStatus(lateStatus, 9);
    if (saveSys->ReadSlot() == 0x1017) {
        return kUnreadableExtensionLoaded;
    }
    if (ccEventStatus(lateStatus) != 9) {
        return kGameChangedByFailedLoad;
    }
    if (WriteTestSave() != 0x101C || !saveSys->ReadInfo() || saveSys->ReadSlot() != 0x1017 || ccEventStatus(lateStatus) != 9) {
        return kReadFailed;
    }
    return kResultOk;
}

// Encoding checks on the live extension and on a file in another format version
int SaveFormatCheck()
{
    const int grp = 9;
    ccSetEventBit(grp, ccEventStepBit(125), true);
    ccSetEventBit(grp, ccEventStepBit(126), true);
    ccSetEventBit(grp, ccEventStepBit(400), true);
    if (!ccCheckEventBit(grp, ccEventStepBit(125)) || !ccCheckEventBit(grp, ccEventStepBit(126)) || !ccCheckEventBit(grp, ccEventStepBit(400))) {
        return kEventStepLost;
    }

    ccSetBbsState(saveData, 0, 4097, 3);
    ccSetBbsState(saveData, 1, 4097, 7);
    if (ccBbsState(saveData, 0, 4097) != 3 || ccBbsState(saveData, 1, 4097) != 7) {
        return kBbsKeysCollide;
    }

    imoq::Vector<unsigned char> buf(kSaveExtensionMaxBytes);
    const int size = saveExt.Write(buf.data(), std::ssize(buf));
    ccSaveExtension copy;
    if (size <= 0 || copy.Read(buf.data(), size) != ccSaveExtension::ReadResult::Ok || copy.tableValues.size() != saveExt.tableValues.size()
        || copy.eventSteps.size() != saveExt.eventSteps.size()) {
        return kRoundTripFailed;
    }

    const unsigned int future[] = { 0x58514D49, 99, 0 };
    if (copy.Read(reinterpret_cast<const unsigned char*>(future), sizeof(future)) != ccSaveExtension::ReadResult::Unsupported) {
        return kNewFormatAccepted;
    }

    if (saveExt.Write(buf.data(), 16) >= 0) {
        return kOverflowAccepted;
    }
    return kResultOk;
}

bool ProtectBroken(ccChar* c)
{
    if (c->base->type & 0x60) {
        return static_cast<ccEnemyParam*>(c->personality)->PPcount != 0;
    }
    if (c->base->type & 0x80) {
        return static_cast<ccBossParam*>(c->personality)->PPcount != 0;
    }
    return false;
}

// Target of a DataDrain command, held until the drain menu has frozen the world
ccChar* pendingDrainTarget = 0;

// Starts Data Drain the way the skill menu does once a target is confirmed: the menu runs
// kMenuDataDrain with the basic drain skill and the target holds still (affect 13). The skill menu
// has the world asleep when it does this, so the affect waits until the drain menu has frozen it
// (ApplyPendingDrain); applied earlier, the enemy would drain itself before the menu runs.
// The player could act through the menus: no menu open or requested (a Data Drain included), none
// banned. Moves and attacks wait for this, so they never cut into a drain or a scene.
bool PlayerFree()
{
    return plw.pw && ccMenu && !ccMenu->forbid && ccMenu->openReqNum < 0 && (ccMenu->menu < 0 || ccMenu->menu == kMenuIdle);
}

// An entry (enemy or portal) whose room is not the current one: inactive, not to be targeted
bool InactiveEntry(const ccChar* c)
{
    const auto inactiveIn = [c](ccEntryObj* obj, int num) {
        for (int i = 0; i < num && obj; i++, obj = obj->next) {
            if (static_cast<const ccChar*>(obj) == c) {
                return !obj->objFlag;
            }
        }
        return false;
    };
    return inactiveIn(g_entCtrl->enHead, g_entCtrl->enNum) || inactiveIn(g_entCtrl->mcHead, g_entCtrl->mcNum);
}

int StartDataDrain()
{
    constexpr int kBasicDrainSkill = 2;
    if (!PlayerFree()) {
        return 0;
    }
    ccChar* best = 0;
    float bestDist = 0.0f;
    for (ccChar* c = cmndEneRoot; c; c = c->cmndLink) {
        if (c->condition.dead || !ProtectBroken(c) || InactiveEntry(c)) {
            continue;
        }
        const float dx = c->pos[0] - plw.pw->pos[0];
        const float dy = c->pos[1] - plw.pw->pos[1];
        const float dist = dx * dx + dy * dy;
        if (!best || dist < bestDist) {
            best = c;
            bestDist = dist;
        }
    }
    if (!best) {
        return 0;
    }
    cmndTarget = best;
    cmndTargetFix = 1;
    pendingDrainTarget = best;
    ccMenu->itemNum = kBasicDrainSkill;
    // Mode 0: opening the menu puts the world to sleep
    ccMenu->openReqNum = kMenuOpenNoWindow | kMenuDataDrain;
    ccMenu->mode = 0;
    ccMenu->firstTime = 1;
    return kResultOk;
}

// The room the player stands in, from the floor's layout cells as DUNGEON::GotoNextRoom reads them;
// -1 off the layout
int RoomUnderPlayer(DUNGEON* dungeon)
{
    const auto& map = dungeon->realmap[dungeon->level];
    const int x = static_cast<int>(plw.pw->pos[0] / DUNGEON::kCellUnits);
    const int y = static_cast<int>(plw.pw->pos[1] / DUNGEON::kCellUnits);
    if (!map.Contains(x, y) || map[x][y].here >= dungeon->NoRoom()) {
        return -1;
    }
    return map[x][y].here;
}

// The room loaded on the current floor. game->block does not always name it: the stairs leave it 0
// although the floor's up-stair room is what loads. -1 when none is loaded.
int LoadedRoom(DUNGEON* dungeon)
{
    for (int i = 0; i < dungeon->room.Height(); i++) {
        if (dungeon->room[dungeon->level][i]) {
            return i;
        }
    }
    return -1;
}

// A room exists when some cell of the floor's layout belongs to it (the map the game uses to tell
// which room the player is in); generated and event dungeons alike, and indices can have gaps
bool RoomExists(DUNGEON* dungeon, int floor, int room)
{
    if (floor < 0 || floor >= std::ssize(dungeon->realmap) || room < 0 || room >= dungeon->NoRoom()) {
        return false;
    }
    const auto& map = dungeon->realmap[floor];
    for (int x = 0; x < map.Width(); x++) {
        for (int y = 0; y < map.Height(); y++) {
            if (map[x][y].here == room) {
                return true;
            }
        }
    }
    return false;
}

// Where to put the player in a room just loaded with SetRoom: just inside its nearest door. A
// room's position is the centre of its bounding square, which a corridor-shaped room may not cover.
void RoomArrival(DUNGEON* dungeon, int floor, int room, float* out)
{
    constexpr float kInsideDoor = 300.0f;
    sceVu0CopyVector(out, dungeon->pos[floor][room]);
    sceVu0FVECTOR centre;
    sceVu0FVECTOR door;
    sceVu0CopyVector(centre, out);
    if (!dungeon->GetNearDoorPosition(door, centre, floor, room)) {
        return;
    }
    const float dx = centre[0] - door[0];
    const float dy = centre[1] - door[1];
    const float dist = sqrtf(dx * dx + dy * dy);
    const float step = dist > kInsideDoor ? kInsideDoor / dist : 1.0f;
    out[0] = door[0] + dx * step;
    out[1] = door[1] + dy * step;
    out[2] = centre[2];
}

// Moves the player to target within the loaded area as walking does (ccPlayer::MapLoopAdjustPos):
// the world centre moves with the player, since terrain streaming and the freezing of distant
// objects follow it. The offset is taken in player space, so a wrapping field takes the short way.
void MovePlayer(float* target)
{
    sceVu0FVECTOR offset;
    ccTransPosW2P(offset, target);
    worldman->AddCenter(offset[0], offset[1]);
    plw.pw->pos[0] += offset[0];
    plw.pw->pos[1] += offset[1];
    plw.pw->W2MPos(plw.pw->pos, plw.pw->pos);
    // posP is the player's position in player space, which is centred on the player: always zero
    // for the player itself (the player's update moves pos by it each frame)
    ZERO_VECTOR(plw.pw->posP);
}

// Squared distance from the player in player space (the short way round a wrapping field)
float DistanceSq(float* pos)
{
    sceVu0FVECTOR offset;
    ccTransPosW2P(offset, pos);
    return offset[0] * offset[0] + offset[1] * offset[1];
}

// A magic portal not yet opened. The portal gimmick (ccMagicCircle, type 1 id 15) opens when the player
// comes near (actNum leaves 0) and removes itself once open; one in a dungeon room that is not
// loaded keeps objFlag clear, so only its own state counts. Other entries on the portal list count
// while active.
bool IsClosedPortal(const ccEntryObj* obj)
{
    constexpr int kPortalGimmick = 15;
    if (obj->entParam.type == 1 && obj->entParam.id == kPortalGimmick) {
        return static_cast<const ccGimmick*>(obj)->actNum == 0;
    }
    return obj->entParam.type == 0 && obj->objFlag && !obj->condition.dead;
}

// Swaps the loaded dungeon room for another on this floor, as GotoNextRoom does (every room loaded
// on the floor is unloaded first)
void SwapRoom(DUNGEON* dungeon, int room)
{
    for (int i = 0; i < dungeon->room.Height(); i++) {
        if (dungeon->room[dungeon->level][i]) {
            dungeon->room[dungeon->level][i]->HitDisable();
            dungeon->DeleteRoom(dungeon->level, i);
        }
    }
    dungeon->SetRoom(dungeon->level, room);
}

// Moves the player beside the nearest magic portal not yet opened, close enough for it to open.
// In a dungeon only this floor's portals count, and one in another room is reached by walking into
// that room (a scene change: result 2). Result 0 when none is left.
// GotoPortal's arg: which portals count
constexpr int kFieldPortals = 0; // the field's or dungeon floor's own
constexpr int kScenePortals = 2; // only those a scene brought
constexpr int kPortalBusy = 3; // result while the player cannot act

// Whether a portal counts for GotoPortal's arg; a scene's portal (entRoot 0) opens when the story
// calls for it, so only on request
bool PortalWanted(const ccEntryObj* obj, int which)
{
    const bool scene = obj->entParam.entRoot == 0;
    return IsClosedPortal(obj) && (scene ? which != kFieldPortals : which != kScenePortals);
}

// Calls f(obj) for every portal entry on both lists
template <typename F> void ForEachPortalEntry(F f)
{
    for (auto [obj, num] : { std::pair { g_entCtrl->mcHead, g_entCtrl->mcNum }, std::pair { g_entCtrl->gimHead, g_entCtrl->gimNum } }) {
        for (int i = 0; i < num && obj; i++, obj = obj->next) {
            f(obj);
        }
    }
}

// Rooms on the current floor joined by a door: the map's door cells, and each room's exits in the
// floor's room data (a story dungeon's doors may warp to a room elsewhere on the floor)
imoq::Vector<imoq::Vector<int> > FloorDoors(DUNGEON* dungeon)
{
    const int rooms = dungeon->NoRoom();
    imoq::Vector<imoq::Vector<int> > doors(rooms);
    const auto join = [&](int a, int b) {
        if (a >= 0 && b >= 0 && a < rooms && b < rooms && a != b && std::find(doors[a].begin(), doors[a].end(), b) == doors[a].end()) {
            doors[a].push_back(b);
            doors[b].push_back(a);
        }
    };
    const auto& map = dungeon->realmap[dungeon->level];
    for (int x = 0; x < map.Width(); x++) {
        for (int y = 0; y < map.Height(); y++) {
            join(map[x][y].here, map[x][y].next);
        }
    }
    for (const ROOMDATA& room : dungeon->roomdata) {
        if (room.floor != dungeon->level) {
            continue;
        }
        const int exits[] = { room.next0, room.next1, room.next2, room.next3 };
        for (int d = 0; d < std::ssize(exits); d++) {
            if (room.dirc & (1 << d)) {
                join(room.index, exits[d]);
            }
        }
    }
    return doors;
}

// Rooms on the current floor holding an event point: entering one starts its scene
imoq::Vector<bool> EventRooms(DUNGEON* dungeon)
{
    imoq::Vector<bool> event(dungeon->NoRoom(), false);
    for (int i = 0; i < std::ssize(eventMng->evPoint); i++) {
        const ccEvPoint* p = eventMng->GetEvPoint(i);
        if (p->evnum > 0 && p->floor == dungeon->level && p->block >= 0 && p->block < std::ssize(event)) {
            event[p->block] = true;
        }
    }
    return event;
}

// Dungeon portals in the order the rooms connect: a breadth-first walk from the loaded room through
// doors, first without entering a room that starts an event (those come last). Walks one room
// toward the nearest room with a wanted portal (result 2), or stands beside the portal when it is in
// this room (1). 0 when none is left on the floor.
int GotoDungeonPortal(DUNGEON* dungeon, int which)
{
    constexpr float kBeside = 150.0f;
    const int here = RoomUnderPlayer(dungeon) >= 0 ? RoomUnderPlayer(dungeon) : LoadedRoom(dungeon);
    if (here < 0) {
        return 0;
    }
    const int rooms = dungeon->NoRoom();
    imoq::Vector<bool> portalIn(rooms, false);
    ForEachPortalEntry([&](ccEntryObj* obj) {
        if (PortalWanted(obj, which) && obj->entParam.floor == dungeon->level && obj->entParam.block >= 0 && obj->entParam.block < rooms) {
            portalIn[obj->entParam.block] = true;
        }
    });
    const auto doors = FloorDoors(dungeon);
    const auto event = EventRooms(dungeon);
    for (const bool throughEvents : { false, true }) {
        imoq::Vector<int> from(rooms, -1);
        imoq::Vector<int> queue;
        queue.push_back(here);
        from[here] = here;
        for (int q = 0; q < std::ssize(queue); q++) {
            const int room = queue[q];
            if (portalIn[room]) {
                if (room == here) {
                    ccEntryObj* best = 0;
                    ForEachPortalEntry([&](ccEntryObj* obj) {
                        if (!best && PortalWanted(obj, which) && obj->entParam.floor == dungeon->level && obj->entParam.block == here) {
                            best = obj;
                        }
                    });
                    sceVu0FVECTOR beside;
                    sceVu0CopyVector(beside, best->pos);
                    beside[0] += kBeside;
                    MovePlayer(beside);
                    return kResultOk;
                }
                int step = room;
                while (from[step] != here) {
                    step = from[step];
                }
                SwapRoom(dungeon, step);
                sceVu0FVECTOR arrive;
                RoomArrival(dungeon, dungeon->level, step, arrive);
                sceVu0CopyVector(worldman->position, arrive);
                game->ChangeScene(-2, -2, -2, -2, -2, step);
                return 2;
            }
            for (const int next : doors[room]) {
                if (from[next] < 0 && (throughEvents || !event[next])) {
                    from[next] = room;
                    queue.push_back(next);
                }
            }
        }
    }
    return 0;
}

int GotoPortal(int which)
{
    constexpr float kBeside = 150.0f;
    if (!g_entCtrl) {
        return 0;
    }
    if (!PlayerFree()) {
        return kPortalBusy; // a message or menu is up: try again
    }
    if (game->GetArea() == 2) {
        return GotoDungeonPortal(worldman->dungeon[game->GetDungeon()], which);
    }
    ccEntryObj* best = 0;
    float bestDist = 0.0f;
    ForEachPortalEntry([&](ccEntryObj* obj) {
        const float dist = DistanceSq(obj->pos);
        if (PortalWanted(obj, which) && (!best || dist < bestDist)) {
            best = obj;
            bestDist = dist;
        }
    });
    if (!best) {
        return 0;
    }
    sceVu0FVECTOR beside;
    sceVu0CopyVector(beside, best->pos);
    beside[0] += kBeside;
    MovePlayer(beside);
    return kResultOk;
}

// Story actions (see TestCommand); each mirrors the game's menu for the same choice

int ReadMail(int msg)
{
    // The mail viewer marks an opened mail read unless it already holds a reply choice
    const int state = saveData->GetMailStatus(msg);
    if (game->GetStatus() != 2 || state < 1 || state > 6) {
        return 0;
    }
    if (state != 5 && state != 6) {
        saveData->SetMailStatus(msg, 4);
    }
    return kResultOk;
}

int ReadBbs(int thread, int post)
{
    // The BBS marks a post read (state 3) once it has been opened; locked posts are not listed
    if (game->GetStatus() != 3 || !ccBbsState(saveData, thread, post)) {
        return 0;
    }
    ccSetBbsState(saveData, thread, post, 3);
    return kResultOk;
}

int TalkTo(int type, int code)
{
    // The action button on the targeted character: an event that registered the target takes it
    ccChar* target = ccCheckTargetTypeId(1 << type, code);
    if (!target || !plw.pw) {
        return 0;
    }
    cmndTarget = target;
    return eventMng->CheckOperate(9, 0) ? 2 : kResultOk;
}

void ThreadPartyAdd(ccTscb* tscb)
{
    // As the party menu's join thread: loading the member needs a thread of its own
    tscb->mask |= 0x12;
    tscb->name = "TEST PARTY ADD";
    ccPartyManager.AddMember(tscb->param[1]);
    tscb->param[0] = 0;
    for (;;) {
        tscb->Breath(1);
    }
}

int AddMember(int id)
{
    // Member Address: an address the player holds, a free party slot, someone not already along
    constexpr int kPartyMax = 3;
    if (id <= 0 || id >= 32 || !(saveData->partyMemberCall & (1 << id)) || ccPartyManager.GetNum() >= kPartyMax || ccPartyManager.CheckMemberID(id) != -1) {
        return 0;
    }
    ccTscb* tscb = ccStartThread(reinterpret_cast<void (*)(void*)>(ThreadPartyAdd), 0x22, 0x1000);
    tscb->SetParam(0, 1);
    tscb->SetParam(1, id);
    return kResultOk;
}

// The action button on the nearest unopened treasure box in this area: step beside it and open the
// item box menu on it, as the game control does for a target of that type (the menu opens the box
// and hands over its item). 0 when none is left or the action is refused, 3 while not free.
constexpr int kChestApproach = 2;

int OpenChest()
{
    constexpr int kItemBoxType = 0x4000; // base->type: an item box (gamectrl's action button)
    constexpr float kBeside = 150.0f;
    if (game->GetStatus() != 5 || !g_entCtrl) {
        return 0;
    }
    if (!PlayerFree()) {
        return kPortalBusy;
    }
    ccEntryObj* best = 0;
    float bestDist = 0.0f;
    ccEntryObj* obj = g_entCtrl->gimHead;
    for (int i = 0; i < g_entCtrl->gimNum && obj; i++, obj = obj->next) {
        if (!obj->objFlag || !(obj->base->type & kItemBoxType) || static_cast<const ccGimmick*>(obj)->actNum >= 2) {
            continue;
        }
        const float dist = DistanceSq(obj->pos);
        if (!best || dist < bestDist) {
            best = obj;
            bestDist = dist;
        }
    }
    if (!best) {
        return 0;
    }
    if (!ccCheckTarget(best)) {
        // A box becomes a target once the player has been near it: walk up first (result 2)
        sceVu0FVECTOR beside;
        sceVu0CopyVector(beside, best->pos);
        beside[0] += kBeside;
        MovePlayer(beside);
        return kChestApproach;
    }
    if (!eventMng->CheckOperate(9, 0)) {
        return 0;
    }
    cmndTarget = best;
    cmndTargetFix = 1; // held, or the nearest target (a party member beside Kite) replaces it
    ccMenu->openReqNum = kMenuOpenNoWindow | kMenuItemBox;
    ccMenu->mode = 1;
    ccMenu->firstTime = 1;
    return kResultOk;
}

// The party menu's dismiss: member id leaves the party
int RemoveMember(int id)
{
    if (game->GetStatus() != 5 || !PlayerFree() || id <= 0) {
        return 0;
    }
    const int slot = ccPartyManager.CheckMemberID(id);
    if (slot <= 0) {
        return 0;
    }
    ccPartyManager.DelMember(slot);
    return kResultOk;
}

constexpr int kGateHackMenu = 2;
bool gateHackFill = false; // TestCommand::FillGateHack, for the gate hack menu's loop

int ChaosGate(int w0, int w1, int w2)
{
    // The Chaos Gate menu's word entry: events see the words and may refuse; an unhacked protected
    // area opens the gate hack menu (result 2: the player confirms it there); otherwise the party
    // transfers
    if (game->GetArea() != 0) {
        return 0;
    }
    worldman->SimGenerateCode(w0, w1, w2);
    if (!eventMng->CheckAreaCode(w0, w1, w2)) {
        return 0;
    }
    if (worldman->GetEventAreaNumber()) {
        EVENTAREA_INFO* info = worldman->GetEventAreaInfo();
        const bool broken = saveData->protectArea[info->code / 32] & (1 << (info->code % 32));
        if (!broken && info->server == game->GetServer() && (info->protect[1] || info->protect[3] || info->protect[5] || info->protect[7])) {
            // As the gate menu's ChangeMenu(kMenuGtHack): the hack menu transfers with temp's words
            ccMenu->temp[0] = w0;
            ccMenu->temp[1] = w1;
            ccMenu->temp[2] = w2;
            ccMenu->openReqNum = kMenuGtHack;
            ccMenu->mode = 0;
            ccMenu->firstTime = 1;
            return kGateHackMenu;
        }
    }
    ccSpcManager.DeleteNoPartyMember();
    if (!worldman->GetEventAreaNumber()) {
        saveData->SetGateRecord(game->GetServer(), w0 * 1000000 + w1 * 1000 + w2);
    }
    saveData->areaCount = std::min(saveData->areaCount + 1, 10000);
    worldman->SetGenerateCode(w0, w1, w2);
    return kResultOk;
}

int EventPoint(int num)
{
    for (int i = 0; i < std::ssize(eventMng->evPoint); i++) {
        ccEvPoint* p = eventMng->GetEvPoint(i);
        if (p->evnum == num) {
            return p->floor << 16 | p->block;
        }
    }
    return -1;
}

int Descend()
{
    if (!PlayerFree()) {
        return 0;
    }
    // As DUNGEON::GotoNextRoom from the down-stair room, then the world manager's floor change
    DUNGEON* dungeon = worldman->dungeon[game->GetDungeon()];
    if (!dungeon || game->GetArea() != 2 || dungeon->level + 1 >= dungeon->maxFloor || LoadedRoom(dungeon) < 0) {
        return 0;
    }
    const int level = dungeon->level;
    const int here = LoadedRoom(dungeon);
    dungeon->room[level][here]->HitDisable();
    dungeon->DeleteRoom(level, here);
    sceVu0CopyVector(worldman->position, dungeon->startpos[level + 1][0]);
    dungeon->SetRoom(level + 1, dungeon->UpRoom[level + 1]);
    dungeon->level++;
    game->ChangeScene(2, -2, -2, -2, dungeon->level, 0);
    return kResultOk;
}

// Stands the player on event marker num, where the "near marker" condition looks
int GotoMarker(int num)
{
    if (!PlayerFree()) {
        return 0;
    }
    sceVu0FVECTOR pos;
    if (game->GetStatus() != 5 || !plw.pw || !ccEventMarkerPos(num, pos)) {
        return 0;
    }
    MovePlayer(pos);
    return kResultOk;
}

int Ascend()
{
    if (!PlayerFree()) {
        return 0;
    }
    // As DUNGEON::GotoNextRoom from the up-stair room, then the world manager's floor change
    DUNGEON* dungeon = worldman->dungeon[game->GetDungeon()];
    if (!dungeon || game->GetArea() != 2 || dungeon->level == 0 || LoadedRoom(dungeon) < 0) {
        return 0;
    }
    const int level = dungeon->level;
    const int here = LoadedRoom(dungeon);
    dungeon->room[level][here]->HitDisable();
    dungeon->DeleteRoom(level, here);
    sceVu0CopyVector(worldman->position, dungeon->startpos[level - 1][1]);
    dungeon->SetRoom(level - 1, dungeon->DownRoom[level - 1]);
    dungeon->level--;
    game->ChangeScene(2, -2, -2, -2, dungeon->level, dungeon->GetDownRoom());
    return kResultOk;
}

constexpr int kAttackBusy = 2;

int Attack()
{
    if (!PlayerFree()) {
        return kAttackBusy; // a message or menu is up: try again
    }
    // The action button on an enemy: a normal attack (skill 1) held on that target
    ccChar* best = 0;
    float bestDist = 0.0f;
    for (ccChar* c = cmndEneRoot; c; c = c->cmndLink) {
        if (c->condition.dead || !(c->base->type & 0xE0) || InactiveEntry(c)) {
            continue;
        }
        const float dx = c->pos[0] - plw.pw->pos[0];
        const float dy = c->pos[1] - plw.pw->pos[1];
        if (!best || dx * dx + dy * dy < bestDist) {
            best = c;
            bestDist = dx * dx + dy * dy;
        }
    }
    if (!best) {
        return 0;
    }
    if (ccSkillCheck(plw.pw)) {
        return kAttackBusy; // an enemy is there, but the player is still in the last attack
    }
    cmndTarget = best;
    cmndTargetFix = 1;
    ccSkillRequest(plw.pw, best, 1);
    ccMenu->plAttack = 1;
    return kResultOk;
}

// FinishTutorialMenu, carried out by the menu thread (ccTestMenuFrame)
enum class TutorialFinish {
    Idle,
    Requested,
    Joining, // Orca is being added (the party tutorial's join thread)
};
TutorialFinish tutorialFinish = TutorialFinish::Idle;
ccTscb* tutorialJoin = 0;
constexpr int kTutorialPartner = 2; // Orca: the party tutorial invites him (PartyInMenuT faceNum)

bool PartyTutorialMenu(int menu)
{
    return menu == kMenuPersonalT || menu == kMenuPartyT || menu == kMenuPartyInT;
}

bool TutorialMenu(int menu)
{
    switch (menu) {
    case kMenuGateT:
    case kMenuGtNewT:
    case kMenuPersonalTS:
    case kMenuSkillT:
    case kMenuTargetT:
    case kMenuChatT:
    case kMenuItemBoxT:
    case kMenuItemBoxT2:
        return true;
    default:
        return PartyTutorialMenu(menu);
    }
}

int FinishTutorialMenu()
{
    if (!ccMenu || !TutorialMenu(ccMenu->menu) || tutorialFinish != TutorialFinish::Idle) {
        return 0;
    }
    tutorialFinish = TutorialFinish::Requested;
    return kResultOk;
}

int ChangeServer(int town)
{
    // Chaos Gate "Other Servers" (operation 16): an unlocked town other than this one
    if (game->GetArea() != 0 || town < 0 || town >= 16 || town == game->town || !(saveData->townMoveFlag & (1 << town)) || !eventMng->CheckOperate(16, 0)) {
        return 0;
    }
    ccSpcManager.DeleteNoPartyMember();
    game->ChangeArea(0, town);
    return kResultOk;
}

int RunCommand(imoq::TestCommand command, int arg)
{
    switch (command) {
    case imoq::TestCommand::Save:
        // Where the player can save: the desktop, the top page, or a town (not fields and dungeons)
        if (game->GetStatus() == 5 && game->GetArea() != 0) {
            return kNotSavePoint;
        }
        if (!OpenTestSlot()) {
            return kNoTestSlot;
        }
        return WriteTestSave() == 0x101C ? kResultOk : kWriteFailed;
    case imoq::TestCommand::Load:
        return OpenCard(arg, false) ? saveSys->ReadSlot() : kNoSaveDirectory;
    case imoq::TestCommand::SaveExtCheck:
        return SaveExtCheck();
    case imoq::TestCommand::EnterWorld:
        game->ChangeRequest(5, 8);
        game->ChangeArea(0, saveData->lastTown);
        return kResultOk;
    case imoq::TestCommand::EnterDungeon:
        // Touching the field's door: its dungeon, or in a field built from blocks (Hidden Forbidden
        // Holy Ground) the other block
        if (game->GetArea() != 1 || !plw.pw) {
            return 0;
        }
        worldman->Enter(plw.pw->pos);
        return kResultOk;
    case imoq::TestCommand::GotoRoom: {
        if (!PlayerFree()) {
            return 0;
        }
        // Swap the loaded room as GotoNextRoom does, then arrive inside the new room
        DUNGEON* dungeon = worldman->dungeon[game->GetDungeon()];
        // Refused when already there (both the loaded room and the scene's block)
        if (!dungeon || !RoomExists(dungeon, dungeon->level, arg) || (arg == LoadedRoom(dungeon) && arg == game->block) || LoadedRoom(dungeon) < 0) {
            return 0;
        }
        SwapRoom(dungeon, arg);
        sceVu0FVECTOR arrive;
        RoomArrival(dungeon, dungeon->level, arg, arrive);
        sceVu0CopyVector(worldman->position, arrive);
        game->ChangeScene(-2, -2, -2, -2, -2, arg);
        return kResultOk;
    }
    case imoq::TestCommand::CheckFloor: {
        // Cast down through the player as the dungeon minimap does when it samples rooms
        sceVu0FVECTOR top;
        sceVu0FVECTOR bottom;
        sceVu0CopyVector(top, plw.pw->pos);
        sceVu0CopyVector(bottom, plw.pw->pos);
        top[2] += 1500.0f;
        bottom[2] -= 500.0f;
        return ccHitCheckLM(top, bottom, 0xFFFFFFFF) != -1.0f ? kResultOk : 0;
    }
    case imoq::TestCommand::GiveItem:
        saveData->AddItem(0, arg >> 16, arg & 0xFFFF, 1);
        return kResultOk;
    case imoq::TestCommand::OpenMenu:
        ccMenu->openReqNum = arg;
        ccMenu->mode = 0;
        ccMenu->firstTime = 1;
        return kResultOk;
    case imoq::TestCommand::ReadMail:
        return ReadMail(arg);
    case imoq::TestCommand::ReadBbs:
        return ReadBbs(arg >> 16, arg & 0xFFFF);
    case imoq::TestCommand::Operate:
        return eventMng->CheckOperate(arg, 0) ? kResultOk : 0;
    case imoq::TestCommand::TalkTo:
        return TalkTo(arg >> 16, arg & 0xFFFF);
    case imoq::TestCommand::AddMember:
        return AddMember(arg);
    case imoq::TestCommand::ChaosGate:
        return ChaosGate(arg & 0x3FF, (arg >> 10) & 0x3FF, (arg >> 20) & 0x3FF);
    case imoq::TestCommand::EventPoint:
        return EventPoint(arg);
    case imoq::TestCommand::Descend:
        return Descend();
    case imoq::TestCommand::Attack:
        return Attack();
    case imoq::TestCommand::ChangeServer:
        return ChangeServer(arg);
    case imoq::TestCommand::FinishTutorialMenu:
        return FinishTutorialMenu();
    case imoq::TestCommand::OpenChest:
        return OpenChest();
    case imoq::TestCommand::RemoveMember:
        return RemoveMember(arg);
    case imoq::TestCommand::FillGateHack:
        // Carried out by the gate hack menu's own loop (GCMN code), which takes the request
        if (ccMenu->menu != kMenuGtHack) {
            return 0;
        }
        gateHackFill = true;
        return kResultOk;
    case imoq::TestCommand::GotoMarker:
        return GotoMarker(arg);
    case imoq::TestCommand::Ascend:
        return Ascend();
    case imoq::TestCommand::GotoPortal:
        return GotoPortal(arg);
    case imoq::TestCommand::DataDrain:
        return StartDataDrain();
    case imoq::TestCommand::AllocCensus:
        return AllocCensus(arg & 0xFFFF, arg >> 16);
    case imoq::TestCommand::SaveFormatCheck:
        return SaveFormatCheck();
    case imoq::TestCommand::LogOut:
        game->ChangeRequest(3, 7);
        return kResultOk;
    case imoq::TestCommand::Warp:
        worldman->SetGenerateCode(arg & 0x3FF, (arg >> 10) & 0x3FF, (arg >> 20) & 0x3FF);
        return kResultOk;
    case imoq::TestCommand::None:
        break;
    }
    return 0;
}

} // namespace

bool ccTestSaveDirActive()
{
    return ccTestArmed() && ccTestHook.testSaveDir;
}

bool ccTestArmed()
{
    return ccTestHook.magic == imoq::kTestHookMagic;
}

bool ccTestBootActive()
{
    return ccTestArmed() && ccTestHook.boot != imoq::TestBoot::Normal;
}

void ccTestMenuFrame()
{
    switch (tutorialFinish) {
    case TutorialFinish::Idle:
        break;
    case TutorialFinish::Requested:
        if (!TutorialMenu(ccMenu->menu)) {
            tutorialFinish = TutorialFinish::Idle;
        }
        else if (PartyTutorialMenu(ccMenu->menu) && ccPartyManager.CheckMemberID(kTutorialPartner) == -1) {
            // As PartyInMenuT: the join thread adds Orca, then the menu shows his face and closes
            tutorialJoin = ccStartThread(reinterpret_cast<void (*)(void*)>(ThreadPartyAdd), 0x22, 0x1000);
            tutorialJoin->SetParam(0, 1);
            tutorialJoin->SetParam(1, kTutorialPartner);
            tutorialFinish = TutorialFinish::Joining;
        }
        else {
            ccMenu->CloseMenu();
            tutorialFinish = TutorialFinish::Idle;
        }
        break;
    case TutorialFinish::Joining:
        if (!tutorialJoin->param[0]) {
            ccDeleteThread(tutorialJoin);
            tutorialJoin = 0;
            ccMenu->SetMenuFace(kTutorialPartner);
            ccMenu->CloseMenu();
            tutorialFinish = TutorialFinish::Idle;
        }
        break;
    }
}

unsigned int ccTestTakePadTap()
{
    if (!ccTestArmed() || !ccTestHook.padTap) {
        return 0;
    }
    const unsigned int tap = ccTestHook.padTap;
    ccTestHook.padTap = 0;
    return tap;
}

bool ccTestSkipStreams()
{
    return ccTestBootActive() && !ccTestHook.playStreams;
}

void ccTestApplyBootOptions()
{
    if (ccTestArmed() && ccTestHook.bootVoice) {
        saveData->voice = ccTestHook.bootVoice - 1;
    }
}

bool ccTestBootNewGame()
{
    return ccTestArmed() && ccTestHook.boot == imoq::TestBoot::NewGame;
}

// TestBoot::LoadSlot: the demo thread requests the load and the save system's thread performs it
// (ccTestRunBootLoad), since that thread is still using the card for its boot check and card
// commands must not interleave.
enum class BootLoad {
    Idle,
    Requested,
    Done,
};
static BootLoad bootLoad = BootLoad::Idle;
static bool bootLoadOk = false;

bool ccTestBootLoadSlot()
{
    if (!ccTestArmed() || ccTestHook.boot != imoq::TestBoot::LoadSlot) {
        return false;
    }
    if (bootLoad == BootLoad::Idle) {
        bootLoad = BootLoad::Requested;
    }
    if (bootLoad != BootLoad::Done) {
        return false;
    }
    if (!bootLoadOk) {
        ccTestHook.boot = imoq::TestBoot::Normal; // try once; the driver reports the failure
    }
    return bootLoadOk;
}

bool ccTestRunBootLoad()
{
    if (bootLoad != BootLoad::Requested) {
        return false;
    }
    const int vol = ccTestHook.bootVolume;
    const int slot = ccTestHook.bootSlot;
    bootLoadOk = vol >= 1 && vol <= imoq::kUnifiedSaveVolume && slot >= 0 && slot < imoq::kSaveSlotCount;
    if (bootLoadOk) {
        saveSys->port = TestPort();
        saveSys->fileNum = slot;
        bootLoadOk = saveSys->ReadInfo(vol) && saveSys->ReadSlot(vol) == 0x1017;
    }
    ccTestHook.result = bootLoadOk ? kResultOk : kReadFailed;
    bootLoad = BootLoad::Done;
    return true;
}

bool ccTestTakeGateHackFill()
{
    const bool requested = gateHackFill;
    gateHackFill = false;
    return requested;
}

void ccTestTick()
{
    ccTestHook.frames = ccTestHook.frames + 1;
    if (ccTestArmed() && ccTestHook.trackAllocs && !ccAllocObserver) {
        ccAllocObserver = ObserveAlloc;
        ccFreeObserver = ObserveFree;
    }
    ccTestHook.heapUsed = ccHeap::useSize;
    if (saveData) {
        ccTestHook.padOk = saveData->assignPADok;
    }
}

void ccTestOnFrame()
{
    if (pendingDrainTarget && ccMenu && ccMenu->menu == kMenuDataDrain) {
        pendingDrainTarget->EntryAffect(plw.pw, 13, 0, 0, 0);
        pendingDrainTarget = 0;
    }
    if (!ccTestArmed() || ccTestHook.command == imoq::TestCommand::None) {
        return;
    }
    ccTestHook.result = RunCommand(ccTestHook.command, ccTestHook.arg);
    ccTestHook.seq = ccTestHook.seq + 1;
    ccTestHook.command = imoq::TestCommand::None;
}

void ccTestOnScene(int scene)
{
    ccTestHook.scene = scene;
    ccTestHook.playerReady = 0;
    ccTestHook.toppageMode = 0;
    ccTestHook.bbsReady = 0;
    ccTestHook.sceneSerial = ccTestHook.sceneSerial + 1;
}
