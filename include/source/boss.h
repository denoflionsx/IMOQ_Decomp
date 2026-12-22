#line 2 "D:\\usr\\RpgUS\\prog\\source\\boss.h"
#ifndef BOSS_H
#define BOSS_H

#include "source/common.h"
#include "source/vector.h"
#include "system/libccs2.h"
#include "system/syslayer.h"

class ccSkillParam;

class ccBossAfterImageManager;
class ccBossCam;
class ccClump;
class ccIBossEff;
class ccScFade;

// Action labels from Act_List and the PAL debug display.
#define BOSS_ACT_NEUTRAL 0
#define BOSS_ACT_DMG0 1
#define BOSS_ACT_DMG1 2
#define BOSS_ACT_ATK0 3
#define BOSS_ACT_ATK1 4
#define BOSS_ACT_ATK2 5
#define BOSS_ACT_ATK3 6
#define BOSS_ACT_MOV0 7
#define BOSS_ACT_MOV1 8
#define BOSS_ACT_MOV2 9
#define BOSS_ACT_MOV3 10
#define BOSS_ACT_DRAIN 11
#define BOSS_ACT_EPITAPH 12
#define BOSS_ACT_EPITAPH_ATK 13
#define BOSS_ACT_DEAD 14
#define BOSS_ACT_STOP 15
#define BOSS_ACT_ESCAPE 16
#define BOSS_ACT_RETURN 17
#define BOSS_ACT_CHASE 18

typedef void (*ccBossBlurFunc)(float*, float*, unsigned int*);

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
    /* 0x2C */ ccBossBlurFunc m_func;

    ccBossBlur()
    {
        m_defLayer = new ccLayer;
        m_defLayer->Init(200, sysLayer.view);
        SetLayer(m_defLayer);
        m_bs = new ccBufferSampling;
        m_scale = 1.01f;
        m_rot = 0.0f;
        m_abgr = 0x40808080;
        m_func = 0;
        m_enabled = 0;
        m_endScale = m_scale;
        m_endRot = m_rot;
        m_endAbgr = m_abgr;
    }

    void SetLayer(ccLayer* l)
    {
        if (!l) {
            m_setLayer = m_defLayer;
        }
        else {
            m_setLayer = l;
        }
    }

    ~ccBossBlur()
    {
        delete m_defLayer;
        delete m_bs;
    }

    void Main();
    void Enable()
    {
        m_enabled = 1;
        m_exit = 0;
    }

    // Fades out from the current parameters
    void Disable()
    {
        m_enabled = 0;
        m_endScale = m_scale;
        m_endRot = m_rot;
        m_endAbgr = m_abgr;
    }

    void SetFunc(ccBossBlurFunc func)
    {
        m_func = func;
    }

    void SetAbgr(unsigned int abgr)
    {
        m_abgr = abgr;
    }

    unsigned int GetAbgr()
    {
        return m_abgr;
    }

    void SetScale(float scale)
    {
        m_scale = scale;
    }

    void SetRot(float rot)
    {
        m_rot = rot;
    }
}; /* size 0x30 */
typedef char check_size_ccBossBlur[sizeof(ccBossBlur) == 0x30 ? 1 : -1];

class ccBossParam {
public:
    /* 0x00 */ ccCharParamElement real;
    /* 0x20 */ ccCharParamElement temp;
    /* 0x40 */ ccCharParamElement time;
    /* 0x60 */ signed short PP;
    /* 0x62 */ signed short PPcount;
    /* 0x64 */ signed short PPrestore;

    void SetPP(short pp)
    {
        PP = pp;
    }
}; /* size 0x66 */
typedef char check_size_ccBossParam[sizeof(ccBossParam) == 0x66 ? 1 : -1];

class ENTRYAFTERIMAGE_T {
public:
    /* 0x00 */ unsigned int color;
    /* 0x04 */ float colorAlpha;
    /* 0x08 */ float colorSpd;
    /* 0x0C */ float maxFrame;
    /* 0x10 */ float transparency;
    /* 0x14 */ float transSpd;
    /* 0x20 */ sceVu0FVECTOR ss;
    /* 0x30 */ sceVu0FVECTOR es;
    /* 0x40 */ float scaleTime;

    ENTRYAFTERIMAGE_T()
    {
        color = -1;
        colorAlpha = 0.0f;
        colorSpd = 0.0f;
        maxFrame = 0.0f;
        transparency = 0.0f;
        transSpd = 0.0f;
        sceVu0UnitVector(ss);
        sceVu0UnitVector(es);
        scaleTime = 0.0f;
    }
}; /* size 0x50 */
typedef char check_size_ENTRYAFTERIMAGE_T[sizeof(ENTRYAFTERIMAGE_T) == 0x50 ? 1 : -1];

