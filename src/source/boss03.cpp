#define CCCHAR_BOSS_PARAM
#define CCCHAR_ENEMY_PARAM
#define CCEFF_DEFAULT_CTOR
#define CCOBJ_DRAW
#define CCOBJ_CHUNK_CTOR
#define CCSCFADE_FLASH2_DEFAULTS
#define ENTRYAFTERIMAGE_T_CTOR

#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "string.h"
#include "source/area.h"
#include "source/boss.h"
#include "source/bosscam.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/skillparam.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libcc3d_clump.h"
#include "system/libcc3d_eff.h"
#include "system/libccs.h"
#include "system/libhit.h"
#include "system/libccs2.h"
#include "system/system.h"
#include "system/thread.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

class ccBufferSampling;
class ccLayer;

class ccEffObj : public ccCoord {
public:
    /* 0x090 */ ccEff eff;
    /* 0x100 */ ccChunkIndex* index;
    /* 0x104 */ unsigned char partFlag;
    /* 0x106 */ unsigned short pat;

    ccEffObj(ccEffChunk* chunk)
    {
        Init(chunk);
    }
    void Init(ccEffChunk* chunk);
}; /* size 0x110 */
class ccSubstSearchTbl;

void ccEntryCmnd(ccChar* cmnd); // source/gamectrl.cpp
int ccCheckParticleGenerator(ccParticleGenerator* gp);
int ccBossEffAutoSamonRingCreate(float* pos, float* rot, float* prm, int n);
extern ccParticleGeneratorParam g_leafDeadGen;
extern ccParticleForceFieldParam g_leafDeadFF;
extern ccParticleGeneratorParam g_leafMarkerGen;
ccSkillParam* ccGetBossSkillParam(int skillID);
int ccBossSkillDamage(ccBoss* attacker, float* tPos, ccSkillParam* sp);
int ccSeOn3DLoop(int code, float* pos);
void ccBossEffWaveShockCreate(float* pos, float* dirc, float scale);
void ccBossEffNeedleCreate(float* pos, float rot, float spd, float scale, int life, short num, short w, short h);
class ccDamUprStr;
ccDamUprStr* ccEntryFlyFontNum(int col, int num, float* pos, float sx, float sy, int dy);
void ccSeOffLoop(int code, int id);
void ccSeOnNote(int code, char note);
void ccHitMarkDisp(ccChar* v, ccChar* p);
void ccItemSkillCompel(ccChar* cp, ccChar* tp, int id, int anm);
void ccBossEffThunderCreate(float* pos);
extern ccChar* cmndPcRoot; // source/gamectrl.cpp
int ccCalcTagPos(float (&pos)[4], int (&scr)[4], float* offset);
void effSmokeRock(float* pos, float* rot, float scale, int num, int type, int life);
void ccEnemyEffDust(float* lpos, int num, float scale);
extern ccParticleForceFieldParam g_leafMarkerFF[];
extern ccParticleGeneratorParam g_energyChargeGenerator[];
extern ccParticleForceFieldParam g_energyChargeForceField[];

// Inferred inline API; the name is ours.
inline void OpenBossMenu(ccMenuCtrl* menu, int stream, int member)
{
    menu->streamNum = stream;
    menu->streamFlag = 1 << member;
    menu->openReqNum = 0x104A;
    menu->mode = 0;
    menu->firstTime = 1;
}

// Inferred inline API; the name is ours.
inline void SetSyncPos(ccParticleGenerator* gp, float* p)
{
    gp->syncPosType = 0;
    gp->syncPos = p;
}

// Inferred inline API; the name is ours.
inline void SetTexMod(ccParticleGenerator* gp, signed short m)
{
    gp->pTexMod = m;
}

inline void CopyPosOf(float* d, ccChar* c)
{
    sceVu0CopyVector(d, c->pos);
}

inline void CopyDircOf(float* d, ccChar* c)
{
    sceVu0CopyVector(d, c->dirc);
}

class ccBossBlur {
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

    void Enable()
    {
        m_enabled = 1;
        m_exit = 0;
    }
    void SetAbgr(unsigned int abgr)
    {
        m_abgr = abgr;
    }
    void SetScale(float scale)
    {
        m_scale = scale;
    }
}; /* size 0x30 */

class ccAnimateObject {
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

    ccAnimateObject()
    {
        ZERO_VECTOR(m_pos);
        ZERO_VECTOR(m_dirc);
        ZERO_VECTOR(m_speed);
        ZERO_VECTOR(m_sp);
        ZERO_VECTOR(m_ep);
        ZERO_VECTOR(m_offset);
        ZERO_VECTOR(m_startScale);
        ZERO_VECTOR(m_endScale);
        ZERO_VECTOR(m_scaleAccel);
        ZERO_VECTOR(m_accel);
        ZERO_VECTOR(m_startSpeed);
        ZERO_VECTOR(m_endSpeed);
        m_transparency = m_scale[0] = m_scale[1] = m_scale[2] = m_scale[3] = 1.0f;
        m_fadeFlag = 0;
        m_scaleFlag = 0;
        m_startFade = 0.0f;
        m_accelFlag = 0;
        m_posFlag = 0;
        m_endFade = 0.0f;
        m_fadeAccel = 0.0f;
    }
    void SetFade(float s, float e, float t);
    int AnimateFade();
}; /* size 0x130 */

class ccLeafMark : public ccAnimateObject {
public:
    /* 0x130 */ ccParticleGenerator* m_gpSmoke;
    /* 0x134 */ ccParticleGenerator* m_gpSmoke2;
    /* 0x138 */ int m_forbid;
    /* 0x13C */ int m_bInitAtOnce;

    ccLeafMark();
    ~ccLeafMark();
    void SetPause(int sw)
    {
        ccParticleGenerator* gp;

        gp = m_gpSmoke;
        gp->pauseFlag = sw;
        gp = m_gpSmoke2;
        gp->pauseFlag = sw;
    }
    void SetForbid(int sw)
    {
        if (m_bInitAtOnce) {
            m_forbid = sw;
            SetPause(sw);
        }
    }
    void Draw();
    void InitAtOnce();
}; /* size 0x140 */

class DRAWSTATUS {
public:
    /* 0x00 */ float alpha;
    /* 0x04 */ float baseAlpha;
    /* 0x08 */ float alphaSpd;
    /* 0x0C */ float scaleMax;
    /* 0x10 */ float scaleSpd;
    /* 0x14 */ float scale;
}; /* size 0x18 */

class ccBoss03LeafExplode {
public:
    /* 0x00 */ ccStream* ccs;
    /* 0x04 */ ccEffObj* m_eff;
    /* 0x08 */ ccObj* m_exp;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR dirc;
    /* 0x30 */ DRAWSTATUS m_stEff;
    /* 0x48 */ DRAWSTATUS m_stExp;

    ccBoss03LeafExplode();
    virtual ~ccBoss03LeafExplode();
    void Init();
    int Draw();
    void SetMatrix_PosRotZYX(float* _pos, float* _rot);
}; /* size 0x70 */
typedef char check_size_ccBoss03LeafExplode[sizeof(ccBoss03LeafExplode) == 0x70 ? 1 : -1];

class ccBoss03LaserShock {
public:
    /* 0x00 */ ccStream* m_ccs;
    /* 0x04 */ ccObj* obj;
    /* 0x08 */ ccEffObj* eff;
    /* 0x0C */ ccObj* leaf;
    /* 0x10 */ sceVu0FVECTOR dirc;
    /* 0x20 */ sceVu0FVECTOR basePos;
    /* 0x30 */ int m_index;
    /* 0x34 */ float transparency;
    /* 0x38 */ int m_bDraw;
    /* 0x3C */ int m_actCount;

    ccBoss03LaserShock();
    ~ccBoss03LaserShock();
    void Init(ccObj* o, ccObj* l, int idx);
    void SetDirc(float* d);
    float Draw();
}; /* size 0x40 */

class ccBoss03Leaf : public ccBoss {
public:
    /* 0x29350 */ ccObj* m_objLeaf;
    /* 0x29354 */ ccObj* m_objLight;
    /* 0x29358 */ ccClump* m_cmpLeaf;
    /* 0x2935C */ ccEffObj* m_effExp;
    /* 0x29360 */ ccClump* m_cmpShock;
    /* 0x29370 */ ccLeafMark m_leafMarker;
    /* 0x294B0 */ ccAnimateObject m_animateBlink;
    /* 0x295E0 */ ccBoss03LeafExplode m_exp;
    /* 0x29650 */ ccParticleGenerator* m_charge;
    /* 0x29660 */ ENTRYAFTERIMAGE_T m_eai;
    /* 0x296B0 */ int m_actCnt;
    /* 0x296B4 */ int m_bAnmEnd;
    /* 0x296B8 */ int m_expCntr;
    /* 0x296BC */ float m_expAlpha;
    /* 0x296C0 */ float m_expAlphaSpd;
    /* 0x296C4 */ float m_expBaseAlpha;
    /* 0x296C8 */ float m_expScale;
    /* 0x296CC */ float m_expScaleSpd;
    /* 0x296D0 */ sceVu0FVECTOR m_vecRot;
    /* 0x296E0 */ sceVu0FVECTOR m_matDrop[4];
    /* 0x29720 */ sceVu0FVECTOR m_matLeaf[4];
    /* 0x29760 */ sceVu0FVECTOR m_matScale[4];
    /* 0x297A0 */ sceVu0FVECTOR m_matExp[4];
    /* 0x297E0 */ int m_bPrepareExplode;
    /* 0x297E4 */ int m_bDrop;
    /* 0x297E8 */ int m_blinkInterval;
    /* 0x297EC */ int m_blinkBaseTime;
    /* 0x297F0 */ int m_bBlink;
    /* 0x297F4 */ int m_bExplode;
    /* 0x297F8 */ float m_fShockScale;
    /* 0x297FC */ float m_transparency;
    /* 0x29800 */ float m_transSpd;
    /* 0x29804 */ float m_exitAlpha;

    static ccStream* cmn_ccsc;

    ccBoss03Leaf();
    ~ccBoss03Leaf();
    void Move();
    void Main();
    void PreDrawAnm();
    void Affect();
    void Think();
    void DeadEffect();
    void OnThinkDie();
    void Init();
    void OnThinkDrop();
    void OnThinkFire();
    void OnThinkCountDown();
    void OnThinkDestroy();
    void OnExit();
    void PrepareExplode();
    void Order(int n);
    void ChangeAction(short act, short forbid, int af);
    int CheckBlink();
    void SetBlinkTime(unsigned int t);
    // Fades from t to zero over the current animation. The name is ours.
    void SetFadeOut(float t)
    {
        m_transparency = t;
        m_transSpd = t / anm->anmChunk->frameMax;
    }
}; /* size 0x29810 */

