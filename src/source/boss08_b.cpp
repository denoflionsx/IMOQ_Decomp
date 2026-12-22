#line 2 "D:\\usr\\RpgUS\\prog\\source\\boss08_b.cpp"
#include "source/eventarea.h"
#include "source/boss.h"
#include "source/bosscam.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/world_man.h"
#include "source/menu.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/camera.h"
#include "source/gamectrl.h"
#include "source/areab0.h"
#include "source/common.h"
#include "source/bosseff.h"
#include "source/timing.h"

#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/fade.h"
#include "system/libccs2.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "source/boss08.h"

#ifdef VERSION_JP
#include "string.h"
#endif

enum {
    BOSS08_ACT_WAVE = 3,
    BOSS08_ACT_BODYPRESS = 4,
    BOSS08_ACT_STARDUST = 5,
#ifdef VERSION_JP
    BOSS08_ACT_RANDOMDRIVE = 24,
#elif defined(VERSION_US)
    BOSS08_ACT_RANDOMDRIVE = 20,
    BOSS08B_ACT_SYBLY = 21,
    BOSS08B_ACT_ROOTDRAIN = 22,
    BOSS08B_ACT_SETUPBARRIER = 23,
#else
    BOSS08_ACT_RANDOMDRIVE = 20,
    BOSS08B_ACT_SYBLY = 21,
    BOSS08B_ACT_ROOTDRAIN = 22,
    BOSS08B_ACT_SETUPBARRIER = 23,
    BOSS08B_ACT_STREAM = 24,
#endif
};

#ifndef VERSION_JP
class ccBoss08Root : public ccBoss {
public:
    /* 0x29350 */ int m_quakeTime;

    ccBoss08Root();
    void Think();

    float GetTransparency() const
    {
        return transparency;
    }

    void PreDrawAnm()
    {
        sceVu0FVECTOR s = { 1.5f, 1.5f, 1.5f, 1.0f };
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYXScale(pos, dirc, s);
    }

    void Order(int order);
    ~ccBoss08Root();
}; /* size 0x29360 */
typedef char check_size_ccBoss08Root[sizeof(ccBoss08Root) == 0x29360 ? 1 : -1];
#endif

class ccBoss08_b : public ccBoss {
public:
    class BODYELEMENT_T {
    public:
        /* 0x00 */ sceVu0FVECTOR pos;
        /* 0x10 */ sceVu0FVECTOR sp;
        /* 0x20 */ sceVu0FVECTOR ep;
        /* 0x30 */ sceVu0FVECTOR v;
        /* 0x40 */ int status;
        /* 0x44 */ float transparency;
        /* 0x50 */ ccAnm anm;
        /* 0x160 */ int count;
#ifndef VERSION_JP
        /* 0x164 */ float rot;
        /* 0x168 */ float rotFix;
        /* 0x170 */ sceVu0FVECTOR dirc;
#endif
    }; /* size 0x180, JP 0x170 */

    class RDINFO_T {
    public:
        /* 0x00 */ sceVu0FVECTOR tpos;
        /* 0x10 */ float nextDirc;
        /* 0x14 */ float speed;
        /* 0x18 */ int aiCount;
        /* 0x1C */ int proccessCount;
    }; /* size 0x20 */

#ifdef VERSION_JP
    /* 0x28330 */ ccAnm* anmw;
    /* 0x28334 */ ccAnm* anmb;
    /* 0x28338 */ int m_stageEff;
    /* 0x2833C */ ccIBossEff* m_effStar;
    /* 0x28340 */ int m_actPattern;
    /* 0x28344 */ int m_patCount[4];
    /* 0x28354 */ int m_atkCount[4];
    /* 0x28364 */ int m_bHighDrive;
    /* 0x28370 */ ENTRYAFTERIMAGE_T m_eai;
    /* 0x283C0 */ ENTRYAFTERIMAGE_T m_eaiRD;

    /* 0x28410 */ int m_bBarriar;
    /* 0x28414 */ int m_barriarAnmStatus;
    /* 0x28420 */ BODYELEMENT_T m_elementTbl[16];
    /* 0x29B20 */ RDINFO_T m_rdInfo;
#else
    /* 0x29350 */ ccAnm* anmw;
    /* 0x29354 */ ccAnm* m_anmBarrier;
    /* 0x29358 */ ccObj* m_cmpBarrier;
    /* 0x2935C */ int m_stageEff;
    /* 0x29360 */ ccIBossEff* m_effStar;
    /* 0x29364 */ ccIBossEff* m_bossEff;
    /* 0x29370 */ ENTRYAFTERIMAGE_T m_eai;
    /* 0x293C0 */ ENTRYAFTERIMAGE_T m_eaiRD;

    /* 0x29410 */ int m_bBarriar;
    /* 0x29414 */ int m_barriarAnmStatus;
    /* 0x29418 */ int m_patMode;
    /* 0x29420 */ sceVu0FVECTOR m_oldPos;
    /* 0x29430 */ float m_rootTransparency;
    /* 0x29434 */ int m_reserveSetupBarrier;
    /* 0x29438 */ int m_flashBarrierFlag;
    /* 0x2943C */ int m_lifeCounter;
    /* 0x29440 */ sceVu0FVECTOR m_camPos;
    /* 0x29450 */ sceVu0FVECTOR m_camView;
    /* 0x29460 */ ENTRYAFTERIMAGE_T m_eaiBodyPress;
    /* 0x294B0 */ int m_rootAnmStatus;
#ifndef VERSION_US
    // The weakened barrier breaks on its own once this timer runs out
    /* 0x294B4 */ int m_barriarTime;
    /* 0x294B8 */ int m_bStream;
    /* 0x294BC */ int m_bReserveDead;
#endif
    /* 0x294C0 */ ccBoss08Root m_rootTbl[5];
    /* 0xF75A0 */ ccAnm* m_anmRootL;
    /* 0xF75A4 */ int m_rootIndex;
    /* 0xF75B0 */ BODYELEMENT_T m_elementTbl[16];
    /* 0xF8DB0 */ BODYELEMENT_T m_aiElements[16];
    /* 0xFA5B0 */ int m_bDrawElementsFlag;
    /* 0xFA5C0 */ RDINFO_T m_rdInfo;
#endif

    ccBoss08_b();
#ifdef VERSION_JP
    ~ccBoss08_b();
    void Main();
#endif
    void Affect();
    void Think();
#ifdef VERSION_JP
    void ChangeAction(short n, short forbid, int af);
#endif
    void PreDrawAnm();
    int IsValidArea(float* _posP);
#ifndef VERSION_JP
    void ChangeAction(short n, short forbid, int af);
    void Slave();
    void SetPatternMode(int m);
    int ExecPatternIndex(int* _patTbl, int _index);
    void ChangeNextPattern();
    void Main();
    ~ccBoss08_b();
    void OnMagicCamera(float* vp, float* d, float* offset, int id);
#endif
    void OnThinkNeutral();
    void OnThinkDmg();
#ifndef VERSION_JP
    void OnThinkEscape();
    void OnThinkSybly();
#endif
    void OnThinkWave();
    void OnThinkStarDust();
    void OnThinkBodyPress();
#if defined(VERSION_KR) || defined(VERSION_PAL)
    void OnThinkStream();
#endif
    void OnThinkDie();
#ifdef VERSION_JP
    void OnThinkStop();
    void OnThinkReturn();
    void OnThinkWander();
    void OnThinkChase();
#elif defined(VERSION_US)
    void OnThinkMagic();
    void OnThinkSetupBarrier();
#else
    void OnThinkMagic();
    void OnThinkSetupBarrier();
    void OnThinkDashCenter();
#endif
    void OnThinkRandomDrive();
    void _EntryElement();
    int _DrawElement();
    void _InitElement();
#ifdef VERSION_JP
    int _CheckAtkCount(int n);
    void _TickAtkCount(int n);
    void _ClearAtkCount(int n);
#else
    void OnThinkRootDrain();
    void SetupRoot();
    int EntryRoot();
    ccBoss08Root* GetRootTbl();

    void HitBarrier();
#endif
}; /* size 0xFA5E0, JP 0x29B40 */
#ifdef VERSION_JP
#ifdef __MWERKS__
typedef char check_size_ccBoss08_b[sizeof(ccBoss08_b) == 0x29B40 ? 1 : -1];
#endif

