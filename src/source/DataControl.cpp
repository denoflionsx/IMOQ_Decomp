// D:\usr\RpgUS\prog\source\DataControl.cpp
// The title screen's memory card screens: the boot check of the card, and
// picking a slot and a saved game to load (or, for a new volume, a cleared
// game from the previous one).

#include "include_asm.h"
#include "stdio.h"
#include "string.h"
#include "source/DataControl.h"
#include "source/ccSaveData.h"
#include "source/mother.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"

// Messages are NUL-separated lines ending in an empty line.
static char* STR_YES = "YES\0";
static char* STR_NO = "NO\0";
static char* STR_LV = "Lv. ";
static char* STR_ALLTIME = "Time";
static char* STR_NODETA = "Unused";
static char* STR_MEMORYCARD = "MEMORY CARD\0";
static char* STR_SLOT1 = "slot 1";
static char* STR_SLOT2 = "slot 2";
static char* STR_DATA = "Data";
static char* STR_CLEAR = " Data Flag\0";
static char* STR_PARODY = " Parody Mode";
static char* STR_NOFLG_DETA = "No Data Flag\0";

#include "source/namemsg.h"

// Inline, taking the sprite first: the game loads the layer before the
// sprite (as in acces). The name is ours.
static inline void SetLayer(ccSprite* s, ccLayer* l)
{
    s->layer = l;
}

// Calling SetColor through a pointer parameter binds its this to a plain
// variable, as the game's register order needs (as in acces). The name is
// ours.
static inline void SetColorOf(ccSprite* s, int n)
{
    s->SetColor(n);
}

// Inline: the game converts both coordinates as it stores them (bbs.cpp has
// the same helper). The name is ours.
static inline void SetPosII(ccSprite* s, int x, int y)
{
    s->dx = x;
    s->dy = y;
}

// Inline: the game computes the kanji pointer between the line's call and
// the scale constants (inline arguments bind right to left). The name is ours.
static inline void DispStr(ccKanji* k, char* str)
{
    k->Disp(str, -1, 1.0f, 1.0f);
}

void Data_Control::Main()
{
    m_SW = 0;
    if (!(m_Mask & 2)) {
        if (!(m_Mask & 0x10)) {
            if (CurRepeat(0x1000)) {
                m_CurNo--;
                if (!(m_Mask & 8)) {
                    ccSeOn(6);
                }
            } else if (CurRepeat(0x4000)) {
                m_CurNo++;
                if (!(m_Mask & 8)) {
                    ccSeOn(6);
                }
            }
        }
    } else {
        if (CurRepeat(0x1000)) {
            m_dialog++;
            if (!(m_Mask & 8)) {
                ccSeOn(6);
            }
        } else if (CurRepeat(0x4000)) {
            m_dialog--;
            if (!(m_Mask & 8)) {
                ccSeOn(6);
            }
        }
    }
    if (!(m_Mask & 1)) {
        if (CurRepeat(saveData->assignPADok)) {
            m_SW = 1;
            if (!(m_Mask & 4)) {
                ccSeOn(4);
            }
        } else if (CurRepeat(saveData->assignPADcancel)) {
            m_SW = -1;
            if (!(m_Mask & 4)) {
                ccSeOn(7);
            }
        }
    }
    m_Mask = 0;
    if (m_CurNo > m_Max) {
        m_CurNo = m_Min;
    }
    if (m_CurNo < m_Min) {
        m_CurNo = m_Max;
    }
    if (m_dialog > 1) {
        m_dialog = 0;
    }
    if (m_dialog < 0) {
        m_dialog = 1;
    }
}

