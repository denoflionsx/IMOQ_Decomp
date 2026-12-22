#line 2 "D:\\usr\\RpgUS\\prog\\source\\message.cpp"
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

ccMessage* ccMsg;

#ifdef VERSION_JP
#pragma stale_helper_args(a0, a1)
#elif defined(VERSION_PAL)
static ccButtonIcon buttonIcon[4];
static slong buttonIconNum;
#endif

static inline void CopyMessageString(ccMessage* message, int line, const char* source)
{
#ifdef VERSION_PAL
    int len = strlen(source);

    strncpy(message->msgStr[line], source, 72);
    if (len > 72) {
        message->msgStr[line][72] = 0;
    }
#else
    strcpy(message->msgStr[line], source);
#endif
    message->msg.str[line] = message->msgStr[line];
}

ccMessage::ccMessage()
{
    int i;
    window = new ccMenuWindow;
    window->SetPrim(0x40, 0);

    for (i = 0; i < 4; i++) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        kanji[i] = ccInitKanji(16, 1);
#else
        kanji[i] = ccInitKanji(16, 2);
#endif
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

#ifdef VERSION_PAL
void ccSetButtonIcon(int button, int x, int y, void* str, int index)
{
    if (buttonIconNum < 4) {
        ccButtonIcon* icon = &buttonIcon[(int)buttonIconNum];

        icon->button = button;
        icon->x = x;
        icon->y = y;
        icon->str = str;
        icon->index = index;
        icon->disp = 0;
        buttonIconNum++;
    }
}

void ccDispButtonIcon(void* str, int index)
{
    for (slong i = 0; i < buttonIconNum; i++) {
        ccButtonIcon* icon = &buttonIcon[(int)i];

        if (icon->str == str && icon->index == index) {
            icon->disp = 1;
        }
    }
}
#endif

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

    window->SetDrawLayer(layer);
#ifdef VERSION_PAL
    buttonIconFlag = 1;
    buttonIconNum = 0;
#endif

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

#ifndef VERSION_JP
        kanjiAlpha += 24;
        if (kanjiAlpha < 0) {
            kanjiAlpha = 0;
        }
        else if (kanjiAlpha >= 128) {
            kanjiAlpha = 128;
        }
#endif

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
            }

#ifdef VERSION_PAL
            else if (msg.str[1] && msg.str[1][0] == '#' && msg.str[1][1] == 'L') {
                window->SetPos(-10.0f + x, 8.0f + (16.0f + y));
                window->DispSquare(0x1F, 3, 0);
            }
