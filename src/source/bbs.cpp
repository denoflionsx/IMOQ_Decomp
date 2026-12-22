#line 2 "D:\\usr\\RpgUS\\prog\\source\\bbs.cpp"
#include "string.h"
#include "source/bbs.h"
#include "source/bbsmsg.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/sndlib.h"
#include "source/toppage.h"
#include "system/libccs.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"

static inline void SetScaleI(ccSprite* s, float w, int h)
{
    s->sx = w;
    s->sy = h;
}

static inline void SetPosFI(ccSprite* s, float x, int y)
{
    s->dx = x;
    s->dy = y;
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
static inline int BbsFlagLocal(int th, int msg)
{
    return saveData->bbsList[th][msg];
}
static inline int BbsFlagSD(ccSaveData* sd, int th, int msg)
{
    return sd->bbsList[th][msg];
}
#endif

static inline void SetBbsFlag(int th, int msg, int v)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    saveData->bbsList[th][msg] = v;
#else
    SaveOf()->bbsList[th][msg] = v;
#endif
}

static inline void BlinkMark(ccScrollMark* m, float y)
{
    ccSprite* mk;

    if (m->m_blinkFlag) {
        mk = m->m_setMask;
        if (mk) {
            mk->SetTexPos(0, 64, 1);
            mk->SetTexelSize(16, 16);
            mk->SetDrawSize(16.0f, 16.0f);
            mk->SetDrawPos(240.0f, y);
            mk->MakePacket(0, 1);
        }
    }

    if (m->m_count++ > m->m_blinkInterval) {
        m->m_blinkFlag ^= 1;
        m->m_count = 0;
    }
}

static int ccStrRangeCopy(char* pDst, const char* pSrc, int nbegin, int nsize)
{
    int buffindex;
    int i;
    int nstart;
    int nlast;

    nstart = nbegin * 2;
    nlast = nstart + nsize * 2;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    buffindex = 0;
    for (i = nstart; i < nlast;) {
#ifdef VERSION_KR
        if (pSrc[i] == 0 || (pSrc[i] == '\\' && pSrc[i + 1] == '0')) {
            break;
        }
#else
        if (!pSrc[i]) {
            break;
        }
#endif

        pDst[buffindex] = pSrc[i];
        buffindex++;
        if (pSrc[i] == '#' && i < nlast - 1) {
            switch (pSrc[i + 1]) {
            case 'R':
            case 'G':
            case 'B':
            case 'Y':
            case 'W':

                pDst[buffindex] = pSrc[i + 1];
                buffindex++;
                i += 2;
                nlast += 2;
                break;
            default:
                i++;
                break;
            }
        }
        else {
            i++;
        }
    }
#else
    for (buffindex = 0; nstart < nlast;) {
        if (!pSrc[nstart]) {
            break;
        }

        pDst[buffindex] = pSrc[nstart];
        buffindex++;
        if (pSrc[nstart] == '#' && nstart < nlast - 1) {
            switch (pSrc[nstart + 1]) {
            case 'R':
            case 'G':
            case 'B':
            case 'Y':
            case 'W':

                pDst[buffindex] = pSrc[nstart + 1];
                buffindex++;
                nstart += 2;
                nlast += 2;
                break;
            default:
                nstart++;
                break;
            }
        }
        else {
            nstart++;
        }
    }
#endif
    pDst[buffindex] = 0;
    return buffindex;
}

ccThBBSCtrl::ccThBBSCtrl()
{
    m_initialized = 0;
}

ccThBBSCtrl::~ccThBBSCtrl()
{
    Release();
}

void ccThBBSCtrl::Init(ccThToppageCtrl* tc)
{
    ccStream* lpStrm;
    int i;
    Release();

#ifdef VERSION_PAL
    lpStrm = ccStream::GetCCSAdrs("xdttopen0" LANGUAGE_SUFFIX);
#else
    lpStrm = ccStream::GetCCSAdrs("xdttopen0");
#endif

    m_lpToppage = tc;

    m_ThreadPage.index = 0;
    m_MsgPage.index = 0;

    m_ThreadPage.m_sb.Init(62, 329, 18);
    m_MsgPage.m_sbHigh.Init(62, 133, 7);
    m_MsgPage.m_sbLow.Init(225, 165, 10);
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 0, 1, 0, 1, 0, 1)
#endif

    m_lpLayer = new ccLayer(127, 0);
    SetFrameOf(m_lpLayer, 0.0f, 0.0f, 512.0f, 448.0f, 256.0f, 224.0f, 1.0f, 0.85714287f);

    m_maskBbs = new ccMask(0x60, 0);
    m_maskBbs->SetDrawLayer(m_lpLayer);
#ifdef VERSION_PAL
    m_maskBbs->SetTex("xdttopen0" LANGUAGE_SUFFIX, "TEX_xdtbbsp1", 1);
#else
    m_maskBbs->SetTex("xdttopen0", "TEX_xdtbbsp1", 1);
#endif

    for (i = 0; i < 18; i++) {
        m_ThreadPage.m_kanjiTbl[i] = new ccKanji;
        m_ThreadPage.m_kanjiTbl[i]->SetDrawLayer(m_lpLayer);
    }

    for (i = 0; i < 7; i++) {
        m_MsgPage.m_kTitleTbl[i] = new ccKanji;
        m_MsgPage.m_kTitleTbl[i]->SetDrawLayer(m_lpLayer);
    }

    for (i = 0; i < 10; i++) {
        m_MsgPage.m_kMsgTbl[i] = new ccKanji;
        m_MsgPage.m_kMsgTbl[i]->SetDrawLayer(m_lpLayer);
        m_MsgPage.m_kMsgTbl[i]->SetPrim(0x20, 0);
    }

    m_MsgPage.m_kThread.layer = m_lpLayer;

    m_MsgPage.m_kNoMsg.layer = m_lpLayer;

    m_ThreadPage.m_Anm.SetAnm(lpStrm, "ANM_xdtbbsa1", 0);
    m_ThreadPage.m_Anm.AnimateForward();
    m_MsgPage.m_Anm.SetAnm(lpStrm, "ANM_xdtbbsa0", 0);
    m_MsgPage.m_Anm.AnimateForward();

    m_iDrawState = 0;

#ifdef VERSION_JP
    for (i = 0; i < 58; i++) {
        m_ThreadTbl[i] = 0;
    }
