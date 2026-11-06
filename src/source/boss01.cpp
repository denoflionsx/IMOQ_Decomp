// D:\usr\RpgUS\prog\source\boss01.cpp
// The first boss: it swings a sword trailing a lattice ribbon, sends out
// shock waves, drains a party member's data and casts an ice spell that
// turns the screen over. It changes between its normal, super and epitaph
// pattern tables.

// Declares ccChar's boss SetBaseParam (see source/common.h).
#define CCCHAR_BOSS_PARAM

#include "include_asm.h"
#include "cchalt.h"
#include "libvu0.h"
#include "stdlib.h"
#include "source/area.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/gamectrl.h"
#include "source/lattice.h"
#include "source/menu.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libcc3d.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/thread.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

// Copies of another character's position and direction. Inline: the
// character is loaded before the destination, as an inline's arguments are
// bound right to left. The names are ours.
inline void CopyPosOf(float* d, ccChar* c)
{
    sceVu0CopyVector(d, c->pos);
}

inline void CopyDircOf(float* d, ccChar* c)
{
    sceVu0CopyVector(d, c->dirc);
}

// Only the members and functions this file uses.
class ccBossCam {
public:
    /* 0x00 */ char unk_00;  // not reconstructed yet

    void QuakeCam(float* vec);
};

class ccBossBlur {  // size 0x30
public:
    /* 0x00 */ ccLayer* m_defLayer;
    /* 0x04 */ ccLayer* m_setLayer;
    /* 0x08 */ ccBufferSampling* m_bs;
    /* 0x0C */ float m_scale;
    /* 0x10 */ float m_endScale;
    /* 0x14 */ float m_rot;
    /* 0x18 */ float m_endRot;
    /* 0x1C */ unsigned int m_abgr;
    /* 0x20 */ unsigned int m_endAbgr;
    /* 0x24 */ int m_enabled;
    /* 0x28 */ int m_exit;
    /* 0x2C */ void (*m_func)(float*, float*, unsigned int*);

    // Inline: the game stores both through one load of the pointer. The
    // name is ours.
    void Enable()
    {
        m_enabled = 1;
        m_exit = 0;
    }
};

// Object-first setter: the blur is loaded before the function. The name is
// ours.
inline void SetBlurFunc(ccBossBlur* b, void (*f)(float*, float*, unsigned int*))
{
    b->m_func = f;
}

class ccEffect;

class ccBossEffManager {
public:
    void OnCinemaMode(int mode);
    void OffCinemaMode();
};

class ccBufferReverce {  // size 0x1
public:
    ccBufferReverce();
    void MakePacket();
};

class EVENTAREAB0 : public EVENTAREA {
public:
    void SwitchLayer();
};

class ccAnimateObject {  // size 0x130
public:
    /* 0x00 */ float m_startFade;
    /* 0x04 */ float m_endFade;
    /* 0x08 */ float m_fadeSpd;
    /* 0x0C */ float m_fadeAccel;
    /* 0x10 */ int m_fadeFlag;
    /* 0x20 */ sceVu0FVECTOR m_startScale;
    /* 0x30 */ sceVu0FVECTOR m_endScale;
    /* 0x40 */ sceVu0FVECTOR m_scaleSpd;
    /* 0x50 */ sceVu0FVECTOR m_scaleAccel;
    /* 0x60 */ int m_scaleFlag;
    /* 0x70 */ sceVu0FVECTOR m_accel;
    /* 0x80 */ sceVu0FVECTOR m_startSpeed;
    /* 0x90 */ sceVu0FVECTOR m_endSpeed;
    /* 0xA0 */ int m_posFlag;
    /* 0xA4 */ int m_accelFlag;
    /* 0xB0 */ sceVu0FVECTOR m_pos;
    /* 0xC0 */ sceVu0FVECTOR m_dirc;
    /* 0xD0 */ sceVu0FVECTOR m_offset;
    /* 0xE0 */ sceVu0FVECTOR m_speed;
    /* 0xF0 */ sceVu0FVECTOR m_sp;
    /* 0x100 */ sceVu0FVECTOR m_ep;
    /* 0x110 */ sceVu0FVECTOR m_scale;
    /* 0x120 */ float m_transparency;

    void SetFade(float s, float e, float t);
    void AnimateFade();
};
typedef char check_size_ccAnimateObject[sizeof(ccAnimateObject) == 0x130 ? 1 : -1];

class RANDDRIVEINFO {  // size 0x40
public:
    /* 0x00 */ sceVu0FVECTOR tpos;
    /* 0x10 */ sceVu0FVECTOR tposP;
    /* 0x20 */ int proccessCnt;
    /* 0x24 */ float nextDirc;
    /* 0x28 */ int maxActCnt;
    /* 0x2C */ int afterImgCnt;
    /* 0x30 */ float speed;
};
typedef char check_size_RANDDRIVEINFO[sizeof(RANDDRIVEINFO) == 0x40 ? 1 : -1];

extern int boss01NormalActTbl[23];
extern int boss01SuperActTbl[40];
extern int boss01EpitaphActTbl[25];

