#line 2 "D:\\usr\\RpgUS\\prog\\source\\boss06.cpp"
#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "source/eventarea.h"
#include "source/boss.h"
#include "source/bosscam.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/effect.h"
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
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"
#include "source/areab0.h"
#include "source/effect2.h"
#include "source/bosseff.h"
#ifdef VERSION_JP
#include "string.h"
#endif

inline void SetBlurFunc(ccBossBlur* b, ccBossBlurFunc f)
{
    b->m_func = f;
}

class ccBoss06 : public ccBoss {
public:
    /* 0x29350, JP 0x28330 */ ccAnm* anmw;
    /* 0x29354, JP 0x28334 */ ccAnm* anmBallCharge;
    /* 0x29358, JP 0x28338 */ ccAnm* anmBall;
    /* 0x2935C, JP 0x2833C */ ccIBossEff* m_effLaser;
    /* 0x29360, JP 0x28340 */ ccIBossEff* m_effMagic;
    /* 0x29364, JP 0x28344 */ ccIBossEff* m_effDead;
#ifndef VERSION_JP
    /* 0x29368 */ int m_prevActNum;
    /* 0x2936C */ int m_skillID;
    /* 0x29370 */ ccEffect* m_effStart;
    /* 0x29374 */ int m_patMode;
#endif
    /* 0x29378, JP 0x28348 */ ccOmniLight* m_light;
    /* 0x2937C, JP 0x2834C */ float m_lightRot;
    /* 0x29380, JP 0x28350 */ int m_stageEff;
    /* 0x29390, JP 0x28360 */ sceVu0FVECTOR m_ballPos;
    /* 0x293A0, JP 0x28370 */ int m_bLaserEnd;
#ifdef VERSION_JP
    /* 0x28374 */ int m_dmgCount;
    /* 0x28378 */ int m_actPattern;
    /* 0x2837C */ int m_patCount[8];
    /* 0x2839C */ int m_forceCount;
    /* 0x283A0 */ int m_bHighDrive;
    /* 0x283A4 */ int m_bLightBallAtOne;
#endif
    /* 0x293B0, JP 0x283B0 */ sceVu0FVECTOR m_transferPos;
#ifndef VERSION_JP
    /* 0x293C0 */ float m_ballSpeed;
#endif
    /* 0x293C4, JP 0x283C0 */ ccBossBlurFunc m_orgBlurParamFunc;

    ccBoss06();
#ifdef VERSION_JP
    ~ccBoss06();
    void _InitPattern();
    void Main();
#endif
    void Action();
#ifndef VERSION_JP
    void SetPatternMode(int m);
#endif
    void Think();
    void Affect();
#ifndef VERSION_JP
    void ChangeAction(short n, short forbid, int af);
    int ExecPatternIndex(int* _patTbl, int _index);
    void Main();
    ~ccBoss06();
#endif
    void OnThinkNeutral();
#if defined(VERSION_KR) || defined(VERSION_PAL)
    void OnThinkDashCenter();
    void MagicBossCamera(float* vp, float* d, float* offset);
#endif
    void OnThinkDamage();
#ifndef VERSION_JP
    void OnThinkChase();
    void OnThinkSkill();
    void OnThinkEscape();
#endif
    void OnThinkTransfer();
    void OnThinkBackDash();
    void OnThinkLightBall();
    void OnThinkWave();
    void OnThinkCharm();
    void OnThinkEyeLaser();
#ifdef VERSION_JP
    void OnThinkChase();
#endif
    void OnThinkDead();
    void OnThinkDrain();
    void OnThinkEpitaph();
    void OnThinkEpitaphWave();
#ifndef VERSION_JP
    void OnThinkDataDrainAtk();
    void OnThinkMagic();
#endif
}; /* size 0x293d0, JP 0x283D0 */
#ifdef VERSION_JP
typedef char check_size_ccBoss06[sizeof(ccBoss06) == 0x283D0 ? 1 : -1];
#elif defined(VERSION_US)
typedef char check_size_ccBoss06[sizeof(ccBoss06) == 0x293d0 ? 1 : -1];

// Event camera views vp from offset rotated by d
inline void MagicCamera(float* vp, float* d, float* offset)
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
    changeCamera(3);
    cameraSetPos(cp, 3);
    cameraSetView(vp, 3);
}

inline void OpenDrainMenu(ccMenuCtrl* m, int n)
{
    m->streamNum = 92;
    m->streamFlag = 1 << n;
    m->openReqNum = 0x104A;
    m->mode = 0;
    m->firstTime = 1;
}
#else
typedef char check_size_ccBoss06[sizeof(ccBoss06) == 0x293d0 ? 1 : -1];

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

inline void OpenDrainMenu(ccMenuCtrl* m, int n)
{
    m->streamNum = 98;
    m->streamFlag = 1 << n;
    m->openReqNum = 0x104A;
    m->mode = 0;
    m->firstTime = 1;
}
#endif

#ifdef VERSION_JP
static char* BOSS06AnmTbl[18] = {
    "ANM_ex61nut0", "ANM_ex61dmg0", "ANM_ex61dmg1", "ANM_ex61atc0", "ANM_ex61atc1", "ANM_ex61mag0", 0, 0, 0, 0, 0, 0, "ANM_ex6xnut0", "ANM_ex6xatc0", "ANM_ex6xdea0", 0,
    0, 0,
};
#else
static char* BOSS06AnmTbl[25] = {
    "ANM_ex61nut0",
    "ANM_ex61dmg0",
    "ANM_ex61dmg1",
    "ANM_ex61atc0",
    "ANM_ex61atc1",
    "ANM_ex61mag0",
    0,
    0,
    0,
    0,
    0,
    0,
    "ANM_ex6xnut0",
    "ANM_ex6xatc0",
    "ANM_ex6xdea0",
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};

static int boss06NormalActTbl[18] = { 2, 90, 4, 1, 3, 2, 60, 10, -1, 4, 1, 2, 120, 18, 2, 120, 14, -1 };

static int boss06SuperActTbl[1] = { -1 };

