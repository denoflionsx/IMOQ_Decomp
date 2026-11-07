#define CCCHAR_BOSS_PARAM

#include "include_asm.h"
#include "libvu0.h"
#include "stdlib.h"
#include "source/area.h"
#include "source/boss.h"
#include "source/bosscam.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/skillparam.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/thread.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

inline void CopyPosOf(float* d, ccChar* c)
{
    sceVu0CopyVector(d, c->pos);
}

inline void CopyDircOf(float* d, ccChar* c)
{
    sceVu0CopyVector(d, c->dirc);
}

class ccParticleGenerator {
public:
    void ParticleDelete();
};

class ccAnimateObject {
public:
    void SetScaleAnm(float s, float e, float t);
};

class ccEffectElement : public ccAnimateObject {
};

class ccJumpData {
public:
    /* 0x00 */ sceVu0FVECTOR sp;
    /* 0x10 */ sceVu0FVECTOR ep;
    /* 0x20 */ sceVu0FVECTOR cp;
    /* 0x30 */ float time;
}; /* size 0x40 */
typedef char check_size_ccJumpData[sizeof(ccJumpData) == 0x40 ? 1 : -1];

class ccBoss08Seed : public ccBoss {
public:
    /* 0x29350 */ ccParticleGenerator* m_gpCharge;
    /* 0x29360 */ ENTRYAFTERIMAGE_T m_eai;
    /* 0x293B0 */ ccIBossEff* m_effFlush;
    /* 0x293B4 */ int m_expCount;
    /* 0x293B8 */ int m_blinkTime;
    /* 0x293BC */ unsigned short m_rotSpeed[4];
    /* 0x293C4 */ int m_rangeOutFlag;
    /* 0x293C8 */ int m_explodeFlag;

    ccBoss08Seed();
    ~ccBoss08Seed();
    void Affect();
    void Main();
    void PreDrawAnm();
    void Think();
    void Order(int on);
    void OnThinkFly();
    void OnExit();
    void OnThinkCountDown();
    void OnThinkFire();
    void OnThinkDead();
}; /* size 0x293d0 */
typedef char check_size_ccBoss08Seed[sizeof(ccBoss08Seed) == 0x293d0 ? 1 : -1];

class ccBoss08 : public ccBoss {
public:
    /* 0x29350 */ ccBoss08Seed m_seedTbl[8];
    /* 0x1731D0 */ ccIBossEff* m_effFlash;
    /* 0x1731D4 */ ccIBossEff* m_bossEff;
    /* 0x1731D8 */ int m_stageEff;
    /* 0x1731DC */ float m_scale;
    /* 0x1731E0 */ int m_vibeType;
    /* 0x1731E4 */ int m_dmgCount;
    /* 0x1731E8 */ int m_vibeChanged;
    /* 0x1731F0 */ sceVu0FVECTOR m_vibeOffset;
    /* 0x173200 */ int m_preFlash;
    /* 0x173204 */ unsigned int m_blendColor;
    /* 0x173208 */ float m_blinkTime;
    /* 0x17320C */ float m_baseBlend;
    /* 0x173210 */ float m_blendSpd;
    /* 0x173214 */ float m_blend;
    /* 0x173218 */ int m_blinkStatus;
    /* 0x17321C */ float m_blinkInterval;
    /* 0x173220 */ int m_blinkCount;
    /* 0x173230 */ sceVu0FVECTOR m_prevPressPos;
    /* 0x173240 */ sceVu0FVECTOR m_returnPos;
    /* 0x173250 */ int m_returnFlag;
    /* 0x173254 */ int m_returnIgnore;
    /* 0x173258 */ float m_splineTime;
    /* 0x173260 */ ccJumpData m_jumpData;
    /* 0x1732A0 */ int m_actPattern;
    /* 0x1732A4 */ int m_patCount;
    /* 0x1732A8 */ int m_patMode;
    /* 0x1732AC */ int m_deadFlag;
    /* 0x1732B0 */ int m_pauseCntDownFlag;
    /* 0x1732B4 */ int m_entrySeedNum;