#else
    for (i = 0; i < 63; i++) {
        m_ThreadTbl[i] = 0;
    }
#endif
    _CreateReadTable();

    InitWritingMsgPage();

    m_scrollMark.m_setMask = m_maskBbs;
#ifdef VERSION_PAL
    m_scrollMark.m_blinkInterval = 20;
#else
    m_scrollMark.m_blinkInterval = 30;
#endif
    m_scrollMark.m_count = 0;

    m_exit = 0;

    m_initialized = 1;
}

void ccThBBSCtrl::Release()
{
    int i;

    if (m_initialized) {
        delete m_maskBbs;
        m_maskBbs = 0;
        delete m_lpLayer;
        m_lpLayer = 0;

        for (i = 0; i < m_thNum; i++) {
            delete m_ThreadTbl[i];
            m_ThreadTbl[i] = 0;
        }

        for (i = 0; i < 18; i++) {
            delete m_ThreadPage.m_kanjiTbl[i];
            m_ThreadPage.m_kanjiTbl[i] = 0;
        }

        for (i = 0; i < 7; i++) {
            delete m_MsgPage.m_kTitleTbl[i];
            m_MsgPage.m_kTitleTbl[i] = 0;
        }

        for (i = 0; i < 10; i++) {
            delete m_MsgPage.m_kMsgTbl[i];
            m_MsgPage.m_kMsgTbl[i] = 0;
        }
    }

    m_scrollMark.m_setMask = 0;

    m_initialized = 0;
}

void ccThBBSCtrl::_CreateReadTable()
{
    int i;
    int k;
    ccBBSThreadList* thTbl;
    thTbl = CheckThreadData();

    m_thNum = 0;

#ifdef VERSION_JP
    for (i = 0; i < 58; i++) {
        for (k = 0; k < thTbl[i].msgNum; k++) {
            if (BbsFlag(i, k)) {
                m_ThreadTbl[m_thNum] = new ccBBSThreadObj;
                m_ThreadTbl[m_thNum]->Init(&thTbl[i], i);
                m_thNum++;

                break;
            }
        }
    }
#elif defined(VERSION_US)
    for (i = 0; i < 63; i++) {
        for (k = 0; k < thTbl[i].msgNum; k++) {
            if (BbsFlag(i, k)) {
                m_ThreadTbl[m_thNum] = new ccBBSThreadObj;
                m_ThreadTbl[m_thNum]->Init(&thTbl[i], i);
                m_thNum++;

                break;
            }
        }
    }
#else
    for (i = 0; i < 63; i++) {
        for (k = 0; k < thTbl[i].msgNum; k++) {
            if (BbsFlagLocal(i, k)) {
                m_ThreadTbl[m_thNum] = new ccBBSThreadObj;
                m_ThreadTbl[m_thNum]->Init(&thTbl[i], i);
                m_thNum++;

                break;
            }
        }
    }
#endif
}

ccBBSThreadList* ccThBBSCtrl::CheckThreadData()
{
    if (SaveOf()->parodyFlag) {
        return bbsThreadTblP;
    }
    return bbsThreadTbl;
}

int ccThBBSCtrl::CheckNewMessage()
{
#ifndef VERSION_JP
    ccBBSThreadList* thList;
#endif
    int i;
    int k;

#ifdef VERSION_JP
    for (i = 0; i < 128; i++) {
        for (k = 0; k < 48; k++) {
            if (saveData->bbsList[i][k] == 1) {
                return 1;
            }
        }
    }
#else
    thList = CheckThreadData();

    for (i = 0; i < 63; i++) {
        for (k = 0; k < thList[i].msgNum; k++) {
            if (saveData->bbsList[i][k] == 1) {
                return 1;
            }
        }
    }
#endif

    return 0;
}

void ccThBBSCtrl::DrawBBS()
{
    switch (m_iDrawState) {
    case 0:
        DrawThreadPage();
        break;
    case 1:
        DrawMessagePage();
        break;
    case 2:
        DrawWritingMsgPage();
        break;
    case 3:
        m_exit = 1;
        return;
    }

    m_maskBbs->SendPacket();
}

static inline ccBBSThreadObj* FindThread(ccThBBSCtrl* c, int index)
{
    int i;

    for (i = 0; i < c->m_thNum; i++) {
        if (index == c->m_ThreadTbl[i]->m_logicalindex) {
            return c->m_ThreadTbl[i];
        }
    }

    return 0;
}

static inline ccBBSMsgObj* FindMsg(ccBBSThreadObj* t, int index)
{
    int i;

    for (i = 0; i < t->m_maxVisibles; i++) {
        if (index == t->m_msgTbl[i]->m_logicalindex) {
            return t->m_msgTbl[i];
        }
    }

    return 0;
}

void ccThBBSCtrl::InitWritingMsgPage()
{
    int thIndex;
    int msgIndex;
    ccBBSThreadObj* pth;
    ccBBSMsgObj* pmsg;
    thIndex = -1;
    msgIndex = -1;

    m_WriteMsgPage.thObj = 0;
    m_WriteMsgPage.msgObj = 0;
    m_WriteMsgPage.thIndex = -1;
    m_WriteMsgPage.msgIndex = -1;
    m_WriteMsgPage.frameCnt = 0;
    m_WriteMsgPage.lineIndex = 3;
    m_WriteMsgPage.strCnt = 0;
    m_WriteMsgPage.noColLength = -1;
    m_WriteMsgPage.bDrawEnd = 0;
    m_WriteMsgPage.startLine = 0;
    m_WriteMsgPage.bWrite = 0;

    saveData->CheckWriteBbs(thIndex, msgIndex);

    if (thIndex == -1) {
        InitThreadPage();
    }
    else {
        pth = FindThread(this, thIndex);

        pmsg = FindMsg(pth, msgIndex);

        m_WriteMsgPage.thObj = pth;
        m_WriteMsgPage.msgObj = pmsg;
        m_WriteMsgPage.thIndex = thIndex;
        m_WriteMsgPage.msgIndex = msgIndex;
        m_WriteMsgPage.noColLength = pmsg->GetLineLengthNoColor(0);
        m_WriteMsgPage.bWrite = 1;

        m_iDrawState = 2;
    }
}

