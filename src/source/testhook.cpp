#include "source/testhook.h"
#include "source/ccSaveData.h"
#include "source/dungeon.h"
#include "source/mcard.h"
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
};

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

int SaveExtCheck(int slot)
{
    const int keyword = ccKeywordIdLimit() + 5;
    const int grp = 7;
    const int bit = ccEventStepBit(imoq::kEventStepMax + 3);
    const int storageSlot = std::ssize(saveData->plItemList) + 10;
    const ccItemList stored = { 3, 10, 7 };
    const int enemy = static_cast<int>(sizeof(saveData->enemyKillCount)) + 4; // past the retail table
    const int lateEvent = static_cast<int>(sizeof(saveData->eventFlag) / sizeof(slong)) + 88;
    const int lateStatus = static_cast<int>(sizeof(saveData->eventStatus)) + 10;

    if (!OpenCard(slot)) {
        return kNoSaveDirectory;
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

    if (saveSys->WriteSlot() != 0x101C) {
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

int RunCommand(imoq::TestCommand command, int arg)
{
    switch (command) {
    case imoq::TestCommand::Save:
        return OpenCard(arg) ? saveSys->WriteSlot() : kNoSaveDirectory;
    case imoq::TestCommand::Load:
        return OpenCard(arg) ? saveSys->ReadSlot() : kNoSaveDirectory;
    case imoq::TestCommand::SaveExtCheck:
        return SaveExtCheck(arg);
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
    case imoq::TestCommand::Warp:
        worldman->SetGenerateCode(arg & 0x3FF, (arg >> 10) & 0x3FF, (arg >> 20) & 0x3FF);
        return kResultOk;
    case imoq::TestCommand::None:
        break;
    }
    return 0;
}

} // namespace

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
    saveSys->port = kTestPort;
    saveSys->fileNum = ccTestHook.bootSlot;
    const bool ok = vol >= 1 && vol <= imoq::kUnifiedSaveVolume && saveSys->ReadInfo(vol) && saveSys->ReadSlot(vol) == 0x1017;
    ccTestHook.result = ok ? kResultOk : kReadFailed;
    if (!ok) {
        ccTestHook.boot = imoq::TestBoot::Normal; // try once; the driver reports the failure
    }
    return ok;
}

void ccTestTick()
{
    ccTestHook.frames = ccTestHook.frames + 1;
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
