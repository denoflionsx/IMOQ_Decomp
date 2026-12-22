#line 2 "D:\\usr\\RpgUS\\prog\\source\\boss04.cpp"
#include "source/eventarea.h"
#include "source/boss.h"
#include "source/bosscam.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "source/areab0.h"
#include "source/bosseff.h"

#include "system/fade.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#ifdef VERSION_JP
#include "string.h"
#endif

enum {
    BOSS04_ACT_PREDICTION = 3,
    BOSS04_ACT_WAVE = 4,
#ifndef VERSION_JP
    BOSS04_ACT_EXEC_PREDICTION = 5,
    BOSS04_ACT_DATADRAIN = 6,
#endif
    BOSS04_ACT_WANDER = 20,
#ifdef VERSION_JP
    BOSS04_ACT_TRANSFER = 25,
    BOSS04_ACT_BACKDASH = 26,
    BOSS04_ACT_JUMP = 27,
#else
    BOSS04_ACT_TRANSFER = 21,
    BOSS04_ACT_BACKDASH = 22,
    BOSS04_ACT_JUMP = 23,
    BOSS04_ACT_SKILL = 24,
    BOSS04_ACT_MAGIC = 25,
#endif
};

#ifdef VERSION_JP
inline void SetBlurFunc(ccBossBlur* b, ccBossBlurFunc f)
#else
static const float sPi = 3.1415927f;

inline void SetBlurFunc(ccBossBlur* b, void (*f)(float*, float*, unsigned int*))
#endif
{
    b->m_func = f;
}

#ifdef VERSION_US
class PRED_TEXT {
public:
    /* 0x000 */ ccLayer* layer;
    /* 0x010 */ ccAnm anmText;
    /* 0x120 */ sceVu0FVECTOR pos;
    /* 0x130 */ sceVu0FVECTOR dirc;

    PRED_TEXT()
    {
        layer = new ccLayer;
        layer->Init(0xFE, sysLayer.view);
        layer->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
        ZERO_VECTOR(pos);
        ZERO_VECTOR(dirc);
    }

    ~PRED_TEXT()
    {
        delete layer;
    }

    void Begin(int id);

    // Nonzero once the text animation ends
    int Draw()
    {
        int aws;

        cameraGetRot(dirc, camID);
        aws = anmText.AnimateForward();
        ccLayer::active = layer;
        anmText.Draw();
        worldman->SetActiveLayer(0);
        return aws;
    }
#pragma stale_hascall(0, 0, 0, 0, 0, 1, 0, 1, 0, 1)
}; /* size 0x140 */
typedef char check_size_PRED_TEXT[sizeof(PRED_TEXT) == 0x140 ? 1 : -1];
#endif

class PREDICTION_T {
public:
    /* 0x00 */ sceVu0FVECTOR camPos;
    /* 0x10 */ sceVu0FVECTOR camView;
    /* 0x20 */ char quakeSW;
    /* 0x24 */ float quakeOffset;
    /* 0x28 */ float transparency;
    /* 0x2C */ int actCount;
    /* 0x30 */ ccLayer* revLayer;

    PREDICTION_T()
    {
        Init();
    }

    void Init()
    {
        ZERO_VECTOR(camPos);
        ZERO_VECTOR(camView);
        quakeSW = 0;
        quakeOffset = 0.0f;
        transparency = 1.0f;
        actCount = 0;
        revLayer = 0;
    }
}; /* size 0x40 */
typedef char check_size_PREDICTION_T[sizeof(PREDICTION_T) == 0x40 ? 1 : -1];

class ccBoss04 : public ccBoss {
public:
#ifdef VERSION_JP
    /* 0x28330 */ ccClump* clumpx;
    /* 0x28334 */ ccClump* clumpw;
    /* 0x28338 */ ccAnm* anmw;
    /* 0x2833C */ ccIBossEff* m_effMagic;
    /* 0x28340 */ ccIBossEff* m_effDead;
    /* 0x28344 */ ccBufferReverce* m_br;
    /* 0x28348 */ int m_bEpitaph;
    /* 0x2834C */ int m_dmgCount;
    /* 0x28350 */ int actSubProccess;
    /* 0x28354 */ int actSubCount;
    /* 0x28358 */ int m_stageEffId;
    /* 0x2835C */ int m_predId;
    /* 0x28360 */ int m_atkWait[2];
    /* 0x28368 */ int m_bHighDrive;
    /* 0x2836C */ int m_bPredOnce;
    /* 0x28370 */ int m_actPattern;
    /* 0x28374 */ int m_patCount[4];
    /* 0x28384 */ float m_rotZ;
    /* 0x28388 */ float m_transparency;
    /* 0x28390 */ PREDICTION_T m_predInfo;
#else
#ifndef VERSION_US
    class PRED_TEXT {
    public:
        /* 0x000 */ ccLayer* layer;
        /* 0x010 */ ccAnm anmText;
        /* 0x120 */ sceVu0FVECTOR pos;
        /* 0x130 */ sceVu0FVECTOR dirc;

        PRED_TEXT()
        {
            layer = new ccLayer;
            layer->Init(0xFE, sysLayer.view);
            layer->SetFrame(0.0f, 0.0f, LAYER_W, LAYER_H);
            ZERO_VECTOR(pos);
            ZERO_VECTOR(dirc);
        }

        ~PRED_TEXT()
        {
            delete layer;
        }

        void Begin(int id);

        // Nonzero once the text animation ends
        int Draw()
        {
            int aws;

            cameraGetRot(dirc, camID);
            aws = anmText.AnimateForward();
            ccLayer::active = layer;
            anmText.Draw();
            worldman->SetActiveLayer(0);
            return aws;
        }
    }; /* size 0x140 */
    typedef char check_size_PRED_TEXT[sizeof(PRED_TEXT) == 0x140 ? 1 : -1];
#endif
    /* 0x29350 */ ccClump* clumpx;
    /* 0x29354 */ ccClump* clumpw;
    /* 0x29360 */ PRED_TEXT m_predTxt;
    /* 0x294A0 */ ccAnm* anmw;
    /* 0x294A4 */ ccIBossEff* m_effMagic;
    /* 0x294A8 */ ccIBossEff* m_effDead;
    /* 0x294AC */ ccBufferReverce* m_br;
    /* 0x294B0 */ ENTRYAFTERIMAGE_T m_eai;
    /* 0x29500 */ ccEffect* m_effStart;
    /* 0x29504 */ int actSubProccess;
    /* 0x29508 */ int actSubCount;
    /* 0x2950C */ int m_stageEffId;
    /* 0x29510 */ int m_predId;
    /* 0x29514 */ int m_reservePred;
    /* 0x29518 */ float m_rotZ;
    /* 0x2951C */ float m_transparency;
    /* 0x29520 */ int m_skillID;
    /* 0x29530 */ PREDICTION_T m_predInfo;
    /* 0x29570 */ int m_patMode;
#endif

    ccBoss04();
#ifndef VERSION_JP
    void Think();
    int ExecPatternIndex(int* patTbl, int index);
    void Affect();
#endif
    ~ccBoss04();
#ifdef VERSION_JP
    void Affect();
    void Action();
    void Think();
#endif
    void OnThinkNeutral();
    void OnThinkDmg();
#ifdef VERSION_JP
    int CheckEpitaph();
#endif
    void OnThinkWave();
#ifndef VERSION_JP
    void OnThinkDrain();
#endif
    void OnThinkPrediction();
#ifdef VERSION_US
    void OnThinkDrainAtk();
    void CalcAroundPos(float* cp, float dirc, float x, float z);
    void OnThinkExecPrediction();
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    void OnThinkDrainAtk();
    void CalcAroundPos(float* cp, float* center, float dirc, float x, float z);
    void OnThinkExecPrediction();
#endif
    int OnMeteoSworm();
    int OnIceBreak();
    int OnThunderStorm();
    int OnGroundQuake();
#ifdef VERSION_JP
    void OnMagicCamera();
    void OffMagicCamera();
#else
    void OnMagicCamera(ccChar* tp);
    void OnMagicCamera(float* vp, float* d, float* offset, short cameraID);
    void OffMagicCamera(int resetMode);
#endif
    void OnThinkBackDash();
    void OnThinkJump();
    void OnThinkWander();
#ifdef VERSION_JP
    void OnThinkStop();
#endif
    void OnThinkChase();
#ifdef VERSION_JP
    void OnThinkReturn();
#endif
    void OnThinkEscape();
    void OnThinkTransfer();
    void OnThinkEpitaph();
    void OnThinkEpitaphWave();
#ifdef VERSION_JP
    void InitPattern();
#else
    void OnThinkDashCenter();
    void OnThinkDead();
    void OnThinkSkill();
    void OnThinkMagic();
    void ChangePatternTbl(int* tbl, int mode);
#endif
}; /* size 0x29580, JP 0x283D0 */
#ifdef VERSION_JP
#ifdef __MWERKS__
typedef char check_size_ccBoss04[sizeof(ccBoss04) == 0x283D0 ? 1 : -1];
#endif

