#line 2 "D:\\usr\\RpgUS\\prog\\source\\bosseff.h"
#ifndef BOSSEFF_H
#define BOSSEFF_H

#include "source/areabk0.h"
#include "source/boss.h"
#include "source/particle.h"
#include "system/libcc3d.h"

class ccMask;
class ccSkill;
class ENERGY_T;

// Magic square modes in the PAL effect menu.
enum {
    ICE_MODE,
    LIGHTNING_MODE,
    BLAZE_MODE,
    BRIGHT_BLUE_MODE,
    BRIGHT_RED_MODE,
    BRIGHT_YELLOW_MODE,
    BRIGHT_GREEN_MODE,
    BRIGHT_PERPLE_MODE,
    BRIGHT_WHITE_MODE,
    BRIGHT_BROWN_MODE,
};

typedef int (*ccBossEffMissileCB)(float*, int);
typedef int (*ccBossEffMeteoriteCB)(float*);
typedef int (*ccBossEffMeteoCB)(float*);
#ifndef VERSION_JP
typedef int (*ccBossEffTeraLaserCB)(float*);
#endif
typedef void (*ccBossEffRefrectionLaserCB)(ccChar*);
#ifndef VERSION_JP
typedef void (*ccBossEffSpikeRainCB)(ccChar*, float*, int);
typedef void (*ccBossEffWaveCB)(ccAnm*, float*);
#endif

class ccIBossEff {
public:
    /* 0x00 */ unsigned char m_bEnabled;
#ifndef VERSION_JP
    /* 0x04 */ int m_actCount;
    /* 0x08 */ int m_actProccess;
#endif
    /* 0x0C, JP 0x04: vtable pointer */

    ccIBossEff()
    {
        m_bEnabled = 0;
#ifndef VERSION_JP
        m_actProccess = 0;
        m_actCount = 0;
#endif
    }

    virtual void Draw() = 0;
    virtual ~ccIBossEff()
    {
    }

#ifndef VERSION_JP
    static ccBossCam* cmn_bossCam;
#endif
}; /* size 0x10, JP 0x8 */
#ifdef VERSION_JP
typedef char check_size_ccIBossEff[sizeof(ccIBossEff) == 0x8 ? 1 : -1];
#else
typedef char check_size_ccIBossEff[sizeof(ccIBossEff) == 0x10 ? 1 : -1];
#endif

class ccBossEffThunderbolt : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR CenterPos;
    /* 0x20 */ sceVu0FVECTOR TopPos;
    /* 0x30 */ sceVu0FVECTOR* Spot;
    /* 0x34 */ sceVu0FVECTOR* Pos;
    /* 0x38 */ sceVu0FVECTOR* Scale;
    /* 0x3C */ int TopRange;
    /* 0x40 */ int BottomRange;
    /* 0x44 */ int Thunder_Mode;
    /* 0x48 */ short Num;
    /* 0x4A */ unsigned char flg;
    /* 0x4B */ unsigned char flg2;
    /* 0x4C */ short* BreakPoint;
    /* 0x50 */ int hoge;
    /* 0x60 */ ThunderData DefaultData;
    /* 0xA0 */ float DefaultAngle;
    /* 0xA4 */ float RandAngle;
    /* 0xA8 */ int DefaultScale;
    /* 0xAC */ int RandScale;
    /* 0xB0 */ sceVu0FVECTOR RndPoint;
    /* 0xC0 */ sceVu0FMATRIX SpMat;
    /* 0x100 */ ccStream* Effccsc;
    /* 0x104 */ ccClump* EffCmp;
    /* 0x108 */ int Time;
    /* 0x10C */ unsigned char EndFlg;

    ccBossEffThunderbolt(float* vec, int SetTime, int Ran, short num, ThunderData* dat);
    virtual ~ccBossEffThunderbolt();
    virtual void Draw();
    void UnitPoint();
    void SetBreakPoint();
}; /* size 0x110 */
typedef char check_size_ccBossEffThunderbolt[sizeof(ccBossEffThunderbolt) == 0x110 ? 1 : -1];

class ccEffSamonRing : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR Pos;
    /* 0x20 */ sceVu0FVECTOR Rot;
    /* 0x30 */ sceVu0FVECTOR Scale;
    /* 0x40 */ sceVu0FVECTOR Spoint;
    /* 0x50 */ char* CMPSTR;
    /* 0x54 */ char* CLUTSTR;
    /* 0x58 */ char* CLUT;
    /* 0x5C */ char* CCSSTR;
    /* 0x60 */ unsigned char EnyFlg;
    /* 0x64 */ int Flg;
    /* 0x68 */ int* FlgP;
    /* 0x6C */ float Transparency;
    /* 0x70 */ float Tpoint;
    /* 0x74 */ ccStream* Effccsc;
    /* 0x78 */ ccClump* EffCmp;

    void SetEnyFlg(unsigned char flag)
    {
        EnyFlg = flag;
    }

    ccEffSamonRing(float* VP, float* VR, float* VS, int Mode);
    virtual void Draw();
    virtual ~ccEffSamonRing();
    void SetModel(int Mode);
    void BurstScale(float* scale);
    void BurstTransparency(float trans);
    void SetPosRot(float* pos, float* rot);
}; /* size 0x80 */
typedef char check_size_ccEffSamonRing[sizeof(ccEffSamonRing) == 0x80 ? 1 : -1];

#ifndef VERSION_JP
class CinemaDataSet {
public:
    /* 0x00 */ float TopX;
    /* 0x04 */ float TopY;
    /* 0x08 */ float BotX;
    /* 0x0C */ float BotY;
}; /* size 0x10 */

class CINEMASKILLNAME_T {
public:
    /* 0x00 */ char* ccsName;
    /* 0x04 */ char* texName;
    /* 0x08 */ int nameIndex;
}; /* size 0xC */

class ccBossEffCinemaFade : public ccIBossEff {
public:
    /* 0x10 */ int CineMode;
    /* 0x14 */ ccLayer* m_layer;
    /* 0x18 */ ccScFade* scfade;
    /* 0x1C */ ccMask* m_name;
    /* 0x20 */ CINEMASKILLNAME_T* m_cinemaName;
    /* 0x24 */ float m_texTransparency;
    /* 0x28 */ int m_drawNameFlag;
    /* 0x2C */ CinemaDataSet CinemaData;
    /* 0x3C */ CinemaDataSet NowCinemaData;
    /* 0x4C */ CinemaDataSet tempDat;
    /* 0x5C */ int CinemaHight;

    ccBossEffCinemaFade(CinemaDataSet* Data);
    virtual ~ccBossEffCinemaFade();
    virtual void Draw();
    void Init(CinemaDataSet* Data);
    void SetupSkillName(CINEMASKILLNAME_T* c);
    void CinemaOn(int skillID);
#ifndef VERSION_US
    void SkillCinemaOn(int skillID);
#endif
    void CinemaOff();
    void Clear();
    int GetCineMode()
    {
        return CineMode;
    }
}; /* size 0x60 */
typedef char check_size_ccBossEffCinemaFade[sizeof(ccBossEffCinemaFade) == 0x60 ? 1 : -1];
#endif

class ccBossEffFinalPhotonFlash : public ccIBossEff {
public:
    /* 0x10, JP 0x08 */ ccEff* m_corona;
    /* 0x20, JP 0x10 */ sceVu0FVECTOR m_pos;
    /* 0x30, JP 0x20 */ float m_scale;
    /* 0x34, JP 0x24 */ int m_actCount;
    /* 0x38, JP 0x28 */ int m_actProccess;
#ifndef VERSION_JP
    /* 0x3C */ int m_flashSE;
    /* 0x40 */ int m_expSE;
#endif
    /* 0x44, JP 0x2C */ ccClump* m_aura;

