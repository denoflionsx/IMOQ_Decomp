// D:\usr\RpgUS\prog\source\webnews.cpp
// The desktop's news reader ("Web news"): a list of the news pages the player
// has received, and a scrolling view of the chosen page, loaded in a thread.

#include "include_asm.h"
#include "source/namemsg.h"
// The game inlines all three levels of the vector's destructor: any explicit
// inline depth does that, the default ("smart") stops after two.
#pragma inline_depth(4)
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
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"

// Inline: the game loads the frame before the layer, as inline arguments are
// bound right to left. The name is ours. Defined here, above the classes:
// DeleteWeb then gets the game's float order (the 1.0f in the body takes its
// stale "contains a call" byte from where the body is parsed; compiler decomp,
// round 13).
inline void SetViewFrame(ccLayer* l, float x, float y, float w, float h, float ay)
{
    l->view->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, ay);
}
// The same with the 1.0f passed in: SetData loads it before the divisions,
// which the game does only when the literal is at the call site. A
// reconstruction; the name is ours.
inline void SetViewFrameAx(ccLayer* l, float x, float y, float w, float h, float ax, float ay)
{
    l->view->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, ax, ay);
}

class RECT {  // size 0x10
public:
    /* 0x0 */ float x;
    /* 0x4 */ float y;
    /* 0x8 */ float hi;
    /* 0xC */ float wid;
};

class Web_control {  // size 0xb8
public:
    /* 0x00 */ std::vector<HtmlData*> htmllist;
    /* 0x0C */ int Webmode;
    /* 0x10 */ int htmlnumber;
    /* 0x14 */ int Numremit;
    /* 0x18 */ int pushflg;
    /* 0x1C */ int pushcnt;
    /* 0x20 */ int listNO;
    /* 0x24 */ int Hi;
    /* 0x28 */ int PreMode;
    /* 0x2C */ int delflg;
    /* 0x30 */ int HtmlProccess;
    /* 0x34 */ int ChangeFlg;
    /* 0x38 */ int MinMax;
    /* 0x3C */ unsigned char WebFlg;
    /* 0x40 */ int MovePoint;
    /* 0x44 */ char KillFlg;
    /* 0x45 */ char subkill;
    /* 0x48 */ int NewWebNum;
    /* 0x4C */ ccLayer* Layer;
    /* 0x50 */ ccKanji* kanji;
    /* 0x54 */ ccMask* mask;
    /* 0x58 */ ccMask* WebMask;
    /* 0x5C */ ccMask* WebScrmask;
    /* 0x60 */ HtmlData* Html;
    /* 0x64 */ RECT scrsize;
    /* 0x74 */ RECT laysize;
    /* 0x84 */ RECT scrweb;
    /* 0x94 */ RECT websize;
    /* 0xA4 */ ccAnm* PageBack;
    /* 0xA8 */ ccTscb* tscb;
    /* 0xAC */ signed short RepeatCount;
    /* 0xB0 */ int shiftRemit;
    /* 0xB4 */ int UpRemit;

    int MainWebNews();
    Web_control();
    ~Web_control();
    void AddHtmlList();
    void ResetWebNews();
    void SetData(ccStream* ccsc, ccLayer* layer);
    void WebDataSet();
    HtmlData* WebList();
    void HtmlDataSet();
    void DrawBack();
    void MoveCur();
    void WebMove();
    void WriteList();
    void TimeAlphaCurDraw(int x, int y, int Modeflg, ccMask* MaskData);
    void SetLength();
    void DrawPage();
    void SetWebLength();
    void SetWeb();
    int setPage();
    static void LoadHtml(ccTscb* tscb);
    void DeleteWeb();
    void PreviwWeb();