static char* boss0xAnmTbl[24] = {
    "ANM_ex41nut", 0, 0, "ANM_ex41act1", "ANM_ex41act2", 0, 0, 0, 0, 0, 0, 0, "ANM_ex4xnut", "ANM_ex4xact1", "ANM_ex4xdea0", 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#else
#ifdef __MWERKS__
typedef char check_size_ccBoss04[sizeof(ccBoss04) == 0x29580 ? 1 : -1];
#endif

#ifndef VERSION_US
static inline void HideCommandTarget(ccBoss* bs)
{
    bs->EraseCmndTarget();
    if (ccMenu) {
        ccMenu->cursolOff = 1;
    }
}

static inline void ShowCommandTarget(ccBoss* bs)
{
    bs->EntryCmndTarget();
    if (ccMenu) {
        ccMenu->cursolOff = 0;
    }
}
#endif

inline void OpenDrainMenu(ccMenuCtrl* m, int n)
{
    m->streamNum = 68;
    m->streamFlag = 1 << n;
    m->openReqNum = 0x104A;
    m->mode = 0;
    m->firstTime = 1;
}

#ifdef VERSION_US
static int boss04NormalActTbl[52] = {
    2, 60, 4, 1,    2,  90, 17, 3,  10, 0, 2,  60, 1, 6,  1000, 3,    14, 3,  17, 10, 0,  2, 60, 4,   2,  60,
    1, 3,  6, 1000, 10, 0,  2,  60, 17, 2, 90, 15, 2, 30, 6,    1000, 2,  90, 4,  2,  90, 1, 2,  120, 17, -1,
};

static int boss04SuperActTbl[50] = {
    2, 60, 16, 3,  17, 2, 30, 10, 0, 2,  90, 6, 1500, 4, 2,    60, 1,  2, 60, 14, 2, 60, 17,  10, 0,
    2, 60, 17, 10, 0,  2, 60, 17, 2, 90, 15, 2, 30,   6, 1000, 2,  90, 4, 2,  90, 1, 2,  120, 17, -1,
};
#else
static int boss04NormalActTbl[42] = {
    2, 60, 4, 1, 2, 90, 17, 3, 10, 0, 2, 60, 1, 6, 1000, 3, 14, 3, 10, 0, 2, 60, 4, 2, 60, 1, 3, 15, 2, 30, 6, 1000, 2, 90, 4, 2, 90, 1, 2, 120, 17, -1,
};

static int boss04SuperActTbl[45] = {
    2, 60, 16, 3, 17, 2, 30, 10, 0, 2, 90, 6, 1500, 4, 2, 60, 1, 2, 60, 14, 3, 10, 0, 2, 60, 4, 2, 60, 1, 3, 15, 2, 30, 6, 1000, 2, 90, 4, 2, 90, 1, 2, 120, 17, -1,
};
#endif

static int boss04EpitaphActTbl[31] = {
    2, 60, 6, 1000, 3, 18, 2, 90, 4, 1, 3, 3, 10, 0, 2, 90, 17, 3, 18, 2, 90, 1, 3, 17, 3, 11, 151, 2, 60, 3, -1,
};

// A reserved prediction takes priority
inline void ccBoss04::ChangePatternTbl(int* tbl, int mode)
{
    int* t;

    t = tbl;
    SetPatternTbl(t);
    m_patMode = mode;
    if (!CheckEpitaph() && m_reservePred) {
        ExecPattern(15, 0, 0, 0);
    }
    else {
        m_reservePred = 0;
        patIndex = ExecPatternIndex(t, 0);
    }
}

// Shows text id before the camera and plays its voice
#ifdef VERSION_US
inline void PRED_TEXT::Begin(int id)
{
    char* anmName[4] = { "ANM_ex41txt1", "ANM_ex41txt2", "ANM_ex41txt4", "ANM_ex41txt3" };
    float cpos[4];
    float crot[4];
    float ofs[4];
    float mat[4][4];
    float r;

    anmText.SetAnm(ccStream::GetCCSAdrs("x41"), anmName[id], 0);
#else
inline void ccBoss04::PRED_TEXT::Begin(int id)
{
    char* anmName[4] = { "ANM_ex41txt1", "ANM_ex41txt2", "ANM_ex41txt4", "ANM_ex41txt3" };
    float cpos[4];
    float crot[4];
    float ofs[4];
    float mat[4][4];
    float r;

#ifdef VERSION_KR
    anmText.SetAnm(ccStream::GetCCSAdrs("x41"), anmName[id], 0);
#else
    anmText.SetAnm(ccStream::GetCCSAdrs("x41" LANGUAGE_SUFFIX), anmName[id], 0);
#endif
#endif
    anmText.SetRenderState(CCRS_ZENABLE, 0);
    cameraGetPos(cpos, camID);
    cpos[3] = 1.0f;
    cameraGetRot(crot, camID);
    crot[3] = 1.0f;
    ccTransPosW2P(cpos, cpos);
    ccTransPosW2P(crot, crot);
    r = ccGetDirc(cpos, crot);
    ZERO_VECTOR(ofs);
    sceVu0CopyVector(pos, cpos);
    ofs[0] = 1000.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, r);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0ApplyMatrix(ofs, mat, ofs);
    sceVu0AddVector(pos, pos, ofs);
    ccTransPosP2W(pos, pos);
    int voice[4] = { 0, 1, 3, 2 };
    ccEvVoiceRequest(-40, voice[id]);
}

static char* boss0xAnmTbl[26] = {
    "ANM_ex41nut", 0, 0, 0, "ANM_ex41act2", 0, 0, 0, 0, 0, 0, 0, "ANM_ex4xnut", "ANM_ex4xact1", "ANM_ex4xdea0", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

static void ccThBoss04Delete(void* bs)
{
    delete (ccBoss04*)bs;
}

void ccThBoss04(ccTscb* tscb)
{
    ccBoss04* bs;
    tscb->name = "BOSS04";

    bs = new ccBoss04;

    SetDeleteFunc(tscb, ccThBoss04Delete, bs);

    tscb->param[1] = (spointer)bs;
    do {
        tscb->Breath(1);
#ifndef VERSION_JP
        font->SetType(0);
#endif

        bs->Main();
    } while (!bs->CheckExit());

    tscb->param[0] = 1;
    for (;;) {
        tscb->Breath(1);
    }
}

ccBoss04::ccBoss04()
{
    SetBaseParam(ccGetBossParam(3), &param);

    actAnmTbl = boss0xAnmTbl;

    OffExit();

    OnDraw();

    OnBodyHit();

    OnCheatHP();

    ((ccChar*)plw.pw)->GetPos(pos);
    ((ccChar*)plw.pw)->GetDirc(dirc);
    pos[1] -= 500.0f;
    pos[2] += 10.0f;

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);

#ifdef VERSION_PAL
    ccsc = ccStream::GetCCSAdrs("x41" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("x41");
#endif

    clump = 0;

    clumpx = 0;

    clumpw = 0;

    anm = new ccAnm;

    ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);

    anmw = new ccAnm;

#ifdef VERSION_JP
    m_bEpitaph = 0;
    m_dmgCount = 0;
#endif

    m_effMagic = 0;
    actSubCount = 0;
    actSubProccess = 0;
    m_predInfo.Init();
    m_stageEffId = -1;
#ifdef VERSION_JP
    m_bHighDrive = 0;
    InitPattern();
#endif
    m_effDead = 0;
    m_effMagic = 0;
#ifndef VERSION_JP
    m_skillID = 0;
    m_effStart = 0;
    m_reservePred = 0;
#endif

    ccEntryCmnd(this);
#ifdef VERSION_JP
    memset(m_atkWait, 0, sizeof(m_atkWait));
    m_bHighDrive = 0;
    m_bPredOnce = 0;
#endif

    InitBossEffect(32);
    InitCenterPos();
    InitStageEffect();

#ifdef VERSION_JP
    InitBossCamera(200.0f, 1000.0f);
#elif defined(VERSION_US)
    InitBossCamera(200.0f, 1500.0f);
#else
    InitBossCamera(250.0f, 1500.0f);
    bossCam->SetMaxRenge(600.0f);
#endif

    InitAfterImage(anm, 32);
#ifndef VERSION_JP
    {
        ENTRYAFTERIMAGE_T* t = &m_eai;
        t->maxFrame = 20.0f;
        t->color = -1;
        t->colorAlpha = 100.0f;
        t->colorSpd = 0.0f;
        t->transparency = 1.0f;
        t->transSpd = -0.05f;
    }
#endif

    bossBlur->Enable();
    SetBlurFunc(bossBlur, ccBoss03BlurParamCB);

#ifndef VERSION_JP
    ChangePatternTbl(boss04NormalActTbl, 0);
#endif
}

ccBoss04::~ccBoss04()
{
    delete anm;
    delete anmw;
}

void ccBoss04::Affect()
{
#ifndef VERSION_JP
    if (affectType != 21) {
        if (actForbid == 2) {
            return;
        }
        if (lockPlayer) {
            return;
        }
    }
#endif

    ccBoss::Affect();

#ifdef VERSION_JP
    switch (affectType) {
    case 1:
    case 3:
        m_dmgCount++;
        if (!m_bHighDrive && GetPP() >= GetMaxPP() / 3) {
            m_bHighDrive = 1;
            m_bPredOnce = 1;
        }
        break;
    }
#else
    switch (affectType) {
    case 21:
        HP = 5000;
        maxHP = 5000;

        break;

    case 1:
    case 3:
        if (!m_patMode) {
            if (GetPP() >= GetMaxPP() >> 1) {
                ChangePatternTbl(boss04SuperActTbl, 1);
            }
        }
        break;
    }
#endif
}

#ifdef VERSION_JP
void ccBoss04::Action()
{
    switch (actNum) {
    case BOSS_ACT_DRAIN:
        cheatHP = 0;
        ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
        moveSpd = 0.0f;
        m_bEpitaph = 1;
        InitPattern();
        break;
    case BOSS_ACT_DEAD:
        switch (actProccess) {
        case 0:
            ccDeleteCmnd(this);
            m_effDead = BeginDeadEffect(2000.0f, 2000.0f);
            actProccess++;
            moveSpd = 0.0f;
            ZERO_VECTOR(moveVector);
            break;
        case 1:
            if (!IsBossEffEnabled(m_effDead)) {
                OnExit();
                changeCamera(1);
                m_effDead = 0;
            }
            break;
        }
        break;
    case BOSS_ACT_NEUTRAL:
    case BOSS_ACT_DMG0:
    case BOSS_ACT_DMG1:
    case BOSS04_ACT_PREDICTION:
    case BOSS04_ACT_WAVE:
    case BOSS_ACT_ATK2:
    case BOSS_ACT_EPITAPH:
    case BOSS_ACT_EPITAPH_ATK:
    case BOSS04_ACT_WANDER:
    case 21:
    case 22:
    case 23:
    case 24:
    case BOSS04_ACT_BACKDASH:
    case BOSS04_ACT_JUMP:
        break;
    default:
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);
        break;
    }
}
#endif

