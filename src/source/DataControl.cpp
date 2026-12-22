#line 2 "D:\\usr\\RpgUS\\prog\\source\\DataControl.cpp"
#include "source/DataControl.h"
#include "stdio.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "source/mother.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"
#include "source/timing.h"

#include "source/namemsg.h"

static inline void SetPosII(ccSprite* s, int x, int y)
{
    s->dx = x;
    s->dy = y;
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
            }

            else if (CurRepeat(0x4000)) {
                m_CurNo++;
                if (!(m_Mask & 8)) {
                    ccSeOn(6);
                }
            }
        }
    }
    else {
        if (CurRepeat(0x1000)) {
            m_dialog++;
            if (!(m_Mask & 8)) {
                ccSeOn(6);
            }
        }

        else if (CurRepeat(0x4000)) {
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
        }

        else if (CurRepeat(saveData->assignPADcancel)) {
            m_SW = -1;
#if defined(VERSION_US) || defined(VERSION_JP)
            if (!(m_Mask & 4)) {
                ccSeOn(7);
            }
#endif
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

#ifdef VERSION_KR
    char colortitleMEMORY[2][34] = { "" };
    char colortitleMEMORY2[2][34] = { "" };
#elif defined(VERSION_PAL)
    char colortitleMEMORY[2][34] = { "" };
#if LANGUAGE != LANGUAGE_ENGLISH
    // "slot for", "MEMORY CARD" and the number are on three lines
    char colortitleNo[2][34] = { "" };
#endif
#elif defined(VERSION_US)
    char colortitleMEMORY[2][34] = { "" };
#endif
    int n;
    int StrPos;
    int pn;

    if (m_SelInitFlg) {
        saveSys->SlotSelectReq();
        m_SelInitFlg = 0;
    }

    pn = saveSys->GetResult();

    if (m_CurNo == 0) {
        strcpy(colortitle[0], "#G");
#ifdef VERSION_KR
        strcpy(colortitleMEMORY[0], "#G");
        strcpy(colortitleMEMORY2[0], "#G");
#elif defined(VERSION_PAL)
        strcpy(colortitleMEMORY[0], "#G");
#if LANGUAGE != LANGUAGE_ENGLISH
        strcpy(colortitleNo[0], "#G");
#endif
#elif defined(VERSION_US)
        strcpy(colortitleMEMORY[0], "#G");
#endif
    }
    if (m_CurNo == 1) {
        strcpy(colortitle[1], "#G");
#ifdef VERSION_KR
        strcpy(colortitleMEMORY[1], "#G");
        strcpy(colortitleMEMORY2[1], "#G");
#elif defined(VERSION_PAL)
        strcpy(colortitleMEMORY[1], "#G");
#if LANGUAGE != LANGUAGE_ENGLISH
        strcpy(colortitleNo[1], "#G");
#endif
#elif defined(VERSION_US)
        strcpy(colortitleMEMORY[1], "#G");
#endif
    }

#ifdef VERSION_KR
    strcat(colortitleMEMORY[0], ccKanjiStrSeparate(STR_MEMORYCARD, 0));
    strcat(colortitleMEMORY[1], ccKanjiStrSeparate(STR_MEMORYCARD, 0));
    strcat(colortitleMEMORY2[0], ccKanjiStrSeparate(STR_MEMORYCARD, 1));
    strcat(colortitleMEMORY2[1], ccKanjiStrSeparate(STR_MEMORYCARD, 1));
#elif defined(VERSION_US) || defined(VERSION_PAL)
    strcat(colortitleMEMORY[0], STR_MEMORYCARD);
    strcat(colortitleMEMORY[1], STR_MEMORYCARD);
#endif

    strcat(colortitle[0], STR_SLOT1);
    strcat(colortitle[1], STR_SLOT2);

#ifdef VERSION_JP
    for (n = 0; n < 2; n++) {
        StrPos = Slot_Y + n * m_hi;

        m_KanjiSlot[n].SetDrawPos(Slot_X, StrPos);
        m_KanjiSlot[n].Disp(colortitle[n], -1, 1.0f, 1.0f);
    }

    m_CurXY.X = Slot_X - 12;
    m_CurXY.Y = Slot_Y + m_CurNo * m_hi + 3;
#elif defined(VERSION_KR)
    for (n = 0; n < 2; n++) {
        StrPos = Slot_Y + n * m_hi * 4;

        m_MEMORYCARD[n].SetDrawPos(Slot_X + 2, StrPos - m_hi * 2);
        m_MEMORYCARD[n].Disp(colortitleMEMORY[n], -1, 1.0f, 1.0f);

        m_MEMORYCARD2[n].SetDrawPos(Slot_X - 8, StrPos - m_hi);
        m_MEMORYCARD2[n].Disp(colortitleMEMORY2[n], -1, 1.0f, 1.0f);

        m_KanjiSlot[n].SetDrawPos(Slot_X + 10, StrPos);
        m_KanjiSlot[n].Disp(colortitle[n], -1, 1.0f, 1.0f);
    }

    m_CurXY.X = Slot_X - 12;
    m_CurXY.Y = Slot_Y + m_CurNo * m_hi * 4 + 3;
#elif defined(VERSION_PAL)
#if LANGUAGE != LANGUAGE_ENGLISH
    strcat(colortitleNo[0], STR_SLOT1_NO);
    strcat(colortitleNo[1], STR_SLOT2_NO);

    for (n = 0; n < 2; n++) {
        StrPos = Slot_Y + n * (m_hi * 4);

#if LANGUAGE == LANGUAGE_GERMAN
        m_MEMORYCARD[n].SetDrawPos(Slot_X - 7, StrPos - m_hi);
        m_MEMORYCARD[n].Disp(colortitleMEMORY[n], -1, 1.0f, 1.0f);

        m_KanjiSlot[n].SetDrawPos(Slot_X, StrPos);
        m_KanjiSlot[n].Disp(colortitle[n], -1, 1.0f, 1.0f);
#else
        m_KanjiSlot[n].SetDrawPos(Slot_X, StrPos - m_hi);
        m_KanjiSlot[n].Disp(colortitle[n], -1, 1.0f, 1.0f);

        m_MEMORYCARD[n].SetDrawPos(Slot_X - 7, StrPos);
        m_MEMORYCARD[n].Disp(colortitleMEMORY[n], -1, 1.0f, 1.0f);
#endif

        m_KanjiSlotNo[n].SetDrawPos(Slot_X - 7, StrPos + m_hi);
        m_KanjiSlotNo[n].Disp(colortitleNo[n], -1, 1.0f, 1.0f);
    }

    m_CurXY.X = Slot_X - 12;
#if LANGUAGE == LANGUAGE_GERMAN
    m_CurXY.Y = Slot_Y + m_CurNo * (m_hi * 4) + 4;
#else
    m_CurXY.Y = Slot_Y + m_CurNo * (m_hi * 4) - (m_hi - 4);
#endif
#else
    for (n = 0; n < 2; n++) {
        StrPos = Slot_Y + n * (m_hi * 3);

        m_MEMORYCARD[n].SetDrawPos(Slot_X - 7, StrPos - m_hi);
        m_MEMORYCARD[n].Disp(colortitleMEMORY[n], -1, 1.0f, 1.0f);

        m_KanjiSlot[n].SetDrawPos(Slot_X, StrPos);
        m_KanjiSlot[n].Disp(colortitle[n], -1, 1.0f, 1.0f);
    }

    m_CurXY.X = Slot_X - 12;
    m_CurXY.Y = Slot_Y + m_CurNo * (m_hi * 3) + 3;
#endif
#else
    for (n = 0; n < 2; n++) {
        StrPos = Slot_Y + n * (m_hi * 3);

        m_MEMORYCARD[n].SetDrawPos(Slot_X - 7, StrPos - m_hi);
        m_MEMORYCARD[n].Disp(colortitleMEMORY[n], -1, 1.0f, 1.0f);

        m_KanjiSlot[n].SetDrawPos(Slot_X, StrPos);
        m_KanjiSlot[n].Disp(colortitle[n], -1, 1.0f, 1.0f);
    }

    m_CurXY.X = Slot_X - 12;
    m_CurXY.Y = Slot_Y + m_CurNo * (m_hi * 3) + 3;
#endif

    TimeAlphaCurDraw(m_CurXY.X, m_CurXY.Y, 0);

    if (m_SW == 1) {
        m_SlotProc = 1;
        m_SlotNO = m_CurNo;
        m_CurNo = 0;
        m_Max = 11;
        m_Min = 0;

        if (m_PrevFlg) {
            saveSys->LoadInfoPrevReq(m_SlotNO);
        }
        else {
            saveSys->LoadInfoReq(m_SlotNO);
        }
    }

    InfoMessage(pn, 0);

    return 0;
}

static inline int ConfirmLoad(int result, int& pending)
{
    if (pending && (result & 0xFFF) == SAVE_READ_DONE) {
        ccSeOn(0x4A);
        pending = 0;
    }
#if defined(VERSION_JP) || defined(VERSION_US)
    return ccSys->pad[0].push & (saveData->assignPADok | saveData->assignPADcancel);
#else
    return ccSys->pad[0].push & saveData->assignPADok;
#endif
}

int Data_Control::SlotStateData()
{
    int pn;

    pn = saveSys->GetResult();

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
        }
        else {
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

        if (ConfirmLoad(pn, m_tempPN)) {
            saveSys->NextProccess(0);
            m_tempPN = 1;
        }
    }

    if (pn & 0x8000) {
        m_Mask |= 2;

        if (ccSys->pad[0].push & saveData->assignPADcancel) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (!(m_Mask & 4)) {
                ccSeOn(7);
            }
#endif
            m_dialog = 0;
            saveSys->NextProccess(m_dialog);
        }

        else if (ccSys->pad[0].push & saveData->assignPADok) {
            saveSys->NextProccess(m_dialog);
        }

        YesNoDialogue(m_dialog, 0);
    }

    InfoMessage(pn, 0);

    return pn;
}