static int boss06ExpertActTbl[21] = { 2, 150, 17, 3, 10, -1, 2, 60, 4, 15, 3, 2, 120, 18, 3, 14, 2, 150, 4, 1, -1 };

static int boss6EpitaphActTbl[18] = { 2, 90, 4, 1, 3, 2, 60, 18, 1, 2, 60, 10, -1, 2, 60, 11, 151, -1 };
#endif

static float g_sinRot;

static void ccThBoss06Delete(void* bs)
{
    delete (ccBoss06*)bs;
}

static void ccBoss06BlurParamFuncCB(float* s, float*, unsigned int* abgr)
{
    float rot = g_sinRot;

    rot += 0.034906585f;
    if (rot > 3.1415927f) {
        rot -= 6.2831855f;
    }
    g_sinRot = rot;

    *s = 1.0f + 0.2f * sinf(rot);
    *abgr = 0x70808080;
}

void ccThBoss06(ccTscb* tscb)
{
    ccBoss06* bs;
    tscb->name = "BOSS06";

    bs = new ccBoss06;

    SetDeleteFunc(tscb, ccThBoss06Delete, bs);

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

ccBoss06::ccBoss06()
{
#ifdef VERSION_JP
    SetBaseParam(ccGetBossParam(5), &param);
#else
    SetBaseParam(ccGetBossParam(5), &param); // FAKEMATCH: the original expression that loads this before the table assignment is unknown.
    GetCondition();
#endif

    actAnmTbl = BOSS06AnmTbl;

    OffExit();

    OnDraw();

    OnBodyHit();

    OnCheatHP();

    ((ccChar*)plw.pw)->GetPos(pos);
    ((ccChar*)plw.pw)->GetDirc(dirc);
    pos[1] -= 500.0f;
    pos[2] += 50.0f;

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);

#ifdef VERSION_PAL
    ccsc = ccStream::GetCCSAdrs("x61" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("x61");
#endif

    anm = new ccAnm;

#ifdef VERSION_JP
    ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);
#else
    ChangeAction(BOSS_ACT_NEUTRAL, 0, 1);
#endif

    anmw = new ccAnm;

    anmBall = new ccAnm;
    anmBallCharge = new ccAnm;

    m_light = 0;

    ccEntryCmnd(this);

    m_effLaser = 0;
    m_effMagic = 0;
    m_effDead = 0;
    m_light = 0;
    m_lightRot = 0.0f;
    m_stageEff = -1;
    sceVu0UnitVector(m_ballPos);
    m_bLaserEnd = 0;
#ifdef VERSION_JP
    m_dmgCount = 0;
    m_actPattern = 0;
    for (int i = 0; i < 8; i++) {
        m_patCount[i] = 0;
    }
    m_forceCount = 0;
    m_bHighDrive = 0;
    m_bLightBallAtOne = 0;
    m_effDead = 0;
    m_forceCount = 0;
    m_actPattern = 0;
    memset(m_patCount, 0, sizeof(m_patCount));
    m_bHighDrive = 0;
    m_dmgCount = 0;
#else
    m_skillID = 0;
    m_effStart = 0;
    m_effDead = 0;
    m_prevActNum = 0;
#endif

    m_orgBlurParamFunc = 0;

    InitCenterPos();
    InitAfterImage(anm, 32);
    InitBossEffect(32);
    InitStageEffect();

#ifdef VERSION_JP
    _InitPattern();
#endif

    InitBossCamera(250.0f, 1000.0f);

    sceVu0CopyVector(m_transferPos, centerPos);

    bossBlur->Enable();
    SetBlurFunc(bossBlur, ccBoss03BlurParamCB);

    SetBlendTypeAfterImage(0);

#ifndef VERSION_JP
    SetPatternMode(0);
#endif
}

ccBoss06::~ccBoss06()
{
    delete anm;
    delete anmw;
    delete anmBallCharge;
    delete anmBall;
}

#ifdef VERSION_JP
void ccBoss06::_InitPattern()
{
    m_actPattern = 0;
    memset(m_patCount, 0, 3 * sizeof(int));
}
#else
void ccBoss06::SetPatternMode(int m)
{
    int* tbl[4] = { boss06NormalActTbl, boss06SuperActTbl, boss06ExpertActTbl, boss6EpitaphActTbl };

    SetPatternTbl(tbl[m]);
    m_patMode = m;

    patIndex = ExecPatternIndex(tbl[m], 0);
}

int ccBoss06::ExecPatternIndex(int* _patTbl, int _index)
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
    case 2:

        st = patTbl[index++];
        if (st == -1 && checkPartyAnnihilation() == 0) {
            st = 30;
        }

        SetStopTime(st);

        if (CheckEpitaph()) {
            ChangeAction(BOSS_ACT_EPITAPH, 3, 1);
        }
        else {
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 1);
        }

        break;
    case 14:

        ChangeAction(BOSS_ACT_ATK0, 3, 1);
        break;
    case 15:

        ChangeAction(BOSS_ACT_ATK2, 3, 1);
        break;
    case 16:

        ChangeAction(BOSS_ACT_ATK3, 3, 1);
        break;
    case 1:

        if (CheckEpitaph()) {
            ChangeAction(BOSS_ACT_EPITAPH_ATK, 3, 1);
        }
        else {
            ChangeAction(BOSS_ACT_ATK1, 3, 1);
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
            int s[3] = { 0x9D, 0x9E, 0xA0 }; // Random sound; its play call is compiled out
            s[abs(ccRand() % 3)];

            ChangeAction(22, 3, 1);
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
    case 17:

        ChangeAction(23, 3, 1);
        break;
    case 18:

        ChangeAction(24, 3, 1);
        break;
    default:

        index = ccBoss::ExecPatternIndex(_patTbl, _index);
        break;
    }

    return index;
}
#endif

void ccBoss06::Main()
{
    ccBoss::Main();
    condition.hold = 0;

#ifndef VERSION_JP
    if ((lockPlayer || m_bEraseTarget) && !CheckEpitaph() && ((ccBossParam*)personality)->PPcount > 0) {
        ((ccBossParam*)personality)->PPcount++;
    }
#endif
}

void ccBoss06::Action()
{
}

