#line 2 "D:\\usr\\RpgUS\\prog\\source\\boss07.cpp"
#include "source/eventarea.h"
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
#include "source/sndlib.h"
#include "source/world_man.h"
#include "source/areab0.h"
#include "source/effect2.h"
#include "source/bosseff.h"
#include "source/effect.h"

#include "system/fade.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

#include "libvu0.h"
#include "math.h"
#include "stdlib.h"

#ifdef VERSION_JP
#include "string.h"
#else
static int SelectRandomSkill(const int (&choices)[3])
{
    return choices[abs(ccRand() % 3)];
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

inline void SetBlurFunc(ccBossBlur* b, void (*f)(float*, float*, unsigned int*))
{
    b->m_func = f;
}
#endif

class ccBoss07 : public ccBoss {
public:
#ifdef VERSION_JP
    /* 0x28330 */ ccAnm* anmw;
    /* 0x28334 */ ccClump* clump;
    /* 0x28338 */ ccClump* clumpx;
    /* 0x2833C */ ccIBossEff* m_effAura;
    /* 0x28340 */ ccIBossEff* m_effSpike;
    /* 0x28344 */ ccIBossEff* m_effPoison;
    /* 0x28348 */ ccIBossEff* m_effDead;
    /* 0x2834C */ int m_actPattern;
    /* 0x28350 */ int m_patCount[3];
    /* 0x2835C */ int m_stageEff;
    /* 0x28360 */ ccChar* m_revengeChar;
    /* 0x28364 */ int m_modeID;
    /* 0x28368 */ int m_modeCount;
    /* 0x2836C */ int m_reserveRevenge;
    /* 0x28370 */ int m_reserveChangeMode;
    /* 0x28374 */ int m_revengeTime;
    /* 0x28378 */ int m_afterRevengeOff;
    /* 0x2837C */ int m_bHighDrive;

    ccBoss07();
    ~ccBoss07();
    void InitPattern();
#else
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
    int ExecPatternIndex(int* _patTbl, int _index);
    void Think();
    void SetPatternMode(int m);
    void OnMagicCamera(float* vp, float* d, float* offset, int id);
    void SetDefMode(int d);
    void PreDrawAnm();
#endif
    void Main();
    void Affect();
#ifdef VERSION_JP
    void Action();
    void Think();
#else
    ~ccBoss07();
#endif
    void OnThinkNeutral();
#ifndef VERSION_JP
    void OnThinkDrain();
    void OnThinkDead();
#endif
    void OnThinkSacrifice();
    void OnThinkWave();
#ifndef VERSION_JP
    void OnThinkSkill();
    void OnThinkDashCenter();
    void OnThinkMagic();
    void OnThinkPhantom();
    void OnThinkDataDrainAtk();
#endif
    void OnThinkSpikeShot();
#ifndef VERSION_JP
    static void _SpikeShotCB(ccChar* ch, float* pos, int index);
#endif
    void OnThinkWander();
#ifdef VERSION_JP
    void OnThinkStop();
#endif
    void OnThinkTransfer();
    void OnThinkChase();
#ifndef VERSION_JP
    void OnThinkEscape();
#endif
    void OnThinkReturn();
    void OnThinkEpitaph();
    void OnThinkEpitaphWave();
    void OnThinkPoison();

#ifdef VERSION_JP
    void OnAura();
    void OffAura();
    void ChangeMode(int type);
#else
    static ccBoss07* cmn_thisPtr;
#endif
}; /* size 0x293b0, JP 0x28380 */
#ifdef VERSION_JP
typedef char check_size_ccBoss07[sizeof(ccBoss07) == 0x28380 ? 1 : -1];

static char* boss0xAnmTbl[21] = { "ANM_ex71nut0", 0, 0, 0, "ANM_ex71atc0", 0, 0, 0, 0, 0, 0, 0, "ANM_ex7xnut0", "ANM_ex7xatc0", "ANM_ex7xdea0", 0, 0, 0, 0, 0, 0 };
#else
typedef char check_size_ccBoss07[sizeof(ccBoss07) == 0x293b0 ? 1 : -1];

ccBoss07* ccBoss07::cmn_thisPtr;

static char* boss0xAnmTbl[28] = {
    "ANM_ex71nut0", 0, 0, 0, "ANM_ex71atc0", 0, 0, 0, 0, 0, 0, 0, "ANM_ex7xnut0", "ANM_ex7xatc0", "ANM_ex7xdea0", 0, 0, 0, 0, 0, 0, "ANM_ex71in0", 0, 0, 0, 0, 0, 0,
};
static char* boss07ShieldClutTbl[3];

static int boss07NormalActTbl[32] = {
    2, 90, 4, 1, 2, 150, 10, -1, 3, 17, 2, 90, 14, 2, 60, 4, 1, 3, 19, 2, 120, 10, -1, 2, 150, 4, 2, 60, 1, 3, 21, -1,
};

static int boss07SuperActTbl[35] = {
    2, 90, 20, 4, 1, 2, 90, 10, -1, 2, 150, 2, 60, 3, 19, 17, 2, 90, 14, 2, 60, 4, 1, 3, 15, 10, -1, 4, 2, 60, 1, 2, 150, 21, -1,
};

static int boss07EpitaphActTbl[22] = {
    2, 120, 4, 2, 60, 1, 3, 2, 90, 19, 3, 2, 120, 10, -1, 3, 11, 151, 2, 120, 21, -1,
};
#endif

static void ccThBoss07Delete(void* bs)
{
    delete (ccBoss07*)bs;
}

void ccThBoss07(ccTscb* tscb)
{
    ccBoss07* bs;
    tscb->name = "BOSS07";

    bs = new ccBoss07;

    SetDeleteFunc(tscb, ccThBoss07Delete, bs);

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

ccBoss07::ccBoss07()
{
    SetBaseParam(ccGetBossParam(6), &param);

    actAnmTbl = boss0xAnmTbl;

    OffExit();

    OnDraw();

    OnBodyHit();

    OnCheatHP();

    ((ccChar*)plw.pw)->GetPos(pos);
    ((ccChar*)plw.pw)->GetDirc(dirc);
    pos[1] -= 500.0f;

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);

#ifdef VERSION_JP
    ccsc = ccStream::GetCCSAdrs("x71");

    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall", 0));
#elif defined(VERSION_PAL)
    ccsc = ccStream::GetCCSAdrs("x71" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("x71");
#endif

    anm = new ccAnm;
#ifdef VERSION_JP
    anm->ApplyClump(clump, ccsc);
#endif

    ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);

    anmw = new ccAnm;

    ccEntryCmnd(this);

    m_stageEff = -1;
    m_modeID = 0;
    m_modeCount = 0;
    m_effAura = 0;
    m_revengeTime = 0;
    m_revengeChar = 0;
    m_afterRevengeOff = 0;
#ifdef VERSION_JP
    m_bHighDrive = 0;
#endif
    m_effDead = 0;
    m_reserveRevenge = 0;
    m_reserveChangeMode = -1;
#ifdef VERSION_JP
    InitPattern();
#else
    m_bPlayTearStream = 0;

    m_blendRate = 0.0f;
    m_blendColor = 0x404080;

    cmn_thisPtr = this;

    InitAfterImage(anm, 30);
#endif
    InitStageEffect();
    InitCenterPos();
    InitBossEffect(32);
    InitBossCamera(200.0f, 1000.0f);

#ifndef VERSION_JP
    bossBlur->Enable();
    SetBlurFunc(bossBlur, ccBoss03BlurParamCB);

    SetPatternMode(0);

    SetDefMode(0);
#endif
}

ccBoss07::~ccBoss07()
{
    delete anmw;
    delete anm;
#ifdef VERSION_JP
    delete clump;
#endif
}

#ifdef VERSION_JP
void ccBoss07::InitPattern()
{
    memset(m_patCount, 0, sizeof(m_patCount));
    m_actPattern = 0;
}
#else
int ccBoss07::ExecPatternIndex(int* _patTbl, int _index)
{
    int index;
    int pattern;
    int af;
    short an;
    int st;
    ccChar* target;
    int id;
    index = _index;
    pattern = _patTbl[index++];
    af = 1;

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);

    if (pattern == -1) {
        pattern = _patTbl[0];
        index = 1;
    }

    patNum = pattern;

    switch (pattern) {
    case 21:
        ChangeAction(BOSS_ACT_ATK3, 3, 4);
        break;
    case 17:

        ChangeAction(21, 3, 4);
        break;
    case 20:

        ChangeAction(25, 3, 4);
        break;
    case 14:

        ChangeAction(BOSS_ACT_ATK0, 3, 4);
        break;
    case 15:

        ChangeAction(BOSS_ACT_ATK2, 3, 4);
        break;
    case 2:

        st = patTbl[index++];
        if (st == -1 && checkPartyAnnihilation() == 0) {
            st = 30;
        }

        SetStopTime(st);

        if (CheckEpitaph()) {
            ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
        }
        else {
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
        }

        break;
    case 1:

        if (!CheckEpitaph()) {
            ChangeAction(BOSS_ACT_ATK1, 3, 4);
        }
        else {
            ChangeAction(BOSS_ACT_EPITAPH_ATK, 3, 4);
        }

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
                    if (ccCheckTarget(ch) && ch->condition.dead == 0) {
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

        if (!ccCheckTarget(targetChar) || targetChar->condition.dead != 0) {
            targetChar = SelectTarget(3, 999999.0f);

            if (!ccCheckTarget(targetChar) || targetChar->condition.dead != 0) {
                ExecPattern(2, 30, 0, 0);
                return _index;
            }
        }
        CalcTargetInfo();

        if (pattern == 10) {
            int s[3] = { 0x9D, 0x9E, 0xA0 }; // The unused choice still advances the random sequence.
            SelectRandomSkill(s);

            ChangeAction(22, 3, 4);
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
    case 19:

        ChangeAction(23, 3, 4);
        break;
    default:

        index = ccBoss::ExecPatternIndex(_patTbl, _index);
        break;
    }

    return index;
}

void ccBoss07::SetPatternMode(int m)
{
    int* tbl[3] = { boss07NormalActTbl, boss07SuperActTbl, boss07EpitaphActTbl };

    m_patternMode = m;

    SetPatternTbl(tbl[m]);
    patIndex = ExecPatternIndex(tbl[m], 0);
}

void ccBoss07::OnMagicCamera(float* vp, float* d, float* offset, int id)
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

void ccBoss07::SetDefMode(int d)
{
    ccBossParamData* b;

    m_defMode = d;

    if (d == 0) {
        b = ccGetBossParam(42);

        base = &b->base;
        param.real = b->elm;
    }
    else if (d == 1) {
        b = ccGetBossParam(43);

        base = &b->base;
        param.real = b->elm;
    }
    else if (d == 2) {
        SetBaseParam(ccGetBossParam(6), &param);
#ifndef VERSION_US
        return;
#endif
    }
}
#endif

void ccBoss07::Main()
{
    ccBoss::Main();
    condition.hold = 0;

#ifndef VERSION_JP
    if (lockPlayer && !CheckEpitaph() && ((ccBossParam*)personality)->PPcount > 0) {
        ((ccBossParam*)personality)->PPcount++;
    }
#endif
}

void ccBoss07::Affect()
{
#ifdef VERSION_JP
    ccBoss::Affect();
    short affectType = GetAffectType();
    if (!CheckEpitaph()) {
        switch (affectType) {
        case 1:
        case 3: {
            int modeCntTbl[2] = { 100, 30 };
            if (m_modeID == 2 && !m_reserveRevenge) {
                ccChar* ch = affectPerson;
                if (affectType == 1 && ch->skillID != 1) {
                    m_reserveRevenge = 1;
                    m_revengeChar = affectPerson;
                }
            }
            else if (m_reserveChangeMode == -1 && m_modeCount++ > modeCntTbl[m_modeID]) {
                m_modeCount = 0;
                m_reserveChangeMode = m_modeID + 1;
            }
            break;
        }
        }
    }
#else
    short p0;
    short hp;
    short mhp;
    short affectType;
#ifndef VERSION_US
    ccEffectElement* eff;
    sceVu0FVECTOR s;
    sceVu0FVECTOR offset;
#endif
    mhp = GetMaxHP();
    hp = HP;
#ifdef VERSION_US
    p0 = GetAffectParam(0);
#endif
    if (lockPlayer) {
        return;
    }
    if (this->affectType != 21) {
        if (actForbid == 2 || lockPlayer) {
            return;
        }
    }

#ifndef VERSION_US
    p0 = GetAffectParam(0);
#endif

    switch (this->affectType) {
    case 13:

        this->affectType = 0;
        break;
    case 21:

        OnThinkDrain();

        ((ccBossParam*)personality)->SetPP(-1);
        ((ccBossParam*)personality)->PPcount = 0;

        break;
#ifndef VERSION_US
    case 1:
    case 3:
        if (p0 > 0 && !actNum) {
            int n = abs(ccRand() % 5) + 60;
            ccSeOn3DNote(0xC3, pos, n);
        }
        ccBoss::Affect();
        break;
#endif
    default:

        ccBoss::Affect();
        break;
    }
    affectType = GetAffectType();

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
#ifdef VERSION_US
                effResistantShield(this, 0, -1);
#else
                eff = effResistantShield(this, 0, -1);
                if (eff) {
                    sceVu0CopyVector(s, eff->m_scale);
                    sceVu0ScaleVector(s, s, 0.7f);
                    sceVu0CopyVector(eff->m_scale, s);
                    sceVu0CopyVector(offset, eff->m_offset);
                    offset[2] += 80.0f;
                    sceVu0CopyVector(eff->m_offset, offset);
                }
#endif
            }
            break;
        case 1:

            if (ccSkillCheckType(affectParam[1]) == 1) {
#ifdef VERSION_US
                effResistantShield(this, 1, -1);
#else
                eff = effResistantShield(this, 1, -1);
                if (eff) {
                    sceVu0CopyVector(s, eff->m_scale);
                    sceVu0ScaleVector(s, s, 0.7f);
                    sceVu0CopyVector(eff->m_scale, s);
                    sceVu0CopyVector(offset, eff->m_offset);
                    offset[2] += 80.0f;
                    sceVu0CopyVector(eff->m_offset, offset);
                }
#endif
            }
            break;
        }
        break;
    }
