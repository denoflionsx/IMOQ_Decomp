#define PARTICLE_IMPL

#include "include_asm.h"
#include "math.h"
#include "source/common.h"
#include "source/particle.h"
#include "source/camera.h"
#include "system/libcc3d.h"
#include "system/libcc3d_eff.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "source/world_man.h"
#include "system/syslayer.h"
#include "system/thread.h"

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

    void Setup(ccParticleGenerator* gp, int t, int x, int flag);
    void Main();
    void MainStr();
}; /* size 0xb0 */
typedef char check_size_ccParticle[sizeof(ccParticle) == 0xb0 ? 1 : -1];

class P_CCS {
public:
    /* 0x00 */ char* ccs;
    /* 0x04 */ char* anm;
}; /* size 0x8 */

class ccParticleCtrl {
public:
    /* 0x00 */ ccParticleGenerator* gTop;
    /* 0x04 */ ccParticleGenerator* gTail;
    /* 0x08 */ ccParticle* pWork;
    /* 0x0C */ signed short gNum;
    /* 0x0E */ signed short pNum;
    /* 0x10 */ signed short pMax;
    /* 0x12 */ signed short strFlag;
    /* 0x14 */ signed int particleSearch;

    ccParticleCtrl(int strFlag);
    ~ccParticleCtrl();
    void InitParticleCtrl(int strFlag);
    void FreeParticleCtrl();
    void Main();
    ccParticle* GenerateParticle();
    int SearchGenerator(ccParticleGenerator* gp)
    {
        ccParticleGenerator* g;

        if (!gTop || !gp) {
            return 0;
        }
        for (g = gTop; g; g = g->next) {
            if (g == gp) {
                return 1;
            }
        }
        return 0;
    }
    void DelGenerator(ccParticleGenerator* gp);
    void AddGenerator(ccParticleGenerator* gp)
    {
        gp->next = 0;
        if (!gTop) {
            gTop = gp;
        }
        if (gTail) {
            gTail->next = gp;
        }
        gTail = gp;
        gNum++;
    }
}; /* size 0x18 */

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
    /* 0x64 */ char unk64[0x70 - 0x64]; // not reconstructed yet
    /* 0x70 */ signed short lifeTime;
    /* 0x72 */ char unk72[0x80 - 0x72]; // not reconstructed yet
    /* 0x80 */ float velocity;
    /* 0x84 */ float transparency;
    /* 0x88 */ ccChar* targetPtr;
    /* 0x8C */ ccEff* effPtr;
    /* 0x90 */ char unk90[0x9C - 0x90]; // not reconstructed yet
    /* 0x9C */ ccLayer* layer;
    /* 0xA0 */ int temp[4];
    /* 0xB0 */ unsigned int sn;
}; /* size 0xc0 */

// Status particles shown on a character, one generator per condition.
class ccConditionEffect {
public:
    /* 0x00 */ ccParticleGenerator* gene[5];
    /* 0x14 */ void* eff;
    /* 0x18 */ unsigned int effSN;
    /* 0x1C */ signed int now;

    ccConditionEffect(ccChar* cp, int now);
    ~ccConditionEffect();
}; /* size 0x20 */

extern void* particleCcsAdrs[245];
extern ccParticle particles[2000];
extern ccParticle particlesStr[150];
extern ccParticleGeneratorParam particleGeneratorTbl[];

// Up to four generators per effect; sync 2 and 3 lift a synced generator to the
// character's head or half its height.
class ccParticleEffectParam {
public:
    /* 0x00 */ signed short sync[4];
    /* 0x08 */ signed short geneNum[4];
    /* 0x10 */ float offset[4];
}; /* size 0x20 */

extern ccParticleEffectParam particleEffectTbl[];

void ccParticleCtrlAddGenerator(ccParticleGenerator* gp);
void ccParticleCtrlParticleCountUp();
ccParticle* ccParticleCtrlGenerateParticle();
ccParticle* ccParticleSetup(int t, float* pos, int life, int x, ccParticleGenerator* gp);
ccEffect* ccNewEffect(int e);
extern ccLayer* effSBL;