    ccBossEffFinalPhotonFlash(float* pos);
    void Explode();
    virtual void Draw();
    virtual ~ccBossEffFinalPhotonFlash();
}; /* size 0x50, JP 0x30 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffFinalPhotonFlash[sizeof(ccBossEffFinalPhotonFlash) == 0x30 ? 1 : -1];
#else
typedef char check_size_ccBossEffFinalPhotonFlash[sizeof(ccBossEffFinalPhotonFlash) == 0x50 ? 1 : -1];
#endif

class ccBossEffAutoSamonRing : public ccIBossEff {
public:
    /* 0x10, JP 0x08 */ ccEffSamonRing* m_ring;
    /* 0x14, JP 0x0C */ float m_scale;
    /* 0x18, JP 0x10 */ float m_maxScale;
    /* 0x1C, JP 0x14 */ float m_scaleSpd;

    ccBossEffAutoSamonRing(float* pos, float* dirc, float* param, int type)
    {
        float scale[4];
        scale[0] = scale[1] = scale[2] = param[0];
        scale[3] = 1.0f;
        m_ring = new ccEffSamonRing(pos, dirc, scale, type);
        m_ring->SetEnyFlg(1);
        m_scale = param[0];
        m_scaleSpd = param[1];
        m_maxScale = param[2];
        m_bEnabled = 1;
    }

    virtual void Draw();
    virtual ~ccBossEffAutoSamonRing();
}; /* size 0x20, JP 0x18 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffAutoSamonRing[sizeof(ccBossEffAutoSamonRing) == 0x18 ? 1 : -1];
#else
typedef char check_size_ccBossEffAutoSamonRing[sizeof(ccBossEffAutoSamonRing) == 0x20 ? 1 : -1];

class ccBossEffWave : public ccIBossEff {
public:
    /* 0x10 */ ccAnm* m_anmWave;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ ccBossEffWaveCB m_func;

    ccBossEffWave(float* pos, ccBossEffWaveCB func);
    virtual ~ccBossEffWave();
    virtual void Draw();
}; /* size 0x40 */
typedef char check_size_ccBossEffWave[sizeof(ccBossEffWave) == 0x40 ? 1 : -1];

class ccBossEffFlush : public ccIBossEff {
public:
    /* 0x10 */ float m_ss;
    /* 0x14 */ float m_es;
    /* 0x18 */ float m_scale;
    /* 0x1C */ ccEff* m_corona;
    /* 0x20 */ sceVu0FVECTOR m_pos;

    ccBossEffFlush(float* pos, float ss, float es);
    virtual void Draw();
    virtual ~ccBossEffFlush();
}; /* size 0x30 */
typedef char check_size_ccBossEffFlush[sizeof(ccBossEffFlush) == 0x30 ? 1 : -1];
#endif

class ccBossEffLaserShot : public ccIBossEff {
public:
    /* 0x10, JP 0x08 */ ccClump* m_laser;
    /* 0x20, JP 0x10 */ sceVu0FVECTOR m_pos;
    /* 0x30, JP 0x20 */ sceVu0FVECTOR m_sp;
    /* 0x40, JP 0x30 */ sceVu0FVECTOR m_ep;
    /* 0x50, JP 0x40 */ sceVu0FVECTOR m_velocity;

    ccBossEffLaserShot(float* sp, float* ep, float v);
    virtual ~ccBossEffLaserShot();
    virtual void Draw();
}; /* size 0x60, JP 0x50 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffLaserShot[sizeof(ccBossEffLaserShot) == 0x50 ? 1 : -1];
#else
typedef char check_size_ccBossEffLaserShot[sizeof(ccBossEffLaserShot) == 0x60 ? 1 : -1];
#endif

class ccBossEffWaveShock : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR dirc;
    /* 0x30 */ ccAnm* anm;
    /* 0x34 */ float scale;

#ifdef VERSION_US
    ccBossEffWaveShock(float* p, float s);
#else
    ccBossEffWaveShock(float* p, float* d, float s);
#endif
    virtual ~ccBossEffWaveShock();
    virtual void Draw();
}; /* size 0x40 */
typedef char check_size_ccBossEffWaveShock[sizeof(ccBossEffWaveShock) == 0x40 ? 1 : -1];

class ccBossEffLightBallShock : public ccIBossEff {
public:
    /* 0x10, JP 0x08 */ ccClump* m_dome;
    /* 0x14, JP 0x0C */ float m_transparency;
    /* 0x20, JP 0x10 */ sceVu0FVECTOR m_pos;
    /* 0x30, JP 0x20 */ float m_scale;
    /* 0x34, JP 0x24 */ int m_actCount;

    ccBossEffLightBallShock(float* pos);
    virtual void Draw();
    virtual ~ccBossEffLightBallShock();
}; /* size 0x40, JP 0x30 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffLightBallShock[sizeof(ccBossEffLightBallShock) == 0x30 ? 1 : -1];
#else
typedef char check_size_ccBossEffLightBallShock[sizeof(ccBossEffLightBallShock) == 0x40 ? 1 : -1];

class ccBossEffPhantom : public ccIBossEff {
public:
    class ELEMENT_T {
    public:
        /* 0x0 */ ccParticleGenerator* gp;
        /* 0x10 */ sceVu0FVECTOR pos;
        /* 0x20 */ sceVu0FVECTOR basePos;
        /* 0x30 */ sceVu0FVECTOR velocity;
        /* 0x40 */ int status;
        /* 0x44 */ float rot;
        /* 0x48 */ int interval;
        /* 0x4C */ int colorIndex;
    }; /* size 0x50 */

    /* 0x10 */ ccEff* m_corona;
    /* 0x20 */ ELEMENT_T m_elements[14];
    /* 0x480 */ float m_scale;
    /* 0x484 */ float m_radius;
    /* 0x490 */ sceVu0FVECTOR m_pos;
    /* 0x4A0 */ sceVu0FVECTOR m_posP;
    /* 0x4B0 */ sceVu0FVECTOR m_camPos;
    /* 0x4C0 */ sceVu0FVECTOR m_basePos;
    /* 0x4D0 */ int m_actProccess;
    /* 0x4D4 */ int m_actCount;
    /* 0x4D8 */ float ELEMENT_RADIUS;
    /* 0x4DC */ int m_radiateTime;
    /* 0x4E0 */ int m_firstExplodeFlag;
    /* 0x4E4 */ float m_camDirc;

    ccBossEffPhantom(float* pos, float dirc);
    void ChangePtclGenerator();
    void InitRadiateParam();
    void InitFallParam();
    virtual ~ccBossEffPhantom();
    virtual void Draw();
}; /* size 0x4F0 */
typedef char check_size_ccBossEffPhantom[sizeof(ccBossEffPhantom) == 0x4F0 ? 1 : -1];
#endif

class ccBossEffEnergyGrow : public ccIBossEff {
public:
    /* 0x10 */ ccEff m_energy;
    /* 0x80 */ ENERGY_T* m_energyTbl;
    /* 0x84 */ int m_tblNum;
    /* 0x90 */ sceVu0FVECTOR m_pos;
    /* 0xA0 */ int m_life;
    /* 0xA4 */ int m_genV;
    /* 0xA8 */ int m_genA;
    /* 0xAC */ float m_genRnd;
    /* 0xB0 */ float m_movV;
    /* 0xB4 */ float m_movA;
    /* 0xB8 */ float m_movMax;
    /* 0xBC */ float m_movRnd;
    /* 0xC0 */ float m_radius;
    /* 0xC4 */ float m_radV;
    /* 0xC8 */ float m_radMax;
    /* 0xCC */ float m_radRnd;
    /* 0xD0 */ float m_fadeIn;
    /* 0xD4 */ float m_noFade;
    /* 0xD8 */ float m_fadeOut;
    /* 0xDC */ float m_fadeRnd;
    /* 0xE0 */ ccIBossEff* m_effRain;

    ccBossEffEnergyGrow(float* pos, float* gp, float* vp, float* rp, float* fp, int life, int type);
    virtual void Draw();
    virtual ~ccBossEffEnergyGrow();
    void _Entry(int n);
}; /* size 0xF0 */
typedef char check_size_ccBossEffEnergyGrow[sizeof(ccBossEffEnergyGrow) == 0xF0 ? 1 : -1];

#ifdef VERSION_US
class ccBossEffEnergyGrow2 : public ccIBossEff {
public:
    /* 0x10 */ ccAnm* m_shock;
    /* 0x14 */ ccEff* m_effPhoton;
    /* 0x18 */ ccEff* m_effPhotonW;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ sceVu0FVECTOR m_dirc;
    /* 0x40 */ float m_scale;
    /* 0x44 */ float m_transparency;
    /* 0x48 */ int m_actCount;
    /* 0x4C */ int m_actProccess;

    ccBossEffEnergyGrow2(float* pos);
    virtual ~ccBossEffEnergyGrow2();
    virtual void Draw();
}; /* size 0x50 */
typedef char check_size_ccBossEffEnergyGrow2[sizeof(ccBossEffEnergyGrow2) == 0x50 ? 1 : -1];
#elif defined(VERSION_KR) || defined(VERSION_PAL)
// Sparks thrown off a sphere around the energy
class ccBossEffSpark : public ccIBossEff {
public:
    class SPARK_T {
    public:
        /* 0x00 */ sceVu0FVECTOR pos;
        /* 0x10 */ sceVu0FVECTOR dirc;
        /* 0x20 */ int anmIndex;
        /* 0x24 */ float transparency;
        /* 0x28 */ float rotate;
    }; /* size 0x30 */

