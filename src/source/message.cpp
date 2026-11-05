// D:\usr\RpgUS\prog\source\message.cpp
// Message windows: the bottom message box (paged text, a name tag, yes/no
// selection) and the chat bubbles shown over characters' heads.

#include "include_asm.h"
#include "libvu0.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "source/common.h"
#include "source/gamectrl.h"
#include "source/menuwin.h"
#include "source/message.h"
#include "source/party.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/system.h"

// Not in the debug info.
static const ccEvMsgData errorData = {
    0x100,
    "#R\x82\x64\x82\x71\x82\x71\x82\x6E\x82\x71#W",
    "#R\x83\x81\x83\x62\x83\x5A\x81\x5B\x83\x57\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1#W",
};

// Inline: the game converts both coordinates after loading them. The name is
// ours.
static inline void SetPosOf(ccSprite* s, int x, int y)
{
    s->dx = x;
    s->dy = y;
}

// Inline setters that take the sprite first: the game loads the sprite
// pointer before the values. The names are ours.
static inline void SetColorOf(ccSprite* s, int n)
{
    s->SetColor(n);
}

static inline void SetScaleOf(ccSprite* s, float w, float h)
{
    s->sx = w;
    s->sy = h;
}

static inline void SetUVSize(ccSprite* s, int u, int v)
{
    s->su = u;
    s->sv = v;
}

ccMessage::ccMessage()
{
    int i;

    window = new ccMenuWindow;
    window->SetPrim(0x40, 0);
    for (i = 0; i < 4; i++) {
        kanji[i] = ccInitKanji(16, 2);
        sf[i] = 0;
    }
    mode = 7;
    kanjiStatus = 0;
    windowStatus = 0;
    kanjiAlpha = 0;
    windowAlpha = 0;
    cursol = 0;
    data = 0;
    layer = 0;
    strCnt = 0;
    strLine = 0;
    select = 0;
    waitCnt = 0;
    waitCloseCnt = 0;
}

ccMessage::~ccMessage()
{
    int i;

    for (i = 0; i < 4; i++) {
        delete kanji[i];
    }
    delete window;
}

