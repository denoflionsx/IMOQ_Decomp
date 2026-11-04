// D:\usr\RpgUS\prog\source\enemyF.cpp
// Enemy type F (five variants, x1/f1/m1/s1/e1): a ccEnemy with weapon trails and
// dust.

#include "include_asm.h"
#include "source/calc.h"
#include "source/enemy.h"
#include "system/libccs2.h"

class ccEnemyF : public ccEnemy {  // size 0x350
public:
    /* 0x340 */ ccEnemyWeaponCtrl* wc;
    /* 0x344 */ ccEnemyDustCtrl* dc;

    ccEnemyF(ccEntry* ent);
    void think();
    void action();
    void exclusive();
    void note(ccAnmNote* note);
};
typedef char check_size_ccEnemyF[sizeof(ccEnemyF) == 0x350 ? 1 : -1];

// The game places these tables 8-byte aligned; mwcc aligns objects of 16
// bytes and more to 16 unless told otherwise.
#pragma align(8)
char efx1AnmTbl[11][30] = {
    "ANM_efx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_efx1nut0",
    "ANM_efx1nut0",
    "ANM_efx1dmg0",
    "ANM_efx1dmg0",
    "ANM_efx1dwn0",
};

char eff1AnmTbl[11][30] = {
    "ANM_eff1atc0",
    "",
    "ANM_eff1mag0",
    "ANM_eff1mag0",
    "",
    "",
    "ANM_eff1nut0",
    "ANM_eff1nut0",
    "ANM_eff1dmg0",
    "ANM_eff1dmg0",
    "ANM_eff1dwn0",
};

char efm1AnmTbl[11][30] = {
    "ANM_efm1atc0",
    "ANM_efm1atc1",
    "ANM_efm1mag0",
    "ANM_efm1mag0",
    "",
    "",
    "ANM_efm1nut0",
    "ANM_efm1nut0",
    "ANM_efm1dmg0",
    "ANM_efm1dmg0",
    "ANM_efm1dwn0",
};

char efs1AnmTbl[11][30] = {
    "ANM_efs1atc0",
    "ANM_efs1atc1",
    "ANM_efs1mag0",
    "ANM_efs1mag0",
    "",
    "",
    "ANM_efs1nut0",
    "ANM_efs1nut0",
    "ANM_efs1dmg0",
    "ANM_efs1dmg0",
    "ANM_efs1dwn0",
};

char efe1AnmTbl[11][30] = {
    "ANM_efe1atc0",
    "ANM_efe1atc1",
    "ANM_efe1mag0",
    "ANM_efe1mag0",
    "",
    "",
    "ANM_efe1nut0",
    "ANM_efe1mov0",
    "ANM_efe1dmg0",
    "ANM_efe1dmg1",
    "ANM_efe1dwn0",
};
#pragma align

// Not in the debug info.
static ccEnemyWpInfo efx1WpInfo[1] = {
    { "", "OBJ_efx1lite", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, -25.0f, 25.0f, 1.0f } } },
};

static ccEnemyWpInfo eff1WpInfo[3] = {
    { "", "OBJ_eff1body", 0x1992, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, -80.0f, 0.0f, 1.0f } } },
    { "", "OBJ_eff1body", 0x612, 0.6f, 0.0f, 0, 1, 1, { { 75.0f, 60.0f, 95.0f, 1.0f } } },
    { "", "OBJ_eff1body", 0x612, 0.6f, 0.0f, 0, 1, 1, { { -75.0f, 60.0f, 95.0f, 1.0f } } },
};

static ccEnemyWpInfo efm1WpInfo[1] = {
    { "", "OBJ_efm1body", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, -250.0f, -50.0f, 1.0f } } },
};

static ccEnemyWpInfo efs1WpInfo[1] = {
    { "", "OBJ_efs1body", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, -280.0f, 90.0f, 1.0f } } },
};