    /* 0x10 */ ccEff* m_spark;
    /* 0x20 */ SPARK_T m_sparkTbl[128];
    /* 0x1820 */ float m_radius;
    /* 0x1830 */ sceVu0FVECTOR m_centerPos;
    /* 0x1840 */ int m_actCount;

    ccBossEffSpark(float* pos);
    virtual ~ccBossEffSpark();
    virtual void Draw();
    void Entry(int num);
    void SetRadius(float r)
    {
        m_radius = r;
    }
}; /* size 0x1850 */
typedef char check_size_ccBossEffSpark[sizeof(ccBossEffSpark) == 0x1850 ? 1 : -1];

class ccBossEffEnergyGrow2 : public ccIBossEff {
public:
    /* 0x10 */ ccParticleGenerator* m_gp;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ sceVu0FVECTOR m_dirc;
    /* 0x40 */ float m_scale;
    /* 0x44 */ float m_transparency;
    /* 0x48 */ int m_actCount;
    /* 0x4C */ int m_actProccess;
    /* 0x50 */ float m_sparkRadius;
    /* 0x54 */ ccBossEffSpark* m_spark;

    ccBossEffEnergyGrow2(float* pos);
    virtual ~ccBossEffEnergyGrow2();
    virtual void Draw();
}; /* size 0x60 */
typedef char check_size_ccBossEffEnergyGrow2[sizeof(ccBossEffEnergyGrow2) == 0x60 ? 1 : -1];
#endif

class ccBossEffThunder3 : public ccIBossEff {
public:
    class CONNECTION_T {
    public:
        /* 0x00 */ sceVu0FVECTOR pos;
    }; /* size 0x10 */

    /* 0x10 */ sceVu0FVECTOR m_pos;
    /* 0x20 */ sceVu0FVECTOR m_sp;
    /* 0x30 */ sceVu0FVECTOR m_ep;
    /* 0x40 */ sceVu0FVECTOR* m_spSync;
    /* 0x44 */ sceVu0FVECTOR* m_epSync;
    /* 0x48 */ float m_transparency;
    /* 0x4C */ float m_scale;
    /* 0x50 */ int m_anmIndex;
    /* 0x54 */ int m_actProccess;
    /* 0x58 */ int m_tblNum;
    /* 0x5C */ int m_life;
    /* 0x60 */ ccClump m_thunder;
    /* 0x100 */ CONNECTION_T* m_coTbl;

    ccBossEffThunder3(float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int type);
    virtual void Draw();
    virtual ~ccBossEffThunder3();
}; /* size 0x110 */
typedef char check_size_ccBossEffThunder3[sizeof(ccBossEffThunder3) == 0x110 ? 1 : -1];

class ccBossEffIceBreak : public ccIBossEff {
public:
    /* 0x10, JP 0x08 */ ccClump* m_cmpIce;
    /* 0x14, JP 0x0C */ int m_count;
    /* 0x18, JP 0x10 */ int m_proccess;
    /* 0x1C, JP 0x14 */ float m_scale;
    /* 0x20 */ sceVu0FVECTOR m_tPos;
    /* 0x30 */ float m_transparency;
    /* 0x34 */ ccParticleGenerator* m_gp;

    ccBossEffIceBreak(float* tPos, float scale);
    virtual void Draw();
    virtual ~ccBossEffIceBreak();
}; /* size 0x40 */
typedef char check_size_ccBossEffIceBreak[sizeof(ccBossEffIceBreak) == 0x40 ? 1 : -1];

#ifndef VERSION_JP
class HeDataSet {
public:
    /* 0x00 */ ccBossBlur* blur;
    /* 0x04 */ ccBossCam* bossCam;
    /* 0x08 */ void (*cbFunc)(ccChar*);
    /* 0x0C */ ccChar* target;
    /* 0x10 */ int KyviaLV;
}; /* size 0x14 */

class HellSpecialExpress : public ccIBossEff {
public:
    /* 0x10 */ HeDataSet HellDataSet;
    /* 0x24 */ ccParticleGenerator* Sgp[5];
    /* 0x38 */ ccParticleGenerator* Kgp[5];
    /* 0x4C */ ccParticleGenerator* Pgp[5];
    /* 0x60 */ ccParticleGenerator* Ogp;
    /* 0x70 */ sceVu0FVECTOR Spoint1;
    /* 0x80 */ sceVu0FVECTOR Spoint2;
    /* 0x90 */ sceVu0FVECTOR Spoint3;
    /* 0xA0 */ sceVu0FVECTOR Spoint4;
    /* 0xB0 */ ccChar* target;
    /* 0xC0 */ sceVu0FVECTOR targetCamPos;
    /* 0xD0 */ sceVu0FVECTOR Pos[5];
    /* 0x120 */ int DCount[5];
    /* 0x134 */ float time[5];
    /* 0x148 */ int ActProccess[5];
    /* 0x15C */ int EndCount;
    /* 0x160 */ int SoulNum;
    /* 0x164 */ int HellAct;
    /* 0x168 */ int HellCou;
    /* 0x16C */ ccStream* ccsc;
    /* 0x170 */ ccAnm* BungAnm;
    /* 0x174 */ unsigned char BungStartFlg;
    /* 0x180 */ sceVu0FVECTOR BungPos;
    /* 0x190 */ sceVu0FVECTOR BungRot;
    /* 0x1A0 */ sceVu0FVECTOR BungScale;

    HellSpecialExpress(float* pos, HeDataSet* func);
    virtual ~HellSpecialExpress();
    void Init(float* pos, HeDataSet* dataSet);
    virtual void Draw();
    void Clear();
    void Spline(float* pos, float* p1, float* p2, float* p3, float* p4, float time);
    int HellStartScene();
}; /* size 0x1B0 */
typedef char check_size_HellSpecialExpress[sizeof(HellSpecialExpress) == 0x1B0 ? 1 : -1];
#endif

class ccBossEffMagicalBall : public ccIBossEff {
public:
#ifndef VERSION_JP
    /* 0x10 */ ccBossEffMissileCB m_cbFunc;
#endif
    /* 0x14, JP 0x08 */ int Delay;
    /* 0x18, JP 0x0C */ int NUM;
    /* 0x1C, JP 0x10 */ ccStream* Effccsc;
    /* 0x20, JP 0x14 */ ccClump* EffCmp;
    /* 0x24, JP 0x18 */ ccAnm* EffAnm;
    /* 0x28, JP 0x1C */ ccEff* PlaEff;
    /* 0x2C, JP 0x20 */ int EffMode;
    /* 0x30 */ sceVu0FVECTOR Pos;
    /* 0x40 */ sceVu0FVECTOR Rot;
    /* 0x50 */ sceVu0FVECTOR Scale;
#ifndef VERSION_JP
    /* 0x60 */ ccBossBlur* blur;
    /* 0x64 */ unsigned int ABGR;
    /* 0x68 */ int DePoint;
    /* 0x6C */ float DeScale;
#endif
    /* 0x70, JP 0x60 */ sceVu0FVECTOR* SBpoint1;
    /* 0x74, JP 0x64 */ sceVu0FVECTOR* SBpoint2;
    /* 0x78, JP 0x68 */ sceVu0FVECTOR* SBpoint3;
    /* 0x7C, JP 0x6C */ sceVu0FVECTOR* RndSBpoint1;
    /* 0x80, JP 0x70 */ sceVu0FVECTOR* RndSBpoint2;
    /* 0x84, JP 0x74 */ sceVu0FVECTOR* RndSBpoint3;
    /* 0x88, JP 0x78 */ float* time;
    /* 0x8C, JP 0x7C */ int* Mode;
    /* 0x90, JP 0x80 */ float ScalePoint;
    /* 0x94, JP 0x84 */ float MaxScale;
    /* 0x98, JP 0x88 */ float* SetT;
    /* 0x9C, JP 0x8C */ float* TempT;
    /* 0xA0, JP 0x90 */ unsigned int color;
    /* 0xA4, JP 0x94 */ float Transparency;
    /* 0xA8, JP 0x98 */ int Count;
    /* 0xAC, JP 0x9C */ int CFLG;
#ifndef VERSION_JP
    /* 0xB0 */ int BlurDelay;
#endif
    /* 0xB4, JP 0xA0 */ ccParticleGenerator** Plasma_gp;
    /* 0xB8, JP 0xA4 */ ccParticleGenerator** Plasma_gp2;
    /* 0xBC, JP 0xA8 */ sceVu0FVECTOR* PlaPos;
    /* 0xC0, JP 0xAC */ sceVu0FVECTOR* PlaPos2;