void ccThBBSCtrl::DrawWritingMsgPage()
{
    int x;
    int y;
    int my;
    int line;
    int start;
    int last;
    int nkanji;
    ccBBSMsgObj* pmsg;
    int frameCnt;
    int strCnt;
    int lineIndex;
    int noColLength;
    int bDrawEnd;
    int dateX;
    int dateY;
#ifdef VERSION_PAL
    int dateW;
    int right;
#endif
    int rmax;
    ccKanji* kanjiTmp;
    int maxline;
    int copySize;
    char strbuff[128];
    char* sentence;
    my = 216;

    pmsg = m_WriteMsgPage.msgObj;

    m_MsgPage.m_Anm.Draw();
    x = 100;
    y = 100;
    m_WriteMsgPage.kNewMsg.SetDrawPos(x, y);
#ifdef VERSION_JP
    m_WriteMsgPage.kNewMsg.Disp("新規入力画面", -1, 1.0f, 1.0f);
#else
    m_WriteMsgPage.kNewMsg.Disp("\x90\x56\x8B\x4B\x93\xFC\x97\xCD\x89\xE6\x96\xCA", -1, 1.0f, 1.0f);
#endif

    frameCnt = m_WriteMsgPage.frameCnt;
    strCnt = m_WriteMsgPage.strCnt;
    lineIndex = m_WriteMsgPage.lineIndex;
    noColLength = m_WriteMsgPage.noColLength;
    bDrawEnd = m_WriteMsgPage.bDrawEnd;
    start = m_WriteMsgPage.startLine;

    if (lineIndex < start) {
        start = lineIndex;
    }
    if (!bDrawEnd && start + 9 < lineIndex) {
        start++;
    }
    last = lineIndex;
    if (start + 10 < lineIndex) {
        last = start + 10;
    }

    if (!start) {
#ifdef VERSION_JP
        dateX = strlen(pmsg->m_msgList->title) / 2 * 14 + 54;
#elif defined(VERSION_PAL)
        dateX = ccKanjiStrWidth(pmsg->m_msgList->title, 1) + 54;
#else
        dateX = strlen(pmsg->m_msgList->title) * 8 + 54;
#endif
        dateY = 216;
#ifdef VERSION_PAL
        dateW = 64;

        // Keep the date inside the window
        if (dateX > 463) {
            dateX = 999;
        }
        else {
            right = dateX + 64;
            if (right > 463) {
                right = 463;
                dateW = right - dateX;
            }
        }
#endif

        m_maskBbs->SetTexPos(32, pmsg->m_msgList->dateindex << 4, 1);
#ifdef VERSION_PAL
        m_maskBbs->SetTexelSize(dateW, 16);
        m_maskBbs->SetDrawSize(dateW, 16.0f);
#else
        m_maskBbs->SetTexelSize(64, 16);
        m_maskBbs->SetDrawSize(64.0f, 16.0f);
#endif
        m_maskBbs->SetDrawPos(dateX, dateY);
        m_maskBbs->MakePacket(0, 1);
    }

    rmax = pmsg->m_msgList->maxLines + 3;
    m_MsgPage.m_sbLow.SetRange(0, rmax);
    m_MsgPage.m_sbLow.SetPos(start);
    m_maskBbs->SetTexPos(16, 16, 1);
    m_maskBbs->SetTexelSize(8, 5);
    SetScaleI(m_maskBbs, 5.0f, m_MsgPage.m_sbLow.m_bLength);
    m_maskBbs->SetDrawPos(472.0f, m_MsgPage.m_sbLow.m_bPos + 225);
    m_maskBbs->MakePacket(0, 1);

    for (nkanji = 0, line = start; line < last; line++, my += 18) {
        if (pmsg->m_sentenceTbl[line]) {
            kanjiTmp = m_MsgPage.m_kMsgTbl[nkanji++];
            kanjiTmp->SetDrawPos(40.0f, my);
            kanjiTmp->Disp(pmsg->m_sentenceTbl[line], -1, 1.0f, 1.0f);
        }
    }

    maxline = pmsg->m_msgList->maxLines + 3;

    if (lineIndex < maxline) {
        sentence = pmsg->m_sentenceTbl[lineIndex];
        if (sentence) {
            ccStrRangeCopy(strbuff, sentence, 0, strCnt);
            kanjiTmp = m_MsgPage.m_kMsgTbl[nkanji];
            kanjiTmp->SetDrawPos(40.0f, my);
            kanjiTmp->Disp(strbuff, -1, 1.0f, 1.0f);
        }
    }

    frameCnt++;
    if (frameCnt > 5) {
        strCnt++;
        frameCnt = 0;
    }
    if (noColLength >> 1 < strCnt) {
        lineIndex++;
        noColLength = -1;
        if (lineIndex < pmsg->m_msgList->maxLines + 3) {
            noColLength = pmsg->GetLineLengthNoColor(lineIndex - 3);
        }
        strCnt = 0;
    }
    if (pmsg->m_msgList->maxLines + 2 < lineIndex) {
        bDrawEnd = 1;
        lineIndex = pmsg->m_msgList->maxLines + 3;
    }

#ifdef VERSION_JP
    if (ccSys->pad[0].push & saveData->assignPADok) {
#else
    if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
#endif
        if (bDrawEnd) {
            ExitWritingMsgPage();
        }
        else {
            lineIndex = pmsg->m_msgList->maxLines + 3;
        }
    }

    m_WriteMsgPage.frameCnt = frameCnt;
    m_WriteMsgPage.strCnt = strCnt;
    m_WriteMsgPage.lineIndex = lineIndex;
    m_WriteMsgPage.noColLength = noColLength;
    m_WriteMsgPage.bDrawEnd = bDrawEnd;
    m_WriteMsgPage.startLine = start;
}

void ccThBBSCtrl::ExitWritingMsgPage()
{
    int index;
    ccBBSThreadObj* pth;
    ccBBSMsgObj* pmsg;

    SetBbsFlag(m_WriteMsgPage.thIndex, m_WriteMsgPage.msgIndex, 3);

    InitMessagePage();

    for (index = 0; index < m_thNum; index++) {
        pth = m_ThreadTbl[index];
        if (m_WriteMsgPage.thIndex == pth->GetLogicalIndex()) {
            break;
        }
    }
    m_ThreadPage.index = index;

    for (index = 0; index < pth->m_maxVisibles; index++) {
        pmsg = pth->m_msgTbl[index];
        if (m_WriteMsgPage.msgIndex == pmsg->GetLogicalIndex()) {
            break;
        }
    }
    m_MsgPage.index = index;
}