class ccBoss01 : public ccBoss {  // size 0x296b0
public:
    /* 0x29350 */ ccClump* m_clumpx;
    /* 0x29354 */ ccClump* m_clumpw;
    /* 0x29358 */ ccAnm* m_anmw;
    /* 0x2935C */ ccLattice* m_lattice;
    /* 0x29360 */ ccDummyPosChunk* m_dmyW0;
    /* 0x29364 */ ccDummyPosChunk* m_dmyW1;
    /* 0x29368 */ ccObj* m_objDmyParent;
    /* 0x2936C */ ccEffect* m_effAfterDD;
    /* 0x29370 */ ccIBossEff* m_effForce;
    /* 0x29374 */ ccIBossEff* m_effIceBreak;
    /* 0x29378 */ ccIBossEff* m_effDead;
    /* 0x29380 */ ccAnimateObject m_animate;
    /* 0x294B0 */ ccAnimateObject m_animateDead;
    /* 0x295E0 */ ccLayer* m_revLayer;
    /* 0x295E4 */ ccBufferReverce* m_br;
    /* 0x295F0 */ ENTRYAFTERIMAGE_T m_eai;
    /* 0x29640 */ int m_stageEffId;
    /* 0x29644 */ int m_patMode;
    /* 0x29650 */ sceVu0FVECTOR m_actDirc;
    /* 0x29660 */ sceVu0FVECTOR m_actPos;
    /* 0x29670 */ RANDDRIVEINFO m_rdInfo;

    ccBoss01();
    ~ccBoss01();
    void Main();
    void Affect();
    void Action();
    void Think();
    void PreDrawAnm();
    void DrawCross();
    int ExecPatternIndex(int* _patTbl, int _index);
    int IsValidArea(float* p);
    void OnThinkNeutral();
    void OnThinkDamage();
    void OnThinkEpitaphNeutral();
    void OnThinkEpitaphWave();
    void OnThinkChase();
    void OnThinkEscape();
    void OnThinkRandDrive();
    void OnThinkReturn();
    void OnThinkWander();
    void OnThinkDash();
    void OnCrossAtk();
    void OnWaveAtk();
    void OnDataDrainAtk();
    void OnMagicAtk();

    void SetPatMode(int m);
};
typedef char check_size_ccBoss01[sizeof(ccBoss01) == 0x296b0 ? 1 : -1];

extern ccMenuCtrl* ccMenu;

// Opens the menu screen the data drain plays for party member n. Inline: the
// game stores through one load of the menu. The name is ours.
inline void OpenDrainMenu(ccMenuCtrl* m, int n)
{
    m->streamNum = 20;
    m->streamFlag = 1 << n;
    m->openReqNum = 0x104A;
    m->mode = 0;
    m->firstTime = 1;
}
extern ccScFade* scFadeDef;
extern WORLD_MAN* worldman;
extern ccBossEffManager* _g_bossEffManager;

void ccBoss03BlurParamCB(float*, float*, unsigned int*);
void ccBossEffWaveShockCreate(float* pos, float* dirc, float scale);
void ccBossEffMagicSquareCreate(float* pos, int type);
int ccBossEffForceGeneratorCreate(float* pos, float* rot, float a, float b, float c, int n0, int n1, int n2);
int ccBossEffAutoSamonRingCreate(float* pos, float* rot, float* prm, int n);
int ccBossEffIceBreakCreate(float* pos, float scale);
ccIBossEff* ccGetBossEffAdrs(int id);
void ccEntryCmnd(ccChar* cmnd);
void ccDeleteCmnd(ccChar* cmnd);

int boss01NormalActTbl[23] = {
    2, 30, 4, 14, 4, 14, 2, 60, 3, 2, 30, 4, 1, 2, 60, 6, 1000, 2, 30, 16, 6, 500, -1,
};

int boss01SuperActTbl[40] = {
    2, 30, 15, 2, 60, 4, 14, 4, 14, 2, 60, 6, 500, 6, 1000, 2, 30, 16, 2, 120,
    4, 1, 2, 30, 6, 1000, 2, 30, 16, 2, 30, 3, 2, 120, 4, 14, 3, 2, 100, -1,
};

int boss01EpitaphActTbl[25] = {
    3, 2, 30, 11, 150, 2, 30, 7, 4, 1, 2, 30, 6, 1500, 3, 2, 30, 10, 3, 7, 4, 1, 2, 30, -1,
};

// Changes to the normal, super or epitaph pattern table. Inline: its table
// literal is shared by the callers and sits between the tables and the
// animation names, where this is defined. The name is ours.
inline void ccBoss01::SetPatMode(int m)
{
    int* tbl[3] = { boss01NormalActTbl, boss01SuperActTbl, boss01EpitaphActTbl };

    SetPatternTbl(tbl[m]);
    ExecPatternIndex(patTbl, 0);
    m_patMode = m;
}

