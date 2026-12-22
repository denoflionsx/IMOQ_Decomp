#line 2 "D:\\usr\\RpgUS\\prog\\source\\boss08_c.cpp"
#include "libvu0.h"
#include "stdlib.h"
#include "string.h"
#include "source/gamectrl.h"
#include "source/skill.h"
#include "math.h"
#include "source/boss.h"
#include "source/calc.h"
#include "system/libccs.h"
#include "source/camera.h"
#include "source/bosscam.h"
#include "source/menu.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "system/fade.h"
#include "source/world_man.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "source/areab0.h"
#endif
#include "system/thread.h"
#include "system/thread_cleanup.h"
#include "system/font.h"
#include "system/syshelper.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "source/common.h"
#include "source/bosseff.h"
#include "source/effect2.h"
#include "source/boss08.h"

enum {
    BOSS08C_ACT_REFRECTLASER = 3,
#ifndef VERSION_JP
    BOSS08C_ACT_DATADRAIIN = 4,
    BOSS08C_ACT_ENTRY_EYE = 20,
    BOSS08C_ACT_SLAVEATTACK = 21,
#endif
};

#ifndef VERSION_JP
class ccBoss08KillerEye : public ccBoss {
public:
    /* 0x29350 */ int m_pauseFlag;
    /* 0x29354 */ ccIBossEff* m_bossEff;
    /* 0x29360 */ ENTRYAFTERIMAGE_T m_eai;
#ifdef VERSION_US
    /* 0x293B0 */ unsigned short m_rotSpeed[4];
#else
    /* 0x293B0 */ sceVu0FVECTOR m_rotSpeed;
    // The body press's return flight
    /* 0x293C0 */ float m_actSpeed;
    /* 0x293C4 */ float m_actAccel;
    /* 0x293D0 */ sceVu0FVECTOR m_oldPos;
#endif

    ccBoss08KillerEye();
    void Affect();
#ifndef VERSION_US
    void PreDrawAnm();
#endif
    void Think();
    int ExecPatternIndex(int* _patTbl, int _index);
    void ChangeNextPattern();
    void Main();
    ~ccBoss08KillerEye();
    void Generate();
    void Attack();
    void OnThinkNeutral();
#ifndef VERSION_US
    void OnThinkWander();
#endif
    void OnThinkGenerate();

    float GetTransparency() const
    {
        return transparency;
    }

    void OnThinkBodyPress();
    void OnThinkDead();
}; /* size 0x293e0, US 0x293c0 */
#ifdef __MWERKS__
#ifdef VERSION_US
typedef char check_size_ccBoss08KillerEye[sizeof(ccBoss08KillerEye) == 0x293c0 ? 1 : -1];
#else
typedef char check_size_ccBoss08KillerEye[sizeof(ccBoss08KillerEye) == 0x293e0 ? 1 : -1];
#endif
#endif
#endif

class ccBoss08Eye : public ccBoss {
public:
    /* 0x29350, JP 0x28330 */ sceVu0FVECTOR m_posB;
    /* 0x29360, JP 0x28340 */ sceVu0FVECTOR m_posBP;
    /* 0x29370, JP 0x28350 */ sceVu0FVECTOR m_moveVectorB;
    /* 0x29380, JP 0x28360 */ sceVu0FVECTOR m_rotDirc;
    /* 0x29390, JP 0x28370 */ float m_moveDircB;
    /* 0x29394, JP 0x28374 */ float m_moveSpdB;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x293A0 */ sceVu0FVECTOR m_refStartPos;
#endif
    /* 0x293B0, US 0x29398, JP 0x28378 */ float m_colorBlend;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x293B4 */ float m_actSpeed;
    /* 0x293B8 */ float m_actAccel;
    /* 0x293C0 */ sceVu0FVECTOR m_refLaserPos;
#endif

    ccBoss08Eye();
#ifndef VERSION_JP
    void Think();
    void PreDrawAnm();
    void Move();
    void Order(int cmd);
    void Main();
#endif
    ~ccBoss08Eye();
#ifdef VERSION_JP
    void Main();
    void Move();
    void PreDrawAnm();
    void Think();
#endif
    void OnThinkNeutral();
#ifndef VERSION_JP
    void OnThinkTeraLaser();
#endif
    void OnThinkLaser();
#ifdef VERSION_JP
    void Order(int cmd);
#endif
    void CalcMasterCoord();

#ifndef VERSION_JP
    float GetTransparency() const
    {
        return transparency;
    }
#endif
}; /* size 0x293d0, US 0x293a0, JP 0x28380 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_ccBoss08Eye[sizeof(ccBoss08Eye) == 0x28380 ? 1 : -1];
#elif defined(VERSION_US)
typedef char check_size_ccBoss08Eye[sizeof(ccBoss08Eye) == 0x293a0 ? 1 : -1];
#else
typedef char check_size_ccBoss08Eye[sizeof(ccBoss08Eye) == 0x293d0 ? 1 : -1];
#endif
#endif

class ccBoss08_c : public ccBoss {
public:
#ifdef VERSION_JP
    /* 0x28330 */ ccDummyPosChunk* dmyEye;
    /* 0x28334 */ ccIBossEff* m_effLaser[16];
    /* 0x28374 */ ccParticleGenerator* m_genEnergy;
    /* 0x28378 */ int m_stageEff;
    /* 0x2837C */ int m_actPattern;
    /* 0x28380 */ int m_patCount;
#else
    /* 0x29350 */ ccAnm* anmw;
    /* 0x29354 */ ccDummyPosChunk* dmyEye;
    /* 0x29358 */ ccIBossEff* m_effLaser[16];
    /* 0x29398 */ ccParticleGenerator* m_genEnergy;
    /* 0x293A0 */ ccBoss08KillerEye m_killerEyeTbl[3];
#ifndef VERSION_US
    /* 0xA4F40 */ ccParticleGenerator* m_Pgp;
#endif
    /* 0xA4F44, US 0xA4EE0 */ int m_stageEff;
    /* 0xA4F48, US 0xA4EE4 */ int m_patMode;
    /* 0xA4F4C, US 0xA4EE8 */ ccIBossEff* m_bossEff;
    /* 0xA4F50, US 0xA4EF0 */ sceVu0FVECTOR m_camSpeed;
    /* 0xA4F60, US 0xA4F00 */ sceVu0FVECTOR m_eyeCenterOffset;
    /* 0xA4F70, US 0xA4F10 */ sceVu0FVECTOR m_oldPos;
    /* 0xA4F80, US 0xA4F20 */ int m_pauseSlaveFlag;
    /* 0xA4F84, US 0xA4F24 */ int m_attackIndex;
    /* 0xA4F88, US 0xA4F28 */ int m_attackSlave;
    /* 0xA4F8C, US 0xA4F2C */ int m_slvAtkMode;
#ifndef VERSION_US
    // Set once HP falls to half, switching to the second pattern table
    /* 0xA4F90 */ int m_playStreamFlag;
    /* 0xA4FA0 */ sceVu0FVECTOR m_genPos;
#endif

    static ccBoss08_c* cmn_thisPtr;
#endif

    ccBoss08_c();
#ifdef VERSION_JP
    ~ccBoss08_c();
#endif
    void Affect();
#ifndef VERSION_JP
    void Think();
    void Slave();
    void ChangeAction(short n, short forbid, int af);
    void PreDrawAnm();
    void OnExit();
    int IsValidArea(float* p);
    int ExecPatternIndex(int* _patTbl, int _index);
#endif
    void Main();
#ifdef VERSION_JP
    void Think();
#else
    ~ccBoss08_c();
    static int TeraLaserDamageCB(float* p);
    void SetPatternMode(int m);
    void OnMagicCamera(float* vp, float* d, float* offset, int id);
    void OnPauseSlave();
    void OffPauseSlave();
#endif
    void OnThinkNeutral();
#if defined(VERSION_KR) || defined(VERSION_PAL)
    void OnThinkDead();
#endif
    void OnThinkDmg();
#ifndef VERSION_JP
    void OnThinkDataDrain();
    void OnThinkEntryEye();
    void OnThinkWave();
    void OnThinkTeraLaser();
    void OnThinkSlaveAttack();

    int GetSlaveAttackMode() const
    {
        return m_slvAtkMode;
    }

    int GetAttackSlave() const
    {
        return m_attackSlave;
    }

    void OnThinkWander();
#endif
    void OnThinkLaser();
#ifdef VERSION_JP
    void ChangeAction(short n, short forbid, int af);
    void Slave();
#endif
    void SetupSlave();
#ifdef VERSION_US
    void EntryKiller(int n);
    void CalcTeraLaserPos();
    void SetupRefrectLaserPos();
    void ResetRefrectLaserPos();
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    void EntryKiller(int n);
    void MoveToRefrectLaserPos();
    void SetupRefrectLaserPos(float v0, int count);
    void ResetRefrectLaserPos();
#endif
    void CalcLaserTurningPoints(ccChar** chTbl, int* ptNum);
#ifndef VERSION_JP
    ccBoss08KillerEye* GetKillerEyeTbl();
    ccBoss08Eye* GetEyeTbl();
#endif
}; /* size 0xa4fb0, US 0xa4f30, JP 0x28390 */
#ifdef VERSION_JP
#ifdef __MWERKS__
typedef char check_size_ccBoss08_c[sizeof(ccBoss08_c) == 0x28390 ? 1 : -1];
#endif