static char* boss08bAnmTbl[21] = { "ANM_ex8nut2", 0, 0, "ANM_ex8act3", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

static char* boss08NeutralBarriar = "ANM_ex8bnut0";
static char* boss08WaveBarriar = "ANM_ex8batc0";
static char* boss08DmgBarriar = "ANM_ex8bdmg0";
#else
#ifdef __MWERKS__
typedef char check_size_ccBoss08_b[sizeof(ccBoss08_b) == 0xFA5E0 ? 1 : -1];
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

static int boss08BNormalActTbl[21] = { 2, 60, 4, 1, 2, 90, 17, 2, 120, 16, 3, 18, 2, 150, 4, 1, 3, 14, 2, 150, -1 };

static int boss08BSuperActTbl[18] = { 2, 60, 4, 1, 2, 90, 17, 3, 18, 2, 150, 4, 1, 3, 15, 2, 150, -1 };

// Slow scale and rotation wobble, fixed color
static void boss08BBlurParamCB(float* s, float* r, unsigned int* abgr)
{
    static float blurRad = 0.0f;
    blurRad += 0.10471976f;
    if (blurRad > 3.1415927f) {
        blurRad -= 6.2831855f;
    }

    *s = 1.0f + 0.01f * sinf(blurRad);
    *r = 3.1415927f * (sinf(blurRad) / 1800.0f);
    *abgr = 0x48808080;
}

#ifdef VERSION_US
static char* boss08bAnmTbl[24] = {
    "ANM_ex8nut2", 0, "ANM_ex8bdmg0", "ANM_ex8act3", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#else
static char* boss08bAnmTbl[25] = {
    "ANM_ex8nut2", 0, "ANM_ex8bdmg0", "ANM_ex8act3",
};
#endif

static char* boss08RootAnmTblA[19] = {
    "ANM_ex8nnut2", 0, 0, "ANM_ex8natc2", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static char* boss08RootAnmTblB[19] = {
    "ANM_ex8nnut3", 0, 0, "ANM_ex8natc3", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
// Unused
static const char* boss08NeutralBarriar;
static const char* boss08WaveBarriar;

static const char* boss08DmgBarriar = "ANM_ex8bdmg0";

inline void ccBoss08_b::HitBarrier()
{
    m_anmBarrier->SetAnm(ccsc, (char*)boss08DmgBarriar, 0);
    m_flashBarrierFlag = 1;
    ccSeOn3D(99, pos);
}
#endif

static void ccThBoss08bDelete(void* bs)
{
    delete (ccBoss08_b*)bs;
}
void ccThBoss08b_Main(ccTscb* tscb)
{
    ccBoss08_b* bs_b;
    bs_b = new ccBoss08_b;
    SetDeleteFunc(tscb, ccThBoss08bDelete, bs_b);

    tscb->param[1] = (spointer)bs_b;
    do {
        tscb->Breath(1);

        bs_b->Main();
    } while (!bs_b->CheckExit());

#if defined(VERSION_US) || defined(VERSION_JP)
    delete bs_b;
#endif
}

#ifndef VERSION_JP
inline ccBoss08Root* ccBoss08_b::GetRootTbl()
{
    return m_rootTbl;
}
#endif

ccBoss08_b::ccBoss08_b()
{
#ifndef VERSION_JP
    ENTRYAFTERIMAGE_T* t;
#endif
    SetBaseParam(ccGetBossParam(8), &param);

    actAnmTbl = boss08bAnmTbl;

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

#ifdef VERSION_JP
    ccsc = ccStream::GetCCSAdrs("x81");
#elif defined(VERSION_PAL)
    ccsc = ccStream::GetCCSAdrs("x81" LANGUAGE_SUFFIX);

    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall2", 0));
#else
    ccsc = ccStream::GetCCSAdrs("x81");

    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall2", 0));
#endif

    anm = new ccAnm;
#ifndef VERSION_JP
    anm->ApplyClump(clump, ccsc);
#endif

    anmw = new ccAnm;
    anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);

#ifdef VERSION_JP
    anmb = new ccAnm;
#else
    m_anmRootL = new ccAnm;
    m_anmRootL->SetAnm(ccsc, "ANM_ex8natc4", 0);

    m_cmpBarrier = new ccObj;
    m_cmpBarrier->Init((ccObjChunk*)ccsc->GetChunkAdrsF("OBJ_ex8bria", 0), 0, 0);
    m_anmBarrier = new ccAnm;
    m_anmBarrier->SetAnm(ccsc, (char*)boss08DmgBarriar, 0);
#endif

    ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);

    ccEntryCmnd(this);

    InitCenterPos();
    InitAfterImage(anm, 30);

    InitStageEffect();
    InitBossCamera(200.0f, 1000.0f);
#ifndef VERSION_JP
    bossBlur->Enable();
#endif

    _InitElement();
#ifdef VERSION_JP
    m_actPattern = 0;
    m_patCount[0] = 0;
    memset(m_atkCount, 0, sizeof(m_atkCount));
#endif
    m_bBarriar = 0;
#ifndef VERSION_JP
    m_reserveSetupBarrier = 0;
    m_flashBarrierFlag = 0;
#endif
    m_barriarAnmStatus = 0;
#ifdef VERSION_JP
    memset(m_patCount, 0, sizeof(m_patCount));
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    m_barriarTime = 0;
    m_bStream = 0;
    m_bReserveDead = 0;
#endif
    {
#ifdef VERSION_JP
        ENTRYAFTERIMAGE_T* t = &m_eaiRD;
        t->maxFrame = 20.0f;
        t->color = 0x505000;
        t->colorAlpha = 100.0f;
        t->colorSpd = 0.0f;
        t->transparency = 1.0f;
        t->transSpd = -0.05f;
#else
        ENTRYAFTERIMAGE_T& eai = m_eaiRD;
        eai.maxFrame = 20.0f;
        eai.color = 0x505000;
        eai.colorAlpha = 100.0f;
        eai.colorSpd = 0.0f;
        eai.transparency = 1.0f;
        eai.transSpd = -0.05f;
#endif
    }

#ifdef VERSION_JP
    m_bHighDrive = 0;
#else
    t = &m_eaiBodyPress;
    t->maxFrame = 60.0f;
    t->color = -1;
    t->colorSpd = 0.0f;
    t->colorAlpha = 0.0f;
    t->transparency = 0.0f;
    t->transSpd = 0.05f;

    SetPatternMode(0);

    ccBoss08Root* roots = GetRootTbl();
    for (int i = 0; i < 5; i++) {
        roots[i].SetMaster(this, i);
    }
#endif
}

ccBoss08_b::~ccBoss08_b()
{
    delete anm;
    delete anmw;
#ifdef VERSION_JP
    delete anmb;
#else
    delete m_anmBarrier;
    delete m_anmRootL;
    delete m_cmpBarrier;
    delete clump;
#endif
}

void ccBoss08_b::Main()
{
#ifdef VERSION_JP
    ccBoss::Main();
    if (m_bHighDrive) {
        m_barriarAnmStatus = anmb->AnimateForward();
        anmb->SetMatrix_PosRotZYX(pos, dirc);
        anmb->localtp = setTransparency;
        anmb->Draw();
    }
#else
    ccChar* ch;
    int i;
    if (exit) {
        return;
    }

    CalcReal(0);

    CalcTargetInfo();

    ccTransPosW2P(centerPosP, centerPos);
    centerDist = ccGetDist(posP, centerPosP);
    centerDirc = ccGetDirc(posP, centerPosP);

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

#ifndef VERSION_US
    if (CheckActNum() != BOSS_ACT_DEAD && m_bBarriar && !m_bReserveDead && m_bStream && m_barriarTime-- <= 0) {
        m_bReserveDead = 1;
    }
#endif

    Think();

    Action();

    if (lockPlayer) {
        for (i = 0; i < 3; i++) {
            ch = ccPartyManager.GetMemberChar(i);
            if (ccCheckTarget(ch)) {
                ch->EntryAffect(this, 5, 0, 0, 0);
            }
        }

        if ((bReserveForbidMenu == 1 ? 1 : 0) && !ccMenu->forbid && ccMenu->CheckMenuType() == -1) {
            ccMenu->SetMenuForbid(1);
            if (bReserveForbidChatExcept) {
                ccMenu->forbidChatExcept = 1;
            }
            bReserveForbidMenu = 0;
            bReserveForbidChatExcept = 0;
        }
    }

    else if ((bReserveForbidMenu == -1 ? 1 : 0) && ccMenu->CheckMenuType() == -1) {
        ccMenu->forbid = 0;
        ccMenu->forbidChatExcept = 0;
        bReserveForbidMenu = 0;
        bReserveForbidChatExcept = 0;
    }

    Move();

    if (bossCam && bossCamSW) {
        bossCam->CamMain();
    }

    if (stageSW) {
        DrawStageEffect();
    }
    if (drawSW) {
        PreDrawAnm();
        Draw();
    }

    DrawAfterImages();

    Slave();

    condition.hold = 0;
#endif
}

#ifndef VERSION_JP
// Runs the roots; quake timers shake the camera
inline void ccBoss08_b::Slave()
{
    ccBoss08Root* roots;
    int i;
    sceVu0FVECTOR v;
    roots = m_rootTbl;
    for (i = 0; i < 5; i++) {
        roots->Main();
        if (roots->m_quakeTime > 0) {
            roots->m_quakeTime--;

#ifndef VERSION_US
            ZERO_VECTOR(v);
#endif

            v[0] = v[1] = 30.0f;
            bossCam->QuakeCam(v);
        }
        roots++;
    }
}
#endif

void ccBoss08_b::Affect()
{
    signed short hp;
    signed short mhp;
    signed short p0;
#ifdef VERSION_JP
    if (actForbid != 2) {
        if (!lockPlayer) {
            hp = HP;
            mhp = MaxHPOf(this);
            p0 = GetAffectParam(0);

            switch (affectType) {
            case 1:
            case 3:

                ccEntryFlyFontNum(2, p0, pos, 1.4f, 1.5f, -20);

                ccHitMarkDisp(this, GetAffectPerson());

                hp -= p0;

                if (hp <= 0) {
                    hp = 0;

                    OffBossCamera();
                    ChangeAction(BOSS_ACT_DEAD, 2, 4);
                }
                else if (!m_bHighDrive) {
                    if (hp <= (mhp >> 1)) {
                        ChangeAction(BOSS08_ACT_STARDUST, 3, 0);
                        m_bHighDrive = 1;
                    }
                }
                else {
                    if (affectType == 1) {
                        ChangeAction((unsigned char)((ccSys->count & 1) ? 1 : 2), 0, 4);
                    }
                }

                HP = hp;
                break;
            case 7:
            case 9:

                ccEntryFlyFontNum(20, p0, pos, 1.4f, 1.5f, -20);

                hp += p0;
                if (hp > mhp) {
                    hp = mhp;
                }

                HP = hp;
                break;
            case 13:
                ChangeAction(BOSS_ACT_DRAIN, 2, 4);
                affectType = 0;
                HP = mhp / 10;
                maxHP = mhp / 10;
                ((ccBossParam*)personality)->SetPP(-1);
                ((ccBossParam*)personality)->PPcount = 0;
                break;
            case 5:

                stop = 1;
                break;
            case 6:

                stop = 0;
                break;
            case 2:
            case 4:
            case 8:
            case 10:
            case 20:
            case 0:
                break;
            }
        }
    }
#else
    if (!(actNum == BOSS08B_ACT_ROOTDRAIN && (affectType == 7 || affectType == 9))) {
        if (actForbid == 2) {
            return;
        }

        if (lockPlayer) {
            return;
        }
    }
    hp = HP;
    mhp = MaxHPOf(this);
    p0 = Param0Of(this);

    switch (affectType) {
    case 1:
    case 3:

#ifdef VERSION_US
        ccEntryFlyFontNew(2, (int)p0, pos, this, 1.0f, 1.0f);
#endif

        if (m_bBarriar) {
#ifdef VERSION_US
            m_lifeCounter--;
            if (m_lifeCounter <= 0) {
                ChangeAction(BOSS_ACT_DEAD, 2, 4);
                break;
            }

            HitBarrier();
#else
            signed short dmg = p0;
            if (dmg != -1) {
                dmg = 0;
            }
            ccEntryFlyFontNew(2, dmg, pos, this, 1.0f, 1.0f);
#endif
        }

#ifdef VERSION_US
        else if (p0 >= 0) {
            ccHitMarkDisp(this, GetAffectPerson());

            hp -= p0;

            if (hp > 0) {
                if (!m_patMode) {
                    if (hp <= mhp / 2) {
                        SetPatternMode(1);
                    }
                }

                if (hp <= mhp / 5) {
                    m_reserveSetupBarrier = 1;

                    m_lifeCounter = 50;
                }
            }

            HP = hp;
        }
#else
        else {
            ccEntryFlyFontNew(2, p0, pos, this, 1.0f, 1.0f);
        }

        if (p0 >= 0) {
            if (m_bBarriar) {
                m_lifeCounter -= p0;
                if (m_lifeCounter <= 0) {
                    m_barriarTime = -1;
                    ChangeAction(BOSS_ACT_DEAD, 2, 4);
                    break;
                }

                if (m_lifeCounter < 4000 && !m_bStream) {
                    ChangeAction(BOSS08B_ACT_STREAM, 3, 4);
                    m_bStream = 1;
                    m_barriarTime = GAME_FRAMES(3630);
                }

                HitBarrier();
            }
            else if (p0 >= 0) {
                ccHitMarkDisp(this, GetAffectPerson());

                hp -= p0;
                int n = abs(ccRand() % 5) + 60;
                ccSeOn3DNote(195, pos, n);

                if (hp > 0) {
                    if (!m_patMode) {
                        if (hp <= mhp / 2) {
                            SetPatternMode(1);
                        }
                    }

                    if (hp <= mhp / 5 && !m_bBarriar) {
                        m_reserveSetupBarrier = 1;
                        m_lifeCounter = HP;
                    }
                }

                HP = hp;
            }
        }
#endif

        break;
    case 7:
    case 9:

        ccEntryFlyFontNum(20, p0, pos, 1.4f, 1.5f, -20);

        hp += p0;
        if (hp > mhp) {
            hp = mhp;
        }

        HP = hp;
        break;
    case 13:

        ChangeAction(BOSS_ACT_DRAIN, 2, 4);

        affectType = 0;

        HP = mhp / 10;
        maxHP = mhp / 10;
        ((ccBossParam*)personality)->SetPP(-1);
        ((ccBossParam*)personality)->PPcount = 0;

        break;
    case 5:

        stop = 1;
        break;
    case 6:

        stop = 0;
        break;
    case 2:
    case 4:
    case 8:
    case 10:
    case 20:
    case 0:
        break;
    }
#endif
}

void ccBoss08_b::Think()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
        OnThinkNeutral();
        break;

    case BOSS_ACT_DMG0:
    case BOSS_ACT_DMG1:
        OnThinkDmg();
        break;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    case BOSS_ACT_MOV0:
        OnThinkDashCenter();
        break;

    case BOSS08B_ACT_STREAM:
        OnThinkStream();
        break;
#endif

    case BOSS08_ACT_WAVE:
        OnThinkWave();
        break;

    case BOSS08_ACT_BODYPRESS:
        OnThinkBodyPress();
        break;

    case BOSS08_ACT_STARDUST:
        OnThinkStarDust();
        break;

    case BOSS_ACT_DEAD:
        OnThinkDie();
        break;

#ifdef VERSION_JP
    case 21:
        OnThinkWander();
        break;
    case 20:
        OnThinkStop();
        break;
    case 22:
        OnThinkReturn();
        break;
    case 23:
        OnThinkChase();
        break;
    case BOSS08_ACT_RANDOMDRIVE:
        OnThinkRandomDrive();
#else
    case BOSS08_ACT_RANDOMDRIVE:
        OnThinkRandomDrive();
        break;

    case BOSS_ACT_ATK3:
        OnThinkMagic();
        break;

    case BOSS08B_ACT_SYBLY:
        OnThinkSybly();
        break;

    case BOSS_ACT_ESCAPE:
        OnThinkEscape();
        break;

    case BOSS08B_ACT_ROOTDRAIN:
        OnThinkRootDrain();
        break;

    case BOSS08B_ACT_SETUPBARRIER:
        OnThinkSetupBarrier();
#endif
        break;

    default:
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
        break;
    }
}

