#line 2 "D:\\usr\\RpgUS\\prog\\source\\pgrider.cpp"
#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "string.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/filelib.h"
#include "source/gamectrl.h"
#include "source/hit.h"
#include "source/menu.h"
#include "source/message.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/pgrace.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/spc.h"
#include "source/spcchar.h"
#include "source/spcchat.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/libhit.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"
#include "source/vector.h"

#define PI 3.1415927f

class ccPucciguso : public ccChar {
public:
    /* 0xE0 bit 0 */ unsigned char pauseSW : 1;
    /* 0xE0 bit 1 */ unsigned char inactiveSW : 1;
    /* 0xE0 bit 2 */ unsigned char moveFlag : 1;
    /* 0xE0 bit 3 */ unsigned char stopFlag : 1;
    /* 0xE0 bit 4 */ unsigned char runFlag : 1;
    /* 0xE0 bit 5 */ unsigned char lostHeadFlag : 1;
    // A search waits for the rider to stop, then guides to the target.
    // Nothing sets the flag in retail.
    /* 0xE0 bit 6 */ unsigned char autoSearchMode : 1;
    // Set while chatText waits to be shown.
    /* 0xE0 bit 7 */ unsigned char chatRequest : 1;
    /* 0xE1 */ char chatText[80];
    /* 0x132 */ signed short actNum;
    /* 0x134 */ signed short actNumOld;
    /* 0x136 */ signed short anmFlag;
    /* 0x138 */ signed short reactCnt;
    /* 0x13A */ signed short foCnt;
    /* 0x13C */ float speed;
    /* 0x140 */ float speedRate;
    /* 0x144 */ float nowSpeed;
    /* 0x148 */ float cloak;
    /* 0x14C */ int cnt;
    /* 0x150 */ int id;
    /* 0x154 */ int cycle;
    // 1 while guiding; a larger value counts down to 1.
    /* 0x158 */ int autoTraveling;
    /* 0x15C */ int idling;
    /* 0x160 */ int searchWait;
    /* 0x170 */ sceVu0FVECTOR posView;
    /* 0x180 */ sceVu0FVECTOR posCam;
    /* 0x190 */ sceVu0FVECTOR posEye;
    /* 0x1A0 */ sceVu0FVECTOR angle;
    /* 0x1B0 */ sceVu0FVECTOR movePos;
    /* 0x1C0 */ sceVu0FVECTOR moveSpeed;
    /* 0x1D0 */ sceVu0FVECTOR targetPos;
    /* 0x1E0 */ float goalRange;
    /* 0x1F0 */ ccCharHit bodyHit;
    /* 0x240 */ ccStream* ccscPG;
    /* 0x244 */ ccClump* clumpPG;
    /* 0x248 */ ccAnm* anmPG;
    // The found object's base name, 0 for a dungeon.
    /* 0x24C */ char* targetName;

    ccPucciguso(int n);
    ~ccPucciguso();
    void Main();
    int ControlMove();
    int AutoMove();
    int SearchTarget(int sw);
    int SearchPuccigusoFeed();
    int SearchDungeonEntrance();
    int SearchMagicSquare();
    float PadLeverPower(float p);
    void AnimCtrl();
    void CollisionTest();
    void MapLoopAdjustPos();
    void CameraPosCalc();
    void CameraPosSet();
    void PawSmoke(float d, int mask);
    void DrawPG();
    void ChatMessageSender();
    void ChatMessage(char* message, char* name);

    void SetPos(ccChar* c)
    {
        sceVu0CopyVector(pos, c->pos);
    }

    void SetDirc(ccChar* c)
    {
        sceVu0CopyVector(dirc, c->dirc);
    }
}; /* size 0x250 */
#ifdef __MWERKS__
typedef char check_size_ccPucciguso[sizeof(ccPucciguso) == 0x250 ? 1 : -1];
#endif

static ccPucciguso* pcgs;
int pgR;
int pgDIN;

ccCharBaseParam pcgsTbl = {
#ifdef VERSION_JP
    "プチグソに乗ったカ\203"
    "Cト",
#else
    "\x83v\x83`\x83O\x83\\\x82\xC9\x8F\xE6\x82\xC1\x82\xBD\x83J\x83"
    "C\x83g",
#endif
    "cdogbod0",
    0x01000000,
    0,
    1,
    0,
    0,
    120.0f,
    120.0f,
    0,
};

static char* puccigusoCharTbl[9] = {
    "cdogbod0", "cdogbod2", "cdogbod3", "cdogbod4", "cdogbod5", "cdogbod6", "cdogbod7", "cdogbod8", "cdogbod9",
};

static const char puccigusoAnimTbl[7][21] = {
    "ANM_ctu1dgn0", "ANM_ctu1dgn1", "ANM_ctu1dgn0", "ANM_ctu1dgn1", "ANM_ctu1dgn0", "ANM_ctu1dgr0", "ANM_ctu1dgw0",
};

// Digit after "cdg" is set to the dog's color
static char puccigusoAnimTblPG[7][21] = {
    "ANM_cdg0nut0", "ANM_cdg0nut1", "ANM_cdg0nut0", "ANM_cdg0nut1", "ANM_cdg0nut0", "ANM_cdg0run0", "ANM_cdg0wal0",
};

unsigned short puccigusoAngleTbl[5] = { 0x0000, 0x6000, 0xA000, 0x7000, 0x9000 };

// Search type per Grunty.
int targetTbl[9] = { 0, 1, 2, 1, 2, 1, 2, 1, 2 };

// Arrival distance by search type.
float goalRangeTbl[3] = { 1000.0f, 2400.0f, 1000.0f };

static void ccThPuccigusoDelete(void*);
static void ccPuccigusoExit();
static void ccPuccigusoCheckNote(ccAnmNote* note);

