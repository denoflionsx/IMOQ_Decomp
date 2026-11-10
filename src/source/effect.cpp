#define CCCLUMP_CHANGE_CLUT

#include "include_asm.h"
#include "libvu0.h"
#include "source/common.h"
#include "math.h"
#include "stdlib.h"
#include "source/calc.h"
#include "source/particle.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/syslayer.h"
#include "system/libcc3d.h"
#include "system/libcc3d_eff.h"
#include "system/thread.h"

class ccLayer;
class ccSkillParam;
class ccEffectElement;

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

// File-local in retail; the assembly .sbss and .bss still own them.
extern ccEffectCtrl* effc;
extern ccEffectCtrl* effcStr;
extern ccChar* effAttributeGuardEntry[20];
extern int strEffectStopFlag;
extern ccLayer* effSBL;

extern ccParticleGeneratorParam particleGeneratorTbl[];
extern int effDungeonEntranceColor[7];

// Stores VU0's constant vf0, (0, 0, 0, 1). The name is ours.
static inline void ClearVector(float* v)
{
    __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v));
}

inline void SetSyncPos(ccParticleGenerator* gp, float* p)
{
    gp->syncPosType = 0;
    gp->syncPos = p;
}

void ccParticleHitMark(float* pos);
void* ccParticleAdrs(int t);
int ccCheckTarget(ccChar* cp);
ccEffect* ccNewEffect(int e);
ccEffect* effSkillTornadeRingsPos(float* tpos, int atr, int level);
ccEffect* effWoodFragment(float* p, float* d, float v, float r, int n, int c);
ccEffect* effEggshellFragment(float* p, float* d, float v, float r, int n, int c);
ccEffect* effPotFragment(float* p, float* d, float v, float r, int n, int c);
ccEffect* effBoneFragment(float* p, float* d, float v, float r, int n, int c);
ccSkillParam* ccGetSkillParam(int id);
ccEffect* effHeal(ccChar* target, int level);
ccEffect* effSkillStart(ccChar* tp, ccSkillParam* skp, int item, int sw);

INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1013_374560);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1014_374570);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1015_374580);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1016_374590);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1017_3745A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1018_3745B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1019_3745C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1020_3745D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1021_3745E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1022_3745F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1023_374600);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1024_374610);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1025_374620);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1026_374628);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1027_374638);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1028_374648);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1029_374658);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1030_374668);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1031_374678);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1032_374688);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1033_374698);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1034_3746A8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1035_3746B8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1036_3746C8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1037_3746D8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1038_3746E8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1039_3746F8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1040_374708);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1041_374718);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1042_374728);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1043_374738);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1044_374748);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1045_374758);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1046_374768);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1047_374778);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1048_374788);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1049_374798);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1050_3747A8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1051_3747B8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1052_3747C8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1053_3747D8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1054_3747E8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1055_3747F8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1056_374808);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1057_374818);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1058_374828);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1059_374838);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1060_374848);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1061_374858);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1062_374868);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1063_374878);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1064_374888);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1065_374890);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1066_3748A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1067_3748A8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1068_3748B8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1069_3748C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1070_3748D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1071_3748D8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1072_3748E8);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1073_3748F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1074_374900);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1075_374908);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1076_374918);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1077_374920);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1078_374930);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1079_374940);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1080_374950);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1081_374960);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1082_374970);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1083_374980);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1084_374990);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1085_3749A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1086_3749B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1087_3749C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1088_3749D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1089_3749E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1090_3749F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1091_374A00);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1092_374A10);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1093_374A20);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1094_374A30);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1095_374A40);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1096_374A50);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1097_374A60);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1098_374A70);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1099_374A80);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1100_374A90);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1101_374AA0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1102_374AB0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1103_374AC0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1104_374AD0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1105_374AE0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1106_374AF0);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1107_374B00);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1108_374B10);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1109_374B20);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1110_374B30);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1111_374B38);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1112_374B48);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1113_374B50);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1114_374B60);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1115_374B70);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1116_374B80);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1117_374B90);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit1118_374BA0);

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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", __ct__12ccEffectCtrlFi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", __dt__12ccEffectCtrlFv);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", InitEffect__8ccEffectFii);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", Main__9ccEffect2Fv);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effHitMarkStr__FPfPfP7ccLayer);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effAttributeGuard__FP6ccCharP6ccChar);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effAttributeCritical__FP6ccChar);
ccEffect* effHealSkill(ccChar* target, int id)
{
    int level = id - 0x95;

    return effHeal(target, level);
}

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effHeal__FP6ccChari);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effFlareRing__FPfi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effHugeFlareRing__FPfi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effStackRangeRing__FPfi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effAfterDrain__FP6ccChari);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effMeteoFireBall2__FPfP6ccChari);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmokeRock__FPfPffiii);
#ifdef NON_MATCHING
// Retail schedules the effect pointer's zero before the controller load.
ccEffect* effLevelUp(ccChar* t)
{
    ccEffect* eff;

    eff = effc->NewEffect(2, 0);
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
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effLevelUp__FP6ccChar);
#endif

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