class ccBoss03 : public ccBoss {
public:
    /* 0x29350 */ ccClump* m_clumpx;
    /* 0x29354 */ ccClump* m_clumpw;
    /* 0x29358 */ ccAnm* m_anmw;
    /* 0x2935C */ ccEffObj* m_effShock;
    /* 0x29360 */ ENTRYAFTERIMAGE_T m_aiLaser;
    /* 0x293B0 */ ccBossAfterImageManager m_aiMngr;
    /* 0x52400 */ ccIBossEff* m_effDead;
    /* 0x52410 */ ccAnimateObject m_animateDead;
    /* 0x52540 */ ccAnimateObject m_animateChase;
    /* 0x52670 */ ENTRYAFTERIMAGE_T m_eai;
    /* 0x526C0 */ int m_actCnt;
    /* 0x526C4 */ int m_atkCount[3];
    /* 0x526D0 */ int m_bIsNeutralAnm;
    /* 0x526D4 */ int m_atkWait;
    /* 0x526D8 */ float m_fPrevRise;
    /* 0x526DC */ int m_laserFlash;
    /* 0x526E0 */ unsigned int m_growInterval;
    /* 0x526E4 */ int m_bEpitaph;
    /* 0x526E8 */ int m_camID;
    /* 0x526EC */ int m_shockIdx;
    /* 0x526F0 */ int m_bPrepareExplodeAll;
    /* 0x526F4 */ int m_bDropping;
    /* 0x526F8 */ int m_breserveLaser;
    /* 0x526FC */ int m_bExplosion;
    /* 0x52700 */ int m_dmgCount;
    /* 0x52704 */ int m_bHighDrive;
    /* 0x52708 */ int m_bLaserOnece;
    /* 0x5270C */ int m_bReserveLeafDrop;
    /* 0x52710 */ int m_explodeLeafNum;
    /* 0x52714 */ int m_laserCount;
    /* 0x52718 */ int m_laserChargeSE;
    /* 0x5271C */ int m_leafGrowSE;
    /* 0x52720 */ float m_blurRad;
    /* 0x52724 */ float m_blurScale;
    /* 0x52730 */ ccBoss03LaserShock m_laserShock[12];
    /* 0x52A30 */ int m_bNoLeaf;
    /* 0x52A34 */ int m_camCount;
    /* 0x52A40 */ sceVu0FVECTOR m_vecPrevLaser;
    /* 0x52A50 */ sceVu0FVECTOR m_vecPrevDirc;

    ccBoss03();
    ~ccBoss03();
    void CalcCamera();
    void SetupLaserShock();
    void Main();
    void Affect();
    int CheckEpitaph();
    void Action();
    void Think();
    void Slave();
    int ExecPatternIndex(int* tbl, int _index);
    void ChangeAction(short n, short forbid, int af);
    void SetupLeafObjPtr();
    int _GetLeafIndex(ccSubstSearchTbl* tbl);
    void OnFireEnd();
    void PreDrawAnm();
    void OnExitLeaf();
    void OnThinkNeutral();
    void OnThinkEpitaph();
    void OnThinkDataDrain();
    void OnThinkChase();
    void OnThinkEpitaphWave();
    void OnThinkDataDrainAtk();
    void OnThinkNeedle();
    void OnThinkDie();
    void OnThinkReturn();
    void OnThinkStop();
    void OnThinkWander();
    void OnThinkDash();
    void OnThinkEscape();
    void OnThinkWave();
    void OnThinkLeafDrop();
    void OnThinkLeafCountDown();
    void OnThinkLeafGrow();
    void OnThinkDmg0();
    void OnThinkDestroyLeaf();
    void OnThinkLaser();
    void OnThinkRise();
    void OnThinkFall();
    // Revives the first resting leaf with an order; returns its slave ID or -1. The name is ours.
    int EntryLeaf(int on)
    {
        int id = -1;
        ccBoss03Leaf* leaf = (ccBoss03Leaf*)slaveCtrl[0];
        int i;

        for (i = 0; i < slaveNum[0]; i++) {
            if (!leaf->m_bDrop) {
                leaf->m_actCnt = 0;
                leaf->OffExit();
                leaf->Order(on);
                id = leaf->CheckSlaveID();
                break;
            }
            leaf++;
        }
        return id;
    }
}; /* size 0x52A60 */
typedef char check_size_ccBoss03[sizeof(ccBoss03) == 0x52A60 ? 1 : -1];

inline void CopyWorldPos(float* d, ccCoord* c)
{
    c->UpdateLWMatrix();
    sceVu0CopyVector(d, c->lwMatrix[3]);
}

// FAKEMATCH: retail tests m_stopTime as a halfword; the original helper is unknown.
static inline int StopCount(signed short t)
{
    return t;
}

// Inferred inline API; the name is ours.
inline void SetLocalTp(ccCoord* c, float t)
{
    c->localtp = t;
}

// Sets a frame's transparency, deferring the world value when it is derived. The name is ours.
static inline void SetFrameTransparency(ccCoord* c, float t)
{
    c->localtp = t;
    if (c->flag & 1) {
        c->flag |= 4;
    }
    else {
        c->worldtp = t;
    }
}

// Outside the epitaph, the boss reacts to each leaf it loses.
static inline void NotifyLeafExit(ccBoss03* m)
{
    if (!m->CheckEpitaph()) {
        m->OnExitLeaf();
    }
}

static int boss03EpitaphActTbl[30] = {
    3, 2, 30, 10, 3, 2, 30, 4, 2, 30, 1, 2, 30, 3, 2, 30, 9, 3, 250, 6, 1500, 2, 30, 4, 2, 30, 1, 2, 30, -1,
};
static char* Boss03AnmTbl[32] = {
    "ANM_ex31nut0", 0, 0, 0, "ANM_ex31atc3", 0, 0, 0, 0, 0, 0, 0, "ANM_ex3xnut0", "ANM_ex3xatc0", "ANM_ex3xdea0", 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex31atc2", "ANM_ex31grow", 0, 0, 0, 0, 0,
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss03", lit1538_5EBBA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss03", lit2301_5EBBB0);