int Data_Control::Slot_Select()
{
    char colortitle[2][34] = { "" };
    char colortitleMEMORY[2][34] = { "" };
    int n;
    int StrPos;
    int pn;

    if (m_SelInitFlg) {
        saveSys->SlotSelectReq();
        m_SelInitFlg = 0;
    }
    pn = saveSys->result;
    if (m_CurNo == 0) {
        strcpy(colortitle[0], "#G");
        strcpy(colortitleMEMORY[0], "#G");
    }
    if (m_CurNo == 1) {
        strcpy(colortitle[1], "#G");
        strcpy(colortitleMEMORY[1], "#G");
    }
    strcat(colortitleMEMORY[0], STR_MEMORYCARD);
    strcat(colortitleMEMORY[1], STR_MEMORYCARD);
    strcat(colortitle[0], STR_SLOT1);
    strcat(colortitle[1], STR_SLOT2);
    for (n = 0; n < 2; n++) {
        StrPos = Slot_Y + n * (m_hi * 3);
        SetPosII(&m_MEMORYCARD[n], Slot_X - 7, StrPos - m_hi);
        m_MEMORYCARD[n].Disp(colortitleMEMORY[n], -1, 1.0f, 1.0f);
        SetPosII(&m_KanjiSlot[n], Slot_X, StrPos);
        m_KanjiSlot[n].Disp(colortitle[n], -1, 1.0f, 1.0f);
    }
    m_CurXY.X = Slot_X - 12;
    m_CurXY.Y = Slot_Y + m_CurNo * (m_hi * 3) + 3;
    TimeAlphaCurDraw(m_CurXY.X, m_CurXY.Y, 0);
    if (m_SW == 1) {
        m_SlotProc = 1;
        m_SlotNO = m_CurNo;
        m_CurNo = 0;
        m_Max = 11;
        m_Min = 0;
        if (m_PrevFlg) {
            saveSys->LoadInfoPrevReq(m_SlotNO);
        } else {
            saveSys->LoadInfoReq(m_SlotNO);
        }
    }
    InfoMessage(pn, 0);
    return 0;
}

int Data_Control::SlotStateData()
{
    int pn;

    pn = saveSys->result;
    if (pn == 0) {
        m_SlotProc = 0;
        m_dialog = 0;
        m_CurNo = saveSys->GetPort();
        m_Max = 1;
        m_Min = 0;
        saveSys->SlotSelectReq();
    }
    if (pn == 2) {
        m_dialog = 0;
        m_CurNo = 0;
        m_SlotProc = 1;
        if (m_PrevFlg) {
            saveSys->LoadInfoPrevReq(m_SlotNO);
        } else {
            saveSys->LoadInfoReq(m_SlotNO);
        }
    }
    if (pn == 1) {
        m_SlotProc = 2;
        m_dialog = 0;
        saveSys->LoadSelectReq();
    }
    if (pn & 0x3000) {
        m_Mask |= 2;
        if (m_tempPN && (pn & 0xFFF) == 0x17) {
            ccSeOn(0x4A);
            m_tempPN = 0;
        }
        if (ccSys->pad[0].push & (saveData->assignPADok | saveData->assignPADcancel)) {
            saveSys->NextProccess(0);
            m_tempPN = 1;
        }
    }
    if (pn & 0x8000) {
        m_Mask |= 2;
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            m_dialog = 0;
            saveSys->NextProccess(m_dialog);
        } else if (ccSys->pad[0].push & saveData->assignPADok) {
            saveSys->NextProccess(m_dialog);
        }
        YesNoDialogue(m_dialog, 0);
    }
    InfoMessage(pn, 0);
    return pn;
}

// Inline: the game loads saveSys before it scales the index (arguments bind
// right to left, then the body reads the pointer first). The names are ours.
static inline ccSaveDataInfo* InfoOf(ccSaveSys* s, int n)
{
    return &s->info[n];
}

static inline ccSaveDataInfo* InfoPrevOf(ccSaveSys* s, int n)
{
    return &s->infoPrev[n];
}