void ccBoss04::Think()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
        OnThinkNeutral();
        break;

#ifndef VERSION_JP
    case BOSS_ACT_MOV0:
        OnThinkDashCenter();
        break;
#endif

    case BOSS_ACT_DMG0:
        OnThinkDmg();
        break;

    case BOSS_ACT_DMG1:
        OnThinkDmg();
        break;

#ifdef VERSION_JP
    case BOSS04_ACT_PREDICTION:
        OnThinkPrediction();
#else
    case BOSS04_ACT_EXEC_PREDICTION:
        OnThinkExecPrediction();
#endif
        break;

    case BOSS04_ACT_WAVE:
        OnThinkWave();
        break;

#ifdef VERSION_JP
    case BOSS_ACT_ATK2:
        break;
#else
    case BOSS04_ACT_PREDICTION:
        OnThinkPrediction();
        break;

    case BOSS04_ACT_DATADRAIN:
        OnThinkDrainAtk();
        break;
#endif

    case BOSS_ACT_DRAIN:
#ifndef VERSION_JP
        OnThinkDrain();
#endif
        break;

    case BOSS_ACT_EPITAPH:
        OnThinkEpitaph();
        break;

    case BOSS_ACT_EPITAPH_ATK:
        OnThinkEpitaphWave();
        break;

    case BOSS_ACT_DEAD:
#ifndef VERSION_JP
        OnThinkDead();
#endif
        break;

    case BOSS04_ACT_WANDER:
        OnThinkWander();
        break;
#ifdef VERSION_JP
    case 21:
        OnThinkStop();
        break;
    case 22:
        OnThinkChase();
        break;
    case 23:
        OnThinkReturn();
        break;
    case 24:
        OnThinkEscape();
        break;
#endif

    case BOSS04_ACT_TRANSFER:
        OnThinkTransfer();
        break;

    case BOSS04_ACT_BACKDASH:
        OnThinkBackDash();
        break;

    case BOSS04_ACT_JUMP:
        OnThinkJump();
#ifndef VERSION_JP
        break;

    case BOSS_ACT_ESCAPE:
        OnThinkEscape();

        break;

    case BOSS_ACT_CHASE:
        OnThinkChase();
        break;

    case BOSS04_ACT_SKILL:
        OnThinkSkill();
        break;

    case BOSS04_ACT_MAGIC:
        OnThinkMagic();
#endif
        break;

    default:
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);
        break;
    }
}

#ifndef VERSION_JP
int ccBoss04::ExecPatternIndex(int* patTbl, int index)
{
    int _index;
    int pattern;
    int af;
    short an;
    ccChar* target;
    int id;
    _index = index;
    pattern = patTbl[index++]; // Read only by the restart below
    af = 1;

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);

    if (pattern == -1) {
        pattern = patTbl[0];
        index = af;
    }

    patNum = pattern;

    switch (pattern) {
    case 14:

        m_reservePred = 1;

        ChangeAction(BOSS04_ACT_PREDICTION, 3, 4);

        break;
    case 15:

        ChangeAction(BOSS04_ACT_EXEC_PREDICTION, 3, 4);

        m_reservePred = 0;

        break;
    case 9:
    case 11:
    case 10:

        if (pattern == 9 || pattern == 10) {
            int target = patTbl[index++];
            if (target < 0) {
                int n = abs(ccRand());
                ccChar* ch;
                ccChar* chTbl[3];
                int chNum;
                int i;
                chNum = 0;

                for (i = 0; i < 3; i++) {
                    ch = ccPartyManager.GetMemberChar(i);
                    if (ccCheckTarget(ch) && ch->condition.dead) {
                        chTbl[chNum++] = ch;
                    }
                }

                if (chNum == 0) {
                    ExecPattern(2, -1, 0, 0);
                    break;
                }

                targetChar = chTbl[abs(ccRand()) % chNum];
            }
            else {
                targetChar = SelectTarget(target, 999999.0f);
            }
        }

        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            targetChar = SelectTarget(3, 999999.0f);

            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ExecPattern(2, 30, 0, 0);
                return _index;
            }
        }
        CalcTargetInfo();

        if (pattern == 10) {
            int s[3] = { 0x9D, 0x9E, 0xA0 }; // Random sound; its play call is compiled out
            s[abs(ccRand() % 3)];

            ChangeAction(BOSS04_ACT_SKILL, 3, 4);
        }
        else {
            id = patTbl[index++];
            if (pattern == 9) {
                target = targetChar;
            }
            else {
                target = this;
            }

            ccItemSkillRequest(this, target, id, 1);

            ExecPattern(2, -2, 0, 0);
        }
        break;
    case 1:

        if (CheckEpitaph()) {
            ChangeAction(BOSS_ACT_EPITAPH_ATK, 3, 4);
        }
        else {
            ChangeAction(BOSS04_ACT_WAVE, 3, 4);
        }
        break;
    case 16:

        ChangeAction(BOSS04_ACT_DATADRAIN, 3, 4);
        break;
    case 17:

        ChangeAction(BOSS04_ACT_BACKDASH, 3, 4);
        break;
    case 18:

        ChangeAction(BOSS04_ACT_MAGIC, 3, 4);
        break;
    default:

        index = ccBoss::ExecPatternIndex(patTbl, _index);
        break;
    }

    return index;
}
#endif

void ccBoss04::OnThinkNeutral()
{
#ifdef VERSION_JP
    if (stop || condition.hold) {
        return;
    }

    targetChar = SelectTarget(0, 999999.0f);
    if (!targetChar) {
        SetStopTime(30);
        ChangeAction(21, 3, 0);
        return;
    }
    CalcTargetInfo();
    if (!IsValidArea(posP)) {
        IsValidArea(posP);
        ChangeAction(BOSS04_ACT_TRANSFER, 3, 0);
        return;
    }

    if (m_bPredOnce) {
        m_bPredOnce = 0;
        ChangeAction(BOSS04_ACT_PREDICTION, 3, 4);
        return;
    }

    switch (m_actPattern) {
    case 0:
        SetStopTime(30);
        ChangeAction(21, 3, 0);
        m_actPattern = 1;
        break;
    case 1: {
        int r = abs(ccRand()) % 3;
        switch (r) {
        case 0:
            ChangeAction(BOSS04_ACT_WANDER, 3, 0);
            break;
        case 1:
            SetStopTime((ccRand() & 15) + 30);
            ChangeAction(21, 3, 0);
            break;
        case 2:
            ChangeAction(BOSS04_ACT_BACKDASH, 3, 0);
            break;
        }
        if (m_patCount[1]++ >= (m_bHighDrive ? 1 : 2)) {
            m_patCount[1] = 0;
            m_actPattern = 2;
        }
        break;
    }
    case 2:
        if (targetDist > 900.0f) {
            ChangeAction(22, 3, 0);
            return;
        }
        if (m_bHighDrive) {
            int r = ccRand() & 1;
            switch (r) {
            case 0:
                ChangeAction(BOSS04_ACT_WAVE, 3, 4);
                break;
            case 1:
                ChangeAction(BOSS04_ACT_PREDICTION, 3, 4);
                break;
            }
        }
        else {
            ChangeAction(BOSS04_ACT_WAVE, 3, 4);
        }
        m_actPattern = 1;
        break;
    }
#else
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
#endif

    ccSetDirc(&dirc[2], targetDirc, 0x100);

#ifndef VERSION_JP
    if (m_stopTime > 0) {
        if (m_stopCounter++ <= m_stopTime) {
            return;
        }
        m_stopTime = 0;
    }
    else if (m_stopTime == -1) {
        return;
    }
    else if (m_stopTime == -2) {
        if (skillID) {
            return;
        }
        m_stopTime = 0;
    }

    targetChar = SelectTarget(0, 999999.0f);
    if (ccCheckTarget(targetChar)) {
        CalcTargetInfo();

        ChangeNextPattern();
    }
#endif
}

#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 1)
#endif

void ccBoss04::OnThinkDmg()
{
    if (CheckEpitaph()) {
        ChangeAction(BOSS_ACT_EPITAPH, 1, 4);
    }
    else {
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
    }
    SpdDown(0.0f, 5.0f);
}

#ifdef VERSION_JP
inline int ccBoss04::CheckEpitaph()
{
    return m_bEpitaph;
}
#endif

void ccBoss04::OnThinkWave()
{
#ifndef VERSION_JP
    sceVu0FVECTOR v;
#endif
    int aws;
    switch (actProccess) {
    case 0:

        anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);
        anmw->frameSpd = 0x200;

        actProccess++;

        break;
    case 1:

#ifdef VERSION_JP
        if (actCount++ >= 44) {
            if (actCount == 45) {
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);
                scFadeDef->EntryFlash(15, 0x80E0FFFF);
            }
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            DrawParts(anmw, 0);
            if (anmStatus && aws) {
                UnlockPlayer();
                ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
                actProccess++;
            }
        }
        if (actCount == 70) {
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    sceVu0FVECTOR tposP;
                    sceVu0CopyVector(tposP, ch->posP);
                    if (ccGetDist(posP, tposP) <= 900.0f) {
                        ch->EntryAffect(this, 1, 0, 0, 0);
                    }
                }
            }
        }
