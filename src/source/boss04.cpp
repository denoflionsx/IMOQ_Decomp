#define CCCHAR_BOSS_PARAM

#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "source/area.h"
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
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

static const float sPi = 3.1415927f;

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

    // Holds the current parameters while the blur fades out. The name is ours.
    void Disable()
    {
        m_enabled = 0;
        m_endScale = m_scale;
        m_endRot = m_rot;
        m_endAbgr = m_abgr;
    }
}; /* size 0x30 */

inline void SetBlurFunc(ccBossBlur* b, void (*f)(float*, float*, unsigned int*))
{
    b->m_func = f;
}

class ccEffect {
public:
    /* 0x00 */ char unk_00[0x60]; // not reconstructed yet
    /* 0x60 */ unsigned char distSW : 1;
    unsigned char dispSW : 1;
    unsigned char pauseSW : 1;
    unsigned char endFlag : 1;
}; /* size 0xc0 */

class ccBossEffManager {
public:
    int IsEnabledEffect(ccIBossEff* eff);
};

extern ccBossEffManager* _g_bossEffManager;

inline int IsBossEffEnabled(ccIBossEff* eff)
{
    return _g_bossEffManager->IsEnabledEffect(eff);
}

inline void SetPP(ccBossParam* p, short pp)
{
    p->PP = pp;
}

class EVENTAREAB0 : public EVENTAREA {
public:
    void SwitchLayer();
};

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

    void Set(int id);

    // Returns nonzero once the text animation has finished. The name is ours.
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

class PREDICTION_T {
public:
    /* 0x00 */ sceVu0FVECTOR camPos;
    /* 0x10 */ sceVu0FVECTOR camView;
    /* 0x20 */ char quakeSW;
    /* 0x24 */ float quakeOffset;
    /* 0x28 */ float transparency;
    /* 0x2C */ int actCount;
    /* 0x30 */ ccLayer* revLayer;
}; /* size 0x40 */
typedef char check_size_PREDICTION_T[sizeof(PREDICTION_T) == 0x40 ? 1 : -1];

// Draws the frame buffer mirrored.
class ccBufferReverce {
public:
    ccBufferReverce();
    void Init();
    void MakePacket();
}; /* size 0x1 */

class ccBoss04 : public ccBoss {
public:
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

    ccBoss04();
    ~ccBoss04();
    void Affect();
    void Think();
    int ExecPatternIndex(int* patTbl, int index);
    void OnThinkNeutral();
    void OnThinkDmg();
    void OnThinkWave();
    void OnThinkDrain();
    void OnThinkPrediction();
    void OnThinkDrainAtk();
    void OnThinkExecPrediction();
    int OnMeteoSworm();
    int OnIceBreak();
    int OnThunderStorm();
    int OnGroundQuake();
    void OnMagicCamera(ccChar* tp);
    void OnMagicCamera(float* vp, float* d, float* offset, short cameraID);
    void OffMagicCamera(int resetMode);
    void OnThinkBackDash();
    void OnThinkJump();
    void OnThinkWander();
    void OnThinkChase();
    void OnThinkEscape();
    void OnThinkTransfer();
    void OnThinkEpitaph();
    void OnThinkEpitaphWave();
    void OnThinkDashCenter();
    void OnThinkDead();
    void OnThinkSkill();
    void OnThinkMagic();
}; /* size 0x29580 */
typedef char check_size_ccBoss04[sizeof(ccBoss04) == 0x29580 ? 1 : -1];

void ccSeOnNote(int code, char note);
void ccEntryCmnd(ccChar* cmnd);
void ccBoss03BlurParamCB(float*, float*, unsigned int*);
int ccBossEffForceGeneratorCreate(float* pos, float* rot, float spd, float r, float h, int n, int life, int type);
int ccBossEffAutoSamonRingCreate(float* pos, float* dirc, float* param, int n);
int ccBossEffIceBreakCreate(float* pos, float scale);
ccEffect* effSkillStart(ccChar* ch, int id, int p0, int p1);
void ccItemSkillCompel(ccChar* cp, ccChar* tp, int id, int anm);
void ccBossEffWaveShockCreate(float* pos, float* dirc, float scale);
void ccBossEffMagicSquareCreate(float* pos, int type);
int ccBossEffRockTowerCreate(float* pos, int n);
int ccBossEffThunderStormCreate(float* pos, float r, int n);
int ccBossEffMeteoSwormCreate(float* pos, float* tpos, int n, float r, float h, float (*view)[4]);
ccIBossEff* ccGetBossEffAdrs(int id);