static void ccThBoss03Delete(void* bs)
{
    delete (ccBoss03*)bs;
}
void ccThBoss03(ccTscb* tscb)
{
    ccBoss03* bs;

    tscb->name = "BOSS03";
    bs = new ccBoss03;
    tscb->func = ccThBoss03Delete;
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
ccBoss03::ccBoss03()
{
    ccBoss03Leaf* leaf;
    int i;

    SetBaseParam(ccGetBossParam(2), &param);
    actAnmTbl = Boss03AnmTbl;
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
    ccsc = ccStream::GetCCSAdrs("x31");
    clump = 0;
    m_clumpx = 0;
    m_clumpw = 0;
    anm = new ccAnm;
    m_anmw = new ccAnm;
    m_actCnt = 0;
    m_growInterval = 0;
    m_bEpitaph = 0;
    m_camID = 1;
    m_bDropping = 0;
    m_laserFlash = -1;
    m_breserveLaser = 0;
    m_bExplosion = 0;
    m_bPrepareExplodeAll = 0;
    m_bHighDrive = 0;
    m_bLaserOnece = 0;
    m_laserCount = 0;
    memset(m_atkCount, 0, sizeof(m_atkCount));
    m_atkWait = abs(ccRand() & 0x1F);
    m_stopTime = 0;
    m_stopCounter = 0;
    m_dmgCount = 100;
    m_bReserveLeafDrop = 0;
    m_explodeLeafNum = 0;
    m_leafGrowSE = -1;
    m_bNoLeaf = 0;
    ccBoss03Leaf::cmn_ccsc = ccscEff;
    slaveNum[0] = 12;
    slaveCtrl[0] = new ccBoss03Leaf[12];
    leaf = (ccBoss03Leaf*)slaveCtrl[0];
    for (i = 0; i < 12; i++) {
        leaf->SetMaster(this, i);
        leaf++;
    }
    ccEntryCmnd(this);
    ChangeAction(0, 3, 4);
    {
        ENTRYAFTERIMAGE_T eai;

        eai.color = 0xFFFFFF;
        eai.colorAlpha = 100.0f;
        eai.colorSpd = 0.0f;
        eai.maxFrame = 60.0f;
        eai.transparency = 0.5f;
        eai.transSpd = (eai.transparency - 1.0f) / eai.maxFrame;
        memcpy(&m_aiLaser, &eai, sizeof(ENTRYAFTERIMAGE_T));
    }
    {
        ENTRYAFTERIMAGE_T* t = &m_eai;

        t->maxFrame = 20.0f;
        t->color = -1;
        t->colorAlpha = 100.0f;
        t->colorSpd = 0.0f;
        t->transparency = 1.0f;
        t->transSpd = -0.05f;
    }
    InitBossEffect(64);
    InitCenterPos();
    InitStageEffect();
    InitAfterImage(anm, 5);
    bossBlur->Enable();
    bossBlur->SetAbgr(0x48808080);
    bossBlur->SetScale(1.01f);
    m_blurRad = 0.0f;
    m_blurScale = 1.005f;
    SetPatternTbl(boss03EpitaphActTbl);
    m_bReserveLeafDrop = 1;
}
ccBoss03::~ccBoss03()
{
    delete anm;
    delete m_anmw;
    delete[] (ccBoss03Leaf*)slaveCtrl[0];
}
void ccBoss03::CalcCamera()
{
    sceVu0FVECTOR v;
    sceVu0FMATRIX m;
    sceVu0FVECTOR neg;
    sceVu0FVECTOR view;
    sceVu0FVECTOR p;
    sceVu0FVECTOR view2;
    sceVu0FVECTOR off;
    sceVu0FMATRIX m2;
    sceVu0FVECTOR view3;
    sceVu0FVECTOR view4;
    float rot;

    if (m_camID != 3) {
        return;
    }
    rot = 5.759587f + dirc[2];
    switch (actNum) {
    case 27:
        if (!(rot <= 3.1415927f)) {
            rot -= 6.2831855f;
        }
        if (rot < -3.1415927f) {
            rot += 6.2831855f;
        }
        neg[0] = -pos[0];
        neg[1] = -pos[1];
        neg[2] = -pos[2];
        neg[3] = 1.0f;
        sceVu0UnitMatrix(m);
        sceVu0TransMatrix(m, m, neg);
        sceVu0RotMatrixY(m, m, 0.2617994f);
        sceVu0RotMatrixZ(m, m, rot);
        sceVu0TransMatrix(m, m, pos);
        sceVu0CopyVector(v, pos);
        sceVu0CopyVector(view, pos);
        v[0] += 1.0f;
        v[1] += 1.0f;
        v[2] += 1500.0f;
        sceVu0ApplyMatrix(v, m, v);
        cameraSetPos(v, 3);
        cameraSetView(view, 3);
        break;
    case 28:
        ZERO_VECTOR(off);
        sceVu0UnitMatrix(m2);
        off[0] = 2000.0f;
        sceVu0RotMatrixZ(m2, m2, -1.5707964f);
        sceVu0RotMatrixZ(m2, m2, targetDirc);
        sceVu0ApplyMatrix(off, m2, off);
        sceVu0AddVector(p, pos, off);
        p[2] = 100.0f;
        sceVu0CopyVector(view2, pos);
        cameraSetPos(p, 3);
        cameraSetView(view2, 3);
        break;
    case 25:
        if (actProccess == 0) {
            dirc[2] = centerDirc;
            sceVu0UnitMatrix(m2);
            sceVu0RotMatrixZ(m2, m2, dirc[2]);
            sceVu0CopyVector(v, pos);
            v[0] += 0.1f;
            v[1] -= 1000.0f;
            v[2] = 50.0f;
            sceVu0SubVector(v, v, pos);
            sceVu0ApplyMatrix(v, m2, v);
            sceVu0AddVector(v, v, pos);
            cameraSetPos(v, 3);
            cameraSetView(pos, 3);
        }
        else if (actProccess == 2) {
            if (anm->frameNow < 135 && actCount++ == 15) {
                actCount = 0;
            }
            else if (anm->frameNow == 135) {
                sceVu0CopyVector(m_vecPrevLaser, pos);
                sceVu0CopyVector(v, cmndPcRoot->pos);
                pos[0] = v[0];
                pos[1] = v[1];
                ccSetDirc(&dirc[2], centerDirc, 0x100);
                m_camID = 3;
                sceVu0UnitMatrix(m2);
                sceVu0RotMatrixZ(m2, m2, dirc[2]);
                sceVu0CopyVector(v, pos);
                v[0] += 0.1f;
                v[1] -= 1000.0f;
                v[2] = 50.0f;
                sceVu0SubVector(v, v, pos);
                sceVu0ApplyMatrix(v, m2, v);
                sceVu0AddVector(v, v, pos);
                cameraSetPos(v, 3);
                sceVu0CopyVector(view3, pos);
                view3[2] = 10.0f;
                cameraSetView(view3, 3);
                m_camCount = 0;
                m_laserFlash = scFadeDef->EntryFlash3(80, 80, 20, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            }
            ccRand();
            if (anm->frameNow >= 150) {
                float r;

                m_camCount++;
                r = ccRandF();
                if (r < -3.1415927f) {
                    r += 6.2831855f;
                }
                if (!(r <= 3.1415927f)) {
                    r -= 6.2831855f;
                }
                sceVu0CopyVector(view4, pos);
                view4[2] = 10.0f;
                view4[2] += 100.0f * sinf(r);
                cameraSetView(view4, 3);
            }
        }
        break;
    }
}
#ifdef NON_MATCHING
// The loop counter and this pointer take each other's saved registers.
// Pairs each laser-shock frame, named by a two-digit angle, with its neighboring leaf.
void ccBoss03::SetupLaserShock()
{
    int i;
    ccObj* obj;
    ccBoss03Leaf* leaf = (ccBoss03Leaf*)slaveCtrl[0];
    ccBoss03LaserShock* shock = m_laserShock;
    ccChunkIndex* index;
    ccSubstSearchResult res;

    if (actNum != 25) {
        return;
    }
    anm->GetSubstAdrs("OBJ_ex31les*", &res);
    for (i = 0; i < res.num; i++) {
        char* p;
        int idx;

        obj = (ccObj*)res.tbl[i].adrs;
        index = obj->index;
        p = index->name + (strlen(index->name) - 2);

        if (p[0] == '0' && p[1] == '0') {
            idx = 0;
        }
        else if (p[0] == '0' && p[1] == '5') {
            idx = 1;
        }
        else if (p[0] == '1' && p[1] == '0') {
            idx = 2;
        }
        else if (p[0] == '1' && p[1] == '5') {
            idx = 3;
        }
        else if (p[0] == '2' && p[1] == '0') {
            idx = 4;
        }
        else if (p[0] == '2' && p[1] == '5') {
            idx = 5;
        }
        else if (p[0] == '3' && p[1] == '0') {
            idx = 6;
        }
        else if (p[0] == '3' && p[1] == '5') {
            idx = 7;
        }
        else if (p[0] == '4' && p[1] == '0') {
            idx = 8;
        }
        else if (p[0] == '4' && p[1] == '5') {
            idx = 9;
        }
        else if (p[0] == '5' && p[1] == '0') {
            idx = 10;
        }
        else if (p[0] == '5' && p[1] == '5') {
            idx = 11;
        }
        else {
            idx = -1;
        }
        if (idx != -1) {
            int pair;

            if (idx & 1) {
                pair = idx - 1;
            }
            else {
                pair = idx + 1;
            }
            shock[idx].Init(obj, leaf[pair].m_objLeaf, idx);
        }
    }
    m_shockIdx = 0;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss03", SetupLaserShock__8ccBoss03Fv);
#endif
void ccBoss03::Main()
{
    int i;
    ccBoss03Leaf* leaf;

    switch (actNum) {
    case 0:
    case 12:
    case 22:
    case 21:
    case 29:
        m_atkWait--;
        if (m_atkWait < 0) {
            m_atkWait = 0;
        }
        break;
    }
    ccBoss::Main();
    CalcCamera();
    condition.hold = 0;
    leaf = (ccBoss03Leaf*)slaveCtrl[0];
    for (i = 0; i < 12; i++) {
        leaf->condition.hold = 0;
        leaf++;
    }
}
#ifdef NON_MATCHING
// The PP reset swaps the personality pointer and -1 registers.
inline ccChar* PersonOf(ccChar* c)
{
    return c->affectPerson;
}

inline void SetPP(ccBossParam* p, short pp)
{
    p->PP = pp;
}

void ccBoss03::Affect()
{
    signed short hp;
    signed short mhp;
    signed short p0;

    mhp = maxHP;
    hp = HP;
    p0 = affectParam[0];
    if (!lockPlayer) {
        switch (affectType) {
        case 13:
            ChangeAction(11, 2, 4);
            affectType = 0;
            HP = 4500;
            maxHP = 4500;
            SetPP((ccBossParam*)personality, -1);
            ((ccBossParam*)personality)->PPcount = 0;
            if (m_leafGrowSE != -1) {
                ccSeOffLoop(0xE6, m_leafGrowSE);
            }
            break;
        case 1:
        case 3:
            ccEntryFlyFontNum(2, (int)p0, pos, 1.4f, 1.5f, -20);
            if (p0 >= 0) {
                ccHitMarkDisp(this, PersonOf(this));
                if (cheatHP) {
                    hp -= p0 / 10;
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
                    ChangeAction(14, 2, 4);
                }
                else if (affectType == 1) {
                    ChangeAction((unsigned char)((ccSys->count & 1) ? 1 : 2), 0, 4);
                }
                HP = hp;
            }
            if (!CheckEpitaph() && !m_bHighDrive) {
                if (GetPP() >= GetMaxPP() >> 1) {
                    m_breserveLaser = 1;
                    m_bHighDrive = 1;
                }
            }
            break;
        default:
            ccBoss::Affect();
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss03", Affect__8ccBoss03Fv);
#endif
int ccBoss03::CheckEpitaph()
{
    return m_bEpitaph;
}
void ccBoss03::Action()
{
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss03", lit1367_6AAFB8);
void ccBoss03::Think()
{
    switch (actNum) {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
        OnThinkDmg0();
        break;
    case 2:
        OnThinkDmg0();
        break;
    case 7:
        OnThinkDash();
        break;
    case 20:
        OnThinkLeafDrop();
        break;
    case 23:
        OnThinkLeafCountDown();
        break;
    case 4:
        OnThinkWave();
        break;
    case 25:
        OnThinkLaser();
        break;
    case 12:
        OnThinkEpitaph();
        break;
    case 14:
        OnThinkDie();
        break;
    case 26:
        OnThinkLeafGrow();
        break;
    case 21:
        OnThinkWander();
        break;
    case 27:
        OnThinkRise();
        break;
    case 28:
        OnThinkFall();
        break;
    case 22:
        OnThinkStop();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 29:
        OnThinkReturn();
        break;
    case 30:
        OnThinkDestroyLeaf();
        break;
    case 31:
        OnThinkNeedle();
        break;
    case 5:
        OnThinkDataDrainAtk();
        break;
    case 18:
        OnThinkChase();
        break;
    case 11:
        OnThinkDataDrain();
        break;
    case 13:
        OnThinkEpitaphWave();
        break;
    }
}
void ccBoss03::Slave()
{
    int i;
    ccBoss03Leaf* leaf;
    int j;

    for (i = 0; i < 4; i++) {
        if (slaveNum[i]) {
            leaf = (ccBoss03Leaf*)slaveCtrl[i];

            for (j = 0; j < slaveNum[i]; j++) {
                if (!leaf->CheckExit()) {
                    leaf->OnDraw();
                }
                leaf->Main();
                leaf++;
            }
        }
    }
}
#ifdef NON_MATCHING
// SelectTarget's float argument loads after the pattern index.
int ccBoss03::ExecPatternIndex(int* tbl, int _index)
{
    int index;
    int pattern;
    int id;
    ccChar* cp;

    index = _index;
    pattern = tbl[index++];
    if (pattern == -1) {
        _index = index = 1;
        pattern = tbl[0];
    }
    patNum = pattern;
    switch (pattern) {
    case 2: {
        int st = tbl[index++];

        m_stopTime = st;
        m_stopCounter = 0;
        ChangeAction(12, 3, 4);
    }
        break;
    case 1:
        if (CheckEpitaph()) {
            ChangeAction(13, 3, 4);
        }
        else {
            ChangeAction(4, 3, 4);
        }
        break;
    case 9:
    case 11:
    case 10:
        if (pattern == 9 || pattern == 10) {
            targetChar = SelectTarget(patTbl[index++], 999999.0f);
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
            int s[3] = { 0x9D, 0x9E, 0xA0 };

            id = s[abs(ccRand() % 3)];
            cp = this;
        }
        else {
            id = patTbl[index++];
            // FAKEMATCH: both arms pick the boss, but retail keeps the pattern 9 test.
            if (pattern == 9) {
                cp = this;
            }
            else {
                cp = this;
            }
        }
        ccItemSkillCompel(cp, targetChar, id, 1);
        ExecPattern(2, -2, 0, 0);
        break;
    default:
        index = ccBoss::ExecPatternIndex(tbl, _index);
        break;
    }
    return index;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss03", ExecPatternIndex__8ccBoss03FPii);
#endif
void ccBoss03::ChangeAction(short n, short forbid, int af)
{
    int chg;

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
        if (af && actNum != 25 && actAnmTbl[actNum]) {
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(actAnmTbl[actNum], 0), 0);
            if (!CheckEpitaph()) {
                SetupLeafObjPtr();
            }
            if (actNum == 0) {
                m_bIsNeutralAnm = 1;
            }
            else if (actNum == 12) {
                if (m_bUseAfterImage) {
                    int max = m_aiMngr.maxAfterImgs;

                    InitAfterImage(anm, max);
                }
            }
            else {
                m_bIsNeutralAnm = 0;
            }
        }
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss03", SetupLeafObjPtr__8ccBoss03Fv);
// Leaf frames end in "af" or a two-digit number; returns that leaf's slot.
int ccBoss03::_GetLeafIndex(ccSubstSearchTbl* tbl)
{
    ccChunkIndex* index;
    char* name;
    char* p;
    int len;

    switch (tbl->ccstag) {
    case 0x900:
        index = ((ccClump*)tbl->adrs)->index;
        break;
    case 0x100:
        index = ((ccObj*)tbl->adrs)->index;
        break;
    case 0x800:
        index = ((ccModel*)tbl->adrs)->index;
        break;
    case 0x200:
        index = ((ccMaterial*)tbl->adrs)->chunk->index;
        break;
    case 0xB00:
        // FAKEMATCH: retail keeps an empty block here; the original statement is unknown.
        name = 0;
        break;
    case 0xE00:
        index = ((ccEffObj*)tbl->adrs)->index;
        break;
    case 0xD00:
        index = ((ccObj*)tbl->adrs)->index;
        break;
    default:
        index = 0;
        break;
    }
    name = index->name;
    len = strlen(name);
    if (len < 2) {
        return -1;
    }
    p = name + (len - 2);
    if (p[0] == 'a' && p[1] == 'f') {
        return 0;
    }
    if (p[0] == '0' && p[1] == '1') {
        return 1;
    }
    if (p[0] == '0' && p[1] == '2') {
        return 2;
    }
    if (p[0] == '0' && p[1] == '3') {
        return 3;
    }
    if (p[0] == '0' && p[1] == '4') {
        return 4;
    }
    if (p[0] == '0' && p[1] == '5') {
        return 5;
    }
    if (p[0] == '0' && p[1] == '6') {
        return 6;
    }
    if (p[0] == '0' && p[1] == '7') {
        return 7;
    }
    if (p[0] == '0' && p[1] == '8') {
        return 8;
    }
    if (p[0] == '0' && p[1] == '9') {
        return 9;
    }
    if (p[0] == '1' && p[1] == '0') {
        return 10;
    }
    if (p[0] == '1' && p[1] == '1') {
        return 11;
    }
    return -1;
}
void ccBoss03::OnFireEnd()
{
    ccBoss03Leaf* leaf = (ccBoss03Leaf*)slaveCtrl[0];
    int i;

    for (i = 0; i < 12; i++) {
        if (leaf->m_bDrop && !leaf->CheckExit()) {
            return;
        }
        leaf++;
    }
    m_bExplosion = 0;
    ChangeAction(28, 3, 4);
    {
        ccSkillParam sp;

        sp = *ccGetBossSkillParam(10);

        sp.atk = m_explodeLeafNum * 300 / 7;
        ccBossSkillDamage(this, targetPos, &sp);
    }
    bossBlur->SetAbgr(0x48808080);
}
void ccBoss03::PreDrawAnm()
{
    switch (actNum) {
    case 26:
        if (m_growInterval-- == 0 ? 1 : 0) {
            anmStatus = anm->AnimateForward();
            m_growInterval = 3;
        }
        anm->SetMatrix_PosRotZYX(pos, dirc);
        SetLocalTp(anm, 1.0f);
        break;
    case 25:
        if (actProccess != 1) {
            anmStatus = anm->AnimateForward();
            anm->SetMatrix_PosRotZYX(pos, dirc);
        }
        if (actProccess == 2) {
            ccBoss03LaserShock* shock = m_laserShock;
            unsigned int frame = anm->frameNow;

            if (frame >= 100) {
                int i;
                int n = (frame - 100) / 15 * 2;

                if (n > 11) {
                    n = 11;
                }
                for (i = 0; i < n + 1; i++) {
                    shock->SetDirc(dirc);
                    shock->Draw();
                    shock++;
                }
            }
        }
        break;
    default:
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX(pos, dirc);
        break;
    }
    if (!CheckEpitaph() && actNum != 26) {
        ccBoss03Leaf* leaf;
        int i;

        leaf = (ccBoss03Leaf*)slaveCtrl[0];
        if (leaf->m_objLeaf) {
            for (i = 0; i < 12; i++) {
                if (leaf->m_bDrop) {
                    SetFrameTransparency(leaf->m_objLeaf, 0.0f);
                }
                leaf++;
            }
        }
        leaf = (ccBoss03Leaf*)slaveCtrl[0];
        if (leaf->m_objLight) {
            for (i = 0; i < 12; i++) {
                if (leaf->m_bDrop) {
                    SetFrameTransparency(leaf->m_objLight, 0.0f);
                }
                leaf++;
            }
        }
    }
}
void ccBoss03::OnExitLeaf()
{
    int i;
    ccBoss03Leaf* leaf = (ccBoss03Leaf*)slaveCtrl[0];
    int act = CheckActNum();

    if (act == 27 || act == 28) {
        return;
    }
    for (i = 0; i < 12; i++) {
        if (!leaf->m_bDrop || !leaf->CheckExit()) {
            return;
        }
        leaf++;
    }
    leaf = (ccBoss03Leaf*)slaveCtrl[0];
    for (i = 0; i < 12; i++) {
        leaf->m_bDrop = 0;
        leaf++;
    }
    ChangeAction(26, 3, 4);
    m_bNoLeaf = 0;
}
void ccBoss03::OnThinkNeutral()
{
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    ccSetDirc(&dirc[2], targetDirc, 0x100);
    if (actCount++ == 0) {
        m_atkWait = abs(ccRand() & 0x3D);
    }
    moveSpd = 0.0f;
    targetChar = SelectTarget(0, 999999.0f);
    if (!targetChar) {
        if (m_bPrepareExplodeAll) {
            ccBoss03Leaf* leaf = (ccBoss03Leaf*)slaveCtrl[0];
            int i;

            for (i = 0; i < 12; i++) {
                leaf[i].Order(27);
            }
        }
        return;
    }
    CalcTargetInfo();
    if (!m_dmgCount) {
        ChangeAction(31, 3, 4);
        m_dmgCount = (ccRand() & 0x1F) + 50;
        return;
    }
    if (m_bPrepareExplodeAll) {
        ChangeAction(27, 3, 4);
        m_bPrepareExplodeAll = 0;
        return;
    }
    if (m_bDropping) {
        ChangeAction(20, 3, 4);
        return;
    }
    if (m_breserveLaser) {
        int cnt;
        int i;
        ccBoss03Leaf* leaf;

        leaf = (ccBoss03Leaf*)slaveCtrl[0];
        for (i = 0, cnt = 0; i < 12; i++) {
            if (leaf->m_bDrop) {
                cnt++;
            }
            leaf++;
        }
        if (cnt == 0) {
            if (m_bHighDrive && m_laserCount > 0) {
                ChangeAction(5, 3, 4);
                m_laserCount = 0;
                m_breserveLaser = 0;
                m_bReserveLeafDrop = 1;
                return;
            }
            ChangeAction(25, 3, 4);
            m_breserveLaser = 0;
            m_bReserveLeafDrop = 1;
            m_laserCount++;
            return;
        }
        ChangeAction(30, 3, 4);
        return;
    }
    if (m_bReserveLeafDrop) {
        int cnt;
        int i;
        ccBoss03Leaf* leaf;

        leaf = (ccBoss03Leaf*)slaveCtrl[0];
        for (i = 0, cnt = 0; i < 12; i++) {
            if (leaf->m_bDrop) {
                cnt++;
            }
            leaf++;
        }
        if (cnt == 12) {
            if (GetPP() > GetMaxPP() >> 2) {
                m_breserveLaser = 1;
            }
            else {
                m_bReserveLeafDrop = 1;
            }
            ChangeAction(26, 3, 4);
            return;
        }
        m_bReserveLeafDrop = 0;
        ChangeAction(20, 3, 4);
        return;
    }
    m_bReserveLeafDrop = 1;
    ChangeAction(20, 3, 4);
}
void ccBoss03::OnThinkEpitaph()
{
    actCount++;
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
}
void ccBoss03::OnThinkDataDrain()
{
    ccBoss03Leaf* leaf;
    int i;

    cheatHP = 0;
    m_bEpitaph = 1;
    ChangeAction(12, 3, 4);
    moveSpd = 0.0f;
    leaf = (ccBoss03Leaf*)slaveCtrl[0];
    for (i = 0; i < 12; i++) {
        leaf->Order(0x1B);
        leaf++;
    }
}
inline void FadeOutOf(ccAnimateObject* a, float s)
{
    a->SetFade(s, 0.5f, 15.0f);
}

void ccBoss03::OnThinkChase()
{
    int count = actCount++;

    switch (actProccess) {
    case 0:
        SpdUp(150.0f, 150.0f);
        EraseCmndTarget();
        FadeOutOf(&m_animateChase, transparency);
        ccSeOn3D(0xE5, pos);
        actProccess++;
        break;
    case 1:
        if ((count & 3) == 3) {
            EntryAfterImage(&m_eai);
            if (count == 6) {
                ccSeOn3D(0x39, pos);
            }
        }
        if (ccCheckTarget(targetChar)) {
            moveDirc = targetDirc;
            if (targetDist < 150.0f) {
                ChangeNextPattern();
                goto end;
            }
        }
        else {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar)) {
                ExecPattern(2, -1, 0, 0);
                goto end;
            }
            CalcTargetInfo();
        }
        if (count >= 120) {
            actProccess++;
        }
        dirc[2] = moveDirc;
        m_animateChase.AnimateFade();
        setTransparency = m_animateChase.m_transparency;
        break;
    case 2:
    end:
        setTransparency = 1.0f;
        EntryCmndTarget();
        break;
    }
}
#ifdef NON_MATCHING
// Float argument setup for EntryFlash and SpdDown is scheduled differently.
void ccBoss03::OnThinkEpitaphWave()
{
    int aws;

    switch (actProccess) {
    case 0:
        m_anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);
        actProccess++;
        ccSeOn3D(0xDF, pos);
        break;
    case 1:
        if (actCount++ == 60) {
            ccBossSkillDamage(this, pos, 12);
        }
        if (anm->frameNow == 30) {
            ccSeOn3D(0xE0, pos);
        }
        if (actCount >= 35) {
            if (actCount == 36) {
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);
                scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            }
            aws = m_anmw->AnimateForward();
            m_anmw->frameSpd = 0x200;
            m_anmw->SetMatrix_PosRotZYX(pos, dirc);
            DrawParts(m_anmw, 0);
            if (aws && anmStatus) {
                ChangeAction(12, 3, 4);
            }
        }
        break;
    }
    SpdDown(0.0f, 5.0f);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss03", OnThinkEpitaphWave__8ccBoss03Fv);
#endif
void ccBoss03::OnThinkDataDrainAtk()
{
    int pn;

    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ChangeAction(0, 3, 4);
            break;
        }
        CalcTargetInfo();
        LockPlayer(0);
        pn = ccPartyManager.CheckMemberID(targetChar->base->id);
        OpenBossMenu(ccMenu, 46, pn);
        actProccess++;
        break;
    case 1:
        if (ccMenu->CheckMenuType() == -1) {
            if (ccCheckTarget(targetChar)) {
                targetChar->EntryAffect(this, 13, 0, 0, 0);
            }
            UnlockPlayer();
            ChangeAction(0, 3, 4);
        }
        break;
    }
}
void ccBoss03::OnThinkNeedle()
{
    sceVu0FVECTOR p;
    sceVu0FVECTOR v;
    sceVu0FMATRIX m;
    sceVu0FVECTOR np[3];
    sceVu0FVECTOR tpos;

    sceVu0UnitMatrix(m);
    p[0] = 0.0f;
    p[1] = -465.0f;
    p[2] = 200.0f;
    p[3] = 1.0f;
    sceVu0TransMatrix(m, m, p);
    sceVu0RotMatrixZ(m, m, dirc[2]);
    sceVu0TransMatrix(m, m, posP);
    ZERO_VECTOR(v);
    sceVu0ApplyMatrix(v, m, v);
    ccTransPosP2W(p, v);
    switch (actProccess) {
    case 0:
        if (ccCheckTarget(targetChar) == 0) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!targetChar) {
                ChangeAction(0, 3, 0);
                break;
            }
        }
        actProccess++;
        break;
    case 1:
        if (actCount++ > 20) {
            sceVu0CopyVector(tpos, targetPos);
            sceVu0CopyVector(np[0], tpos);
            ZERO_VECTOR(np[2]);
            ZERO_VECTOR(np[1]);
            np[1][0] = 500.0f;
            ccBossEffNeedleCreate(p, 0.0f, 50.0f, 0.3f, 0x80, 3, 15, 15);
            actProccess++;
            actCount = 0;
        }
        break;
    case 2:
        if (actCount++ == 2) {
            ccBossSkillDamage(this, p, 11);
        }
        if (actCount >= 35) {
            ChangeAction(0, 3, 4);
        }
        break;
    }
}
void ccBoss03::OnThinkDie()
{
    switch (actProccess) {
    case 0:
        ccDeleteCmnd(this);
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        m_effDead = BeginDeadEffect(2500.0f, 2500.0f);
        // FAKEMATCH: a provisional declaration alters MWCC's float argument order.
        struct zzSw_0 {
            int a;
        };
        m_animateDead.SetFade(1.0f, 0.0f, 30.0f);
        actProccess++;
        break;
    case 1:
        if (m_effDead && !m_effDead->m_bEnabled) {
            m_effDead = 0;
            actProccess++;
        }
        break;
    case 2:
        setTransparency = transparency = m_animateDead.m_transparency;
        if (m_animateDead.AnimateFade()) {
            OnExit();
        }
        break;
    }
}
void ccBoss03::OnThinkReturn()
{
    SpdUp(10.0f, 10.0f);
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }
    if (!IsValidArea(posP)) {
        moveDirc = centerDirc;
    }
    else if (centerDist <= 100.0f) {
        m_stopTime = 0;
        m_stopCounter = 0;
        ChangeAction(22, 3, 4);
    }
    ccSetDirc(&dirc[2], moveDirc, 0x100);
}
void ccBoss03::OnThinkStop()
{
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    if (StopCount(m_stopTime) && m_stopTime) {
        m_stopTime--;
    }
    if (!StopCount(m_stopTime) && !anm->frameNow) {
        if (CheckEpitaph()) {
            ChangeAction(12, 3, 4);
        }
        else {
            ChangeAction(0, 3, 4);
        }
        m_stopTime = 0;
        m_stopCounter = 0;
    }
}
void ccBoss03::OnThinkWander()
{
    SpdUp(10.0f, 10.0f);
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }
    if (!IsValidArea(posP)) {
        if (!CheckEpitaph()) {
            ChangeAction(29, 3, 4);
            return;
        }
        goto next;
    }
    if (actCount++ == 0) {
        moveDirc = centerDirc + ccRandF();
        if (moveDirc < -3.1415927f) {
            moveDirc += 6.2831855f;
        }
        if (moveDirc > 3.1415927f) {
            moveDirc -= 6.2831855f;
        }
        actProccess = (ccRand() & 0x1F) + 90;
    }
    if (actCount >= actProccess) {
        moveSpd = 0.0f;
        if (!CheckEpitaph()) {
            m_stopTime = 0;
            m_stopCounter = 0;
            ChangeAction(22, 3, 4);
            return;
        }
        goto next;
    }
    ccSetDirc(&dirc[2], moveDirc, 0x100);
    return;
