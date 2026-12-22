#line 2 "D:\\usr\\RpgUS\\prog\\source\\boss05.cpp"
#include "source/areab0.h"
#include "source/boss.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/effect2.h"
#include "source/eventarea.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/mother.h"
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
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

#include "cchalt.h"
#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "string.h"

#ifdef VERSION_JP
#include "eekernel.h"
#else
enum {
    BOSS05_ACT_KERSE = 3,
    BOSS05_ACT_WAVE = 4,
    BOSS05_ACT_TALK = 5,
    BOSS05_ACT_DASHCENTER = 7,
    BOSS05_ACT_WANDER = 8,
    BOSS05_ACT_EPITAPH_WAVE = 13,
    BOSS05_ACT_TORNADE = 21,
};

static const float sAreaSize = 3000.0f;
#endif

class ccBoss05Brother;

#ifdef VERSION_JP
enum {
    BOSS05_ACT_KERSE = 3,
    BOSS05_ACT_WAVE = 4,
    BOSS05_ACT_TALK = 5,
    BOSS05_ACT_EPITAPH_WAVE = 13,
    BOSS05_ACT_WANDER = 20,
};
#endif

class ccBoss05 : public ccBoss {
public:
#ifdef VERSION_JP
    /* 0x28330 */ ccBoss05Brother* m_brother0;
    /* 0x28334 */ ccBoss05Brother* m_brother1;
    /* 0x28338 */ ccClump* clumpx;
    /* 0x2833C */ ccClump* clumpw;
    /* 0x28340 */ ccAnm* anmw;
    /* 0x28344 */ ccIBossEff* m_effDead;
    /* 0x28348 */ int m_actPattern;
    /* 0x2834C */ int m_patCount[3];
    /* 0x28358 */ int m_bEpitaph;
    /* 0x28360 */ sceVu0FMATRIX m_bwMatrix;
    /* 0x283A0 */ int m_dmgCnt;
    /* 0x283A4 */ int m_atkCount;
    /* 0x283A8 */ ccIBossEff* m_effAdrs;
    /* 0x283AC */ int m_stageEff;
    /* 0x283B0 */ int m_slaveHold;
    /* 0x283B4 */ int m_bHighDrive;
    /* 0x283B8 */ float m_transparency;
    /* 0x283C0 */ sceVu0FVECTOR m_talkPos;
    /* 0x283D0 */ sceVu0FVECTOR m_talkDirc;

    ccBoss05();
    ~ccBoss05();
#else
    /* 0x29350 */ ccBoss05Brother* m_brotherP;
    /* 0x29354 */ ccBoss05Brother* m_brotherM;
    /* 0x29358 */ ccClump* clumpx;
    /* 0x2935C */ ccClump* clumpw;
    /* 0x29360 */ ccAnm* anmw;
    /* 0x29364 */ ccIBossEff* m_effDead;
    /* 0x29368 */ ccEffect* m_effStart;
    /* 0x2936C */ int m_skillID;
    /* 0x29370 */ sceVu0FMATRIX m_bwMatrix;
    /* 0x293B0 */ ccIBossEff* m_effAdrs;
    /* 0x293B4 */ int m_stageEff;
    /* 0x293B8 */ int m_slaveHold;
    /* 0x293C0 */ sceVu0FVECTOR m_prevPos;
    /* 0x293D0 */ float m_transparency;
    /* 0x293E0 */ sceVu0FVECTOR m_talkPos;
    /* 0x293F0 */ sceVu0FVECTOR m_talkDirc;
    /* 0x29400 */ int m_actSubCount;
    /* 0x29404 */ int m_actSubProccess;
    /* 0x29408 */ int m_patMode;

    ccBoss05();
    void Think();
    void CalcRealEx(int flag);
#endif
    void TransPosB2W(float* o, float* i);
#ifndef VERSION_JP
    void ChangeAction(short act, short forbid, int af);
    void Slave();
    void SetPatternMode(int m);
    int IsValidArea(float* _posP);
    int ExecPatternIndex(int* patTbl, int index);
#endif
    void PreDrawAnm();
#ifdef VERSION_JP
    void InitPattern();
    int IsValidArea(float* _posP);
#else
    void Main();
    void Move();
#endif
    void Affect();
#ifdef VERSION_JP
    void Main();
    int CheckEpitaph();
    void ChangeAction(short act, short forbid, int af);
    void Action();
    void Think();
#endif
    void OnThinkNeutral();
#ifndef VERSION_JP
    void OnThinkDrain();
    void OnThinkDead();
#endif
    void OnThinkEscape();
    void OnThinkDmg();
    void OnThinkKerse();
#ifndef VERSION_JP
    void OnThinkWander();
    void OnThinkMagic();
    void OnThinkDataDrainAtk();
    void OnThinkDashCenter();
    void OnThinkTornade();
    void OnThinkSkill();
#endif
    void OnThinkTalk();
    void OnThinkWave();
#ifdef VERSION_JP
    int BrotherWaveHit(float* p);
    void OnThinkWander();
    void OnThinkStop();
#endif
    void OnThinkChase();
#ifdef VERSION_JP
    void OnThinkReturn();
#endif
    void OnThinkEpitaph();
    void OnThinkEpitaphWave();
#ifdef VERSION_JP
    void Slave();
#else
    ~ccBoss05();
#endif
    int EntrySlave(int sn, int on);
    void SendMessage(ccBoss05Brother* br, int msg);
}; /* size 0x29410, JP 0x283E0 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_ccBoss05[sizeof(ccBoss05) == 0x283E0 ? 1 : -1];
#else
typedef char check_size_ccBoss05[sizeof(ccBoss05) == 0x29410 ? 1 : -1];
#endif
#endif

class ccBoss05Brother : public ccBoss {
public:
#ifdef VERSION_JP
    /* 0x28330 */ float m_moveSpdB;
    /* 0x28340 */ sceVu0FVECTOR m_moveVectorB;
    /* 0x28350 */ float m_moveDircB;
    /* 0x28360 */ sceVu0FVECTOR m_dircB;
    /* 0x28370 */ sceVu0FVECTOR m_posB;
    /* 0x28380 */ sceVu0FVECTOR m_invOffset;
    /* 0x28390 */ float m_fRad;
    /* 0x28394 */ float m_fRadius;
    /* 0x283A0 */ sceVu0FVECTOR m_prevPosB;
    /* 0x283B0 */ ccAnm* anmw;
    /* 0x283C0 */ ENTRYAFTERIMAGE_T m_ai;
    /* 0x28410 */ int m_bWaveEnd;
    /* 0x28414 */ int m_bTransInvOffset;

    ccBoss05Brother();
    ~ccBoss05Brother();
    void Init(ccBoss05* _master, float* offset, int id);
    void Move();
    void Main();
#else
    /* 0x29350 */ ccBoss05* m_parent;
    /* 0x29354 */ ccIBossEff* m_effDead;
    /* 0x29358 */ ccBossParamData m_originalParam;
    /* 0x293C0 */ float m_moveSpdB;
    /* 0x293D0 */ sceVu0FVECTOR m_moveVectorB;
    /* 0x293E0 */ float m_moveDircB;
    /* 0x293F0 */ sceVu0FVECTOR m_dircB;
    /* 0x29400 */ sceVu0FVECTOR m_posB;
    /* 0x29410 */ sceVu0FVECTOR m_invOffset;
    /* 0x29420 */ sceVu0FVECTOR m_tornadeStartPos;
    /* 0x29430 */ sceVu0FVECTOR m_prevPosB;
    /* 0x29440 */ int m_bTornadeGenFlag;
    /* 0x29444 */ int m_sendMsgFlag[8];
    /* 0x29464 */ float m_fRadAccel;
    /* 0x29468 */ float m_fRadSpd;
    /* 0x2946C */ float m_fRad;
    /* 0x29470 */ float m_fRadius;
    /* 0x29474 */ ccAnm* anmw;
    /* 0x29480 */ ENTRYAFTERIMAGE_T m_ai;
    /* 0x294D0 */ int m_bWaveEnd;
    /* 0x294D4 */ int m_bTransInvOffset;

    ccBoss05Brother();
    void Move();
    void Init(ccBoss05* _master, float* offset, int id);
    void Affect();
#endif
    void Think();
#ifndef VERSION_JP
    void OnExit();
#endif
    void OnThinkNeutral();
#ifndef VERSION_JP
    void OnThinkEpitaph();
    void OnThinkEpitaphWave();
    void OnThinkTornade();
#endif
    void OnThinkWave();
#ifndef VERSION_JP
    void OnThinkDead();
    void Main();
#endif
    void Order(int on);
#ifdef VERSION_JP
    void Affect();
    void OnExit();
#else
    ~ccBoss05Brother();

    int GetSendMsgFlag(int m)
    {
        return m_sendMsgFlag[m];
    }
#endif
}; /* size 0x294E0, JP 0x28420 */
#ifdef VERSION_JP
typedef char check_size_ccBoss05Brother[sizeof(ccBoss05Brother) == 0x28420 ? 1 : -1];

