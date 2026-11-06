// D:\usr\RpgUS\prog\source\boss07.cpp
// The seventh boss: it steals party members' data (drain), fires spikes and
// shock waves, casts skills and magic from a distance, and changes between
// its normal, super and epitaph pattern tables.

// Declares ccChar's boss SetBaseParam (see source/common.h).
#define CCCHAR_BOSS_PARAM

#include "include_asm.h"
#include "libvu0.h"
#include "stdlib.h"
#include "source/area.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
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
    void QuakeCam(float* vec);
    void SetMode(int mode, float SetRenge, float* SetHi, ccChar* tmpchar);
    void SetFreeCamPosView(float* pos, float* view);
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

class ccEffect {  // size 0xc0
public:
    /* 0x00 */ char unk_00[0x60];  // not reconstructed yet
    /* 0x60 */ unsigned char distSW : 1;
    unsigned char dispSW : 1;
    unsigned char pauseSW : 1;
    unsigned char endFlag : 1;
};

class ccBossEffManager {
public:
    int IsEnabledEffect(ccIBossEff* eff);
};

extern ccBossEffManager* _g_bossEffManager;

// The effect's argument is loaded before the manager, as an inline call's
// arguments are. The name is ours.
inline int IsBossEffEnabled(ccIBossEff* eff)
{
    return _g_bossEffManager->IsEnabledEffect(eff);
}

// Object-first setter: the parameters are loaded before the value. The name
// is ours.
inline void SetPP(ccBossParam* p, short pp)
{
    p->PP = pp;
}

class EVENTAREAB0 : public EVENTAREA {
public:
    void SwitchLayer();
};

class ccBoss07 : public ccBoss {  // size 0x293b0
public:
    /* 0x29350 */ ccAnm* anmw;
    /* 0x29354 */ ccIBossEff* m_effAura;
    /* 0x29358 */ ccIBossEff* m_effSpike;
    /* 0x2935C */ ccIBossEff* m_effPoison;
    /* 0x29360 */ ccIBossEff* m_effDead;
    /* 0x29364 */ ccIBossEff* m_effPhantom;
    /* 0x29368 */ ccEffect* m_effStart;
    /* 0x2936C */ int m_skillID;
    /* 0x29370 */ int m_stageEff;
    /* 0x29374 */ ccChar* m_revengeChar;
    /* 0x29378 */ int m_modeID;
    /* 0x2937C */ int m_modeCount;
    /* 0x29380 */ int m_reserveRevenge;
    /* 0x29384 */ int m_reserveChangeMode;
    /* 0x29388 */ int m_revengeTime;
    /* 0x2938C */ int m_afterRevengeOff;
    /* 0x29390 */ int m_bPlayTearStream;
    /* 0x29394 */ int m_patternMode;
    /* 0x29398 */ int m_defMode;
    /* 0x2939C */ float m_blendRate;
    /* 0x293A0 */ unsigned int m_blendColor;

    ccBoss07();
    ~ccBoss07();
    int ExecPatternIndex(int* _patTbl, int _index);
    void SetPatternMode(int m);
    void OnMagicCamera(float* vp, float* d, float* offset, int id);
    void SetDefMode(int d);
    void Main();
    void Affect();
    void PreDrawAnm();
    void Think();
    void OnThinkNeutral();
    void OnThinkDrain();
    void OnThinkDead();
    void OnThinkSacrifice();
    void OnThinkWave();
    void OnThinkSkill();
    void OnThinkDashCenter();
    void OnThinkMagic();
    void OnThinkPhantom();
    void OnThinkDataDrainAtk();
    void OnThinkSpikeShot();
    static void _SpikeShotCB(ccChar* ch, float* pos, int index);
    void OnThinkWander();
    void OnThinkTransfer();
    void OnThinkChase();
    void OnThinkEscape();
    void OnThinkReturn();
    void OnThinkEpitaph();
    void OnThinkEpitaphWave();
    void OnThinkPoison();

