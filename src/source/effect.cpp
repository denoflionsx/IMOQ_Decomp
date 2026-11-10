#define CCCHAR_CHECK_ATTRIBUTE
#define CCCLUMP_CHANGE_CLUT
#define CCEFF_CHANGE_CLUT
#define CCPARTICLE_FORCE_FIELD_CTOR

#include "include_asm.h"
#include "libvu0.h"
#include "source/common.h"
#include "math.h"
#include "stdlib.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/particle.h"
#include "source/sndlib.h"
#include "source/hit.h"
#include "source/world_man.h"
#include "system/syslayer.h"
#include "system/libcc3d.h"
#include "system/libcc3d_eff.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syslayer_ctor.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/mother.h"
#include "source/skillparam.h"
#include "system/system.h"
#include "system/thread.h"

class ccLayer;
class ccSkill;

class ccParticle {
public:
    /* 0x00 bit 0 */ signed int style : 3;
    /* 0x00 bit 3 */ unsigned char distSW : 1;
    /* 0x00 bit 4 */ unsigned char dispSW : 1;
    /* 0x00 bit 5 */ unsigned char endFlag : 1;
    /* 0x00 bit 6 */ unsigned char killFlag : 1;
    /* 0x00 bit 7 */ unsigned char syncFlag : 1;
    /* 0x01 bit 0 */ signed int fadeFlag : 4;
    /* 0x01 bit 4 */ signed int anmType : 4;
    /* 0x02 bit 0 */ signed int strFlag : 4;
    /* 0x04 */ ccParticleGenerator* gene;
    /* 0x08 */ void* pChar;
    /* 0x0C */ ccLayer* layer;
    /* 0x10 */ unsigned int sn;
    /* 0x14 */ unsigned short anmPat;
    /* 0x16 */ signed short texID;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ sceVu0FVECTOR rot;
    /* 0x40 */ sceVu0FVECTOR offset;
    /* 0x50 */ sceVu0FVECTOR dirc;
    /* 0x60 */ sceVu0FVECTOR scale;
    /* 0x70 */ sceVu0FVECTOR velocity;
    /* 0x80 */ float transparency;
    /* 0x84 */ float speed;
    /* 0x88 */ float size;
    /* 0x8C */ float temp;
    /* 0x90 */ signed short color;
    /* 0x92 */ signed short fadeInD;
    /* 0x94 */ signed short fadeOutD;
    /* 0x96 */ signed short lifeTime;
    /* 0x98 */ signed short age;
    /* 0x9A */ signed short cnt;
    /* 0x9C */ unsigned short rotate[4];
    /* 0xA4 */ signed short ofstD;
    /* 0xA6 */ signed short ofstR;
}; /* size 0xb0 */
typedef char check_size_ccParticle[sizeof(ccParticle) == 0xb0 ? 1 : -1];

class FreeTemp {
public:
    union {
        float f;
        int i;
        short s[2];
        char c[4];
    };
}; /* size 0x4 */

class ccEffect {
public:
    /* 0x00 */ sceVu0FVECTOR pos;
    /* 0x10 */ sceVu0FVECTOR offset;
    /* 0x20 */ sceVu0FVECTOR rot;
    /* 0x30 */ sceVu0FVECTOR speed;
    /* 0x40 */ sceVu0FVECTOR scale;
    /* 0x50 */ sceVu0FVECTOR posT;
    /* 0x60 bit 0 */ unsigned char distSW : 1;
    /* 0x60 bit 1 */ unsigned char dispSW : 1;
    /* 0x60 bit 2 */ unsigned char pauseSW : 1;
    /* 0x60 bit 3 */ unsigned char endFlag : 1;
    /* 0x60 bit 4 */ unsigned char zyxFlag : 1;
    /* 0x60 bit 5 */ int level : 4;
    /* 0x64 */ int param;
    /* 0x68 */ int flags;
    /* 0x6C */ short id;
    /* 0x6E */ short status;
    /* 0x70 */ short lifeTime;
    /* 0x72 */ short age;
    /* 0x74 */ short cnt;
    /* 0x76 */ unsigned short texAnmPat;
    /* 0x78 */ unsigned short rotSpeed[4];
    /* 0x80 */ float velocity;
    /* 0x84 */ float transparency;
    /* 0x88 */ ccChar* targetPtr;
    /* 0x8C */ void* effPtr;
    /* 0x90 */ float (*posPtr)[4];
    /* 0x94 */ float (*rotPtr)[4];
    /* 0x98 */ ccEffect* linkPtr;
    /* 0x9C */ ccLayer* layer;
    /* 0xA0 */ FreeTemp temp[4];
    /* 0xB0 */ unsigned int sn;

    void InitEffect(int effectID, int sw);
    void Main();
    void MainStr();
    void FadeIn(int fadeInTime, int tt);
    void FadeOut(int fadeOutTime, int tt);
    void FadeInOut(int fadeInTime, int fadeOutTime, int life);
}; /* size 0xC0 */
typedef char check_size_ccEffect[sizeof(ccEffect) == 0xC0 ? 1 : -1];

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

    void SetFade(float s, float e, float t);
    void AnimateFade();
}; /* size 0x130 */
typedef char check_size_ccAnimateObject[sizeof(ccAnimateObject) == 0x130 ? 1 : -1];

class ccEffectElement : public ccAnimateObject {
public:
    /* 0x130 */ ccSkill* m_skillPtr;
    /* 0x134 */ ccChar* m_target;
    /* 0x138 */ int m_level;
    /* 0x13C */ int m_endFlag;
    /* 0x140 */ int m_delFlag;
    /* 0x144 */ int m_life;
    /* 0x148 */ int m_attr;
    /* 0x14C */ int m_count;
    /* 0x150 */ int m_proccess;
    /* 0x154 */ int m_status[4];
    /* 0x164 */ int m_interval;
    /* 0x170 */ sceVu0FVECTOR m_accel;
    /* 0x180 */ float (*m_syncPos)[4];
    /* 0x184 */ float (*m_syncDirc)[4];

    virtual void Main();
    virtual ~ccEffectElement();
}; /* size 0x190 */
typedef char check_size_ccEffectElement[sizeof(ccEffectElement) == 0x190 ? 1 : -1];

class ccEffThunderData {
public:
    /* 0x00 */ float DefaultAngle;
    /* 0x04 */ float RandAngle;
    /* 0x08 */ float DefaultScale;
    /* 0x0C */ float RandScale;
    /* 0x10 */ int Mode;
    /* 0x14 */ unsigned char EFF_SW;
    /* 0x20 */ sceVu0FVECTOR RndPoint;
    /* 0x30 */ sceVu0FVECTOR OffSet;
}; /* size 0x40 */

class THUNDER_T;

class ccEffTimeTbl {
public:
    /* 0x0 */ signed char time;
    /* 0x1 */ signed char param;
}; /* size 0x2 */

class ccThunderBoltElement : public ccEffectElement {
public:
    /* 0x190 */ THUNDER_T* m_thunderTbl;
    /* 0x1A0 */ sceVu0FVECTOR CenterPos;
    /* 0x1B0 */ sceVu0FVECTOR TopPos;
    /* 0x1C0 */ float (*Pos)[4];
    /* 0x1C4 */ float (*Scale)[4];
    /* 0x1C8 */ float TopRange;
    /* 0x1CC */ float BottomRange;
    /* 0x1D0 */ int Thunder_Mode;
    /* 0x1D4 */ int Num;
    /* 0x1D8 */ unsigned char flg;
    /* 0x1D9 */ unsigned char flg2;
    /* 0x1DC */ int hoge;
    /* 0x1E0 */ ccEffThunderData DefaultData;
    /* 0x220 */ float DefaultAngle;
    /* 0x224 */ float RandAngle;
    /* 0x228 */ int DefaultScale;
    /* 0x22C */ int RandScale;
    /* 0x230 */ sceVu0FVECTOR RndPoint;
    /* 0x240 */ sceVu0FMATRIX SpMat;
    /* 0x280 */ ccStream* Effccsc;
    /* 0x284 */ ccClump* EffCmp;
    /* 0x288 */ int Time;
    /* 0x28C */ unsigned char EndFlg;

    ccThunderBoltElement(float* pos, int num, float range, int mode, ccEffThunderData* data);
    void Main();
    ~ccThunderBoltElement();
    void Draw();
}; /* size 0x290 */
typedef char check_size_ccThunderBoltElement[sizeof(ccThunderBoltElement) == 0x290 ? 1 : -1];

class ccEffect2 {
public:
    /* 0x00 bit 0 */ unsigned char endFlag : 1;
    /* 0x02 */ signed short id;
    /* 0x04 */ signed short status;
    /* 0x06 */ signed short lifeTime;
    /* 0x08 */ signed short age;
    /* 0x0A */ signed short cnt;
    /* 0x0C */ ccChar* targetPtr;
    /* 0x10 */ void* effPtr;

    void InitEffect(int effectID);
    void Main();
}; /* size 0x14 */
typedef char check_size_ccEffect2[sizeof(ccEffect2) == 0x14 ? 1 : -1];

class ccEffectTbl {
public:
    /* 0x0 */ char* ccs;
    /* 0x4 */ char* anm;
    /* 0x8 */ int type;
}; /* size 0xC */

class ccEffectCtrl {
public:
    /* 0x000 */ ccEffect* eff;
    /* 0x004 */ ccEffect2* eff2;
    /* 0x008 */ signed int strFlag;
    /* 0x00C */ void* adrs[173];

    ccEffectCtrl(int sw);
    ~ccEffectCtrl();
    void Main();
    void MainStr();

    // Inferred inline API; the name is ours.
    ccEffect* NewEffect(int e, int sw)
    {
        int i;
        ccEffect* ep = 0;

        for (i = 0; i < 500; i++) {
            if (!eff[i].status) {
                ep = &eff[i];
                ep->InitEffect(e, sw);
                break;
            }
        }
        return ep;
    }

    // Inferred inline API; the name is ours.
    ccEffect2* NewEffect2(int e)
    {
        int i;
        ccEffect2* ep = 0;

        for (i = 0; i < 100; i++) {
            if (!eff2[i].status) {
                ep = &eff2[i];
                ep->InitEffect(e);
                break;
            }
        }
        return ep;
    }

    // Inferred inline API; the name is ours.
    ccEffect* NewEffectStr(int e, ccLayer* layerPtr)
    {
        int i;
        ccEffect* ep = 0;

        for (i = 0; i < 50; i++) {
            if (!eff[i].status) {
                ep = &eff[i];
                ep->InitEffect(e, 1);
                if (layerPtr) {
                    ep->layer = layerPtr;
                }
                break;
            }
        }
        return ep;
    }
}; /* size 0x2C0 */
typedef char check_size_ccEffectCtrl[sizeof(ccEffectCtrl) == 0x2C0 ? 1 : -1];

// Owned by GCMN's effect2 unit.
class ccEffectElementManager {
public:
    /* 0x000 */ ccEffectElement* m_effTbl[1024];

    static ccEffectElementManager* m_instance;

    ccEffectElementManager();
    ~ccEffectElementManager();
    void Main();

    // Inferred inline API; the name is ours.
    static ccEffectElementManager* GetInstance()
    {
        if (!m_instance) {
            m_instance = new ccEffectElementManager;
        }
        return m_instance;
    }
}; /* size 0x1000 */

extern int tableAbilityUpS1[7];
extern int tableAbilityUpS2[7];
extern int tableAbilityDownS1[7];
extern int tableAbilityDownS2[7];

// File-local in retail; the assembly .sbss and .bss still own them.
extern ccEffectCtrl* effc;
extern ccEffectCtrl* effcStr;
extern ccChar* effAttributeGuardEntry[20];
extern int strEffectStopFlag;
extern ccLayer* effSBL;
extern unsigned int effectSerialNum;
extern float effSR;
extern float panelCamDist;
extern float effIV;
extern ccParticleGenerator hitPhotonDummyG;
extern ccEffect effWork[500];
extern ccEffect2 effWork2[100];
extern ccEffect effStrWork[50];
extern ccAnmChunk* effTCDrillNut;
extern ccAnmChunk* effTCDrillAct;
extern ccStream* effTCDrillCcs;
extern ccClutChunk* hitMarkStrClut;
extern ccClutChunk* hitRingStrClut1;
extern ccClutChunk* hitRingStrClut2;
extern ccParticleForceField ccpfSmoke1;
extern ccParticleForceField ccpfSmoke2;
extern ccParticleForceField ccpfSmoke3;
extern ccParticleForceField ccpfSmoke4;
extern ccParticleGenerator ccpgPawSmoke;
extern ccParticleGenerator hitPhotonDummyStrG;
extern ccClutChunk* WoodClt1;
extern ccClutChunk* WoodClt2;

extern ccParticleGeneratorParam particleGeneratorTbl[];
extern ccParticleGenerator ccpgSmoke;

static inline void ZeroVector(float* v)
{
    __asm__ volatile("sq $0, 0x0(%0)" : : "r"(v));
}

// Inferred inline API; the name is ours.
static inline void SetEffClut(void* eff, ccClutChunk* clut)
{
    static_cast<ccEff*>(eff)->tex.clutChunk = clut;
}

// Stores VU0's constant vf0, (0, 0, 0, 1). The name is ours.
static inline void ClearVector(float* v)
{
    __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v));
}

// Inferred inline API; the name is ours.
static inline float* PosOf(ccChar* c)
{
    return c->pos;
}

inline void SetSyncPos(ccParticleGenerator* gp, float* p)
{
    gp->syncPosType = 0;
    gp->syncPos = p;
}

// Inferred inline API; the name is ours. Unlike ccEffectCtrl::NewEffect, retail
// clears the result before it loads the controller.
static inline ccEffect* AllocEffect(int e)
{
    ccEffect* ep = 0;
    ccEffectCtrl* cp = effc;

    for (int i = 0; i < 500; i++) {
        if (!cp->eff[i].status) {
            ep = &cp->eff[i];
            ep->InitEffect(e, 0);
            break;
        }
    }
    return ep;
}

void ccParticleHitMark(float* pos);
void* ccParticleAdrs(int t);
void ccParticleHeal(ccChar* cp, int);
int ccCheckObjectSize(ccChar* cp);
int checkEffAbilityColor(int ab);
void ccTransPosW2P(float* p, float* w);
float ccLandHitCheck(float* p, unsigned int mask);
float ccLandHitCheck2(float* p, float depth, unsigned int mask);
void normal2Angle(float* angle, float* normal);
void ccTransPosP2W(float* w, float* p);
void ccTransPosFW2LW(float* l, float* w);
ccParticle* ccParticleSetup(int t, float* pos, int life, int x, ccParticleGenerator* gp);
unsigned char ccCheckTarget(ccChar* cmnd);
ccEffect* ccNewEffect(int e);
ccEffect* effSkillTornadeRingsPos(float* tpos, int atr, int level);
void effSkillTornadeObjectPos(float* tpos, float* v, int atr, int level);
void effSkillTornadeObjectPos(float* tpos, float* offset, float* v, int atr, int level);
void effSkillTornadeThunderPos(float* tpos, int level);
void effSkillTornadeThunderPos(float* tpos, float* offset, int level);
ccEffect* effWoodFragment(float* p, float* d, float v, float r, int n, int c);
ccEffect* effSkillExecRing(ccChar* tp, float* ofst, int atr, int flag);
ccEffect* effSkillExecCircle(ccChar* tp, float* ofst, int atr, int flag);
ccEffect* effSkillExecSummonsCircle(ccChar* tp, float* ofst, int atr, int flag);
ccEffect* effDarkSmoke(float* p, float* r, float v, int n);
ccEffect* effFlareRing(float* pos, int col);
ccEffect* effHugeFlareRing(float* pos, int col);
ccEffect* effStackRangeRing(float* pos, int range);
ccEffect* effSBLockonMark(float* p);
ccEffect* effSBStackNum(float* p);
ccEffect* effTransferRing(ccChar* t, float offZ);
ccEffect* effUpheavalFragment(sceVu0FVECTOR p, sceVu0FVECTOR r, float v, int n, int atr);
ccEffect* effUpheavalFlash(float* p, sceVu0FVECTOR r, float v, int n, int atr);
ccEffect* effSmmonsFragment(float* p, float* r, float v, int num, int atr);
ccEffect* effSummonsShockWave(float* p, int atr, int lvl);
void effSkillTornadeObjPos(float* tpos, float* offset, float* v, int atr);
void effSkillChargeObj(ccChar* tp, float r, int atr, int* sw, int wait);
ccEffect* effDrain(ccChar* ap, ccChar* bp, int type, int num);
void effSkillBreakSE(float* pos, int attr);
int effCheckAttributeGuardEntry(ccChar* tp);
int effDelAttributeGuardEntry(ccChar* tp);
ccEffect* effSmokeRock(float* p, float* r, float v, int, int n, int c);
ccEffect* effSmokeIce(float* p, float* r, float v, float s, int n);
ccEffect* effSmokeSparks(float* p, float* r, float v, float s, int n);
ccEffect* effSmokeLeaf(float* p, float* r, float v, float s, int n);
ccEffect* effSmokeElectric(float* p, float* r, float v, float s, int n);
ccEffect* effSmokeSmoke(float* p, float* r, float v, float s, int n);
ccEffect* effRadiateSomething(float* p, float* r, float v, int atr, int n);
ccEffect* effEggshellFragment(float* p, float* d, float v, float r, int n, int c);
ccEffect* effPotFragment(float* p, float* d, float v, float r, int n, int c);
ccEffect* effBoneFragment(float* p, float* d, float v, float r, int n, int c);
ccSkillParam* ccGetSkillParam(int id);
int ccSkillCheckType(ccSkillParam* sp);
ccEffect* effHeal(ccChar* target, int level);
ccEffect* effSkillStart(ccChar* tp, ccSkillParam* skp, int item, int sw);