static char* Boss05AnmTbl[20] = { 0, 0, 0, "ANM_ex51act1", 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex5xnut", "ANM_ex5xact", "ANM_ex5xdea0", 0, 0, 0, 0, 0 };

static char* Boss05SlaveAnmTbl[19] = { "ANM_ex51nut", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
#else
typedef char check_size_ccBoss05Brother[sizeof(ccBoss05Brother) == 0x294E0 ? 1 : -1];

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

// For party member n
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

static char* Boss05AnmTbl[25] = {
    0, 0, 0, "ANM_ex51act1", 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex5xnut", "ANM_ex5xact", "ANM_ex5xdea0", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static char* boss05SlaveAnmTbl1[25] = {
    "ANM_ex51nut", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex5xnut", 0, "ANM_ex5xdea0", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static char* boss05SlaveAnmTbl2[25] = {
    "ANM_ex52nut", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex5xnut", 0, "ANM_ex5xdea0", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static int boss05NormalActTbl[39] = {
    2, 90, 4, 2, 60, 1, 2, 150, 10, -1, 2, 60, 3, 2, 150, 15, 2, 60, 4, 2, 90, 1, 3, 17, 2, 120, 10, -1, 2, 150, 4, 2, 60, 1, 3, 2, 150, 16, -1,
};

#ifdef VERSION_US
static int boss05SuperActTbl[47] = {
    2, 90, 18, 2, 120, 3, 4, 2, 60, 1, 3, 10, -1, 4, 1, 2, 120, 17, 2, 150, 4, 2, 90, 1, 3, 15, 3, 10, -1, 17, 2, 60, 4, 2, 60, 1, 3, 2, 60, 10, -1, 16, 2, 150, 4, 1, -1,
};
#else
static int boss05SuperActTbl[51] = {
    2, 90, 18, 2, 120, 3,  4, 2,  60, 1, 3,  10, -1, 4, 1,  2,  120, 17, 2,  150, 4, 2,   90, 1, 3,  15,
    3, 10, -1, 2, 45,  17, 2, 60, 4,  2, 60, 1,  3,  2, 60, 10, -1,  2,  45, 16,  2, 150, 4,  1, -1,
};
#endif

static int boss05EpitaphActTbl[26] = {
    2, 90, 4, 2, 60, 1, 3, 10, -1, 2, 60, 3, 11, 151, 2, 150, 3, 19, 2, 60, 4, 2, 60, 1, 19, -1,
};
#endif

static void ccThBoss05Delete(void* bs)
{
    delete (ccBoss05*)bs;
}

void ccThBoss05(ccTscb* tscb)
{
    ccBoss05* bs;

#ifdef VERSION_JP
    scePrintf("▲▲▲Boss05 Thread Start\n");
#endif

    tscb->name = "BOSS05";

    bs = new ccBoss05;

#ifdef VERSION_JP
    scePrintf("▲▲▲Create cBoss05\n");
#endif

    SetDeleteFunc(tscb, ccThBoss05Delete, bs);

    tscb->param[1] = (spointer)bs;
#ifdef VERSION_JP
    scePrintf("▲▲▲Boss05 Init End\n");
#endif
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

ccBoss05::ccBoss05()
{
    ccBoss05Brother* slv;
    sceVu0FVECTOR tr;
    SetBaseParam(ccGetBossParam(4), &param);

    actAnmTbl = Boss05AnmTbl;

    OffExit();

    OnDraw();
#ifdef VERSION_JP
    OnBodyHit();
#endif

    OnCheatHP();

    ((ccChar*)plw.pw)->GetPos(pos);
    ((ccChar*)plw.pw)->GetDirc(dirc);
    pos[1] -= 500.0f;

    OffBodyHit();
    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);

#ifdef VERSION_PAL
    ccsc = ccStream::GetCCSAdrs("x51" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("x51");
#endif

    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall", 0));

    clumpx = 0;

    clumpw = 0;

    anm = new ccAnm;

    anmw = new ccAnm;

#ifdef VERSION_JP
    m_bEpitaph = 0;
    m_dmgCnt = 0;
    m_atkCount = 0;
    m_bHighDrive = 0;
#endif

    m_effDead = 0;
#ifdef VERSION_JP
    m_actPattern = 1;
    memset(m_patCount, 0, sizeof(m_patCount));
#endif

    slaveNum[0] = 2;
    slaveCtrl[0] = new ccBoss05Brother[2];
    slv = (ccBoss05Brother*)slaveCtrl[0];

    ZERO_VECTOR(tr);
#ifdef VERSION_JP
    tr[0] = 100.0f;
#else
    tr[0] = 300.0f;
#endif
    slv->Init(this, tr, 0);
    ((ccBoss05*)slv->master)->TransPosB2W(slv->pos, tr);
    sceVu0CopyVector(slv->m_posB, tr);
    sceVu0CopyVector(slv->dirc, dirc);
#ifdef VERSION_JP
    m_brother0 = slv;
    slv++;

    tr[0] = -100.0f;
#else
    m_brotherP = slv;
    slv++;

    tr[0] = -300.0f;
#endif
    slv->Init(this, tr, 1);
    ((ccBoss05*)slv->master)->TransPosB2W(slv->pos, tr);
    sceVu0CopyVector(slv->m_posB, tr);
    sceVu0CopyVector(slv->dirc, dirc);
#ifdef VERSION_JP
    m_brother1 = slv;
#else
    m_brotherM = slv;

    m_effStart = 0;
    m_skillID = 0;
#endif

    EntrySlave(0, 0);
    EntrySlave(0, 0);

#ifdef VERSION_JP
    InitPattern();
#endif

    InitCenterPos();

    InitStageEffect();
#ifdef VERSION_JP
    InitBossCamera(200.0f, 1000.0f);
#else
    InitBossCamera(200.0f, 1500.0f);
#endif

    ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);

#ifndef VERSION_JP
    SetPatternMode(0);
#endif
}

ccBoss05::~ccBoss05()
{
    delete anm;
    delete anmw;
    delete clump;

    delete[] (ccBoss05Brother*)slaveCtrl[0];
}

#ifndef VERSION_JP
// PPcount expired: PP refills, brothers protected
void ccBoss05::CalcRealEx(int flag)
{
    ccBossParamData* dt;
    ccBossParam* b;
    int siz;
    dt = ccGetBossParam(base->id);
    b = BossParamOf(this);

    b->real = dt->elm;

    if (!flag) {
        ConditionTimeCount();
    }
    ConditionBattleEffect();

    ccAddParamElement(&b->real, &b->temp, 0x7FFF, 0);

    if (!flag) {
        if (b->PPcount && b->PP >= 0) {
            b->PPcount--;
            if (b->PPcount <= 0) {
                b->PPcount = 0;
                b->PPrestore++;
                if (b->PPrestore >= 2) {
                    b->PPrestore = 2;
                    b->PP = dt->maxPP * 3 / 4;
                }
                else {
                    b->PP = dt->maxPP / 2;
                }

                siz = 2;
                if (!base->id) {
                    siz = 1;
                }
                effProtect(m_brotherP, 1, siz);
                ccMenu->SetProtect(1, m_brotherP);

                effProtect(m_brotherM, 1, siz);
                ccMenu->SetProtect(1, m_brotherM);
            }
        }
    }

    if (!flag) {
        if (game->area) {
            DispConditionEffect();
        }
    }
}

// Boss-local to world
#endif
void ccBoss05::TransPosB2W(float* o, float* i)
{
    ccBoss05* p;
    sceVu0FVECTOR pvec;
    sceVu0FMATRIX mat;

    sceVu0UnitMatrix(mat);
    p = this;
    sceVu0CopyVector(pvec, p->pos);

    sceVu0TransMatrix(mat, mat, pvec);
    sceVu0ApplyMatrix(o, mat, i);
}

void ccBoss05::PreDrawAnm()
{
    int act;

    anmStatus = anm->AnimateForward();
    anm->SetMatrix_PosRotZYX(pos, dirc);
}

#ifdef VERSION_JP
void ccBoss05::InitPattern()
{
    memset(m_patCount, 0, sizeof(m_patCount));
    m_actPattern = 1;
}
#else
int ccBoss05::ExecPatternIndex(int* patTbl, int index)
{
    int _index;
    int pattern;
    int af;
    short an;
    ccChar* target;
    int id;

    _index = index;
    pattern = patTbl[index++];

    // Otherwise unused
    af = 1;
    moveSpd = 0.0f;
    ZERO_VECTOR(moveVector);
    if (pattern == -1) {
        pattern = patTbl[0];
        index = 1;
    }

    patNum = pattern;
    switch (pattern) {
    case 1:
        if (CheckEpitaph()) {
            ChangeAction(BOSS05_ACT_EPITAPH_WAVE, 3, 4);
        }
        else {
            ChangeAction(BOSS05_ACT_WAVE, 3, 4);
        }
        break;
    case 15:
        ChangeAction(BOSS05_ACT_KERSE, 3, 4);
        break;
    case 16:
        ChangeAction(BOSS05_ACT_TALK, 3, 4);
        break;
    case 10:
        index++;
        ChangeAction(20, 3, 4);
        break;
    case 9:
    case 11:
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
            int s[3] = { 0x9D, 0x9E, 0xA0 };

            // Random sound; its play call is compiled out
            s[abs(ccRand() % 3)];
            ChangeAction(20, 3, 4);
        }
        else {
            id = patTbl[index++];
            target = pattern == 9 ? targetChar : this;

            if (pattern == 11) {
                ccItemSkillRequest(m_brotherM, m_brotherP, id, 0);
                ccItemSkillRequest(m_brotherM, m_brotherM, id, 0);
            }
            else {
                ccItemSkillRequest(m_brotherM, target, id, 0);
            }

            ExecPattern(2, 60, 0, 0);
        }
        break;
    case 17:
        ChangeAction(BOSS05_ACT_TORNADE, 3, 4);
        break;
    case 18:
        ChangeAction(BOSS_ACT_ATK3, 3, 4);
        break;
    case 19:
        ChangeAction(22, 3, 4);
        break;
    default:
        index = ccBoss::ExecPatternIndex(patTbl, _index);
        break;
    }

    return index;
}

void ccBoss05::SetPatternMode(int m)
{
    int* tbl = 0;

    switch (m) {
    case 0:
        tbl = boss05NormalActTbl;
        break;
    case 1:
        tbl = boss05SuperActTbl;
        break;
    case 2:
        tbl = boss05EpitaphActTbl;
        break;
    }

    SetPatternTbl(tbl);

    m_patMode = m;

    patIndex = ExecPatternIndex(tbl, 0);
}
#endif

int ccBoss05::IsValidArea(float* _posP)
{
#ifdef VERSION_JP
    float left = centerPosP[0] - 3000.0f;
    float right = centerPosP[0] + 3000.0f;
    float top = centerPosP[1] - 3000.0f;
    float bottom = centerPosP[1] + 3000.0f;
    if (left <= _posP[0] && !(right < _posP[0]) && top <= _posP[1] && !(bottom < _posP[1])) {
        return 1;
    }
#else
    float mx, my;
    float x, y;
    sceVu0FVECTOR _pos;

    ccTransPosP2W(_pos, _posP);

    mx = sAreaSize + centerPos[0] - 500.0f;
    my = sAreaSize + centerPos[1] - 500.0f;

    x = fabs(_pos[0]);
    y = fabs(_pos[1]);

    if (x < mx && y < my) {
        return 1;
    }
#endif
    return 0;
}

void ccBoss05::Affect()
{
#ifdef VERSION_JP
    switch (affectType) {
    case 1:
    case 3:
        m_dmgCnt++;
        break;
    case 13:
        BossParamOf(this)->PP = -1;
        BossParamOf(this)->PPcount = 0;
        InitPattern();
        break;
    }
    ccBoss::Affect();
#endif
}

// The brothers share hold and PP.
void ccBoss05::Main()
{
    ccChar* ch;
    int i;
    int x;
    int y;
    if (!exit) {
#ifdef VERSION_JP
        CalcReal(0);
#else
        CalcRealEx(0);
#endif

        CalcTargetInfo();

        ccTransPosW2P(centerPosP, centerPos);
        centerDist = ccGetDist(posP, centerPosP);
        centerDirc = ccGetDirc(posP, centerPosP);

#ifdef VERSION_JP
        if (lockPlayer) {
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ch->EntryAffect(this, 5, 0x7FFF, 0, 0);
                }
            }
        }
#endif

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

#ifdef VERSION_JP
        if (!CheckEpitaph()) {
            if (m_brother0->condition.hold || m_brother1->condition.hold) {
                m_slaveHold = 1;
            }
            else {
                m_slaveHold = 0;
            }
        }
#else
        if (m_brotherP->condition.hold || m_brotherM->condition.hold) {
            condition.hold = 1;
        }
        else {
            condition.hold = 0;
        }
#endif

        Think();
        Action();

#ifndef VERSION_JP
        if (lockPlayer) {
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ccCheckTarget(ch)) {
                    ch->EntryAffect(this, 5, 0x7FFF, 0, 0);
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

            {
                if (((ccBossParam*)personality)->PPcount > 0) {
                    ((ccBossParam*)personality)->PPcount++;
                }
            }
        }

        else if ((bReserveForbidMenu == -1 ? 1 : 0) && ccMenu->CheckMenuType() == -1) {
            ccMenu->forbid = 0;
            ccMenu->forbidChatExcept = 0;
            bReserveForbidMenu = 0;
            bReserveForbidChatExcept = 0;
        }
#endif

        Move();

        if (bossCam && bossCamSW) {
            bossCam->CamMain();
        }

#ifdef VERSION_JP
        if (CheckEpitaph()) {
            if (drawSW) {
                PreDrawAnm();
                Draw();
                DrawAfterImages();
            }
        }
        else {
            if (m_brother0->condition.hold) {
                m_brother1->EntryAffect(this, 5, -1, 0, 0);
            }
            else if (m_brother1->condition.hold) {
                m_brother0->EntryAffect(this, 5, -1, 0, 0);
            }
            Slave();
            m_slaveHold = 0;
        }
#else
        BossParamOf(m_brotherP)->PPcount = BossParamOf(this)->PPcount;
        BossParamOf(m_brotherM)->PPcount = BossParamOf(this)->PPcount;

        Slave();
        m_slaveHold = 0;
#endif

        if (effSW) {
            DrawBossEffect();
        }
        if (stageSW) {
            DrawStageEffect();
        }
        condition.hold = 0;
    }
}