static char* boss08cAnmTbl[15] = { "ANM_ex8lnut1", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

static char* boss08EyeAnmTbl[15] = { "ANM_ex8nut6", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
#else
#ifdef __MWERKS__
#ifdef VERSION_US
typedef char check_size_ccBoss08_c[sizeof(ccBoss08_c) == 0xa4f30 ? 1 : -1];
#else
typedef char check_size_ccBoss08_c[sizeof(ccBoss08_c) == 0xa4fb0 ? 1 : -1];
#endif
#endif

void _RefrectLaserCB(ccChar* ch);

// Sets cp 2.22 units from tpos along d
inline void DriftPos(float* cp, float* tpos, float d)
{
    float op[4];
    float mat[4][4];
    float tp[4];

    ZERO_VECTOR(op);
    op[0] = 2.2222223f;
    op[2] = 0.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0RotMatrixZ(mat, mat, d);
    sceVu0ApplyMatrix(op, mat, op);
    ccTransPosW2P(tp, tpos);
    sceVu0AddVector(cp, tp, op);
    ccTransPosP2W(cp, cp);
}

// Along rotation r at speed v, with random spin
// actPos holds velocity. Spin is backward pitch in radians.
inline void LaunchEye(ccBoss08KillerEye* s, float* r, float v)
{
    int rnd = rand() >> 3;
    sceVu0FVECTOR d;
    sceVu0FMATRIX m;

    ZERO_VECTOR(d);
    d[0] = 1.0f;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixX(m, m, r[0]);
    sceVu0RotMatrixY(m, m, -r[1]);
    sceVu0RotMatrixZ(m, m, r[2]);
    sceVu0ApplyMatrix(d, m, d);
#ifdef VERSION_US
    sceVu0ScaleVector(s->moveVector, d, v);
    s->m_rotSpeed[0] = (rnd >> 4) & 0xF000;
    s->m_rotSpeed[2] = (rnd >> 8) & 0xF000;
#else
    sceVu0ScaleVector(s->actPos, d, v);
    ZERO_VECTOR(s->m_rotSpeed);
    s->m_rotSpeed[0] = (1.5707964f + fabs(ccRandF(1.5707964f))) / -10.0;
#endif
}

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

ccBoss08_c* ccBoss08_c::cmn_thisPtr;

static char* boss08cAnmTbl[23] = { "ANM_ex8lnut1", 0, 0, 0, 0, 0, "ANM_ex8tea1", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static char* boss08KillerEyeAnmTbl[20] = { "ANM_ex8nut7", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static int boss08CNormalActTbl[44] = {
    2, 90, 17, 7, 18, 45, 2, 150, 1, 2, 300, 18, 47, 7, 2, 150, 2, -3, 14, 2, 150, 1, 2, 150, 18, 45, 2, 150, 18, 46, 7, 2, 150, 2, -3, 16, 2, 150, 17, 7, 2, -3, 15, -1,
};

#ifndef VERSION_US
// The pattern table from half HP
static int boss08CSuperActTbl[41] = {
    2, 60, 17, 7, 18, 45, 1, 2, 90, 18, 47, 7, 2, 150, 2, -3, 14, 2, 150, 1, 2, 150, 2, -3, 16, 2, 150, 17, 18, 45, 2, 150, 18, 46, 7, 2, 150, 2, -3, 15, -1,
};
#endif
#endif

static void ccThBoss08cDelete(void* bs)
{
    delete (ccBoss08_c*)bs;
}

// The delete callback frees the third form.
void ccThBoss08c_Main(ccTscb* tscb)
{
    ccBoss08_c* bs_c = new ccBoss08_c;
    SetDeleteFunc(tscb, ccThBoss08cDelete, bs_c);

    tscb->param[1] = (spointer)bs_c;
    do {
        tscb->Breath(1);

#ifndef VERSION_JP
        font->SetType(0);
#endif

        bs_c->Main();
    } while (!bs_c->CheckExit());
}
void _RefrectLaserCB(ccChar* ch)
{
    sceVu0FVECTOR pos, d, param;
    int i, type;
    ccBoss08Eye* eye;
    sceVu0CopyVector(pos, ch->pos);

    for (i = 0; i < 3; i++) {
        ZERO_VECTOR(param);
        ZERO_VECTOR(d);
        d[0] = ccRandF(3.1415927f);
        d[2] = ccRandF(3.1415927f);

        type = abs(ccRand()) & 7;
        param[0] = 0.5f;
        param[1] = 1.0f;
        param[3] = 40.0f;
#ifdef VERSION_JP
        ccBossEffAutoSamonRingCreate(pos, d, param, type + 182);
#else
        ccBossEffAutoSamonRingCreate(pos, d, param, type + 190);
#endif
    }

    eye = (ccBoss08Eye*)ch;
#ifdef VERSION_JP
    eye->Order(5);
#else
    eye->Order(23);
#endif
}

#ifndef VERSION_JP
inline ccBoss08Eye* ccBoss08_c::GetEyeTbl()
{
    return (ccBoss08Eye*)slaveCtrl[0];
}

inline ccBoss08KillerEye* ccBoss08_c::GetKillerEyeTbl()
{
    return m_killerEyeTbl;
}
#endif

ccBoss08_c::ccBoss08_c()
{
#ifdef VERSION_US
    ccBoss08KillerEye* eye;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    ccBoss08KillerEye* eye;
    sceVu0FVECTOR tposP;
    float camXRot;
#endif
    SetBaseParam(ccGetBossParam(9), &param);

    actAnmTbl = boss08cAnmTbl;

    OffExit();

    OnDraw();

    OnBodyHit();

#if defined(VERSION_US) || defined(VERSION_JP)
    OnCheatHP();
#endif

    ((ccChar*)plw.pw)->GetPos(pos);
    ((ccChar*)plw.pw)->GetDirc(dirc);
    pos[1] -= 500.0f;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    // Faces the player
    ccTransPosW2P(posP, pos);
    sceVu0CopyVector(tposP, ((ccChar*)plw.pw)->posP);
    dirc[2] = ccGetDirc(posP, tposP);
#endif

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);

#ifdef VERSION_PAL
    ccsc = ccStream::GetCCSAdrs("x81" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("x81");
#endif

    anm = new ccAnm;

    anm->SetAnm(ccsc, actAnmTbl[0], 0);
    dmyEye = (ccDummyPosChunk*)ccsc->GetChunkAdrsF("DMY_dummy1", 0);

#ifndef VERSION_JP
    anmw = new ccAnm;
    anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
#endif

    ccEntryCmnd(this);

    SetupSlave();

    InitCenterPos();
    InitStageEffect();

#ifdef VERSION_JP
    m_actPattern = 0;
    m_patCount = 0;
#endif

    ChangeAction(BOSS_ACT_NEUTRAL, 0, 1);

    cheatHP = 0;

#ifndef VERSION_JP
    SetPatternMode(0);

    m_bossEff = 0;
    ZERO_VECTOR(m_camSpeed);
    ZERO_VECTOR(m_eyeCenterOffset);
    OffPauseSlave();
    m_slvAtkMode = 1;
    m_attackIndex = 0;
#ifndef VERSION_US
    m_playStreamFlag = 0;
    m_Pgp = 0;
#endif

    cmn_thisPtr = this;

#ifdef VERSION_US
    InitBossCamera(450.0f, 1000.0f);
    bossCam->Xrot = atan2f(350.0f, 1000.0f);
#else
    camXRot = atan2f(500.0f, 1000.0f);
    InitBossCamera(980.0f, 1500.0f);
    bossCam->Xrot = camXRot;
    bossCam->SetMaxRenge(1000.0f);
    bossCam->MaxZRenge = 1500.0f * tanf(camXRot);
    bossCam->SetRotXLimit(1.0f);
#endif

    bossBlur->Enable();
    bossBlur->SetAbgr(0x48808080);
    bossBlur->SetScale(1.01f);

    eye = GetKillerEyeTbl();
    for (int i = 0; i < 3; i++) {
        eye->SetMaster(this, i);
        eye++;
    }
#endif
}

#ifdef VERSION_JP
ccBoss08_c::~ccBoss08_c()
{
    ccBoss08Eye* eyeTbl = static_cast<ccBoss08Eye*>(slaveCtrl[0]);

    delete anm;
    delete[] eyeTbl;
}
#else
ccBoss08_c::~ccBoss08_c()
{
    ccBoss08Eye* eyeTbl = GetEyeTbl();

    delete anm;
    delete[] eyeTbl;
    delete anmw;
}

int ccBoss08_c::TeraLaserDamageCB(float* p)
{
    ccBossSkillDamage(cmn_thisPtr, p, 56);
    return 1;
}
#endif

void ccBoss08_c::Affect()
{
    ccBoss::Affect();

    switch (affectType) {
    case 1:
    case 3:
#ifdef VERSION_JP
        if (!CheckExit() && HP <= (GetMaxHP() >> 1)) {
            ccMenu->RequestStreamMenu(78, 0);
            ccDeleteCmnd(this);
            OffDraw();
            OnExit();
        }
#elif defined(VERSION_US)
        if (!CheckExit() && HP <= 0) {
            ccMenu->RequestStreamMenu(0x56, 0);
            ccDeleteCmnd(this);
            OffDraw();
            OnExit();
        }
#else
        // The second pattern table from half HP, and a death action
        if (!CheckExit() && !m_playStreamFlag) {
            if (HP <= MaxHPOf(this) / 2) {
                ccMenu->RequestStreamMenu(88, 0);
                m_playStreamFlag = 1;
                SetPatternMode(1);
            }
        }

        if (!CheckExit() && HP <= 0) {
            ChangeAction(BOSS_ACT_DEAD, 2, 1);
        }

        if (GetAffectParam(0) > 0) {
            int n = abs(ccRand() % 5) + 60;
            ccSeOn3DNote(195, pos, n);
        }
#endif
        break;
    }
}

#ifndef VERSION_JP
inline void ccBoss08_c::OnExit()
{
    ccBoss08KillerEye* eye;
    int i;
    eye = m_killerEyeTbl;
    for (i = 0; i < 3; i++) {
        eye->OnExit();
        ccDeleteCmnd(eye);
        eye++;
    }

    exit = 1;
}
#endif

void ccBoss08_c::Main()
{
    ccBoss::Main();
}

#ifndef VERSION_JP
void ccBoss08_c::PreDrawAnm()
{
    ccBoss::PreDrawAnm();
    sceVu0FVECTOR p;

    sceVu0ApplyMatrix(p, anm->lwMatrix, dmyEye->pos);
    ccTransPosW2P(p, p);
    sceVu0SubVector(m_eyeCenterOffset, p, posP);
}
#endif

void ccBoss08_c::Think()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
        OnThinkNeutral();
        break;

    case BOSS_ACT_DMG0:
    case BOSS_ACT_DMG1:
        OnThinkDmg();
        break;
    case BOSS_ACT_DEAD:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        OnThinkDead();
#endif
        break;

    case BOSS08C_ACT_REFRECTLASER:
        OnThinkLaser();
        break;

#ifdef VERSION_JP
    default:
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 1);
#else
    case BOSS08C_ACT_DATADRAIIN:
        OnThinkDataDrain();
        break;

    case BOSS_ACT_ATK2:
        OnThinkTeraLaser();
        break;

    case BOSS_ACT_ATK3:
        OnThinkWave();
        break;

    case BOSS08C_ACT_ENTRY_EYE:
        OnThinkEntryEye();
        break;

    case BOSS08C_ACT_SLAVEATTACK:
        OnThinkSlaveAttack();
        break;

    case BOSS_ACT_MOV1:
        OnThinkWander();
#endif
        break;
    }
}

#ifndef VERSION_JP
void ccBoss08_c::SetPatternMode(int m)
{
    int* tbl;

    switch (m) {
    case 0:
        tbl = boss08CNormalActTbl;
        break;
#ifndef VERSION_US
    case 1:
        tbl = boss08CSuperActTbl;
        break;
#endif
    }

    SetPatternTbl(tbl);
    m_patMode = m;
    patIndex = ExecPatternIndex(tbl, 0);
}

int ccBoss08_c::ExecPatternIndex(int* _patTbl, int _index)
{
    int index;
    int pattern;
    int af;
    short an;
    int slave;
    ccBoss08KillerEye* eye;
    int i;
    index = _index;
retry:

    pattern = _patTbl[index++];

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);

    if (pattern == -1) {
        pattern = _patTbl[0];
        index = 1;
    }

    patNum = pattern;

    OffPauseSlave();
    // Otherwise unused
    af = 1;
    switch (pattern) {
    case 18:

        slave = _patTbl[index++];
        m_attackSlave = slave;
        ChangeAction(BOSS08C_ACT_SLAVEATTACK, 3, 1);

        break;
    case 16:

        OnPauseSlave();
        ChangeAction(BOSS_ACT_ATK2, 3, 1);
        break;
    case 14:

        OnPauseSlave();
        ChangeAction(BOSS08C_ACT_REFRECTLASER, 3, 1);
        break;
    case 15:

        OnPauseSlave();
        ChangeAction(BOSS08C_ACT_DATADRAIIN, 3, 1);
        break;
    case 17:
        // No summon while a killer eye is alive

        eye = GetKillerEyeTbl();
        for (i = 0; i < 3; i++) {
            if (!eye[i].CheckExit()) {
                goto retry;
            }
        }

        ChangeAction(BOSS08C_ACT_ENTRY_EYE, 3, 1);
        break;
    case 1:

        ChangeAction(BOSS_ACT_ATK3, 3, 1);
        break;
    default:

        index = ccBoss::ExecPatternIndex(_patTbl, _index);
        break;
    }

    return index;
}

#ifdef VERSION_US
void ccBoss08_c::OnMagicCamera(float* vp, float* d, float* offset, int id)
#else
inline void ccBoss08_c::OnMagicCamera(float* vp, float* d, float* offset, int id)
#endif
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

    if (id == 3) {
        changeCamera(3);
        cameraSetPos(cp, 3);
        cameraSetView(vp, 3);
    }
    else if (bossCam && id == 2) {
        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);
    }
}

void ccBoss08_c::OnPauseSlave()
{
    m_pauseSlaveFlag = 1;
}

void ccBoss08_c::OffPauseSlave()
{
    m_pauseSlaveFlag = 0;
}

int ccBoss08_c::IsValidArea(float* p)
{
    sceVu0FVECTOR pp;
    sceVu0FVECTOR cp;

    ZERO_VECTOR(cp);
    ccTransPosW2P(pp, p);
    ccTransPosW2P(cp, cp);

    if (ccGetDist(cp, pp) >= 1000.0f) {
        return 0;
    }
    return 1;
}
#endif

void ccBoss08_c::OnThinkNeutral()
{
#ifndef VERSION_JP
    ccBoss08KillerEye* eye;
    int i;
#endif
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);

#ifdef VERSION_US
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
    else if (m_stopTime == -3) { // Wait while a living killer eye is acting
        eye = GetKillerEyeTbl();
        for (i = 0; i < 3; i++) {
            if (!eye->CheckExit() && eye->CheckActNum()) {
                return;
            }
            eye++;
        }
    }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    ccSetDirc(&dirc[2], targetDirc, 0x100);

    // The target is chosen before the wait
#endif

    targetChar = SelectTarget(0, 999999.0f);
#ifdef VERSION_JP
    if (targetChar) {
        CalcTargetInfo();
        switch (m_actPattern) {
        case 0:
            if (m_patCount++ == 300) {
                m_actPattern = 1;
                m_patCount = 0;
            }
            break;
        case 1:
            ChangeAction(BOSS08C_ACT_REFRECTLASER, 3, 0);
            m_actPattern = 0;
            m_patCount = 0;
            break;
        }
        ccSetDirc(&dirc[2], targetDirc, 0x100);
    }
#elif defined(VERSION_US)
    if (!ccCheckTarget(targetChar)) {
        return;
    }

    CalcTargetInfo();

    ChangeNextPattern();

    ccSetDirc(&dirc[2], targetDirc, 0x100);
#else
    CalcTargetInfo();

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
    else if (m_stopTime == -3) { // Wait while a living killer eye is acting
        eye = GetKillerEyeTbl();
        for (i = 0; i < 3; i++) {
            if (!eye->CheckExit() && eye->CheckActNum() && eye->CheckActNum() != 8) {
                return;
            }
            eye++;
        }
    }
    ChangeNextPattern();
    ccSetDirc(&dirc[2], targetDirc, 0x100);
#endif
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
inline void EraseEyeTargets(ccBoss08_c* b)
{
    ccBoss08KillerEye* eye;
    int i;

    eye = b->m_killerEyeTbl;
    for (i = 0; i < 3; i++) {
        if (!eye->CheckExit()) {
            eye->EraseCmndTarget();
        }

        eye++;
    }
}

inline void EntryEyeTargets(ccBoss08_c* b)
{
    ccBoss08KillerEye* eye;
    int i;

    eye = b->m_killerEyeTbl;
    for (i = 0; i < 3; i++) {
        if (!eye->CheckExit()) {
            eye->EntryCmndTarget();
        }

        eye++;
    }
}

// The third form dies on its own action instead of from Affect
void ccBoss08_c::OnThinkDead()
{
    sceVu0FVECTOR cp;
    sceVu0FVECTOR vp;
    ccParticleGenerator* gp;
    ccBoss08KillerEye* eye;
    int i;

    switch (actProccess) {
    case 0:
        LockPlayer(0);
        EraseEyeTargets(this);
        HideCommandTarget(this);
        ccDeleteCmnd(this);

        bossCam->SetMode(5, 0.0f, 0, 0);
        sceVu0CopyVector(vp, pos);
        vp[2] += 300.0f;
        GetOffsetPos(cp, pos, dirc[2], 2000.0f, 300.0f);
        bossCam->SetFreeCamPosView(cp, vp);

        GetOffsetPos(m_genPos, pos, dirc[2], 50.0f, 0.0f);
        m_genPos[2] += 300.0f;

        eye = GetKillerEyeTbl();
        for (i = 0; i < 3; i++) {
            ccDeleteCmnd(&eye[i]);
        }
        actProccess++;
        break;
    case 1:
        actProccess++;
        gp = new ccParticleGenerator(BossDeadGenerator, BossDeadForceField, &BossDeadForceField[1], 0, 0);
        m_genPos[2] += 220.0f;
        gp->distSW = 0;
        sceVu0CopyVector(gp->pos, m_genPos);
        gp->pTexMod = 105;
        startParticleGenerator(gp);
        ccSeOnNote(56, 56);
        break;
    case 2:
        if (actCount++ == 35) {
            actProccess++;
            gp = new ccParticleGenerator(&BossDeadGenerator[1], &BossDeadForceField[6], 0, 0, 0);
            m_genPos[2] += 20.0f;
            gp->distSW = 0;
            sceVu0CopyVector(gp->pos, m_genPos);
            gp->pTexMod = 31;
            startParticleGenerator(gp);
            actCount = 0;
            ccSeOnNote(104, 36);
        }
        break;
    case 3:
        if (actCount++ == 60) {
            actProccess++;
            gp = new ccParticleGenerator(&BossDeadGenerator[1], &BossDeadForceField[3], &BossDeadForceField[2], 0, 0);
            m_genPos[2] += 20.0f;
            gp->distSW = 0;
            sceVu0CopyVector(gp->pos, m_genPos);
            gp->pTexMod = 31;
            startParticleGenerator(gp);
            actCount = 0;
        }
        break;
    case 4:
        actCount++;
        if (actCount == 20) {
            scFadeDef->EntryFade(45, 0, 0x80000000, 0.0f, 0.0f, LAYER_W, LAYER_H);
        }
        else if (actCount == 140) {
            m_Pgp = 0;
            OnExit();
            bossCam->SetMode(6, 0.0f, 0, 0);
        }
        break;
    }
}
#endif