#endif
}

#ifdef VERSION_JP
void ccBoss07::Action()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
    case BOSS_ACT_DMG0:
    case BOSS_ACT_DMG1:
    case BOSS_ACT_ATK0:
    case BOSS_ACT_ATK1:
    case BOSS_ACT_ATK2:
        break;
    case BOSS_ACT_DRAIN:
        cheatHP = 0;
        ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
        moveSpd = 0.0f;
        if (m_effAura) {
            m_effAura->m_bEnabled = 0;
        }
        m_effAura = 0;
        InitPattern();
        break;
    case BOSS_ACT_EPITAPH:
    case BOSS_ACT_EPITAPH_ATK:
        break;
    case BOSS_ACT_DEAD:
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
        break;
    case 20:
    case 24:
        break;
    default:
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);
        break;
    }
}
#else
void ccBoss07::PreDrawAnm()
{
    if (actNum != 21 || actProccess != 2) {
        ccBoss::PreDrawAnm();
    }

    if (actNum == 21 && m_blendRate > 0.0f) {
        ccDrawEnv::active->SetFogBlend(m_blendRate, m_blendColor);
    }
}
#endif

void ccBoss07::Think()
{
#ifdef VERSION_JP
    if (m_reserveRevenge && !m_revengeChar->skillID) {
        m_reserveRevenge = 0;
        int r = ccRand() & 1;
        if (r) {
            ChangeAction(BOSS_ACT_ATK1, 3, 4);
        }
        else {
            ChangeAction(BOSS_ACT_ATK2, 3, 4);
        }
    }
#endif
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
        OnThinkNeutral();
        break;

    case BOSS_ACT_DMG0:
    case BOSS_ACT_DMG1:
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
        break;

    case BOSS_ACT_ATK0:
        OnThinkSpikeShot();
        break;

    case BOSS_ACT_ATK1:
        OnThinkWave();
        break;

    case BOSS_ACT_ATK2:
        OnThinkSacrifice();
        break;

#ifdef VERSION_JP
    case BOSS_ACT_ATK3:
#else
    case 26:
#endif
        OnThinkPoison();
        break;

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
#ifdef VERSION_JP
        break;
    case 21:
        OnThinkStop();
        break;
#else
        OnThinkDead();
        break;
#endif

    case 20:
        OnThinkWander();
        break;

#ifdef VERSION_JP
    case 22:
#else
    case BOSS_ACT_RETURN:
#endif
        OnThinkReturn();
        break;

#ifdef VERSION_JP
    case 23:
#else
    case BOSS_ACT_MOV0:
        OnThinkDashCenter();
        break;

    case BOSS_ACT_CHASE:
#endif
        OnThinkChase();
        break;

#ifdef VERSION_JP
    case 24:
#else
    case 21:
#endif
        OnThinkTransfer();
#ifndef VERSION_JP
        break;

    case 22:
        OnThinkSkill();
        break;

    case BOSS_ACT_ATK3:
        OnThinkPhantom();
        break;

    case BOSS_ACT_ESCAPE:
        OnThinkEscape();
        break;

    case 23:
        OnThinkMagic();
        break;

    case 25:
        OnThinkDataDrainAtk();
#endif
        break;

    default:
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);
        break;
    }