static float oneVector[4] = { 1.0f, 1.0f, 1.0f, 0.0f };
ccEffectTbl effectTbl[173] = {
    { "particle", "ANM_x300", 1 },
    { "particle", "CMP_x403", 0 },
    { "particle", "EFF_x035", 2 },
    { "particle", "CMP_x032", 0 },
    { 0, 0, 6 },
    { "particle", "CMP_x100", 0 },
    { "particle", "CMP_x300", 0 },
    { "particle", "CMP_x037", 0 },
    { "particle", "CMP_x038", 0 },
    { "particle", "CMP_x013a", 0 },
    { "particle", "CMP_x013b", 0 },
    { "particle", "CMP_x013c", 0 },
    { "drain", "ANM_xdhdref0", 1 },
    { "drain", "ANM_xdhdref1", 1 },
    { "drain", "ANM_xdhdref2", 1 },
    { "particle", "CMP_x202a", 0 },
    { "particle", "CMP_x202b", 0 },
    { "particle", "CMP_x202c", 0 },
    { "particle", "CMP_x202d", 0 },
    { "drain", "ANM_xdhpros0", 1 },
    { "drain", "ANM_xdhprom0", 1 },
    { "drain", "ANM_xdhprol0", 1 },
    { "drain", "ANM_xdhpros1", 1 },
    { "drain", "ANM_xdhprom1", 1 },
    { "drain", "ANM_xdhprol1", 1 },
    { "particle", "CMP_x036a", 0 },
    { "particle", "CMP_x036b", 0 },
    { "particle", "CMP_x036c", 0 },
    { "particle", "CMP_x036d", 0 },
    { "particle", "CMP_x101a", 0 },
    { "particle", "CMP_x101b", 0 },
    { "particle", "CMP_x101c", 0 },
    { "particle", "CMP_x101d", 0 },
    { "particle", "CMP_x201a", 0 },
    { "particle", "CMP_x201b", 0 },
    { "particle", "CMP_x201c", 0 },
    { "particle", "CMP_x201d", 0 },
    { "particle", "CMP_x401a_1", 0 },
    { "particle", "CMP_x401b_1", 0 },
    { "particle", "CMP_x401c_1", 0 },
    { "particle", "CMP_x401d_1", 0 },
    { "particle", "CMP_x601", 0 },
    { "particle", "CMP_x102a", 0 },
    { "particle", "CMP_x102b", 0 },
    { "particle", "CMP_x102c", 0 },
    { "particle", "CMP_x102d", 0 },
    { "particle", "CMP_x202a", 0 },
    { "particle", "CMP_x202b", 0 },
    { "particle", "CMP_x202c", 0 },
    { "particle", "CMP_x202d", 0 },
    { "particle", "EFF_x402", 2 },
    { "particle", "EFF_x009", 4 },
    { "particle", "EFF_x002", 4 },
    { "particle", "EFF_x002", 4 },
    { "particle", "EFF_x002", 4 },
    { "particle", "EFF_x002", 4 },
    { "particle", "CMP_x030", 0 },
    { "x104", "ANM_x104", 1 },
    { "x204", "ANM_x204", 1 },
    { "x304", "ANM_x304", 1 },
    { "x404", "ANM_x404", 1 },
    { "x504", "ANM_x504", 1 },
    { "x604", "ANM_x604", 1 },
    { "x704", "ANM_x704", 1 },
    { "particle", "CMP_x042", 0 },
    { "particle", "CMP_x041", 0 },
    { "particle", "CMP_x102a", 0 },
    { "particle", "CMP_x102b", 0 },
    { "particle", "CMP_x102c", 0 },
    { "particle", "CMP_x102d", 0 },
    { "particle", "CMP_x202a", 0 },
    { "particle", "CMP_x202b", 0 },
    { "particle", "CMP_x202c", 0 },
    { "particle", "CMP_x202d", 0 },
    { "particle", "EFF_x010", 3 },
    { "particle", "EFF_x402", 2 },
    { "particle", "EFF_x011", 3 },
    { "particle", "EFF_x029", 4 },
    { "particle", "EFF_x018", 2 },
    { "particle", "CMP_x030", 0 },
    { "particle", "CMP_x042", 0 },
    { "particle", "CMP_x041", 0 },
    { "particle", "CMP_x038", 0 },
    { "particle", "CMP_x033", 0 },
    { "particle", "CMP_x030", 0 },
    { "particle", "EFF_x047", 2 },
    { "particle", "EFF_x003", 2 },
    { "particle", "CMP_x102d", 0 },
    { "particle", "CMP_x604", 0 },
    { "particle", "CMP_x033", 0 },
    { "particle", "CMP_x042", 0 },
    { "particle", "CMP_x041", 0 },
    { "particle", "CMP_x102a", 0 },
    { "particle", "CMP_x102b", 0 },
    { "particle", "CMP_x102c", 0 },
    { "particle", "CMP_x102d", 0 },
    { "particle", "CMP_x202a", 0 },
    { "particle", "CMP_x202b", 0 },
    { "particle", "CMP_x202c", 0 },
    { "particle", "CMP_x202d", 0 },
    { "particle", "EFF_x008", 4 },
    { "particle", "EFF_x402", 2 },
    { "particle", "CMP_x202a", 0 },
    { "particle", "CMP_x202b", 0 },
    { "particle", "CMP_x202c", 0 },
    { "particle", "CMP_x202d", 0 },
    { "particle", "EFF_x008", 4 },
    { "particle", "CMP_x403", 0 },
    { "particle", "CMP_x403", 0 },
    { "particle", "CMP_x403", 0 },
    { "particle", "CMP_x403", 0 },
    { "particle", "ANM_x502", 1 },
    { "particle", "CMP_x604", 0 },
    { "particle", "CMP_x042", 0 },
    { "particle", "CMP_x202a", 0 },
    { "particle", "CMP_x202b", 0 },
    { "particle", "CMP_x202c", 0 },
    { "particle", "CMP_x202d", 0 },
    { "particle", "EFF_x009", 4 },
    { "particle", "EFF_x009", 4 },
    { "particle", "EFF_x007", 3 },
    { "particle", "EFF_x029", 2 },
    { "particle", "CMP_x202a", 0 },
    { "particle", "CMP_x202b", 0 },
    { "particle", "CMP_x202c", 0 },
    { "particle", "CMP_x202d", 0 },
    { "particle", "EFF_x008", 4 },
    { "particle", "EFF_x402", 2 },
    { "particle", "ANM_x502", 1 },
    { "particle", "EFF_x029", 2 },
    { "particle", "CMP_x060", 0 },
    { "particle", "CMP_x037", 0 },
    { "particle", "EFF_x000", 2 },
    { "particle", "EFF_x002", 4 },
    { "particle", "CMP_x102a", 0 },
    { "particle", "CMP_x102b", 0 },
    { "particle", "CMP_x102c", 0 },
    { "particle", "CMP_x102d", 0 },
    { "particle", "CMP_xgbegg2a", 0 },
    { "particle", "CMP_xgbegg2b", 0 },
    { "particle", "CMP_xgbegg2c", 0 },
    { "particle", "CMP_xgbegg2d", 0 },
    { "particle", "CMP_xgbpot2a", 0 },
    { "particle", "CMP_xgbpot2b", 0 },
    { "particle", "CMP_xgbpot2c", 0 },
    { "particle", "CMP_xgbpot2d", 0 },
    { "particle", "CMP_xgbske2a", 0 },
    { "particle", "CMP_xgbske2b", 0 },
    { "particle", "CMP_xgbske2c", 0 },
    { "particle", "CMP_xgbske2d", 0 },
    { "particle", "EFF_x055", 2 },
    { "particle", "EFF_x056", 2 },
    { "particle", "EFF_x057", 2 },
    { "particle", "EFF_x058", 2 },
    { "particle", "EFF_x059", 2 },
    { "particle", "CMP_x202a", 0 },
    { "particle", "CMP_x202b", 0 },
    { "particle", "CMP_x202c", 0 },
    { "particle", "CMP_x202d", 0 },
    { "particle", "EFF_x009", 4 },
    { "particle", "EFF_x009", 4 },
    { "particle", "EFF_x007", 3 },
    { "particle", "EFF_x029", 2 },
    { "particle", "EFF_x018", 2 },
    { "x706", "ANM_x706", 1 },
    { "x705", "ANM_x705", 1 },
    { "particle", "EFF_x701", 2 },
    { "particle", "EFF_x702", 2 },
    { 0, 0, 6 },
    { "particle", "EFF_x061", 2 },
    { "particle", "ANM_x071", 1 },
    { "particle", "CMP_x037", 0 },
    { "particle", "CMP_x707", 0 },
};
ccEffectTbl effectTbl2[4] = {
    { 0, 0, 6 },
    { 0, 0, 6 },
    { 0, 0, 6 },
    { "particle", "CMP_x032", 0 },
};
ccEffectTbl effectStrTbl[4] = {
    { "particle", "EFF_x007", 3 },
    { "particle", "CMP_x037", 0 },
    { "particle", "CMP_x032", 0 },
    { 0, 0, 6 },
};
ccParticleForceFieldParam ccpffpSmoke1 = { 1, 0, 6, 0, 0.0f, { 0.5f, 20.0f, 900.0f, 1.0f } };
ccParticleForceFieldParam ccpffpSmoke2 = { 0, 0, 1, 0, 0.0f, { 0.0f, 0.0f, -0.02f, 1.0f } };
ccParticleForceFieldParam ccpffpSmoke3 = { 1, 0, 11, 0xFFD0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } };
ccParticleForceFieldParam ccpffpSmoke4 = { 1, 0, 11, 0xFF80, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } };
ccParticleForceFieldParam skillTornadeSmokePFF1[4] = {
    { 0, 0, 0, 0, 0.0f, { 0.0f, 0.0f, 18.0f, 1.0f } },
    { 0, 0, 0, 0, 0.0f, { 0.0f, 0.0f, 20.0f, 1.0f } },
    { 0, 0, 0, 0, 0.0f, { 0.0f, 0.0f, 22.0f, 1.0f } },
    { 0, 0, 0, 0, 0.0f, { 0.0f, 0.0f, 24.0f, 1.0f } },
};
ccParticleForceFieldParam skillTornadeSmokePFF2[4] = {
    { 0, 0, 2, 0x400, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0, 0, 2, 0x440, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0, 0, 2, 0x480, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0, 0, 2, 0x4C0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};
ccParticleForceFieldParam skillTornadeSmokePFF3[4] = {
    { 1, 0, 6, 0, 0.0f, { 1.0f, 6.0f, 20.0f, 1.0f } },
    { 1, 0, 6, 0, 0.0f, { 1.5f, 6.5f, 20.0f, 1.0f } },
    { 1, 0, 6, 0, 0.0f, { 2.0f, 7.0f, 20.0f, 1.0f } },
    { 1, 0, 6, 0, 0.0f, { 2.5f, 7.5f, 20.0f, 1.0f } },
};
ccEffThunderData skillThunderEff = { 1.5707964f, 0.3926991f, 2.0f, 2.0f, 0, 0, { 25.0f, 25.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } };
ccEffThunderData skillThunderEff2 = { 1.5707964f, 0.3926991f, 2.0f, 2.0f, 0, 0, { 50.0f, 50.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } };
ccEffTimeTbl tt10Tbl[8] = { { 0, 1 }, { 4, 1 }, { 8, 1 }, { 12, 1 }, { 16, 1 }, { 20, 1 }, { 24, 1 }, { 28, 1 } };
ccEffTimeTbl tt20Tbl[10] = { { 0, 1 }, { 4, 1 }, { 8, 1 }, { 12, 1 }, { 14, 1 }, { 16, 1 }, { 18, 1 }, { 20, 1 }, { 24, 1 }, { 28, 1 } };
ccEffTimeTbl tt30Tbl[12] = { { 0, 1 }, { 4, 1 }, { 8, 1 }, { 10, 1 }, { 12, 1 }, { 14, 1 }, { 15, 1 }, { 16, 1 }, { 18, 1 }, { 20, 1 }, { 24, 1 }, { 28, 1 } };
ccEffTimeTbl tt40Tbl[14] = { { 0, 1 }, { 4, 1 }, { 8, 1 }, { 12, 1 }, { 16, 1 }, { 17, 1 }, { 18, 1 }, { 19, 1 }, { 20, 1 }, { 21, 1 }, { 22, 1 }, { 23, 1 }, { 24, 1 }, { 28, 1 } };
ccEffTimeTbl* tornadeThunderTbl[16] = {
    tt10Tbl, tt10Tbl, tt10Tbl, tt10Tbl, tt20Tbl, tt20Tbl, tt20Tbl, tt20Tbl, tt30Tbl, tt30Tbl, tt30Tbl, tt30Tbl, tt40Tbl, tt40Tbl, tt40Tbl, tt40Tbl,
};
int tableAbilityUpS1[7] = { 107, 0, 102, 104, 103, 105, 106 };
int tableAbilityUpS2[7] = { 202, 198, 199, 43, 200, 201, 203 };
int tableAbilityUpS3[7] = { 123, 2, 120, 119, 121, 122, 123 };
int tableAbilityUpS4[7] = { 136, 5, 135, 137, 136, 138, 136 };
int tableAbilityDownS1[7] = { 107, 0, 102, 104, 103, 105, 106 };
int tableAbilityDownS2[7] = { 114, 110, 111, 112, 114, 113, 1 };
int tableAbilityDownS3[7] = { 202, 198, 199, 43, 200, 201, 203 };
ccParticleForceFieldParam hitPhotonDummyF1 = { 1, 0, 1, 0, 0.0f, { -0.2f, 0.0f, 0.0f, 1.0f } };
ccParticleForceFieldParam hitPhotonDummyF2 = { 1, 0, 6, 0, 0.0f, { 4.0f, 1.0f, 30.0f, 1.0f } };
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1810);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1811);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1812);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1813);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1860);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1861);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1862);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1863);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1868);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1869);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1870);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1871);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1872);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1881);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1882);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1883);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1884);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1885);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit2357);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit2358);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit2359);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit2360);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit2584);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit2594);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit3610);
int effDungeonEntranceColor[7] = { -1, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B };


void ccSetQuaternion(float* q, float* v, float w)
{
    float t[4];

    sceVu0ScaleVector(t, v, sin(0.5f * w));
    t[3] = cos(0.5f * w);
    sceVu0CopyVector(q, t);
}