#else
        if (anm->frameNow == 25) {
            ccSeOn3D(0xDF, pos);
        }
        else if (anm->frameNow == 42) {
            ccSeOn3D(0xE0, pos);
        }

        if (anm->frameNow < 44) {
            break;
        }
        if (anm->frameNow == 45) {
            ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            scFadeDef->EntryFlash(15, 0x80E0FFFF);
        }

        else if (anm->frameNow == 59) {
            ccBossSkillDamage(this, pos, 13);
        }

        if (checkCameraShakeRange(pos)) {
            v[0] = 15.0f;
            v[1] = 15.0f;
            v[2] = 15.0f;
            v[3] = 1.0f;

            if (bossCam) {
                bossCam->QuakeCam(v);
            }
        }

        aws = anmw->AnimateForward();
        anmw->SetMatrix_PosRotZYX(pos, dirc);
        DrawParts(anmw, 0);

        if (anmStatus && aws) {
            ChangeNextPattern();
        }
#endif
        break;
    }
}

#ifndef VERSION_JP
void ccBoss04::OnThinkDrain()
{
    cheatHP = 0;

    ChangePatternTbl(boss04EpitaphActTbl, 2);

    ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
    moveSpd = 0.0f;
}

// Camera 1500 units from p along d
inline void PredictionCamPos(float* cp, float* p, float d)
{
    float op[4];
    float mat[4][4];
    float tp[4];

    ZERO_VECTOR(op);
    op[0] = 1500.0f;
    op[2] = 50.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0RotMatrixZ(mat, mat, d);
    sceVu0ApplyMatrix(op, mat, op);
    ccTransPosW2P(tp, p);
    sceVu0AddVector(cp, tp, op);
    ccTransPosP2W(cp, cp);
}
#endif

void ccBoss04::OnThinkPrediction()
{
#ifndef VERSION_JP
    int cnt;
    cnt = actCount++;
#endif

    switch (actProccess) {
    case 0:
#ifdef VERSION_JP
        if (actCount++ == 0) {
            LockPlayer(0);
        }
        if (anmStatus) {
            actProccess++;
        }
#else
        if (cnt == 0) {
            sceVu0FVECTOR cp;
            sceVu0FVECTOR vp;
#ifndef VERSION_US
            int skillID;
#endif
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ExecPattern(2, -1, 0, 0);
                break;
            }
            CalcTargetInfo();

            LockPlayer(0);

#ifdef VERSION_US
            EraseCmndTarget();
#else
            HideCommandTarget(this);
#endif

            sceVu0CopyVector(vp, pos);
            vp[2] = 300.0f;
            PredictionCamPos(cp, pos, targetDirc);
            changeCamera(3);
            cameraSetPos(cp, camID);
            cameraSetView(vp, camID);
#ifndef VERSION_US
            m_predId = ccSys->count % 4;
            switch (m_predId) {
            case 0:
                skillID = 0x40;
                break;
            case 1:
                skillID = 0x41;
                break;
            case 2:
                skillID = 0x43;
                break;
            case 3:
                skillID = 0x42;
                break;
            }
            if (_g_bossEffManager) {
                _g_bossEffManager->OnCinemaMode(skillID);
            }
#endif
        }
        else if (cnt >= 45) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            m_stageEffId = BeginStageEffect(0x64000000, 15, 15, 30000);

#ifdef VERSION_US
            m_predId = ccSys->count % 4;
#endif

            actCount = 0;
            actProccess++;
        }
#endif

        break;
    case 1:

#ifndef VERSION_JP
        if (cnt >= 15) {
            ccEvVoiceStop();
            actProccess++;
        }

        break;
    case 2:

        m_predTxt.Begin(m_predId);
#endif

        actProccess++;
#ifdef VERSION_JP
        m_predId = abs(ccRand() % 4);
        if (m_stageEffId != -1 && CheckStageEffect(m_stageEffId)) {
            EndStageEffect(m_stageEffId, 0, -1);
        }
        if (m_predId != 1) {
            m_stageEffId = BeginStageEffect(0x64000000, 15, 15, 0x7FFF);
        }
        actSubProccess = 0;
        actSubCount = 0;
        m_predInfo.Init();
        m_predInfo.transparency = 1.0f;
#endif

        break;
#ifdef VERSION_JP
    case 2: {
        int bEnd;
        switch (m_predId) {
        case 0:
            bEnd = OnMeteoSworm();
            break;
        case 1:
            bEnd = OnIceBreak();
            break;
        case 2:
            bEnd = OnThunderStorm();
            break;
        case 3:
            bEnd = OnGroundQuake();
            break;
        }
        if (bEnd) {
            actProccess++;
            if (m_stageEffId >= 0) {
                EndStageEffect(m_stageEffId, 0x64000000, 15);
            }
            m_stageEffId = -1;
        }
        break;
    }
#endif
    case 3: {
#ifdef VERSION_JP
        float t = m_predInfo.transparency + 1.0f / 15.0f;
        if (t > 1.0f) {
            t = 1.0f;
            UnlockPlayer();
            ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
        }
        SetTransparencyOf(this, t);
        m_predInfo.transparency = t;
#else
        int anmEnd;

        anmEnd = m_predTxt.Draw();

        if (anmEnd) {
            ccChar* ch = SelectTarget(0, 999999.0f);
            if (ccCheckTarget(ch) && !ch->condition.dead) {
                sceVu0FVECTOR vp;
                sceVu0FVECTOR d;
                sceVu0FVECTOR offset;
                targetChar = ch;
                CalcTargetInfo();

                sceVu0CopyVector(vp, ch->pos);
                ZERO_VECTOR(d);
                ZERO_VECTOR(offset);
                d[2] = targetDirc;
                offset[0] = 1500.0f;
                offset[2] = 100.0f;
                vp[2] += 200.0f;
                OnMagicCamera(vp, d, offset, 3);
            }

            actCount = 0;
            actProccess++;
        }
#endif

        break;
    }

#ifndef VERSION_JP
    case 4:

        if (cnt == 0) {
            ccChar* ch;

            int idTbl[4] = { 0xAB, 0xAA, 0xAD, 0xA9 };
            int i;
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ccCheckTarget(ch) && !ch->condition.dead) {
                    ccItemSkillCompel(this, ch, idTbl[m_predId], 0);
                }
            }
        }
        else if (cnt == 60) {
            actCount = 0;
            actProccess++;
        }

        break;
    case 5:

        EndStageEffect(m_stageEffId, 0x64000000, 15);
        actProccess++;
        actCount = 0;
        break;
    case 6:

        if (actCount++ == 15) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();

            UnlockPlayer();

#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif

            changeCamera(2);

            OffMagicCamera(0);
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            ChangeNextPattern();
        }
        break;
#endif
    }
}

#ifndef VERSION_JP
void ccBoss04::OnThinkDrainAtk()
{
    int pn;
#ifndef VERSION_US
    int count;
    count = actCount++;
#endif
    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        LockPlayer(0);
#ifdef VERSION_US
        EraseCmndTarget();

        pn = ccPartyManager.CheckMemberID(targetChar->base->id);
        OpenDrainMenu(ccMenu, pn);
#else
        HideCommandTarget(this);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(-1);
        }
#endif

        actProccess++;
#ifndef VERSION_US
        actCount = 0;
#endif

        break;
    case 1:
#ifndef VERSION_US
        if (count == 45) {
            pn = ccPartyManager.CheckMemberID(targetChar->base->id);
            OpenDrainMenu(ccMenu, pn);
            actProccess++;
        }
        break;
    case 2:
#endif

        if (ccMenu->CheckMenuType() == -1) {
            if (ccCheckTarget(targetChar) && !targetChar->condition.dead) {
                targetChar->EntryAffect(this, 13, 0, 0, 0);
            }
            UnlockPlayer();
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            ChangeNextPattern();
        }
        break;
    }
}

#ifdef VERSION_US
inline void ccBoss04::CalcAroundPos(float* cp, float dirc, float x, float z)
#else
inline void ccBoss04::CalcAroundPos(float* cp, float* center, float dirc, float x, float z)
#endif
{
    sceVu0FVECTOR op;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR tp;

    ZERO_VECTOR(op);
    op[0] = x;
    op[2] = z;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0RotMatrixZ(mat, mat, dirc);
    sceVu0ApplyMatrix(op, mat, op);
#ifdef VERSION_US
    ccTransPosW2P(tp, targetPos);
#else
    ccTransPosW2P(tp, center);
#endif
    sceVu0AddVector(cp, tp, op);
    ccTransPosP2W(cp, cp);
}

