#line 2 "D:\\usr\\RpgUS\\prog\\source\\webnews.cpp"
#include "source/namemsg.h"
#include "msl_vector.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/filelib.h"
#include "source/htmltbl.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"
#include "source/webnews.h"

inline void SetViewFrame(ccLayer* l, float x, float y, float w, float h, float ay)
{
    l->view->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, ay);
}

inline void SetViewFrameAx(ccLayer* l, float x, float y, float w, float h, float ax, float ay)
{
    l->view->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, ax, ay);
}

inline float Div(float a, float b)
{
    return a / b;
}

inline void SetNewsState(ccSaveData* s, int no, int state)
{
    s->webnewsList[no] = state;
}

int Web_control::MainWebNews()
{
    switch (Webmode) {
    case 0:
        if (htmllist.size() == 0) {
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                Webmode = 4;
            }
            return 0;
        }
        WebDataSet();

        break;

    case 1:
        Html = WebList();
        break;

    case 2:
        HtmlDataSet();

    case 3:
        if (Webmode == 3) {
            DrawPage();
        }
        break;

    case 4:
        if (KillFlg == 0) {
            if (htmllist.size()) {
                SetLength();
            }
            KillFlg++;
            break;
        }

        ResetWebNews();

        return -1;
    }

    return Webmode;
}

Web_control::Web_control()
{
    ChangeFlg = 0;
    HtmlProccess = 0;
    htmlnumber = 0;
    kanji = 0;
    WebMask = 0;
    mask = 0;
    WebScrmask = 0;
    PageBack = 0;
    pushflg = 0;
    pushcnt = 0;
    delflg = 0;
    MinMax = 0;
    MovePoint = 6;
    shiftRemit = 8;
    UpRemit = 3;

    laysize.x = 116.0f;
    laysize.y = 140.0f;
    laysize.hi = 180.0f;
    laysize.wid = 364.0f;

    scrsize.x = 0.0f;
    scrsize.y = 12.0f;
    scrsize.hi = 181.0f;
    scrsize.wid = 7.0f;

    websize.x = 118.0f;
    websize.y = 140.0f;
    websize.hi = 206.0f;
    websize.wid = 376.0f;

#ifndef VERSION_JP
    WebFlg = 0;
    NewWebNum = 0;
#endif

    scrweb.x = 358.0f;
    scrweb.y = 12.0f;
    scrweb.hi = laysize.hi;
    scrweb.wid = 5.0f;
    RepeatCount = GAME_FRAMES(30);

    ResetWebNews();
}

Web_control::~Web_control()
{
    if (kanji) {
        delete[] kanji;
        kanji = 0;
    }

    if (mask) {
        delete mask;
    }

    if (PageBack) {
        delete PageBack;
    }

    if (WebMask) {
        delete WebMask;
    }
    if (WebScrmask) {
        delete WebScrmask;
    }
}

void Web_control::AddHtmlList()
{
    int Flg;
    int checkListNo;

    checkListNo = 0;
    for (;;) {
        if (strncmp(HtmlTbl[checkListNo].title, "NULL", 5) == 0) {
            break;
        }

        Flg = saveData->webnewsList[checkListNo];

        if (Flg) {
#ifdef VERSION_JP
            if (Flg == 3) {
                HtmlTbl[checkListNo].flg = 3;
            }
#else
            switch (Flg) {
            case 3:

                HtmlTbl[checkListNo].flg = 3;

                break;

            default:
                WebFlg = 1;
                NewWebNum++;
                break;
            }
#endif
            htmllist.push_back(&HtmlTbl[checkListNo]);
            htmlnumber = htmllist.size();
        }

        checkListNo++;
    }
}

void Web_control::ResetWebNews()
{
    if (kanji) {
        delete[] kanji;
        kanji = 0;
    }

    if (PageBack) {
        delete PageBack;
        PageBack = 0;
    }

    if (mask) {
        delete mask;
        mask = 0;
    }

    Webmode = 0;
    PreMode = 0;
    Numremit = 12;
    listNO = 0;
    Hi = 0;
    MinMax = 0;
    KillFlg = 0;
}

#ifdef VERSION_US
#pragma stale_hascall(1)
#endif
void Web_control::SetData(ccStream* ccsc, ccLayer* layer)
{
    Layer = layer;
    SetViewFrameAx(Layer, laysize.x, laysize.y, laysize.wid, laysize.hi, 1.0f, 0.85714287f);

    PageBack = new ccAnm;

    PageBack->SetAnm(ccsc, "ANM_xddwebn0", 0);
    PageBack->AnimateForward();
}