void ccBoss08_c::OnThinkDmg()
{
    ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
}

#ifndef VERSION_JP
#ifdef VERSION_US
inline void EraseEyeTargets(ccBoss08_c* b)
{
    ccBoss08KillerEye* eye;
    int i;

    eye = b->m_killerEyeTbl;
    for (i = 0; i < 3; i++) {
        if (!eye->CheckExit()) {
            eye->EraseCmndTarget();
        }

        eye++;
    }
}

inline void EntryEyeTargets(ccBoss08_c* b)
{
    ccBoss08KillerEye* eye;
    int i;

    eye = b->m_killerEyeTbl;
    for (i = 0; i < 3; i++) {
        if (!eye->CheckExit()) {
            eye->EntryCmndTarget();
        }

        eye++;
    }
}
#endif

// Data drain via the menu; eyes untargetable meanwhile
void ccBoss08_c::OnThinkDataDrain()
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
        EraseEyeTargets(this);
#ifdef VERSION_US
        EraseCmndTarget();

        OnPauseSlave();

        pn = ccPartyManager.CheckMemberID(targetChar->base->id);
        ccMenu->RequestStreamMenu(0x65, 1 << pn);
#else
        HideCommandTarget(this);
        OnPauseSlave();
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(-1);
        }
        actCount = 0;
#endif

        actProccess++;

        break;
    case 1:
#ifndef VERSION_US
        // The drain message waits 45 frames
        if (count == 45) {
            pn = ccPartyManager.CheckMemberID(targetChar->base->id);
            ccMenu->RequestStreamMenu(107, 1 << pn);
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
#endif

        if (ccMenu->CheckMenuType() == -1) {
            OffPauseSlave();

            if (ccCheckTarget(targetChar) && !targetChar->condition.dead) {
                targetChar->EntryAffect(this, 13, 0, 0, 0);
            }
            UnlockPlayer();
            EntryEyeTargets(this);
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

// Summons the killer eyes while the camera circles
void ccBoss08_c::OnThinkEntryEye()
{
    int count;
    count = actCount++;

    switch (actProccess) {
    case 0: {
        sceVu0FVECTOR cp;
        sceVu0FVECTOR vp;
        float d;
        sceVu0FVECTOR ep;

        LockPlayer(1);
        EraseEyeTargets(this);
#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
#endif

        dirc[2] = centerDirc;

        d = dirc[2] - 0.7853982f;
        if (d < -3.1415927f) {
            d += 6.2831855f;
        }
        else if (d > 3.1415927f) {
            d -= 6.2831855f;
        }

        sceVu0ApplyMatrix(vp, anm->lwMatrix, dmyEye->pos);
        GetOffsetPos(cp, vp, d, 1500.0f, -100.0f);

        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);

        sceVu0ApplyMatrix(ep, anm->lwMatrix, dmyEye->pos);
        ccBossEffGenerateEyeCreate(ep);
        EntryKiller(3);
#ifndef VERSION_US
        ccSeOnNote(48, 48);
#endif

        actCount = 0;
        actProccess++;

        break;
    }
    case 1: {
        sceVu0FVECTOR cp;
        sceVu0FVECTOR vp;
        float d;
        sceVu0FVECTOR v;
#ifndef VERSION_US
        if (count == 120) {
            ccSeOnNote(57, 63);
        }
#endif
        if (count >= 90) {
            if (count == 90) {
                d = dirc[2] - 0.5235988f;
                if (d < -3.1415927f) {
                    d += 6.2831855f;
                }

                sceVu0CopyVector(vp, pos);
#ifdef VERSION_US
                vp[2] = 200.0f;
                GetOffsetPos(cp, pos, d, 2000.0f, 50.0f);
#else
                GetOffsetPos(vp, vp, centerDirc, 1300.0f, 200.0f);
                GetOffsetPos(cp, pos, d, 3000.0f, 300.0f);
#endif
                bossCam->SetFreeCamPosView(cp, vp);
            }
            else if (count == 220) {
                actProccess++;
                actCount = 0;
                break;
            }

            sceVu0CopyVector(cp, bossCam->CamPos);
            ZERO_VECTOR(v);
            GetOffsetPos(v, v, dirc[2], 6.6666665f, 0.0f);
            sceVu0AddVector(cp, cp, v);
            if (bossCam->ResetFlg == 5) {
                sceVu0CopyVector(bossCam->CamPos, cp);
            }
        }
        break;
    }
    case 2:
        UnlockPlayer();
        EntryEyeTargets(this);
#ifdef VERSION_US
        EntryCmndTarget();
#else
        ShowCommandTarget(this);
#endif

        bossCam->SetMode(6, 0.0f, 0, 0);

        ChangeNextPattern();
        break;
    }
}

void ccBoss08_c::OnThinkWave()
{
    sceVu0FVECTOR v;
    int aws;
    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        anmw->SetAnm(anmw->anmChunk, 0);
        anmw->frameSpd = 0x200;
        actProccess++;
#ifndef VERSION_US
        ccSeOn3DNote(175, pos, 46);
#endif

        break;

    case 1:
#ifndef VERSION_US
        if (anm->frameNow == 61) {
            ccSeOn3D(255, pos);
        }
#endif
        if (anm->frameNow >= 70) {
#ifdef VERSION_US
            if (anm->frameNow == 70) {
                scFadeDef->EntryFlash(15, 0x80E0FFFF);
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            }
#else
            if (anm->frameNow == 73) {
                scFadeDef->EntryFlash(15, 0x80E0FFFF);
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            }
#endif

            else if (anm->frameNow == 85) {
                ccBossSkillDamage(this, pos, 59);
            }

            v[0] = v[1] = v[2] = 50.0f;
            v[3] = 1.0f;
            bossCam->QuakeCam(v);

            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            worldman->SetActiveLayer(3);
            anmw->Draw();
            worldman->SetActiveLayer(0);

            if (aws && anmStatus) {
                ChangeNextPattern();
            }
        }
    }
}

#ifdef VERSION_US
// Fades out, then sweeps the laser while the eyes rain fire
static inline void SetKillerTransparency(ccBoss08_c* b, float t)
{
    ccBoss08KillerEye* killer;
    int i;

    killer = b->GetKillerEyeTbl();
    for (i = 0; i < 3; i++) {
        SetTransparencyOf(&killer[i], t);
    }
}

void ccBoss08_c::OnThinkTeraLaser()
{
    switch (actProccess) {
    case 0: {
        sceVu0FVECTOR p;
        sceVu0FVECTOR d;
        sceVu0FVECTOR offset;

        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            return;
        }
        CalcTargetInfo();

        sceVu0CopyVector(p, pos);
        sceVu0CopyVector(d, dirc);
        ZERO_VECTOR(offset);
        offset[0] = 3000.0f;
        offset[2] = 200.0f;

        OnMagicCamera(p, d, offset, 2);
        p[2] += 200.0f;

        LockPlayer(1);
        EraseEyeTargets(this);
        EraseCmndTarget();
        OffBodyHit();

        OnPauseSlave();

        sceVu0CopyVector(m_oldPos, pos);

        actProccess++;

        break;
    }
    case 1: {
        float t;
        ccBoss08Eye* eye;
        int i;

        t = GetTransparency();
        t -= 0.033333335f;
        if (t <= 0.0f) {
            t = 0.0f;
            eye = GetEyeTbl();
            for (i = 0; i < 16; i++) {
                SetTransparencyOf(eye, t);
                eye++;
            }
            {
                ccBoss08KillerEye* killer;
                int i;
                killer = GetKillerEyeTbl();
                for (i = 0; i < 3; i++) {
                    ccDeleteCmnd(&killer[i]);
                    killer[i].OnExit();
                }
            }
            SetKillerTransparency(this, t);
            transparency = t;
            setTransparency = t;
            actProccess++;
            break;
        }

        SetKillerTransparency(this, t);
        transparency = t;
        setTransparency = t;
        {
            int i;
            eye = GetEyeTbl();
            for (i = 0; i < 16; i++) {
                t = eye->transparency;
                t -= 0.033333335f;
                if (t <= 0.0f) {
                    t = 0.0f;
                }
                SetTransparencyOf(eye, t);
                eye++;
            }
        }
        break;
    }
    case 2: {
        sceVu0FVECTOR p;
        sceVu0FVECTOR d;
        sceVu0FVECTOR offset;

        CalcTeraLaserPos();

        sceVu0CopyVector(p, targetPos);
        sceVu0CopyVector(d, dirc);
        ZERO_VECTOR(offset);
        offset[0] = 1500.0f;
        offset[2] = 200.0f;
        p[2] += 100.0f;
        OnMagicCamera(p, d, offset, 2);

        actProccess++;

        break;
    }
    case 3: {
        float t;
        ccBoss08Eye* eye;
        int i;
        eye = GetEyeTbl();

        for (i = 0; i < 16; i++) {
            t = eye->GetSetTransparency();
            t += 0.033333335f;
            if (!(t < 1.0f)) {
                t = 1.0f;
            }
            SetTransparencyOf(eye, t);

            eye++;
        }

        if (actCount++ == 30) {
            ZERO_VECTOR(actDirc);
            actCount = 0;
            actProccess++;
        }

        break;
    }
    case 4: {
        sceVu0FVECTOR cp;
        sceVu0FVECTOR cpP;
        sceVu0FVECTOR vp;
        sceVu0FVECTOR offset;
        sceVu0FMATRIX m;
        sceVu0FVECTOR targetPosP;

        actDirc[2] += 0.044879895f;
        if (actDirc[2] > 3.1415927f) {
            actDirc[2] -= 6.2831855f;
        }

        ccTransPosW2P(targetPosP, targetPos);

        ZERO_VECTOR(offset);
        offset[0] = 1000.0f;
        offset[2] = 100.0f;
        sceVu0UnitMatrix(m);
        sceVu0RotMatrixZ(m, m, actDirc[2]);
        sceVu0ApplyMatrix(offset, m, offset);
        sceVu0AddVector(cpP, targetPosP, offset);
        ccTransPosP2W(cp, cpP);
        if (bossCam->ResetFlg == 5) {
            sceVu0CopyVector(bossCam->CamPos, cp);
        }

        sceVu0CopyVector(vp, targetPos);
        vp[2] += 100.0f;

        if (bossCam->ResetFlg == 5) {
            sceVu0CopyVector(bossCam->CamView, vp);
        }

        if (actCount++ == 90) {
            sceVu0FVECTOR cp;
            sceVu0FVECTOR vp;
            sceVu0FVECTOR rot;
            sceVu0CopyVector(cp, targetPos);
            cp[2] += 3000.0f;

            sceVu0CopyVector(vp, targetPos);

            bossCam->SetFreeCamPosView(cp, vp);

            cameraGetRot(rot, camID);
            rot[2] = 0.0f;
            cameraSetRot(rot, camID);

            actCount = 0;
            actProccess++;
        }

        break;
    }
    case 5: {
        sceVu0FVECTOR posTbl[16];
        ccBoss08Eye* eye;
        int i;
        int count;
        count = actCount++;
        if (count == 30) {
            eye = GetEyeTbl();

            for (i = 0; i < 16; i++) {
                sceVu0CopyVector(posTbl[i], eye[i].pos);
            }

            m_bossEff = ccBossEffLaserRainCreate2(targetPos, 500.0f, posTbl, 16);

            bossBlur->Enable();
            bossBlur->SetScale(1.05f);

            ZERO_VECTOR(m_camSpeed);
            m_camSpeed[2] = 500.0f;

            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 6: {
        sceVu0FVECTOR cp;
        sceVu0FVECTOR cpP;
        sceVu0FVECTOR vpP;
        sceVu0FVECTOR offset;
        sceVu0FMATRIX mat;

        if (actCount++ >= 15) {
            sceVu0CopyVector(cp, bossCam->CamPos);
            sceVu0AddVector(cp, cp, m_camSpeed);
            if (bossCam->ResetFlg == 5) {
                sceVu0CopyVector(bossCam->CamPos, cp);
            }

            m_camSpeed[2] -= 10.0f;
            if (m_camSpeed[2] < 50.0f) {
                m_camSpeed[2] = 0.0f;

                bossBlur->Disable();

                sceVu0CopyVector(cpP, bossCam->CamPos);
                sceVu0CopyVector(vpP, bossCam->CamView);
                ccTransPosW2P(cpP, cpP);
                ccTransPosW2P(vpP, vpP);

                ZERO_VECTOR(dirc);
                dirc[1] = atan2f(cpP[2] - vpP[2], ccGetDist(cpP, vpP));
                dirc[2] = ccGetDirc(cpP, vpP);

                cameraGetPos(pos, camID);
                ccTransPosW2P(posP, pos);
                posP[2] -= 2000.0f;

                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixZ(mat, mat, dirc[2]);
                sceVu0RotMatrixY(mat, mat, dirc[1]);
                sceVu0RotMatrixX(mat, mat, dirc[0]);
                sceVu0ApplyMatrix(offset, mat, m_eyeCenterOffset);
                sceVu0SubVector(posP, posP, offset);
                ccTransPosP2W(pos, posP);

                sceVu0CopyVector(actPos, m_eyeCenterOffset);

                actCount = 0;
                actProccess++;
            }
        }

        break;
    }
    case 7: {
        float t;

        t = GetTransparency();

        t += 0.033333335f;
        if (!(t < 1.0f)) {
            sceVu0FVECTOR cp;
            sceVu0FVECTOR cpP;
            sceVu0FVECTOR ep;
            sceVu0FVECTOR epP;
            sceVu0FVECTOR vp;
            sceVu0FVECTOR vpP;
            t = 1.0f;
            actCount = 0;
            actProccess++;

            cameraGetPos(pos, camID);
            ccTransPosW2P(posP, pos);
            posP[2] -= 2000.0f;
            ccTransPosP2W(pos, posP);

            ZERO_VECTOR(dirc);

            sceVu0AddVector(epP, posP, actPos);
            ccTransPosP2W(ep, epP);

            sceVu0CopyVector(vpP, epP);
            vpP[1] += -1097.0f;
            vpP[2] += 313.0f;
            ccTransPosP2W(vp, vpP);

            sceVu0CopyVector(cpP, epP);
            cpP[1] += -1707.0f;
            cpP[2] += 600.0f;
            ccTransPosP2W(cp, cpP);

            bossCam->SetFreeCamPosView(cp, vp);
        }

        SetKillerTransparency(this, t);
        transparency = t;
        setTransparency = t;

        break;
    }
    case 8: {
        int count;
        sceVu0FVECTOR p;
        sceVu0FVECTOR s;
        ccBoss08Eye* eye;
        int i;
        count = actCount++;

        ZERO_VECTOR(dirc);

        if (count == 0) {
            m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);
        }
        else if (count == 15) {
            m_bossEff->m_bEnabled = 0;

            sceVu0ApplyMatrix(p, anm->lwMatrix, dmyEye->pos);
            ccTransPosW2P(p, p);
            p[1] -= 200.0f;
            ccTransPosP2W(p, p);

            ZERO_VECTOR(s);
            s[1] = 5.0f;
            s[0] = 5.0f;
            s[2] = 1.5f;

            m_bossEff = ccBossEffTeraLaserCreate(p, dirc, s, targetPos, TeraLaserDamageCB);

            eye = GetEyeTbl();
            for (i = 0; i < 16; i++) {
                eye[i].OffDraw();
            }

            actCount = 0;
            actProccess++;
        }

        break;
    }
    case 9:

        if (m_bossEff && !m_bossEff->m_bEnabled) {
            ccBoss08Eye* eye;
            int i;
            eye = GetEyeTbl();
            for (i = 0; i < 16; i++) {
                eye[i].OnDraw();
            }

            pos[2] = 0.0f;
            sceVu0CopyVector(pos, m_oldPos);
            OnBodyHit();
            ZERO_VECTOR(dirc);
            if (bossCam) {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }
            m_bossEff = 0;
            EndStageEffect(m_stageEff, 0x64000000, 15);

            UnlockPlayer();
            EntryEyeTargets(this);
            EntryCmndTarget();

            OffPauseSlave();

            ChangeNextPattern();
        }
        break;
    }
}
#else
// Rises out of the floor behind the target, then fires down from above the arena

