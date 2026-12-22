#line 2 "D:\\usr\\RpgUS\\prog\\source\\desktop.cpp"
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
}

#ifdef VERSION_PAL
static ccFileList desktopFileList[2] = { { 3, "xddesk01" LANGUAGE_SUFFIX ".CCS" }, { -1, 0 } };
#else
static ccFileList desktopFileList[2] = { { 3, "xddesk01.CCS" }, { -1, 0 } };
#endif

void ccAddRequestFileListDesktop()
{
    int No = saveData->GetDtWallpaper();

    ccAddFileList(desktopFileList);
    ccAddFileListOne(WallTbl[No].Wall);
}

void ccThDesktop(void* data)
{
    ccTscb* tsm;
    ccStream* ccsc;
    DESKTOP_FLG = 1;

    tsm = (ccTscb*)data;
    tsm->name = "DESKTOP";

#ifdef VERSION_PAL
    ccsc = ccStream::GetCCSAdrs("xddesk01" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("xddesk01");
#endif

    Desktop_control* desk = new Desktop_control;
    SetDeleteFunc(tsm, ccThDesktopDelete, desk);

#ifdef VERSION_JP
    ccBreathThread(1);
#endif

    desk->SetStream(ccsc);
    desk->SetWall();

#ifndef VERSION_JP
    ccBreathThread(1);
#endif

    desk->PlayOpening();

    desk->AddAllList();
    for (;;) {
        tsm->Breath(1);

        desk->SelectMode();

        desk->ChooseMode();
    }
}
