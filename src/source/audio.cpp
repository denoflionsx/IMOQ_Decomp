// D:\usr\RpgUS\prog\source\audio.cpp
// The desktop's "Audio" window: pick desktop music from the tracks the player
// has, or preview the movies ("Movie Mode").

#include "include_asm.h"
static char* STR_STR_MODE = "Movie Mode";
static char* STR_SND_MODE = "Sound Mode";
// NUL-separated lines, picked with ccKanjiStrSeparate.
static char* STR_STR_LOCK = "#YClear the game#W\0for #YVol.\0#W movies.\0Watch movies \0you've obtained.\0"
                            "Change desktop \0music.\0???\0#YClear the game#W.\0Cannot be used in\0Parody Mode.\0";
#include "source/namemsg.h"
// The game inlines all three levels of the vector's destructor: any explicit
// inline depth does that, the default ("smart") stops after two.
#pragma inline_depth(4)
#include "msl_vector.h"
#include "string.h"
#include "source/MediaTbl.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/stream.h"
#include "source/wavetbl.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"

class RECT {  // size 0x10
public:
    /* 0x0 */ float x;
    /* 0x4 */ float y;
    /* 0x8 */ float hi;
    /* 0xC */ float wid;
};

class Audio_control {  // size 0xc0
public:
    /* 0x00 */ std::vector<WaveData*> WaveList;
    /* 0x0C */ std::vector<StrData*> StrList;
    /* 0x18 */ std::vector<int> StrNumList;  // the volume each movie needs
    /* 0x24 */ int pushflg;
    /* 0x28 */ int pushcnt;
    /* 0x2C */ int ClearFlg;
    /* 0x30 */ int listNO;
    /* 0x34 */ int Numremit;
    /* 0x38 */ int WaveNumber;
    /* 0x3C */ int StrNumber;
    /* 0x40 */ int Accesmode;
    /* 0x44 */ int MinMax;
    /* 0x48 */ char KillFlg;
    /* 0x4C */ int NowNum;
    /* 0x50 */ int PreviewCount;
    /* 0x54 */ RECT scrsize;
    /* 0x64 */ RECT laysize;
    /* 0x74 */ RECT Tmpsize;
    /* 0x84 */ signed short RepeatCount;
    /* 0x88 */ int shiftRemit;
    /* 0x8C */ int UpRemit;
    /* 0x90 */ int AccsMode;
    /* 0x94 */ ccKanji* kanji;
    /* 0x98 */ ccKanji* Strkanji;
    /* 0x9C */ ccKanji* Infokanji;
    /* 0xA0 */ ccLayer* layer;
    /* 0xA4 */ ccLayer* ScrLayer;
    /* 0xA8 */ ccMask* mask;
    /* 0xAC */ ccMask* scrmask;
    /* 0xB0 */ WaveData* TempWave;
    /* 0xB4 */ StrData* TempStr;
    /* 0xB8 */ ccTscb* bgmLoad;
    /* 0xBC */ unsigned char loadFlag;

    int MainAudio_control();
    Audio_control();
    ~Audio_control();
    void ResetData();
    void SetData();
    void ControlDataSet(ccLayer* TempLayer);
    void DelData();
    void AddWaveList();
    void AddStrList();
    int SelectMode();
    void Strlist();
    void StartStream();
    void SimplePlayStream(int num);
    void Wavelist();
    void ChangeWeve();
    void TimeAlphaCurDraw(int x, int y, int Modeflg);
    void DrawBack();
    void SetLength(int MinMax, int Number);
    void WriteStrList(int listNO, int MinMax);
    void WriteList();
    void ListMove(int& listNO, int& MinMax, int& Number);