#ifndef VERSION_JP
void ccBoss08_b::ChangeNextPattern()
{
#ifdef VERSION_US
    if (m_reserveSetupBarrier) {
        m_reserveSetupBarrier = 0;
        ExecPattern(19, 0, 0, 0);
    }
#else
    if (m_reserveSetupBarrier && !m_bBarriar) {
        m_reserveSetupBarrier = 0;
        ExecPattern(19, 0, 0, 0);
    }
    else if (m_bBarriar && m_bReserveDead) {
        // The barrier timed out
        m_bReserveDead = 0;
        ChangeAction(BOSS_ACT_DEAD, 2, 4);
    }
#endif
    else {
        ccBoss::ChangeNextPattern();
    }
}

void ccBoss08_b::SetPatternMode(int m)
{
    int* tbl = 0;

    switch (m) {
    case 0:
        tbl = boss08BNormalActTbl;
        break;
    case 1:
        tbl = boss08BSuperActTbl;
        break;
    }

    SetPatternTbl(tbl);
    m_patMode = m;

    patIndex = ExecPatternIndex(tbl, 0);
}

int ccBoss08_b::ExecPatternIndex(int* _patTbl, int _index)
{
    int index;
    int pattern;
    int af;
    short an;
    index = _index;
    pattern = _patTbl[index++];
    af = 1; // FAKEMATCH

    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);

    if (pattern == -1) {
        pattern = _patTbl[0];
        index = 1;
    }

    patNum = pattern;

    switch (pattern) {
    case 19:
        ChangeAction(BOSS08B_ACT_SETUPBARRIER, 3, 4);
        break;
    case 18:

        ChangeAction(BOSS08B_ACT_ROOTDRAIN, 3, 4);
        break;
    case 17:

        ChangeAction(BOSS08B_ACT_SYBLY, 3, 4);
        break;
    case 15:

        ChangeAction(BOSS08_ACT_STARDUST, 3, 4);
        break;
    case 16:

        ChangeAction(BOSS08_ACT_BODYPRESS, 3, 4);
        break;
    case 14:

        ChangeAction(BOSS_ACT_ATK3, 3, 4);
        break;
    case 1:

        ChangeAction(BOSS08_ACT_WAVE, 3, 4);
        break;
    default:

        index = ccBoss::ExecPatternIndex(_patTbl, _index);
        break;
    }

    return index;
}
#endif

void ccBoss08_b::ChangeAction(short n, short forbid, int af)
{
#ifdef VERSION_JP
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
        actNum = n;
        actProccess = 0;
        actCount = 0;
        if (af && actAnmTbl[actNum]) {
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(actAnmTbl[actNum], 0), 0);
            char* barriarName;
            switch (actNum) {
            case BOSS_ACT_NEUTRAL:
                barriarName = boss08NeutralBarriar;
                break;
            case BOSS_ACT_DMG0:
            case BOSS_ACT_DMG1:
                barriarName = boss08DmgBarriar;
                break;
            case BOSS08_ACT_WAVE:
                barriarName = boss08WaveBarriar;
                break;
            default:
                barriarName = 0;
                break;
            }
            if (barriarName) {
                anmb->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(barriarName, 0), 0);
            }
            else {
                anmb->SetAnm(anmb->anmChunk, 0);
            }
            if (!epitaph && actNum == BOSS_ACT_EPITAPH) {
                epitaph = 1;
            }
        }
    }
#else
    ccBoss::ChangeAction(n, forbid, af);
#endif
}

void ccBoss08_b::PreDrawAnm()
{
    unsigned char banm;
    banm = actNum == BOSS08_ACT_BODYPRESS && actProccess != 0;

#ifdef VERSION_US
    if (!banm) {
        anmStatus = anm->AnimateForward();
    }
#else
    if (!(banm & 0xFF)) {
        anmStatus = anm->AnimateForward();
    }
#endif
    anm->SetMatrix_PosRotZYX(pos, dirc);

#ifndef VERSION_JP
    if (!m_bBarriar) {
        return;
    }
    if (m_flashBarrierFlag) {
        m_barriarAnmStatus = m_anmBarrier->AnimateForward();
        if (!m_barriarAnmStatus) {
            ccObj* obj = (ccObj*)anm->GetSubstAdrsF("OBJ_ex8body2", 0);

            SetFrameMatrix(m_anmBarrier, obj->lwMatrix);
            m_anmBarrier->localtp = setTransparency;
            m_anmBarrier->Draw();

            return;
        }
        m_flashBarrierFlag = 0;
    }
    {
        ccObj* obj = (ccObj*)anm->GetSubstAdrsF("OBJ_ex8body2", 0);

        SetFrameMatrix(m_cmpBarrier, obj->lwMatrix);
        SetFrameTransparency(m_cmpBarrier, setTransparency);
        m_cmpBarrier->Draw(1.0f);
    }
#endif
}

int ccBoss08_b::IsValidArea(float* _posP)
{
    float left;
    float right;
    float top;
    float bottom;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    left = centerPosP[0] - 2000.0f;
    right = 2000.0f + centerPosP[0];
    top = centerPosP[1] - 2000.0f;
    bottom = 2000.0f + centerPosP[1];
#else
    left = centerPosP[0] - 2500.0f;
    right = 2500.0f + centerPosP[0];
    top = centerPosP[1] - 2500.0f;
    bottom = 2500.0f + centerPosP[1];
#endif

    if (left <= _posP[0] && right >= _posP[0] && top <= _posP[1] && bottom >= _posP[1]) {
        return 1;
    }
    return 0;
}

#ifndef VERSION_JP
// Event camera for id 3; boss camera free mode for id 2
#ifdef VERSION_US
void ccBoss08_b::OnMagicCamera(float* vp, float* d, float* offset, int id)
#else
inline void ccBoss08_b::OnMagicCamera(float* vp, float* d, float* offset, int id)
#endif
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR cp;
    sceVu0FVECTOR op;
    sceVu0FVECTOR vpP;
    sceVu0FVECTOR cpP;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, d[0]);
    sceVu0RotMatrixY(mat, mat, d[1]);
    sceVu0RotMatrixZ(mat, mat, d[2]);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0ApplyMatrix(op, mat, offset);

    ccTransPosW2P(vpP, vp);
    sceVu0AddVector(cpP, op, vpP);
    ccTransPosP2W(cp, cpP);

    if (id == 3) {
        changeCamera(3);
        cameraSetPos(cp, 3);
        cameraSetView(vp, 3);
    }

#ifdef VERSION_US
    else if (bossCam && id == 2) {
        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);
    }
#else
    else if (id == 2) {
        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);
    }
#endif
}
#endif