inline void OpenDrainMenu(ccMenuCtrl* m, int n)
{
    m->streamNum = 68;
    m->streamFlag = 1 << n;
    m->openReqNum = 0x104A;
    m->mode = 0;
    m->firstTime = 1;
}

static int boss04NormalActTbl[52] = { 2, 60, 4, 1, 2, 90, 17, 3, 10, 0, 2, 60, 1, 6, 1000, 3, 14, 3, 17, 10, 0, 2, 60, 4, 2, 60, 1, 3, 6, 1000, 10, 0, 2, 60, 17, 2, 90, 15, 2, 30, 6, 1000, 2, 90, 4, 2, 90, 1, 2, 120, 17, -1 };

static int boss04SuperActTbl[50] = { 2, 60, 16, 3, 17, 2, 30, 10, 0, 2, 90, 6, 1500, 4, 2, 60, 1, 2, 60, 14, 2, 60, 17, 10, 0, 2, 60, 17, 10, 0, 2, 60, 17, 2, 90, 15, 2, 30, 6, 1000, 2, 90, 4, 2, 90, 1, 2, 120, 17, -1 };

static int boss04EpitaphActTbl[31] = { 2, 60, 6, 1000, 3, 18, 2, 90, 4, 1, 3, 3, 10, 0, 2, 90, 17, 3, 18, 2, 90, 1, 3, 17, 3, 11, 151, 2, 60, 3, -1 };


// Shows prediction text id in front of the camera and plays its voice. The name is ours.
#ifdef NON_MATCHING
inline void PRED_TEXT::Set(int id)
{
    char* anmName[4] = { "ANM_ex41txt1", "ANM_ex41txt2", "ANM_ex41txt4", "ANM_ex41txt3" };
    float cpos[4];
    float crot[4];
    float ofs[4];
    float mat[4][4];
    float r;

    anmText.SetAnm(ccStream::GetCCSAdrs("x41"), anmName[id], 0);
    anmText.SetRenderState((CC_RENDER_STATE_TYPE)0, 0);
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
#else
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss04", lit1034_6AB148);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss04", lit1035_6AB158);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss04", lit1036_6AB168);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss04", lit1037_6AB178);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss04", lit1038_5EBE40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss04", lit1039_5EBE50);
#endif

static char* boss0xAnmTbl[26] = {
    "ANM_ex41nut", 0, 0, 0, "ANM_ex41act2", 0, 0, 0, 0, 0, 0, 0, "ANM_ex4xnut", "ANM_ex4xact1", "ANM_ex4xdea0", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static void ccThBoss04Delete(void* bs)
{
    delete (ccBoss04*)bs;
}

void ccThBoss04(ccTscb* tscb)
{
    ccBoss04* bs;

    tscb->name = "BOSS04";
    bs = new ccBoss04;
    tscb->func = ccThBoss04Delete;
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

#ifdef NON_MATCHING
// The inlined layer SetFrame call loads its float arguments in a different order.
ccBoss04::ccBoss04()
{
    int* tbl;

    m_eai.color = -1;
    m_eai.colorAlpha = 0.0f;
    m_eai.colorSpd = 0.0f;
    m_eai.maxFrame = 0.0f;
    m_eai.transparency = 0.0f;
    m_eai.transSpd = 0.0f;
    ZERO_VECTOR(m_eai.ss);
    ZERO_VECTOR(m_eai.es);
    m_eai.scaleTime = 0.0f;
    ZERO_VECTOR(m_predInfo.camPos);
    ZERO_VECTOR(m_predInfo.camView);
    m_predInfo.quakeSW = 0;
    m_predInfo.quakeOffset = 0.0f;
    m_predInfo.transparency = 1.0f;
    m_predInfo.actCount = 0;
    m_predInfo.revLayer = 0;

    SetBaseParam(ccGetBossParam(3), &param);
    actAnmTbl = boss0xAnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    CopyPosOf(pos, (ccChar*)plw.pw);
    CopyDircOf(dirc, (ccChar*)plw.pw);
    pos[1] -= 500.0f;
    pos[2] += 10.0f;
    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);
    ccsc = ccStream::GetCCSAdrs("x41");
    clump = 0;
    clumpx = 0;
    clumpw = 0;
    anm = new ccAnm;
    ChangeAction(0, 0, 4);
    anmw = new ccAnm;
    m_effMagic = 0;
    actSubCount = 0;
    actSubProccess = 0;
    ZERO_VECTOR(m_predInfo.camPos);
    ZERO_VECTOR(m_predInfo.camView);
    m_predInfo.quakeSW = 0;
    m_predInfo.quakeOffset = 0.0f;
    m_predInfo.transparency = 1.0f;
    m_predInfo.actCount = 0;
    m_predInfo.revLayer = 0;
    m_stageEffId = -1;
    m_effDead = 0;
    m_effMagic = 0;
    m_skillID = 0;
    m_effStart = 0;
    m_reservePred = 0;
    ccEntryCmnd(this);
    InitBossEffect(32);
    InitCenterPos();
    InitStageEffect();
    InitBossCamera(200.0f, 1500.0f);
    InitAfterImage(anm, 32);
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
    tbl = boss04NormalActTbl;
    SetPatternTbl(tbl);
    m_patMode = 0;
    if (!CheckEpitaph() && m_reservePred) {
        ExecPattern(15, 0, 0, 0);
    }
    else {
        m_reservePred = 0;
        patIndex = ExecPatternIndex(tbl, 0);
    }
}
#else
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss04", lit1150_6AB1E0);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss04", __ct__8ccBoss04Fv);
#endif