    // Key repeat for the cursor (as in acces). The name is ours.
    unsigned char KeyRepeat(unsigned int key)
    {
        if (ccSys->pad[0].push & key) {
            pushflg = 1;
            return 1;
        } else if (ccSys->pad[0].unpush & key) {
            RepeatCount = 30;
            pushflg = 0;
            return 0;
        } else if (ccSys->pad[0].repeat & key) {
            pushcnt++;
            if (pushcnt == RepeatCount) {
                RepeatCount = 9;
                pushcnt = 2;
                return 1;
            }
        }
        return 0;
    }
};
typedef char check_size_Audio_control[sizeof(Audio_control) == 0xc0 ? 1 : -1];

static void BgmRead(void* data);

// Inline: the game loads the frame before the layer (as in acces). The name
// is ours.
inline void SetViewFrame(ccLayer* l, float x, float y, float w, float h, float ay)
{
    l->view->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, ay);
}

// Inline, taking the sprite first (as in acces and webnews). The names are
// ours.
inline void SetLayer(ccSprite* s, ccLayer* l)
{
    s->layer = l;
}
inline void SetColorOf(ccSprite* s, int n)
{
    s->SetColor(n);
}

// Inline: the game loads the value before the thread (as in acces). The name
// is ours.
inline void SetParam(ccTscb* t, int i, int v)
{
    t->param[i] = v;
}

// Inline, taking the sprite first (as in message). The name is ours.
inline void SetUVSize(ccSprite* s, int u, int v)
{
    s->su = u;
    s->sv = v;
}

// Inline: the game loads game before the value it stores (as in acces). The
// name is ours.
inline void SetEnableReset(ccGame* g, int v)
{
    g->enableReset = v;
}

