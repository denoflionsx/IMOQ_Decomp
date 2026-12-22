#line 2 "D:\\usr\\RpgUS\\prog\\source\\audio.cpp"
#include "source/namemsg.h"
#include "msl_vector.h"
#include "string.h"
#include "source/desktop_media.h"
#include "source/MediaTbl.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "source/menuwin.h"
#endif
#ifndef VERSION_US
#include "source/message.h"
#endif
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/stream.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "source/strdemo.h"
#include "source/strmsg.h"
#endif
#include "source/wavetbl.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"
#include "source/audio.h"

static void BgmRead(void* data);

#ifdef VERSION_PAL
static void ccThStrLock(void* data);

static slong demoStrNum;
static slong demoFrame;

// Two movies lack subtitle marks in their streams: their last lines go by frame count
static slong AdjustDemoMsg(slong msg)
{
    demoFrame++;

    if (msg == -1) {
        if (demoStrNum == 16 && demoFrame == 682) {
            msg = 5;
        }
        else if (demoStrNum == 16 && demoFrame == 711) {
            msg = -2;
        }
    }

    if (demoStrNum == 16 && demoFrame == 739) {
        msg = -1;
    }

    if (demoStrNum == 30) {
        if (demoFrame == 680) {
            msg = -1;
        }
        else if (demoFrame == 682) {
            msg = 4;
        }
        else if (demoFrame == 731) {
            msg = -2;
        }
    }

    return msg;
}
#elif defined(VERSION_US)
#pragma stale_helper_args(a0, a1)
#else
static void ccThStrLock(void* data);
#endif

inline void SetViewFrame(ccLayer* l, float x, float y, float w, float h, float ay)
{
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 1)
#endif
    l->view->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, ay);
}

inline void SetDtBgm(ccSaveData* data, int number)
{
    data->dtBgm = number;
}

int Audio_control::MainAudio_control()
{
    int TempAccesmode;
    ccTscb* tsmWake;
#ifndef VERSION_JP
    int m;
#endif
    switch (Accesmode) {
    case 0:

        SetData();
        Accesmode = 2;

        break;
    case 2:

        TempAccesmode = SelectMode();
        if (TempAccesmode) {
            Accesmode = TempAccesmode;
        }
        break;
    case 4:

        if (StrNumList.size() == 0) {
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                Accesmode = 2;
                ccSeOn(7);
            }
            return 0;
        }
        Strlist();
        break;
    case 5:

        if (PreviewCount == 30) {
            DrawBack();

#ifndef VERSION_JP
            if (Strkanji) {
                delete[] Strkanji;
                Strkanji = 0;
            }
            if (kanji) {
                delete[] kanji;
                kanji = 0;
            }
#endif

            ccSndMoviePlayer(0, NowNum);
            ccSys->SetFrameRate(2);

            tsmWake = ccCheckThreadMovingName("DESKTOP");

            tsmWake->mask |= 2;

            ccSleepAllThread();

            SimplePlayStream(TempStr->StrNum);

            ccWakeAllThread();
#ifndef VERSION_JP
            scFadeDef->Init();

            kanji = new ccKanji[Numremit];
            Strkanji = new ccKanji[Numremit];

            for (m = 0; m < Numremit; m++) {
                kanji[m].SetDrawLayer(layer);
                kanji[m].SetColor(7);
                Strkanji[m].SetDrawLayer(layer);
                Strkanji[m].SetColor(7);
            }
#endif

            ccSndMoviePlayer(1, NowNum);
            ccSys->SetFrameRate(1);

            tsmWake->mask &= ~2;

            scFadeDef->EntryFlash(30, 0x80000000);
        }

        Strlist();

        if (--PreviewCount == -1) {
            Accesmode = 4;
            pushflg = 0;
            pushcnt = 0;
            game->SetEnableResetFlag(1);
        }
        break;
    case 1:

        if (WaveList.size() == 0) {
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                Accesmode = 2;
                ccSeOn(7);
            }
            return 0;
        }
        Wavelist();
    case 3:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        // FAKEMATCH: prevent MWCC 3.0b38 from jump-threading case 3 past 0x4149b0
        {
            int x = Accesmode ? 1 : 2;
            (void)x;
        }
#else
        // FAKEMATCH
        TempAccesmode = Accesmode;
#endif
        break;
    case 6:

        if (KillFlg == 0) {
            KillFlg++;
            break;
        }
        DelData();
        ResetData();
        return -1;
    }

    return Accesmode;
}

