// D:\usr\RpgUS\prog\source\enemyB.cpp
// Enemy type B (four variants, x1/l1/q1/k1): a ccEnemy with weapon trails and
// dust.

#include "include_asm.h"
#include "source/calc.h"
#include "source/enemy.h"
#include "system/libccs2.h"

class ccEnemyB : public ccEnemy {  // size 0x350
public:
    /* 0x340 */ ccEnemyWeaponCtrl* wc;
    /* 0x344 */ ccEnemyDustCtrl* dc;

    ccEnemyB(ccEntry* ent);
    void think();
    void action();
    void moveEB();
    void exclusive();
    void note(ccAnmNote* note);
};
typedef char check_size_ccEnemyB[sizeof(ccEnemyB) == 0x350 ? 1 : -1];

char ebx1AnmTbl[11][30] = {
    "ANM_ebx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_ebx1nut0",
    "ANM_ebx1mov0",
    "ANM_ebx1dmg0",
    "ANM_ebx1dmg1",
    "ANM_ebx1dwn0",
};

char ebl1AnmTbl[11][30] = {
    "ANM_ebl1atc0",
    "ANM_ebl1atc1",
    "",
    "",
    "",
    "",
    "ANM_ebl1nut0",
    "ANM_ebl1mov0",
    "ANM_ebl1dmg0",
    "ANM_ebl1dmg1",
    "ANM_ebl1dwn0",
};

char ebq1AnmTbl[11][30] = {
    "ANM_ebq1atc0",
    "ANM_ebq1atc1",
    "ANM_ebq1mag0",
    "ANM_ebq1mag0",
    "ANM_ebq1ski0",
    "",
    "ANM_ebq1nut0",
    "ANM_ebq1mov0",
    "ANM_ebq1dmg0",
    "ANM_ebq1dmg1",
    "ANM_ebq1dwn0",
};

char ebk1AnmTbl[11][30] = {
    "ANM_ebk1atc0",
    "ANM_ebk1atc1",
    "ANM_ebk1mag0",
    "ANM_ebk1mag0",
    "",
    "",
    "ANM_ebk1nut0",
    "ANM_ebk1mov0",
    "ANM_ebk1dmg0",
    "ANM_ebk1dmg1",
    "ANM_ebk1dwn0",
};

// Not in the debug info.
static ccEnemyWpInfo ebx1WpInfo[1] = {
    { "", "OBJ_ebx1bird", 0x1992, 0.8f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 100.0f, 1.0f } } },
};