#ifdef VERSION_JP
    if (!CheckEpitaph()) {
        int mode = m_reserveChangeMode;
        if (mode != -1) {
            if (mode == 2) {
                m_revengeTime = 300;
            }
            ChangeMode(mode);
            m_reserveChangeMode = -1;
        }
    }
    if (!CheckEpitaph() && !m_reserveRevenge && !stop && !condition.hold && m_revengeTime && !--m_revengeTime) {
        m_afterRevengeOff = 1;
        ChangeMode(0);
    }
#endif
}

void ccBoss07::OnThinkNeutral()
{
#ifdef VERSION_JP
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    targetChar = SelectTarget(0, 999999.0f);
    if (!targetChar) {
        SetStopTime(30);
        ChangeAction(21, 3, 4);
        return;
    }
    CalcTargetInfo();
    if (GetPP() >= (GetMaxPP() >> 1)) {
        m_bHighDrive = 1;
    }

    switch (m_actPattern) {
    case 0:
        SetStopTime(30);
        ChangeAction(21, 3, 4);
        m_actPattern = 1;
        ChangeMode(0);
        break;
    case 1:
        if (m_afterRevengeOff) {
            m_afterRevengeOff = 0;
            ChangeAction(24, 3, 4);
            return;
        }
        if (ccRand() & 1) {
            ChangeAction(20, 3, 4);
        }
        else {
            SetStopTime((ccRand() & 15) + 30);
            ChangeAction(21, 3, 4);
        }
        if (m_patCount[1]++ == 3) {
            m_patCount[1] = 0;
            m_actPattern = 2;
        }
        break;
    case 2:
        if (m_bHighDrive) {
            int r = ccRand() & 3;
            switch (r) {
            case 0:
            case 3:
                ChangeAction(BOSS_ACT_ATK1, 3, 4);
                break;
            case 1:
                ChangeAction(BOSS_ACT_ATK0, 3, 4);
                break;
            case 2:
                ChangeAction(BOSS_ACT_ATK2, 3, 4);
                break;
            }
        }
        else if (targetDist < 500.0f) {
            ChangeAction(BOSS_ACT_ATK0, 3, 4);
        }
        else if (targetDist < 900.0f) {
            ChangeAction(BOSS_ACT_ATK1, 3, 4);
        }
        else {
            ChangeAction(23, 3, 4);
        }
        m_actPattern = 1;
        break;
    }
#else
    ccSetDirc(&dirc[2], targetDirc, 0x100);

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);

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