int Data_Control::Data_Select()
{
    int pn;

    pn = saveSys->result;
    if (pn == 0) {
        m_SlotProc = 0;
        m_dialog = 0;
        m_CurNo = saveSys->GetPort();
        m_Max = 1;
        m_Min = 0;
        saveSys->SlotSelectReq();
    }
    if (pn == 2) {
        m_SlotProc = 1;
        m_dialog = 0;
        if (m_PrevFlg) {
            saveSys->LoadInfoPrevReq(m_SlotNO);
        } else {
            saveSys->LoadInfoReq(m_SlotNO);
        }
    }
    if (pn == 1) {
        m_SlotProc = 1;
        m_dialog = 0;
        if (m_PrevFlg) {
            saveSys->LoadInfoPrevReq(m_SlotNO);
        } else {
            saveSys->LoadInfoReq(m_SlotNO);
        }
    }
    if (pn & 0x3000) {
        m_Mask |= 2;
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if ((pn & 0xFFF) == 5 || (pn & 0xFFF) == 6) {
                m_SlotProc = 1;
            }
            saveSys->NextProccess(0);
        }
    }
    if (pn & 0x8000) {
        m_Mask |= 2;
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            m_dialog = 0;
            saveSys->NextProccess(m_dialog);
        } else if (ccSys->pad[0].push & saveData->assignPADok) {
            saveSys->NextProccess(m_dialog);
        }
        YesNoDialogue(m_dialog, 0);
    }
    InfoMessage(pn, 0);
    if (pn == 1 || pn == 0x10) {
        m_DataNO = m_CurNo;
        if (m_PrevFlg) {
            m_infoState = InfoPrevOf(saveSys, m_DataNO);
        } else {
            m_infoState = InfoOf(saveSys, m_DataNO);
        }
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            m_dialog = 0;
            m_CurNo = saveSys->GetPort();
            m_SlotProc = 0;
            saveSys->SlotSelectReq();
            m_Max = 1;
            m_Min = 0;
        } else if (ccSys->pad[0].push & saveData->assignPADok) {
            m_Mask |= 0x10;
            if (!m_PrevFlg) {
                if (m_infoState->status) {
                    m_DataNO = m_CurNo;
                    m_SlotProc = 3;
                    m_dialog = 0;
                    saveSys->LoadDataReq(m_DataNO);
                }
            } else if (m_infoState->clearFlag >= volumeNum - 1) {
                m_DataNO = m_CurNo;
                m_SlotProc = 3;
                m_dialog = 0;
                saveSys->LoadDataPrevReq(m_DataNO);
            }
        }
        if (pn != 1 && m_SlotProc) {
            SetLoadPar(m_infoState, m_DataNO);
        }
    }
    return 0;
}

void Data_Control::LoadData()
{
    unsigned char LV[10] = "";
    int pn;

    m_Mask |= 0x10;
    pn = saveSys->result;
    if (pn == 0) {
        m_SlotProc = 0;
        m_dialog = 0;
        m_CurNo = saveSys->GetPort();
        m_Max = 1;
        m_Min = 0;
        saveSys->SlotSelectReq();
    }
    if (pn == 1) {
        m_SlotProc = 2;
        if (m_dialog) {
            m_CurNo = 0;
            m_dialog = 0;
        }
    }
    if (pn & 0x3000) {
        if (m_tempPN && (pn & 0xFFF) == 0x17) {
            ccSeOn(0x4A);
            m_tempPN = 0;
        }
        if (ccSys->pad[0].push & (saveData->assignPADok | saveData->assignPADcancel)) {
            if ((pn & 0xFFF) == 0x17) {
                m_LoadFlg = 1;
            }
            m_tempPN = 1;
            saveSys->NextProccess(0);
        }
        m_Mask |= 2;
    }
    if (pn & 0x8000) {
        m_Mask |= 2;
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            m_dialog = 0;
            saveSys->NextProccess(m_dialog);
        } else if (ccSys->pad[0].push & saveData->assignPADok) {
            saveSys->NextProccess(m_dialog);
        }
        YesNoDialogue(m_dialog, 0);
        SetLoadPar(m_infoState, m_DataNO);
    }
    InfoMessage(pn, 0);
    if (pn == 4) {
        SetLoadPar(m_infoState, m_DataNO);
    }
}