void ccBoss08_c::OnThinkTeraLaser()
{
    int count;
    count = actCount++;

    switch (actProccess) {
    case 0: {
        sceVu0FVECTOR cp;
        sceVu0FVECTOR vp;
        float d;

        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        // Hides beyond the target, seen from the far side
        sceVu0CopyVector(m_oldPos, pos);
        GetOffsetPos(pos, targetPos, ccGetDirc(targetPosP, centerPosP), 1500.0f, 0.0f);
        ccTransPosW2P(posP, pos);
        SetTransparencyOf(this, 0.0f);

        d = ccGetDirc(posP, targetPosP);
        sceVu0CopyVector(vp, pos);
        vp[2] = 300.0f;
        GetOffsetPos(cp, targetPos, d, 1500.0f, 50.0f);
        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);

        LockPlayer(1);
        EraseEyeTargets(this);
        HideCommandTarget(this);
        OffBodyHit();
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(56);
        }
        OnPauseSlave();

        ZERO_VECTOR(actPos);
        actPos[2] = 100.0f;
        actCount = 0;
        actProccess++;
        break;
    }
    case 1:
        if (count < 30) {
            break;
        }
        dirc[2] = targetDirc;
        if (count >= 60) {
            ccBoss08Eye* eye;
            ccBoss08KillerEye* killer;

            eye = GetEyeTbl();
            for (int i = 0; i < 16; i++) {
                SetTransparencyOf(eye, 0.0f);
                eye++;
            }
            killer = GetKillerEyeTbl();
            for (int i = 0; i < 3; i++) {
                ccDeleteCmnd(&killer[i]);
                killer[i].OnExit();
            }
            actCount = 0;
            actProccess++;
        }
        else {
            float t;
            ccBoss08Eye* eye;
            ccBoss08KillerEye* killer;

            // The boss fades in while every eye fades out
            t = GetTransparency();
            t += 0.033333335f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            SetTransparencyOf(this, t);

            eye = GetEyeTbl();
            for (int i = 0; i < 16; i++) {
                t = eye->transparency;
                t -= 0.033333335f;
                if (t <= 0.0f) {
                    t = 0.0f;
                }
                SetTransparencyOf(eye, t);
                eye++;
            }
            killer = GetKillerEyeTbl();
            for (int i = 0; i < 3; i++) {
                t = killer[i].GetTransparency();
                t -= 0.033333335f;
                if (t < 0.0f) {
                    t = 0.0f;
                }
                killer[i].transparency = t;
                killer[i].setTransparency = t;
            }
        }
        break;
    case 2: {
        sceVu0FVECTOR vp;

        if (count < 30) {
            break;
        }
        if (count == 30) {
            ccSeOn(223);
        }

        // Rises, slowing, with the camera watching
        sceVu0AddVector(pos, pos, actPos);
        actPos[2] -= 2.0f;
        if (actPos[2] < 0.0f) {
            actCount = 0;
            actProccess++;
            break;
        }

        sceVu0CopyVector(vp, pos);
        vp[2] += 300.0f;
        if (bossCam->ResetFlg == 5) {
            sceVu0CopyVector(bossCam->CamView, vp);
        }
        break;
    }
    case 3:
        if (count == 29) {
            sceVu0FVECTOR cp;
            sceVu0FVECTOR vp;

            cp[0] = 580.0f;
            cp[1] = -1355.0f;
            cp[2] = 4635.0f;
            cp[3] = 1.0f;
            vp[0] = 402.0f;
            vp[1] = -1058.0f;
            vp[2] = 4279.0f;
            vp[3] = 1.0f;
            bossCam->SetFreeCamPosView(cp, vp);

            m_stageEff = BeginStageEffect(0x80000000, 15, 3000, 3000);
            ((EVENTAREAB0*)worldman->eventmap)->FloorOnOff(0);
        }
        else if (count == 30) {
            sceVu0FVECTOR p;
            sceVu0FVECTOR s;
            sceVu0FVECTOR d;

            // Fires straight down from high above the arena centre
            ZERO_VECTOR(pos);
            pos[2] = 3000.0f;
            ccTransPosW2P(posP, pos);
            sceVu0CopyVector(p, posP);
            p[2] += 500.0f;
            ccTransPosP2W(p, p);

            ZERO_VECTOR(s);
            s[0] = s[1] = 5.0f;
            s[2] = 1.5f;
            ZERO_VECTOR(d);
            m_bossEff = ccBossEffTeraLaserCreate(p, d, s, targetPos, TeraLaserDamageCB);
            ZERO_VECTOR(dirc);

            actCount = 0;
            actProccess++;
        }
        break;
    case 4:
        switch (count) {
        case 0:
            ccSeOnNote(61, 67);
            ccSeOnNote(246, 50);
        case 27:
        case 42:
        case 58:
        case 82:
        case 89:
        case 104:
        case 110:
        case 120:
        case 131:
        case 137:
        case 142:
        case 148:
        case 155:
        case 167:
            ccSeOn(68);
            break;
        case 179:
            ccSeOn(254);
            break;
        case 220:
            ccSeOn(56);
            break;
        case 245:
        case 258:
        case 266:
        case 275:
        case 278:
        case 283:
        case 293:
            ccSeOnNote(35, 53);
            ccSeOnNote(56, 55);
            break;
        }

        if (m_bossEff && !m_bossEff->m_bEnabled) {
            ((EVENTAREAB0*)worldman->eventmap)->FloorOnOff(1);
            m_bossEff = 0;
            EndStageEffect(m_stageEff, 0x64000000, 15);
            actCount = 0;
            actProccess++;
        }
        break;
    case 5: {
        ccBoss08Eye* eye;
        int i;

        eye = GetEyeTbl();
        for (i = 0; i < 16; i++) {
            eye[i].OnDraw();
            eye[i].transparency = 1.0f;
            eye[i].setTransparency = 1.0f;
        }

        sceVu0CopyVector(pos, m_oldPos);
        OnBodyHit();
        ZERO_VECTOR(dirc);
        bossCam->SetMode(6, 0.0f, 0, 0);

        UnlockPlayer();
        EntryEyeTargets(this);
        ShowCommandTarget(this);
        if (_g_bossEffManager) {
            _g_bossEffManager->OffCinemaMode();
        }
        OffPauseSlave();

        ChangeNextPattern();
        break;
    }
    }
}
#endif

void ccBoss08_c::OnThinkSlaveAttack()
{
    ccBoss08KillerEye* eye;
    int bFind;
    int slaveType;
    bFind = 0;
    slaveType = GetAttackSlave();

    switch (actProccess) {
    case 0:

        OnPauseSlave();

        if (GetSlaveAttackMode() == 1) {
            if (checkPartyAnnihilation() || compulsionGameOver) {
                ExecPattern(2, -1, 0, 0);
            }
            else {
                actProccess++;
            }
        }
        break;
    case 1:

        eye = m_killerEyeTbl;

        if (slaveType == -1) {
            int types[3] = { 45, 47, 46 };
            slaveType = types[abs(ccRand() % 3)];
        }

        for (int i = 0; i < 3; i++) {
#ifdef VERSION_US
            if (!eye->CheckExit()) {
#else
            if (ccCheckTarget(eye) && !eye->condition.dead) {
#endif
                int id = eye->base->id;
                if (id == slaveType) {
                    eye->Attack();
                    bFind = 1;
                    break;
                }
            }
            eye++;
        }

        if (bFind) {
            actProccess++;
        }
        else {
            OffPauseSlave();
            ChangeNextPattern();
        }
        break;
    case 2:

        if (GetSlaveAttackMode() == 1) {
            OffPauseSlave();
            ChangeNextPattern();
        }
        break;
    }
}

void ccBoss08_c::OnThinkWander()
{
    int count = actCount++;

#ifdef VERSION_US
    if (count >= 150) {
        moveSpd = 0.0f;
        ChangeNextPattern();
    }
#else
    float d;

    moveSpd = 15.0f;
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
    }

    if (checkPartyAnnihilation() || compulsionGameOver) {
        ExecPattern(2, -1, 0, 0);
        return;
    }

    if (centerDist > 1000.0f) {
        d = 1.5707964f + centerDirc - 0.17453294f;
    }
    else if (centerDist < 500.0f) {
        d = 1.5707964f + centerDirc + 1.5707964f * (1.0f - centerDist / 1000.0f);
    }
#endif
    else {
#ifdef VERSION_US
        if (!IsValidArea(pos)) {
            moveDirc = centerDirc;
        }
        else if (count % 80 == 0) {
            moveDirc = ccRandF(3.1415927f);
        }
        moveSpd = 30.0f;
#else
        d = 1.5707964f + centerDirc;
#endif
    }

#ifdef VERSION_US
    dirc[2] = moveDirc;
#else
    // The wrap adjusts moveDirc, not d
    if (d > 3.1415927f) {
        moveDirc -= 6.2831855f;
    }
    else if (d < -3.1415927f) {
        moveDirc += 6.2831855f;
    }

    ccSetDirc(&dirc[2], d, 0x100);
    moveDirc = dirc[2];

    if (count >= 300) {
        ChangeNextPattern();
    }
#endif
}

// Charge and fire reflecting lasers.
#endif