#ifdef NON_MATCHING
// Not matched yet: register choices from the first store on (window->layer), and the text loops.
void ccMessage::Disp()
{
    int wf;
    int kf;
    int line;
    int i;
    float x;
    float y;
    int ofs;
    int iy;

    wf = 0;
    kf = 0;
    line = 0;
    x = dx;
    y = dy;
    window->layer = layer;
    switch (mode) {
    case 8:
        mode = 9;
        break;
    case 9:
        Close();
        break;
    }
    switch (windowStatus) {
    case 0:
        wf = 0;
        break;
    case 1:
        wf = 1;
        windowAlpha += 24;
        if (windowAlpha >= 128) {
            windowAlpha = 128;
            windowStatus = 2;
        }
        break;
    case 2:
        wf = 1;
        break;
    case 4:
        wf = 1;
        windowAlpha -= 28;
        if (windowAlpha <= 0) {
            wf = 0;
            windowAlpha = 0;
            windowStatus = 0;
        }
        break;
    }
    switch (kanjiStatus) {
    case 0:
        kf = 0;
        break;
    case 1:
        kf = 1;
        kanjiAlpha += 24;
        if (kanjiAlpha >= 128) {
            kanjiAlpha = 128;
            kanjiStatus = 2;
        }
        break;
    case 2:
        kf = 1;
        kanjiAlpha += 24;
        if (kanjiAlpha < 0) {
            kanjiAlpha = 0;
        } else if (kanjiAlpha >= 128) {
            kanjiAlpha = 128;
        }
        break;
    case 4:
        kf = 1;
        kanjiAlpha -= 28;
        if (kanjiAlpha <= 0) {
            kf = 0;
            kanjiAlpha = 0;
            kanjiStatus = 0;
        }
        break;
    }
    if (wf) {
        window->SetType(1);
        window->SetAlpha(windowAlpha);
        if (type == 5) {
            if (msg.str[0]) {
                window->SetPos(x, y);
                window->DispSquareName(0x1D, 3);
            } else {
                window->dx = x;
                window->dy = 8.0f + (16.0f + y);
                window->DispSquare(0x1D, 3, 0);
            }
        } else {
            window->SetPos(x, y - 32.0f - ln * 20);
            window->DispSquare(0x1D, ln, 0);
        }
    }
    if (kf) {
        if (type == 5) {
            if (!(msg.emode & 0x100)) {
                if (strLine >= 4) {
                    strLine = 4;
                } else if (strClm[strLine] < 0) {
                    strCnt = 0;
                    strLine++;
                } else {
                    strCnt++;
                    if (strCnt >= ((msg.emode & 0x200) ? 1 : 1)) {
                        strCnt = 0;
                        strClm[strLine]++;
                        if (strClm[strLine] >= sf[strLine]) {
                            strClm[strLine] = sf[strLine];
                            strLine++;
                        }
                    }
                }
            }
            iy = strLine;
            if (iy > 3) {
                iy = 3;
            }
            for (i = 0; i <= iy; i++) {
                if (sf[i] && strClm[i]) {
                    kanji[i]->layer = layer;
                    if (kanjiAlpha) {
                        if (msg.emode & 0x400) {
                            kanji[i]->kt = 0;
                        } else {
                            kanji[i]->kt = 2;
                        }
                        ofs = (i == 0) ? 6 : 14;
                        kanji[i]->dx = 30.0f + x;
                        kanji[i]->dy = ofs + (y + i * 27);
                        if (cursol == 4 && select + 2 == i) {
                            kanji[i]->SetColor(22);
                        } else {
                            kanji[i]->SetColor(7);
                        }
                        kanji[i]->SetAlpha(kanjiAlpha);
                        kanji[i]->Disp(msg.str[i], strClm[i], 1.0f, 1.0f);
                    }
                }
            }
        } else {
            iy = (int)y - 32 - ln * 20;
            for (i = 0; i < ln; i++) {
                if (sf[i]) {
                    kanji[i]->layer = layer;
                    if (kanjiAlpha) {
                        if (msg.emode & 0x400) {
                            kanji[i]->kt = 0;
                            kanji[i]->dx = 256 - sf[i] * 4;
                        } else {
                            kanji[i]->kt = 2;
                            kanji[i]->dx = 256 - ccKanjiStrWidth(msgStr[i], 2) / 2;
                        }
                        kanji[i]->dy = iy + 12 + i * 27;
                        kanji[i]->SetColor(7);
                        kanji[i]->SetAlpha(kanjiAlpha);
                        kanji[i]->Disp(msg.str[i], -1, 1.0f, 1.0f);
                    }
                }
            }
        }
    }
    if (cursol == 1 || cursol == 2) {
        if (type == 5) {
            window->dx = 256.0f;
            window->dy = 92.0f + y;
        } else {
            window->dx = 256.0f;
            window->dy = y - 20.0f;
        }
        window->DispPageCursol(0);
    } else if (cursol == 3) {
        if (windowAlpha) {
            if (type == 5) {
                window->dx = 256.0f;
                window->dy = 108.0f + y;
            } else {
                window->dx = 256.0f;
                window->dy = y - 4.0f;
            }
            window->DispPageCursol(1);
        }
    } else if (cursol == 4) {
        window->SetColor(7);
        window->SetAlpha(kanjiAlpha);
        window->DispSelectCursol(22.0f + x, (16.0f + y) + (select + 2) * 27, 0x1A, select, kanjiAlpha, 3);
    } else {
        window->InitCursol(0);
    }
    window->SendPacket();
}
#else
INCLUDE_ASM("asm/nonmatchings/source/message/Disp__9ccMessageFv.s")
#endif

void ccMessage::Close()
{
    if (windowStatus == 1 || windowStatus == 2) {
        mode = 7;
        windowStatus = 4;
    }
    kanjiStatus = 4;
}

void ccMessage::CloseInstant()
{
    mode = 7;
    kanjiStatus = 0;
    windowStatus = 0;
}