    // Key repeat for the list cursor. Inline: MoveCur has no locals for it.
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
typedef char check_size_Web_control[sizeof(Web_control) == 0xb8 ? 1 : -1];


// Inline, taking the sprite first: the game loads the layer before the
// sprite, and colors it first. The name is ours.
inline void SetLayer(ccSprite* s, ccLayer* l)
{
    s->layer = l;
}

// Inline: the game adds the sprite's offset to the array, as for an inline's
// pointer argument, and colors the sprite before the color. The names are
// ours.
inline void ClearCtrl(ccSprite* s, int f)
{
    s->ctrl &= ~f;
}
inline void SetColorOf(ccSprite* s, int n)
{
    s->SetColor(n);
}

// Inline: the game converts the divisor before the dividend, as inline
// arguments are bound right to left. The name is ours.
inline float Div(float a, float b)
{
    return a / b;
}

// Inline, taking the sprite first: the game loads the sprite once for both
// stores, after the values. The names are ours.
inline void SetScale(ccSprite* s, float w, float h)
{
    s->sx = w;
    s->sy = h;
}
inline void SetTexSize(ccSprite* s, int u, int v)
{
    s->su = u;
    s->sv = v;
}

// Inline, taking the save data first: the game loads the page number before
// the save data. The name is ours.
inline void SetNewsState(ccSaveData* s, int no, int state)
{
    s->webnewsList[no] = state;
}

// Inline: the game loads the value before the thread. The name is ours.
inline void SetParam(ccTscb* t, int i, int v)
{
    t->param[i] = v;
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
    WebFlg = 0;
    NewWebNum = 0;
    scrweb.x = 358.0f;
    scrweb.y = 12.0f;
    scrweb.hi = laysize.hi;
    scrweb.wid = 5.0f;
    RepeatCount = 30;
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
            switch (Flg) {
            case 3:
                HtmlTbl[checkListNo].flg = 3;
                break;
            default:
                WebFlg = 1;
                NewWebNum++;
                break;
            }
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
    SetLayer(mask, Layer);
    mask->SetTex("xddesk01", "TEX_xddcurs1", 1);
    mask->SetTexPos(0, 55, 1);
    mask->SetSize(9, 25);
    for (m = 0; m < htmlnumber; m++) {
        SetLayer(&kanji[m], Layer);
        SetColorOf(&kanji[m], 7);
        ClearCtrl(&kanji[m], 0x10);
    }
}

HtmlData* Web_control::WebList()
{
    HtmlData* tempHtml;

    tempHtml = 0;
    MoveCur();
    SetLength();
    WriteList();
    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        Webmode = 4;
    } else if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1 && dtMenu->openReqNum < 0) {
        ccSeOn(4);
        tempHtml = htmllist.at(listNO);
        Webmode = 2;
        game->enableReset = 0;
    }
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
        pushflg = 0;
        pushcnt = 0;
        game->enableReset = 1;
    }
}