#ifdef VERSION_JP
#pragma stale_helper_args(a0, a1)
#endif

inline void SetNoteProcess(ccAnm* a, void (*func)(ccAnmNote*))
{
    a->funcNoteProcess = func;
}

static inline char* CharName(ccChar* p)
{
    return p->base->name;
}

inline int FadeScreen(int t, int c0, int c1)
{
    return scFadeDef->EntryFade(t, c0, c1, 0.0f, 0.0f, LAYER_W, LAYER_H);
}

static inline void FadeScreen(int& fd, int t, int c0, int c1)
{
    float x;
    float y;

    y = x = 0.0f;
    fd = scFadeDef->EntryFade(t, c0, c1, x, y, LAYER_W, LAYER_H);
}

static void ccThPucciguso(ccTscb* tsm)
{
    int num;
    int cnt;
    tsm->name = "PUCCIGUSO";
    SetDeleteFunc(tsm, ccThPuccigusoDelete, 0);
    num = tsm->GetParamValue(0);

    pcgs = new ccPucciguso(num);

    // A race ride starts paused
    if (tsm->GetParamValue(1)) {
        pcgs->pauseSW = 1;
    }

    cnt = 30;

    while (cnt--) {
        pcgs->Main();
        tsm->Breath(1);
    }

    while (1) {
        pcgs->Main();
        tsm->Breath(1);

        if (!tsm->GetParamValue(1)) {
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                if (pgRideFlag) {
                    ccPuccigusoExit();
                    break;
                }
            }
        }
        else if (pgRideFlag && ccPgRaceEndCheck()) {
            ccPuccigusoExit();
            break;
        }
    }

    ccSnd->rejectWavFlag = 0;
    ccDeleteThread(tsm);
}

static void ccThPuccigusoDelete(void*)
{
    if (pgRideFlag) {
        ccPuccigusoExit();
    }
}

void ccPuccigusoStart(int num)
{
    ccTscb* fTscb;
    ccSpcChar* sp;
    int i;
    int n;
    int townFlag;
    int fd;
    ccFileList pcgsFileList;

    // In town the ride is the Grunty race, which keeps the party asleep
    townFlag = 0;
    if (game->area == 0) {
        townFlag = 1;
    }

    if ((townFlag || game->area == 1) && !pgR) {
        ccMenu->SetMenuForbid(1);
        SetPanelStatus(ccMenu, 3);
        pgRideFlag = 1;
        pgR = 1;
        pgDIN = 0;
        camTypeLock = 1;
        if (!townFlag) {
            ccPgBgmInit();
            fd = FadeScreen(10, 0, 0x80000000);
            while (scFadeDef->CheckFade(fd)) {
                ccBreathThread(1);
            }
        }

        ccSpcSleep(townFlag);
        if (townFlag) {
            n = 1;
        }
        else {
            n = 5;
        }
        for (i = 0; i < n; i++) {
            sp = static_cast<ccSpcChar*>(ccSpcGetCharPtr(i));
            if (sp && sp->partyFlag == 1) {
                sp->bodyHit.HitDisable();
                sp->ClearConditionEffect();
            }
        }

        pcgsFileList.category = 11;
        pcgsFileList.name = puccigusoCharTbl[num];
        ccLoadFLAddOne(&pcgsFileList);
        fTscb = ccStartThread(ccThPucciguso, 0x31, 0x800);
        fTscb->param[0] = num;
        fTscb->param[1] = townFlag;
        if (!townFlag) {
            scFadeDef->ContinueFade(fd, 15, 0);
            while (scFadeDef->CheckFade(fd)) {
                ccBreathThread(1);
            }

            scFadeDef->DeleteFade(fd);
        }
        camTypeLock = 0;
        if (!townFlag) {
            ccBgmPlay(0);
        }
    }
}

static void ccPuccigusoExit()
{
    ccSpcChar* sp;
    int i;
    float angle;
    sceVu0FVECTOR p;
    sceVu0FVECTOR d;
    sceVu0FVECTOR t;
    int n;
    int townFlag;
    int fd;
    ccFileList pcgsFileList;

    // The Grunty race (in town) skips the fades and moves only the player
    townFlag = 0;
    if (pgDIN == 0) {
        if (game->area == 0) {
            townFlag = 1;
        }
        else if (game->area != 1) {
            ccPgBgmEnd(1);
            goto end;
        }

        camTypeLock = 1;

        ccDeleteCmnd(pcgs);

        pcgs->bodyHit.HitDisable();

        if (!townFlag) {
            FadeScreen(fd, 10, 0, 0x80000000);
            while (scFadeDef->CheckFade(fd)) {
                pcgs->Main();
                ccBreathThread(1);
            }
        }

        sceVu0CopyVector(p, plw.pw->pos);
        sceVu0CopyVector(d, plw.pw->dirc);

        // A switch keeps retail's branch; MWCC turns the same if/else into a movz.
        switch (townFlag) {
        default:
            n = 1;
            break;
        case 0:
            n = 5;
            break;
        }
        for (i = 0; i < n; i++) {
            sp = static_cast<ccSpcChar*>(ccSpcGetCharPtr(i));
            if (sp) {
                if (sp->partyFlag == 1) {
                    if (sp->condition.dead == 0) {
                        sp->bodyHit.HitEnable();
                    }

                    if (sp->base->id) {
                        sceVu0CopyVector(sp->dirc, d);

                        ZeroVector(t);
                        angle = DEG2RAD(RAD2DEG(d[2]) + puccigusoAngleTbl[i]);
                        t[0] += 150.0f * sinf(angle);
                        t[1] -= 150.0f * cosf(angle);
                        sceVu0AddVector(t, t, p);
                        sceVu0CopyVector(sp->pos, t);
                    }
                }
            }
        }

        ccSpcWakeup(townFlag);

        if (!townFlag) {
            SetPanelStatus(ccMenu, 1);

            scFadeDef->ContinueFade(fd, 15, 0);
            while (scFadeDef->CheckFade(fd)) {
                ccBreathThread(1);
            }
            scFadeDef->DeleteFade(fd);

            ccMenu->forbid = 0;

            ccPgBgmEnd(0);
        }
    }
    else {
        ccPgBgmEnd(1);
    }

end:
    i = pcgs->id;

    delete pcgs;
    pcgs = 0;

    pcgsFileList.category = 11;
    pcgsFileList.name = puccigusoCharTbl[i];
    ccFileListDeleteOne(&pcgsFileList);

    pgRideFlag = 0;
    pgR = 0;

    camTypeLock = 0;
}