    ccBossEffMagicalBall(float ren, float* pos, ccBossBlur* blur, ccBossEffMissileCB cbFunc);
#ifdef VERSION_JP
    void InitData(float ren, float* pos, ccBossBlur* blur, ccBossEffMissileCB cbFunc);
#else
    void InitData(float ran, float* Setpos, ccBossBlur* pblur, ccBossEffMissileCB func);
#endif
    void SetSpPoint();
    void DrawPlasma();
    virtual ~ccBossEffMagicalBall();
    virtual void Draw();
    void Spline(float* pos, float* p1, float* p2, float* p3, float* p4, float time);
}; /* size 0xD0, JP 0xB0 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffMagicalBall[sizeof(ccBossEffMagicalBall) == 0xB0 ? 1 : -1];
#else
typedef char check_size_ccBossEffMagicalBall[sizeof(ccBossEffMagicalBall) == 0xD0 ? 1 : -1];
#endif

class ccBossEffMeteoriteMissile : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR Pos;
    /* 0x20 */ sceVu0FVECTOR Rot;
    /* 0x30 */ sceVu0FVECTOR Scale;
    /* 0x40 */ sceVu0FVECTOR offset;
    /* 0x50 */ sceVu0FVECTOR* Start;
    /* 0x54 */ sceVu0FVECTOR* Pos2;
    /* 0x58 */ sceVu0FVECTOR* Pos3;
    /* 0x5C */ sceVu0FVECTOR* End;
    /* 0x60 */ sceVu0FVECTOR* NowPos;
    /* 0x70 */ sceVu0FVECTOR VecCenter;
    /* 0x80 */ float Renge;
    /* 0x84 */ int INnum;
    /* 0x88 */ int OUTnum;
    /* 0x8C */ ccBossCam* bossCam;
    /* 0x90 */ ccParticleGenerator* Pgp;
    /* 0x94 */ ccParticleGenerator* Pgptemp[30];
    /* 0x10C */ ccParticleGenerator* Pgptemp2[30];
    /* 0x184 */ ccParticleGenerator* Pgptemp3[30];
    /* 0x1FC */ ccParticleGenerator* Pgp2;
    /* 0x200 */ ccParticleForceField FF;
    /* 0x230 */ ccBossEffMeteoriteCB m_cbFunc;
    /* 0x240 */ sceVu0FVECTOR QuakeVector;
    /* 0x250 */ float* t;
    /* 0x254 */ float* Time;
    /* 0x258 */ unsigned char* EnyFlg;
    /* 0x25C */ int Flg;
    /* 0x260 */ int* FlgP;
    /* 0x264 */ int* Enyint;
    /* 0x268 */ float Transparency;
    /* 0x26C */ int NO;
    /* 0x270 */ ccStream* Effccsc;
    /* 0x274 */ ccClump* EffCmp;
    /* 0x278 */ ccClump* EffEobj;
    /* 0x27C */ ccAnm* EffAnm;

    ccBossEffMeteoriteMissile(float (*POS)[4], float range, int IN, int OUT, ccBossEffMeteoriteCB func, ccBossCam* Cam);
    virtual void Draw();
    virtual ~ccBossEffMeteoriteMissile();
    void Spline(float* Pos, float* Vec1, float* Vec2, float* Vec3, float* Vec4, float t);
}; /* size 0x280 */
typedef char check_size_ccBossEffMeteoriteMissile[sizeof(ccBossEffMeteoriteMissile) == 0x280 ? 1 : -1];

#ifndef VERSION_JP
class ccBossEffTeraLaser : public ccIBossEff {
public:
#ifndef VERSION_US
    /* 0x10 */ ccParticleGenerator* m_gp;
#endif
    /* 0x14, US 0x10 */ ccClump* m_cmpLaser;
    /* 0x18, US 0x14 */ ccAnm* m_anmShock;
    /* 0x1C, US 0x18 */ ccIBossEff* m_energyGrow;
    /* 0x20, US 0x1C */ ccEff* m_auraLay;
#ifndef VERSION_US
    /* 0x24 */ ccAnm* m_anmHead;
    /* 0x28 */ ccClump* m_cmpHead;
#endif
    /* 0x30, US 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x40, US 0x30 */ sceVu0FVECTOR m_targetPos;
    /* 0x50, US 0x40 */ sceVu0FVECTOR m_dirc;
    /* 0x60, US 0x50 */ sceVu0FVECTOR m_scale;
    /* 0x70, US 0x60 */ sceVu0FVECTOR m_camPos;
    /* 0x80, US 0x70 */ sceVu0FVECTOR m_camView;
    /* 0x90, US 0x80 */ sceVu0FVECTOR m_rotBasePos;
    /* 0xA0, US 0x90 */ float m_radius;
    /* 0xA4, US 0x94 */ float m_rot;
    /* 0xA8, US 0x98 */ float m_laserBlend;
    /* 0xAC, US 0x9C */ ccBossEffTeraLaserCB m_funcCB;

    ccBossEffTeraLaser(float* pos, float* dirc, float* scale, float* tpos, ccBossEffTeraLaserCB funcCB);
    virtual ~ccBossEffTeraLaser();
    virtual void Draw();
}; /* size 0xB0, US 0xA0 */
#ifdef VERSION_US
typedef char check_size_ccBossEffTeraLaser[sizeof(ccBossEffTeraLaser) == 0xA0 ? 1 : -1];
#else
typedef char check_size_ccBossEffTeraLaser[sizeof(ccBossEffTeraLaser) == 0xB0 ? 1 : -1];
#endif

class ccBossEffLaserRain : public ccIBossEff {
public:
    class CONNECTION_T {
    public:
        /* 0x00 */ sceVu0FVECTOR pos;
        /* 0x10 */ float transparency;
        /* 0x14 */ int coStatus;
    }; /* size 0x20 */

    class LASER_T {
    public:
        /* 0x0 */ CONNECTION_T co[16];
        /* 0x200 */ sceVu0FVECTOR sp;
        /* 0x210 */ sceVu0FVECTOR ep;
        /* 0x220 */ sceVu0FVECTOR velocity;
        /* 0x230 */ sceVu0FVECTOR dirc;
        /* 0x240 */ sceVu0FMATRIX coMat;
        /* 0x280 */ sceVu0FMATRIX headMat;
        /* 0x2C0 */ sceVu0FMATRIX headMat2;
        /* 0x300 */ int status;
        /* 0x304 */ int interval;
    }; /* size 0x310 */

    /* 0x10 */ ccObj* m_laserWhite;
    /* 0x14 */ ccObj* m_laserBlue;
    /* 0x18 */ ccAnm* m_anmHead;
    /* 0x1C */ ccClump* m_cmpHead;
    /* 0x20 */ int m_actCount;
    /* 0x30 */ sceVu0FVECTOR m_targetPos;
    /* 0x40 */ LASER_T m_laserTbl[32];

    ccBossEffLaserRain(float* tpos);
    virtual ~ccBossEffLaserRain();
    virtual void Draw();
    void _LaserHit(LASER_T* p);
    void _Init(LASER_T* p);
    void _Entry(int num);
}; /* size 0x6240 */
typedef char check_size_ccBossEffLaserRain[sizeof(ccBossEffLaserRain) == 0x6240 ? 1 : -1];

class ccBossEffLaserRain2 : public ccIBossEff {
public:
    class CONNECTION_T {
    public:
        /* 0x00 */ sceVu0FVECTOR pos;
        /* 0x10 */ float transparency;
        /* 0x14 */ int coStatus;
    }; /* size 0x20 */

    class LASER_T {
    public:
        /* 0x0 */ CONNECTION_T co[16];
        /* 0x200 */ sceVu0FVECTOR sp;
        /* 0x210 */ sceVu0FVECTOR ep;
        /* 0x220 */ sceVu0FVECTOR velocity;
        /* 0x230 */ sceVu0FVECTOR dirc;
        /* 0x240 */ sceVu0FMATRIX coMat;
        /* 0x280 */ sceVu0FMATRIX headMat;
        /* 0x2C0 */ sceVu0FMATRIX headMat2;
        /* 0x300 */ int status;
        /* 0x304 */ int interval;
    }; /* size 0x310 */

    /* 0x10 */ ccObj* m_laserWhite;
    /* 0x14 */ ccObj* m_laserBlue;
    /* 0x18 */ ccAnm* m_anmHead;
    /* 0x1C */ ccClump* m_cmpHead;
    /* 0x20 */ int m_actCount;
    /* 0x30 */ sceVu0FVECTOR m_targetPos;
    /* 0x40 */ int m_laserNum;
    /* 0x44 */ float m_range;
    /* 0x48 */ LASER_T* m_laserTbl;