void Web_control::DrawBack()
{
    if (Webmode == 3 && WebMask) {
        WebMask->SendPacket();
        WebScrmask->SendPacket();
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
        RepeatCount = 30;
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
    } else if (KeyRepeat(0x4000)) {
        listNO++;
        ccSeOn(6);
        SW = 1;
        if (listNO > htmlnumber - 1) {
            listNO = 0;
            MinMax = 0;
        }
    }
    Listremit = htmlnumber - (MinMax + Numremit);
    if (shiftRemit < listNO - MinMax && SW == 1 && Listremit > 0) {
        MinMax++;
    }
    if (SW == 2 && MinMax > 0 && listNO - UpRemit < MinMax) {
        MinMax--;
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
    } else if (ccSys->pad[0].direct & 0x4000) {
        pushflg = 1;
    }
    if (pushflg == -1 && !(ccSys->pad[0].direct & 0x1000)) {
        pushflg = 0;
        pushcnt = 0;
    } else if (pushflg == 1 && !(ccSys->pad[0].direct & 0x4000)) {
        pushflg = 0;
        pushcnt = 0;
    }
    if (pushflg == -1) {
        pushcnt++;
        if (pushcnt >= 4) {
            pushcnt = 2;
            Hi -= MovePoint;
        } else if (pushcnt == 1) {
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
        } else if (pushcnt == 1) {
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
    char colortitle[34] = "";
    char colorfrom[20] = "";
    HtmlData* Temphtml;
    int csr;
    HtmlData** theIterator;
    float kh;

    strcpy(colortitle, "#G");
    strcpy(colorfrom, "#G");
    for (theIterator = htmllist.begin() + MinMax; theIterator != htmllist.end(); theIterator++) {
        Temphtml = *theIterator;
        kh = 16.5f * n;
        if (listNO == n + MinMax) {
            strcat(colortitle, Temphtml->title);
            ClearCtrl(&kanji[n], 0x10);
            kanji[n].SetPos(44.0f, kh + 5.0f);
            kanji[n].Disp(colortitle, -1, 1.0f, 1.0f);
            csr = kh + 5.0f;
        } else {
            kanji[n].SetPos(44.0f, kh + 5.0f);
            kanji[n].Disp(Temphtml->title, -1, 1.0f, 1.0f);
        }
        if (Temphtml->flg == 0) {
            mask->SetTexPos(0, 55, 1);
            mask->SetSize(25, 9);
            mask->SetPos(12.0f, kh + 7.0f);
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
    } else {
        TempMask = mask;
    }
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
        TempMask->SetAlpha((int)(48.0f + TmpAlpha));
        TempMask->SetTexPos(0, 0, 1);
        TempMask->SetSize(13, 10);
    } else {
        TempMask->SetAlpha((int)(48.0f + TmpAlpha));
        TempMask->SetTexPos(13, 0, 1);
        TempMask->SetSize(14, 11);
    }
    TempMask->SetPos(x, y);
    TempMask->MakePacket(0, 1);
    TempMask->SendPacket();
    TempMask->SetAlpha(0x80);
}

// The clamp reads scrsize.hi again (shared with the load before it), and Temp
// is assigned inside the division (one statement in the game's line table).
void Web_control::SetLength()
{
    float h;
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;

    T = Div(Numremit << 4, htmlnumber << 4);
    h = scrsize.hi;
    Len = scrsize.hi * T;
    if (Len > scrsize.hi) {
        Len = scrsize.hi;
    }
    mask->SetTexPos(0, 23, 1);
    SetTexSize(mask, 7, 7);
    SetScale(mask, scrsize.wid, Len);
    x = laysize.wid - scrsize.wid - 1.0f;
    moveY = (Temp = scrsize.hi - Len) / (float)(htmlnumber - Numremit);
    if (listNO == htmlnumber - 1) {
        y = scrsize.y + Temp;
    } else {
        y = scrsize.y + moveY * MinMax;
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
        WebMove();
        PreviwWeb();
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
    T = Div(MovePoint * (websize.hi / MovePoint), Html->hight / MovePoint * MovePoint);
    h = scrweb.hi;
    // scrweb.hi read again (shared with h's load): h's own register goes unused,
    // as in the game's debug info.
    Temp = scrweb.hi * T;
    if (Html->hight <= websize.hi) {
        Temp = scrweb.hi;
    }
    WebScrmask->SetTexPos(0, 23, 1);
    SetTexSize(WebScrmask, 7, 7);
    SetScale(WebScrmask, scrweb.wid, Temp);
    x = scrweb.x - 1.0f;
    moveY = (Html->hight - websize.hi) / MovePoint;
    Len = (scrweb.hi - Temp) / moveY;
    if (Hi) {
        breakRemit = Hi / MovePoint;
    }
    if (Hi && Hi >= Html->hight - websize.hi) {
        y = scrweb.y + (scrweb.hi - Temp);
    } else {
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
        tscb = ccStartThread((void (*)(void*))LoadHtml, 2, 0x800);
        tscb->param[0] = 0;
        SetParam(tscb, 1, (int)Html->html);
        SetLayer(WebScrmask, Layer);
        WebScrmask->SetTex("xddesk01", "TEX_xddcurs1", 1);
        HtmlProccess++;
        break;
    case 1:
        if (tscb->param[0]) {
            ccDeleteThread(tscb);
            SetLayer(WebMask, Layer);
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

    tsm = tscb;
    tsm->name = "PAGE LOAD";
    ccLoadFLAddOne((ccFileList*)tsm->param[1]);
    tsm->param[0] = 1;
    for (;;) {
        tsm->Breath(1);
    }
}

void Web_control::DeleteWeb()
{
    if (Html->flg == 0) {
        NewWebNum--;
    }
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
    SetScale(WebMask, websize.wid - 23.0f, websize.hi);
    SetTexSize(WebMask, websize.wid - 23.0f, websize.hi);
    WebMask->SetPos(0.0f, 0.0f);
    WebMask->MakePacket(0, 1);
}