ccPucciguso::ccPucciguso(int n)
{
    int aid;
    int i;

    pauseSW = 0;
    inactiveSW = 0;
    autoSearchMode = 0;
    chatRequest = 0;
    moveFlag = 0;
    stopFlag = 1;
    runFlag = 0;
    lostHeadFlag = 0;
    chatText[0] = '\0';

    actNum = 2;
    actNumOld = -1;
    anmFlag = 0;

    autoTraveling = 0;
    idling = 0;
    searchWait = 10;

    reactCnt = 440;

    foCnt = 0;

    id = n;
    base = &pcgsTbl;
    goalRange = goalRangeTbl[targetTbl[id]];
    if (game->area == 0) {
        speed = 60.0f;
    }
    else {
        speed = 60.0f;
    }
    nowSpeed = 0.0f;
    cloak = 1.0f;
    cnt = 0;
    cycle = rand() >> 3;

    aid = id > 0 ? id + 1 : id;
    for (i = 0; i < 7; i++) {
        puccigusoAnimTblPG[i][7] = aid + '0';
    }

    sceVu0CopyVector(posP, FZeroPosition);
    SetPos(plw.pw);
    SetDirc(plw.pw);
    ZERO_VECTOR(angle);
    ZERO_VECTOR(movePos);
    ZERO_VECTOR(moveSpeed);
    ZERO_VECTOR(targetPos);

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = 100.0f;
    bodyHit.height = bodyHit.radius + 25.0f;
    bodyHit.type = 0x1000000;
    bodyHit.mask2 = 0x40000001;
    bodyHit.SetHitSW(1);

    ccsc = ccStream::GetCCSAdrs("ctu1body");
    ccscPG = ccStream::GetCCSAdrs(puccigusoCharTbl[id]);

    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall", 0));
    clumpPG = new ccClump((ccClumpChunk*)ccscPG->GetChunkAdrsF("CMP_trall", 0));

    anm = new ccAnm;
    anmPG = new ccAnm;

    anm->ApplyClump(clump, ccsc);
    anmPG->ApplyClump(clumpPG, ccscPG);

    actNum = 2;
    anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(puccigusoAnimTbl[actNum], 0), 0);
    anmPG->SetAnm((ccAnmChunk*)ccscPG->GetChunkAdrsF(puccigusoAnimTblPG[actNum], 0), 0);

    SetNoteProcess(anmPG, ccPuccigusoCheckNote);

    ccEntryCmnd(this);
}

ccPucciguso::~ccPucciguso()
{
    bodyHit.~ccCharHit();
    delete anm;
    delete clump;

    delete anmPG;
    delete clumpPG;
}

void ccPucciguso::Main()
{
    float dd;
    sceVu0FVECTOR ap;
    sceVu0FVECTOR bp;
    sceVu0FVECTOR hp1;
    sceVu0FVECTOR hp2;
    int townFlag;

    townFlag = 0;
    if (game->area == 0) {
        townFlag = 1;
    }

    pauseSW = plw.pauseSW;

    ZERO_VECTOR(movePos);

    if (autoTraveling) {
        AutoMove();
    }
    else {
        ControlMove();
    }

    sceVu0CopyVector(hp1, movePos);
    hp1[0] += pos[0];
    hp1[1] += pos[1];
    hp1[2] += pos[2];
    hp1[3] = 1.0f;
    hp1[2] = ccLandHitCheck(hp1, 0x20000001);

    sceVu0CopyVector(bodyHit.pos, hp1);

    // Race Grunties collide by their width
    if (townFlag) {
        bodyHit.radius = 0.7f * base->width;
        bodyHit.height = bodyHit.radius + 19.0f;
    }
    else {
        bodyHit.radius = base->width + nowSpeed;
        bodyHit.radius = nowSpeed + 100.0f;
    }

    if (bodyHit.CollisionDetection()) {
        sceVu0AddVector(hp1, movePos, bodyHit.offset);
        hp1[0] += pos[0];
        hp1[1] += pos[1];
        hp1[2] += pos[2];
        hp1[3] = 1.0f;
        hp1[2] = ccLandHitCheck(hp1, 0x20000001);

        sceVu0CopyVector(bodyHit.pos, hp1);

        if (townFlag) {
            bodyHit.radius = 0.7f * base->width;
            bodyHit.height = bodyHit.radius + 19.0f;
        }

        if (bodyHit.CollisionDetection()) {
            sceVu0AddVector(hp2, hp1, bodyHit.offset);
            hp2[2] = ccLandHitCheck(hp2, 0x20000001);
            hp2[3] = 1.0f;

            sceVu0AddVector(hp1, hp1, hp2);
            sceVu0ScaleVector(hp1, hp1, 0.5f);
            hp1[3] = 1.0f;
            hp1[2] = ccLandHitCheck(hp1, 0x20000001);
        }

        sceVu0CopyVector(ap, pos);
        sceVu0CopyVector(bp, hp1);
        ap[2] += bodyHit.height;
        bp[2] += bodyHit.height;
        dd = ccHitCheckLM2(ap, bp, 0x40000001);

        if (dd != -1.0f) {
            ZERO_VECTOR(movePos);
        }
        else {
            sceVu0SubVector(movePos, hp1, pos);
        }

        // Check the pushed-out move against the walls as well
        sceVu0CopyVector(ap, pos);
        sceVu0AddVector(bp, pos, movePos);
        ap[2] += bodyHit.height;
        bp[2] += bodyHit.height;
        bp[3] = 1.0f;
        dd = ccHitCheckLM2(ap, bp, 0x40000001);
        if (dd != -1.0f) {
            ZERO_VECTOR(movePos);
        }
    }
    else {
        sceVu0CopyVector(ap, pos);
        sceVu0CopyVector(bp, hp1);
        ap[2] += bodyHit.height;
        bp[2] += bodyHit.height;
        dd = ccHitCheckLM2(ap, bp, 0x40000001);

        if (dd != -1.0f) {
            ZERO_VECTOR(movePos);
        }
    }

    pos[0] += movePos[0];
    pos[1] += movePos[1];

    CollisionTest();
    hitAttribute = checkHitResultAttlibute();

    MapLoopAdjustPos();

    anm->SetMatrix_PosRotZYX(pos, dirc);
    anmPG->SetMatrix_PosRotZYX(pos, dirc);

    sceVu0CopyVector(plw.pw->pos, pos);
    sceVu0CopyVector(plw.pw->dirc, dirc);
    plw.pauseSW = pauseSW;

    CameraPosCalc();

    CameraPosSet();

    AnimCtrl();

    sceVu0CopyVector(plw.camPos, activeCamPtr->pos);

    if (lostHeadFlag) {
        SetTransparencyOf(this, 0.0f);
    }
    else {
        SetTransparencyOf(this, cloak);
    }

    Draw();
    DrawPG();
    ChatMessageSender();

    cycle++;
}