    ccBossEffLaserRain2(float* tpos, float range, float (*posTbl)[4], int posTblNum);
    virtual ~ccBossEffLaserRain2();
    virtual void Draw();
    void _LaserHit(LASER_T* p);
    void _Init(LASER_T* p);
    void _Entry(int num);
}; /* size 0x50 */
typedef char check_size_ccBossEffLaserRain2[sizeof(ccBossEffLaserRain2) == 0x50 ? 1 : -1];
#endif

class ccBossEffThunder2 : public ccIBossEff {
public:
    class CONNECTION_T {
    public:
        /* 0x00 */ ccEff* thunder;
        /* 0x04 */ ccClump* bow;
        /* 0x10 */ sceVu0FVECTOR pos;
        /* 0x20 */ int index;
    }; /* size 0x30 */

    /* 0x10, JP 0x08 */ ccEffChunk* m_eChunk;
    /* 0x14, JP 0x0C */ ccClutChunk* m_eClut;
    /* 0x20, JP 0x10 */ sceVu0FVECTOR m_pos;
    /* 0x30, JP 0x20 */ float m_eTransparency;
    /* 0x34, JP 0x24 */ float m_eScale;
    /* 0x38, JP 0x28 */ int m_actProccess;
    /* 0x3C, JP 0x2C */ int m_actCount;
    /* 0x40, JP 0x30 */ int m_anmIndex;
    /* 0x44, JP 0x34 */ int m_bShock;
    /* 0x50, JP 0x40 */ CONNECTION_T m_connection[10];

    ccBossEffThunder2(float* pos, float scale, int type);
    int Shock();
    virtual void Draw();
    virtual ~ccBossEffThunder2();
}; /* size 0x230, JP 0x220 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffThunder2[sizeof(ccBossEffThunder2) == 0x220 ? 1 : -1];
#else
typedef char check_size_ccBossEffThunder2[sizeof(ccBossEffThunder2) == 0x230 ? 1 : -1];
#endif

class NEEDLE_T {
public:
    /* 0x0 */ ccObj* needle;
    /* 0x10 */ sceVu0FVECTOR dirc;
}; /* size 0x20 */
typedef char check_size_NEEDLE_T[sizeof(NEEDLE_T) == 0x20 ? 1 : -1];

class ccBossEffNeedle : private ccIBossEff {
public:
    /* 0x10, JP 0x08 */ NEEDLE_T* needle;
    /* 0x20, JP 0x10 */ sceVu0FVECTOR pos;
    /* 0x30, JP 0x20 */ float length;
    /* 0x34, JP 0x24 */ float velocity;
    /* 0x38, JP 0x28 */ float transparency;
    /* 0x3C, JP 0x2C */ int needleNum;
    /* 0x40, JP 0x30 */ float trans1;
    /* 0x44, JP 0x34 */ float trans2;
    /* 0x48, JP 0x38 */ float trans3;
    /* 0x4C, JP 0x3C */ int actProccess;
    /* 0x50, JP 0x40 */ char breturn;

    ccBossEffNeedle(float* p, float l, float v, float a, int n, short t1, short t2, short t3);
    virtual ~ccBossEffNeedle();
    virtual void Draw();
}; /* size 0x60, JP 0x50 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffNeedle[sizeof(ccBossEffNeedle) == 0x50 ? 1 : -1];
#else
typedef char check_size_ccBossEffNeedle[sizeof(ccBossEffNeedle) == 0x60 ? 1 : -1];
#endif

class ccBossEffThunderStorm : public ccIBossEff {
public:
    class THUNDER_T {
    public:
        /* 0x00 */ ccBossEffThunder2* thunder;
        /* 0x04 */ char status;
        /* 0x08 */ int interval;
    }; /* size 0xC */

    /* 0x10, JP 0x08 */ THUNDER_T* m_tbl;
    /* 0x20, JP 0x10 */ sceVu0FVECTOR m_pos;
    /* 0x30, JP 0x20 */ float m_radius;
    /* 0x34, JP 0x24 */ int m_num;
    /* 0x38, JP 0x28 */ int m_actCount;

    ccBossEffThunderStorm(float* sp, float radius, int num);
    virtual ~ccBossEffThunderStorm();
    virtual void Draw();
}; /* size 0x40, JP 0x30 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffThunderStorm[sizeof(ccBossEffThunderStorm) == 0x30 ? 1 : -1];
#else
typedef char check_size_ccBossEffThunderStorm[sizeof(ccBossEffThunderStorm) == 0x40 ? 1 : -1];
#endif

class ccBossEffLight : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR Pos;
    /* 0x20 */ sceVu0FVECTOR Rot;
    /* 0x30 */ sceVu0FVECTOR Scale;
    /* 0x40 */ sceVu0FVECTOR offset;
    /* 0x50 */ sceVu0FVECTOR Lpos;
    /* 0x60 */ sceVu0FVECTOR Lrot;
    /* 0x70 */ sceVu0FVECTOR Vec;
    /* 0x80 */ sceVu0FVECTOR CamRot;
    /* 0x90 */ unsigned char EnyFlg;
    /* 0x94 */ int Enyint;
    /* 0x98 */ float Enyfloat;
    /* 0x9C */ ccOmniLight* light;
    /* 0xA0 */ ccOmniLight* light2;
    /* 0xA4 */ ccOmniLight* light3;
    /* 0xA8 */ int Time;
    /* 0xAC */ int count;
    /* 0xB0 */ int count2;
    /* 0xB4 */ int Delay;
    /* 0xB8 */ int Mode;

    ccBossEffLight(float* vec, int setmode, int settime, int setdelay);
    virtual ~ccBossEffLight();
    virtual void Draw();
}; /* size 0xC0 */
typedef char check_size_ccBossEffLight[sizeof(ccBossEffLight) == 0xC0 ? 1 : -1];

class ccBossEffBrightMagicSquare : public ccIBossEff {
public:
    class FOTON_T {
    public:
        /* 0x0 */ ccParticleGenerator* gp;
        /* 0x4 */ ccEff* foton;
        /* 0x10 */ sceVu0FVECTOR pos;
        /* 0x20 */ sceVu0FVECTOR cpos;
        /* 0x30 */ sceVu0FVECTOR dirc;
        /* 0x40 */ int interval;
        /* 0x44 */ char enabled;
        /* 0x48 */ float transparency;
        /* 0x4C */ char bf;
        /* 0x50 */ float radius;
        /* 0x54 */ int life;
    }; /* size 0x60 */

    /* 0x10 */ sceVu0FVECTOR m_cpos;
    /* 0x20 */ FOTON_T* m_tbl;
    /* 0x30 */ sceVu0FVECTOR m_dirc;
    /* 0x40 */ float m_velocity;
    /* 0x44 */ float m_genR;
    /* 0x48 */ float m_outR;
    /* 0x4C */ int m_tblNum;
    /* 0x50 */ int m_type;
    /* 0x54 */ int m_actCount;
    /* 0x58 */ int m_maxLife;

    ccBossEffBrightMagicSquare(float* sp, float* dirc, float velocity, float genR, float outR, int num, int life, int type);
#ifdef VERSION_US
    virtual void Draw();
    virtual ~ccBossEffBrightMagicSquare();
#else
    virtual ~ccBossEffBrightMagicSquare();
    virtual void Draw();
#endif
}; /* size 0x60 */
typedef char check_size_ccBossEffBrightMagicSquare[sizeof(ccBossEffBrightMagicSquare) == 0x60 ? 1 : -1];