void ccBoss08_b::OnThinkNeutral()
{
#ifdef VERSION_JP
    int hpBreak;
    int pat;
    int patCount;
#endif
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
#ifdef VERSION_JP
    if (stop || condition.hold) {
        return;
    }
    targetChar = SelectTarget(0, 999999.0f);
    if (!targetChar) {
        return;
    }
    CalcTargetInfo();
    if (!IsValidArea(posP)) {
        ChangeAction(22, 3, 0);
        return;
    }
    pat = m_actPattern;
    switch (pat) {
    case 0:
        SetStopTime(30);
        ChangeAction(20, 3, 0);
        m_actPattern = 1;
        m_patCount[1] = 0;
        break;
    case 1: {
        int r;
        if (targetDist > 1000.0f) {
            ChangeAction(23, 3, 0);
            break;
        }
        r = ccRand() & 3;
        switch (r) {
        case 0:
            ChangeAction(21, 3, 0);
            break;
        case 1:
        case 2:
            SetStopTime(60);
            ChangeAction(20, 3, 0);
            break;
        case 3:
            ChangeAction(BOSS08_ACT_RANDOMDRIVE, 1, 0);
            break;
        }
        m_patCount[m_actPattern]++;
        patCount = m_patCount[m_actPattern];
        if (patCount == 2) {
            m_actPattern = 2;
            m_patCount[2] = 0;
        }
        break;
    }
    case 2:
        if (targetDist > 1000.0f) {
            ChangeAction(23, 1, 0);
            return;
        }
        hpBreak = HP < (GetMaxHP() >> 1);
        if (hpBreak) {
            int r = ccRand() & 3;
            switch (r) {
            case 0:
                ChangeAction(BOSS08_ACT_WAVE, 3, 4);
                _TickAtkCount(3);
                break;
            case 1:
                ChangeAction(BOSS08_ACT_BODYPRESS, 3, 0);
                _TickAtkCount(4);
                break;
            case 2:
                ChangeAction(BOSS08_ACT_RANDOMDRIVE, 1, 0);
                break;
            case 3:
                if (_CheckAtkCount(4) >= 4) {
                    ChangeAction(BOSS08_ACT_STARDUST, 3, 0);
                    _ClearAtkCount(4);
                }
                else if (_CheckAtkCount(3) < 4) {
                    ChangeAction(BOSS08_ACT_BODYPRESS, 3, 0);
                    _TickAtkCount(4);
                    _ClearAtkCount(3);
                }
                else {
                    ChangeAction(BOSS08_ACT_WAVE, 3, 4);
                    _TickAtkCount(3);
                }
                break;
            }
            m_actPattern = 3;
        }
        else {
            int r = ccRand() & 3;
            switch (r) {
            case 0:
            case 1:
                ChangeAction(BOSS08_ACT_WAVE, 3, 4);
                break;
            case 2:
                ChangeAction(BOSS08_ACT_BODYPRESS, 3, 4);
                break;
            case 3:
                SetStopTime(30);
                ChangeAction(20, 3, 0);
                break;
            }
            m_actPattern = 3;
        }
        break;
    case 3:
        SetStopTime((ccRand() & 31) + 30);
        ChangeAction(20, 3, 0);
        hpBreak = HP < (GetMaxHP() >> 1);
        m_patCount[pat]++;
        if (m_patCount[pat] == 2) {
            m_patCount[pat] = 0;
            m_actPattern = 1;
            m_patCount[1] = 0;
        }
        else {
            m_actPattern = 2;
        }
        break;
    }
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

void ccBoss08_b::OnThinkDmg()
{
    ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
}

#ifndef VERSION_JP
void ccBoss08_b::OnThinkEscape()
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

void ccBoss08_b::OnThinkSybly()
{
    sceVu0FVECTOR p, offset, d;
    ccChar* ch;
    int num, i;
    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(0, 999999.0f);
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
        LockPlayer(1);
#ifndef VERSION_US
        if (_g_bossEffManager) {
            _g_bossEffManager->OnSkillCinemaMode(157);
        }
#endif

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 3000);

        sceVu0CopyVector(p, targetChar->pos);
        ZERO_VECTOR(d);
        d[2] = centerDirc;
        ZERO_VECTOR(offset);
        offset[0] = 1500.0f;
        offset[2] = 300.0f;
        p[2] += 100.0f;

#ifdef VERSION_US
        OnMagicCamera(p, d, offset, 3);
#else
        OnMagicCamera(p, d, offset, 2);
#endif

        actProccess++;

        break;
    case 1:

        if (actCount++ == 15) {
#ifdef VERSION_US
            num = abs(ccRand()) % 3 + 1;
#else
            num = 3;
#endif

            for (i = 0; i < num; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ccCheckTarget(ch) && !ch->condition.dead) {
                    ccItemSkillCompel(this, ch, 0x9D, 0);
                }
            }

            actCount = 0;
            actProccess++;
        }

        break;
    case 2:

        actCount++;
        if (actCount == 45) {
            EndStageEffect(m_stageEff, 0x64000000, 15);
        }
        else if (actCount == 60) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();

#ifdef VERSION_US
            EntryCmndTarget();
            UnlockPlayer();

            changeCamera(2);
#else
            ShowCommandTarget(this);
            UnlockPlayer();
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
            bossCam->SetMode(6, 0.0f, 0, 0);
#endif

            ChangeNextPattern();
        }
    }
}
#endif

void ccBoss08_b::OnThinkWave()
{
#ifdef VERSION_JP
    ccChar* ch;
    int i;
    sceVu0FVECTOR tposP;
#else
    sceVu0FVECTOR v;
#endif
    int aws;
    switch (actProccess) {
    case 0:
#ifdef VERSION_JP
        anmw->SetAnm(anmw->anmChunk, 0);
        anmw->frameSpd = 0x200;
        actProccess++;
#else
        if (anm->frameNow == 1) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ExecPattern(2, -1, 0, 0);
                break;
            }
            CalcTargetInfo();

            anm->SetAnm(ccsc, "ANM_ex8act3", 0);

            anmw->SetAnm(anmw->anmChunk, 0);
            anmw->frameSpd = 0x200;
            actProccess++;
        }
#endif
        break;
    case 1:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        // Footstep and jump sounds
        switch (anm->frameNow) {
        case 7:
        case 21:
        case 31:
        case 37:
        case 42:
        case 46:
            ccSeOn3DNote(172, pos, 63);
            break;
        }

        if (anm->frameNow == 59) {
            ccSeOn3D(223, pos);
        }
        else if (anm->frameNow == 101) {
            ccSeOn3D(224, pos);
        }
#endif

        if (anm->frameNow >= 105) {
            if (anm->frameNow == 105) {
                scFadeDef->EntryFlash(15, 0x80E0FFFF);
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);

#ifdef VERSION_JP
                for (i = 0; i < 3; i++) {
                    ch = ccPartyManager.GetMemberChar(i);
                    if (ch) {
                        sceVu0CopyVector(tposP, ch->posP);
                        if (ccGetDist(posP, tposP) < 900.0f) {
                            ch->EntryAffect(this, 1, 0, 0, 0);
                        }
                    }
                }
#endif
            }

#ifndef VERSION_JP
            else if (anm->frameNow == 110) {
                ccBossSkillDamage(this, pos, 28);
            }

            v[0] = v[1] = v[2] = 50.0f;
            v[3] = 1.0f;
            bossCam->QuakeCam(v);
#endif

            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX(pos, dirc);
#ifndef VERSION_JP
            worldman->SetActiveLayer(3);
#endif
            anmw->Draw();
#ifndef VERSION_JP
            worldman->SetActiveLayer(0);
#endif

            if (aws && anmStatus) {
#ifdef VERSION_JP
                ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
#else
                ChangeNextPattern();
#endif
            }
        }
    }
}

void ccBoss08_b::OnThinkStarDust()
{
    int id;
#ifndef VERSION_JP
    sceVu0FVECTOR p;
    sceVu0FVECTOR d;
    sceVu0FVECTOR offset;
#endif
    sceVu0FVECTOR tpos;
#ifdef VERSION_JP
    ccChar* ch;
    int i;
    sceVu0FVECTOR tposP;
#endif

    switch (actProccess) {
    case 0:

#ifdef VERSION_JP
        if (stop || condition.hold) {
            return;
        }
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);
        LockPlayer(0);
        EraseCmndTarget();
#else
        targetChar = SelectTarget(3, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            return;
        }
        CalcTargetInfo();

        sceVu0CopyVector(p, pos);
        p[2] = 200.0f;
        ZERO_VECTOR(d);
        d[2] = centerDirc;
        ZERO_VECTOR(offset);
        offset[0] = 2000.0f;
        offset[2] = 200.0f;
        OnMagicCamera(p, d, offset, 2);

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 3000);
        LockPlayer(1);

#ifdef VERSION_US
        EraseCmndTarget();
#else
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(30);
        }
        HideCommandTarget(this);
#endif
#endif
        actProccess++;

        _g_bossEffManager->m_blur.Disable();

        break;
    case 1:

        if (actCount++ == 15) {
            sceVu0CopyVector(tpos, targetPos);

            id = ccBossEffStarDustFlashCreate(pos, tpos);

            m_effStar = ccGetBossEffAdrs(id);

            actProccess++;
        }
        break;
    case 2:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        // Sound cues along the flash
        switch (actCount++) {
        case 20:
        case 32:
        case 36:
        case 40:
        case 45:
        case 50:
        case 55:
        case 59:
        case 64:
            // These frames play nothing
            break;
        case 27:
        case 33:
        case 38:
        case 47:
        case 52:
        case 58:
        case 63:
            ccSeOnNote(59, 65);
            break;
        case 156:
        case 163:
        case 168:
        case 178:
        case 185:
        case 190:
        case 197:
        case 203:
        case 210:
        case 223:
        case 229:
        case 240:
        case 249:
        case 256:
            ccSeOn(68);
            break;
        case 205:
            ccSeOnNote(246, 55);
            break;
        case 319:
            ccSeOn(1);
            break;
        case 340:
        case 350:
        case 359:
        case 365:
        case 372:
        case 382:
        case 388:
        case 393:
        case 399:
        case 405:
        case 410:
        case 420:
        case 432:
        case 440:
        case 447:
        case 456:
        case 467:
            ccSeOnNote(61, 72);
            break;
        case 351:
        case 358:
        case 369:
        case 386:
        case 396:
        case 416:
        case 430:
        case 441:
        case 452:
        case 468:
            ccSeOn(35);
            break;
        }