typedef void (*ccPreDrawCB)(ccAnm*);

class ccBossAfterImageEx : public ccCoord {
public:
    /* 0x90 */ ccBossAfterImageManager* m_mngr;
    /* 0xA0 */ ccAnm m_anm;
    /* 0x1B0 */ sceVu0FVECTOR m_pos;
    /* 0x1C0 */ sceVu0FVECTOR m_dirc;
    /* 0x1D0 */ sceVu0FVECTOR m_scale;
    /* 0x1E0 */ ENTRYAFTERIMAGE_T m_eai;
    /* 0x230 */ int m_bDrawing;
    /* 0x240 */ sceVu0FMATRIX dbg_mat;
#ifndef VERSION_JP
    /* 0x280 */ ccPreDrawCB m_preDrawCB;
#endif

    ccBossAfterImageEx();
    ~ccBossAfterImageEx();

    void SetManager(ccBossAfterImageManager* m)
    {
        m_mngr = m;
    }

    void Init(ccAnm* l_anm, float* p, float* d, ENTRYAFTERIMAGE_T* eai, unsigned int sw);
    void Release();
    int Draw();
}; /* size 0x290, JP 0x280 */
#ifdef VERSION_JP
typedef char check_size_ccBossAfterImageEx[sizeof(ccBossAfterImageEx) == 0x280 ? 1 : -1];
#else
typedef char check_size_ccBossAfterImageEx[sizeof(ccBossAfterImageEx) == 0x290 ? 1 : -1];
#endif

class ccBossAfterImageManager {
public:
    /* 0x00 */ ccBossAfterImageEx afterImgs[256];
    /* 0x29000, JP 0x28000 */ sceVu0FVECTOR pos;
    /* 0x29010, JP 0x28010 */ sceVu0FVECTOR dirc;
    /* 0x29020, JP 0x28020 */ int maxAfterImgs;
    /* 0x29024, JP 0x28024 */ int bInitialized;
    /* 0x29028, JP 0x28028 */ int blendType;
    /* 0x29030, JP 0x28030 */ sceVu0FVECTOR m_shadowVector;
    /* 0x29040, JP 0x28040 */ float m_shadowLength;
#ifndef VERSION_JP
    /* 0x29044 */ ccPreDrawCB m_setPreDrawCB;
#endif

    ccBossAfterImageManager();
    virtual ~ccBossAfterImageManager();
    ccBossAfterImageEx* EntryAfterImageAnm(ccAnm* a, ENTRYAFTERIMAGE_T* eai, float* p, float* d);
    void Release();
    int GetMaxAfterImgs()
    {
        return maxAfterImgs;
    }

    void Draw()
    {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        int i;
#endif
        int n;
        ccBossAfterImageEx* ai;
#if defined(VERSION_US) || defined(VERSION_JP)
        int i;
#endif

        if (bInitialized) {
            n = maxAfterImgs;
            ai = afterImgs;
            for (i = 0; i < n; ai++, i++) {
                if (ai->m_bDrawing) {
                    ai->Draw();
                }
            }
        }
    }
}; /* size 0x29050, JP 0x28050 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_ccBossAfterImageManager[sizeof(ccBossAfterImageManager) == 0x28050 ? 1 : -1];
#else
typedef char check_size_ccBossAfterImageManager[sizeof(ccBossAfterImageManager) == 0x29050 ? 1 : -1];
#endif
#endif

class ccBossParamData {
public:
    /* 0x00 */ ccCharBaseParam base;
    /* 0x24 */ signed short maxHP;
    /* 0x26 */ signed short maxSP;
    /* 0x28 */ ccCharParamElement elm;
    /* 0x48 */ ccBattleEffect beff;
    /* 0x52 */ signed short maxPP;
    /* 0x54 */ signed short pDefPP;
    /* 0x56 */ signed short mDefPP;
    /* 0x58 */ int item[3];
#ifdef VERSION_JP
    /* 0x64 */ signed short itemRate;
#else
    /* 0x64 */ signed short Exdefense;
#endif
}; /* size 0x68 */
typedef char check_size_ccBossParamData[sizeof(ccBossParamData) == 0x68 ? 1 : -1];

ccBossParamData* ccGetBossParam(int i);