void ccBoss04::OnThinkExecPrediction()
{
    int count;
    sceVu0FVECTOR vp;
    sceVu0FVECTOR cp;
    int cnt;
    int bEnd;
#ifndef VERSION_US
    int skillID;
#endif
    count = actCount++;
    float t;

    switch (actProccess) {
    case 0:
        if (count == 0) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ExecPattern(2, -1, 0, 0);
                break;
            }
            CalcTargetInfo();

#ifdef VERSION_US
            EraseCmndTarget();
            LockPlayer(1);

            sceVu0CopyVector(vp, targetChar->pos);
            vp[2] += 200.0f;
            t = targetDirc;
            CalcAroundPos(cp, t, 2000.0f, 50.0f);
#else
            HideCommandTarget(this);
            LockPlayer(1);
            switch (m_predId) {
            case 0:
                skillID = 0xE;
                break;
            case 1:
                skillID = 0xF;
                break;
            case 2:
                skillID = 0x11;
                break;
            case 3:
                skillID = 0x10;
                break;
            }
            if (_g_bossEffManager) {
                _g_bossEffManager->OnCinemaMode(skillID);
            }

            sceVu0CopyVector(vp, pos);
            vp[2] += 300.0f;
            t = centerDirc;
            CalcAroundPos(cp, pos, t, 1800.0f, 50.0f);
#endif
            if (m_predId != 3) {
                changeCamera(3);
                cameraSetPos(cp, camID);
                cameraSetView(vp, camID);
            }
            else {
                bossCam->SetMode(5, 0.0f, 0, 0);
                bossCam->SetFreeCamPosView(cp, vp);
            }

#ifndef VERSION_US
            dirc[2] = centerDirc;
#endif
        }
        else if (count == 30) {
            anm->SetAnm(ccsc, "ANM_ex41act1", 0);

            actSubCount = 0;
            actCount = 0;
            actProccess++;
        }
        break;
    case 1:

        if (anmStatus) {
#ifndef VERSION_US
            sceVu0FVECTOR vp;
            sceVu0FVECTOR cp;

            dirc[2] = targetDirc;
#endif
            actProccess++;

            if (m_predId != 1) {
                ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
                m_stageEffId = BeginStageEffect(0x64000000, 15, 15, 0x7FFF);
            }

            actSubProccess = 0;
            actSubCount = 0;

            m_predInfo.Init();
            m_predInfo.transparency = 1.0f;

#ifndef VERSION_US
            sceVu0CopyVector(vp, targetChar->pos);
            vp[2] += 200.0f;
            t = targetDirc;
            CalcAroundPos(cp, targetPos, t, 2000.0f, 50.0f);
            if (m_predId != 3) {
                changeCamera(3);
                cameraSetPos(cp, camID);
                cameraSetView(vp, camID);
            }
            else {
                bossCam->SetMode(5, 0.0f, 0, 0);
                bossCam->SetFreeCamPosView(cp, vp);
            }
#endif
        }
        else {
            cnt = actSubCount++;

            switch (cnt) {
            case 0:
                ccSeOn(0xE9);
                break;
            case 45:
                ccSeOn(0xC4);
                break;
            case 70:
                ccSeOnNote(0xC4, 0x41);
                break;
            }
        }
        break;
    case 2:

        bEnd = 0;

        switch (m_predId) {
        case 0:
            bEnd = OnMeteoSworm();
            break;
        case 1:

            bEnd = OnIceBreak();
            break;
        case 2:

            bEnd = OnThunderStorm();
            break;
        case 3:

            bEnd = OnGroundQuake();
            break;
        }

        if (bEnd) {
            actProccess++;
#ifdef VERSION_US
            if (m_stageEffId >= 0) {
                EndStageEffect(m_stageEffId, 0x64000000, 15);
            }
#else
            if (m_predId != 1 && m_stageEffId >= 0) {
                EndStageEffect(m_stageEffId, 0x64000000, 15);
            }
#endif
            m_stageEffId = -1;
        }

        break;
    case 3:

        t = m_predInfo.transparency;
        t += 0.06666667f;
        if (t >= 1.0f) {
            t = 1.0f;
            if (m_predId != 3) {
                changeCamera(2);
            }
            else {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }

#ifdef VERSION_US
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            UnlockPlayer();
            EntryCmndTarget();
#else
            if (m_predId != 1) {
                ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            }
            UnlockPlayer();
            ShowCommandTarget(this);
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            ChangeNextPattern();
        }
        setTransparency = transparency = t;
        m_predInfo.transparency = t;
        break;
    }
}
#endif

int ccBoss04::OnMeteoSworm()
{
    float t;
    int effId;
    sceVu0FVECTOR sp;
    sceVu0FVECTOR ep;
#ifndef VERSION_JP
    sceVu0FVECTOR cp;
    sceVu0FVECTOR vp;
#endif

    if (actSubProccess) {
        cameraSetView(m_predInfo.camView, 3);
    }
    switch (actSubProccess) {
    case 0:
        if (actSubCount++ == 0) {
            effId = ccBossEffMagicSquareCreate(pos, BLAZE_MODE);

            OffDraw();
#ifdef VERSION_JP
            EraseCmndTarget();
#endif
        }

        if (actSubCount >= 30) {
            CalcEffectCameraPos(targetPos, -1000.0f, sp);

            sceVu0CopyVector(ep, targetPos);
            sp[2] = 3000.0f;

#ifdef VERSION_JP
            OnMagicCamera();
#else
            OnMagicCamera((ccChar*)0);

            cameraGetPos(cp, camID);
            cp[2] += 100.0f;
            cameraGetView(vp, camID);
            vp[2] += 200.0f;
            cameraSetPos(cp, camID);
            cameraSetView(vp, camID);
#endif

            effId = ccBossEffMeteoSwormCreate(sp, ep, 50, 500.0f, 50.0f, &m_predInfo.camView);
            m_effMagic = ccGetBossEffAdrs(effId);
            actSubProccess++;
        }
        break;

    case 1:
        if (!m_effMagic->m_bEnabled) {
#ifdef VERSION_JP
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ch->EntryAffect(this, 1, 0, 0, 0);
                }
            }
            OffMagicCamera();
#else
            ccBossSkillDamage(this, pos, 14);

            OffMagicCamera(0);
#endif
            OnDraw();
#ifdef VERSION_JP
            EntryCmndTarget();
#endif

            return 1;
        }
        break;
    }

    return 0;
}

int ccBoss04::OnIceBreak()
{
#ifdef VERSION_JP
    int effMagicId;
    sceVu0FVECTOR tpos;

    sceVu0CopyVector(tpos, targetPos);
#endif
    switch (actSubProccess) {
    case 0:

#ifdef VERSION_JP
        if (actSubCount++ == 0) {
            if (CheckStageEffect(m_stageEffId)) {
                EndStageEffect(m_stageEffId, 0, -1);
            }
            m_stageEffId = -1;
            m_stageEffId = BeginStageEffect(0x64000000, 15, 15, 0x7FFF);
            ccBossEffMagicSquareCreate(pos, ICE_MODE);
            m_effMagic = 0;
            EraseCmndTarget();
        }
        else if (actSubCount == 30) {
            sceVu0FVECTOR dirc;
            float v;
            float genR;
            float outR;
            int num;
            int life;

            tpos[2] = 1000.0f;
            ZERO_VECTOR(dirc);
            dirc[0] = 1.5707964f;
            dirc[3] = 1.0f;
            v = 10.0f;
            genR = outR = 200.0f;
            num = 8;
            life = 100;
            effMagicId = ccBossEffForceGeneratorCreate(tpos, dirc, v, genR, outR, num, life, BRIGHT_WHITE_MODE);
            m_effMagic = ccGetBossEffAdrs(effMagicId);
        }
        if (m_effMagic && !m_effMagic->m_bEnabled) {
            actSubCount = 0;
            actSubProccess++;
            m_effMagic = 0;
        }
#else
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar)) {
                ChangeNextPattern();
                return 1;
            }
            CalcTargetInfo();
        }

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEffId = BeginStageEffect(0x64000000, 15, 15, 0x7FFF);

        ccBossEffMagicSquareCreate(pos, ICE_MODE);

        ccSeOn3D(0xE1, pos);

        actSubProccess++;
#endif

        break;
    case 1:

#ifdef VERSION_JP
        if (!m_effMagic) {
            sceVu0FVECTOR tdirc;
            sceVu0FVECTOR param;

            ZERO_VECTOR(tdirc);
            param[0] = 0.0f;
            param[1] = 0.33333334f;
            param[2] = 10.0f;
            effMagicId = ccBossEffAutoSamonRingCreate(tpos, tdirc, param, 35);
            m_effMagic = ccGetBossEffAdrs(effMagicId);
        }
        else if (!m_effMagic->m_bEnabled) {
            m_effMagic = 0;
            actSubProccess++;
            m_br = 0;
        }
        break;
    case 2: {
        effMagicId = ccBossEffIceBreakCreate(targetPos, 2.0f);
        m_effMagic = ccGetBossEffAdrs(effMagicId);
        actSubProccess++;

        ccLayer* revLayer = new ccLayer(1, sysLayer.view);
        revLayer->SetFrame(0.0f, 0.0f, 512.0f, 384.0f);
        m_predInfo.revLayer = revLayer;
        m_br = 0;
        m_br = new ccBufferReverce;
        OffDraw();
        EndStageEffect(m_stageEffId, 0x64000000, 15);
        m_stageEffId = -1;
        break;
    }
#else
        if (actSubCount++ == 30) {
            sceVu0FVECTOR d;
            sceVu0FVECTOR tpos;
            float v;
            float genR;
            float outR;
            int num;
            int life;
            int id;
            int i;
            ccChar* ch;
            sceVu0CopyVector(tpos, targetPos);
            tpos[2] = 1000.0f;
            ZERO_VECTOR(d);
            d[0] = 1.5707964f;
            d[3] = 1.0f;
#ifdef VERSION_PAL
            v = 1.2f * 10.0f;
#else
            v = 10.0f;
#endif
            genR = 200.0f;
            outR = 200.0f;
            num = 8;
            life = 100;

            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ccCheckTarget(ch) && !ch->condition.dead) {
                    sceVu0CopyVector(tpos, ch->pos);
                    tpos[2] = 1000.0f;
                    id = ccBossEffForceGeneratorCreate(tpos, d, v, genR, outR, num, life, BRIGHT_WHITE_MODE);
                    m_effMagic = ccGetBossEffAdrs(id);

                    ccSeOn3D(0xE2, pos);
                }
            }

            actSubProccess++;
        }

        break;
    case 2:

        if (actSubCount++ == 130) {
            ccSeOn3D(0xE3, pos);
        }

        if (!m_effMagic->m_bEnabled) {
            sceVu0FVECTOR tdirc;
            sceVu0FVECTOR param;
            sceVu0FVECTOR tpos;
            int id;

            sceVu0CopyVector(tpos, targetPos);
            ZERO_VECTOR(tdirc);
            tdirc[2] = targetDirc;

            param[0] = 0.0f;
            param[1] = 0.33333334f;
            param[2] = 10.0f;

            id = ccBossEffAutoSamonRingCreate(tpos, tdirc, param, 35);
            m_effMagic = ccGetBossEffAdrs(id);

            actSubCount = 0;
            actSubProccess++;
        }

        break;