static ccEnemyWpInfo ebl1WpInfo[2] = {
    { "", "OBJ_t0 l toe0", 0x1992, 0.8f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1992, 0.8f, 0.0f, 0, 1, 1, { { 10.0f, 15.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo ebq1WpInfo[5] = {
    { "", "OBJ_t0 l toe0", 0x1992, 0.8f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r toe0", 0x1992, 0.8f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1F92, 0.8f, 0.0f, 0, 1, 1, { { 5.0f, 45.0f, 0.0f, 1.0f } } },
    { "", "OBJ_dummy06", 0x1F92, 0.8f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_dummy01", 0x1F92, 0.8f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo ebk1WpInfo[6] = {
    { "", "OBJ_r_wingdummy", 0xD6, 1.2f, -0.5f, 4, 16, 4, { { 300.0f, 0.0f, 0.0f, 1.0f }, { 200.0f, 0.0f, 0.0f, 1.0f }, { 100.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r hand", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 25.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 l hand", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 25.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_ebk1tl08", 0x612, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 530.0f, 20.0f, 1.0f } } },
    { "", "OBJ_ebk1tl03", 0x612, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 400.0f, 20.0f, 1.0f } } },
    { "", "OBJ_ebk1tl13", 0x612, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 400.0f, 20.0f, 1.0f } } },
};

static ccEnemyDustInfo ebl1DustInfo[3] = {
    { 10, 8, 20, 8, 32, 40, 3.0f, 0.0f, { 0.0f, 100.0f, 0.0f, 1.0f } },
    { 6, 8, 20, 0, 0, 50, 3.0f, 60.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 8, 20, 0, 0, 50, 3.0f, 60.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ebq1DustInfo[3] = {
    { 10, 8, 20, 8, 32, 40, 3.0f, 0.0f, { 0.0f, -200.0f, 0.0f, 1.0f } },
    { 6, 8, 20, 0, 0, 60, 3.0f, 80.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 8, 20, 0, 0, 60, 3.0f, 80.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ebk1DustInfo[3] = {
    { 10, 8, 30, 8, 70, 78, 3.0f, 0.0f, { 0.0f, -200.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 0, 20, 2.0f, 10.0f, { 40.0f, -60.0f, 0.0f, 1.0f } },
    { 7, 6, 30, 0, 20, 41, 2.0f, 10.0f, { -40.0f, -80.0f, 0.0f, 1.0f } },
};

static void ccDestEnemyB(ccEntryObj* obj);

ccChar* ccEntryEnemyB(ccEntry* ent)
{
    ccEnemy* ew;

    ew = new ccEnemyB(ent);
    return ew;
}

static void ccDestEnemyB(ccEntryObj* obj)
{
    ccEnemyB* gw;
    ccEnemyWeaponCtrl* wc;
    ccEnemyDustCtrl* dc;

    gw = (ccEnemyB*)obj;
    wc = gw->wc;
    if (wc) {
        delete wc;
    }
    dc = gw->dc;
    if (dc) {
        delete dc;
    }
}

ccEnemyB::ccEnemyB(ccEntry* ent)
{
    initEnemy(ent);
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch (eneId) {
    case 66:
        eneType = 0;
        break;
    case 67:
    case 68:
    case 69:
        eneType = 1;
        break;
    case 70:
    case 71:
    case 72:
        eneType = 2;
        break;
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
        eneType = 3;
        break;
    }
    wc = 0;
    switch (eneType) {
    case 0:
        wc = new ccEnemyWeaponCtrl(1, ebx1WpInfo, this);
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl(2, ebl1WpInfo, this);
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl(5, ebq1WpInfo, this);
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl(6, ebk1WpInfo, this);
        break;
    }
    dc = 0;
    switch (eneType) {
    case 1:
        dc = new ccEnemyDustCtrl(3, ebl1DustInfo, this);
        break;
    case 2:
        dc = new ccEnemyDustCtrl(3, ebq1DustInfo, this);
        break;
    case 3:
        dc = new ccEnemyDustCtrl(3, ebk1DustInfo, this);
        break;
    }
    destFunc = ccDestEnemyB;
}

void ccEnemyB::think()
{
    defaultThink();
}

void ccEnemyB::action()
{
    switch (actNum) {
    case 0:
        if (actCnt == 0) {
            anmNum = 6;
        }
        break;
    case 2:
        if (actCnt == 0) {
            anmNum = 7;
        }
        break;
    case 3:
        if (actCnt == 0) {
            anmNum = 7;
        }
        break;
    case 1:
        if (actCnt == 0) {
            anmNum = 7;
        }
        break;
    case 4:
        if (actCnt == 0) {
            anmNum = 7;
        }
        break;
    case 6:
        if (actCnt == 0) {
            atkCnt = 0;
        } else {
            atkCnt++;
            if (anmFlag) {
                actionFlag = 1;
            }
        }
        break;
    case 7:
        if (actCnt == 0) {
            anmNum = (ccRand() & 1) + 8;
        }
        if (anmFlag) {
            actionFlag = 1;
        }
        break;
    case 8:
        if (actCnt == 0) {
            anmNum = 10;
            speed = 0.0f;
        }
        break;
    case 9:
        break;
    }
    moveEB();
    if (anmNum == 7) {
        moveFlag = 1;
    } else {
        moveFlag = 0;
    }
}

#ifdef NON_MATCHING
// Matches when compiled natively on Windows, as the compiler decomp does,
// but not under wibo. The unused declarations on the call lines produce no
// code or debug info. They move the float constants' parser nodes so that
// each one keeps the stale "contains a call" byte that gives the game's load
// order (compiler decomp, answers rounds 3-5). Those bytes come from the
// compiler's heap layout, which differs under wibo.
void ccEnemyB::moveEB()
{
    switch (actNum) {
    case 0:
        if (targetFlag) {
            struct zzS4_0 { int a; }; struct zzS4_1 { int a; }; actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 2:
        if (!(actCnt & 0xF)) {
            ccSetRadDisperse(&targetDirc, 1.5707964f);
        }
        struct zzS3_0 { int a; }; typedef int zzT3_1; actFollow(targetDirc, 0.01f, 0.5f * maxSpd, 0.06f, 1.0f);
        break;
    case 3:
        if (targetFlag) {
            typedef int zzT2_0; actFollow(targetDirc, 0.03f, maxSpd, 0.02f, 1.5f);
        }
        break;
    case 1:
        actEscape();
        break;
    case 4:
        enum { zzE1_0 = 1 }; enum { zzE1_1 = 1 }; struct zzS1_2 { int a; }; actFollow(baseDirc, 0.06f, 0.5f * maxSpd, 0.1f, 1.0f);
        break;
    case 5:
        if (targetFlag) {
            struct zzS0_0 { int a; }; actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 1.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 6:
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        }
        break;
    case 7:
        ccSetDist(&speed, 0.0f, 0.5f);
        break;
    case 8:
        ccSetDist(&speed, 0.0f, 0.5f);
        break;
    case 9:
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/enemyB/moveEB__8ccEnemyBFv.s")
#endif

void ccEnemyB::exclusive()
{
    if (wc) {
        wc->ctrl(this);
    }
    if (dc) {
        dc->ctrl(this, 0);
    }
}

void ccEnemyB::note(ccAnmNote* note)
{
    if (wc) {
        wc->note(this, note);
    }
    switch (note->event) {
    case 1:
    case 2:
        if (dc) {
            dc->ctrl(this, 1);
        }
        break;
    }
}
