#line 2 "D:\\usr\\RpgUS\\prog\\source\\demo.cpp"
#include "source/namemsg.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/evmng.h"
#include "source/filelib.h"
#include "source/mother.h"
#include "source/opening.h"
#include "source/sndlib.h"
#include "source/DataControl.h"
#include "source/sdmng.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

static ccFileList DemoFileList[5] = {
#ifdef VERSION_PAL
    { 2, "TITLE1" LANGUAGE_SUFFIX ".CCS" }, { 2, "TITLE2" LANGUAGE_SUFFIX ".CCS" }, { 2, "TITLE3" LANGUAGE_SUFFIX ".CCS" }, { 2, "TITLE4" LANGUAGE_SUFFIX ".CCS" }, { -1, 0 },
#else
    { 2, "TITLE1.CCS" }, { 2, "TITLE2.CCS" }, { 2, "TITLE3.CCS" }, { 2, "TITLE4.CCS" }, { -1, 0 },
#endif
};
static ccFileList DemoFileWINDOWList[2] = { { 2, "XWINDO10.CCS" }, { -1, 0 } };

void ccAddRequestFileListDemo()
{
    ccAddFileListOne(&DemoFileList[volumeNum - 1]);
    ccAddFileListOne(DemoFileWINDOWList);
}

// Unused
ccMenuWindow* g_Windows;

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
    int cnt;
    ccTscb* tsm;
#ifdef VERSION_PAL
    int padOk = 0, flg = 0, ExitFlg = 0;
#else
    int flg = 0, ExitFlg = 0;
#endif
    char str[20] = "";
    ccOpening_Control* open;
    tsm = (ccTscb*)data;
    tsm->name = "DEMO";

    ccSqStop(0);

    open = new ccOpening_Control;

    open->SetVolCcs();

#ifdef VERSION_JP
    while (!flg) {
        tsm->Breath(1);
        flg = open->PlayBootMemCard();
    }

    flg = 0;
#else
#ifdef VERSION_KR
    saveSys->StartReq(1);

    while (!flg) {
        tsm->Breath(1);
        flg = open->PlayBootMemCard();
    }
#elif defined(VERSION_PAL)
    saveSys->StartReq(1);

    while (!flg || !padOk) {
        tsm->Breath(1);
        flg = open->PlayBootMemCard();
        padOk = ccCheckPadLost();
    }
#else
    while (!flg) {
        tsm->Breath(1);
        flg = open->PlayBootMemCard();
    }
#endif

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
#endif

    SetDeleteFunc(tsm, ccThDemoDelete, open);
    open->ChackClFLG(saveSys->ClearFlagCheck());
#ifdef VERSION_JP
    dtMenu->dispFlag = 0;
    do {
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

        switch (flg) {
        case 2:
            saveData->NewGame(0);
            ExitFlg = 1;
            break;

        case 3:
            saveData->LoadGame();
            ExitFlg = 1;
            break;

        case 4:
            ccStartEventConvert();
            saveData->ConvGame();
            ExitFlg = 1;
            break;

        case 5:
            ccSqStop(0);
            flg = 0;
            dtMenu->dispFlag = 0;
            open->m_LogoAct = 3;
            break;
        }
    } while (!ExitFlg);
#else
    while (1) {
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

        switch (flg) {
        case 2:
            saveData->NewGame(0);
            ExitFlg = 1;
            break;

        case 3:
            saveData->LoadGame();
            ExitFlg = 1;
            break;

        case 4:
            ccStartEventConvert();
            saveData->ConvGame();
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
#endif

    ccSqFade(0, 0, 8, 3);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    saveSys->EndReq();
#endif

    tsm->Breath(2);

    game->ChangeRequest(3, 7);
    for (;;) {
        tsm->Breath(1);
    }
}
