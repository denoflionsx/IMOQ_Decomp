#line 2 "D:\\usr\\RpgUS\\prog\\source\\loaddisp.cpp"
#include "string.h"
#include "source/loaddisp.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/stream.h"
#include "source/world_man.h"
#ifndef VERSION_US
#include "system/fade.h"
#endif
#include "system/font.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccLoadDisp {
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

#ifdef VERSION_US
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
#else
    ccLoadDisp();
#endif

    ~ccLoadDisp();
    void setupInit();
    void townSetup();
    void serverSetup();
    void fieldSetup();
    void allDisp(int sw);
    void townDisp();
    void fieldDisp();
    void serverDisp();

    void DrawBack()
    {
        worldman->SetActiveLayer(0);
        backAnm->AnimateForward();
        backAnm->Draw();
    }
}; /* size 0x1a0 */
typedef char check_size_ccLoadDisp[sizeof(ccLoadDisp) == 0x1a0 ? 1 : -1];

inline void SetKt(ccKanji* k, int kt)
{
    k->kt = kt;
}

#include "source/loaddisp_text.inc"

static ccLoadDisp* ld;

#ifndef VERSION_US
ccLoadDisp::ccLoadDisp()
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
#endif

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

#ifndef VERSION_JP
                if (game->field == 8) {
                    return 0;
                }
#endif
                ld = new ccLoadDisp;
                ld->loadType = 1;
                ld->setupInit();
                ld->fieldSetup();
                ld->serverSetup();
            }
            else if (game->areaPrev == 2) {
                ld = new ccLoadDisp;
                ld->loadType = 2;
            }
            else {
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
            }
            else {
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
        wakuMask->SetDrawLayer(loadLayer);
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
        kanji[i]->SetDrawLayer(loadLayer);
#ifdef VERSION_PAL
        SetKt(kanji[i], 2);
        buttonIconKt = 0;
#elif defined(VERSION_US)
        SetKt(kanji[i], 2);
#else
        SetKt(kanji[i], 1);
#endif
    }
    towntype = worldman->GetTownType() * 3;
    strcpy(dest1, townNameTbl[towntype]);
    strcpy(dest2, townNameTbl[towntype + 1]);

#ifdef VERSION_JP
    x1 = 256.0f - 20.0f * (ccKanjiStrlen(dest1) / 2.0f);
    y1 = 384.0f / 2.0f - 24.0f;
    x2 = 256.0f - 20.0f * (ccKanjiStrlen(dest2) / 2.0f);
    y2 = 384.0f / 2.0f + 4.0f;
#elif defined(VERSION_KR)
    x1 = 256.0f - ccKanjiStrWidth(dest1, 1) / 2.0f;
    y1 = LAYER_H / 2.0f - 24.0f;
    x2 = 256.0f - ccKanjiStrWidth(dest2, 1) / 2.0f;
    y2 = LAYER_H / 2.0f + 4.0f;
#elif defined(VERSION_PAL)
    x1 = 256.0f - ccKanjiStrWidth(dest1, 2) / 2.0f;
    y1 = LAYER_H / 2.0f - 24.0f;
    x2 = 256.0f - ccKanjiStrWidth(dest2, 2) / 2.0f;
    y2 = LAYER_H / 2.0f + 4.0f;
#else
    x1 = 256.0f - ccKanjiStrWidth(dest1, 2) / 2.0f;
    y1 = 168.0f;
    x2 = 256.0f - ccKanjiStrWidth(dest2, 2) / 2.0f;
    y2 = 196.0f;
#endif

    loadType = 0;
}

void ccLoadDisp::serverSetup()
{
    int i;

    for (i = 3; i < 5; i++) {
        kanji[i] = new ccKanji(3, 10);
        kanji[i]->SetDrawLayer(loadLayer);
#ifdef VERSION_PAL
        SetKt(kanji[i], 2);
        buttonIconKt = 0;
#elif defined(VERSION_US)
        SetKt(kanji[i], 2);
#else
        SetKt(kanji[i], 1);
#endif
    }
    strcpy(svname1, serverNameTbl[game->server]);

#ifdef VERSION_JP
    strcpy(svname2, "サーバー");
    sx = 300.0f;
#elif defined(VERSION_KR)
    strcpy(svname2, "서버");
    sx = 300.0f;
#elif defined(VERSION_PAL)
    strcpy(svname2, LOCALIZED("server", "serveur", "server", "server", "servidor"));
    sx = 364.0f;
#else
    strcpy(svname2, "Server");
    sx = 364.0f;
#endif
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
        kanji[i]->SetDrawLayer(loadLayer);
#ifdef VERSION_PAL
        SetKt(kanji[i], 2);
        buttonIconKt = 0;
#elif defined(VERSION_US)
        SetKt(kanji[i], 2);
#else
        SetKt(kanji[i], 1);
#endif
    }
    paramA = worldman->GetWordParamPtr(worldman->A);
    strA = paramA->word;
    paramB = worldman->GetWordParamPtr(worldman->B);
    strB = paramB->word;
    paramC = worldman->GetWordParamPtr(worldman->C);
    strC = paramC->word;

    strcpy(dest1, strA);