static char* Boss01AnmTbl[22] = {
    "ANM_ex11nut0", "ANM_ex11dmg0", "ANM_ex11dmg1", "ANM_ex11atc0", "ANM_ex11atc1",
    0, 0, 0, 0, 0, 0, 0,
    "ANM_ex1xnut0", "ANM_ex1xatc0", "ANM_ex1xdea0",
    0, 0, 0, 0, 0, 0, 0,
};

static void ccThBoss01Delete(void* bs)
{
    delete (ccBoss01*)bs;
}

void ccThBoss01(ccTscb* tscb)
{
    ccBoss01* bs;

    tscb->name = "BOSS01";
    bs = new ccBoss01;
    tscb->func = ccThBoss01Delete;
    tscb->tmng = bs;
    tscb->param[1] = (int)bs;
    do {
        tscb->Breath(1);
        bs->Main();
    } while (!bs->CheckExit());
    tscb->param[0] = 1;
    for (;;) {
        tscb->Breath(1);
    }
}

ccBoss01::ccBoss01()
{
    ZERO_VECTOR(m_animate.m_pos);
    ZERO_VECTOR(m_animate.m_dirc);
    ZERO_VECTOR(m_animate.m_speed);
    ZERO_VECTOR(m_animate.m_sp);
    ZERO_VECTOR(m_animate.m_ep);
    ZERO_VECTOR(m_animate.m_offset);
    ZERO_VECTOR(m_animate.m_startScale);
    ZERO_VECTOR(m_animate.m_endScale);
    ZERO_VECTOR(m_animate.m_scaleAccel);
    ZERO_VECTOR(m_animate.m_accel);
    ZERO_VECTOR(m_animate.m_startSpeed);
    ZERO_VECTOR(m_animate.m_endSpeed);
    m_animate.m_scale[0] = m_animate.m_scale[1] = m_animate.m_scale[2] = m_animate.m_scale[3] = 1.0f;
    m_animate.m_transparency = 1.0f;
    m_animate.m_fadeFlag = 0;
    m_animate.m_scaleFlag = 0;
    m_animate.m_startFade = 0.0f;
    m_animate.m_accelFlag = 0;
    m_animate.m_posFlag = 0;
    m_animate.m_endFade = 0.0f;
    m_animate.m_fadeAccel = 0.0f;
    ZERO_VECTOR(m_animateDead.m_pos);
    ZERO_VECTOR(m_animateDead.m_dirc);
    ZERO_VECTOR(m_animateDead.m_speed);
    ZERO_VECTOR(m_animateDead.m_sp);
    ZERO_VECTOR(m_animateDead.m_ep);
    ZERO_VECTOR(m_animateDead.m_offset);
    ZERO_VECTOR(m_animateDead.m_startScale);
    ZERO_VECTOR(m_animateDead.m_endScale);
    ZERO_VECTOR(m_animateDead.m_scaleAccel);
    ZERO_VECTOR(m_animateDead.m_accel);
    ZERO_VECTOR(m_animateDead.m_startSpeed);
    ZERO_VECTOR(m_animateDead.m_endSpeed);
    m_animateDead.m_scale[0] = m_animateDead.m_scale[1] = m_animateDead.m_scale[2] = m_animateDead.m_scale[3] = 1.0f;
    m_animateDead.m_transparency = 1.0f;
    m_animateDead.m_fadeFlag = 0;
    m_animateDead.m_scaleFlag = 0;
    m_animateDead.m_startFade = 0.0f;
    m_animateDead.m_accelFlag = 0;
    m_animateDead.m_posFlag = 0;
    m_animateDead.m_endFade = 0.0f;
    m_animateDead.m_fadeAccel = 0.0f;
    m_eai.color = -1;
    m_eai.colorAlpha = 0.0f;
    m_eai.colorSpd = 0.0f;
    m_eai.maxFrame = 0.0f;
    m_eai.transparency = 0.0f;
    m_eai.transSpd = 0.0f;
    ZERO_VECTOR(m_eai.ss);
    ZERO_VECTOR(m_eai.es);
    m_eai.scaleTime = 0.0f;

    SetBaseParam(ccGetBossParam(0), &param);
    actAnmTbl = Boss01AnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    CopyPosOf(pos, (ccChar*)plw.pw);
    CopyDircOf(dirc, (ccChar*)plw.pw);
    pos[1] -= 500.0f;
    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);
    ccsc = ccStream::GetCCSAdrs("x11");
    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall", 0));
    m_clumpx = 0;
    m_clumpw = 0;
    anm = new ccAnm;
    anm->ApplyClump(clump, ccsc);
    ChangeAction(0, 0, 4);
    m_anmw = new ccAnm;
    m_lattice = new ccLattice(2, 7);
    ccEntryCmnd(this);
    m_stopTime = 0;
    m_stopCounter = 0;
    SetPatMode(0);
    InitAfterImage(anm, 50);
    InitBossEffect(64);
    InitBossCamera(200.0f, 1000.0f);
    InitCenterPos();
    InitStageEffect();
    {
        ENTRYAFTERIMAGE_T* e = &m_eai;

        e->maxFrame = 20.0f;
        e->color = -1;
        e->colorAlpha = 100.0f;
        e->colorSpd = 0.0f;
        e->transparency = 1.0f;
        e->transSpd = -0.05f;
    }
    bossBlur->Enable();
    SetBlurFunc(bossBlur, ccBoss03BlurParamCB);
}