#ifndef VERSION_JP
void ccBoss07::OnThinkDrain()
{
    cheatHP = 0;

    ChangeAction(BOSS_ACT_EPITAPH, 3, 4);

    SetDefMode(2);

    HP = 7000;
    maxHP = 7000;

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
#endif

void ccBoss07::OnThinkSacrifice()
{
#ifndef VERSION_JP
    sceVu0FVECTOR tp;
    sceVu0FVECTOR offset;
    int pn;
#endif
    switch (actProccess) {
    case 0:

#ifdef VERSION_JP
        if (actCount++ == 0) {
            m_stageEff = BeginStageEffect(0x64000000, 15, 15, 3000);
            LockPlayer(0);
            EraseCmndTarget();
        }
        else if (actCount == 15) {
            actProccess++;
        }
#else
        targetChar = SelectTarget(2, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        LockPlayer(1);
#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(-1);
        }
#endif

        ZERO_VECTOR(offset);
        sceVu0CopyVector(tp, targetChar->pos);

        offset[0] = 1000.0f;
        offset[2] = 200.0f;
        tp[2] = 50.0f;
        dirc[2] = targetDirc;
        OnMagicCamera(tp, dirc, offset, 2);

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 30, 15, 30000);

        actProccess++;
#endif

        break;
    case 1:

#ifdef VERSION_JP
        ccMenu->RequestStreamMenu(105, 0);
        actProccess++;
#else
        if (actCount++ == 30) {
            pn = ccPartyManager.CheckMemberID(targetChar->base->id);
#ifdef VERSION_US
            ccMenu->RequestStreamMenu(97, 1 << pn);
#else
            ccMenu->RequestStreamMenu(103, 1 << pn);
#endif

            actCount = 0;
            actProccess++;
        }
#endif

        break;
    case 2:

#ifdef VERSION_JP
        if (ccCheckTarget(targetChar)) {
            targetChar->EntryAffect(this, 1, 9999, 0, 0);
        }
        EndStageEffect(m_stageEff, 0x64000000, 15);
        UnlockPlayer();
        EntryCmndTarget();
        ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
#else
        if (ccMenu->CheckMenuType() == -1) {
            EndStageEffect(m_stageEff, 0x64000000, 30);

            if (ccCheckTarget(targetChar) && !targetChar->condition.dead) {
                targetChar->EntryAffect(this, 1, 9999, 0, 0);
            }
            actProccess++;
        }

        break;
    case 3:

        if (actCount++ == 60) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();

            if (bossCam) {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }

#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            UnlockPlayer();
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif
            ChangeNextPattern();
        }
#endif
        break;
    }
}

