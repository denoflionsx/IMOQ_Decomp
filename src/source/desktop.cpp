#ifdef IMOQ_WALKTHROUGH
#include "source/testhook.h"
#include "source/event.h"
#include "source/mother.h"
#endif
#include "source/desktop.h"
#include "source/namemsg.h"
#include "source/filelib.h"
#include "source/walltbl.h"
#include "source/ccSaveData.h"
#include "source/acces.h"
#include "source/audio.h"
#include "source/mailer.h"
#include "source/savedata.h"
#include "source/webnews.h"
#include "source/htmltbl.h"
#include "source/MediaTbl.h"
#include "source/mailtbl.h"
#include "source/menuwin.h"
#include "source/wavetbl.h"
#include "system/libccs.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

unsigned char DESKTOP_FLG;

void ccThDesktopDelete(void* data)
{
    delete (Desktop_control*)data;
    DESKTOP_FLG = 0;
#ifdef IMOQ_WALKTHROUGH
    ccTestHook.desktopIdle = 0;
    ccTestReadMail = nullptr;
#endif
}

static ccFileList desktopFileList[2] = { { 3, "xddesk01.CCS" }, { -1, 0 } };

void ccAddRequestFileListDesktop()
{
    if (saveData->dtWallpaper < 0 || saveData->dtWallpaper >= ccGetWallCount()) {
        saveData->dtWallpaper = ORIGINAL_WALL_1;
    }

    ccAddFileList(desktopFileList);
    ccAddFileListOne(WallTbl[saveData->GetDtWallpaper()].Wall);
}

#ifdef IMOQ_WALKTHROUGH
static int Read_Test_Mail(int message, int reply)
{
    // Same read and reply states as MailList_control.
    if (message >= ccGetMailCount(false) || reply < 0 || reply > 2 || (reply && !MailTbl[message].reFlg)) {
        return -1;
    }
    const int state = saveData->GetMailStatus(message);
    if (state <= 0 || state > 6) {
        return 0;
    }
    if (state <= 4) {
        saveData->SetMailStatus(message, 4 + reply);
    }
    return !reply || saveData->GetMailStatus(message) == 4 + reply ? 1 : -1;
}
#endif

void ccThDesktop(void* data)
{
    ccTscb* tsm;
    ccStream* ccsc;
    DESKTOP_FLG = 1;
#ifdef IMOQ_WALKTHROUGH
    ccTestReadMail = Read_Test_Mail;
#endif

    tsm = (ccTscb*)data;
    tsm->name = "DESKTOP";

    ccsc = ccStream::GetCCSAdrs("xddesk01");

    Desktop_control* desk = new Desktop_control;
    SetDeleteFunc(tsm, ccThDesktopDelete, desk);

    desk->SetStream(ccsc);
    desk->SetWall();

    ccBreathThread(1);

    desk->PlayOpening();

    desk->AddAllList();
    for (;;) {
        tsm->Breath(1);
#ifdef IMOQ_WALKTHROUGH
        ccTestHook.desktopIdle = desk->check == 1 && desk->App == -1 && desk->StartFlg;
        if (ccTestHook.desktopIdle && ccTestHook.desktopLaunch && eventMng->CheckOperate(0, 0) && eventMng->CheckOperate(19, 0)) {
            desk->App = 0;
            game->enableReset = 0;
            ccTestHook.desktopLaunch = 0;
            ccTestHook.desktopIdle = 0;
        }
#endif

        desk->SelectMode();

        desk->ChooseMode();
    }
}