// Inferred inline API; the name is ours.
inline void SetSyncPos(ccParticleGenerator* gp, float* p)
{
    gp->syncPosType = 0;
    gp->syncPos = p;
}

int ccCheckParticleGenerator(ccParticleGenerator* gp);

// File-local in retail; the assembly .sbss still owns them because MWCC packs
// p2Num beside particleThreadStrFlag, while retail pads each short to a word.
extern ccParticleCtrl* particleSystem;
extern ccParticleCtrl* particleSystemStr;
extern unsigned int generatorSerialNum;
extern unsigned int particleSerialNum;
extern unsigned short particleThreadStrFlag;
extern unsigned short p2Num;
extern int strEffectStopFlag;

INCLUDE_RODATA("asm/main/nonmatchings/source/particle", oneVector);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", Polyhedron82Table);

INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit832_372C78);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit833_372C88);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit834_372C98);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit835_372CA8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit836_372CB8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit837_372CC8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit838_372CD8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit839_372CE8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit840_372CF8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit841_372D08);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit842_372D18);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit843_372D28);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit844_372D38);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit845_372D48);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit846_372D58);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit847_372D68);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit848_372D78);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit849_372D88);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit850_372D98);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit851_372DA8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit852_372DB8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit853_372DC8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit854_372DD8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit855_372DE8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit856_372DF8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit857_372E08);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit858_372E18);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit859_372E28);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit860_372E38);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit861_372E48);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit862_372E58);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit863_372E68);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit864_372E78);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit865_372E88);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit866_372E98);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit867_372EA8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit868_372EB8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit869_372EC8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit870_372ED8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit871_372EE8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit872_372EF8);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit873_372F08);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit874_372F18);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit875_372F28);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit876_372F38);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit877_372F48);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit878_372F58);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit879_372F68);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit880_372F78);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit881_372F88);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit882_372F90);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit883_372FA0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit884_372FB0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit885_372FC0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit886_372FD0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit887_372FE0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit888_372FF0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit889_373000);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit890_373010);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit891_373020);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit892_373030);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit893_373040);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit894_373050);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit895_373060);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit896_373070);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit897_373080);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit898_373090);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit899_3730A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit900_3730B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit901_3730C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit902_3730D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit903_3730E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit904_3730F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit905_373100);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit906_373110);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit907_373120);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit908_373130);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit909_373140);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit910_373150);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit911_373160);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit912_373170);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit913_373180);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit914_373190);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit915_3731A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit916_3731B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit917_3731C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit918_3731D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit919_3731E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit920_3731F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit921_373200);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit922_373210);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit923_373220);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit924_373230);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit925_373240);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit926_373250);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit927_373260);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit928_373270);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit929_373280);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit930_373290);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit931_3732A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit932_3732B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit933_3732C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit934_3732D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit935_3732E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit936_3732F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit937_373300);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit938_373310);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit939_373320);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit940_373330);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit941_373340);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit942_373350);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit943_373360);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit944_373370);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit945_373380);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit946_373390);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit947_3733A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit948_3733B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit949_3733C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit950_3733D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit951_3733E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit952_3733F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit953_373400);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit954_373410);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit955_373420);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit956_373430);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit957_373440);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit958_373450);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit959_373460);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit960_373470);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit961_373480);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit962_373490);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit963_3734A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit964_3734B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit965_3734C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit966_3734D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit967_3734E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit968_3734F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit969_373500);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit970_373510);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit971_373520);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit972_373530);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit973_373540);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit974_373550);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit975_373560);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit976_373570);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit977_373580);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit978_373590);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit979_3735A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit980_3735B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit981_3735C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit982_3735D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit983_3735E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit984_3735F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit985_373600);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit986_373610);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit987_373620);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit988_373630);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit989_373640);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit990_373650);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit991_373660);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit992_373670);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit993_373680);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit994_373690);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit995_3736A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit996_3736B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit997_3736C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit998_3736D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit999_3736E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1000_3736F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1001_373700);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1002_373710);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1003_373720);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1004_373730);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1005_373740);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1006_373750);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1007_373760);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1008_373770);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1009_373780);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1010_373790);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1011_3737A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1012_3737B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1013_3737C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1014_3737D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1015_3737E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1016_3737F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1017_373800);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1018_373810);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1019_373820);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1020_373830);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1021_373840);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1022_373850);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1023_373860);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1024_373870);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1025_373880);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1026_373890);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1027_3738A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1028_3738B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1029_3738C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1030_3738D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1031_3738E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1032_3738F0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1033_373900);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1034_373910);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1035_373920);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1036_373930);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1037_373940);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1038_373950);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1039_373960);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1040_373970);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1041_373980);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1042_373990);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1043_3739A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1044_3739B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1045_3739C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", lit1046_3739D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/particle", particleCcsAnmTbl);
void ccThParticleDelete(void*);
void ccThParticleStrDelete(void*);