int ccPucciguso::ControlMove()
{
    sceVu0FVECTOR tp;
    float rr;
    float ff;
    float sp;
    float dd;
    float pow;
    float pow2;
    signed short xx;
    signed short yy;
    signed short jd;
    signed short cd;
    signed short deg;
    float inertiaRate;
    float t1;
    float t2;

    // The search starts as soon as the button is pressed
#ifdef VERSION_PAL
    if (game->area == 1 && autoSearchMode == 0 && (ccSys->pad[0].push & 0x20)) {
#else
    if (game->area == 1 && autoSearchMode == 0 && (ccSys->pad[0].push & 0x10)) {
#endif
        if (SearchTarget(targetTbl[id])) {
            autoSearchMode = 1;
            autoTraveling = 40;
            idling = 0;
            searchWait = 20;
            ChatMessage(pgAutoTravelingStartMessages[id], targetName);
            return 0;
        }

        ChatMessage(pgAutoTravelingNotFoundMessages[id], 0);
    }

    xx = yy = 0;
    dd = PI;
    deg = RAD2DEG(dd + dirc[2]) - 0x8000;
    pow = PadLeverPower(ccSys->pad[0].powL);
    pow2 = ccSys->pad[0].powR;
    if (pauseSW == 1) {
        pow = 0.0f;
    }

    if (pow) {
        speedRate = pow / 255.0f;
        moveFlag = 1;
        if (pow > 240.0f) {
            runFlag = 1;
        }
        else {
            runFlag = 0;
        }

        rr = ccSys->pad[0].dircL;
        if (activeCamPtr->resetFlag) {
            if ((short)abs(RAD2DEG(activeCamPtr->resetDirc) - RAD2DEG(rr)) < 0x800) {
                rr = PI;
            }
            else {
                activeCamPtr->resetFlag = 0;
            }
        }

        jd = RAD2DEG(PI + rr);
        cameraGetRot(tp, camID);
        cd = (float)(RAD2DEG(PI + tp[2]) - 0x8000);
        deg = cd - jd;
        ff = DEG2RAD(deg);
        // In the race the speed builds up to the course maximum
        if (game->area == 0) {
            if (!runFlag) {
                speedRate = pow / 140.0f;
                if (speedRate > 1.3f) {
                    speedRate = 1.3f;
                }

                sp = nowSpeed + 6.2f * speedRate * pgRace->spec.Acceleration;
            }
            else {
                sp = nowSpeed + pgRace->spec.Acceleration * (pgRace->spec.MaxSpeed * speedRate);
            }

            if (sp > pgRace->spec.MaxSpeed) {
                sp = pgRace->spec.MaxSpeed;
            }
        }
        else if (!runFlag) {
            speedRate = pow / 140.0f;
            if (speedRate > 1.3f) {
                speedRate = 1.3f;
            }

            sp = 6.2f * speedRate;
        }
        else {
            sp = speed * speedRate;
        }

        nowSpeed = sp;
        if (game->area == 0) {
            inertiaRate = pgRace->spec.Turn1;
        }
        else {
            inertiaRate = 0.08f;
        }

        movePos[0] = sp * sinf(ff);
        movePos[1] = -sp * cosf(ff);
        moveSpeed[0] += inertiaRate * (movePos[0] - moveSpeed[0]);
        moveSpeed[1] += inertiaRate * (movePos[1] - moveSpeed[1]);
        movePos[0] = moveSpeed[0];
        movePos[1] = moveSpeed[1];
        if (autoSearchMode == 1) {
            idling = 40;
        }
    }
    else {
        if (autoSearchMode == 1) {
            idling--;
        }

        moveFlag = 0;
        if (game->area == 0) {
            inertiaRate = pgRace->spec.Turn2;
        }
        else {
            inertiaRate = 0.125f;
        }

        movePos[0] = 0.0f;
        movePos[1] = 0.0f;
        moveSpeed[0] += inertiaRate * (movePos[0] - moveSpeed[0]);
        moveSpeed[1] += inertiaRate * (movePos[1] - moveSpeed[1]);
        movePos[0] = moveSpeed[0];
        movePos[1] = moveSpeed[1];

        // The speed left along the facing
        if (sinf(dirc[2]) != 0.0f) {
            t1 = fabs(moveSpeed[0] / sinf(dirc[2]));
        }
        else {
            t1 = 0.0f;
        }

        if (cosf(dirc[2]) != 0.0f) {
            t2 = fabs(-1.0f * moveSpeed[1] / cosf(dirc[2]));
        }
        else {
            t2 = 0.0f;
        }

        t1 = 0.5f * (t1 + t2);
        if (t1 < nowSpeed) {
            nowSpeed = t1;
        }

        moveSpeed[2] = 0.0f;
        if ((cycle & 3) == 0) {
            if (sqrtf(sceVu0InnerProduct(moveSpeed, moveSpeed)) > 10.0f) {
                PawSmoke(DEG2RAD(RAD2DEG(atan2(moveSpeed[1], moveSpeed[0])) + 0x4000), 15);
            }
        }
    }

    if (checkCameraType() != 1) {
        dirc[2] = DEG2RAD(deg);
    }

    if (game->area == 1 && autoSearchMode == 1 && idling <= 0) {
        if (SearchTarget(targetTbl[id])) {
            autoTraveling = 1;
            idling = 0;
            searchWait = 20;
            ChatMessage(pgAutoTravelingStartMessages[id], targetName);
            return 0;
        }

        autoSearchMode = 0;
        ChatMessage(pgAutoTravelingNotFoundMessages[id], 0);
    }

#ifdef VERSION_PAL
    if (game->area == 1 && autoSearchMode == 1 && (ccSys->pad[0].push & 0x20)) {
#else
    if (game->area == 1 && autoSearchMode == 1 && (ccSys->pad[0].push & 0x10)) {
#endif
        autoSearchMode = 0;
        autoTraveling = 0;
        idling = 0;
        ChatMessage(pgAutoTravelingExitMessages[id], 0);
        return 0;
    }

    return 1;
}

int ccPucciguso::AutoMove()
{
    sceVu0FVECTOR tv;
    float pow;
    float sp;
    float ff;
    float dd;
    unsigned short ds;

    if (autoTraveling == 1) {
#ifdef VERSION_PAL
        if (ccSys->pad[0].push & 0x20) {
#else
        if (ccSys->pad[0].push & 0x10) {
#endif
            autoSearchMode = 0;
            autoTraveling = 0;
            idling = 0;
            searchWait = 20;
            ChatMessage(pgAutoTravelingExitMessages[id], 0);
            return 0;
        }

        // Stick input hands control back to the rider
        if (activeCamPtr->type != 1) {
            pow = PadLeverPower(ccSys->pad[0].powL);
        }
        else {
            pow = PadLeverPower(ccSys->pad[0].powL);
            if ((ccSys->pad[0].push & 0xC) || ccSys->pad[0].powR >= 0x40) {
                pow += 1.0f;
            }
        }

        if (pow) {
            idling = 60;
            autoTraveling = 0;
            return 0;
        }
    }
    else if (--autoTraveling <= 0) {
        autoTraveling = 1;
    }

    if (searchWait > 0) {
        if (--searchWait < 0) {
            searchWait = 0;
        }

        moveFlag = 0;
        runFlag = 0;
        speedRate = 1.0f;
        movePos[0] = 0.0f;
        movePos[1] = 0.0f;
        moveSpeed[0] += 0.125f * (movePos[0] - moveSpeed[0]);
        moveSpeed[1] += 0.125f * (movePos[1] - moveSpeed[1]);
        movePos[0] = moveSpeed[0];
        movePos[1] = moveSpeed[1];
        moveSpeed[2] = 0.0f;
        if ((cycle & 3) == 0) {
            if (sqrtf(sceVu0InnerProduct(moveSpeed, moveSpeed)) > 10.0f) {
                PawSmoke(DEG2RAD(RAD2DEG(atan2(moveSpeed[1], moveSpeed[0])) + 0x4000), 15);
            }
        }

        return 1;
    }

    moveFlag = 1;
    runFlag = 1;
    speedRate = 1.3f;
    if (nowSpeed < 5.0f) {
        sp = speed * speedRate;
        nowSpeed = sp;
    }

    sp = speed * speedRate;
    ccTransPosW2P(tv, targetPos);
    sceVu0SubVector(tv, tv, posP);
    ds = RAD2DEG(atan2f(tv[1], tv[0]));
#ifdef VERSION_JP
    ff = DEG2RAD(ds + 0x4000);
#else
    ff = DEG2RAD(static_cast<unsigned short>(ds + 0x4000));
#endif
    dirc[2] = ff;
    tv[2] = 0.0f;
    dd = sqrtf(sceVu0InnerProduct(tv, tv));
    if (dd <= goalRange) {
        autoSearchMode = 0;
        autoTraveling = 0;
        ChatMessage(pgAutoTravelingArrivalMessages[id], targetName);
        return 0;
    }

    movePos[0] = sp * sinf(ff);
    movePos[1] = -sp * cosf(ff);
    moveSpeed[0] += 0.08f * (movePos[0] - moveSpeed[0]);
    moveSpeed[1] += 0.08f * (movePos[1] - moveSpeed[1]);
    movePos[0] = moveSpeed[0];
    movePos[1] = moveSpeed[1];
    return 1;
}

int ccPucciguso::SearchTarget(int sw)
{
    int result;

    result = 0;
    switch (sw) {
    case 0:
        result = SearchPuccigusoFeed();
        break;
    case 1:
        result = SearchDungeonEntrance();
        break;
    case 2:
        result = SearchMagicSquare();
        break;
    }

    return result;
}

// The nearest searchable gimmick: -1 within reach, 1 farther, 0 none
int ccPucciguso::SearchPuccigusoFeed()
{
    struct S {
        float dist;
        float distm;
        sceVu0FVECTOR posP1;
    };
    S* s;
    int result;
    ccEntryObj* cmnd;
    ccChar* ret;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    ret = 0;
    s->distm = -1.0f;
    if (g_entCtrl->gimNum) {
        for (cmnd = g_entCtrl->gimHead; cmnd; cmnd = cmnd->next) {
            if (cmnd->base->type & 0x800000) {
                if (game->area != 2 || cmnd->objFlag) {
                    if (!cmnd->destFlag) {
                        sceVu0CopyVector(s->posP1, cmnd->pos);
                        ccTransPosW2P(s->posP1, s->posP1);
                        s->posP1[2] = 0.0f;
                        s->posP1[3] = 1.0f;
                        s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));
                        if (s->distm >= s->dist || s->distm < 0.0f) {
                            ret = cmnd;
                            s->distm = s->dist;
                        }
                    }
                }
            }
        }
    }

    if (ret) {
        sceVu0CopyVector(targetPos, ret->pos);
        targetName = ret->base->name;
        if (s->distm < 100.0f + goalRange) {
            result = -1;
        }
        else {
            result = 1;
        }
    }

    ccSys->spadAdrs = (upointer)s;
    return result;
}

int ccPucciguso::SearchDungeonEntrance()
{
    int result;
    float dd;
    sceVu0FVECTOR tt;

    result = 0;
    if (worldman->GetDungeonNum() == 1) {
        sceVu0CopyVector(targetPos, worldman->dungeonPos[0]);
        targetName = 0;
        ccTransPosW2P(tt, targetPos);
        dd = sqrtf(sceVu0InnerProduct(tt, tt));
        if (dd < 100.0f + goalRange) {
            result = -1;
        }
        else {
            result = 1;
        }
    }

    return result;
}

int ccPucciguso::SearchMagicSquare()
{
    struct S {
        float dist;
        float distm;
        sceVu0FVECTOR posP1;
    };
    S* s;
    int result;
    ccEntryObj* cmnd;
    ccChar* ret;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    ret = 0;
    s->distm = -1.0f;
    if (g_entCtrl->mcNum) {
        for (cmnd = g_entCtrl->mcHead; cmnd; cmnd = cmnd->next) {
            if (game->area != 2 || cmnd->objFlag) {
                if (!cmnd->destFlag) {
                    sceVu0CopyVector(s->posP1, cmnd->pos);
                    ccTransPosW2P(s->posP1, s->posP1);
                    s->posP1[2] = 0.0f;
                    s->posP1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));
                    if (s->distm >= s->dist || s->distm < 0.0f) {
                        ret = cmnd;
                        s->distm = s->dist;
                    }
                }
            }
        }
    }

    if (ret) {
        sceVu0CopyVector(targetPos, ret->pos);
        targetName = ret->base->name;
        if (s->distm < 100.0f + goalRange) {
            result = -1;
        }
        else {
            result = 1;
        }
    }

    ccSys->spadAdrs = (upointer)s;
    return result;
}