class ccBossEffStarDustFlash : public ccIBossEff {
public:
    class STAR_T {
    public:
        /* 0x00 */ float transparency;
        /* 0x10 */ sceVu0FVECTOR p;
        /* 0x20 */ sceVu0FVECTOR bp;
        /* 0x30 */ short status;
        /* 0x32 */ short interval;
        /* 0x34 */ float dist3D;
        /* 0x38 */ float scale;
#ifndef VERSION_JP
        /* 0x3C */ float velocity;
#endif
    }; /* size 0x40 */

#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x10 */ int m_bAllUp;
#endif
    /* 0x14, US 0x10, JP 0x08 */ STAR_T* m_starTbl;
    /* 0x20, JP 0x10 */ ccEff m_star;
    /* 0x90, JP 0x80 */ int m_tblNum;
    /* 0x94, JP 0x84 */ int m_actCount;
    /* 0x98, JP 0x88 */ int m_actProccess;
    /* 0x9C, JP 0x8C */ float m_scale;
    /* 0xA0, JP 0x90 */ sceVu0FVECTOR m_pos;
    /* 0xB0, JP 0xA0 */ sceVu0FVECTOR m_cp;
    /* 0xC0, JP 0xB0 */ int m_energyUp;
    /* 0xC4, JP 0xB4 */ float m_camV;
    /* 0xC8, JP 0xB8 */ float m_camA;
    /* 0xD0, JP 0xC0 */ sceVu0FVECTOR m_targetPos;
    /* 0xE0, JP 0xD0 */ sceVu0FVECTOR m_camPos;
    /* 0xF0, JP 0xE0 */ ccEff m_energy;
    /* 0x160, JP 0x150 */ float m_transparency;
    /* 0x164, JP 0x154 */ float m_eScale;
    /* 0x168, JP 0x158 */ float m_camRot;
    /* 0x16C, JP 0x15C */ int m_oldCamID;
    /* 0x170, JP 0x160 */ ccIBossEff* m_effRain;
    /* 0x174, JP 0x164 */ int m_blurEnabled;
    /* 0x178, JP 0x168 */ float m_blurScale;
    /* 0x17C, JP 0x16C */ float m_blurRot;
    /* 0x180, JP 0x170 */ unsigned int m_blurABGR;
    /* 0x184, JP 0x174 */ ccBossBlurFunc m_blurFunc;

    ccBossEffStarDustFlash(float* p, float* tp);
    virtual void Draw();
    virtual ~ccBossEffStarDustFlash();
    void _Generate();
    void _Concentrate(STAR_T* star);
    void _Birst();
    void _CameraDown();
    void _Fall();
}; /* size 0x190, JP 0x180 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffStarDustFlash[sizeof(ccBossEffStarDustFlash) == 0x180 ? 1 : -1];
#else
typedef char check_size_ccBossEffStarDustFlash[sizeof(ccBossEffStarDustFlash) == 0x190 ? 1 : -1];

class ccBossEffTransform : public ccIBossEff {
public:
    class LAY_T {
    public:
        /* 0x00 */ sceVu0FVECTOR dirc;
        /* 0x10 */ float alpha;
        /* 0x14 */ int status;
        /* 0x18 */ int count;
    }; /* size 0x20 */

    /* 0x10 */ ccParticleGenerator* m_gp;
    /* 0x14 */ ccClump* m_cmpLay;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ int m_count;
    /* 0x34 */ int m_proccess;
    /* 0x40 */ LAY_T m_layTbl[8];

    ccBossEffTransform(float* pos);
    virtual ~ccBossEffTransform();
    virtual void Draw();
    void EntryLay(int n);
}; /* size 0x140 */
typedef char check_size_ccBossEffTransform[sizeof(ccBossEffTransform) == 0x140 ? 1 : -1];
#endif

class ccBossEffRefrectionLaser : public ccIBossEff {
public:
    class CONNECTION_T {
    public:
        /* 0x00 */ sceVu0FVECTOR pos;
        /* 0x10 */ float transparency;
        /* 0x14 */ int status;
    }; /* size 0x20 */

#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x10 */ int m_quakeCamCount;
#endif
    /* 0x10, KR/PAL 0x20 */ CONNECTION_T m_connection[16];
    /* 0x210, KR/PAL 0x220 */ ccBossEffRefrectionLaserCB m_func;
    /* 0x214, KR/PAL 0x224 */ ccChar** m_refCharTbl;
    /* 0x218, KR/PAL 0x228 */ ccObj* m_laserBlue;
    /* 0x21C, KR/PAL 0x22C */ ccObj* m_laserWhite;
    /* 0x220, KR/PAL 0x230 */ ccAnm* m_anmHead;
    /* 0x224, KR/PAL 0x234 */ ccClump* m_cmpHead;
    /* 0x230, KR/PAL 0x240 */ sceVu0FVECTOR m_pos;
    /* 0x240, KR/PAL 0x250 */ sceVu0FVECTOR* m_refPoints;
    /* 0x244, KR/PAL 0x254 */ int m_refNum;
    /* 0x248, KR/PAL 0x258 */ int m_refIndex;
    /* 0x24C, KR/PAL 0x25C */ float m_spd;

    ccBossEffRefrectionLaser(float* sp, float* ep, ccChar** refChar, int tpNum, ccBossEffRefrectionLaserCB func);
    virtual ~ccBossEffRefrectionLaser();
    virtual void Draw();
    void OffEnabled();
}; /* size 0x250, KR/PAL 0x260 */
#if defined(VERSION_KR) || defined(VERSION_PAL)
typedef char check_size_ccBossEffRefrectionLaser[sizeof(ccBossEffRefrectionLaser) == 0x260 ? 1 : -1];
#else
typedef char check_size_ccBossEffRefrectionLaser[sizeof(ccBossEffRefrectionLaser) == 0x250 ? 1 : -1];
#endif

class ccBossEffIceMissile : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR Pos;
    /* 0x20 */ sceVu0FVECTOR Rot;
    /* 0x30 */ sceVu0FVECTOR Scale;
    /* 0x40 */ sceVu0FVECTOR offset;
    /* 0x50 */ sceVu0FVECTOR Vec1;
    /* 0x60 */ sceVu0FVECTOR Vec2;
    /* 0x70 */ sceVu0FVECTOR Vec3;
    /* 0x80 */ sceVu0FVECTOR Vec4;
    /* 0x90 */ ccBossCam* bossCam;
    /* 0xA0 */ sceVu0FVECTOR QuakeVector;
    /* 0xB0 */ ccParticleGenerator* Pgp;
    /* 0xB4 */ ccBossEffMissileCB m_cbFunc;
    /* 0xB8 */ float t;
    /* 0xBC */ unsigned char EnyFlg;
    /* 0xC0 */ int Flg;
    /* 0xC4 */ int* FlgP;
    /* 0xC8 */ int Enyint;
    /* 0xCC */ float Transparency;
    /* 0xD0 */ int NO;
    /* 0xD4 */ ccStream* Effccsc;
    /* 0xD8 */ ccClump* EffCmp;
    /* 0xDC */ ccClump* EffEobj;
    /* 0xE0 */ ccAnm* EffAnm;
    /* 0xE4 */ ccAnm* EffAnm2;

    ccBossEffIceMissile(float (*vec)[4], int ModelFlg, ccBossEffMissileCB func, ccBossCam* Cam);
    virtual void Draw();
    virtual ~ccBossEffIceMissile();
    void Spline();
}; /* size 0xF0 */
typedef char check_size_ccBossEffIceMissile[sizeof(ccBossEffIceMissile) == 0xF0 ? 1 : -1];

class ccBossEffBlazeMissile : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR Pos;
    /* 0x20 */ sceVu0FVECTOR Rot;
    /* 0x30 */ sceVu0FVECTOR Scale;
    /* 0x40 */ sceVu0FVECTOR offset;
    /* 0x50 */ sceVu0FVECTOR Vec1;
    /* 0x60 */ sceVu0FVECTOR Vec2;
    /* 0x70 */ sceVu0FVECTOR Vec3;
    /* 0x80 */ sceVu0FVECTOR Vec4;
    /* 0x90 */ ccBossCam* bossCam;
    /* 0xA0 */ sceVu0FVECTOR QuakeVector;
    /* 0xB0 */ ccParticleGenerator* Pgp;
    /* 0xB4 */ ccParticleGenerator* Pgp2;
    /* 0xB8 */ ccBossEffMissileCB m_cbFunc;
    /* 0xBC */ float t;
    /* 0xC0 */ unsigned char EnyFlg;
    /* 0xC4 */ int Flg;
    /* 0xC8 */ int* FlgP;
    /* 0xCC */ int Enyint;
    /* 0xD0 */ float Transparency;
    /* 0xD4 */ int NO;
    /* 0xD8 */ ccStream* Effccsc;
    /* 0xDC */ ccClump* EffCmp;
    /* 0xE0 */ ccClump* EffEobj;
    /* 0xE4 */ ccAnm* EffAnm;
    /* 0xE8 */ ccAnm* EffAnm2;

    ccBossEffBlazeMissile(float (*vec)[4], int ModelFlg, ccBossEffMissileCB func, ccBossCam* Cam);
    virtual void Draw();
    virtual ~ccBossEffBlazeMissile();
    void Spline();
}; /* size 0xF0 */
typedef char check_size_ccBossEffBlazeMissile[sizeof(ccBossEffBlazeMissile) == 0xF0 ? 1 : -1];