Audio_control::Audio_control()
{
    int checkListNo;
    int flg;
    char* Null; // Unused locals
    Null = "NULL";
    flg = 0;
    checkListNo = 0;
    NowNum = saveData->dtBgm;
    Strkanji = 0;
    kanji = 0;
    Infokanji = 0;
    mask = 0;
    scrmask = 0;
    ScrLayer = 0;
    PreviewCount = -1;
    AccsMode = 1;

    StrNumber = 0;
    WaveNumber = 0;

    Tmpsize.x = 130.0f;
    Tmpsize.y = 131.0f;
    Tmpsize.wid = 155.0f;
    Tmpsize.hi = 153.0f;

    laysize.x = 130.0f;
    laysize.y = 131.0f;
    laysize.wid = 305.0f;
    laysize.hi = 153.0f;

    scrsize.x = 246.0f;
    scrsize.y = 8.0f;
    scrsize.hi = 138.0f;
    scrsize.wid = 5.0f;
    loadFlag = 0;
    Numremit = 10;
    shiftRemit = 7;
    UpRemit = 2;
    RepeatCount = GAME_FRAMES(30);

    ResetData();
}

Audio_control::~Audio_control()
{
    if (kanji) {
        delete[] kanji;
        kanji = 0;
    }
    if (Strkanji) {
        delete[] Strkanji;
        Strkanji = 0;
    }
    if (Infokanji) {
        delete[] Infokanji;
        Infokanji = 0;
    }
    if (mask) {
        delete mask;
        mask = 0;
    }
    if (scrmask) {
        delete scrmask;
        scrmask = 0;
    }
    if (ScrLayer) {
        delete ScrLayer;
        ScrLayer = 0;
    }
}

void Audio_control::ResetData()
{
    pushflg = 0;
    MinMax = 0;
    pushcnt = 0;
    listNO = 0;

    Accesmode = 0;
    KillFlg = 0;
    if (NowNum == -1) {
        NowNum = -1;
    }
}

void Audio_control::SetData()
{
    int m;

    if (WaveNumber) {
#ifdef VERSION_JP
        kanji = new ccKanji[WaveNumber];
#else
        kanji = new ccKanji[Numremit];
#endif
    }
    if (StrNumber) {
#ifdef VERSION_JP
        Strkanji = new ccKanji[StrNumber];
#else
        Strkanji = new ccKanji[Numremit];
#endif
    }
    Infokanji = new ccKanji[7];

    mask = new ccMask(2, 0);
    scrmask = new ccMask(2, 0);

#ifdef VERSION_JP
    for (m = 0; m < WaveNumber; m++) {
        kanji[m].SetDrawLayer(layer);
        kanji[m].SetColor(7);
    }

    for (m = 0; m < StrNumber; m++) {
        Strkanji[m].SetDrawLayer(layer);
        Strkanji[m].SetColor(7);
    }
#else
    if (WaveNumber) {
        for (m = 0; m < Numremit; m++) {
            kanji[m].SetDrawLayer(layer);
            kanji[m].SetColor(7);
        }
    }

    if (StrNumber) {
        for (m = 0; m < Numremit; m++) {
            Strkanji[m].SetDrawLayer(layer);
            Strkanji[m].SetColor(7);
        }
    }
#endif

    for (m = 0; m < 7; m++) {
        Infokanji[m].SetDrawLayer(layer);
        Infokanji[m].SetColor(7);
    }

    ScrLayer = new ccLayer(0x81, 0);
    ScrLayer->SetFrame(Tmpsize.x, Tmpsize.y, Tmpsize.wid, Tmpsize.hi);

    mask->SetDrawLayer(layer);
#ifdef VERSION_PAL
    mask->SetTex("xddesk01" LANGUAGE_SUFFIX, "TEX_xddcurs1", 1);

    scrmask->SetDrawLayer(ScrLayer);
    scrmask->SetTex("xddesk01" LANGUAGE_SUFFIX, "TEX_xddcurs1", 1);
#else
    mask->SetTex("xddesk01", "TEX_xddcurs1", 1);

    scrmask->SetDrawLayer(ScrLayer);
    scrmask->SetTex("xddesk01", "TEX_xddcurs1", 1);
#endif
}

void Audio_control::ControlDataSet(ccLayer* TempLayer)
{
    layer = TempLayer;
    SetViewFrame(layer, laysize.x, laysize.y, laysize.wid, laysize.hi, 0.85714287f);

    ClearFlg = saveData->clearFlag;
}