float ccPucciguso::PadLeverPower(float p)
{
    signed short jd;
    signed short cd;

    // The dead zone and response curve use the integer stick magnitude.
    jd = p;

    if (jd < 0x40) {
        cd = 0;
    }
    else if (jd < 0x80) {
        cd = (jd - 0x40) * 3 / 2 + 0x20;
    }
    else if (jd >= 0x80) {
        cd = (int)jd;
    }

    return cd;
}

void ccPucciguso::AnimCtrl()
{
    float spr;

    if (actNum < 4) {
        if (++reactCnt > 450) {
            reactCnt = 0;

            switch (actNum) {
            case 0:
                actNum = 1;
                break;

            case 2:
                actNum = 3;
                break;
            }
        }
    }
    else {
        reactCnt = 0;
    }

    if (anmFlag) {
        switch (actNum) {
        case 1:
            actNum = 2;
            break;

        case 3:
            actNum = 4;
            break;
        }
    }

    if (stopFlag == 1 && moveFlag == 1) {
        stopFlag = 0;
        // Race Grunties start running
        if (game->area == 0) {
            actNum = 5;
        }
        else {
            actNum = 6;
        }
    }
    else if (stopFlag == 0 && moveFlag == 0) {
        stopFlag = 1;
        if (actNum == 6 || actNum == 5) {
            actNum = 2;
        }
    }

    if (!stopFlag && moveFlag == 1) {
        if (runFlag == 1 && actNum == 6) {
            actNum = 5;
        }
        else if (runFlag == 0 && actNum == 5 && game->area) {
            actNum = 6;
        }
    }

    if (actNumOld != actNum) {
        anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(puccigusoAnimTbl[actNum], 0), 0);
        anmPG->SetAnm((ccAnmChunk*)ccscPG->GetChunkAdrsF(puccigusoAnimTblPG[actNum], 0), 0);
    }

    if (actNum == 6) {
        anm->frameSpd = 2.0f * (256.0f * speedRate);
        anmPG->frameSpd = 2.0f * (256.0f * speedRate);
    }
    else if (actNum == 5) {
        if (game->area == 0) {
            spr = 2.0f;
        }
        else {
            spr = 1.0f;
        }

        anm->frameSpd = 256.0f * speedRate * spr;
        anmPG->frameSpd = 256.0f * speedRate * spr;
    }
    else {
#ifdef VERSION_KR
        anm->frameSpd = 256;
        anmPG->frameSpd = 256;
#elif defined(VERSION_PAL)
        anm->frameSpd = 307;
        anmPG->frameSpd = 307;
#else
        anm->frameSpd = 0x100;
        anmPG->frameSpd = 0x100;
#endif
    }

    anmFlag = anm->AnimateForward();
    anmFlag = anmPG->AnimateForward();

    anmPG->NoteProcess();

    actNumOld = actNum;
}