class ccBossEffLightningMissile : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR Pos;
    /* 0x20 */ sceVu0FVECTOR Rot;
    /* 0x30 */ sceVu0FVECTOR Scale;
    /* 0x40 */ sceVu0FVECTOR offset;
    /* 0x50 */ sceVu0FVECTOR Vec1;
    /* 0x60 */ sceVu0FVECTOR Vec2;
    /* 0x70 */ sceVu0FVECTOR Vec3;
    /* 0x80 */ sceVu0FVECTOR Vec4;
    /* 0x90 */ ccBossCam* bossCam;
    /* 0x94 */ ccParticleGenerator* Pgp;
    /* 0x98 */ ccParticleGenerator* Pgp2;
    /* 0x9C */ ccParticleGenerator* Pgp3;
    /* 0xA0 */ ccBossEffMissileCB m_cbFunc;
    /* 0xB0 */ sceVu0FVECTOR QuakeVector;
    /* 0xC0 */ float t;
    /* 0xC4 */ unsigned char EnyFlg;
    /* 0xC8 */ int Flg;
    /* 0xCC */ int* FlgP;
    /* 0xD0 */ int Enyint;
    /* 0xD4 */ float Transparency;
    /* 0xD8 */ int NO;
    /* 0xDC */ ccStream* Effccsc;
    /* 0xE0 */ ccClump* EffCmp;
    /* 0xE4 */ ccClump* EffEobj;
    /* 0xE8 */ ccAnm* EffAnm;

    ccBossEffLightningMissile(float (*vec)[4], int ModelFlg, ccBossEffMissileCB func, ccBossCam* Cam);
    virtual void Draw();
    virtual ~ccBossEffLightningMissile();
    void Spline();
}; /* size 0xF0 */
typedef char check_size_ccBossEffLightningMissile[sizeof(ccBossEffLightningMissile) == 0xF0 ? 1 : -1];

class ccBossEffExplode : public ccIBossEff {
public:
    /* 0x10, JP 0x08 */ ccAnm* anm;
    /* 0x14, JP 0x0C */ ccClump* cmpDome;
    /* 0x20, JP 0x10 */ sceVu0FVECTOR pos;
    /* 0x30, JP 0x20 */ sceVu0FVECTOR scale;
    /* 0x40, JP 0x30 */ float transparency;

    ccBossEffExplode(float* p);
    virtual ~ccBossEffExplode();
    virtual void Draw();
}; /* size 0x50, JP 0x40 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffExplode[sizeof(ccBossEffExplode) == 0x40 ? 1 : -1];
#else
typedef char check_size_ccBossEffExplode[sizeof(ccBossEffExplode) == 0x50 ? 1 : -1];
#endif

class ccBossEffDead : public ccIBossEff {
public:
    /* 0x10, JP 0x08 */ ccParticleGenerator* Pgp;
    /* 0x14, JP 0x0C */ ccParticleGenerator* Pgp2;
    /* 0x18, JP 0x10 */ ccParticleGenerator* Pgp3;
    /* 0x1C, JP 0x14 */ ccParticleGenerator* Pgp4;
    /* 0x20, JP 0x18 */ ccParticleGenerator* Pgp5;
    /* 0x30, JP 0x20 */ sceVu0FVECTOR Pos;
    /* 0x40, JP 0x30 */ sceVu0FVECTOR Ran;
    /* 0x50, JP 0x40 */ float Time;
    /* 0x54, JP 0x44 */ int EffStep;
    /* 0x58, JP 0x48 */ int EffCount;

    ccBossEffDead(float* pos, float* ran, int time);
    virtual ~ccBossEffDead();
    virtual void Draw();
}; /* size 0x60, JP 0x50 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffDead[sizeof(ccBossEffDead) == 0x50 ? 1 : -1];
#else
typedef char check_size_ccBossEffDead[sizeof(ccBossEffDead) == 0x60 ? 1 : -1];

class ccBossEffDrain : public ccIBossEff {
public:
    /* 0x10 */ ccParticleGenerator* m_gp;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ sceVu0FVECTOR m_radius;
    /* 0x40 */ float m_time;
    /* 0x44 */ int m_proccess;
    /* 0x48 */ int m_count;

    ccBossEffDrain(float* pos);
    virtual void Draw();
}; /* size 0x50 */
typedef char check_size_ccBossEffDrain[sizeof(ccBossEffDrain) == 0x50 ? 1 : -1];
#endif

class ccBossEffEruption : public ccIBossEff {
public:
    ccBossEffEruption(float* pos, short tex);

    virtual void Draw()
    {
    }
}; /* size 0x10, JP 0x8 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffEruption[sizeof(ccBossEffEruption) == 0x8 ? 1 : -1];
#else
typedef char check_size_ccBossEffEruption[sizeof(ccBossEffEruption) == 0x10 ? 1 : -1];
#endif

class ccBossEffMeteo2 : public ccIBossEff {
public:
    /* 0x10, JP 0x08 */ ccBossEffMeteoCB m_cbFunc;
    /* 0x14, JP 0x0C */ ccAnm* m_anmFire;
    /* 0x18, JP 0x10 */ ccClump* m_cmpLight;
    /* 0x1C, JP 0x14 */ ccStream* m_ccsc;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ sceVu0FVECTOR m_sp;
    /* 0x40 */ sceVu0FVECTOR m_ep;
    /* 0x50 */ float m_endHeight;
    /* 0x60 */ sceVu0FVECTOR m_velocity;
    /* 0x70 */ sceVu0FVECTOR m_accel;
    /* 0x80 */ sceVu0FVECTOR m_dirc;
    /* 0x90 */ int m_endFlag;
    /* 0x94 */ float m_rotLight;

    ccBossEffMeteo2()
    {
    }

    virtual ~ccBossEffMeteo2();
    virtual void Draw();
    void Move();
    void Init(float* sp, float* ep, float v, ccBossEffMeteoCB cbFunc, float accel);
}; /* size 0xA0 */
typedef char check_size_ccBossEffMeteo2[sizeof(ccBossEffMeteo2) == 0xA0 ? 1 : -1];

class ccBossEffMeteoSworm : public ccIBossEff {
public:
    class METEO_T {
    public:
        /* 0x00 */ char enabled;
        /* 0x04 */ int interval;
        /* 0x10 */ ccBossEffMeteo2 meteo;
#ifndef VERSION_JP
        /* 0xB0 */ char bSEOn;
        /* 0xB2 */ signed short pad;
#endif
    }; /* size 0xC0, JP 0xB0 */

    /* 0x10 */ sceVu0FVECTOR m_startPos;
    /* 0x20 */ sceVu0FVECTOR m_endPos;
    /* 0x30 */ ccOmniLight* m_light;
    /* 0x34 */ sceVu0FVECTOR* m_syncPos;
#ifndef VERSION_JP
    /* 0x40 */ sceVu0FVECTOR m_camPos;
    /* 0x50 */ sceVu0FVECTOR m_camView;
    /* 0x60 */ int m_camStatus;
#endif
    /* 0x64, JP 0x38 */ METEO_T* m_meteoTbl;
    /* 0x68, JP 0x3C */ int m_meteoNum;

    ccBossEffMeteoSworm(float* sp, float* ep, int n, float radius, float v, float (*syncPos)[4]);
    virtual ~ccBossEffMeteoSworm();
    virtual void Draw();
}; /* size 0x70, JP 0x40 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffMeteoSworm[sizeof(ccBossEffMeteoSworm) == 0x40 ? 1 : -1];
typedef char check_size_ccBossEffMeteoSworm_METEO_T[sizeof(ccBossEffMeteoSworm::METEO_T) == 0xB0 ? 1 : -1];
#else
typedef char check_size_ccBossEffMeteoSworm[sizeof(ccBossEffMeteoSworm) == 0x70 ? 1 : -1];
typedef char check_size_ccBossEffMeteoSworm_METEO_T[sizeof(ccBossEffMeteoSworm::METEO_T) == 0xC0 ? 1 : -1];
#endif

class ccBossEffRockTower : private ccIBossEff {
public:
    class TOWER_T {
    public:
        /* 0x00 */ ccClump tower;
        /* 0xA0 */ sceVu0FVECTOR pos;
        /* 0xB0 */ sceVu0FVECTOR scale;
        /* 0xC0 */ sceVu0FVECTOR dirc;
        /* 0xD0 */ float transparency;
        /* 0xD4 */ int interval;
        /* 0xD8 */ int status;
    }; /* size 0xE0 */

    /* 0x10, JP 0x08 */ TOWER_T* m_towerTbl;
    /* 0x14, JP 0x0C */ int m_actCount;
    /* 0x18, JP 0x10 */ int m_actProccess;
    /* 0x1C, JP 0x14 */ int m_tblNum;