void ccBoss06::Think()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:

        OnThinkNeutral();
        break;
    case BOSS_ACT_DMG0:
    case BOSS_ACT_DMG1:

        OnThinkDamage();
        break;
    case BOSS_ACT_ATK0:

        OnThinkLightBall();
        break;
    case BOSS_ACT_ATK1:

        OnThinkWave();
        break;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    case BOSS_ACT_MOV0:
        OnThinkDashCenter();
        break;
#endif
    case BOSS_ACT_ATK2:

        OnThinkCharm();
        break;
    case BOSS_ACT_ATK3:

        OnThinkEyeLaser();
        break;
#ifdef VERSION_JP
    case 20:
#else
    case BOSS_ACT_CHASE:
#endif

        OnThinkChase();
        break;
    case BOSS_ACT_DEAD:

        OnThinkDead();
        break;
    case BOSS_ACT_DRAIN:

        OnThinkDrain();
        break;
    case BOSS_ACT_EPITAPH:

        OnThinkEpitaph();
        break;
    case BOSS_ACT_EPITAPH_ATK:

        OnThinkEpitaphWave();
        break;
#ifdef VERSION_JP
    case 21:
#else
    case 20:
#endif

        OnThinkBackDash();
        break;
#ifdef VERSION_JP
    case 22:
#else
    case 21:
#endif
        OnThinkTransfer();
        break;
#ifndef VERSION_JP
    case BOSS_ACT_ESCAPE:

        OnThinkEscape();
        break;
    case 22:

        OnThinkSkill();
        break;
    case 23:

        OnThinkDataDrainAtk();
        break;
    case 24:

        OnThinkMagic();
        break;
#endif
    default:

#ifdef VERSION_JP
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);
#else
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 1);
#endif
        break;
    }
}

void ccBoss06::Affect()
{
#ifdef VERSION_JP
    ccBoss::Affect();
#else
    signed short hp;
    signed short mhp;
    signed short p0;
    int stopCounter;
    int stopTime;
    hp = HP;
    mhp = GetMaxHP();
    p0 = GetAffectParam(0);
#endif

    switch (affectType) {
    case 1:
    case 3:

#ifdef VERSION_JP
        m_dmgCount++;
        if (!m_bHighDrive && GetPP() >= (GetMaxPP() >> 1)) {
            m_bHighDrive = 1;
            m_bLightBallAtOne = 1;
        }
#else
        if (checkPartyAnnihilation() || compulsionGameOver) {
            break;
        }

        ccEntryFlyFontNew(2, (int)p0, pos, this, 1.0f, 1.0f);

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

            ccClearSpcCondition();

            ClearCondition();
#ifndef VERSION_US
            moveSpd = 0.0f;
            sceVu0UnitVector(moveVector);
#endif

            ChangeAction(BOSS_ACT_DEAD, 2, 1);
        }

        else if (affectType == 1 && !CheckActNum()) {
            stopCounter = m_stopCounter;
            stopTime = m_stopTime;

#ifdef VERSION_US
            ChangeAction((unsigned char)((ccSys->count & 1) ? 1 : 2), 0, 1);
#else
            ChangeAction((ccSys->count & 1) ? (unsigned char)1 : (unsigned char)2, 0, 1);
#endif

            m_stopTime = stopTime;
            m_stopCounter = stopCounter;
        }

        HP = hp;

        if (GetPP() >= GetMaxPP() >> 1 && !m_patMode) {
            SetPatternMode(2);
        }
        break;
    default:

        ccBoss::Affect();
#endif
        break;
    }
}

#ifndef VERSION_JP
void ccBoss06::ChangeAction(short n, short forbid, int af)
{
    int chg = 0;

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
        m_prevActNum = actNum;
        actNum = n;
        actProccess = 0;
        actCount = 0;
        if (af && actAnmTbl[actNum]) {
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(actAnmTbl[actNum], 0), 0);
            if (!epitaph && actNum == BOSS_ACT_EPITAPH) {
                epitaph = 1;
            }
        }
    }
}
#endif

void ccBoss06::OnThinkNeutral()
{
#ifdef VERSION_JP
    short type;
#endif
    ccSetDirc(&dirc[2], targetDirc, 0x100);

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);