void ccPucciguso::CollisionTest()
{
    posP[2] = pos[2] = ccLandHitCheck(pos, 0x20000001);

#ifdef VERSION_JP
    if (!dneFlag && hitResultNum) {
#else
    if (game->area && !dneFlag && hitResultNum) {
#endif
        if (hitResultNearest.face.attlibute & 0x80000) {
            pgR = 0;
            pgDIN = 1;

            worldman->Enter(pos);
        }
    }
}

void ccPucciguso::MapLoopAdjustPos()
{
    worldman->AddCenter(movePos[0], movePos[1]);

    if (ccTransPosW2M(pos, pos)) {
        CollisionTest();
    }
}

void ccPucciguso::CameraPosCalc()
{
    float CamOffset;

    CamOffset = posView[2]; // Unused
    sceVu0CopyVector(posView, pos);
    posView[2] += 190.0f;
    posView[3] = 1.0f;

    sceVu0CopyVector(posEye, pos);
    posEye[2] += 250.0f;
    posEye[3] = 1.0f;

    angle[2] = dirc[2];
}

void ccPucciguso::CameraPosSet()
{
    switch (activeCamPtr->type) {
    case 1:
        cameraSetEyeLevel(posEye, angle);

        if (checkCameraID() == 1) {
            lostHeadFlag = 1;
            dirc[2] = angle[2];
        }
        else {
            lostHeadFlag = 0;
        }

        break;

    case 2:
        cameraSetManual(posView);
        lostHeadFlag = 0;
        break;

    case 3:
    default:
        cameraSetManual(posView);
        lostHeadFlag = 0;
        break;
    }

    cameraSet();
}

#ifdef VERSION_JP
inline float* ccGetWorldPos(ccCoord* c)
{
    c->UpdateLWMatrix();
    return c->lwMatrix[3];
}
#endif

void ccPucciguso::PawSmoke(float d, int mask)
{
    int c;
    int li;
    int ha;
    float sc;
    ccObj* op;
    sceVu0FVECTOR p;
    sceVu0FVECTOR s;
    sceVu0FVECTOR hp;
    sceVu0FMATRIX m;

    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, d);
    if (mask & 1) {
        op = (ccObj*)clumpPG->GetObjAdrsF("OBJ_t0 fl leg2", 0, 0);
#ifdef VERSION_JP
        sceVu0CopyVector(p, ccGetWorldPos(op));
#else
        op->UpdateLWMatrix();
        sceVu0CopyVector(p, op->lwMatrix[3]);
#endif
        p[3] = 1.0f;
        ZERO_VECTOR(s);
        s[1] = 0.1f * (0.075f * (-1.0f * speed) * (10 - rand() % 5));
        sceVu0ApplyMatrix(s, m, s);
        sc = 3.0f;
        li = 35;
    }

    if (mask & 2) {
        op = (ccObj*)clumpPG->GetObjAdrsF("OBJ_t0 fr leg2", 0, 0);
#ifdef VERSION_JP
        sceVu0CopyVector(p, ccGetWorldPos(op));
#else
        op->UpdateLWMatrix();
        sceVu0CopyVector(p, op->lwMatrix[3]);
#endif
        p[3] = 1.0f;
        ZERO_VECTOR(s);
        s[1] = 0.1f * (0.075f * (-1.0f * speed) * (10 - rand() % 5));
        sceVu0ApplyMatrix(s, m, s);
        sc = 3.0f;
        li = 35;
    }

    if (mask & 4) {
        op = (ccObj*)clumpPG->GetObjAdrsF("OBJ_t0 rl leg2", 0, 0);
#ifdef VERSION_JP
        sceVu0CopyVector(p, ccGetWorldPos(op));
#else
        op->UpdateLWMatrix();
        sceVu0CopyVector(p, op->lwMatrix[3]);
#endif
        p[3] = 1.0f;
        ZERO_VECTOR(s);
        s[1] = 0.1f * (0.075f * (-1.0f * speed) * (10 - rand() % 5));
        sceVu0ApplyMatrix(s, m, s);
        sc = 3.0f;
        li = 37;
    }

    if (mask & 8) {
        op = (ccObj*)clumpPG->GetObjAdrsF("OBJ_t0 rr leg2", 0, 0);
#ifdef VERSION_JP
        sceVu0CopyVector(p, ccGetWorldPos(op));
#else
        op->UpdateLWMatrix();
        sceVu0CopyVector(p, op->lwMatrix[3]);
#endif
        p[3] = 1.0f;
        ZERO_VECTOR(s);
        s[1] = 0.1f * (0.075f * (-1.0f * speed) * (10 - rand() % 5));
        sceVu0ApplyMatrix(s, m, s);
        sc = 3.0f;
        li = 37;
    }

    sceVu0CopyVector(hp, p);
    ccLandHitCheck(hp, 0x20000000);
    ha = checkHitResultAttlibute() & 0xF0F0F0;
    switch (ha) {
    case 0x606060:
    case 0x505050:
    case 0x404040:
    case 0xE0E0E0:
    case 0xD0D0D0:
    case 0xC0C0C0:
    case 0x90B0C0:
    case 0x7090A0:
    case 0x507080:
    case 0x405060:
    case 0x304050:
        c = 4;
        break;
    case 0x8080F0:
    case 0x70C0E0:
    case 0x60B0D0:
    case 0xC0D000:
    case 0xB0C000:
        return;
    default:
        c = 0x85;
        break;
    }

    effSmoke(p, s, sc, li, c, 0x200, 0x20);
}

