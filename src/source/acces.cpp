// D:\usr\RpgUS\prog\source\acces.cpp
// The desktop's wallpaper list ("Acces"): pick a wallpaper from the ones the
// player has, load it in a thread and show it behind the desktop. The
// "phantom" wallpaper shows the characters met so far.

#include "include_asm.h"
#include "source/namemsg.h"
#include "msl_vector.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/filelib.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/walltbl.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/libccs2.h"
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

class Acces_control {  // size 0xe0
public:
    /* 0x00 */ std::vector<WallData*> wallList;
    /* 0x0C */ int pushflg;
    /* 0x10 */ int pushcnt;
    /* 0x14 */ int listNO;
    /* 0x18 */ int Numremit;
    /* 0x1C */ int WallNumber;
    /* 0x20 */ int Accesmode;
    /* 0x24 */ int wallProccess;
    /* 0x28 */ int ChangeFlg;
    /* 0x2C */ int MinMax;
    /* 0x30 */ char KillFlg;
    /* 0x34 */ ccAnm* ScrBack;
    /* 0x38 */ ccAnm* Temp;
    /* 0x3C */ RECT scrsize;
    /* 0x4C */ RECT laysize;
    /* 0x5C */ signed short RepeatCount;
    /* 0x60 */ int shiftRemit;
    /* 0x64 */ int UpRemit;
    /* 0x68 */ unsigned char PhantomFlg;
    /* 0x69 */ char PhantomCharFlg[9];
    /* 0x74 */ ccAnm* PhantomAnm;
    /* 0x78 */ char* HideCharStr[9];
    /* 0x9C */ char* ViewCharStr[9];
    /* 0xC0 */ ccKanji* kanji;
    /* 0xC4 */ ccLayer* layer;
    /* 0xC8 */ ccLayer* ScrLayer;
    /* 0xCC */ ccMask* mask;
    /* 0xD0 */ ccMask* scrmask;
    /* 0xD4 */ WallData* TempWall;
    /* 0xD8 */ WallData* OldWall;
    /* 0xDC */ ccTscb* tscb;

    int MainAcces_control();
    Acces_control();
    ~Acces_control();
    void ResetData();
    void SetData();
    void ControlDataSet(ccLayer* TempLayer, ccAnm* Back, WallData* wall);
    void DelData();
    void AddWallList();
    void WallList();
    void TimeAlphaCurDraw(int x, int y, int Modeflg);
    void CheckPhantomWall(WallData* Data);
    int ChangeWall();
    static void ccThWallLoad(void* tscbtemp);
    void DrawBack();
    void PhantomDrawBack();
    void SetLength();
    void WriteList();
    void ListMove();

    // Key repeat for the list cursor. Inline: ListMove has no locals for it.
    // The name is ours.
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
// Inline: the game loads the frame before the layer, as inline arguments are
// bound right to left. The name is ours.
inline void SetViewFrame(ccLayer* l, float x, float y, float w, float h, float ay)
{
    l->view->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, ay);
}

// Inline: the game loads the number as a word before the save data. The
// name is ours.
inline void SetWallpaper(int no)
{
    saveData->dtWallpaper = no;
}

// Inline: the game loads the value before the thread. The name is ours.
inline void SetParam(ccTscb* t, int i, int v)
{
    t->param[i] = v;
}

// Inline: the game loads the event number before the save data. The name is
// ours.
inline char EventStatus(int id)
{
    return id[saveData->eventStatus];
}

typedef char check_size_Acces_control[sizeof(Acces_control) == 0xe0 ? 1 : -1];