#ifdef VERSION_JP
inline int ccBoss05::CheckEpitaph()
{
    return m_bEpitaph;
}
#else
void ccBoss05::Move()
{
    float spd;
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
}
#endif

void ccBoss05::ChangeAction(short act, short forbid, int af)
{
    ccBoss::ChangeAction(act, forbid, af);

#ifdef VERSION_JP
    if (!CheckEpitaph()) {
        m_brother0->Order(act);
        m_brother1->Order(act);
    }
#else
    m_brotherP->Order(act);
    m_brotherM->Order(act);

    m_actSubCount = 0;
    m_actSubProccess = 0;
#endif
}

#ifdef VERSION_JP
void ccBoss05::Action()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
    case BOSS_ACT_DMG0:
    case BOSS_ACT_DMG1:
    case BOSS05_ACT_KERSE:
        break;
    case BOSS05_ACT_WAVE:
        SpdDown(0.0f, 5.0f);
        break;
    case BOSS05_ACT_TALK:
        break;
    case BOSS_ACT_DRAIN:
        cheatHP = 0;
        ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
        moveSpd = 0.0f;
        ccEntryCmnd(this);
        m_bEpitaph = 1;
        m_brother0->OnExit();
        m_brother1->OnExit();
        OnBodyHit();
        OnDraw();
        InitPattern();
        break;
    case BOSS_ACT_EPITAPH:
    case BOSS05_ACT_EPITAPH_WAVE:
        break;
    case BOSS_ACT_DEAD:
        switch (actProccess) {
        case 0:
            ccDeleteCmnd(this);
            actProccess++;
            OffBodyHit();
            m_effDead = BeginDeadEffect(2000.0f, 2000.0f);
            break;
        case 1:
            if (!IsBossEffEnabled(m_effDead)) {
                OnExit();
                m_effDead = 0;
            }
            break;
        }
        break;
    case BOSS05_ACT_WANDER:
    case 21:
    case 22:
    case 23:
    case 24:
        break;
    default:
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);
        break;
    }
}
#endif

void ccBoss05::Think()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
        OnThinkNeutral();
        break;

    case BOSS_ACT_DMG0:
        OnThinkDmg();
        break;

    case BOSS_ACT_DMG1:
        OnThinkDmg();
        break;

    case BOSS05_ACT_KERSE:
        OnThinkKerse();
        break;

    case BOSS05_ACT_WAVE:
        OnThinkWave();
        break;

    case BOSS05_ACT_TALK:
        OnThinkTalk();
        break;

#ifndef VERSION_JP
    case BOSS_ACT_ATK3:
        OnThinkDataDrainAtk();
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

    case BOSS05_ACT_EPITAPH_WAVE:
        OnThinkEpitaphWave();
        break;

    case BOSS_ACT_DEAD:
#ifndef VERSION_JP
        OnThinkDead();
#endif
        break;

#ifndef VERSION_JP
    case BOSS_ACT_STOP:
        OnThinkNeutral();
        break;

    case BOSS_ACT_CHASE:
        OnThinkChase();
        break;

    case BOSS_ACT_ESCAPE:
        OnThinkEscape();
        break;

    case 20:
        OnThinkSkill();
        break;

    case BOSS05_ACT_TORNADE:
        OnThinkTornade();
        break;

    case BOSS05_ACT_DASHCENTER:
        OnThinkDashCenter();
        break;
#endif

    case BOSS05_ACT_WANDER:
        OnThinkWander();
        break;
#ifdef VERSION_JP
    case 21:
        OnThinkStop();
        break;
#endif

    case 22:
#ifdef VERSION_JP
        OnThinkChase();
        break;
    case 23:
        OnThinkReturn();
        break;
    case 24:
        OnThinkEscape();
        break;
    default:
        ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);
#else
        OnThinkMagic();
        break;

    default:
        ccHalt();
#endif
        break;
    }
}

void ccBoss05::OnThinkNeutral()
{
#ifdef VERSION_JP
    if (stop || condition.hold || (CheckEpitaph() ? 0 : m_slaveHold)) {
        return;
    }

    int r;
    r = ccRand();
    targetChar = SelectTarget(0, 999999.0f);
    if (!targetChar) {
        SetStopTime(30);
        ChangeAction(21, 3, 4);
        return;
    }
    CalcTargetInfo();
    if (!IsValidArea(posP)) {
        ChangeAction(23, 3, 4);
        return;
    }
    if (GetPP() >= GetMaxPP() >> 1) {
        m_bHighDrive = 1;
    }

    switch (m_actPattern) {
    case 1:
        SetStopTime(30);
        ChangeAction(21, 3, 4);
        m_actPattern = 0;
        break;
    case 0:
        if (SelectTarget(0, 100.0f)) {
            SetStopTime((ccRand() & 31) + 30);
            ChangeAction(21, 3, 4);
        }
        else {
            ChangeAction(BOSS05_ACT_WANDER, 3, 4);
        }
        if (m_patCount[0]++ == 2) {
            m_patCount[0] = 0;
            m_actPattern = 2;
        }
        break;
    case 2:
        if (m_bHighDrive) {
            int r = ccRand() & 3;
            switch (r) {
            case 0:
            case 3:
                ChangeAction(BOSS05_ACT_KERSE, 3, 4);
                break;
            case 1:
                ChangeAction(BOSS05_ACT_TALK, 3, 4);
                break;
            case 2:
                if (targetDist < 1000.0f) {
                    ChangeAction(BOSS05_ACT_WAVE, 3, 4);
                }
                else {
                    ChangeAction(22, 3, 4);
                }
                break;
            }
        }
        else if (targetDist > 1000.0f) {
            ChangeAction(22, 3, 4);
        }
        else if (targetDist < 1800.0f) {
            int r = ccRand() & 1;
            if (r) {
                ChangeAction(BOSS05_ACT_WAVE, 3, 4);
            }
            else {
                ChangeAction(BOSS05_ACT_KERSE, 3, 4);
            }
        }
        m_actPattern = 0;
        break;
    default:
        m_actPattern = 0;
        break;
    }
#else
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

#ifndef VERSION_JP
void ccBoss05::OnThinkDrain()
{
    ChangeAction(BOSS_ACT_EPITAPH, 3, 4);

    SetPatternMode(2);
}

// Boss-local posB
inline void SetBrotherPos(ccBoss05Brother* br, float* posB)
{
    ((ccBoss05*)br->master)->TransPosB2W(br->pos, posB);
    sceVu0CopyVector(br->m_posB, posB);
}

// Brothers flank the boss; event camera frames the death
void ccBoss05::OnThinkDead()
{
    sceVu0FVECTOR posB;
    float d;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR vp;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR dirc;
    switch (actProccess) {
    case 0:

        OffBodyHit();

        m_brotherP->Order(14);
        m_brotherM->Order(14);

        d = centerDirc;

#ifdef VERSION_US
        d = d + 1.5707964f;
#else
        d = (float)(d + 1.5707964f); // FAKEMATCH: the cast puts the constant first in add.s
#endif
        if (d > 3.1415927f) {
            d -= 6.2831855f;
        }
        sceVu0UnitVector(posB);
        posB[0] = 300.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, 1.5707964f);
        sceVu0RotMatrixZ(mat, mat, d);
        sceVu0ApplyMatrix(posB, mat, posB);
        SetBrotherPos(m_brotherP, posB);

        d = centerDirc - 1.5707964f;
        if (d < -3.1415927f) {
            d += 6.2831855f;
        }
        sceVu0UnitVector(posB);
        posB[0] = 300.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, 1.5707964f);
        sceVu0RotMatrixZ(mat, mat, d);
        sceVu0ApplyMatrix(posB, mat, posB);
        SetBrotherPos(m_brotherM, posB);

        sceVu0UnitVector(dirc);
        sceVu0UnitVector(offset);
        sceVu0CopyVector(vp, pos);
        offset[0] = 3000.0f;
        offset[2] = 100.0f;
        vp[2] += 500.0f;
        dirc[2] = centerDirc;
        MagicCamera(vp, dirc, offset);
#ifndef VERSION_US
        moveSpd = 0.0f;
        sceVu0UnitVector(moveVector);
#endif

        actProccess++;
        break;
    case 1:
        break;
    }
}

// Runs sideways from the target; turns back at the edge
#endif
void ccBoss05::OnThinkEscape()
{
#ifdef VERSION_JP
    float centerDirc = ccGetDirc(posP, centerPosP);
    float centerDist = ccGetDist(posP, centerPosP);

    if (stop || condition.hold || (CheckEpitaph() ? 0 : m_slaveHold)) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    actCount++;
    if (!IsValidArea(posP) || actCount == 60) {
        SetStopTime(15);
        ChangeAction(21, 3, 4);
        return;
    }
    moveSpd = 50.0f;
    if (targetChar) {
        sceVu0FVECTOR tposP;
        ccTransPosW2P(tposP, targetPos);
        moveDirc = ccGetDirc(tposP, posP);
    }
    else {
        moveDirc = centerDirc;
    }
#else
    int cnt;
    float d;
    float md;
    cnt = actCount++;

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

    if (!IsValidArea(posP)) {
        actDirc[2] = centerDirc;
    }

    ccSetDirc(&moveDirc, actDirc[2], 0x100);

    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        if (!IsValidArea(posP)) {
            moveDirc = centerDirc;
        }

        moveSpd = 100.0f;

        actProccess++;

        break;
    case 1:

        if (cnt >= 60) {
            moveSpd = 30.0f;
        }

        if (cnt == 300) {
            ChangeNextPattern();
            break;
        }

        if (stop || condition.hold) {
            moveSpd = 0.0f;
        }
        break;
    }
#endif
}

#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 1)
#endif

void ccBoss05::OnThinkDmg()
{
    if (CheckEpitaph()) {
        ChangeAction(BOSS_ACT_EPITAPH, 1, 4);
    }
    else {
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
    }
    SpdDown(0.0f, 5.0f);
}
void ccBoss05::OnThinkKerse()
{
#ifndef VERSION_JP
    sceVu0FVECTOR camPos;
    sceVu0FVECTOR camView;
    sceVu0FVECTOR camPosP;
    sceVu0FVECTOR talkPosP;
#endif

    switch (actProccess) {
#ifdef VERSION_JP
    case 0: {
        sceVu0FVECTOR camPos;
        sceVu0FVECTOR camView;
        sceVu0FVECTOR camPosP;
        sceVu0FVECTOR talkPosP;

        LockPlayer(0);
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);
        m_transparency = 1.0f;
        SetTransparencyOf(this, 1.0f);
        m_brother0->EraseCmndTarget();
        m_brother1->EraseCmndTarget();

        CalcEffectCameraPos(targetPos, 1500.0f, camPos);
        camPos[2] = 100.0f;
        sceVu0CopyVector(camView, targetPos);
        changeCamera(3);
        cameraSetPos(camPos, 3);
        cameraSetView(camView, 3);
        CalcEffectCameraPos(targetPos, -500.0f, m_talkPos);
        ccTransPosW2P(talkPosP, m_talkPos);
        ccTransPosW2P(camPosP, camPos);
        ZERO_VECTOR(m_talkDirc);
        m_talkDirc[2] = ccGetDirc(talkPosP, camPosP);
        actProccess++;
        break;
    }
#else
    case 0:

        targetChar = SelectTarget(11, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        LockPlayer(1);

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);
        m_transparency = 1.0f;
        SetTransparencyOf(this, 1.0f);

        m_brotherP->EraseCmndTarget();
#ifdef VERSION_US
        m_brotherM->EraseCmndTarget();
#else
        HideCommandTarget(m_brotherM);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(0x13);
        }