#endif
    case 3:

        if (!m_effMagic->m_bEnabled) {
#ifdef VERSION_JP
            ccBossSkillDamage(this, targetPos, 2);
            delete m_br;
            m_br = 0;
            OnDraw();
            EntryCmndTarget();
            delete m_predInfo.revLayer;
            return 1;
#else
            int id;
            ccChar* ch;
            int allDead;
            int i;
            allDead = 1;

            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ccCheckTarget(ch)) {
                    sceVu0FVECTOR tpos;
                    sceVu0CopyVector(tpos, ch->pos);
                    id = ccBossEffIceBreakCreate(tpos, 2.0f);

                    m_effMagic = ccGetBossEffAdrs(id);

                    allDead = 0;
                }
            }

            if (allDead) {
                id = ccBossEffIceBreakCreate(targetPos, 2.0f);

                m_effMagic = ccGetBossEffAdrs(id);
            }

            ccLayer* revLayer = new ccLayer(1, sysLayer.view);
#ifdef VERSION_US
            revLayer->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
#else
            revLayer->SetFrame(0.0f, 0.0f, LAYER_W, LAYER_H);
#endif
            m_predInfo.revLayer = revLayer;

            m_br = new ccBufferReverce;

            OffDraw();

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            EndStageEffect(m_stageEffId, 0x64000000, 15);

            ccSeOn(0xE4);

            actSubProccess++;
#endif
        }

#ifndef VERSION_JP
        break;
    case 4:

        actSubCount++;

        if (!m_effMagic->m_bEnabled) {
            OnDraw();

#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif
            UnlockPlayer();

            m_effMagic = 0;

            ccBossSkillDamage(this, targetPos, 2);

            delete m_br;
            delete m_predInfo.revLayer;

#ifdef VERSION_US
            ccSeOn3DNote(0x42, pos, 0x34);
            ccSeOn3D(0x41, pos);
            ccSeOn3D(0x38, pos);

            ChangeNextPattern();
#else
            ccSeOn3DNote(0x42, targetPos, 0x34);
            ccSeOn3D(0x41, targetPos);
            ccSeOn3D(0x38, targetPos);

            return 1;
#endif
        }
        else {
            ccLayer::active = m_predInfo.revLayer;
            m_br->MakePacket();
        }
#endif
        break;
    }

#ifdef VERSION_JP
    if (actSubProccess >= 2 && m_br) {
        ccLayer::active = m_predInfo.revLayer;
        m_br->MakePacket();
    }
#endif

    return 0;
}

int ccBoss04::OnThunderStorm()
{
    int id;
    sceVu0FVECTOR tpos;
#ifndef VERSION_JP
    sceVu0FVECTOR vp;
    sceVu0FVECTOR d;
#endif
    sceVu0CopyVector(tpos, targetPos);
#ifndef VERSION_JP
    sceVu0FVECTOR offset;
#endif
    switch (actSubProccess) {
    case 0:
        if (actSubCount++ == 0) {
            ccBossEffMagicSquareCreate(pos, LIGHTNING_MODE);
        }
        else if (actSubCount == 30) {
            tpos[2] = 1000.0f;
#ifdef VERSION_JP
            id = ccBossEffThunderStormCreate(targetChar, 200.0f, 16);
#else
            id = ccBossEffThunderStormCreate(targetPos, 200.0f, 16);
#endif

            m_effMagic = ccGetBossEffAdrs(id);
            actSubProccess++;
            actSubCount = 0;

            OffDraw();

#ifdef VERSION_JP
            EraseCmndTarget();
            scFadeDef->EntryFlash(15, 0x80E0FFFF);
#else
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 1, 0, 1)
            scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
#else
            scFadeDef->EntryFlash(15, 0x80E0FFFF);
#endif

            sceVu0CopyVector(vp, targetPos);
            sceVu0CopyVector(d, dirc);
            ZERO_VECTOR(offset);
            offset[0] = 1500.0f;
            offset[2] = 100.0f;
            vp[2] += 200.0f;
#ifdef VERSION_US
            OnMagicCamera(vp, d, offset, 3);
#endif
#endif
        }

        break;

    case 1:
        if (!m_effMagic->m_bEnabled) {
#ifdef VERSION_JP
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ch->EntryAffect(this, 1, 0, 0, 0);
                }
            }
            OnDraw();
            EntryCmndTarget();
#else
            ccBossSkillDamage(this, pos, 17);

            OnDraw();

            OffMagicCamera(0);
#endif

            return 1;
        }
        break;
    }

    return 0;
}

int ccBoss04::OnGroundQuake()
{
    int id;
    sceVu0FVECTOR tpos;
#ifndef VERSION_JP
    sceVu0FVECTOR cp;
    sceVu0FVECTOR vp;
    sceVu0FVECTOR d;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR v;
#endif
    sceVu0CopyVector(tpos, targetPos);

    switch (actSubProccess) {
    case 0:

#ifdef VERSION_JP
        id = ccBossEffRockTowerCreate(tpos, 32);
#else
        id = ccBossEffRockTowerCreate(tpos, 128);
#endif
        m_effMagic = ccGetBossEffAdrs(id);

        OffDraw();

#ifdef VERSION_JP
        EraseCmndTarget();
        OnMagicCamera();
#else
        sceVu0CopyVector(vp, targetPos);
        ZERO_VECTOR(d);
        d[2] = targetDirc;
        ZERO_VECTOR(offset);
        offset[0] = 1000.0f;
        offset[2] = 100.0f;

#ifndef VERSION_US
        vp[2] += 200.0f; // Overwritten by the next line
#endif

        vp[2] = 0.0f;
#ifdef VERSION_US
        CalcAroundPos(cp, centerDirc, 1000.0f, 500.0f);
#else
        CalcAroundPos(cp, targetPos, centerDirc, 1000.0f, 500.0f);
#endif
        bossCam->SetFreeCamPosView(cp, vp);
#endif

        actSubProccess++;
        actSubCount = 0;

        break;
#ifdef VERSION_JP
    case 1: {
        sceVu0FVECTOR cview;
        sceVu0FVECTOR cpos;

        if (!m_effMagic->m_bEnabled) {
            OffMagicCamera();
            EntryCmndTarget();
            OnDraw();
            return 1;
        }
        sceVu0CopyVector(cview, m_predInfo.camView);
        sceVu0CopyVector(cpos, m_predInfo.camPos);
        switch (m_predInfo.quakeSW) {
        case 0:
            if (m_predInfo.actCount++ == 0) {
                m_predInfo.quakeOffset = fabs(ccRandF(50.0f));
                cpos[2] += m_predInfo.quakeOffset;
                cview[2] += m_predInfo.quakeOffset;
                cameraSetView(cview, 3);
            }
            else {
                m_predInfo.quakeSW = 1;
                m_predInfo.actCount = 0;
            }
            break;
        case 1:
            if (m_predInfo.actCount++ == 0) {
                cpos[2] -= m_predInfo.quakeOffset;
                cview[2] -= m_predInfo.quakeOffset;
                cameraSetView(cview, 3);
            }
            else {
                m_predInfo.quakeSW = 0;
                m_predInfo.actCount = 0;
            }
            break;
        }
        break;
    }
#else
    case 1:

        ZERO_VECTOR(v);
        v[0] = v[1] = 35.0f;
        bossCam->QuakeCam(v);

        if (!m_effMagic->m_bEnabled) {
            OnDraw();

            ccBossSkillDamage(this, pos, 16);

            return 1;
        }
        break;
#endif
    }

    return 0;
}

#ifdef VERSION_JP
void ccBoss04::OnMagicCamera()
#else
void ccBoss04::OnMagicCamera(ccChar* tp)
#endif
{
    sceVu0FVECTOR cpos;
    sceVu0FVECTOR tpos;
#ifndef VERSION_JP
    sceVu0FVECTOR vp;

    if (!tp) {
        tp = targetChar;
    }
#endif

    changeCamera(3);

#ifdef VERSION_JP
    sceVu0CopyVector(tpos, targetPos);
    CalcEffectCameraPos(targetPos, 1500.0f, cpos);
    cpos[2] = 100.0f;
    cameraSetPos(cpos, 3);
    cameraSetView(tpos, 3);
#else
    if (tp == targetChar || !ccCheckTarget(tp)) {
        sceVu0CopyVector(tpos, targetPos);
    }
    else {
        sceVu0CopyVector(tpos, tp->pos);
    }

    sceVu0CopyVector(vp, tpos);
    vp[2] += 200.0f;
    CalcEffectCameraPos(tpos, 1500.0f, cpos);
    cameraSetPos(cpos, 3);
    cameraSetView(vp, 3);
#endif

    m_predInfo.Init();
    sceVu0CopyVector(m_predInfo.camPos, cpos);
    sceVu0CopyVector(m_predInfo.camView, tpos);
}