#ifdef VERSION_JP
    if (stop || condition.hold) {
        return;
    }

    type = GetPP() > (GetMaxPP() >> 1) ? 3 : 0;
    targetChar = SelectTarget(type, 999999.0f);
    if (!targetChar) {
        SetStopTime(30);
        return;
    }
    CalcTargetInfo();
    if (!IsValidArea(posP)) {
        ChangeAction(22, 3, 0);
        return;
    }

    if (m_dmgCount > 30) {
        if (m_bHighDrive) {
            short act;
            int r = abs(ccRand() & 255);
            if (r < 128) {
                act = 4;
            }
            else if (r < 192) {
                act = 21;
            }
            else if (r < 250) {
                act = 3;
            }
            else {
                act = 5;
            }
            ChangeAction(act, 3, 4);
            m_forceCount++;
            if (m_forceCount >= 7) {
                ChangeAction(BOSS_ACT_ATK0, 3, 4);
                m_forceCount = 0;
            }
        }
        else {
            int r = abs(ccRand() & 15);
            if (r < 8) {
                ChangeAction(BOSS_ACT_ATK3, 3, 0);
            }
            else if (r < 13) {
                ChangeAction(BOSS_ACT_ATK1, 3, 4);
            }
            else {
                ChangeAction(BOSS_ACT_ATK0, 3, 4);
            }
        }
        m_dmgCount = 0;
        return;
    }

    if ((short)m_stopTime > 0) {
        if (m_stopTime) {
            m_stopTime--;
        }
        return;
    }
    if (m_bLightBallAtOne) {
        m_bLightBallAtOne = 0;
        ChangeAction(BOSS_ACT_ATK0, 3, 4);
        return;
    }

    switch (m_actPattern) {
    case 0:
        SetStopTime(60);
        m_actPattern = 1;
        m_patCount[m_actPattern] = ccRand() % 2 + 2;
        break;
    case 1:
        if (targetDist < 1000.0f) {
            int r = abs(ccRand() & 255);
            if (r > 200) {
                ChangeAction(21, 3, 0);
            }
            else {
                SetStopTime(60);
            }
        }
        else {
            int r = abs(ccRand() & 1);
            if (r) {
                ChangeAction(20, 3, 4);
            }
            else {
                sceVu0FVECTOR tp;
                sceVu0CopyVector(tp, targetChar->pos);
                sceVu0CopyVector(m_transferPos, tp);
                ChangeAction(22, 3, 0);
            }
        }
        if (--m_patCount[m_actPattern] < 0) {
            m_actPattern = 2;
            if (m_bHighDrive) {
                m_patCount[m_actPattern] = ccRand() % 4 + 2;
            }
            else {
                m_patCount[m_actPattern] = 2;
            }
        }
        break;
    case 2: {
        short act;
        if (m_bHighDrive) {
            if (targetDist < 700.0f) {
                int r = ccRand() & 255;
                if (r < 200) {
                    act = 6;
                }
                else if (r < 230) {
                    act = 4;
                }
                else if (r & 1) {
                    act = 3;
                }
                else {
                    act = 5;
                }
            }
            else {
                int r = ccRand() & 1;
                act = r ? 3 : 20;
            }
            if (m_forceCount >= 7) {
                int r = ccRand();
                act = targetDist < 700.0f ? 3 : 5;
            }
        }
        else {
            int r = ccRand() & 1;
            act = r ? 4 : 6;
        }
        if (act == 5 || act == 3) {
            if (m_forceCount < 6) {
                act = 20;
            }
            else {
                m_forceCount = 0;
            }
        }
        else {
            m_forceCount++;
        }
        ChangeAction(act, 3, 4);
        SetStopTime((ccRand() & 15) + 30);
        if (--m_patCount[m_actPattern] < 0) {
            m_actPattern = 1;
            m_patCount[m_actPattern] = (ccRand() & 1) + 1;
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

void ccBoss06::OnThinkDamage()
{
#ifdef VERSION_JP
    OnThinkNeutral();
#else
    int stopCounter;
    int stopTime;
#ifdef VERSION_US
    if (!actProccess) {
        actProccess++;

        if (ccSys->count & 1) {
            ccSeOn3DNote(0xC2, pos, 0x37);
        }
        else {
            ccSeOn3DNote(0xB3, pos, 0x32);
        }
    }
#else
    if (!actProccess) {
        actProccess++;

        if (!CheckEpitaph() && (ccSys->count & 1)) {
            ccSeOn3D(0xF3, pos);
        }
        else {
            ccSeOn3D(0xF3, pos);
        }
    }
#endif

    stopCounter = m_stopCounter;
    stopTime = m_stopTime;

    if (stopTime > 0 && stopTime != stopCounter) {
        stopCounter++;
    }
#endif
    if (anmStatus) {
#ifdef VERSION_JP
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);
#else
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 1);
#endif
    }

#ifndef VERSION_JP
    m_stopTime = stopTime;
    m_stopCounter = stopCounter;
#endif
}

#ifndef VERSION_JP
void ccBoss06::OnThinkChase()
{
    int cnt = actCount++;

    if ((cnt & 3) == 0) {
        SetBlendTypeAfterImage(1);
        EntryAfterImage(0);
        SetBlendTypeAfterImage(0);
        if (cnt == 1) {
            ccSeOn3D(0xE0, pos);
        }
    }

    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(4, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            return;
        }
        CalcTargetInfo();

#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
#endif

        moveDirc = targetDirc;
        moveSpd = 100.0f;

        actProccess++;

        break;

    case 1:
        if (targetDist < 300.0f || cnt > 300) {
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif
            ChangeNextPattern();
            return;
        }

#ifndef VERSION_US
        if (!IsValidArea(posP)) {
            ShowCommandTarget(this);
            ExecPattern(6, 500, 0, 0);
            return;
        }
#endif
        break;
    }

#ifndef VERSION_US
    moveDirc = targetDirc;
#endif

    dirc[2] = moveDirc;
}

#ifndef VERSION_US
void ccBoss06::OnThinkDashCenter()
{
    sceVu0FVECTOR tpP;
    SpdUp(50.0f, 50.0f);

    switch (actProccess) {
    case 0:
        HideCommandTarget(this);
        actProccess++;
        ccSeOn3D(0xE5, pos);
        break;
    case 1:
        if ((actCount & 3) == 3) {
            EntryAfterImage(0);
            if (actCount == 3) {
                ccSeOn3DNote(0x39, pos, 0x37);
                ccSeOn3D(0x39, pos);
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
        ShowCommandTarget(this);
        ChangeNextPattern();
        break;
    }
}

// MagicCamera through the boss camera's free mode.
inline void ccBoss06::MagicBossCamera(float* vp, float* d, float* offset)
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
    bossCam->SetMode(5, 0.0f, 0, 0);
    bossCam->SetFreeCamPosView(cp, vp);
}
#endif

void ccBoss06::OnThinkSkill()
{
    sceVu0FVECTOR vp;
    sceVu0FVECTOR d;
    sceVu0FVECTOR offset;
    float height;
#ifndef VERSION_US
    int count;
    count = actCount++;
#endif
    ccSetDirc(&dirc[2], targetDirc, 0x100);

    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(4, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);

        height = 200.0f;

        sceVu0CopyVector(vp, targetPos);
        vp[2] = height;
        sceVu0UnitVector(d);
        d[2] = targetDirc;

        sceVu0UnitVector(offset);
        offset[0] = 1000.0f;

#ifdef VERSION_US
        MagicCamera(vp, d, offset);
#else
        MagicBossCamera(vp, d, offset);

        HideCommandTarget(this);
        LockPlayer(1);
#endif
        {
            int s[3] = { 0x9D, 0x9E, 0xA0 };

            m_skillID = 0xA1;
        }

#ifdef VERSION_US
        m_effStart = effSkillStart(this, m_skillID, 0, 0);

        EraseCmndTarget();
        LockPlayer(1);
#else
        ccBossCinemaSkill(m_skillID);

        actCount = 0;
#endif

        actProccess++;

        break;
    case 1:

#ifdef VERSION_US
        if (actCount++ >= 15 && m_effStart && m_effStart->endFlag) {
            EntryCmndTarget();

            ccItemSkillCompel(this, targetChar, m_skillID, 0);
            EraseCmndTarget();

            actCount = 0;
            actProccess++;
        }
#else
        if (count >= 45) {
            m_effStart = effSkillStart(this, m_skillID, 0, 0);
            actCount = 0;
            actProccess++;
        }
#endif
        break;
    case 2:

#ifdef VERSION_US
        if (actCount++ == 50) {
            EndStageEffect(m_stageEff, 0x64000000, 15);
            actProccess++;
            actCount = 0;
        }
#else
        if (m_effStart && m_effStart->endFlag) {
            m_effStart = 0;
        }
        if (count >= 15 && !m_effStart) {
            ShowCommandTarget(this);

            ccItemSkillCompel(this, targetChar, m_skillID, 0);
            HideCommandTarget(this);

            actCount = 0;
            actProccess++;
        }
#endif

        break;
    case 3:

#ifdef VERSION_US
        if (actCount++ == 15) {
            UnlockPlayer();
            EntryCmndTarget();

            changeCamera(2);

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();

            ChangeNextPattern();
        }
#else
        if (count == 50) {
            EndStageEffect(m_stageEff, 0x64000000, 15);
            actProccess++;
            actCount = 0;
        }

        break;
    case 4:

        if (count == 15) {
            UnlockPlayer();
            ShowCommandTarget(this);

            bossCam->SetMode(6, 0.0f, 0, 0);

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }

            ChangeNextPattern();
        }
#endif
        break;
    }
}