#ifdef NON_MATCHING
// Not matched yet: the game uses one saved register fewer in the copy loop.
void ccMessage::SetMsg(ccMsgData* m, char* n)
{
    signed short clm;
    int i;

    strCnt = 0;
    if (m->emode & 0x100) {
        clm = -1;
        strLine = 4;
    } else {
        clm = 0;
        if (n || m->str[0]) {
            strLine = 1;
        } else {
            strLine = 0;
        }
    }
    data = m;
    msg.emode = m->emode;
    msg.chain = m->chain;
    name = n;
    for (i = 0; i < 4; i++) {
        if (m->str[i]) {
            sf[i] = ccKanjiStrlen(m->str[i]);
            strClm[i] = clm;
            if (sf[i] < 73) {
                strcpy(msgStr[i], m->str[i]);
                msg.str[i] = msgStr[i];
            } else {
                sf[i] = 0;
                msg.str[i] = 0;
            }
        } else if (i == 0 && name) {
            sf[i] = ccKanjiStrlen(name);
            strClm[i] = -1;
            if (sf[i] < 73) {
                strcpy(msgStr[i], name);
                msg.str[i] = msgStr[i];
            } else {
                sf[i] = 0;
                msg.str[i] = 0;
            }
        } else {
            sf[i] = 0;
            strClm[i] = 0;
            msg.str[i] = 0;
        }
    }
    cursol = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/message/SetMsg__9ccMessageFP9ccMsgDataPc.s")
#endif

void ccMessage::Open(ccMsgData* m, char* n, int grp, int msgnum)
{
    if (m) {
        grpNum = grp;
        msgNum = msgnum;
        if (grp != -1) {
            ccEvVoiceRequest(grp, msgnum);
        }
        mode = 7;
        type = 5;
        windowStatus = 1;
        windowAlpha = 0;
        kanjiStatus = 1;
        kanjiAlpha = 0;
        waitCnt = 10;
        waitCloseCnt = 0;
        SetMsg(m, n);
        dx = 39.0f;
        dy = 328.0f;
    }
}

void ccMessage::Change(ccMsgData* m, char* n, int grp, int msgnum)
{
    if (m) {
        grpNum = grp;
        msgNum = msgnum;
        if (grp != -1) {
            ccEvVoiceRequest(grp, msgnum);
        }
        if (type != 5 || windowStatus != 2) {
            type = 5;
            windowStatus = 1;
            windowAlpha = -24;
        }
        kanjiStatus = 1;
        kanjiAlpha = -24;
        waitCnt = 10;
        waitCloseCnt = 0;
        SetMsg(m, n);
        dx = 39.0f;
        dy = 328.0f;
    }
}

void ccMessage::SetMsg(ccEvMsgData* m, char* n)
{
    signed short clm;
    char* str;
    int i;

    strCnt = 0;
    if (m->emode & 0x100) {
        clm = -1;
        strLine = 4;
    } else {
        clm = 0;
        if (n || *m->str) {
            strLine = 1;
        } else {
            strLine = 0;
        }
    }
    data = m;
    msg.emode = m->emode;
    msg.chain = 0;
    name = n;
    if (n) {
        sf[0] = ccKanjiStrlen(name);
        strClm[0] = -1;
        if (sf[0] < 73) {
            strcpy(msgStr[0], name);
            msg.str[0] = msgStr[0];
        } else {
            sf[0] = 0;
            msg.str[0] = 0;
        }
    } else {
        sf[0] = 0;
        strClm[0] = 0;
        msg.str[0] = 0;
    }
    for (i = 1; i < 4; i++) {
        str = ccKanjiStrSeparate(m->str, i - 1);
        if (*str) {
            sf[i] = ccKanjiStrlen(str);
            strClm[i] = clm;
            if (sf[i] < 73) {
                strcpy(msgStr[i], str);
                msg.str[i] = msgStr[i];
            } else {
                sf[i] = 0;
                msg.str[i] = 0;
            }
        } else {
            sf[i] = 0;
            strClm[i] = 0;
            msg.str[i] = 0;
        }
    }
    cursol = 0;
}

void ccMessage::Open(ccEvMsgData* m, char* n, int grp, int msgnum)
{
    if (!m || !m->str) {
        m = (ccEvMsgData*)&errorData;
    }
    grpNum = grp;
    msgNum = msgnum;
    if (grp != -1) {
        ccEvVoiceRequest(grp, msgnum);
    }
    mode = 7;
    type = 5;
    windowStatus = 1;
    windowAlpha = 0;
    kanjiStatus = 1;
    kanjiAlpha = 0;
    waitCnt = 10;
    waitCloseCnt = 0;
    SetMsg(m, n);
    dx = 39.0f;
    dy = 328.0f;
}

void ccMessage::Change(ccEvMsgData* m, char* n, int grp, int msgnum)
{
    if (!m || !m->str) {
        m = (ccEvMsgData*)&errorData;
    }
    grpNum = grp;
    msgNum = msgnum;
    if (grp != -1) {
        ccEvVoiceRequest(grp, msgnum);
    }
    if (type != 5 || windowStatus != 2) {
        type = 5;
        windowStatus = 1;
        windowAlpha = -24;
    }
    kanjiStatus = 1;
    kanjiAlpha = -24;
    waitCnt = 10;
    waitCloseCnt = 0;
    SetMsg(m, n);
    dx = 39.0f;
    dy = 328.0f;
}

int ccMessage::Check(int chk)
{
    int ret;

    ret = 0;
    if (waitCnt) {
        waitCnt--;
        if (waitCnt > 10) {
            waitCnt = 10;
        }
        if (waitCnt <= 0) {
            waitCnt = 0;
        }
    }
    if (waitCloseCnt) {
        waitCloseCnt--;
        if (waitCloseCnt > 2) {
            waitCloseCnt = 2;
        }
        if (waitCloseCnt <= 0) {
            waitCloseCnt = -1;
            cursol = 0;
            switch ((unsigned char)msg.emode) {
            case 0:
                ccSeOn(0x12);
                Close();
                ret = 1;
                break;
            case 1:
                ccSeOn(0x12);
                if (grpNum != -1) {
                    msgNum++;
                }
                if (chk == 0) {
                    Change((ccMsgData*)data + 1, name, grpNum, msgNum);
                } else {
                    Change((ccEvMsgData*)data + 1, name, grpNum, msgNum);
                }
                break;
            case 2:
                ccSeOn(0x12);
                ret = 1;
                break;
            case 3:
                ccSeOn(0x12);
                Close();
                ret = select + 1;
                select = 0;
                break;
            }
        }
    }
    if (!waitCnt && !waitCloseCnt) {
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (cursol == 0) {
                ccEvVoiceStop();
                strClm[0] = -1;
                strClm[1] = -1;
                strClm[2] = -1;
                strClm[3] = -1;
                switch ((unsigned char)msg.emode) {
                case 0:
                    cursol = 2;
                    break;
                case 1:
                    cursol = 1;
                    break;
                case 2:
                    cursol = 1;
                    break;
                case 3:
                    cursol = 4;
                    break;
                }
            } else {
                ccEvVoiceStop();
                waitCloseCnt = 2;
            }
        } else if (strLine >= 4) {
            switch ((unsigned char)msg.emode) {
            case 0:
                cursol = 2;
                break;
            case 1:
                cursol = 1;
                break;
            case 2:
                cursol = 1;
                break;
            case 3:
                cursol = 4;
                if (ccSys->pad[0].repeat & 0x1000) {
                    ccSeOn(0x11);
                    select--;
                    if (select < 0) {
                        select = 1;
                    }
                }
                if (ccSys->pad[0].repeat & 0x4000) {
                    ccSeOn(0x11);
                    select++;
                    if (select > 1) {
                        select = 0;
                    }
                }
                break;
            }
        }
    }
    return ret;
}