// The pulsing button mark after a message.
void Data_Control::DispButton(int dx, int dy)
{
    float spd;
    int bn;
    float sp0;
    float sp1;
    float x;
    float y;

    if (ccSys->GetFrameRate() == 2) {
        spd = ccSys->count % 24;
        sp0 = 12.0f;
        sp1 = 24.0f;
    } else {
        spd = ccSys->count % 48;
        sp0 = 24.0f;
        sp1 = 48.0f;
    }
    if (spd >= sp0) {
        spd = sp1 - spd;
    }
    bn = 16.0f + 112.0f * spd / sp0;
    spd = 128.0f - bn;
    spd /= 600.0f;
    spd += 0.9f;
    spd = spd * 0.9;
    x = dx;
    y = dy;
    m_Cur->SetTexPos(28, 0, 1);
    m_Cur->SetSize(16, 16);
    m_Cur->SetPos(x, y);
    m_Cur->SetCenter(-8.0f, -8.0f);
    m_Cur->Scale(spd);
    m_Cur->MakePacket(0, 1);
    m_Cur->SetCenter(0.0f, 0.0f);
    m_Cur->SendPacket();
}

void Data_Control::TimeAlphaCurDraw(int x, int y, int Modeflg)
{
    int TmpAlpha;
    int tp0;
    int tp1;
    int Sw;
    int pn;

    Sw = ccSys->GetFrameRate();
    if (Sw == 2) {
        TmpAlpha = ccSys->count & 0x7F;
        tp0 = 0x40;
        tp1 = 0x80;
    } else {
        TmpAlpha = (ccSys->count * 4) % 0xA0;
        tp0 = 0x50;
        tp1 = 0xA0;
    }
    if (TmpAlpha >= tp0) {
        TmpAlpha = tp1 - TmpAlpha;
    }
    if (Modeflg) {
        m_Cur->SetAlpha((int)(48.0f + TmpAlpha));
        m_Cur->SetTexPos(0, 0, 1);
        m_Cur->SetSize(13, 10);
    } else {
        pn = saveSys->result;
        if (pn & 0x8000) {
            TmpAlpha = 0x50;
        }
        if (pn & 0x3000) {
            TmpAlpha = 0x50;
        }
        m_Cur->SetAlpha((int)(48.0f + TmpAlpha));
        m_Cur->SetTexPos(13, 0, 1);
        m_Cur->SetSize(14, 11);
    }
    m_Cur->SetPos(x, y);
    m_Cur->MakePacket(0, 1);
    m_Cur->SendPacket();
    m_Cur->SetAlpha(0x80);
}

void Data_Control::InfoMessage(int pn, bool FLG)
{
    int n;
    int Max;
    char* str;

    Max = 4;
    str = saveSys->GetMessage(pn);
    switch (pn & 0xFFF) {
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x20:
    case 0x21:
    case 0x24:
    case 0x25:
    case 0x10000:
        m_Mask |= 8;
        m_Mask |= 4;
    }
    if (pn & 0x3000) {
        m_Mask |= 8;
    }
    if (FLG) {
        Max = 5;
    }
    if (str) {
        for (n = 0; n < Max; n++) {
            SetPosII(&m_KanjiInfo[n], Info_X, Info_Y + n * m_hi);
            if (strcmp(ccKanjiStrSeparate(str, n), "") == 0) {
                break;
            }
            DispStr(&m_KanjiInfo[n], ccKanjiStrSeparate(str, n));
        }
    }
    if (pn & 0x3000) {
        DispButton((int)(Info_X + m_hi * 7.5), Info_Y + n * m_hi + m_hi);
    }
}

void Data_Control::YesNoDialogue(int dialog, bool FLG)
{
    char ColStr[10] = "";
    int Y;
    int Y2;

    strcpy(ColStr, "#G");
    Y = 3;
    Y2 = 4;
    if (FLG) {
        Y = 5;
        Y2 = 6;
    }
    if (!dialog) {
        strcat(ColStr, STR_NO);
        SetPosII(&m_KanjiDia[1], Info_X, Info_Y + Y * m_hi);
        m_KanjiDia[1].Disp(STR_YES, -1, 1.0f, 1.0f);
        SetPosII(&m_KanjiDia[0], Info_X, Info_Y + Y2 * m_hi);
        m_KanjiDia[0].Disp(ColStr, -1, 1.0f, 1.0f);
        m_CurXY.X = Info_X - 12;
        m_CurXY.Y = Info_Y + Y2 * m_hi + 3;
    } else {
        strcat(ColStr, STR_YES);
        SetPosII(&m_KanjiDia[1], Info_X, Info_Y + Y * m_hi);
        m_KanjiDia[1].Disp(ColStr, -1, 1.0f, 1.0f);
        SetPosII(&m_KanjiDia[0], Info_X, Info_Y + Y2 * m_hi);
        m_KanjiDia[0].Disp(STR_NO, -1, 1.0f, 1.0f);
        m_CurXY.X = Info_X - 12;
        m_CurXY.Y = Info_Y + Y * m_hi + 3;
    }
    TimeAlphaCurDraw(m_CurXY.X, m_CurXY.Y, 1);
}