// Set the screen's clear color (as in the area files). The name is ours.
inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq =
        (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

// A stream's state flags (ccStream's members aren't declared yet, see
// system/libccs.h). The name is ours.
inline unsigned short StreamState(ccStream* s)
{
    return *(unsigned short*)((char*)s + 0x17E);
}

#ifdef NON_MATCHING
// EntryFlash's mov.s f13,f12 is scheduled one slot later in the game.
int Audio_control::MainAudio_control()
{
    int TempAccesmode;
    ccTscb* tsmWake;
    int m;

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
            if (Strkanji) {
                delete[] Strkanji;
                Strkanji = 0;
            }
            if (kanji) {
                delete[] kanji;
                kanji = 0;
            }
            ccSndMoviePlayer(0, NowNum);
            ccSys->SetFrameRate(2);
            tsmWake = ccCheckThreadMovingName("DESKTOP");
            tsmWake->mask |= 2;
            ccSleepAllThread();
            SimplePlayStream(TempStr->StrNum);
            ccWakeAllThread();
            kanji = new ccKanji[Numremit];
            Strkanji = new ccKanji[Numremit];
            for (m = 0; m < Numremit; m++) {
                SetLayer(&kanji[m], layer);
                SetColorOf(&kanji[m], 7);
                SetLayer(&Strkanji[m], layer);
                SetColorOf(&Strkanji[m], 7);
            }
            ccSndMoviePlayer(1, NowNum);
            ccSys->SetFrameRate(1);
            tsmWake->mask &= ~2;
            scFadeDef->EntryFlash(30, 0x80000000, 0.0f, 0.0f, 512.0f, 384.0f);
        }
        Strlist();
        if (--PreviewCount == -1) {
            Accesmode = 4;
            pushflg = 0;
            pushcnt = 0;
            SetEnableReset(game, 1);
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
        break;
    case 3:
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
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/MainAudio_control__13Audio_controlFv.s")
#endif

Audio_control::Audio_control()
{
    int checkListNo;
    int flg;
    char* Null;

    // Dead: the debug info keeps these locals, and "NULL" is the file's first
    // use of the literal AddWaveList and AddStrList compare with.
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
    RepeatCount = 30;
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

#ifdef NON_MATCHING
// SetViewFrame: the game schedules mov.s f19,f18 after the divisions.
void Audio_control::SetData()
{
    int m;

    if (WaveNumber) {
        kanji = new ccKanji[Numremit];
    }
    if (StrNumber) {
        Strkanji = new ccKanji[Numremit];
    }
    Infokanji = new ccKanji[7];
    mask = new ccMask(2, 0);
    scrmask = new ccMask(2, 0);
    if (WaveNumber) {
        for (m = 0; m < Numremit; m++) {
            SetLayer(&kanji[m], layer);
            SetColorOf(&kanji[m], 7);
        }
    }
    if (StrNumber) {
        for (m = 0; m < Numremit; m++) {
            SetLayer(&Strkanji[m], layer);
            SetColorOf(&Strkanji[m], 7);
        }
    }
    for (m = 0; m < 7; m++) {
        SetLayer(&Infokanji[m], layer);
        SetColorOf(&Infokanji[m], 7);
    }
    ScrLayer = new ccLayer(0x81, 0);
    SetViewFrame(ScrLayer, Tmpsize.x, Tmpsize.y, Tmpsize.wid, Tmpsize.hi, 1.0f);
    SetLayer(mask, layer);
    mask->SetTex("xddesk01", "TEX_xddcurs1", 1);
    SetLayer(scrmask, ScrLayer);
    scrmask->SetTex("xddesk01", "TEX_xddcurs1", 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/SetData__13Audio_controlFv.s")
#endif

#ifdef NON_MATCHING
// The aspect constant is loaded later in the game (as in acces); it matched until
// the switch in MainAudio_control was reordered.
void Audio_control::ControlDataSet(ccLayer* TempLayer)
{
    layer = TempLayer;
    SetViewFrame(layer, laysize.x, laysize.y, laysize.wid, laysize.hi, 0.85714287f);
    ClearFlg = saveData->clearFlag;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/ControlDataSet__13Audio_controlFP7ccLayer.s")
#endif

void Audio_control::DelData()
{
    if (Infokanji) {
        delete[] Infokanji;
        Infokanji = 0;
    }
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

#ifdef NON_MATCHING
// 8/86: operand order of the bit-list address add (sll v0 / addu a0,v0,v1).
void Audio_control::AddWaveList()
{
    int Flg;
    int checkListNo;

    checkListNo = 0;
    for (;;) {
        if (strncmp(Wave[checkListNo].title, "NULL", 5) == 0) {
            break;
        }
        Flg = *(checkListNo / 32 + saveData->dtBgmList) & (1 << (checkListNo % 32));
        if (checkListNo < MAX_WAVE_NUM && Flg) {
            WaveList.push_back(&Wave[checkListNo]);
            WaveNumber = WaveList.size();
        }
        checkListNo++;
    }
    WaveList.push_back(&Wave[MAX_WAVE_NUM]);
    WaveNumber = WaveList.size();
}
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/AddWaveList__13Audio_controlFv.s")
#endif

#ifdef NON_MATCHING
// 10/111: the same address-add operand order as AddWaveList.
void Audio_control::AddStrList()
{
    int Flg;
    int checkListNo = 0;
    int StrNum = 0;
    int StreamListNum[3] = { 18, 42, 63 };

    for (;;) {
        if (strncmp(Stream[checkListNo].name, "NULL", 5) == 0) {
            break;
        }
        Flg = *(checkListNo / 32 + saveData->dtStrList) & (1 << (checkListNo % 32));
        if (Flg) {
            StrList.push_back(&Stream[checkListNo]);
            StrNumber = StrList.size();
            if (checkListNo < StreamListNum[0]) {
                StrNum = 1;
            } else if (checkListNo < StreamListNum[1]) {
                StrNum = 2;
            } else if (checkListNo < StreamListNum[2]) {
                StrNum = 3;
            } else if (!(checkListNo < StreamListNum[2])) {
                StrNum = 4;
            }
            StrNumList.push_back(StrNum);
        }
        checkListNo++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/AddStrList__13Audio_controlFv.s")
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
    } else if (KeyRepeat(0x4000)) {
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
        } else {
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
    } else if (ccSys->pad[0].push & saveData->assignPADcancel) {
        Mode = 6;
    }
    switch (AccsMode) {
    case 1:
        strcat(colortitle, STR_SND_MODE);
        Infokanji[0].SetPos(34.0f, 60.0f);
        Infokanji[0].Disp(colortitle, -1, 1.0f, 1.0f);
        Infokanji[1].SetPos(34.0f, 95.0f);
        Infokanji[1].Disp(STR_STR_MODE, -1, 1.0f, 1.0f);
        TimeAlphaCurDraw(21, 65, 0);
        Infokanji[2].SetPos(165.0f, 140.0f);
        Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 5), -1, 1.0f, 1.0f);
        Infokanji[3].SetPos(165.0f, 157.0f);
        Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 6), -1, 1.0f, 1.0f);
        break;
    case 2:
        strcat(colortitle, STR_STR_MODE);
        Infokanji[0].SetPos(34.0f, 60.0f);
        Infokanji[0].Disp(STR_SND_MODE, -1, 1.0f, 1.0f);
        Infokanji[1].SetPos(34.0f, 95.0f);
        Infokanji[1].Disp(colortitle, -1, 1.0f, 1.0f);
        TimeAlphaCurDraw(21, 100, 0);
        if (saveData->clearFlag >= volumeNum) {
            Infokanji[2].SetPos(165.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 3), -1, 1.0f, 1.0f);
            Infokanji[3].SetPos(165.0f, 157.0f);
            Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 4), -1, 1.0f, 1.0f);
        } else if (saveData->parodyFlag) {
            Infokanji[2].SetPos(165.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 9), -1, 1.0f, 1.0f);
            Infokanji[3].SetPos(165.0f, 157.0f);
            Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 10), -1, 1.0f, 1.0f);
        } else {
            dec2sjis(volumeNum, NO, 2, 0);
            Infokanji[2].SetPos(165.0f, 140.0f);
            Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 0), -1, 1.0f, 1.0f);
            strcpy(STR, ccKanjiStrSeparate(STR_STR_LOCK, 1));
            strcat(STR, NO);
            strcat(STR, ccKanjiStrSeparate(STR_STR_LOCK, 2));
            Infokanji[3].SetPos(165.0f, 157.0f);
            Infokanji[3].Disp(STR, -1, 1.0f, 1.0f);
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