void ccPucciguso::DrawPG()
{
    float rate;
    signed short conCol;
    int near;
    float limit;
    sceVu0FVECTOR amb;
    sceVu0FVECTOR ambs;

    limit = cloak;
    worldman->SetActiveLayer(5);
    if (affectColorRate) {
        affectColorRate += affectColorCnt;
        if (affectColorRate <= 0) {
            affectColorRate = 0;
            affectColor = 0;
        }

        ccDrawEnv::active->SetFogBlend(affectColorRate, affectColor);
    }

    near = 0;
    if (activeCamPtr->type == 1) {
        setTransparency = 1.0f;
        transparency = 1.0f;
    }

    if (transDist != 0) {
        if (game->area == 0) {
#ifdef VERSION_JP
#pragma stale_hascall(0, 1)
#endif
            rate = ccGetCameraTransparency(pos, base->width, base->height, 4000.0f, 400.0f, near);
        }
        else {
            rate = ccGetCameraTransparency(pos, base->width, base->height, 7000.0f, 600.0f, near);
        }

        if (activeCamPtr->type == 1) {
            rate = 1.0f;
        }

        transparency = setTransparency * rate;
        if (near) {
            (ccDrawEnv::active)->SetShadowAlpha(setTransparency);
        }
        else {
            (ccDrawEnv::active)->SetShadowAlpha(transparency);
        }
    }
    else {
        transparency = setTransparency;
        (ccDrawEnv::active)->SetShadowAlpha(setTransparency);
    }

    anmPG->localtp = transparency;
    if (transparency >= 0.05f || near) {
        ccDrawEnv::active->shadowLength = base->height + 2.0f * base->height;
        if (hitAttribute & 0x40000) {
            ccDrawEnv::active->GetAmbient(amb);
            ambs[0] = amb[0] / 2.0f;
            ambs[1] = amb[1] / 2.0f;
            ambs[2] = amb[2] / 2.0f;
            ccDrawEnv::active->SetAmbient(ambs);
            worldman->SleepDistantLight();
            anmPG->Draw();
            worldman->AwakeDistantLight();
            ccDrawEnv::active->SetAmbient(amb);
        }
        else {
            anmPG->Draw();
        }
    }

    (ccDrawEnv::active)->ResetShadowAlpha(0x80);
    ccDrawEnv::active->ResetFogBlend();
    worldman->SetActiveLayer(0);
}

