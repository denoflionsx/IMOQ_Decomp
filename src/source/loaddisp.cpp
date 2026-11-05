// D:\usr\RpgUS\prog\source\loaddisp.cpp
// The loading screen between areas: the destination's name (town, or the
// field's three words) and the server name over an animated background,
// fading in and out in a thread while the area loads.

#include "include_asm.h"
#include "string.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/stream.h"
#include "source/world_man.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/thread.h"

class ccLoadDisp {  // size 0x1a0
public:
    /* 0x000 */ ccLayer* loadLayer;
    /* 0x004 */ ccLayer* backLayer;
    /* 0x008 */ ccKanji* kanji[5];
    /* 0x01C */ ccAnm* backAnm;
    /* 0x020 */ ccStream* back;
    /* 0x024 */ ccStream* waku;
    /* 0x028 */ ccMask* wakuMask;
    /* 0x02C */ char dest1[64];
    /* 0x06C */ char dest2[64];
    /* 0x0AC */ char dest3[64];
    /* 0x0EC */ char svname1[64];
    /* 0x12C */ char svname2[64];
    /* 0x16C */ int strcode;
    /* 0x170 */ int loadType;
    /* 0x174 */ int dispFlag;
    /* 0x178 */ int alpha;
    /* 0x17C */ float sx;
    /* 0x180 */ float sy;
    /* 0x184 */ float x1;
    /* 0x188 */ float y1;
    /* 0x18C */ float x2;
    /* 0x190 */ float y2;
    /* 0x194 */ float x3;
    /* 0x198 */ float y3;
    /* 0x19C */ int loadDispFlag;

    // Inline: the game constructs it in ccLoadDispInit, which has no locals.
    ccLoadDisp()
    {
        loadLayer = new ccLayer(0xFF, 0);
        backLayer = new ccLayer(0xFF, 0);
        back = ccStream::GetCCSAdrs("xdl_load");
        backAnm = new ccAnm;
        backAnm->SetAnm((ccAnmChunk*)back->GetChunkAdrsF("ANM_xdl_lod1", 0), 0);
        backAnm->SetFogSw(0);
        alpha = 0;
        loadDispFlag = 1;
    }
    ~ccLoadDisp();
    void setupInit();
    void townSetup();
    void serverSetup();
    void fieldSetup();
    void allDisp(int sw);
    void townDisp();
    void fieldDisp();
    void serverDisp();
    // Inline: the game reads ld once for the whole draw. The name is ours.
    void DrawBack()
    {
        worldman->SetActiveLayer(0);
        backAnm->AnimateForward();
        backAnm->Draw();
    }
};
typedef char check_size_ccLoadDisp[sizeof(ccLoadDisp) == 0x1a0 ? 1 : -1];

// Inline, taking the sprite first: the game loads the sprite once for both
// stores. The names are ours.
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

// Inline, taking the sprite first: the game loads it before the value, and
// colors it first. The names are ours.
inline void SetLayer(ccSprite* s, ccLayer* l)
{
    s->layer = l;
}
inline void SetKt(ccKanji* k, int kt)
{
    k->kt = kt;
}
inline void SetColorOf(ccSprite* s, int n)
{
    s->SetColor(n);
}

// Not in the debug info.
static char* townNameTbl[5][3] = {
    { "Aqua Capital", "Mac Anu", "\x83\xa2" },
    { "Highland City", "Dun Loireag", "\x83\xa6" },
    { "Cultural City", "Carmina Gadelica", "\x83\xa9" },
    { "Aerial City", "Fort Ouph", "\x83\xb0" },
    { "Relic City", "Lia Fail", "\x83\xb6" },
};
static char* serverNameTbl[5] = { "\x83\xa2", "\x83\xa6", "\x83\xa9", "\x83\xb0", "\x83\xb6" };

static ccLoadDisp* ld;

void ccLoadDispThDel(void*);
void ccLoadDispTh(void* data);

ccLoadDisp::~ccLoadDisp()
{
    switch (loadType) {
    case 0:
        delete kanji[0];
        delete kanji[1];
        delete kanji[3];
        delete kanji[4];
        delete wakuMask;
        break;
    case 1:
        delete kanji[0];
        delete kanji[1];
        delete kanji[2];
        delete kanji[3];
        delete kanji[4];
        delete wakuMask;
        break;
    case 2:
        break;
    }
    delete loadLayer;
    delete backLayer;
    delete backAnm;
    loadDispFlag = 0;
}