#ifdef VERSION_JP
void ccBoss08_c::OnThinkLaser()
{
    switch (actProccess) {
    case 0: {
        if (stop || condition.hold) {
            return;
        }
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 3000);
        LockPlayer(0);
        EraseCmndTarget();

        sceVu0FVECTOR genPos;
        ccParticleForceFieldParam* ff;

        sceVu0ApplyMatrix(genPos, anm->lwMatrix, dmyEye->pos);

        ff = g_energyChargeForceField;
        m_genEnergy = new ccParticleGenerator(&g_energyChargeGenerator[2], &ff[2], &ff[5], 0, 0);
        sceVu0CopyVector(m_genEnergy->pos, genPos);
        m_genEnergy->distSW = 0;
        startParticleGenerator(m_genEnergy);

        actProccess++;

        break;
    }
    case 1:
        if (actCount++ == 60) {
            m_genEnergy->ParticleKill();
            scFadeDef->EntryFlash(10, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            OffDraw();

            actProccess++;
        }
        break;
    case 2: {
        ccBossBlur* blur;
        int tpNum;
        ccChar* tpCharTbl[16];
        sceVu0FVECTOR sp;
        sceVu0FVECTOR ep;
        sceVu0FVECTOR eyeCenter;
        int id;
        ccChar* ch;
        ccIBossEff** effTbl;
        int aliveNum;
        int laserNum;

        tpNum = 0;

        sceVu0ApplyMatrix(eyeCenter, anm->lwMatrix, dmyEye->pos);

        effTbl = m_effLaser;
        aliveNum = 0;
        {
            int i;
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ch && !ch->condition.dead) {
                    aliveNum++;
                }
            }
        }

        laserNum = 16 / aliveNum;

        memset(effTbl, 0, sizeof(m_effLaser));

        sceVu0CopyVector(sp, eyeCenter);
        int i;
        int k;
        for (i = 0; i < 3; i++) {
            ch = ccPartyManager.GetMemberChar(i);
            if (ch && !ch->condition.dead) {
                for (k = 0; k < laserNum; k++) {
                    CalcLaserTurningPoints(tpCharTbl, &tpNum);

                    sceVu0CopyVector(ep, ch->pos);

                    id = ccBossEffRefrectionLaserCreate(sp, ep, tpCharTbl, tpNum, _RefrectLaserCB);
                    *effTbl = ccGetBossEffAdrs(id);
                    effTbl++;
                }
            }
        }

        actProccess++;

        break;
    }
    case 3: {
        int allEnd;
        ccIBossEff** tbl;
        int i;
        allEnd = 1;
        tbl = m_effLaser;
        for (i = 0; i < 16; i++) {
            if (*tbl && (*tbl)->m_bEnabled) {
                allEnd = 0;
            }
            else {
                *tbl = 0;
            }
            tbl++;
        }

        if (allEnd) {
            for (i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ch->EntryAffect(targetChar, 1, 0, 0, 0);
                }
            }

            OnDraw();
            EndStageEffect(m_stageEff, 0x64000000, 15);
            UnlockPlayer();
            EntryCmndTarget();
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
        }
        break;
    }
    }
}
#elif defined(VERSION_US)
void ccBoss08_c::OnThinkLaser()
{
    int count;
    count = actCount++;

    switch (actProccess) {
    case 0:
        if (checkPartyAnnihilation() || compulsionGameOver) {
            ExecPattern(2, -1, 0, 0);
            return;
        }

        targetChar = SelectTarget(0, 999999.0f);
        CalcTargetInfo();

        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 3000);
        LockPlayer(0);

        EraseEyeTargets(this);
        EraseCmndTarget();

        OnPauseSlave();

        actCount = 0;
        actProccess++;

        break;
    case 1:

        if (count <= 60) {
            float t;
            ccBoss08Eye* eye;
            int i;
            eye = GetEyeTbl();
            for (i = 0; i < 16; i++) {
                t = eye[i].GetTransparency();
                t -= 0.016666668f;
                if (t < 0.0f) {
                    t = 0.0f;
                }
                eye[i].transparency = t;
                eye[i].setTransparency = t;
            }

            if (count == 60) {
                sceVu0FVECTOR cp;
                sceVu0FVECTOR vp;
                SetupRefrectLaserPos();

                sceVu0ApplyMatrix(vp, anm->lwMatrix, dmyEye->pos);
                GetOffsetPos(cp, targetPos, targetDirc, 3000.0f, 1500.0f);
                bossCam->SetMode(5, 0.0f, 0, 0);
                bossCam->SetFreeCamPosView(cp, vp);

                dirc[2] = targetDirc;

                actProccess++;
                actCount = 0;
            }
        }

        break;
    case 2:

        if (count <= 60) {
            float t;
            ccBoss08Eye* eye;
            int i;
            eye = GetEyeTbl();
            for (i = 0; i < 16; i++) {
                t = eye[i].GetTransparency();
                t += 0.016666668f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                eye[i].transparency = t;
                eye[i].setTransparency = t;
            }

            if (count == 60) {
                actProccess++;
                actCount = 0;
            }
        }

        break;
    case 3: {
        sceVu0FVECTOR genPos;
        ccParticleForceFieldParam* ff;

        sceVu0ApplyMatrix(genPos, anm->lwMatrix, dmyEye->pos);

        ff = g_energyChargeForceField;
        m_genEnergy = new ccParticleGenerator(&g_energyChargeGenerator[2], &ff[2], &ff[5], 0, 0);
        sceVu0CopyVector(m_genEnergy->pos, genPos);
        m_genEnergy->distSW = 0;
        startParticleGenerator(m_genEnergy);

        actCount = 0;
        actProccess++;

        break;
    }
#pragma stale_hascall(0, 0, 0, 0, 1, 0, 1)
    case 4:
        if (count == 60) {
            m_genEnergy->ParticleKill();
            scFadeDef->EntryFlash(10, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            OffDraw();

            actProccess++;
        }
        break;
    case 5: {
        ccBossBlur* blur;
        int tpNum;
        ccChar* tpCharTbl[16];
        sceVu0FVECTOR sp;
        sceVu0FVECTOR ep;
        sceVu0FVECTOR eyeCenter;
        int id;
        ccChar* ch;
        ccIBossEff** effTbl;
        int aliveNum;
        int laserNum;

        tpNum = 0;

        sceVu0ApplyMatrix(eyeCenter, anm->lwMatrix, dmyEye->pos);

        effTbl = m_effLaser;
        aliveNum = 0;
        {
            int i;
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ch && !ch->condition.dead) {
                    aliveNum++;
                }
            }
        }

        laserNum = 16 / aliveNum;

        memset(effTbl, 0, sizeof(m_effLaser));

        sceVu0CopyVector(sp, eyeCenter);
        int i;
        int k;
        for (i = 0; i < 3; i++) {
            ch = ccPartyManager.GetMemberChar(i);
            if (ch && !ch->condition.dead) {
                for (k = 0; k < laserNum; k++) {
                    CalcLaserTurningPoints(tpCharTbl, &tpNum);

                    sceVu0CopyVector(ep, ch->pos);

                    id = ccBossEffRefrectionLaserCreate(sp, ep, tpCharTbl, tpNum, _RefrectLaserCB);
                    *effTbl = ccGetBossEffAdrs(id);
                    effTbl++;
                }
            }
        }

        actProccess++;

        break;
    }
    case 6: {
        int allEnd;
        ccIBossEff** tbl;
        int i;
        allEnd = 1;
        tbl = m_effLaser;
        for (i = 0; i < 16; i++) {
            if (*tbl && (*tbl)->m_bEnabled) {
                allEnd = 0;
            }
            else {
                *tbl = 0;
            }
            tbl++;
        }

        if (allEnd) {
            ccBossSkillDamage(this, targetPos, 58);

            ResetRefrectLaserPos();

            OnDraw();
            EndStageEffect(m_stageEff, 0x64000000, 15);
            UnlockPlayer();
            bossCam->SetMode(6, 0.0f, 0, 0);

            EntryEyeTargets(this);
            EntryCmndTarget();

            OffPauseSlave();

            ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
        }
        break;
    }
    }
}
#else
void ccBoss08_c::OnThinkLaser()
{
    int count;
    sceVu0FVECTOR cp;
    sceVu0FVECTOR vp;
    count = actCount++;

    switch (actProccess) {
    case 0:
        if (checkPartyAnnihilation() || compulsionGameOver) {
            ExecPattern(2, -1, 0, 0);
            return;
        }

        targetChar = SelectTarget(0, 999999.0f);
        CalcTargetInfo();

        m_stageEff = BeginStageEffect(0x80000000, 15, 3000, 3000);
        LockPlayer(0);

        EraseEyeTargets(this);
        HideCommandTarget(this);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(58);
        }

        sceVu0CopyVector(actPos, pos);
        OnPauseSlave();

        {
            float d;

            d = ccGetDirc(targetPosP, centerPosP);
            sceVu0CopyVector(vp, targetPos);
            vp[2] += 200.0f;
            GetOffsetPos(cp, targetPos, d, 1000.0f, 50.0f);
            bossCam->SetMode(5, 0.0f, 0, 0);
            bossCam->SetFreeCamPosView(cp, vp);
        }

        actCount = 0;
        actProccess++;

        break;
    case 1:
        if (count == 0) {
            ccBoss08Eye* eye;
            ccBoss08KillerEye* killer;

            // Vanishes with every eye and reappears beyond the target
            SetTransparencyOf(this, 0.0f);
            eye = GetEyeTbl();
            for (int i = 0; i < 16; i++) {
                eye[i].transparency = 0.0f;
                eye[i].setTransparency = 0.0f;
            }
            killer = GetKillerEyeTbl();
            for (int i = 0; i < 3; i++) {
                killer[i].OffDraw();
            }

            GetOffsetPos(pos, targetPos, ccGetDirc(centerPosP, targetPosP), 1000.0f, 0.0f);
            ccTransPosW2P(posP, pos);
            CalcTargetInfo();
            SetupRefrectLaserPos(50.0f, 90);
        }
        else if (count <= 30) {
            float t;
            ccBoss08Eye* eye;
            int i;

            if (count == 15) {
                ((EVENTAREAB0*)worldman->eventmap)->FloorOnOff(0);
            }
            else if (count == 30) {
                ccSeOn(229);
            }

            eye = GetEyeTbl();
            for (i = 0; i < 16; i++) {
                t = eye[i].GetTransparency();
                t += 0.033333335f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                eye[i].transparency = t;
                eye[i].setTransparency = t;
            }
        }
        else if (count <= 120) {
            float t;

            if (count == 60) {
                sceVu0CopyVector(vp, targetPos);
                vp[2] += 300.0f;
                GetOffsetPos(cp, targetPos, targetDirc, 3000.0f, 1000.0f);
                bossCam->SetFreeCamPosView(cp, vp);
            }

            MoveToRefrectLaserPos();
            if (count >= 90) {
                t = GetTransparency();
                t += 0.033333335f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                SetTransparencyOf(this, t);
                dirc[2] = targetDirc;
            }
        }
        else if (count == 121) {
            actCount = 0;
            actProccess++;
        }

        break;
    case 2: {
        sceVu0FVECTOR genPos;
        ccParticleForceFieldParam* ff;

        sceVu0ApplyMatrix(genPos, anm->lwMatrix, dmyEye->pos);

        ff = g_energyChargeForceField;
        m_genEnergy = new ccParticleGenerator(&g_energyChargeGenerator[2], &ff[2], &ff[5], 0, 0);
        sceVu0CopyVector(m_genEnergy->pos, genPos);
        m_genEnergy->distSW = 0;
        startParticleGenerator(m_genEnergy);
        ccSeOnNote(246, 65);

        actCount = 0;
        actProccess++;

        break;
    }
    case 3:
        if (count == 60) {
            m_genEnergy->ParticleKill();
            scFadeDef->EntryFlash(10, 0x80E0FFFF, 0.0f, 0.0f, LAYER_W, LAYER_H);
            OffDraw();

            actProccess++;
        }
        break;
    case 4: {
        ccBossBlur* blur;
        int tpNum;
        ccChar* tpCharTbl[16];
        sceVu0FVECTOR sp;
        sceVu0FVECTOR ep;
        sceVu0FVECTOR eyeCenter;
        int id;
        ccChar* ch;
        ccIBossEff** effTbl;
        int aliveNum;
        int laserNum;

        tpNum = 0;

        sceVu0ApplyMatrix(eyeCenter, anm->lwMatrix, dmyEye->pos);
        ccSeOn(61);

        effTbl = m_effLaser;
        aliveNum = 0;
        {
            int i;
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ch && !ch->condition.dead) {
                    aliveNum++;
                }
            }
        }

        laserNum = 16 / aliveNum;

        memset(effTbl, 0, sizeof(m_effLaser));

        sceVu0CopyVector(sp, eyeCenter);
        int i;
        int k;
        for (i = 0; i < 3; i++) {
            ch = ccPartyManager.GetMemberChar(i);
            if (ch && !ch->condition.dead) {
                for (k = 0; k < laserNum; k++) {
                    CalcLaserTurningPoints(tpCharTbl, &tpNum);

                    sceVu0CopyVector(ep, ch->pos);

                    id = ccBossEffRefrectionLaserCreate(sp, ep, tpCharTbl, tpNum, _RefrectLaserCB);
                    *effTbl = ccGetBossEffAdrs(id);
                    effTbl++;
                }
            }
        }

        actProccess++;

        break;
    }
    case 5: {
        int allEnd;
        ccIBossEff** tbl;
        int i;

        switch (count) {
        case 72:
        case 79:
        case 92:
        case 103:
        case 117:
            ccSeOnNote(61, 70);
            break;
        }

        allEnd = 1;
        tbl = m_effLaser;
        for (i = 0; i < 16; i++) {
            if (*tbl && (*tbl)->m_bEnabled) {
                allEnd = 0;
            }
            else {
                *tbl = 0;
            }
            tbl++;
        }

        if (allEnd) {
            ccBossSkillDamage(this, targetPos, 58);
            EndStageEffect(m_stageEff, 0x64000000, 15);
            ((EVENTAREAB0*)worldman->eventmap)->FloorOnOff(1);

            actCount = 0;
            actProccess++;
        }
        break;
    }
    case 6:
        if (count == 15) {
            ccBoss08KillerEye* killer;
            int i;

            killer = GetKillerEyeTbl();
            for (i = 0; i < 3; i++) {
                killer[i].OnDraw();
            }

            ResetRefrectLaserPos();
            sceVu0CopyVector(pos, actPos);

            OnDraw();
            UnlockPlayer();
            bossCam->SetMode(6, 0.0f, 0, 0);

            EntryEyeTargets(this);
            ShowCommandTarget(this);

            OffPauseSlave();
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }

            ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
        }
        break;
    }
}
#endif

void ccBoss08_c::ChangeAction(short n, short forbid, int af)
{
    int chg;
    ccBoss08Eye* eye;
    int i;
    chg = 0;

    switch (forbid) {
    case 0:
        if (!actForbid) {
            chg = 1;
        }
        break;
    case 1:
        actForbid = 0;
        chg = 1;
        break;
    case 2:
        actForbid = forbid;
        chg = 1;
        break;
    case 3:
        actForbid = forbid;
        chg = 1;
        break;
    }

    if (chg) {
        actNum = n;
        actProccess = 0;
        actCount = 0;

#ifdef VERSION_JP
        eye = static_cast<ccBoss08Eye*>(slaveCtrl[0]);
#else
        eye = GetEyeTbl();
#endif
        for (i = 0; i < 16; i++) {
            eye->Order(n);
            eye++;
        }
        if (af && actAnmTbl[actNum]) {
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(actAnmTbl[actNum], 0), 0);
            if (!epitaph && actNum == BOSS_ACT_EPITAPH) {
                epitaph = 1;
            }
        }
    }
}

void ccBoss08_c::Slave()
{
#ifdef VERSION_JP
    ccBoss08Eye* tbl = static_cast<ccBoss08Eye*>(slaveCtrl[0]);
#else
    ccBoss08Eye* tbl = GetEyeTbl();
#endif
    int m = 16;

#ifndef VERSION_JP
    while (m--) {
        tbl->targetDirc = targetDirc;
        tbl->targetDist = targetDist;
        tbl->targetChar = targetChar;
        tbl->Main();
        tbl++;
    }

    m = 3;
    ccBoss08KillerEye* eye = m_killerEyeTbl;
#endif
    while (m--) {
#ifdef VERSION_JP
        tbl->Main();
        tbl++;
#else
        eye->Main();
        eye++;
#endif
    }
}

