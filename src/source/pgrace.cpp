#line 2 "D:\\usr\\RpgUS\\prog\\source\\pgrace.cpp"
#include "libvu0.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/gimmick.h"
#include "source/menu.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/vector.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/thread.h"
#include "source/pgrace.h"
#include "source/timing.h"

// pgrider
bool CheckRidePucciguso();
void ccPuccigusoStart(int num);
void ccPuccigusoSetPos(float* p, float* d);

// Positions by server: the ride's start, the goal, the goal camera and the
// player's place after the race.

#ifdef VERSION_JP
static sceVu0FVECTOR camPosStartDef[5];
static sceVu0FVECTOR camViewStartDef[5];
static short myRapTime[5][3];
static char* pgName[9];
#endif
static sceVu0FVECTOR playerStartPos[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },          { -1053.387f, -6024.298f, 0.0f, 1.0f }, { -2902.544f, -3602.701f, 1.0f, 1.0f },
    { 0.0f, -6612.764f, -400.0f, 1.0f }, { 1000.0f, -3363.56f, 0.0f, 1.0f },
};
static short playerDeg[5] = { 0x0, 0x4000, 0x4000, -0x8000, -0x5C00 };
static sceVu0FVECTOR playerGoalPos[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },         { -1586.93f, -5505.16f, 0.0f, 1.0f }, { -3486.2f, -3325.04f, 2.0f, 1.0f }, { -25.91f, -7438.29f, -337.99f, 1.0f },
    { 702.72f, -2614.17f, 1.0f, 1.0f },
};
static sceVu0FVECTOR playerGoalDir[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.72f, 0.0f }, { 0.0f, 0.0f, 1.5f, 0.0f }, { 0.0f, 0.0f, 1.5f, 0.0f }, { 0.0f, 0.0f, 1.65f, 0.0f },
};
static sceVu0FVECTOR camPosGoalDef[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },          { -832.81f, -5619.31f, 124.21f, 1.0f }, { -2745.63f, -3667.81f, 206.7f, 1.0f }, { 307.17f, -6652.03f, -54.47f, 1.0f },
    { 941.0f, -3552.84f, 263.0f, 1.0f },
};
static sceVu0FVECTOR camViewGoalDef[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { -1331.98f, -5639.66f, 144.52f, 1.0f },
    { -3226.85f, -3545.01f, 148.03f, 1.0f },
    { 141.76f, -7121.28f, -103.86f, 1.0f },
    { 899.29f, -3057.95f, 205.17f, 1.0f },
};
// Heights of the countdown and result models in front of the camera.
static float cdz[5] = { 0.0f, 250.0f, 250.0f, -200.0f, 250.0f };
static float goalz[5] = { 0.0f, 150.0f, 150.0f, -100.0f, 200.0f };
static sceVu0FVECTOR playerEndPos[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },         { -1883.66f, -5645.44f, 0.0f, 1.0f }, { -3510.78f, -3525.42f, 2.0f, 1.0f }, { -73.68f, -7601.63f, -338.0f, 1.0f },
    { 924.32f, -2549.96f, 1.0f, 1.0f },
};
// Result models by placing.
static char* cupAnmTbl[4] = { "", "ANM_xp_cup1_a", "ANM_xp_cup2_a", "ANM_xp_cup3_a" };
static char* txtAnmTbl[4] = { "", "ANM_xp_1st_a", "ANM_xp_2nd_a", "ANM_xp_3rd_a" };

static void pgDispCamFront(float* p, float* d, float dist, float zpos);

static inline void SetPlayerPos(float* p)
{
    sceVu0CopyVector(plw.pw->pos, p);
}

static inline void SetPlayerDirc(float* d)
{
    sceVu0CopyVector(plw.pw->dirc, d);
}