void Web_control::WebDataSet()
{
    int m;
    Webmode = 1;
    subkill = 0;
    if (htmlnumber) {
        kanji = new ccKanji[htmlnumber];
    }

    mask = new ccMask(20, 0);
    mask->SetDrawLayer(Layer);
#ifdef VERSION_PAL
    mask->SetTex("xddesk01" LANGUAGE_SUFFIX, "TEX_xddcurs1", 1);
#else
    mask->SetTex("xddesk01", "TEX_xddcurs1", 1);
#endif
    mask->SetTexPos(0, 55, 1);
    mask->SetSize(9, 25);

    for (m = 0; m < htmlnumber; m++) {
        kanji[m].SetDrawLayer(Layer);

#ifdef VERSION_JP
        kanji[m].SetColor(15);
#else
        kanji[m].SetColor(7);
#endif

        kanji[m].OffCtrl(0x10);
    }
}

HtmlData* Web_control::WebList()
{
    HtmlData* tempHtml = 0;

    MoveCur();

    SetLength();

    WriteList();

    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        Webmode = 4;
    }

#ifdef VERSION_JP
    else if ((ccSys->pad[0].push & saveData->assignPADok)) {
        ccSeOn(4);
        tempHtml = htmllist.at(listNO);
        Webmode = 2;
    }
#else
    else if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1 && dtMenu->openReqNum < 0) {
        ccSeOn(4);
        tempHtml = htmllist.at(listNO);
        Webmode = 2;
        game->enableReset = 0;
    }
#endif

    return tempHtml;
}

void Web_control::HtmlDataSet()
{
    int Flg;

    SetLength();

    WriteList();

    Flg = setPage();
    if (Flg == 1) {
        Webmode = 3;
        pushcnt = pushflg = 0;
#ifndef VERSION_JP
        game->enableReset = 1;
#endif
    }
}

void Web_control::DrawBack()
{
    if (Webmode == 3) {
        if (WebMask) {
            WebMask->SendPacket();
            WebScrmask->SendPacket();
        }
    }

    if (mask) {
        mask->SendPacket();
    }
}

void Web_control::MoveCur()
{
    int Listremit;
    int SW;
    SW = 0;

    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        pushflg = 0;
        pushcnt = 0;
        RepeatCount = GAME_FRAMES(30);
    }

    if (KeyRepeat(0x1000)) {
        ccSeOn(6);
        listNO--;
        SW = 2;

        if (listNO < 0) {
            listNO = htmlnumber - 1;
            MinMax = listNO - Numremit + 1;
            if (MinMax < 0) {
                MinMax = 0;
            }
        }
    }
    else if (KeyRepeat(0x4000)) {
        listNO++;
        ccSeOn(6);
        SW = 1;

        if (listNO > htmlnumber - 1) {
            listNO = 0;
            MinMax = 0;
        }
    }

    Listremit = htmlnumber - (MinMax + Numremit);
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

void Web_control::WebMove()
{
    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        pushflg = 0;
        pushcnt = 0;
    }

    if (ccSys->pad[0].direct & 0x1000) {
        pushflg = -1;
    }
    else if (ccSys->pad[0].direct & 0x4000) {
        pushflg = 1;
    }

    if (pushflg == -1 && !(ccSys->pad[0].direct & 0x1000)) {
        pushflg = 0;
        pushcnt = 0;
    }
    else if (pushflg == 1 && !(ccSys->pad[0].direct & 0x4000)) {
        pushflg = 0;
        pushcnt = 0;
    }

    if (pushflg == -1) {
        pushcnt++;

        if (pushcnt >= 4) {
            pushcnt = 2;
            Hi -= MovePoint;
        }

        else if (pushcnt == 1) {
            Hi -= MovePoint;
        }

        if (0 > Hi) {
            Hi = 0;
        }
    }

    if (pushflg == 1) {
        pushcnt++;

        if (pushcnt >= 4) {
            pushcnt = 2;
            Hi += MovePoint;
        }

        else if (pushcnt == 1) {
            Hi += MovePoint;
        }

        if (Hi >= Html->hight - websize.hi) {
            Hi = Html->hight - websize.hi;
        }
    }

    if (Html->hight <= websize.hi) {
        Hi = 0;
    }
}