#endif

        if (!m_effStar->m_bEnabled) {
#ifdef VERSION_JP
            EntryCmndTarget();
            UnlockPlayer();
#endif
            EndStageEffect(m_stageEff, 0x64000000, 15);

#ifdef VERSION_JP
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    sceVu0CopyVector(tposP, ch->posP);
                    if (ccGetDist(posP, tposP) < 1000.0f) {
                        ch->EntryAffect(this, 1, 0, 0, 0);
                    }
                }
            }
            _g_bossEffManager->m_blur.Enable();
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
#else
            ccBossSkillDamage(this, targetPos, 30);
            actCount = 0;
            actProccess++;
#endif
        }

#ifndef VERSION_JP
        break;
    case 3:

        if (actCount++ == 30) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();

#ifdef VERSION_US
            if (bossCam) {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }

            EntryCmndTarget();
#else
            bossCam->SetMode(6, 0.0f, 0, 0);
            ShowCommandTarget(this);
#endif
            UnlockPlayer();
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            _g_bossEffManager->m_blur.Enable();

            ChangeNextPattern();
        }
#endif
        break;
    }
}

void ccBoss08_b::OnThinkBodyPress()
{
#ifdef VERSION_JP
    float d;
    float t;
    int bDraw;
#else
    int count;

    count = actCount++;
#endif

    switch (actProccess) {
    case 0:
#ifdef VERSION_JP
        if (condition.hold || stop) {
            return;
        }
        if (anm->frameNow == 1) {
            LockPlayer(0);
            EraseCmndTarget();
            actProccess++;
        }
        break;
    case 1:
        d = dirc[2] + 0.10471976f;
        if (d > 3.1415927f) {
            d -= 6.2831855f;
        }
        dirc[2] = d;
        moveVector[2] = 5.0f;
        t = setTransparency - 0.016666668f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        setTransparency = t;
        if (actCount++ == 60) {
            actCount = 0;
            actProccess++;
            ZERO_VECTOR(moveVector);
            pos[2] = 0.0f;
            m_stageEff = BeginStageEffect(0x64000000, 5, 15, 3000);
            _EntryElement();
        }
        break;
    case 2:
        worldman->SetActiveLayer(3);
        bDraw = _DrawElement();
        worldman->SetActiveLayer(0);
        actCount++;
        if (actCount < 90) {
            if (!(actCount & 7)) {
                _EntryElement();
            }
        }
        else if (!bDraw) {
            actProccess++;
        }
        break;
    case 3:
        EndStageEffect(m_stageEff, 0x64000000, 5);
        UnlockPlayer();
        EntryCmndTarget();
        transparency = 1.0f;
        setTransparency = 1.0f;
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
#else
        if (count == 0) {
            float d;
            sceVu0FVECTOR tposP;
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ExecPattern(2, -1, 0, 0);
                return;
            }
            CalcTargetInfo();

            LockPlayer(1);
#ifdef VERSION_US
            EraseCmndTarget();
#else
            HideCommandTarget(this);
            if (_g_bossEffManager) {
                _g_bossEffManager->OnCinemaMode(29);
            }
#endif

            ccTransPosW2P(tposP, targetPos);
            d = ccGetDirc(tposP, centerPosP);
            GetOffsetPos(actPos, targetPos, d, 500.0f, 0.0f);

            actCount = 0;
            actProccess++;
        }
        break;
    case 1: {
        sceVu0FVECTOR tposP;

        ccTransPosW2P(tposP, actPos);
        moveDirc = ccGetDirc(posP, tposP);
        moveSpd = 100.0f;
        if (ccGetDist(posP, tposP) <= 130.0f) {
            BODYELEMENT_T* tbl;
            float d;
            float p2centerDirc;
            int half;
            sceVu0FVECTOR tposP;
            tbl = m_aiElements;

            half = 8;

            ccTransPosW2P(tposP, targetPos);
            p2centerDirc = ccGetDirc(tposP, centerPosP);

            for (int i = 0; i < half; i++) {
                d = p2centerDirc + 3.1415927f * i / half;
                if (d > 3.1415927f) {
                    d -= 6.2831855f;
                }

                sceVu0CopyVector(tbl->pos, pos);
                tbl->rotFix = d;
                tbl->rot = p2centerDirc;
                tbl->transparency = 1.0f;
                tbl->status = 0;
                tbl++;
            }
            for (int i = half; i < 16; i++) {
                d = p2centerDirc - 3.1415927f * (i - half + 1) / half;
                if (d < -3.1415927f) {
                    d += 6.2831855f;
                }

                sceVu0CopyVector(tbl->pos, pos);
                tbl->rotFix = d;
                tbl->rot = p2centerDirc;
                tbl->transparency = 1.0f;
                tbl->status = 0;
                tbl++;
            }

            m_aiElements[0].transparency = 1.0f;
            m_aiElements[0].status = 1;

            OffDraw();

            moveSpd = 0.0f;
            actCount = 0;
            actProccess++;
        }

        if (count & 1) {
            EntryAfterImage(0);
#ifndef VERSION_US
            if (count == 1) {
                ccSeOn3DNote(57, pos, 55);
            }
#endif
        }
        dirc[2] = moveDirc;

        break;
    }
    case 2: {
        if (count == 30) {
            sceVu0FVECTOR cp;
            sceVu0FVECTOR vp;
            sceVu0FVECTOR tposP;
            float d;

            ccTransPosW2P(tposP, targetPos);
            d = ccGetDirc(tposP, centerPosP);

            bossCam->SetMode(5, 0.0f, 0, 0);
#ifdef VERSION_US
            GetOffsetPos(cp, targetPos, d, -400.0f, 10.0f);

            sceVu0CopyVector(vp, targetPos);
            vp[2] = 100.0f;
#else
            GetOffsetPos(cp, targetPos, d, -700.0f, 70.0f);

            sceVu0CopyVector(vp, targetPos);
            vp[2] = 200.0f;
#endif
            bossCam->SetFreeCamPosView(cp, vp);

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            m_stageEff = BeginStageEffect(0x64000000, 15, 3000, 3000);
        }
        else if (count == 45) {
            bossBlur->SetFunc(boss08BBlurParamCB);
#ifndef VERSION_US
            ccSeOn(229);
            ccSeOn(1);
#endif

            actCount = 0;
            actProccess++;
        }

        dirc[2] = targetDirc;
        {
            float d;
            sceVu0FVECTOR tposP;

            BODYELEMENT_T& elm = m_aiElements[0];
            ccTransPosW2P(tposP, targetPos);
            d = ccGetDirc(tposP, centerPosP);
            ZERO_VECTOR(elm.dirc);
            elm.dirc[2] = ccGetDirc(centerPosP, tposP);
            GetOffsetPos(elm.pos, targetPos, d, 500.0f, 0.0f);
            anm->AnimateForward();
            anm->SetMatrix_PosRotZYX(elm.pos, elm.dirc);
            anm->Draw();
        }

        break;
    }
    case 3: {
        if (count <= 60) {
            BODYELEMENT_T* elm;
            int half;
            sceVu0FVECTOR tposP;
            sceVu0FVECTOR elmPosP;
            int i;

            ccTransPosW2P(tposP, targetPos);

            elm = m_aiElements;
            for (i = 0; i < 16; i++) {
                elm->rot += elm->rotFix / 60.0f;
                if (elm->rot > 3.1415927f) {
                    elm->rot -= 6.2831855f;
                }
                else if (elm->rot < -3.1415927f) {
                    elm->rot += 6.2831855f;
                }

                elm->transparency += 0.016666668f;
                if (elm->transparency > 1.0f) {
                    elm->transparency = 1.0f;
                }

                ccTransPosW2P(elmPosP, elm->pos);
                ZERO_VECTOR(elm->dirc);
                elm->dirc[2] = ccGetDirc(elmPosP, tposP);

                elm++;
            }

            if (count == 30) {
                sceVu0FVECTOR cp;
                sceVu0FVECTOR vp;

                sceVu0CopyVector(vp, targetPos);

                GetOffsetPos(cp, targetPos, centerDirc, 2500.0f, 2500.0f);

                bossCam->SetFreeCamPosView(cp, vp);
            }
        }
        else if (count >= 90) {
#ifndef VERSION_US
            if (count == 90) {
                ccSeOn(59);
            }
#endif
            float t;
            BODYELEMENT_T* elm;
            int i;
            elm = m_aiElements;
            for (i = 0; i < 16; i++) {
                t = elm->transparency;
                t -= 0.033333335f;
                if (t < 0.0f) {
                    t = 0.0f;
                }
                elm->transparency = t;

                elm++;
            }

            if (count == 120) {
                sceVu0FVECTOR cp;
                float d;
                sceVu0FVECTOR tposP;
                ccTransPosW2P(tposP, targetPos);
                d = ccGetDirc(tposP, centerPosP);
                GetOffsetPos(cp, targetPos, d, 2000.0f, 1000.0f);

                if (bossCam->ResetFlg == 5) {
                    sceVu0CopyVector(bossCam->CamPos, cp);
                }

                bossBlur->SetFunc(0);

                actCount = 0;
                actProccess++;
            }
        }
        {
            BODYELEMENT_T* elm;
            sceVu0FVECTOR elmPosP;
            sceVu0FVECTOR tposP;
            int i;
            elm = m_aiElements;

            ccTransPosW2P(tposP, targetPos);
            anm->AnimateForward();
            for (i = 0; i < 16; i++) {
                GetOffsetPos(elm->pos, targetPos, elm->rot, 1000.0f, 0.0f);
                ccTransPosW2P(elmPosP, elm->pos);
                elm->dirc[2] = ccGetDirc(elmPosP, tposP);

                anm->SetMatrix_PosRotZYX(elm->pos, elm->dirc);
                anm->localtp = elm->transparency;
                anm->Draw();

                elm++;
            }
        }

        break;
    }
    case 4: {
        int bDraw;

        worldman->SetActiveLayer(3);
        bDraw = _DrawElement();
        worldman->SetActiveLayer(0);

        if (count < 90) {
            if (!(count & 7)) {
                _EntryElement();
#ifndef VERSION_US
                ccSeOn(253);
#endif
            }
        }
        else if (!bDraw) {
            actCount = 0;
            actProccess++;
        }

        break;
    }
    case 5:
#ifdef VERSION_US
        OnDraw();
        transparency = 1.0f;
        setTransparency = 1.0f;
#endif
        EndStageEffect(m_stageEff, 0x64000000, 15);
        actCount = 0;
        actProccess++;

        break;
    case 6:

        if (count == 15) {
#ifndef VERSION_US
            OnDraw();
            transparency = 1.0f;
            setTransparency = 1.0f;
#endif
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            UnlockPlayer();
#ifdef VERSION_US
            EntryCmndTarget();
#else
            ShowCommandTarget(this);
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            bossCam->SetMode(6, 0.0f, 0, 0);

            ChangeNextPattern();
        }
#endif
        break;
    }
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
// The boss speaks when the barrier first weakens
void ccBoss08_b::OnThinkStream()
{
    switch (actProccess) {
    case 0:
        if (checkPartyAnnihilation() || compulsionGameOver) {
            ExecPattern(2, -1, 0, 0);
            return;
        }

        LockPlayer(0);
        HideCommandTarget(this);
        ccMenu->RequestStreamMenu(94, 0);

        actProccess++;
        break;
    case 1:
        if (ccMenu->CheckMenuType() == -1) {
            UnlockPlayer();
            ShowCommandTarget(this);
            ChangeNextPattern();
        }
        break;
    }
}
#endif