void Data_Control::WriteDataList()
{
    // Code-free: shifts the compiler's stale "contains a call" byte so the
    // scale constants load in the game's order (see the compiler decomp's
    // QUIRKS.md). Any line of this function works.
    typedef int KnobT;
    int pn;
    int n;

    pn = saveSys->result;
    if ((pn & 0xFFF) != 5 && (pn & 0xFFF) != 6) {
        char StrNo[10] = "";
        char StrDataList[12][20] = { "" };

        for (n = 0; n < 12; n++) {
            dec2sjis(n + 1, StrNo, 2, 2);
            if (n == m_CurNo) {
                sprintf(StrDataList[n], "%s%s%s", "#G", STR_DATA, StrNo);
            } else {
                sprintf(StrDataList[n], "%s%s", STR_DATA, StrNo);
            }
            SetPosII(&m_KanjiData[n], Data_X, Data_Y + m_hi * n);
            m_KanjiData[n].Disp(StrDataList[n], -1, 1.0f, 1.0f);
        }
        m_CurXY.X = Data_X - 14;
        m_CurXY.Y = Data_Y + m_hi * m_CurNo + 3;
        TimeAlphaCurDraw(m_CurXY.X, m_CurXY.Y, 0);
    }
}

void Data_Control::SetLoadPar(ccSaveDataInfo* infoState, int no)
{
    // Code-free, as in WriteDataList: without it the knob there moves this
    // function's scale constants instead.
    typedef int KnobT;
    char LV[10] = "";
    char H[10] = "";
    char M[10] = "";
    char S[10] = "";
    char VOLNUM[10] = "";
    char NO[10] = "";
    char Str_LV[20] = "";
    char Str_TIME[40] = "";
    char Str_Par[50] = "";
    int DispFlg;
    int playtime;
    int hour;
    int minute;
    int second;
    int n;

    DispFlg = 1;
    playtime = infoState->playtime;
    hour = playtime / 216000;
    playtime -= hour * 216000;
    minute = playtime / 3600;
    playtime -= minute * 3600;
    second = playtime / 60;
    if (!m_PrevFlg) {
        if (infoState->clearFlag >= volumeNum) {
            dec2sjis(infoState->clearFlag, VOLNUM, 1, 0);
            dec2sjis(no + 1, NO, 2, 2);
            sprintf(Str_Par, "%s%s  %s%s%s", STR_DATA, NO, "Vol.", VOLNUM, STR_CLEAR);
            for (n = 0; n < 4; n++) {
                SetColorOf(&m_KanjiPar[n], 6);
            }
        } else if (infoState->parodyFlag) {
            dec2sjis(no + 1, NO, 2, 2);
            sprintf(Str_Par, "%s%s\x81\x40\x81\x40%s", STR_DATA, NO, STR_PARODY);
            for (n = 0; n < 4; n++) {
                SetColorOf(&m_KanjiPar[n], 18);
            }
        } else {
            dec2sjis(no + 1, NO, 2, 2);
            sprintf(Str_Par, "%s%s", STR_DATA, NO);
            for (n = 0; n < 4; n++) {
                SetColorOf(&m_KanjiPar[n], 7);
            }
        }
    } else if (infoState->clearFlag >= volumeNum - 1) {
        dec2sjis(infoState->clearFlag, VOLNUM, 1, 0);
        dec2sjis(no + 1, NO, 2, 2);
        sprintf(Str_Par, "%s%s  %s%s%s", STR_DATA, NO, "Vol.", VOLNUM, STR_CLEAR);
        for (n = 0; n < 4; n++) {
            SetColorOf(&m_KanjiPar[n], 6);
        }
    } else {
        DispFlg = 0;
    }
    if (infoState->status && DispFlg) {
        dec2sjis(infoState->level, LV, 2, 2);
        dec2sjis(hour, H, 3, 1);
        dec2sjis(minute, M, 2, 2);
        dec2sjis(second, S, 2, 2);
        strcpy(Str_LV, STR_LV);
        strcat(Str_LV, LV);
        sprintf(Str_TIME, "%s %s:%s:%s", STR_ALLTIME, H, M, S);
        SetPosII(&m_KanjiPar[3], Par_X, Par_Y);
        m_KanjiPar[3].Disp(Str_Par, -1, 1.0f, 1.0f);
        SetPosII(&m_KanjiPar[0], Par_X, Par_Y + m_hi);
        m_KanjiPar[0].Disp(Str_LV, -1, 1.0f, 1.0f);
        SetPosII(&m_KanjiPar[1], Par_X, Par_Y + m_hi * 2);
        m_KanjiPar[1].Disp(infoState->name, -1, 1.0f, 1.0f);
        SetPosII(&m_KanjiPar[2], Par_X, Par_Y + m_hi * 3);
        m_KanjiPar[2].Disp(Str_TIME, -1, 1.0f, 1.0f);
    } else {
        for (n = 0; n < 4; n++) {
            SetColorOf(&m_KanjiPar[n], 7);
        }
        SetPosII(&m_KanjiPar[0], Par_X, Par_Y + m_hi);
        if (m_PrevFlg) {
            if (infoState->status) {
                m_KanjiPar[0].Disp(STR_NOFLG_DETA, -1, 1.0f, 1.0f);
            } else {
                m_KanjiPar[0].Disp(STR_NODETA, -1, 1.0f, 1.0f);
            }
        } else {
            m_KanjiPar[0].Disp(STR_NODETA, -1, 1.0f, 1.0f);
        }
    }
}