class ccBoss : public ccChar {
public:
    /* 0xE0 */ ccBossParam param;
    /* 0x148 */ ccBossBlur* bossBlur;
    /* 0x14C */ ccBossCam* bossCam;
    /* 0x150 */ int bossCamSW;
    /* 0x154 */ ccStream* ccscEff;
    /* 0x160 */ sceVu0FVECTOR targetPos;
#ifndef VERSION_JP
    /* 0x170 */ sceVu0FVECTOR targetPosP;
#endif
    /* 0x180, JP 0x170 */ float targetDist;
    /* 0x184, JP 0x174 */ float targetDirc;
    /* 0x188, JP 0x178 */ float moveSpd;
    /* 0x18C, JP 0x17C */ float moveDirc;
    /* 0x190, JP 0x180 */ sceVu0FVECTOR moveVector;
    /* 0x1A0, JP 0x190 */ signed short stopCount;
    /* 0x1A2, JP 0x192 */ signed short actNum;
    /* 0x1A4, JP 0x194 */ signed short actProccess;
    /* 0x1A6, JP 0x196 */ signed short actCount;
    /* 0x1A8, JP 0x198 */ char** actAnmTbl;
    /* 0x1B0, JP 0x1A0 */ sceVu0FVECTOR actPos;
    /* 0x1C0, JP 0x1B0 */ sceVu0FVECTOR actDirc;
    /* 0x1D0, JP 0x1C0 */ char actForbid;
    /* 0x1D1, JP 0x1C1 */ char anmStatus;
    /* 0x1D2, JP 0x1C2 */ char stop;
    /* 0x1D3, JP 0x1C3 */ char cheatHP;
    /* 0x1D4, JP 0x1C4 */ char exit;
    /* 0x1D5, JP 0x1C5 */ char drawSW;
    /* 0x1D6, JP 0x1C6 */ char bodyHitSW;
    /* 0x1D7, JP 0x1C7 */ char lockPlayer;
    /* 0x1D8, JP 0x1C8 */ char epitaph;
    /* 0x1DC, JP 0x1CC */ int menuForbid;
    /* 0x1E0, JP 0x1D0 */ sceVu0FVECTOR centerPos;
    /* 0x1F0, JP 0x1E0 */ sceVu0FVECTOR centerPosP;
    /* 0x200, JP 0x1F0 */ float centerDist;
    /* 0x204, JP 0x1F4 */ float centerDirc;
    /* 0x208, JP 0x1F8 */ int* patTbl;
    /* 0x20C, JP 0x1FC */ int patIndex;
    /* 0x210, JP 0x200 */ int patNum;
    /* 0x214, JP 0x204 */ int waitPatNum;
    /* 0x220, JP 0x210 */ sceVu0FVECTOR dashPos;
    /* 0x230, JP 0x220 */ sceVu0FVECTOR dashPrevPos;
    /* 0x240, JP 0x230 */ ccCharHit bodyHit;
    /* 0x290, JP 0x280 */ ccBoss* slaveCtrl[4];
    /* 0x2A0, JP 0x290 */ int slaveNum[4];
    /* 0x2B0, JP 0x2A0 */ ccBoss* master;
    /* 0x2B4, JP 0x2A4 */ int slaveID;
    /* 0x2B8, JP 0x2A8 */ int orderNum;
    /* 0x2BC, JP 0x2AC */ int m_bEraseTarget;
    /* 0x2C0, JP 0x2B0 */ int m_bBodyHitOnErase;
    /* 0x2D0, JP 0x2C0 */ ccBossAfterImageManager m_aiMngr;
    /* 0x29320, JP 0x28310 */ unsigned char m_bUseAfterImage;
    /* 0x29321, JP 0x28311 */ char drawAfterImageSW;
    /* 0x29324, JP 0x28314: vtable pointer; declarations below follow vtable order. */
    virtual void PreDrawAnm();
    virtual ccChar* SelectTarget(int targetType, float radius);
    virtual int IsValidArea(float* _posP);
    virtual void CalcTargetInfo();
    virtual ~ccBoss();
    virtual void Main();
    virtual void Move();
    virtual void Affect();
    virtual void ChangeAction(short n, short forbid, int af);
    virtual int CheckActNum()
    {
        return actNum;
    }

    virtual void DrawParts(ccAnm* pa, int cf);
    virtual void DrawPartsClump(ccClump* pa);
    virtual void ExecPattern(int pat, int p0, int p1, int p2);
    virtual int ExecPatternIndex(int* patTbl, int index);

    virtual void SetPatternTbl(int* tbl)
    {
        patTbl = tbl;
        patIndex = 0;
    }

    virtual void ChangeNextPattern();

    virtual int CheckEpitaph()
    {
        return epitaph;
    }
    virtual int CheckExit()
    {
        return exit;
    }
    virtual void OffExit()
    {
        exit = 0;
    }
    virtual void OnExit()
    {
        exit = 1;
    }
    virtual void OffDraw()
    {
        drawSW = 0;
    }
    virtual void OnDraw()
    {
        drawSW = 1;
    }