#endif

        CalcEffectCameraPos(targetPos, 1500.0f, camPos);
        camPos[2] = 50.0f;

        sceVu0CopyVector(camView, targetPos);
        camView[2] = 200.0f;
        changeCamera(3);
        cameraSetPos(camPos, 3);
        cameraSetView(camView, 3);

        CalcEffectCameraPos(targetPos, -500.0f, m_talkPos);
        ccTransPosW2P(talkPosP, m_talkPos);
        ccTransPosW2P(camPosP, camPos);
        sceVu0UnitVector(m_talkDirc);
        m_talkDirc[2] = ccGetDirc(talkPosP, camPosP);

        actProccess++;

        break;
#endif
    case 1: {
#ifdef VERSION_JP
        float t = m_transparency;
        SetTransparencyOf(m_brother0, t);
        SetTransparencyOf(m_brother1, t);
        t -= 1.0f / 15.0f;
#else
        float t;

        t = m_transparency;
        SetTransparencyOf(m_brotherP, t);
        SetTransparencyOf(m_brotherM, t);

        t -= 0.06666667f;
#endif
        if (t < 0.0f) {
#ifdef VERSION_JP
            m_brother0->OffDraw();
            m_brother1->OffDraw();
#else
            m_brotherP->OffDraw();
            m_brotherM->OffDraw();
#endif

            m_transparency = 1.0f;
            actProccess++;
        }
        else {
            m_transparency = t;
        }

        break;
    }
    case 2:

#ifdef VERSION_JP
        if (anm->frameNow >= 80) {
            float t = m_transparency - 1.0f / 30.0f;
            if (t < 0.0f) {
                sceVu0FVECTOR tpos;
                t = 0.0f;
                sceVu0CopyVector(tpos, targetPos);
                m_effAdrs = ccGetBossEffAdrs(ccBossEffFinalPhotonFlashCreate(tpos));
                actCount = 0;
                actProccess++;
                m_transparency = 0.0f;
            }
            SetTransparencyOf(this, t);
            m_transparency = t;
        }
#else
        if (anm->frameNow == 75) {
            ccSeOn(0xEA);
        }
        else if (anm->frameNow == 0) {
            ccSeOnNote(0xBF, 50);
            ccSeOn(0xBF);
        }

        else if (anm->frameNow >= 80) {
            float t;
            sceVu0FVECTOR tpos;
            t = m_transparency;
            t -= 0.033333335f;

            if (t < 0.0f) {
                t = 0.0f;

                sceVu0CopyVector(tpos, targetPos);

                m_effAdrs = ccGetBossEffAdrs(ccBossEffFinalPhotonFlashCreate(tpos));

                actCount = 0;
                actProccess++;
                m_transparency = 0.0f;
            }

            SetTransparencyOf(this, t);
            m_transparency = t;
        }
#endif

        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX(m_talkPos, m_talkDirc);
        Draw();

        break;
    case 3:

        if (actCount++ == 15) {
#ifdef VERSION_JP
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ch->EntryAffect(this, 1, 0, 0, 0);
                }
            }
#else
            ccBossSkillDamage(m_brotherM, targetPos, 19);
#endif
        }

        if (!m_effAdrs->m_bEnabled) {
#ifdef VERSION_JP
            m_brother0->OnDraw();
            m_brother1->OnDraw();
#else
            m_brotherP->OnDraw();
            m_brotherM->OnDraw();
#endif
            actCount = 0;
            actProccess++;
        }
        break;
    case 4: {
#ifdef VERSION_JP
        float t = m_transparency + 1.0f / 15.0f;
#else
        float t;

        t = m_transparency;
        t += 0.06666667f;
#endif
        if (t > 1.0f) {
            t = 1.0f;
            actProccess++;
        }
        m_transparency = t;

#ifdef VERSION_JP
        SetTransparencyOf(m_brother0, t);
        SetTransparencyOf(m_brother1, t);
#else
        SetTransparencyOf(m_brotherP, t);
        SetTransparencyOf(m_brotherM, t);
#endif

        break;
    }
    case 5:

#ifndef VERSION_JP
        if (actCount++ == 15) {
            EndStageEffect(m_stageEff, 0x80000000, 15);
            actCount = 0;
            actProccess++;
        }

        break;
    case 6:
#endif

        if (actCount++ == 15) {
#ifdef VERSION_JP
            m_brother0->EntryCmndTarget();
            m_brother1->EntryCmndTarget();
#elif defined(VERSION_US)
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
#else
            m_brotherP->EntryCmndTarget();
            ShowCommandTarget(m_brotherM);

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
#endif

            changeCamera(2);

            UnlockPlayer();
            OffDraw();
#ifdef VERSION_JP
            EndStageEffect(m_stageEff, 0x80000000, 15);
#elif defined(VERSION_KR) || defined(VERSION_PAL)
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif
            ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
        }
        break;
    }
}

#ifndef VERSION_JP
void ccBoss05::OnThinkWander()
{
    switch (actProccess) {
    case 0:
        actDirc[2] = ccRandF(3.1415927f);
        actProccess++;
        break;

    case 1:
        moveSpd = 30.0f;

        if (!IsValidArea(posP)) {
            ExecPattern(6, 500, 0, 0);
            break;
        }

        if (stop || condition.hold) {
            moveSpd = 0.0f;
        }
        else {
            ccSetDirc(&moveDirc, actDirc[2], 0x100);
            dirc[2] = moveDirc;
        }

        if (actCount++ == 120) {
            ChangeNextPattern();
        }
        break;
    }
}

// Minus brother casts a random item skill at the target
void ccBoss05::OnThinkMagic()
{
    sceVu0FVECTOR vp;
    sceVu0FVECTOR d;
    sceVu0FVECTOR offset;
    int id;
    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);

        LockPlayer(1);
        m_brotherP->EraseCmndTarget();
#ifdef VERSION_US
        m_brotherM->EraseCmndTarget();
#else
        HideCommandTarget(m_brotherM);
#endif

        actProccess++;

        sceVu0CopyVector(vp, targetPos);
        sceVu0UnitVector(d);
        sceVu0UnitVector(offset);

        d[2] = targetDirc;
        offset[0] = 1500.0f;
        offset[2] = 100.0f;
        vp[2] += 200.0f;
        MagicCamera(vp, d, offset);
#ifndef VERSION_US
        {
            int tbl[4] = { 0xC8, 0xD4, 0xE8, 0x108 };
            m_skillID = tbl[abs(ccRand()) & 3];
        }
        ccBossCinemaSkill(m_skillID);
#endif

        break;
    case 1:

        if (actCount++ == 15) {
#ifdef VERSION_US
            int tbl[4] = { 0xC8, 0xD4, 0xE8, 0x108 };

            id = tbl[abs(ccRand()) & 3];

            ccItemSkillRequest(m_brotherM, targetChar, id, 0);
#else
            ccItemSkillRequest(m_brotherM, targetChar, m_skillID, 0);
#endif

            actCount = 0;
            actProccess++;
        }

        break;
    case 2:

        if (actCount++ == 60) {
            m_brotherP->EntryCmndTarget();
#ifdef VERSION_US
            m_brotherM->EntryCmndTarget();
#else
            ShowCommandTarget(m_brotherM);
#endif
            actCount = 0;
            actProccess++;
        }

        break;
    case 3:

        if (actCount++ == 15) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif
            changeCamera(2);
            EndStageEffect(m_stageEff, 0x64000000, 15);
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
#ifdef VERSION_US
            m_brotherM->EntryCmndTarget();
#else
            ShowCommandTarget(m_brotherM);
#endif

            ChangeNextPattern();
        }
        break;
    }
}

void ccBoss05::OnThinkDataDrainAtk()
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
        m_brotherP->EraseCmndTarget();
#ifdef VERSION_US
        m_brotherM->EraseCmndTarget();

        pn = ccPartyManager.CheckMemberID(targetChar->base->id);
        ccMenu->RequestStreamMenu(72, 1 << pn);
#else
        HideCommandTarget(m_brotherM);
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
            ccMenu->RequestStreamMenu(72, 1 << pn);
            actProccess++;
        }
        break;
    case 2:
#endif

        if (ccMenu->CheckMenuType() == -1) {
            if (ccCheckTarget(targetChar)) {
                targetChar->EntryAffect(this, 13, 0, 0, 0);
            }
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
#ifdef VERSION_US
            m_brotherM->EntryCmndTarget();
#else
            ShowCommandTarget(m_brotherM);
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif

            ChangeNextPattern();
        }
        break;
    }
}

// Dashes to dashPos; the brothers leave afterimages
void ccBoss05::OnThinkDashCenter()
{
    sceVu0FVECTOR tpP;
    SpdUp(50.0f, 50.0f);

    switch (actProccess) {
    case 0:
        m_brotherP->EraseCmndTarget();
#ifdef VERSION_US
        m_brotherM->EraseCmndTarget();
#else
        HideCommandTarget(m_brotherM);
#endif

        actProccess++;

        ccSeOn3D(0xE5, pos);

        break;
    case 1:

        if ((actCount & 3) == 3) {
            m_brotherM->EntryAfterImage(0);
            m_brotherP->EntryAfterImage(0);
            if (actCount == 3) {
                ccSeOn3D(0x39, pos);
            }
        }

        if (actCount > 120) {
            actProccess++;
            break;
        }

        m_brotherP->EntryAffect(this, 5, 0, 0, 0);
        m_brotherM->EntryAffect(this, 5, 0, 0, 0);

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

        m_brotherP->EntryCmndTarget();
#ifdef VERSION_US
        m_brotherM->EntryCmndTarget();
#else
        ShowCommandTarget(m_brotherM);
#endif
        ChangeNextPattern();
        break;
    }
}

void ccBoss05::OnThinkTornade()
{
    sceVu0FVECTOR vp;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR d;
    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(3, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        LockPlayer(1);

        m_brotherP->EraseCmndTarget();
#ifdef VERSION_US
        m_brotherM->EraseCmndTarget();
#else
        HideCommandTarget(m_brotherM);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(0x44);
        }
#endif

        sceVu0UnitVector(d);
        sceVu0UnitVector(offset);
        sceVu0CopyVector(vp, targetPos);
        vp[2] += 200.0f;
        d[2] = targetDirc;
        offset[0] = 1500.0f;
        MagicCamera(vp, d, offset);

        actCount = 0;
        actProccess++;
        break;
    }
}