int Data_Control::Data_Select()
{
    int pn;
    pn = saveSys->GetResult();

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
        }
        else {
            saveSys->LoadInfoReq(m_SlotNO);
        }
    }

    if (pn == 1) {
        m_SlotProc = 1;
        m_dialog = 0;

        if (m_PrevFlg) {
            saveSys->LoadInfoPrevReq(m_SlotNO);
        }
        else {
            saveSys->LoadInfoReq(m_SlotNO);
        }
    }

    if (pn & 0x3000) {
        m_Mask |= 2;

        if (ccSys->pad[0].push & saveData->assignPADok) {
#ifdef VERSION_JP
            if ((pn & 0xFFF) == SAVE_NO_CARD_1) {
                m_SlotProc = 1;
            }
#else
            if ((pn & 0xFFF) == SAVE_NO_CARD_1 || (pn & 0xFFF) == SAVE_NO_CARD_2) {
                m_SlotProc = 1;
            }
#endif

            saveSys->NextProccess(0);
        }
    }

    if (pn & 0x8000) {
        m_Mask |= 2;

        if (ccSys->pad[0].push & saveData->assignPADcancel) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (!(m_Mask & 4)) {
                ccSeOn(7);
            }
#endif
            m_dialog = 0;
            saveSys->NextProccess(m_dialog);
        }

        else if (ccSys->pad[0].push & saveData->assignPADok) {
            saveSys->NextProccess(m_dialog);
        }

        YesNoDialogue(m_dialog, 0);
    }

    InfoMessage(pn, 0);

    if (pn == 1 || pn == SAVE_SELECT_LOAD) {
        m_DataNO = m_CurNo;
        if (m_PrevFlg) {
            m_infoState = saveSys->GetInfoPrev(m_DataNO);
        }
        else {
            m_infoState = saveSys->GetInfo(m_DataNO);
        }

        if (ccSys->pad[0].push & saveData->assignPADcancel) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (!(m_Mask & 4)) {
                ccSeOn(7);
            }
#endif
            m_dialog = 0;
            m_CurNo = saveSys->GetPort();
            m_SlotProc = 0;
            saveSys->SlotSelectReq();

            m_Max = 1;
            m_Min = 0;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            m_Mask |= 0x10;

            if (!m_PrevFlg) {
                if (m_infoState->status) {
                    m_DataNO = m_CurNo;
                    m_SlotProc = 3;
                    m_dialog = 0;

                    saveSys->LoadDataReq(m_DataNO);
                }
            }

            else if (m_infoState->clearFlag >= volumeNum - 1) {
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

    pn = saveSys->GetResult();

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
        if (ConfirmLoad(pn, m_tempPN)) {
            if ((pn & 0xFFF) == SAVE_READ_DONE) {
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (!(m_Mask & 4)) {
                ccSeOn(7);
            }
#endif
            m_dialog = 0;
            saveSys->NextProccess(m_dialog);
        }

        else if (ccSys->pad[0].push & saveData->assignPADok) {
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
    }
    else {
        spd = ccSys->count % 48;
        sp0 = 24.0f;
        sp1 = 48.0f;
    }

    if (spd >= sp0) {
        spd = sp1 - spd;
    }
    spd = 16.0f + 112.0f * spd / sp0;
    bn = spd;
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
    if ((Sw = ccSys->GetFrameRate()) == 2) {
        TmpAlpha = ccSys->count & 0x7F;
        tp0 = 0x40;
        tp1 = 0x80;
    }
    else {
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
    }
    else {
        pn = saveSys->GetResult();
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

#ifdef VERSION_PAL
// Rest of the message shown when neither slot has space for the saves
extern char* saveSysMsgMEMFULL_Boot2;
#endif

void Data_Control::InfoMessage(int pn, bool FLG)
{
    int n;
    int Max = 4;

    char* str = saveSys->GetMessage(pn);

    switch (pn & 0xFFF) {
    case SAVE_READING_1:
#ifndef VERSION_JP
    case SAVE_READING_2:
#endif
    case SAVE_IMPORTING_1:
#ifndef VERSION_JP
    case SAVE_IMPORTING_2:
#endif
    case SAVE_FORMATTING_1:
#ifndef VERSION_JP
    case SAVE_FORMATTING_2:
#endif
    case SAVE_CREATING_DIRECTORY_1:
#ifndef VERSION_JP
    case SAVE_CREATING_DIRECTORY_2:
#endif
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
            if (strcmp(ccKanjiStrSeparate(str, n), "") != 0) {
                m_KanjiInfo[n].Disp(ccKanjiStrSeparate(str, n), -1, 1.0f, 1.0f);
            }
            else {
                break;
            }
        }
    }

#ifdef VERSION_PAL
    str = 0;
    if ((pn & 0xFFF) == SAVE_BOOT_CARD_FULL) {
        str = saveSysMsgMEMFULL_Boot2;
    }

    if (str) {
        for (n = 0; n < Max; n++) {
            SetPosII(&m_KanjiInfo[n], Info_X, Info_Y + (n + 5) * m_hi);
            if (strcmp(ccKanjiStrSeparate(str, n), "") != 0) {
                m_KanjiInfo[n].Disp(ccKanjiStrSeparate(str, n), -1, 1.0f, 1.0f);
            }
            else {
                break;
            }
        }
    }
#endif

    if (pn & 0x3000) {
        DispButton((int)(Info_X + m_hi * 7.5), Info_Y + n * m_hi + m_hi);
    }
}

#ifdef VERSION_PAL
void Data_Control::YesNoDialogue(int dialog, int line)
#else
void Data_Control::YesNoDialogue(int dialog, bool FLG)
#endif
{
    char ColStr[10] = "";
    int Y;
    int Y2;
    strcpy(ColStr, "#G");

    Y = 3;
    Y2 = 4;

#ifdef VERSION_PAL
    if (line) {
        Y = line;
        Y2 = line + 1;
    }
#else
    if (FLG) {
        Y = 5;
        Y2 = 6;
    }
#endif

    if (!dialog) {
#ifdef VERSION_KR
        strcat(ColStr, STR_NO_J);

        m_KanjiDia[1].SetDrawPos(Info_X, Info_Y + Y * m_hi);
        m_KanjiDia[1].Disp(STR_YES_J, -1, 1.0f, 1.0f);
#else
        strcat(ColStr, STR_NO);

        m_KanjiDia[1].SetDrawPos(Info_X, Info_Y + Y * m_hi);
        m_KanjiDia[1].Disp(STR_YES, -1, 1.0f, 1.0f);
#endif

        m_KanjiDia[0].SetDrawPos(Info_X, Info_Y + Y2 * m_hi);
        m_KanjiDia[0].Disp(ColStr, -1, 1.0f, 1.0f);

        m_CurXY.X = Info_X - 12;
        m_CurXY.Y = Info_Y + Y2 * m_hi + 3;
    }
    else {
#ifdef VERSION_KR
        strcat(ColStr, STR_YES_J);
#else
        strcat(ColStr, STR_YES);
#endif

        m_KanjiDia[1].SetDrawPos(Info_X, Info_Y + Y * m_hi);
        m_KanjiDia[1].Disp(ColStr, -1, 1.0f, 1.0f);

        m_KanjiDia[0].SetDrawPos(Info_X, Info_Y + Y2 * m_hi);
#ifdef VERSION_KR
        m_KanjiDia[0].Disp(STR_NO_J, -1, 1.0f, 1.0f);
#else
        m_KanjiDia[0].Disp(STR_NO, -1, 1.0f, 1.0f);
#endif

        m_CurXY.X = Info_X - 12;
        m_CurXY.Y = Info_Y + Y * m_hi + 3;
    }

    TimeAlphaCurDraw(m_CurXY.X, m_CurXY.Y, 1);
}

void Data_Control::WriteDataList()
{
    int pn = saveSys->GetResult();
    int n;

#ifdef VERSION_JP
    if ((pn & 0xFFF) != static_cast<int>(SAVE_NO_CARD_1)) {
#else
    if ((pn & 0xFFF) != SAVE_NO_CARD_1 && (pn & 0xFFF) != SAVE_NO_CARD_2) {
#endif
        char StrNo[10] = "", StrDataList[12][20] = { "" };

        for (n = 0; n < 12; n++) {
            dec2sjis(n + 1, StrNo, 2, 2);
            if (n == m_CurNo) {
                sprintf(StrDataList[n], "%s%s%s", "#G", STR_DATA, StrNo);
            }
            else {
                sprintf(StrDataList[n], "%s%s", STR_DATA, StrNo);
            }

            m_KanjiData[n].SetDrawPos(Data_X, Data_Y + m_hi * n);
            m_KanjiData[n].Disp(StrDataList[n], -1, 1.0f, 1.0f);
        }

        m_CurXY.X = Data_X - 14;
        m_CurXY.Y = Data_Y + m_hi * m_CurNo + 3;

        TimeAlphaCurDraw(m_CurXY.X, m_CurXY.Y, 0);
    }
}

void Data_Control::SetLoadPar(ccSaveDataInfo* infoState, int no)
{
    char LV[10] = "", H[10] = "", M[10] = "", S[10] = "", VOLNUM[10] = "";
    char NO[10] = "";
    char Str_LV[20] = "", Str_TIME[40] = "";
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

    if (m_PrevFlg == 0) {
        if (infoState->clearFlag >= volumeNum) {
            dec2sjis(infoState->clearFlag, VOLNUM, 1, 0);
            dec2sjis(no + 1, NO, 2, 2);

#ifdef VERSION_JP
            sprintf(Str_Par, "%s%s　　%s%s%s", STR_DATA, NO, "Ｖｏｌ．", VOLNUM, STR_CLEAR);
#elif defined(VERSION_KR)
            sprintf(Str_Par, "%s%s  %s%s%s", STR_DATA, NO, "Ｖｏｌ．", VOLNUM, STR_CLEAR);
#else
            sprintf(Str_Par, "%s%s  %s%s%s", STR_DATA, NO, "Vol.", VOLNUM, STR_CLEAR);
#endif

            for (n = 0; n < 4; n++) {
                m_KanjiPar[n].SetColor(6);
            }
        }
        else if (infoState->parodyFlag) {
            dec2sjis(no + 1, NO, 2, 2);
#ifdef VERSION_JP
            sprintf(Str_Par, "%s%s　　%s", STR_DATA, NO, STR_PARODY);
#else
            sprintf(Str_Par, "%s%s\x81\x40\x81\x40%s", STR_DATA, NO, STR_PARODY);
#endif

            for (n = 0; n < 4; n++) {
                m_KanjiPar[n].SetColor(18);
            }
        }
        else {
            dec2sjis(no + 1, NO, 2, 2);

#ifdef VERSION_JP
            sprintf(Str_Par, "%s%s　　　", STR_DATA, NO);
#else
            sprintf(Str_Par, "%s%s", STR_DATA, NO);
#endif

            for (n = 0; n < 4; n++) {
                m_KanjiPar[n].SetColor(7);
            }
        }
    }

    else if (infoState->clearFlag >= volumeNum - 1) {
        dec2sjis(infoState->clearFlag, VOLNUM, 1, 0);
        dec2sjis(no + 1, NO, 2, 2);

#ifdef VERSION_JP
        sprintf(Str_Par, "%s%s　　%s%s%s", STR_DATA, NO, "Ｖｏｌ．", VOLNUM, STR_CLEAR);
#elif defined(VERSION_KR)
        sprintf(Str_Par, "%s%s  %s%s%s", STR_DATA, NO, "Ｖｏｌ．", VOLNUM, STR_CLEAR);
#else
        sprintf(Str_Par, "%s%s  %s%s%s", STR_DATA, NO, "Vol.", VOLNUM, STR_CLEAR);
#endif

        for (n = 0; n < 4; n++) {
            m_KanjiPar[n].SetColor(6);
        }
    }
    else {
        DispFlg = 0;
    }

    if (infoState->status && DispFlg) {
        dec2sjis(infoState->level, LV, 2, 2);
        dec2sjis(hour, H, 3, 1);
        dec2sjis(minute, M, 2, 2);
        dec2sjis(second, S, 2, 2);

        strcpy(Str_LV, STR_LV);
        strcat(Str_LV, LV);

#if defined(VERSION_JP) || defined(VERSION_KR)
        sprintf(Str_TIME, "%s　%s：%s：%s", STR_ALLTIME, H, M, S);
#else
        sprintf(Str_TIME, "%s %s:%s:%s", STR_ALLTIME, H, M, S);
#endif

        m_KanjiPar[3].SetDrawPos(Par_X, Par_Y);
        m_KanjiPar[3].Disp(Str_Par, -1, 1.0f, 1.0f);

        SetPosII(&m_KanjiPar[0], Par_X, Par_Y + m_hi);
        m_KanjiPar[0].Disp(Str_LV, -1, 1.0f, 1.0f);

        SetPosII(&m_KanjiPar[1], Par_X, Par_Y + m_hi * 2);
        m_KanjiPar[1].Disp(infoState->name, -1, 1.0f, 1.0f);

        SetPosII(&m_KanjiPar[2], Par_X, Par_Y + m_hi * 3);
        m_KanjiPar[2].Disp(Str_TIME, -1, 1.0f, 1.0f);
    }
    else {
        for (n = 0; n < 4; n++) {
            m_KanjiPar[n].SetColor(7);
        }

        SetPosII(&m_KanjiPar[0], Par_X, Par_Y + m_hi);

        if (m_PrevFlg) {
            if (infoState->status) {
                m_KanjiPar[0].Disp(STR_NOFLG_DETA, -1, 1.0f, 1.0f);
            }
            else {
                m_KanjiPar[0].Disp(STR_NODETA, -1, 1.0f, 1.0f);
            }
        }
        else {
            m_KanjiPar[0].Disp(STR_NODETA, -1, 1.0f, 1.0f);
        }
    }
}

Data_Control::Data_Control()
{
    m_pri = 0;
#ifdef VERSION_KR
    m_MEMORYCARD = 0;
    m_MEMORYCARD2 = 0;
#elif defined(VERSION_US) || defined(VERSION_PAL)
    m_MEMORYCARD = 0;
#endif
}

Data_Control::~Data_Control()
{
}

void Data_Control::Init()
{
    int n;

    m_CurXY.X = 0;
    m_CurXY.Y = 0;
    m_PrevFlg = 0;
    m_StratProc = 1;
    m_LoadFlg = 0;
    m_CurNo = saveSys->GetPort();
    m_DataNO = saveSys->GetFileNum();

    m_Max = 1;
    m_Min = 0;
    m_dialog = 0;
    m_Pushflg = 0;
    m_Pushcnt = 0;
    m_RepeatCount = GAME_FRAMES(30);

    if (m_pri > 0) {
        m_KanjiLayer = new ccLayer(m_pri, 0);
    }
    else if (m_pri < 0) {
        m_KanjiLayer = new ccLayer(0x81, sysLayer.view);
    }
    else {
        m_KanjiLayer = new ccLayer(0x81, 0);
    }

    m_KanjiLayer->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
    m_SlotProc = 0;

    m_Cur = new ccMask(10, 0);
    m_Cur->SetDrawLayer(m_KanjiLayer);

    switch (volumeNum) {
    case 1:
#ifdef VERSION_PAL
        m_Cur->SetTex("title1" LANGUAGE_SUFFIX, "TEX_xgtcur00", 1);
#else
        m_Cur->SetTex("title1", "TEX_xgtcur00", 1);
#endif
        break;
    case 2:
#ifdef VERSION_PAL
        m_Cur->SetTex("title2" LANGUAGE_SUFFIX, "TEX_xgtcur00", 1);
#else
        m_Cur->SetTex("title2", "TEX_xgtcur00", 1);
#endif
        break;
    case 3:
#ifdef VERSION_PAL
        m_Cur->SetTex("title3" LANGUAGE_SUFFIX, "TEX_xgtcur00", 1);
#else
        m_Cur->SetTex("title3", "TEX_xgtcur00", 1);
#endif
        break;
    case 4:
#ifdef VERSION_PAL
        m_Cur->SetTex("title4" LANGUAGE_SUFFIX, "TEX_xgtcur00", 1);
#else
        m_Cur->SetTex("title4", "TEX_xgtcur00", 1);
#endif
        break;
    }

    m_hi = 17;

    Slot_X = 75;
#ifdef VERSION_JP
    Slot_Y = m_hi * 6;
#elif defined(VERSION_KR)
    Slot_Y = m_hi * 8;
#else
    Slot_Y = m_hi * 7;
#endif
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

#ifdef VERSION_KR
    m_MEMORYCARD = new ccKanji[2];
    m_MEMORYCARD2 = new ccKanji[2];
#elif defined(VERSION_PAL)
    m_MEMORYCARD = new ccKanji[2];
#if LANGUAGE != LANGUAGE_ENGLISH
    m_KanjiSlotNo = new ccKanji[2];
#endif
#elif defined(VERSION_US)
    m_MEMORYCARD = new ccKanji[2];
#endif

    for (n = 0; n < 2; n++) {
#ifdef VERSION_KR
        m_MEMORYCARD[n].SetDrawLayer(m_KanjiLayer);
        m_MEMORYCARD[n].SetColor(7);
        m_MEMORYCARD2[n].SetDrawLayer(m_KanjiLayer);
        m_MEMORYCARD2[n].SetColor(7);
#elif defined(VERSION_US) || defined(VERSION_PAL)
        m_MEMORYCARD[n].SetDrawLayer(m_KanjiLayer);
        m_MEMORYCARD[n].SetColor(7);
#endif

        m_KanjiSlot[n].SetDrawLayer(m_KanjiLayer);
        m_KanjiSlot[n].SetColor(7);
#ifdef VERSION_PAL
#if LANGUAGE != LANGUAGE_ENGLISH

        m_KanjiSlotNo[n].SetDrawLayer(m_KanjiLayer);
        m_KanjiSlotNo[n].SetColor(7);
#endif
#endif
    }

    for (n = 0; n < 4; n++) {
        m_KanjiPar[n].SetDrawLayer(m_KanjiLayer);
        m_KanjiPar[n].SetColor(7);
    }

    for (n = 0; n < 2; n++) {
        m_KanjiDia[n].SetDrawLayer(m_KanjiLayer);
        m_KanjiDia[n].SetColor(7);
    }

    for (n = 0; n < 4; n++) {
        m_KanjiInfo[n].SetDrawLayer(m_KanjiLayer);
        m_KanjiInfo[n].SetColor(7);
    }

    for (n = 0; n < 12; n++) {
        m_KanjiData[n].SetDrawLayer(m_KanjiLayer);
        m_KanjiData[n].SetColor(7);
    }

    m_SelInitFlg = 1;
    saveSys->SlotSelectReq();
}

void Data_Control::Delete()
{
    delete m_Cur;
    delete m_KanjiLayer;
    delete[] m_KanjiInfo;
    delete[] m_KanjiPar;
    delete[] m_KanjiDia;
    delete[] m_KanjiSlot;
    delete[] m_KanjiData;
#ifdef VERSION_KR
    if (m_MEMORYCARD) {
        delete[] m_MEMORYCARD;
    }
    if (m_MEMORYCARD2) {
        delete[] m_MEMORYCARD2;
    }
#elif defined(VERSION_PAL)
    if (m_MEMORYCARD) {
        delete[] m_MEMORYCARD;
    }
#if LANGUAGE != LANGUAGE_ENGLISH
    if (m_KanjiSlotNo) {
        delete[] m_KanjiSlotNo;
    }
#endif
#elif defined(VERSION_US)
    if (m_MEMORYCARD) {
        delete[] m_MEMORYCARD;
    }
#endif
}

inline unsigned int KeyIn(unsigned int m, unsigned int key)
{
    return m & key;
}

unsigned char Data_Control::CurRepeat(unsigned int key)
{
    if (ccSys->pad[0].push & key) {
        m_Pushflg = 1;
        return 1;
    }
    else if (ccSys->pad[0].unpush & key) {
        m_RepeatCount = GAME_FRAMES(30);
        m_Pushflg = 0;
        return 0;
    }
    else if (ccSys->pad[0].repeat & key) {
        if (KeyIn(saveData->assignPADcancel | saveData->assignPADok, key)) {
            return 0;
        }
        m_Pushcnt++;
        if (m_Pushcnt == m_RepeatCount) {
#ifdef VERSION_PAL
            m_RepeatCount = 10 * 5 / 6;
#else
            m_RepeatCount = 9;
#endif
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
        }
        else {
            return 2;
        }
    }

    return m_DrawFlg;
}

void BootMem_Control::BootCheck()
{
    int pn;
#ifdef VERSION_PAL
    int line;
#endif

    pn = saveSys->GetResult();

    if (pn == 1) {
        m_DataAct++;
    }

    if (pn & 0x8000) {
        m_DrawFlg = 0;
        m_Mask &= ~8;
        m_Mask &= ~1;

        if (!(m_Mask & 1)) {
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (!(m_Mask & 4)) {
                    ccSeOn(7);
                }
#endif
                m_dialog = 0;
                saveSys->NextProccess(m_dialog);
            }

            else if (ccSys->pad[0].push & saveData->assignPADok) {
                saveSys->NextProccess(m_dialog);
            }
        }

#ifdef VERSION_PAL
        line = 6;
        if ((pn & 0xFFF) == SAVE_BOOT_CARD_FULL) {
            line = 8;
        }
        YesNoDialogue(m_dialog, line);
#else
        YesNoDialogue(m_dialog, 1);
#endif
    }

    InfoMessage(pn, 1);
}

void BootMem_Control::Init()
{
    int n;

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
    m_RepeatCount = GAME_FRAMES(30);
    m_SlotProc = 0;

    m_KanjiLayer = new ccLayer(0x82, 0);
#ifdef VERSION_JP
#pragma stale_hascall(0, 1, 0, 0, 0, 0, 1, 0)
#endif
    SetFrameOf(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f, m_KanjiLayer);

    m_Cur = new ccMask(10, 0);
    m_Cur->SetDrawLayer(m_KanjiLayer);

    switch (volumeNum) {
    case 1:
#ifdef VERSION_PAL
        m_Cur->SetTex("title1" LANGUAGE_SUFFIX, "TEX_xgtcur00", 1);
#else
        m_Cur->SetTex("title1", "TEX_xgtcur00", 1);
#endif
        break;
    case 2:
#ifdef VERSION_PAL
        m_Cur->SetTex("title2" LANGUAGE_SUFFIX, "TEX_xgtcur00", 1);
#else
        m_Cur->SetTex("title2", "TEX_xgtcur00", 1);
#endif
        break;
    case 3:
#ifdef VERSION_PAL
        m_Cur->SetTex("title3" LANGUAGE_SUFFIX, "TEX_xgtcur00", 1);
#else
        m_Cur->SetTex("title3", "TEX_xgtcur00", 1);
#endif
        break;
    case 4:
#ifdef VERSION_PAL
        m_Cur->SetTex("title4" LANGUAGE_SUFFIX, "TEX_xgtcur00", 1);
#else
        m_Cur->SetTex("title4", "TEX_xgtcur00", 1);
#endif
        break;
    }

    m_hi = 17;

#ifdef VERSION_PAL
    Info_X = 40;
#else
    Info_X = 85;
#endif
    Info_Y = m_hi * 7.5;

    m_KanjiInfo = new ccKanji[5];
    m_KanjiDia = new ccKanji[2];

    for (n = 0; n < 5; n++) {
        m_KanjiInfo[n].SetDrawLayer(m_KanjiLayer);
        m_KanjiInfo[n].SetColor(7);
    }

    for (n = 0; n < 2; n++) {
        m_KanjiDia[n].SetDrawLayer(m_KanjiLayer);
        m_KanjiDia[n].SetColor(7);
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