ccBoss04::~ccBoss04()
{
    delete anm;
    delete anmw;
}

void ccBoss04::Affect()
{
    int* tbl;

    if (affectType == 21 || (actForbid != 2 && !lockPlayer)) {
        ccBoss::Affect();
        switch (affectType) {
        case 21:
            maxHP = HP = 5000;
            break;
        case 1:
        case 3:
            if (m_patMode || GetPP() < GetMaxPP() >> 1) {
                break;
            }
            tbl = boss04SuperActTbl;
            SetPatternTbl(tbl);
            m_patMode = 1;
            if (!CheckEpitaph() && m_reservePred) {
                ExecPattern(15, 0, 0, 0);
            }
            else {
                m_reservePred = 0;
                patIndex = ExecPatternIndex(tbl, 0);
            }
            break;
        }
    }
}

void ccBoss04::Think()
{
    switch (actNum) {
    case 0:
        OnThinkNeutral();
        break;
    case 7:
        OnThinkDashCenter();
        break;
    case 1:
        OnThinkDmg();
        break;
    case 2:
        OnThinkDmg();
        break;
    case 5:
        OnThinkExecPrediction();
        break;
    case 4:
        OnThinkWave();
        break;
    case 3:
        OnThinkPrediction();
        break;
    case 6:
        OnThinkDrainAtk();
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
    case 21:
        OnThinkTransfer();
        break;
    case 22:
        OnThinkBackDash();
        break;
    case 23:
        OnThinkJump();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 18:
        OnThinkChase();
        break;
    case 24:
        OnThinkSkill();
        break;
    case 25:
        OnThinkMagic();
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}

int ccBoss04::ExecPatternIndex(int* patTbl, int index)
{
    int _index;
    int pattern;
    int af;
    ccChar* chTbl[3];
    int chNum;
    int i;

    _index = index;
    pattern = patTbl[index++];
    // The restart shares this otherwise unused flag's constant.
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
        ChangeAction(3, 3, 4);
        break;
    case 15:
        ChangeAction(5, 3, 4);
        m_reservePred = 0;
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
            int s[3] = { 0x9D, 0x9E, 0xA0 };

            s[abs(ccRand() % 3)];
            ChangeAction(24, 3, 4);
        }
        else {
            int id = patTbl[index++];

            ccItemSkillRequest(this, pattern == 9 ? targetChar : this, id, 1);
            ExecPattern(2, -2, 0, 0);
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
    case 16:
        ChangeAction(6, 3, 4);
        break;
    case 17:
        ChangeAction(22, 3, 4);
        break;
    case 18:
        ChangeAction(25, 3, 4);
        break;
    default:
        index = ccBoss::ExecPatternIndex(patTbl, _index);
        break;
    }
    return index;
}

void ccBoss04::OnThinkNeutral()
{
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

void ccBoss04::OnThinkDmg()
{
    if (CheckEpitaph()) {
        ChangeAction(12, 1, 4);
    }
    else {
        ChangeAction(0, 1, 4);
    }
    // FAKEMATCH: a provisional declaration alters MWCC's float argument order.
    struct zzSw_0 {
        int a;
    };
    struct zzSw_1 {
        int a;
    };
    SpdDown(0.0f, 5.0f);
}

void ccBoss04::OnThinkWave()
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
            // FAKEMATCH: a provisional declaration alters MWCC's float argument order.
            struct zzSw_0 {
                int a;
            };
            struct zzSw_1 {
                int a;
            };
            struct zzSw_2 {
                int a;
            };
            scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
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
        break;
    }
}