    virtual void OffBodyHit()
    {
        bodyHitSW = 0;
    }
    virtual void OnBodyHit()
    {
        bodyHitSW = 1;
    }
    virtual void OffCheatHP()
    {
        cheatHP = 0;
    }
    virtual void OnCheatHP()
    {
        cheatHP = 1;
    }

    virtual signed short GetPP()
    {
        return ((ccBossParam*)personality)->PP;
    }
    virtual signed short GetMaxPP()
    {
        return ccGetBossParam(base->id)->maxPP;
    }

    virtual void SpdUp(float ms, float rate);
    virtual void SpdDown(float ms, float rate);

    virtual void SetMaster(ccBoss* m, int n)
    {
        master = m;
        slaveID = n;
    }
    ccBoss* GetMaster()
    {
        return master;
    }
    void SetStopTime(int t)
    {
        m_stopTime = t;
        m_stopCounter = 0;
    }
    virtual void Order(int on)
    {
        orderNum = on;
    }
    virtual int CheckSlaveID()
    {
        return slaveID;
    }

    virtual void Action()
    {
    }
    virtual void Think()
    {
    }
    virtual void Slave()
    {
    }

    /* 0x29328, JP 0x28318 */ int m_stopTime;
    /* 0x2932C, JP 0x2831C */ int m_stopCounter;
    /* 0x29330, JP 0x28320 */ char useBossEffect;
    /* 0x29331, JP 0x28321 */ char effSW;
#ifndef VERSION_JP
    /* 0x29334 */ int bReserveForbidMenu;
    /* 0x29338 */ int bReserveForbidChatExcept;
#endif
    /* 0x2933C, JP 0x28322 */ char stageSW;
    /* 0x29340, JP 0x28324 */ ccLayer* stageLayer;
    /* 0x29344, JP 0x28328 */ ccScFade* scStageFade;
    /* 0x29348, JP 0x2832C */ char useStageEff;
#ifndef VERSION_JP
    /* 0x2934C */ int bStageEffFlag;
#endif

    ccBoss();
    void InitAfterImage(ccAnm* anm, int n);
    void Draw();
    void ReleaseAfterImage();
    ccBossAfterImageEx* EntryAfterImage(ENTRYAFTERIMAGE_T* eai);
    void DrawAfterImages();
#if defined(VERSION_KR) || defined(VERSION_PAL)
    void SetPreDrawAfterImageCB(ccPreDrawCB func);
#endif
    void SetBlendTypeAfterImage(unsigned char t);
    ccBossAfterImageEx* EntryAfterImageAnm(ccAnm* a, float* p, float* d, ENTRYAFTERIMAGE_T* eai);
    void EraseCmndTarget();
    void EntryCmndTarget();
    void InitBossEffect(int n);
    void DrawBossEffect();
    void InitBossCamera(float height, float depth);
    void InitCenterPos();
    void LockPlayer(int chatExcept);
    void UnlockPlayer();
    int BeginStageEffect(int rgba, int t0, int t1, int t2);
    void EndStageEffect(int& id, int rgba, int t);
    void InitStageEffect();
    void DrawStageEffect();
    int CheckStageEffect(int id);
    void CalcEffectCameraPos(float* tpos, float d, float* p);
    void OffBossCamera();
    ccIBossEff* BeginDeadEffect(float dist, float height);
    int IsEraseTarget()
    {
        return m_bEraseTarget;
    }
}; /* size 0x29350, JP 0x28330 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_ccBoss[sizeof(ccBoss) == 0x28330 ? 1 : -1];
#else
typedef char check_size_ccBoss[sizeof(ccBoss) == 0x29350 ? 1 : -1];
#endif
#endif

int ccBossSkillDamage(ccBoss* attacker, ccChar* target, int skillID);
int ccBossSkillDamage(ccBoss* attacker, float* tPos, int skillID);

ccSkillParam* ccGetBossSkillParam(int skillID);

void ccSetFileListBoss(int bn);

ccTscb* ccBossEntryStart(int bn);
int ccBossSkillDamage(ccBoss* attacker, float* tPos, ccSkillParam* skillParam);

void ccThBoss01(ccTscb* tscb);
void ccThBoss03(ccTscb* tscb);
void ccThBoss04(ccTscb* tscb);
void ccThBoss05(ccTscb* tscb);
void ccThBoss06(ccTscb* tscb);
void ccThBoss07(ccTscb* tscb);
void ccThBoss08(ccTscb* tscb);
void ccThKyvia01(ccTscb* tscb);
void ccThKyvia02(ccTscb* tscb);
void ccThKyvia03(ccTscb* tscb);
void ccThKyvia04(ccTscb* tscb);

#endif
