#define CCCHAR_CHECK_ATTRIBUTE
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
extern ccClutChunk* WoodClt1;
extern ccClutChunk* WoodClt2;

extern ccParticleGeneratorParam particleGeneratorTbl[];
extern ccParticleGenerator ccpgSmoke;

static inline void ZeroVector(float* v)
{
    __asm__ volatile("sq $0, 0x0(%0)" : : "r"(v));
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
ccParticle* ccParticleSetup(int t, float* pos, int life, int x, ccParticleGenerator* gp);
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

static float oneVector[4] = { 1.0f, 1.0f, 1.0f, 0.0f };
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", effectTbl);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", effectTbl2);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", effectStrTbl);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", ccpffpSmoke1);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", ccpffpSmoke2);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", ccpffpSmoke3);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", ccpffpSmoke4);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", skillTornadeSmokePFF1);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", skillTornadeSmokePFF2);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", skillTornadeSmokePFF3);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", skillThunderEff);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", skillThunderEff2);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", tt10Tbl);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", tt20Tbl);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", tt30Tbl);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", tt40Tbl);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", tornadeThunderTbl);
int tableAbilityUpS1[7] = { 107, 0, 102, 104, 103, 105, 106 };
int tableAbilityUpS2[7] = { 202, 198, 199, 43, 200, 201, 203 };
int tableAbilityUpS3[7] = { 123, 2, 120, 119, 121, 122, 123 };
int tableAbilityUpS4[7] = { 136, 5, 135, 137, 136, 138, 136 };
int tableAbilityDownS1[7] = { 107, 0, 102, 104, 103, 105, 106 };
int tableAbilityDownS2[7] = { 114, 110, 111, 112, 114, 113, 1 };
int tableAbilityDownS3[7] = { 202, 198, 199, 43, 200, 201, 203 };
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", hitPhotonDummyF1);
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", hitPhotonDummyF2);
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
INCLUDE_RODATA("asm/main/nonmatchings/source/effect", lit6449);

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
        static_cast<ccEff*>(eff->effPtr)->tex.clutChunk = (ccClutChunk*)ccParticleAdrs(col1);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", effMeteoFireBall2__FPfP6ccChari);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmokeRock__FPfPffiii);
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

INCLUDE_ASM("asm/main/nonmatchings/source/effect", ccEffPawSmoke__FP6ccCharf);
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
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effUpheavalFragment__FPfPffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effUpheavalFlash__FPfPffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSummonsRing__FPfiii);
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
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSummonsShockWave__FPfii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effSmmonsFragment__FPfPffii);
INCLUDE_ASM("asm/main/nonmatchings/source/effect", effPhysicalSkillHitShockWave__FPfi);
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
            static_cast<ccEff*>(eff->effPtr)->tex.clutChunk = (ccClutChunk*)ccParticleAdrs(p2);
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
            static_cast<ccEff*>(eff->effPtr)->tex.clutChunk = (ccClutChunk*)ccParticleAdrs(p2);
        }
    }
    return eff;
}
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

