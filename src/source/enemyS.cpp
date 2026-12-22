#line 2 "D:\\usr\\RpgUS\\prog\\source\\enemyS.cpp"
#include "source/enemy_entry.h"
#include "source/calc.h"
#include "system/libccs2.h"
#include "source/enemy.h"
#include "source/enemy_cleanup.h"

#ifdef VERSION_JP
extern ccChunkName est1AnmTbl[11];
#endif

class ccEnemyS : public ccEnemy {
public:
    /* 0x340, JP 0x360 */ ccEnemyWeaponCtrl* wc;
#ifndef VERSION_JP
    /* 0x344 */ ccEnemyDustCtrl* dc;
#endif

    ccEnemyS(ccEntry* ent);
    void think();
    void action();
    void moveES();
    void exclusive();
    void note(ccAnmNote* note);
}; /* size 0x350, JP 0x370 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_ccEnemyS[sizeof(ccEnemyS) == 0x370 ? 1 : -1];
#else
typedef char check_size_ccEnemyS[sizeof(ccEnemyS) == 0x350 ? 1 : -1];
#endif
#endif

ccChunkName esx1AnmTbl[11] = {
    "ANM_esx1atc0", "", "", "", "", "", "ANM_esx1nut0", "ANM_esx1mov0", "ANM_esx1dmg0", "ANM_esx1dmg0", "ANM_esx1dwn0",
};

ccChunkName esf1AnmTbl[11] = {
    "ANM_esf1atc0", "ANM_esf1atc1", "", "", "ANM_esf1ski0", "", "ANM_esf1nut0", "ANM_esf1mov0", "ANM_esf1dmg0", "ANM_esf1dmg1", "ANM_esf1dwn0",
};

ccChunkName ess1AnmTbl[11] = {
    "ANM_ess1atc0", "ANM_ess1atc1", "ANM_ess1mag0", "ANM_ess1mag0", "", "", "ANM_ess1nut0", "ANM_ess1mov0", "ANM_ess1dmg0", "ANM_ess1dmg1", "ANM_ess1dwn0",
};

#ifndef VERSION_JP
ccChunkName est1AnmTbl[11] = {
    "ANM_est1atc0", "ANM_est1atc1", "ANM_est1mag0", "ANM_est1mag0", "", "", "ANM_est1nut0", "ANM_est1mov0", "ANM_est1dmg0", "ANM_est1dmg1", "ANM_est1dwn0",
};

static ccEnemyWpInfo esx1WpInfo[1] = {
    { "", "OBJ_t0snake07", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 100.0f, 1.0f } } },
};
#endif

static ccEnemyWpInfo esf1WpInfo[3] = {
#ifdef VERSION_JP
    { "", "OBJ_sword01", 0x19D6, 0.8f, -1.0f, 2, 12, 4,
      { { 0.0f, 0.0f, 0.0f, 1.0f }, { -18.0f, -148.0f, 0.0f, 1.0f }, { -10.0f, -177.0f, 0.0f, 1.0f }, { 43.0f, -199.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 ﾎﾟﾆｰﾃｰﾙ 23", 0x1992, 0.8f, 0.0f, 0, 1, 1, { { 30.0f, 5.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 ﾎﾟﾆｰﾃｰﾙ 13", 0x1992, 0.8f, 0.0f, 0, 1, 1, { { 30.0f, 5.0f, 0.0f, 1.0f } } },
#else
    { "",
      "OBJ_sword01",
      0x19D6,
      0.8f,
      0.0f,
      2,
      16,
      4,
      { { 0.0f, 0.0f, 0.0f, 1.0f }, { -18.0f, -148.0f, 0.0f, 1.0f }, { -10.0f, -177.0f, 0.0f, 1.0f }, { 43.0f, -199.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 \xCE\xDF\xC6\xB0\xC3\xB0\xD9 23", 0x1992, 0.8f, 0.0f, 0, 1, 1, { { 30.0f, 5.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 \xCE\xDF\xC6\xB0\xC3\xB0\xD9 13", 0x1992, 0.8f, 0.0f, 0, 1, 1, { { 30.0f, 5.0f, 0.0f, 1.0f } } },
#endif
};

#ifdef VERSION_JP
static ccEnemyWpInfo ess1WpInfo[1] = {
    { "", "OBJ_t0 head", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 60.0f, 0.0f, 1.0f } } },
};

static ccEnemyDustInfo ess1DustInfo[2] =
#else
static ccEnemyWpInfo ess1WpInfo[3] = {
    { "", "OBJ_t0 head", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 100.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 l hand", 0x612, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r hand", 0x612, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo est1WpInfo[4] = {
    { "", "OBJ_tail12", 0x1992, 0.7f, 0.0f, 0, 1, 1, { { -150.0f, -50.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 tail3", 0x1992, 0.7f, 0.0f, 0, 1, 1, { { 150.0f, 50.0f, 0.0f, 1.0f } } },
    { "", "OBJ_tail07", 0x1992, 0.7f, 0.0f, 0, 1, 1, { { 150.0f, 50.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r hand", 0x612, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 0.0f, 0.0f, 1.0f } } },
};

static ccEnemyDustInfo ess1DustInfo[3] =
#endif
{
    { 10, 8, 30, 8, 48, 56, 4.0f, 0.0f, { 50.0f, 400.0f, 0.0f, 1.0f } },
    { 10, 8, 30, 8, 72, 88, 4.0f, 0.0f, { -150.0f, -150.0f, 0.0f, 1.0f } },
#ifndef VERSION_JP
    { 7, 4, 30, 14, 0, 80, 3.0f, 20.0f, { 0.0f, -100.0f, 0.0f, 1.0f } },
#endif
};

#ifndef VERSION_JP
static ccEnemyDustInfo est1DustInfo[5] = {
    { 10, 8, 20, 8, 34, 42, 2.0f, 0.0f, { 150.0f, -230.0f, 0.0f, 1.0f } }, { 10, 8, 20, 8, 40, 48, 2.0f, 0.0f, { -200.0f, -220.0f, 0.0f, 1.0f } },
    { 10, 8, 30, 8, 60, 68, 2.0f, 0.0f, { 0.0f, -300.0f, 0.0f, 1.0f } },   { 10, 8, 20, 8, 35, 43, 1.5f, 0.0f, { 0.0f, 180.0f, 0.0f, 1.0f } },
    { 7, 4, 30, 14, 0, 70, 2.5f, 20.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};
#endif

static void ccDestEnemyS(ccEntryObj* obj);

ccChar* ccEntryEnemyS(ccEntry* ent)
{
    ccEnemy* ew;

    ew = new ccEnemyS(ent);
    return ew;
}

static void ccDestEnemyS(ccEntryObj* obj)
{
    ccEnemyS* gw;
    ccEnemyWeaponCtrl* wc;
    gw = (ccEnemyS*)obj;

    wc = gw->wc;
    ccDeleteEnemyResource(wc);

#ifndef VERSION_JP
    ccEnemyDustCtrl* dc = gw->dc;
    ccDeleteEnemyResource(dc);
#endif
}

ccEnemyS::ccEnemyS(ccEntry* ent)
{
    initEnemy(ent);

    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;

    switch (eneId) {
    case 229:
        eneType = 0;
        break;
    case 230:
    case 231:
    case 232:
        eneType = 1;
        break;
    case 233:
    case 234:
    case 235:
        eneType = 2;
        break;
    case 236:
    case 237:
    case 238:
        eneType = 3;
        break;
    }

    wc = 0;
    switch (eneType) {
    case 0:
#ifndef VERSION_JP
        wc = new ccEnemyWeaponCtrl(1, esx1WpInfo, this);
#endif
        break;

    case 1:
        wc = new ccEnemyWeaponCtrl(3, esf1WpInfo, this);
        break;

    case 2:
#ifdef VERSION_JP
        wc = new ccEnemyWeaponCtrl(1, ess1WpInfo, this);
#else
        wc = new ccEnemyWeaponCtrl(3, ess1WpInfo, this);
#endif
        break;

    case 3:
#ifndef VERSION_JP
        wc = new ccEnemyWeaponCtrl(4, est1WpInfo, this);
#endif
        break;
    }

#ifndef VERSION_JP
    dc = 0;
    switch (eneType) {
    case 2:
        dc = new ccEnemyDustCtrl(3, ess1DustInfo, this);
        break;
    case 3:
        dc = new ccEnemyDustCtrl(5, est1DustInfo, this);
        break;
    }
#endif

    destFunc = ccDestEnemyS;
}

void ccEnemyS::think()
{
    defaultThink();
}

void ccEnemyS::action()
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
        }
        else {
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

    moveES();

    if (anmNum == 7) {
        moveFlag = 1;
    }
    else {
        moveFlag = 0;
    }
}

void ccEnemyS::moveES()
{
    switch (actNum) {
    case 0:
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 1, 1)
#endif
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        }
        else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 2:

        if (!(actCnt & 0xF)) {
            ccSetRadDisperse(&targetDirc, 1.5707964f);
        }

#ifdef VERSION_JP
        actFollow(targetDirc, 0.01f, 0.5f * maxSpd, 0.06f, 1.0f);
#else
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 1, 1)
#endif

        switch (eneType) {
        case 0:
        case 1:
            actFollow(targetDirc, 0.05f, 0.5f * maxSpd, 0.06f, 1.0f);
            break;
        case 3:
            actFollow(targetDirc, 0.03f, 0.5f * maxSpd, 0.03f, 1.2f);
            break;
        case 2:
            actFollow(targetDirc, 0.02f, 0.5f * maxSpd, 0.02f, 1.5f);
            break;
        }
#endif

        break;
    case 3:

        if (targetFlag) {
            actFollow(targetDirc, 0.03f, maxSpd, 0.02f, 1.0f);
        }
        break;
    case 1:

#ifdef VERSION_JP
        actEscape();
#else
        switch (eneType) {
        case 0:
        case 1:
        case 3:
            actEscape();
            break;
        case 2:
            actEscape(2, 0.3f);
            break;
        }
#endif
        break;
    case 4:

#ifdef VERSION_US
#pragma stale_hascall(1, 0, 0, 1)
#endif

        actFollow(baseDirc, 0.06f, 0.5f * maxSpd, 0.1f, 1.0f);
        break;
    case 5:
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 1)
#endif
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 1.0f);
        }
        else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 6:

        if (targetFlag) {
            switch (eneId) {
            case 89:
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 1, 1, 1)
#endif

                if (atkCnt < 48 && targetDist > 200.0f) {
                    actFollow(targetDirc, 0.08f, 30.0f, 0.3f, 0.0f);
                }
                else {
                    actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
                }
                break;
            default:

                actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
                break;
            }
        }

        break;
    case 7:
#ifdef VERSION_US
#pragma stale_hascall(0, 1)
#endif

        ccSetDist(&speed, 0.0f, 0.5f);
        break;
    case 8:
#ifdef VERSION_US
#pragma stale_hascall(0, 1)
#endif

        ccSetDist(&speed, 0.0f, 0.5f);
        break;
    case 9:
        break;
    }
}

void ccEnemyS::exclusive()
{
    if (wc) {
        wc->ctrl(this);
    }

#ifdef VERSION_JP
    switch (eneType) {
    case 2:
        ccEnemyGenerateDust(2, ess1DustInfo, this);
        break;
    }
#else
    if (dc) {
        dc->ctrl(this, 0);
    }
#endif
}

void ccEnemyS::note(ccAnmNote* note)
{
    if (wc) {
        wc->note(this, note);
    }
}