void ccBoss06::OnThinkEscape()
{
    int cnt;
    float d;
    float md;
    cnt = actCount++;

    moveSpd = 30.0f;

    if (!(cnt & 0x1F)) {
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

void ccBoss06::OnThinkTransfer()
{
    float t;

    switch (actProccess) {
    case 0:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        HideCommandTarget(this);
#else
        EraseCmndTarget();
#endif

        if (bossBlur) {
            m_orgBlurParamFunc = bossBlur->m_func;
            SetBlurFunc(bossBlur, ccBoss06BlurParamFuncCB);
            g_sinRot = -1.5707964f;
        }

        actProccess++;

        break;

    case 1:
        t = GetSetTransparency();
        t -= 0.011111111f;
        if (t < 0.0f) {
            t = 0.0f;

            sceVu0CopyVector(pos, m_transferPos);

            actProccess++;
        }
        setTransparency = transparency = t;

        break;

    case 2:
        t = GetSetTransparency();
        t += 0.06666667f;
        if (t > 1.0f) {
            t = 1.0f;

            if (bossBlur) {
                bossBlur->Disable();
            }
            else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                ShowCommandTarget(this);
#else
                EntryCmndTarget();
#endif
                ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
            }

            actProccess++;
        }
        setTransparency = transparency = t;

        break;

    case 3:
        if (bossBlur && bossBlur->m_exit) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ShowCommandTarget(this);
#else
            EntryCmndTarget();
#endif
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
            SetBlurFunc(bossBlur, m_orgBlurParamFunc);
            bossBlur->Enable();

            sceVu0CopyVector(m_transferPos, centerPos);
        }
        break;
    }
    ccSetDirc(&dirc[2], targetDirc, 0x100);
}

void ccBoss06::OnThinkBackDash()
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ShowCommandTarget(this);
#else
            EntryCmndTarget();
#endif
            moveSpd = 0.0f;
            sceVu0UnitVector(moveVector);
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
            return;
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
            ChangeAction(BOSS_ACT_NEUTRAL, 3, 0);
        }
    }

    dirc[2] = moveDirc;
}