// A brother charges a random skill, fired when the start effect ends
void ccBoss05::OnThinkSkill()
{
    ccSetDirc(&dirc[2], targetDirc, 0x100);

    switch (actProccess) {
    case 0:

        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }

#ifndef VERSION_US
        CalcTargetInfo();
#endif

        ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
        m_stageEff = BeginStageEffect(0x64000000, 15, 15, 30000);
        {
            int s[4] = { 0x9D, 0x9E, 0x9F, 0xA0 };
            int id;
            ccBoss* creator;
            sceVu0FVECTOR vp;
            sceVu0FVECTOR d;
            sceVu0FVECTOR offset;
            float height;
            id = abs(ccRand() & 3);
            m_skillID = s[id];

            if (id < 2) {
                creator = m_brotherP;
            }
            else {
                creator = m_brotherM;
            }
            m_effStart = effSkillStart(creator, m_skillID, 0, 0);

            height = 200.0f;

            sceVu0CopyVector(vp, targetPos);
            vp[2] = height;
            sceVu0UnitVector(d);
            d[2] = targetDirc;

            sceVu0UnitVector(offset);
            offset[0] = 1000.0f;

            MagicCamera(vp, d, offset);
        }

        m_brotherP->EraseCmndTarget();
#ifdef VERSION_US
        m_brotherM->EraseCmndTarget();
#else
        HideCommandTarget(m_brotherM);
#endif
        LockPlayer(1);
#ifndef VERSION_US
        ccBossCinemaSkill(m_skillID);
#endif

        actProccess++;

        break;
    case 1:

#ifdef VERSION_US
        if (actCount++ >= 15 && m_effStart && m_effStart->endFlag) {
#else
        if (m_effStart && m_effStart->endFlag) {
            m_effStart = 0;
        }
        if (!m_effStart) {
#endif
            ccBoss* creator;
            int id;

            id = m_skillID;
            if (id == 0x9D || id == 0x9E) {
                creator = m_brotherP;
            }
            else {
                creator = m_brotherM;
            }

            creator->EntryCmndTarget();

            ccItemSkillCompel(creator, targetChar, id, 0);
            creator->EraseCmndTarget();

            m_effStart = 0;
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:

        if (actCount++ == 50) {
            EndStageEffect(m_stageEff, 0x64000000, 15);
            actCount = 0;
            actProccess++;
        }

        break;
    case 3:

        if (actCount++ == 15) {
#ifndef VERSION_US
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif
            UnlockPlayer();

            m_brotherP->EntryCmndTarget();
#ifdef VERSION_US
            m_brotherM->EntryCmndTarget();
#else
            ShowCommandTarget(m_brotherM);
#endif

            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();

            changeCamera(2);
            ChangeNextPattern();
        }
        break;
    }
}
#endif

void ccBoss05::OnThinkTalk()
{
#ifdef VERSION_US
    int pn;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    int pn;
    int count;
    count = actCount++;
#endif
    switch (actProccess) {
    case 0:

#ifdef VERSION_JP
        ccMenu->RequestStreamMenu(65, 0);
#else
        targetChar = SelectTarget(2, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

#ifdef VERSION_US
        pn = ccPartyManager.CheckMemberID(targetChar->base->id);

        ccMenu->RequestStreamMenu(71, 1 << pn);
#endif
#endif

        LockPlayer(0);
#ifdef VERSION_US
        m_brotherP->EraseCmndTarget();
        m_brotherM->EraseCmndTarget();
#elif defined(VERSION_KR) || defined(VERSION_PAL)
        m_brotherP->EraseCmndTarget();
        HideCommandTarget(m_brotherM);
        if (_g_bossEffManager) {
            _g_bossEffManager->OnCinemaMode(-1);
        }

        actCount = 0;
#endif

        actProccess++;

        break;
    case 1:

#ifdef VERSION_JP
        for (int i = 0; i < 3; i++) {
            ccChar* ch = ccPartyManager.GetMemberChar(i);
            if (ch) {
                ch->EntryAffect(this, 1, 0, 0, 0);
            }
        }
        ChangeAction(BOSS_ACT_NEUTRAL, 3, 4);
        scFadeDef->EntryFlash(15, 0x80E0FFFF);
        UnlockPlayer();
#elif defined(VERSION_US)
        if (ccMenu->CheckMenuType() == -1) {
            ccBossSkillDamage(m_brotherM, targetChar, 20);

            scFadeDef->EntryFlash(15, 0x80E0FFFF);
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
            m_brotherM->EntryCmndTarget();

            ChangeNextPattern();
        }
#else
        if (count == 45) {
            pn = ccPartyManager.CheckMemberID(targetChar->base->id);
            ccMenu->RequestStreamMenu(71, 1 << pn);
            actProccess++;
            actCount = 0;
        }
        break;
    case 2:

        if (ccMenu->CheckMenuType() == -1) {
            ccBossSkillDamage(m_brotherM, targetChar, 20);
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }

            scFadeDef->EntryFlash(15, 0x80E0FFFF);
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
            ShowCommandTarget(m_brotherM);

            ChangeNextPattern();
        }
#endif
        break;
    }
}

#ifdef VERSION_JP
inline int ccBoss05::BrotherWaveHit(float* p)
{
    sceVu0FVECTOR posP;
    sceVu0CopyVector(posP, m_brother0->posP);
    if (ccGetDist(posP, p) <= 900.0f) {
        return 1;
    }
    sceVu0CopyVector(posP, m_brother1->posP);
    if (ccGetDist(posP, p) <= 900.0f) {
        return 1;
    }
    return 0;
}
#else
static inline void CopyBrotherDirc(float* destination, ccBoss05Brother* brother)
{
    sceVu0CopyVector(destination, brother->m_dircB);
}
#endif

void ccBoss05::OnThinkWave()
{
#ifdef VERSION_JP
    if (!actCount++) {
        LockPlayer(0);
    }
    if (actCount == 115) {
        for (int i = 0; i < 3; i++) {
            ccChar* ch = ccPartyManager.GetMemberChar(i);
            if (ch) {
                sceVu0FVECTOR tposP;
                sceVu0CopyVector(tposP, ch->posP);
                if (BrotherWaveHit(tposP)) {
                    ch->EntryAffect(m_brother0, 1, 0, 0, 0);
                }
            }
        }

        sceVu0FVECTOR bpos0;
        sceVu0FVECTOR bpos1;
        sceVu0FVECTOR bdirc0;
        sceVu0FVECTOR bdirc1;
        scFadeDef->EntryFlash(15, 0x80E0FFFF);
        sceVu0CopyVector(bpos0, m_brother0->pos);
        sceVu0CopyVector(bpos1, m_brother1->pos);
        sceVu0CopyVector(bdirc0, m_brother0->m_dircB);
        sceVu0CopyVector(bdirc1, m_brother1->m_dircB);
        ccBossEffWaveShockCreate(bpos0, dirc, 1.0f);
        ccBossEffWaveShockCreate(bpos1, dirc, 1.0f);
    }
#else
    int cnt;
    sceVu0FVECTOR v;
    sceVu0FVECTOR bpos0;
    sceVu0FVECTOR bpos1;
    sceVu0FVECTOR bdirc0;
    sceVu0FVECTOR bdirc1;
    cnt = actCount++;
    {
        if (((ccBossParam*)personality)->PPcount > 0) {
            ((ccBossParam*)personality)->PPcount++;
        }
    }
    switch (actProccess) {
    case 0:

        m_brotherP->EraseCmndTarget();
#ifdef VERSION_US
        m_brotherM->EraseCmndTarget();
#else
        HideCommandTarget(m_brotherM);
#endif

        m_brotherP->OffBodyHit();
        m_brotherM->OffBodyHit();

        actProccess++;

        break;
    case 1:

        if (cnt < 115) {
            break;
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

        if (cnt == 115) {
            scFadeDef->EntryFlash(15, 0x80E0FFFF);

            sceVu0CopyVector(bpos0, m_brotherP->pos);
            sceVu0CopyVector(bpos1, m_brotherM->pos);
            CopyBrotherDirc(bdirc0, m_brotherP);
            CopyBrotherDirc(bdirc1, m_brotherM);

            ccBossEffWaveShockCreate(bpos0, dirc, 1.0f);
            ccBossEffWaveShockCreate(bpos1, dirc, 1.0f);
        }
        break;
    }
#endif
}

#ifdef VERSION_JP
void ccBoss05::OnThinkWander()
{
    if (stop || condition.hold || (CheckEpitaph() ? 0 : m_slaveHold)) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    if (actCount++ == 60) {
        ChangeAction(21, 3, 4);
        return;
    }
    if (actProccess++ == 0) {
        moveSpd = 10.0f;
        moveDirc += ccRandF();
        if (moveDirc < -3.1415927f) {
            moveDirc += 6.2831855f;
        }
        if (moveDirc > 3.1415927f) {
            moveDirc -= 6.2831855f;
        }
    }
    if (!IsValidArea(posP)) {
        SetStopTime(30);
        ChangeAction(21, 3, 4);
    }
}

void ccBoss05::OnThinkStop()
{
    switch (actProccess) {
    case 0:
        moveSpd = 0.0f;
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
void ccBoss05::OnThinkChase()
{
#ifdef VERSION_JP
    if (stop || condition.hold || (CheckEpitaph() ? 0 : m_slaveHold)) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    moveSpd = 20.0f;
    moveDirc = targetDirc;
    if (actCount++ == 60) {
        ChangeAction(21, 3, 4);
        return;
    }
    if (targetDist < 300.0f) {
        ChangeAction(21, 3, 4);
    }
#else
    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(7, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();

        moveSpd = 100.0f;

        m_brotherP->EraseCmndTarget();
#ifdef VERSION_US
        m_brotherM->EraseCmndTarget();
#else
        HideCommandTarget(m_brotherM);
#endif

        actProccess++;

        break;

    case 1:
        moveDirc = targetDirc;
        dirc[2] = moveDirc;
        sceVu0CopyVector(m_brotherP->dirc, dirc);
        sceVu0CopyVector(m_brotherM->dirc, dirc);

        if (actCount++ == 60 || targetDist < 300.0f) {
            m_brotherP->EntryCmndTarget();
#ifdef VERSION_US
            m_brotherM->EntryCmndTarget();
#else
            ShowCommandTarget(m_brotherM);
#endif
            ChangeNextPattern();
        }

        else if (!IsValidArea(posP)) {
            m_brotherP->EntryCmndTarget();
#ifdef VERSION_US
            m_brotherM->EntryCmndTarget();
#else
            ShowCommandTarget(m_brotherM);
#endif
            ExecPattern(6, 500, 0, 0);
#ifndef VERSION_US
            return;
#endif
        }
        break;
    }
#endif
}

#ifdef VERSION_JP
void ccBoss05::OnThinkReturn()
{
    if (stop || condition.hold || (CheckEpitaph() ? 0 : m_slaveHold)) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    if (ccGetDist(posP, centerPosP) <= 1000.0f) {
        SetStopTime(15);
        ChangeAction(21, 3, 4);
        return;
    }
    moveSpd = 10.0f;
    moveDirc = ccGetDirc(posP, centerPosP);
}
#endif

void ccBoss05::OnThinkEpitaph()
{
#ifdef VERSION_JP
    if (stop || condition.hold) {
        moveSpd = 0.0f;
        ZERO_VECTOR(moveVector);
        return;
    }

    int r;
    r = ccRand();
    targetChar = SelectTarget(0, 999999.0f);
    if (!targetChar) {
        SetStopTime(30);
        ChangeAction(21, 3, 4);
        return;
    }
    CalcTargetInfo();

    switch (m_actPattern) {
    case 1:
        SetStopTime(30);
        ChangeAction(21, 3, 4);
        m_actPattern = 0;
        break;
    case 0: {
        int r = ccRand() & 1;
        if (r) {
            ChangeAction(21, 3, 4);
        }
        else {
            SetStopTime((ccRand() & 15) + 30);
            ChangeAction(21, 3, 4);
        }
        if (m_patCount[0]++ == 3) {
            m_patCount[0] = 0;
            m_actPattern = 2;
        }
        break;
    }
    case 2:
        if (targetDist < 100.0f) {
            ChangeAction(BOSS05_ACT_EPITAPH_WAVE, 3, 4);
        }
        else {
            ChangeAction(22, 3, 4);
        }
        m_actPattern = 0;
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

void ccBoss05::OnThinkEpitaphWave()
{
#ifndef VERSION_JP
    int cnt;
    sceVu0FVECTOR v;
    sceVu0FVECTOR bpos0;
    sceVu0FVECTOR bpos1;
    sceVu0FVECTOR bdirc0;
    sceVu0FVECTOR bdirc1;
    cnt = actCount++;
#endif

    switch (actProccess) {
    case 0:

#ifdef VERSION_JP
        anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);
        anmw->frameSpd = 0x200;
#elif defined(VERSION_US)
        m_brotherP->EraseCmndTarget();
        m_brotherM->EraseCmndTarget();

        m_brotherP->OffBodyHit();
        m_brotherM->OffBodyHit();
#else
        m_brotherP->EraseCmndTarget();
        HideCommandTarget(m_brotherM);

        m_brotherP->OffBodyHit();
        m_brotherM->OffBodyHit();
#endif

        actProccess++;
#ifdef VERSION_JP
        LockPlayer(0);
#endif

        break;
    case 1:

#ifdef VERSION_JP
        if (actCount++ == 55) {
            for (int i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ch->EntryAffect(this, 1, 0, 0, 0);
                }
            }
        }
        else if (actCount >= 45) {
            if (actCount == 45) {
                scFadeDef->EntryFlash(15, 0x80E0FFFF);
                ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            }
            int aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            DrawParts(anmw, 0);
            if (aws) {
                UnlockPlayer();
                ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
            }
        }
#else
        if (cnt < 115) {
            break;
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
        if (cnt == 115) {
            scFadeDef->EntryFlash(15, 0x80E0FFFF);

            sceVu0CopyVector(bpos0, m_brotherP->pos);
            sceVu0CopyVector(bpos1, m_brotherM->pos);
            CopyBrotherDirc(bdirc0, m_brotherP);
            CopyBrotherDirc(bdirc1, m_brotherM);

            ccBossEffWaveShockCreate(bpos0, dirc, 1.0f);
            ccBossEffWaveShockCreate(bpos1, dirc, 1.0f);
        }
#endif
        break;
    }
}
void ccBoss05::Slave()
{
    sceVu0FVECTOR p0;
    sceVu0FVECTOR p1;
    ccBoss05Brother* br0;
    ccBoss05Brother* br1;
#ifdef VERSION_JP
    br0 = m_brother0;
    br1 = m_brother1;
#else
    br0 = m_brotherP;
    br1 = m_brotherM;
#endif

    sceVu0CopyVector(p0, br0->posP);
    sceVu0CopyVector(p1, br1->posP);

    br0->m_dircB[2] = ccGetDirc(p0, posP);
    br1->m_dircB[2] = ccGetDirc(p1, posP);

    br0->Main();
    br1->Main();
}

// Revive the first exited slave in group sn. Return its ID or -1.
int ccBoss05::EntrySlave(int sn, int on)
{
    int ret = -1;

    ccBoss05Brother* slv = (ccBoss05Brother*)slaveCtrl[sn];
    for (int i = 0; i < slaveNum[sn]; i++) {
        if (slv->CheckExit()) {
            slv->OffExit();
            slv->OnDraw();
            slv->Order(on);
            ret = slv->CheckSlaveID();
            break;
        }
        slv++;
    }

    return ret;
}

// The brothers share damage, healing and state changes.
void ccBoss05::SendMessage(ccBoss05Brother* br, int msg)
{
#ifdef VERSION_JP
    short hp = br->HP;
    short mhp = br->GetMaxHP();
    short p0 = br->GetAffectParam(0);
    short atype = br->GetAffectType();
#else
    short hp;
    short mhp;
    short p0;
    short atype;

    hp = br->HP;
    mhp = br->GetMaxHP();
    p0 = br->GetAffectParam(0);
    atype = br->GetAffectType();
#endif
    switch (msg) {
    case 0:
        switch (atype) {
        case 1:
        case 3:
#ifndef VERSION_JP
            if (checkPartyAnnihilation() || compulsionGameOver) {
                break;
            }
#endif

            if (cheatHP) {
                hp -= (short)(p0 / 10);
                if (hp < mhp / 2) {
                    hp = mhp / 2;
                }

#ifndef VERSION_JP
                if (((ccBossParam*)br->personality)->PPcount >= 0) {
                    BossParamOf(this)->PPcount = ((ccBossParam*)br->personality)->PPcount;
                }

                if (((ccBossParam*)br->personality)->PPcount == 300) {
                    ccBoss05Brother* p = br == m_brotherP ? m_brotherM : m_brotherP;

                    effProtect(p, 0, 2);
                    ((ccBossParam*)p->personality)->PP = 0;
                    BossParamOf(p)->PPcount = 300;
                }

                BossParamOf(this)->PP = br->GetPP();
                if (br == m_brotherP) {
                    BossParamOf(m_brotherM)->PP = br->GetPP();
                }
                else {
                    BossParamOf(m_brotherP)->PP = br->GetPP();
                }
#endif
            }
            else {
                hp -= p0;
            }

            if (hp <= 0) {
                hp = 0;
                OffBossCamera();
#ifndef VERSION_JP
                ccClearSpcCondition();
                LockPlayer(0);
                m_brotherP->EraseCmndTarget();
#ifdef VERSION_US
                m_brotherM->EraseCmndTarget();
#else
                HideCommandTarget(m_brotherM);
#endif
                ccSqFade(0, 0, 30, 3);
#endif
                ChangeAction(BOSS_ACT_DEAD, 2, 4);
            }
            else if (affectType == 1) {
                ChangeAction((unsigned char)((ccSys->count & 1) ? 1 : 2), 0, 4);
            }

            HP = hp;
#ifdef VERSION_JP
            if (!CheckEpitaph()) {
                m_brother0->HP = hp;
                m_brother1->HP = hp;
            }
            break;
#else
            m_brotherP->HP = hp;
            m_brotherM->HP = hp;
            if (m_patMode) {
                break;
            }

            if (GetPP() < GetMaxPP() >> 1) {
                break;
            }

            SetPatternMode(1);
            break;
        case 7:
        case 9:
            ccEntryFlyFontNew(20, p0, m_brotherP->pos, this, 1.0f, 1.0f);
            ccEntryFlyFontNew(20, p0, m_brotherM->pos, this, 1.0f, 1.0f);
            hp += p0;
            if (hp > mhp) {
                hp = mhp;
            }

            HP = hp;
            m_brotherP->HP = hp;
            m_brotherM->HP = hp;
            break;
#endif
        case 13:
            ChangeAction(BOSS_ACT_DRAIN, 2, 4);
#ifndef VERSION_JP
            br->affectType = 0;
#endif
            cheatHP = 0;
#ifdef VERSION_JP
            SetTransparencyOf(this, 1.0f);
            HP = mhp / 10;
            maxHP = mhp / 10;
            BossParamOf(this)->PP = -1;
            BossParamOf(this)->PPcount = 0;
            break;
#else
            break;
        case 21: {
            short shp = 6000;

            m_brotherP->SetBaseParam(ccGetBossParam(4), &param);
            m_brotherM->SetBaseParam(ccGetBossParam(4), &param);
            HP = shp;
            maxHP = shp;
            BossParamOf(this)->PP = -1;
            BossParamOf(this)->PPcount = 0;
            BossParamOf(m_brotherP)->PP = -1;
            BossParamOf(m_brotherM)->PP = -1;
            ((ccBossParam*)m_brotherP->personality)->PPcount = 0;
            ((ccBossParam*)m_brotherM->personality)->PPcount = 0;
            m_brotherP->HP = shp;
            m_brotherM->HP = shp;
            m_brotherP->maxHP = shp;
            m_brotherM->maxHP = shp;
            break;
        }
#endif
        }
        break;
    case 1: {
        sceVu0FVECTOR hitOffset;
#ifndef VERSION_JP
        ccBoss05Brother* p;
#endif

        sceVu0CopyVector(hitOffset, br->bodyHit.offset);
#ifdef VERSION_JP
        ccBoss05Brother* p = br == m_brother0 ? m_brother1 : m_brother0;
#else
        if (br != m_brotherP) {
            p = m_brotherP;
        }
        else {
            p = m_brotherM;
        }
#endif

        p->m_bTransInvOffset = 1;
        sceVu0CopyVector(p->m_invOffset, hitOffset);
        break;
    }

#ifndef VERSION_JP
    case 5:
        if (m_brotherP->GetSendMsgFlag(msg) && m_brotherM->GetSendMsgFlag(msg)) {
            sceVu0FVECTOR vp;
            sceVu0FVECTOR cp;

            sceVu0CopyVector(m_prevPos, pos);
            sceVu0CopyVector(pos, targetPos);
            sceVu0CopyVector(vp, pos);
            CalcEffectCameraPos(vp, 1500.0f, cp);
            cp[2] += 100.0f;
            vp[2] += 200.0f;
            cameraSetPos(cp, 3);
            cameraSetView(vp, 3);
            m_brotherP->m_sendMsgFlag[msg] = 0;
            m_brotherM->m_sendMsgFlag[msg] = 0;
        }
        break;
    case 6:
        if (m_brotherP->GetSendMsgFlag(msg) && m_brotherM->GetSendMsgFlag(msg)) {
            changeCamera(2);
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
#ifdef VERSION_US
            m_brotherM->EntryCmndTarget();
#else
            ShowCommandTarget(m_brotherM);
            if (_g_bossEffManager) {
                _g_bossEffManager->OffCinemaMode();
            }
#endif
            ChangeNextPattern();
        }
        break;
    case 7:
        if (m_brotherP->GetSendMsgFlag(msg) && m_brotherM->GetSendMsgFlag(msg)) {
            int tbl[4] = { 0xC8, 0xD4, 0xE8, 0x108 };

            if (ccCheckTarget(targetChar) && !targetChar->condition.dead) {
                ccItemSkillRequest(m_brotherM, targetChar, tbl[abs(ccRand() & 3)], 0);
            }

            m_brotherP->m_sendMsgFlag[msg] = 0;
            m_brotherM->m_sendMsgFlag[msg] = 0;
        }
        break;
#endif
    case 2:
#ifdef VERSION_JP
        if (m_brother0->m_bWaveEnd && m_brother1->m_bWaveEnd) {
            UnlockPlayer();
            ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
            m_brother0->Order(0);
            m_brother1->Order(0);
        }
#else
        if (m_brotherP->GetSendMsgFlag(msg) && m_brotherM->GetSendMsgFlag(msg)) {
            UnlockPlayer();
            m_brotherP->EntryCmndTarget();
#ifdef VERSION_US
            m_brotherM->EntryCmndTarget();
#else
            ShowCommandTarget(m_brotherM);
#endif
            m_brotherP->m_sendMsgFlag[msg] = 0;
            m_brotherM->m_sendMsgFlag[msg] = 0;
            ChangeNextPattern();
        }
        break;
    case 4:
        if (m_brotherP->GetSendMsgFlag(msg) && m_brotherM->GetSendMsgFlag(msg)) {
            OnExit();
            m_brotherP->m_sendMsgFlag[msg] = 0;
            m_brotherM->m_sendMsgFlag[msg] = 0;
        }
        break;
    case 3:
        if (br == m_brotherP) {
            m_brotherM->EntryAffect(br, 5, 0, 0, 0);
        }
        else {
            m_brotherP->EntryAffect(br, 5, 0, 0, 0);
        }
#endif
        break;
    }
}

ccBoss05Brother::ccBoss05Brother()
{
#ifndef VERSION_JP
    m_parent = 0;
    memset(m_sendMsgFlag, 0, sizeof(m_sendMsgFlag));
#endif
}

ccBoss05Brother::~ccBoss05Brother()
{
    delete anmw;
#ifndef VERSION_JP
    anmw = 0;
#endif
    delete anm;
#ifndef VERSION_JP
    anm = 0;
#endif
}

// Boss-local offset. ID 1 is the minus brother.
void ccBoss05Brother::Init(ccBoss05* _master, float* offset, int id)
{
    ENTRYAFTERIMAGE_T* t;
#ifdef VERSION_JP
    SetBaseParam(ccGetBossParam(4), &param);
    actAnmTbl = Boss05SlaveAnmTbl;
#endif
    SetMaster(_master, id);
#ifdef VERSION_JP
    ((ccBoss05*)master)->TransPosB2W(pos, offset);
    sceVu0CopyVector(m_posB, offset);
    _master->TransPosB2W(pos, offset);
    OnBodyHit();
#else
    if (!id) {
        SetBaseParam(ccGetBossParam(40), &param);
    }
    else {
        SetBaseParam(ccGetBossParam(41), &param);
    }

    SetBrotherPos(this, offset);
    _master->TransPosB2W(pos, offset);

    if (id & 1) {
        actAnmTbl = boss05SlaveAnmTbl2;
    }
    else {
        actAnmTbl = boss05SlaveAnmTbl1;
    }
#endif

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);

#ifdef VERSION_PAL
    ccsc = ccStream::GetCCSAdrs("x51" LANGUAGE_SUFFIX);
#else
    ccsc = ccStream::GetCCSAdrs("x51");
#endif

    clump = 0;

    anm = new ccAnm;

    ChangeAction(BOSS_ACT_NEUTRAL, 0, 4);

    anmw = new ccAnm;
    anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);

#ifndef VERSION_JP
    m_effDead = 0;
    m_parent = _master;
#endif
    m_fRad = 0.0f;
    m_bWaveEnd = 0;
    m_bTransInvOffset = 0;
    m_moveSpdB = 0.0f;
    m_moveDircB = 0.0f;
#ifndef VERSION_JP
    m_effDead = 0;
    m_fRadSpd = 0.087266468f;
    m_fRadAccel = 0.17453294f;
    m_bTornadeGenFlag = 0;
#endif
    ZERO_VECTOR(m_moveVectorB);
    ZERO_VECTOR(m_dircB);
#ifndef VERSION_JP
    ZERO_VECTOR(m_tornadeStartPos);
#endif

    ccEntryCmnd(this);

    InitAfterImage(anm, 30);

    t = &m_ai;
    t->maxFrame = 30.0f;

#ifdef VERSION_JP
    t->color = 0xFFFF00;
#else
    t->color = -1;
#endif
    t->colorAlpha = 50.0f;
    t->colorSpd = 0.0f;
    t->transparency = 0.5f;
    t->transSpd = (t->transparency - 1.0f) / t->maxFrame;
}

// Move in boss-local space before converting to world coordinates.
void ccBoss05Brother::Move()
{
    float spdB;
    float moveDircB;
    sceVu0FMATRIX mat;
    ccBoss05* parent;
    float spd;
    spdB = m_moveSpdB;
    moveDircB = m_moveDircB;

    parent = (ccBoss05*)master;

    if (0.0f != spdB) {
#ifdef VERSION_PAL
        spdB *= 1.2f;
#endif
        m_posB[0] += spdB * sinf(moveDircB);
        m_posB[1] -= spdB * cosf(moveDircB);
    }
    sceVu0UnitMatrix(mat);
    sceVu0TransMatrix(mat, mat, m_moveVectorB);
    sceVu0ApplyMatrix(m_posB, mat, m_posB);

    parent->TransPosB2W(pos, m_posB);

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

#ifdef VERSION_JP
    bodyHit.SetHitSW(bodyHitSW);
    if (bodyHitSW) {
        sceVu0CopyVector(bodyHit.pos, pos);
        if (bodyHit.CollisionDetection()) {
            sceVu0AddVector(pos, pos, bodyHit.offset);
            sceVu0AddVector(posP, posP, bodyHit.offset);
            sceVu0CopyVector(bodyHit.pos, pos);
            ccBoss05* p = (ccBoss05*)master;
            p->SendMessage(this, 1);
        }
    }
#endif

    if (m_bTransInvOffset) {
        sceVu0SubVector(pos, pos, m_invOffset);
        sceVu0SubVector(posP, posP, m_invOffset);
        m_bTransInvOffset = 0;
    }
}

void ccBoss05Brother::Main()
{
    ccBoss::Main();
    condition.hold = 0;

#ifndef VERSION_JP
    if (m_parent->lockPlayer && ((ccBossParam*)personality)->PPcount > 0) {
        ((ccBossParam*)personality)->PPcount++;
    }
#endif
}

void ccBoss05Brother::Think()
{
    switch (actNum) {
    case BOSS_ACT_NEUTRAL:
        OnThinkNeutral();
        break;
#ifndef VERSION_JP
    case BOSS_ACT_EPITAPH:

        OnThinkEpitaph();
        break;
#endif
    case BOSS05_ACT_WAVE:

        OnThinkWave();
#ifndef VERSION_JP
        break;
    case BOSS05_ACT_TORNADE:

        OnThinkTornade();
        break;
    case BOSS_ACT_DEAD:

        OnThinkDead();
        break;
    case BOSS05_ACT_EPITAPH_WAVE:

        OnThinkEpitaphWave();
#endif
        break;
    }
}

// Orbit the boss at 1.2 degrees per frame on PAL and 1 elsewhere.
void ccBoss05Brother::OnThinkNeutral()
{
    float centerDirc;
    sceVu0FVECTOR vm;
    ccBoss05* parent;
    sceVu0FMATRIX mat;
    parent = (ccBoss05*)master;

    moveSpd = 0.0f;
    if (stop || condition.hold) {
#ifdef VERSION_JP
        return;
#else
        m_sendMsgFlag[3] = 1;
        m_parent->SendMessage(this, 3);
#endif
    }

#ifdef VERSION_JP
    sceVu0CopyVector(vm, parent->posP);
    centerDirc = ccGetDirc(posP, vm);

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, 0.017453292f);
    sceVu0ApplyMatrix(m_posB, mat, m_posB);
    m_posB[3] = 1.0f;
    ccSetDirc(&dirc[2], centerDirc, 0x100);
#else
    else {
        sceVu0CopyVector(vm, parent->posP);
        centerDirc = ccGetDirc(posP, vm);

        ccSetDirc(&dirc[2], centerDirc, 0x100);

        sceVu0UnitMatrix(mat);
#ifdef VERSION_PAL
        sceVu0RotMatrixZ(mat, mat, 1.2f * 3.1415927f / 180.0f);
#else
        sceVu0RotMatrixZ(mat, mat, 0.017453292f);
#endif
        sceVu0ApplyMatrix(m_posB, mat, m_posB);
        m_posB[3] = 1.0f;
    }
#endif
}

#ifndef VERSION_JP
void ccBoss05Brother::OnThinkEpitaph()
{
    float centerDirc;
    sceVu0FVECTOR vm;
    ccBoss05* parent;
    sceVu0FMATRIX mat;
    parent = (ccBoss05*)master;

    moveSpd = 0.0f;
    sceVu0CopyVector(vm, parent->posP);
    centerDirc = ccGetDirc(posP, vm);
    ccSetDirc(&dirc[2], centerDirc, 0x100);
    if (stop || condition.hold) {
        m_sendMsgFlag[3] = 1;
        m_parent->SendMessage(this, 3);
    }
    else {
        sceVu0UnitMatrix(mat);
#ifdef VERSION_PAL
        sceVu0RotMatrixZ(mat, mat, 1.2f * 3.1415927f / 180.0f);
#else
        sceVu0RotMatrixZ(mat, mat, 0.017453292f);
#endif
        sceVu0ApplyMatrix(m_posB, mat, m_posB);
        m_posB[3] = 1.0f;
    }
}

// Moves out, circles half a turn, casts the wave, returns
void ccBoss05Brother::OnThinkEpitaphWave()
{
    int aws;
    ccBoss05* parent;
    sceVu0FVECTOR mposP;
    sceVu0FMATRIX mat;
    float rad;
    float centerDircB;
    float centerDircI;
    float centerDistB;
    parent = (ccBoss05*)master;

    sceVu0CopyVector(mposP, parent->posP);

    centerDircB = ccGetDirc(posP, mposP);
    centerDircI = ccGetDirc(mposP, posP);
    centerDistB = ccGetDist(posP, mposP);

    sceVu0UnitMatrix(mat);

    switch (actProccess) {
    case 0:
        m_fRadius = 20.0f;
        m_fRad = 0.0f;
        sceVu0CopyVector(m_prevPosB, m_posB);
        anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);

        EraseCmndTarget();
        OffBodyHit();

        actProccess++;
        break;
    case 1:

        if (centerDistB > 500.0f) {
            m_moveSpdB = 0.0f;

            if (actCount++ == 30) {
                actProccess++;
                actCount = 0;
                sceVu0CopyVector(m_prevPosB, m_posB);
            }
        }
        else {
            m_moveDircB = centerDircI;
            m_moveSpdB = 50.0f;
        }

        break;
    case 2:

        if (actCount++ == 5) {
            actCount = 0;

            EntryAfterImage(&m_ai);
        }

        moveSpd = 0.0f;
#ifdef VERSION_PAL
        m_fRad += 1.2f * 0.087266468f;
#else
        m_fRad += 0.087266468f;
#endif
        rad = m_fRad;
        if (rad < -3.1415927f) {
            rad += 6.2831855f;
        }
        if (rad > 3.1415927f) {
            rad -= 6.2831855f;
        }
        if (m_fRad > 3.1415927f) {
            actProccess++;
            actCount = 0;
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF("ANM_ex5xact", 0), 0);
        }
        sceVu0RotMatrixZ(mat, mat, rad);
        sceVu0ApplyMatrix(m_posB, mat, m_prevPosB);

        break;
    case 3:

        if (anm->frameNow == 15) {
            ccSeOn3D(0xDF, pos);
        }
        else if (anm->frameNow == 35) {
            ccSeOn3D(0xE0, pos);
        }
        else if (anm->frameNow >= 40) {
            aws = anmw->AnimateForward();
            anmw->frameSpd = 0x200;
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            DrawParts(anmw, 0);

            if (anm->frameNow == 55) {
                ccBossSkillDamage(this, pos, 18);
            }
        }
        if (anmStatus && aws) {
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(actAnmTbl[12], 0), 0);
            actProccess++;
            actCount = 0;
        }
        break;
    case 4:

        if (actCount++ >= 15) {
            m_moveSpdB = 50.0f;
            m_moveDircB = centerDircB;

            if (centerDistB <= 300.0f) {
                m_bWaveEnd = 1;
                m_sendMsgFlag[2] = 1;
                m_parent->SendMessage(this, 2);
                actProccess++;
                actCount = 0;
                m_moveSpdB = 0.0f;

                EntryCmndTarget();
            }
        }
        break;
    }
}