void ccBoss07::OnThinkWave()
{
    unsigned int frameNow;
#ifndef VERSION_JP
    sceVu0FVECTOR v;
    int aws;
#endif
    switch (actProccess) {
    case 0:
        anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
        anmw->frameSpd = 0x200;

        actProccess++;

        break;
#ifndef VERSION_JP
    case 1:

        frameNow = anm->frameNow;
#ifndef VERSION_US
        if (frameNow == 6) {
            ccSeOn3D(0xDF, pos);
        }
        else if (frameNow == 35) {
            ccSeOn3D(0xE0, pos);
        }
#endif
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
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            worldman->SetActiveLayer(3);
            anmw->Draw();
            worldman->SetActiveLayer(0);

            if (anmw && anmStatus) {
                ChangeNextPattern();
            }
        }
        break;
#endif
    }

#ifdef VERSION_JP
    frameNow = anm->frameNow;
    if (frameNow >= 40) {
        if (frameNow == 40) {
            ccBossEffWaveShockCreate(pos, dirc, 1.0f);
        }
        if (actCount++ == 15) {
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
        int aws = anmw->AnimateForward();
        anmw->SetMatrix_PosRotZYX(pos, dirc);
        anmw->Draw();
        if (anmw && anmStatus) {
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
        }
    }
#endif
}

#ifndef VERSION_JP
inline void MagicCamPos(float* cp, float* tpos, float d)
{
    float op[4];
    float mat[4][4];
    float tp[4];

    ZERO_VECTOR(op);
    op[0] = 1500.0f;
#ifdef VERSION_US
    op[2] = 50.0f;
#else
    op[2] = 70.0f;
#endif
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
    int cnt;
    sceVu0FVECTOR vp;
    sceVu0FVECTOR cp;
    cnt = actCount++;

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

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);

        sceVu0CopyVector(vp, targetPos);
        vp[2] = 200.0f;
        MagicCamPos(cp, targetPos, targetDirc);
        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);

#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
#endif
        LockPlayer(1);
#ifndef VERSION_US
        {
            int s[3] = { 0x9D, 0x9E, 0xA0 };
            m_skillID = SelectRandomSkill(s);
        }
        ccBossCinemaSkill(m_skillID);
#endif

        m_effStart = 0;

        actCount = 0;
        actProccess++;

        break;
    case 1:

#ifdef VERSION_US
        if (cnt == 60) {
            int s[3] = { 0x9D, 0x9E, 0xA0 };
            m_skillID = SelectRandomSkill(s);
            m_effStart = effSkillStart(this, m_skillID, 0, 0);
        }
#else
        if (cnt == 30) {
            ccSeOn(0xF5);
        }
        else if (cnt == 60) {
            m_effStart = effSkillStart(this, m_skillID, 0, 0);
        }
#endif

        if (m_effStart && m_effStart->endFlag) {
            m_effStart = 0;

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

        if (cnt == 50) {
            EndStageEffect(m_stageEff, 0x64000000, 15);

            actProccess++;
            actCount = 0;
        }

        break;
    case 3:

        if (cnt == 15) {
            bossCam->SetMode(6, 0.0f, 0, 0);
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();

            UnlockPlayer();
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif

            changeCamera(2);
            ChangeNextPattern();
        }
        break;
    }
}

void ccBoss07::OnThinkDashCenter()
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
            EntryAfterImage(0);
            if (actCount == 3) {
#ifdef VERSION_US
                ccSeOn3D(0x39, pos);
#else
                ccSeOn3DNote(0x39, pos, 0x37);
#endif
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

void ccBoss07::OnThinkMagic()
{
    int cnt;
    sceVu0FVECTOR vp, cp;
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
#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
        {
            int tbl[2] = { 0x114, 0x11C };

            m_skillID = tbl[1];
        }
        ccBossCinemaSkill(m_skillID);
#endif

        sceVu0CopyVector(vp, targetPos);
        vp[2] = 200.0f;
        MagicCamPos(cp, targetPos, targetDirc);
        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);

        actProccess++;

        break;
    case 1:

#ifndef VERSION_US
        if (cnt == 30) {
            ccSeOn(0xF5);
        }
#endif

        if (cnt == 75) {
#ifdef VERSION_US
            int tbl[2] = { 0x114, 0x11C };

            m_skillID = tbl[1];
#endif
            ccItemSkillRequest(this, targetChar, m_skillID, 1);

            actCount = 0;
            actProccess++;
        }
        break;
    case 2: {
        int wt;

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
            sceVu0FVECTOR v;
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
    }
    case 3:

        if (cnt == 15) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();

#ifdef VERSION_US
            EntryCmndTarget();
#else
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
            ShowCommandTarget(this);
#endif
            UnlockPlayer();
            if (bossCam) {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }

            ChangeNextPattern();
        }
        break;
    }
}