// Spawn 16 eyes on a shell around the boss.
void ccBoss08_c::SetupSlave()
{
    ccBoss08Eye* eye;
    int i;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;
    float dircY;
    float len;

    ccTransPosW2P(posP, pos);

    eye = new ccBoss08Eye[16];
    slaveCtrl[0] = eye;
    slaveNum[0] = 16;

    for (i = 0; i < 16; i++) {
        eye->SetMaster(this, i);
        eye->OffExit();
        eye->Order(0);

        sceVu0UnitMatrix(mat);
        ZERO_VECTOR(offset);
        len = ccRandF(1000.0f);
#ifdef VERSION_JP
        offset[0] = fabs(len) + 1000.0;
#elif defined(VERSION_US)
        offset[0] = fabs(len) + 2000.0;
#else
        offset[0] = fabs(len) + 4500.0;
#endif

        dircY = ccRandF(3.1415927f);
        if (dircY < 0.5235988f) {
            dircY = 0.5235988f;
        }
        else if (dircY > 2.617994f) {
            dircY = 2.617994f;
        }

        sceVu0RotMatrixY(mat, mat, -dircY);
        sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
        sceVu0ApplyMatrix(offset, mat, offset);

        sceVu0CopyVector(eye->m_posB, offset);
        ccTransPosW2P(eye->m_posBP, eye->m_posB);

        eye++;
    }
}

#ifndef VERSION_JP
void ccBoss08_c::EntryKiller(int n)
{
    ccBoss08KillerEye* eye;
    int alivedNum;
    int i;
    eye = m_killerEyeTbl;

    for (i = 0; i < 3; i++) {
        if (eye->CheckExit()) {
            eye->Generate();
        }
        eye++;
    }
}

static char* boss08EyeAnmTbl[15] = { "ANM_ex8nut6", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

// Rings of 3, 5 and 8 eyes around the target
#ifdef VERSION_US
void ccBoss08_c::CalcTeraLaserPos()
{
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR tposP;
    sceVu0FVECTOR p;
    sceVu0FVECTOR offset;
    sceVu0FMATRIX mat;

    ccBoss08Eye* eye = GetEyeTbl();
    float RT[3] = { 1000.0f, 1500.0f, 2000.0f };
    float HD[4] = { 1000.0f, 750.0f, 500.0f, 250.0f };
    float rot;
    int i;
    sceVu0CopyVector(tpos, targetPos);
    ccTransPosW2P(tposP, tpos);

    rot = 0.0f;
    for (int i = 0; i < 3; i++) {
        ZERO_VECTOR(offset);
        sceVu0UnitMatrix(mat);
        offset[0] = RT[0];
        offset[2] = HD[1];
        sceVu0RotMatrixZ(mat, mat, rot);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(p, tposP, offset);

        ccTransPosP2W(p, p);
        sceVu0CopyVector(eye[i].pos, p);

        rot += 2.0943952f;
        if (rot > 3.1415927f) {
            rot -= 6.2831855f;
        }
    }

    rot = 0.0f;
    for (int i = 3; i < 8; i++) {
        ZERO_VECTOR(offset);
        sceVu0UnitMatrix(mat);
        offset[0] = RT[1];
        offset[2] = HD[2];
        sceVu0RotMatrixZ(mat, mat, rot);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(p, tposP, offset);

        ccTransPosP2W(p, p);
        sceVu0CopyVector(eye[i].pos, p);

        rot += 1.2566371f;
        if (rot > 3.1415927f) {
            rot -= 6.2831855f;
        }
    }

    sceVu0CopyVector(p, tpos);
    rot = 0.0f;
    for (i = 8; i < 16; i++) {
        ZERO_VECTOR(offset);
        sceVu0UnitMatrix(mat);
        offset[0] = RT[2];
        offset[2] = HD[3];
        sceVu0RotMatrixZ(mat, mat, rot);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(p, tposP, offset);

        ccTransPosP2W(p, p);
        sceVu0CopyVector(eye[i].pos, p);

        rot += 0.7853982f;
        if (rot > 3.1415927f) {
            rot -= 6.2831855f;
        }
    }
}
#else
void ccBoss08_c::MoveToRefrectLaserPos()
{
    // Each eye flies from m_refStartPos toward m_refLaserPos at a decaying speed
    sceVu0FVECTOR v;
    sceVu0FMATRIX m;
    sceVu0FVECTOR d;
    sceVu0FVECTOR spP;
    sceVu0FVECTOR epP;
    ccBoss08Eye* eye = GetEyeTbl();
    int i;

    for (i = 0; i < 16; i++) {
        if (eye[i].m_actSpeed > 0.0f) {
            eye[i].m_actSpeed += eye[i].m_actAccel;
            if (eye[i].m_actSpeed < 0.0f) {
                eye[i].m_actSpeed = 0.0f;
            }

            ccTransPosW2P(spP, eye[i].m_refStartPos);
            ccTransPosW2P(epP, eye[i].m_refLaserPos);
            ZERO_VECTOR(d);
            d[0] = atan2f(spP[2] - epP[2], ccGetDist(spP, epP));
            d[2] = ccGetDirc(spP, epP);

            ZERO_VECTOR(v);
            v[0] = eye[i].m_actSpeed;
            sceVu0UnitMatrix(m);
            sceVu0RotMatrixY(m, m, d[0]);
            sceVu0RotMatrixZ(m, m, d[2]);
            sceVu0RotMatrixZ(m, m, -1.5707964f);
            sceVu0ApplyMatrix(v, m, v);
            sceVu0AddVector(eye[i].posP, eye[i].posP, v);
            ccTransPosP2W(eye[i].pos, eye[i].posP);
        }
    }
}
#endif

// Rings of 3, 5 and 8 facing away; actPos keeps old positions
#ifdef VERSION_US
void ccBoss08_c::SetupRefrectLaserPos()
#else
// The eyes gather behind the target and fly out to the rings in time frames, starting at spd
void ccBoss08_c::SetupRefrectLaserPos(float v0, int count)
#endif
{
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR tposP;
    sceVu0FVECTOR p;
    sceVu0FVECTOR offset;
    sceVu0FMATRIX mat;

    ccBoss08Eye* eye = GetEyeTbl();
    float RT[3] = { 1000.0f, 1500.0f, 2000.0f };
    float HD[4] = { 1000.0f, 2000.0f, 1000.0f, 250.0f };
    float rot;
    float BR;
    int i;

    for (int i = 0; i < 16; i++) {
        sceVu0CopyVector(eye[i].actPos, eye[i].pos);
    }

    sceVu0CopyVector(tpos, targetPos);
    ccTransPosW2P(tposP, tpos);

    BR = targetDirc - 3.1415927f;
    if (BR < -3.1415927f) {
        BR += 6.2831855f;
    }

    rot = BR - 1.5707964f;
    if (rot < -3.1415927f) {
        rot += 6.2831855f;
    }
    for (int i = 0; i < 3; i++) {
        ZERO_VECTOR(offset);
        sceVu0UnitMatrix(mat);
        offset[0] = RT[0];
        offset[2] = HD[1];
        sceVu0RotMatrixZ(mat, mat, rot);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(p, tposP, offset);

        ccTransPosP2W(p, p);
#ifdef VERSION_US
        sceVu0CopyVector(eye[i].pos, p);
#else
        sceVu0CopyVector(eye[i].m_refLaserPos, p);
#endif

        rot += 1.5707964f;
        if (rot > 3.1415927f) {
            rot -= 6.2831855f;
        }
    }

    rot = BR - 1.5707964f;
    if (rot < -3.1415927f) {
        rot += 6.2831855f;
    }
    for (int i = 3; i < 8; i++) {
        ZERO_VECTOR(offset);
        sceVu0UnitMatrix(mat);
        offset[0] = RT[1];
        offset[2] = HD[2];
        sceVu0RotMatrixZ(mat, mat, rot);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(p, tposP, offset);

        ccTransPosP2W(p, p);
#ifdef VERSION_US
        sceVu0CopyVector(eye[i].pos, p);
#else
        sceVu0CopyVector(eye[i].m_refLaserPos, p);
#endif

        rot += 0.7853982f;
        if (rot > 3.1415927f) {
            rot -= 6.2831855f;
        }
    }

    sceVu0CopyVector(p, tpos);
    rot = BR - 1.5707964f;
    if (rot < -3.1415927f) {
        rot += 6.2831855f;
    }
    for (i = 8; i < 16; i++) {
        ZERO_VECTOR(offset);
        sceVu0UnitMatrix(mat);
        offset[0] = RT[2];
        offset[2] = HD[3];
        sceVu0RotMatrixZ(mat, mat, rot);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(p, tposP, offset);

        ccTransPosP2W(p, p);
#ifdef VERSION_US
        sceVu0CopyVector(eye[i].pos, p);
#else
        sceVu0CopyVector(eye[i].m_refLaserPos, p);
#endif

        rot += 0.44879895f;
        if (rot > 3.1415927f) {
            rot -= 6.2831855f;
        }
    }

#ifndef VERSION_US
    {
        sceVu0FVECTOR sp;
        sceVu0FVECTOR epP;
        float time;
        float s;

        GetOffsetPos(sp, targetPos, targetDirc, -1500.0f, 200.0f);
        for (int i = 0; i < 16; i++) {
            sceVu0CopyVector(eye[i].pos, sp);
            ccTransPosW2P(eye[i].posP, sp);
            sceVu0CopyVector(eye[i].m_refStartPos, sp);
        }

        // Constant acceleration that covers the distance in time frames
        time = count;
        for (int i = 0; i < 16; i++) {
            ccTransPosW2P(epP, eye[i].m_refLaserPos);
            s = ccGetDist3D(epP, eye[i].posP);
            eye[i].m_actSpeed = v0;
            eye[i].m_actAccel = 2.0f * ((s - v0 * time) / (time * time));
        }
    }
#endif
}

// Retail bug: eye never advances, so only the first is reset
void ccBoss08_c::ResetRefrectLaserPos()
{
    ccBoss08Eye* eye = GetEyeTbl();
    int i;
    for (i = 0; i < 16; i++) {
        sceVu0CopyVector(eye->pos, eye->actPos);
    }
}

// Picks three to five distinct eyes as bounce points
#endif
void ccBoss08_c::CalcLaserTurningPoints(ccChar** chTbl, int* ptNum)
{
    int num;
    ccBoss08Eye* eye;
    int index;
    int indexTbl[16];
#ifdef VERSION_JP
    eye = static_cast<ccBoss08Eye*>(slaveCtrl[0]);
#else
    eye = GetEyeTbl();
#endif

    num = abs(ccRand()) % 3 + 3;
    *ptNum = num;

    memset(indexTbl, 0, sizeof(indexTbl));

    while (num--) {
        index = abs(ccRand() % 16);
        if (indexTbl[index]) {
            for (index = 0; index < 16; index++) {
                if (!indexTbl[index]) {
                    break;
                }
            }
        }
        indexTbl[index] = 1;
        *chTbl = &eye[index];

        chTbl++;
    }
}

ccBoss08Eye::ccBoss08Eye()
{
    int i;
    SetBaseParam(ccGetBossParam(9), &param);

    actAnmTbl = boss08EyeAnmTbl;

    OffExit();

    OnDraw();

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);

#ifdef VERSION_PAL
    ccsc = ccStream::GetCCSAdrs("x81" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("x81");
#endif

    anm = new ccAnm;
    ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);

    ZERO_VECTOR(pos);
    ccTransPosW2P(posP, pos);
    ZERO_VECTOR(m_posB);
    ZERO_VECTOR(m_posBP);
    ZERO_VECTOR(m_moveVectorB);
    m_moveSpdB = 0.0f;
    m_moveDircB = 0.0f;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    m_colorBlend = 0.0f;
#endif

    ZERO_VECTOR(m_rotDirc);
    for (i = 0; i < 3; i++) {
        m_rotDirc[i] = ccRandF(0.017453292f);
    }
}

ccBoss08Eye::~ccBoss08Eye()
{
    delete anm;
}

void ccBoss08Eye::Main()
{
    targetChar = master->targetChar;

    ccBoss::Main();
}

void ccBoss08Eye::Move()
{
    float spd;
#ifdef VERSION_JP
    CalcMasterCoord();
#else
    if (!CheckActNum()) {
        CalcMasterCoord();
    }
#endif

    ccTransPosW2P(posP, pos);

    if (moveSpd != 0.0f) {
#ifdef VERSION_PAL
        spd = 1.2f * moveSpd;
#else
        spd = moveSpd;
#endif
        posP[0] += spd * sinf(moveDirc);
        posP[1] -= spd * cosf(moveDirc);
    }

    sceVu0AddVector(posP, posP, moveVector);

    ccTransPosP2W(pos, posP);

    bodyHit.SetHitSW(bodyHitSW);
    if (bodyHitSW) {
        sceVu0CopyVector(bodyHit.pos, pos);
        if (bodyHit.CollisionDetection()) {
            sceVu0AddVector(pos, pos, bodyHit.offset);
            sceVu0AddVector(posP, posP, bodyHit.offset);
            sceVu0CopyVector(bodyHit.pos, pos);
        }
    }
}

void ccBoss08Eye::PreDrawAnm()
{
    if (m_colorBlend) {
        ccDrawEnv::active->SetFogBlend(m_colorBlend, 0xFFFFFF);
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotXYZ(pos, dirc);

        m_colorBlend -= 3.3333333f;
        if (m_colorBlend < 0.0f) {
            m_colorBlend = 0.0f;
        }
    }
    else {
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotXYZ(pos, dirc);
    }
}

void ccBoss08Eye::Think()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
        OnThinkNeutral();
        break;
    case BOSS_ACT_ATK0:

        OnThinkLaser();
        break;
#ifndef VERSION_JP
    case BOSS_ACT_ATK2:

        OnThinkTeraLaser();
        break;
#endif
    default:

        ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
        break;
    }
}