#endif
            else {
                window->SetPos(x, 8.0f + (16.0f + y));
                window->DispSquare(0x1D, 3, 0);
            }
        }
        else {
            window->SetPos(x, y - 32.0f - ln * 20);
            window->DispSquare(0x1D, ln, 0);
        }
    }
    if (kf) {
        if (type == 5) {
            if (!(msg.emode & 0x100)) {
                if (strLine >= 4) {
                    strLine = 4;
                }
                else if (strClm[strLine] < 0) {
                    strCnt = 0;
                    strLine++;
                }
                else {
                    strCnt++;

#if defined(VERSION_JP) || defined(VERSION_KR)
                    if (strCnt >= ((msg.emode & 0x200) ? 1 : 2)) {
#else
                    if (strCnt >= ((msg.emode & 0x200) ? 1 : 1)) {
#endif
                        strCnt = 0;
                        strClm[strLine]++;
                        if (strClm[strLine] >= sf[strLine]) {
                            strClm[strLine] = sf[strLine];
                            strLine++;
                        }
                    }
                }
            }

            line = (strLine < 4) ? strLine : 3;

            for (i = 0; i <= line; i++) {
                if (sf[i] && strClm[i]) {
                    kanji[i]->layer = layer;
                    if (kanjiAlpha) {
                        if (msg.emode & 0x400) {
                            SetKanjiKt(kanji[i], 0);
                        }
                        else {
#if defined(VERSION_JP) || defined(VERSION_KR)
                            SetKanjiKt(kanji[i], 1);
#else
                            SetKanjiKt(kanji[i], 2);
#endif
                        }
                        ofs = 6;
                        if (i != 0) {
                            ofs = 14;
                        }

#ifdef VERSION_JP
                        kanji[i]->SetPos(14.0f + x, ofs + (y + i * 21));
#elif defined(VERSION_PAL)
                        if (msg.emode & 0x1000) {
                            kanji[i]->SetPos(4.0f + x, ofs + (y + i * 21));
                        }
                        else if (msg.str[1] && msg.str[1][0] == '#' && msg.str[1][1] == 'L') {
                            kanji[i]->SetPos(4.0f + x, ofs + (y + i * 21));
                        }
                        else if (msg.emode & 0x2000) {
                            kanji[i]->SetPos(6.0f + x, ofs + (y + i * 21));
                        }
                        else {
                            kanji[i]->SetPos(28.0f + x, ofs + (y + i * 21));
                        }
#else
                        if (!(msg.emode & 0x1000)) {
#ifdef VERSION_KR
                            kanji[i]->SetPos(14.0f + x, ofs + (y + i * 21));
#else
                            kanji[i]->SetPos(28.0f + x, ofs + (y + i * 21));
#endif
                        }
                        else {
                            kanji[i]->SetPos(4.0f + x, ofs + (y + i * 21));
                        }
#endif

                        if (cursol == 4 && select + 2 == i) {
                            kanji[i]->SetColor(22);
                        }
                        else {
                            kanji[i]->SetColor(7);
                        }
                        kanji[i]->SetAlpha(kanjiAlpha);
                        kanji[i]->Disp(msg.str[i], strClm[i], 1.0f, 1.0f);
                    }
                }
            }
        }
        else {
            iy = (int)y - 32 - ln * 20;
            for (i = 0; i < ln; i++) {
                if (sf[i]) {
                    kanji[i]->layer = layer;
                    if (kanjiAlpha) {
                        if (msg.emode & 0x400) {
                            SetKanjiKt(kanji[i], 0);

#if defined(VERSION_JP) || defined(VERSION_KR)
                            kanji[i]->SetDrawPos(256 - sf[i] * 7, iy + 12 + i * 21);
#else
                            kanji[i]->SetDrawPos(256 - sf[i] * 4, iy + 12 + i * 21);
#endif
                        }
                        else {
#ifdef VERSION_JP
                            SetKanjiKt(kanji[i], 1);

                            kanji[i]->SetDrawPos(256 - sf[i] * 10, iy + 12 + i * 21);
#elif defined(VERSION_KR)
                            SetKanjiKt(kanji[i], 1);

                            kanji[i]->SetDrawPos(256 - ccKanjiStrWidth(msgStr[i], 1) / 2, iy + 12 + i * 21);
#else
                            SetKanjiKt(kanji[i], 2);

                            kanji[i]->SetDrawPos(256 - ccKanjiStrWidth(msgStr[i], 2) / 2, iy + 12 + i * 21);
#endif
                        }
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
            window->SetPos(256.0f, 92.0f + y);
        }
        else {
            window->SetPos(256.0f, y - 20.0f);
        }
        window->DispPageCursol(0);
    }
    else if (cursol == 3) {
        if (windowAlpha) {
            if (type == 5) {
                window->SetPos(256.0f, 108.0f + y);
            }
            else {
                window->SetPos(256.0f, y - 4.0f);
            }
            window->DispPageCursol(1);
        }
    }
    else if (cursol == 4) {
        window->SetColor(7);
        window->SetAlpha(kanjiAlpha);
        window->DispSelectCursol(22.0f + x, (16.0f + y) + (select + 2) * 21, 0x1A, select, kanjiAlpha, 3);
    }
    else {
        window->InitCursol(0);
    }

#ifdef VERSION_PAL
    for (slong n = 0; n < buttonIconNum; n++) {
        ccButtonIcon* icon = &buttonIcon[(int)n];

        if (icon->disp) {
            window->SetAlpha(kanjiAlpha);
            window->SetDrawPos(icon->x, icon->y);
            window->DispButton(icon->button);
        }
        icon->disp = 0;
    }
    buttonIconFlag = 0;
#endif

    window->SendPacket();
}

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

#if defined(VERSION_US) || defined(VERSION_KR)
// FAKEMATCH: opt_lifetimes splits sp's loop web above IRO CSE temp i*4 (flips $s2/$s3)
#pragma opt_lifetimes on
#endif
void ccMessage::SetMsg(ccMsgData* m, char* n)
{
    signed short clm;
    int i;
#ifndef VERSION_JP
    char** sp;
#endif
    strCnt = 0;
    if (m->emode & 0x100) {
        clm = -1;
        strLine = 4;
    }
    else {
        clm = 0;
        if (n || m->str[0]) {
            strLine = 1;
        }
        else {
            strLine = 0;
        }
    }

    data = m;
    msg.emode = m->emode;
    msg.chain = m->chain;
#ifdef VERSION_JP
    name = n;
#else
    sp = &name;
    *sp = n;
#endif
    for (i = 0; i < 4; i++) {
        if (m->str[i]) {
#ifndef VERSION_JP
            sp = &m->str[i];
#endif
            sf[i] = ccKanjiStrlen(m->str[i]);
            strClm[i] = clm;

#ifdef VERSION_JP
            if (sf[i] < 37) {
                CopyMessageString(this, i, m->str[i]);
            }
#else
            if (sf[i] < 73) {
                CopyMessageString(this, i, *sp);
            }
#endif
            else {
                sf[i] = 0;
                msg.str[i] = 0;
            }
        }
        else if (i == 0 && name) {
            sf[i] = ccKanjiStrlen(name);
            strClm[i] = -1;

#ifdef VERSION_JP
            if (sf[i] < 37) {
                CopyMessageString(this, i, name);
            }
#else
            if (sf[i] < 73) {
                CopyMessageString(this, i, name);
            }
#endif
            else {
                sf[i] = 0;
                msg.str[i] = 0;
            }
        }
        else {
            sf[i] = 0;
            strClm[i] = 0;
            msg.str[i] = 0;
        }
    }

    cursol = 0;
}

#if defined(VERSION_US) || defined(VERSION_KR)
#pragma opt_lifetimes reset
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

        SetDispPos(39.0f, 328.0f);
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

        SetDispPos(39.0f, 328.0f);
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
    }
    else {
        clm = 0;
        if (n || *m->str) {
            strLine = 1;
        }
        else {
            strLine = 0;
        }
    }

    data = m;
    msg.emode = m->emode;
    msg.chain = 0;
    if (name = n) {
        sf[0] = ccKanjiStrlen(name);
        strClm[0] = -1;

#ifdef VERSION_JP
        if (sf[0] < 37) {
            CopyMessageString(this, 0, name);
        }
#else
        if (sf[0] < 73) {
            CopyMessageString(this, 0, name);
        }
#endif
        else {
            sf[0] = 0;
            msg.str[0] = 0;
        }
    }
    else {
        sf[0] = 0;
        strClm[0] = 0;
        msg.str[0] = 0;
    }

    for (i = 1; i < 4; i++) {
        str = ccKanjiStrSeparate(m->str, i - 1);
        if (*str) {
            sf[i] = ccKanjiStrlen(str);
            strClm[i] = clm;

#ifdef VERSION_JP
            if (sf[i] < 37) {
                CopyMessageString(this, i, str);
            }
#else
            if (sf[i] < 73) {
                CopyMessageString(this, i, str);
            }
#endif
            else {
                sf[i] = 0;
                msg.str[i] = 0;
            }
        }
        else {
            sf[i] = 0;
            strClm[i] = 0;
            msg.str[i] = 0;
        }
    }

    cursol = 0;
}

static const ccEvMsgData errorData = {
    0x100,
#ifdef VERSION_JP
    "#RＥＲＲＯＲ#W",
    "#Rメッセージデータがありません#W",
#else
    "#R\x82\x64\x82\x71\x82\x71\x82\x6E\x82\x71#W",
    "#R\x83\x81\x83\x62\x83\x5A\x81\x5B\x83\x57\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1#W",
#endif
};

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

    SetDispPos(39.0f, 328.0f);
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

    SetDispPos(39.0f, 328.0f);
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
                }
                else {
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
            }
            else {
                ccEvVoiceStop();
                waitCloseCnt = 2;
            }
        }
        else if (strLine >= 4) {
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
    }
    else {
        SetMsg(m, n);
    }
    mode = 8;
    SetDispPos(39.0f, 328.0f);
}