void ccBoss07::OnThinkPhantom()
{
    sceVu0FVECTOR tPos;
    ccChar* ch;
    int id;

    switch (actProccess) {
    case 0:
        ch = plw.pw;
        if (!ccCheckTarget(ch) || ch->condition.dead) {
            ch = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(ch) || ch->condition.dead) {
                ExecPattern(2, -1, 0, 0);
                break;
            }
        }
        sceVu0CopyVector(tPos, ch->pos);

        LockPlayer(1);

#ifdef VERSION_US
        EraseCmndTarget();
#else
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(0x19);
        }

        HideCommandTarget(this);
#endif

        id = ccBossEffPhantomCreate(tPos, centerDirc);
        m_effPhantom = ccGetBossEffAdrs(id);

        actProccess++;

        break;

    case 1:
        if (m_effPhantom && !m_effPhantom->m_bEnabled) {
            ccBossSkillDamage(this, pos, 25);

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

void ccBoss07::OnThinkDataDrainAtk()
{
    int pn;
#ifndef VERSION_US
    int count;
    count = actCount++;
#endif
    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(3, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        LockPlayer(0);
#ifdef VERSION_US
        EraseCmndTarget();

        pn = ccPartyManager.CheckMemberID(targetChar->base->id);
        ccMenu->RequestStreamMenu(98, 1 << pn);
#else
        HideCommandTarget(this);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(-1);
        }

        actCount = 0;
#endif

        actProccess++;

        break;
    case 1:

#ifndef VERSION_US
        if (count == 45) {
            pn = ccPartyManager.CheckMemberID(targetChar->base->id);
            ccMenu->RequestStreamMenu(104, 1 << pn);
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
#endif

        if (ccMenu->CheckMenuType() == -1) {
            UnlockPlayer();
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif

            if (ccCheckTarget(targetChar) && !targetChar->condition.dead) {
                targetChar->EntryAffect(this, 13, 0, 0, 0);
            }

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

void ccBoss07::OnThinkSpikeShot()
{
#ifdef VERSION_JP
    if (ccCheckTarget(targetChar)) {
        targetChar->EntryAffect(this, 5, 0x7FFF, 0, 0);
    }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    int count;
    count = actCount++;
#endif
    switch (actProccess) {
    case 0:
#ifdef VERSION_JP
        m_effSpike = ccGetBossEffAdrs(ccBossEffSpikeRainCreate(targetChar, this, 0));
        actProccess++;
#elif defined(VERSION_US)
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        m_effSpike = ccGetBossEffAdrs(ccBossEffSpikeRainCreate(targetChar, this, _SpikeShotCB));

        actProccess++;
#else
        if (count == 0) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ExecPattern(2, -1, 0, 0);
                break;
            }
            CalcTargetInfo();
            ccSeOnNote(0xF5, 0x39);
        }
        else if (count == 30) {
            m_effSpike = ccGetBossEffAdrs(ccBossEffSpikeRainCreate(targetChar, this, _SpikeShotCB));
            actCount = 0;
            actProccess++;
        }
#endif

        break;

    case 1:
#ifdef VERSION_JP
        if (!IsBossEffEnabled(m_effSpike)) {
            if (ccCheckTarget(targetChar)) {
                targetChar->EntryAffect(this, 6, 1, 0, 0);
            }
            ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
        }
#else
        if (ccCheckTarget(targetChar) && !targetChar->condition.dead) {
            targetChar->EntryAffect(this, 5, 0, 0, 0);
        }

        if (IsBossEffEnabled(m_effSpike) == 0) {
            ChangeNextPattern();
        }
#endif
        break;
    }
}

#ifndef VERSION_JP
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

inline void ccBoss07::_SpikeShotCB(ccChar* ch, float* pos, int index)
{
    SpikeHit(cmn_thisPtr, ch, pos, index);
}
#endif

void ccBoss07::OnThinkWander()
{
    moveSpd = 5.0f;

    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }

    if (!IsValidArea(posP)) {
        SetStopTime(30);
#ifdef VERSION_JP
        ChangeAction(21, 3, 4);
#else
        ChangeAction(BOSS_ACT_STOP, 3, 4);
#endif
    }

    switch (actProccess) {
    case 0:

        moveDirc = ccRandF(3.1415927f);
        actCount = ccRand() % 30 + 60;
        actProccess++;

        break;
    case 1:

        if (actCount-- == 0) {
#ifdef VERSION_JP
            ChangeAction(21, 3, 4);
#else
            ChangeAction(BOSS_ACT_STOP, 3, 4);
#endif
        }
        break;
    }

    ccSetDirc(&dirc[2], moveDirc, 0x100);
}

#ifdef VERSION_JP
void ccBoss07::OnThinkStop()
{
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    if (stop || condition.hold) {
        return;
    }
    if (actCount++ == (short)m_stopTime) {
        if (CheckEpitaph()) {
            ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
        }
        else {
            ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
        }
    }
}
#else
inline void OpenTransferMenu(ccMenuCtrl* m)
{
#ifdef VERSION_US
    m->streamNum = 0x60;
#else
    m->streamNum = 0x66;
#endif
    m->streamFlag = 0;
    m->openReqNum = 0x104A;
    m->mode = 0;
    m->firstTime = 1;
}
#endif

void ccBoss07::OnThinkTransfer()
{
    switch (actProccess) {
    case 0:

#ifdef VERSION_JP
        LockPlayer(0);
        anm->SetAnm(ccsc, "ANM_ex71in0", 0);
        EraseCmndTarget();
        OffAura();
#elif defined(VERSION_US)
        EraseCmndTarget();

        m_blendRate = 0.0f;
#else
        if (checkPartyAnnihilation() || compulsionGameOver) {
            ExecPattern(2, -1, 0, 0);
            break;
        }

        HideCommandTarget(this);
        OnBodyHit();

        m_blendRate = 0.0f;
        ccSeOn3DNote(0xF5, pos, 0x30);
#endif

        actProccess++;

        break;
    case 1:

#ifndef VERSION_JP
#ifndef VERSION_US
        switch (anm->frameNow) {
        case 55:
        case 65:
        case 70:
        case 80:
            ccSeOn(0xF4);
            break;
        }
#endif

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

#ifndef VERSION_US
        switch (anm->frameNow) {
        case 101:
        case 110:
        case 125:
            ccSeOnNote(0xF4, 0x37);
            break;
        }
#endif

        if (actProccess != 0) {
            sceVu0FVECTOR v;
#ifndef VERSION_US
            switch (anm->frameNow) {
            case 100:
            case 108:
            case 130:
            case 151:
                ccSeOn3DNote(0x38, pos, 0x3C);
                break;
            }
#endif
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
#endif
        if (anmStatus) {
            sceVu0FVECTOR offset;
            sceVu0FMATRIX mat;
            ZERO_VECTOR(offset);
            offset[0] = ccRandF(2000.0f);

            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
            sceVu0ApplyMatrix(offset, mat, offset);
            sceVu0AddVector(posP, centerPosP, offset);

            ccTransPosP2W(pos, posP);

            anm->SetAnm(ccsc, "ANM_ex71out0", 0);

#ifndef VERSION_JP
            ccBossEffTransEffectCreate(pos);

            actCount = 0;
#endif
            actProccess++;
        }
        break;
#ifdef VERSION_JP
    case 2:
#else
    case 4:

#ifndef VERSION_US
        switch (anm->frameNow) {
        case 45:
        case 55:
        case 65:
            ccSeOnNote(0xF4, 0x37);
            break;
        }
#endif

        if (actCount++ == 45) {
            ccBossEffTransEffectCreate(pos);
        }

#ifdef VERSION_US
        if (actCount > 45) {
            if (actProccess != 0) {
                sceVu0FVECTOR v;
                v[0] = 35.0f;
                v[1] = 15.0f;
                v[2] = 35.0f;
                v[3] = 1.0f;
                if (bossCam) {
                    bossCam->QuakeCam(v);
                }
            }
        }
#else
        switch (anm->frameNow) {
        case 21:
        case 48:
        case 60:
        case 74:
        case 89:
            ccSeOn3DNote(0x38, pos, 0x3C);
            break;
        }
        if ((anm->frameNow & 7) == 7) {
            sceVu0FVECTOR v;
            v[0] = 35.0f;
            v[1] = 15.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;
            if (bossCam) {
                bossCam->QuakeCam(v);
            }
        }
#endif

        if (anm->frameNow >= 80 && anm->frameNow <= 100) {
            m_blendRate -= 3.5f;
        }
        if (m_blendRate < 0.0f) {
            m_blendRate = 0.0f;
        }
#endif
        if (anmStatus) {
#ifdef VERSION_JP
            OnAura();
            UnlockPlayer();
            EntryCmndTarget();
            ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
#else
            if (m_defMode == 0) {
                SetDefMode(1);
            }
            else {
                SetDefMode(0);
            }

#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif

            ChangeNextPattern();
#endif
        }
        break;
    }
}

void ccBoss07::OnThinkChase()
{
#ifdef VERSION_JP
    moveSpd = 5.0f;
    ccSetDirc(&moveDirc, targetDirc, 0x100);
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }
    if (!IsValidArea(posP)) {
        SetStopTime(30);
        ChangeAction(21, 3, 4);
    }
#else
    int cnt;
    int targetDead;
#endif
    switch (actProccess) {
    case 0:

#ifdef VERSION_JP
        actCount = ccRand() % 30 + 60;
#else
        targetChar = SelectTarget(3, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        moveDirc = targetDirc;
        moveSpd = 100.0f;

#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
#endif
#endif

        actProccess++;

        break;
    case 1:

#ifdef VERSION_JP
        if (actCount-- == 0) {
            ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
        }
        if (targetDist < 500.0f) {
            ChangeAction(21, 3, 4);
        }
#elif defined(VERSION_US)
        cnt = actCount++;

        if ((cnt & 3) == 0) {
            EntryAfterImage(0);
            if (cnt == 0) {
                ccSeOn3D(0x39, pos);
            }
        }

        targetDead = 0;
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            targetDead = 1;
        }

        if (targetDist <= 150.0f || cnt >= 150 || !IsValidArea(posP) || targetDead) {
            actProccess++;
            EntryCmndTarget();
            ChangeNextPattern();
        }
#else
        cnt = actCount++;

        if ((cnt & 3) == 0) {
            EntryAfterImage(0);
            if (cnt == 0) {
                ccSeOn3DNote(0x39, pos, 0x37);
            }
        }

        targetDead = 0;
        if (!ccCheckTarget(targetChar) || targetChar->GetCondition()->dead) {
            targetDead = 1;
        }

        if (targetDist <= 150.0f || cnt >= 150 || !IsValidArea(posP) || targetDead) {
            actProccess++;
            ShowCommandTarget(this);
            ChangeNextPattern();
            return;
        }
        if (!IsValidArea(posP)) {
            ShowCommandTarget(this);
            ExecPattern(6, 500, 0, 0);
            return;
        }
        moveDirc = targetDirc;
        dirc[2] = moveDirc;
#endif
        break;
    }

#ifdef VERSION_JP
    dirc[2] = moveDirc;
#endif
}

#ifndef VERSION_JP
void ccBoss07::OnThinkEscape()
{
    int cnt;
    float d;
    float md;
    cnt = actCount++;

    moveSpd = 30.0f;

    if ((cnt & 31) == 0) {
        d = fabs(targetDirc - centerDirc);
        if (d < 1.5707964f) {
            md = targetDirc - 1.5707964f;
        }
        else {
            md = 1.5707964f + targetDirc;
        }
        // The original corrects d, not md, above pi
        if (md > 3.1415927f) {
            d -= 6.2831855f;
        }
        else if (md < -3.1415927f) {
            md += 6.2831855f;
        }
        actDirc[2] = md;
    }

    ccSetDirc(&moveDirc, actDirc[2], 0x100);

    if (!IsValidArea(posP)) {
        actDirc[2] = centerDirc;
    }

    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            return;
        }
        CalcTargetInfo();

        if (!IsValidArea(posP)) {
            moveDirc = centerDirc;
        }
        actProccess++;

        break;
    case 1:

        if (cnt == 300) {
            ChangeNextPattern();
            return;
        }

        if (stop || condition.hold) {
            moveSpd = 0.0f;
        }
        break;
    }

    dirc[2] = moveDirc;
}
#endif