void Audio_control::DelData()
{
#ifndef VERSION_JP
    if (Infokanji) {
        delete[] Infokanji;
        Infokanji = 0;
    }
#endif
    if (Strkanji) {
        delete[] Strkanji;
        Strkanji = 0;
    }
    if (kanji) {
        delete[] kanji;
        kanji = 0;
    }
    if (mask) {
        delete mask;
        mask = 0;
    }
    if (scrmask) {
        delete scrmask;
        scrmask = 0;
    }
    if (ScrLayer) {
        delete ScrLayer;
        ScrLayer = 0;
    }
}

static inline int StrOn(ccSaveData* sd, int no)
{
    return *(no / 32 + sd->dtStrList) & (1 << (no % 32));
}

void Audio_control::AddWaveList()
{
    int Flg;
    int checkListNo;
    checkListNo = 0;

    for (;;) {
        if (strncmp(Wave[checkListNo].title, DESKTOP_MEDIA_END, sizeof(DESKTOP_MEDIA_END)) == 0) {
            break;
        }

#ifdef VERSION_JP
        Flg = BgmOn(saveData, checkListNo);

        if (checkListNo < MAX_WAVE_NUM && Flg) {
            WaveList.push_back(&Wave[checkListNo]);
            WaveNumber = WaveList.size();
        }
#else
        // The original track at Default_WAVE_NUM is appended last, after the tracks that follow it.
        if (checkListNo != Default_WAVE_NUM) {
            Flg = BgmOn(saveData, checkListNo);

            if (checkListNo < MAX_WAVE_NUM && Flg) {
                WaveList.push_back(&Wave[checkListNo]);
                WaveNumber = WaveList.size();
            }
        }
#endif

        checkListNo++;
    }

#ifdef VERSION_JP
    WaveList.push_back(&Wave[MAX_WAVE_NUM]);
#else
    WaveList.push_back(&Wave[Default_WAVE_NUM]);
#endif
    WaveNumber = WaveList.size();
}

void Audio_control::AddStrList()
{
    int Flg;

    int checkListNo = 0;
    int StrNum = 0;
    int StreamListNum[3] = { 18, 42, 63 };

    for (;;) {
        if (strncmp(Stream[checkListNo].name, DESKTOP_MEDIA_END, sizeof(DESKTOP_MEDIA_END)) == 0) {
            break;
        }

        Flg = StrOn(saveData, checkListNo);

        if (Flg) {
            StrList.push_back(&Stream[checkListNo]);
            StrNumber = StrList.size();

            if (checkListNo < StreamListNum[0]) {
                StrNum = 1;
            }
            else if (checkListNo < StreamListNum[1]) {
                StrNum = 2;
            }
            else if (checkListNo < StreamListNum[2]) {
                StrNum = 3;
            }
            else if (StreamListNum[2] <= checkListNo) {
                StrNum = 4;
            }

            StrNumList.push_back(StrNum);
        }

        checkListNo++;
    }
}

#ifndef VERSION_US
static const char* _KeepAudioStrings(int i)
{
    return i == 0 ? STR_STR_MODE : (i == 1 ? STR_SND_MODE : "#G");
}
static inline signed char ClearFlagOf(ccSaveData* s)
{
    return s->clearFlag;
}
#endif

int Audio_control::SelectMode()
{
    char colortitle[30] = "";
    char NO[10] = "";
    char STR[20] = "";
    int Mode;
    Mode = 0;

    strcpy(colortitle, "#G");

    if (KeyRepeat(0x1000)) {
        AccsMode--;
        ccSeOn(6);
    }
    else if (KeyRepeat(0x4000)) {
        AccsMode++;
        ccSeOn(6);
    }

    if (AccsMode <= 0) {
        AccsMode = 2;
    }
    if (AccsMode > 2) {
        AccsMode = 1;
    }
    if (ccSys->pad[0].push & saveData->assignPADok) {
        if (AccsMode == 2 && saveData->parodyFlag) {
            ccSeOn(20);
        }
        else {
            switch (AccsMode) {
            case 1:
                Mode = 1;
                break;
            case 2:
                Mode = 4;
                break;
            }
            listNO = 0;
            MinMax = 0;
            ccSeOn(4);
        }
    }
    else if (ccSys->pad[0].push & saveData->assignPADcancel) {
        Mode = 6;
    }

    switch (AccsMode) {
    case 1:
        strcat(colortitle, STR_SND_MODE);

        Infokanji[0].SetPos(34.0f, 60.0f);
        Infokanji[0].Disp(colortitle);
        Infokanji[1].SetPos(34.0f, 95.0f);
        Infokanji[1].Disp(STR_STR_MODE);
        TimeAlphaCurDraw(21, 65, 0);

#ifdef VERSION_PAL
        Infokanji[2].SetPos(162.0f, 140.0f);
        Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 5));

        Infokanji[3].SetPos(162.0f, 157.0f);