void ccMessage::DispMsg(ccEvMsgData* m, char* n)
{
    if (mode != 9) {
        Open(m, n, -1, -1);
    }
    else {
        SetMsg(m, n);
    }
    mode = 8;
    SetDispPos(39.0f, 328.0f);
}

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
            CopyMessageString(this, i, mc[i]);
            ln = i + 1;
        }
        else {
            sf[i] = 0;
            msg.str[i] = 0;
        }
    }
}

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
    SetDispPos(39.0f, 240.0f);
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
    SetDispPos(39.0f, 240.0f);
}

void ccMessage::DispInfo(char* m0, char* m1, char* m2, char* m3)
{
    char* mc[4];
    if (mode != 9) {
        OpenInfo(m0, m1, m2, m3, -1, -1);
    }
    else {
        mc[0] = m0;
        mc[1] = m1;
        mc[2] = m2;
        mc[3] = m3;
        SetInfo(mc);
    }
    mode = 8;
    SetDispPos(39.0f, 240.0f);
}

ccChatMsg* ccChat;

ccChatMsg::ccChatMsg()
{
    window = new ccSprite;
    window->SetPrim(0x30, 0);
    window->SetTexelSize(14, 16);
    window->SetTexPos(0, 0x150, 4);
    window->SetAlpha(0x60);
    int i;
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

#ifndef VERSION_JP
template <class T> static inline ccCharBaseParam* BaseOf(T* c)
{
    return c->base;
}
#endif

void ccChatMsg::Disp(int t)
{
    sceVu0IVECTOR hv;
    sceVu0FVECTOR pos;
    unsigned int df;
    sceVu0CopyVector(pos, FZeroVector);

    window->SetDrawLayer(layer);

    df = 0;
    for (int i = 0; i < 4; i++) {
        if (cf[i] > 0) {
            if (!t) {
                cf[i]--;
            }
        }
        if (cf[i] > 0) {
            if (ccCheckTarget(chatChar[i])) {
#ifdef VERSION_JP
                pos[2] = 0.9f * chatChar[i]->base->height;
#else
                pos[2] = 0.9f * BaseOf(chatChar[i])->height;
#endif
                if (ccCalcTagPosChar(chatChar[i], hv, pos, 0)) {
#ifdef VERSION_JP
                    scope[i][0] = hv[0] - cn[i] * 14 / 3;
                    scope[i][1] = hv[1] - 16;
                    scope[i][2] = cn[i] * 14;
#else
                    scope[i][0] = hv[0] - cn[i] / 3;
                    scope[i][1] = hv[1] - 16;
                    scope[i][2] = cn[i];
#endif

                    df |= 1 << i;
                }

#ifdef VERSION_PAL
                if (BaseOf(chatChar[i])->type == 0x1000000 || BaseOf(chatChar[i])->type == 0x2000000 || BaseOf(chatChar[i])->type == 0x4000000) {
                    scope[i][1] -= 7;
                }
#endif
            }
            else {
                cf[i] = 0;
            }
        }
    }

    CheckScope();

    for (int i = 0, col, a; i < 4; i++) {
        if (df & (1 << i)) {
#ifdef VERSION_JP
            col = 1;
#endif
            if (chatChar[i] == ccPartyManager.GetMemberChar(0)) {
                col = 0x12;
            }

#ifndef VERSION_JP
            else {
                col = 1;
            }
#endif

            a = 72;
            if (cf[i] < 10) {
                a = cf[i] * 72 / 10;
            }
            DrawWindow(scope[i][0], scope[i][1], cn[i], col, a);

            chat[i]->SetDrawLayer(layer);
            chat[i]->SetDrawPos(scope[i][0], scope[i][1]);
            chat[i]->SetColor(7);
            chat[i]->SetAlpha(a * 128 / 72);

            chat[i]->Disp(data[i], -1, 1.0f, 1.0f);
        }
    }
    window->SendPacket();
}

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

                scope[i][1] = y0;
            }
            if (y0 < ymin) {
                ymin = y0;
            }
            if (ymax < y1) {
                ymax = y1;
            }
        }
    }
}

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