void ccBoss07::OnThinkReturn()
{
    moveSpd = 5.0f;
    moveDirc = centerDirc;
    dirc[2] = moveDirc;

    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }

    switch (actProccess) {
    case 0:

        actCount = ccRand() % 30 + 90;
        actProccess++;

        break;
    case 1:

        if (actCount-- == 0) {
            SetStopTime(30);
#ifdef VERSION_JP
            ChangeAction(21, 3, 4);
#else
            ChangeAction(BOSS_ACT_STOP, 3, 4);
#endif
        }
        break;
    }
}

void ccBoss07::OnThinkEpitaph()
{
#ifndef VERSION_JP
    ccSetDirc(&dirc[2], targetDirc, 0x100);
#endif

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);

#ifdef VERSION_JP
    if (stop || condition.hold) {
        return;
    }

    targetChar = SelectTarget(0, 999999.0f);
    if (!targetChar) {
        ChangeAction(20, 3, 4);
        return;
    }
    CalcTargetInfo();

    switch (m_actPattern) {
    case 0:
        SetStopTime(60);
        ChangeAction(21, 3, 4);
        m_actPattern = 1;
        break;
    case 1: {
        int r = ccRand() & 1;
        if (r) {
            ChangeAction(20, 3, 4);
        }
        else {
            SetStopTime((ccRand() & 31) + 30);
            ChangeAction(21, 3, 4);
        }
        if (m_patCount[1]++ >= 4) {
            m_patCount[1] = 0;
            ChangeAction(BOSS_ACT_EPITAPH_ATK, 3, 4);
        }
        break;
    }
    }