// Inline, taking the layer last: arguments bind right to left, so the game
// loads the layer before the constants (as in stfroll). The name is ours.
static inline void SetFrameOf(float x, float y, float w, float h, float cx, float cy, float ax, float ay, ccLayer* l)
{
    l->view->SetFrame(x, y, w, h, cx, cy, ax, ay);
}

// Nonmatching: the game keeps the constant 1 in v0 and the saveSys loads in
// v1; here they're swapped. Every change found that swaps them back
// (FileNumOf-style inlines, a local holding 1) also reorders SetFrame's float
// constants, and no knob or SetFrameOf combination restored that order.
#ifdef NON_MATCHING
void Data_Control::Init()
{
    int n;

    m_CurXY.X = 0;
    m_CurXY.Y = 0;
    m_PrevFlg = 0;
    m_StratProc = 1;
    m_LoadFlg = 0;
    m_CurNo = saveSys->GetPort();
    m_DataNO = saveSys->fileNum;
    m_Max = 1;
    m_Min = 0;
    m_dialog = 0;
    m_Pushflg = 0;
    m_Pushcnt = 0;
    m_RepeatCount = 30;
    if (m_pri > 0) {
        m_KanjiLayer = new ccLayer(m_pri, 0);
    } else if (m_pri < 0) {
        m_KanjiLayer = new ccLayer(0x81, sysLayer.view);
    } else {
        m_KanjiLayer = new ccLayer(0x81, 0);
    }
    m_KanjiLayer->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
    m_SlotProc = 0;
    m_Cur = new ccMask(10, 0);
    SetLayer(m_Cur, m_KanjiLayer);
    switch (volumeNum) {
    case 1:
        m_Cur->SetTex("title1", "TEX_xgtcur00", 1);
        break;
    case 2:
        m_Cur->SetTex("title2", "TEX_xgtcur00", 1);
        break;
    case 3:
        m_Cur->SetTex("title3", "TEX_xgtcur00", 1);
        break;
    case 4:
        m_Cur->SetTex("title4", "TEX_xgtcur00", 1);
        break;
    }
    m_hi = 17;
    Slot_X = 75;
    Slot_Y = m_hi * 7;
    Data_X = 75;
    Data_Y = m_hi * 6;
    Info_X = 165;
    Info_Y = m_hi * 13.5;
    Par_X = 165;
    Par_Y = m_hi * 6;
    m_KanjiInfo = new ccKanji[4];
    m_KanjiSlot = new ccKanji[2];
    m_KanjiData = new ccKanji[12];
    m_KanjiDia = new ccKanji[2];
    m_KanjiPar = new ccKanji[4];
    m_MEMORYCARD = new ccKanji[2];
    for (n = 0; n < 2; n++) {
        SetLayer(&m_MEMORYCARD[n], m_KanjiLayer);
        SetColorOf(&m_MEMORYCARD[n], 7);
        SetLayer(&m_KanjiSlot[n], m_KanjiLayer);
        SetColorOf(&m_KanjiSlot[n], 7);
    }
    for (n = 0; n < 4; n++) {
        SetLayer(&m_KanjiPar[n], m_KanjiLayer);
        SetColorOf(&m_KanjiPar[n], 7);
    }
    for (n = 0; n < 2; n++) {
        SetLayer(&m_KanjiDia[n], m_KanjiLayer);
        SetColorOf(&m_KanjiDia[n], 7);
    }
    for (n = 0; n < 4; n++) {
        SetLayer(&m_KanjiInfo[n], m_KanjiLayer);
        SetColorOf(&m_KanjiInfo[n], 7);
    }
    for (n = 0; n < 12; n++) {
        SetLayer(&m_KanjiData[n], m_KanjiLayer);
        SetColorOf(&m_KanjiData[n], 7);
    }
    m_SelInitFlg = 1;
    saveSys->SlotSelectReq();
}
#else
INCLUDE_ASM("asm/nonmatchings/source/DataControl/Init__12Data_ControlFv.s")
#endif