void ccBoss04::OnThinkDrain()
{
    int* tbl;

    cheatHP = 0;
    tbl = boss04EpitaphActTbl;
    SetPatternTbl(tbl);
    m_patMode = 2;
    if (!CheckEpitaph() && m_reservePred) {
        ExecPattern(15, 0, 0, 0);
    }
    else {
        m_reservePred = 0;
        patIndex = ExecPatternIndex(tbl, 0);
    }
    ChangeAction(12, 3, 4);
    moveSpd = 0.0f;
}

// Places the camera 1500 units out along d from p. The name is ours.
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

#ifdef NON_MATCHING
// Matches, but its "x41" literal is only shared with the constructor once that is C.
void ccBoss04::OnThinkPrediction()
{
    float cp[4];
    float vp[4];
    float vp3[4];
    float d3[4];
    float off3[4];
    int cnt;
    int i;

    cnt = actCount++;
    switch (actProccess) {
    case 0:
        if (cnt == 0) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ExecPattern(2, -1, 0, 0);
                break;
            }
            CalcTargetInfo();
            LockPlayer(0);
            EraseCmndTarget();
            sceVu0CopyVector(vp, pos);
            vp[2] = 300.0f;
            PredictionCamPos(cp, pos, targetDirc);
            changeCamera(3);
            cameraSetPos(cp, camID);
            cameraSetView(vp, camID);
        }
        else if (cnt >= 45) {
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            m_stageEffId = BeginStageEffect(0x64000000, 15, 15, 30000);
            m_predId = ccSys->count % 4;
            actCount = 0;
            actProccess++;
        }
        break;
    case 1:
        if (cnt >= 15) {
            ccEvVoiceStop();
            actProccess++;
        }
        break;
    case 2:
        m_predTxt.Set(m_predId);
        actProccess++;
        break;
    case 3:
        if (m_predTxt.Draw()) {
            ccChar* ch = SelectTarget(0, 999999.0f);

            if (ccCheckTarget(ch) && !ch->condition.dead) {
                targetChar = ch;
                CalcTargetInfo();
                sceVu0CopyVector(vp3, ch->pos);
                ZERO_VECTOR(d3);
                ZERO_VECTOR(off3);
                d3[2] = targetDirc;
                off3[0] = 1500.0f;
                off3[2] = 100.0f;
                vp3[2] += 200.0f;
                OnMagicCamera(vp3, d3, off3, 3);
            }
            actCount = 0;
            actProccess++;
        }
        break;
    case 4:
        if (cnt == 0) {
            int sk[4] = { 0xAB, 0xAA, 0xAD, 0xA9 };

            for (i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.memberChar[i];

                if (ccCheckTarget(ch) && !ch->condition.dead) {
                    ccItemSkillCompel(this, ch, sk[m_predId], 0);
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
            EntryCmndTarget();
            changeCamera(2);
            OffMagicCamera(0);
            ChangeNextPattern();
        }
        break;
    }
}
#else
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss04", lit1441_5EBEE0);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss04", OnThinkPrediction__8ccBoss04Fv);
#endif

void ccBoss04::OnThinkDrainAtk()
{
    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        CalcTargetInfo();
        LockPlayer(0);
        EraseCmndTarget();
        OpenDrainMenu(ccMenu, ccPartyManager.CheckMemberID(targetChar->base->id));
        actProccess++;
        break;
    case 1:
        if (ccMenu->CheckMenuType() == -1) {
            if (ccCheckTarget(targetChar) && !targetChar->condition.dead) {
                targetChar->EntryAffect(this, 13, 0, 0, 0);
            }
            UnlockPlayer();
            EntryCmndTarget();
            ChangeNextPattern();
        }
        break;
    }
}

