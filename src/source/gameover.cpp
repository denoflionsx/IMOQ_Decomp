// D:\usr\RpgUS\prog\source\gameover.cpp
// The game-over screen: TV noise, then the picture collapses to a line and a
// dot, then the "game over" animation and the menu.

#include "include_asm.h"
#include "source/calc.h"
#include "source/dungeon.h"
#include "source/filelib.h"
#include "source/gameover.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "stdlib.h"
#include "system/fade.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"

ccFileList GameOverFileList[2] = {
    { 1, "OVER.CCS" },
    { -1, 0 },
};

static void ccThGameOverDelete(void* data);

void ccAddRequestFileListGameOver()
{
    ccLoadFLAdd(GameOverFileList);
}

static void ccThGameOverDelete(void* data)
{
    ccGameOverNoise* noiz;

    noiz = (ccGameOverNoise*)data;
    delete noiz;
}

#ifdef NON_MATCHING
// Matches except that the game's inlined ccLayer constructor keeps its this
// in a stack slot (sw/lw 0x6C(sp)), which also makes the frame 0x10 larger.
void ccThGameOver(ccTscb* tscb)
{
    ccGameOverNoise* GOnoiz;
    int br;
    unsigned char MainSW;
    int AnmSW;
    int Wait;
    ccAnm* over;
    ccStream* ccsc;
    ccLayer* OverLay;

    tscb->name = "GAME OVER";
    tscb->mask |= 3;
    GOnoiz = new ccGameOverNoise;
    tscb->func = ccThGameOverDelete;
    tscb->tmng = GOnoiz;
    for (br = 0; br < 180; br++) {
        tscb->Breath(1);
    }
    MainSW = 1;
    AnmSW = 0;
    while (MainSW) {
        tscb->Breath(1);
        MainSW = GOnoiz->Main();
    }
    tscb->param[0] = 1;
    while (tscb->param[0] < 2) {
        tscb->Breath(1);
    }
    for (Wait = 0; Wait < 40; Wait++) {
        tscb->Breath(1);
    }
    ccsc = ccStream::GetCCSAdrs("over");
    OverLay = new ccLayer(0x81, 0);
    over = new ccAnm;
    over->SetAnm(ccsc, "ANM_xdggame0", 0);
    over->SetFogSw(0);
    ccLayer::active = OverLay;
    while (!AnmSW) {
        tscb->Breath(1);
        AnmSW = over->AnimateForward();
        over->Draw();
    }
    delete over;
    delete OverLay;
    tscb->mask &= ~1;
    ccOpenGameOverMenu();
}
#else
INCLUDE_ASM("asm/nonmatchings/source/gameover/ccThGameOver__FP6ccTscb.s")
#endif

unsigned char ccGameOverNoise::Main()
{
    if (MainSW) {
        NOISE();
        TV();
    } else {
        NOISE();
    }
    return MainSW;
}