ccBoss01::~ccBoss01()
{
    delete m_lattice;
    delete anm;
    delete clump;
    delete m_anmw;
}

void ccBoss01::Main()
{
    ccBoss::Main();
    condition.hold = 0;
    DrawCross();
    if ((lockPlayer || m_bEraseTarget) && !CheckEpitaph()) {
        short* pp = &((ccBossParam*)personality)->PPcount;

        if (*pp > 0) {
            (*pp)++;
        }
    }
}


void ccBoss01::Affect()
{
    if (affectType != 21) {
        if (actForbid == 2) {
            return;
        }
        if (lockPlayer) {
            return;
        }
    }
    ccBoss::Affect();
    switch (affectType) {
    case 1:
    case 3:
        if (m_patMode == 0) {
            short pp = GetPP();

            if (pp >= GetMaxPP() >> 1) {
                SetPatMode(1);
            }
        }
        break;
    case 21:
        HP = maxHP = 4500;
        break;
    }
}

void ccBoss01::Action()
{
    switch (actNum) {
    case 11:
        cheatHP = 0;
        SetPatMode(2);
        ChangeAction(12, 3, 4);
        moveSpd = 0.0f;
        break;
    case 14:
        switch (actProccess) {
        case 0:
            moveSpd = 0.0f;
            ZERO_VECTOR(moveVector);
            ccDeleteCmnd(this);
            m_effDead = BeginDeadEffect(2000.0f, 2000.0f);
            m_animateDead.SetFade(1.0f, 0.0f, 30.0f);
            actProccess++;
            break;
        case 1:
            if (m_effDead && !m_effDead->m_bEnabled) {
                m_effDead = 0;
            }
            if (anmStatus && !m_effDead) {
                actProccess++;
            }
            break;
        case 2:
            if (actCount++ >= 30) {
                OnExit();
            }
            break;
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 20:
    case 21:
        break;
    case 9:
    case 10:
    case 19:
    default:
        ccHalt();
        ChangeAction(0, 0, 4);
        break;
    }
}

void ccBoss01::Think()
{
    switch (actNum) {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
        OnThinkDamage();
        break;
    case 2:
        OnThinkDamage();
        break;
    case 3:
        OnCrossAtk();
        break;
    case 4:
        OnWaveAtk();
        break;
    case 5:
        OnDataDrainAtk();
        break;
    case 6:
        OnMagicAtk();
        break;
    case 12:
        OnThinkEpitaphNeutral();
        break;
    case 13:
        OnThinkEpitaphWave();
        break;
    case 18:
        OnThinkChase();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 21:
        OnThinkRandDrive();
        break;
    case 17:
        OnThinkReturn();
        break;
    case 7:
        OnThinkDash();
        break;
    case 8:
        OnThinkWander();
        break;
    case 11:
    case 14:
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}

void ccBoss01::PreDrawAnm()
{
    if (actNum == 4 || actNum == 13) {
        m_anmw->frameSpd = 0x200;
    }
    ccBoss::PreDrawAnm();
}


void ccBoss01::DrawCross()
{
    float p0[4];
    float p1[4];

    if (actNum == 3) {
        if (actProccess == 0) {
            actProccess++;
            m_dmyW0 = (ccDummyPosChunk*)ccsc->GetChunkAdrsF("DMY_xdummy_w01", 0);
            m_dmyW1 = (ccDummyPosChunk*)ccsc->GetChunkAdrsF("DMY_xdummy_w02", 0);
            m_objDmyParent = (ccObj*)clump->GetObjAdrsF("OBJ_ex11swd", 0, 0);
        }
        sceVu0ApplyMatrix(p0, m_objDmyParent->lwMatrix, m_dmyW0->pos);
        sceVu0ApplyMatrix(p1, m_objDmyParent->lwMatrix, m_dmyW1->pos);
        m_lattice->NextVertex();
        m_lattice->SetPos(p0, 0);
        m_lattice->SetPos(p1, 1);
    }
    m_lattice->Disp();
}

int ccBoss01::ExecPatternIndex(int* _patTbl, int _index)
{
    int index;
    int pattern;
    int st;
    int id;
    ccChar* tp;

    index = _index;
    pattern = _patTbl[index++];
    if (pattern == -1) {
        index = 1;
        _index = index;
        pattern = _patTbl[0];
    }
    patNum = pattern;
    switch (pattern) {
    case 2:
        st = _patTbl[index++];
        m_stopTime = st;
        m_stopCounter = 0;
        if (st == -1 && checkPartyAnnihilation() == 0) {
            m_stopTime = 30;
            m_stopCounter = 0;
        }
        if (!CheckEpitaph()) {
            ChangeAction(0, 1, 4);
        } else {
            ChangeAction(12, 3, 4);
        }
        break;
    case 1:
        if (!CheckEpitaph()) {
            ChangeAction(4, 3, 4);
        } else {
            ChangeAction(13, 3, 4);
        }
        break;
    case 14:
        ChangeAction(3, 3, 4);
        break;
    case 15:
        ChangeAction(5, 3, 4);
        break;
    case 16:
        ChangeAction(6, 3, 4);
        break;
    case 9:
    case 11:
    case 10:
        if (pattern == 9 || pattern == 10) {
            // The game loads the entry after the float: the address is taken first.
            targetChar = SelectTarget(*(&_patTbl[index++]), 999999.0f);
        }
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead != 0) {
            targetChar = SelectTarget(3, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead != 0) {
                ExecPattern(2, 30, 0, 0);
                return _index;
            }
        }
        CalcTargetInfo();
        if (pattern == 10) {
            int s[3] = { 0x9D, 0x9E, 0xA0 };

            id = s[abs(ccRand() % 3)];
            tp = targetChar;
        } else {
            id = _patTbl[index++];
            tp = pattern == 9 ? targetChar : this;
        }
        ccItemSkillRequest(this, tp, id, 0);
        ExecPattern(2, -2, 0, 0);
        break;
    default:
        index = ccBoss::ExecPatternIndex(_patTbl, _index);
        break;
    }
    return index;
}

int ccBoss01::IsValidArea(float* p)
{
    if (ccGetDist(p, centerPosP) < 1500.0f) {
        return 1;
    }
    return 0;
}

void ccBoss01::OnThinkNeutral()
{
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    ccSetDirc(&dirc[2], targetDirc, 0x100);
    if (m_stopTime > 0) {
        if (m_stopCounter++ <= m_stopTime) {
            return;
        }
        m_stopTime = 0;
    } else if (m_stopTime == -1) {
        return;
    } else if (m_stopTime == -2) {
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
}

void ccBoss01::OnThinkDamage()
{
    OnThinkNeutral();
    if (anm->frameNow == 0) {
        ccSeOn3D(0xC3, pos);
        ChangeAction(0, 1, 0);
    }
}

void ccBoss01::OnThinkEpitaphNeutral()
{
    int count = actCount++;

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    ccSetDirc(&dirc[2], moveDirc, 0x100);
    if (m_stopTime > 0) {
        if (m_stopCounter++ <= m_stopTime) {
            return;
        }
        m_stopTime = 0;
    } else if (m_stopTime == -1) {
        return;
    } else if (m_stopTime == -2) {
        if (skillID) {
            return;
        }
        m_stopTime = 0;
    }
    targetChar = SelectTarget(0, 999999.0f);
    if (ccCheckTarget(targetChar)) {
        CalcTargetInfo();
        if (patNum != 8 || count >= 300 || targetDist <= 900.0f) {
            ChangeNextPattern();
        }
    }
}


void ccBoss01::OnThinkEpitaphWave()
{
    unsigned int frameNow; struct zzS { int a; }; {}
    int aws;
    float v[4];

    switch (actProccess) {
    case 0:
        m_anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
        actProccess++;
        ccSeOn3D(0xDF, pos);
        break;
    case 1:
        frameNow = anm->frameNow;
        if (frameNow == 20) {
            ccSeOn3D(0xE0, pos);
        } else if (frameNow >= 29) {
            if (frameNow == 29) {
                scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            }
            aws = m_anmw->AnimateForward();
            m_anmw->frameSpd = 0x200;
            m_anmw->SetMatrix_PosRotZYX(pos, dirc);
            m_anmw->Draw();
            if (bossCam) {
                v[2] = v[0] = v[1] = 35.0f;
                v[3] = 1.0f;
                bossCam->QuakeCam(v);
            }
            if (anmStatus && aws) {
                ChangeAction(12, 3, 4);
            }
        }
        if (actCount++ == 30) {
            ccBossSkillDamage(this, pos, 1);
        }
        break;
    }
}

// Starts the fade to half transparency. Inline: the transparency is loaded
// before the constants, as inline arguments are bound right to left. The
// name is ours.
inline void FadeOutOf(ccAnimateObject* a, float s)
{
    a->SetFade(s, 0.5f, 15.0f);
}

void ccBoss01::OnThinkChase()
{
    int count = actCount++; {} {}

    switch (actProccess) {
    case 0:
        SpdUp(150.0f, 150.0f);
        EraseCmndTarget();
        if (ccMenu) {
            ccMenu->cursolOff = 1;
        }
        FadeOutOf(&m_animate, transparency);
        ccSeOn3D(0xE5, pos);
        targetChar = SelectTarget(0, 999999.0f);
        CalcTargetInfo();
        actProccess++;
        break;
    case 1:
        if ((count & 3) == 3) {
            EntryAfterImage(&m_eai);
            if (count == 3) {
                ccSeOn3D(0x39, pos);
            }
        }
        if (ccCheckTarget(targetChar)) {
            moveDirc = targetDirc;
            if (targetDist < 400.0f) {
                ChangeNextPattern();
                goto end;
            }
        } else {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar)) {
                ExecPattern(2, -1, 0, 0);
                goto end;
            }
            CalcTargetInfo();
        }
        if (count >= 90) {
            actProccess++;
        }
        dirc[2] = moveDirc;
        m_animate.AnimateFade();
        setTransparency = m_animate.m_transparency;
        break;
    case 2:
    end:
        setTransparency = 1.0f;
        EntryCmndTarget();
        if (ccMenu) {
            ccMenu->cursolOff = 0;
        }
        break;
    }
}