#ifdef NON_MATCHING
// FP register coloring of the quaternion components differs.
void ccQuaternionToMatrix(float (*m)[4], float* q)
{
    float norm;
    float s;
    float xx;
    float yy;
    float zz;
    float xy;
    float xz;
    float yz;
    float wx;
    float wy;
    float wz;

    norm = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
    s = (norm > 0.0f) ? 2.0f / norm : 0.0f;
    xx = s * (q[0] * q[0]);
    yy = s * (q[1] * q[1]);
    zz = s * (q[2] * q[2]);
    xy = s * (q[0] * q[1]);
    xz = s * (q[0] * q[2]);
    yz = s * (q[1] * q[2]);
    wx = s * (q[0] * q[3]);
    wy = s * (q[1] * q[3]);
    wz = s * (q[3] * q[2]);
    sceVu0UnitMatrix(m);
    m[0][0] = 1.0f - (yy + zz);
    m[1][0] = xy + wz;
    m[2][0] = xz - wy;
    m[0][1] = xy - wz;
    m[1][1] = 1.0f - (xx + zz);
    m[2][1] = yz + wx;
    m[0][2] = xz + wy;
    m[1][2] = yz - wx;
    m[2][2] = 1.0f - (xx + yy);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", ccQuaternionToMatrix__FPA4_fPf);
#endif

// Inferred inline API; the name is ours. The shortest-arc rotation from a to b.
static inline void ccQuaternionArc(float* q, float* a, float* b)
{
    float axis[4];
    float f;

    ClearVector(q);
    sceVu0OuterProduct(axis, a, b);
    f = sqrtf(2.0f * (1.0f + sceVu0InnerProduct(a, b)));
    if (f == 0.0f) {
        q[2] = 1.0f;
        ccSetQuaternion(q, q, DEG2RAD(0x7FFF));
    }
    else {
        float r = 1.0f / f;

        q[0] = axis[0] * r;
        q[1] = axis[1] * r;
        q[2] = axis[2] * r;
        q[3] = 0.5f * f;
    }
}

// Inferred inline API; the name is ours. The unit rotation axis of a quaternion.
static inline void ccQuaternionAxis(float* v, float* q)
{
    float t[4];

    sceVu0ScaleVectorXYZ(t, q, 1.0f / sinf(acosf(q[3])));
    t[3] = 1.0f;
    sceVu0CopyVector(v, t);
}

void ccThEffectDelete(void*);

void ccThEffect(void* data)
{
    ccEffectElementManager* elmMngr = ccEffectElementManager::GetInstance();
    ccTscb* tsm = (ccTscb*)data;

    effc = new ccEffectCtrl(0);
    tsm->name = "EFFECT";
    tsm->func = ccThEffectDelete;
    tsm->tmng = 0;
    for (;;) {
        tsm->Breath(1);
        effc->Main();
        elmMngr->Main();
    }
}

void ccThEffectDelete(void*)
{
    delete effc;
    if (ccEffectElementManager::m_instance) {
        delete ccEffectElementManager::m_instance;
    }
    ccEffectElementManager::m_instance = 0;
}

void ccThEffectStrDelete(void*);

void ccThEffectStr(void* data)
{
    ccTscb* tsm = (ccTscb*)data;

    effcStr = new ccEffectCtrl(1);
    tsm->name = "EFFECT(STR)";
    tsm->func = ccThEffectStrDelete;
    tsm->tmng = 0;
    for (;;) {
        tsm->Breath(1);
        if (!strEffectStopFlag) {
            effcStr->MainStr();
        }
    }
}

void ccThEffectStrDelete(void*)
{
    delete effcStr;
}

#ifdef NON_MATCHING
// Retail copies the last SetFrame float argument after the frame constants.
ccEffectCtrl::ccEffectCtrl(int sw)
{
    int i;
    int j;
    ccStream* ccs;
    ccEffectTbl* et;

    strFlag = sw;
    if (strFlag) {
        et = effectStrTbl;
        for (i = 0; i < 3; i++) {
            if (et[i].type != 6) {
                ccs = ccStream::GetCCSAdrs(et[i].ccs);
                adrs[i] = ccs->GetChunkAdrsF(et[i].anm, 0);
            }
        }
        eff = effStrWork;
        for (i = 0; i < 50; i++) {
            eff[i].status = 0;
            eff[i].effPtr = 0;
            eff[i].layer = 0;
        }
        ccs = ccStream::GetCCSAdrs(et[0].ccs);
        hitMarkStrClut = (ccClutChunk*)ccs->GetChunkAdrsF("CLT_x007c1", 0);
        ccs = ccStream::GetCCSAdrs(et[1].ccs);
        hitRingStrClut1 = (ccClutChunk*)ccs->GetChunkAdrsF("CLT_x037", 0);
        hitRingStrClut2 = (ccClutChunk*)ccs->GetChunkAdrsF("CLT_x037c1", 0);
        eff2 = 0;
    }
    else {
        if (!game->area) {
            et = effectTbl2;
            j = 4;
        }
        else {
            et = effectTbl;
            j = 173;
        }
        for (i = 0; i < j; i++) {
            if (et[i].type != 6) {
                ccs = ccStream::GetCCSAdrs(et[i].ccs);
                adrs[i] = ccs->GetChunkAdrsF(et[i].anm, 0);
            }
        }
        if (game->area) {
            ccs = ccStream::GetCCSAdrs(et[25].ccs);
            WoodClt1 = (ccClutChunk*)ccs->GetChunkAdrsF("CLT_x036", 0);
            WoodClt2 = (ccClutChunk*)ccs->GetChunkAdrsF("CLT_x036c1", 0);
            ccs = ccStream::GetCCSAdrs("x703");
            effTCDrillCcs = ccs;
            effTCDrillNut = (ccAnmChunk*)ccs->GetChunkAdrsF("ANM_x703nut0", 0);
            effTCDrillAct = (ccAnmChunk*)ccs->GetChunkAdrsF("ANM_x703atc0", 0);
        }
        eff = effWork;
        for (i = 0; i < 500; i++) {
            eff[i].status = 0;
            eff[i].effPtr = 0;
        }
        eff2 = effWork2;
        for (i = 0; i < 100; i++) {
            eff2[i].status = 0;
            eff2[i].effPtr = 0;
        }
        for (i = 0; i < 20; i++) {
            effAttributeGuardEntry[i] = 0;
        }
        effSBL = new ccLayer(60, sysLayer.view);
        effSBL->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
    }
    ccpfSmoke1.param = &ccpffpSmoke1;
    ccpfSmoke2.param = &ccpffpSmoke2;
    ccpfSmoke3.param = &ccpffpSmoke3;
    ccpfSmoke4.param = &ccpffpSmoke4;
    ccpgSmoke.ff[0] = &ccpfSmoke1;
    ccpgSmoke.ff[1] = &ccpfSmoke2;
    ccpgSmoke.ff[2] = &ccpfSmoke3;
    ccpgPawSmoke.ff[0] = &ccpfSmoke1;
    ccpgPawSmoke.ff[1] = &ccpfSmoke2;
    ccpgPawSmoke.ff[2] = &ccpfSmoke4;
    if (strFlag) {
        hitPhotonDummyStrG.ff[0] = new ccParticleForceField(&hitPhotonDummyF1);
        hitPhotonDummyStrG.ff[1] = new ccParticleForceField(&hitPhotonDummyF2);
    }
    else {
        hitPhotonDummyG.ff[0] = new ccParticleForceField(&hitPhotonDummyF1);
        hitPhotonDummyG.ff[1] = new ccParticleForceField(&hitPhotonDummyF2);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", __ct__12ccEffectCtrlFi);
#endif
ccEffectCtrl::~ccEffectCtrl()
{
    int i;
    int j;
    ccEffectTbl* et;
    ccThunderBoltElement* bep;

    if (strFlag) {
        j = 50;
        et = effectStrTbl;
    }
    else {
        j = 500;
        et = effectTbl;
    }
    for (i = 0; i < j; i++) {
        if (eff[i].effPtr) {
            switch (et[eff[i].id].type) {
            case 2:
            case 3:
            case 4:
            case 5:
                delete (ccEff*)eff[i].effPtr;
                break;
            case 1:
                delete (ccAnm*)eff[i].effPtr;
                break;
            case 0:
                delete (ccClump*)eff[i].effPtr;
                break;
            }
        }
    }
    if (!strFlag) {
        for (i = 0; i < 100; i++) {
            if (eff2[i].effPtr) {
                switch (eff2[i].id) {
                case 0:
                case 1:
                    bep = (ccThunderBoltElement*)eff2[i].effPtr;
                    if (bep) {
                        delete bep;
                    }
                    break;
                }
            }
        }
    }
    if (strFlag) {
        // Retail checks the first force field before deleting the second.
        if (hitPhotonDummyStrG.ff[0]) {
            delete hitPhotonDummyStrG.ff[0];
        }
        if (hitPhotonDummyStrG.ff[0]) {
            delete hitPhotonDummyStrG.ff[1];
        }
        hitPhotonDummyStrG.ff[0] = 0;
        hitPhotonDummyStrG.ff[1] = 0;
    }
    else {
        if (hitPhotonDummyG.ff[0]) {
            delete hitPhotonDummyG.ff[0];
        }
        if (hitPhotonDummyG.ff[0]) {
            delete hitPhotonDummyG.ff[1];
        }
        hitPhotonDummyG.ff[0] = 0;
        hitPhotonDummyG.ff[1] = 0;
        delete effSBL;
        effSBL = 0;
    }
}
void ccEffectCtrl::Main()
{
    int i;
    ccLayer* alp;

    worldman->SetActiveLayer(3);
    for (i = 0; i < 500; i++) {
        if (eff[i].status) {
            if (eff[i].layer) {
                ccLayer::active = eff[i].layer;
            }
            else {
                worldman->SetActiveLayer(3);
            }
            eff[i].Main();
        }
    }
    worldman->SetActiveLayer(3);
    for (i = 0; i < 100; i++) {
        if (eff2[i].status) {
            eff2[i].Main();
        }
    }
}

void ccEffectCtrl::MainStr()
{
    int i;
    ccLayer* alp;

    alp = ccLayer::active;
    for (i = 0; i < 50; i++) {
        if (eff[i].status) {
            if (eff[i].layer) {
                ccLayer::active = eff[i].layer;
            }
            eff[i].MainStr();
        }
    }
    ccLayer::active = alp;
}

ccEffect* ccNewEffect(int e)
{
    return effc->NewEffect(e, 0);
}

#ifdef NON_MATCHING
// The clump case colors its allocation differently, and the first vector clear uses the incoming this.
void ccEffect::InitEffect(int effectID, int sw)
{
    int i;
    ccEffectCtrl* cp;
    int t;

    *(u_long128*)offset = 0;
    *(u_long128*)rot = 0;
    *(u_long128*)speed = 0;
    sceVu0CopyVector(scale, oneVector);
    dispSW = 1;
    distSW = 1;
    zyxFlag = 1;
    pauseSW = 0;
    param = 0;
    level = 0;
    id = effectID;
    status = 1;
    flags = 0;
    lifeTime = -1;
    age = 0;
    cnt = 0;
    texAnmPat = 0;
    endFlag = 0;
    rotSpeed[0] = rotSpeed[1] = rotSpeed[2] = rotSpeed[3] = 0;
    velocity = 0.0f;
    transparency = 1.0f;
    sn = effectSerialNum;
    effectSerialNum++;
    targetPtr = 0;
    effPtr = 0;
    posPtr = 0;
    rotPtr = 0;
    linkPtr = 0;
    layer = 0;
    for (i = 0; i < 4; i++) {
        temp[i].i = 0;
    }
    if (effectID < 0) {
        return;
    }
    if (sw) {
        t = effectStrTbl[effectID].type;
        cp = effcStr;
    }
    else {
        t = effectTbl[effectID].type;
        cp = effc;
    }
    switch (t) {
    case 2:
    case 3:
    case 4:
    case 5:
        effPtr = new ccEff((ccEffChunk*)cp->adrs[effectID], 1);
        static_cast<ccEff*>(effPtr)->SetPrim(static_cast<ccEff*>(effPtr)->GetPrim() & ~0x20);
        break;
    case 1:
        effPtr = new ccAnm;
        static_cast<ccAnm*>(effPtr)->SetAnm((ccAnmChunk*)cp->adrs[effectID], 0);
        static_cast<ccAnm*>(effPtr)->SetFogSw(0);
        break;
    case 0:
        effPtr = new ccClump((ccClumpChunk*)cp->adrs[effectID]);
        static_cast<ccClump*>(effPtr)->SetFogSw(0);
        break;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", InitEffect__8ccEffectFii);
#endif
INCLUDE_ASM("asm/main/nonmatchings/source/effect", Main__8ccEffectFv);
void ccEffect::FadeIn(int fadeInTime, int tt)
{
    int timeCnt = tt;

    if (timeCnt < 0) {
        timeCnt = cnt;
    }
    if (timeCnt <= fadeInTime) {
        transparency = (float)timeCnt / fadeInTime;
    }
    else {
        transparency = 1.0f;
    }
}

void ccEffect::FadeOut(int fadeOutTime, int tt)
{
    if (cnt >= tt - fadeOutTime) {
        transparency = (float)(tt - cnt) / fadeOutTime;
        if (transparency < 0.0f) {
            transparency = 0.0f;
        }
    }
    else {
        transparency = 1.0f;
    }
}

void ccEffect::FadeInOut(int fadeInTime, int fadeOutTime, int life)
{
    if (cnt <= fadeInTime) {
        transparency = (float)cnt / fadeInTime;
    }
    else if (cnt >= life - fadeOutTime) {
        transparency = (float)(life - cnt) / fadeOutTime;
        if (transparency < 0.0f) {
            transparency = 0.0f;
        }
    }
    else {
        transparency = 1.0f;
    }
}

void ccEffect2::InitEffect(int effectID)
{
    id = effectID;
    status = 1;
    lifeTime = -1;
    age = 0;
    cnt = 0;
    endFlag = 0;
    targetPtr = 0;
    effPtr = 0;
}

void ccEffect2::Main()
{
    ccThunderBoltElement* bep;

    if (endFlag == 1) {
        status = 0;
        switch (id) {
        case 0:
        case 1:
            bep = (ccThunderBoltElement*)effPtr;
            if (bep) {
                delete bep;
            }
            break;
        }
        effPtr = 0;
        return;
    }
    switch (id) {
    case 0:
    case 1:
        bep = (ccThunderBoltElement*)effPtr;
        if (!bep->EndFlg) {
            bep->Draw();
        }
        else {
            endFlag = 1;
            delete bep;
            effPtr = 0;
        }
        break;
    }
    cnt++;
    if (lifeTime != -1 && age++ > lifeTime) {
        endFlag = 1;
    }
}
ccEffect* effHitMark(float* pos)
{
    ccParticleHitMark(pos);
    return 0;
}

ccEffect* effHitRing(float* pos, float* rot)
{
    ccEffect* eff;

    eff = effc->NewEffect(131, 0);
    if (eff) {
        eff->lifeTime = 15;
        sceVu0CopyVector(eff->pos, pos);
        sceVu0CopyVector(eff->rot, rot);
        eff->zyxFlag = 0;
        static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
        static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(0xBF), (ccClutChunk*)ccParticleAdrs(0xBE));
    }
    return eff;
}

ccEffect* effHitPhoton(float* pos, float* rot)
{
    ccEffect* eff;

    eff = effc->NewEffect(-23, 0);
    if (eff) {
        sceVu0CopyVector(eff->pos, pos);
        sceVu0CopyVector(eff->rot, rot);
    }
    return eff;
}

ccEffect* effHitMarkStr(float* pos, float* rot, ccLayer* layerPtr)
{
    ccEffect* eff;

    eff = effcStr->NewEffectStr(0, layerPtr);
    if (eff) {
        sceVu0CopyVector(eff->pos, pos);
        SetEffClut(eff->effPtr, hitMarkStrClut);
    }
    eff = effcStr->NewEffectStr(1, layerPtr);
    if (eff) {
        eff->lifeTime = 15;
        sceVu0CopyVector(eff->pos, pos);
        sceVu0CopyVector(eff->rot, rot);
        eff->zyxFlag = 0;
        static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
        static_cast<ccClump*>(eff->effPtr)->ChangeClut(hitRingStrClut2, hitRingStrClut1);
    }
    eff = effcStr->NewEffectStr(-1, layerPtr);
    if (eff) {
        sceVu0CopyVector(eff->pos, pos);
        sceVu0CopyVector(eff->rot, rot);
    }
    return eff;
}
ccEffect* effAttributeGuard(ccChar* target, ccChar* attacker)
{
    ccEffect* eff;
    float size;
    float pos[4];
    float rot[4];
    float a[4];
    float b[4];
    float scale[4];

    if (!ccCheckTarget(target)) {
        return 0;
    }
    if (!ccCheckTarget(attacker)) {
        return 0;
    }
    eff = effc->NewEffect(170, 0);
    if (eff) {
        eff->targetPtr = target;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        sceVu0CopyVector(pos, target->pos);
        pos[2] += 0.5f * target->base->height;
        ZeroVector(rot);
        if (target == attacker) {
            sceVu0CopyVector(b, target->dirc);
            rot[2] = b[2];
        }
        else {
            sceVu0CopyVector(a, target->pos);
            a[2] = 0.0f;
            sceVu0CopyVector(b, attacker->pos);
            b[2] = 0.0f;
            sceVu0SubVector(b, b, a);
            rot[2] = DEG2RAD(RAD2DEG(atan2f(b[1], b[0])) + 0x4000);
        }
        sceVu0CopyVector(eff->pos, pos);
        sceVu0CopyVector(eff->rot, rot);
        switch (ccCheckObjectSize(target)) {
        case 4:
            size = 1.0f;
            break;
        case 3:
            size = 2.0f;
            break;
        case 1:
            size = 3.5f;
            break;
        }
        sceVu0ScaleVector(scale, oneVector, size);
        sceVu0CopyVector(eff->scale, scale);
        sceVu0CopyVector(pos, target->pos);
        ccSeOn3D(0x63, pos);
    }
    return eff;
}
ccEffect* effAttributeCritical(ccChar* target)
{
    ccEffect* eff;
    int col1;
    float pos[4];

    eff = effc->NewEffect(169, 0);
    if (eff) {
        eff->targetPtr = target;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        ZeroVector(pos);
        pos[2] = 0.5f * target->base->height;
        sceVu0CopyVector(eff->offset, pos);
        eff->lifeTime = 50;
        eff->velocity = 10.0f;
        eff->temp[0].f = 0.0f;
        switch (target->CheckCharAttribute(1)) {
        case 2:
            col1 = 0xED;
            break;
        case 3:
            col1 = 0xEE;
            break;
        case 4:
            col1 = 0xEF;
            break;
        case 5:
            col1 = 0xF0;
            break;
        case 6:
            col1 = 0xF1;
            break;
        case 7:
            col1 = 0xF2;
            break;
        default:
            col1 = 0xED;
            break;
        }
        SetEffClut(eff->effPtr, (ccClutChunk*)ccParticleAdrs(col1));
        static_cast<ccEff*>(eff->effPtr)->SetRenderState(S_ZENABLE, 0);
        eff->layer = effSBL;
    }
    return eff;
}

ccEffect* effHealSkill(ccChar* target, int id)
{
    int level = id - 0x95;

    return effHeal(target, level);
}

ccEffect* effHeal(ccChar* target, int level)
{
    ccEffect* eff;
    float p[4];

    eff = effc->NewEffect(130, 0);
    if (eff) {
        eff->lifeTime = 30;
        eff->posPtr = (float (*)[4])target->pos;
    }
    eff = effc->NewEffect(-19, 0);
    if (eff) {
        eff->lifeTime = 30;
        eff->level = level;
        eff->posPtr = (float (*)[4])target->pos;
        ccParticleHeal(target, 1);
        sceVu0CopyVector(p, target->pos);
        ccSeOn3D(0x4B, p);
    }
    return 0;
}

ccEffect* effFlareRing(float* pos, int col)
{
    ccEffect* eff;
    int clt;

    eff = AllocEffect(7);
    if (eff) {
        eff->lifeTime = 15;
        sceVu0CopyVector(eff->pos, pos);
        if (col > 0 && col < 7) {
            static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
            switch (col) {
            case 1:
                clt = 0xBF;
                break;
            case 2:
                clt = 0xC0;
                break;
            case 3:
                clt = 0xC1;
                break;
            case 4:
                clt = 0xC2;
                break;
            case 5:
                clt = 0xC3;
                break;
            case 6:
                clt = 0xC4;
                break;
            }
            static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(clt), (ccClutChunk*)ccParticleAdrs(0xBE));
        }
    }
    return eff;
}

ccEffect* effHugeFlareRing(float* pos, int col)
{
    ccEffect* eff;
    int clt;

    eff = AllocEffect(171);
    if (eff) {
        eff->lifeTime = 20;
        sceVu0CopyVector(eff->pos, pos);
        if (col > 0 && col < 7) {
            static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
            switch (col) {
            case 1:
                clt = 0xBF;
                break;
            case 2:
                clt = 0xC0;
                break;
            case 3:
                clt = 0xC1;
                break;
            case 4:
                clt = 0xC2;
                break;
            case 5:
                clt = 0xC3;
                break;
            case 6:
                clt = 0xC4;
                break;
            }
            static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(clt), (ccClutChunk*)ccParticleAdrs(0xBE));
        }
    }
    return eff;
}

#ifdef NON_MATCHING
// Retail schedules the life constant between the result clear and controller load.
ccEffect* effStackRangeRing(float* pos, int range)
{
    int life = 9;
    ccEffect* eff;

    eff = AllocEffect(172);
    if (eff) {
        sceVu0CopyVector(eff->pos, pos);
        eff->temp[0].f = 1.0f;
        eff->temp[1].f = 0.0f;
        eff->param = range;
        switch (range) {
        case 1:
            eff->temp[0].f = 1.0f;
            break;
        case 2:
            eff->temp[0].f = 1.5f;
            break;
        case 3:
            eff->temp[0].f = 2.0f;
            break;
        case 4:
            eff->temp[0].f = 2.5f;
            break;
        case 5:
            eff->temp[0].f = 3.0f;
            break;
        case 6:
            eff->temp[0].f = 3.5f;
            break;
        case 7:
            eff->temp[0].f = 4.0f;
            break;
        case 8:
            eff->temp[0].f = 4.5f;
            life += 11;
            break;
        }
        eff->lifeTime = (float)life;
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effStackRangeRing__FPfi);
#endif

ccEffect* effAfterDrain(ccChar* target, int size)
{
    ccEffect* eff;
    int t;

    if (size == -1) {
        switch (ccCheckObjectSize(target)) {
        case 4:
            size = 0;
            break;
        case 3:
            size = 1;
            break;
        case 1:
            size = 2;
            break;
        }
    }
    switch (size) {
    case 0:
    case 1:
    case 2:
        t = size + 12;
        break;
    }
    eff = effc->NewEffect(t, 0);
    if (eff) {
        sceVu0CopyVector(eff->pos, target->pos);
        eff->targetPtr = target;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
    }
    return eff;
}

// Inferred inline API; the name is ours. Faults when the condition fails.
static inline void EffAssert(unsigned char c)
{
    if (!c) {
        asm {
            sw zero, 0(zero)
            nop
        }
    }
}

#ifdef NON_MATCHING
// Retail colors the parameters in declaration order.
ccEffect* effMeteoFireBall2(float* p, ccChar* t, int atr)
{
    ccParticleGenerator* gp;
    ccEffect* eff1;
    ccEffect* eff2;
    float r[4];
    float pp[4];
    float z0;
    float z1;
    int i;
    int p1 = -1;
    int p2 = -1;
    int p3 = -1;
    short et[4][3] = { { 185, 186, 187 }, { 87, 88, 89 }, { -1, -1, -1 }, { 188, -1, -1 } };
    int rn;

    switch (atr) {
    case 0x4:
        p1 = 0x57;
        p3 = 0;
        break;
    case 0x10:
        p1 = 6;
        p2 = 5;
        p3 = 1;
        break;
    case 0x40:
        p1 = -14;
        p3 = 2;
        break;
    case 0x80:
        p1 = 0x58;
        p3 = 3;
        break;
    }
    EffAssert(ccCheckTarget(t));
    eff1 = effc->NewEffect(p1, 0);
    if (eff1) {
        eff1->lifeTime = 300;
        eff1->param = atr;
        sceVu0CopyVector(eff1->offset, p);
        eff1->targetPtr = t;
        sceVu0CopyVector(eff1->posT, eff1->targetPtr->pos);
        switch (p3) {
        case 1:
            ClearVector(r);
            r[0] = DEG2RAD(0x4000);
            sceVu0CopyVector(eff1->rot, r);
            break;
        case 3:
            ClearVector(r);
            r[0] = DEG2RAD(0x2000);
            sceVu0CopyVector(eff1->rot, r);
            sceVu0ScaleVector(eff1->scale, oneVector, 4.0f);
            static_cast<ccClump*>(eff1->effPtr)->SetFogSw(1);
            break;
        default:
            ClearVector(r);
            rn = rand() >> 3;
            r[0] = DEG2RAD(rn & 0x7000);
            r[1] = DEG2RAD((rn << 4) & 0x7000);
            r[2] = DEG2RAD((rn << 8) & 0xF000);
            sceVu0CopyVector(eff1->rot, r);
            if (p3 == 0) {
                static_cast<ccClump*>(eff1->effPtr)->SetFogSw(1);
            }
            break;
        }
        eff1->speed[2] = -20.0f;
        sceVu0CopyVector(r, t->pos);
        sceVu0AddVector(r, r, p);
        r[2] = p[2];
        sceVu0CopyVector(eff1->pos, r);
        eff1->flags = 1;
        if (p2 > 0) {
            eff2 = effc->NewEffect(p2, 0);
            if (eff2) {
                eff2->lifeTime = 300;
                eff2->linkPtr = eff1;
            }
        }
        sceVu0CopyVector(pp, t->pos);
        z0 = pp[2];
        sceVu0AddVector(pp, pp, p);
        pp[3] = 1.0f;
        z1 = ccLandHitCheck2(pp, -1.0f * (500.0f + pp[2]), 0x20000000);
        if (z1 == 9900.0f) {
            eff1->temp[0].f = z0;
        }
        else {
            eff1->temp[0].f = z1;
        }
        for (i = 0; i < 3; i++) {
            if (et[p3][i] > 0) {
                gp = new ccParticleGenerator(&particleGeneratorTbl[et[p3][i]], 0, 0, 0, 0);
                SetSyncPos(gp, eff1->pos);
                gp->syncSW = &eff1->flags;
                startParticleGenerator(gp);
            }
        }
    }
    return eff1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effMeteoFireBall2__FPfP6ccChari);
#endif
ccEffect* effSmokeRock(float* p, float* r, float v, int, int n, int c)
{
    ccParticleGenerator* gp;
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int ts;
    int tf;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect((rn & 0xF) % 3 + 9, 0);
        if (eff) {
            eff->lifeTime = 90;
            sceVu0CopyVector(eff->pos, p);
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0xF000;
            eff->rotSpeed[2] = (rn >> 8) & 0xF000;
            tf = -1;
            switch (c) {
            case 0:
                ts = 0xBD;
                break;
            case -1:
            default:
                ts = 0x55;
                tf = 0x56;
                break;
            }
            static_cast<ccClump*>(eff->effPtr)->SetFogSw(1);
            gp = new ccParticleGenerator(&particleGeneratorTbl[ts], 0, 0, 0, 0);
            SetSyncPos(gp, eff->pos);
            startParticleGenerator(gp);
            if (tf > 0) {
                gp = new ccParticleGenerator(&particleGeneratorTbl[tf], 0, 0, 0, 0);
                SetSyncPos(gp, eff->pos);
                startParticleGenerator(gp);
            }
        }
    }
    return eff;
}
ccEffect* effLevelUp(ccChar* t)
{
    ccEffect* eff;

    eff = AllocEffect(2);
    if (eff) {
        eff->targetPtr = t;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->lifeTime = 80;
        eff->velocity = 10.0f;
        eff->temp[0].f = 0.0f;
        eff->temp[1].f = t->base->height + 20.0f;
        static_cast<ccEff*>(eff->effPtr)->SetRenderState(S_ZENABLE, 0);
        eff->layer = effSBL;
    }
    return eff;
}

ccEffect* effTransferRing(ccChar* t, float offZ)
{
    ccEffect* eff;
    float p[4];

    eff = effc->NewEffect(3, 0);
    if (eff) {
        eff->lifeTime = 40;
        ClearVector(p);
        sceVu0CopyVector(eff->scale, p);
        p[2] = offZ;
        sceVu0CopyVector(eff->offset, p);
        p[2] = DEG2RAD(rand() & 0x3F00);
        sceVu0CopyVector(eff->rot, p);
        eff->targetPtr = t;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
    }
    return eff;
}

ccEffect* effTransfer(ccChar* t)
{
    float p[4];
    ccEffect* eff;

    eff = AllocEffect(4);
    if (eff) {
        eff->targetPtr = t;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->lifeTime = 12;
        eff->temp[0].f = t->base->height + 20.0f;
        sceVu0CopyVector(p, t->pos);
        ccSeOn3D(0x4C, p);
    }
    return eff;
}

ccEffect* effWarpTransfer(ccChar* t)
{
    ccEffect* eff;
    float p[4];

    eff = AllocEffect(-25);
    if (eff) {
        eff->targetPtr = t;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->lifeTime = 2;
        eff->temp[0].f = t->base->height + 20.0f;
        sceVu0CopyVector(p, t->pos);
        ccSeOn3D(0x4C, p);
    }
    return eff;
}

ccEffect* effTransferStr(float* pos, float offZ, ccLayer* layerPtr)
{
    ccEffect* eff;

    eff = effcStr->NewEffectStr(-2, layerPtr);
    if (eff) {
        eff->lifeTime = 50;
        sceVu0CopyVector(eff->pos, pos);
        eff->offset[2] = offZ;
    }
    return eff;
}

int effSmoke(float* pos, float* speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out)
{
    ccParticle* pp;
    int rn;

    rn = rand() >> 3;
    pp = ccParticleSetup(id, pos, life - 0.5f * life * (rn % 101) / 100.0f, 0, &ccpgSmoke);
    if (pp) {
        sceVu0CopyVector(pp->velocity, speed);
        pp->speed = fabs(sqrtf(sceVu0InnerProduct(pp->velocity, pp->velocity)));
        pp->scale[0] = pp->scale[1] = pp->size = scale;
        pp->fadeInD = f_in;
        pp->fadeOutD = f_out;
        pp->rotate[3] = (rn >> 3) & 0xFFF0;
        return 1;
    }
    return 0;
}

int effSmokeN(float* pos, float* speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out)
{
    ccParticle* pp;
    int rn;

    rn = rand() >> 3;
    pp = ccParticleSetup(id, pos, life - 0.5f * life * (rn % 101) / 100.0f, 0, &ccpgSmoke);
    if (pp) {
        pp->distSW = 0;
        sceVu0CopyVector(pp->velocity, speed);
        pp->speed = fabs(sqrtf(sceVu0InnerProduct(pp->velocity, pp->velocity)));
        pp->scale[0] = pp->scale[1] = pp->size = scale;
        pp->fadeInD = f_in;
        pp->fadeOutD = f_out;
        pp->rotate[3] = (rn >> 3) & 0xFFF0;
        return 1;
    }
    return 0;
}

// Inferred inline API; the name is ours. effSmoke's particle setup on the paw generator.
static inline int PawSmoke(float* pos, float* speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out)
{
    ccParticle* pp;
    int rn;

    rn = rand() >> 3;
    pp = ccParticleSetup(id, pos, life - 0.5f * life * (rn % 101) / 100.0f, 0, &ccpgPawSmoke);
    if (pp) {
        sceVu0CopyVector(pp->velocity, speed);
        pp->speed = fabs(sqrtf(sceVu0InnerProduct(pp->velocity, pp->velocity)));
        pp->scale[0] = pp->scale[1] = pp->size = scale;
        pp->fadeInD = f_in;
        pp->fadeOutD = f_out;
        pp->rotate[3] = (rn >> 3) & 0xFFF0;
        return 1;
    }
    return 0;
}

// Inferred inline API; the name is ours.
static inline float* WorldPosOf(ccCoord* c)
{
    return c->lwMatrix[3];
}

int ccEffPawSmoke(ccChar* tp, float speed)
{
    int c;
    int ha;
    ccObj* op;
    float lp[4];
    float rp[4];
    float p[4];
    float s[4];
    float m[4][4];

    sceVu0CopyVector(p, tp->dirc);
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, p[2]);
    op = (ccObj*)tp->clump->GetObjAdrsF("OBJ_t0 l foot", 0, 0);
    op->UpdateLWMatrix();
    sceVu0CopyVector(lp, WorldPosOf(op));
    lp[3] = 1.0f;
    op = (ccObj*)tp->clump->GetObjAdrsF("OBJ_t0 r foot", 0, 0);
    op->UpdateLWMatrix();
    sceVu0CopyVector(rp, WorldPosOf(op));
    rp[3] = 1.0f;
    if (lp[2] < rp[2]) {
        sceVu0CopyVector(p, lp);
    }
    else {
        sceVu0CopyVector(p, rp);
    }
    ccLandHitCheck(p, 0x20000000);
    switch (ha = checkHitResultAttlibute() & 0xF0F0F0) {
    case 0x606060:
    case 0x505050:
    case 0x404040:
    case 0xE0E0E0:
    case 0xD0D0D0:
    case 0xC0C0C0:
    case 0x90B0C0:
    case 0x7090A0:
    case 0x507080:
    case 0x405060:
    case 0x304050:
        c = 4;
        break;
    case 0x8080F0:
    case 0x70C0E0:
    case 0x60B0D0:
    case 0xC0D000:
    case 0xB0C000:
        return 0;
    default:
        c = 0x85;
        break;
    }
    ClearVector(s);
    s[1] = 0.1f * (0.0375f * (-1.0f * speed) * (10 - rand() % 5));
    sceVu0ApplyMatrix(s, m, s);
    return PawSmoke(p, s, 1.5f, 10, c, 0x400, 0x40);
}
ccEffect* effIceRock(float* p, float* r, float v, float s, int n)
{
    ccEffect* eff;
    float a[4];
    float scale[4];
    float m[4][4];
    int rn;
    int i;

    scale[0] = scale[1] = scale[2] = s;
    scale[3] = 1.0f;
    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect(rn % 4 + 15, 0);
        if (eff) {
            eff->lifeTime = 90;
            sceVu0CopyVector(eff->pos, p);
            sceVu0CopyVector(eff->scale, scale);
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->speed[2] *= 0.6f;
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0xF00;
            eff->rotSpeed[2] = (rn >> 8) & 0xF00;
            static_cast<ccClump*>(eff->effPtr)->SetFogSw(1);
        }
    }
    return eff;
}
int effOpenBox(float* pos)
{
    ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[94], 0, 0, 0, 0);

    sceVu0CopyVector(gp->pos, pos);
    startParticleGenerator(gp);
    return 1;
}