void ccBoss04::OnThinkExecPrediction()
{
    float vp[4];
    float cp[4];
    float tp[4];
    float mat[4][4];
    float op[4];
    float r;
    int cnt;
    int done;

    cnt = actCount++;
    switch (actProccess) {
    case 0:
        if (cnt == 0) {
            targetChar = SelectTarget(0, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ExecPattern(2, -1, 0, 0);
                break;
            }
            CalcTargetInfo();
            EraseCmndTarget();
            LockPlayer(1);
            sceVu0CopyVector(vp, targetChar->pos);
            vp[2] += 200.0f;
            r = targetDirc;
            ZERO_VECTOR(op);
            op[0] = 2000.0f;
            op[2] = 50.0f;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixZ(mat, mat, -1.5707964f);
            sceVu0RotMatrixZ(mat, mat, r);
            sceVu0ApplyMatrix(op, mat, op);
            ccTransPosW2P(tp, targetPos);
            sceVu0AddVector(cp, tp, op);
            ccTransPosP2W(cp, cp);
            if (m_predId != 3) {
                changeCamera(3);
                cameraSetPos(cp, camID);
                cameraSetView(vp, camID);
            }
            else {
                bossCam->SetMode(5, 0.0f, 0, 0);
                bossCam->SetFreeCamPosView(cp, vp);
            }
        }
        else if (cnt == 30) {
            anm->SetAnm(ccsc, "ANM_ex41act1", 0);
            actSubCount = 0;
            actCount = 0;
            actProccess++;
        }
        break;
    case 1:
        if (anmStatus) {
            actProccess++;
            if (m_predId != 1) {
                ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
                m_stageEffId = BeginStageEffect(0x64000000, 15, 15, 0x7FFF);
            }
            actSubProccess = 0;
            actSubCount = 0;
            ZERO_VECTOR(m_predInfo.camPos);
            ZERO_VECTOR(m_predInfo.camView);
            m_predInfo.quakeSW = 0;
            m_predInfo.quakeOffset = 0.0f;
            m_predInfo.transparency = 1.0f;
            m_predInfo.actCount = 0;
            m_predInfo.revLayer = 0;
            m_predInfo.transparency = 1.0f;
        }
        else {
            switch (actSubCount++) {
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
        done = 0;
        switch (m_predId) {
        case 0:
            done = OnMeteoSworm();
            break;
        case 1:
            done = OnIceBreak();
            break;
        case 2:
            done = OnThunderStorm();
            break;
        case 3:
            done = OnGroundQuake();
            break;
        }
        if (done) {
            actProccess++;
            if (m_stageEffId >= 0) {
                EndStageEffect(m_stageEffId, 0x64000000, 15);
            }
            m_stageEffId = -1;
        }
        break;
    case 3:
        r = m_predInfo.transparency;
        r += 0.06666667f;
        if (r >= 1.0f) {
            r = 1.0f;
            if (m_predId != 3) {
                changeCamera(2);
            }
            else {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            UnlockPlayer();
            EntryCmndTarget();
            ChangeNextPattern();
        }
        setTransparency = transparency = r;
        m_predInfo.transparency = r;
        break;
    }
}

int ccBoss04::OnMeteoSworm()
{
    float cp[4];
    float tp[4];
    float cpos[4];
    float cview[4];

    if (actSubProccess) {
        cameraSetView(m_predInfo.camView, 3);
    }
    switch (actSubProccess) {
    case 0:
        if (actSubCount++ == 0) {
            ccBossEffMagicSquareCreate(pos, 2);
            OffDraw();
        }
        if (actSubCount >= 30) {
            CalcEffectCameraPos(targetPos, -1000.0f, cp);
            sceVu0CopyVector(tp, targetPos);
            cp[2] = 3000.0f;
            OnMagicCamera((ccChar*)0);
            cameraGetPos(cpos, camID);
            cpos[2] += 100.0f;
            cameraGetView(cview, camID);
            cview[2] += 200.0f;
            cameraSetPos(cpos, camID);
            cameraSetView(cview, camID);
            // FAKEMATCH: a provisional declaration alters MWCC's float argument order.
            struct zzSw_0 {
                int a;
            };
            m_effMagic = ccGetBossEffAdrs(ccBossEffMeteoSwormCreate(cp, tp, 50, 500.0f, 50.0f, &m_predInfo.camView));
            actSubProccess++;
        }
        break;
    case 1:
        if (!m_effMagic->m_bEnabled) {
            ccBossSkillDamage(this, pos, 14);
            OffMagicCamera(0);
            OnDraw();
            return 1;
        }
        break;
    }
    return 0;
}

int ccBoss04::OnIceBreak()
{
    float rot[4];
    float p[4];
    float d[4];
    float r[4];
    float t[4];
    float q[4];
    float spd;
    float rad;
    int n;
    int life;
    int i;
    int none;
    ccLayer* l;

    switch (actSubProccess) {
    case 0:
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
        ccBossEffMagicSquareCreate(pos, 0);
        ccSeOn3D(0xE1, pos);
        actSubProccess++;
        break;
    case 1:
        if (actSubCount++ == 30) {
            sceVu0CopyVector(p, targetPos);
            p[2] = 1000.0f;
            ZERO_VECTOR(rot);
            rot[0] = 1.5707964f;
            rot[3] = 1.0f;
            spd = 10.0f;
            rad = 200.0f;
            n = 8;
            life = 100;
            for (i = 0; i < 3; i++) {
                ccChar* ch = ccPartyManager.memberChar[i];

                if (ccCheckTarget(ch) && !ch->condition.dead) {
                    sceVu0CopyVector(p, ch->pos);
                    p[2] = 1000.0f;
                    m_effMagic = ccGetBossEffAdrs(ccBossEffForceGeneratorCreate(p, rot, spd, rad, rad, n, life, 8));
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
            sceVu0CopyVector(t, targetPos);
            ZERO_VECTOR(d);
            d[2] = targetDirc;
            r[0] = 0.0f;
            r[1] = 0.33333334f;
            r[2] = 10.0f;
            m_effMagic = ccGetBossEffAdrs(ccBossEffAutoSamonRingCreate(t, d, r, 35));
            actSubCount = 0;
            actSubProccess++;
        }
        break;
    case 3:
        if (!m_effMagic->m_bEnabled) {
            none = 1;
            for (int j = 0; j < 3; j++) {
                ccChar* ch = ccPartyManager.memberChar[j];

                if (ccCheckTarget(ch)) {
                    sceVu0CopyVector(q, ch->pos);
                    m_effMagic = ccGetBossEffAdrs(ccBossEffIceBreakCreate(q, 2.0f));
                    none = 0;
                }
            }
            if (none) {
                m_effMagic = ccGetBossEffAdrs(ccBossEffIceBreakCreate(targetPos, 2.0f));
            }
            l = new ccLayer(1, sysLayer.view);
            // FAKEMATCH: a provisional declaration alters MWCC's float argument order.
            struct zzSw_0 {
                int a;
            };
            l->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
            m_predInfo.revLayer = l;
            m_br = new ccBufferReverce;
            OffDraw();
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            EndStageEffect(m_stageEffId, 0x64000000, 15);
            ccSeOn(0xE4);
            actSubProccess++;
        }
        break;
    case 4:
        actSubCount++;
        if (!m_effMagic->m_bEnabled) {
            OnDraw();
            EntryCmndTarget();
            UnlockPlayer();
            m_effMagic = 0;
            ccBossSkillDamage(this, targetPos, 2);
            delete m_br;
            delete m_predInfo.revLayer;
            ccSeOn3DNote(0x42, pos, 0x34);
            ccSeOn3D(0x41, pos);
            ccSeOn3D(0x38, pos);
            ChangeNextPattern();
        }
        else {
            ccLayer::active = m_predInfo.revLayer;
            m_br->MakePacket();
        }
        break;
    }
    return 0;
}

int ccBoss04::OnThunderStorm()
{
    int id;
    float tpos[4];
    float vp[4];
    float d[4];
    float offset[4];

    sceVu0CopyVector(tpos, targetPos);
    switch (actSubProccess) {
    case 0:
        if (actSubCount++ == 0) {
            ccBossEffMagicSquareCreate(pos, 1);
        }
        else if (actSubCount == 30) {
            tpos[2] = 1000.0f;
            id = ccBossEffThunderStormCreate(targetPos, 200.0f, 16);
            m_effMagic = ccGetBossEffAdrs(id);
            actSubProccess++;
            actSubCount = 0;
            // The explicit this-> sets MWCC's float-argument order for EntryFlash.
            this->OffDraw();
            scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            sceVu0CopyVector(vp, targetPos);
            sceVu0CopyVector(d, dirc);
            ZERO_VECTOR(offset);
            offset[0] = 1500.0f;
            offset[2] = 100.0f;
            vp[2] += 200.0f;
            OnMagicCamera(vp, d, offset, 3);
        }
        break;
    case 1:
        if (!m_effMagic->m_bEnabled) {
            ccBossSkillDamage(this, pos, 17);
            OnDraw();
            OffMagicCamera(0);
            return 1;
        }
        break;
    }
    return 0;
}

int ccBoss04::OnGroundQuake()
{
    float t[4];
    float cp[4];
    float vp[4];
    float d[4];
    float offset[4];
    float q[4];
    float tp[4];
    float mat[4][4];
    float op[4];
    float r;

    sceVu0CopyVector(t, targetPos);
    switch (actSubProccess) {
    case 0:
        m_effMagic = ccGetBossEffAdrs(ccBossEffRockTowerCreate(t, 128));
        OffDraw();
        sceVu0CopyVector(vp, targetPos);
        ZERO_VECTOR(d);
        d[2] = targetDirc;
        ZERO_VECTOR(offset);
        offset[0] = 1000.0f;
        offset[2] = 100.0f;
        vp[2] = 0.0f;
        r = centerDirc;
        ZERO_VECTOR(op);
        op[0] = 1000.0f;
        op[2] = 500.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0RotMatrixZ(mat, mat, r);
        sceVu0ApplyMatrix(op, mat, op);
        ccTransPosW2P(tp, targetPos);
        sceVu0AddVector(cp, tp, op);
        ccTransPosP2W(cp, cp);
        bossCam->SetFreeCamPosView(cp, vp);
        actSubProccess++;
        actSubCount = 0;
        break;
    case 1:
        ZERO_VECTOR(q);
        q[1] = 35.0f;
        q[0] = 35.0f;
        bossCam->QuakeCam(q);
        if (!m_effMagic->m_bEnabled) {
            OnDraw();
            ccBossSkillDamage(this, pos, 16);
            return 1;
        }
        break;
    }
    return 0;
}

void ccBoss04::OnMagicCamera(ccChar* tp)
{
    float cp[4];
    float tpos[4];
    float vp[4];

    if (!tp) {
        tp = targetChar;
    }
    changeCamera(3);
    if (tp == targetChar || !ccCheckTarget(tp)) {
        sceVu0CopyVector(tpos, targetPos);
    }
    else {
        sceVu0CopyVector(tpos, tp->pos);
    }
    sceVu0CopyVector(vp, tpos);
    vp[2] += 200.0f;
    CalcEffectCameraPos(tpos, 1500.0f, cp);
    cameraSetPos(cp, 3);
    cameraSetView(vp, 3);
    ZERO_VECTOR(m_predInfo.camPos);
    ZERO_VECTOR(m_predInfo.camView);
    m_predInfo.quakeSW = 0;
    m_predInfo.quakeOffset = 0.0f;
    m_predInfo.transparency = 1.0f;
    m_predInfo.actCount = 0;
    m_predInfo.revLayer = 0;
    sceVu0CopyVector(m_predInfo.camPos, cp);
    sceVu0CopyVector(m_predInfo.camView, tpos);
}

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

void ccBoss04::OnThinkBackDash()
{
    float rot[4];
    float rot2[4];
    float spd[4];

    if (actCount++ == 0) {
        EraseCmndTarget();
        SpdUp(150.0f, 150.0f);
        if (!IsValidArea(posP)) {
            cameraGetRot(rot, camID);
            moveDirc = 3.1415927f + rot[2];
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
            moveDirc = centerDirc;
        }
        if (actCount % 10 == 0) {
            cameraGetRot(rot2, camID);
            if (actProccess) {
                moveDirc = 1.0471976f + rot2[2];
            }
            else {
                moveDirc = rot2[2] - 1.0471976f;
            }
            actProccess ^= 1;
            if (moveDirc < -3.1415927f) {
                moveDirc += 6.2831855f;
            }
            else if (moveDirc > 3.1415927f) {
                moveDirc -= 6.2831855f;
            }
            ClearVector(spd);
            spd[0] = 3.0f * cosf(moveDirc);
            spd[1] = 3.0f * sinf(moveDirc);
            effSmoke(pos, spd, 8.0f, 60, 0x72, 0x200, 0x20);
        }
        if (actCount > 30) {
            EntryCmndTarget();
            moveSpd = 0.0f;
            ClearVector(moveVector);
            ChangeNextPattern();
        }
    }
}

void ccBoss04::OnThinkJump()
{
}

void ccBoss04::OnThinkWander()
{
    ChangeNextPattern();
}

void ccBoss04::OnThinkChase()
{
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
        EraseCmndTarget();
        ccSeOnNote(0x39, 0x37);
        moveDirc = targetDirc;
        moveSpd = 100.0f;
        actProccess++;
        break;
    case 1:
        cnt = actCount++;
        if (targetDist < 200.0f || cnt > 150) {
            EntryCmndTarget();
            ChangeNextPattern();
            return;
        }
        if (!IsValidArea(posP)) {
            EntryCmndTarget();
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
    dirc[2] = moveDirc;
}

void ccBoss04::OnThinkEscape()
{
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
        if (actCount >= 30 && !IsValidArea(posP)) {
            ExecPattern(6, 1500, 0, 0);
            return;
        }
        if (stop || condition.hold) {
            moveSpd = 0.0f;
        }
        break;
    }
    ccSetDirc(&dirc[2], moveDirc, 0x100);
}

void ccBoss04::OnThinkTransfer()
{
    switch (actProccess) {
    case 0:
        LockPlayer(0);
        EraseCmndTarget();
        m_transparency = 1.0f;
        m_rotZ = 0.0f;
        actProccess++;
        break;
    case 1: {
        float t;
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
            t.colorAlpha = 0.0f;
            t.colorSpd = 0.0f;
            t.maxFrame = 0.0f;
            t.transparency = 0.0f;
            t.transSpd = 0.0f;
            ZERO_VECTOR(t.ss);
            ZERO_VECTOR(t.es);
            t.scaleTime = 0.0f;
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
        float offset[4];
        float mat[4][4];

        ClearVector(offset);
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
        float d[4];

        ZERO_VECTOR(d);
        d[0] = 1.5707964f;
        d[3] = -1.0f;
        v = 16.666666f;
        genR = outR = 1000.0f;
        num = 16;
        life = 120;
        type = 5;
        ccBossEffForceGeneratorCreate(pos, d, v, genR, outR, num, life, type);
        actCount = 0;
        actProccess++;
        break;
    }
    case 4: {
        float rot;
        float p[4];

        rot = m_transparency;
        rot += 0.016666668f;
        if (rot > 1.0f) {
            rot = 1.0f;
        }
        m_transparency = rot;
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
            ClearVector(moveVector);
            posP[2] = 0.0f;
            actProccess++;
        }
        if (actCount++ == 10) {
            ENTRYAFTERIMAGE_T t;

            t.color = -1;
            t.colorAlpha = 0.0f;
            t.colorSpd = 0.0f;
            t.maxFrame = 0.0f;
            t.transparency = 0.0f;
            t.transSpd = 0.0f;
            ClearVector(t.ss);
            ClearVector(t.es);
            t.scaleTime = 0.0f;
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
        EntryCmndTarget();
        ChangeAction(0, 3, 4);
        break;
    }
    setTransparency = transparency = m_transparency;
    dirc[2] = m_rotZ;
}

void ccBoss04::OnThinkEpitaph()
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

void ccBoss04::OnThinkEpitaphWave()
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
            scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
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
        break;
    }
}

void ccBoss04::OnThinkDashCenter()
{
    float p[4];

    SpdUp(50.0f, 50.0f);
    switch (actProccess) {
    case 0:
        EraseCmndTarget();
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
        sceVu0CopyVector(p, dashPos);
        ccTransPosW2P(p, p);
        moveDirc = ccGetDirc(posP, p);
        if (ccGetDist(posP, p) < 200.0f) {
            actProccess++;
        }
        dirc[2] = moveDirc;
        actCount++;
        break;
    case 2:
        EntryCmndTarget();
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
    float vp[4];
    float d[4];
    float offset[4];
    float h;

    ccSetDirc(&dirc[2], targetDirc, 0x100);
    switch (actProccess) {
    case 0:
        targetChar = SelectTarget(0, 999999.0f);
        if (!ccCheckTarget(targetChar)) {
            ExecPattern(2, -1, 0, 0);
            break;
        }
        h = 200.0f;
        sceVu0CopyVector(vp, targetPos);
        vp[2] = h;
        ClearVector(d);
        d[2] = targetDirc;
        ClearVector(offset);
        offset[0] = 1000.0f;
        OnMagicCamera(vp, d, offset, 3);
        {
            int tbl[3] = { 0x9D, 0x9E, 0xA0 };

            m_skillID = tbl[abs(ccRand() % 3)];
        }
        m_effStart = effSkillStart(this, m_skillID, 0, 0);
        EraseCmndTarget();
        LockPlayer(1);
        actProccess++;
        break;
    case 1:
        if (m_effStart && m_effStart->endFlag) {
            m_effStart = 0;
        }
        if (actCount++ >= 30 && !m_effStart) {
            EntryCmndTarget();
            ccItemSkillCompel(this, targetChar, m_skillID, 0);
            EraseCmndTarget();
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
            EntryCmndTarget();
            changeCamera(2);
            ChangeNextPattern();
        }
        break;
    }
}

void ccBoss04::OnThinkMagic()
{
    int cnt;
    float vp[4];
    float d[4];
    float offset[4];
    int wt;
    float h;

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
        EraseCmndTarget();
        h = 200.0f;
        sceVu0CopyVector(vp, targetPos);
        vp[2] = h;
        ClearVector(d);
        d[2] = targetDirc;
        ClearVector(offset);
        offset[0] = 1000.0f;
        OnMagicCamera(vp, d, offset, 3);
        actProccess++;
        break;
    case 1:
        if (cnt == 60) {
            int tbl[4] = { 0xE3, 0xDB, 0xCB, 0x103 };

            m_skillID = tbl[abs(ccSys->count % 4)];
            ccItemSkillRequest(this, targetChar, m_skillID, 1);
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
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
    case 3:
        if (cnt == 15) {
            EntryCmndTarget();
            UnlockPlayer();
            changeCamera(2);
            ((EVENTAREAB0*)worldman->eventmap)->SwitchLayer();
            ChangeNextPattern();
        }
        break;
    }
}