void ccThBBSCtrl::InitThreadPage()
{
    int i;
    if (m_WriteMsgPage.bWrite) {
        InitWritingMsgPage();
        m_WriteMsgPage.bWrite = 0;
    }
    else {
        m_iDrawState = 0;

        for (i = 0; i < m_thNum; i++) {
            m_ThreadTbl[i]->m_read = m_ThreadTbl[i]->BbsCheck();
        }
    }
}

void ccThBBSCtrl::DrawThreadPage()
{
    int i;
    int startLine;
    int maxLine;
    int y;
    ccKanji* kanjiTmp;
    m_ThreadPage.m_Anm.Draw();

    if (!m_thNum) {
#ifdef VERSION_JP
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            ccSeOn(7);
            m_iDrawState = 3;
        }
#else
        if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
            ccSeOn(7);
            m_iDrawState = 3;
        }
#endif
        return;
    }

    y = 65;

    startLine = m_ThreadPage.startLine;
    if (m_ThreadPage.index < startLine) {
        startLine = m_ThreadPage.index;
    }
    if (m_ThreadPage.index >= startLine + 18) {
        startLine = m_ThreadPage.index - 17;
    }
    m_ThreadPage.startLine = startLine;

    maxLine = startLine + 18;
    if (m_thNum < maxLine) {
        maxLine = m_thNum;
    }

    m_ThreadPage.m_kanjiTbl[m_ThreadPage.index - startLine]->SetColor(4);

    for (i = startLine; i < maxLine; i++, y += 18) {
        if (m_ThreadTbl[i]->BbsCheck() == 1) {
            m_maskBbs->SetTexPos(0, 0, 1);
            m_maskBbs->SetSize(32, 16);
            SetPosFI(m_maskBbs, 50.0f, y);
            m_maskBbs->MakePacket(0, 1);
        }

        kanjiTmp = m_ThreadPage.m_kanjiTbl[i - startLine];
        kanjiTmp->SetDrawPos(100.0f, y);
        kanjiTmp->Disp(m_ThreadTbl[i]->m_thList->title, -1, 1.0f, 1.0f);
        kanjiTmp->SetColor(7);
    }

    m_ThreadPage.m_sb.SetRange(0, m_thNum);
    m_ThreadPage.m_sb.SetPos(m_ThreadPage.startLine);
    m_maskBbs->SetTexPos(16, 16, 1);
    m_maskBbs->SetTexelSize(8, 5);
    SetScaleI(m_maskBbs, 5.0f, m_ThreadPage.m_sb.m_bLength);
    SetPosFI(m_maskBbs, 472.0f, m_ThreadPage.m_sb.m_bPos + 62);
    m_maskBbs->MakePacket(0, 1);

    if (m_thNum - maxLine > 0) {
        BlinkMark(&m_scrollMark, 390.0f);
    }

#ifdef VERSION_JP
    if (ccSys->pad[0].push & saveData->assignPADok) {
        ccSeOn(4);
        InitMessagePage();
        return;
    }

    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        ccSeOn(7);
        m_iDrawState = 3;
        return;
    }
#else
    if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
        ccSeOn(4);
        InitMessagePage();
        return;
    }

    if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
        ccSeOn(7);
        m_iDrawState = 3;
        return;
    }
#endif

    if (ccIsKeyRepeat(0x1000, 6)) {
        ccSeOn(6);
        m_ThreadPage.index--;
        if (m_ThreadPage.index < 0) {
            m_ThreadPage.index = m_thNum - 1;
        }
    }
    if (ccIsKeyRepeat(0x4000, 6)) {
        ccSeOn(6);
        m_ThreadPage.index++;
        if (m_ThreadPage.index > m_thNum - 1) {
            m_ThreadPage.index = 0;
        }
    }
}

void ccThBBSCtrl::InitMessagePage()
{
    m_iDrawState = 1;
}

void ccThBBSCtrl::DrawMessagePage()
{
    int i;
    int tx;
    int ty;
    int vlx;
    int vly;
#ifdef VERSION_KR
    int mx;
    int dateY;
    int dateX;
#elif defined(VERSION_PAL)
    int dateY;
    int dateX;
#else
    int mx;
#endif
    int my;
#ifdef VERSION_PAL
    int dateW;
    int dateH;
    int right;
#elif defined(VERSION_US) || defined(VERSION_JP)
    int dateX;
    int dateY;
#endif
    ccBBSThreadObj* pth;
    ccBBSMsgObj* pmsg;
    int sbPos;
    int startLine;
    int maxLine;
    int extraLines;
    int y;
    ccKanji* kanjiTmp;
    int thLine;
    m_MsgPage.m_Anm.Draw();

#if defined(VERSION_KR) || defined(VERSION_PAL)
    my = 81;
#else
    dateY = 81;
#endif

    pth = m_ThreadTbl[m_ThreadPage.index];

    if (!pth->m_maxVisibles) {
        m_MsgPage.m_kNoMsg.SetDrawPos(151, 100);
        m_MsgPage.m_kNoMsg
#ifdef VERSION_JP
            .Disp("メッセージは一つもありません。", -1, 1.0f, 1.0f);
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            ccSeOn(7);
            m_MsgPage.msgLast = m_MsgPage.msgStart = m_MsgPage.iDrawState = m_MsgPage.index = m_MsgPage.thExtra = m_MsgPage.thStart = 0;
            InitThreadPage();
            return;
        }
#else
#ifdef VERSION_KR
            .Disp("\x83\x81\x83\x62\x83\x5A\x3F\x83\x57\x82\xCD\x88\xEA\x82\xC2\x82\xE0\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x42", -1, 1.0f, 1.0f);
#else
            .Disp("\x83\x81\x83\x62\x83\x5A\x81\x5B\x83\x57\x82\xCD\x88\xEA\x82\xC2\x82\xE0\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x42", -1, 1.0f, 1.0f);
#endif
        if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
            ccSeOn(7);
            m_MsgPage.msgLast = m_MsgPage.msgStart = m_MsgPage.iDrawState = m_MsgPage.index = m_MsgPage.thExtra = m_MsgPage.thStart = 0;
            InitThreadPage();
            return;
        }