#else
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

void ccBoss07::OnThinkEpitaphWave()
{
#ifndef VERSION_JP
    sceVu0FVECTOR v;
#endif
    int aws;
    switch (actProccess) {
    case 0:

        anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);
        anmw->frameSpd = 0x200;
#ifdef VERSION_JP
        LockPlayer(0);
#endif

        actProccess++;

        break;
    case 1:

#ifdef VERSION_JP
        if (actCount++ < 29) {
            break;
        }
        if (actCount == 30) {
            ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            scFadeDef->EntryFlash(15, 0x80E0FFFF);
        }
        aws = anmw->AnimateForward();
        anmw->SetMatrix_PosRotZYX(pos, dirc);
        DrawParts(anmw, 1);
        if (anmStatus && aws) {
            UnlockPlayer();
            ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
        }
        if (actCount == 60) {
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    sceVu0FVECTOR tposP;
                    sceVu0CopyVector(tposP, ch->posP);
                    if (ccGetDist(posP, tposP) < 900.0f) {
                        ch->EntryAffect(this, 1, 0, 0, 0);
                    }
                }
            }
        }
#else
#ifndef VERSION_US
        if (anm->frameNow == 11) {
            ccSeOn3D(0xDF, pos);
        }
        else if (anm->frameNow == 25) {
            ccSeOn3D(0xE0, pos);
        }
#endif

        if (actCount++ >= 29) {
            if (actCount == 30) {
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);
                scFadeDef->EntryFlash(15, 0x80E0FFFF);
            }
            else if (actCount == 45) {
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
#ifndef VERSION_US
                return;
#endif
            }
        }
#endif
        break;
    }
}

void ccBoss07::OnThinkPoison()
{
}

#ifdef VERSION_JP
void ccBoss07::OnAura()
{
    ChangeMode(m_modeID);
}

void ccBoss07::OffAura()
{
    if (m_effAura) {
        m_effAura->m_bEnabled = 0;
        m_effAura = 0;
    }
}

void ccBoss07::ChangeMode(int type)
{
    if (CheckEpitaph()) {
        return;
    }
    if (m_effAura) {
        m_effAura->m_bEnabled = 0;
    }
    if (type < 0 || type >= 3) {
        return;
    }
    int idtbl[3] = { 0, 1, 2 };
    m_modeID = type;
    m_effAura = ccGetBossEffAdrs(ccBossEffAuraGeneratorCreate(this, idtbl[type]));
}
#endif