static inline float& TornadeAngleOf(ccBoss05Brother* brother)
{
    return brother->m_fRad;
}

// Fades out and in, then spins around the boss ever faster
void ccBoss05Brother::OnThinkTornade()
{
    sceVu0FVECTOR mpP;
    float distB;
    float dircB;
    sceVu0CopyVector(mpP, m_parent->posP);
    distB = ccGetDist(posP, mpP);
    dircB = ccGetDirc(posP, mpP);

    dirc[2] = dircB;

    switch (actProccess) {
    case 0:

        if (actCount++ >= 15) {
            float t;

            if (actCount == 16) {
                ccSeOnNote(0x39, 0x37);
            }

            t = GetSetTransparency();
            t -= 0.033333335f;
            if (t <= 0.0f) {
                m_sendMsgFlag[5] = 1;
                m_parent->SendMessage(this, 5);

                t = 0.0f;

                actCount = 0;
                actProccess++;
            }
            SetTransparencyOf(this, t);

            m_fRad = 0.0f;
            m_fRadSpd = 0.008726646f;
            m_fRadAccel = 0.0034906587f;
            m_bTornadeGenFlag = 0;
        }
        break;
    case 1:

        if (actCount++ >= 15) {
            float t;
            if (actCount == 16) {
                ccSeOnNote(0x39, 0x37);
            }

            t = GetSetTransparency();
            t += 0.033333335f;

            if (t > 1.0f) {
                t = 1.0f;
                actCount = 0;
                actProccess++;
            }
            SetTransparencyOf(this, t);
        }

        break;
    case 2:

        if (actCount++ < 211) {
            sceVu0FMATRIX mat;
            float rad;

            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixZ(mat, mat, TornadeAngleOf(this));
            sceVu0ApplyMatrix(m_posB, mat, m_posB);

            rad = m_fRadSpd;
            if (rad < -3.1415927f) {
                rad += 6.2831855f;
            }
            else if (rad > 3.1415927f) {
                rad -= 6.2831855f;
            }
            m_fRad = rad;

            rad = m_fRadSpd;
            rad += m_fRadAccel;
            if (rad >= 0.7853982f) {
                rad = 0.7853982f;
            }
            if (actCount == 120 && !m_bTornadeGenFlag) {
                m_bTornadeGenFlag = 1;

                m_sendMsgFlag[7] = 1;
                m_parent->SendMessage(this, 7);
            }
            m_fRadSpd = rad;

            switch (actCount) {
            case 32:
            case 52:
            case 72:
            case 87:
            case 99:
            case 111:
            case 121:
            case 130:
            case 139:
            case 146:
            case 152:
            case 157:
            case 162:
            case 167:
            case 171:
            case 175:
            case 179:
            case 182:
            case 186:
            case 190:
            case 193:
            case 197:
            case 201:
            case 204:
            case 207:
            case 211:
                ccSeOnNote(0xA9, 0x37);
                break;
            }
        }
        else {
            actProccess++;
            m_sendMsgFlag[6] = 1;
            m_parent->SendMessage(this, 6);
        }
        break;
    }
}