void Web_control::WriteList()
{
    int counter;
    int n = counter = 0;
#ifdef VERSION_PAL
    char colortitle[64] = "";
#else
    char colortitle[34] = "";
#endif
    char colorfrom[20] = "";
    HtmlData* Temphtml;
    int csr;
#ifdef VERSION_JP
    HtmlData** theIterator;
#elif defined(VERSION_US)
    HtmlData** theIterator;
    float kh;
#else
    std::vector<HtmlData*>::iterator theIterator;
    float kh;
#endif
    strcpy(colortitle, "#G");
    strcpy(colorfrom, "#G");

    for (theIterator = htmllist.begin() + MinMax; theIterator != htmllist.end(); theIterator++) {
        Temphtml = *theIterator;

#ifndef VERSION_JP
        kh = 16.5f * n;
#endif
        if (listNO == n + MinMax) {
            strcat(colortitle, Temphtml->title);
#ifdef VERSION_JP
            kanji[n].OnCtrl(0x10);
            kanji[n].SetPos(37.0f, n * 17 + 2);
            kanji[n].Disp(colortitle, -1, 1.0f, 1.0f);
#endif
            kanji[n].OffCtrl(0x10);

#ifdef VERSION_JP
            csr = n * 17 + 5;
#else
            kanji[n].SetPos(44.0f, kh + 5.0f);
            kanji[n].Disp(colortitle, -1, 1.0f, 1.0f);

            csr = kh + 5.0f;
#endif
        }
        else {
#ifdef VERSION_JP
            kanji[n].SetPos(37.0f, n * 17 + 2);
#else
            kanji[n].SetPos(44.0f, kh + 5.0f);
#endif
            kanji[n].Disp(Temphtml->title, -1, 1.0f, 1.0f);
        }

        if (Temphtml->flg == 0) {
            mask->SetTexPos(0, 55, 1);
            mask->SetSize(25, 9);
#ifdef VERSION_JP
            mask->SetPos(12.0f, n * 17 + 7);
#else
            mask->SetPos(12.0f, kh + 7.0f);
#endif
            mask->MakePacket(0, 1);
        }

        n++;
        if (n == Numremit) {
            break;
        }
    }

    TimeAlphaCurDraw(0, csr + 3, 0, 0);
}

void Web_control::TimeAlphaCurDraw(int x, int y, int Modeflg, ccMask* MaskData)
{
    int TmpAlpha;
    int tp0;
    int tp1;
    int Sw;
    ccMask* TempMask;

    if (MaskData) {
        TempMask = MaskData;
    }
    else {
        TempMask = mask;
    }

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
        TempMask->SetAlpha((int)(48.0f + TmpAlpha));
        TempMask->SetTexPos(0, 0, 1);
        TempMask->SetSize(13, 10);
    }
    else {
        TempMask->SetAlpha((int)(48.0f + TmpAlpha));
        TempMask->SetTexPos(13, 0, 1);
        TempMask->SetSize(14, 11);
    }
    TempMask->SetPos(x, y);
    TempMask->MakePacket(0, 1);
    TempMask->SendPacket();

    TempMask->SetAlpha(0x80);
}

void Web_control::SetLength()
{
#if defined(VERSION_US) || defined(VERSION_JP)
    float h;
#endif
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    T = static_cast<float>(Numremit << 4) / static_cast<float>(htmlnumber << 4);

    Temp = scrsize.hi * T;
    if (Temp > scrsize.hi) {
        Temp = scrsize.hi;
    }
#else
    Len = static_cast<float>(htmlnumber << 4);
    T = static_cast<float>(Numremit << 4) / Len;

    h = scrsize.hi * T;
    Temp = h;
    if (h > scrsize.hi) {
        Temp = scrsize.hi;
    }
#endif

    mask->SetTexPos(0, 23, 1);
    mask->SetTexelSize(7, 7);
    mask->SetDrawSize(scrsize.wid, Temp);

    x = laysize.wid - scrsize.wid - 1.0f;
    moveY = static_cast<float>(htmlnumber - Numremit);
    Len = (scrsize.hi - Temp) / moveY;
    if (listNO == htmlnumber - 1) {
        y = scrsize.y + (scrsize.hi - Temp);
    }
    else {
        y = scrsize.y + Len * MinMax;
    }

    mask->SetPos(x, y);

    mask->MakePacket(0, 1);
}

