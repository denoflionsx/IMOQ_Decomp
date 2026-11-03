// D:\usr\RpgUS\prog\source\desktop.cpp
// The desktop thread: loads the desktop, then runs its menu forever.

#include "source/namemsg.h"
#include "source/desktop.h"
#include "source/filelib.h"
#include "source/walltbl.h"
#include "source/ccSaveData.h"
#include "system/libccs.h"
#include "system/thread.h"

ccFileList desktopFileList[2] = { { 3, "xddesk01.CCS" }, { -1, 0 } };

unsigned char DESKTOP_FLG;

// The thread's delete function.
void ccThDesktopDelete(void* data)
{
    delete (Desktop_control*)data;
    DESKTOP_FLG = 0;
}

// Queue the desktop's files and the current wallpaper's.
void ccAddRequestFileListDesktop()
{
    int No;

    No = saveData->dtWallpaper;
    ccAddFileList(desktopFileList);
    ccAddFileListOne(WallTbl[No].Wall);
}

void ccThDesktop(void* data)
{
    ccTscb* tsm;
    ccStream* ccsc;
    Desktop_control* desk;

    DESKTOP_FLG = 1;
    tsm = (ccTscb*)data;
    tsm->name = "DESKTOP";
    ccsc = ccStream::GetCCSAdrs("xddesk01");
    desk = new Desktop_control;
    tsm->func = ccThDesktopDelete;
    tsm->tmng = desk;
    desk->SetStream(ccsc);
    desk->SetWall();
    ccBreathThread(1);
    desk->PlayOpening();
    desk->AddAllList();
    for (;;) {
        tsm->Breath(1);
        desk->SelectMode();
        desk->ChooseMode();
    }
}