    static ccBoss07* cmn_thisPtr;
};
typedef char check_size_ccBoss07[sizeof(ccBoss07) == 0x293b0 ? 1 : -1];

extern ccMenuCtrl* ccMenu;
extern ccScFade* scFadeDef;
extern ccFont* font;
extern WORLD_MAN* worldman;

void ccBoss03BlurParamCB(float*, float*, unsigned int*);
void ccBossEffEruptionCreate(float* pos, short type, float size, float h);
void ccBossEffWaveShockCreate(float* pos, float* dirc, float scale);
void ccBossEffTransEffectCreate(float* pos);
ccEffect* effSkillStart(ccChar* ch, int id, int p0, int p1);
void effResistantShield(ccChar* ch, int type, int t);
int ccSkillCheckType(int id);
void ccItemSkillCompel(ccChar* cp, ccChar* tp, int id, int anm);
void ccEntryCmnd(ccChar* cmnd);

static char* boss0xAnmTbl[28] = {
    "ANM_ex71nut0", 0, 0, 0,
    "ANM_ex71atc0", 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex7xnut0", "ANM_ex7xatc0", "ANM_ex7xdea0", 0,
    0, 0, 0, 0,
    0, "ANM_ex71in0", 0, 0,
    0, 0, 0, 0,
};

int boss07NormalActTbl[32] = {
    2, 90, 4, 1, 2, 150, 10, -1, 3, 17, 2, 90, 14, 2, 60, 4,
    1, 3, 19, 2, 120, 10, -1, 2, 150, 4, 2, 60, 1, 3, 21, -1,
};

int boss07SuperActTbl[35] = {
    2, 90, 20, 4, 1, 2, 90, 10, -1, 2, 150, 2, 60, 3, 19, 17, 2, 90,
    14, 2, 60, 4, 1, 3, 15, 10, -1, 4, 2, 60, 1, 2, 150, 21, -1,
};

int boss07EpitaphActTbl[22] = {
    2, 120, 4, 2, 60, 1, 3, 2, 90, 19, 3, 2, 120, 10, -1, 3, 11, 151, 2, 120, 21, -1,
};

ccBoss07* ccBoss07::cmn_thisPtr;

static void ccThBoss07Delete(void* bs)
{
    delete (ccBoss07*)bs;
}

void ccThBoss07(ccTscb* tscb)
{
    ccBoss07* bs;

    tscb->name = "BOSS07";
    bs = new ccBoss07;
    tscb->func = ccThBoss07Delete;
    tscb->tmng = bs;
    tscb->param[1] = (int)bs;
    do {
        tscb->Breath(1);
        font->SetType(0);
        bs->Main();
    } while (!bs->CheckExit());
    tscb->param[0] = 1;
    for (;;) {
        tscb->Breath(1);
    }
}

ccBoss07::ccBoss07()
{
    SetBaseParam(ccGetBossParam(6), &param);
    actAnmTbl = boss0xAnmTbl;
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
    ccsc = ccStream::GetCCSAdrs("x71");
    anm = new ccAnm;
    ChangeAction(0, 0, 4);
    anmw = new ccAnm;
    ccEntryCmnd(this);
    m_stageEff = -1;
    m_modeID = 0;
    m_modeCount = 0;
    m_effAura = 0;
    m_revengeTime = 0;
    m_revengeChar = 0;
    m_afterRevengeOff = 0;
    m_effDead = 0;
    m_reserveRevenge = 0;
    m_reserveChangeMode = -1;
    m_bPlayTearStream = 0;
    m_blendRate = 0.0f;
    m_blendColor = 0x404080;
    cmn_thisPtr = this;
    InitAfterImage(anm, 30);
    InitStageEffect();
    InitCenterPos();
    InitBossEffect(32);
    InitBossCamera(200.0f, 1000.0f);
    bossBlur->Enable();
    SetBlurFunc(bossBlur, ccBoss03BlurParamCB);
    SetPatternMode(0);
    SetDefMode(0);
}

ccBoss07::~ccBoss07()
{
    delete anmw;
    delete anm;
}

