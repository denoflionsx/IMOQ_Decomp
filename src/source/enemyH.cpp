#line 2 "D:\\usr\\RpgUS\\prog\\source\\enemyH.cpp"
#include "source/enemy_entry.h"
#include "source/calc.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#ifdef VERSION_JP
#include "system/font.h"
#endif
#include "source/enemy.h"
#include "source/enemy_cleanup.h"

#ifdef VERSION_JP
extern ccChunkName ehkzAnmTbl[11];
#endif

class ccEnemyH : public ccEnemy {
public:
    /* 0x340, JP 0x360 */ ccEnemyWeaponCtrl* wc;
#ifndef VERSION_JP
    /* 0x344 */ ccEnemyDustCtrl* dc;
#endif
    /* 0x348, JP 0x364 */ ccEnemyBreath* br[2];

    ccEnemyH(ccEntry* ent);
    void think();
    void action();
    void moveEH();
    void exclusive();
    void exclEHK();
    void note(ccAnmNote* note);
}; /* size 0x350, JP 0x370 */
#ifdef VERSION_JP
typedef char check_size_ccEnemyH[sizeof(ccEnemyH) == 0x370 ? 1 : -1];
#else
typedef char check_size_ccEnemyH[sizeof(ccEnemyH) == 0x350 ? 1 : -1];
#endif

ccChunkName ehx1AnmTbl[11] = {
    "ANM_ehx1atc0", "", "", "", "", "", "ANM_ehx1nut0", "ANM_ehx1mov0", "ANM_ehx1dmg0", "ANM_ehx1dmg1", "ANM_ehx1dwn0",
};

ccChunkName ehs1AnmTbl[11] = {
    "ANM_ehs1atc0", "ANM_ehs1atc1", "ANM_ehs1mag0", "ANM_ehs1mag0", "", "", "ANM_ehs1nut0", "ANM_ehs1mov0", "ANM_ehs1dmg0", "ANM_ehs1dmg1", "ANM_ehs1dwn0",
};

ccChunkName ehh1AnmTbl[11] = {
    "ANM_ehh1atc0", "ANM_ehh1atc1", "ANM_ehh1mag0", "ANM_ehh1mag0", "", "", "ANM_ehh1nut0", "ANM_ehh1mov0", "ANM_ehh1dmg0", "ANM_ehh1dmg1", "ANM_ehh1dwn0",
};

ccChunkName ehk1AnmTbl[11] = {
    "ANM_ehk1atc0", "ANM_ehk1atc1", "", "", "ANM_ehk1ski0", "", "ANM_ehk1nut0", "ANM_ehk1mov0", "ANM_ehk1dmg0", "ANM_ehk1dmg1", "ANM_ehk1dwn0",
};

#ifdef VERSION_JP
static ccEnemyBrParam ehkBrParam[1] = { { 32, 48, 108, 1, { 30.0f, 0.0f, 0.0f, 3.0f }, { -0.03f, 0.0f, 0.0f, -0.04f }, { -0.04f, 0.0f, 0.0f, -0.02f } } };

static ccEnemyBrInfo ehkBreathInfo[2] = { { 1, 196, 0, 0, "OBJ_neckr04", "EFF_ehk1fire", "" }, { 1, 196, 0, 0, "OBJ_neckl04", "EFF_ehk1fire", "" } };

static ccEnemyWpInfo ehs1WpInfo[2] = {
    { "", "OBJ_t0 l foot", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 60.0f, 120.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r foot", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 60.0f, 120.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo ehh1WpInfo[1] = {
    { "", "OBJ_t0 head", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 80.0f, 0.0f, 1.0f } } },
};
#else
ccChunkName ehkzAnmTbl[11] = {
    "ANM_ehkzatc0", "ANM_ehkzatc1", "", "", "ANM_ehkzski0", "", "ANM_ehkznut0", "ANM_ehkzmov0", "ANM_ehkzdmg0", "ANM_ehkzdmg1", "ANM_ehkzdwn0",
};

static ccEnemyBrParam ehkBrParam[1] = { { 24, 48, 108, 0, { 50.0f, 0.0f, 0.0f, 2.5f }, { -0.03f, 0.0f, 0.0f, 0.08f }, { -0.04f, 0.0f, 0.0f, -0.08f } } };