ccEffect* effResurrect(ccChar* tp)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    float pos[4];

    eff = effc->NewEffect(-1, 0);
    if (eff) {
        eff->lifeTime = 120;
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->temp[0].f = 0.5f * tp->base->height;
        gp = new ccParticleGenerator(&particleGeneratorTbl[61], 0, 0, 0, 0);
        ZeroVector(pos);
        pos[2] = 100.0f + tp->base->height;
        sceVu0CopyVector(gp->offset, pos);
        SetSyncPos(gp, PosOf(tp));
        startParticleGenerator(gp);
    }
    return eff;
}

ccEffect* effCure(ccChar* tp)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    float pos[4];

    eff = effc->NewEffect(-2, 0);
    if (eff) {
        eff->lifeTime = 120;
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->temp[0].f = 0.5f * tp->base->height;
        gp = new ccParticleGenerator(&particleGeneratorTbl[107], 0, 0, 0, 0);
        ZeroVector(pos);
        pos[2] = 100.0f + tp->base->height;
        sceVu0CopyVector(gp->offset, pos);
        SetSyncPos(gp, PosOf(tp));
        startParticleGenerator(gp);
    }
    return eff;
}

ccEffect* effSanity(ccChar* tp)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    float pos[4];

    eff = effc->NewEffect(-3, 0);
    if (eff) {
        eff->lifeTime = 120;
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->temp[0].f = 0.5f * tp->base->height;
        gp = new ccParticleGenerator(&particleGeneratorTbl[108], 0, 0, 0, 0);
        ZeroVector(pos);
        pos[2] = 100.0f + tp->base->height;
        sceVu0CopyVector(gp->offset, pos);
        SetSyncPos(gp, PosOf(tp));
        startParticleGenerator(gp);
    }
    return eff;
}

ccEffect* effProtect(ccChar* target, int sw, int size)
{
    ccEffect* eff;
    int t;

    if (size == -1) {
        switch (ccCheckObjectSize(target)) {
        case 4:
            size = 0;
            break;
        case 3:
            size = 1;
            break;
        case 1:
            size = 2;
            break;
        }
    }
    if (sw) {
        switch (size) {
        case 0:
        case 1:
        case 2:
            t = size + 0x16;
            break;
        }
    }
    else {
        switch (size) {
        case 0:
        case 1:
        case 2:
            t = size + 0x13;
            break;
        }
    }
    eff = effc->NewEffect(t, 0);
    if (eff) {
        sceVu0CopyVector(eff->pos, target->pos);
        eff->targetPtr = target;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->posPtr = (float (*)[4])target->pos;
        if (sw) {
            ccSeOn3D(0x50, eff->pos);
        }
    }
    return eff;
}
ccEffect* effVirusCrystal(float* pos)
{
    ccEffect* eff;

    eff = effc->NewEffect(-4, 0);
    if (eff) {
        eff->lifeTime = 60;
        sceVu0CopyVector(eff->pos, pos);
        ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[109], 0, 0, 0, 0);
        sceVu0CopyVector(gp->pos, pos);
        startParticleGenerator(gp);
    }
    return eff;
}

#ifdef NON_MATCHING
// Retail colors the clut flag before the direction and count parameters.
ccEffect* effWoodFragment(float* p, float* d, float v, float r, int n, int c)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD(rn % 0x3000 + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, d);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect((rn & 0xF) % 3 + 0x19, 0);
        if (eff) {
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0x3C00;
            eff->rotSpeed[2] = (rn >> 8) & 0x3C00;
            eff->rot[0] += DEG2RAD(eff->rotSpeed[0] * 3);
            eff->rot[2] += DEG2RAD(eff->rotSpeed[2] * 3);
            sceVu0Normalize(a, eff->speed);
            sceVu0ScaleVector(a, a, r * ((100.0f - (rn >> 16) % 50) / 100.0f));
            sceVu0AddVector(a, a, p);
            eff->lifeTime = 90;
            sceVu0CopyVector(eff->pos, a);
            if (c) {
                static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                static_cast<ccClump*>(eff->effPtr)->ChangeClut(WoodClt2, WoodClt1);
            }
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effWoodFragment__FPfPfffii);
#endif

#ifdef NON_MATCHING
// Retail colors the clut flag before the direction and count parameters.
ccEffect* effEggshellFragment(float* p, float* d, float v, float r, int n, int c)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD(rn % 0x3000 + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, d);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect((rn & 0xF) % 3 + 0x8a, 0);
        if (eff) {
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0x3C00;
            eff->rotSpeed[2] = (rn >> 8) & 0x3C00;
            eff->rot[0] += DEG2RAD(eff->rotSpeed[0] * 3);
            eff->rot[2] += DEG2RAD(eff->rotSpeed[2] * 3);
            sceVu0Normalize(a, eff->speed);
            sceVu0ScaleVector(a, a, r * ((100.0f - (rn >> 16) % 50) / 100.0f));
            sceVu0AddVector(a, a, p);
            eff->lifeTime = 90;
            sceVu0CopyVector(eff->pos, a);
            if (c) {
                static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                static_cast<ccClump*>(eff->effPtr)->ChangeClut(WoodClt2, WoodClt1);
            }
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effEggshellFragment__FPfPfffii);
#endif