// Clears the screen to bgColor. Inline: the game evaluates the color before
// the system pointer. The name is ours.
inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq =
        (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

// Clears a dungeon's fog. Inline: the game reads the index before worldman.
// The name is ours.
inline void ClearDungeonFog(DUNGEON** dungeon, int i)
{
    DUNGEON* d;

    d = dungeon[i];
    if (d) {
        d->fog = 0;
    }
}

void ccGameOverNoise::NOISE()
{
    int ran;

    switch (NoiseAct) {
    case 0:
        break;
    case 1:
        if (!noiztime) {
            ran = abs(ccRand() % 8);
            if (ran < 4) {
                Noise2();
            }
        }
        if (NoiseCount++ == 50) {
            NoiseAct = 2;
            NoiseCount = 0;
        }
        break;
    case 2:
        if (!noiztime) {
            ran = abs(ccRand() % 8);
            if (ran < 4) {
                Noise3();
            }
        }
        if (NoiseCount++ == 40) {
            NoiseAct = 3;
            NoiseCount = 0;
        }
        break;
    case 3:
        SetBgColor(ccSys, 0);
        if (game->area == 2) {
            ClearDungeonFog(worldman->dungeon, game->dungeon);
        }
        Noise();
        NoiseAct = 0;
        NoiseCount = 0;
        S_Sw = 1;
        break;
    case 4:
        if (!noiztime) {
            ran = abs(ccRand() % 8);
            if (ran < 2) {
                Noise4();
            }
        }
        break;
    }
    if (noiztime > 0) {
        if (noiztime % 10 == 1 && !S_Sw) {
            ccSeOn(0x5E);
        }
        if (RnSW <= 0) {
            RnSW = abs(ccRand() % 50);
        }
        if (BsSW <= 0) {
            BsSW = abs(ccRand() % 50);
        }
        if (RnSW >= 0) {
            noiz->SetNoizRn(1);
        }
        noiz->Draw();
        noiztime--;
        RnSW--;
        BsSW--;
    }
}

void ccGameOverNoise::TV()
{
    switch (S_Sw) {
    case 0:
        break;
    case 1:
        StretchTV_Y();
        break;
    case 5:
        StretchTV_X();
        break;
    case 6:
        StretchTV_Init();
        break;
    default:
        S_Sw++;
        break;
    }
}

void ccGameOverNoise::Noise()
{
    noiztime = abs(ccRand() % 120) + 30;
    noiz->SetNoizBr(noiztime);
    noiz->SetNoizBs(noiztime);
    noizSW = 1;
}

void ccGameOverNoise::Noise2()
{
    noiztime = abs(ccRand() % 10);
    noiz->SetNoizBs(noiztime);
    noizSW = 1;
}

void ccGameOverNoise::Noise3()
{
    noiztime = abs(ccRand() % 10);
    noiz->SetNoizBr(noiztime);
    noiz->SetNoizBs(noiztime);
    noizSW = 1;
}

void ccGameOverNoise::Noise4()
{
    noiztime = abs(ccRand() % 10) + 20;
    noiz->SetNoizBs(noiztime);
    noizSW = 1;
}

// Inline: assigning through it computes the fade's address before the value,
// as the game does. The name is ours.
inline ccLayer*& FadeLayer(ccScFade* f)
{
    return f->layer;
}

// The unused declarations on the call lines produce no code or debug info.
// They move the float constants' parser nodes so that each one keeps the stale
// "contains a call" byte that gives the game's load order (compiler decomp,
// answers round 10). Checked natively and in both of wibo's heap layouts.
void ccGameOverNoise::StretchTV_Y()
{
    int Ay2;

    Ay2 = Ay >> 1;
    if (!Ay2) {
        Ay2 = 1;
    }
    Ay = Ay - Ay2;
    if (Ay == 1) {
        S_Sw++;
        FlashSW = 1;
        ccSeOn(0x5A);
    }
    Cy = (384 - Ay) / 2;
    as = Ay / 384.0f;
    as2 = 0.85714287f * as;
    if (FlashSW && 0.5 > as) {
        FadeLayer(SF1) = &sysLayer;
        typedef int zzT0_0; typedef int zzT0_1; SF1->EntryFlash(6, 0x80FFFFFF, 0.0f, 0.0f, 512.0f, 384.0f);
        FlashSW = 0;
    }
    SF1->SendPacket();
    enum { zzE1_0 = 1 }; enum { zzE1_1 = 1 }; {} struct zzS1_2 { int a; }; view->SetFrame(0.0f, Cy, 512.0f, Ay, 256.0f, Ay / 2.0f, 1.0f, as);
}

void ccGameOverNoise::StretchTV_X()
{
    int Ax2;

    Ax2 = Ax >> 2;
    if (!Ax2) {
        Ax2 = 1;
    }
    Ax = Ax - Ax2;
    if (Ax == 1) {
        S_Sw = 6;
    }
    Cx = (512 - Ax) / 2;
    as = Ax / 512.0f;
    view->SetFrame(Cx, Cy, Ax, Ay, Ax / 2.0f, Ay / 2.0f, 1.0f, as);
}

void ccGameOverNoise::StretchTV_Init()
{
    MainSW = 0;
    NoiseAct = 4;
}

void ccGameOverNoise::InitData()
{
    MainSW = 1;
    noiztime = 0;
    noizSW = 0;
    S_Sw = 0;
    RnSW = 0;
    BsSW = 0;
    FlashSW = 1;
    view = sysLayer.view;
    Ax = 512;
    Ay = 384;
    Cx = 0;
    Cy = 0;
    h = 384.0f;
    w = 512.0f;
    as = 0.0f;
    as2 = 0.0f;
    SF1 = new ccScFade;
    noiz = new ccNoiz;
    NoiseAct = 1;
    NoiseCount = 0;
    GetLayerState(view, &Srect);
}

void ccGameOverNoise::GetLayerState(ccView* view, FrameRECT* rect)
{
    rect->scx = view->scx;
    rect->scy = view->scy;
    rect->ay = view->ay;
    rect->ax = view->ax;
    rect->cy = view->cy;
    rect->cx = view->cx;
    rect->y = view->y;
    rect->x = view->x;
    rect->w = view->w;
    rect->h = view->h;
}

ccGameOverNoise::ccGameOverNoise()
{
    InitData();
}

ccGameOverNoise::~ccGameOverNoise()
{
    view->SetFrame(Srect.x, Srect.y, Srect.w, Srect.h, Srect.cx, Srect.cy, Srect.ax, Srect.ay);
    delete SF1;
    delete noiz;
}