static ccEnemyWpInfo efe1WpInfo[5] = {
    { "", "OBJ_t0 r hand", 0xD6, 1.5f, -0.2f, 4, 28, 4, { { -150.0f, 0.0f, 0.0f, 1.0f }, { -50.0f, 0.0f, 0.0f, 1.0f }, { 50.0f, 0.0f, 0.0f, 1.0f }, { 100.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 spine", 0x1F92, 1.5f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 100.0f, 1.0f } } },
    { "", "OBJ_t0 l hand", 0x1F92, 2.0f, 0.0f, 0, 1, 1, { { 50.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r hand", 0x1F92, 2.0f, 0.0f, 0, 1, 1, { { 50.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1F92, 2.0f, 0.0f, 0, 1, 1, { { 50.0f, 0.0f, 0.0f, 1.0f } } },
};

static ccEnemyDustInfo efm1DustInfo[1] = {
    { 10, 8, 30, 8, 8, 16, 3.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo efs1DustInfo[1] = {
    { 10, 8, 30, 8, 8, 16, 3.0f, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo efe1DustInfo[3] = {
    { 10, 4, 20, 8, 32, 40, 3.0f, 0.0f, { 50.0f, 250.0f, 0.0f, 1.0f } },
    { 10, 8, 30, 8, 66, 74, 5.0f, 50.0f, { 0.0f, 200.0f, 0.0f, 1.0f } },
    { 7, 8, 30, 0, 0, 40, 5.0f, 30.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static void ccDestEnemyF(ccEntryObj* obj);

ccChar* ccEntryEnemyF(ccEntry* ent)
{
    ccEnemy* ew;

    ew = new ccEnemyF(ent);
    return ew;
}

static void ccDestEnemyF(ccEntryObj* obj)
{
    ccEnemyF* gw;
    ccEnemyWeaponCtrl* wc;
    ccEnemyDustCtrl* dc;

    gw = (ccEnemyF*)obj;
    wc = gw->wc;
    if (wc) {
        delete wc;
    }
    dc = gw->dc;
    if (dc) {
        delete dc;
    }
}

ccEnemyF::ccEnemyF(ccEntry* ent)
{
    initEnemy(ent);
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    anmFlag = 1;
    frameNum = 0xFFFF;
    switch (eneId) {
    case 116:
        eneType = 0;
        break;
    case 117:
    case 118:
    case 119:
        eneType = 1;
        break;
    case 120:
    case 121:
        eneType = 2;
        break;
    case 122:
    case 123:
        eneType = 3;
        break;
    case 124:
    case 125:
    case 126:
    case 127:
    case 128:
        eneType = 4;
        break;
    }
    wc = 0;
    switch (eneType) {
    case 0:
        wc = new ccEnemyWeaponCtrl(1, efx1WpInfo, this);
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl(3, eff1WpInfo, this);
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl(1, efm1WpInfo, this);
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl(1, efs1WpInfo, this);
        break;
    case 4:
        wc = new ccEnemyWeaponCtrl(5, efe1WpInfo, this);
        break;
    }
    dc = 0;
    switch (eneType) {
    case 2:
        dc = new ccEnemyDustCtrl(1, efm1DustInfo, this);
        break;
    case 3:
        dc = new ccEnemyDustCtrl(1, efs1DustInfo, this);
        break;
    case 4:
        dc = new ccEnemyDustCtrl(3, efe1DustInfo, this);
        break;
    }
    destFunc = ccDestEnemyF;
}

void ccEnemyF::think()
{
    defaultThink();
}

#ifdef NON_MATCHING
// Matches except for the float arguments' load order. No knob can fix calls
// 8, 9, 11 and 13: their repeated or shared constants read the same stale byte
// (compiler decomp, answers round 11), so the source shape must differ.
void ccEnemyF::action()
{
    switch (actNum) {
    case 0:
        if (actCnt == 0) {
            anmNum = 6;
        }
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 2:
        if (actCnt == 0) {
            anmNum = 7;
        }
        if (!(actCnt & 0xF)) {
            ccSetRadDisperse(&targetDirc, 1.5707964f);
        }
        actFollow(targetDirc, 0.01f, 0.6f * maxSpd, 0.06f, 1.0f);
        break;
    case 3:
        if (actCnt == 0) {
            anmNum = 7;
        }
        if (targetFlag) {
            actFollow(targetDirc, 0.03f, maxSpd, 0.02f, 1.5f);
        }
        break;
    case 1:
        if (actCnt == 0) {
            anmNum = 7;
            optFlag0 = ccRand() & 1;
            optFlag1 = ccRand() & 1;
        }
        actEscape();
        break;
    case 4:
        if (actCnt == 0) {
            anmNum = 7;
        }
        actFollow(baseDirc, 0.01f, 0.6f * maxSpd, 0.06f, 0.0f);
        break;
    case 5:
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.2f, 0.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.2f);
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
        if (targetFlag) {
            switch (eneId) {
            case 116:
                if (atkCnt < 32 && targetDist > 200.0f) {
                    actFollow(targetDirc, 0.125f, 40.0f, 0.1f, 0.0f);
                } else {
                    actFollow(targetDirc, 0.125f, 0.0f, 0.3f, 0.0f);
                }
                break;
            default:
                actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
                break;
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
        ccSetDist(&speed, 0.0f, 0.5f);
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
    if (anmNum == 7) {
        moveFlag = 1;
    } else {
        moveFlag = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/enemyF/action__8ccEnemyFFv.s")
#endif

// The unused declarations on the call lines produce no code or debug info.
// They move the float constants' parser nodes so that each one keeps the stale
// "contains a call" byte that gives the game's load order (compiler decomp,
// answers round 11). Checked natively and in both of wibo's heap layouts.
void ccEnemyF::exclusive()
{
    if (wc) {
        wc->ctrl(this);
    }
    if (dc) {
        dc->ctrl(this, 0);
    }
    if (eneType == 2) {
        if (actNum == 6 && (atkNum == 2 || atkNum == 3)) {
            if (actCnt < 50) {
                struct zzS0_0 { int a; }; ccSetDist(&yoffs, -300.0f, 0.04f);
            } else {
                ccSetDist(&yoffs, 0.0f, 0.1f);
            }
        } else {
            ccSetDist(&yoffs, 0.0f, 0.1f);
        }
    }
}

void ccEnemyF::note(ccAnmNote* note)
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