#elif defined(VERSION_US)
        Infokanji[2].SetPos(165.0f, 140.0f);
        Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 5));

        Infokanji[3].SetPos(165.0f, 157.0f);
#else
        Infokanji[2].SetPos(159.0f, 140.0f);
        Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 5));

        Infokanji[3].SetPos(159.0f, 157.0f);
#endif
        Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 6));

        break;
    case 2:

        strcat(colortitle, STR_STR_MODE);

        Infokanji[0].SetPos(34.0f, 60.0f);
        Infokanji[0].Disp(STR_SND_MODE);
        Infokanji[1].SetPos(34.0f, 95.0f);
        Infokanji[1].Disp(colortitle);

        TimeAlphaCurDraw(21, 100, 0);

#ifdef VERSION_US
        if (saveData->clearFlag >= volumeNum) {
            Infokanji[2].SetPos(165.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 3));

            Infokanji[3].SetPos(165.0f, 157.0f);
            Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 4));
        }
#else
        if (ClearFlagOf(saveData) >= volumeNum) {
#ifdef VERSION_PAL
            Infokanji[2].SetPos(162.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 3));

            Infokanji[3].SetPos(162.0f, 157.0f);
#else
            Infokanji[2].SetPos(159.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 3));

            Infokanji[3].SetPos(159.0f, 157.0f);
#endif
            Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 4));
        }
#endif

        else if (saveData->parodyFlag) {
#ifdef VERSION_PAL
            Infokanji[2].SetPos(162.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 9));

            Infokanji[3].SetPos(162.0f, 157.0f);
#elif defined(VERSION_US)
            Infokanji[2].SetPos(165.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 9));

            Infokanji[3].SetPos(165.0f, 157.0f);
#else
            Infokanji[2].SetPos(159.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 9));

            Infokanji[3].SetPos(159.0f, 157.0f);
#endif
            Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 10));
        }
        else {
            dec2sjis(volumeNum, NO, 2, 0);

#ifdef VERSION_PAL
            Infokanji[2].SetPos(162.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 0));

            strcpy(STR, ccKanjiStrSeparate(STR_STR_LOCK, 1));
            strcat(STR, NO);
            strcat(STR, ccKanjiStrSeparate(STR_STR_LOCK, 2));

            Infokanji[3].SetPos(162.0f, 157.0f);
            Infokanji[3].Disp(STR);
#elif defined(VERSION_US)
            Infokanji[2].SetPos(165.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 0));

            strcpy(STR, ccKanjiStrSeparate(STR_STR_LOCK, 1));
            strcat(STR, NO);
            strcat(STR, ccKanjiStrSeparate(STR_STR_LOCK, 2));

            Infokanji[3].SetPos(165.0f, 157.0f);
            Infokanji[3].Disp(STR);
#else
            strcpy(STR, STR_STR_LOCK);
            strcat(STR, NO);
            strcat(STR, ccKanjiStrSeparate(STR_STR_LOCK, 1));

            Infokanji[2].SetPos(159.0f, 140.0f);
            Infokanji[2].Disp(STR);

            Infokanji[3].SetPos(159.0f, 157.0f);
            Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 2));
#endif
        }
        break;
    }

    return Mode;
}

void Audio_control::Strlist()
{
    switch (Accesmode) {
    case 4:
        StartStream();

        if (PreviewCount == -1) {
            ListMove(listNO, MinMax, StrNumber);
        }

    case 5:
        SetLength(MinMax, StrNumber);

        WriteStrList(listNO, MinMax);
        break;
    }
}