void ccBoss06::OnThinkLightBall()
{
    worldman->SetActiveLayer(3);

    if (anm->frameNow <= 40 && (anm->frameNow & 3) == 0) {
        ENTRYAFTERIMAGE_T t;
        t.color = -1;
        t.transSpd = -0.033333335f;
        t.colorAlpha = 0.0f;
        t.colorSpd = 0.0f;
        t.transparency = 1.0f;
        EntryAfterImage(&t);
    }

    switch (actProccess) {
    case 0: {
        ccOmniLight* light;
#ifndef VERSION_JP
        sceVu0FVECTOR vp;
        sceVu0FVECTOR d;
        sceVu0FVECTOR offset;
        m_ballSpeed = 100.0f;
#endif
        anmBallCharge->SetAnm(ccsc, "ANM_ex61efc0", 0);
        anmBall->SetAnm(ccsc, "ANM_ex61efc1", 0);

        sceVu0CopyVector(m_ballPos, pos);
        m_ballPos[2] = 550.0f;

        light = new ccOmniLight;
        ccSetColor(light->color, 0xFFFFFF, 1.0f);
        light->intensity = 1.0f;
        light->farDownStart = 0.0f;
        light->farDownEnd = 500.0f;
        light->farDownEnd2 = 250000.0f;

        cc3d->lightGrp.AddGrp(light);
        m_light = light;

        m_lightRot = ccRandF(3.1415927f);

#ifdef VERSION_JP
        LockPlayer(0);
#elif defined(VERSION_US)
        LockPlayer(1);
        EraseCmndTarget();

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
#else
        LockPlayer(1);
        HideCommandTarget(this);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(0x15);
        }

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
#endif
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);

#ifndef VERSION_JP
        sceVu0CopyVector(vp, pos);
        sceVu0CopyVector(d, dirc);
        d[2] = targetDirc;
        sceVu0UnitVector(offset);
        offset[0] = 2000.0f;
        vp[2] += 300.0f;
#ifdef VERSION_US
        MagicCamera(vp, d, offset);
#else
        MagicBossCamera(vp, d, offset);
#endif

        dirc[2] = targetDirc;
#ifndef VERSION_US
        ccSeOn(0xF2);
#endif
#endif

        actProccess++;

        break;
    }
    case 1:

        if (anm->frameNow >= 20) {
            int acs;
            sceVu0FVECTOR p;
            sceVu0FMATRIX mat;
            sceVu0FVECTOR offset;
            float rotZ;
            acs = anmBallCharge->AnimateForward();

            sceVu0CopyVector(p, pos);
            p[2] = 550.0f;

            anmBallCharge->SetMatrix_PosRotZYX(p, dirc);
            anmBallCharge->Draw();

            sceVu0CopyVector(p, pos);
            p[2] = 300.0f;

            rotZ = m_lightRot;
            rotZ += 0.20943952f;
            if (rotZ > 3.1415927f) {
                rotZ -= 6.2831855f;
            }
            m_lightRot = rotZ;
            sceVu0UnitVector(offset);
            offset[0] = 200.0f;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixZ(mat, mat, -1.5707964f);
            sceVu0RotMatrixZ(mat, mat, rotZ);
            sceVu0ApplyMatrix(offset, mat, offset);
            ccTransPosW2P(p, p);
            sceVu0AddVector(p, p, offset);
            ccTransPosP2W(p, p);
            m_light->SetTransMatrix(p);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (anm->frameNow == 20) {
                ccSeOnNote(0xF6, 0x37);
            }
#endif

            if (acs) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                ccSeOnNote(0x39, 0x3C);
#endif
                cc3d->DelLightGrp(m_light);
                delete m_light;
                m_light = 0;

                actProccess++;
            }
        }

        break;
    case 2: {
        sceVu0FVECTOR v;
        sceVu0FVECTOR p;
        sceVu0FMATRIX mat;
        float tan;
        tan = atan2f(550.0f, targetDist);

        sceVu0UnitVector(v);
        sceVu0UnitMatrix(mat);

        if (tan < -3.1415927f) {
            tan += 6.2831855f;
        }
        if (tan > 3.1415927f) {
            tan -= 6.2831855f;
        }

#ifdef VERSION_JP
        v[0] = 100.0f;
#else
        v[0] = m_ballSpeed;
#endif
        sceVu0RotMatrixY(mat, mat, tan);
        sceVu0RotMatrixZ(mat, mat, targetDirc);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(v, mat, v);

        ccTransPosW2P(p, m_ballPos);
        sceVu0AddVector(p, p, v);
        ccTransPosP2W(m_ballPos, p);

        anmBall->AnimateForward();
        anmBall->SetMatrix_PosRotZYX(m_ballPos, dirc);
        anmBall->Draw();

#ifndef VERSION_JP
        if (anm->frameNow == 140) {
            sceVu0FVECTOR vp;
            sceVu0FVECTOR d;
            sceVu0FVECTOR offset;
            sceVu0CopyVector(vp, targetPos);
            sceVu0CopyVector(d, dirc);
            sceVu0UnitVector(offset);
            offset[0] = 1500.0f;
            offset[2] = 100.0f;
#ifdef VERSION_US
            MagicCamera(vp, d, offset);
#else
            MagicBossCamera(vp, d, offset);
#endif
            vp[2] += 200.0f;
        }

        m_ballSpeed += 2.5f;
        if (m_ballSpeed > 500.0f) {
            m_ballSpeed = 500.0f;
        }
#endif
        if (m_ballPos[2] <= 0.0f) {
            actProccess++;

#ifdef VERSION_JP
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    sceVu0FVECTOR tposP;
                    sceVu0CopyVector(tposP, ch->posP);
                    if (ccGetDist(posP, tposP) < 2000.0f) {
                        ch->EntryAffect(this, 1, 0, 0, 0);
                    }
                }
            }
#else
            ccBossSkillDamage(this, targetPos, 21);
#endif

            m_ballPos[2] = 0.0f;
            ccBossEffLightBallShockCreate(m_ballPos);

#ifdef VERSION_US
            actCount = 0;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
            ccSeOnNote(0x23, 0x3C);

            actCount = 0;
#endif
        }
        break;
    }
    case 3:
#ifdef VERSION_JP
        if (anmStatus) {
            UnlockPlayer();
            EndStageEffect(m_stageEff, 0x64000000, 15);
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
            ZERO_VECTOR(moveVector);
        }
#else
        if (actCount++ >= 60 && anmStatus) {
#ifdef VERSION_US
            changeCamera(2);
#else
            bossCam->SetMode(6, 0.0f, 0, 0);
#endif
            EndStageEffect(m_stageEff, 0x64000000, 15);
            actCount = 0;
            actProccess++;
        }
        break;
    case 4:

        if (actCount++ == 15) {
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
#endif
            UnlockPlayer();
            ChangeNextPattern();
        }
#endif
        break;
    }
    worldman->SetActiveLayer(0);
}

void ccBoss06::OnThinkWave()
{
    int aws;
    sceVu0FVECTOR p;
    sceVu0FVECTOR s;
#ifndef VERSION_JP
    sceVu0FVECTOR v;
#endif
    switch (actProccess) {
    case 0:

        anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
        anmw->frameSpd = 0x200;
        actProccess++;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ccSeOn3DNote(0xF2, pos, 0x3E);
#endif

        break;
    case 1:

        if (anm->frameNow < 40) {
            break;
        }
        if (anm->frameNow == 40) {
            ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            scFadeDef->EntryFlash(15, 0x00E0FFFF);
        }

#ifdef VERSION_JP
        if (actCount++ == 15) {
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    sceVu0FVECTOR tposP;
                    sceVu0CopyVector(tposP, ch->posP);
                    if (ccGetDist(posP, tposP) < 1800.0f) {
                        ch->EntryAffect(this, 1, 0, 0, 0);
                    }
                }
            }
        }
#else
        else if (actCount++ == 15) {
            condition.drainSP = 100;
            ccBossSkillDamage(this, pos, 22);
            condition.drainHP = 0;
            condition.drainSP = 0;
        }
#endif

        aws = anmw->AnimateForward();

        sceVu0CopyVector(p, pos);
        p[2] += 50.0f;
        s[0] = s[1] = s[2] = 2.0f;
        s[3] = 1.0f;
        anmw->SetMatrix_PosRotZYXScale(p, dirc, s);
        DrawParts(anmw, 0);

        if (aws && anmStatus) {
#ifdef VERSION_JP
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
#else
            ChangeNextPattern();
#endif
        }