#ifdef VERSION_JP
void ccBoss04::OffMagicCamera()
{
    int camid = 2;
    changeCamera(camid);
}
#else
void ccBoss04::OnMagicCamera(float* vp, float* d, float* offset, short cameraID)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR cp;
    sceVu0FVECTOR op;
    sceVu0FVECTOR vpP;
    sceVu0FVECTOR cpP;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0RotMatrixX(mat, mat, d[0]);
    sceVu0RotMatrixY(mat, mat, d[1]);
    sceVu0RotMatrixZ(mat, mat, d[2]);
    sceVu0ApplyMatrix(op, mat, offset);

    ccTransPosW2P(vpP, vp);
    sceVu0AddVector(cpP, op, vpP);
    ccTransPosP2W(cp, cpP);

    if (cameraID == 2) {
        if (bossCam) {
            bossCam->SetMode(5, 0.0f, 0, 0);
            bossCam->SetFreeCamPosView(cp, vp);
            cameraSetPos(cp, 3);
        }
    }
    else {
        changeCamera(cameraID);
        cameraSetPos(cp, cameraID);
        cameraSetView(vp, cameraID);
    }
}

void ccBoss04::OffMagicCamera(int resetMode)
{
    if (resetMode) {
        if (bossCam) {
            bossCam->SetMode(6, 0.0f, 0, 0);
        }
    }
    else {
        changeCamera(2);
    }
}
#endif

void ccBoss04::OnThinkBackDash()
{
    if (actCount++ == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        HideCommandTarget(this);
#else
        EraseCmndTarget();
#endif
        SpdUp(150.0f, 150.0f);

        if (!IsValidArea(posP)) {
            sceVu0FVECTOR cr;
            cameraGetRot(cr, camID);
            moveDirc = 3.1415927f + cr[2];
            if (moveDirc < -3.1415927f) {
                moveDirc += 6.2831855f;
            }
            else if (moveDirc > 3.1415927f) {
                moveDirc -= 6.2831855f;
            }
        }
    }
    else {
        if (!IsValidArea(posP)) {
#ifdef VERSION_JP
            EntryCmndTarget();
            moveSpd = 0.0f;
            ZERO_VECTOR(moveVector);
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
            return;
#else
            moveDirc = centerDirc;
#endif
        }

        if (actCount % 10 == 0) {
            sceVu0FVECTOR cr;
            sceVu0FVECTOR v;

            cameraGetRot(cr, camID);

            if (actProccess) {
                moveDirc = 1.0471976f + cr[2];
            }
            else {
                moveDirc = cr[2] - 1.0471976f;
            }
            actProccess ^= 1;

            if (moveDirc < -3.1415927f) {
                moveDirc += 6.2831855f;
            }
            else if (moveDirc > 3.1415927f) {
                moveDirc -= 6.2831855f;
            }

            sceVu0UnitVector(v);
            v[0] = 3.0f * cosf(moveDirc);
            v[1] = 3.0f * sinf(moveDirc);
#ifdef VERSION_JP
            effSmoke(pos, v, 8.0f, 60, 0x6A, 0x200, 0x20);
#else
            effSmoke(pos, v, 8.0f, 60, 0x72, 0x200, 0x20);
#endif
        }

        if (actCount > 30) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ShowCommandTarget(this);
#else
            EntryCmndTarget();
#endif
            moveSpd = 0.0f;
            sceVu0UnitVector(moveVector);

#ifdef VERSION_JP
            ChangeAction(BOSS_ACT_NEUTRAL, 3, 0);
#else
            ChangeNextPattern();
#endif
        }
    }
}

void ccBoss04::OnThinkJump()
{
}

void ccBoss04::OnThinkWander()
{
#ifdef VERSION_JP
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    if (actCount++ == 0) {
        moveDirc = ccRandF();
        moveSpd = 10.0f;
    }
    else if (actCount == 150) {
        ChangeAction(21, 3, 4);
        return;
    }

    if (!IsValidArea(posP)) {
        ChangeAction(23, 3, 4);
    }
#else
    ChangeNextPattern();
#endif
}

#ifdef VERSION_JP
void ccBoss04::OnThinkStop()
{
    moveSpd = 0.0f;
    ccSetDirc(&dirc[2], targetDirc, 0x100);
    switch (actProccess) {
    case 0:
        actCount = m_stopTime;
        actProccess++;
        break;
    case 1:
        if (actCount-- <= 0) {
            if (CheckEpitaph()) {
                ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
            }
            else {
                ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
            }
        }
        break;
    }
}
#endif

void ccBoss04::OnThinkChase()
{
#ifdef VERSION_JP
    moveSpd = 5.0f;
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    if (actCount++ == 150 || targetDist < 100.0f) {
        ChangeAction(21, 3, 4);
    }
    if (!IsValidArea(posP)) {
        SetStopTime(15);
        ChangeAction(21, 3, 4);
    }
    ccSetDirc(&moveDirc, targetDirc, 0x100);
#else
    int cnt;

    switch (actProccess) {
    case 0:
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ChangeNextPattern();
                return;
            }
        }
        CalcTargetInfo();

#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
#endif

        ccSeOnNote(0x39, 0x37);

        moveDirc = targetDirc;
        moveSpd = 100.0f;

        actProccess++;

        break;

    case 1:
        cnt = actCount++;

        if (targetDist < 200.0f || cnt > 150) {
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif
            ChangeNextPattern();
            return;
        }

        if (!IsValidArea(posP)) {
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif
            ExecPattern(6, 500, 0, 0);
            return;
        }

        if ((cnt & 3) == 0) {
            EntryAfterImage(&m_eai);
            if (cnt == 0) {
                ccSeOn(0xE5);
            }
        }
        break;
    }
#endif

    dirc[2] = moveDirc;
#ifdef VERSION_JP
    moveSpd = 20.0f;
#endif
}

#ifdef VERSION_JP
void ccBoss04::OnThinkReturn()
{
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    moveSpd = 10.0f;
    moveDirc = centerDirc;
    switch (actProccess) {
    case 0:
        actCount = 150;
        actProccess++;
        break;
    case 1:
        if (centerDist <= 100.0f) {
            ChangeAction(21, 3, 4);
        }
        if (actCount-- <= 0) {
            SetStopTime(30);
            ChangeAction(21, 3, 4);
        }
        break;
    }
    ccSetDirc(&dirc[2], moveDirc, 0x100);
}
#endif

void ccBoss04::OnThinkEscape()
{
#ifdef VERSION_JP
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    ChangeAction(23, 3, 4);
#else
    float d;
    switch (actProccess) {
    case 0:

        d = sPi + targetDirc;

        if (d > sPi) {
            d -= 2.0f * sPi;
        }
        else if (d < -sPi) {
            d += 2.0f * sPi;
        }

        if (IsValidArea(posP) && centerDist < 1500.0f) {
            d = centerDirc;
        }

        moveSpd = 100.0f;

        actProccess++;

        break;
    case 1:

        if (actCount++ >= 150 || targetDist > 1500.0f) {
            ChangeNextPattern();
            return;
        }

        if (actCount > 60) {
            moveSpd = 50.0f;
        }

        if (actCount >= 30) {
            if (!IsValidArea(posP)) {
                ExecPattern(6, 1500, 0, 0);
                return;
            }
        }

        if (stop || condition.hold) {
            moveSpd = 0.0f;
        }
        break;
    }
#endif

    ccSetDirc(&dirc[2], moveDirc, 0x100);
}

void ccBoss04::OnThinkTransfer()
{
    float t;

    switch (actProccess) {
    case 0:
        LockPlayer(0);
#if defined(VERSION_KR) || defined(VERSION_PAL)
        HideCommandTarget(this);
#else
        EraseCmndTarget();
#endif
        m_transparency = 1.0f;
        m_rotZ = 0.0f;
        actProccess++;
        break;
    case 1: {
        float rotZ;

        t = m_transparency - 0.016666668f;
        if (t < 0.0f) {
            t = 0.0f;
            actProccess++;
        }

        m_transparency = t;
        rotZ = m_rotZ;
        rotZ += 0.62831855f;
        if (rotZ < -3.1415927f) {
            rotZ += 6.2831855f;
        }

        if (rotZ > 3.1415927f) {
            rotZ -= 6.2831855f;
        }

        m_rotZ = rotZ;
        moveVector[1] = 16.666666f;
        if (actCount++ == 10) {
            ENTRYAFTERIMAGE_T t;

            t.color = -1;
            t.transSpd = (m_transparency - 1.0f) / 15.0f;
            t.colorAlpha = 0.0f;
            t.colorSpd = 0.0f;
            t.transparency = m_transparency;
            actCount = 0;
        }
        break;
    }
    case 2: {
        sceVu0FVECTOR offset;
        sceVu0FMATRIX mat;

        ZERO_VECTOR(offset);
        sceVu0UnitMatrix(mat);
        sceVu0AddVector(posP, centerPosP, offset);
        posP[2] = 1000.0f;
        ccTransPosP2W(pos, posP);
        actProccess++;
        break;
    }
    case 3: {
        float v;
        float genR;
        float outR;
        int num;
        int life;
        int type;
        sceVu0FVECTOR d;

        ZERO_VECTOR(d);
        d[0] = 1.5707964f;
        d[3] = -1.0f;
        v = 16.666666f;
        genR = outR = 1000.0f;
        num = 16;
        life = 120;
        type = BRIGHT_YELLOW_MODE;
        ccBossEffForceGeneratorCreate(pos, d, v, genR, outR, num, life, type);
        actCount = 0;
        actProccess++;
        break;
    }
    case 4: {
        float rot;
        sceVu0FVECTOR p;

        t = m_transparency;
        t += 0.016666668f;
        if (t > 1.0f) {
            t = 1.0f;
        }

        m_transparency = t;
        rot = m_rotZ;
        rot += 0.62831855f;
        if (rot > 3.1415927f) {
            rot -= 6.2831855f;
        }

        if (rot < 3.1415927f) {
            rot += 6.2831855f;
        }

        m_rotZ = rot;
        moveVector[2] = -16.666666f;
        sceVu0CopyVector(p, posP);
        sceVu0AddVector(p, p, moveVector);
        if (p[2] < 0.0f) {
            sceVu0UnitVector(moveVector);
            posP[2] = 0.0f;
            actProccess++;
        }

        if (actCount++ == 10) {
            ENTRYAFTERIMAGE_T t;

            t.color = -1;
            t.transSpd = (m_transparency - 1.0f) / 15.0f;
            t.colorAlpha = 0.0f;
            t.colorSpd = 0.0f;
            t.transparency = m_transparency;
            actCount = 0;
        }
        break;
    }
    case 5:
        ccTransPosP2W(pos, posP);
        m_transparency = 1.0f;
        UnlockPlayer();
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ShowCommandTarget(this);
#else
        EntryCmndTarget();
#endif
        ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
        break;
    }

    setTransparency = transparency = m_transparency;
    dirc[2] = m_rotZ;
}

