#include "source/testhook.h"
#include "source/ccSaveData.h"
#include "source/event.h"
#include "source/mcard.h"
#include "source/mother.h"
#include "source/dtmenu.h"
#include "source/savext.h"
#include "source/sdmng.h"

volatile imoq::TestHook ccTestHook;
const imoq::TestWorldHooks* ccTestWorld = nullptr;
int (*ccTestReadMail)(int, int) = nullptr;

namespace {

constexpr int kResultOk = 1;

int Save()
{
    if (game->GetStatus() == 5 && game->GetArea() != 0) {
        return -24;
    }
    saveSys->port = 0;
    saveSys->fileNum = 0;
    if (ccMc->CheckPort(0, 0) == 2 && ccMc->Format(0, 0) == 8) {
        return -1;
    }
    if (!saveSys->ReadInfo()) {
        const int made = ccMc->MakeDir(0, 0);
        if (made == 9 || made == 6) {
            return -1;
        }
    }
    return saveSys->WriteSlot() == 0x101C ? kResultOk : -2;
}

int ReadNews(int news)
{
    // The News app lists delivered items (state 1-2) and marks an opened one read (state 3)
    const int state = saveData->GetWebnewsList(news);
    if (!ccTestHook.desktopIdle || !eventMng->CheckOperate(2, 1) || !eventMng->CheckOperate(21, 1) || state < 1 || state > 3) {
        return 0;
    }
    saveData->SetWebnewsState(news, 3);
    return kResultOk;
}

int ReadBbs(int thread, int post)
{
    // The BBS marks a post read (state 3) once it has been opened; locked posts are not listed
    const int state = ccBbsState(saveData, thread, post);
    if (!ccTestHook.bbsReady || !state || state == 7) {
        return 0;
    }
    ccSetBbsState(saveData, thread, post, 3);
    return kResultOk;
}

int EventPoint(int num)
{
    for (int index = 0; index < std::ssize(eventMng->evPoint); index++) {
        const ccEvPoint* point = eventMng->GetEvPoint(index);
        if (point->evnum == num) {
            return point->floor << 16 | point->block;
        }
    }
    return -1;
}

int RunCommand(imoq::TestCommand command, int arg)
{
    switch (command) {
    case imoq::TestCommand::Save:
        return Save();
    case imoq::TestCommand::ReadMail:
        if (!ccTestReadMail || !ccTestHook.desktopIdle || !eventMng->CheckOperate(1, 1) || !eventMng->CheckOperate(20, 1)) {
            return 0;
        }
        return ccTestReadMail(arg & 0xFFFF, arg >> 16);
    case imoq::TestCommand::ReadBbs:
        return ReadBbs(arg >> 16, arg & 0xFFFF);
    case imoq::TestCommand::ReadNews:
        return ReadNews(arg);
    case imoq::TestCommand::EventPoint:
        return EventPoint(arg);
    case imoq::TestCommand::LogOut:
        // Arg 1 is the personal menu's Gate Out, which leaves for the top page
        game->ChangeRequest(arg == 1 ? 4 : 3, 7);
        return kResultOk;
    default:
        return ccTestWorld ? ccTestWorld->command(command, arg) : 0;
    }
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
    saveSys->port = 0;
    saveSys->fileNum = 0;
    bootLoadOk = saveSys->ReadInfo() && saveSys->ReadSlot() == 0x1017;
    ccTestHook.result = bootLoadOk ? kResultOk : -4;
    bootLoad = BootLoad::Done;
    return true;
}

void ccTestTick()
{
    ccTestHook.frames = ccTestHook.frames + 1;
    if (saveData) {
        ccTestHook.padOk = saveData->assignPADok;
        ccTestHook.padCancel = saveData->assignPADcancel;
        ccTestHook.erosion = saveData->GetErosion();
    }
    ccTestHook.dtMenuId = dtMenu ? dtMenu->CheckMenuType() : -1;
    ccTestHook.volume = volumeNum;
}

void ccTestOnFrame()
{
    if (ccTestWorld) {
        ccTestWorld->frame();
    }
    if (!ccTestArmed() || ccTestHook.command == imoq::TestCommand::None) {
        return;
    }
    ccTestHook.result = RunCommand(ccTestHook.command, ccTestHook.arg);
    ccTestHook.command = imoq::TestCommand::None;
    ccTestHook.seq = ccTestHook.seq + 1;
}

void ccTestOnScene(int scene)
{
    if (scene == 2 && !ccTestArmed()) {
        ccTestHook.magic = ~imoq::kTestHookMagic;
    }
    ccTestHook.scene = scene;
    ccTestHook.playerReady = 0;
    ccTestHook.toppageMode = 0;
    ccTestHook.bbsReady = 0;
    ccTestHook.sceneSerial = ccTestHook.sceneSerial + 1;
}