static ccEnemyBrInfo ehkBreathInfo[2] = {
    { 1, 204, 0, 0, "OBJ_neckr04", "EFF_ehk1fire", "" },
    { 1, 204, 0, 0, "OBJ_neckl04", "EFF_ehk1fire", "" },
};

static ccEnemyWpInfo ehx1WpInfo[1] = {
    { "", "OBJ_t0 head", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 100.0f, 100.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo ehs1WpInfo[4] = {
    { "", "OBJ_t0 l foot", 0x1992, 1.0f, 0.0f, 0, 1, 1, { { 60.0f, 120.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r foot", 0x1992, 1.0f, 0.0f, 0, 1, 1, { { 60.0f, 120.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 l finger0", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r finger0", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo ehh1WpInfo[3] = {
    { "", "OBJ_t0 head", 0x1992, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 80.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1F92, 0.5f, 0.0f, 0, 1, 1, { { 40.0f, 30.0f, 20.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1F92, 0.5f, 0.0f, 0, 1, 1, { { 40.0f, 30.0f, -20.0f, 1.0f } } },
};
#endif

static ccEnemyWpInfo ehk1WpInfo[3] = {
#ifdef VERSION_JP
    { "", "OBJ_neckl3", 0x192, 1.0f, 0.0f, 0, 1, 1, { { 140.0f, 0.0f, -30.0f, 1.0f } } },
    { "", "OBJ_neckr3", 0x192, 1.0f, 0.0f, 0, 1, 1, { { 140.0f, 0.0f, -30.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x192, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 150.0f, 0.0f, 1.0f } } },
#else
    { "", "OBJ_neckl3", 0x192, 1.2f, 0.0f, 0, 1, 1, { { 140.0f, 0.0f, -30.0f, 1.0f } } },
    { "", "OBJ_neckr3", 0x192, 1.2f, 0.0f, 0, 1, 1, { { 140.0f, 0.0f, -30.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x192, 1.2f, 0.0f, 0, 1, 1, { { 0.0f, 150.0f, 0.0f, 1.0f } } },
#endif
};

static ccEnemyDustInfo ehh1DustInfo[1] = {
    { 10, 8, 30, 8, 32, 40, 3.0f, 5.0f, { 100.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ehk1DustInfo[1] = {
    { 10, 8, 30, 8, 28, 40, 4.0f, 50.0f, { 0.0f, -180.0f, 0.0f, 1.0f } },
};

static void ccDestEnemyH(ccEntryObj* obj);

ccChar* ccEntryEnemyH(ccEntry* ent)
{
    ccEnemy* ew;

    ew = new ccEnemyH(ent);
    return ew;
}

static void ccDestEnemyH(ccEntryObj* obj)
{
    ccEnemyH* gw;
    int i;
    ccEnemyWeaponCtrl* wc;
    gw = (ccEnemyH*)obj;

    wc = gw->wc;
    ccDeleteEnemyResource(wc);

#ifndef VERSION_JP
    ccEnemyDustCtrl* dc = gw->dc;
    ccDeleteEnemyResource(dc);
#endif

    ccEnemyBreath* br;
    for (i = 0; i < 2; i++) {
        br = gw->br[i];
        ccDeleteEnemyResource(br);
    }
}

ccEnemyH::ccEnemyH(ccEntry* ent)
{
    ccEnemyBrInfo* bi;
    initEnemy(ent);

    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;

    switch (eneId) {
    case 167:
        eneType = 0;
        break;
    case 168:
    case 169:
    case 170:
        eneType = 1;
        break;
    case 171:
    case 172:
    case 173:
        eneType = 2;
        break;
    case 174:
    case 175:
#ifdef VERSION_JP
    case 176:
#endif
    case 177:
        eneType = 3;
#ifndef VERSION_JP
        break;

    case 176:
        eneType = 4;
#endif
        break;
    }

    int i;
    for (i = 0; i < 2; i++) {
        br[i] = 0;
    }

#ifdef VERSION_JP
    if (eneType == 3) {
#else
    if (eneType == 3 || eneType == 4) {
#endif
        for (i = 0; i < 2; i++) {
            br[i] = new ccEnemyBreath;
            if (br[i]) {
                bi = &ehkBreathInfo[i];

                bi->objp = (ccObj*)clump->GetObjAdrsF(bi->objName, 0, 0);
                bi->ccsc = ccsc;

                br[i]->initBreath(bi);
            }
        }
    }

    wc = 0;
#ifndef VERSION_JP
    switch (eneType) {
    case 0:
        wc = new ccEnemyWeaponCtrl(1, ehx1WpInfo, this);
        break;

    case 1:
        wc = new ccEnemyWeaponCtrl(4, ehs1WpInfo, this);
        break;

    case 2:
        wc = new ccEnemyWeaponCtrl(3, ehh1WpInfo, this);
        break;

    case 3:
    case 4:
        wc = new ccEnemyWeaponCtrl(3, ehk1WpInfo, this);
        break;
    }

    dc = 0;
#endif
    switch (eneType) {
#ifdef VERSION_JP
    case 0:
        break;

    case 1:
        wc = new ccEnemyWeaponCtrl(2, ehs1WpInfo, this);
        break;
#endif
    case 2:
#ifdef VERSION_JP
        wc = new ccEnemyWeaponCtrl(1, ehh1WpInfo, this);
#else
        dc = new ccEnemyDustCtrl(1, ehh1DustInfo, this);
#endif
        break;
    case 3:
#ifdef VERSION_JP
        wc = new ccEnemyWeaponCtrl(3, ehk1WpInfo, this);
#else
    case 4:
        dc = new ccEnemyDustCtrl(1, ehk1DustInfo, this);
#endif
        break;
    }

    destFunc = ccDestEnemyH;
}

void ccEnemyH::think()
{
    defaultThink();
}

void ccEnemyH::action()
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

    moveEH();

    if (anmNum == 7) {
        moveFlag = 1;
    }
    else {
        moveFlag = 0;
    }
}

void ccEnemyH::moveEH()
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
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 1, 1, 1)
#endif
        if (!(actCnt & 0xF)) {
            ccSetRadDisperse(&targetDirc, 1.5707964f);
        }
        actFollow(targetDirc, 0.01f, 0.5f * maxSpd, 0.06f, 1.0f);
        break;
    case 3:

        if (targetFlag) {
#ifdef VERSION_US
#pragma stale_hascall(0, 1)
#endif
            actFollow(targetDirc, 0.03f, maxSpd, 0.02f, 1.5f);
        }
        break;
    case 1:

        actEscape();
        break;
    case 4:

#ifdef VERSION_US
#pragma stale_hascall(0, 0, 1)
#endif

        actFollow(baseDirc, 0.06f, 0.5f * maxSpd, 0.1f, 1.0f);
        break;
    case 5:
#ifdef VERSION_US
#pragma stale_hascall(0, 1)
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
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        }
        break;
    case 7:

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

void ccEnemyH::exclusive()
{
    if (wc) {
        wc->ctrl(this);
    }

#ifdef VERSION_JP
    switch (eneType) {
    case 2:
        ccEnemyGenerateDust(1, ehh1DustInfo, this);
        break;
    case 3:
        ccEnemyGenerateDust(1, ehk1DustInfo, this);
        break;
    }
#else
    if (dc) {
        dc->ctrl(this, 0);
    }
#endif

    switch (eneType) {
    case 3:
#ifndef VERSION_JP
    case 4:
#endif
        exclEHK();
        break;
    }
}

void ccEnemyH::exclEHK()
{
    ccEnemyBrParam* bp;
    int i;
    if (dispSW) {
#ifdef VERSION_JP
        bp = ehkBrParam;
#endif
        for (i = 0; i < 2; i++) {
            br[i]->ctrlBreath();
        }

        if (targetFlag && actNum == 6 && atkNum == 4) {
#ifdef VERSION_JP
            if (actCnt == bp->start) {
                font->MakePacketStr("", 0);
            }
            if (actCnt >= bp->start && actCnt <= bp->end && !(actCnt & bp->inter)) {
                for (i = 0; i < 2; i++) {
                    br[i]->setBreath(bp);
                }
            }
#else
            bp = ehkBrParam;

            br[actCnt & 1]->setBreath(bp, this);
#endif
        }
    }
}

void ccEnemyH::note(ccAnmNote* note)
{
    if (wc) {
        wc->note(this, note);
    }
}