// Nonmatching (2 words): the game puts the 1 for index in v1 before the -1
// test and copies it to s0; here it is loaded into s0 directly.
#ifdef NON_MATCHING
int ccBoss07::ExecPatternIndex(int* _patTbl, int _index)
{
    int index;
    int pattern;
    int st;
    ccChar* chTbl[3];
    int chNum;
    int i;

    index = _index;
    pattern = _patTbl[index++];
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    if (pattern == -1) {
        pattern = _patTbl[0];
        index = 1;
    }
    patNum = pattern;
    switch (pattern) {
    case 21:
        ChangeAction(6, 3, 4);
        break;
    case 17:
        ChangeAction(21, 3, 4);
        break;
    case 20:
        ChangeAction(25, 3, 4);
        break;
    case 14:
        ChangeAction(3, 3, 4);
        break;
    case 15:
        ChangeAction(5, 3, 4);
        break;
    case 2:
        st = patTbl[index++];
        if (st == -1 && checkPartyAnnihilation() == 0) {
            st = 30;
        }
        m_stopTime = st;
        m_stopCounter = 0;
        if (CheckEpitaph()) {
            ChangeAction(12, 3, 4);
        } else {
            ChangeAction(0, 1, 4);
        }
        break;
    case 1:
        if (!CheckEpitaph()) {
            ChangeAction(4, 3, 4);
        } else {
            ChangeAction(13, 3, 4);
        }
        break;
    case 9:
    case 11:
    case 10:
        if (pattern == 9 || pattern == 10) {
            int target = patTbl[index++];

            if (target < 0) {
                abs(ccRand());
                chNum = 0;
                for (i = 0; i < 3; i++) {
                    ccChar* ch = ccPartyManager.memberChar[i];

                    if (ccCheckTarget(ch) && ch->condition.dead == 0) {
                        chTbl[chNum++] = ch;
                    }
                }
                if (chNum == 0) {
                    ExecPattern(2, -1, 0, 0);
                    break;
                }
                targetChar = chTbl[abs(ccRand()) % chNum];
            } else {
                targetChar = SelectTarget(target, 999999.0f);
            }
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

            s[abs(ccRand() % 3)];
            ChangeAction(22, 3, 4);
        } else {
            int id = patTbl[index++];

            ccItemSkillRequest(this, pattern == 9 ? targetChar : this, id, 1);
            ExecPattern(2, -2, 0, 0);
        }
        break;
    case 19:
        ChangeAction(23, 3, 4);
        break;
    default:
        index = ccBoss::ExecPatternIndex(_patTbl, _index);
        break;
    }
    return index;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/boss07/ExecPatternIndex__8ccBoss07FPii.s")
#endif

void ccBoss07::SetPatternMode(int m)
{
    int* tbl[3] = { boss07NormalActTbl, boss07SuperActTbl, boss07EpitaphActTbl };

    m_patternMode = m;
    SetPatternTbl(tbl[m]);
    patIndex = ExecPatternIndex(tbl[m], 0);
}

INCLUDE_ASM("asm/nonmatchings/source/boss07/OnMagicCamera__8ccBoss07FPfPfPfi.s")
INCLUDE_ASM("asm/nonmatchings/source/boss07/SetDefMode__8ccBoss07Fi.s")

void ccBoss07::Main()
{
    ccBoss::Main();
    condition.hold = 0;
    if (lockPlayer && !CheckEpitaph()) {
        short* pp = &((ccBossParam*)personality)->PPcount;

        if (*pp > 0) {
            (*pp)++;
        }
    }
}

void ccBoss07::Affect()
{
    short affectType;

    if (lockPlayer) {
        return;
    }
    if (this->affectType != 21 && (actForbid == 2 || lockPlayer)) {
        return;
    }
    switch (this->affectType) {
    case 13:
        this->affectType = 0;
        break;
    case 21:
        OnThinkDrain();
        SetPP((ccBossParam*)personality, -1);
        ((ccBossParam*)personality)->PPcount = 0;
        break;
    default:
        ccBoss::Affect();
        break;
    }
    affectType = this->affectType;
    if (CheckEpitaph()) {
        return;
    }
    switch (affectType) {
    case 1:
    case 3:
        if (m_patternMode == 0) {
            if (GetPP() >= GetMaxPP() >> 1) {
                SetPatternMode(1);
            }
        }
        if (CheckEpitaph()) {
            return;
        }
        switch (m_defMode) {
        case 0:
            if (ccSkillCheckType(affectParam[1]) == 0) {
                effResistantShield(this, 0, -1);
            }
            break;
        case 1:
            if (ccSkillCheckType(affectParam[1]) == 1) {
                effResistantShield(this, 1, -1);
            }
            break;
        }
        break;
    }
}

void ccBoss07::PreDrawAnm()
{
    if (actNum != 21 || actProccess != 2) {
        ccBoss::PreDrawAnm();
    }
    if (actNum == 21 && m_blendRate > 0.0f) {
        ccDrawEnv::active->SetFogBlend(m_blendRate, m_blendColor);
    }
}

void ccBoss07::Think()
{
    switch (actNum) {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
    case 2:
        ChangeAction(0, 1, 0);
        break;
    case 3:
        OnThinkSpikeShot();
        break;
    case 4:
        OnThinkWave();
        break;
    case 5:
        OnThinkSacrifice();
        break;
    case 26:
        OnThinkPoison();
        break;
    case 11:
        OnThinkDrain();
        break;
    case 12:
        OnThinkEpitaph();
        break;
    case 13:
        OnThinkEpitaphWave();
        break;
    case 14:
        OnThinkDead();
        break;
    case 20:
        OnThinkWander();
        break;
    case 17:
        OnThinkReturn();
        break;
    case 7:
        OnThinkDashCenter();
        break;
    case 18:
        OnThinkChase();
        break;
    case 21:
        OnThinkTransfer();
        break;
    case 22:
        OnThinkSkill();
        break;
    case 6:
        OnThinkPhantom();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 23:
        OnThinkMagic();
        break;
    case 25:
        OnThinkDataDrainAtk();
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkNeutral__8ccBoss07Fv.s")
void ccBoss07::OnThinkDrain()
{
    cheatHP = 0;
    ChangeAction(12, 3, 4);
    m_defMode = 2;
    SetBaseParam(ccGetBossParam(6), &param);
    maxHP = HP = 7000;
    SetPatternMode(2);
    moveSpd = 0.0f;
    if (m_effAura) {
        m_effAura->m_bEnabled = 0;
    }
    m_effAura = 0;
}

void ccBoss07::OnThinkDead()
{
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    switch (actProccess) {
    case 0:
        ccDeleteCmnd(this);
        m_effDead = BeginDeadEffect(2000.0f, 2000.0f);
        actProccess++;
        break;
    case 1:
        if (!IsBossEffEnabled(m_effDead)) {
            OnExit();
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkSacrifice__8ccBoss07Fv.s")

void ccBoss07::OnThinkWave()
{
    unsigned int frameNow;
    float v[4];

    switch (actProccess) {
    case 0:
        anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
        anmw->frameSpd = 0x200;
        actProccess++;
        break;
    case 1:
        frameNow = anm->frameNow;
        if (frameNow >= 40) {
            if (frameNow == 40) {
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            }
            if (actCount++ == 15) {
                ccBossSkillDamage(this, pos, 23);
            }
            v[0] = 35.0f;
            v[1] = 15.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            if (bossCam) {
                bossCam->QuakeCam(v);
            }
            (void)anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            worldman->SetActiveLayer(3);
            anmw->Draw();
            worldman->SetActiveLayer(0);
            if (anmw && anmStatus) {
                ChangeNextPattern();
            }
        }
        break;
    }
}

// The camera position for a skill or a spell: 1500 to the side of the
// target and 50 up, turned with the boss. Inline; the name is ours.
inline void MagicCamPos(float* cp, float* tpos, float d)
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
    ccTransPosW2P(tp, tpos);
    sceVu0AddVector(cp, tp, op);
    ccTransPosP2W(cp, cp);
}

void ccBoss07::OnThinkSkill()
{
    float vp[4];
    float cp[4];
    int cnt;

    cnt = actCount++;
    ccSetDirc(&dirc[2], targetDirc, 0x100);
    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar)) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);
        sceVu0CopyVector(vp, targetPos);
        vp[2] = 200.0f;
        MagicCamPos(cp, targetPos, targetDirc);
        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);
        EraseCmndTarget();
        LockPlayer(1);
        m_effStart = 0;
        actCount = 0;
        actProccess++;
        break;
    case 1:
        if (cnt == 60) {
            int s[3] = { 0x9D, 0x9E, 0xA0 };

            m_skillID = s[abs(ccRand() % 3)];
            m_effStart = effSkillStart(this, m_skillID, 0, 0);
        }
        if (m_effStart && m_effStart->endFlag) {
            m_effStart = 0;
            EntryCmndTarget();
            ccItemSkillCompel(this, targetChar, m_skillID, 0);
            EraseCmndTarget();
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if (cnt == 50) {
            EndStageEffect(m_stageEff, 0x64000000, 15);
            actProccess++;
            actCount = 0;
        }
        break;
    case 3:
        if (cnt == 15) {
            bossCam->SetMode(6, 0.0f, 0, 0);
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            UnlockPlayer();
            EntryCmndTarget();
            changeCamera(2);
            ChangeNextPattern();
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkDashCenter__8ccBoss07Fv.s")

void ccBoss07::OnThinkMagic()
{
    int cnt;
    float vp[4];
    float cp[4];
    int wt;
    float v[4];

    cnt = actCount++;
    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead != 0) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();
        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 3000);
        LockPlayer(1);
        EraseCmndTarget();
        sceVu0CopyVector(vp, targetPos);
        vp[2] = 200.0f;
        MagicCamPos(cp, targetPos, targetDirc);
        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);
        actProccess++;
        break;
    case 1:
        if (cnt == 75) {
            int tbl[2] = { 0x114, 0x11C };

            m_skillID = tbl[1];
            ccItemSkillRequest(this, targetChar, m_skillID, 1);
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        switch (m_skillID) {
        case 0x114:
        case 0x10C:
            wt = 120;
            break;
        default:
            wt = 240;
            break;
        }
        if (bossCam && cnt >= 100 && cnt <= 160) {
            v[0] = 35.0f;
            v[1] = 35.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            bossCam->QuakeCam(v);
            if ((cnt - 100) % 20 == 0) {
                ccMenu->menuNoiz->SetNoizBs(20);
            }
        }
        if (cnt == wt) {
            EndStageEffect(m_stageEff, 0x64000000, 15);
            actProccess++;
            actCount = 0;
        }
        break;
    case 3:
        if (cnt == 15) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            EntryCmndTarget();
            UnlockPlayer();
            if (bossCam) {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }
            ChangeNextPattern();
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkPhantom__8ccBoss07Fv.s")
INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkDataDrainAtk__8ccBoss07Fv.s")
INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkSpikeShot__8ccBoss07Fv.s")

// The hit, as an inline taking the boss as a parameter: the game keeps
// cmn_thisPtr in s1 with no named local. The name is ours.
static inline void SpikeHit(ccBoss07* bs, ccChar* ch, float* pos, int index)
{
    if (bs && ccCheckTarget(ch) && ch->condition.dead == 0) {
        ccBossSkillDamage(bs, ch, 24);
        if ((index & 7) == 0) {
            ccSeOn3D(0xAB, pos);
            ccBossEffEruptionCreate(pos, 0x66, 100.0f, 10.0f);
        }
    }
}

void ccBoss07::_SpikeShotCB(ccChar* ch, float* pos, int index)
{
    SpikeHit(cmn_thisPtr, ch, pos, index);
}

INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkWander__8ccBoss07Fv.s")

// Opens the menu screen the boss's transfer plays. Inline: the game stores
// through one load of the menu. The name is ours.
inline void OpenTransferMenu(ccMenuCtrl* m)
{
    m->streamNum = 0x60;
    m->streamFlag = 0;
    m->openReqNum = 0x104A;
    m->mode = 0;
    m->firstTime = 1;
}

// The parameters for the boss's current defence mode, copied member by
// member. Inline; the name is ours.
inline void SetDefParam(ccBoss* bs, int id)
{
    ccBossParamData* b = ccGetBossParam(id);

    bs->base = &b->base;
    bs->param.real = b->elm;
}

void ccBoss07::OnThinkTransfer()
{
    switch (actProccess) {
    case 0:
        EraseCmndTarget();
        m_blendRate = 0.0f;
        actProccess++;
        break;
    case 1:
        if (anm->frameNow >= 90) {
            OpenTransferMenu(ccMenu);
            actProccess++;
        }
        break;
    case 2:
        if (ccMenu->CheckMenuType() == -1) {
            UnlockPlayer();
            ccBossEffTransEffectCreate(pos);
            actProccess++;
        }
        break;
    case 3:
        if (actProccess != 0) {
            float v[4];

            v[0] = 35.0f;
            v[1] = 15.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            if (bossCam) {
                bossCam->QuakeCam(v);
            }
        }
        m_blendRate += 1.0f;
        if (m_blendRate > 70.0f) {
            m_blendRate = 70.0f;
        }
        if (anmStatus) {
            float offset[4];
            float mat[4][4];

            ZERO_VECTOR(offset);
            offset[0] = ccRandF(2000.0f);
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
            sceVu0ApplyMatrix(offset, mat, offset);
            sceVu0AddVector(posP, centerPosP, offset);
            ccTransPosP2W(pos, posP);
            anm->SetAnm(ccsc, "ANM_ex71out0", 0);
            ccBossEffTransEffectCreate(pos);
            actCount = 0;
            actProccess++;
        }
        break;
    case 4:
        if (actCount++ == 45) {
            ccBossEffTransEffectCreate(pos);
        }
        if (actCount > 45 && actProccess != 0) {
            float v[4];

            v[0] = 35.0f;
            v[1] = 15.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            if (bossCam) {
                bossCam->QuakeCam(v);
            }
        }
        if (anm->frameNow >= 80 && anm->frameNow <= 100) {
            m_blendRate -= 3.5f;
        }
        if (m_blendRate < 0.0f) {
            m_blendRate = 0.0f;
        }
        if (anmStatus) {
            if (m_defMode == 0) {
                m_defMode = 1;
                SetDefParam(this, 0x2B);
            } else {
                m_defMode = 0;
                SetDefParam(this, 0x2A);
            }
            EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkChase__8ccBoss07Fv.s")
INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkEscape__8ccBoss07Fv.s")
INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkReturn__8ccBoss07Fv.s")
INCLUDE_ASM("asm/nonmatchings/source/boss07/OnThinkEpitaph__8ccBoss07Fv.s")
void ccBoss07::OnThinkEpitaphWave()
{
    int aws;
    float v[4];

    switch (actProccess) {
    case 0:
        anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);
        anmw->frameSpd = 0x200;
        actProccess++;
        break;
    case 1:
        if (actCount++ >= 29) {
            if (actCount == 30) {
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);
                // Knob (no code): EntryFlash's float-argument order, swept the build's way.
                struct zzSw_0 { int a; }; typedef int zzTw_1; typedef int zzTw_2; scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            } else if (actCount == 45) {
                ccBossSkillDamage(this, pos, 23);
            }
            v[0] = 35.0f;
            v[1] = 15.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            if (bossCam) {
                bossCam->QuakeCam(v);
            }
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            DrawParts(anmw, 1);
            if (anmStatus && aws) {
                ChangeNextPattern();
            }
        }
        break;
    }
}

void ccBoss07::OnThinkPoison()
{
}
