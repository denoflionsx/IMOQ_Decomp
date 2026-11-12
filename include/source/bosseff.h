#ifndef BOSSEFF_H
#define BOSSEFF_H

#include "source/boss.h"

class ccBossEffCinemaFade;
class ccIBossEff;
class ccBossCam;
class ThunderData;
class ccChar;
class ccAnm;

class HeDataSet {
public:
    /* 0x00 */ ccBossBlur* blur;
    /* 0x04 */ ccBossCam* bossCam;
    /* 0x08 */ void (*cbFunc)(ccChar*);
    /* 0x0C */ ccChar* target;
    /* 0x10 */ int KyviaLV;
}; /* size 0x14 */

class ccBossEffManager {
public:
    /* 0x0000 */ ccBossEffCinemaFade* m_cinema;
    /* 0x0004 */ ccBossBlur m_blur;
    /* 0x0034 */ ccIBossEff* m_effTbl[1024];
    /* 0x1034 */ unsigned char m_bInitialized;

    ccBossEffManager();
    ~ccBossEffManager();
    void Init();
    void Draw();
    void OnCinemaMode(int skillID);
    void OffCinemaMode();
    void Release();
    void DeleteAllEffects();
    unsigned char IsEnabledEffect(ccIBossEff* eff);
    unsigned char IsValidAdrs(ccIBossEff* eff);
}; /* size 0x1038 */
typedef char check_size_ccBossEffManager[sizeof(ccBossEffManager) == 0x1038 ? 1 : -1];

extern ccBossEffManager* _g_bossEffManager;

inline unsigned char IsBossEffEnabled(ccIBossEff* eff)
{
    return _g_bossEffManager->IsEnabledEffect(eff);
}

inline unsigned char IsBossEffValid(ccIBossEff* eff)
{
    return _g_bossEffManager->IsValidAdrs(eff);
}

void ccBoss03BlurParamCB(float* s, float* r, unsigned int* abgr);
void ccThBossEffect(void* data);
ccIBossEff* ccGetBossEffAdrs(int n);
int ccBossEffEruptionCreate(float* pos, short tex, float, float);
int ccBossEffThunderCreate(float* pos);
int ccBossEffSamonRingCreate(float* pos, float* rot, float* scale, int mode);
int ccBossEffIceMissileCreate(float (*Bdata)[4], int flg, int (*cbFunc)(float*, int), ccBossCam* Cam);
int ccBossEffLightningMissileCreate(float (*Bdata)[4], int flg, int (*cbFunc)(float*, int), ccBossCam* Cam);
int ccBossEffBlazeMissileCreate(float (*Bdata)[4], int flg, int (*cbFunc)(float*, int), ccBossCam* Cam);
int ccBossEffMeteoriteMissileCreate(float (*Bdata)[4], float ren, int IN, int OUT, int (*cbFunc)(float*), ccBossCam* Cam);
int ccBossEffThunderboltCreate(float* vec, int time, int ran, short num, ThunderData* dat);
int HellSpecialExpressCreate(float* pos, HeDataSet* func);
int ccBossEffWaveShockCreate(float* pos, float* dirc, float scale);
int ccBossEffMagicSquareCreate(float* pos, int Mode);
int ccBossEffNeedleCreate(float* p, float l, float v, float a, int n, short t1, short t2, short t3);
int ccBossEffMeteoSwormCreate(float* sp, float* ep, int n, float radius, float v, float (*syncPos)[4]);
int ccBossEffIceBreakCreate(float* tpos, float scale);
int ccBossEffThunderStormCreate(float* pos, float radius, int n);
int ccBossEffMagicalBallCreate(float ren, float* pos, ccBossBlur* blur, int (*cbFunc)(float*, int));
int ccBossEffDeadCreate(float* pos, float* ran, int time);
int ccBossEffRockTowerCreate(float* pos, int num);
int ccBossEffForceGeneratorCreate(float* pos, float* dirc, float velocity, float genR, float outR, int num, int life, int type);
int ccBossEffAutoSamonRingCreate(float* pos, float* dirc, float* param, int type);
int ccBossEffFinalPhotonFlashCreate(float* pos);
int ccBossEffSpikeRainCreate(ccChar* ch, ccChar* master, void (*funcCB)(ccChar*, float*, int));
int ccBossEffLaserShotCreate(float* sp, float* ep, float v);
int ccBossEffLightBallShockCreate(float* pos);
int ccBossEffStarDustFlashCreate(float* pos, float* targetPos);
int ccBossEffPollenCreate(float* pos);
int ccBossEffEnergyGrowCreate(float* pos, float* gp, float* vp, float* rp, float* fp, int life, int type);
int ccBossEffRefrectionLaserCreate(float* sp, float* ep, ccChar** tp, int tpNum, void (*func)(ccChar*));
int ccBossEffTransEffectCreate(float* pos);
int ccBossEffPhantomCreate(float* pos, float dirc);
int ccBossEffWaveCreate(float* pos, void (*func)(ccAnm*, float*));
int ccBossEffFlushCreate(float* pos, float ss, float es);
ccIBossEff* ccBossEffLaserRainCreate2(float* tpos, float range, float (*posTbl)[4], int tblNum);
ccIBossEff* ccBossEffTeraLaserCreate(float* pos, float* dirc, float* scale, float* tpos, int (*func)(float*));
ccIBossEff* ccBossEffRootDrainCreate(float* pos);
ccIBossEff* ccBossEffTransformCreate(float* pos);

#endif