#ifdef NON_MATCHING
// Retail schedules the effect pointer's zero before the controller load.
ccEffect* effTransfer(ccChar* t)
{
    float p[4];
    ccEffect* eff;

    eff = effc->NewEffect(4, 0);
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
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effTransfer__FP6ccChar);
#endif

#ifdef NON_MATCHING
// Retail schedules the effect pointer's zero before the controller load.
ccEffect* effWarpTransfer(ccChar* t)
{
    ccEffect* eff;
    float p[4];

    eff = effc->NewEffect(-25, 0);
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
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effWarpTransfer__FP6ccChar);
#endif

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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmoke__FPfPffiiUsUs);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmokeN__FPfPffiiUsUs);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", ccEffPawSmoke__FP6ccCharf);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effIceRock__FPfPfffi);
int effOpenBox(float* pos)
{
    ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[94], 0, 0, 0, 0);

    sceVu0CopyVector(gp->pos, pos);
    startParticleGenerator(gp);
    return 1;
}

#ifdef NON_MATCHING
// Retail colors the generator before the effect pointer.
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
        *(u_long128*)pos = 0;
        pos[2] = 100.0f + tp->base->height;
        sceVu0CopyVector(gp->offset, pos);
        SetSyncPos(gp, tp->pos);
        startParticleGenerator(gp);
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effResurrect__FP6ccChar);
#endif

#ifdef NON_MATCHING
// Retail colors the generator before the effect pointer.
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
        *(u_long128*)pos = 0;
        pos[2] = 100.0f + tp->base->height;
        sceVu0CopyVector(gp->offset, pos);
        SetSyncPos(gp, tp->pos);
        startParticleGenerator(gp);
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effCure__FP6ccChar);
#endif

#ifdef NON_MATCHING
// Retail colors the generator before the effect pointer.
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
        *(u_long128*)pos = 0;
        pos[2] = 100.0f + tp->base->height;
        sceVu0CopyVector(gp->offset, pos);
        SetSyncPos(gp, tp->pos);
        startParticleGenerator(gp);
    }
    return eff;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSanity__FP6ccChar);
#endif

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effProtect__FP6ccCharii);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effWoodFragment__FPfPfffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effEggshellFragment__FPfPfffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effPotFragment__FPfPfffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effBoneFragment__FPfPfffii);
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
    *(u_long128*)tt = 0;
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
    *(u_long128*)tt = 0;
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
    *(u_long128*)tt = 0;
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
    *(u_long128*)tt = 0;
    tt[0] = DEG2RAD(-0x4000);
    effBoneFragment(p, tt, v, r, n, c);
    gp = new ccParticleGenerator(&particleGeneratorTbl[110], 0, 0, 0, 0);
    if (gp) {
        sceVu0CopyVector(gp->pos, p);
        startParticleGenerator(gp);
    }
    return 1;
}
#pragma opt_propagation reset

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effOpenTrapBox__FPfii);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effMagicAttackSign__FP6ccChari);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effUpheavalFragment__FPfPffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effUpheavalFlash__FPfPffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSummonsRing__FPfiii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSummonsElement__FPfffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSummonsShockWave__FPfii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmmonsFragment__FPfPffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effPhysicalSkillHitShockWave__FPfi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillExecRing__FP6ccCharPfii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillExecForceRing__FP6ccCharii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillExecForceRing2__FP6ccCharii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillExecSummonsCircle__FP6ccCharPfii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillExecCircle__FP6ccCharPfii);
ccEffect* effSkillStart(ccChar* tp, int id, int item, int sw)
{
    return effSkillStart(tp, ccGetSkillParam(id), item, sw);
}

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillStart__FP6ccCharP12ccSkillParamii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillStartEffect__FP6ccCharii);
ccEffect* effSkillTornadeRings(ccChar* tp, int atr, int level)
{
    float tt[4];

    if (ccCheckTarget(tp)) {
        sceVu0CopyVector(tt, tp->pos);
        return effSkillTornadeRingsPos(tt, atr, level);
    }
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillTornadeRingsPos__FPfii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillTornadeRingsPos__FPfPfii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillTornadeSmoke__FPfPfii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effDarkSmoke__FPfPffi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effRadiateSomething__FPfPffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effRadiateSomething2__FPfPffii);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillTornadeObjPos__FPfPfPfi);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSkillChargeObj__FP6ccCharfiPii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmokeIce__FPfPfffi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmokeSparks__FPfPfffi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmokeLeaf__FPfPfffi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmokeElectric__FPfPfffi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmokeSmoke__FPfPfffi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effAbilityUp__FP6ccChari);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effAbilityDown__FP6ccChari);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", checkEffAbilityColor__Fi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effDrainCtrl__FP6ccCharP6ccChariii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effDrain__FP6ccCharP6ccCharii);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effTCDrillMissile__FPfPfi);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", MainStr__8ccEffectFv);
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