#ifdef NON_MATCHING
// Retail colors the clut flag before the direction and count parameters.
ccEffect* effPotFragment(float* p, float* d, float v, float r, int n, int c)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD(rn % 0x3000 + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, d);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect((rn & 0xF) % 3 + 0x8e, 0);
        if (eff) {
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0x3C00;
            eff->rotSpeed[2] = (rn >> 8) & 0x3C00;
            eff->rot[0] += DEG2RAD(eff->rotSpeed[0] * 3);
            eff->rot[2] += DEG2RAD(eff->rotSpeed[2] * 3);
            sceVu0Normalize(a, eff->speed);
            sceVu0ScaleVector(a, a, r * ((100.0f - (rn >> 16) % 50) / 100.0f));
            sceVu0AddVector(a, a, p);
            eff->lifeTime = 90;
            sceVu0CopyVector(eff->pos, a);
            if (c) {
                static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                static_cast<ccClump*>(eff->effPtr)->ChangeClut(WoodClt2, WoodClt1);
            }
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effPotFragment__FPfPfffii);
#endif

#ifdef NON_MATCHING
// Retail colors the clut flag before the direction and count parameters.
ccEffect* effBoneFragment(float* p, float* d, float v, float r, int n, int c)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD(rn % 0x3000 + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, d);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect((rn & 0xF) % 3 + 0x92, 0);
        if (eff) {
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0x3C00;
            eff->rotSpeed[2] = (rn >> 8) & 0x3C00;
            eff->rot[0] += DEG2RAD(eff->rotSpeed[0] * 3);
            eff->rot[2] += DEG2RAD(eff->rotSpeed[2] * 3);
            sceVu0Normalize(a, eff->speed);
            sceVu0ScaleVector(a, a, r * ((100.0f - (rn >> 16) % 50) / 100.0f));
            sceVu0AddVector(a, a, p);
            eff->lifeTime = 90;
            sceVu0CopyVector(eff->pos, a);
            if (c) {
                static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                static_cast<ccClump*>(eff->effPtr)->ChangeClut(WoodClt2, WoodClt1);
            }
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effBoneFragment__FPfPfffii);
#endif

#pragma opt_propagation off
int effCrushBarrel(float* p, int c)
{
    float pp[4];
    float tt[4];
    int n = 15;
    float r = 50.0f;
    float v = 18.0f;
    ccParticleGenerator* gp;

    sceVu0CopyVector(pp, p);
    pp[2] += r;
    ZeroVector(tt);
    tt[0] = DEG2RAD(-0x4000);
    effWoodFragment(p, tt, v, r, n, c);
    gp = new ccParticleGenerator(&particleGeneratorTbl[110], 0, 0, 0, 0);
    if (gp) {
        sceVu0CopyVector(gp->pos, p);
        startParticleGenerator(gp);
    }
    return 1;
}

int effCrushEgg(float* p, int c)
{
    float pp[4];
    float tt[4];
    int n = 15;
    float r = 50.0f;
    float v = 18.0f;
    ccParticleGenerator* gp;

    sceVu0CopyVector(pp, p);
    pp[2] += r;
    ZeroVector(tt);
    tt[0] = DEG2RAD(-0x4000);
    effEggshellFragment(p, tt, v, r, n, c);
    gp = new ccParticleGenerator(&particleGeneratorTbl[110], 0, 0, 0, 0);
    if (gp) {
        sceVu0CopyVector(gp->pos, p);
        startParticleGenerator(gp);
    }
    return 1;
}

int effCrushPot(float* p, int c)
{
    float pp[4];
    float tt[4];
    int n = 15;
    float r = 50.0f;
    float v = 18.0f;
    ccParticleGenerator* gp;

    sceVu0CopyVector(pp, p);
    pp[2] += r;
    ZeroVector(tt);
    tt[0] = DEG2RAD(-0x4000);
    effPotFragment(p, tt, v, r, n, c);
    gp = new ccParticleGenerator(&particleGeneratorTbl[110], 0, 0, 0, 0);
    if (gp) {
        sceVu0CopyVector(gp->pos, p);
        startParticleGenerator(gp);
    }
    return 1;
}

int effCrushCorpse(float* p, int c)
{
    float pp[4];
    float tt[4];
    int n = 15;
    float r = 50.0f;
    float v = 18.0f;
    ccParticleGenerator* gp;

    sceVu0CopyVector(pp, p);
    pp[2] += r;
    ZeroVector(tt);
    tt[0] = DEG2RAD(-0x4000);
    effBoneFragment(p, tt, v, r, n, c);
    gp = new ccParticleGenerator(&particleGeneratorTbl[110], 0, 0, 0, 0);
    if (gp) {
        sceVu0CopyVector(gp->pos, p);
        startParticleGenerator(gp);
    }
    return 1;
}
ccEffect* effOpenTrapBox(float* p, int bc, int sc)
{
    float pp[4];
    float tt[4];
    int n = 15;
    int m;
    float r = 50.0f;
    float v = 18.0f;
    ccEffect* eff;
    ccParticleGenerator* gp;

    eff = effc->NewEffect(-5, 0);
    if (eff) {
        eff->lifeTime = 5;
        sceVu0CopyVector(eff->pos, p);
        if (sc == 0) {
            m = 1;
        }
        else {
            m = 0;
        }
        eff->param = m;
        sceVu0CopyVector(pp, p);
        pp[2] += r;
        if (bc) {
            ZeroVector(tt);
            tt[0] = DEG2RAD(-0x4000);
            effWoodFragment(p, tt, v, r, n, bc);
        }
        gp = new ccParticleGenerator(&particleGeneratorTbl[sc + 110], 0, 0, 0, 0);
        if (gp) {
            sceVu0CopyVector(gp->pos, p);
            startParticleGenerator(gp);
        }
        ccSeOn3D(0x27, p);
    }
    return eff;
}
#pragma opt_propagation reset

ccEffect* effRemoveTrap(float* p, int t1, int t2)
{
    int tx1 = 0x65;
    int tx2 = 0x76;
    ccEffect* eff;
    ccParticleGenerator* gp;

    if (t1 != -1) {
        tx1 = t1;
    }
    if (t2 != -1) {
        tx2 = t2;
    }
    eff = effc->NewEffect(-6, 0);
    if (eff) {
        eff->lifeTime = 5;
        sceVu0CopyVector(eff->pos, p);
        eff->param = tx2;
        gp = new ccParticleGenerator(&particleGeneratorTbl[118], 0, 0, 0, 0);
        sceVu0CopyVector(gp->pos, p);
        gp->pTexMod = tx1;
        startParticleGenerator(gp);
    }
    return eff;
}

int effFountain(float* p, int* sw)
{
    ccParticleGenerator* gp;

    gp = new ccParticleGenerator(&particleGeneratorTbl[120], 0, 0, 0, 0);
    sceVu0CopyVector(gp->pos, p);
    gp->syncSW = sw;
    startParticleGenerator(gp);
    gp = new ccParticleGenerator(&particleGeneratorTbl[121], 0, 0, 0, 0);
    sceVu0CopyVector(gp->pos, p);
    gp->syncSW = sw;
    startParticleGenerator(gp);
    return 1;
}

int effBossRoomEntrance(float* p, int* sw)
{
    ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[122], 0, 0, 0, 0);

    if (gp) {
        sceVu0CopyVector(gp->pos, p);
        gp->syncSW = sw;
        startParticleGenerator(gp);
    }
    return 1;
}

int effDungeonEntrance(float* p, int* sw, int col)
{
    ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[238], 0, 0, 0, 0);
    int tx;

    if (gp) {
        sceVu0CopyVector(gp->pos, p);
        gp->syncSW = sw;
        tx = effDungeonEntranceColor[col];
        if (tx != -1) {
            gp->pTexMod = tx;
        }
        startParticleGenerator(gp);
    }
    return 1;
}

int effUseSymbol(float* p)
{
    ccParticleGenerator* gp;

    gp = new ccParticleGenerator(&particleGeneratorTbl[123], 0, 0, 0, 0);
    sceVu0CopyVector(gp->pos, p);
    startParticleGenerator(gp);
    gp = new ccParticleGenerator(&particleGeneratorTbl[124], 0, 0, 0, 0);
    sceVu0CopyVector(gp->pos, p);
    startParticleGenerator(gp);
    return 1;
}

int effStatueOfGod(float* p, int* sw)
{
    ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[125], 0, 0, 0, 0);

    sceVu0CopyVector(gp->pos, p);
    gp->syncSW = sw;
    startParticleGenerator(gp);
    return 1;
}

#ifdef NON_MATCHING
// The parameter and effect pointer take swapped saved registers.
ccEffect* effEvolvePG(ccChar* tp)
{
    ccEffect* eff = effc->NewEffect(-7, 0);

    if (eff) {
        eff->lifeTime = 120;
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effEvolvePG__FP6ccChar);
#endif

int effGrowPG(ccChar* tp)
{
    ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[129], 0, 0, 0, 0);
    float p[4];

    sceVu0CopyVector(p, tp->pos);
    p[2] = 0.5f * tp->base->height;
    sceVu0CopyVector(gp->pos, p);
    startParticleGenerator(gp);
    return 1;
}

int effMagicAttackSign(ccChar* tp, int atr)
{
    ccParticleGenerator* gp;
    float pp[4];
    int p1;
    int p2;

    switch (atr) {
    case 0x4:
        p1 = 0x88;
        p2 = 0x8C;
        break;
    case 0x8:
        p1 = 0x82;
        p2 = 0x89;
        break;
    case 0x10:
        p1 = 0x83;
        p2 = 0x8B;
        break;
    case 0x20:
        p1 = 0x85;
        p2 = 0x8A;
        break;
    case 0x40:
        p1 = 0x84;
        p2 = 0x8C;
        break;
    case 0x80:
        p1 = 0x86;
        p2 = 0x8D;
        break;
    default:
        return 0;
    }
    gp = new ccParticleGenerator(&particleGeneratorTbl[p1], 0, 0, 0, 0);
    ZeroVector(pp);
    pp[2] = 20.0f;
    sceVu0CopyVector(gp->offset, pp);
    SetSyncPos(gp, PosOf(tp));
    startParticleGenerator(gp);
    gp = new ccParticleGenerator(&particleGeneratorTbl[p2], 0, 0, 0, 0);
    SetSyncPos(gp, PosOf(tp));
    startParticleGenerator(gp);
    return 1;
}
#ifdef NON_MATCHING
// Retail colors the selector and loop locals in a different order.
ccEffect* effUpheavalFragment(sceVu0FVECTOR p, sceVu0FVECTOR r, float v, int n, int atr)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int life = -1;
    int p1;
    int p2 = -1;
    int p3 = -1;
    ccEff* tex;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD(0x1800 - (rn & 0xFC0));
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        switch (atr) {
        case 0:
            p1 = (rand() >> 3) % 4 + 0x2A;
            life = 45;
            break;
        case 1:
            p1 = (rand() >> 3) % 4 + 0x2E;
            life = 45;
            break;
        case 2:
            p1 = 0x32;
            p2 = (rand() >> 3) % 4;
            life = 25;
            break;
        case 3:
            p1 = 0x33;
            p2 = 0x97;
            p3 = 0x96;
            life = 25;
            break;
        }
        eff = effc->NewEffect(p1, 0);
        if (eff) {
            eff->lifeTime = life;
            sceVu0CopyVector(eff->pos, p);
            if (atr == 2) {
                tex = static_cast<ccEff*>(eff->effPtr);
                tex->patNum = p2;
                tex->rotate = DEG2RAD((rand() >> 3) & 0xF800);
            }
            if (atr == 3) {
                static_cast<ccEff*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(p3));
            }
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0x3C0;
            eff->rotSpeed[2] = (rn >> 8) & 0x3C0;
            if (atr == 0) {
                sceVu0ScaleVector(a, oneVector, 0.3f);
                sceVu0CopyVector(eff->scale, a);
            }
            if (atr == 1) {
                sceVu0ScaleVector(a, oneVector, 0.3f);
                sceVu0CopyVector(eff->scale, a);
            }
            if (atr == 0 || atr == 1) {
                static_cast<ccClump*>(eff->effPtr)->SetFogSw(1);
            }
            if (atr == 2) {
                tex = static_cast<ccEff*>(eff->effPtr);
                tex->SetPrim((tex->GetPrim() & ~0x20) | 0x20);
            }
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effUpheavalFragment__FPfPffii);
#endif
ccEffect* effUpheavalFlash(float* p, sceVu0FVECTOR r, float v, int n, int atr)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int p1;
    int p2 = -1;
    int p3 = -1;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD(0x1800 - (rn & 0xFC0));
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        switch (atr) {
        case 0:
            p1 = 0x34;
            p2 = 0x79;
            p3 = 0x76;
            break;
        case 1:
            p1 = 0x35;
            break;
        case 2:
            p1 = 0x36;
            p2 = 0x77;
            p3 = 0x76;
            break;
        case 3:
            p1 = 0x37;
            p2 = 0x78;
            p3 = 0x76;
            break;
        }
        eff = effc->NewEffect(p1, 0);
        if (eff) {
            sceVu0CopyVector(eff->pos, p);
            eff->lifeTime = 25;
            static_cast<ccEff*>(eff->effPtr)->patNum = (rand() >> 3) % 4;
            if (p2 != -1) {
                static_cast<ccEff*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(p3));
            }
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0x3C0;
            eff->rotSpeed[2] = (rn >> 8) & 0x3C0;
        }
    }
    return eff;
}
ccEffect* effSummonsRing(float* p, int atr, int lvl, int sw)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    int p1;
    int p2;

    eff = effc->NewEffect(0x38, 0);
    if (eff) {
        eff->lifeTime = 40;
        switch (atr) {
        case 0x4:
            p1 = 0;
            p2 = 0xA7;
            break;
        case 0x8:
            p1 = 1;
            p2 = 0;
            break;
        case 0x10:
            p1 = 2;
            p2 = 0xA2;
            break;
        case 0x20:
            p1 = 3;
            p2 = 0xA4;
            break;
        case 0x40:
            p1 = 4;
            p2 = 0xA3;
            break;
        case 0x80:
            p1 = 5;
            p2 = 0xA5;
            break;
        default:
            p1 = 6;
            p2 = 0xA6;
            break;
        }
        eff->param = atr;
        eff->level = lvl;
        sceVu0CopyVector(eff->pos, p);
        eff->flags = sw;
        if (p2) {
            static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
            static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(0xA1));
        }
        gp = new ccParticleGenerator(&particleGeneratorTbl[p1 + 150], 0, 0, 0, 0);
        sceVu0CopyVector(gp->pos, p);
        startParticleGenerator(gp);
    }
    return eff;
}
ccEffect* effSummonsElement(float* p, float ofs, float dd, int atr, int sp)
{
    ccEffect* eff;
    float pos[4];
    int p2;

    switch (atr) {
    case 0x4:
        p2 = 0x39;
        break;
    case 0x8:
        p2 = 0x3A;
        break;
    case 0x10:
        p2 = 0x3B;
        break;
    case 0x20:
        p2 = 0x3C;
        break;
    case 0x40:
        p2 = 0x3D;
        break;
    case 0x80:
        p2 = 0x3E;
        break;
    default:
        p2 = 0x3F;
        if (sp == 1) {
            p2 = 0xA4;
        }
        if (sp == 2) {
            p2 = 0xA5;
        }
        break;
    }
    eff = effc->NewEffect(p2, 0);
    if (eff) {
        eff->lifeTime = 65;
        sceVu0CopyVector(eff->pos, p);
        pos[0] = 0.5f * ofs;
        pos[1] = 50.0f + pos[0];
        pos[0] = pos[0] + p[2];
        sceVu0CopyVector(eff->offset, pos);
        eff->rotSpeed[2] = RAD2DEG(dd);
    }
    return eff;
}
ccEffect* effSummonsShockWave(float* p, int atr, int lvl)
{
    ccEffect* eff;
    int i;
    int p1;
    int p2;

    for (i = 0; i < 3; i++) {
        eff = effc->NewEffect(0x40, 0);
        if (eff) {
            eff->lifeTime = 20;
            switch (atr) {
            case 0x4:
                p2 = 0xDF;
                break;
            case 0x8:
                p2 = 0;
                break;
            case 0x10:
                p2 = 0xDA;
                break;
            case 0x20:
                p2 = 0xDC;
                break;
            case 0x40:
                p2 = 0xDB;
                break;
            case 0x80:
                p2 = 0xDD;
                break;
            default:
                p2 = 0xDE;
                break;
            }
            eff->param = i;
            eff->level = lvl;
            sceVu0CopyVector(eff->pos, p);
            if (p2) {
                static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(0xD9));
            }
        }
    }
    eff = effc->NewEffect(0x41, 0);
    if (eff) {
        eff->lifeTime = 40;
        switch (atr) {
        case 0x4:
            p2 = 0xD8;
            break;
        case 0x8:
            p2 = 0;
            break;
        case 0x10:
            p2 = 0xD3;
            break;
        case 0x20:
            p2 = 0xD5;
            break;
        case 0x40:
            p2 = 0xD4;
            break;
        case 0x80:
            p2 = 0xD6;
            break;
        default:
            p2 = 0xD7;
            break;
        }
        sceVu0CopyVector(eff->pos, p);
        if (p2) {
            static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
            static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(0xD2));
        }
    }
    return eff;
}
ccEffect* effSmmonsFragment(float* p, float* r, float v, int num, int atr)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int t;
    int p1;
    int p2;
    ccEff* tex;

    for (i = 0; i < num; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD(0x1800 - (rn & 0xFC0));
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        t = 0;
        switch (atr) {
        case 0x4:
            p1 = (rand() >> 3) % 4 + 0x42;
            break;
        case 0x8:
            p1 = (rand() >> 3) % 4 + 0x46;
            break;
        case 0x10:
            p1 = 0x4A;
            p2 = 0x9B;
            t = 1;
            break;
        case 0x20:
            p1 = 0x4B;
            p2 = (rand() >> 3) % 4;
            t = 2;
            break;
        case 0x40:
            p1 = 0x4C;
            break;
        case 0x80:
            p1 = 0x4D;
            break;
        default:
            p1 = 0x4E;
            break;
        }
        eff = effc->NewEffect(p1, 0);
        if (eff) {
            eff->lifeTime = 45;
            sceVu0CopyVector(eff->pos, p);
            if (t == 1) {
                static_cast<ccEff*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(0x9A));
            }
            if (t == 2) {
                static_cast<ccEff*>(eff->effPtr)->patNum = p2;
            }
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0x3C0;
            eff->rotSpeed[2] = (rn >> 8) & 0x3C0;
            if (atr == 0x4) {
                sceVu0ScaleVector(a, oneVector, 0.3f);
                sceVu0CopyVector(eff->scale, a);
            }
            if (atr == 0x8) {
                sceVu0ScaleVector(a, oneVector, 0.3f);
                sceVu0CopyVector(eff->scale, a);
            }
            if (atr == 0x20) {
                tex = static_cast<ccEff*>(eff->effPtr);
                tex->rotate = DEG2RAD((rand() >> 3) & 0xF800);
            }
            switch (atr & 0xFC) {
            case 0x4:
            case 0x8:
                static_cast<ccClump*>(eff->effPtr)->SetFogSw(1);
                break;
            }
        }
    }
    return eff;
}
#ifdef NON_MATCHING
// The effSmokeLeaf call's float-argument order follows that callee's compiled registers.
ccEffect* effPhysicalSkillHitShockWave(float* p, int atr)
{
    ccEffect* eff;
    float sp[4];
    int i;
    int p1;
    int p2;
    int p3;
    int af = 1;

    ZeroVector(sp);
    sp[0] = DEG2RAD(-0x4000);
    switch (atr) {
    case 0x4:
        p1 = 0xA7;
        p2 = 0xDB;
        p3 = 0xD4;
        effSmokeRock(p, sp, 30.0f, 0, 8, -1);
        break;
    case 0x8:
        p1 = 0;
        p2 = 0;
        p3 = 0;
        effSmokeIce(p, sp, 30.0f, 0.5f, 8);
        break;
    case 0x10:
        p1 = 0xA2;
        p2 = 0xDA;
        p3 = 0xD3;
        effSmokeSparks(p, sp, 30.0f, 2.0f, 8);
        break;
    case 0x20:
        p1 = 0xA4;
        p2 = 0xDC;
        p3 = 0xD5;
        effSmokeLeaf(p, sp, 30.0f, 1.0f, 16);
        break;
    case 0x40:
        p1 = 0xA3;
        p2 = 0xDB;
        p3 = 0xD4;
        effSmokeElectric(p, sp, 30.0f, 1.0f, 16);
        break;
    case 0x80:
        p1 = 0xA5;
        p2 = 0xDD;
        p3 = 0xD6;
        effSmokeSmoke(p, sp, 30.0f, 2.0f, 8);
        break;
    default:
        p1 = 0xA6;
        p2 = 0xDE;
        p3 = 0xD7;
        af = 0;
        break;
    }
    if (af) {
        effRadiateSomething(p, sp, 30.0f, atr, 8);
    }
    if (checkCameraShakeRange(p)) {
        cameraShake(0, 2, 10, 0);
    }
    ccSeOn3D(0x23, p);
    for (i = 0; i < 5; i++) {
        switch (i) {
        case 0:
            eff = effc->NewEffect(0x4F, 0);
            if (eff) {
                eff->lifeTime = 15;
                eff->param = i;
                eff->level = 1;
                sceVu0CopyVector(eff->pos, p);
                if (p1) {
                    static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                    static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p1), (ccClutChunk*)ccParticleAdrs(0xA1));
                }
            }
            break;
        case 1:
        case 2:
            eff = effc->NewEffect(0x50, 0);
            if (eff) {
                eff->lifeTime = 15;
                eff->param = i - 1;
                eff->level = 1;
                sceVu0CopyVector(eff->pos, p);
                if (p2) {
                    static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                    static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(0xD9));
                }
            }
            break;
        case 3:
        case 4:
            eff = effc->NewEffect(0x51, 0);
            if (eff) {
                eff->lifeTime = 20;
                eff->param = i - 3;
                eff->level = 1;
                sceVu0CopyVector(eff->pos, p);
                if (p3) {
                    static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                    static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p3), (ccClutChunk*)ccParticleAdrs(0xD2));
                }
            }
            break;
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effPhysicalSkillHitShockWave__FPfi);
#endif
ccEffect* effSkillExecRing(ccChar* tp, float* ofst, int atr, int flag)
{
    ccEffect* eff;
    int p2;

    switch (atr & 0xFC) {
    case 0x4:
        p2 = 0xC8;
        break;
    case 0x8:
        p2 = 0xC6;
        break;
    case 0x10:
        p2 = 0xC7;
        break;
    case 0x20:
        p2 = 0;
        break;
    case 0x40:
        p2 = 0xC8;
        break;
    case 0x80:
        p2 = 0xC9;
        break;
    default:
        p2 = 0xCB;
        break;
    }
    eff = effc->NewEffect(0x52, 0);
    if (eff) {
        eff->lifeTime = 20;
        eff->param = flag;
        sceVu0CopyVector(eff->offset, ofst);
        eff->posPtr = (float (*)[4])tp->pos;
        if (p2) {
            static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
            static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(0xC5));
        }
    }
    return eff;
}
ccEffect* effSkillExecForceRing(ccChar* tp, int atr, int flag)
{
    ccEffect* eff;
    int p2;

    switch (atr & 0xFC) {
    case 0x4:
        p2 = 0xB5;
        break;
    case 0x8:
        p2 = 0;
        break;
    case 0x10:
        p2 = 0xB0;
        break;
    case 0x20:
        p2 = 0xB2;
        break;
    case 0x40:
        p2 = 0xB1;
        break;
    case 0x80:
        p2 = 0xB3;
        break;
    default:
        p2 = 0xB4;
        break;
    }
    eff = effc->NewEffect(0x53, 0);
    if (eff) {
        eff->lifeTime = 30;
        eff->param = flag;
        eff->posPtr = (float (*)[4])tp->pos;
        if (p2) {
            static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
            static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(0xAF));
        }
    }
    return eff;
}
ccEffect* effSkillExecForceRing2(ccChar* tp, int atr, int flag)
{
    ccEffect* eff;
    int p2;

    switch (atr & 0xFC) {
    case 0x4:
        p2 = 0xA7;
        break;
    case 0x8:
        p2 = 0;
        break;
    case 0x10:
        p2 = 0xA2;
        break;
    case 0x20:
        p2 = 0xA4;
        break;
    case 0x40:
        p2 = 0xA3;
        break;
    case 0x80:
        p2 = 0xA5;
        break;
    default:
        p2 = 0xA6;
        break;
    }
    eff = effc->NewEffect(0x54, 0);
    if (eff) {
        eff->lifeTime = 30;
        eff->param = flag;
        eff->posPtr = (float (*)[4])tp->pos;
        if (p2) {
            static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
            static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(p2), (ccClutChunk*)ccParticleAdrs(0xA1));
        }
    }
    return eff;
}
ccEffect* effSkillExecSummonsCircle(ccChar* tp, float* ofst, int atr, int flag)
{
    ccEffect* eff;
    int p2;

    switch (atr & 0xFC) {
    case 0x4:
        p2 = 0xE6;
        break;
    case 0x8:
        p2 = 0;
        break;
    case 0x10:
        p2 = 0xE1;
        break;
    case 0x20:
        p2 = 0xE3;
        break;
    case 0x40:
        p2 = 0xE2;
        break;
    case 0x80:
        p2 = 0xE4;
        break;
    default:
        p2 = 0xE5;
        break;
    }
    eff = effc->NewEffect(0x55, 0);
    if (eff) {
        eff->lifeTime = 25;
        eff->param = flag;
        sceVu0CopyVector(eff->offset, ofst);
        eff->posPtr = (float (*)[4])tp->pos;
        if (p2) {
            SetEffClut(eff->effPtr, (ccClutChunk*)ccParticleAdrs(p2));
        }
    }
    return eff;
}
ccEffect* effSkillExecCircle(ccChar* tp, float* ofst, int atr, int flag)
{
    ccEffect* eff;
    int p2;

    switch (atr & 0xFC) {
    case 0x4:
        p2 = 0x82;
        break;
    case 0x8:
        p2 = 0x7E;
        break;
    case 0x10:
        p2 = 0x7F;
        break;
    case 0x20:
        p2 = 0;
        break;
    case 0x40:
        p2 = 0x80;
        break;
    case 0x80:
        p2 = 0x81;
        break;
    default:
        p2 = 0x83;
        break;
    }
    eff = effc->NewEffect(0x56, 0);
    if (eff) {
        eff->lifeTime = 25;
        eff->param = flag;
        sceVu0CopyVector(eff->offset, ofst);
        eff->posPtr = (float (*)[4])tp->pos;
        if (p2) {
            SetEffClut(eff->effPtr, (ccClutChunk*)ccParticleAdrs(p2));
        }
    }
    return eff;
}
ccEffect* effSkillStart(ccChar* tp, int id, int item, int sw)
{
    return effSkillStart(tp, ccGetSkillParam(id), item, sw);
}