ccPgRace::ccPgRace()
{
    pgNum = -1;
    townNum = game->server;
    startTime = 0;
    startCnt = 4;
    actSw = 0;
    actGoalSw = 0;
    actGoalCnt = 0;
    score.hour = 0;
    score.min = 0;
    score.sec = 0;
    score.msec = 0;
    startFlag = 0;
    goalFlag = 0;
    endFlag = 0;
    retryFlag = 0;
    pgExitFlag = 0;
    totalCnt = 0;
    adultSw = 0;
    rapTime[0] = rapTime[1] = rapTime[2] = 0;
    rapCnt = 0;
    pgflagNum[0] = pgflagNum[1] = pgflagNum[2] = -1;
    ranking = 0;
    pgf[0] = pgflag[0];
    pgf[1] = pgflag[1];
    pgf[2] = pgflag[2];

    startLayer = new ccLayer(200, sysLayer.view);
    startLayer->SetFrame(0.0f, 0.0f, LAYER_W, LAYER_H);
    timeLayer = new ccLayer(100, sysLayer.view);
#ifdef VERSION_PAL
    timeLayer->SetFrame(0.0f, 0.0f, LAYER_W, LAYER_H);

    start = ccStream::GetCCSAdrs("xp_text" LANGUAGE_SUFFIX);
#else
    timeLayer->SetFrame(0.0f, 0.0f, LAYER_W, LAYER_H);

    start = ccStream::GetCCSAdrs("xp_text");
#endif
    startAnm = new ccAnm;
    startAnm->SetAnm((ccAnmChunk*)start->GetChunkAdrsF("ANM_xp_count_a", 0), 0);
    startAnm->SetFogSw(0);
#ifdef VERSION_PAL
    cflag = ccStream::GetCCSAdrs("xp_cup" LANGUAGE_SUFFIX);
#else
    cflag = ccStream::GetCCSAdrs("xp_cup");
#endif
    cflagAnm = new ccAnm;
    cflagAnm->SetAnm((ccAnmChunk*)cflag->GetChunkAdrsF("ANM_xpchnut0", 0), 0);
    cflagAnm->SetFogSw(0);
    cupAnm = 0;
    txtAnm = 0;
    outRankAnm = 0;
    toverAnm = 0;

#ifdef VERSION_PAL
    time = ccStream::GetCCSAdrs("xp_text" LANGUAGE_SUFFIX);
#else
    time = ccStream::GetCCSAdrs("xp_text");
#endif
    tdisp = new ccMask(8, 0);
    tdisp->SetDrawLayer(timeLayer);
#ifdef VERSION_PAL
    tdisp->SetTex("xp_text" LANGUAGE_SUFFIX, "TEX_xp_tim_1", 1);
#else
    tdisp->SetTex("xp_text", "TEX_xp_tim_1", 1);
#endif
    flagTex[0] = new ccMask(1, 0);
    flagTex[0]->SetDrawLayer(timeLayer);
#ifdef VERSION_PAL
    flagTex[0]->SetTex("xp_text" LANGUAGE_SUFFIX, "TEX_xpflag02", 1);
#else
    flagTex[0]->SetTex("xp_text", "TEX_xpflag02", 1);
#endif
    flagTex[1] = new ccMask(1, 0);
    flagTex[1]->SetDrawLayer(timeLayer);
#ifdef VERSION_PAL
    flagTex[1]->SetTex("xp_text" LANGUAGE_SUFFIX, "TEX_xpflag03", 1);
#else
    flagTex[1]->SetTex("xp_text", "TEX_xpflag03", 1);
#endif
    flagTex[2] = new ccMask(1, 0);
    flagTex[2]->SetDrawLayer(timeLayer);
#ifdef VERSION_PAL
    flagTex[2]->SetTex("xp_text" LANGUAGE_SUFFIX, "TEX_xpflag04", 1);
#else
    flagTex[2]->SetTex("xp_text", "TEX_xpflag04", 1);
#endif
    rapTex[0] = new ccMask(8, 0);
    rapTex[0]->SetDrawLayer(timeLayer);
#ifdef VERSION_PAL
    rapTex[0]->SetTex("xp_text" LANGUAGE_SUFFIX, "TEX_xp_tim_1", 1);
#else
    rapTex[0]->SetTex("xp_text", "TEX_xp_tim_1", 1);
#endif
    rapTex[1] = new ccMask(8, 0);
    rapTex[1]->SetDrawLayer(timeLayer);
#ifdef VERSION_PAL
    rapTex[1]->SetTex("xp_text" LANGUAGE_SUFFIX, "TEX_xp_tim_1", 1);
#else
    rapTex[1]->SetTex("xp_text", "TEX_xp_tim_1", 1);
#endif
    rapTex[2] = new ccMask(8, 0);
    rapTex[2]->SetDrawLayer(timeLayer);
#ifdef VERSION_PAL
    rapTex[2]->SetTex("xp_text" LANGUAGE_SUFFIX, "TEX_xp_tim_1", 1);
#else
    rapTex[2]->SetTex("xp_text", "TEX_xp_tim_1", 1);
#endif
    selSpec = 0;
    selPg = 0;
}

ccPgRace::~ccPgRace()
{
    delete startLayer;
    delete timeLayer;
    delete startAnm;
    delete cflagAnm;
    delete tdisp;
    delete flagTex[0];
    delete flagTex[1];
    delete flagTex[2];
    delete rapTex[0];
    delete rapTex[1];
    delete rapTex[2];
    if (cupAnm) {
        delete cupAnm;
    }

    if (txtAnm) {
        delete txtAnm;
    }

    // Retail tests outRankAnm and toverAnm but deletes cupAnm and txtAnm again.
    if (outRankAnm) {
        delete cupAnm;
    }

    if (toverAnm) {
        delete txtAnm;
    }
}