void ccBoss01::OnThinkEscape()
{
    int count = actCount++;

    if (count > 90) {
        EntryCmndTarget();
        if (ccMenu) {
            ccMenu->cursolOff = 0;
        }
        ChangeNextPattern();
        return;
    }
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }
    if (count == 0) {
        moveDirc = centerDirc;
        m_actDirc[2] = centerDirc;
    }
    if (actProccess) {
        moveDirc = 0.5235988f + m_actDirc[2];
    } else {
        moveDirc = m_actDirc[2] - 0.5235988f;
    }
    if ((count & 0x1F) == 0) {
        actProccess ^= 1;
    }
    if (!(moveDirc <= 3.1415927f)) {
        moveDirc = moveDirc - 6.2831855f;
    } else if (moveDirc < 3.1415927f) {
        moveDirc += 6.2831855f;
    }
    moveSpd = 35.0f;
    if (!IsValidArea(posP)) {
        ChangeNextPattern();
        EntryCmndTarget();
        if (ccMenu) {
            ccMenu->cursolOff = 0;
        }
    }
}

// Nonmatching (6 words): the two SpdDown(0.0f, 5.0f) calls in case 2 load
// their constants in each other's order (the stale-byte float order; no knob
// found).
#ifdef NON_MATCHING
void ccBoss01::OnThinkRandDrive()
{
    float d;
    float m[4][4];
    float v[4];

    if (!(centerDist <= 1000.0f)) {
        ZERO_VECTOR(moveVector);
        ExecPattern(5, 0, 0, 0);
        return;
    }
    switch (actProccess) {
    case 0:
        moveSpd = 0.0f;
        actProccess++;
        ZERO_VECTOR(m_rdInfo.tpos);
        ZERO_VECTOR(m_rdInfo.tposP);
        m_rdInfo.proccessCnt = 0;
        m_rdInfo.nextDirc = 0.0f;
        m_rdInfo.maxActCnt = 0;
        m_rdInfo.afterImgCnt = 0;
        m_rdInfo.speed = 0.0f;
        d = ccGetDirc(centerPosP, posP);
        m_rdInfo.nextDirc = d;
        m_rdInfo.speed = 10.0f;
        ZERO_VECTOR(v);
        v[0] = 250.0f;
        sceVu0UnitMatrix(m);
        sceVu0RotMatrixZ(m, m, -1.5707964f);
        sceVu0RotMatrixZ(m, m, d);
        sceVu0ApplyMatrix(v, m, v);
        sceVu0AddVector(m_rdInfo.tposP, posP, v);
        ccTransPosP2W(m_rdInfo.tpos, m_rdInfo.tpos);
        break;
    case 1:
        switch (m_rdInfo.proccessCnt) {
        case 0:
            if (actCount++ == 25) {
                float nd;

                actCount = 0;
                nd = m_rdInfo.nextDirc;
                nd += 2.6179941f;
                if (!(nd <= 3.1415927f)) {
                    nd -= 6.2831855f;
                }
                if (nd < -3.1415927f) {
                    nd += 6.2831855f;
                }
                m_rdInfo.nextDirc = nd;
                m_rdInfo.proccessCnt++;
                m_rdInfo.speed = 50.0f;
            }
            break;
        case 1:
        case 2:
        case 3:
            if (actCount++ == 30) {
                float nd;

                nd = m_rdInfo.nextDirc;
                nd += 2.0943952f;
                if (!(nd <= 3.1415927f)) {
                    nd -= 6.2831855f;
                }
                actCount = 0;
                m_rdInfo.nextDirc = nd;
                m_rdInfo.proccessCnt++;
            }
            break;
        case 4:
            ZERO_VECTOR(moveVector);
            actProccess++;
            return;
        }
        ZERO_VECTOR(v);
        v[0] = m_rdInfo.speed;
        sceVu0UnitMatrix(m);
        sceVu0RotMatrixZ(m, m, -1.5707964f);
        sceVu0RotMatrixZ(m, m, m_rdInfo.nextDirc);
        sceVu0ApplyMatrix(moveVector, m, v);
        if ((m_rdInfo.afterImgCnt++ & 3) == 0) {
            EntryAfterImage(&m_eai);
            if (m_rdInfo.afterImgCnt == 3) {
                ccSeOn3D(0xE5, pos);
            }
        }
        break;
    case 2: {
        unsigned int r = ccRand() & 0xFF;

        if (r > 0x7F) {
            if (r < 0xF0) {
                SpdDown(0.0f, 5.0f);
                ChangeAction(4, 3, 4);
                actCount = 0;
            } else {
                SpdDown(0.0f, 5.0f);
                ChangeAction(5, 3, 4);
                actCount = 0;
            }
        }
        UnlockPlayer();
        if (bossCam) {
            bossCam->unk_00 = 0;
        }
        break;
    }
    }
    ccSetDirc(&dirc[2], moveDirc, 0x100);
}
#else
INCLUDE_ASM("asm/nonmatchings/source/boss01/OnThinkRandDrive__8ccBoss01Fv.s")
#endif