ccEffect* effSkillStart(ccChar* tp, ccSkillParam* skp, int item, int sw)
{
    ccParticleGenerator* gp;
    ccEffect* eff;
    float pos[4];
    int atr;
    int p1;

    atr = skp->type;
    if (ccSkillCheckType(skp)) {
        if (sw) {
            p1 = 0xB2;
        }
        else {
            p1 = 0xA4;
        }
    }
    else if (sw) {
        p1 = 0xAB;
    }
    else {
        p1 = 0x9D;
    }
    switch (atr & 0xFC) {
    case 0x4:
        break;
    case 0x8:
        p1 += 1;
        break;
    case 0x10:
        p1 += 2;
        break;
    case 0x20:
        p1 += 3;
        break;
    case 0x40:
        p1 += 4;
        break;
    case 0x80:
        p1 += 5;
        break;
    default:
        p1 += 6;
        break;
    }
    gp = new ccParticleGenerator(&particleGeneratorTbl[p1], 0, 0, 0, 0);
    if (gp) {
        ZeroVector(pos);
        if (sw) {
            pos[2] = tp->base->height;
        }
        sceVu0CopyVector(gp->offset, pos);
        SetSyncPos(gp, PosOf(tp));
        startParticleGenerator(gp);
    }
    ZeroVector(pos);
    pos[2] = tp->base->height;
    effSkillExecRing(tp, pos, atr, sw);
    if (sw) {
        p1 = -13;
    }
    else {
        p1 = -12;
    }
    eff = effc->NewEffect(p1, 0);
    if (eff) {
        eff->lifeTime = 7;
        eff->param = atr;
        eff->flags = ccSkillCheckType(skp);
        sceVu0CopyVector(eff->offset, pos);
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
    }
    if (!item) {
        effSkillExecForceRing2(tp, atr, sw);
        effSkillExecForceRing(tp, atr, sw);
    }
    sceVu0CopyVector(pos, tp->pos);
    if (tp->base->type & 0x0700000F) {
        ccSeOn3D(0x68, pos);
    }
    else if (tp->base->type & 0xE0) {
        ccSeOn3D(0x9F, pos);
    }
    return eff;
}
ccEffect* effSkillStartEffect(ccChar* tp, int atr, int sw)
{
    ccParticleGenerator* gp;
    ccEffect* eff;
    float pos[4];
    int p1;

    if (sw) {
        p1 = 0xB2;
    }
    else {
        p1 = 0xA4;
    }
    switch (atr & 0xFC) {
    case 0x4:
        break;
    case 0x8:
        p1 += 1;
        break;
    case 0x10:
        p1 += 2;
        break;
    case 0x20:
        p1 += 3;
        break;
    case 0x40:
        p1 += 4;
        break;
    case 0x80:
        p1 += 5;
        break;
    default:
        p1 += 6;
        break;
    }
    gp = new ccParticleGenerator(&particleGeneratorTbl[p1], 0, 0, 0, 0);
    if (gp) {
        ZeroVector(pos);
        if (sw) {
            pos[2] = tp->base->height;
        }
        sceVu0CopyVector(gp->offset, pos);
        SetSyncPos(gp, PosOf(tp));
        startParticleGenerator(gp);
    }
    ZeroVector(pos);
    pos[2] = tp->base->height;
    effSkillExecRing(tp, pos, atr, sw);
    if (sw) {
        p1 = -13;
    }
    else {
        p1 = -12;
    }
    eff = effc->NewEffect(p1, 0);
    if (eff) {
        eff->lifeTime = 7;
        eff->param = atr;
        eff->flags = 1;
        sceVu0CopyVector(eff->offset, pos);
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
    }
    effSkillExecForceRing2(tp, atr, sw);
    effSkillExecForceRing(tp, atr, sw);
    sceVu0CopyVector(pos, tp->pos);
    if (tp->base->type & 0x0700000F) {
        ccSeOn3D(0x68, pos);
    }
    else if (tp->base->type & 0xE0) {
        ccSeOn3D(0x9F, pos);
    }
    return eff;
}
ccEffect* effSkillTornadeRings(ccChar* tp, int atr, int level)
{
    float tt[4];

    if (ccCheckTarget(tp)) {
        sceVu0CopyVector(tt, tp->pos);
        return effSkillTornadeRingsPos(tt, atr, level);
    }
    return 0;
}

