#include "source/testhook.h"
#include "imoq/text.h"

#include "string.h"
#include "source/ccSaveData.h"
#include "source/dungeon.h"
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

constexpr int kTestPort = 0;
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
    kOldFormatMisread = -17,
    kNewFormatAccepted = -18,
    kOverflowAccepted = -19,
    kFailedSaveNotReported = -20,
    kFailedSaveNotRecovered = -21,
    kUnreadableExtensionLoaded = -22,
    kGameChangedByFailedLoad = -23,
};

imoq::TestWriteFault pendingFault = imoq::TestWriteFault::None;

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

bool OpenCard(int slot)
{
    saveSys->port = kTestPort;
    saveSys->fileNum = slot;
    if (saveSys->ReadInfo()) {
        return true;
    }
    const int made = ccMc->MakeDir(kTestPort, 0);
    return made != 9 && made != 6;
}

// Saving checks use slot 1 of the test-only save directory (ccTestSaveDirActive), never the
// player's; without that directory they refuse to run.
bool OpenTestSlot()
{
    return ccTestSaveDirActive() && OpenCard(0);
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
    const int keyCount = saveData->GetItemNum(0, 15, keyItem) + 2;
    saveData->AddItem(0, 15, keyItem, 2);
    saveData->AddTradeCount(4, 25);  // party member past the retail slots
    saveData->AddTradeCount(4, 25);
    saveData->SetTradeCount(8, 300, 7); // NPC without a retail slot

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
    if (ccEnemyKills(enemy) != 2 || area[0] != 1 || area[1] != 2 || area[2] != 3 || area[3] != 4) {
        return kEnemyRecordLost;
    }
    if (ccEventWordValue(lateEvent) != ((static_cast<slong>(1) << 5) | imoq::kEventCompleteBit) || ccEventStatus(lateStatus) != 3) {
        return kEventRecordLost;
    }
    if (saveData->CheckTradeCount(4, 25) != 1 || saveData->CheckTradeCount(8, 300) != 7) {
        return kTradeCountLost;
    }
    if (saveData->GetItemNum(0, 15, keyItem) != keyCount) {
        return kKeyItemLost;
    }
    if (!WallOn(saveData, lateWallpaper) || ccBbsState(saveData, 2, static_cast<int>(std::size(saveData->bbsList[0])) + 12) != 3) {
        return kTableValueLost;
    }
    return kResultOk;
}

// Encoding checks on the live extension and on hand-built files (format 5 and a future format)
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
    SaveStamp stamp;
    stamp.generation = 7;
    stamp.baseSum = 0x1234;
    stamp.baseHash = 0x89ABCDEF;
    const int size = saveExt.Write(buf.data(), std::ssize(buf), stamp);
    ccSaveExtension copy;
    if (size <= 0 || copy.Read(buf.data(), size) != ccSaveExtension::ReadResult::Ok || !copy.hasStamp || copy.stamp.baseSum != 0x1234
        || copy.stamp.generation != 7 || copy.stamp.baseHash != 0x89ABCDEF
        || copy.tableValues.size() != saveExt.tableValues.size() || copy.eventSteps.size() != saveExt.eventSteps.size()) {
        return kRoundTripFailed;
    }

    // Format 5: two event step words per record, BBS keys packed as thread << 12 | post
    const unsigned int v5[] = {
        0x58514D49, 5,
        0,                                                      // keywords
        1, 3, 1, 2,                                             // event steps: grp 3, words 1 and 2
        0,                                                      // storage
        0,                                                      // enemies
        0, 0,                                                   // event words, statuses
        1, static_cast<unsigned int>(SaveTable::Bbs), 2 << 12 | 50, 3, // table values
        0,                                                      // key items
    };
    if (copy.Read(reinterpret_cast<const unsigned char*>(v5), sizeof(v5)) != ccSaveExtension::ReadResult::Ok || copy.hasBaseSum
        || copy.eventSteps.size() != 1 || copy.eventSteps[0].bits.size() != 2 || copy.eventSteps[0].bits[1] != 2
        || copy.tableValues.size() != 1 || copy.tableValues[0].id != 2 || copy.tableValues[0].sub != 50) {
        return kOldFormatMisread;
    }

    const unsigned int future[] = { 0x58514D49, 99, 0 };
    if (copy.Read(reinterpret_cast<const unsigned char*>(future), sizeof(future)) != ccSaveExtension::ReadResult::Unsupported) {
        return kNewFormatAccepted;
    }

    if (saveExt.Write(buf.data(), 16, stamp) >= 0) {
        return kOverflowAccepted;
    }
    return kResultOk;
}

// Extension status used by SaveRecoveryCheck: lives only in the save extension, so changing it
// leaves the base save byte for byte the same
int RecoveryStatusId()
{
    return static_cast<int>(sizeof(saveData->eventStatus)) + 20;
}