// The inlined ccLayer constructors keep their this in a stack slot because
// ccLayer's member ccDrawPacketCtrl has a destructor (system/syslayer.h).
ccTscb* ccLoadDispInit()
{
    if (game != 0) {
        switch (game->area) {
        case 0:
            ld = new ccLoadDisp;
            ld->loadType = 0;
            ld->setupInit();
            ld->townSetup();
            ld->serverSetup();
            break;
        case 1:
            if (game->areaPrev == 0) {
                if (strPtr) {
                    return 0;
                }
                if (game->field == 8) {
                    return 0;
                }
                ld = new ccLoadDisp;
                ld->loadType = 1;
                ld->setupInit();
                ld->fieldSetup();
                ld->serverSetup();
            } else if (game->areaPrev == 2) {
                ld = new ccLoadDisp;
                ld->loadType = 2;
            } else {
                return 0;
            }
            break;
        case 2:
            if (game->areaPrev == 0 && worldman->GetFieldType() == 4 && game->dungeon == 0) {
                if (strPtr) {
                    return 0;
                }
                ld = new ccLoadDisp;
                ld->loadType = 1;
                ld->setupInit();
                ld->fieldSetup();
                ld->serverSetup();
            } else {
                ld = new ccLoadDisp;
                ld->loadType = 2;
            }
            break;
        default:
            return 0;
        }
        return ccStartThread(ccLoadDispTh, 0x11, 0x1000);
    }
    return 0;
}

void ccLoadDisp::setupInit()
{
    switch (loadType) {
    case 0:
    case 1:
        waku = ccStream::GetCCSAdrs("xdl_tit");
        wakuMask = new ccMask(0x40, 0x40);
        SetLayer(wakuMask, loadLayer);
        wakuMask->SetTex("xdl_tit", "TEX_xdl_tit", 1);
        break;
    case 2:
        break;
    }
}

void ccLoadDisp::townSetup()
{
    int i;
    int towntype;

    for (i = 0; i < 2; i++) {
        kanji[i] = new ccKanji(3, 10);
        SetLayer(kanji[i], loadLayer);
        SetKt(kanji[i], 2);
    }
    towntype = worldman->GetTownType();
    strcpy(dest1, townNameTbl[towntype][0]);
    strcpy(dest2, townNameTbl[towntype][1]);
    x1 = 256.0f - ccKanjiStrWidth(dest1, 2) / 2.0f;
    y1 = 168.0f;
    x2 = 256.0f - ccKanjiStrWidth(dest2, 2) / 2.0f;
    y2 = 196.0f;
    loadType = 0;
}

void ccLoadDisp::serverSetup()
{
    int i;

    for (i = 3; i < 5; i++) {
        kanji[i] = new ccKanji(3, 10);
        SetLayer(kanji[i], loadLayer);
        SetKt(kanji[i], 2);
    }
    strcpy(svname1, serverNameTbl[game->server]);
    strcpy(svname2, "Server");
    sx = 364.0f;
    sy = 40.0f;
}

void ccLoadDisp::fieldSetup()
{
    int i;
    WORDPARAM* paramA;
    char* strA;
    WORDPARAM* paramB;
    char* strB;
    WORDPARAM* paramC;
    char* strC;

    for (i = 0; i < 3; i++) {
        kanji[i] = new ccKanji(3, 10);
        SetLayer(kanji[i], loadLayer);
        SetKt(kanji[i], 2);
    }
    paramA = worldman->GetWordParamPtr(worldman->A);
    strA = paramA->word;
    paramB = worldman->GetWordParamPtr(worldman->B);
    strB = paramB->word;
    paramC = worldman->GetWordParamPtr(worldman->C);
    strC = paramC->word;
    strcpy(dest1, strA);
    strcat(dest1, " ");
    strcat(dest1, strB);
    strcat(dest1, " ");
    strcat(dest1, strC);
    x1 = 256.0f - ccKanjiStrWidth(dest1, 2) / 2.0f;
    y1 = 182.0f;
    loadType = 1;
}