void Data_Control::Delete()
{
    delete m_Cur;
    delete m_KanjiLayer;
    delete[] m_KanjiInfo;
    delete[] m_KanjiPar;
    delete[] m_KanjiDia;
    delete[] m_KanjiSlot;
    delete[] m_KanjiData;
    if (m_MEMORYCARD) {
        delete[] m_MEMORYCARD;
    }
}

// Inline: built from its parameters, the AND keeps the button mask on the
// left as in the game. The name is ours.
inline unsigned int KeyIn(unsigned int m, unsigned int key)
{
    return m & key;
}

unsigned char Data_Control::CurRepeat(unsigned int key)
{
    if (ccSys->pad[0].push & key) {
        m_Pushflg = 1;
        return 1;
    } else if (ccSys->pad[0].unpush & key) {
        m_RepeatCount = 30;
        m_Pushflg = 0;
        return 0;
    } else if (ccSys->pad[0].repeat & key) {
        if (KeyIn(saveData->assignPADcancel | saveData->assignPADok, key)) {
            return 0;
        }
        m_Pushcnt++;
        if (m_Pushcnt == m_RepeatCount) {
            m_RepeatCount = 9;
            m_Pushcnt = 2;
            return 1;
        }
    }
    return 0;
}

int DataLoad_Control::Main_Control()
{
    Main();
    switch (m_SlotProc) {
    case 0:
        Slot_Select();
        if (m_SW == -1) {
            return -1;
        }
        break;
    case 1:
        SlotStateData();
        break;
    case 2:
        WriteDataList();
        Data_Select();
        break;
    case 3:
        WriteDataList();
        LoadData();
        if (m_LoadFlg) {
            return 1;
        }
        break;
    }
    return 0;
}

DataLoad_Control::DataLoad_Control()
{
    m_DataAct = 0;
    Init();
}

DataLoad_Control::~DataLoad_Control()
{
    Delete();
}

int NextDataLoad_Control::Main_Control()
{
    Main();
    switch (m_SlotProc) {
    case 0:
        Slot_Select();
        if (m_SW == -1) {
            return -1;
        }
        break;
    case 1:
        SlotStateData();
        break;
    case 2:
        WriteDataList();
        Data_Select();
        break;
    case 3:
        WriteDataList();
        LoadData();
        if (m_LoadFlg) {
            return 1;
        }
        break;
    }
    return 0;
}