int Reload()
{
    return saveSys->ReadInfo() ? saveSys->ReadSlot() : 0;
}

int SaveWithFault(imoq::TestWriteFault fault)
{
    pendingFault = fault;
    const int result = WriteTestSave();
    pendingFault = imoq::TestWriteFault::None;
    return result;
}

// Turns the test slot into one saved by a format 5 build: only copy 0, holding `status`
bool MakeLegacySlot(int status)
{
    const int index = RecoveryStatusId() - static_cast<int>(sizeof(saveData->eventStatus));
    imoq::Vector<unsigned int> v5;
    for (unsigned int word : { 0x58514D49u, 5u, 0u, 0u, 0u, 0u, 0u }) { // header; keywords, steps, storage, enemies, event words
        v5.push_back(word);
    }
    v5.push_back(index + 1); // event statuses
    for (int i = 0; i <= index; i++) {
        v5.push_back(i == index ? status : 0);
    }
    v5.push_back(0); // table values
    v5.push_back(0); // key items
    const int slot = saveSys->fileNum;
    return ccMc->ExtDelete(kTestPort, slot, ccMcard::kExtCommit) == 0 && ccMc->ExtDelete(kTestPort, slot, 1) == 0
        && ccMc->ExtWrite(kTestPort, slot, 0, v5.data(), std::ssize(v5) * 4) == 0;
}

// One SaveRecoveryCheck save: the extension status it stores, the write made to fail, and the status
// a reload must then show
struct RecoveryStep {
    int value;
    imoq::TestWriteFault fault;
    bool changeBase; // also change the base save
    int expect;
};

// Each step saves with a write made to fail (or not) and checks what a reload sees: the previous
// save while the new base save is not on the card, the new one once it is.
int SaveRecoveryCheck()
{
    const int status = RecoveryStatusId();
    if (!OpenTestSlot()) {
        return kNoTestSlot;
    }
    game->gameCntStop = 1; // keep play time, and so the base save, unchanged between saves
    const RecoveryStep steps[] = {
        { 11, imoq::TestWriteFault::None, false, 11 },
        { 12, imoq::TestWriteFault::None, false, 12 },     // same base save, new extension
        { 13, imoq::TestWriteFault::Extension, false, 12 },
        { 14, imoq::TestWriteFault::Data, false, 12 },     // same base save: the other copy holds 14
        { 19, imoq::TestWriteFault::Extension, false, 12 }, // and must not displace the committed copy
        { 15, imoq::TestWriteFault::SlotTable, true, 15 }, // base written, table not
        { 16, imoq::TestWriteFault::Commit, true, 16 },    // base and table written, commit record not
        { 17, imoq::TestWriteFault::Extension, false, 16 }, // must not overwrite the live copy
        { 18, imoq::TestWriteFault::None, true, 18 },
    };
    int result = kResultOk;
    ccTestHook.checkStep = 0;
    for (const RecoveryStep& step : steps) {
        ccTestHook.checkStep = ccTestHook.checkStep + 1;
        ccSetEventStatus(status, step.value);
        if (step.changeBase) {
            saveData->playTime += 60;
        }
        const int saved = SaveWithFault(step.fault);
        ccTestHook.checkDetail = saved << 16;
        if ((saved == 0x101C) != (step.fault == imoq::TestWriteFault::None)) {
            result = kFailedSaveNotReported;
            break;
        }
        const int loaded = Reload();
        ccTestHook.checkDetail = loaded << 16 | (ccEventStatus(status) & 0xFFFF);
        if (loaded != 0x1017 || ccEventStatus(status) != step.expect) {
            result = kFailedSaveNotRecovered;
            break;
        }
    }

    // A slot from a format 5 build loads its copy, and a first save that fails short leaves it so
    if (result == kResultOk) {
        ccTestHook.checkStep = 100;
    }
    if (result == kResultOk && (!MakeLegacySlot(50) || Reload() != 0x1017 || ccEventStatus(status) != 50)) {
        result = kOldFormatMisread;
    }
    if (result == kResultOk) {
        ccTestHook.checkStep = 101;
        ccSetEventStatus(status, 51);
        const int saved = SaveWithFault(imoq::TestWriteFault::Extension);
        const int loaded = Reload();
        imoq::Vector<unsigned char> buf(kSaveExtensionMaxBytes);
        const int c0 = ccMc->ExtRead(kTestPort, saveSys->fileNum, 0, buf.data(), std::ssize(buf));
        const int c1 = ccMc->ExtRead(kTestPort, saveSys->fileNum, 1, buf.data(), std::ssize(buf));
        const int cc = ccMc->ExtRead(kTestPort, saveSys->fileNum, ccMcard::kExtCommit, buf.data(), std::ssize(buf));
        ccTestHook.checkDetail = (loaded & 0xFFFF) << 16 | (c0 & 0xF) << 8 | (c1 & 0xF) << 4 | (cc & 0xF);
        if (saved == 0x101C || loaded != 0x1017 || ccEventStatus(status) != 50) {
            result = kFailedSaveNotRecovered;
        }
    }

    // A committed copy from a newer build must fail the load, even with the older copy beside it
    if (result == kResultOk) {
        ccTestHook.checkStep = 102;
        ccSetEventStatus(status, 52);
        const unsigned int future[] = { 0x58514D49, 99, 0 };
        if (WriteTestSave() != 0x101C || Reload() != 0x1017 || ccEventStatus(status) != 52) {
            result = kWriteFailed;
        }
        else {
            for (int copy = 0; copy < 2; copy++) {
                ccSaveExtension probe;
                imoq::Vector<unsigned char> buf(kSaveExtensionMaxBytes);
                const int size = ccMc->ExtRead(kTestPort, saveSys->fileNum, copy, buf.data(), std::ssize(buf));
                if (size > 0 && probe.Read(buf.data(), size) == ccSaveExtension::ReadResult::Ok && probe.hasStamp) {
                    ccMc->ExtWrite(kTestPort, saveSys->fileNum, copy, future, sizeof(future)); // newest copy last wins
                }
            }
            ccSetEventStatus(status, 53);
            if (saveSys->ReadSlot() == 0x1017) {
                result = kUnreadableExtensionLoaded;
            }
            else if (ccEventStatus(status) != 53) {
                result = kGameChangedByFailedLoad;
            }
            ccTestHook.checkDetail = 0x5302;
        }
    }

    // Saving again makes the slot usable
    if (result == kResultOk) {
        ccTestHook.checkStep = 103;
        const int saved = WriteTestSave();
        const int loaded = Reload();
        ccTestHook.checkDetail = (saved & 0xFFFF) << 16 | (loaded & 0xFFFF);
        if (saved != 0x101C || loaded != 0x1017) {
            result = kFailedSaveNotRecovered;
        }
    }
    game->gameCntStop = 0;
    return result;
}