// Ride tuning by course, and by server for course 0.
specTable pgSpecTbl[9] = {
    { 55.0f, 0.6f, 0.06f, 0.09f }, { 62.0f, 0.3f, 0.05f, 0.05f }, { 50.0f, 1.0f, 0.1f, 0.125f }, { 60.0f, 0.2f, 0.04f, 0.08f }, { 50.0f, 1.0f, 0.1f, 0.125f },
    { 62.0f, 1.0f, 0.08f, 0.08f }, { 70.0f, 0.2f, 0.04f, 0.03f }, { 60.0f, 1.0f, 0.04f, 0.08f }, { 53.0f, 1.0f, 0.08f, 0.1f },
};
specTable pgKizokuSpecTbl[5] = {
#ifdef VERSION_JP
    { 0.0f, 0.0f, 0.0f, 0.0f }, { 55.0f, 0.6f, 0.06f, 0.09f }, { 52.0f, 0.4f, 0.06f, 0.09f }, { 65.0f, 0.8f, 0.05f, 0.05f }, { 58.0f, 0.6f, 0.06f, 0.125f },
#else
    { 0.0f, 0.0f, 0.0f, 0.0f }, { 55.0f, 0.6f, 0.06f, 0.09f }, { 52.0f, 0.4f, 0.06f, 0.09f }, { 65.0f, 0.8f, 0.05f, 0.05f }, { 56.0f, 0.6f, 0.05f, 0.08f },
#endif
};

