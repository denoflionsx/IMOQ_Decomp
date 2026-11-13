#line 2 "D:\\usr\\RpgUS\\prog\\source\\enemyC.cpp"
#include "libvu0.h"
#include "source/calc.h"
#define ENEMY_ACT_ESCAPE_TYPE
#include "source/enemy.h"
#include "source/enesub.h"
#include "source/sndlib.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

class ccEnemyC : public ccEnemy {
public:
    /* 0x340 */ float driftAngle;
    /* 0x344 */ float driftBrake;
    /* 0x348 */ ccEnemyWeaponCtrl* wc;
    /* 0x34C */ ccEnemyDustCtrl* dc;

    ccEnemyC(ccEntry* ent);
    void think();
    void action();
    void moveEC();
    void moveECS();
    void exclusive();
    void note(ccAnmNote* note);
}; /* size 0x350 */
typedef char check_size_ccEnemyC[sizeof(ccEnemyC) == 0x350 ? 1 : -1];

char ecx1AnmTbl[11][30] = {
    "ANM_ecx1atc0", "", "", "", "", "", "ANM_ecx1nut0", "ANM_ecx1mov0", "ANM_ecx1dmg0", "ANM_ecx1dmg0", "ANM_ecx1dwn0",
};

char ecc1AnmTbl[11][30] = {
    "ANM_ecc1atc0", "", "ANM_ecc1mag0", "ANM_ecc1mag0", "", "", "ANM_ecc1nut0", "ANM_ecc1mov0", "ANM_ecc1dmg0", "ANM_ecc1dmg0", "ANM_ecc1dwn0",
};

char ecm1AnmTbl[11][30] = {
    "ANM_ecm1atc0", "ANM_ecm1atc1", "ANM_ecm1mag0", "ANM_ecm1mag0", "", "", "ANM_ecm1nut0", "ANM_ecm1mov0", "ANM_ecm1dmg0", "ANM_ecm1dmg1", "ANM_ecm1dwn0",
};

char ecs1AnmTbl[11][30] = {
    "ANM_ecs1atc0", "ANM_ecs1atc1", "", "", "ANM_ecs1ski0", "", "ANM_ecs1nut0", "ANM_ecs1mov0", "ANM_ecs1dmg0", "ANM_ecs1dmg1", "ANM_ecs1dwn0",
};

static ccEnemyWpInfo ecx1WpInfo[1] = {
    { "", "OBJ_ecx1onig", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 50.0f, 100.0f, 1.0f } } },
};