void ccBoss04::OnThinkEpitaph()
{
#ifdef VERSION_JP
    int r;
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }

    if (!IsValidArea(posP)) {
        ChangeAction(23, 3, 0);
        return;
    }
    if (m_dmgCount >= 20) {
        if ((ccRand() & 1) == 1) {
            ChangeAction(24, 3, 0);
        }
        m_dmgCount = 0;
        return;
    }

    r = ccRand() & 3;
    switch (r) {
    case 0:
        ChangeAction(BOSS04_ACT_WANDER, 3, 0);
        break;
    case 1:
        ChangeAction(BOSS_ACT_EPITAPH_ATK, 3, 4);
        break;
    case 2:
        ChangeAction(21, 3, 0);
        break;
    }
#else
    int count = actCount++;

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    ccSetDirc(&dirc[2], targetDirc, 0x100);

    if (m_stopTime > 0) {
        if (m_stopCounter++ <= m_stopTime) {
            return;
        }
        m_stopTime = 0;
    }
    else if (m_stopTime == -1) {
        return;
    }
    else if (m_stopTime == -2) {
        if (skillID) {
            return;
        }
        m_stopTime = 0;
    }

    targetChar = SelectTarget(0, 999999.0f);
    if (ccCheckTarget(targetChar)) {
        CalcTargetInfo();

        ChangeNextPattern();
    }
#endif
}

void ccBoss04::OnThinkEpitaphWave()
{
#ifndef VERSION_JP
    sceVu0FVECTOR v;
#endif
    int aws;
    switch (actProccess) {
    case 0:

        anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);
        anmw->frameSpd = 0x200;
        actProccess++;
#ifdef VERSION_JP
        LockPlayer(0);
#endif

        break;
    case 1:

#ifdef VERSION_JP
        if (actCount++ == 40) {
            ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            scFadeDef->EntryFlash(15, 0x80E0FFFF);
        }
        if (actCount >= 40) {
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            DrawParts(anmw, 0);
            if (anmStatus && aws) {
                ChangeAction(BOSS_ACT_EPITAPH, 1, 4);
            }
        }
        if (actCount == 60) {
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ch->EntryAffect(this, 1, 0, 0, 0);
                }
            }
            UnlockPlayer();
        }
#else
        if (anm->frameNow == 25) {
            ccSeOn3D(0xDF, pos);
        }
        else if (anm->frameNow == 35) {
            ccSeOn3D(0xE0, pos);
        }

        if (anm->frameNow < 40) {
            break;
        }
        if (anm->frameNow == 40) {
            ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            scFadeDef->EntryFlash(15, 0x80E0FFFF);
        }

        else if (anm->frameNow == 55) {
            ccBossSkillDamage(this, pos, 13);
        }

        if (checkCameraShakeRange(pos)) {
            v[0] = 15.0f;
            v[1] = 15.0f;
            v[2] = 15.0f;
            v[3] = 1.0f;

            if (bossCam) {
                bossCam->QuakeCam(v);
            }
        }

        aws = anmw->AnimateForward();
        anmw->SetMatrix_PosRotZYX(pos, dirc);
        DrawParts(anmw, 0);

        if (anmStatus && aws) {
            ChangeNextPattern();
        }
#endif
        break;
    }
}

#ifdef VERSION_JP
void ccBoss04::InitPattern()
{
    m_actPattern = 0;
    memset(m_patCount, 0, sizeof(m_patCount));
}
#else
void ccBoss04::OnThinkDashCenter()
{
    sceVu0FVECTOR tpP;
    SpdUp(50.0f, 50.0f);

    switch (actProccess) {
    case 0:
#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
#endif

        actProccess++;

        ccSeOn3D(0xE5, pos);

        break;
    case 1:

        if ((actCount & 3) == 3) {
            EntryAfterImage(&m_eai);
            if (actCount == 3) {
                ccSeOn3DNote(0x39, pos, 0x37);
                ccSeOn3D(0xE5, pos);
            }
        }

        if (actCount > 120) {
            actProccess++;
            break;
        }

        sceVu0CopyVector(tpP, dashPos);
        ccTransPosW2P(tpP, tpP);
        moveDirc = ccGetDirc(posP, tpP);

        if (ccGetDist(posP, tpP) < 200.0f) {
            actProccess++;
        }
        dirc[2] = moveDirc;

        actCount++;

        break;
    case 2:

#ifdef VERSION_US
        EntryCmndTarget();
#else
        ShowCommandTarget(this);
#endif
        ChangeNextPattern();
        break;
    }
}

void ccBoss04::OnThinkDead()
{
    switch (actProccess) {
    case 0:

        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);

        ccDeleteCmnd(this);
#ifdef VERSION_US
#pragma stale_hascall(0, 1)
#endif
        m_effDead = BeginDeadEffect(2000.0f, 2000.0f);

        actProccess++;

        break;
    case 1:

        if (m_effDead && !m_effDead->m_bEnabled) {
            m_effDead = 0;
        }
        if (anmStatus && !m_effDead) {
            OnExit();
        }
        break;
    }
}

void ccBoss04::OnThinkSkill()
{
    sceVu0FVECTOR vp;
    sceVu0FVECTOR d;
    sceVu0FVECTOR offset;
    float height;
    ccSetDirc(&dirc[2], targetDirc, 0x100);

    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar)) {
            ExecPattern(2, -1, 0, 0);
            break;
        }

#ifndef VERSION_US
        CalcTargetInfo();
#endif

        height = 200.0f;

        sceVu0CopyVector(vp, targetPos);
        vp[2] = height;
        sceVu0UnitVector(d);
        d[2] = targetDirc;

        sceVu0UnitVector(offset);
        offset[0] = 1000.0f;

        OnMagicCamera(vp, d, offset, 3);
        {
            int s[3] = { 0x9D, 0x9E, 0xA0 };

            m_skillID = s[abs(ccRand() % 3)];
        }
        m_effStart = effSkillStart(this, m_skillID, 0, 0);

#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
#endif
        LockPlayer(1);
#ifndef VERSION_US
        ccBossCinemaSkill(m_skillID);
#endif

        actProccess++;

        break;
    case 1:

        if (m_effStart && m_effStart->endFlag) {
            m_effStart = 0;
        }
        if (actCount++ >= 30 && !m_effStart) {
#ifdef VERSION_US
            EntryCmndTarget();

            ccItemSkillCompel(this, targetChar, m_skillID, 0);
            EraseCmndTarget();
#else
            ShowCommandTarget(this);

            ccItemSkillCompel(this, targetChar, m_skillID, 0);
            HideCommandTarget(this);
#endif

            actCount = 0;
            actProccess++;
        }
        break;
    case 2:

        if (actCount++ == 50) {
            actCount = 0;
            actProccess++;
        }

        break;
    case 3:

        if (actCount++ == 15) {
            UnlockPlayer();
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif

            changeCamera(2);
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            ChangeNextPattern();
        }
        break;
    }
}

void ccBoss04::OnThinkMagic()
{
    int cnt;
    sceVu0FVECTOR vp;
    sceVu0FVECTOR d;
    sceVu0FVECTOR offset;
    float height;
    cnt = actCount++;

    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEffId = BeginStageEffect(0x64000000, 15, 15, 3000);

        LockPlayer(1);
#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
#endif

        height = 200.0f;

        sceVu0CopyVector(vp, targetPos);
        vp[2] = height;
        sceVu0UnitVector(d);
        d[2] = targetDirc;

        sceVu0UnitVector(offset);
        offset[0] = 1000.0f;

        OnMagicCamera(vp, d, offset, 3);
#ifndef VERSION_US
        {
            int tbl[4] = { 0xE3, 0xDB, 0xCB, 0x103 };
            m_skillID = tbl[abs(ccSys->count % 4)];
        }
        ccBossCinemaSkill(m_skillID);
#endif

        actProccess++;

        break;
    case 1:

        if (cnt == 60) {
#ifdef VERSION_US
            int tbl[4] = { 0xE3, 0xDB, 0xCB, 0x103 };

            m_skillID = tbl[abs(ccSys->count % 4)];
#endif
            ccItemSkillRequest(this, targetChar, m_skillID, 1);

            actCount = 0;
            actProccess++;
        }
        break;
    case 2: {
        int wt;

        switch (m_skillID) {
        case 0xE3:
            wt = 60;
            break;
        case 0xDB:
        case 0xCB:
            wt = 150;
            break;
        case 0x103:
            wt = 90;
            break;
        }
        if (cnt == wt) {
            EndStageEffect(m_stageEffId, 0x64000000, 15);
            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 3:
        if (cnt == 15) {
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif
            UnlockPlayer();
            changeCamera(2);

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            ChangeNextPattern();
        }
        break;
    }
}
#endif