#ifdef NON_MATCHING
// Retail swaps the effect pointer and last CLUT selector registers.
ccEffect* effSkillTornadeRingsPos(float* tpos, int atr, int level)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    float p[4];
    int i;
    int c1;
    int c2;
    int c3;
    int tx;

    switch (atr & 0xFC) {
    case 0x4:
        c1 = 0xB5;
        c2 = 0xDF;
        c3 = 0xD8;
        tx = 0x72;
        break;
    case 0x8:
        c1 = 0;
        c2 = 0;
        c3 = 0;
        tx = 0x6E;
        break;
    case 0x10:
        c1 = 0xB0;
        c2 = 0xDA;
        c3 = 0xD3;
        tx = 0x97;
        break;
    case 0x20:
        c1 = 0xB2;
        c2 = 0xDC;
        c3 = 0xD5;
        tx = 0x99;
        break;
    case 0x40:
        c1 = 0xB1;
        c2 = 0xDB;
        c3 = 0xD4;
        tx = 0x98;
        break;
    }
    eff = effc->NewEffect(0x59, 0);
    if (eff) {
        eff->lifeTime = 60;
        eff->param = level - 1;
        eff->temp[0].i = 1;
        sceVu0CopyVector(eff->posT, tpos);
        sceVu0CopyVector(eff->pos, tpos);
        if (c1) {
            static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
            static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(c1), (ccClutChunk*)ccParticleAdrs(0xAF));
        }
    }
    for (i = 0; i < 2; i++) {
        eff = effc->NewEffect(0x5A, 0);
        if (eff) {
            eff->lifeTime = 60;
            eff->param = level - 1;
            eff->flags = i;
            eff->temp[0].i = 1;
            sceVu0CopyVector(eff->posT, tpos);
            sceVu0CopyVector(eff->pos, tpos);
            if (c2) {
                static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(c2), (ccClutChunk*)ccParticleAdrs(0xD9));
            }
        }
    }
    for (i = 0; i < 4; i++) {
        eff = effc->NewEffect(0x5B, 0);
        if (eff) {
            eff->lifeTime = 60;
            eff->param = level - 1;
            eff->flags = i;
            eff->temp[0].i = 1;
            sceVu0CopyVector(eff->posT, tpos);
            sceVu0CopyVector(eff->pos, tpos);
            if (c3) {
                static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(c3), (ccClutChunk*)ccParticleAdrs(0xD2));
            }
        }
    }
    if (level >= 2) {
        gp = new ccParticleGenerator(&particleGeneratorTbl[level + 191], &skillTornadeSmokePFF1[level - 1], &skillTornadeSmokePFF2[level - 1], &skillTornadeSmokePFF3[level - 1], 0);
        sceVu0CopyVector(p, tpos);
        sceVu0CopyVector(gp->pos, p);
        gp->pTexMod = tx;
        startParticleGenerator(gp);
        if (atr & 0x40) {
            effSkillTornadeThunderPos(tpos, level);
        }
        else {
            p[0] = DEG2RAD(skillTornadeSmokePFF2[level - 1].rotate * 2);
            p[1] = 0.25f * particleGeneratorTbl[level + 191].pIV;
            p[2] = 0.75f * skillTornadeSmokePFF1[level - 1].force[2];
            p[3] = particleGeneratorTbl[level + 191].gRadius;
            effSkillTornadeObjectPos(tpos, p, atr, level);
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillTornadeRingsPos__FPfii);
#endif
#ifdef NON_MATCHING
// Retail swaps the effect pointer and last CLUT selector registers.
ccEffect* effSkillTornadeRingsPos(float* tpos, float* offset, int atr, int level)
{
    ccEffect* eff;
    float pos[4];
    int i;
    float p[4];
    int c1;
    int c2;
    int c3;

    ccTransPosFW2LW(pos, tpos);
    switch (atr & 0xFC) {
    case 0x4:
        c1 = 0xB5;
        c2 = 0xDF;
        c3 = 0xD8;
        break;
    case 0x8:
        c1 = 0;
        c2 = 0;
        c3 = 0;
        break;
    case 0x10:
        c1 = 0xB0;
        c2 = 0xDA;
        c3 = 0xD3;
        break;
    case 0x20:
        c1 = 0xB2;
        c2 = 0xDC;
        c3 = 0xD5;
        break;
    case 0x40:
        c1 = 0xB1;
        c2 = 0xDB;
        c3 = 0xD4;
        break;
    }
    eff = effc->NewEffect(0x59, 0);
    if (eff) {
        eff->lifeTime = 60;
        eff->param = level - 1;
        eff->temp[0].i = 1;
        sceVu0CopyVector(eff->pos, pos);
        sceVu0CopyVector(eff->posT, pos);
        sceVu0CopyVector(eff->offset, offset);
        if (c1) {
            static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
            static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(c1), (ccClutChunk*)ccParticleAdrs(0xAF));
        }
    }
    for (i = 0; i < 2; i++) {
        eff = effc->NewEffect(0x5A, 0);
        if (eff) {
            eff->lifeTime = 60;
            eff->param = level - 1;
            eff->flags = i;
            eff->temp[0].i = 1;
            sceVu0CopyVector(eff->pos, pos);
            sceVu0CopyVector(eff->posT, pos);
            sceVu0CopyVector(eff->offset, offset);
            if (c2) {
                static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(c2), (ccClutChunk*)ccParticleAdrs(0xD9));
            }
        }
    }
    for (i = 0; i < 4; i++) {
        eff = effc->NewEffect(0x5B, 0);
        if (eff) {
            eff->lifeTime = 60;
            eff->param = level - 1;
            eff->flags = i;
            eff->temp[0].i = 1;
            sceVu0CopyVector(eff->pos, pos);
            sceVu0CopyVector(eff->posT, pos);
            sceVu0CopyVector(eff->offset, offset);
            if (c3) {
                static_cast<ccClump*>(eff->effPtr)->Duplicate(0x3800);
                static_cast<ccClump*>(eff->effPtr)->ChangeClut((ccClutChunk*)ccParticleAdrs(c3), (ccClutChunk*)ccParticleAdrs(0xD2));
            }
        }
    }
    if (level >= 2) {
        if (atr & 0x40) {
            effSkillTornadeThunderPos(pos, offset, level);
        }
        else {
            p[0] = DEG2RAD(skillTornadeSmokePFF2[level - 1].rotate * 2);
            p[1] = 0.25f * particleGeneratorTbl[level + 191].pIV;
            p[2] = 0.75f * skillTornadeSmokePFF1[level - 1].force[2];
            p[3] = particleGeneratorTbl[level + 191].gRadius;
            effSkillTornadeObjectPos(pos, offset, p, atr, level);
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillTornadeRingsPos__FPfPfii);
#endif
void effSkillTornadeSmoke(float* tpos, float* offset, int atr, int)
{
    float p[4];
    float tposP[4];
    int c = 1;
    ccParticleGenerator* gp;

    switch (atr & 0xFC) {
    case 0x4:
        c = 0x72;
        break;
    case 0x8:
        c = 0x6E;
        break;
    case 0x10:
        c = 0x8;
        break;
    case 0x20:
        c = 0x70;
        break;
    case 0x40:
        c = 0xB;
        break;
    }
    gp = new ccParticleGenerator(&particleGeneratorTbl[196], 0, 0, 0, 0);
    ccTransPosW2P(tposP, tpos);
    sceVu0AddVector(p, tposP, offset);
    ccTransPosP2W(p, p);
    p[2] += 40.0f;
    sceVu0CopyVector(gp->pos, p);
    gp->pTexMod = c;
    startParticleGenerator(gp);
}
ccEffect* effDarkSmoke(float* p, float* r, float v, int n)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    float a[4];
    float m[4][4];
    int rn;
    int i;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect(-15, 0);
        if (eff) {
            eff->lifeTime = 60;
            sceVu0CopyVector(eff->pos, p);
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0xF000;
            eff->rotSpeed[2] = (rn >> 8) & 0xF000;
            gp = new ccParticleGenerator(&particleGeneratorTbl[189], 0, 0, 0, 0);
            gp->pTexMod = 0x1F;
            SetSyncPos(gp, eff->pos);
            startParticleGenerator(gp);
        }
    }
    return eff;
}
ccEffect* effRadiateSomething(float* p, float* r, float v, int atr, int n)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int tex;
    int pat = 0;
    int clt = 0;
    float sc;

    switch (atr & 0xFC) {
    case 0x4:
        tex = ((rand() >> 3) & 3) + 0x86;
        sc = 0.5f;
        break;
    case 0x8:
        tex = ((rand() >> 3) & 3) + 0x72;
        sc = 0.5f;
        break;
    case 0x10:
        tex = 0x76;
        pat = (rand() >> 3) & 7;
        clt = 0x97;
        sc = 1.0f;
        break;
    case 0x20:
        tex = 0x77;
        pat = (rand() >> 3) & 3;
        clt = 0x99;
        sc = 1.0f;
        break;
    case 0x40:
        tex = 0x78;
        pat = (rand() >> 3) & 7;
        clt = 0x91;
        sc = 1.0f;
        break;
    case 0x80:
        tex = 0x79;
        pat = (rand() >> 3) & 3;
        sc = 1.0f;
        break;
    }
    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect(tex, 0);
        if (eff) {
            eff->lifeTime = 25;
            sceVu0CopyVector(eff->pos, p);
            eff->texAnmPat = pat;
            sceVu0ScaleVector(eff->scale, oneVector, sc * ((100.0f - (rn >> 8) % 50) / 100.0f));
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0xF000;
            eff->rotSpeed[2] = (rn >> 8) & 0xF000;
            if (clt) {
                SetEffClut(eff->effPtr, (ccClutChunk*)ccParticleAdrs(clt));
            }
            switch (atr & 0xFC) {
            case 0x4:
            case 0x8:
                static_cast<ccClump*>(eff->effPtr)->SetFogSw(1);
                break;
            }
        }
    }
    return eff;
}
ccEffect* effRadiateSomething2(float* p, float* r, float v, int atr, int n)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int tex;
    int pat = 0;
    int clt = 0;
    float sc;

    switch (atr & 0xFC) {
    case 0x4:
        tex = ((rand() >> 3) & 3) + 0x86;
        sc = 0.5f;
        break;
    case 0x8:
        tex = ((rand() >> 3) & 3) + 0x9B;
        sc = 0.5f;
        break;
    case 0x10:
        tex = 0x9F;
        pat = (rand() >> 3) & 7;
        clt = 0x97;
        sc = 1.0f;
        break;
    case 0x20:
        tex = 0xA0;
        pat = (rand() >> 3) & 3;
        clt = 0x99;
        sc = 1.0f;
        break;
    case 0x40:
        tex = 0xA1;
        pat = (rand() >> 3) & 7;
        clt = 0x91;
        sc = 1.0f;
        break;
    case 0x80:
        tex = 0xA2;
        pat = (rand() >> 3) & 3;
        sc = 1.0f;
        break;
    default:
        tex = 0xA3;
        sc = 1.0f;
        break;
    }
    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect(tex, 0);
        if (eff) {
            eff->lifeTime = 25;
            sceVu0CopyVector(eff->pos, p);
            eff->texAnmPat = pat;
            sceVu0ScaleVector(eff->scale, oneVector, sc * ((100.0f - (rn >> 8) % 50) / 100.0f));
            sceVu0ScaleVector(eff->speed, a, v * ((100.0f - (rn >> 8) % 50) / 100.0f));
            eff->velocity = v;
            eff->rotSpeed[0] = (rn >> 4) & 0xF000;
            eff->rotSpeed[2] = (rn >> 8) & 0xF000;
            if (clt) {
                SetEffClut(eff->effPtr, (ccClutChunk*)ccParticleAdrs(clt));
            }
            switch (atr & 0xFC) {
            case 0x4:
            case 0x8:
                static_cast<ccClump*>(eff->effPtr)->SetFogSw(1);
                break;
            }
        }
    }
    return eff;
}
void effSkillTornadeObjectPos(float* tpos, float* v, int atr, int level)
{
    ccEffect* eff;

    eff = effc->NewEffect(-16, 0);
    if (eff) {
        eff->lifeTime = 30;
        eff->level = level;
        eff->param = atr;
        sceVu0CopyVector(eff->speed, v);
        sceVu0CopyVector(eff->posT, tpos);
    }
}

void effSkillTornadeObjectPos(float* tpos, float* offset, float* v, int atr, int level)
{
    ccEffect* eff;

    eff = effc->NewEffect(-16, 0);
    if (eff) {
        eff->lifeTime = 30;
        eff->level = level;
        eff->param = atr;
        sceVu0CopyVector(eff->speed, v);
        sceVu0CopyVector(eff->posT, tpos);
        sceVu0CopyVector(eff->offset, offset);
    }
}

#ifdef NON_MATCHING
// Retail colors the parameters in a different order.
void effSkillTornadeObjPos(float* tpos, float* offset, float* v, int atr)
{
    ccEffect* eff;
    ccEff* tex;
    float s;
    int rn;
    int p1;
    int en;

    rn = rand() >> 3;
    p1 = rn & 3;
    switch (atr & 0xFC) {
    case 0x4:
        en = p1 + 0x5C;
        s = 0.1f * (0.5f * ((rn >> 2) % 7 + 3));
        break;
    case 0x8:
        en = p1 + 0x60;
        s = 0.1f * ((rn >> 2) % 7 + 3);
        break;
    case 0x10:
        en = 0x64;
        s = 0.1f * (4.0f * ((rn >> 2) % 7 + 3));
        break;
    case 0x20:
        en = 0x65;
        s = 1.0f;
        break;
    }
    eff = effc->NewEffect(en, 0);
    if (eff) {
        eff->lifeTime = 35;
        sceVu0CopyVector(eff->speed, v);
        sceVu0CopyVector(eff->posT, tpos);
        eff->velocity = 0.1f * (v[3] * ((rn & 0xFF0) % 7 + 1));
        eff->rotSpeed[2] = rn & 0xF000;
        sceVu0ScaleVector(eff->scale, oneVector, s);
        if (atr & 0x30) {
            tex = static_cast<ccEff*>(eff->effPtr);
            eff->texAnmPat = p1;
            tex->rotate = DEG2RAD((rand() >> 3) & 0xF100);
        }
        else {
            eff->rotSpeed[0] = (rn >> 4) & 0xF000;
            eff->rotSpeed[1] = (rn >> 8) & 0xF000;
        }
        switch (atr & 0xFC) {
        case 0x4:
        case 0x8:
            static_cast<ccClump*>(eff->effPtr)->SetFogSw(1);
            break;
        }
        sceVu0CopyVector(eff->offset, offset);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillTornadeObjPos__FPfPfPfi);
#endif
void effSkillTornadeThunderPos(float* tpos, int level)
{
    ccEffect* eff;

    eff = effc->NewEffect(-17, 0);
    if (eff) {
        eff->lifeTime = 30;
        eff->level = level;
        sceVu0CopyVector(eff->posT, tpos);
        eff->param = (level - 1) * 4 + rand() % 4;
        ccSeOn3D(0x44, tpos);
    }
}

void effSkillTornadeThunderPos(float* tpos, float* offset, int level)
{
    ccEffect* eff;

    eff = effc->NewEffect(-17, 0);
    if (eff) {
        eff->lifeTime = 30;
        eff->level = level;
        sceVu0CopyVector(eff->posT, tpos);
        eff->param = (level - 1) * 4 + rand() % 4;
        sceVu0CopyVector(eff->offset, offset);
        ccSeOn3D(0x44, tpos);
    }
}

ccEffect* effSkillChargeObject(ccChar* tp, int atr, int lvl)
{
    ccEffect* eff;

    eff = effc->NewEffect(-18, 0);
    if (eff) {
        eff->lifeTime = 200;
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->param = atr;
        eff->level = lvl;
        eff->temp[0].f = 0.0f;
        eff->temp[1].f = 0.0f;
    }
    return eff;
}

void effSkillChargeObj(ccChar* tp, float r, int atr, int* sw, int wait)
{
    ccEffect* eff;
    float sc;
    float rr;
    float rz;
    float d1;
    float d2;
    float v = -40.0f;
    float sp[4];
    float cp[4];
    float deg[4];
    float ap[4];
    int rn;
    int p1;
    int en;
    ccEff* tex;

    rn = rand() >> 3;
    p1 = rn & 3;
    switch (atr & 0xFC) {
    case 0x8:
        en = p1 + 0x66;
        sc = 0.1f * (0.5f * ((rn >> 2) % 7 + 3));
        break;
    case 0x10:
        en = 0x6A;
        sc = 0.1f * (4.0f * ((rn >> 2) % 7 + 3));
        break;
    case 0x20:
        en = p1 + 0x6B;
        sc = 1.0f;
        break;
    case 0x40:
        en = 0x6F;
        sc = 0.1f * (0.5f * ((rn >> 2) % 7 + 3));
        break;
    case 0x80:
        en = 0x70;
        sc = 0.1f * (2.0f * ((rn >> 2) % 7 + 3));
        break;
    }
    eff = effc->NewEffect(en, 0);
    if (eff) {
        sceVu0CopyVector(cp, tp->pos);
        cp[2] += 0.5f * tp->base->height;
        rr = (r + (rn & 0xFF0) % 20) - 10.0f;
        d1 = DEG2RAD(rn % 0x6000 - 0x2400);
        rz = rr * cosf(d1);
        d2 = DEG2RAD((rn >> 8) & 0xFC00);
        sp[0] = rz * cosf(d2);
        sp[1] = rz * sinf(d2);
        sp[2] = rr * sinf(d1);
        sceVu0AddVector(sp, sp, cp);
        sp[2] += 50.0f;
        if (atr & 0x20) {
            tex = static_cast<ccEff*>(eff->effPtr);
            tex->rotate = DEG2RAD((rand() >> 3) & 0xF800);
        }
        if (atr & 0x80) {
            ZeroVector(deg);
            sceVu0CopyVector(ap, tp->pos);
            sceVu0SubVector(ap, ap, sp);
            deg[2] = DEG2RAD(RAD2DEG(atan2f(ap[1], ap[0])) + 0x4000);
            sceVu0CopyVector(eff->rot, deg);
        }
        switch (atr & 0xFC) {
        case 0x8:
        case 0x20:
        case 0x80:
            static_cast<ccClump*>(eff->effPtr)->SetFogSw(1);
            break;
        }
        sceVu0CopyVector(eff->pos, sp);
        eff->lifeTime = 60;
        eff->velocity = v;
        eff->speed[2] = effIV;
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        sceVu0ScaleVector(eff->scale, oneVector, sc);
        eff->temp[0].i = (int)sw;
        eff->temp[1].i = wait;
        eff->temp[2].f = rr;
        eff->param = atr;
    }
}
ccEffect* effSmokeIce(float* p, float* r, float v, float s, int n)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect((rn & 0xF) % 3 + 0x7A, 0);
        if (eff) {
            eff->lifeTime = 60;
            sceVu0CopyVector(eff->pos, p);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->scale, oneVector, s * x);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->speed, a, v * x);
            eff->velocity = v * x;
            eff->rotSpeed[0] = (rn >> 4) & 0xF000;
            eff->rotSpeed[2] = (rn >> 8) & 0xF000;
            static_cast<ccClump*>(eff->effPtr)->SetFogSw(1);
            gp = new ccParticleGenerator(&particleGeneratorTbl[85], 0, 0, 0, 0);
            SetSyncPos(gp, eff->pos);
            gp->pTexMod = 0x6E;
            startParticleGenerator(gp);
        }
    }
    return eff;
}

ccEffect* effSmokeSparks(float* p, float* r, float v, float s, int n)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect(0x7E, 0);
        if (eff) {
            eff->lifeTime = 60;
            sceVu0CopyVector(eff->pos, p);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->scale, oneVector, s * x);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->speed, a, v * x);
            eff->velocity = v * x;
            eff->rotSpeed[0] = (rn >> 4) & 0xF000;
            eff->rotSpeed[2] = (rn >> 8) & 0xF000;
            gp = new ccParticleGenerator(&particleGeneratorTbl[85], 0, 0, 0, 0);
            SetSyncPos(gp, eff->pos);
            gp->pTexMod = 0x97;
            startParticleGenerator(gp);
        }
    }
    return eff;
}
#ifdef NON_MATCHING
// Retail colors the loop and parameter registers in a different order.
ccEffect* effSmokeLeaf(float* p, float* r, float v, float s, int n)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect(0x7F, 0);
        if (eff) {
            eff->lifeTime = 60;
            sceVu0CopyVector(eff->pos, p);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->scale, oneVector, s * x);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->speed, a, v * x);
            eff->velocity = v * x;
            ccEff* tex = static_cast<ccEff*>(eff->effPtr);
            tex->rotate = DEG2RAD((rand() >> 3) & 0xF100);
            tex->SetPrim((tex->GetPrim() & ~0x20) | 0x20);
            gp = new ccParticleGenerator(&particleGeneratorTbl[85], 0, 0, 0, 0);
            SetSyncPos(gp, eff->pos);
            gp->pTexMod = 1;
            startParticleGenerator(gp);
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmokeLeaf__FPfPfffi);
#endif
ccEffect* effSmokeElectric(float* p, float* r, float v, float s, int n)
{
    ccEffect* eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect(0x80, 0);
        if (eff) {
            eff->lifeTime = 60;
            sceVu0CopyVector(eff->pos, p);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->scale, oneVector, s * x);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->speed, a, v * x);
            eff->velocity = v * x;
            eff->rotSpeed[0] = (rn >> 4) & 0xF000;
            eff->rotSpeed[2] = (rn >> 8) & 0xF000;
        }
    }
    return eff;
}
ccEffect* effSmokeSmoke(float* p, float* r, float v, float s, int n)
{
    ccEffect* eff;
    ccParticleGenerator* gp;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for (i = 0; i < n; i++) {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD((rn << 8) & 0xFC00);
        a[2] = DEG2RAD((rn & 0xF00) + 0x1000);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, a);
        ClearVector(a);
        a[1] = -1.0f;
        sceVu0ApplyMatrix(a, m, a);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, r);
        sceVu0ApplyMatrix(a, m, a);
        eff = effc->NewEffect(0x81, 0);
        if (eff) {
            eff->lifeTime = 60;
            sceVu0CopyVector(eff->pos, p);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->scale, oneVector, s * x);
            x = (100.0f - (rn >> 8) % 50) / 100.0f;
            sceVu0ScaleVector(eff->speed, a, v * x);
            eff->velocity = v * x;
            eff->rotSpeed[0] = (rn >> 4) & 0xF000;
            eff->rotSpeed[2] = (rn >> 8) & 0xF000;
            gp = new ccParticleGenerator(&particleGeneratorTbl[85], 0, 0, 0, 0);
            SetSyncPos(gp, eff->pos);
            gp->pTexMod = 0x1F;
            startParticleGenerator(gp);
        }
    }
    return eff;
}
ccEffect* effAbilityUp(ccChar* tp, int ab)
{
    ccParticleGenerator* gp;
    ccEffect* eff;
    float p[4];

    eff = effc->NewEffect(-20, 0);
    if (eff) {
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->param = ab;
        gp = new ccParticleGenerator(&particleGeneratorTbl[212], 0, 0, 0, 0);
        SetSyncPos(gp, PosOf(tp));
        gp->pTexMod = tableAbilityUpS1[checkEffAbilityColor(ab)];
        startParticleGenerator(gp);
        gp = new ccParticleGenerator(&particleGeneratorTbl[213], 0, 0, 0, 0);
        SetSyncPos(gp, PosOf(tp));
        ZeroVector(p);
        p[2] += 50.0f;
        sceVu0CopyVector(gp->offset, p);
        gp->pTexMod = tableAbilityUpS2[checkEffAbilityColor(ab)];
        startParticleGenerator(gp);
    }
    eff = effc->NewEffect(-21, 0);
    if (eff) {
        eff->lifeTime = -1;
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->param = ab;
    }
    return eff;
}
ccEffect* effAbilityDown(ccChar* tp, int ab)
{
    ccParticleGenerator* gp;
    ccEffect* eff;

    gp = new ccParticleGenerator(&particleGeneratorTbl[217], 0, 0, 0, 0);
    SetSyncPos(gp, PosOf(tp));
    gp->pTexMod = tableAbilityDownS1[checkEffAbilityColor(ab)];
    startParticleGenerator(gp);
    gp = new ccParticleGenerator(&particleGeneratorTbl[218], 0, 0, 0, 0);
    SetSyncPos(gp, PosOf(tp));
    gp->pTexMod = tableAbilityDownS2[checkEffAbilityColor(ab)];
    startParticleGenerator(gp);
    // Retail reuses the second table for the third generator.
    gp = new ccParticleGenerator(&particleGeneratorTbl[219], 0, 0, 0, 0);
    SetSyncPos(gp, PosOf(tp));
    gp->pTexMod = tableAbilityDownS2[checkEffAbilityColor(ab)];
    startParticleGenerator(gp);
    eff = effc->NewEffect(-22, 0);
    if (eff) {
        eff->lifeTime = -1;
        eff->targetPtr = tp;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->param = ab;
    }
    return eff;
}
int checkEffAbilityColor(int ab)
{
    int col = 6;

    switch (ab) {
    case 29:
    case 13:
        col = 0;
        break;
    case 30:
    case 14:
    case 21:
        col = 1;
        break;
    case 31:
    case 15:
        col = 2;
        break;
    case 32:
    case 16:
    case 20:
        col = 3;
        break;
    case 33:
    case 17:
        col = 4;
        break;
    case 34:
    case 18:
    case 0:
    case 1:
    case 4:
    case 6:
        col = 5;
        break;
    }
    return col;
}