void Audio_control::StartStream()
{
#ifdef VERSION_JP
    if (PreviewCount == -1 && (ccSys->pad[0].push & saveData->assignPADok)) {
        if (StrNumList[listNO] <= ClearFlg) {
            PreviewCount = 0;
            scFadeDef->EntryFlash3(30, 1, 1, 0x80000000);
            game->enableReset = 0;
        }
    }
#else
    if (PreviewCount == -1 && (ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1 && dtMenu->openReqNum < 0) {
        if (StrNumList[listNO] <= ClearFlg) {
#ifdef VERSION_KR
            if (saveData->voice == 1 && StrNumList[listNO] < 2) {
                ccTscb* tsm = ccStartThread(ccThStrLock, 2, 0x800);
                tsm->mask |= 2;
                dtMenu->openReqNum = 7;
                return;
            }
#elif defined(VERSION_PAL)
            if (!saveData->voice && StrNumList[listNO] < 2) {
                ccTscb* tsm = ccStartThread(ccThStrLock, 2, 0x800);
                tsm->mask |= 2;
                dtMenu->openReqNum = 7;
                return;
            }
#endif
            PreviewCount = 0;
#ifdef VERSION_US
            scFadeDef->EntryFlash3(30, 1, 1, 0x80000000, 0.0f, 0.0f, 512.0f, 384.0f);
#else
            scFadeDef->EntryFlash3(30, 1, 1, 0x80000000);
#endif
            game->enableReset = 0;
        }
    }
#endif
    else if (PreviewCount == -1 && (ccSys->pad[0].push & saveData->assignPADcancel)) {
        Accesmode = 2;
        ccSeOn(7);
    }

    if (PreviewCount >= 0) {
        PreviewCount++;
    }
    if (PreviewCount == 30) {
        Accesmode = 5;
    }
}

#ifndef VERSION_US
static void ccThStrLock(void* data)
{
    ccTscb* tsm = (ccTscb*)data;
    ccSeOn(16);
    {
        char* s1 = ccKanjiStrSeparate(STR_STR_LOCK, 12);
        ccMsg->ChangeInfo(ccKanjiStrSeparate(STR_STR_LOCK, 11), s1, 0, 0, -1, -1);
    }
    tsm->Breath(5);
    while (!ccMsg->Check(0)) {
        tsm->Breath(1);
    }
    {
        char* s2;
        char* s1;
        s1 = ccKanjiStrSeparate(STR_STR_LOCK, 15);
        s2 = ccKanjiStrSeparate(STR_STR_LOCK, 14);
        ccMsg->ChangeInfo(ccKanjiStrSeparate(STR_STR_LOCK, 13), s2, s1, 0, -1, -1);
    }
    tsm->Breath(5);
    while (!ccMsg->Check(0)) {
        tsm->Breath(1);
    }
    {
        char* s1 = ccKanjiStrSeparate(STR_STR_LOCK, 17);
        ccMsg->ChangeInfo(ccKanjiStrSeparate(STR_STR_LOCK, 16), s1, 0, 0, -1, -1);
    }
    tsm->Breath(5);
    while (!ccMsg->Check(0)) {
        tsm->Breath(1);
    }
    ccMsg->Close();
    dtMenu->externFlag = 1;
    ccDeleteThread(tsm);
}
#endif

void Audio_control::SimplePlayStream(int num)
{
    unsigned int bgcol;
    ccTscb* tsmStrm;
    ccStream* ccs;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccEvMsgData* sm;
    ccLayer* msgLayer;
    ccLayer* oldWinLayer;
    ccLayer* oldMsgLayer;
    ccMsgData m;
#endif
    bgcol = ccSys->bgColor;
    ccSys->SetClearColor(0);

    tsmStrm = ccStartThread((void (*)(void*))ccThExecuteStream, 0x21, 0x1000);

    tsmStrm->SetParam(0, num);

    while ((ccs = ccGetStreamAdrs()) == 0) {
        ccBreathThread(1);
    }

    while (!(ccs->state & 8)) {
        ccBreathThread(1);
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    sm = evStrMsgTbl[num];
    if (sm) {
        msgLayer = new ccLayer(242, 0);
        msgLayer->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);

        oldWinLayer = menuWin->layer;
        oldMsgLayer = ccMsg->layer;
        menuWin->layer = msgLayer;
        ccMsg->layer = msgLayer;
    }

#ifdef VERSION_PAL
    demoStrNum = num;
    demoFrame = 0;
#endif
#endif

    for (;;) {
        if (tsmStrm->GetParamValue(0) == -1) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (sm) {
                ccMsg->Close();
            }
#endif
            break;
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (sm) {
            int msg = ccGetStreamDemoMsg();
#ifdef VERSION_PAL
            msg = AdjustDemoMsg(msg);
#endif
            if (msg == -1) {
                ccMsg->Close();
            }
            else if (msg != -2) {
                ccEvMsgData* smn = &sm[msg];

                if (saveData->strWinMode) {
                    m.emode = 0x200;
#ifdef VERSION_PAL
                    if (smn->emode & 0x2000) {
                        m.emode |= 0x2000;
                    }
#endif
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate(smn->str, 0);
                    m.str[2] = ccKanjiStrSeparate(smn->str, 1);
                    m.str[3] = ccKanjiStrSeparate(smn->str, 2);
                    ccMsg->Change(&m, smn->name, -1, -1);
                }
            }
            ccLayer::active = msgLayer;
            ccMsg->Disp();
            menuWin->Trans();
        }
#endif

        ccBreathThread(1);
    }

    ccDeleteThread(tsmStrm);

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (sm) {
        ccBreathThread(3);
        menuWin->layer = oldWinLayer;
        ccMsg->layer = oldMsgLayer;
        delete msgLayer;
    }
#endif

    ccSys->SetClearColor(bgcol & 0xFFFFFF);
}

void Audio_control::Wavelist()
{
    ListMove(listNO, MinMax, WaveNumber);

    SetLength(MinMax, WaveNumber);

    WriteList();

    ChangeWeve();
}

void Audio_control::ChangeWeve()
{
    int NO;
    if (loadFlag == 1) {
        if (bgmLoad->GetParamValue(1) == 1) {
            ccDeleteThread(bgmLoad);
            loadFlag = 0;

            game->SetEnableResetFlag(1);

            return;
        }
        return;
    }

#ifdef VERSION_JP
    if (ccSys->pad[0].push & saveData->assignPADok) {
        ccSeOn(4);

        NO = WaveList[listNO]->NO;

        if (NO != NowNum && loadFlag != 1) {
            bgmLoad = ccStartThread(BgmRead, 0x10, 0x800);
            bgmLoad->SetParam(0, reinterpret_cast<spointer>(&Wave[NO]));
            bgmLoad->SetParam(1, 0);
            bgmLoad->SetParam(2, NowNum);
            loadFlag = 1;
            NowNum = NO;

            SetDtBgm(saveData, NowNum);

            game->enableReset = 0;
        }
    }
#else
    if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1 && dtMenu->openReqNum < 0) {
        ccSeOn(4);

        NO = WaveList[listNO]->NO;

        if (NO != NowNum && loadFlag != 1) {
            bgmLoad = ccStartThread(BgmRead, 0x10, 0x800);
            bgmLoad->SetParam(0, reinterpret_cast<spointer>(&Wave[NO]));
            bgmLoad->SetParam(1, 0);
            bgmLoad->SetParam(2, NowNum);
            loadFlag = 1;
            // The radio entry (BGM 51) plays without becoming the desktop BGM.
            if (NO != 51) {
                NowNum = NO;
                SetDtBgm(saveData, NowNum);
            }

            game->enableReset = 0;
        }
    }
#endif
    else if (ccSys->pad[0].push & saveData->assignPADcancel) {
        Accesmode = 2;
        ccSeOn(7);
    }
}