static ccEnemyWpInfo ecc1WpInfo[2] = {
    { "", "OBJ_ecc1cro05", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 50.0f, -220.0f, 0.0f, 1.0f } } },
    { "", "OBJ_ecc1cro0", 0x1F92, 1.0f, 0.0f, 0, 1, 1, { { 50.0f, -220.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo ecm1WpInfo[2] = {
    { "",
      "OBJ_t0 l finger0",
      0x1FD6,
      1.0f,
      -1.0f,
      2,
      12,
      4,
      { { -45.0f, 65.0f, 0.0f, 1.0f }, { -20.0f, 10.0f, 0.0f, 1.0f }, { 0.0f, -8.0f, 0.0f, 1.0f }, { 75.0f, 0.0f, 0.0f, 1.0f } } },
    { "",
      "OBJ_t0 r finger0",
      0x1FD6,
      1.0f,
      -1.0f,
      2,
      12,
      4,
      { { -45.0f, 65.0f, 0.0f, 1.0f }, { -20.0f, 10.0f, 0.0f, 1.0f }, { 0.0f, -8.0f, 0.0f, 1.0f }, { 75.0f, 0.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo ecs1WpInfo[2] = {
    { "", "OBJ_t0 head", 0x1992, 1.5f, 0.0f, 0, 1, 1, { { 100.0f, 250.0f, 0.0f, 1.0f } } },
    { "",
      "OBJ_t0 tail4",
      0x8D6,
      1.5f,
      0.0f,
      2,
      12,
      4,
      { { -200.0f, -40.0f, 0.0f, 1.0f }, { -30.0f, -40.0f, 0.0f, 1.0f }, { -15.0f, -50.0f, 0.0f, 1.0f }, { 280.0f, -10.0f, 0.0f, 1.0f } } },
};

static ccEnemyDustInfo ecc1DustInfo[1] = {
    { 10, 8, 30, 8, 8, 24, 4.0f, 0.0f, { 100.0f, 100.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo ecs1DustInfo[4] = {
    { 10, 8, 30, 8, 8, 24, 4.0f, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 10, 6, 30, 4, 30, 38, 4.0f, 0.0f, { 0.0f, 500.0f, 0.0f, 1.0f } },
    { 1, 6, 20, 1, 38, 40, 3.0f, 0.0f, { 200.0f, -300.0f, 0.0f, 1.0f } },
    { 1, 6, 20, 1, 38, 40, 3.0f, 0.0f, { -200.0f, -300.0f, 0.0f, 1.0f } },
};

static float wheelPos[4][4] = {
    { 200.0f, -300.0f, 0.0f, 1.0f },
    { -200.0f, -300.0f, 0.0f, 1.0f },
    { 130.0f, 200.0f, 0.0f, 1.0f },
    { -130.0f, 200.0f, 0.0f, 1.0f },
};

static void ccDestEnemyC(ccEntryObj* obj);

ccChar* ccEntryEnemyC(ccEntry* ent)
{
    ccEnemy* ew;

    ew = new ccEnemyC(ent);
    return ew;
}

static void ccDestEnemyC(ccEntryObj* obj)
{
    ccEnemyC* gw;
    ccEnemyWeaponCtrl* wc;
    ccEnemyDustCtrl* dc;

    gw = (ccEnemyC*)obj;
    wc = gw->wc;
    if (wc) {
        delete wc;
    }

    dc = gw->dc;
    if (dc) {
        delete dc;
    }
}

ccEnemyC::ccEnemyC(ccEntry* ent)
{
    initEnemy(ent);
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch (eneId) {
    case 79:
        eneType = 0;
        break;
    case 80:
    case 81:
    case 82:
        eneType = 1;
        break;
    case 83:
    case 84:
    case 85:
        eneType = 2;
        break;
    case 86:
    case 87:
    case 88:
        eneType = 3;
        break;
    }

    wc = 0;
    switch (eneType) {
    case 0:
        wc = new ccEnemyWeaponCtrl(1, ecx1WpInfo, this);
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl(2, ecc1WpInfo, this);
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl(2, ecm1WpInfo, this);
        break;
    case 3:
        wc = new ccEnemyWeaponCtrl(2, ecs1WpInfo, this);
        break;
    }

    dc = 0;
    switch (eneType) {
    case 1:
        dc = new ccEnemyDustCtrl(1, ecc1DustInfo, this);
        break;
    case 3:
        dc = new ccEnemyDustCtrl(4, ecs1DustInfo, this);
        break;
    }

    destFunc = ccDestEnemyC;
}

void ccEnemyC::think()
{
    defaultThink();
}

void ccEnemyC::action()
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

    switch (eneType) {
    case 0:
    case 1:
    case 2:
        moveEC();
        break;
    case 3:
        moveECS();
        break;
    }

    if (anmNum == 7) {
        moveFlag = 1;
    }
    else {
        moveFlag = 0;
    }
}

// FAKEMATCH
void ccEnemyC::moveEC()
{
    switch (actNum) {
    case 0:
        if (targetFlag) {
            struct zzS5_0 {
                int a;
            };
            struct zzS5_1 {
                int a;
            };
#pragma stale_hascall(0, 0, 1, 1)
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

        struct zzS4_0 {
            int a;
        };
#pragma stale_hascall(0, 0, 0, 1)
        actFollow(targetDirc, 0.01f, 0.5f * maxSpd, 0.06f, 1.0f);
        break;
    case 3:
        if (targetFlag) {
            typedef int zzT3_0;
            typedef int zzT3_1;
#pragma stale_hascall(0, 1)
            actFollow(targetDirc, 0.03f, maxSpd, 0.02f, 1.0f);
        }
        break;
    case 1:
        actEscape();
        break;
    case 4:
        enum {
            zzE2_0 = 1
        };
        enum {
            zzE2_1 = 1
        };
        enum {
            zzE2_2 = 1
        };
        enum {
            zzE2_3 = 1
        };
        enum {
            zzE2_4 = 1
        };
        struct zzS2_5 {
            int a;
        };
        struct zzS2_6 {
            int a;
        };
#pragma stale_hascall(0, 0, 1, 1)
        actFollow(baseDirc, 0.06f, 0.5f * maxSpd, 0.1f, 1.0f);
        break;
    case 5:
        if (targetFlag) {
            struct zzS1_0 {
                int a;
            };
#pragma stale_hascall(0, 1)
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 1.0f);
        }
        else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 6:
        if (targetFlag) {
            typedef int zzT0_0;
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

// FAKEMATCH
void ccEnemyC::moveECS()
{
    float ldirc;

    switch (actNum) {
    case 0:
        if (targetFlag) {
            enum {
                zzE3_0 = 1
            };
            enum {
                zzE3_1 = 1
            };
            enum {
                zzE3_2 = 1
            };
            enum {
                zzE3_3 = 1
            };
            enum {
                zzE3_4 = 1
            };
            enum {
                zzE3_5 = 1
            };
            enum {
                zzE3_6 = 1
            };
            enum {
                zzE3_7 = 1
            };
            enum {
                zzE3_8 = 1
            };
            enum {
                zzE3_9 = 1
            };
            enum {
                zzE3_10 = 1
            };
            enum {
                zzE3_11 = 1
            };
            enum {
                zzE3_12 = 1
            };
            enum {
                zzE3_13 = 1
            };
            enum {
                zzE3_14 = 1
            };
            enum {
                zzE3_15 = 1
            };
            enum {
                zzE3_16 = 1
            };
            enum {
                zzE3_17 = 1
            };
            enum {
                zzE3_18 = 1
            };
            enum {
                zzE3_19 = 1
            };
            enum {
                zzE3_20 = 1
            };
            enum {
                zzE3_21 = 1
            };
            enum {
                zzE3_22 = 1
            };
            enum {
                zzE3_23 = 1
            };
            enum {
                zzE3_24 = 1
            };
            enum {
                zzE3_25 = 1
            };
            enum {
                zzE3_26 = 1
            };
            enum {
                zzE3_27 = 1
            };
            enum {
                zzE3_28 = 1
            };
            enum {
                zzE3_29 = 1
            };
            enum {
                zzE3_30 = 1
            };
            enum {
                zzE3_31 = 1
            };
            enum {
                zzE3_32 = 1
            };
            enum {
                zzE3_33 = 1
            };
            enum {
                zzE3_34 = 1
            };
            enum {
                zzE3_35 = 1
            };
            enum {
                zzE3_36 = 1
            };
            enum {
                zzE3_37 = 1
            };
            enum {
                zzE3_38 = 1
            };
            enum {
                zzE3_39 = 1
            };
            enum {
                zzE3_40 = 1
            };
            enum {
                zzE3_41 = 1
            };
            enum {
                zzE3_42 = 1
            };
            enum {
                zzE3_43 = 1
            };
            enum {
                zzE3_44 = 1
            };
            enum {
                zzE3_45 = 1
            };
            enum {
                zzE3_46 = 1
            };
            enum {
                zzE3_47 = 1
            };
            enum {
                zzE3_48 = 1
            };
            struct zzS3_49 {
                int a;
            };
            struct zzS3_50 {
                int a;
            };
            struct zzS3_51 {
                int a;
            };
#pragma stale_hascall(0, 0, 1, 1)
            actSlide(targetDirc, 0.03f, 0.0f, 0.06f, 0.0f);
        }
        break;
    case 2:
        if (!(actCnt & 0xF)) {
            ccSetRadDisperse(&targetDirc, 1.5707964f);
        }

        enum {
            zzE2_0 = 1
        };
        enum {
            zzE2_1 = 1
        };
        enum {
            zzE2_2 = 1
        };
        enum {
            zzE2_3 = 1
        };
        enum {
            zzE2_4 = 1
        };
        enum {
            zzE2_5 = 1
        };
        enum {
            zzE2_6 = 1
        };
        enum {
            zzE2_7 = 1
        };
        enum {
            zzE2_8 = 1
        };
        enum {
            zzE2_9 = 1
        };
        enum {
            zzE2_10 = 1
        };
        enum {
            zzE2_11 = 1
        };
        enum {
            zzE2_12 = 1
        };
        enum {
            zzE2_13 = 1
        };
        enum {
            zzE2_14 = 1
        };
        enum {
            zzE2_15 = 1
        };
        enum {
            zzE2_16 = 1
        };
        enum {
            zzE2_17 = 1
        };
        enum {
            zzE2_18 = 1
        };
        enum {
            zzE2_19 = 1
        };
        enum {
            zzE2_20 = 1
        };
        enum {
            zzE2_21 = 1
        };
        enum {
            zzE2_22 = 1
        };
        enum {
            zzE2_23 = 1
        };
        enum {
            zzE2_24 = 1
        };
        enum {
            zzE2_25 = 1
        };
        enum {
            zzE2_26 = 1
        };
        enum {
            zzE2_27 = 1
        };
        enum {
            zzE2_28 = 1
        };
        enum {
            zzE2_29 = 1
        };
        enum {
            zzE2_30 = 1
        };
        enum {
            zzE2_31 = 1
        };
        enum {
            zzE2_32 = 1
        };
        enum {
            zzE2_33 = 1
        };
        enum {
            zzE2_34 = 1
        };
        enum {
            zzE2_35 = 1
        };
        enum {
            zzE2_36 = 1
        };
        enum {
            zzE2_37 = 1
        };
        enum {
            zzE2_38 = 1
        };
        enum {
            zzE2_39 = 1
        };
        enum {
            zzE2_40 = 1
        };
        enum {
            zzE2_41 = 1
        };
        enum {
            zzE2_42 = 1
        };
        enum {
            zzE2_43 = 1
        };
        enum {
            zzE2_44 = 1
        };
        enum {
            zzE2_45 = 1
        };
        enum {
            zzE2_46 = 1
        };
        enum {
            zzE2_47 = 1
        };
        enum {
            zzE2_48 = 1
        };
        enum {
            zzE2_49 = 1
        };
        enum {
            zzE2_50 = 1
        };
        enum {
            zzE2_51 = 1
        };
        enum {
            zzE2_52 = 1
        };
        enum {
            zzE2_53 = 1
        };
        enum {
            zzE2_54 = 1
        };
        enum {
            zzE2_55 = 1
        };
#pragma stale_hascall(0, 1, 0, 1)
        actSlide(targetDirc, 0.03f, 0.5f * maxSpd, 0.06f, 1.0f);
        break;
    case 3:
        if (targetFlag) {
            enum {
                zzE1_0 = 1
            };
#pragma stale_hascall(0, 1)
            actSlide(targetDirc, 0.09f, maxSpd, 0.28f, 1.0f);
        }
        break;
    case 1:
        if (actCnt == 0) {
            ccSeOn3D(0xB3, pos);
        }

        actEscape(2, 1.8f);
        break;
    case 4:
        actSlide(baseDirc, 0.06f, 0.5f * maxSpd, 0.1f, 1.0f);
        break;
    case 5:
        if (actCnt == 0) {
            ldirc = 1.5707964f;
            ldirc *= speed / maxSpd;
            optFlag0 = ccRand() & 1;
            if (targetFlag) {
                if (optFlag0) {
                    driftAngle = targetDirc + ldirc;
                }
                else {
                    driftAngle = targetDirc - ldirc;
                }
            }
            else {
                if (optFlag0) {
                    driftAngle = dirc[2] + ldirc;
                }
                else {
                    driftAngle = dirc[2] - ldirc;
                }
            }

            if (driftAngle > 3.1415927f) {
                driftAngle -= 6.2831855f;
            }

            if (driftAngle < -3.1415927f) {
                driftAngle += 6.2831855f;
            }
        }

        ldirc = driftAngle;
        actMove(dirc[2], 0.0f, ldirc, 0.1f, 0.0f, 0.1f, 0.0f);
        if (actCnt == 0) {
            ccSeOn3D(0xB3, pos);
        }

        if (!(actCnt & 7)) {
            ccSeOn3D(0x24, pos);
        }

        if (speed < 5.0f) {
            speed = 0.0f;
            actNum = 0;
            actCnt = 0;
        }
        break;
    case 6:
        if (targetFlag) {
            actSlide(targetDirc, 0.24f, 0.0f, 0.3f, 0.0f);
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

void ccEnemyC::exclusive()
{
    float lpos[4];
    float lmat[4][4];
    int i;

    if (wc) {
        wc->ctrl(this);
    }

    if (dc) {
        dc->ctrl(this, 0);
    }

    switch (eneType) {
    case 3:
        if (actNum == 5 && (actCnt & 1)) {
            for (i = 0; i < 4; i++) {
                sceVu0CopyMatrix(lmat, anm->lwMatrix);
                sceVu0CopyVector(lpos, wheelPos[i]);
                sceVu0ApplyMatrix(lpos, lmat, lpos);
                ccEnemyEffDust(lpos, 2, 3.0f, 20, eneSmoke);
            }
        }
        break;
    }
}

void ccEnemyC::note(ccAnmNote* note)
{
    if (wc) {
        wc->note(this, note);
    }
}