void ccBoss08_b::OnThinkDie()
{
#ifndef VERSION_JP
    sceVu0FVECTOR p, d, offset;
    int count;
#endif
    switch (actProccess) {
    case 0:

#ifdef VERSION_JP
        ccDeleteCmnd(this);
#else
#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
#endif
        LockPlayer(0);

        sceVu0CopyVector(p, pos);
        p[2] += 200.0f;
        ZERO_VECTOR(offset);
        offset[0] = 1500.0f;
        offset[2] = 200.0f;
        sceVu0CopyVector(d, dirc);
        OnMagicCamera(p, d, offset, 2);

#ifdef VERSION_US
        m_stageEff = scFadeDef->EntryFlash3(90, 0x7FFF, 1, 0x80FFFFFF);
#else
        actCount = 0;
#endif
#endif

        actProccess++;

        break;
    case 1:

#ifdef VERSION_JP
        if (actCount++ == 20) {
            ccMenu->RequestStreamMenu(77, 0);
            OnExit();
        }
#elif defined(VERSION_US)
        count = actCount++;

        if (condition.hold || ccMenu->CheckMenuType() != -1) {
            break;
        }

        if (CheckFadeOf(m_stageEff)) {
            DeleteFadeOf(m_stageEff);
        }

        ccMenu->RequestStreamMenu(0x55, 0);

        OffDraw();

        actProccess++;

        break;
    case 2:

        if (ccMenu->CheckMenuType() == -1) {
            if (bossCam) {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }

            OnExit();

            ccDeleteCmnd(this);
        }
#else
        // The second form leaves without a message
        count = actCount++;

        if (condition.hold || ccMenu->CheckMenuType() != -1) {
            break;
        }

        UnlockPlayer();
        OffDraw();
        bossCam->SetMode(6, 0.0f, 0, 0);
        OnExit();
        ccDeleteCmnd(this);
#endif
        break;
    }
}

#ifdef VERSION_JP
void ccBoss08_b::OnThinkStop()
{
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    if (actCount++ >= (short)m_stopTime && !stop && !condition.hold) {
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
    }
}

void ccBoss08_b::OnThinkReturn()
{
    moveDirc = centerDirc;
    moveSpd = 50.0f;
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }
    actCount++;
    if (!(actCount & 15)) {
        EntryAfterImage(0);
    }
    if (centerDirc < 1500.0f) {
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
    }
}

void ccBoss08_b::OnThinkWander()
{
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }
    moveSpd = 20.0f;
    switch (actProccess) {
    case 0:
        moveDirc = ccRandF(3.1415927f);
        actProccess++;
        break;
    }
    if (!IsValidArea(posP)) {
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
    }
    dirc[2] = moveDirc;
}

void ccBoss08_b::OnThinkChase()
{
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        return;
    }
    moveSpd = 30.0f;
    ccSetDirc(&moveDirc, targetDirc, 0x100);
    dirc[2] = moveDirc;
    if (!IsValidArea(posP)) {
        ChangeAction(22, 1, 0);
        return;
    }
    if (targetDist < 500.0f) {
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
    }
}
#else
void ccBoss08_b::OnThinkMagic()
{
    sceVu0FVECTOR cp;
    sceVu0FVECTOR vp;
    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(0, 999999.0f);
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
        LockPlayer(1);
#ifndef VERSION_US
        if (_g_bossEffManager) {
            _g_bossEffManager->OnSkillCinemaMode(244);
        }
#endif

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 3000);

        sceVu0CopyVector(vp, targetPos);

        GetOffsetPos(cp, targetPos, targetDirc, 1500.0f, 500.0f);

        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cp, vp);

        actProccess++;

        break;
    case 1:

        if (actCount++ == 15) {
            ccItemSkillRequest(this, targetChar, 0xF4, 0);

            actCount = 0;
            actProccess++;
        }

        break;
    case 2:

        if (actCount++ == 150) {
            EndStageEffect(m_stageEff, 0x64000000, 15);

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

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            bossCam->SetMode(6, 0.0f, 0, 0);

            ChangeNextPattern();

            actProccess++;
        }
        break;
    }
}

void ccBoss08_b::OnThinkSetupBarrier()
{
#ifndef VERSION_US
    sceVu0FVECTOR cp;
    sceVu0FVECTOR vp;
#endif
    sceVu0FVECTOR p;
#ifdef VERSION_US
    sceVu0FVECTOR offset;
#endif
    ccBossParamData* b;
#ifndef VERSION_US
    int count;

    count = actCount++;
#endif

    switch (actProccess) {
    case 0:

#ifdef VERSION_US
        LockPlayer(1);
        EraseCmndTarget();

        sceVu0CopyVector(p, pos);
        p[2] += 200.0f;
        ZERO_VECTOR(offset);
        offset[0] = 2000.0f;
        offset[2] = 200.0f;

        OnMagicCamera(p, dirc, offset, 2);

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);

        sceVu0CopyVector(p, pos);
        p[2] += 450.0f;
        m_bossEff = ccBossEffTransformCreate(p);

        b = ccGetBossParam(48);
        b->Exdefense = 3;
        base = &b->base;
        param.real = b->elm;

        actProccess++;
#else
        // The camera settles for 30 frames before the transform
        if (count == 0) {
            LockPlayer(1);
            HideCommandTarget(this);

            GetOffsetPos(cp, pos, dirc[2], 2000.0f, 70.0f);
            sceVu0CopyVector(vp, pos);
            vp[2] += 400.0f;
            bossCam->SetMode(5, 0.0f, 0, 0);
            bossCam->SetFreeCamPosView(cp, vp);

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);
            break;
        }

        if (count >= 30) {
            if (_g_bossEffManager) {
                _g_bossEffManager->OnCinemaMode(-1);
            }

            sceVu0CopyVector(p, pos);
            p[2] += 450.0f;
            m_bossEff = ccBossEffTransformCreate(p);

            b = ccGetBossParam(48);
            b->Exdefense = 256;
            base = &b->base;
            param.real = b->elm;

            actCount = 0;
            actProccess++;
        }
#endif

        break;
    case 1:

        if (m_bossEff && !m_bossEff->m_bEnabled) {
            m_bossEff = 0;

            m_bBarriar = 1;
#ifndef VERSION_US
            ccSeOn(229);
#endif

            EndStageEffect(m_stageEff, 0x64000000, 30);
#ifndef VERSION_US
            actCount = 0;
#endif

            actProccess++;
        }
        break;
    case 2:

#ifdef VERSION_US
        if (actCount++ < 30) {
            break;
        }
        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        if (bossCam) {
            bossCam->SetMode(6, 0.0f, 0, 0);
        }

        UnlockPlayer();
        EntryCmndTarget();

        ChangeNextPattern();
#else
        if (count >= 30) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            bossCam->SetMode(6, 0.0f, 0, 0);
            UnlockPlayer();
            ShowCommandTarget(this);
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
            ChangeNextPattern();
        }
#endif
        break;
    }
}

#ifndef VERSION_US
// A dash toward dashPos
void ccBoss08_b::OnThinkDashCenter()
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
                ccSeOn3DNote(0x39, pos, 55);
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
#endif