void Audio_control::TimeAlphaCurDraw(int x, int y, int Modeflg)
{
    int TmpAlpha;
    int tp0;
    int tp1;
    int Sw;
    if ((Sw = ccSys->GetFrameRate()) == 2) {
        TmpAlpha = ccSys->count & 0x7F;
        tp0 = 0x40;
        tp1 = 0x80;
    }
    else {
        TmpAlpha = (ccSys->count * 5) % 0xA0;
        tp0 = 0x50;
        tp1 = 0xA0;
    }

    if (TmpAlpha >= tp0) {
        TmpAlpha = tp1 - TmpAlpha;
    }

    if (Modeflg) {
        mask->SetAlpha((int)(48.0f + TmpAlpha));
        mask->SetTexPos(0, 0, 1);
        mask->SetSize(13, 10);
    }
    else {
        mask->SetAlpha((int)(48.0f + TmpAlpha));
        mask->SetTexPos(13, 0, 1);
        mask->SetSize(14, 11);
    }

    mask->SetPos(x, y);
    mask->MakePacket(0, 1);
    mask->SendPacket();

    mask->SetAlpha(0x80);
}

inline void BgmChange(WaveData* w, int old)
{
    ccSndChangeData(w, old);
}

static void BgmRead(void* data)
{
    ccTscb* tsm;

    tsm = (ccTscb*)data;
    tsm->name = "LOAD_BGM";

    BgmChange((WaveData*)tsm->param[0], tsm->param[2]);
    tsm->param[1] = 1;
    for (;;) {
        tsm->Breath(1);
    }
}