void ccPgRace::pgInit()
{
    sceVu0FVECTOR cpos;
    sceVu0FVECTOR cview;
    sceVu0FVECTOR pdir;
    int i;

    ccPgBgmInit();
    fade = ccMenu->menuFade;
    fadeNum = fade->EntryFade(GAME_FRAMES(30), 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
    do {
        ccBreathThread(1);
    } while (fade->CheckFade(fadeNum));

    SetPlayerPos(playerStartPos[townNum]);
    ZERO_VECTOR(pdir);
    pdir[2] = DEG2RAD(playerDeg[townNum]);
    SetPlayerDirc(pdir);
    plw.pauseSW = 1;
    ccPuccigusoStart(pgNum);
    pgAdultCamera();

    changeCamera(1);
    cameraSoftReset();
    ccBreathThread(1);
    cameraGetPos(cpos, camID);
    cameraGetView(cview, camID);
    changeCamera(3);
    cameraSetPos(cpos, camID);
    cameraSetView(cview, camID);
    SetMapStatus(3, ccMenu);

    for (i = 0; i < 3; i++) {
        pgf[i]->fadeFlag = 1;
        pgf[i]->fadeCnt = 5;
        pgf[i]->actNum = 0;
        pgf[i]->touch = 0;
    }

    if (pgNum) {
        SetTune(&pgSpecTbl[pgNum]);
    }
    else {
        SetTune(&pgKizokuSpecTbl[townNum]);
    }
    selPg = pgNum;

    fade->ContinueFade(fadeNum, GAME_FRAMES(30), 0);
    do {
        ccBreathThread(1);
    } while (fade->CheckFade(fadeNum));
    fade->DeleteFade(fadeNum);
}

// Opening demo cameras by course, and by server for course 0.
static sceVu0FVECTOR pgAdultCamView[9] = {
    { 3366.51f, -4182.74f, 189.49f, 1.0f }, { 3383.06f, 128.09f, 127.48f, 0.0f },   { -2917.88f, -938.3f, 99.1f, 0.0f },
    { 304.38f, 5293.4f, 188.77f, 0.0f },    { -3442.39f, 5871.11f, 111.41f, 0.0f }, { 6443.66f, 1422.66f, -51.47f, 0.0f },
    { -4000.0f, 9240.18f, -300.0f, 0.0f },  { 604.96f, 1325.52f, 119.2f, 0.0f },    { -403.51f, 4535.63f, 195.88f, 0.0f },
};
static sceVu0FVECTOR pgAdultCamPos[9] = {
    { 3606.64f, -4607.38f, 300.0f, 1.0f },  { 3453.77f, -56.94f, 304.87f, 0.0f },   { -2574.47f, -1280.2f, 222.34f, 0.0f },
    { 154.21f, 4826.39f, 285.47f, 0.0f },   { -3029.94f, 5634.53f, 266.07f, 0.0f }, { 6514.97f, 1895.91f, 93.25f, 0.0f },
    { -3594.58f, 8938.5f, -154.29f, 0.0f }, { 563.41f, 1814.56f, 214.63f, 0.0f },   { 50.98f, 4379.08f, 333.44f, 0.0f },
};
static sceVu0FVECTOR pgKizokuCamView[5] = {
    { 0.0f, 0.0f, 0.0f, 0.0f },           { 3257.13f, -3907.46f, 113.0f, 1.0f }, { 2955.76f, -3326.79f, 191.28f, 1.0f },
    { 194.3f, -1530.06f, 141.72f, 1.0f }, { -45.75f, -1984.0f, 191.26f, 1.0f },
};
static sceVu0FVECTOR pgKizokuCamPos[5] = {
    { 0.0f, 0.0f, 0.0f, 0.0f },           { 3517.09f, -4296.35f, 289.57f, 1.0f }, { 2473.25f, -3444.17f, 249.63f, 1.0f },
    { 563.1f, -1840.98f, 273.27f, 1.0f }, { 318.84f, -2031.59f, 318.74f, 1.0f },
};

// The Grunty (pgbreed) and the race menu advance scenes 2 to 4.
void ccPgRace::pgAdultCamera()
{
    do {
        switch (adultSw) {
        case 0:
            changeCamera(3);
            if (pgNum) {
                cameraSetPos(pgAdultCamPos[pgNum], camID);
                cameraSetView(pgAdultCamView[pgNum], camID);
            }
            else {
                cameraSetPos(pgKizokuCamPos[townNum], camID);
                cameraSetView(pgKizokuCamView[townNum], camID);
            }
            adultSw++;
            fade->ContinueFade(fadeNum, GAME_FRAMES(30), 0);
            ccBgmPlay(3);
            break;
        case 1:
            do {
                ccBreathThread(1);
            } while (fade->CheckFade(fadeNum));
            fade->DeleteFade(fadeNum);
            adultSw++;
            actGoalCnt = 0;
            break;
        case 5:
#ifdef VERSION_JP
            if (actGoalCnt == 30) {
                fade = ccMenu->menuFade;
#pragma stale_hascall(0, 0, 0, 0, 0, 1, 1)
                fadeNum = fade->EntryFade(30, 0, 0x80000000, 0.0f, 0.0f, 512.0f, 448.0f);
            }
#else
            if (actGoalCnt == GAME_FRAMES(30)) {
                fade = ccMenu->menuFade;
                fadeNum = fade->EntryFade(GAME_FRAMES(30), 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
            }
#endif
            if (actGoalCnt > 60) {
                actGoalCnt = 0;
                adultSw++;
            }
            else {
                actGoalCnt++;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 6:
            break;
        }
        ccBreathThread(1);
    } while (adultSw != 6);
    ccBgmStop();
}

void ccPgRace::pgCountDown()
{
    sceVu0FVECTOR p;
    sceVu0FVECTOR d;

    if (startCnt == 0) {
        actSw++;
        startFlag = 1;
        plw.pauseSW = 0;
        changeCamera(1);
        SetMapStatus(1, ccMenu);
        ccBgmPlay(0);
    }

    if (!startFlag) {
        startTime++;
        if (startTime > 29) {
            startCnt--;
            startTime = 0;
            switch (startCnt) {
            case 3:
                ccSeOn(0xEC);
                break;
            case 2:
                ccSeOn(0xED);
                break;
            case 1:
                ccSeOn(0xEE);
                break;
            case 0:
                ccSeOn(0xEF);
                break;
            }
        }
    }

    pgDispCamFront(p, d, -800.0f, cdz[townNum]);
    ccLayer::active = startLayer;
    startAnm->AnimateForward();
    startAnm->SetMatrix_PosRotZYX(p, d);
    startAnm->Draw();
    worldman->SetActiveLayer(0);
}

void ccPgRace::pgMain()
{
    sceVu0FVECTOR p;
    sceVu0FVECTOR d;
    sceVu0FVECTOR pldirc;
    ccDummyPosRotChunk* dmy;
    float deg;
    int i;

    pgInit();
    do {
        ccBreathThread(1);
        switch (actSw) {
        case 0:
            pgCountDown();
            break;
        case 1:
            if (startCnt++ < GAME_FRAMES(30)) {
                pgDispCamFront(p, d, -800.0f, cdz[townNum]);
                ccLayer::active = startLayer;
                startAnm->AnimateForward();
                startAnm->SetMatrix_PosRotZYX(p, d);
                startAnm->Draw();
                worldman->SetActiveLayer(0);
            }
            if (goalFlag == 1) {
                actSw++;
            }
            break;
        case 2:
            if (rapCnt == 3) {
                pgGoal();
            }
            else {
                timeOver();
            }
            break;
        case 3:
            break;
        }
        timeDisp();
        checkRetry();
    } while (!endFlag);

    fade = ccMenu->menuFade;
    fadeNum = fade->EntryFade(GAME_FRAMES(30), 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
    do {
        ccBreathThread(1);
    } while (fade->CheckFade(fadeNum));
    ccBgmStop();
    pgExitFlag = 1;
    adultSw = 7;
    changeCamera(1);
    SetPanelStatus(1, ccMenu);
    SetMapStatus(1, ccMenu);
    ccSnd->pgRaceFlag = 0;
    ccSqPlayFadeIn(1, 0x100, GAME_FRAMES(30));

    for (i = 0; i < 3; i++) {
        pgf[i]->fadeFlag = 2;
        pgf[i]->fadeCnt = 15;
        pgf[i]->touch = 0;
        pgf[i]->actCnt = 0;
        pgf[i]->actNum = 1;
    }

    SetPlayerPos(playerEndPos[townNum]);
    dmy = (ccDummyPosRotChunk*)worldman->roottown->ccs->GetChunkAdrsF("DMY_merchant6", 0);
    sceVu0CopyVector(pldirc, plw.pw->dirc);
    deg = ccGetDirc(playerEndPos[townNum], dmy->pos);
    pldirc[2] = deg;
    SetPlayerDirc(pldirc);
    ccBreathThread(1);
    cameraSoftReset();

    fade->ContinueFade(fadeNum, GAME_FRAMES(30), 0);
    do {
        ccBreathThread(1);
    } while (fade->CheckFade(fadeNum));
    fade->DeleteFade(fadeNum);
}

// All three flags passed.
void ccPgRace::pgGoal()
{
    sceVu0FVECTOR p;
    sceVu0FVECTOR d;

    switch (actGoalSw) {
    case 0:
        plw.pauseSW = 1;
        if (actGoalCnt++ > GAME_FRAMES(30)) {
            actGoalSw++;
            actGoalCnt = 0;
        }
        break;
    case 1:
        fade = ccMenu->menuFade;
        fadeNum = fade->EntryFade(GAME_FRAMES(30), 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
        do {
            ccBreathThread(1);
        } while (fade->CheckFade(fadeNum));

        ccPuccigusoSetPos(playerGoalPos[townNum], playerGoalDir[townNum]);
        SetPlayerPos(playerGoalPos[townNum]);
        SetPlayerDirc(playerGoalDir[townNum]);
        changeCamera(3);
        cameraSetPos(camPosGoalDef[townNum], camID);
        cameraSetView(camViewGoalDef[townNum], camID);
        spec.Turn2 = 1.0f;
        checkRanking();
        ccBgmStop();
        SetMapStatus(3, ccMenu);

        fade->ContinueFade(fadeNum, GAME_FRAMES(30), 0);
        do {
            ccBreathThread(1);
        } while (fade->CheckFade(fadeNum));
        fade->DeleteFade(fadeNum);

        if (ranking) {
            if (ranking == 4) {
                actGoalSw = 4;
                ccBgmPlay(6);
            }
            else {
                actGoalSw = 2;
                ccBgmPlay(4);
            }
        }
        else {
            actGoalSw = 3;
            ccBgmPlay(6);
        }
        break;
    case 2:
        pgDispCamFront(p, d, -500.0f, goalz[townNum]);
        ccLayer::active = startLayer;
        cupAnm->AnimateForward();
        cupAnm->SetMatrix_PosRotZYX(p, d);
        cupAnm->Draw();
        txtAnm->AnimateForward();
        txtAnm->SetMatrix_PosRotZYX(p, d);
        txtAnm->Draw();
        cflagAnm->AnimateForward();
        cflagAnm->SetMatrix_PosRotZYX(p, d);
        cflagAnm->Draw();
        worldman->SetActiveLayer(0);
        if (actGoalCnt++ > 190) {
            actGoalSw = 6;
            actGoalCnt = 0;
            goalFlag = 2;
            ccBgmStop();
        }
        break;
    case 3:
        pgDispCamFront(p, d, -500.0f, goalz[townNum]);
        ccLayer::active = startLayer;
        outRankAnm->AnimateForward();
        outRankAnm->SetMatrix_PosRotZYX(p, d);
        outRankAnm->Draw();
        worldman->SetActiveLayer(0);
        if (actGoalCnt++ > 180) {
            actSw++;
            actGoalSw = 5;
            goalFlag = 2;
        }
        break;
    case 4:
        pgDispCamFront(p, d, -500.0f, goalz[townNum]);
        ccLayer::active = startLayer;
        outRankAnm->AnimateForward();
        outRankAnm->SetMatrix_PosRotZYX(p, d);
        outRankAnm->Draw();
        worldman->SetActiveLayer(0);
        if (actGoalCnt++ > 180) {
            actSw++;
            actGoalSw = 5;
            goalFlag = 2;
        }
        break;
    case 6:
        if (actGoalCnt++ > 10) {
            ccBgmPlay(5);
            actSw = 5;
        }
        break;
    }
}

// Places the race time and loads the result models: cup and placing for the
// top three, else ANM_xp_out_a.
void ccPgRace::checkRanking()
{
    ranking = saveData->SetPgRaceResult(townNum, totalCnt, pgNum + 145);
    if (ranking) {
        if (ranking < 4) {
#ifdef VERSION_PAL
            cup = ccStream::GetCCSAdrs("xp_cup" LANGUAGE_SUFFIX);
#else
            cup = ccStream::GetCCSAdrs("xp_cup");
#endif
            if (!cupAnm) {
                cupAnm = new ccAnm;
            }
            cupAnm->SetAnm((ccAnmChunk*)cup->GetChunkAdrsF(cupAnmTbl[ranking], 0), 0);
            cupAnm->SetFogSw(0);
#ifdef VERSION_PAL
            txt = ccStream::GetCCSAdrs("xp_cup" LANGUAGE_SUFFIX);
#else
            txt = ccStream::GetCCSAdrs("xp_cup");
#endif
            if (!txtAnm) {
                txtAnm = new ccAnm;
            }
            txtAnm->SetAnm((ccAnmChunk*)txt->GetChunkAdrsF(txtAnmTbl[ranking], 0), 0);
            txtAnm->SetFogSw(0);
        }
        else {
            if (!outRankAnm) {
                outRankAnm = new ccAnm;
            }
            outRankAnm->SetAnm((ccAnmChunk*)time->GetChunkAdrsF("ANM_xp_out_a", 0), 0);
            outRankAnm->SetFogSw(0);
        }
    }
    else {
        if (!outRankAnm) {
            outRankAnm = new ccAnm;
        }
        outRankAnm->SetAnm((ccAnmChunk*)time->GetChunkAdrsF("ANM_xp_out_a", 0), 0);
        outRankAnm->SetFogSw(0);
    }
}

// The race stopped before every flag was passed.
void ccPgRace::timeOver()
{
    sceVu0FVECTOR p;
    sceVu0FVECTOR d;

    switch (actGoalSw) {
    case 0:
        plw.pauseSW = 1;
        if (actGoalCnt++ > GAME_FRAMES(30)) {
            actGoalSw++;
            actGoalCnt = 0;
        }
        break;
    case 1:
        fade = ccMenu->menuFade;
#ifdef VERSION_JP
        fadeNum = fade->EntryFade(30, 0, 0x80000000);
#else
        fadeNum = fade->EntryFade(GAME_FRAMES(30), 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
#endif
        do {
            ccBreathThread(1);
        } while (fade->CheckFade(fadeNum));

        ccPuccigusoSetPos(playerGoalPos[townNum], playerGoalDir[townNum]);
        changeCamera(3);
        cameraSetPos(camPosGoalDef[townNum], camID);
        cameraSetView(camViewGoalDef[townNum], camID);
        spec.Turn2 = 1.0f;
        SetMapStatus(3, ccMenu);
        ccBgmStop();

        fade->ContinueFade(fadeNum, GAME_FRAMES(30), 0);
        do {
            ccBreathThread(1);
        } while (fade->CheckFade(fadeNum));
        fade->DeleteFade(fadeNum);

#ifdef VERSION_PAL
        if (totalCnt < 15000) {
            actGoalSw = 3;
            goalFlag = 2;
        }
#else
        if (totalCnt < 18000) {
            actGoalSw = 3;
            goalFlag = 2;
        }
#endif
        else {
            if (!toverAnm) {
                toverAnm = new ccAnm;
            }
            toverAnm->SetAnm((ccAnmChunk*)time->GetChunkAdrsF("ANM_xp_over_a", 0), 0);
            toverAnm->SetFogSw(0);
            actGoalSw++;
        }
        break;
    case 2:
        pgDispCamFront(p, d, -500.0f, goalz[townNum]);
        ccLayer::active = startLayer;
        toverAnm->AnimateForward();
        toverAnm->SetMatrix_PosRotZYX(p, d);
        toverAnm->Draw();
        worldman->SetActiveLayer(0);
        if (actGoalCnt++ > 180) {
            actSw++;
            actGoalSw = 3;
            goalFlag = 2;
        }
        break;
    case 3:
        break;
    }
}

// Screen position of each race time sprite: two digits, a colon, two digits,
// a colon, two digits.
static int timeDispPos[8][2] = {
    { 0x00, 0 }, { 0x10, 0 }, { 0x20, 0 }, { 0x30, 0 }, { 0x40, 0 }, { 0x50, 0 }, { 0x60, 0 }, { 0x70, 0 },
};

// Counts the race time and draws it, with each passed flag's icon and split.
void ccPgRace::timeDisp()
{
    int index[8];
    int i;
    int j;
    T_SCORE t;

    if (startFlag) {
        score = timeCalc(totalCnt);
        if (rapCnt < 3 && pgflagNum[rapCnt] != -1) {
            rapTime[rapCnt] = totalCnt;
            rapCnt++;
        }
        if (rapCnt == 3) {
            startFlag = 0;
            goalFlag = 1;
        }
        if (startFlag) {
            totalCnt++;
        }

#ifdef VERSION_PAL
        if (totalCnt > 15000) {
            startFlag = 0;
            goalFlag = 1;
            totalCnt = 15000;
        }
#else
        if (totalCnt > 18000) {
            startFlag = 0;
            goalFlag = 1;
            totalCnt = 18000;
        }
#endif
    }

    index[2] = index[5] = 10;
    index[0] = score.min / 10;
    index[1] = (score.min - index[0] * 10) % 10;
    index[3] = score.sec / 10;
    index[4] = (score.sec - index[3] * 10) % 10;
    index[6] = score.msec / 10;
    index[7] = (score.msec - index[6] * 10) % 10;
    tdisp->SetTexPos(0, 0, 8);
    tdisp->SetDrawSize(16.0f, 32.0f);
    tdisp->SetTexelSize(32, 64);
    for (i = 0; i < 8; i++) {
        tdisp->SetDrawPos(timeDispPos[i][0], timeDispPos[i][1] + 20);
        tdisp->MakePacket(index[i], 1);
    }
    tdisp->SendPacketS();

    if (rapCnt) {
        for (i = 0; i < rapCnt; i++) {
            flagTex[pgflagNum[i]]->SetTexPos(0, 0, 1);
            flagTex[pgflagNum[i]]->SetDrawSize(24.0f, 24.0f);
            flagTex[pgflagNum[i]]->SetTexelSize(64, 64);
            flagTex[pgflagNum[i]]->SetDrawPos(0, i * 24 + 60);
            flagTex[pgflagNum[i]]->MakePacket(0, 1);
            flagTex[pgflagNum[i]]->SendPacketS();

            t = timeCalc(rapTime[i]);
            index[0] = t.min / 10;
            // Retail drops the "* 10" here.
            index[1] = (t.min - index[0]) % 10;
            index[3] = t.sec / 10;
            index[4] = (t.sec - index[3] * 10) % 10;
            index[6] = t.msec / 10;
            index[7] = (t.msec - index[6] * 10) % 10;
            rapTex[i]->SetTexPos(0, 0, 8);
            rapTex[i]->SetDrawSize(12.0f, 24.0f);
            rapTex[i]->SetTexelSize(32, 64);
            for (j = 0; j < 8; j++) {
                rapTex[i]->SetDrawPos(j * 12 + 34, i * 24 + 64);
                rapTex[i]->MakePacket(index[j], 1);
            }
            rapTex[i]->SendPacketS();
        }
    }
}

T_SCORE ccPgRace::timeCalc(short time)
{
    T_SCORE t;

    t.hour = time / RACE_TICKS_PER_HOUR;
    time -= t.hour * RACE_TICKS_PER_HOUR;
    t.min = time / RACE_TICKS_PER_MINUTE;
    time -= t.min * RACE_TICKS_PER_MINUTE;
    t.sec = time / RACE_TICKS_PER_SECOND;
    time -= t.sec * RACE_TICKS_PER_SECOND;
    t.msec = time * 100 / RACE_TICKS_PER_SECOND;
    return t;
}

void ccPgRace::checkRetry()
{
    sceVu0FVECTOR pdir;

    if (retryFlag) {
        townNum = game->server;
        startTime = 0;
        startCnt = 4;
        actSw = 0;
        actGoalSw = 0;
        actGoalCnt = 0;
        score.hour = 0;
        score.min = 0;
        score.sec = 0;
        score.msec = 0;
        startFlag = 0;
        goalFlag = 0;
        endFlag = 0;
        retryFlag = 0;
        totalCnt = 0;
        rapTime[0] = rapTime[1] = rapTime[2] = 0;
        rapCnt = 0;
        pgflagNum[0] = pgflagNum[1] = pgflagNum[2] = -1;
        ranking = 0;
        adultSw = 0;
        startAnm->SetAnm((ccAnmChunk*)start->GetChunkAdrsF("ANM_xp_count_a", 0), 0);
        cflagAnm->SetAnm((ccAnmChunk*)cflag->GetChunkAdrsF("ANM_xpchnut0", 0), 0);
        if (CheckRidePucciguso()) {
            ZERO_VECTOR(pdir);
            pdir[2] = DEG2RAD(playerDeg[townNum]);
            ccPuccigusoSetPos(playerStartPos[townNum], pdir);
        }
        pgInit();
    }
}

ccTscb* pgRacePtr;
ccPgRace* pgRace;

void ccPgRaceTh(void* data)
{
    ccTscb* tsm = static_cast<ccTscb*>(data);

    tsm->name = "PG_RACE";
    tsm->param[2] = 0;

    pgRace = new ccPgRace;
    pgRace->pgNum = tsm->param[0];
    pgRace->pgMain();
    do {
        tsm->Breath(1);
    } while (CheckRidePucciguso());

    ccMenu->forbid = 0;
    delete pgRace;
    pgRacePtr = 0;
    pgRace = 0;
    ccDeleteThread(tsm);
}

void ccPgRaceGetFlag(int fnum)
{
    if (pgRace) {
        pgRace->pgflagNum[pgRace->rapCnt] = fnum;
    }
}

unsigned char ccPgRaceEndCheck()
{
    if (pgRace) {
        return pgRace->pgExitFlag;
    }
    return 0;
}

unsigned char ccPgRaceStartCheck()
{
    if (game->area) {
        return 0;
    }

#ifdef VERSION_JP
    return !(pgRace == 0);
#else
    if (pgRace) {
        return 1;
    }
    return 0;
#endif
}

void ccPgRaceInit()
{
    int i;

    pgRacePtr = 0;
    pgRace = 0;
    for (i = 0; i < 3; i++) {
        pgflag[i] = 0;
    }
}

void ccPgRaceStart(int pgNum)
{
    if (game->area == 0 && pgRacePtr == 0) {
        ccTscb* tsm = ccStartThread(ccPgRaceTh, 0x3F, 0x1000);
        pgRacePtr = tsm;
        tsm->param[0] = pgNum;
    }
}

// A position dist ahead of the camera, level with it, at height z (0 keeps the
// camera's), and a rotation facing back at the camera.
static void pgDispCamFront(float* p, float* d, float dist, float zpos)
{
    sceVu0FVECTOR offset;
    sceVu0FMATRIX m;
    sceVu0FVECTOR camRot;
    sceVu0FVECTOR camPos;
    unsigned short deg;

    cameraGetRot(camRot, camID);
    camRot[1] = 0.0f;
    camRot[3] = 1.0f;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrix(m, m, camRot);
    ZERO_VECTOR(offset);
    offset[0] = 0.0f;
    offset[1] = dist;
    offset[2] = 0.0f;
    cameraGetPos(camPos, camID);
    sceVu0ApplyMatrix(offset, m, offset);
    camPos[0] += offset[0];
    camPos[1] += offset[1];
    if (zpos != 0.0f) {
        camPos[2] = zpos;
    }
    else {
        camPos[2] += offset[2];
    }
    camPos[3] = 1.0f;
    sceVu0CopyVector(p, camPos);
    deg = RAD2DEG(camRot[2]);
    deg += 0x8000;
    d[0] = 0.0f;
    d[1] = camRot[1];
    d[2] = DEG2RAD(deg);
    d[3] = 1.0f;
}

#ifdef VERSION_JP
pgRaceResultTbl pgRaceResultDefault[4][3] = {
    { { "バルムンク", 0x267, 0x92 }, { "ガルデニア", 0x28A, 0x92 }, { "シーマ", 0x29E, 0x93 } },
    { { "バルムンク", 0x23F, 0x94 }, { "月長石", 0x256, 0x95 }, { "エダジマ", 0x265, 0x91 } },
    { { "バルムンク", 0x1F4, 0x91 }, { "ニューク兎丸", 0x216, 0x96 }, { "ハヤテ", 0x21D, 0x97 } },
    { { "バルムンク", 0xFF, 0x98 }, { "クリム", 0x116, 0x98 }, { "クルフフ", 0x13E, 0x99 } },
};
#elif defined(VERSION_KR)
pgRaceResultTbl pgRaceResultDefault[4][3] = {
    { { "발뭉크", 0x267, 0x92 }, { "가르데니아", 0x28a, 0x92 }, { "시마", 0x29e, 0x93 } },
    { { "발뭉크", 0x23f, 0x94 }, { "문스톤", 0x256, 0x95 }, { "에다지마", 0x265, 0x91 } },
    { { "발뭉크", 0x1f4, 0x91 }, { "뉴크 우사기마루", 0x216, 0x96 }, { "하야테", 0x21d, 0x97 } },
    { { "발뭉크", 0xff, 0x98 }, { "크림", 0x116, 0x98 }, { "쿠루후후", 0x123, 0x99 } },
};
#else
pgRaceResultTbl pgRaceResultDefault[4][3] = {
    { { "Balmung", 0x258, 0x92 }, { "Gardenia", 0x272, 0x92 }, { "Cima", 0x286, 0x93 } },
    { { "Balmung", 0x22F, 0x94 }, { "Moonstone", 0x241, 0x95 }, { "Edajima", 0x259, 0x91 } },
    { { "Balmung", 0x1F4, 0x91 }, { "Nuke Usagimaru", 0x216, 0x96 }, { "Hayate", 0x21D, 0x97 } },
    { { "Balmung", 0xF8, 0x98 }, { "Crim", 0x102, 0x98 }, { "Culhwch", 0x10E, 0x99 } },
};
#endif
pgRaceStatusTbl pgRaceStatus[4][3] = {
    { { 0x92, 3, 1, 1 }, { 0x93, 1, 3, 3 }, { 0x91, 2, 2, 2 } },
    { { 0x94, 3, 0, 0 }, { 0x95, 1, 3, 3 }, { 0x91, 2, 1, 2 } },
    { { 0x96, 1, 3, 3 }, { 0x97, 3, 0, 0 }, { 0x91, 2, 2, 1 } },
#ifdef VERSION_JP
    { { 0x98, 3, 3, 0 }, { 0x99, 1, 2, 3 }, { 0x91, 2, 1, 3 } },
#else
    { { 0x98, 3, 2, 0 }, { 0x99, 1, 3, 3 }, { 0x91, 2, 1, 3 } },
#endif
};

pgRaceResultTbl* ccGetPgRaceResultTbl(int tn)
{
#ifdef VERSION_PAL
    if (tn == 0) {
        tn = 1;
    }
#endif
    return pgRaceResultDefault[tn - 1];
}

pgRaceStatusTbl* ccGetPgRaceStatusTbl(int tn)
{
#ifdef VERSION_PAL
    if (tn == 0) {
        tn = 1;
    }
#endif
    return pgRaceStatus[tn - 1];
}