#ifndef VERSION_JP
    /* 0x20 */ sceVu0FVECTOR m_camView;
    /* 0x30 */ sceVu0FVECTOR m_camShakeWidth;
#endif

    ccBossEffRockTower(float* pos, int num);
    virtual void Draw();
    virtual ~ccBossEffRockTower();
}; /* size 0x40, JP 0x18 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffRockTower[sizeof(ccBossEffRockTower) == 0x18 ? 1 : -1];
#else
typedef char check_size_ccBossEffRockTower[sizeof(ccBossEffRockTower) == 0x40 ? 1 : -1];
#endif
typedef char check_size_ccBossEffRockTower_TOWER_T[sizeof(ccBossEffRockTower::TOWER_T) == 0xE0 ? 1 : -1];

class ccBossEffSpikeRain : private ccIBossEff {
public:
    class SPIKE_T {
    public:
        /* 0x00 */ ccClump spike;
        /* 0xA0 */ float transparency;
        /* 0xB0 */ sceVu0FVECTOR velocity;
        /* 0xC0 */ sceVu0FVECTOR pos;
        /* 0xD0 */ int status;
        /* 0xD4 */ int interval;
        /* 0xD8 */ float rot;
    }; /* size 0xE0 */

    /* 0x10 */ SPIKE_T m_spikeTbl[32];
    /* 0x1C10 */ ccChar* m_targetChar;
    /* 0x1C20 */ sceVu0FVECTOR m_tpos;
    /* 0x1C30 */ sceVu0FVECTOR m_tposP;
    /* 0x1C40 */ signed short m_dmg;
    /* 0x1C44 */ ccChar* m_master;

#ifdef VERSION_JP
    ccBossEffSpikeRain(ccChar* ch, ccChar* master, short dmg);
#else
    /* 0x1C48 */ ccBossEffSpikeRainCB m_funcCB;
    /* 0x1C4C */ int m_fallSEOne;
#ifndef VERSION_US
    /* 0x1C50 */ int m_movSE;
#endif

    ccBossEffSpikeRain(ccChar* ch, ccChar* master, ccBossEffSpikeRainCB funcCB);
#endif
    virtual void Draw();
}; /* size 0x1C50, KR/PAL 0x1C60 */
#if defined(VERSION_KR) || defined(VERSION_PAL)
typedef char check_size_ccBossEffSpikeRain[sizeof(ccBossEffSpikeRain) == 0x1C60 ? 1 : -1];
#else
typedef char check_size_ccBossEffSpikeRain[sizeof(ccBossEffSpikeRain) == 0x1C50 ? 1 : -1];
#endif
typedef char check_size_ccBossEffSpikeRain_SPIKE_T[sizeof(ccBossEffSpikeRain::SPIKE_T) == 0xE0 ? 1 : -1];

class ccBossEffManager {
public:
#ifndef VERSION_JP
    /* 0x0000 */ ccBossEffCinemaFade* m_cinema;
#endif
    /* 0x04, JP 0x00 */ ccBossBlur m_blur;
    /* 0x34, JP 0x30 */ ccIBossEff* m_effTbl[1024];
    /* 0x1034, JP 0x1030 */ unsigned char m_bInitialized;

    ccBossEffManager();
    ~ccBossEffManager();
    void Init();
    void Draw();
#ifdef VERSION_US
    void OnCinemaMode(int skillID);
    void OffCinemaMode();
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    void OnCinemaMode(int skillID);
    void OnSkillCinemaMode(int skillID);
    void OffCinemaMode();
#endif
    void Release();
    void DeleteAllEffects();
    unsigned char IsEnabledEffect(ccIBossEff* eff);
    unsigned char IsValidAdrs(ccIBossEff* eff);
}; /* size 0x1038, JP 0x1034 */
#ifdef VERSION_JP
typedef char check_size_ccBossEffManager[sizeof(ccBossEffManager) == 0x1034 ? 1 : -1];
#else
typedef char check_size_ccBossEffManager[sizeof(ccBossEffManager) == 0x1038 ? 1 : -1];
#endif

extern ccBossEffManager* _g_bossEffManager;

#if defined(VERSION_KR) || defined(VERSION_PAL)
// Shows a boss skill's name, looked up by skill ID for the current server.
inline void ccBossCinemaSkill(int skillID)
{
    if (_g_bossEffManager) {
        _g_bossEffManager->OnSkillCinemaMode(skillID);
    }
}
#endif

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
int ccBossEffIceMissileCreate(float (*Bdata)[4], int flg, ccBossEffMissileCB cbFunc, ccBossCam* Cam);
int ccBossEffLightningMissileCreate(float (*Bdata)[4], int flg, ccBossEffMissileCB cbFunc, ccBossCam* Cam);
int ccBossEffBlazeMissileCreate(float (*Bdata)[4], int flg, ccBossEffMissileCB cbFunc, ccBossCam* Cam);
int ccBossEffMeteoriteMissileCreate(float (*Bdata)[4], float ren, int IN, int OUT, ccBossEffMeteoriteCB cbFunc, ccBossCam* Cam);
int ccBossEffThunderboltCreate(float* vec, int time, int ran, short num, ThunderData* dat);
#ifndef VERSION_JP
int HellSpecialExpressCreate(float* pos, HeDataSet* func);
#endif
int ccBossEffWaveShockCreate(float* pos, float* dirc, float scale);
int ccBossEffMagicSquareCreate(float* pos, int Mode);
int ccBossEffNeedleCreate(float* p, float l, float v, float a, int n, short t1, short t2, short t3);
int ccBossEffMeteoSwormCreate(float* sp, float* ep, int n, float radius, float v, float (*syncPos)[4]);
int ccBossEffIceBreakCreate(float* tpos, float scale);
#ifdef VERSION_JP
int ccBossEffThunderStormCreate(ccChar* tch, float radius, int n);
#else
int ccBossEffThunderStormCreate(float* pos, float radius, int n);
int ccBossEffMagicalBallCreate(float ren, float* pos, ccBossBlur* blur, ccBossEffMissileCB cbFunc);
#endif
int ccBossEffDeadCreate(float* pos, float* ran, int time);
int ccBossEffRockTowerCreate(float* pos, int num);
int ccBossEffForceGeneratorCreate(float* pos, float* dirc, float velocity, float genR, float outR, int num, int life, int type);
int ccBossEffAutoSamonRingCreate(float* pos, float* dirc, float* param, int type);
int ccBossEffFinalPhotonFlashCreate(float* pos);
#ifdef VERSION_JP
int ccBossEffAuraGeneratorCreate(ccChar* ch, int type);
int ccBossEffSpikeRainCreate(ccChar* ch, ccChar* master, short dmg);
#else
int ccBossEffSpikeRainCreate(ccChar* ch, ccChar* master, ccBossEffSpikeRainCB funcCB);
#endif
int ccBossEffLaserShotCreate(float* sp, float* ep, float v);
int ccBossEffLightBallShockCreate(float* pos);
int ccBossEffStarDustFlashCreate(float* pos, float* targetPos);
int ccBossEffPollenCreate(float* pos);
int ccBossEffEnergyGrowCreate(float* pos, float* gp, float* vp, float* rp, float* fp, int life, int type);
int ccBossEffRefrectionLaserCreate(float* sp, float* ep, ccChar** tp, int tpNum, ccBossEffRefrectionLaserCB func);
#ifndef VERSION_JP
int ccBossEffTransEffectCreate(float* pos);
int ccBossEffPhantomCreate(float* pos, float dirc);
int ccBossEffWaveCreate(float* pos, ccBossEffWaveCB func);
int ccBossEffFlushCreate(float* pos, float ss, float es);
ccIBossEff* ccBossEffLaserRainCreate2(float* tpos, float range, float (*posTbl)[4], int tblNum);
ccIBossEff* ccBossEffTeraLaserCreate(float* pos, float* dirc, float* scale, float* tpos, ccBossEffTeraLaserCB func);
ccIBossEff* ccBossEffRootDrainCreate(float* pos);
ccIBossEff* ccBossEffTransformCreate(float* pos);

int ccBossEffExplode2Create(float* pos);
int ccBossEffExplodeCreate(float* pos);
#endif
int ccBossEffLightCreate(float* vec, int mode, int time, int delay);
int ccBossEffThunder3Create(float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int col);
void ccThBossEffectDelete(void* data);

#ifndef VERSION_JP
void ccBossEffGenerateEyeCreate(float* pos);
#endif

#endif