#endif

        return;
    }

    sbPos = 0;
    if (m_MsgPage.thExtra) {
        sbPos = m_MsgPage.thStart + 1;
    }

    m_MsgPage.m_sbHigh.SetRange(0, pth->m_maxVisibles + 1);
    m_MsgPage.m_sbHigh.SetPos(sbPos);
    m_maskBbs->SetTexPos(16, 16, 1);
    m_maskBbs->SetTexelSize(8, 5);
    SetScaleI(m_maskBbs, 5.0f, m_MsgPage.m_sbHigh.m_bLength);
    SetPosFI(m_maskBbs, 472.0f, m_MsgPage.m_sbHigh.m_bPos + 62);
    m_maskBbs->MakePacket(0, 1);

    extraLines = m_MsgPage.thExtra;

    startLine = m_MsgPage.thStart;
    if (m_MsgPage.index < startLine) {
        startLine = m_MsgPage.index;
    }
    if (m_MsgPage.index >= extraLines + (startLine + 6)) {
        startLine = m_MsgPage.index - 6 - extraLines++;
        if (extraLines > 1) {
            extraLines = 1;
            startLine++;
        }
    }
    m_MsgPage.thStart = startLine;
    m_MsgPage.thExtra = extraLines;

    maxLine = extraLines + (startLine + 6);
    if (pth->m_maxVisibles < maxLine) {
        maxLine = pth->m_maxVisibles;
    }

    if (!extraLines) {
        m_MsgPage.m_kThread.SetDrawPos(80, 65);
        m_MsgPage.m_kThread.Disp(pth->m_thList->title, -1, 1.0f, 1.0f);
    }

    if (extraLines == 0 || extraLines == 1) {
        y = 16 - (extraLines << 4);
#if defined(VERSION_KR) || defined(VERSION_PAL)
        dateY = y + 65;
#else
        my = y + 65;
#endif

        m_maskBbs->SetTexPos(0, 16, 1);
        m_maskBbs->SetSize(16, 16);
#if defined(VERSION_KR) || defined(VERSION_PAL)
        m_maskBbs->SetDrawPos(80.0f, dateY);
#else
        m_maskBbs->SetDrawPos(80.0f, my);
#endif
        m_maskBbs->MakePacket(0, 1);

        if (!extraLines && pth->BbsCheck() == 1) {
            m_maskBbs->SetTexPos(0, 0, 1);
            m_maskBbs->SetSize(32, 16);
            m_maskBbs->SetPos(48.0f, 65.0f);
            m_maskBbs->MakePacket(0, 1);
        }
    }

    if (!extraLines) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        my = 97;
#else
        dateY = 97;
#endif
    }
    else if (extraLines > 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        my = 81;
#else
        dateY = 81;
#endif
    }

    kanjiTmp = m_MsgPage.m_kTitleTbl[m_MsgPage.index - startLine];
    kanjiTmp->SetColor(4);

    thLine = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    for (i = startLine; i < maxLine; i++, my += 16) {
        pmsg = pth->m_msgTbl[i];

        kanjiTmp = m_MsgPage.m_kTitleTbl[thLine++];
        kanjiTmp->SetDrawPos(112.0f, my);

        kanjiTmp->Disp(pmsg->m_msgList->title, -1, 1.0f, 1.0f);
        kanjiTmp->SetColor(7);

        if (BbsFlagSD(saveData, pth->GetLogicalIndex(), pmsg->GetLogicalIndex()) == 1) {
            m_maskBbs->SetTexPos(0, 0, 1);
            m_maskBbs->SetSize(32, 16);
            m_maskBbs->SetDrawPos(48.0f, my);
            m_maskBbs->MakePacket(0, 1);
        }

        if (i == pth->m_maxVisibles - 1) {
            m_maskBbs->SetTexPos(0, 48, 1);
            m_maskBbs->SetSize(16, 16);
            m_maskBbs->SetDrawPos(80.0f, my);
            m_maskBbs->MakePacket(0, 1);
        }
        else {
            m_maskBbs->SetTexPos(0, 32, 1);
            m_maskBbs->SetSize(16, 16);
            m_maskBbs->SetDrawPos(80.0f, my);
            m_maskBbs->MakePacket(0, 1);
        }

        m_maskBbs->SetTexPos(16, 32, 1);
        m_maskBbs->SetSize(16, 16);
        m_maskBbs->SetDrawPos(96.0f, my);
        m_maskBbs->MakePacket(0, 1);

#ifdef VERSION_KR
        dateX = strlen(pmsg->m_msgList->title) * 8 + 126;

        m_maskBbs->SetTexPos(32, pmsg->m_msgList->dateindex << 4, 1);
        m_maskBbs->SetTexelSize(64, 16);
        mx = 64.0f;
        m_maskBbs->SetDrawSize(mx, 16.0f);
#else
        dateX = ccKanjiStrWidth(pmsg->m_msgList->title, 0) + 126;
        dateW = 64;
        dateH = 16;
        if (dateX > 463) {
            dateX = 999;
        }
        else {
            right = dateX + 64;
            if (right > 463) {
                right = 463;
                dateW = right - dateX;
            }
        }

        m_maskBbs->SetTexPos(32, pmsg->m_msgList->dateindex << 4, 1);
        m_maskBbs->SetTexelSize(dateW, dateH);
        m_maskBbs->SetDrawSize(dateW, dateH);
#endif
        m_maskBbs->SetDrawPos(dateX, my);
        m_maskBbs->MakePacket(0, 1);
    }