#ifndef VERSION_JP
        if (checkCameraShakeRange(pos)) {
            v[0] = 35.0f;
            v[1] = 35.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;

            if (bossCam) {
                bossCam->QuakeCam(v);
            }
        }
#endif
        break;
    }
}

void ccBoss06::OnThinkCharm()
{
#ifdef VERSION_JP
    unsigned int col = 0x64000000;
#else
    unsigned int col;
    col = 0x64FF7FFF;
#endif

    if ((anm->frameNow & 7) == 0) {
        ENTRYAFTERIMAGE_T t;
        t.color = -1;
#ifdef VERSION_JP
        t.colorSpd = t.colorAlpha = 0.0f;
        t.transparency = 1.0f;
        t.transSpd = -1.0f / 30.0f;
#else
        t.colorSpd = 0.0f;
        t.colorAlpha = 0.0f;
        t.transparency = 1.0f;
        t.transSpd = -0.033333335f;
#endif
        EntryAfterImage(&t);
    }

    switch (actProccess) {
#ifdef VERSION_JP
    case 0:
        m_stageEff = BeginStageEffect(col, 15, 15, 30000);
        actProccess++;
#else
    case 0: {
        ccChar* ch;

        int bAlived = 0;
        int i;
        sceVu0FVECTOR d;
        sceVu0FVECTOR offset;
        sceVu0FVECTOR vp;
        for (i = 0; i < 3; i++) {
            ch = ccPartyManager.GetMemberChar(i);
            if (ccCheckTarget(ch) && !ch->condition.dead) {
                bAlived = 1;
            }
        }
        if (!bAlived) {
            ExecPattern(2, -1, 0, 0);
            break;
        }

        LockPlayer(1);
#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(0x45);
        }
#endif

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(col, 15, 15, 30000);

        dirc[2] = targetDirc;

        sceVu0CopyVector(vp, pos);
        sceVu0UnitVector(d);
        d[2] = targetDirc;
        sceVu0UnitVector(offset);
        offset[0] = 1000.0f;
        offset[2] = 150.0f;
        vp[2] += 200.0f;
#ifdef VERSION_US
        MagicCamera(vp, d, offset);
#else
        MagicBossCamera(vp, d, offset);
#endif

        actProccess++;

        break;
    }
    case 1:

#ifndef VERSION_US
        if (anm->frameNow == 2) {
            ccSeOnNote(0xF2, 0x3B);
        }
        else if (anm->frameNow == 40) {
            ccSeOnNote(0xF2, 0x3E);
        }
        else if (anm->frameNow == 70) {
            ccSeOnNote(0xF2, 0x3C);
        }
#endif

        if (anm->frameNow == 95) {
            ccChar* ch;
            int i;
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ccCheckTarget(ch) && !ch->condition.dead) {
                    ccItemSkillCompel(this, ch, 0x9F, 0);
                }
            }
        }
        else if (anmStatus) {
            EndStageEffect(m_stageEff, col, 15);

            actCount = 0;
            actProccess++;
        }
        break;
    case 2:

        if (actCount++ == 15) {
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();

#ifdef VERSION_US
            changeCamera(2);

            UnlockPlayer();
            EntryCmndTarget();
#else
            bossCam->SetMode(6, 0.0f, 0, 0);

            UnlockPlayer();
            ShowCommandTarget(this);
#endif

            ChangeNextPattern();
        }
#endif
        break;
    }

#ifdef VERSION_JP
    if (anmStatus) {
        if (ccCheckTarget(targetChar)) {
            ccSkillRequest(this, targetChar, 0x9F);
        }
        EndStageEffect(m_stageEff, col, 15);
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
    }
    else if (ccCheckTarget(targetChar)) {
        targetChar->EntryAffect(this, 6, 0, 0, 0);
    }
    else {
        EndStageEffect(m_stageEff, col, 15);
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
    }
#endif
}

void ccBoss06::OnThinkEyeLaser()
{
    ccObj* eye0;
    ccObj* eye1;
    sceVu0FVECTOR eyePos[2];
    sceVu0FVECTOR tpos;
    int id;

    switch (actProccess) {
    case 0:

        sceVu0CopyVector(tpos, targetPos);

        eye0 = (ccObj*)anm->GetSubstAdrsF("OBJ_dummy_r_eye", 0);
        eye1 = (ccObj*)anm->GetSubstAdrsF("OBJ_dummy_l_eye", 0);

        eye0->GetWorldPos(eyePos[0]);
        eye1->GetWorldPos(eyePos[1]);

        id = ccBossEffLaserShotCreate(eyePos[0], tpos, 100.0f);
        ccBossEffLaserShotCreate(eyePos[1], tpos, 100.0f);
        m_effLaser = ccGetBossEffAdrs(id);

        actProccess++;

        break;
    case 1:

        if (!m_effLaser->m_bEnabled) {
            if (ccCheckTarget(targetChar)) {
                targetChar->EntryAffect(this, 1, 0, 0, 0);
            }
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 1);
        }
        break;
    }
}

#ifdef VERSION_JP
void ccBoss06::OnThinkChase()
{
    ccChar* ch;

    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    ccSetDirc(&moveDirc, targetDirc, 0x100);
    SpdUp(30.0f, 30.0f);
    dirc[2] = moveDirc;
    if (actCount++ == 10) {
        actCount = 0;
        SetBlendTypeAfterImage(1);
        EntryAfterImage(0);
        SetBlendTypeAfterImage(0);
    }
    ch = SelectTarget(0, 999999.0f);
    if (ch) {
        sceVu0FVECTOR p;
        sceVu0CopyVector(p, ch->posP);
        if (ccGetDist(p, posP) < 700.0f) {
            SetStopTime(30);
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
        }
    }
    else {
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
    }
}
#endif

