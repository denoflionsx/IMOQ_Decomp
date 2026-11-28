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
    saveData->AddTradeCount(4, 25);  // party member past the retail slots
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
    if (ccKeywordKnown(keyword) || ccCheckEventBit(grp, bit) || ccSharedStorage()[storageSlot].id >= 0 || ccEnemyKills(enemy) || ccEventWordValue(lateEvent) || ccEventStatus(lateStatus)
        || WallOn(saveData, lateWallpaper)) {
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
int StartDataDrain()
{
    constexpr int kBasicDrainSkill = 2;
    ccChar* best = 0;
    float bestDist = 0.0f;
    for (ccChar* c = cmndEneRoot; c; c = c->cmndLink) {
        if (c->condition.dead || !ProtectBroken(c)) {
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

// Moves the player next to the nearest active magic portal, close enough for it to open
int GotoPortal()
{
    constexpr float kBeside = 150.0f;
    if (!g_entCtrl) {
        return 0;
    }
    ccEntryObj* best = 0;
    float bestDist = 0.0f;
    ccEntryObj* obj = g_entCtrl->mcHead;
    for (int i = 0; i < g_entCtrl->mcNum && obj; i++, obj = obj->next) {
        if (!obj->objFlag || obj->condition.dead) {
            continue;
        }
        const float dx = obj->pos[0] - plw.pw->pos[0];
        const float dy = obj->pos[1] - plw.pw->pos[1];
        const float dist = dx * dx + dy * dy;
        if (!best || dist < bestDist) {
            best = obj;
            bestDist = dist;
        }
    }
    if (!best) {
        return 0;
    }
    sceVu0CopyVector(plw.pw->pos, best->pos);
    plw.pw->pos[0] += kBeside;
    // posP is the player's position in player space, which is centred on the player: always zero
    // for the player itself (the player's update moves pos by it each frame)
    ZERO_VECTOR(plw.pw->posP);
    return kResultOk;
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

int RunCommand(imoq::TestCommand command, int arg)
{
    switch (command) {
    case imoq::TestCommand::Save:
        return OpenTestSlot() ? WriteTestSave() : kNoTestSlot;
    case imoq::TestCommand::Load:
        return OpenCard(arg, false) ? saveSys->ReadSlot() : kNoSaveDirectory;
    case imoq::TestCommand::SaveExtCheck:
        return SaveExtCheck();
    case imoq::TestCommand::EnterWorld:
        game->ChangeRequest(5, 8);
        game->ChangeArea(0, saveData->lastTown);
        return kResultOk;
    case imoq::TestCommand::EnterDungeon:
        game->ChangeArea(2, 0);
        return kResultOk;
    case imoq::TestCommand::GotoRoom: {
        // Swap the loaded room as GotoNextRoom does, then arrive inside the new room
        DUNGEON* dungeon = worldman->dungeon[game->GetDungeon()];
        if (!dungeon || !RoomExists(dungeon, dungeon->level, arg) || arg == game->block || !dungeon->room[dungeon->level][game->block]) {
            return 0;
        }
        dungeon->room[dungeon->level][game->block]->HitDisable();
        dungeon->DeleteRoom(dungeon->level, game->block);
        dungeon->SetRoom(dungeon->level, arg);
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
    case imoq::TestCommand::GotoPortal:
        return GotoPortal();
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

void ccTestTick()
{
    ccTestHook.frames = ccTestHook.frames + 1;
    if (ccTestArmed() && ccTestHook.trackAllocs && !ccAllocObserver) {
        ccAllocObserver = ObserveAlloc;
        ccFreeObserver = ObserveFree;
    }
    ccTestHook.heapUsed = ccHeap::useSize;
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