// OnThinkEpitaphWave with afterimages and per-brother animations
#endif
void ccBoss05Brother::OnThinkWave()
{
    int aws;
    ccBoss05* parent;
    sceVu0FVECTOR mposP;
    sceVu0FMATRIX mat;
    float rad;
    float centerDircB;
    float centerDircI;
    float centerDistB;
    parent = (ccBoss05*)master;

    sceVu0CopyVector(mposP, parent->posP);

    centerDircB = ccGetDirc(posP, mposP);
    centerDircI = ccGetDirc(mposP, posP);
    centerDistB = ccGetDist(posP, mposP);

    sceVu0UnitMatrix(mat);

    switch (actProccess) {
    case 0:

        m_fRadius = 20.0f;
        m_fRad = 0.0f;
        sceVu0CopyVector(m_prevPosB, m_posB);
        anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);

        EraseCmndTarget();
        OffBodyHit();

        actProccess++;
        break;
    case 1:

        if (centerDistB > 500.0f) {
            m_moveSpdB = 0.0f;

            if (actCount++ == 30) {
                actProccess++;
                actCount = 0;
                sceVu0CopyVector(m_prevPosB, m_posB);

#ifndef VERSION_JP
                ccSeOn3DNote(0x39, pos, 0x37);
#endif
            }
        }
        else {
            m_moveDircB = centerDircI;
            m_moveSpdB = 50.0f;
        }

        break;
    case 2:

#ifdef VERSION_JP
        if (actCount++ == 5) {
            actCount = 0;
            EntryAfterImage(&m_ai);
        }
#else
        if (!(actCount++ & 3)) {
            EntryAfterImage(&m_ai);

            if (actCount == 1) {
                ccSeOn3D(0xE5, pos);
            }
        }
#endif
        moveSpd = 0.0f;
#ifdef VERSION_PAL
        m_fRad += 1.2f * 0.087266468f;
#else
        m_fRad += 0.087266468f;
#endif
        rad = m_fRad;
        if (rad < -3.1415927f) {
            rad += 6.2831855f;
        }
        if (rad > 3.1415927f) {
            rad -= 6.2831855f;
        }
        if (m_fRad > 3.1415927f) {
            actProccess++;
            actCount = 0;
#ifdef VERSION_JP
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF("ANM_ex52act2", 0), 0);
#else
            if (!CheckSlaveID()) {
                anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF("ANM_ex51act2", 0), 0);
            }
            else {
                anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF("ANM_ex52act2", 0), 0);
            }