void Audio_control::DrawBack()
{
    if (mask) {
        mask->SendPacket();
    }
    if (scrmask) {
        scrmask->SendPacket();
    }
}

void Audio_control::SetLength(int MinMax, int Number)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    float T = (float)(Numremit << 4) / (float)(Number << 4);
    float Temp = scrsize.hi * T;
    if (Temp > scrsize.hi) {
        Temp = scrsize.hi;
    }
#else
    float h;
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;
    h = (float)(Number << 4);
    T = (float)(Numremit << 4) / h;

    h = scrsize.hi;
    Len = h * T;
    if (Len > h) {
        Len = h;
    }
#endif

    scrmask->SetTexPos(0, 23, 1);
    scrmask->SetTexelSize(7, 7);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    scrmask->SetDrawSize(scrsize.wid, Temp);

    float x = Tmpsize.wid - scrsize.wid - 3.0f;
    float Len = (scrsize.hi - Temp) / (float)(Number - Numremit);
    float y;
#else
    scrmask->SetDrawSize(scrsize.wid, Len);

    x = Tmpsize.wid - scrsize.wid - 3.0f;

    moveY = (float)(Number - Numremit);
    Temp = (scrsize.hi - Len) / moveY;
#endif
    if (listNO == Number - 1) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        y = scrsize.y + (scrsize.hi - Temp);
#else
        y = scrsize.y + (scrsize.hi - Len);
#endif
    }
    else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        y = scrsize.y + Len * MinMax;
#else
        y = scrsize.y + Temp * MinMax;
#endif
    }

    scrmask->SetPos(x, y);

    scrmask->MakePacket(0, 1);
}
void Audio_control::WriteStrList(int listNO, int MinMax)
{
    int counter, n = 0;
    int BookLockFlg;

    char colortitle[34] = "";
    char colorfrom[20] = "";
    int csr;
    StrData* strList;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    std::vector<StrData*>::iterator theIterator;
#else
    StrData** theIterator;
#endif
    strcpy(colortitle, "#G");
    strcpy(colorfrom, "#G");

    for (theIterator = StrList.begin() + MinMax; theIterator != StrList.end(); theIterator++) {
        strList = *theIterator;
        BookLockFlg = StrNumList[n + MinMax];

        if (BookLockFlg <= ClearFlg) {
            if (listNO == n + MinMax) {
#if defined(VERSION_US) || defined(VERSION_JP)
                strcat(colortitle, strList->name);
#endif
                Strkanji[n].SetPos(32.0f, n * 17 + 5);
#ifdef VERSION_KR
                Strkanji[n].SetColor(20);
                if (saveData->voice == 1 && BookLockFlg < 2) {
                    Strkanji[n].SetColor(12);
                }
                Strkanji[n].Disp(strList->name);
                Strkanji[n].SetColor(7);
#elif defined(VERSION_PAL)
                Strkanji[n].SetColor(20);
                if (!saveData->voice && BookLockFlg < 2) {
                    Strkanji[n].SetColor(12);
                }
                Strkanji[n].Disp(strList->name);
                Strkanji[n].SetColor(7);
#else
                Strkanji[n].Disp(colortitle);
#endif
                csr = n * 17 + 10;
                TempStr = strList;

#ifdef VERSION_PAL
                Infokanji[2].SetPos(162.0f, 140.0f);
                Infokanji[2].Disp(strList->comment);

                Infokanji[3].SetPos(162.0f, 157.0f);
#elif defined(VERSION_US)
                Infokanji[2].SetPos(165.0f, 140.0f);
                Infokanji[2].Disp(strList->comment);

                Infokanji[3].SetPos(165.0f, 157.0f);
#else
                Infokanji[2].SetPos(159.0f, 140.0f);
                Infokanji[2].Disp(strList->comment);

                Infokanji[3].SetPos(159.0f, 157.0f);
#endif
                Infokanji[3].Disp(ccKanjiStrSeparate(strList->comment, 1));
            }
            else {
                Strkanji[n].SetColor(7);
#ifdef VERSION_KR
                if (saveData->voice == 1 && BookLockFlg < 2) {
                    Strkanji[n].SetColor(0);
                }
#elif defined(VERSION_PAL)
                if (!saveData->voice && BookLockFlg < 2) {
                    Strkanji[n].SetColor(0);
                }
#endif
                Strkanji[n].SetPos(32.0f, n * 17 + 5);
                Strkanji[n].Disp(strList->name);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                Strkanji[n].SetColor(7);
#endif
            }
        }
        else {
            if (listNO == n + MinMax) {
#if defined(VERSION_US) || defined(VERSION_JP)
                strcat(colortitle, strList->name);
#endif
                Strkanji[n].SetPos(32.0f, n * 17 + 5);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                Strkanji[n].SetColor(12);
                Strkanji[n].Disp(strList->name);
                Strkanji[n].SetColor(7);
#else
                Strkanji[n].Disp(colortitle);
#endif
                csr = n * 17 + 10;
                TempStr = strList;

#ifdef VERSION_PAL
                Infokanji[2].SetPos(162.0f, 140.0f);
                Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 7));

                Infokanji[3].SetPos(162.0f, 157.0f);
#elif defined(VERSION_US)
                Infokanji[2].SetPos(165.0f, 140.0f);
                Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 7));

                Infokanji[3].SetPos(165.0f, 157.0f);