void ccPucciguso::ChatMessageSender()
{
    if (game->area && chatRequest) {
        ccChat->OpenChat(this, chatText);
        chatRequest = 0;
    }
}

// Fills chatText with "#a" replaced by name, or by the player's name when name is 0.
void ccPucciguso::ChatMessage(char* message, char* name)
{
    int n;
    char* mp;
    char* np;
    char c;

    n = 0;
    mp = message;
    np = chatText;
    while ((c = *mp) != '\0') {
        if (c == '#') {
            if (mp[1] == 'a') {
                if (name) {
                    strcpy(np, name);
                }
                else {
                    strcpy(np, CharName(getPartyMenberChar(0)));
                }

                while (*np) {
#ifdef VERSION_JP
                    np += 2;
                    n += 2;
#elif defined(VERSION_KR)
                    if (*np >= 0x20 && *np < 0x7F) {
                        np++;
                        n++;
                    }
                    else {
                        np += 2;
                        n += 2;
                    }
#else
                    np++;
                    n++;
#endif
                }

                mp += 2;
            }
        }
        else {
#ifdef VERSION_JP
            *np = c;
            np[1] = mp[1];
            mp += 2;
            np += 2;
            n += 2;
#elif defined(VERSION_KR)
            if (c >= 0x20 && c < 0x7F) {
                *np = c;
                mp++;
                np++;
                n++;
            }
            else {
                *np = c;
                np[1] = mp[1];
                mp += 2;
                np += 2;
                n += 2;
            }
#else
            *np = c;
            mp++;
            np++;
            n++;
#endif
        }

        if (n >= 79) {
            break;
        }
    }

    *np = '\0';
    chatRequest = 1;
}

inline void ccPuccigusoNote(ccPucciguso* pg, ccAnmNote* note)
{
    switch (note->event) {
    case 0x8001:
    case 0x8002:
    case 0x8003:
    case 0x8004:
    case 0x8005:
        break;
    case 1:
    case 2:
        ccSeSetParamInu(note->param, pg);
        if (pg->actNum == 5) {
            pg->PawSmoke(pg->dirc[2], 15);
        }

        if (pg->actNum == 3 && note->param == 0) {
            pg->PawSmoke(pg->dirc[2], 3);
        }
        break;
    case 3:
        break;
    }
}

static void ccPuccigusoCheckNote(ccAnmNote* note)
{
    ccPuccigusoNote(pcgs, note);
}

inline int IsRiding()
{
    if (pcgs) {
        return 1;
    }

    return 0;
}

// The Grunty race polls the ride and moves it to the start line
bool CheckRidePucciguso()
{
    return IsRiding();
}

void ccPuccigusoSetPos(float* p, float* d)
{
    if (IsRiding()) {
        sceVu0CopyVector(pcgs->pos, p);
        sceVu0CopyVector(pcgs->dirc, d);
    }
}