#ifndef VERSION_JP
    strcat(dest1, " ");
#endif
    strcat(dest1, strB);
#ifndef VERSION_JP
    strcat(dest1, " ");
#endif
    strcat(dest1, strC);
#ifdef VERSION_JP
    x1 = 512.0f / 2.0f - 20.0f * (ccKanjiStrlen(dest1) / 2.0f);

    y1 = 384.0f / 2.0f - 10.0f;
#elif defined(VERSION_KR)
    x1 = LAYER_W / 2.0f - ccKanjiStrWidth(dest1, 1) / 2.0f;

    y1 = LAYER_H / 2.0f - 10.0f;
#elif defined(VERSION_PAL)
    x1 = LAYER_W / 2.0f - ccKanjiStrWidth(dest1, 2) / 2.0f;

    y1 = LAYER_H / 2.0f - 10.0f;
#else
    x1 = 256.0f - ccKanjiStrWidth(dest1, 2) / 2.0f;

    y1 = 182.0f;
#endif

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
#ifdef VERSION_JP
        if (ccGetStreamCode() != 0x5C) {
            fieldDisp();
            serverDisp();
        }
#elif defined(VERSION_US)
        if (ccGetStreamCode() != 0x6B) {
            fieldDisp();
            serverDisp();
        }
#else
        if (ccGetStreamCode() != 0x71) {
            fieldDisp();
            serverDisp();
        }
#endif
        break;
    }

#ifdef VERSION_JP
    if (loadType < 2 && ccGetStreamCode() != 0x5C) {
        wakuMask->SetTexPos(0, 0, 1);
        wakuMask->SetDrawSize(256.0f, 128.0f);
        wakuMask->SetTexelSize(0x100, 0x80);
        wakuMask->SetPos(56.0f, 128.0f);
        wakuMask->SetCenter(0.0f, 0.0f);
        wakuMask->SetAlpha(alpha);
        wakuMask->MakePacket(0, 1);

        wakuMask->SetTexPos(0, 0x80, 1);
        wakuMask->SetDrawSize(144.0f, 128.0f);
        wakuMask->SetTexelSize(0x90, 0x80);
        wakuMask->SetPos(312.0f, 128.0f);
        wakuMask->SetCenter(0.0f, 0.0f);
        wakuMask->SetAlpha(alpha);
        wakuMask->MakePacket(0, 1);

        wakuMask->SendPacketS();
    }
#elif defined(VERSION_US)
    if (loadType < 2 && ccGetStreamCode() != 0x6B) {
        wakuMask->SetTexPos(0, 0, 1);
        wakuMask->SetDrawSize(256.0f, 128.0f);
        wakuMask->SetTexelSize(0x100, 0x80);
        wakuMask->SetPos(56.0f, 128.0f);
        wakuMask->SetCenter(0.0f, 0.0f);
        wakuMask->SetAlpha(alpha);
        wakuMask->MakePacket(0, 1);

        wakuMask->SetTexPos(0, 0x80, 1);
        wakuMask->SetDrawSize(144.0f, 128.0f);
        wakuMask->SetTexelSize(0x90, 0x80);
        wakuMask->SetPos(312.0f, 128.0f);
        wakuMask->SetCenter(0.0f, 0.0f);
        wakuMask->SetAlpha(alpha);
        wakuMask->MakePacket(0, 1);

        wakuMask->SendPacketS();
    }