#else
                Infokanji[2].SetPos(159.0f, 140.0f);
                Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 7));

                Infokanji[3].SetPos(159.0f, 157.0f);
#endif
                Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 8));
            }
            else {
                Strkanji[n].SetColor(0);
                Strkanji[n].SetPos(32.0f, n * 17 + 5);
                Strkanji[n].Disp(strList->name);
                Strkanji[n].SetColor(7);
            }
        }

        n++;
        if (n == Numremit) {
            break;
        }
    }

    TimeAlphaCurDraw(20, csr + 1, 0);
}

void Audio_control::WriteList()
{
    int counter;
    int n = counter = 0;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    int csr;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    std::vector<WaveData*>::iterator theIterator;
#else
    WaveData** theIterator;
#endif
    strcpy(colortitle, "#G");
    strcpy(colorfrom, "#G");

    for (theIterator = WaveList.begin() + MinMax; theIterator != WaveList.end(); theIterator++) {
        TempWave = *theIterator;

        if (listNO == n + MinMax) {
            strcat(colortitle, TempWave->title);

            kanji[n].SetPos(32.0f, n * 17 + 5);
            kanji[n].Disp(colortitle);
            csr = n * 17 + 10;

#ifdef VERSION_JP
            Infokanji[2].SetPos(159.0f, 140.0f);
            Infokanji[2].Disp(TempWave->comment);

            Infokanji[3].SetPos(159.0f, 157.0f);
#elif defined(VERSION_PAL)
            Infokanji[2].SetPos(162.0f, 140.0f);
            Infokanji[2].Disp(TempWave->comment);

            Infokanji[3].SetPos(162.0f, 157.0f);
#else
            Infokanji[2].SetPos(165.0f, 140.0f);
            Infokanji[2].Disp(TempWave->comment);

            Infokanji[3].SetPos(165.0f, 157.0f);
#endif
            Infokanji[3].Disp(ccKanjiStrSeparate(TempWave->comment, 1));
        }
        else {
            kanji[n].SetPos(32.0f, n * 17 + 5);
            kanji[n].Disp(TempWave->title);
        }

        n++;
        if (n == Numremit) {
            break;
        }
    }

    TimeAlphaCurDraw(20, csr + 1, 0);
}

void Audio_control::ListMove(int& listNO, int& MinMax, int& Number)
{
    int SW;
    int Listremit;
    SW = 0;

    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        pushflg = 0;
        pushcnt = 0;
    }

    if (!loadFlag) {
        if (KeyRepeat(0x1000)) {
            listNO--;
            SW = 2;

            if (listNO < 0) {
                listNO = Number - 1;
                MinMax = listNO - Numremit + 1;
                if (MinMax < 0) {
                    MinMax = 0;
                }
            }
            ccSeOn(6);
        }
        else if (KeyRepeat(0x4000)) {
            listNO++;
            ccSeOn(6);
            SW = 1;

            if (listNO > Number - 1) {
                listNO = 0;
                MinMax = 0;
            }
        }
    }
    else {
        return;
    }

    Listremit = Number - (MinMax + Numremit);
    if (shiftRemit < listNO - MinMax) {
        if (SW == 1 && Listremit > 0) {
            MinMax++;
        }
    }

    if (SW == 2 && MinMax > 0) {
        if (listNO - UpRemit < MinMax) {
            MinMax--;
        }
    }
}
