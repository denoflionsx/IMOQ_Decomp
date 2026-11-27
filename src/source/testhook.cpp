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

bool failNextDataWrite = false;

// Player name written into saves made by tests, so later runs can find and reuse their slot
constexpr char kTestSaveName[] = "IMOQ TEST";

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

// A slot tests may write: one holding an earlier test save, else the first empty slot. Returns -1
// (and touches nothing) when every slot holds a player's save.
int OpenTestSlot()
{
    if (!OpenCard(0)) {
        return -1;
    }
    int empty = -1;
    for (int slot = 0; slot < imoq::kSaveSlotCount; slot++) {
        const ccSaveDataInfo* info = saveSys->GetInfo(slot);
        if (info->status == 1 && strcmp(info->name, kTestSaveName) == 0) {
            saveSys->fileNum = slot;
            return slot;
        }
        if (info->status != 1 && empty < 0) {
            empty = slot;
        }
    }
    saveSys->fileNum = empty;
    return empty;
}

// Writes saveData to the test slot under the test save name, keeping the player's name in memory
int WriteTestSave()
{
    char name[sizeof(saveData->plName)];
    imoq::CopyText(name, saveData->plName);
    imoq::CopyText(saveData->plName, kTestSaveName);
    const int result = saveSys->WriteSlot();
    imoq::CopyText(saveData->plName, name);
    return result;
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

    if (OpenTestSlot() < 0) {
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
    const int size = saveExt.Write(buf.data(), std::ssize(buf), 0x1234);
    ccSaveExtension copy;
    if (size <= 0 || copy.Read(buf.data(), size) != ccSaveExtension::ReadResult::Ok || !copy.hasBaseSum || copy.baseSum != 0x1234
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

    if (saveExt.Write(buf.data(), 16, 0) >= 0) {
        return kOverflowAccepted;
    }
    return kResultOk;
}

// A save whose base write fails must leave the previous save loadable with its own extension, and
// a load with an extension that cannot be read must fail without changing the game.
int SaveRecoveryCheck()
{
    const int status = static_cast<int>(sizeof(saveData->eventStatus)) + 20;
    if (OpenTestSlot() < 0) {
        return kNoTestSlot;
    }
    ccSetEventStatus(status, 11);
    if (WriteTestSave() != 0x101C) {
        return kWriteFailed;
    }

    ccSetEventStatus(status, 22);
    failNextDataWrite = true;
    const int failed = WriteTestSave();
    failNextDataWrite = false;
    if (failed == 0x101C) {
        return kFailedSaveNotReported;
    }
    if (!saveSys->ReadInfo() || saveSys->ReadSlot() != 0x1017 || ccEventStatus(status) != 11) {
        return kFailedSaveNotRecovered;
    }

    // Both extension copies from a newer build: the load must fail and leave the game as it was
    const unsigned int future[] = { 0x58514D49, 99, 0 };
    for (int copy = 0; copy < 2; copy++) {
        if (ccMc->ExtWrite(kTestPort, saveSys->fileNum, copy, future, sizeof(future)) != 0) {
            return kWriteFailed;
        }
    }
    ccSetEventStatus(status, 33);
    if (saveSys->ReadSlot() == 0x1017) {
        return kUnreadableExtensionLoaded;
    }
    if (ccEventStatus(status) != 33) {
        return kGameChangedByFailedLoad;
    }

    // Saving again replaces the unreadable copies (the slot stays usable)
    if (WriteTestSave() != 0x101C || !saveSys->ReadInfo() || saveSys->ReadSlot() != 0x1017 || ccEventStatus(status) != 33) {
        return kFailedSaveNotRecovered;
    }
    return kResultOk;
}

int RunCommand(imoq::TestCommand command, int arg)
{
    switch (command) {
    case imoq::TestCommand::Save:
        return OpenTestSlot() >= 0 ? WriteTestSave() : kNoTestSlot;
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

bool ccTestFailDataWrite()
{
    if (!failNextDataWrite) {
        return false;
    }
    failNextDataWrite = false;
    return true;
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