#ifdef NON_MATCHING
// 4/89: EntryFlash3's f14/f15 constants load in the other order.
void Audio_control::StartStream()
{
    if (PreviewCount == -1 && (ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1 &&
        dtMenu->openReqNum < 0) {
        if (StrNumList.begin()[listNO] <= ClearFlg) {
            PreviewCount = 0;
            scFadeDef->EntryFlash3(30, 1, 1, 0x80000000, 0.0f, 0.0f, 512.0f, 384.0f);
            game->enableReset = 0;
        }
    } else if (PreviewCount == -1 && (ccSys->pad[0].push & saveData->assignPADcancel)) {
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
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/StartStream__13Audio_controlFv.s")
#endif

#ifdef NON_MATCHING
// num/ccs and tsmStrm get s1 and s2 the other way round.
void Audio_control::SimplePlayStream(int num)
{
    unsigned int bgcol;
    ccTscb* tsmStrm;
    ccStream* ccs;

    bgcol = ccSys->bgColor;
    SetBgColor(ccSys, 0);
    tsmStrm = ccStartThread((void (*)(void*))ccThExecuteStream, 0x21, 0x1000);
    tsmStrm->param[0] = num;
    while ((ccs = ccGetStreamAdrs()) == 0) {
        ccBreathThread(1);
    }
    while (!(StreamState(ccs) & 8)) {
        ccBreathThread(1);
    }
    for (;;) {
        if (tsmStrm->param[0] == -1) {
            break;
        }
        ccBreathThread(1);
    }
    ccDeleteThread(tsmStrm);
    SetBgColor(ccSys, bgcol & 0xFFFFFF);
}
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/SimplePlayStream__13Audio_controlFi.s")
#endif

void Audio_control::Wavelist()
{
    ListMove(listNO, MinMax, WaveNumber);
    SetLength(MinMax, WaveNumber);
    WriteList();
    ChangeWeve();
}

#ifdef NON_MATCHING
// Register allocation for loadFlag/param tests and the enableReset stores.
void Audio_control::ChangeWeve()
{
    int NO;

    if (loadFlag == 1) {
        if (bgmLoad->param[1] == 1) {
            ccDeleteThread(bgmLoad);
            loadFlag = 0;
            game->enableReset = 1;
        }
    } else if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1 &&
               dtMenu->openReqNum < 0) {
        ccSeOn(4);
        NO = WaveList.begin()[listNO]->NO;
        if (NO != NowNum && loadFlag != 1) {
            bgmLoad = ccStartThread(BgmRead, 0x10, 0x800);
            bgmLoad->param[0] = (int)&Wave[NO];
            bgmLoad->param[1] = 0;
            SetParam(bgmLoad, 2, NowNum);
            loadFlag = 1;
            NowNum = NO;
            saveData->dtBgm = NowNum;
            game->enableReset = 0;
        }
    } else if (ccSys->pad[0].push & saveData->assignPADcancel) {
        Accesmode = 2;
        ccSeOn(7);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/ChangeWeve__13Audio_controlFv.s")
#endif

void Audio_control::TimeAlphaCurDraw(int x, int y, int Modeflg)
{
    int TmpAlpha;
    int tp0;
    int tp1;
    int Sw;

    Sw = ccSys->GetFrameRate();
    if (Sw == 2) {
        TmpAlpha = ccSys->count & 0x7F;
        tp0 = 0x40;
        tp1 = 0x80;
    } else {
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
    } else {
        mask->SetAlpha((int)(48.0f + TmpAlpha));
        mask->SetTexPos(13, 0, 1);
        mask->SetSize(14, 11);
    }
    mask->SetPos(x, y);
    mask->MakePacket(0, 1);
    mask->SendPacket();
    mask->SetAlpha(0x80);
}

#ifdef NON_MATCHING
// 2/19: the game loads tsm->param[2] into a1 before param[0] into a0, both from a0.
static void BgmRead(void* data)
{
    ccTscb* tsm;

    tsm = (ccTscb*)data;
    tsm->name = "LOAD_BGM";
    ccSndChangeData((WaveData*)tsm->param[0], tsm->param[2]);
    tsm->param[1] = 1;
    for (;;) {
        tsm->Breath(1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/BgmRead__FPv.s")
#endif

void Audio_control::DrawBack()
{
    if (mask) {
        mask->SendPacket();
    }
    if (scrmask) {
        scrmask->SendPacket();
    }
}

#ifdef NON_MATCHING
// The game converts Number<<4 before Numremit<<4 and loads scrsize.hi after the
// division.
void Audio_control::SetLength(int MinMax, int Number)
{
    float h;
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;

    T = (float)(Numremit << 4) / (float)(Number << 4);
    h = scrsize.hi;
    Len = h * T;
    if (Len > h) {
        Len = h;
    }
    scrmask->SetTexPos(0, 23, 1);
    SetUVSize(scrmask, 7, 7);
    scrmask->sx = scrsize.wid;
    scrmask->sy = Len;
    x = Tmpsize.wid - scrsize.wid - 3.0f;
    Temp = scrsize.hi - Len;
    moveY = Temp / (float)(Number - Numremit);
    if (listNO == Number - 1) {
        y = scrsize.y + Temp;
    } else {
        y = scrsize.y + moveY * MinMax;
    }
    scrmask->SetPos(x, y);
    scrmask->MakePacket(0, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/SetLength__13Audio_controlFii.s")
#endif

#ifdef NON_MATCHING
// The game keeps &StrList.data_ in fp for end() and saves one more register;
// computing csr after SetPos (as in WriteList) breaks WriteList.
void Audio_control::WriteStrList(int listNO, int MinMax)
{
    int counter;
    int n = 0;
    int BookLockFlg;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    int csr;
    StrData* strList;
    StrData** theIterator;

    strcpy(colortitle, "#G");
    strcpy(colorfrom, "#G");
    for (theIterator = StrList.begin() + MinMax; theIterator != StrList.end(); theIterator++) {
        strList = *theIterator;
        if (StrNumList.begin()[n + MinMax] <= ClearFlg) {
            if (listNO == n + MinMax) {
                strcat(colortitle, strList->name);
                csr = n * 17;
                Strkanji[n].SetPos(32.0f, csr + 5);
                Strkanji[n].Disp(colortitle, -1, 1.0f, 1.0f);
                csr += 10;
                TempStr = strList;
                Infokanji[2].SetPos(165.0f, 140.0f);
                Infokanji[2].Disp(strList->comment, -1, 1.0f, 1.0f);
                Infokanji[3].SetPos(165.0f, 157.0f);
                Infokanji[3].Disp(ccKanjiStrSeparate(strList->comment, 1), -1, 1.0f, 1.0f);
            } else {
                SetColorOf(&Strkanji[n], 7);
                Strkanji[n].SetPos(32.0f, n * 17 + 5);
                Strkanji[n].Disp(strList->name, -1, 1.0f, 1.0f);
            }
        } else {
            if (listNO == n + MinMax) {
                strcat(colortitle, strList->name);
                csr = n * 17;
                Strkanji[n].SetPos(32.0f, csr + 5);
                Strkanji[n].Disp(colortitle, -1, 1.0f, 1.0f);
                csr += 10;
                TempStr = strList;
                Infokanji[2].SetPos(165.0f, 140.0f);
                Infokanji[2].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 7), -1, 1.0f, 1.0f);
                Infokanji[3].SetPos(165.0f, 157.0f);
                Infokanji[3].Disp(ccKanjiStrSeparate(STR_STR_LOCK, 8), -1, 1.0f, 1.0f);
            } else {
                SetColorOf(&Strkanji[n], 0);
                Strkanji[n].SetPos(32.0f, n * 17 + 5);
                Strkanji[n].Disp(strList->name, -1, 1.0f, 1.0f);
                SetColorOf(&Strkanji[n], 7);
            }
        }
        n++;
        if (n == Numremit) {
            break;
        }
    }
    TimeAlphaCurDraw(20, csr + 1, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/source/audio/WriteStrList__13Audio_controlFii.s")
#endif

void Audio_control::WriteList()
{
    int counter;
    int n = 0;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    int csr;
    WaveData** theIterator;

    strcpy(colortitle, "#G");
    strcpy(colorfrom, "#G");
    for (theIterator = WaveList.begin() + MinMax; theIterator != WaveList.end(); theIterator++) {
        TempWave = *theIterator;
        if (listNO == n + MinMax) {
            strcat(colortitle, TempWave->title);
            kanji[n].SetPos(32.0f, n * 17 + 5);
            kanji[n].Disp(colortitle, -1, 1.0f, 1.0f);
            csr = n * 17 + 10;
            Infokanji[2].SetPos(165.0f, 140.0f);
            Infokanji[2].Disp(TempWave->comment, -1, 1.0f, 1.0f);
            Infokanji[3].SetPos(165.0f, 157.0f);
            Infokanji[3].Disp(ccKanjiStrSeparate(TempWave->comment, 1), -1, 1.0f, 1.0f);
        } else {
            kanji[n].SetPos(32.0f, n * 17 + 5);
            kanji[n].Disp(TempWave->title, -1, 1.0f, 1.0f);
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
        } else if (KeyRepeat(0x4000)) {
            listNO++;
            ccSeOn(6);
            SW = 1;
            if (listNO > Number - 1) {
                listNO = 0;
                MinMax = 0;
            }
        }
    } else {
        return;
    }
    Listremit = Number - (MinMax + Numremit);
    if (shiftRemit < listNO - MinMax && SW == 1 && Listremit > 0) {
        MinMax++;
    }
    if (SW == 2 && MinMax > 0 && listNO - UpRemit < MinMax) {
        MinMax--;
    }
}