void ccBoss01::OnThinkReturn()
{
    switch (actProccess) {
    case 0:
        EraseCmndTarget();
        if (ccMenu) {
            ccMenu->cursolOff = 1;
        }
        SpdUp(100.0f, 100.0f);
        moveDirc = centerDirc;
        actProccess++;
        break;
    case 1:
        if (centerDist < 400.0f) {
            moveSpd = 0.0f;
            ZERO_VECTOR(moveVector);
            EntryCmndTarget();
            if (ccMenu) {
                ccMenu->cursolOff = 0;
            }
            ChangeNextPattern();
        }
        break;
    }
}

void ccBoss01::OnThinkWander()
{
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }
    moveSpd = 45.0f;
    if (actCount++ > 60 || !IsValidArea(posP)) {
        ChangeNextPattern();
        return;
    }
    switch (actProccess) {
    case 0:
        float pi = 3.1415927f;

        moveDirc = pi + targetDirc;
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead != 0) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead != 0) {
                moveDirc = centerDirc;
            } else {
                CalcTargetInfo();
                moveDirc = centerDirc + 3.1415927f;
            }
        }
        if (moveDirc < 3.1415927f) {
            moveDirc += 6.2831855f;
        } else if (!(moveDirc <= 3.1415927f)) {
            moveDirc = moveDirc - 6.2831855f;
        }
        actProccess++;
        break;
    }
}