#else
    if (loadType < 2 && ccGetStreamCode() != 0x71) {
        wakuMask->SetTexPos(0, 0, 1);
        wakuMask->SetDrawSize(256.0f, 128.0f);
        wakuMask->SetTexelSize(0x100, 0x80);
        wakuMask->SetPos(LAYER_W / 2.0f, LAYER_H / 2.0f);
        wakuMask->SetCenter(-200.0f, -64.0f);
        wakuMask->Scale(1.2f, 1.0f);
        wakuMask->SetAlpha(alpha);
        wakuMask->MakePacket(0, 1);

        wakuMask->SetTexPos(0, 0x80, 1);
        wakuMask->SetDrawSize(144.0f, 128.0f);
        wakuMask->SetTexelSize(0x90, 0x80);
        wakuMask->SetPos(LAYER_W / 2.0f, LAYER_H / 2.0f);
        wakuMask->SetCenter(56.0f, -64.0f);
        wakuMask->Scale(1.2f, 1.0f);
        wakuMask->SetAlpha(alpha);
        wakuMask->MakePacket(0, 1);

        wakuMask->SendPacketS();
    }
#endif
}

void ccLoadDisp::townDisp()
{
    kanji[0]->SetColor(7);
    kanji[0]->SetAlpha(alpha);
    kanji[0]->SetPos(x1, y1);
    kanji[0]->Disp(dest1, -1, 1.0f, 1.0f);
    kanji[1]->SetColor(7);
    kanji[1]->SetAlpha(alpha);
    kanji[1]->SetPos(x2, y2);
    kanji[1]->Disp(dest2, -1, 1.0f, 1.0f);
}

void ccLoadDisp::fieldDisp()
{
    kanji[0]->SetColor(7);
    kanji[0]->SetAlpha(alpha);
    kanji[0]->SetPos(x1, y1);
    kanji[0]->Disp(dest1, -1, 1.0f, 1.0f);
}

void ccLoadDisp::serverDisp()
{
    switch (game->server) {
    case 0:
        kanji[3]->SetColor(2);
#if defined(VERSION_US) || defined(VERSION_PAL)
        kanji[4]->SetColor(2);
#endif
        break;
    case 1:
        kanji[3]->SetColor(1);
#if defined(VERSION_US) || defined(VERSION_PAL)
        kanji[4]->SetColor(1);
#endif
        break;
    case 2:
        kanji[3]->SetColor(4);
#if defined(VERSION_US) || defined(VERSION_PAL)
        kanji[4]->SetColor(4);
#endif
        break;
    case 3:
        kanji[3]->SetColor(6);
#if defined(VERSION_US) || defined(VERSION_PAL)
        kanji[4]->SetColor(6);
#endif
        break;
    case 4:
#ifdef VERSION_PAL
    case 5:
#endif
        kanji[3]->SetColor(5);
#if defined(VERSION_US) || defined(VERSION_PAL)
        kanji[4]->SetColor(5);
#endif
        break;
#ifdef VERSION_KR
    case 5:
        kanji[3]->SetColor(5);
        break;
#endif
    }
    kanji[3]->SetAlpha(alpha);
#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_ENGLISH || LANGUAGE == LANGUAGE_GERMAN
    kanji[3]->SetPos(sx, sy);
#else // the word for "server" comes first
    kanji[3]->SetPos(LOCALIZED(0.0f, 84.0f, 0.0f, 72.0f, 84.0f) + sx, sy);
#endif
#else
    kanji[3]->SetPos(sx, sy);
#endif
    kanji[3]->Disp(svname1, -1, 1.0f, 1.0f);
#if defined(VERSION_JP) || defined(VERSION_KR)
    kanji[4]->SetColor(7);
#endif
    kanji[4]->SetAlpha(alpha);
#ifdef VERSION_JP
    kanji[4]->SetPos(120.0f + sx, sy);
#elif defined(VERSION_KR)
    kanji[4]->SetPos(32.0f + sx, sy);
#elif defined(VERSION_PAL)
#if LANGUAGE == LANGUAGE_ENGLISH || LANGUAGE == LANGUAGE_GERMAN
    kanji[4]->SetPos(24.0f + sx, sy);
#else
    kanji[4]->SetPos(sx, sy);
#endif
#else
    kanji[4]->SetPos(24.0f + sx, sy);
#endif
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
    SetDeleteFunc(tsm, ccLoadDispThDel, 0);

    while (ccSnd->gameStart == 0) {
        ccBreathThread(1);
        ld->allDisp(0);
#ifdef VERSION_JP
        if (ccGetStreamCode() != 0x5C) {
            ld->DrawBack();
        }
#elif defined(VERSION_US)
        if (ccGetStreamCode() != 0x6B) {
            ld->DrawBack();
        }
#else
        if (ccGetStreamCode() != 0x71) {
            ld->DrawBack();
        }
#endif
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