void ccBoss06::OnThinkDead()
{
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

#ifdef VERSION_JP
void ccBoss06::OnThinkDrain()
{
    _InitPattern();
    cheatHP = 0;
    ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
    moveSpd = 0.0f;
}
#else
void ccBoss06::OnThinkDrain()
{
    cheatHP = 0;

    HP = 6000;
    maxHP = 6000;

    SetPatternMode(3);

    ChangeAction(BOSS_ACT_EPITAPH, 3, 1);
    moveSpd = 0.0f;
}
#endif

void ccBoss06::OnThinkEpitaph()
{
#ifdef VERSION_JP
    if (stop || condition.hold) {
        return;
    }

    targetChar = SelectTarget(0, 999999.0f);
    if (!targetChar) {
        SetStopTime(30);
        return;
    }
    CalcTargetInfo();
    if ((short)m_stopTime > 0) {
        if (m_stopTime) {
            m_stopTime--;
        }
        return;
    }
    switch (m_actPattern) {
    case 0:
        SetStopTime(30);
        m_actPattern = 1;
        break;
    case 1:
        SetStopTime((ccRand() & 31) + 30);
        if (m_patCount[m_actPattern]++ >= 3) {
            m_patCount[m_actPattern] = 0;
            m_actPattern = 2;
        }
        break;
    case 2:
        ChangeAction(BOSS_ACT_EPITAPH_ATK, 3, 4);
        m_patCount[m_actPattern] = 0;
        m_actPattern = 1;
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

void ccBoss06::OnThinkEpitaphWave()
{
    int aws;
#ifndef VERSION_JP
    sceVu0FVECTOR v;
#endif
    switch (actProccess) {
    case 0:
        anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
        anmw->frameSpd = 0x200;
        actProccess++;

        break;
    case 1:

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (anm->frameNow == 16) {
            ccSeOn3D(0xDF, pos);
            break;
        }
        if (anm->frameNow == 30) {
            ccSeOn3D(0xE0, pos);
            break;
        }
#endif

        if (anm->frameNow < 35) {
            break;
        }
        if (actCount++ == 0) {
            ccBossEffWaveShockCreate(pos, dirc, 2.0f);
            scFadeDef->EntryFlash(15, 0x80E0FFFF);
        }
        else if (actCount == 15) {
#ifdef VERSION_JP
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    sceVu0FVECTOR tposP;
                    sceVu0CopyVector(tposP, ch->posP);
                    if (ccGetDist(tposP, posP) < 1800.0f) {
                        ch->EntryAffect(this, 1, 0, 0, 0);
                    }
                }
            }
#else
            condition.drainSP = 100;
            ccBossSkillDamage(this, pos, 22);
            condition.drainSP = condition.drainHP = 0;
#endif
        }

        aws = anmw->AnimateForward();
        anmw->SetMatrix_PosRotZYX(pos, dirc);
        anmw->Draw();
        if (anmStatus && aws) {
#ifdef VERSION_JP
            ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
#else
            ChangeAction(BOSS_ACT_EPITAPH, 3, 1);
#endif
        }

#ifndef VERSION_JP
        if (checkCameraShakeRange(pos)) {
            v[0] = 35.0f;
            v[1] = 35.0f;
            v[2] = 35.0f;
            v[3] = 1.0f;

            if (bossCam) {
                bossCam->QuakeCam(v);
            }
        }
#endif
        break;
    }
}

#ifndef VERSION_JP
void ccBoss06::OnThinkDataDrainAtk()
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

        actCount = 0;
#endif

        actProccess++;

        break;
    case 1:
#ifndef VERSION_US
        if (count == 45) {
            pn = ccPartyManager.CheckMemberID(targetChar->base->id);
            OpenDrainMenu(ccMenu, pn);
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

#ifdef VERSION_US
            actProccess++;
#endif
        }
        break;
    }
}

void ccBoss06::OnThinkMagic()
{
    int cnt;
#ifdef VERSION_US
    sceVu0FVECTOR vp, d, offset;
    float height;
#endif
    cnt = actCount++;

    switch (actProccess) {
#ifdef VERSION_US
    case 0:

        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 3000);
        LockPlayer(1);
        EraseCmndTarget();

        height = 200.0f;

        sceVu0CopyVector(vp, targetPos);
        vp[2] = height;
        sceVu0UnitVector(d);
        d[2] = targetDirc;

        sceVu0UnitVector(offset);
        offset[0] = 1000.0f;

        MagicCamera(vp, d, offset);

        actProccess++;

        break;
    case 1:

        if (cnt == 15) {
            int tbl[4] = { 0xE4, 0xDC, 0xCC, 0x104 };

            m_skillID = tbl[abs(ccSys->count % 4)];
            ccItemSkillRequest(this, targetChar, m_skillID, 1);

            actCount = 0;
            actProccess++;
        }
#else
    case 0: {
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 3000);
        LockPlayer(1);
        HideCommandTarget(this);
        {
            int tbl[4] = { 0xE4, 0xDC, 0xCC, 0x104 };

            m_skillID = tbl[abs(ccSys->count % 4)];
        }
        ccBossCinemaSkill(m_skillID);
        sceVu0FVECTOR vp, d, offset;
        float height;

        height = 200.0f;

        sceVu0CopyVector(vp, targetPos);
        vp[2] = height;
        sceVu0UnitVector(d);
        d[2] = targetDirc;

        sceVu0UnitVector(offset);
        offset[0] = 2000.0f;

        MagicBossCamera(vp, d, offset);

        actProccess++;

        break;
    }
    case 1:

        if (cnt == 45) {
            ccItemSkillRequest(this, targetChar, m_skillID, 1);

            actCount = 0;
            actProccess++;
        }
#endif
        break;
    case 2: {
        int wt;

        switch (m_skillID) {
        case 0xE4:
            wt = 90;
            break;
        case 0xDC:
            wt = 120;
            break;
        case 0xCC:
            wt = 150;
            break;
        case 0x104:
            wt = 120;
            break;
        }
        if (cnt == wt) {
            EndStageEffect(m_stageEff, 0x64000000, 15);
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
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
            ShowCommandTarget(this);
#endif

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            UnlockPlayer();
#ifdef VERSION_US
            changeCamera(2);
#else
            bossCam->SetMode(6, 0.0f, 0, 0);
#endif

            ChangeNextPattern();
        }
    }
}
#endif