#ifdef NON_MATCHING
// Matches except one branch: the game's case 2 jumps to case 1's break
// instead of straight to the end.
int Acces_control::MainAcces_control()
{
    switch (Accesmode) {
    case 0:
        if (wallList.size() == 0) {
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                Accesmode = 3;
            }
            return 0;
        }
        SetData();
        Accesmode = 1;
        break;
    case 1:
        WallList();
    case 2:
        break;
    case 3:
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
INCLUDE_ASM("asm/nonmatchings/source/acces/MainAcces_control__13Acces_controlFv.s")
#endif

Acces_control::Acces_control()
{
    int i;

    ResetData();
    listNO = 0;
    kanji = 0;
    mask = 0;
    scrmask = 0;
    ScrLayer = 0;
    ChangeFlg = 0;
    laysize.x = 180.0f;
    laysize.y = 130.0f;
    laysize.wid = 192.0f;
    laysize.hi = 178.0f;
    scrsize.x = 240.0f;
    scrsize.y = 12.0f;
    scrsize.hi = 156.0f;
    scrsize.wid = 5.0f;
    RepeatCount = 30;
    Numremit = 9;
    UpRemit = 2;
    shiftRemit = 6;
    PhantomFlg = 0;
    PhantomAnm = 0;
    for (i = 0; i < 9; i++) {
        PhantomCharFlg[i] = 0;
    }
    HideCharStr[0] = "ANM_xddw_tk0_a";
    HideCharStr[1] = "ANM_xddw_mm0_a";
    HideCharStr[2] = "ANM_xddw_ba0_a";
    HideCharStr[3] = "ANM_xddw_sb0_a";
    HideCharStr[4] = "ANM_xddw_cr0_a";
    HideCharStr[5] = "ANM_xddw_gk0_a";
    HideCharStr[6] = "ANM_xddw_bt0_a";
    HideCharStr[7] = "ANM_xddw_sr0_a";
    HideCharStr[8] = "ANM_xddw_an0_a";
    ViewCharStr[0] = "ANM_xddw_tk1_a";
    ViewCharStr[1] = "ANM_xddw_mm1_a";
    ViewCharStr[2] = "ANM_xddw_ba1_a";
    ViewCharStr[3] = "ANM_xddw_sb1_a";
    ViewCharStr[4] = "ANM_xddw_cr1_a";
    ViewCharStr[5] = "ANM_xddw_gk1_a";
    ViewCharStr[6] = "ANM_xddw_bt1_a";
    ViewCharStr[7] = "ANM_xddw_sr1_a";
    ViewCharStr[8] = "ANM_xddw_an1_a";
    wallProccess = 0;
}

#ifdef NON_MATCHING
// The game inlines all three levels of the vector's destructor; ours
// calls __vector_pod's.
Acces_control::~Acces_control()
{
    if (PhantomAnm) {
        delete[] PhantomAnm;
        PhantomAnm = 0;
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
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/__dt__13Acces_controlFv.s")
#endif

void Acces_control::ResetData()
{
    pushflg = 0;
    pushcnt = 0;
    listNO = 0;
    MinMax = 0;
    Accesmode = 0;
    KillFlg = 0;
}

#ifdef NON_MATCHING
// The game spills the new layer to the stack and colors this and the
// count the other way round.
void Acces_control::SetData()
{
    int m;

    kanji = new ccKanji[WallNumber + 2];
    mask = new ccMask(2, 0);
    scrmask = new ccMask(3, 0);
    for (m = 0; m < WallNumber + 2; m++) {
        kanji[m].layer = layer;
        kanji[m].SetColor(7);
    }
    ScrLayer = new ccLayer(0x81, 0);
    SetViewFrame(ScrLayer, laysize.x, laysize.y, laysize.wid, laysize.hi, 1.0f);
    mask->layer = layer;
    mask->SetTex("xddesk01", "TEX_xddcurs1", 1);
    mask->SetTexPos(13, 0, 1);
    mask->SetSize(14, 11);
    scrmask->layer = ScrLayer;
    scrmask->SetTex("xddesk01", "TEX_xddcurs1", 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/SetData__13Acces_controlFv.s")
#endif

#ifdef NON_MATCHING
// Scheduling: the game loads 1.0f and the aspect after the two divisions.
void Acces_control::ControlDataSet(ccLayer* TempLayer, ccAnm* Back, WallData* wall)
{
    layer = TempLayer;
    SetViewFrame(layer, laysize.x, laysize.y, laysize.wid, laysize.hi, 0.85714287f);
    OldWall = wall;
    ScrBack = Back;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/ControlDataSet__13Acces_controlFP7ccLayerP5ccAnmP8WallData.s")
#endif

void Acces_control::DelData()
{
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
// Not matched yet.
void Acces_control::AddWallList()
{
    int Flg;
    int checkListNo;
    int ListNo;

    checkListNo = 0;
    ListNo = 0;
    while (strncmp(WallTbl[checkListNo].title, "NULL", 5) != 0) {
        if (checkListNo != ORIGINAL_WALL_1 && checkListNo != ORIGINAL_WALL_2 && checkListNo != ORIGINAL_WALL_3) {
            Flg = saveData->dtWallpaperList[ListNo / 32] & (1 << (ListNo % 32));
            if (Flg) {
                wallList.push_back(&WallTbl[checkListNo]);
                WallNumber = wallList.size();
            }
            ListNo++;
        }
        checkListNo++;
    }
    wallList.push_back(&WallTbl[ORIGINAL_WALL_1]);
    WallNumber = wallList.size();
    wallList.push_back(&WallTbl[ORIGINAL_WALL_2]);
    WallNumber = wallList.size();
    wallList.push_back(&WallTbl[ORIGINAL_WALL_3]);
    WallNumber = wallList.size();
}
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/AddWallList__13Acces_controlFv.s")
#endif

#ifdef NON_MATCHING
// Matches except the last store: the game loads game before the 1.
void Acces_control::WallList()
{
    if (ChangeFlg == 0) {
        ListMove();
    }
    SetLength();
    WriteList();
    if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1 && dtMenu->openReqNum < 0) {
        ccSeOn(4);
        if (ChangeFlg == 0) {
            ChangeFlg = 1;
        }
        game->enableReset = 0;
    } else if (ChangeFlg == 0 && (ccSys->pad[0].push & saveData->assignPADcancel)) {
        Accesmode = 3;
        ChangeFlg = 0;
    }
    if (ChangeFlg == 1) {
        ChangeFlg = ChangeWall();
        if (ChangeFlg == 0) {
            pushflg = 0;
            pushcnt = 0;
            game->enableReset = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/WallList__13Acces_controlFv.s")
#endif

void Acces_control::TimeAlphaCurDraw(int x, int y, int Modeflg)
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
// Matches except two registers in the event lookup.
void Acces_control::CheckPhantomWall(WallData* Data)
{
    int i;
    int CharID[9] = { 42, 43, 44, 45, 46, 47, 48, 49, 50 };
    ccStream* Phantccsc;

    if (strncmp("ANM_xddwal49_a", Data->AnmName, strlen("ANM_xddwal49_a")) == 0) {
        PhantomFlg = 1;
        if (PhantomAnm == 0) {
            PhantomAnm = new ccAnm[9];
            for (i = 0; i < 9; i++) {
                PhantomCharFlg[i] = EventStatus(CharID[i]);
            }
            Phantccsc = ccStream::GetCCSAdrs(Data->name);
            for (i = 0; i < 9; i++) {
                if (PhantomCharFlg[i] == 6) {
                    PhantomAnm[i].SetAnm(Phantccsc, ViewCharStr[i], 0);
                } else {
                    PhantomAnm[i].SetAnm(Phantccsc, HideCharStr[i], 0);
                }
            }
        }
    } else {
        PhantomFlg = 0;
        if (PhantomAnm) {
            delete[] PhantomAnm;
            PhantomAnm = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/CheckPhantomWall__13Acces_controlFP8WallData.s")
#endif

#ifdef NON_MATCHING
// Matches except the wallpaper store: the game loads No as a word
// before saveData.
int Acces_control::ChangeWall()
{
    WallData* NewWall;
    ccStream* Backccsc;

    NewWall = wallList.at(listNO);
    switch (wallProccess) {
    case 0:
        if (NewWall->No != OldWall->No) {
            pushflg = 0;
            pushcnt = 0;
            tscb = ccStartThread(ccThWallLoad, 2, 0x800);
            tscb->param[0] = 0;
            SetParam(tscb, 1, (int)NewWall->Wall);
            wallProccess++;
            break;
        }
        return 0;
    case 1:
        if (tscb->param[0]) {
            ccDeleteThread(tscb);
            Backccsc = ccStream::GetCCSAdrs(NewWall->name);
            ScrBack->SetAnm(Backccsc, NewWall->AnmName, 0);
            ScrBack->AnimateForward();
            SetWallpaper(NewWall->No);
            CheckPhantomWall(NewWall);
            wallProccess++;
        }
        break;
    case 2:
        ccFileListDeleteOne(OldWall->Wall);
        OldWall = NewWall;
        wallProccess = 0;
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/ChangeWall__13Acces_controlFv.s")
#endif

void Acces_control::ccThWallLoad(void* tscbtemp)
{
    ccTscb* tsm;

    tsm = (ccTscb*)tscbtemp;
    tsm->name = "WALL LOAD";
    ccLoadFLAddOne((ccFileList*)tsm->param[1]);
    tsm->param[0] = 1;
    for (;;) {
        tsm->Breath(1);
    }
}

void Acces_control::DrawBack()
{
    if (mask) {
        mask->SendPacket();
    }
    if (scrmask) {
        scrmask->SendPacket();
    }
}

#ifdef NON_MATCHING
// Registers: the game keeps this in s0 and the index in s1.
void Acces_control::PhantomDrawBack()
{
    int PhantomNum;

    for (PhantomNum = 0; PhantomNum < 9; PhantomNum++) {
        PhantomAnm[PhantomNum].AnimateForward();
        PhantomAnm[PhantomNum].Draw();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/PhantomDrawBack__13Acces_controlFv.s")
#endif

#ifdef NON_MATCHING
// Not matched yet.
void Acces_control::SetLength()
{
    float h;
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;

    h = scrsize.hi;
    T = (float)(Numremit << 4) / (float)(WallNumber << 4);
    Len = h * T;
    if (Len > h) {
        Len = h;
    }
    scrmask->SetTexPos(0, 23, 1);
    scrmask->su = 7;
    scrmask->sv = 7;
    scrmask->sx = scrsize.wid;
    scrmask->sy = Len;
    x = laysize.wid - scrsize.wid;
    Temp = scrsize.hi - Len;
    moveY = Temp / (float)(WallNumber - Numremit);
    if (MinMax == WallNumber - Numremit) {
        y = scrsize.y + Temp;
    } else {
        y = scrsize.y + moveY * MinMax;
    }
    scrmask->SetPos(x, y);
    scrmask->MakePacket(0, 1);
    scrmask->SetTexPos(0, 23, 1);
    scrmask->su = 7;
    scrmask->sv = 7;
    scrmask->sx = laysize.wid - 21.0f;
    scrmask->sy = 2.0f;
    scrmask->SetPos(12.0f, 135.0f);
    scrmask->MakePacket(0, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/SetLength__13Acces_controlFv.s")
#endif

#ifdef NON_MATCHING
// Not matched yet; the debug info also has an unused-looking local, counter.
void Acces_control::WriteList()
{
    int counter;
    int n;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    int csr;
    WallData** theIterator;

    n = 0;
    csr = 0;
    strcpy(colortitle, "#G");
    strcpy(colorfrom, "#G");
    for (theIterator = wallList.begin() + MinMax; theIterator != wallList.end(); theIterator++) {
        TempWall = *theIterator;
        if (listNO == n + MinMax) {
            strcat(colortitle, TempWall->title);
            csr = n * 17;
            kanji[n].SetPos(32.0f, csr + 3);
            kanji[n].Disp(colortitle, -1, 1.0f, 1.0f);
            csr += 7;
            kanji[WallNumber].SetPos(18.0f, 165.0f);
            kanji[WallNumber].Disp(TempWall->comment, -1, 1.0f, 1.0f);
            kanji[WallNumber + 1].SetPos(18.0f, 186.0f);
            kanji[WallNumber + 1].Disp(ccKanjiStrSeparate(TempWall->comment, 1), -1, 1.0f, 1.0f);
        } else {
            kanji[n].SetPos(32.0f, n * 17 + 3);
            kanji[n].Disp(TempWall->title, -1, 1.0f, 1.0f);
        }
        n++;
        if (n == Numremit) {
            break;
        }
    }
    TimeAlphaCurDraw(20, csr + 3, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/source/acces/WriteList__13Acces_controlFv.s")
#endif

void Acces_control::ListMove()
{
    int SW;
    int Listremit;

    SW = 0;
    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        pushflg = 0;
        pushcnt = 0;
    }
    if (KeyRepeat(0x1000)) {
        ccSeOn(6);
        listNO--;
        SW = 2;
        if (listNO < 0) {
            listNO = WallNumber - 1;
            MinMax = listNO - Numremit + 1;
            if (MinMax < 0) {
                MinMax = 0;
            }
        }
    } else if (KeyRepeat(0x4000)) {
        ccSeOn(6);
        listNO++;
        SW = 1;
        if (listNO > WallNumber - 1) {
            listNO = 0;
            MinMax = 0;
        }
    }
    Listremit = WallNumber - (MinMax + Numremit);
    if (shiftRemit < listNO - MinMax && SW == 1 && Listremit > 0) {
        MinMax++;
    }
    if (SW == 2 && MinMax > 0 && listNO - UpRemit < MinMax) {
        MinMax--;
    }
}