#ifdef VERSION_JP
                cn[i] = ccKanjiStrlen(m);
#else
                cn[i] = ccKanjiStrWidth(m, 0);
#endif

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
    window->SetColor(col);
    window->SetAlpha(a);

    window->SetDrawSize(14.0f, 16.0f);
    window->SetDrawPos(h - 14, v - 8);
    window->MakePacket(0, 1);

#ifdef VERSION_JP
    window->SetDrawSize(n * 14, 16.0f);
#else
    window->SetDrawSize(n, 16.0f);
#endif
    window->SetDrawPos(h, v - 8);
    window->MakePacket(1, 1);

    window->SetDrawSize(14.0f, 16.0f);
#ifdef VERSION_JP
    window->SetDrawPos(h + n * 14, v - 8);
#else
    window->SetDrawPos(h + n, v - 8);
#endif
    window->MakePacket(2, 1);

    window->SetDrawSize(14.0f, 16.0f);
    window->SetDrawPos(h - 14, v + 8);
    window->MakePacket(8, 1);

#ifdef VERSION_JP
    window->SetDrawSize(n * 14, 16.0f);
#else
    window->SetDrawSize(n, 16.0f);
#endif
    window->SetDrawPos(h, v + 8);
    window->MakePacket(9, 1);

    window->SetDrawSize(14.0f, 16.0f);
#ifdef VERSION_JP
    window->SetDrawPos(h + n * 14, v + 8);
#else
    window->SetDrawPos(h + n, v + 8);
#endif
    window->MakePacket(10, 1);

    window->SetDrawSize(14.0f, 16.0f);
#ifdef VERSION_JP
    window->SetDrawPos(h + n * 14 / 3, v + 24);
#else
    window->SetDrawPos(h + n / 3, v + 24);
#endif
    window->MakePacket(7, 1);
}