#else
    for (; startLine < maxLine; startLine++, dateY += 16) {
        pmsg = pth->m_msgTbl[startLine];

        kanjiTmp = m_MsgPage.m_kTitleTbl[thLine++];
        kanjiTmp->SetDrawPos(112.0f, dateY);

        kanjiTmp->Disp(pmsg->m_msgList->title, -1, 1.0f, 1.0f);
        kanjiTmp->SetColor(7);

        if (BbsFlag(pth->m_logicalindex, pmsg->GetLogicalIndex()) == 1) {
            m_maskBbs->SetTexPos(0, 0, 1);
            m_maskBbs->SetSize(32, 16);
            m_maskBbs->SetDrawPos(48.0f, dateY);
            m_maskBbs->MakePacket(0, 1);
        }

        if (startLine == pth->m_maxVisibles - 1) {
            m_maskBbs->SetTexPos(0, 48, 1);
            m_maskBbs->SetSize(16, 16);
            m_maskBbs->SetDrawPos(80.0f, dateY);
            m_maskBbs->MakePacket(0, 1);
        }
        else {
            m_maskBbs->SetTexPos(0, 32, 1);
            m_maskBbs->SetSize(16, 16);
            m_maskBbs->SetDrawPos(80.0f, dateY);
            m_maskBbs->MakePacket(0, 1);
        }

        m_maskBbs->SetTexPos(16, 32, 1);
        m_maskBbs->SetSize(16, 16);
        m_maskBbs->SetDrawPos(96.0f, dateY);
        m_maskBbs->MakePacket(0, 1);

#ifdef VERSION_JP
        dateX = strlen(pmsg->m_msgList->title) / 2 * 14 + 126;
#else
        dateX = strlen(pmsg->m_msgList->title) * 8 + 126;
#endif

        m_maskBbs->SetTexPos(32, pmsg->m_msgList->dateindex << 4, 1);
        m_maskBbs->SetTexelSize(64, 16);
        mx = 64.0f;
        m_maskBbs->SetDrawSize(mx, 16.0f);
        m_maskBbs->SetDrawPos(dateX, dateY);
        m_maskBbs->MakePacket(0, 1);
    }
#endif

    switch (m_MsgPage.iDrawState) {
    case 0:

        if (pth->m_maxVisibles - maxLine > 0) {
            BlinkMark(&m_scrollMark, 195.0f);
        }
        SelectMessage();
        break;
    case 1:
        ShowMessage();
        break;
    }
}

void ccThBBSCtrl::SelectMessage()
{
    ccBBSThreadObj* pth;
    pth = m_ThreadTbl[m_ThreadPage.index];

    if (ccIsKeyRepeat(0x1000, 6)) {
        m_MsgPage.index--;
        ccSeOn(6);
    }
    if (ccIsKeyRepeat(0x4000, 6)) {
        m_MsgPage.index++;
        ccSeOn(6);
    }

    if (m_MsgPage.index < 0) {
        m_MsgPage.thExtra--;
        m_MsgPage.index = 0;
        if (m_MsgPage.thExtra == -1) {
            m_MsgPage.index = pth->m_maxVisibles - 1;
            if (m_MsgPage.thStart) {
                m_MsgPage.thExtra = 1;
            }
        }
    }
    if (m_MsgPage.index > pth->m_maxVisibles - 1) {
        m_MsgPage.index = 0;
        m_MsgPage.thExtra = 0;
    }

    if (m_MsgPage.thExtra < 0) {
        m_MsgPage.thExtra = 0;
    }
    if (m_MsgPage.thExtra > 1) {
        m_MsgPage.thExtra = 1;
    }

#ifdef VERSION_JP
    if (ccSys->pad[0].push & saveData->assignPADok) {
        m_MsgPage.iDrawState = 1;

        ccSeOn(4);
        return;
    }

    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        ccSeOn(7);
        m_MsgPage.thStart = 0;
        m_MsgPage.thExtra = 0;
        m_MsgPage.index = 0;
        m_MsgPage.iDrawState = 0;
        m_MsgPage.msgStart = 0;
        m_MsgPage.msgLast = 0;
        InitThreadPage();
    }
#else
    if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
        m_MsgPage.iDrawState = 1;

        ccSeOn(4);
        return;
    }

    if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
        ccSeOn(7);
        m_MsgPage.thStart = 0;
        m_MsgPage.thExtra = 0;
        m_MsgPage.index = 0;
        m_MsgPage.iDrawState = 0;
        m_MsgPage.msgStart = 0;
        m_MsgPage.msgLast = 0;
        InitThreadPage();
#ifndef VERSION_US
        return;
#endif
    }
#endif
}