void ccBoss01::OnThinkDash()
{
    float v[4];
    float t;

    SpdUp(50.0f, 50.0f);
    switch (actProccess) {
    case 0:
        t = transparency;
        m_animate.SetFade(t, 0.5f, 15.0f);
        EraseCmndTarget();
        if (ccMenu) {
            ccMenu->cursolOff = 1;
        }
        actProccess++;
        ccSeOn3D(0xE5, pos);
    case 1:
        if ((actCount & 3) == 3) {
            EntryAfterImage(&m_eai);
            if (actCount == 3) {
                ccSeOn3D(0x39, pos);
            }
        }
        if (actCount > 120) {
            actProccess++;
            break;
        }
        sceVu0CopyVector(v, dashPos);
        ccTransPosW2P(v, v);
        moveDirc = ccGetDirc(posP, v);
        if (ccGetDist(posP, v) < 200.0f) {
            actProccess++;
        }
        dirc[2] = moveDirc;
        m_animate.AnimateFade();
        setTransparency = m_animate.m_transparency;
        actCount++;
        break;
    case 2:
        EntryCmndTarget();
        if (ccMenu) {
            ccMenu->cursolOff = 0;
        }
        ChangeNextPattern();
        setTransparency = 1.0f;
        break;
    }
}

void ccBoss01::OnCrossAtk()
{
    if (anm->frameNow == 15) {
        ccSeOn3D(0xA9, pos);
    } else if (anm->frameNow == 35) {
        ccSeOn3D(0xA9, pos);
    }
    if (ccCheckTarget(targetChar) && targetChar->condition.dead == 0) {
        targetChar->EntryAffect(this, 5, 0x7FFF, 0, 0);
        if (anm->frameNow == 40) {
            ccBossSkillDamage(this, targetChar, 0);
            targetChar->EntryAffect(this, 6, 0, 0, 0);
            ccSeOn3D(0xAB, pos);
        }
    }
    if (anmStatus) {
        ChangeNextPattern();
    } else {
        SpdDown(0.0f, 5.0f);
        ccSetDirc(&dirc[2], targetDirc, 0x100);
    }
}


void ccBoss01::OnWaveAtk()
{
    int aws; struct zzS { int a; }; enum { zzE };
    float v[4];

    switch (actProccess) {
    case 0:
        if (72 < actCount++) {
            m_anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);
            actCount = 0;
            actProccess++;
            scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            ccBossEffWaveShockCreate(pos, dirc, 1.0f);
        }
        if (anm->frameNow == 10) {
            ccSeOn3D(0xDF, pos);
        } else if (anm->frameNow == 65) {
            ccSeOn3D(0xE0, pos);
        }
        break;
    case 1:
        if (actCount++ == 25) {
            ccBossSkillDamage(this, pos, 1);
        }
        if (bossCam) {
            v[2] = v[0] = v[1] = 35.0f;
            v[3] = 1.0f;
            bossCam->QuakeCam(v);
        }
        aws = m_anmw->AnimateForward();
        m_anmw->SetMatrix_PosRotZYX(pos, dirc);
        DrawParts(m_anmw, 0);
        if (anmStatus && aws) {
            ChangeNextPattern();
        }
        break;
    }
    SpdDown(0.0f, 5.0f);
}