// Star pattern: one 150-degree turn, then three 120-degree turns
#endif
void ccBoss08_b::OnThinkRandomDrive()
{
    float next;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR tposP;
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    switch (actProccess) {
    case 0:

        if (bossCam) {
            bossCam->lock = 1;
        }

#ifdef VERSION_JP
        LockPlayer(0);
#else
        LockPlayer(1);
#endif

        moveSpd = 0.0f;

        actProccess++;

        ZERO_VECTOR(m_rdInfo.tpos);
        m_rdInfo.nextDirc = 0.0f;
        m_rdInfo.speed = 0.0f;
        m_rdInfo.proccessCount = 0;
        m_rdInfo.aiCount = 0;

        next = ccGetDirc(centerPosP, posP);
        m_rdInfo.nextDirc = next;
        m_rdInfo.speed = 10.0f;

        ZERO_VECTOR(offset);
        offset[0] = 250.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0RotMatrixZ(mat, mat, next);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(m_rdInfo.tpos, posP, offset);
        ccTransPosP2W(m_rdInfo.tpos, m_rdInfo.tpos);

        break;
    case 1:

        switch (m_rdInfo.proccessCount) {
        case 0:

            ccTransPosW2P(tposP, m_rdInfo.tpos);

            if (actCount++ == 25) {
                float d;
                actCount = 0;

#ifdef VERSION_JP
                d = m_rdInfo.nextDirc + 2.617994f;
#else
                d = m_rdInfo.nextDirc;
                d += 2.617994f;
#endif
                if (d > 3.1415927f) {
                    d -= 6.2831855f;
                }
                if (d < -3.1415927f) {
                    d += 6.2831855f;
                }

                m_rdInfo.nextDirc = d;
                m_rdInfo.proccessCount++;
                m_rdInfo.speed = 50.0f;
            }

            break;
        case 1:
        case 2:
        case 3:

            if (actCount++ == 30) {
#ifdef VERSION_JP
                float d = m_rdInfo.nextDirc + 2.0943952f;
#else
                float d;
                d = m_rdInfo.nextDirc;
                d += 2.0943952f;
#endif
                if (d > 3.1415927f) {
                    d -= 6.2831855f;
                }
                actCount = 0;
                m_rdInfo.nextDirc = d;
                m_rdInfo.proccessCount++;
            }

            break;
        case 4:

            ZERO_VECTOR(moveVector);
            actProccess++;
            return;
        }

        ZERO_VECTOR(offset);
        offset[0] = m_rdInfo.speed;

        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0RotMatrixZ(mat, mat, m_rdInfo.nextDirc);
        sceVu0ApplyMatrix(moveVector, mat, offset);

        if (m_rdInfo.aiCount++ == 2) {
            m_rdInfo.aiCount = 0;
            EntryAfterImage(&m_eaiRD);
        }

        break;
    case 2: {
#ifdef VERSION_JP
        unsigned int rnd = ccRand() & 0xFF;
        if (rnd < 128) {
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
        }
        else if (rnd < 240) {
            SpdDown(0.0f, 5.0f);
            ChangeAction(BOSS08_ACT_BODYPRESS, 3, 4);
            actCount = 0;
        }
#else
        unsigned int rnd;

        rnd = ccRand() & 0xFF;

        if (rnd < 0x80) {
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 0);
        }

#ifdef VERSION_US
#pragma stale_hascall(0, 0, 1)
#endif
        else if (rnd < 0xF0) {
            SpdDown(0.0f, 5.0f);
            ChangeAction(BOSS08_ACT_BODYPRESS, 3, 4);
            actCount = 0;
        }
#endif
        else {
#ifdef VERSION_US
#pragma stale_hascall(0, 1)
#endif
            SpdDown(0.0f, 5.0f);
            ChangeAction(BOSS08_ACT_STARDUST, 3, 4);
            actCount = 0;
        }

        UnlockPlayer();
        if (bossCam) {
            bossCam->lock = 0;
        }
        break;
    }
    }

    ccSetDirc(&dirc[2], moveDirc, 0x100);
}
void ccBoss08_b::_EntryElement()
{
    sceVu0FVECTOR tposP;
    sceVu0FVECTOR sp;
    sceVu0FVECTOR ep;
    sceVu0FVECTOR v;
    int i;
    int n;
    BODYELEMENT_T* tbl;
    sceVu0FVECTOR offset;
    sceVu0FMATRIX mat;
    float d;
    tbl = m_elementTbl;

    d = ccRandF(3.1415927f);

    ccTransPosW2P(tposP, targetPos);

    for (i = 0; i < 16; i++) {
        if (tbl->status == 0) {
            tbl->status = 1;

            ZERO_VECTOR(offset);
            sceVu0UnitMatrix(mat);

            offset[0] = 1000.0f;
            sceVu0RotMatrixZ(mat, mat, d);
            sceVu0ApplyMatrix(offset, mat, offset);

            sceVu0AddVector(sp, tposP, offset);

            sceVu0SubVector(ep, tposP, offset);

            ZERO_VECTOR(offset);
            sceVu0UnitMatrix(mat);
#ifdef VERSION_PAL
            offset[0] = 1.2f * 133.33333f;
#else
            offset[0] = 133.33333f;
#endif
            sceVu0RotMatrixZ(mat, mat, ccGetDirc(sp, ep));
            sceVu0RotMatrixZ(mat, mat, -1.5707964f);
            sceVu0ApplyMatrix(v, mat, offset);

            ccTransPosP2W(tbl->sp, sp);
            ccTransPosP2W(tbl->ep, ep);
            sceVu0CopyVector(tbl->pos, tbl->sp);
            sceVu0CopyVector(tbl->v, v);
            tbl->pos[2] += 100.0f;

            tbl->transparency = 0.0f;
            tbl->count = 0;

            break;
        }
        tbl++;
    }
}

// Advance the elements and report whether any were drawn.
int ccBoss08_b::_DrawElement()
{
    ENTRYAFTERIMAGE_T* eai;
    BODYELEMENT_T* tbl;
    int i;
    float dist;
    sceVu0FVECTOR elmP, tpos, tposP, spP, epP;
    float t;
    sceVu0FVECTOR elmDirc;
    int bDraw;
    ccAnm* elmAnm;
    int count;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    sceVu0FVECTOR d, param;
#endif
    sceVu0FVECTOR v;
    tbl = m_elementTbl;

    bDraw = 0;

    sceVu0CopyVector(tpos, targetPos);
    ccTransPosW2P(tposP, tpos);

#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccDrawEnv::active->SetShadowPacket(worldman->shadow);
#else
    ccDrawEnv::active->shadowPacket = worldman->shadow;
#endif
    ccDrawEnv::active->shadowLength = 3.0f * base->height;
    ccDrawEnv::active->shadowAlpha = 0;

    for (i = 0; i < 16; i++) {
        if (tbl->status) {
            bDraw = 1;

            ZERO_VECTOR(elmDirc);
            ccTransPosW2P(spP, tbl->sp);
            elmDirc[2] = ccGetDirc(spP, tposP);
            elmDirc[0] = -1.5707964f;

            elmAnm = &tbl->anm;
            elmAnm->SetMatrix_PosRotXYZ(tbl->pos, elmDirc);
            elmAnm->localtp = tbl->transparency;
            elmAnm->Draw();

            ccTransPosW2P(elmP, tbl->pos);

            switch (tbl->status) {
            case 1:
                ccTransPosW2P(spP, tbl->sp);
                dist = ccGetDist(spP, elmP);
                t = dist / 1000.0f;
                if (!(t < 1.0f)) {
                    t = 1.0f;
                    tbl->status++;

#ifdef VERSION_JP
                    if (ccCheckTarget(targetChar)) {
                        targetChar->EntryAffect(this, 1, 0, 0, 0);
                    }
#elif defined(VERSION_US)
                    ccBossSkillDamage(this, targetChar, 29);
#else
                    ccBossSkillDamage(this, targetChar, 29);

                    // A summoning ring on the target
                    ZERO_VECTOR(param);
                    ZERO_VECTOR(d);
                    d[0] = ccRandF(3.1415927f);
                    d[2] = ccRandF(3.1415927f);
                    param[0] = 0.5f;
                    param[1] = 1.0f;
                    param[3] = 40.0f;
                    ccBossEffAutoSamonRingCreate(targetPos, d, param, 0xC3);
                    ccSeOnNote(171, 60);
#endif
                }

                tbl->transparency = t;
                break;

            case 2:
                ccTransPosW2P(epP, tbl->ep);
                dist = ccGetDist(tposP, elmP);

                t = 1.0f - dist / 1000.0f;
                if (t <= 0.0f) {
                    t = 0.0f;
                    tbl->status = 0;
                }
                tbl->transparency = t;
                break;
            }

            count = tbl->count++;
            if (!(count & 3)) {
                sceVu0ScaleVector(v, tbl->v, 0.1f);
#ifdef VERSION_JP
                effSmoke(tbl->pos, v, 8.0f, 60, 0x6A, 0x200, 0x20);
#else
                effSmoke(tbl->pos, v, 8.0f, 60, 0x72, 0x200, 0x20);
#endif
            }

            sceVu0AddVector(elmP, elmP, tbl->v);
            ccTransPosP2W(tbl->pos, elmP);
        }
        tbl++;
    }

    return bDraw;
}

void ccBoss08_b::_InitElement()
{
    BODYELEMENT_T* tbl;
    int i;
    ccAnm* a;
    tbl = m_elementTbl;

    for (i = 0; i < 16; i++) {
        a = &tbl->anm;
        a->SetAnm(anm->anmChunk, 0);
        a->AnimateForward();

        tbl->status = 0;

        tbl++;
    }
}

#ifdef VERSION_JP
inline int ccBoss08_b::_CheckAtkCount(int n)
{
    n -= 3;
    return m_atkCount[n];
}

inline void ccBoss08_b::_TickAtkCount(int n)
{
    n -= 3;
    m_atkCount[n]++;
}