int RunCommand(imoq::TestCommand command, int arg)
{
    switch (command) {
    case imoq::TestCommand::Save:
        return OpenTestSlot() ? WriteTestSave() : kNoTestSlot;
    case imoq::TestCommand::Load:
        return OpenCard(arg) ? saveSys->ReadSlot() : kNoSaveDirectory;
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
        // Swap the loaded room as GotoNextRoom does, then arrive at the new room's centre
        DUNGEON* dungeon = worldman->dungeon[game->GetDungeon()];
        if (!dungeon || arg < 0 || arg >= dungeon->roomsPerFloor || !dungeon->room[dungeon->level][game->block]) {
            return 0;
        }
        dungeon->room[dungeon->level][game->block]->HitDisable();
        dungeon->DeleteRoom(dungeon->level, game->block);
        dungeon->SetRoom(dungeon->level, arg);
        sceVu0CopyVector(worldman->position, dungeon->pos[dungeon->level][arg]);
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
    case imoq::TestCommand::AllocCensus:
        return AllocCensus(arg & 0xFFFF, arg >> 16);
    case imoq::TestCommand::SaveFormatCheck:
        return SaveFormatCheck();
    case imoq::TestCommand::SaveRecoveryCheck:
        return SaveRecoveryCheck();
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

bool ccTestFailWrite(imoq::TestWriteFault fault)
{
    if (pendingFault == imoq::TestWriteFault::None || pendingFault != fault) {
        return false;
    }
    pendingFault = imoq::TestWriteFault::None;
    return true;
}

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

bool ccTestBootNewGame()
{
    return ccTestArmed() && ccTestHook.boot == imoq::TestBoot::NewGame;
}

bool ccTestBootLoadSlot()
{
    if (!ccTestArmed() || ccTestHook.boot != imoq::TestBoot::LoadSlot) {
        return false;
    }
    const int vol = ccTestHook.bootVolume;
    const int slot = ccTestHook.bootSlot;
    bool ok = vol >= 1 && vol <= imoq::kUnifiedSaveVolume && slot >= 0 && slot < imoq::kSaveSlotCount;
    if (ok) {
        saveSys->port = kTestPort;
        saveSys->fileNum = slot;
        ok = saveSys->ReadInfo(vol) && saveSys->ReadSlot(vol) == 0x1017;
    }
    ccTestHook.result = ok ? kResultOk : kReadFailed;
    if (!ok) {
        ccTestHook.boot = imoq::TestBoot::Normal; // try once; the driver reports the failure
    }
    return ok;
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