void ccThBBSCtrl::ShowMessage()
{
    ccBBSThreadObj* pth;
    ccBBSMsgObj* pmsg;
    int i;
    int tx;
    int ty;
    int rmin;
    int rmax;
    int startLine;
    int lastLine;
    int msgLine;
    int my;
#ifdef VERSION_PAL
    int dateX;
    int dateW;
    int right;
#endif
    ccKanji* kanjiTmp;
    pth = m_ThreadTbl[m_ThreadPage.index];

    pmsg = pth->m_msgTbl[m_MsgPage.index];

#if defined(VERSION_KR) || defined(VERSION_PAL)
    int n1 = pmsg->m_msgList->maxLines;
    if (m_MsgPage.msgStart > n1 - 7) {
        m_MsgPage.msgStart = n1 - 7;
    }
#else
    if (m_MsgPage.msgStart > pmsg->m_msgList->maxLines - 7) {
        m_MsgPage.msgStart = pmsg->m_msgList->maxLines - 7;
    }
#endif
    if (m_MsgPage.msgStart < 0) {
        m_MsgPage.msgStart = 0;
    }
    m_MsgPage.msgLast = m_MsgPage.msgStart + 10;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int n2 = pmsg->m_msgList->maxLines;
    if (m_MsgPage.msgLast > n2 + 3) {
        m_MsgPage.msgLast = n2 + 3;
    }
#else
    if (m_MsgPage.msgLast > pmsg->m_msgList->maxLines + 3) {
        m_MsgPage.msgLast = pmsg->m_msgList->maxLines + 3;
    }
#endif

    rmin = 0;
    rmax = pmsg->m_msgList->maxLines + 3;
    m_MsgPage.m_sbLow.SetRange(rmin, rmax);
    m_MsgPage.m_sbLow.SetPos(m_MsgPage.msgStart);
    tx = 16;
    ty = 16;
    m_maskBbs->SetTexPos(tx, ty, 1);
    m_maskBbs->SetTexelSize(8, 5);
    SetScaleI(m_maskBbs, 5.0f, m_MsgPage.m_sbLow.m_bLength);
    m_maskBbs->SetDrawPos(472.0f, m_MsgPage.m_sbLow.m_bPos + 225);
    m_maskBbs->MakePacket(0, 1);

    if (pmsg->m_msgList->maxLines + 3 - m_MsgPage.msgLast > 0) {
        BlinkMark(&m_scrollMark, 395.0f);
    }

    if (!m_MsgPage.msgStart) {
#ifdef VERSION_PAL
        dateX = ccKanjiStrWidth(pmsg->m_msgList->title, 0) + 54;
        dateW = 64;
        if (dateX > 463) {
            dateX = 999;
        }
        else {
            right = dateX + 64;
            if (right > 463) {
                right = 463;
                dateW = right - dateX;
            }
        }
#endif
        m_maskBbs->SetTexPos(32, pmsg->m_msgList->dateindex << 4, 1);
#ifdef VERSION_JP
        m_maskBbs->SetTexelSize(64, 16);
        m_maskBbs->SetDrawSize(64.0f, 16.0f);

        m_maskBbs->SetDrawPos(strlen(pmsg->m_msgList->title) / 2 * 14 + 54, 216.0f);
#elif defined(VERSION_PAL)
        m_maskBbs->SetTexelSize(dateW, 16);
        m_maskBbs->SetDrawSize(dateW, 16.0f);

        m_maskBbs->SetDrawPos(dateX, 216.0f);
#else
        m_maskBbs->SetTexelSize(64, 16);
        m_maskBbs->SetDrawSize(64.0f, 16.0f);

        m_maskBbs->SetDrawPos(strlen(pmsg->m_msgList->title) * 8 + 54, 216.0f);
#endif

        m_maskBbs->MakePacket(0, 1);
    }

    my = 216;

    startLine = m_MsgPage.msgStart;
    lastLine = m_MsgPage.msgLast;
    msgLine = 0;

    for (i = startLine; i < lastLine; i++) {
        if (pmsg->m_sentenceTbl[i]) {
            kanjiTmp = m_MsgPage.m_kMsgTbl[msgLine];

#if defined(VERSION_JP) || defined(VERSION_KR)
            kanjiTmp->SetDrawPos(40.0f, my);
#else
            kanjiTmp->SetDrawPos(48.0f, my);
#endif

            kanjiTmp->Disp(pmsg->m_sentenceTbl[i], -1, 1.0f, 1.0f);

            msgLine++;
        }
        my += 18;
    }

    if (ccIsKeyRepeat(0x1000, 6)) {
        m_MsgPage.msgStart--;
        if (m_MsgPage.msgStart < 0) {
            m_MsgPage.msgStart = 0;
        }
    }
    if (ccIsKeyRepeat(0x4000, 6)) {
        m_MsgPage.msgStart++;
    }

#ifdef VERSION_JP
    if (ccSys->pad[0].push & saveData->assignPADcancel) {
#else
    if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
#endif
        ccSeOn(7);
        m_MsgPage.msgStart = 0;
        m_MsgPage.msgLast = 0;
        m_MsgPage.iDrawState = 0;
        pmsg->SetSaveState(3);
    }
}

ccBBSThreadObj::ccBBSThreadObj()
{
    int i;

    for (i = 0; i < 128; i++) {
        m_msgTbl[i] = 0;
    }
}

ccBBSThreadObj::~ccBBSThreadObj()
{
    int i;
    ccBBSMsgObj* p;

    for (i = 0; i < m_maxVisibles; i++) {
        p = m_msgTbl[i];

        if (p->m_read == 3) {
            SetBbsFlag(m_logicalindex, p->m_logicalindex, 3);
        }
        delete p;
        m_msgTbl[i] = 0;
    }
}

void ccBBSThreadObj::Init(ccBBSThreadList* th, int logic)
{
    m_thList = th;
    m_logicalindex = logic;

    CreateViewTbl();

    m_read = BbsCheck();
}

void ccBBSThreadObj::CreateViewTbl()
{
    int i;
    int state;

    ccBBSMsgObj* p;

    m_maxVisibles = 0;
    for (i = 0; i < 128; i++) {
        m_msgTbl[i] = 0;
    }

    for (i = 0; i < m_thList->msgNum; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        state = BbsFlagLocal(m_logicalindex, i);
#else
        state = BbsFlag(m_logicalindex, i);
#endif
        if (state) {
            if (state == 7) {
                state = 1;
            }
            p = new ccBBSMsgObj;
            p->Init(this, i, &m_thList->msgList[i], state);
            m_msgTbl[m_maxVisibles] = p;
            m_maxVisibles++;
        }
    }
}

int ccBBSThreadObj::BbsCheck()
{
    ccBBSMsgObj** tbl;
    int i;

    tbl = m_msgTbl;

    for (i = 0; i < m_maxVisibles; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (BbsFlagSD(saveData, GetLogicalIndex(), tbl[i]->GetLogicalIndex()) == 1) {
            return 1;
        }
#else
        if (BbsFlag(m_logicalindex, tbl[i]->GetLogicalIndex()) == 1) {
            return 1;
        }
#endif
    }

    return 3;
}

ccBBSMsgObj::ccBBSMsgObj()
{
    m_read = 0;
    m_lpParent = 0;
    m_lpTransName = 0;
    m_msgList = 0;
    m_MaxMsgTbl = 0;
    m_selectColorF = 7;
}

ccBBSMsgObj::~ccBBSMsgObj()
{
    delete[] m_lpTransName;
}

void ccBBSMsgObj::Init(ccBBSThreadObj* parent, int logic, ccBBSMsgList* list, int state)
{
    int i;
    int buffsize;
    m_lpParent = parent;
    m_logicalindex = logic;
    m_msgList = list;
    m_read = state;

    m_MaxMsgTbl = m_msgList->maxLines + 3;
    if (m_MaxMsgTbl > 10) {
        m_MaxMsgTbl = 10;
    }

#ifdef VERSION_JP
    buffsize = strlen(m_msgList->transname) + strlen("送信者名：") + 1;
    m_lpTransName = new char[buffsize];
    strcpy(m_lpTransName, "送信者名：");
#elif defined(VERSION_KR)
    buffsize = strlen(m_msgList->transname) + strlen("송신자：") + 1;
    m_lpTransName = new char[buffsize];
    strcpy(m_lpTransName, "송신자：");
#elif defined(VERSION_PAL)
    buffsize = strlen(m_msgList->transname) + strlen(LOCALIZED("Author: ", "Auteur : ", "Autor: ", "Autore: ", "Autor: ")) + 1;
    m_lpTransName = new char[buffsize];
    strcpy(m_lpTransName, LOCALIZED("Author: ", "Auteur : ", "Autor: ", "Autore: ", "Autor: "));
#else
    buffsize = strlen(m_msgList->transname) + strlen("Author: ") + 1;
    m_lpTransName = new char[buffsize];
    strcpy(m_lpTransName, "Author: ");
#endif
    strcat(m_lpTransName, m_msgList->transname);

    for (i = 0; i < 128; i++) {
        m_sentenceTbl[i] = 0;
    }
    m_sentenceTbl[0] = m_msgList->title;
    m_sentenceTbl[1] = m_lpTransName;
    m_sentenceTbl[2] = 0;

    if (m_lpParent->m_logicalindex == 0x1D && m_logicalindex == 1) {
        _SetupTimeIdolMessage();
    }
    else {
        for (i = 3; i < m_msgList->maxLines + 3; i++) {
            m_sentenceTbl[i] = GetLineText(i - 3);
        }
    }
}