#ifdef NON_MATCHING
// Retail colors the type, time and count parameters in a different order.
ccEffect* effDrainCtrl(ccChar* ap, ccChar* bp, int type, int time, int num)
{
    ccEffect* eff;
    float tp[4];
    int en;

    eff = effc->NewEffect(-24, 0);
    if (eff) {
        eff->param = type;
        eff->lifeTime = (float)time;
        eff->flags = num;
        eff->targetPtr = ap;
        sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
        eff->temp[0].i = (int)bp;
        eff->temp[1].f = (float)num / (float)time;
    }
    switch (type) {
    case 0:
        en = 0x9A;
        break;
    case 1:
        en = 0x99;
        break;
    }
    eff = effc->NewEffect(en, 0);
    if (eff) {
        sceVu0CopyVector(tp, bp->pos);
        tp[2] += 0.5f * bp->base->height;
        sceVu0CopyVector(eff->offset, tp);
        eff->lifeTime = 50;
        eff->velocity = 10.0f;
        eff->temp[0].f = 0.0f;
        static_cast<ccEff*>(eff->effPtr)->SetRenderState(S_ZENABLE, 0);
        eff->layer = effSBL;
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effDrainCtrl__FP6ccCharP6ccChariii);
#endif
#ifdef NON_MATCHING
// Retail colors the effect selector after the loop registers.
ccEffect* effDrain(ccChar* ap, ccChar* bp, int type, int num)
{
    ccParticleGenerator* gp;
    ccEffect* eff;
    float av[4];
    float bv[4];
    float p[4];
    float q[4];
    float mat[4][4];
    int en;
    int tn;
    int rn;
    int i;
    float f;
    float sc;

    switch (type) {
    case 0:
        en = 0x84;
        tn = 0x68;
        sc = 3.0f;
        break;
    case 1:
        en = 0x85;
        tn = 0x76;
        sc = 3.0f;
        break;
    }
    for (i = 0; i < num; i++) {
        eff = effc->NewEffect(en, 0);
        if (eff) {
            eff->lifeTime = 240;
            eff->targetPtr = ap;
            sceVu0CopyVector(eff->posT, eff->targetPtr->pos);
            sceVu0CopyVector(av, ap->pos);
            av[2] += 0.5f * ap->base->height;
            sceVu0CopyVector(bv, bp->pos);
            bv[2] += 0.5f * bp->base->height;
            sceVu0CopyVector(eff->pos, bv);
            sceVu0SubVector(p, bv, av);
            normal2Angle(q, p);
            rn = rand() >> 3;
            ZeroVector(p);
            f = DEG2RAD(rn & 0x1F00);
            p[0] = sinf(f);
            p[1] = -1.0f * cosf(f);
            f = DEG2RAD((rn << 8) & 0xFF00);
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, f);
            sceVu0ApplyMatrix(p, mat, p);
            p[3] = 1.0f;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixX(mat, mat, DEG2RAD(-0x2000));
            sceVu0RotMatrixZ(mat, mat, q[2]);
            sceVu0ApplyMatrix(p, mat, p);
            p[3] = 1.0f;
            sceVu0Normalize(eff->rot, p);
            eff->velocity = 33.0f - 3.3f * (rn % 101) / 100.0f;
            sceVu0ScaleVector(eff->speed, eff->rot, eff->velocity);
            eff->temp[0].s[0] = 0x800;
            eff->temp[1].i = 1;
            SetEffClut(eff->effPtr, (ccClutChunk*)ccParticleAdrs(tn));
            static_cast<ccEff*>(eff->effPtr)->scaleX = static_cast<ccEff*>(eff->effPtr)->scaleY = sc;
            eff->texAnmPat = eff->sn % static_cast<ccEff*>(eff->effPtr)->patNum;
            gp = new ccParticleGenerator(&particleGeneratorTbl[type + 227], 0, 0, 0, 0);
            if (gp) {
                gp->syncSW = &eff->temp[1].i;
                SetSyncPos(gp, eff->pos);
                startParticleGenerator(gp);
            }
        }
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effDrain__FP6ccCharP6ccCharii);
#endif
void effSkillBreakSE(float* pos, int attr)
{
    int id = -1;

    switch (attr & 0xFC) {
    case 0x4:
        id = 0x41;
        break;
    case 0x8:
        id = 0x42;
        break;
    case 0x20:
        id = 0x43;
        break;
    case 0x40:
        id = 0x44;
        break;
    case 0x80:
        id = 0x45;
        break;
    case 0x10:
        id = 0x23;
        break;
    }
    if (id >= 0) {
        ccSeOn3D(id, pos);
    }
}

ccEffect* effSBLockon(float* p)
{
    ccEffect* eff;

    eff = effc->NewEffect(-26, 0);
    if (eff) {
        eff->lifeTime = 80;
        sceVu0CopyVector(eff->pos, p);
    }
    return eff;
}

ccEffect* effSBLockonMark(float* p)
{
    ccEffect* eff;

    eff = effc->NewEffect(166, 0);
    if (eff) {
        eff->lifeTime = 90;
        sceVu0CopyVector(eff->pos, p);
        static_cast<ccEff*>(eff->effPtr)->SetRenderState(S_ZENABLE, 0);
        eff->layer = effSBL;
    }
    return eff;
}

ccEffect* effSBStackNum(float* p)
{
    ccEffect* eff;

    eff = effc->NewEffect(167, 0);
    if (eff) {
        eff->lifeTime = 60;
        sceVu0CopyVector(eff->pos, p);
        static_cast<ccEff*>(eff->effPtr)->SetRenderState(S_ZENABLE, 0);
        eff->layer = effSBL;
    }
    return eff;
}

ccEffect* effTCDrillMissile(float* p, float* c, int size)
{
    ccEffect* eff;
    ccAnm* ap;
    float r[4];
    short ds;
    short dd;
    int i;
    int tcdMax = 5;
    float zd;
    float rd;
    float tcdRadius[3] = { 300.0f, 400.0f, 500.0f };

    sceVu0SubVector(r, c, p);
    r[2] = atan2f(r[1], r[0]);
    ds = RAD2DEG(r[2]);
    size %= 3;
    for (i = 0; i < tcdMax; i++) {
        eff = effc->NewEffect(168, 0);
        if (eff) {
            ZeroVector(r);
            dd = (i << 16) / tcdMax;
            r[2] = DEG2RAD(ds + dd + 0x4000);
            rd = DEG2RAD(ds + dd + 0x8000);
            p[0] = tcdRadius[size] * cosf(rd);
            p[1] = tcdRadius[size] * sinf(rd);
            sceVu0AddVector(p, p, c);
            p[2] += 300.0f;
            p[3] = 1.0f;
            zd = p[2];
            p[2] = ccLandHitCheck(p, 0x20000001);
            if (zd == p[2]) {
                p[2] = zd - 300.0f;
            }
            p[2] += -96.5f;
            sceVu0CopyVector(eff->pos, p);
            sceVu0CopyVector(eff->posT, c);
            sceVu0CopyVector(eff->rot, r);
            eff->scale[3] = tcdRadius[size];
            eff->temp[3].i = (eff->sn % 5) * 5 + 1;
            eff->param = RAD2DEG(rd);
            eff->zyxFlag = 0;
            ap = new ccAnm;
            ap->SetAnm(effTCDrillNut, 0);
            ap->SetShadowSw(1);
            eff->temp[0].i = (int)ap;
            ap = new ccAnm;
            ap->SetAnm(effTCDrillAct, 0);
            ap->SetShadowSw(1);
            eff->temp[1].i = (int)ap;
            eff->temp[2].i = i;
        }
    }
    return eff;
}
// Inferred inline API; the name is ours. The stream counterpart of effTransferRing.
static inline ccEffect* effTransferRingStr(float* pos, float offZ, ccLayer* layerPtr)
{
    ccEffect* eff;
    float p[4];

    ccEffectCtrl* cp = effcStr;
    int i;

    eff = 0;
    for (i = 0; i < 50; i++) {
        if (!cp->eff[i].status) {
            eff = &cp->eff[i];
            eff->InitEffect(2, 1);
            if (layerPtr) {
                eff->layer = layerPtr;
            }
            break;
        }
    }
    if (eff) {
        eff->lifeTime = 40;
        eff->posPtr = (float (*)[4])pos;
        eff->offset[2] = offZ;
        ClearVector(p);
        sceVu0CopyVector(eff->scale, p);
        p[2] = DEG2RAD(rand() & 0x3F00);
        sceVu0CopyVector(eff->rot, p);
    }
    return eff;
}

#ifdef NON_MATCHING
// Retail colors the particle and ring locals differently and hoists the zoom constant.
void ccEffect::MainStr()
{
    class S {
    public:
        /* 0x00 */ float tt;
        /* 0x04 */ float dist;
        /* 0x08 */ float tRate;
        /* 0x10 */ sceVu0FVECTOR camPos;
        /* 0x20 */ sceVu0FVECTOR tPos;
    };
    S* s;
    ccAnm* anm = 0;
    ccEff* tex = 0;
    ccClump* clump = 0;

    if (id >= 0) {
        switch (effectStrTbl[id].type) {
        case 2:
        case 3:
        case 4:
        case 5:
            tex = (ccEff*)effPtr;
            break;
        case 1:
            anm = (ccAnm*)effPtr;
            break;
        case 0:
            clump = (ccClump*)effPtr;
            break;
        }
    }
    if (endFlag == 1) {
        status = 0;
        if (anm) {
            delete anm;
        }
        if (tex) {
            delete tex;
        }
        if (clump) {
            delete clump;
        }
        effPtr = 0;
        return;
    }
    s = (S*)ccSpadAlloc(sizeof(S));
    s->tt = 1.0f;
    if (posPtr) {
        sceVu0CopyVector(pos, *posPtr);
    }
    if (rotPtr) {
        sceVu0CopyVector(rot, *rotPtr);
    }
    if (linkPtr) {
        sceVu0CopyVector(pos, linkPtr->pos);
        sceVu0CopyVector(rot, linkPtr->rot);
    }
    switch (id) {
    case 1: {
        float SXZ_S = 0.5f;
        float SXZ_E = 2.5f;
        float SY_S = 0.4f;
        float SY_E = 2.0f;
        int fadeOutTime = 8;

        scale[2] = scale[0] = SXZ_S + cnt * ((SXZ_E - SXZ_S) / lifeTime);
        scale[1] = SY_S + cnt * ((SY_E - SY_S) / lifeTime);
        FadeOut(fadeOutTime, lifeTime);
        break;
    }
    case 2: {
        float zoomStart = 0.1f;
        int zoomTime = 10;
        int fadeInTime = 10;
        int fadeOutTime = 5;

        if (cnt < zoomTime) {
            sceVu0ScaleVector(scale, oneVector, zoomStart + ((1.0f - zoomStart) * cnt) / zoomTime);
        }
        else if (cnt == zoomTime) {
            sceVu0CopyVector(scale, oneVector);
        }
        FadeInOut(fadeInTime, fadeOutTime, lifeTime);
        pos[2] += offset[2];
        break;
    }
    }
    if (!pauseSW && anm) {
        anm->SetMatrix_PosRotZYXScale(pos, rot, scale);
        if (anm->AnimateForward()) {
            endFlag = 1;
        }
    }
    if (!pauseSW) {
        s->tRate = 1.0f;
        if (anm && dispSW) {
            anm->localtp = transparency * s->tRate;
            anm->Draw();
        }
        if (tex) {
            if (dispSW) {
                sceVu0CopyVector(tex->pos, pos);
                tex->transparency = transparency * s->tRate;
                tex->Draw(texAnmPat);
            }
            switch (effectStrTbl[id].type) {
            case 3:
                if (++texAnmPat >= tex->patNum) {
                    endFlag = 1;
                }
                break;
            case 4:
                if (++texAnmPat >= tex->patNum) {
                    texAnmPat = 0;
                }
                break;
            case 5:
                if (++texAnmPat >= tex->patNum) {
                    texAnmPat = tex->patNum - 1;
                }
                break;
            }
        }
        if (clump && dispSW) {
            sceVu0CopyVector(s->tPos, pos);
            if (zyxFlag) {
                clump->SetMatrix_PosRotZYXScale(s->tPos, rot, scale);
            }
            else {
                clump->SetMatrix_PosRotXYZScale(s->tPos, rot, scale);
            }
            clump->SetTransparency(transparency * s->tRate);
            clump->Draw();
        }
    }
    if (!pauseSW && tex) {
        switch (effectStrTbl[id].type) {
        case 3:
            if (++texAnmPat >= tex->patNum) {
                endFlag = 1;
            }
            break;
        case 4:
            if (++texAnmPat >= tex->patNum) {
                texAnmPat = 0;
            }
            break;
        case 5:
            if (++texAnmPat >= tex->patNum) {
                texAnmPat = tex->patNum - 1;
            }
            break;
        }
    }
    switch (id) {
    case -1:
        if (cnt < 2) {
            int i;
            ccParticle* p;
            float f;
            float fc[4];
            float mat[4][4];
            int n;

            for (i = 0; i < 5; i++) {
                p = ccParticleSetup(0x66, pos, 12, 0, 0);
                if (p) {
                    p->strFlag = 1;
                    n = rand() >> 3;
                    ZeroVector(fc);
                    f = DEG2RAD(n & 0x7C0);
                    fc[0] = sinf(f);
                    fc[1] = -1.0f * cosf(f);
                    f = DEG2RAD((n >> 3) & 0xFF00);
                    sceVu0UnitMatrix(mat);
                    sceVu0RotMatrixY(mat, mat, f);
                    sceVu0ApplyMatrix(fc, mat, fc);
                    sceVu0Normalize(p->dirc, fc);
                    p->dirc[3] = 1.0f;
                    sceVu0UnitMatrix(mat);
                    sceVu0RotMatrixX(mat, mat, rot[0]);
                    sceVu0RotMatrixZ(mat, mat, rot[2]);
                    sceVu0ApplyMatrix(p->dirc, mat, p->dirc);
                    p->dirc[3] = 1.0f;
                    p->speed = 30.0f - 21.0f * ((rand() >> 3) % 101) / 100.0f;
                    sceVu0ScaleVector(p->velocity, p->dirc, p->speed);
                    p->fadeInD = 0x400;
                    p->fadeOutD = 0x71;
                    p->gene = &hitPhotonDummyStrG;
                    p->layer = layer;
                }
            }
        }
        else {
            endFlag = 1;
        }
        break;
    case 2: {
        int zoomTime = 10;
        int fadeOutTime = 5;

        if (cnt == zoomTime) {
            speed[2] = (20.0f - offset[2]) / (lifeTime - zoomTime - fadeOutTime);
        }
        if (cnt < lifeTime - fadeOutTime) {
            offset[2] += speed[2];
        }
        rot[2] = DEG2RAD(RAD2DEG(rot[2]) + 0x800);
        break;
    }
    case -2:
        if (cnt == 0 || cnt == 3 || cnt == 6) {
            effTransferRingStr(pos, 20.0f + offset[2], layer);
        }
        else if (cnt == 10) {
            float p[4];
            ccParticleGenerator* gp;

            sceVu0CopyVector(p, pos);
            p[2] += offset[2];
            gp = new ccParticleGenerator(&particleGeneratorTbl[82], 0, 0, 0, 0);
            sceVu0CopyVector(gp->pos, p);
            gp->layer = layer;
            gp->strFlag = 1;
            startParticleGenerator(gp);
        }
        break;
    }
    cnt++;
    if (lifeTime != -1 && age++ > lifeTime) {
        endFlag = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", MainStr__8ccEffectFv);
#endif
int effCheckAttributeGuardEntry(ccChar* tp)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (effAttributeGuardEntry[i] == tp) {
            return i;
        }
    }
    return -1;
}

int effAddAttributeGuardEntry(ccChar* tp)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (!effAttributeGuardEntry[i]) {
            effAttributeGuardEntry[i] = tp;
            return i;
        }
    }
    return -1;
}

int effDelAttributeGuardEntry(ccChar* tp)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (effAttributeGuardEntry[i] == tp) {
            effAttributeGuardEntry[i] = 0;
            return i;
        }
    }
    return -1;
}