void Web_control::DrawPage()
{
    switch (PreMode) {
    case 0:
        SetWeb();

    case 1:
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            PreMode = 3;
            ccSeOn(7);
        }

#ifdef VERSION_JP
        PreviwWeb();

        WebMove();
#else
        WebMove();

        PreviwWeb();
#endif

        SetWebLength();

        break;

    case 3:
        if (subkill == 0) {
            subkill++;
            break;
        }

        DeleteWeb();
        break;
    }
}

void Web_control::SetWebLength()
{
    float h;
    float T;
    float Temp;
    float x;
    float y;
    float Len;
    float breakRemit;
    int moveY;
    breakRemit = Len = 0.0f;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    int mp = MovePoint;
    float wh = websize.hi;
    T = mp * (wh / mp) / (float)(Html->hight / mp * mp);
    Temp = scrweb.hi * T;

    if (Html->hight <= wh) {
        Temp = scrweb.hi;
    }
#else
    Len = Html->hight / MovePoint * MovePoint;
    T = Div(MovePoint * (websize.hi / MovePoint), Len);

    h = scrweb.hi;
    Temp = scrweb.hi * T;

    if (Html->hight <= websize.hi) {
        Temp = scrweb.hi;
    }
#endif

    WebScrmask->SetTexPos(0, 23, 1);
    WebScrmask->SetTexelSize(7, 7);
    WebScrmask->SetDrawSize(scrweb.wid, Temp);

    x = scrweb.x - 1.0f;
    moveY = (Html->hight - websize.hi) / MovePoint;
    Len = (scrweb.hi - Temp) / moveY;

    if (Hi) {
        breakRemit = Hi / MovePoint;
    }

    if (Hi && Hi >= Html->hight - websize.hi) {
        y = scrweb.y + (scrweb.hi - Temp);
    }
    else {
        y = scrweb.y + Len * breakRemit;
    }

    WebScrmask->SetPos(x, y);

    WebScrmask->MakePacket(0, 1);
}

void Web_control::SetWeb()
{
    if (delflg) {
        delete WebMask;
        delete WebScrmask;

        WebMask = 0;
        WebScrmask = 0;

        delflg = 0;
    }

    PreMode = 1;
}

int Web_control::setPage()
{
    switch (HtmlProccess) {
    case 0:
        WebMask = new ccMask(1, 0);
        WebScrmask = new ccMask(1, 0);

        tscb = ccStartThread(LoadHtml, 2, 0x800);
        tscb->param[0] = 0;
        tscb->SetParam(1, (spointer)Html->html);

        WebScrmask->SetDrawLayer(Layer);
#ifdef VERSION_PAL
        WebScrmask->SetTex("xddesk01" LANGUAGE_SUFFIX, "TEX_xddcurs1", 1);
#else
        WebScrmask->SetTex("xddesk01", "TEX_xddcurs1", 1);
#endif
        HtmlProccess++;

        break;

    case 1:
        if (tscb->param[0]) {
            ccDeleteThread(tscb);
            WebMask->SetDrawLayer(Layer);
            WebMask->SetTex(Html->ccsName, Html->chunk, 1);
            HtmlProccess = 0;
            return 1;
        }
        break;
    }
    return 0;
}

void Web_control::LoadHtml(ccTscb* tscb)
{
    ccTscb* tsm;
    tsm = (ccTscb*)tscb;

    tsm->name = "PAGE LOAD";
    ccLoadFLAddOne((ccFileList*)tsm->param[1]);
    tsm->param[0] = 1;
    for (;;) {
        tsm->Breath(1);
    }
}

void Web_control::DeleteWeb()
{
#ifndef VERSION_JP
    if (Html->flg == 0) {
        NewWebNum--;
    }
#endif

    Html->flg = 1;

    SetNewsState(saveData, Html->No, 3);

    Webmode = 1;
    PreMode = 0;
    SetViewFrame(Layer, laysize.x, laysize.y, laysize.wid, laysize.hi, 0.85714287f);

    ccFileListDeleteOne(Html->html);

    delete WebMask;
    delete WebScrmask;

    WebMask = 0;
    WebScrmask = 0;

    subkill = 0;
    Hi = 0;
}

void Web_control::PreviwWeb()
{
    WebMask->SetTexPos(0, Hi, 1);
    WebMask->SetDrawSize(websize.wid - 23.0f, websize.hi);
    WebMask->SetTexelSize(websize.wid - 23.0f, websize.hi);

    WebMask->SetPos(0.0f, 0.0f);
    WebMask->MakePacket(0, 1);
}
