#ifdef IMOQ_WALKTHROUGH
#include "source/testhook.h"
#endif
#include "source/namemsg.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/mpeg.h"
#include "source/filelib.h"
#include "source/mother.h"
#include "source/opening.h"
#include "source/sndlib.h"
#include "source/DataControl.h"
#include "source/sdmng.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

static ccFileList DemoFileList[5] = {
    { 2, "TITLE1.CCS" }, { 2, "TITLE2.CCS" }, { 2, "TITLE3.CCS" }, { 2, "TITLE4.CCS" }, { -1, 0 },
};
static ccFileList DemoFileWINDOWList[2] = { { 2, "XWINDO10.CCS" }, { -1, 0 } };

void ccAddRequestFileListDemo()
{
    ccAddFileListOne(&DemoFileList[volumeNum - 1]);
    ccAddFileListOne(DemoFileWINDOWList);
}


static void ccThDemoDelete(void* data)
{
    ccOpening_Control* open;

    open = (ccOpening_Control*)data;
    delete open;
}

inline void ccDtMenu::SetDispFlag(short f)
{
    dispFlag = f;
}

void ccThDemo(void* data)
{
#ifndef IMOQ_WALKTHROUGH
    int cnt;
#endif
    ccTscb* tsm;
    int flg = 0, ExitFlg = 0;
    bool start_volume = false;
    ccOpening_Control* open;
    tsm = (ccTscb*)data;
    tsm->name = "DEMO";

    ccSqStop(0);

    open = new ccOpening_Control;

    open->SetVolCcs();
    saveSys->StartReq(1);

    while (!flg) {
        tsm->Breath(1);
        flg = open->PlayBootMemCard();
    }

    if (!ResetOpFlg) {
        flg = 0;
        ResetOpFlg = 1;

        dtMenu->dispFlag = 0;
    }
    else {
        flg = 1;
        dtMenu->dispFlag = flg;
        ccSetMainVol(saveData->mainVol);
        ccSqPlay(0);
    }

    SetDeleteFunc(tsm, ccThDemoDelete, open);
    open->SetMaxCur(saveSys->CheckClearData());
    while (1) {
#ifdef IMOQ_WALKTHROUGH
        while (!ccTestBootActive() || (!ccTestBootNewGame() && !ccTestBootLoadSlot())) {
            tsm->Breath(1);
        }
        dtMenu->SetDispFlag(1);
        flg = ccTestBootNewGame() ? 2 : 3;
#else
        while (!flg) {
            flg = open->LogoMain();
            tsm->Breath(1);
            if (flg) {
                dtMenu->SetDispFlag(1);
            }
        }

        open->PlayOpeningStream();
        flg = 0;

        while (!flg) {
            tsm->Breath(1);
            flg = cnt = open->Main();
        }

#endif
        switch (flg) {
        case 2:
            saveData->NewGame(0);
            ExitFlg = 1;
            break;

        case 3:
        case 4:
            start_volume = saveData->LoadGame();
            ExitFlg = 1;
            break;

        case 5:
            ccSqStop(0);
            flg = 0;
            dtMenu->dispFlag = 0;
            open->m_LogoAct = 3;
            break;
        }

        if (ExitFlg) {
            break;
        }
    }

    ccSqFade(0, 0, 8, 3);
    saveSys->EndReq();

    tsm->Breath(2);
    if (start_volume && !saveData->parodyFlag) {
        dtMenu->SetDispFlag(0);
        ccAllSoundOff();
        Play_Volume_Opening(volumeNum);
        tsm->Breath(1);
    }

    game->ChangeRequest(3, 7);
    for (;;) {
        tsm->Breath(1);
    }
}