next:
    ChangeNextPattern();
}
void ccBoss03::OnThinkDash()
{
    sceVu0FVECTOR v;

    SpdUp(50.0f, 50.0f);
    switch (actProccess) {
    case 0:
        EraseCmndTarget();
        actProccess++;
        ccSeOn3D(0xE5, pos);
    case 1:
        if ((actCount & 3) == 3) {
            EntryAfterImage(&m_eai);
            if (actCount == 6) {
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
        if (ccGetDist(posP, v) < 100.0f) {
            actProccess++;
        }
        dirc[2] = moveDirc;
        actCount++;
        break;
    case 2:
        EntryCmndTarget();
        ChangeNextPattern();
        setTransparency = 1.0f;
        break;
    }
}
void ccBoss03::OnThinkEscape()
{
    int count = actCount++;
    float d;

    if (count > 120) {
        EntryCmndTarget();
        ChangeNextPattern();
        return;
    }
    moveSpd = 30.0f;
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }
    if (count == 0) {
        actDirc[0] = moveDirc = centerDirc + ccRandF(3.1415927f);
        actDirc[2] = moveDirc;
        if (!(moveDirc <= 3.1415927f)) {
            moveDirc -= 6.2831855f;
        }
        else if (moveDirc < -3.1415927f) {
            moveDirc += 6.2831855f;
        }
        sceVu0CopyVector(actPos, pos);
    }
    if ((count & 0x1F) == 0x1F) {
        actProccess ^= 1;
        if (actProccess) {
            d = 0.5235988f + actDirc[2];
        }
        else {
            d = actDirc[2] - 0.5235988f;
        }
        if (!(d <= 3.1415927f)) {
            d -= 6.2831855f;
        }
        else if (d < -3.1415927f) {
            d += 6.2831855f;
        }
        actDirc[0] = d;
    }
    // Retail steers toward dirc[0], not the actDirc[0] target computed above.
    ccSetDirc(&moveDirc, dirc[0], 0x200);
    if (!IsValidArea(posP)) {
        ChangeNextPattern();
        return;
    }
    dirc[2] = moveDirc;
}
#ifdef NON_MATCHING
// Float argument setup for EntryFlash and SpdDown is scheduled differently.
void ccBoss03::OnThinkWave()
{
    int aws;

    switch (actProccess) {
    case 0:
        if (actCount++ == 0) {
            ccSeOn3D(0xDF, pos);
        }
        else if (actCount == 30) {
            ccSeOn3D(0xE0, pos);
        }
        if (actCount == 35) {
            m_anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
            actCount = 0;
            actProccess++;
            scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            ccBossEffWaveShockCreate(pos, dirc, 1.0f);
        }
        break;
    case 1:
        if (actCount++ == 25) {
            ccBossSkillDamage(this, pos, 12);
        }
        m_anmw->frameSpd = 0x200;
        aws = m_anmw->AnimateForward();
        m_anmw->SetMatrix_PosRotZYX(pos, dirc);
        worldman->SetActiveLayer(3);
        m_anmw->Draw();
        worldman->SetActiveLayer(5);
        if (anmStatus && aws) {
            ChangeAction(0, 3, 4);
        }
        break;
    }
    SpdDown(0.0f, 5.0f);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss03", OnThinkWave__8ccBoss03Fv);
#endif
#ifdef NON_MATCHING
// SpdUp's two equal float arguments load in the opposite order.
void ccBoss03::OnThinkLeafDrop()
{
    SpdUp(10.0f, 10.0f);
    m_bDropping = 1;
    ccSetDirc(&dirc[2], moveDirc, 0x100);
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        if (actProccess++ > 60) {
            ChangeAction(4, 3, 4);
            return;
        }
    }
    if (centerDist > 1490.0f) {
        moveDirc = 1.5707964f + centerDirc - 0.17453294f;
        ccSetDirc(&dirc[2], moveDirc, 0x100);
        return;
    }
    if (centerDist < 1480.0f) {
        moveDirc = 1.5707964f + centerDirc + 1.5707964f * (1.0f - centerDist / 1500.0f);
    }
    else {
        moveDirc = 1.5707964f + centerDirc;
    }
    if (m_actCnt++ >= 60) {
        int id;

        m_actCnt = 0;
        if ((id = EntryLeaf(24)) == -1) {
            m_actCnt = 0;
            m_bNoLeaf = 1;
            if (GetPP() > GetMaxPP() >> 2) {
                m_breserveLaser = 1;
            }
            else {
                m_bReserveLeafDrop = 1;
            }
            ChangeAction(0, 3, 4);
            return;
        }
        if (abs(id % 6) == 0) {
            ChangeAction(4, 3, 4);
            return;
        }
        if (id == 5) {
            int s[3] = { 0x9D, 0x9E, 0xA0 };

            targetChar = SelectTarget(3, 999999.0f);
            if (ccCheckTarget(targetChar) && !targetChar->condition.dead) {
                ccItemSkillCompel(this, targetChar, s[abs(ccRand() % 3)], 0);
            }
            ChangeAction(22, 3, 4);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss03", OnThinkLeafDrop__8ccBoss03Fv);
#endif
void ccBoss03::OnThinkLeafCountDown()
{
    if (m_actCnt++ >= 0) {
        int i;
        ccBoss03Leaf* leaf = (ccBoss03Leaf*)slaveCtrl[0];

        for (i = 0; i < 12; i++) {
            if (leaf->m_bDrop && !leaf->CheckExit()) {
                leaf->Order(25);
            }
            leaf++;
        }
        ChangeAction(0, 3, 4);
        m_actCnt = 0;
    }
}
void ccBoss03::OnThinkLeafGrow()
{
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    if (actCount == 1) {
        ccBoss03Leaf* leaf;
        int i;

        SetupLeafObjPtr();
        leaf = (ccBoss03Leaf*)slaveCtrl[0];
        for (i = 0; i < 12; i++) {
            leaf->Order(29);
            leaf++;
        }
        m_leafGrowSE = ccSeOn3DLoop(0xE6, pos);
    }
    if (actCount++ == 0) {
        m_growInterval = 0;
    }
    if (anmStatus) {
        ccBoss03Leaf* leaf = (ccBoss03Leaf*)slaveCtrl[0];
        int i;

        for (i = 0; i < 12; i++) {
            leaf->Order(30);
            leaf++;
        }
        m_bDropping = 0;
        if (m_leafGrowSE != -1) {
            ccSeOffLoop(0xE6, m_leafGrowSE);
        }
        m_leafGrowSE = -1;
        ChangeAction(0, 3, 4);
    }
}
void ccBoss03::OnThinkDmg0()
{
}
void ccBoss03::OnThinkDestroyLeaf()
{
    int i;

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    if (!anm->frameNow && actCount++ == 0) {
        for (i = 0; i < 12; i++) {
            ccBoss03Leaf* leaf = (ccBoss03Leaf*)slaveCtrl[0];
            int j;

            for (j = 0; j < slaveNum[0]; j++) {
                if (!leaf->m_bDrop) {
                    leaf->m_actCnt = 0;
                    leaf->OffExit();
                    leaf->Order(28);
                    leaf->CheckSlaveID();
                    break;
                }
                leaf++;
            }
        }
    }
}
void ccBoss03::OnThinkLaser()
{
    switch (actProccess) {
    case 0:
        if (actCount++ == 0) {
            LockPlayer(1);
            EraseCmndTarget();
            changeCamera(3);
            m_camID = 3;
            ZERO_VECTOR(moveVector);
            moveSpd = 0.0f;
            sceVu0CopyVector(m_vecPrevLaser, pos);
            sceVu0CopyVector(m_vecPrevDirc, dirc);
        }
        if (actCount == 5) {
            ccSeOn(0xDF);
        }
        if (pos[2] >= 1500.0f) {
            if (!anm->frameNow) {
                actProccess++;
                actCount = 0;
            }
            moveVector[2] = 0.0f;
        }
        else {
            moveVector[2] = 50.0f;
        }
        break;
    case 1:
        if (actCount++ == 0) {
            ccBoss03LaserShock* shock;
            int i;

            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(actAnmTbl[actNum], 0), 0);
            anm->AnimateForward();
            SetupLeafObjPtr();
            SetupLaserShock();
            shock = m_laserShock;
            for (i = 0; i < 12; i++) {
                sceVu0FVECTOR p;

                CopyWorldPos(p, shock->obj);
                shock++;
                ccBossEffThunderCreate(p);
            }
            ccSeOn(0x44);
        }
        else if (actCount == 40) {
            actProccess++;
            actCount = 0;
        }
        break;
    case 2:
        if (anmStatus) {
            pos[2] = 0.0f;
            actProccess++;
            actCount = 0;
            sceVu0CopyVector(pos, m_vecPrevLaser);
            sceVu0CopyVector(dirc, m_vecPrevDirc);
            pos[2] = 0.0f;
            moveVector[2] = 0.0f;
        }
        break;
    case 3:
        if (pos[2] <= 0.0f) {
            ccBossSkillDamage(this, targetPos, 9);
            moveVector[2] = 0.0f;
            pos[2] = 0.0f;
            m_camID = 1;
            changeCamera(1);
            UnlockPlayer();
            EntryCmndTarget();
            ChangeAction(0, 3, 4);
            actProccess++;
        }
        break;
    }
    if (actProccess) {
        switch (anm->frameNow) {
        case 120:
        case 135:
        case 150:
        case 165:
        case 175:
        case 190:
            ccSeOnNote(0x3D, 0x48);
            break;
        case 127:
        case 142:
        case 157:
        case 172:
        case 187:
        case 202:
            ccSeOnNote(0x38, 0x46);
            break;
        case 222:
            ccSeOn(0x28);
            break;
        }
    }
}
void ccBoss03::OnThinkRise()
{
    switch (actProccess) {
    case 0:
        if (actCount++ == 0) {
            m_explodeLeafNum = 0;
            bossBlur->SetAbgr(0x60808080);
            changeCamera(3);
            m_camID = 3;
            ZERO_VECTOR(moveVector);
            moveSpd = 0.0f;
            LockPlayer(1);
            EraseCmndTarget();
            ccSeOnNote(0x3D, 0x24);
        }
        moveVector[2] = 250.0f;
        if (pos[2] >= 5000.0f) {
            moveVector[2] = 0.0f;
            actProccess++;
            actCount = 0;
        }
        else if (pos[2] >= 2000.0f) {
            moveVector[2] = 10.0f + (5000.0f - pos[2]) / 6.0f;
        }
        break;
    case 1:
        moveVector[2] = 0.0f;
        if (actCount++ >= 15) {
            actCount = 0;
            actProccess++;
        }
        break;
    default:
        actCount++;
        if (actProccess == 2 && actCount >= 5) {
            scFadeDef->EntryFlash2(60, 60, 0x80E0FFFF);
            actProccess++;
        }
        if (actCount == 5) {
            ccBoss03Leaf* leaf;
            int i;

            actCount = 0;
            leaf = (ccBoss03Leaf*)slaveCtrl[0];
            for (i = 0; i < 12; i++) {
                if (!leaf->CheckExit() && leaf->m_bDrop && !leaf->m_bExplode) {
                    leaf->Order(26);
                    m_explodeLeafNum++;
                    return;
                }
                leaf++;
            }
        }
        break;
    }
}
void ccBoss03::OnThinkFall()
{
    switch (actProccess) {
    case 0:
        moveVector[2] = -50.0f;
        if (pos[2] <= 0.0f) {
            moveVector[2] = 0.0f;
            actProccess++;
            pos[2] = m_fPrevRise;
        }
        break;
    case 1:
        moveVector[2] = 0.0f;
        if (actCount++ >= 30) {
            actProccess++;
            actCount = 0;
        }
        break;
    case 2: {
        int cnt;
        int i;
        ccBoss03Leaf* p;
        ccBoss03Leaf* leaf;

        changeCamera(1);
        m_camID = 1;
        UnlockPlayer();
        EntryCmndTarget();
        pos[2] = 0.0f;
        leaf = (ccBoss03Leaf*)slaveCtrl[0];
        p = leaf;
        for (i = 0, cnt = 0; i < 12; i++) {
            if (p->m_bDrop) {
                cnt++;
            }
            p++;
        }
        if (cnt == 12) {
            for (i = 0; i < 12; i++) {
                leaf[i].m_bDrop = 0;
            }
            ChangeAction(26, 3, 4);
        }
        else {
            ChangeAction(0, 3, 4);
        }
        actProccess++;
        break;
    }
    }
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss03", lit2059_6AB070);
static char* Boss03SlaveAnmTbl[24] = {
    "ANM_ex31atc0", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex31atc0", 0, 0, 0, 0,
};
ccBoss03Leaf::ccBoss03Leaf()
{
    SetBaseParam(ccGetBossParam(11), &param);
    cheatHP = 0;
    actAnmTbl = Boss03SlaveAnmTbl;
    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = 300.0f;
    bodyHit.height = 300.0f;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);
    ccsc = ccStream::GetCCSAdrs("x31");
    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_ex31leaf", 0));
    anm = new ccAnm;
    anm->ApplyClump(clump, ccsc);
    ChangeAction(0, 3, 4);
    m_effExp = 0;
    m_cmpShock = 0;
    m_effExp = new ccEffObj((ccEffChunk*)ccscEff->GetChunkAdrsF("EFF_ex31exp2", 0));
    m_cmpShock = new ccClump((ccClumpChunk*)ccscEff->GetChunkAdrsF("CMP_ex31les2", 0));
    m_bAnmEnd = 0;
    m_actCnt = 0;
    m_bPrepareExplode = 0;
    m_bBlink = 0;
    m_blinkInterval = 0;
    m_bExplode = 0;
    m_charge = 0;
    m_animateBlink.m_transparency = m_animateBlink.m_scale[0] = m_animateBlink.m_scale[1] = m_animateBlink.m_scale[2] = 0.0f;
    m_bDrop = 0;
    {
        ENTRYAFTERIMAGE_T* t = &m_eai;

        t->color = 0x5050FF;
        t->transparency = 0.5f;
        t->transSpd = -1.0f / 60.0f;
        t->colorAlpha = 100.0f;
        t->es[0] = t->ss[0] = t->ss[1] = t->ss[2] = t->ss[3] = 1.0f;
        t->es[1] = 4.0f;
        t->es[2] = 2.0f;
        t->es[3] = 1.0f;
        t->scaleTime = 30.0f;
    }
    InitAfterImage(anm, 0x100);
}
ccBoss03Leaf::~ccBoss03Leaf()
{
    delete anm;
    delete m_effExp;
    delete m_cmpShock;
    delete clump;
}
void ccBoss03Leaf::Move()
{
    float spd;

    ccTransPosW2P(posP, pos);
    spd = moveSpd;
    if (spd != 0.0f) {
        posP[0] += spd * sinf(moveDirc);
        posP[1] -= spd * cosf(moveDirc);
    }
    sceVu0AddVector(posP, posP, moveVector);
    ccTransPosP2W(pos, posP);
    bodyHit.SetHitSW(bodyHitSW);
    if (bodyHitSW) {
        sceVu0CopyVector(bodyHit.pos, pos);
        if (bodyHit.CollisionDetection()) {
            bodyHit.offset[2] = 0.0f;
            sceVu0AddVector(pos, pos, bodyHit.offset);
            sceVu0AddVector(posP, posP, bodyHit.offset);
            sceVu0CopyVector(bodyHit.pos, pos);
        }
    }
}
void ccBoss03Leaf::Main()
{
    if (!exit) {
        CalcReal(0);
        CalcTargetInfo();
        if (stop) {
            stopCount++;
            if (stopCount > 60) {
                stopCount = 0;
                stop = 0;
            }
            moveSpd = 0.0f;
        }
        else {
            stopCount = 0;
        }
        Think();
        Action();
        Move();
        if (drawSW) {
            PreDrawAnm();
            Draw();
            DrawAfterImages();
        }
        Slave();
    }
}
void ccBoss03Leaf::PreDrawAnm()
{
    switch (actNum) {
    case 19:
        SetLocalTp(anm, 1.0f);
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX(pos, m_vecRot);
        break;
    case 21:
        m_exp.SetMatrix_PosRotZYX(pos, dirc);
        anmStatus = m_exp.Draw();
        break;
    case 14:
        anmStatus = anm->AnimateForward();
        SetLocalTp(anm, 0.0f);
        break;
    case 23:
        m_transparency -= m_transSpd;
        if (m_transparency < 0.0f) {
            m_transparency = 0.0f;
        }
        setTransparency = transparency = m_transparency;
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX(pos, m_vecRot);
        break;
    default:
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX(pos, dirc);
        break;
    }
}
void ccBoss03Leaf::Affect()
{
    signed short hp;
    signed short mhp;
    signed short p0;

    if (!lockPlayer) {
        mhp = maxHP;
        hp = HP;
        p0 = affectParam[0];
        switch (affectType) {
        case 1:
        case 3:
            ccEntryFlyFontNum(2, (int)p0, pos, 1.4f, 1.5f, -20);
            if (p0 >= 0) {
                if (cheatHP) {
                    hp -= p0 / 10;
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
                    ChangeAction(14, 2, 4);
                }
                else if (affectType == 1) {
                    ChangeAction((unsigned char)((ccSys->count & 1) ? 1 : 2), 0, 4);
                }
                HP = hp;
            }
            break;
        default:
            ccBoss::Affect();
            break;
        }
    }
}
void ccBoss03Leaf::Think()
{
    switch (actNum) {
    case 0:
        if (orderNum) {
            sceVu0CopyVector(pos, master->pos);
            sceVu0CopyVector(dirc, master->dirc);
            OnDraw();
            m_actCnt = 0;
            ChangeAction(19, 3, 4);
        }
        break;
    case 7:
        if (actCount++ > 120) {
            OnExit();
            OffDraw();
            ChangeAction(0, 3, 4);
        }
        break;
    case 14:
        OnThinkDie();
        break;
    case 19:
        OnThinkDrop();
        break;
    case 21:
        OnThinkFire();
        break;
    case 22:
        OnThinkCountDown();
        break;
    case 23:
        OnThinkDestroy();
        break;
    }
}
void ccBoss03Leaf::DeadEffect()
{
    ccParticleGenerator* gp;
    ccParticleGeneratorParam* gen;
    ccParticleForceFieldParam* ff;
    sceVu0FVECTOR param;
    sceVu0FVECTOR v;

    ccSeOn3DNote(0x68, pos, 0x24);
    gen = &g_leafDeadGen;
    ff = &g_leafDeadFF;
    gp = new ccParticleGenerator(gen, ff, 0, 0, 0);
    sceVu0CopyVector(gp->pos, pos);
    gp->pTexMod = 0x6C;
    startParticleGenerator(gp);
    ZERO_VECTOR(param);
    param[0] = 0.5f;
    param[1] = 1.0f;
    param[3] = 40.0f;
    sceVu0CopyVector(v, pos);
    v[2] += 50.0f;
    ccBossEffAutoSamonRingCreate(v, dirc, param, 0xC3);
}
void ccBoss03Leaf::OnThinkDie()
{
    switch (actProccess) {
    case 0:
        m_exitAlpha = 1.0f;
        actProccess++;
        ccDeleteCmnd(this);
        m_leafMarker.SetForbid(1);
        ClearCondition();
        DeadEffect();
        break;
    case 1:
        m_exitAlpha -= 1.0f / 30.0f;
        if (m_exitAlpha < 0.0f) {
            m_exitAlpha = 0.0f;
            OnExit();
        }
        setTransparency = transparency = m_exitAlpha;
        break;
    default:
        actProccess = 1;
        break;
    }
}
void ccBoss03Leaf::Init()
{
    sceVu0FVECTOR rot;

    ZERO_VECTOR(rot);
    CopyWorldPos(pos, m_objLeaf);
    pos[2] = 0.0f;
    sceVu0CopyVector(dirc, master->dirc);
    sceVu0CopyVector(m_vecRot, dirc);
    sceVu0UnitMatrix(m_matDrop);
    rot[2] = dirc[2];
    sceVu0RotMatrix(m_matDrop, m_matDrop, rot);
    if (slaveID & 1) {
        anm->SetAnm(ccsc, "ANM_ex31atc1", 0);
    }
    else {
        anm->SetAnm(ccsc, "ANM_ex31atc0", 0);
    }
    sceVu0CopyMatrix(m_matLeaf, m_objLeaf->lwMatrix);
    m_bAnmEnd = 0;
    HP = maxHP;
    m_bDrop = 1;
    m_bExplode = 0;
}
void ccBoss03Leaf::OnThinkDrop()
{
    float d;
    sceVu0FVECTOR dp;
    sceVu0FVECTOR v;
    sceVu0FVECTOR p;

    if (anmStatus) {
        SetBlinkTime(30);
        m_expCntr = 450;
        m_expAlpha = 0.0f;
        m_expBaseAlpha = 0.0f;
        m_expAlphaSpd = 100.0f / m_expCntr;
        m_actCnt = 0;
        m_bPrepareExplode = 0;
        m_expScale = 1.0f;
        m_expScaleSpd = 1.0f / m_expCntr;
        SetBlinkTime(30);
        ChangeAction(22, 3, 4);
        ZERO_VECTOR(v);
        if (CheckSlaveID() & 1) {
            d = 137.6f;
        }
        else {
            d = -137.6f;
        }
        v[0] = d * cosf(dirc[2]);
        v[1] = d * sinf(dirc[2]);
        ccTransPosW2P(p, pos);
        sceVu0AddVector(p, p, v);
        ccTransPosP2W(pos, p);
        sceVu0CopyVector(posP, p);
        sceVu0CopyVector(bodyHit.pos, pos);
        sceVu0CopyVector(dp, pos);
        if (CheckSlaveID() & 1) {
            anm->SetAnm(ccsc, "ANM_ex31lea1", 0);
        }
        else {
            anm->SetAnm(ccsc, "ANM_ex31lea0", 0);
        }
        ccEnemyEffDust(dp, 30, 4.0f);
        ccSeOn3DNote(0x38, pos, 0x48);
        m_leafMarker.SetForbid(0);
        ccEntryCmnd(this);
    }
}
void ccBoss03Leaf::OnThinkFire()
{
    if (anmStatus) {
        OnExit();
        ((ccBoss03*)master)->OnFireEnd();
    }
}
void ccBoss03Leaf::OnThinkCountDown()
{
    ccBoss03* boss = (ccBoss03*)master;
    sceVu0FVECTOR p;
    sceVu0FVECTOR offset;
    int fp[4];
    sceVu0FVECTOR mp;
    sceVu0FVECTOR scale;

    if (!m_bPrepareExplode && actCount++ >= 0) {
        if (CheckBlink()) {
            SetBlinkTime((unsigned int)(m_expCntr * 15 * 2) / 450);
            if (m_bBlink) {
                // FAKEMATCH: retail computes and clamps this note but never uses it.
                char n = 10 - (char)(m_expCntr * 10 / 450 / 2);

                if (n > 10) {
                    n = 10;
                }
            }
            EntryAfterImageAnm(anm, pos, dirc, &m_eai);
        }
        if (m_blinkBaseTime) {
            m_expAlphaSpd = (100.0f - m_expBaseAlpha) / m_blinkBaseTime;
            m_expScaleSpd = 0.5f / m_blinkBaseTime;
        }
        if (m_bBlink) {
            m_expAlpha -= m_expAlphaSpd;
            m_expScale -= m_expScaleSpd;
        }
        else {
            m_expAlpha += m_expAlphaSpd;
            m_expScale += m_expScaleSpd;
        }
        if (m_expScale < 1.0f) {
            m_expScale = 1.0f;
        }
        m_expBaseAlpha += 0.11111111f;
        if (!(m_expBaseAlpha <= 50.0f)) {
            m_expBaseAlpha = 50.0f;
        }
        if (!(m_expAlpha <= 100.0f)) {
            m_expAlpha = 100.0f;
        }
        else if (m_expAlpha < m_expBaseAlpha) {
            m_expAlpha = m_expBaseAlpha;
        }
        if (m_expCntr-- == 0) {
            m_expCntr = 0;
            PrepareExplode();
            if (boss->CheckActNum() != 27) {
                boss->m_fPrevRise = boss->pos[2];
                if (boss->CheckActNum() == 4) {
                    boss->m_bPrepareExplodeAll = 1;
                }
                else if (boss->stop || boss->condition.hold) {
                    boss->m_bPrepareExplodeAll = 1;
                }
                else {
                    boss->m_bExplosion = 1;
                    boss->moveSpd = 0.0f;
                    boss->ChangeAction(27, 3, 4);
                    boss->m_bPrepareExplodeAll = 0;
                }
            }
            ccDeleteCmnd(this);
        }
    }
    ZERO_VECTOR(offset);
    sceVu0CopyVector(p, pos);
    offset[2] += 100.0f;
    if (ccCalcTagPos(p, fp, offset)) {
        font->SetType(1);
        font->SetColor(7);
        font->SetPos(fp[0], fp[1]);
        font->ctrl |= 0x10;
        font->MakeSignedNum(2, (long)((m_expCntr + 29) / 30.0f));
    }
    ZERO_VECTOR(offset);
    ZERO_VECTOR(scale);
    ZERO_VECTOR(mp);
    sceVu0CopyVector(mp, pos);
    scale[0] = scale[1] = scale[2] = 3.0f;
    m_leafMarker.m_transparency = m_expAlpha / 100.0f;
    sceVu0CopyVector(m_leafMarker.m_pos, mp);
    sceVu0CopyVector(m_leafMarker.m_scale, scale);
    m_leafMarker.Draw();
}
void ccBoss03Leaf::OnThinkDestroy()
{
    if (anmStatus) {
        OnExit();
    }
}
void ccBoss03Leaf::OnExit()
{
    exit = 1;
    NotifyLeafExit((ccBoss03*)master);
    ccDeleteCmnd(this);
    m_bPrepareExplode = 0;
}
void ccBoss03Leaf::PrepareExplode()
{
    sceVu0UnitMatrix(m_matScale);
    sceVu0CopyMatrix(m_matExp, m_matScale);
    m_matScale[0][0] = m_matScale[1][1] = m_matScale[2][2] = 1.5f;
    m_bPrepareExplode = 1;
    ccDeleteCmnd(this);
    m_fShockScale = 1.0f;
    m_effExp->Init((ccEffChunk*)ccscEff->GetChunkAdrsF("EFF_ex31exp2", 0));
    m_exp.Init();
    m_leafMarker.SetForbid(1);
    ClearCondition();
}
#ifdef NON_MATCHING
// Order 28 materializes 1.0f after the frame-count conversion instead of before.
void ccBoss03Leaf::Order(int n)
{
    orderNum = n;
    switch (n) {
    case 24:
        m_actCnt = 0;
        ChangeAction(19, 3, 4);
        Init();
        ccSeOn3DNote(0xA9, pos, 0x32);
        m_leafMarker.InitAtOnce();
        sceVu0CopyVector(m_leafMarker.m_pos, pos);
        setTransparency = transparency = 1.0f;
        break;
    case 25:
        SetBlinkTime(30);
        m_expCntr = 450;
        m_expAlpha = 0.0f;
        m_expBaseAlpha = 0.0f;
        m_expAlphaSpd = 100.0f / m_expCntr;
        m_actCnt = 0;
        m_bPrepareExplode = 0;
        m_expScale = 1.0f;
        m_expScaleSpd = 1.0f / m_expCntr;
        SetBlinkTime(30);
        ChangeAction(22, 3, 4);
        break;
    case 26:
        m_actCnt = 0;
        m_bExplode = 1;
        PrepareExplode();
        ChangeAction(21, 3, 4);
        ccSeOnNote(0x23, 0x35);
        ccSeOn(0x38);
        break;
    case 27:
        if (m_charge && ccCheckParticleGenerator(m_charge)) {
            m_charge->ParticleKill();
            m_charge = 0;
        }
        m_leafMarker.SetForbid(1);
        OnExit();
        break;
    case 28:
        Init();
        SetFadeOut(1.0f);
        ChangeAction(23, 3, 4);
        break;
    case 29: {
        sceVu0FVECTOR p;
        ccParticleForceFieldParam* ff;

        ff = g_energyChargeForceField;
        if (m_charge && ccCheckParticleGenerator(m_charge)) {
            m_charge->ParticleKill();
        }
        CopyWorldPos(p, m_objLeaf);
        m_charge = new ccParticleGenerator(&g_energyChargeGenerator[1], ff, ff + 3, 0, 0);
        sceVu0CopyVector(m_charge->pos, p);
        startParticleGenerator(m_charge);
        break;
    }
    case 30:
        if (m_charge && ccCheckParticleGenerator(m_charge)) {
            m_charge->ParticleKill();
            m_charge = 0;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss03", Order__12ccBoss03LeafFi);
#endif
void ccBoss03Leaf::ChangeAction(short act, short forbid, int af)
{
    ccBoss::ChangeAction(act, forbid, af);
    if (af && actNum == 21) {
        anm->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_ex31exp1", 0), 0);
    }
    anmStatus = 0;
}
int ccBoss03Leaf::CheckBlink()
{
    if (m_blinkInterval-- <= 0) {
        m_blinkInterval = 0;
        m_bBlink ^= 1;
        return 1;
    }
    return 0;
}
void ccBoss03Leaf::SetBlinkTime(unsigned int t)
{
    m_blinkInterval = t;
    m_blinkBaseTime = t;
}
ccBoss03LeafExplode::ccBoss03LeafExplode()
{
    ccStream* ccsc = ccStream::GetCCSAdrs("xeffect");

    m_eff = new ccEffObj((ccEffChunk*)ccsc->GetChunkAdrsF("EFF_ex31exp2", 0));
    m_exp = new ccObj((ccObjChunk*)ccsc->GetChunkAdrsF("OBJ_ex31exp1", 0), 0, 0);
}
ccBoss03LeafExplode::~ccBoss03LeafExplode()
{
    delete m_eff;
    delete m_exp;
}
void ccBoss03LeafExplode::Init()
{
    m_stEff.alpha = m_stEff.baseAlpha = 0.8f;
    m_stEff.alphaSpd = -0.05f;
    m_stEff.scaleMax = 60.0f;
    m_stEff.scaleSpd = 5.0f;
    m_stEff.scale = 0.0f;
    m_stExp = m_stEff;
    m_stExp.alpha = 1.0f;
}
// Places a frame at a translation and marks it for recalculation. The name is ours.
static inline void SetFramePos(ccCoord* c, float* p)
{
    sceVu0UnitMatrix(c->matrix);
    sceVu0TransMatrix(c->matrix, c->matrix, p);
    c->matCalcSW = 1;
}

// Copies a matrix into a frame and marks it for recalculation. The name is ours.
static inline void SetFrameMatrix(ccCoord* c, sceVu0FMATRIX m)
{
    sceVu0CopyMatrix(c->matrix, m);
    c->matCalcSW = 1;
}

int ccBoss03LeafExplode::Draw()
{
    sceVu0FMATRIX m;
    sceVu0FVECTOR v;

    m_stEff.scale += m_stEff.scaleSpd;
    if (m_stEff.scale >= m_stEff.scaleMax) {
        m_stEff.alpha += m_stEff.alphaSpd;
    }
    if (!(m_stEff.alpha <= 1.0f)) {
        m_stEff.alpha = 1.0f;
    }
    else if (m_stEff.alpha < 0.0f) {
        m_stEff.alpha = 0.0f;
    }
    sceVu0UnitMatrix(m);
    sceVu0CopyVector(v, pos);
    v[2] += 100.0f;
    m[0][0] = m[1][1] = m[2][2] = m_stEff.scale;
    m_eff->eff.transparency = m_stEff.alpha;
    m_eff->eff.scaleX = m_stEff.scale;
    m_eff->eff.scaleY = m_stEff.scale;
    SetFramePos(m_eff, v);
    m_eff->UpdateLWMatrix();
    m_eff->eff.Draw(m_eff->lwMatrix[3], 0);

    m_stExp.scale += m_stExp.scaleSpd;
    if (m_stExp.scale >= m_stExp.scaleMax) {
        m_stExp.alpha += m_stExp.alphaSpd;
    }
    if (!(m_stExp.alpha <= 1.0f)) {
        m_stExp.alpha = 1.0f;
    }
    else if (m_stExp.alpha < 0.0f) {
        m_stExp.alpha = 0.0f;
    }
    m[0][0] = m[1][1] = m[2][2] = m_stExp.scale;
    SetFramePos(m_exp, pos);
    sceVu0MulMatrix(m, m_exp->matrix, m);
    SetFrameMatrix(m_exp, m);
    SetFrameTransparency(m_exp, m_stExp.alpha);
    m_exp->Draw(1.0f);
    if (m_stExp.alpha) {
        return 0;
    }
    return 1;
}
void ccBoss03LeafExplode::SetMatrix_PosRotZYX(float* _pos, float* _rot)
{
    sceVu0CopyVector(pos, _pos);
    sceVu0CopyVector(dirc, _rot);
}
ccBoss03LaserShock::ccBoss03LaserShock()
{
    m_ccs = ccStream::GetCCSAdrs("xeffect");
    obj = 0;
    eff = 0;
    transparency = 1.0f;
    eff = new ccEffObj((ccEffChunk*)m_ccs->GetChunkAdrsF("EFF_ex31les2", 0));
}
ccBoss03LaserShock::~ccBoss03LaserShock()
{
    delete eff;
}
void ccBoss03LaserShock::Init(ccObj* o, ccObj* l, int idx)
{
    m_index = idx;
    obj = o;
    leaf = l;
    transparency = 1.0f;
    CopyWorldPos(basePos, obj);
    m_bDraw = 0;
    m_actCount = 0;
}
void ccBoss03LaserShock::SetDirc(float* d)
{
    sceVu0CopyVector(dirc, d);
}
float ccBoss03LaserShock::Draw()
{
    int ret = 0;
    sceVu0FVECTOR p;
    sceVu0FVECTOR v;
    sceVu0FVECTOR lp;
    sceVu0FMATRIX m;
    sceVu0FVECTOR spd;
    sceVu0FVECTOR rot;

    CopyWorldPos(p, obj);
    CopyWorldPos(lp, leaf);
    sceVu0CopyVector(v, p);
    v[2] -= 2000.0f;
    sceVu0SubVector(v, v, p);
    sceVu0RotMatrix(m, leaf->matrix, dirc);
    sceVu0ApplyMatrix(v, m, v);
    sceVu0AddVector(v, v, p);
    if (ccHitCheckLM(p, v, 0x20000000) != -1.0f) {
        transparency -= 0.01f;
        if (transparency < 0.0f) {
            ret = 1;
            transparency = 0.0f;
        }
        eff->eff.transparency = transparency;
        eff->eff.scaleX = eff->eff.scaleY = 6.0f;
        SetFramePos(eff, v);
        eff->UpdateLWMatrix();
        eff->eff.Draw(eff->lwMatrix[3], 0);
        if (m_actCount++ == 5 && m_index % 3 == 0) {
            float scale = 45.0f;

            ZERO_VECTOR(rot);
            ZERO_VECTOR(spd);
            spd[2] = 10.0f;
            ccParticleExplode(v, spd, 5.0f, 1);
            spd[2] = 15.0f;
            ccParticleExplode(v, spd, 5.0f, 1);
            rot[0] = DEG2RAD(-0x4000);
            rot[2] = ccRandF(3.1415927f);
            effSmokeRock(v, rot, scale, 2, 2, -1);
            m_actCount = 0;
        }
    }
    m_bDraw = ret;
    return ret;
}
ccLeafMark::ccLeafMark()
{
    m_gpSmoke = 0;
    m_gpSmoke2 = 0;
    m_bInitAtOnce = 0;
}
ccLeafMark::~ccLeafMark()
{
    if (m_gpSmoke && ccCheckParticleGenerator(m_gpSmoke)) {
        m_gpSmoke->pauseFlag = 0;
        m_gpSmoke->ParticleKill();
    }
    if (m_gpSmoke2 && ccCheckParticleGenerator(m_gpSmoke2)) {
        m_gpSmoke2->pauseFlag = 0;
        m_gpSmoke2->ParticleKill();
    }
}
void ccLeafMark::Draw()
{
}
void ccLeafMark::InitAtOnce()
{
    if (!m_bInitAtOnce) {
        ccParticleGeneratorParam* gen;
        ccParticleForceFieldParam* ff;

        m_bInitAtOnce = 1;
        gen = &g_leafMarkerGen;
        ff = g_leafMarkerFF;
        m_gpSmoke = new ccParticleGenerator(gen, ff++, ff, 0, 0);
        SetSyncPos(m_gpSmoke, m_pos);
        SetTexMod(m_gpSmoke, 0x66);
        m_gpSmoke2 = new ccParticleGenerator(gen, ff++, ff, 0, 0);
        m_gpSmoke2->gSyncFlag = 1;
        SetSyncPos(m_gpSmoke2, m_pos);
        SetTexMod(m_gpSmoke2, 0x66);
        startParticleGenerator(m_gpSmoke);
        startParticleGenerator(m_gpSmoke2);
        SetPause(1);
    }
}