void ccThParticle(void* data)
{
    ccTscb* tsm = (ccTscb*)data;
    ccParticleCtrl* pcp;
    int strFlag;

    strFlag = tsm->param[0];
    pcp = new ccParticleCtrl(strFlag);
    if (strFlag) {
        particleSystemStr = pcp;
        tsm->name = "PARTICLE(STR)";
        tsm->func = ccThParticleStrDelete;
        tsm->tmng = 0;
        particleThreadStrFlag = 1;
    }
    else {
        particleSystem = pcp;
        tsm->name = "PARTICLE";
        tsm->func = ccThParticleDelete;
        tsm->tmng = 0;
    }
    for (;;) {
        tsm->Breath(1);
        pcp->Main();
    }
}
void ccThParticleDelete(void*)
{
    delete particleSystem;
    particleSystem = 0;
}
void ccThParticleStrDelete(void*)
{
    delete particleSystemStr;
    particleSystemStr = 0;
    particleThreadStrFlag = 0;
}
void ccParticleHitMark(float* pos)
{
    ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[1], 0, 0, 0, 0);

    sceVu0CopyVector(gp->pos, pos);
    ccParticleCtrlAddGenerator(gp);
}
void ccParticleHeal(ccChar* cp, int)
{
    ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[2], 0, 0, 0, 0);
    float* p = cp->pos;

    gp->syncPosType = 0;
    gp->syncPos = p;
    ccParticleCtrlAddGenerator(gp);
}
#ifdef NON_MATCHING
// The generator result and &v[2] are kept in different registers.
void ccParticleCritical(ccChar* cp)
{
    sceVu0FVECTOR v;
    ccParticleGenerator* gp;
    ccEffect* ep;

    *(u_long128*)v = 0;
    v[2] = 0.5f * cp->base->height;
    gp = new ccParticleGenerator(&particleGeneratorTbl[59], 0, 0, 0, 0);
    SetSyncPos(gp, cp->pos);
    sceVu0CopyVector(gp->offset, v);
    ccParticleCtrlAddGenerator(gp);
    ep = ccNewEffect(0x97);
    if (ep) {
        sceVu0CopyVector(v, cp->pos);
        v[2] += 0.5f * cp->base->height;
        sceVu0CopyVector(ep->offset, v);
        ep->lifeTime = 50;
        ep->velocity = 10.0f;
        ep->temp[0] = 0;
        ep->effPtr->SetRenderState(S_ZENABLE, 0);
        ep->layer = effSBL;
    }
    sceVu0CopyVector(v, cp->pos);
    if (checkCameraShakeRange(v)) {
        cameraShake(0, 2, 2, 0);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/particle", ccParticleCritical__FP6ccChar);
#endif
INCLUDE_ASM("asm/main/nonmatchings/source/particle", ccParticleDying__FP6ccChar);
#ifdef NON_MATCHING
// The generator result and &v[2] are kept in different registers.
void ccParticleNoDamage(ccChar* cp)
{
    sceVu0FVECTOR v;
    ccParticleGenerator* gp;
    ccEffect* ep;

    *(u_long128*)v = 0;
    v[2] = 15.0f + cp->base->height;
    gp = new ccParticleGenerator(&particleGeneratorTbl[207], 0, 0, 0, 0);
    SetSyncPos(gp, cp->pos);
    sceVu0CopyVector(gp->offset, v);
    ccParticleCtrlAddGenerator(gp);
    gp = new ccParticleGenerator(&particleGeneratorTbl[208], 0, 0, 0, 0);
    SetSyncPos(gp, cp->pos);
    sceVu0CopyVector(gp->offset, v);
    ccParticleCtrlAddGenerator(gp);
    ep = ccNewEffect(0x98);
    if (ep) {
        sceVu0CopyVector(v, cp->pos);
        v[2] += 0.5f * cp->base->height;
        sceVu0CopyVector(ep->offset, v);
        ep->lifeTime = 50;
        ep->velocity = 10.0f;
        ep->temp[0] = 0;
        ep->effPtr->SetRenderState(S_ZENABLE, 0);
        ep->layer = effSBL;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/particle", ccParticleNoDamage__FP6ccChar);
#endif
INCLUDE_ASM("asm/main/nonmatchings/source/particle", ccParticleAttributeCritical__FP6ccChar);
INCLUDE_ASM("asm/main/nonmatchings/source/particle", ccParticleAttributeGuard__FP6ccCharP6ccChar);
void ccParticleExplode(float* pos, float* speed, float scale, int type)
{
    int pt;
    ccParticle* pp;

    switch (type) {
    case 0:
        pt = 10;
        break;
    case 1:
        pt = 155;
        break;
    case 2:
        pt = 44;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        pt = type + 202;
        break;
    }
    pp = ccParticleSetup(pt, pos, -1, 0, 0);
    if (pp) {
        sceVu0CopyVector(pp->velocity, speed);
        pp->speed = fabs(sqrtf(sceVu0InnerProduct(pp->velocity, pp->velocity)));
        pp->scale[0] = pp->scale[1] = scale;
    }
}
INCLUDE_ASM("asm/main/nonmatchings/source/particle", Calc__20ccParticleForceFieldFPv);
INCLUDE_ASM("asm/main/nonmatchings/source/particle", __ct__19ccParticleGeneratorFP24ccParticleGeneratorParamP25ccParticleForceFieldParamP25ccParticleForceFieldParamP25ccParticleForceFieldParamP25ccParticleForceFieldParam);
ccParticleGenerator::~ccParticleGenerator()
{
    int i;

    for (i = 0; i < 4; i++) {
        if (ff[i]) {
            delete ff[i];
        }
    }
}
INCLUDE_ASM("asm/main/nonmatchings/source/particle", Generate__19ccParticleGeneratorFv);
INCLUDE_ASM("asm/main/nonmatchings/source/particle", Main__19ccParticleGeneratorFv);
void ccParticleGenerator::ParticleKill()
{
    if (ccCheckParticleGenerator(this)) {
        killFlag = 2;
    }
}
void ccParticleGenerator::ParticleDelete()
{
    if (ccCheckParticleGenerator(this)) {
        killFlag = 3;
    }
}
INCLUDE_ASM("asm/main/nonmatchings/source/particle", Setup__10ccParticleFP19ccParticleGeneratoriii);
INCLUDE_ASM("asm/main/nonmatchings/source/particle", Main__10ccParticleFv);
INCLUDE_ASM("asm/main/nonmatchings/source/particle", MainStr__10ccParticleFv);
ccParticleCtrl::ccParticleCtrl(int strFlag)
{
    InitParticleCtrl(strFlag);
}
ccParticleCtrl::~ccParticleCtrl()
{
    FreeParticleCtrl();
}
#ifdef NON_MATCHING
// Needs particleCcsAnmTbl migrated from its INCLUDE_RODATA blob.
void ccParticleCtrl::InitParticleCtrl(int strFlag)
{
    ccParticle* p;
    int i;

    for (i = 0; i < 245; i++) {
        particleCcsAdrs[i] = ccStream::GetCCSAdrs(particleCcsAnmTbl[i].ccs)->GetChunkAdrsF(particleCcsAnmTbl[i].anm, 0);
    }
    gTop = 0;
    gTail = 0;
    this->strFlag = strFlag;
    if (strFlag) {
        pWork = particlesStr;
        pMax = 150;
    }
    else {
        pWork = particles;
        pMax = 2000;
    }
    gNum = 0;
    pNum = 0;
    particleSearch = 0;
    for (i = 0, p = pWork; i < pMax; i++, p++) {
        p->texID = -1;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/particle", InitParticleCtrl__14ccParticleCtrlFi);
#endif
void ccParticleCtrl::FreeParticleCtrl()
{
    ccParticleGenerator* gp;
    ccParticleGenerator* next;
    int i;
    ccParticle* p;

    for (gp = gTop; gp; gp = next) {
        next = gp->next;
        DelGenerator(gp);
        delete gp;
    }
    for (p = pWork, i = 0; i < pMax; i++, p++) {
        if (pWork[i].texID != -1 && p->pChar) {
            switch (p->style) {
            case 0:
                delete p->pChar;
                break;
            case 1:
                delete (ccClump*)p->pChar;
                break;
            case 2:
                delete (ccAnm*)p->pChar;
                break;
            }
            p->pChar = 0;
        }
    }
}
// Searches for a free particle (texID -1), alternating direction on each call.
ccParticle* ccParticleCtrl::GenerateParticle()
{
    ccParticle* p;
    int i;

    particleSearch = (unsigned short)(particleSearch ? 0 : 1);
    if (particleSearch) {
        p = pWork;
        for (i = 0; i < pMax; i++, p++) {
            if (p->texID == -1) {
                return p;
            }
        }
    }
    else {
        p = &pWork[pMax - 1];
        for (i = pMax - 1; i > -1; i--, p--) {
            if (p->texID == -1) {
                return p;
            }
        }
    }
    return 0;
}
#ifdef NON_MATCHING
// Retail enters the predecessor search directly from the head test.
void ccParticleCtrl::DelGenerator(ccParticleGenerator* gp)
{
    ccParticleGenerator* prev;

    if (!gTop) {
        return;
    }
    if (gTop == gp) {
        gTop = gTop->next;
        if (!gTop) {
            gTail = 0;
        }
    }
    else {
        ccParticleGenerator* g;

        for (prev = gTop; (g = prev->next) != gp; prev = g) {
        }
        prev->next = g->next;
        if (!prev->next) {
            gTail = prev;
        }
    }
    gNum--;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/particle", DelGenerator__14ccParticleCtrlFP19ccParticleGenerator);
#endif
void ccParticleCtrl::Main()
{
    int i;
    ccParticleGenerator* gp;
    ccParticleGenerator* gpNext;
    ccParticle* p2;
    ccLayer* alp;

    for (gp = gTop; gp; gp = gpNext) {
        gp->Main();
        gpNext = gp->next;
        if (gp->endFlag) {
            DelGenerator(gp);
            delete gp;
        }
    }
    alp = ccLayer::active;
    for (p2 = pWork, i = 0; i < pMax; i++, p2++) {
        if (p2->texID != -1) {
            if (p2->layer) {
                ccLayer::active = p2->layer;
            }
            else {
                ccLayer::active = worldman->effLayer;
            }
            if (p2->strFlag) {
                p2->MainStr();
            }
            else {
                p2->Main();
            }
            // A particle that finished this frame releases its counts.
            if (p2->texID == -1) {
                if (p2->gene) {
                    p2->gene->pCnt--;
                }
                pNum--;
            }
        }
    }
    ccLayer::active = alp;
}
INCLUDE_ASM("asm/main/nonmatchings/source/particle", __ct__17ccConditionEffectFP6ccChari);
// now is 0 to fade the generators out, or -1 to remove them at once.
ccConditionEffect::~ccConditionEffect()
{
    int i;
    ccEffect* ep;

    for (i = 0; i < 5; i++) {
        if (gene[i]) {
            if (now == 0) {
                gene[i]->ParticleKill();
            }
            else if (now == -1) {
                gene[i]->ParticleDelete();
            }
            gene[i] = 0;
        }
    }
    ep = (ccEffect*)eff;
    if (ep && effSN == ep->sn) {
        ep->endFlag = 1;
    }
}
#ifdef NON_MATCHING
// Retail loads conditionNum before setting up the constructor's other arguments.
ccConditionEffect* setConditionEffect(ccChar* cp)
{
    ccConditionEffect* ep;

    ep = new ccConditionEffect(cp, cp->conditionNum);
    return ep;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/particle", setConditionEffect__FP6ccChar);
#endif
void killConditionEffect(ccConditionEffect* ce)
{
    if (ce) {
        ce->now = 0;
        delete ce;
    }
}
void deleteConditionEffect(ccConditionEffect* ce)
{
    if (ce) {
        ce->now = -1;
        delete ce;
    }
}
#ifdef NON_MATCHING
// Retail recomputes the table index after each allocation.
void startParticleEffect(ccChar* cp, int num)
{
    int i;
    ccParticleGenerator* gp;
    sceVu0FVECTOR pos;
    float head;
    float half;
    ccParticleEffectParam* ep;

    head = cp->base->height;
    half = 0.5f * head;
    ep = &particleEffectTbl[num];
    for (i = 0; i < 4; i++) {
        if (ep->geneNum[i] != -1) {
            gp = new ccParticleGenerator(&particleGeneratorTbl[ep->geneNum[i]], 0, 0, 0, 0);
            if (gp->gSyncFlag) {
                *(u_long128*)pos = 0;
                pos[2] = ep->offset[i];
                if (ep->sync[i] == 2) {
                    pos[2] += head;
                }
                else if (ep->sync[i] == 3) {
                    pos[2] += half;
                }
                sceVu0CopyVector(gp->offset, pos);
                SetSyncPos(gp, cp->pos);
            }
            else {
                sceVu0CopyVector(pos, cp->pos);
                pos[2] += ep->offset[i];
                sceVu0CopyVector(gp->pos, pos);
            }
            ccParticleCtrlAddGenerator(gp);
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/particle", startParticleEffect__FP6ccChari);
#endif
INCLUDE_ASM("asm/main/nonmatchings/source/particle", startParticleEffect2__FPA4_fPA4_fiPi);
void startParticleGenerator(ccParticleGenerator* gp)
{
    ccParticleCtrlAddGenerator(gp);
}
ccParticle* ccParticleSetup(int t, float* pos, int life, int x, ccParticleGenerator* gp)
{
    ccParticle* p = ccParticleCtrlGenerateParticle();

    if (p) {
        p->Setup(gp, t, x, 1);
        sceVu0CopyVector(p->pos, pos);
        p->lifeTime = life;
        ccParticleCtrlParticleCountUp();
        p2Num++;
    }
    return p;
}
void* ccParticleAdrs(int t)
{
    return particleCcsAdrs[t];
}
void ccParticleCtrlAddGenerator(ccParticleGenerator* gp)
{
    if (particleThreadStrFlag) {
        particleSystemStr->AddGenerator(gp);
    }
    else {
        particleSystem->AddGenerator(gp);
    }
}
void ccParticleCtrlParticleCountUp()
{
    if (particleThreadStrFlag) {
        particleSystemStr->pNum++;
    }
    else {
        particleSystem->pNum++;
    }
}
ccParticle* ccParticleCtrlGenerateParticle()
{
    if (particleThreadStrFlag) {
        return particleSystemStr->GenerateParticle();
    }
    return particleSystem->GenerateParticle();
}
int ccCheckParticleGenerator(ccParticleGenerator* gp)
{
    if (particleSystem && particleSystem->SearchGenerator(gp)) {
        return 1;
    }
    if (particleSystemStr && particleSystemStr->SearchGenerator(gp)) {
        return 1;
    }
    return 0;
}