    ccBoss08();
    ~ccBoss08();
    void Main();
    void Slave();
    void Affect();
    void Think();
    void PreDrawAnm();
    void SendMessage(ccBoss08Seed* seed, int msg);
    int ExecPatternIndex(int* _patTbl, int _index);
    void SetPatternMode(int m);
    void OnMagicCamera(float* vp, float* d, float* offset, int id);
    void OnThinkNeutral();
    void ChangeNextPattern();
    void OnThinkDmg();
    static void WaveFuncCB(ccAnm* a, float* m);
    void OnThinkWave();
    void OnThinkEscape();
    void OnThinkSeed();
    void OnThinkFlash();
    void OnThinkPollen();
    void OnThinkBodyPress();
    void OnThinkDie();
    void OnThinkMagic();
    void _ChangeVibeType(int type);
    void _BeginBlink(int count, unsigned int color);
    void _InitPress();

    static ccBoss08* cmn_thisPtr;
}; /* size 0x1732c0 */
typedef char check_size_ccBoss08[sizeof(ccBoss08) == 0x1732c0 ? 1 : -1];

extern ccMenuCtrl* ccMenu;
extern ccScFade* scFadeDef;
extern ccFont* font;
extern WORLD_MAN* worldman;

static char* boss08AnmTbl[22] = { "ANM_ex8nut1", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex8aatc0" };

static char* boss08SeedAnmTbl[19] = { "ANM_ex8aseed", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

static int boss08ActNormalTbl[15] = { 2, 60, 3, 15, 8, 2, 150, 14, 2, 150, 1, 15, 8, 3, -1 };

ccBoss08* ccBoss08::cmn_thisPtr;

int ccCheckParticleGenerator(ccParticleGenerator* gp);
void ccBossEffPollenCreate(float* pos);
void ccSkillRequest(ccChar* cmnd, ccChar* target, int id);
ccSkillParam* ccGetBossSkillParam(int skillID);
ccIBossEff* ccGetBossEffAdrs(int id);
int ccBossEffFlushCreate(float* pos, float size, float h);
ccEffectElement* effExplode3(float* pos, float* vec, float scale, int type);
void ccThBoss08b_Main(ccTscb* tscb);
void ccThBoss08c_Main(ccTscb* tscb);

static void ccThBoss08Delete(void* bs)
{
    delete (ccBoss08*)bs;
}
#ifdef NON_MATCHING
// tscb and bs take each other's saved registers.
void ccThBoss08(ccTscb* tscb)
{
    ccBoss08* bs;

    tscb->name = "Boss08";
    bs = new ccBoss08;
    tscb->func = ccThBoss08Delete;
    tscb->tmng = bs;
    tscb->param[1] = (int)bs;
    do {
        tscb->Breath(1);
        bs->Main();
    } while (!bs->CheckExit());
    ccMenu->forbid = 0;
    ccMenu->forbidChatExcept = 0;
    scFadeDef->EntryFlash(30, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
    delete bs;
    ccThBoss08b_Main(tscb);
    ccMenu->forbid = 0;
    ccMenu->forbidChatExcept = 0;
    worldman->SetLastStage();
    ccThBoss08c_Main(tscb);
    tscb->param[0] = 1;
    for (;;) {
        tscb->Breath(1);
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", ccThBoss08__FP6ccTscb);
#endif
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08", lit1137_6AB6A8);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", __ct__8ccBoss08Fv);
ccBoss08::~ccBoss08()
{
    delete anm;
}
void ccBoss08::Main()
{
    ccBoss::Main();
    condition.hold = 0;
}
void ccBoss08::Slave()
{
    ccBoss08Seed* seed = m_seedTbl;
    int n = 8;

    while (n--) {
        if (!seed->CheckExit()) {
            seed->Main();
        }
        seed++;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", Affect__8ccBoss08Fv);
void ccBoss08::Think()
{
    switch (actNum) {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
    case 2:
        OnThinkDmg();
        break;
    case 3:
        OnThinkFlash();
        break;
    case 4:
        OnThinkPollen();
        break;
    case 5:
        OnThinkBodyPress();
        break;
    case 6:
        OnThinkWave();
        break;
    case 14:
        OnThinkDie();
        break;
    case 20:
        OnThinkMagic();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 21:
        OnThinkSeed();
        break;
    default:
        ChangeAction(0, 1, 4);
        break;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", PreDrawAnm__8ccBoss08Fv);
void ccBoss08::SendMessage(ccBoss08Seed* seedPtr, int msg)
{
    ccBoss08Seed* s;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR tposP;
    int i;

    switch (msg) {
    case 0:
        s = m_seedTbl;
        float range = ccGetBossSkillParam(31)->targetRange;
        sceVu0CopyVector(posP, seedPtr->posP);
        for (i = 0; i < 8; i++) {
            if (s != seedPtr) {
                sceVu0CopyVector(tposP, s->posP);
                if (ccGetDist(posP, tposP) <= range && !s->m_explodeFlag) {
                    s->Order(5);
                }
            }
            s++;
        }
        break;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", ExecPatternIndex__8ccBoss08FPii);
void ccBoss08::SetPatternMode(int m)
{
    int* tbl = 0;

    switch (m) {
    case 0:
        tbl = boss08ActNormalTbl;
        break;
    }
    SetPatternTbl(tbl);
    m_patMode = m;
    patIndex = ExecPatternIndex(tbl, 0);
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnMagicCamera__8ccBoss08FPfPfPfi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkNeutral__8ccBoss08Fv);
void ccBoss08::ChangeNextPattern()
{
    m_pauseCntDownFlag = 0;
    ccBoss::ChangeNextPattern();
}
void ccBoss08::OnThinkDmg()
{
    ChangeAction(0, 0, 0);
}
static void _calcJumpPos(float* pos, ccJumpData* d)
{
    float t;
    sceVu0FVECTOR b;
    float T;
    float TT;
    float tt;
    sceVu0FMATRIX m;

    t = d->time;
    T = 1.0f - t;
    TT = T * T;
    tt = t * t;
    b[0] = TT * T;
    b[1] = 3.0f * TT * t;
    b[2] = 3.0f * T * tt;
    b[3] = t * tt;
    ccTransPosW2P(m[0], d->sp);
    ccTransPosW2P(m[1], d->cp);
    ccTransPosW2P(m[2], d->cp);
    ccTransPosW2P(m[3], d->ep);
    sceVu0ApplyMatrix(pos, m, b);
    ccTransPosP2W(pos, pos);
    pos[3] = 1.0f;
}
void ccBoss08::WaveFuncCB(ccAnm* a, float* m)
{
    float v[4];

    if (a->frameNow == 8) {
        ccBossSkillDamage(cmn_thisPtr, m, 27);
        if (ccIBossEff::cmn_bossCam) {
            v[0] = 35.0f;
            v[1] = 25.0f;
            v[2] = 50.0f;
            v[3] = 1.0f;
            ccIBossEff::cmn_bossCam->QuakeCam(v);
        }
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkWave__8ccBoss08Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkEscape__8ccBoss08Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkSeed__8ccBoss08Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkFlash__8ccBoss08Fv);
void ccBoss08::OnThinkPollen()
{
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR sp;

    sceVu0CopyVector(tpos, targetPos);
    switch (actProccess) {
    case 0:
        sceVu0CopyVector(sp, pos);
        sp[2] = 500.0f;
        ccBossEffPollenCreate(sp);
        actProccess++;
        break;
    case 1:
        if (actCount++ == 30) {
            if (ccCheckTarget(targetChar)) {
                ccSkillRequest(this, targetChar, 157);
            }
            ChangeAction(0, 1, 4);
        }
        break;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkBodyPress__8ccBoss08Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkDie__8ccBoss08Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkMagic__8ccBoss08Fv);
void ccBoss08::_ChangeVibeType(int type)
{
    m_vibeType = type;
    m_vibeChanged = 1;
    m_preFlash = 0;
    if (type == 4) {
        m_vibeChanged = 0;
        m_preFlash = 1;
        ChangeAction(3, 3, 4);
    }
}
void ccBoss08::_BeginBlink(int count, unsigned int color)
{
    m_blinkCount = count;
    m_blinkTime = count;
    m_baseBlend = 0.0f;
    m_blendColor = color;
    m_blendSpd = 2.6666667f;
    m_blinkInterval = 30.0f;
    m_blinkStatus = 1;
    m_blend = 0.0f;
}
void ccBoss08::_InitPress()
{
    sceVu0CopyVector(m_prevPressPos, pos);
    m_splineTime = 0.0f;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", __ct__12ccBoss08SeedFv);
ccBoss08Seed::~ccBoss08Seed()
{
    delete anm;
    anm = 0;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", Affect__12ccBoss08SeedFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", Main__12ccBoss08SeedFv);
void ccBoss08Seed::PreDrawAnm()
{
    sceVu0FVECTOR s;
    sceVu0FVECTOR p;

    ZERO_VECTOR(s);
    s[0] = s[1] = s[2] = 3.0f;
    sceVu0CopyVector(p, pos);
    p[2] += 50.0f;
    anmStatus = anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale(p, dirc, s);
    anm->Draw();
}
void ccBoss08Seed::Think()
{
    switch (actNum) {
    case 3:
        OnThinkFly();
        break;
    case 4:
        OnThinkCountDown();
        break;
    case 5:
        OnThinkFire();
        break;
    case 14:
        OnThinkDead();
        break;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", Order__12ccBoss08SeedFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkFly__12ccBoss08SeedFv);
void ccBoss08Seed::OnExit()
{
    ccBoss::OnExit();
    OffDraw();
    OffBodyHit();
    m_rangeOutFlag = 0;
    ccDeleteCmnd(this);
    if (ccCheckParticleGenerator(m_gpCharge)) {
        m_gpCharge->ParticleDelete();
    }
    m_gpCharge = 0;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkCountDown__12ccBoss08SeedFv);
#ifdef NON_MATCHING
// The effect-create and SetScaleAnm calls load their last float argument first.
void ccBoss08Seed::OnThinkFire()
{
    ccEffectElement* eff;

    switch (actProccess) {
    case 0:
        m_effFlush = ccGetBossEffAdrs(ccBossEffFlushCreate(pos, 1000.0f, 0.0f));
        actProccess++;
        break;
    case 1:
        if (!m_effFlush->m_bEnabled) {
            m_effFlush = 0;
            eff = effExplode3(pos, moveVector, 1.0f, 0);
            ccSeOn3D(35, pos);
            if (eff) {
                eff->SetScaleAnm(1.0f, 4.0f, 15.0f);
            }
            ((ccBoss08*)master)->SendMessage(this, 0);
            actProccess++;
            EraseCmndTarget();
            OffBodyHit();
        }
        break;
    case 2:
        if (actCount++ == 15) {
            ccBossSkillDamage(this, pos, 31);
            OnExit();
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08", OnThinkFire__12ccBoss08SeedFv);
#endif
void ccBoss08Seed::OnThinkDead()
{
    float t;

    switch (actProccess) {
    case 0:
        ccDeleteCmnd(this);
        OffBodyHit();
        actProccess++;
        break;
    case 1:
        t = transparency;
        t -= 0.033333335f;
        if (t < 0.0f) {
            t = 0.0f;
            OnExit();
        }
        transparency = t;
        setTransparency = t;
        break;
    }
}