void ccMessage::DispMsg(ccMsgData* m, char* n)
{
    if (mode != 9) {
        Open(m, n, -1, -1);
    } else {
        SetMsg(m, n);
    }
    mode = 8;
    dx = 39.0f;
    dy = 328.0f;
}

void ccMessage::DispMsg(ccEvMsgData* m, char* n)
{
    if (mode != 9) {
        Open(m, n, -1, -1);
    } else {
        SetMsg(m, n);
    }
    mode = 8;
    dx = 39.0f;
    dy = 328.0f;
}

#ifdef NON_MATCHING
// Not matched yet: the game uses one saved register fewer in the copy loop.
void ccMessage::SetInfo(char** mc)
{
    int i;

    data = 0;
    msg.emode = 0;
    strLine = 4;
    ln = 0;
    for (i = 0; i < 4; i++) {
        if (mc[i]) {
            sf[i] = ccKanjiStrlen(mc[i]);
            strcpy(msgStr[i], mc[i]);
            msg.str[i] = msgStr[i];
            ln = i + 1;
        } else {
            sf[i] = 0;
            msg.str[i] = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/message/SetInfo__9ccMessageFPPc.s")
#endif

void ccMessage::OpenInfo(char* m0, char* m1, char* m2, char* m3, int grp, int msgnum)
{
    char* mc[4];

    mc[0] = m0;
    mc[1] = m1;
    mc[2] = m2;
    mc[3] = m3;
    mode = 7;
    type = 6;
    windowStatus = 1;
    windowAlpha = 0;
    kanjiStatus = 1;
    kanjiAlpha = 0;
    grpNum = grp;
    msgNum = msgnum;
    if (grp != -1) {
        ccEvVoiceRequest(grp, msgnum);
    }
    waitCnt = 10;
    waitCloseCnt = 0;
    SetInfo(mc);
    dx = 39.0f;
    dy = 240.0f;
}

void ccMessage::ChangeInfo(char* m0, char* m1, char* m2, char* m3, int grp, int msgnum)
{
    char* mc[4];

    mc[0] = m0;
    mc[1] = m1;
    mc[2] = m2;
    mc[3] = m3;
    if (type != 6 || (windowStatus != 1 && windowStatus != 2)) {
        type = 6;
        windowStatus = 1;
        windowAlpha = -24;
    }
    kanjiStatus = 1;
    kanjiAlpha = -24;
    grpNum = grp;
    msgNum = msgnum;
    if (grp != -1) {
        ccEvVoiceRequest(grp, msgnum);
    }
    waitCnt = 10;
    waitCloseCnt = 0;
    SetInfo(mc);
    dx = 39.0f;
    dy = 240.0f;
}

void ccMessage::DispInfo(char* m0, char* m1, char* m2, char* m3)
{
    char* mc[4];

    if (mode != 9) {
        OpenInfo(m0, m1, m2, m3, -1, -1);
    } else {
        mc[0] = m0;
        mc[1] = m1;
        mc[2] = m2;
        mc[3] = m3;
        SetInfo(mc);
    }
    mode = 8;
    dx = 39.0f;
    dy = 240.0f;
}

ccChatMsg::ccChatMsg()
{
    int i;

    window = new ccSprite;
    window->SetPrim(0x30, 0);
    SetUVSize(window, 14, 16);
    window->SetTexPos(0, 0x150, 4);
    window->SetAlpha(0x60);
    for (i = 0; i < 4; i++) {
        chat[i] = ccInitKanji(16, 0);
        cf[i] = 0;
        chatChar[i] = 0;
        scope[i][3] = 30;
    }
    layer = 0;
}

ccChatMsg::~ccChatMsg()
{
    int i;

    for (i = 0; i < 4; i++) {
        delete chat[i];
    }
    delete window;
}

#ifdef NON_MATCHING
// Not matched yet: registers in the draw loop (15 words).
void ccChatMsg::Disp(int t)
{
    int hv[4];
    float pos[4];
    unsigned int df;

    sceVu0CopyVector(pos, FZeroVector);
    window->layer = layer;
    df = 0;
    {
        int i;

        for (i = 0; i < 4; i++) {
            if (cf[i] > 0 && !t) {
                cf[i]--;
            }
            if (cf[i] > 0) {
                if (ccCheckTarget(chatChar[i])) {
                    pos[2] = 0.9f * chatChar[i]->base->height;
                    if (ccCalcTagPosChar(chatChar[i], hv, pos, 0)) {
                        scope[i][0] = hv[0] - cn[i] / 3;
                        scope[i][1] = hv[1] - 16;
                        scope[i][2] = cn[i];
                        df |= 1 << i;
                    }
                } else {
                    cf[i] = 0;
                }
            }
        }
    }
    CheckScope();
    {
        int i;
        int col;
        int a;

        for (i = 0; i < 4; i++) {
            col = 1;
            if (df & (col << i)) {
                if (ccPartyManager.memberChar[0] == chatChar[i]) {
                    col = 0x12;
                }
                a = 72;
                if (cf[i] < 10) {
                    a = cf[i] * 72 / 10;
                }
                DrawWindow(scope[i][0], scope[i][1], cn[i], col, a);
                chat[i]->layer = layer;
                SetPosOf(chat[i], scope[i][0], scope[i][1]);
                chat[i]->SetColor(7);
                chat[i]->SetAlpha(a * 128 / 72);
                chat[i]->Disp(data[i], -1, 1.0f, 1.0f);
            }
        }
    }
    window->SendPacket();
}
#else
INCLUDE_ASM("asm/nonmatchings/source/message/Disp__9ccChatMsgFi.s")
#endif

#ifdef NON_MATCHING
// Not matched yet: the overlap loop's shape (the game's loops have more label-alignment nops).
void ccChatMsg::CheckScope()
{
    int ymin;
    int ymax;
    int i;
    int y0;
    int y2;
    int y1;
    int flg;
    int j;

    ymin = 9999;
    ymax = -9999;
    for (i = 0; i < 4; i++) {
        if (cf[i] > 0) {
            y0 = scope[i][1];
            y2 = scope[i][3];
            y1 = y0 + y2;
            if (y0 < ymax && ymin < y1) {
                do {
                    flg = 0;
                    for (j = 0; j < i; j++) {
                        if (cf[j] > 0 && i != j) {
                            if (scope[j][1] < y1 && y0 < scope[j][1] + scope[j][3]) {
                                y1 = scope[j][1];
                                y0 = scope[j][1] - y2;
                                flg = 1;
                                break;
                            }
                        }
                    }
                } while (flg);
            }
            scope[i][1] = y0;
            if (y0 < ymin) {
                ymin = y0;
            }
            if (ymax < y1) {
                ymax = y1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/message/CheckScope__9ccChatMsgFv.s")
#endif

int ccChatMsg::OpenChat(ccChar* c, char* m)
{
    int ret;

    ret = -1;
    {
        int i;

        for (i = 0; i < 4; i++) {
            if (c == chatChar[i]) {
                cf[i] = 0;
                break;
            }
        }
    }
    {
        int i;

        for (i = 0; i < 4; i++) {
            if (cf[i] == 0) {
                strcpy(data[i], m);
                cf[i] = 120;
                cn[i] = ccKanjiStrWidth(m, 0);
                chatChar[i] = c;
                break;
            }
        }
    }
    return ret;
}

void ccChatMsg::CloseChat()
{
    int i;

    for (i = 0; i < 4; i++) {
        cf[i] = 0;
    }
}

void ccChatMsg::DrawWindow(int h, int v, int n, int col, int a)
{
    SetColorOf(window, col);
    window->SetAlpha(a);
    SetScaleOf(window, 14.0f, 16.0f);
    SetPosOf(window, h - 14, v - 8);
    window->MakePacket(0, 1);
    SetScaleOf(window, n, 16.0f);
    SetPosOf(window, h, v - 8);
    window->MakePacket(1, 1);
    SetScaleOf(window, 14.0f, 16.0f);
    SetPosOf(window, h + n, v - 8);
    window->MakePacket(2, 1);
    SetScaleOf(window, 14.0f, 16.0f);
    SetPosOf(window, h - 14, v + 8);
    window->MakePacket(8, 1);
    SetScaleOf(window, n, 16.0f);
    SetPosOf(window, h, v + 8);
    window->MakePacket(9, 1);
    SetScaleOf(window, 14.0f, 16.0f);
    SetPosOf(window, h + n, v + 8);
    window->MakePacket(10, 1);
    SetScaleOf(window, 14.0f, 16.0f);
    SetPosOf(window, h + n / 3, v + 24);
    window->MakePacket(7, 1);
}
