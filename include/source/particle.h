#ifndef PARTICLE_H
#define PARTICLE_H

#include "libvu0.h"

class ccParticle;

class ccChar;

class ccLayer;

class ccParticleGeneratorParam {
public:
    /* 0x00 bit 0 */ unsigned short gType : 4;
    /* 0x00 bit 4 */ unsigned short rType : 4;
    /* 0x00 bit 8 */ unsigned short dType : 4;
    /* 0x01 */ unsigned char gSync : 1;
    /* 0x01 */ unsigned char pSync : 1;
    /* 0x01 */ unsigned char pRotRnd : 1;
    /* 0x02 */ unsigned short pPatRnd : 4;
    /* 0x04 */ signed short gLife;
    /* 0x08 */ float gRadius;
    /* 0x0C */ signed short pLife;
    /* 0x0E */ signed short pTex;
    /* 0x10 */ signed short pDirc;
    /* 0x12 */ signed short pRange;
    /* 0x14 */ float pIV;
    /* 0x18 */ float pGenRate;
    /* 0x1C */ float gRadiusRR;
    /* 0x20 */ float pLifeRR;
    /* 0x24 */ float pIVRR;
    /* 0x28 */ signed short pDircRR;
    /* 0x2A */ signed short pRangeRR;
    /* 0x2C */ signed short pFadeIn;
    /* 0x2E */ signed short pFadeOut;
    /* 0x30 */ signed short ffNum[4];
}; /* size 0x38 */
typedef char check_size_ccParticleGeneratorParam[sizeof(ccParticleGeneratorParam) == 0x38 ? 1 : -1];

class ccParticleForceFieldParam {
public:
    /* 0x00 bit 0 */ unsigned char calcType : 1;
    /* 0x01 */ unsigned char fieldType;
    /* 0x02 */ unsigned char forceType;
    /* 0x04 */ unsigned short rotate;
    /* 0x08 */ float radius;
    /* 0x10 */ sceVu0FVECTOR force;
}; /* size 0x20 */
typedef char check_size_ccParticleForceFieldParam[sizeof(ccParticleForceFieldParam) == 0x20 ? 1 : -1];

class ccParticleForceField {
public:
    /* 0x00 */ ccParticleForceFieldParam* param;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR scale;

#if defined(PARTICLE_IMPL) || defined(CCPARTICLE_FORCE_FIELD_CTOR)
    ccParticleForceField(ccParticleForceFieldParam* p)
    {
        param = p;
    }
#endif
#ifdef PARTICLE_IMPL
    int Calc(void* p);
#endif
}; /* size 0x30 */
typedef char check_size_ccParticleForceField[sizeof(ccParticleForceField) == 0x30 ? 1 : -1];

class ccParticleGenerator {
public:
    /* 0x00 */ ccParticleGeneratorParam* param;
    /* 0x04 bit 0 */ unsigned char distSW : 1;
    /* 0x04 bit 1 */ unsigned char gSyncFlag : 1;
    /* 0x04 bit 2 */ unsigned char pSyncFlag : 1;
    /* 0x04 bit 3 */ unsigned char pStopFlag : 1;
    /* 0x04 bit 4 */ unsigned char syncPosType : 1;
    /* 0x04 bit 5 */ unsigned char syncPosType2 : 1;
    /* 0x04 bit 6 */ int strFlag : 2;
    /* 0x05 bit 0 */ unsigned char pauseFlag : 1;
    /* 0x06 */ signed short pCnt;
    /* 0x08 */ signed short gAge;
    /* 0x0A */ signed short gLife;
    /* 0x0C */ signed short pLife;
    /* 0x0E */ signed short pNum;
    /* 0x10 */ signed short regularlyOfst;
    /* 0x14 */ void* syncRot;
    /* 0x18 */ void* syncPos;
    /* 0x1C */ void* syncPos2;
    /* 0x20 */ int* syncSW;
    /* 0x24 */ float gRate;
    /* 0x28 */ float gRateCnt;
    /* 0x2C */ signed short pTexMod;
    /* 0x30 */ ccParticleGenerator* next;
    /* 0x34 */ ccParticleForceField* ff[4];
    /* 0x44 */ ccLayer* layer;
    /* 0x50 */ sceVu0FVECTOR rot;
    /* 0x60 */ sceVu0FVECTOR pos;
    /* 0x70 */ sceVu0FVECTOR pos2;
    /* 0x80 */ sceVu0FVECTOR offset;
    /* 0x90 */ sceVu0FVECTOR offset2;
    /* 0xA0 */ sceVu0FVECTOR velocity;
    /* 0xB0 */ sceVu0FMATRIX mat;
    /* 0xF0 */ char killFlag;
    /* 0xF1 */ char endFlag;
    /* 0xF4 */ unsigned int sn;

    ccParticleGenerator(ccParticleGeneratorParam* gen, ccParticleForceFieldParam* ff0, ccParticleForceFieldParam* ff1, ccParticleForceFieldParam* ff2,
                        ccParticleForceFieldParam* ff3);
    void ParticleKill();
    ~ccParticleGenerator();
#ifdef PARTICLE_IMPL
    void Main();
    void* Generate();
#endif
#if defined(PARTICLE_IMPL) || defined(BOSSEFF_IMPL)
    void ParticleDelete();
#endif
}; /* size 0x100 */
typedef char check_size_ccParticleGenerator[sizeof(ccParticleGenerator) == 0x100 ? 1 : -1];

void startParticleGenerator(ccParticleGenerator* gp);

void ccParticleExplode(float* pos, float* speed, float scale, int type);

class ccConditionEffect {
public:
    /* 0x00 */ ccParticleGenerator* gene[5];
    /* 0x14 */ void* eff;
    /* 0x18 */ unsigned int effSN;
    /* 0x1C */ signed int now;

    ccConditionEffect(ccChar* cp, int now);
    ~ccConditionEffect();
}; /* size 0x20 */

class ccParticleEffectParam {
public:
    /* 0x00 */ signed short sync[4];
    /* 0x08 */ signed short geneNum[4];
    /* 0x10 */ float offset[4];
}; /* size 0x20 */

class ccParticleParam {
public:
    unsigned short style : 4;
    unsigned short anm : 4;
    unsigned short pat : 8;
}; /* size 0x2 */

void ccThParticle(void* data);
void ccParticleHitMark(float* pos);
void ccParticleHeal(ccChar* cp, int);
void ccParticleAttributeCritical(ccChar* target);
void startParticleEffect(ccChar* cp, int num);
void startParticleEffect2(float (*s)[4], float (*e)[4], int num, int* sw);
ccParticle* ccParticleSetup(int t, float* p, int life, int pat, ccParticleGenerator* gp);
void* ccParticleAdrs(int t);
void ccParticleCritical(ccChar* target);
void ccParticleDying(ccChar* target);
void ccParticleNoDamage(ccChar* target);
void ccParticleAttributeGuard(ccChar* target, ccChar* attacker);
ccConditionEffect* setConditionEffect(ccChar* cp);
void killConditionEffect(ccConditionEffect* ep);
void deleteConditionEffect(ccConditionEffect* ep);

#endif