inline void ccBoss08_b::_ClearAtkCount(int n)
{
    n -= 3;
    m_atkCount[n] = 0;
}
#else
void ccBoss08_b::OnThinkRootDrain()
{
    char* anmTbl[3] = { "ANM_ex8natc0", "ANM_ex8nnut0", "ANM_ex8nend0" };
    int count;

    count = actCount++;

    switch (actProccess) {
    case 0: {
        float d;
        sceVu0FVECTOR tposP;
        targetChar = SelectTarget(1, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            return;
        }
        CalcTargetInfo();

        LockPlayer(1);
#ifdef VERSION_US
        EraseCmndTarget();
#else
        HideCommandTarget(this);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(57);
        }
#endif

        m_anmRootL->SetAnm(ccsc, "ANM_ex8natc4", 0);
        m_rootTransparency = 0.0f;
        m_rootAnmStatus = 0;

        sceVu0CopyVector(m_oldPos, pos);

        ccTransPosW2P(tposP, targetPos);
        d = ccGetDirc(tposP, centerPosP);
        GetOffsetPos(actPos, targetPos, d, 1500.0f, 0.0f);

        actCount = 0;
        actProccess++;

        break;
    }
    case 1: {
        sceVu0FVECTOR tposP;

        moveSpd = 100.0f;
        ccTransPosW2P(tposP, actPos);
        moveDirc = ccGetDirc(posP, tposP);
        dirc[2] = moveDirc;
        if (ccGetDist(posP, tposP) <= 120.0f) {
            moveSpd = 0.0f;
            actCount = 0;
            actProccess++;
        }

        if (!(count & 1)) {
            EntryAfterImage(0);
#ifndef VERSION_US
            if (count == 0) {
                ccSeOn3DNote(57, pos, 55);
            }
#endif
        }

        break;
    }
    case 2:
        if (count >= 60) {
            sceVu0FVECTOR tposP;
            float d;
            sceVu0FVECTOR cp;
            sceVu0FVECTOR vp;
            sceVu0CopyVector(pos, actPos);
            ccTransPosW2P(posP, pos);

            ccTransPosW2P(tposP, targetPos);

            d = ccGetDirc(posP, tposP);

            GetOffsetPos(cp, pos, d, 1000.0f, 50.0f);

            GetOffsetPos(vp, cp, d, -100.0f, 0.0f);

            bossCam->SetMode(5, 0.0f, 0, 0);

            bossCam->SetFreeCamPosView(cp, vp);

            moveSpd = 0.0f;
            dirc[2] = centerDirc;

            actCount = 0;
            actProccess++;
        }

        break;
    case 3:

        dirc[2] = centerDirc;

        if (anm->frameNow == 1) {
            anm->SetAnm(ccsc, anmTbl[0], 0);
            actProccess++;
        }
        break;
    case 4:

        if (anm->frameNow == 29) {
#ifndef VERSION_US
            ccSeOn(36);
            ccSeOn(56);
#endif
            sceVu0FVECTOR d;
            sceVu0FVECTOR v;
            int i;
            ZERO_VECTOR(d);
            d[1] = DEG2RAD(-0x4000);
            effRadiateSomething(pos, d, 45.0f, 4, 4);

            for (i = 0; i < 4; i++) {
                ZERO_VECTOR(v);
                v[2] = 7.853982f * i;
                effSmoke(pos, v, 8.0f, 60, 0x72, 0x200, 0x20);
            }

            ZERO_VECTOR(v);
            v[0] = v[1] = 30.0f;
            v[2] = 50.0f;
            bossCam->QuakeCam(v);
        }

#ifndef VERSION_US
        else if (anm->frameNow == 35) {
            ccSeOnNote(63, 52);
        }
#endif

        if (anmStatus) {
            anm->SetAnm(ccsc, anmTbl[1], 0);

            SetupRoot();

            cameraGetPos(m_camPos, camID);
            cameraGetView(m_camView, camID);

            actCount = 0;
            actProccess++;
        }
        break;
    case 5:

        if (!(count & 7)) {
            int index;

            index = EntryRoot();
#ifndef VERSION_US
            if (index != -1) {
                ccSeOn(206);
            }
#endif

            if (index == -1) {
                m_rootTransparency = 1.0f;
            }
        }

        if (count >= 15 && count <= 40) {
            sceVu0FVECTOR v;
            sceVu0FVECTOR cp;
            sceVu0FVECTOR vp;
            if (count == 15) {
                bossBlur->SetFunc(boss08BBlurParamCB);
            }
            else if (count == 40) {
                bossBlur->SetFunc(0);

                actCount = 0;
                actProccess++;

                break;
            }

            ZERO_VECTOR(v);
            GetOffsetPos(v, v, targetDirc, 50.0f, 0.0f);

            sceVu0CopyVector(vp, bossCam->CamView);
            ccTransPosW2P(vp, vp);
            sceVu0AddVector(vp, vp, v);
            ccTransPosP2W(vp, vp);

            sceVu0CopyVector(cp, bossCam->CamPos);
            ccTransPosW2P(cp, cp);
            sceVu0AddVector(cp, cp, v);
            ccTransPosP2W(cp, cp);

            ZERO_VECTOR(actDirc);

            bossCam->SetFreeCamPosView(cp, vp);
        }

        break;
    case 6:
        sceVu0FVECTOR cp;
        sceVu0FVECTOR vp;
        sceVu0FVECTOR v;
        sceVu0FVECTOR cpP;
        sceVu0FVECTOR vpP;
        float d;
        if (count >= 60) {
            if (count == 60) {
                sceVu0CopyVector(cp, bossCam->CamPos);
                GetOffsetPos(actPos, pos, targetDirc, 800.0f, cp[2]);
                actDirc[2] = targetDirc;

                ccTransPosW2P(cpP, cp);
                ccTransPosW2P(vpP, actPos);
                actDirc[0] = ccGetDist(cpP, vpP);
            }

            sceVu0CopyVector(vp, actPos);

            d = actDirc[2] + 0.017453292f;
            if (d > 3.1415927f) {
                d -= 6.2831855f;
            }
            actDirc[2] = d;
            ZERO_VECTOR(v);
            actDirc[0] += 23.333334f;
            GetOffsetPos(cp, actPos, d, actDirc[0], 0.0f);

            bossCam->SetFreeCamPosView(cp, vp);
        }

        if (m_rootAnmStatus && count == 90) {
            m_bossEff = ccBossEffRootDrainCreate(targetPos);

            sceVu0CopyVector(m_camPos, bossCam->CamPos);
            sceVu0CopyVector(m_camView, bossCam->CamView);

            actCount = 0;
            actProccess++;
        }

        break;
    case 7: {
        ccBoss08Root* roots;
        int i;
        sceVu0FVECTOR oldcpP;
        sceVu0FVECTOR oldvpP;
        sceVu0FVECTOR v;
        sceVu0FVECTOR cp;
        if (m_bossEff) {
            if (!m_bossEff->m_bEnabled) {
                m_bossEff = 0;
            }

            else if (count >= 45 && count < 96 && count % 5 == 0) {
#ifndef VERSION_US
                if (count == 45) {
                    ccSeOnNote(61, 36);
                }
#endif
                condition.drainHP = 100;
                condition.drainSP = 100;
                ccBossSkillDamage(this, targetChar, 57);
                condition.drainHP = 0;
                condition.drainSP = 0;

                if (checkPartyAnnihilation() || compulsionGameOver) {
                    roots = GetRootTbl();

                    for (i = 0; i < 5; i++) {
                        roots[i].OnExit();
                    }
                    goto finish;
                }
            }
        }

        ccTransPosW2P(oldcpP, m_camPos);
        ccTransPosW2P(oldvpP, m_camView);
        d = ccGetDirc(oldvpP, oldcpP);
        ZERO_VECTOR(v);
        GetOffsetPos(v, v, d, 3.3333333f, 0.0f);
        sceVu0CopyVector(cp, bossCam->CamPos);
        ccTransPosW2P(cp, cp);

        cp[2] += 1.6666666f;
        ccTransPosP2W(cp, cp);
        if (bossCam->ResetFlg == 5) {
            sceVu0CopyVector(bossCam->CamPos, cp);
        }

        if (!m_bossEff) {
            ccBoss08Root* roots;
            float t;
            int i;
            sceVu0FVECTOR cp;
            sceVu0FVECTOR vp;
            roots = GetRootTbl();

            for (i = 0; i < 5; i++) {
                t = roots[i].GetTransparency();
                t -= 0.033333335f;
                if (t <= 0.0f) {
                    t = 0.0f;
                    roots[i].OnExit();
                }
                roots[i].transparency = t;
                roots[i].setTransparency = t;
            }

            t = m_rootTransparency;
            t -= 0.033333335f;
            if (t <= 0.0f) {
                t = 0.0f;
            }
            if (t > 0.0f) {
                actCount = 0;
            }

            if (t == 0.0f && count == 45) {
                actCount = 0;
                actProccess++;

#ifdef VERSION_US
                GetOffsetPos(cp, pos, targetDirc, 1000.0f, 50.0f);
#else
                GetOffsetPos(cp, pos, targetDirc, 1200.0f, 70.0f);
#endif
                GetOffsetPos(vp, pos, targetDirc, 0.0f, 200.0f);

                bossCam->SetFreeCamPosView(cp, vp);
            }
            m_rootTransparency = t;
        }
        break;
    }
    case 8:
        if (count == 30) {
            anm->SetAnm(ccsc, anmTbl[2], 0);
#ifndef VERSION_US
            ccSeOnNote(63, 52);
#endif
        }

        if (anmStatus) {
        finish:

            UnlockPlayer();
#ifdef VERSION_US
            EntryCmndTarget();
            if (bossCam) {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }
#else
            ShowCommandTarget(this);
            bossCam->SetMode(6, 0.0f, 0, 0);
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            ChangeNextPattern();
        }
        break;
    }

    if (m_rootTransparency > 0.0f) {
        m_rootAnmStatus = m_anmRootL->AnimateForward();
        m_anmRootL->SetTransMatrix(targetPos);
        m_anmRootL->localtp = m_rootTransparency;
        m_anmRootL->Draw();
#ifndef VERSION_US
        if (m_anmRootL->frameNow == 2) {
            ccSeOn(206);
        }
#endif
    }
}

// Spaces the roots toward the target with random side offsets
void ccBoss08_b::SetupRoot()
{
    sceVu0FVECTOR tposP;
    float dist;
    sceVu0FMATRIX mat;
    sceVu0FMATRIX mat2;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR rndOffset;
    sceVu0FVECTOR rp;
    ccBoss08Root* roots;
    int i;
    ccTransPosW2P(tposP, targetPos);
    dist = ccGetDist(posP, tposP);

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0RotMatrixZ(mat, mat, targetDirc);

    sceVu0RotMatrixZ(mat2, mat, -1.5707964f);

    roots = GetRootTbl();
    for (i = 0; i < 5; i++) {
        ZERO_VECTOR(offset);
        offset[0] = dist * (i + 1) / 6.0f;
        sceVu0ApplyMatrix(offset, mat, offset);

        ZERO_VECTOR(rndOffset);
        rndOffset[0] = ccRandF(100.0f);
        sceVu0ApplyMatrix(rndOffset, mat2, rndOffset);
        sceVu0AddVector(offset, offset, rndOffset);

        sceVu0AddVector(rp, posP, offset);
        ccTransPosP2W(rp, rp);

        sceVu0CopyVector(roots[i].pos, rp);
        sceVu0CopyVector(roots[i].dirc, dirc);
    }
}

// Revives the first exited root; returns its index or -1
int ccBoss08_b::EntryRoot()
{
    ccBoss08Root* roots = GetRootTbl();
    int index = -1;

    for (int i = 0; i < 5; i++) {
        if (roots[i].CheckExit()) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        return -1;
    }

    roots[index].Order(3);

    return index;
}

ccBoss08Root::ccBoss08Root()
{
    SetBaseParam(ccGetBossParam(8), &param);

    if (ccRand() & 1) {
        actAnmTbl = boss08RootAnmTblA;
    }
    else {
        actAnmTbl = boss08RootAnmTblB;
    }

#ifdef VERSION_PAL
    ccsc = ccStream::GetCCSAdrs("x81" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("x81");
#endif
    anm = new ccAnm;
    anm->frameSpd = 0x200;

    OffBodyHit();
    OnDraw();
    OnExit();
    m_quakeTime = 0;
}

ccBoss08Root::~ccBoss08Root()
{
    delete anm;
    anm = 0;
}

void ccBoss08Root::Order(int order)
{
    setTransparency = transparency = 1.0f;
    OffExit();
    ChangeAction(order, 3, 4);
}

void ccBoss08Root::Think()
{
    switch (actNum) {
    case BOSS_ACT_ATK0:
        if (anmStatus) {
            sceVu0FVECTOR d;
            m_quakeTime = 30;

            sceVu0UnitVector(d);
            d[1] = DEG2RAD(-0x4000);
            effRadiateSomething(pos, d, 45.0f, 4, 4);

            ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
        }

        break;
    case BOSS_ACT_DEAD: {
        float t;

        t = GetTransparency();
        t -= 0.06666667f;
        if (t <= 0.0f) {
            t = 0.0f;
            OnExit();
        }
        SetTransparencyOf(this, t);
        break;
    }
    }
}
#endif