void ccLoadDisp::allDisp(int sw)
{
    switch (sw) {
    case 0:
        alpha += 8;
        if (alpha > 128) {
            alpha = 128;
        }
        break;
    case 1:
        alpha = 128;
        break;
    case 2:
        ld->alpha -= 8;
        if (ld->alpha < 0) {
            ld->alpha = 0;
        }
        break;
    }
    switch (loadType) {
    case 0:
        townDisp();
        serverDisp();
        break;
    case 1:
        if (ccGetStreamCode() != 0x6B) {
            fieldDisp();
            serverDisp();
        }
        break;
    }
    if (loadType < 2 && ccGetStreamCode() != 0x6B) {
        wakuMask->SetTexPos(0, 0, 1);
        SetScale(wakuMask, 256.0f, 128.0f);
        SetTexSize(wakuMask, 0x100, 0x80);
        wakuMask->SetPos(56.0f, 128.0f);
        wakuMask->SetCenter(0.0f, 0.0f);
        wakuMask->SetAlpha(alpha);
        wakuMask->MakePacket(0, 1);
        wakuMask->SetTexPos(0, 0x80, 1);
        SetScale(wakuMask, 144.0f, 128.0f);
        SetTexSize(wakuMask, 0x90, 0x80);
        wakuMask->SetPos(312.0f, 128.0f);
        wakuMask->SetCenter(0.0f, 0.0f);
        wakuMask->SetAlpha(alpha);
        wakuMask->MakePacket(0, 1);
        wakuMask->SendPacketS();
    }
}

void ccLoadDisp::townDisp()
{
    SetColorOf(kanji[0], 7);
    kanji[0]->SetAlpha(alpha);
    kanji[0]->SetPos(x1, y1);
    kanji[0]->Disp(dest1, -1, 1.0f, 1.0f);
    SetColorOf(kanji[1], 7);
    kanji[1]->SetAlpha(alpha);
    kanji[1]->SetPos(x2, y2);
    kanji[1]->Disp(dest2, -1, 1.0f, 1.0f);
}

void ccLoadDisp::fieldDisp()
{
    SetColorOf(kanji[0], 7);
    kanji[0]->SetAlpha(alpha);
    kanji[0]->SetPos(x1, y1);
    kanji[0]->Disp(dest1, -1, 1.0f, 1.0f);
}

void ccLoadDisp::serverDisp()
{
    switch (game->server) {
    case 0:
        SetColorOf(kanji[3], 2);
        SetColorOf(kanji[4], 2);
        break;
    case 1:
        SetColorOf(kanji[3], 1);
        SetColorOf(kanji[4], 1);
        break;
    case 2:
        SetColorOf(kanji[3], 4);
        SetColorOf(kanji[4], 4);
        break;
    case 3:
        SetColorOf(kanji[3], 6);
        SetColorOf(kanji[4], 6);
        break;
    case 4:
        SetColorOf(kanji[3], 5);
        SetColorOf(kanji[4], 5);
        break;
    }
    kanji[3]->SetAlpha(alpha);
    kanji[3]->SetPos(sx, sy);
    kanji[3]->Disp(svname1, -1, 1.0f, 1.0f);
    kanji[4]->SetAlpha(alpha);
    kanji[4]->SetPos(24.0f + sx, sy);
    kanji[4]->Disp(svname2, -1, 1.0f, 1.0f);
}

void ccLoadDispThDel(void*)
{
    delete ld;
    ld = 0;
}

void ccLoadDispTh(void* data)
{
    ccTscb* tsm;
    int i;

    tsm = (ccTscb*)data;
    tsm->name = "LOAD DISP";
    tsm->mask |= 2;
    tsm->func = ccLoadDispThDel;
    tsm->tmng = 0;
    while (ccSnd->gameStart == 0) {
        ccBreathThread(1);
        ld->allDisp(0);
        if (ccGetStreamCode() != 0x6B) {
            ld->DrawBack();
        }
    }
    if (ld->loadType < 2) {
        for (i = 0; i < 30; i++) {
            ccBreathThread(1);
            ld->allDisp(1);
        }
        for (i = 0; i < 17; i++) {
            ccBreathThread(1);
            ld->allDisp(2);
        }
    }
    ccBreathThread(2);
    delete ld;
    ld = 0;
    ccDeleteThread(tsm);
}

int ccLoadDispCheck()
{
    if (ld) {
        return ld->loadDispFlag;
    }
    return 0;
}