void ccBoss08Eye::OnThinkNeutral()
{
    sceVu0FVECTOR tposP;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;
#ifdef VERSION_JP
    if (ccCheckTarget(targetChar)) {
        sceVu0CopyVector(tposP, targetChar->posP);
        ZERO_VECTOR(dirc);
        dirc[0] = atan2f(posP[2] - tposP[2], ccGetDist(posP, tposP));
        dirc[2] = ccGetDirc(posP, tposP);
    }
#else
    sceVu0CopyVector(tposP, master->posP);
    ZERO_VECTOR(dirc);
    dirc[0] = atan2f(posP[2] - tposP[2], ccGetDist(posP, tposP));
    dirc[2] = ccGetDirc(posP, tposP);
#endif

    sceVu0CopyVector(offset, m_posB);
    sceVu0UnitMatrix(mat);
    sceVu0TransMatrix(mat, mat, offset);
    sceVu0RotMatrixX(mat, mat, m_rotDirc[0]);
    sceVu0RotMatrixY(mat, mat, m_rotDirc[1]);
    sceVu0RotMatrixZ(mat, mat, m_rotDirc[2]);
    ZERO_VECTOR(offset);
    sceVu0ApplyMatrix(m_posB, mat, offset);
}

#ifndef VERSION_JP
void ccBoss08Eye::OnThinkTeraLaser()
{
    sceVu0FVECTOR tposP;

    ccTransPosW2P(tposP, targetPos);
    ZERO_VECTOR(dirc);
    dirc[0] = atan2f(posP[2] - tposP[2], ccGetDist(posP, tposP));
    dirc[2] = ccGetDirc(posP, tposP);
}
#endif

void ccBoss08Eye::OnThinkLaser()
{
    sceVu0FVECTOR tposP;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccChar* ch = master->targetChar;
    sceVu0CopyVector(tposP, ch->posP);
#else
    sceVu0CopyVector(tposP, master->posP);
#endif
    ZERO_VECTOR(dirc);
    dirc[0] = atan2f(posP[2] - tposP[2], ccGetDist(posP, tposP));
    dirc[2] = ccGetDirc(posP, tposP);

    ZERO_VECTOR(m_moveVectorB);
    m_moveSpdB = 0.0f;
}

void ccBoss08Eye::Order(int cmd)
{
#ifdef VERSION_JP
    if (cmd < 4) {
        ChangeAction(cmd, 3, 0);
    }
#else
    if (cmd != 23) {
        ChangeAction(cmd, 3, 0);
    }
#endif
    else {
#ifdef VERSION_JP
        switch (cmd) {
        case 5:
            m_colorBlend = 100.0f;
            break;
        }
#else
        m_colorBlend = 100.0f;
#endif
    }
}

// Follow the eye point plus this eye's drift.
void ccBoss08Eye::CalcMasterCoord()
{
    sceVu0FVECTOR mposP;
    ccBoss08_c* parent = (ccBoss08_c*)master;
    float spd;

    if (m_moveSpdB != 0.0f) {
#ifdef VERSION_PAL
        spd = 1.2f * m_moveSpdB;
#else
        spd = m_moveSpdB;
#endif
        m_posB[0] += spd * sinf(m_moveDircB);
        m_posB[1] -= spd * cosf(m_moveDircB);
    }

    sceVu0AddVector(m_posB, m_posB, m_moveVectorB);

    sceVu0ApplyMatrix(mposP, parent->anm->lwMatrix, parent->dmyEye->pos);
    ccTransPosW2P(mposP, mposP);
    sceVu0AddVector(posP, mposP, m_posB);
    ccTransPosP2W(pos, posP);
}

#ifndef VERSION_JP
#ifdef VERSION_US
static int boss08KillerEyeActTbl[4] = { 2, 240, 17, -1 };
static int boss08DownnerEyeActTbl[4] = { 2, 480, 17, -1 };
static int boss08RipsEyeActTbl[4] = { 2, 960, 17, -1 };
#else
// Each eye wanders (action 7) before attacking
static int boss08KillerEyeActTbl[6] = { 2, 30, 7, 240, 17, -1 };
static int boss08DownnerEyeActTbl[6] = { 2, 30, 7, 480, 17, -1 };
static int boss08RipsEyeActTbl[6] = { 2, 30, 7, 960, 17, -1 };
#endif

ccBoss08KillerEye::ccBoss08KillerEye()
{
    SetBaseParam(ccGetBossParam(9), &param);

    actAnmTbl = boss08KillerEyeAnmTbl;

    OnExit();

    ((ccChar*)plw.pw)->GetPos(pos);
    ((ccChar*)plw.pw)->GetDirc(dirc);
    pos[1] -= 500.0f;

    sceVu0CopyVector(bodyHit.pos, pos);
#ifdef VERSION_US
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
#else
    bodyHit.radius = 100.0f;
    bodyHit.height = 200.0f;
#endif
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);

#ifdef VERSION_PAL
    ccsc = ccStream::GetCCSAdrs("x81" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("x81");
#endif

    anm = new ccAnm;

    anm->SetAnm(ccsc, actAnmTbl[0], 0);

    InitAfterImage(anm, 64);
    SetBlendTypeAfterImage(1);
    {
        ENTRYAFTERIMAGE_T& t = m_eai;
        t.color = -1;
    }
    m_pauseFlag = 0;
}

ccBoss08KillerEye::~ccBoss08KillerEye()
{
    if (anm) {
        delete anm;
    }
    anm = 0;
}

void ccBoss08KillerEye::Main()
{
    ccBoss::Main();
}

void ccBoss08KillerEye::Affect()
{
    signed short hp;
    signed short mhp;
    signed short p0;
    ccBossParamData* p;
#ifndef VERSION_US
    ccEffectElement* elm;
    sceVu0FVECTOR offset;
#endif
    hp = HP;
    mhp = GetMaxHP();
    p0 = GetAffectParam(0);

    if (affectType != 21) {
        if (actForbid == 2) {
            return;
        }
        if (lockPlayer) {
            return;
        }
    }
    p = ccGetBossParam(base->id);
    switch (affectType) {
    case 1:
    case 3:

        if (checkPartyAnnihilation() || compulsionGameOver) {
            break;
        }

        ccEntryFlyFontNew(2, p0, pos, this, 1.0f, 1.0f);

#ifdef VERSION_US
        if (p0 < 0) {
            break;
        }
        ccHitMarkDisp(this, GetAffectPerson());

        if (cheatHP) {
            hp -= (short)(p0 / 10);
            if (hp < mhp / 2) {
                hp = mhp / 2;
            }
        }
        else {
            hp -= p0;
        }
        if (hp <= 0) {
            hp = 0;

            ClearCondition();

            ChangeAction(BOSS_ACT_DEAD, 2, 4);
        }

        HP = hp;
#else
        if (p0 >= 0) {
            ccHitMarkDisp(this, GetAffectPerson());
            if (cheatHP) {
                hp -= (short)(p0 / 10);
                if (hp < mhp / 2) {
                    hp = mhp / 2;
                }
            }
            else {
                hp -= p0;
            }
            if (hp <= 0) {
                hp = 0;
                ClearCondition();
                ChangeAction(BOSS_ACT_DEAD, 2, 4);
                ccSeOn3DNote(175, pos, 48);
            }
            else {
                ccSeOn3DNote(175, pos, 52);
            }
            HP = hp;
        }
        // The resistance shield sits at the eye's height
#endif

        switch (p->Exdefense) {
        case 1:
            if (ccSkillCheckType(affectParam[1]) == 0) {
#ifdef VERSION_US
                effResistantShield(this, 0, -1);
#else
                elm = effResistantShield(this, 0, -1);
                if (elm) {
                    sceVu0CopyVector(offset, elm->m_offset);
                    offset[2] = 0.0f;
                    sceVu0CopyVector(elm->m_offset, offset);
                }
#endif
            }
            break;
        case 2:

            if (ccSkillCheckType(affectParam[1]) == 1) {
#ifdef VERSION_US
                effResistantShield(this, 0, -1);
#else
                elm = effResistantShield(this, 1, -1);
                if (elm) {
                    sceVu0CopyVector(offset, elm->m_offset);
                    offset[2] = 0.0f;
                    sceVu0CopyVector(elm->m_offset, offset);
                }
#endif
            }
            break;
        }

        break;
    default:

        ccBoss::Affect();
        break;
    }
}

// Spawns at the boss's eye, aimed at its party member
#ifndef VERSION_US
// The generate and body-press actions pose the model themselves
void ccBoss08KillerEye::PreDrawAnm()
{
    switch (CheckActNum()) {
    case BOSS_ACT_ATK0:
        anm->SetMatrix_PosRotZYX(pos, dirc);
        break;
    case BOSS_ACT_ATK1:
        if (actProccess == 0) {
            anm->AnimateForward();
        }
        anm->SetMatrix_PosRotZYX(pos, dirc);
    default:
        ccBoss::PreDrawAnm();
        break;
    }
}
#endif
void ccBoss08KillerEye::Generate()
{
    ccBoss08_c* parent;
    targetChar = ccPartyManager.memberChar[slaveID % 3];
    if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
        targetChar = SelectTarget(0, 999999.0f);
    }

#ifndef VERSION_US
    CalcTargetInfo();
#endif

    parent = (ccBoss08_c*)master;
    sceVu0ApplyMatrix(pos, parent->anm->lwMatrix, parent->dmyEye->pos);
    sceVu0CopyVector(dirc, parent->dirc);

    SetBaseParam(ccGetBossParam(slaveID % 3 + 45), &param);

    OnDraw();
    OffExit();
    OffBodyHit();
    setTransparency = transparency = 0.0f;
#ifndef VERSION_US
    anm->SetAnm(anm->anmChunk, 0);
    anm->AnimateForward();
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
#endif

    ChangeAction(BOSS_ACT_ATK0, 3, 4);
}

void ccBoss08KillerEye::Think()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
        OnThinkNeutral();
        break;
#ifndef VERSION_US
    case BOSS_ACT_MOV1:
        OnThinkWander();
        break;
#endif
    case BOSS_ACT_ATK1:

        OnThinkBodyPress();
        break;
    case BOSS_ACT_ATK0:

        OnThinkGenerate();
        break;
    case BOSS_ACT_DEAD:

        OnThinkDead();
        break;
    default:

        OnThinkNeutral();
        break;
    }
}

void ccBoss08KillerEye::Attack()
{
    switch (base->id) {
    case 45:
        ExecPattern(14, 0, 0, 0);
        break;

    case 47:
        ExecPattern(16, 0, 0, 0);
        break;

    case 46:
        ExecPattern(15, 0, 0, 0);
        break;
    }
}

void ccBoss08KillerEye::ChangeNextPattern()
{
    if (((ccBoss08_c*)master)->m_pauseSlaveFlag) {
        m_pauseFlag = 1;
        ExecPattern(2, -1, 0, 0);
    }
    else {
        m_pauseFlag = 0;
        ccBoss::ChangeNextPattern();
    }
}

int ccBoss08KillerEye::ExecPatternIndex(int* _patTbl, int _index)
{
    int index;
    int pattern;
    int af;
    short an;
    index = _index;
    pattern = _patTbl[index++];
    af = 1;

    moveSpd = 0.0f;
    sceVu0UnitVector(moveVector);

    if (pattern == -1) {
        pattern = _patTbl[0];
        index = 1;
    }

    patNum = pattern;

    switch (pattern) {
#ifndef VERSION_US
    case 7:
        // Wander for the frame count in the next entry
        ChangeAction(BOSS_ACT_MOV1, 3, 4);
        actProccess = _patTbl[index++];
        break;
#endif
    case 14: {
        int tbl[13] = { 196, 228, 260, 276, 200, 212, 232, 244, 264, 216, 236, 248, 268 };

        int num = 13;

        ccItemSkillRequest(this, targetChar, tbl[abs(ccRand() % num)], 0);

        break;
    }
    case 16:
        ccItemSkillRequest(this, master, 0x9A, 0);
        break;
    case 15: {
        int tbl[3] = { 157, 160, 161 };
        int num = 3;

        ccItemSkillCompel(this, targetChar, tbl[abs(ccRand() % num)], 0);

        break;
    }
    case 17:
        ChangeAction(BOSS_ACT_ATK1, 3, 4);
        break;
    default:

        index = ccBoss::ExecPatternIndex(_patTbl, _index);
        break;
    }

    return index;
}

// Keeps close eyes inside the camera's view
void ccBoss08KillerEye::OnThinkNeutral()
{
#ifdef VERSION_US
    sceVu0FVECTOR rot;
    float dmin;
    float dmax;
#endif
    ccBoss08_c* parent;
    // Only the wander action moves the eye.
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);

#ifdef VERSION_US
    ccSetDirc(&dirc[2], targetDirc, 0x100);

    if (!stop && !condition.hold) {
        if (targetDist >= 100.0f) {
            moveSpd = 15.0f;
            moveDirc = targetDirc;
        }
        else {
            cameraGetRot(rot, camID);
            moveSpd = 3.0f;

            dmin = rot[2] - 1.5707964f;
            dmax = 1.5707964f + rot[2];
            if (dmin < -3.1415927f) {
                dmin += 6.2831855f;
            }
            if (dmax > 3.1415927f) {
                dmax -= 6.2831855f;
            }

            if (moveDirc > dmax) {
                ccSetDirc(&moveDirc, dmax, 0x100);
            }
            else if (moveDirc < dmin) {
                ccSetDirc(&moveDirc, dmin, 0x100);
            }
        }
    }
#else
    ccSetDirc(&dirc[2], targetDirc, 0x80);
#endif

    parent = (ccBoss08_c*)master;
    if (parent->m_pauseSlaveFlag) {
        return;
    }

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

#ifdef VERSION_US
    targetChar = SelectTarget(0, 999999.0f);
    if (ccCheckTarget(targetChar)) {
        CalcTargetInfo();

        ChangeNextPattern();
    }
#else
    ChangeNextPattern();
#endif
}