void ccBBSMsgObj::_SetupTimeIdolMessage()
{
    int rank;
    int i;

    for (i = 3; i < m_msgList->maxLines + 3; i++) {
        m_sentenceTbl[i] = GetLineText(i - 3);
    }

    i = 7;
    for (rank = 0; rank < 5; rank++) {
        memset(m_timeRankTime[rank], 0, 61);
        memset(m_timeRankName[rank], 0, 61);

#if defined(VERSION_KR) || defined(VERSION_PAL)
#ifdef VERSION_KR
        strcpy(m_timeRankTime[rank], "타임　　");
        strcpy(m_timeRankName[rank], "ＰＣ　　");
#else
        strcpy(m_timeRankTime[rank], LOCALIZED("Time:   ", "Temps : ", "Zeit: ", "Tempo: ", "Tiempo: "));
        strcpy(m_timeRankName[rank], LOCALIZED("Player: ", "Joueur : ", "Spieler: ", "Giocatore: ", "Jugador: "));
#endif

        strcat(m_timeRankTime[rank], (const char*)(upointer)saveData->timeIdolRankStr[rank][1]);
        strcat(m_timeRankName[rank], (const char*)(upointer)saveData->timeIdolRankStr[rank][0]);
#else
#ifdef VERSION_JP
        strcpy(m_timeRankTime[rank], "タイム　");
        strcpy(m_timeRankName[rank], "ＰＣ　　　");
#else
        strcpy(m_timeRankTime[rank], "Time:   ");
        strcpy(m_timeRankName[rank], "Player: ");
#endif

        strcat(m_timeRankTime[rank], (const char*)SaveOf()->timeIdolRankStr[rank][1]);
        strcat(m_timeRankName[rank], (const char*)saveData->timeIdolRankStr[rank][0]);
#endif

        m_sentenceTbl[i] = m_timeRankTime[rank];
        m_sentenceTbl[(int)(i + 1)] = m_timeRankName[rank];

        i += 5;
    }
}

int ccBBSMsgObj::GetLineLengthNoColor(int line)
{
    char* sentence;
    int i;
    int cnt;
    int len;
    sentence = m_sentenceTbl[line + 3];
    cnt = 0;
    len = strlen(sentence);

    for (i = 0; i < len;) {
#ifdef VERSION_KR
        if (sentence[i] == 0 || (sentence[i] == '\\' && sentence[i + 1] == '0')) {
            break;
        }
#else
        if (sentence[i] == 0) {
            break;
        }
#endif
        if (sentence[i] == '#' && i < len - 1) {
            switch (sentence[i + 1]) {
            case 'R':
            case 'G':
            case 'B':
            case 'Y':
            case 'W':
                i += 2;
                break;
            default:
                cnt++;
                i++;
                break;
            }
        }
        else {
            i++;
            cnt++;
        }
    }

    return cnt;
}

char* ccBBSMsgObj::GetLineText(int line)
{
    char* start;
    char* tmp;
    int i;

    start = m_msgList->message;
    tmp = start;
    i = 0;
    while (i != line) {
        if (*tmp == 0) {
            i++;
            start = ++tmp;
        }

#ifdef VERSION_KR
        else if (*tmp == '\\' && tmp[1] == '0') {
            i++;
            tmp += 2;
            start = tmp;
        }
#elif defined(VERSION_PAL)
        else if (*tmp == '\\' && tmp[1] == '0') {
            i++;
            start = tmp + 2;
            tmp += 2;
        }
#endif
        else {
            tmp++;
        }
    }
    return start;
}

void ccBBSMsgObj::SetSaveState(int state)
{
    int thNum;
    int msgNum;

    thNum = m_lpParent->GetLogicalIndex();
    msgNum = GetLogicalIndex();

    m_read = state;
    switch (state) {
    case 0:
        SetBbsFlag(thNum, msgNum, 0);
        break;

    case 1:
        SetBbsFlag(thNum, msgNum, 1);
        break;

    case 3:
        SetBbsFlag(thNum, msgNum, 3);
        break;
    }
}

ccScrollBar::ccScrollBar()
{
}

ccScrollBar::~ccScrollBar()
{
}

void ccScrollBar::Init(int sPos, int sLength, int nPage)
{
    m_sPos = sPos;
    m_sLength = sLength;
    m_nPage = nPage;
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
void ccScrollBar::SetRange(int lmin, int lmax)
{
    m_lmin = lmin;
    m_lmax = lmax;

    if ((lmax = lmax - lmin) <= 0 || lmax < m_nPage) {
        m_bLength = m_sLength;
    }
    else {
        m_bLength = m_nPage * m_sLength / lmax;
    }
}
#else
void ccScrollBar::SetRange(int lmin, int lmax)
{
    m_lmin = lmin;
    m_lmax = lmax;

    if ((lmin = lmax - lmin) <= 0 || lmin < m_nPage) {
        m_bLength = m_sLength;
    }
    else {
        m_bLength = m_nPage * m_sLength / lmin;
    }
}
#endif

void ccScrollBar::SetPos(int lpos)
{
    m_lPos = lpos;

    if (m_lmax - m_lmin <= 0) {
        m_bPos = 0;
    }

    else {
        m_bPos = m_lPos * (m_sLength - m_bLength) / (m_lmax - m_lmin - m_nPage);
    }
}