#endif
        }
        sceVu0RotMatrixZ(mat, mat, rad);
        sceVu0ApplyMatrix(m_posB, mat, m_prevPosB);

        break;
    case 3:

#ifdef VERSION_JP
        if (actCount++ >= 40) {
            aws = anmw->AnimateForward();
            anmw->frameSpd = 0x200;
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            DrawParts(anmw, 0);

        }
#else
        if (anm->frameNow == 15) {
            ccSeOn3D(0xDF, pos);
        }
        else if (anm->frameNow == 35) {
            ccSeOn3D(0xE0, pos);
        }

        else if (anm->frameNow >= 40) {
            aws = anmw->AnimateForward();
            anmw->frameSpd = 0x200;
            anmw->SetMatrix_PosRotZYX(pos, dirc);
            DrawParts(anmw, 0);

            if (anm->frameNow == 55) {
                ccBossSkillDamage(this, pos, 18);
            }
        }
#endif
        if (anmStatus && aws) {
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(actAnmTbl[0], 0), 0);
            actProccess++;
            actCount = 0;
        }
        break;
    case 4:

        if (actCount++ >= 15) {
            m_moveSpdB = 50.0f;
            m_moveDircB = centerDircB;

#ifdef VERSION_JP
            if (centerDistB <= 100.0f) {
                m_bWaveEnd = 1;
                parent->SendMessage(this, 2);
#else
            if (centerDistB <= 300.0f) {
                m_bWaveEnd = 1;
                m_sendMsgFlag[2] = 1;
                m_parent->SendMessage(this, 2);
#endif
                actProccess++;
                actCount = 0;
                m_moveSpdB = 0.0f;

                EntryCmndTarget();
                OnBodyHit();
            }
        }
        break;
    }

    ccSetDirc(&dirc[2], m_moveDircB, 0x100);
}

#ifndef VERSION_JP
void ccBoss05Brother::OnThinkDead()
{
    switch (actProccess) {
    case 0:
        m_effDead = ccGetBossEffAdrs(ccBossEffDeadCreate(pos, pos, 0));

        ccDeleteCmnd(this);

        actProccess++;

        break;

    case 1:
        if (!IsBossEffValid(m_effDead)) {
            m_sendMsgFlag[4] = 1;
            m_parent->SendMessage(this, 4);

            OnExit();

            m_effDead = 0;

            actProccess++;
        }
        break;
    }
}

// Follows the boss's action change
#endif
void ccBoss05Brother::Order(int on)
{
    switch (on) {
    case 0:
#ifdef VERSION_JP
    case 21:
#else
    case 15:
#endif
        ChangeAction(BOSS_ACT_NEUTRAL, 1, 4);
        break;
    case 4:

        m_bWaveEnd = 0;
        anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);
        ChangeAction(BOSS05_ACT_WAVE, 3, 4);
        break;
    case 3:
    case 5:

#ifdef VERSION_JP
        ChangeAction(21, 3, 4);
#else
        ChangeAction(BOSS_ACT_STOP, 3, 4);
        break;
    case 14:

        ChangeAction(BOSS_ACT_DEAD, 3, 4);
        break;
    case 21:

        ChangeAction(BOSS05_ACT_TORNADE, 3, 4);
        break;
    case 12:

        ChangeAction(BOSS_ACT_EPITAPH, 3, 4);
        break;
    default:

        ChangeAction(on, 3, 4);
#endif
        break;
    }
}

// Report hits to the boss except holds (13) during the epitaph.
void ccBoss05Brother::Affect()
{
#ifdef VERSION_JP
    ccBoss05* p = (ccBoss05*)master;
    p->SendMessage(this, 0);
#else
    ccBoss05* p;

    if (affectType == 13) {
        if (!CheckEpitaph()) {
            m_sendMsgFlag[0] = 1;
            m_parent->SendMessage(this, 0);
        }
    }
    else {
        m_sendMsgFlag[0] = 1;
        m_parent->SendMessage(this, 0);
    }
#endif
    switch (affectType) {
    case 1:
    case 3:

#ifdef VERSION_JP
        ccEntryFlyFontNum(2, affectParam[0], pos, 1.4f, 1.5f, -20);
        ccHitMarkDisp(this, affectPerson);
#else
        switch (base->id) {
        case 40:
            if (ccSkillCheckType(affectParam[1]) == 0) {
                ccEffectElement* eff;
                sceVu0FVECTOR v;
                eff = effResistantShield(this, 0, -1);
                if (eff) {
                    sceVu0CopyVector(v, eff->m_scale);
                    v[0] *= 0.5f;
                    v[2] *= 1.3f;
                    sceVu0CopyVector(eff->m_scale, v);

                    sceVu0CopyVector(v, eff->m_offset);

                    v[2] += 200.0f;
                    sceVu0CopyVector(eff->m_offset, v);
                }
            }
            break;
        case 41:

            if (ccSkillCheckType(affectParam[1]) == 1) {
                ccEffectElement* eff;
                sceVu0FVECTOR v;
                eff = effResistantShield(this, 1, -1);
                if (eff) {
                    sceVu0CopyVector(v, eff->m_scale);
                    v[0] *= 0.5f;
                    v[2] *= 1.3f;
                    sceVu0CopyVector(eff->m_scale, v);

                    sceVu0CopyVector(v, eff->m_offset);

                    v[2] += 200.0f;
                    sceVu0CopyVector(eff->m_offset, v);
                }
            }
            break;
        }

        if (!checkPartyAnnihilation() && !compulsionGameOver) {
            ccEntryFlyFontNew(2, GetAffectParam(0), pos, this, 1.0f, 1.0f);

            ccHitMarkDisp(this, GetAffectPerson());
        }
#endif

        break;
    case 5:

        stop = 1;
        break;
    case 6:

        stop = 0;
#ifdef VERSION_JP
        break;
    case 13:
        cheatHP = 0;
        BossParamOf(this)->PPcount = 0;
        BossParamOf(this)->PP = -1;
#endif
        break;
    }
}

void ccBoss05Brother::OnExit()
{
    exit = 1;
    ccDeleteCmnd(this);
    OffBodyHit();
}