#ifndef VERSION_US
// Circles the target for the frame count its pattern entry gives
void ccBoss08KillerEye::OnThinkWander()
{
    ccBoss08_c* parent;
    int count;
    float d;
    count = actCount++;
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    parent = (ccBoss08_c*)master;
    if (parent->m_pauseSlaveFlag) {
        moveSpd = 0.0f;
        return;
    }
    if (checkPartyAnnihilation() || compulsionGameOver) {
        ExecPattern(2, -1, 0, 0);
        return;
    }
    if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
        ChangeNextPattern();
        return;
    }
    if (stop || condition.hold) {
        return;
    }
    if (count >= actProccess) {
        ChangeNextPattern();
        return;
    }
    if (targetDist > 300.0f) {
        moveSpd = 15.0f;
        ccSetDirc(&dirc[2], targetDirc, 0x100);
        moveDirc = dirc[2];
        return;
    }
    d = 1.5707964f + targetDirc;
    if (d > 3.1415927f) {
        d -= 6.2831855f;
    }
    moveSpd = 10.0f;
    ccSetDirc(&dirc[2], targetDirc, 0x100);
    moveDirc = d;
}
#endif

static inline void BeginKillerEyePattern(ccBoss08KillerEye* eye)
{
    int* tbl;

    switch (eye->slaveID % 3) {
    case 0:
        tbl = boss08KillerEyeActTbl;
        break;
    case 1:
        tbl = boss08DownnerEyeActTbl;
        break;
    case 2:
        tbl = boss08RipsEyeActTbl;
        break;
    }

    eye->SetPatternTbl(tbl);
    eye->patIndex = eye->ExecPatternIndex(tbl, 0);
}

void ccBoss08KillerEye::OnThinkGenerate()
{
    int count;
    float t;
    count = actCount++;

    switch (actProccess) {
    case 0:
        sceVu0UnitVector(moveVector);
        if (count < 91) {
            t = GetTransparency();
            t += 0.011111111f;
            if (t >= 1.0f) {
                t = 1.0f;
            }

            sceVu0UnitVector(moveVector);
            DriftPos(moveVector, moveVector, dirc[2]);

            setTransparency = transparency = t;
        }
        else if (count == 120) {
            float oddsTbl[3] = { -1.0f, 0.0f, 1.0f };
            float d;
            float odds;
            sceVu0FVECTOR r;
            odds = oddsTbl[slaveID % 3];
#ifdef VERSION_US
            d = dirc[2] - 1.5707964f + 0.7853982f * odds;
#else
            d = dirc[2] - 1.5707964f + 0.5235988f * odds;
#endif
            if (d > 3.1415927f) {
                d -= 6.2831855f;
            }
            else if (d < -3.1415927f) {
                d += 6.2831855f;
            }

            ZERO_VECTOR(r);
            r[2] = d;
            LaunchEye(this, r, 30.0f);

            actProccess++;
            actCount = 0;
        }

        break;
#ifdef VERSION_US
    case 1:

        if (moveVector[2] < -7.0f) {
            if (pos[2] <= 50.0f) {
                pos[2] = 50.0f;
                m_rotSpeed[0] = 0.8f * m_rotSpeed[0];
                m_rotSpeed[2] = 0.8f * m_rotSpeed[2];
                if (abs(m_rotSpeed[0]) < 16) {
                    m_rotSpeed[0] = 0;
                }
                if (abs(m_rotSpeed[2]) < 16) {
                    m_rotSpeed[2] = 0;
                }

                moveVector[0] *= 0.8f;
                moveVector[1] *= 0.8f;
                moveVector[2] *= -0.5f;

                if (fabs(moveVector[0]) < 4.0) {
                    moveVector[0] = 0.0f;
                }
                if (fabs(moveVector[1]) < 4.0) {
                    moveVector[1] = 0.0f;
                }
                if (fabs(moveVector[2]) < 16.0) {
                    sceVu0UnitVector(moveVector);

                    actCount = 0;
                    actProccess++;

                    break;
                }
            }
        }
        moveVector[2] -= 4.0f;
        dirc[0] = DEG2RAD(RAD2DEG(dirc[0]) + m_rotSpeed[0]);
        dirc[2] = DEG2RAD(RAD2DEG(dirc[2]) + m_rotSpeed[2]);

        break;
#else
    case 1: {
        int i;

        sceVu0AddVector(posP, posP, actPos);
        ccTransPosP2W(pos, posP);
        if (actPos[2] < -3.0) {
            if (pos[2] < 70.0f) {
                pos[2] = 70.0f;
                sceVu0ScaleVector(m_rotSpeed, m_rotSpeed, 0.8f);
                if (CheckSlaveID() == 0) {
                    ccSeOnNote(56, 85);
                }

                actPos[0] *= 0.8f;
                actPos[1] *= 0.8f;
                actPos[2] *= -0.7f;

                if (fabs(actPos[0]) < 4.0) {
                    actPos[0] = 0.0f;
                }
                if (fabs(actPos[1]) < 4.0) {
                    actPos[1] = 0.0f;
                }
                if (fabs(actPos[2]) < 16.0) {
                    sceVu0UnitVector(moveVector);

                    actCount = 0;
                    actProccess++;

                    break;
                }
            }
        }

#ifdef VERSION_KR
        actPos[2] -= 4.0f;
#else
        actPos[2] -= 4.0f / 1.2f;
#endif
        sceVu0AddVector(dirc, dirc, m_rotSpeed);
        for (i = 0; i < 3; i++) {
            if (dirc[i] < -3.1415927f) {
                dirc[i] += 6.2831855f;
            }
            else if (dirc[i] > 3.1415927f) {
                dirc[i] -= 6.2831855f;
            }
        }

        break;
    }
#endif
    case 2:

#ifdef VERSION_US
        if (count >= 60) {
#else
        if (count >= 30) {
#endif
            ccSetDirc(&dirc[2], targetDirc, 256);
            ccSetDirc(&dirc[0], atan2f(posP[2] - targetPosP[2], ccGetDist(posP, targetPosP)), 256);
            ccSetDist(&pos[2], 200.0f, 0.05f);
            if (count >= 90) {
                BeginKillerEyePattern(this);
                OnDraw();
                OffExit();
                OnBodyHit();
                ccEntryCmnd(this);
                HP = maxHP;
            }
        }
        break;
    }
}
void ccBoss08KillerEye::OnThinkBodyPress()
{
#ifndef VERSION_US
    int count;
    count = actCount++;
#endif
    switch (actProccess) {
    case 0:

        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!targetChar) {
                ChangeNextPattern();
                break;
            }
            CalcTargetInfo();
        }

#ifdef VERSION_US
        sceVu0CopyVector(actPos, pos);
#endif

        EraseCmndTarget();

#ifdef VERSION_US
        ccSeOn(0x40);
#else
        OffBodyHit();

        ccSeOn3D(63, pos);
        anm->SetAnm(anm->anmChunk, 0);
        anm->AnimateForward();

        actCount = 0;
#endif

        actProccess++;

        break;
#ifdef VERSION_US
    case 1: {
        sceVu0FMATRIX mat;
        sceVu0FVECTOR tposP;
        int count;

        targetChar->EntryAffect(this, 5, 0, 0, 0);

        ccTransPosW2P(tposP, targetPos);
        ZERO_VECTOR(moveVector);
        moveVector[0] = 50.0f;

        dirc[1] = atan2f(posP[2] - tposP[2], ccGetDist(posP, tposP));
        dirc[2] = ccGetDirc(posP, tposP);

        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dirc[1]);
        sceVu0RotMatrixZ(mat, mat, dirc[2]);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(moveVector, mat, moveVector);

        count = actCount++;
        if (count & 1) {
            EntryAfterImage(&m_eai);
        }

        if (pos[2] <= targetPos[2]) {
            sceVu0CopyVector(pos, targetPos);
            sceVu0CopyVector(posP, tposP);

            ccBossSkillDamage(this, targetChar, 60);

            ccSeOn(0x3F);

            actCount = 0;
            actProccess++;
        }

        break;
    }
#else
    case 1:
        targetChar->EntryAffect(this, 5, 0, 0, 0);
        if (targetDist > 400.0f) {
            moveDirc = targetDirc;
            moveSpd = 200.0f;
            break;
        }

        sceVu0CopyVector(m_oldPos, pos);
        moveSpd = 0.0f;
        m_actSpeed = 50.0f;
        actCount = 0;
        actProccess++;
        break;
#endif
    case 2: {
        sceVu0FMATRIX mat;
        sceVu0FVECTOR tposP;
#ifdef VERSION_US
        int count;
        targetChar->EntryAffect(this, 5, 0, 0, 0);

        ccTransPosW2P(tposP, actPos);

        dirc[1] = atan2f(posP[2] - tposP[2], ccGetDist(posP, tposP));
        dirc[2] = ccGetDirc(posP, tposP);

        ZERO_VECTOR(moveVector);
        moveVector[0] = 50.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dirc[1]);
        sceVu0RotMatrixZ(mat, mat, dirc[2]);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(moveVector, mat, moveVector);

        count = actCount++;
        ccTransPosW2P(tposP, actPos);

        if (count & 1) {
            EntryAfterImage(&m_eai);
        }
        if (ccGetDist3D(posP, tposP) <= 60.0f) {
            sceVu0CopyVector(pos, actPos);
            sceVu0CopyVector(posP, tposP);

            EntryCmndTarget();

            ChangeNextPattern();
        }
#else
        sceVu0FVECTOR speed;
        float rotY;
        float rotZ;

        targetChar->EntryAffect(this, 5, 0, 0, 0);
        if (count < 16) {
            // Backs away from the target, slowing down; rx and rz go unused
            ccTransPosW2P(tposP, targetPos);
            ZERO_VECTOR(speed);
            speed[0] = m_actSpeed;
            rotY = atan2f(posP[2] - tposP[2], ccGetDist(posP, tposP));
            rotZ = ccGetDirc(posP, tposP);
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, atan2f(tposP[2] - posP[2], ccGetDist(tposP, posP)));
            sceVu0RotMatrixZ(mat, mat, ccGetDirc(tposP, posP));
            sceVu0RotMatrixZ(mat, mat, -1.5707964f);
            sceVu0ApplyMatrix(speed, mat, speed);

            m_actSpeed += -4.4444447f;
            if (m_actSpeed < 0.0f) {
                m_actSpeed = 0.0f;
            }

            sceVu0AddVector(posP, posP, speed);
            ccTransPosP2W(pos, posP);
            ccSetDirc(&dirc[2], targetDirc, 0x200);
            break;
        }

        ccSeOn3D(63, pos);
        actCount = 0;
        actProccess++;
#endif
        break;
    }

#ifndef VERSION_US
    case 3: {
        sceVu0FMATRIX mat;
        sceVu0FVECTOR tposP;
        sceVu0FVECTOR speed;
        sceVu0FVECTOR tpos;
        float rotY;
        float rotZ;

        targetChar->EntryAffect(this, 5, 0, 0, 0);

        // Aims at the target's middle; actPos keeps the impact point
        sceVu0CopyVector(tpos, targetPos);
        if (targetChar) {
            tpos[2] += 0.5f * targetChar->base->height;
        }
        sceVu0CopyVector(actPos, tpos);
        ccTransPosW2P(tposP, tpos);

        ZERO_VECTOR(speed);
        speed[0] = 100.0f;
        rotY = atan2f(posP[2] - tposP[2], ccGetDist(posP, tposP));
        rotZ = ccGetDirc(posP, tposP);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, rotY);
        sceVu0RotMatrixZ(mat, mat, rotZ);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(speed, mat, speed);
        sceVu0AddVector(posP, posP, speed);
        ccTransPosP2W(pos, posP);

        if (pos[2] <= tpos[2]) {
            sceVu0CopyVector(pos, tpos);
            sceVu0CopyVector(posP, tposP);

            ccBossSkillDamage(this, targetChar, 60);
            ZERO_VECTOR(speed);

            ccSeOn3D(170, pos);
            ccSetDirc(&dirc[2], targetDirc, 0x200);

            actCount = 0;
            actProccess++;
        }

        break;
    }
    case 4:
        if (count >= 15) {
            sceVu0FVECTOR spP;
            sceVu0FVECTOR epP;
            float s;

            // Return speed falls linearly so the flight home takes 15 frames
            ccTransPosW2P(spP, m_oldPos);
            ccTransPosW2P(epP, actPos);
            s = ccGetDist3D(spP, epP);
            m_actSpeed = 50.0f;
            m_actAccel = 2.0f * ((s - 50.0f * 15.0f) / (15.0f * 15.0f));
            actCount = 0;
            actProccess++;
        }
        break;
    case 5: {
        sceVu0FVECTOR spP;
        sceVu0FVECTOR epP;
        sceVu0FMATRIX mat;
        sceVu0FVECTOR speed;
        float rotY;
        float rotZ;

        targetChar->EntryAffect(this, 5, 0, 0, 0);
        if (count & 1) {
            EntryAfterImage(&m_eai);
        }

        ccTransPosW2P(spP, actPos);
        ccTransPosW2P(epP, m_oldPos);
        rotY = atan2f(posP[2] - epP[2], ccGetDist(posP, epP));
        rotZ = ccGetDirc(posP, epP);
        ZERO_VECTOR(speed);
        speed[0] = m_actSpeed;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, rotY);
        sceVu0RotMatrixZ(mat, mat, rotZ);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(speed, mat, speed);
        sceVu0AddVector(posP, posP, speed);
        ccTransPosP2W(pos, posP);

        m_actSpeed += m_actAccel;
        if (fabs(m_actSpeed) < 10.0) {
            sceVu0CopyVector(pos, m_oldPos);
            ccTransPosW2P(posP, pos);

            EntryCmndTarget();
            OnBodyHit();

            ChangeNextPattern();
        }
        ccSetDirc(&dirc[2], targetDirc, 0x200);
        break;
    }
#endif
    }
}

void ccBoss08KillerEye::OnThinkDead()
{
    float t;
    switch (actProccess) {
    case 0:
#ifndef VERSION_US
        OffBodyHit();
#endif
        ZERO_VECTOR(moveVector);
        moveSpd = 0.0f;
        m_bossEff = ccBossEffRootDrainCreate(pos);
        ccDeleteCmnd(this);
        actProccess++;
        break;
    case 1:

        t = GetTransparency();
        t -= 0.016666668f;
        if (t <= 0.0f) {
            t = 0.0f;
        }
        SetTransparencyOf(this, t);

        if (!IsBossEffEnabled(m_bossEff)) {
            OnExit();
        }
    }
}
#endif