NextDataLoad_Control::NextDataLoad_Control()
{
    m_DataAct = 0;
    Init();
    m_PrevFlg = 1;
}

NextDataLoad_Control::~NextDataLoad_Control()
{
    Delete();
}

int BootMem_Control::Main_Control()
{
    switch (m_DataAct) {
    case 0:
        saveSys->BootCheckReq();
        m_DataAct++;
        break;
    case 1:
        m_Mask |= 2;
        m_Mask |= 8;
        m_Mask |= 1;
        BootCheck();
        m_DataAct++;
        break;
    case 2:
        m_Mask |= 2;
        m_Mask |= 8;
        m_Mask |= 1;
        BootCheck();
        Main();
        break;
    case 3:
        if (m_DrawFlg == -1) {
            return 1;
        } else {
            return 2;
        }
    }
    return m_DrawFlg;
}

void BootMem_Control::BootCheck()
{
    int pn;

    pn = saveSys->result;
    if (pn == 1) {
        m_DataAct++;
    }
    if (pn & 0x8000) {
        m_DrawFlg = 0;
        m_Mask &= ~8;
        m_Mask &= ~1;
        if (!(m_Mask & 1)) {
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                m_dialog = 0;
                saveSys->NextProccess(m_dialog);
            } else if (ccSys->pad[0].push & saveData->assignPADok) {
                saveSys->NextProccess(m_dialog);
            }
        }
        YesNoDialogue(m_dialog, 1);
    }
    InfoMessage(pn, 1);
}

void BootMem_Control::Init()
{
    int n;
    // Code-free: they shift the compiler's stale "contains a call" bytes so
    // SetFrame's constants load in the game's order (QUIRKS.md).
    {} enum KnobE { KNOB };

    m_CurXY.X = 0;
    m_CurXY.Y = 0;
    m_PrevFlg = 0;
    m_StratProc = 1;
    m_CurNo = 0;
    m_Max = 1;
    m_Min = 0;
    m_dialog = 0;
    m_Pushflg = 0;
    m_Pushcnt = 0;
    m_RepeatCount = 30;
    m_SlotProc = 0;
    m_KanjiLayer = new ccLayer(0x82, 0);
    SetFrameOf(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f, m_KanjiLayer);
    m_Cur = new ccMask(10, 0);
    SetLayer(m_Cur, m_KanjiLayer);
    switch (volumeNum) {
    case 1:
        m_Cur->SetTex("title1", "TEX_xgtcur00", 1);
        break;
    case 2:
        m_Cur->SetTex("title2", "TEX_xgtcur00", 1);
        break;
    case 3:
        m_Cur->SetTex("title3", "TEX_xgtcur00", 1);
        break;
    case 4:
        m_Cur->SetTex("title4", "TEX_xgtcur00", 1);
        break;
    }
    m_hi = 17;
    Info_X = 85;
    Info_Y = m_hi * 7.5;
    m_KanjiInfo = new ccKanji[5];
    m_KanjiDia = new ccKanji[2];
    for (n = 0; n < 5; n++) {
        SetLayer(&m_KanjiInfo[n], m_KanjiLayer);
        SetColorOf(&m_KanjiInfo[n], 7);
    }
    for (n = 0; n < 2; n++) {
        SetLayer(&m_KanjiDia[n], m_KanjiLayer);
        SetColorOf(&m_KanjiDia[n], 7);
    }
    m_DataAct = 0;
    m_DrawFlg = -1;
}

void BootMem_Control::Delete()
{
    delete m_Cur;
    delete m_KanjiLayer;
    delete[] m_KanjiInfo;
    delete[] m_KanjiDia;
    m_KanjiLayer = 0;
    m_KanjiInfo = 0;
    m_KanjiDia = 0;
}

BootMem_Control::BootMem_Control()
{
    Init();
}

BootMem_Control::~BootMem_Control()
{
    Delete();
}