void ccBoss01::OnDataDrainAtk()
{
    int count = actCount++;

    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar)) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!targetChar) {
                ChangeNextPattern();
                return;
            }
        }
        CalcTargetInfo();
        LockPlayer(0);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(-1);
        }
        actCount = 0;
        actProccess++;
    case 1:
        if (count == 45) {
            OpenDrainMenu(ccMenu, ccPartyManager.CheckMemberID(targetChar->base->id));
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if (ccMenu->CheckMenuType() == -1 && actCount++ >= 2) {
            if (ccCheckTarget(targetChar)) {
                targetChar->EntryAffect(this, 13, 0, 0, 0);
            }
            UnlockPlayer();
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
            ChangeNextPattern();
        }
        break;
    }
    SpdDown(0.0f, 5.0f);
}


// Nonmatching (case 3): SetFrame's constants are loaded in a different order
// (the stale-byte float order; no knob found since SetPatMode became an
// inline).
#ifdef NON_MATCHING
void ccBoss01::OnMagicAtk()
{
    switch (actProccess) {
    case 0:
        if (!ccCheckTarget(targetChar)) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar)) {
                ChangeNextPattern();
                break;
            }
            CalcTargetInfo();
        }
        LockPlayer(1);
        if (CheckStageEffect(m_stageEffId)) {
            EndStageEffect(m_stageEffId, 0, -1);
        }
        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEffId = BeginStageEffect(0x64000000, 15, 15, 0x7FFF);
        EraseCmndTarget();
        if (ccMenu) {
            ccMenu->cursolOff = 1;
        }
        anm->SetAnm(ccsc, "ANM_ex11mag0", 0);
        ccBossEffMagicSquareCreate(pos, 0);
        ccSeOn3D(0xE1, pos);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(2);
        }
        actProccess++;
        break;
    case 1:
        if (actCount++ == 30) {
            float rot[4];
            float tp[4];
            float scale;
            float range;
            int num;
            int life;
            int i;
            ccChar* ch;

            sceVu0CopyVector(tp, targetPos);
            tp[2] = 1000.0f;
            ZERO_VECTOR(rot);
            rot[0] = 1.5707964f;
            rot[3] = 1.0f;
            scale = 10.0f;
            range = 200.0f;
            num = 8;
            life = 100;
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.memberChar[i];
                if (ccCheckTarget(ch) && ch->condition.dead == 0) {
                    sceVu0CopyVector(tp, ch->pos);
                    tp[2] = 1000.0f;
                    m_effForce = ccGetBossEffAdrs(ccBossEffForceGeneratorCreate(tp, rot, scale, range, range, num, life, 8));
                    ccSeOn3D(0xE2, pos);
                }
            }
            actProccess++;
        }
        break;
    case 2:
        if (actCount++ == 130) {
            ccSeOn3D(0xE3, pos);
        }
        if (!m_effForce->m_bEnabled) {
            float r[4];
            float s[4];
            float p[4];

            sceVu0CopyVector(p, targetPos);
            ZERO_VECTOR(r);
            r[2] = targetDirc;
            s[0] = 0.0f;
            s[1] = 0.33333334f;
            s[2] = 10.0f;
            m_effForce = ccGetBossEffAdrs(ccBossEffAutoSamonRingCreate(p, r, s, 35));
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        if (!m_effForce->m_bEnabled) {
            int none = 1;
            int i;
            ccChar* ch;
            ccLayer* l;

            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.memberChar[i];
                if (ccCheckTarget(ch) && ch->condition.dead == 0) {
                    float v[4];

                    sceVu0CopyVector(v, ch->pos);
                    m_effIceBreak = ccGetBossEffAdrs(ccBossEffIceBreakCreate(v, 2.0f));
                    none = 0;
                }
            }
            if (none) {
                m_effIceBreak = ccGetBossEffAdrs(ccBossEffIceBreakCreate(targetPos, 2.0f));
            }
            l = new ccLayer(1, sysLayer.view);
            l->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
            m_revLayer = l;
            m_br = new ccBufferReverce;
            OffDraw();
            EndStageEffect(m_stageEffId, 0x64000000, 15);
            ccSeOn(0xE4);
            actProccess++;
        }
        break;
    case 4:
        if (actCount++ == 15) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        }
        if (!m_effIceBreak->m_bEnabled) {
            OnDraw();
            EntryCmndTarget();
            if (ccMenu) {
                ccMenu->cursolOff = 0;
            }
            UnlockPlayer();
            EndStageEffect(m_stageEffId, 0x64000000, 15);
            m_effIceBreak = 0;
            ccBossSkillDamage(this, targetPos, 2);
            delete m_br;
            delete m_revLayer;
            ccSeOn3DNote(0x42, pos, 0x34);
            ccSeOn3D(0x41, pos);
            ccSeOn3D(0x38, pos);
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
            ChangeNextPattern();
        } else {
            ccLayer::active = m_revLayer;
            m_br->MakePacket();
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/boss01/OnMagicAtk__8ccBoss01Fv.s")
#endif
