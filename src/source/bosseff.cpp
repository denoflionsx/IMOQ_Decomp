#define BOSSEFF_IMPL
#define CCCLUMP_STREAM_CTOR
#define CCCLUMP_CHANGE_CLUT
#define CCEFF_STREAM_CONSTRUCTOR
#define CCEFF_DEFAULT_CTOR
#define CCOBJ_STREAM_CTOR
#define CCOBJ_DRAW
#define CCMODEL_RENDER_STATE

#include "include_asm.h"
#include "math.h"
#include "source/boss.h"
#include "source/bosscam.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/mother.h"
#include "source/gamectrl.h"
#include "source/world_man.h"
#include "system/system.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/thread.h"
#include "system/libccs.h"
#include "system/libcc3d_tex.h"
#include "system/libcc3d_eff.h"
#include "system/fade.h"
#include "system/sprite.h"
#include "source/particle.h"
#include "source/calc.h"
#include "source/sndlib.h"
#include "source/player.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"

inline void ccOmniLight::SetColor(unsigned int col, float rate)
{
    ccSetColor(color, col, rate);
}

inline void ccCoord::SetTransparency(float t)
{
    localtp = t;
    if (flag & 1) {
        flag |= 4;
    }
    else {
        worldtp = t;
    }
}

inline ccClump::ccClump(ccStream* ccsc, char* name)
{
    Init(static_cast<ccClumpChunk*>(ccsc->GetChunkAdrsF(name, 0)));
}

inline ccObj::ccObj(ccStream* ccsc, char* name)
{
    Init((ccObjChunk*)ccsc->GetChunkAdrsF(name, 0), 0, 0);
}

inline ccEff::ccEff(ccStream* stream, char* name, int n)
{
    Init((ccEffChunk*)stream->GetChunkAdrsF(name, 0), n);
}

class ccMask;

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
    void SetupSkillName(CINEMASKILLNAME_T* name);
    void CinemaOn(int skillID);
    void CinemaOff();
    void Clear();
}; /* size 0x60 */
typedef char check_size_ccBossEffCinemaFade[sizeof(ccBossEffCinemaFade) == 0x60 ? 1 : -1];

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

    ccBossBlur()
    {
        m_defLayer = new ccLayer;
        m_defLayer->Init(200, sysLayer.view);
        m_setLayer = m_defLayer;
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
    ~ccBossBlur()
    {
        delete m_defLayer;
        delete m_bs;
    }
    void Main();
}; /* size 0x30 */
typedef char check_size_ccBossBlur[sizeof(ccBossBlur) == 0x30 ? 1 : -1];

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

    ccEffSamonRing(float* VP, float* VR, float* VS, int Mode);
    virtual ~ccEffSamonRing();
    virtual void Draw();
    void SetModel(int Mode);
    void BurstScale(float* scale);
    void BurstTransparency(float trans);
    void SetPosRot(float* pos, float* rot);
}; /* size 0x80 */
typedef char check_size_ccEffSamonRing[sizeof(ccEffSamonRing) == 0x80 ? 1 : -1];

class ccBossEffFinalPhotonFlash : public ccIBossEff {
public:
    /* 0x10 */ ccEff* m_corona;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ float m_scale;
    /* 0x34 */ int m_actCount;
    /* 0x38 */ int m_actProccess;
    /* 0x3C */ int m_flashSE;
    /* 0x40 */ int m_expSE;
    /* 0x44 */ ccClump* m_aura;

    ccBossEffFinalPhotonFlash(float* pos);
    void Explode();
    virtual ~ccBossEffFinalPhotonFlash();
    virtual void Draw();
}; /* size 0x50 */
typedef char check_size_ccBossEffFinalPhotonFlash[sizeof(ccBossEffFinalPhotonFlash) == 0x50 ? 1 : -1];

class ccBossEffAutoSamonRing : public ccIBossEff {
public:
    /* 0x10 */ ccEffSamonRing* m_ring;
    /* 0x14 */ float m_scale;
    /* 0x18 */ float m_maxScale;
    /* 0x1C */ float m_scaleSpd;

    ccBossEffAutoSamonRing(float* pos, float* dirc, float* param, int type)
    {
        float scale[4];

        scale[0] = scale[1] = scale[2] = param[0];
        scale[3] = 1.0f;
        m_ring = new ccEffSamonRing(pos, dirc, scale, type);
        m_ring->EnyFlg = 1;
        m_scale = param[0];
        m_scaleSpd = param[1];
        m_maxScale = param[2];
        m_bEnabled = 1;
    }
    virtual ~ccBossEffAutoSamonRing();
    virtual void Draw();
}; /* size 0x20 */
typedef char check_size_ccBossEffAutoSamonRing[sizeof(ccBossEffAutoSamonRing) == 0x20 ? 1 : -1];

class ccBossEffWave : public ccIBossEff {
public:
    /* 0x10 */ ccAnm* m_anmWave;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ void (*m_func)(ccAnm*, float*);

    ccBossEffWave(float* pos, void (*func)(ccAnm*, float*));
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

    ccBossEffFlush(float* pos, float ss, float es)
    {
        ccStream* ccsc;

        ccsc = ccStream::GetCCSAdrs("particle");
        m_corona = new ccEff(ccsc, "EFF_x000", 1);
        m_corona->tex.clutChunk = static_cast<ccClutChunk*>(ccsc->GetChunkAdrsF("CLT_x000c5", 0));
        sceVu0CopyVector(m_pos, pos);
        m_ss = ss;
        m_es = es;
        m_scale = ss;
        m_bEnabled = 1;
    }
    virtual ~ccBossEffFlush();
    virtual void Draw();
}; /* size 0x30 */
typedef char check_size_ccBossEffFlush[sizeof(ccBossEffFlush) == 0x30 ? 1 : -1];

class ccBossEffLaserShot : public ccIBossEff {
public:
    /* 0x10 */ ccClump* m_laser;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ sceVu0FVECTOR m_sp;
    /* 0x40 */ sceVu0FVECTOR m_ep;
    /* 0x50 */ sceVu0FVECTOR m_velocity;

    ccBossEffLaserShot(float* sp, float* ep, float v);
    virtual ~ccBossEffLaserShot();
    virtual void Draw();
}; /* size 0x60 */
typedef char check_size_ccBossEffLaserShot[sizeof(ccBossEffLaserShot) == 0x60 ? 1 : -1];

class ccBossEffWaveShock : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR dirc;
    /* 0x30 */ ccAnm* anm;
    /* 0x34 */ float scale;

    ccBossEffWaveShock(float* p, float s);
    virtual ~ccBossEffWaveShock();
    virtual void Draw();
}; /* size 0x40 */
typedef char check_size_ccBossEffWaveShock[sizeof(ccBossEffWaveShock) == 0x40 ? 1 : -1];

class ccBossEffLightBallShock : public ccIBossEff {
public:
    /* 0x10 */ ccClump* m_dome;
    /* 0x14 */ float m_transparency;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ float m_scale;
    /* 0x34 */ int m_actCount;

    ccBossEffLightBallShock(float* pos);
    virtual ~ccBossEffLightBallShock();
    virtual void Draw();
}; /* size 0x40 */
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
    virtual ~ccBossEffPhantom();
    virtual void Draw();
}; /* size 0x4F0 */
typedef char check_size_ccBossEffPhantom[sizeof(ccBossEffPhantom) == 0x4F0 ? 1 : -1];

class ENERGY_T {
public:
    /* 0x0 */ float transparency;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ short status;
    /* 0x22 */ short anmIndex;
    /* 0x24 */ float velocity;
    /* 0x28 */ float fadeIn;
    /* 0x2C */ float fadeOut;
    /* 0x30 */ float noFade;
}; /* size 0x40 */
typedef char check_size_ENERGY_T[sizeof(ENERGY_T) == 0x40 ? 1 : -1];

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
    virtual ~ccBossEffEnergyGrow();
    virtual void Draw();
    void _Entry(int n);
}; /* size 0xF0 */
typedef char check_size_ccBossEffEnergyGrow[sizeof(ccBossEffEnergyGrow) == 0xF0 ? 1 : -1];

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

class ThunderData {
public:
    /* 0x0 */ float DefaultAngle;
    /* 0x4 */ float RandAngle;
    /* 0x8 */ int DefaultScale;
    /* 0xC */ int RandScale;
    /* 0x10 */ int Mode;
    /* 0x14 */ unsigned char EFF_SW;
    /* 0x20 */ sceVu0FVECTOR RndPoint;
    /* 0x30 */ sceVu0FVECTOR OffSet;
}; /* size 0x40 */
typedef char check_size_ThunderData[sizeof(ThunderData) == 0x40 ? 1 : -1];

class ccBossEffThunderbolt : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR CenterPos;
    /* 0x20 */ sceVu0FVECTOR TopPos;
    /* 0x30 */ float (*Spot)[4];
    /* 0x34 */ float (*Pos)[4];
    /* 0x38 */ float (*Scale)[4];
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

    ccBossEffThunderbolt(float* vec, int time, int ran, short num, ThunderData* dat);
    virtual ~ccBossEffThunderbolt();
    virtual void Draw();
    void UnitPoint();
    void SetBreakPoint();
}; /* size 0x110 */
typedef char check_size_ccBossEffThunderbolt[sizeof(ccBossEffThunderbolt) == 0x110 ? 1 : -1];

class ccBossEffThunder3 : public ccIBossEff {
public:
    class CONNECTION_T {
    public:
        /* 0x00 */ sceVu0FVECTOR pos;
    }; /* size 0x10 */

    /* 0x10 */ sceVu0FVECTOR m_pos;
    /* 0x20 */ sceVu0FVECTOR m_sp;
    /* 0x30 */ sceVu0FVECTOR m_ep;
    /* 0x40 */ float (*m_spSync)[4];
    /* 0x44 */ float (*m_epSync)[4];
    /* 0x48 */ float m_transparency;
    /* 0x4C */ float m_scale;
    /* 0x50 */ int m_anmIndex;
    /* 0x54 */ int m_actProccess;
    /* 0x58 */ int m_tblNum;
    /* 0x5C */ int m_life;
    /* 0x60 */ ccClump m_thunder;
    /* 0x100 */ CONNECTION_T* m_coTbl;

    ccBossEffThunder3(float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int col);
    virtual ~ccBossEffThunder3();
    virtual void Draw();
}; /* size 0x110 */
typedef char check_size_ccBossEffThunder3[sizeof(ccBossEffThunder3) == 0x110 ? 1 : -1];

class ccBossEffIceBreak : public ccIBossEff {
public:
    /* 0x10 */ ccClump* m_cmpIce;
    /* 0x14 */ int m_count;
    /* 0x18 */ int m_proccess;
    /* 0x1C */ float m_scale;
    /* 0x20 */ sceVu0FVECTOR m_tPos;
    /* 0x30 */ float m_transparency;
    /* 0x34 */ ccParticleGenerator* m_gp;

    ccBossEffIceBreak(float* tPos, float scale);
    virtual ~ccBossEffIceBreak();
    virtual void Draw();
}; /* size 0x40 */
typedef char check_size_ccBossEffIceBreak[sizeof(ccBossEffIceBreak) == 0x40 ? 1 : -1];

class HeDataSet {
public:
    /* 0x0 */ ccBossBlur* blur;
    /* 0x4 */ ccBossCam* bossCam;
    /* 0x8 */ void (*cbFunc)(ccChar*);
    /* 0xC */ ccChar* target;
    /* 0x10 */ int KyviaLV;
}; /* size 0x14 */
typedef char check_size_HeDataSet[sizeof(HeDataSet) == 0x14 ? 1 : -1];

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

    HellSpecialExpress(float* pos, HeDataSet* func)
    {
        Clear();
        Init(pos, func);
    }
    virtual ~HellSpecialExpress();
    void Init(float* pos, HeDataSet* func);
    virtual void Draw();
    void Clear();
    void Spline(float* pos, float* p1, float* p2, float* p3, float* p4, float time);
    int HellStartScene();
}; /* size 0x1B0 */
typedef char check_size_HellSpecialExpress[sizeof(HellSpecialExpress) == 0x1B0 ? 1 : -1];

class ccBossEffMagicalBall : public ccIBossEff {
public:
    /* 0x10 */ int (*m_cbFunc)(float*, int);
    /* 0x14 */ int Delay;
    /* 0x18 */ int NUM;
    /* 0x1C */ ccStream* Effccsc;
    /* 0x20 */ ccClump* EffCmp;
    /* 0x24 */ ccAnm* EffAnm;
    /* 0x28 */ ccEff* PlaEff;
    /* 0x2C */ int EffMode;
    /* 0x30 */ sceVu0FVECTOR Pos;
    /* 0x40 */ sceVu0FVECTOR Rot;
    /* 0x50 */ sceVu0FVECTOR Scale;
    /* 0x60 */ ccBossBlur* blur;
    /* 0x64 */ unsigned int ABGR;
    /* 0x68 */ int DePoint;
    /* 0x6C */ float DeScale;
    /* 0x70 */ float (*SBpoint1)[4];
    /* 0x74 */ float (*SBpoint2)[4];
    /* 0x78 */ float (*SBpoint3)[4];
    /* 0x7C */ float (*RndSBpoint1)[4];
    /* 0x80 */ float (*RndSBpoint2)[4];
    /* 0x84 */ float (*RndSBpoint3)[4];
    /* 0x88 */ float* time;
    /* 0x8C */ int* Mode;
    /* 0x90 */ float ScalePoint;
    /* 0x94 */ float MaxScale;
    /* 0x98 */ float* SetT;
    /* 0x9C */ float* TempT;
    /* 0xA0 */ unsigned int color;
    /* 0xA4 */ float Transparency;
    /* 0xA8 */ int Count;
    /* 0xAC */ int CFLG;
    /* 0xB0 */ int BlurDelay;
    /* 0xB4 */ ccParticleGenerator** Plasma_gp;
    /* 0xB8 */ ccParticleGenerator** Plasma_gp2;
    /* 0xBC */ float (*PlaPos)[4];
    /* 0xC0 */ float (*PlaPos2)[4];

    ccBossEffMagicalBall(float ren, float* pos, ccBossBlur* blur, int (*cbFunc)(float*, int))
    {
        m_bEnabled = 1;
        InitData(ren, pos, blur, cbFunc);
    }
    void InitData(float ren, float* pos, ccBossBlur* blur, int (*cbFunc)(float*, int));
    void SetSpPoint();
    void DrawPlasma();
    virtual ~ccBossEffMagicalBall();
    virtual void Draw();
    void Spline(float* pos, float* p1, float* p2, float* p3, float* p4, float time);
}; /* size 0xD0 */
typedef char check_size_ccBossEffMagicalBall[sizeof(ccBossEffMagicalBall) == 0xD0 ? 1 : -1];

class ccBossEffMeteoriteMissile : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR Pos;
    /* 0x20 */ sceVu0FVECTOR Rot;
    /* 0x30 */ sceVu0FVECTOR Scale;
    /* 0x40 */ sceVu0FVECTOR offset;
    /* 0x50 */ float (*Start)[4];
    /* 0x54 */ float (*Pos2)[4];
    /* 0x58 */ float (*Pos3)[4];
    /* 0x5C */ float (*End)[4];
    /* 0x60 */ float (*NowPos)[4];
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
    /* 0x230 */ int (*m_cbFunc)(float*);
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

    ccBossEffMeteoriteMissile(float (*Bdata)[4], float ren, int IN, int OUT, int (*cbFunc)(float*), ccBossCam* Cam);
    virtual ~ccBossEffMeteoriteMissile();
    virtual void Draw();
    void Spline(float* Pos, float* Vec1, float* Vec2, float* Vec3, float* Vec4, float t);
}; /* size 0x280 */
typedef char check_size_ccBossEffMeteoriteMissile[sizeof(ccBossEffMeteoriteMissile) == 0x280 ? 1 : -1];

class ccBossEffTeraLaser : public ccIBossEff {
public:
    /* 0x10 */ ccClump* m_cmpLaser;
    /* 0x14 */ ccAnm* m_anmShock;
    /* 0x18 */ ccIBossEff* m_energyGrow;
    /* 0x1C */ ccEff* m_auraLay;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ sceVu0FVECTOR m_targetPos;
    /* 0x40 */ sceVu0FVECTOR m_dirc;
    /* 0x50 */ sceVu0FVECTOR m_scale;
    /* 0x60 */ sceVu0FVECTOR m_camPos;
    /* 0x70 */ sceVu0FVECTOR m_camView;
    /* 0x80 */ sceVu0FVECTOR m_rotBasePos;
    /* 0x90 */ float m_radius;
    /* 0x94 */ float m_rot;
    /* 0x98 */ float m_laserBlend;
    /* 0x9C */ int (*m_funcCB)(float*);

    ccBossEffTeraLaser(float* pos, float* dirc, float* scale, float* tpos, int (*func)(float*));
    virtual ~ccBossEffTeraLaser();
    virtual void Draw();
}; /* size 0xA0 */
typedef char check_size_ccBossEffTeraLaser[sizeof(ccBossEffTeraLaser) == 0xA0 ? 1 : -1];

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

    ccBossEffLaserRain(float* pos);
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

    ccBossEffLaserRain2(float* tpos, float range, float (*posTbl)[4], int tblNum);
    virtual ~ccBossEffLaserRain2();
    virtual void Draw();
    void _LaserHit(LASER_T* p);
    void _Init(LASER_T* p);
    void _Entry(int num);
}; /* size 0x50 */
typedef char check_size_ccBossEffLaserRain2[sizeof(ccBossEffLaserRain2) == 0x50 ? 1 : -1];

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

    void SetScaleAnm(float s, float e, float t);
}; /* size 0x130 */

typedef char check_size_ccAnimateObject[sizeof(ccAnimateObject) == 0x130 ? 1 : -1];

class ccSkill;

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
    /* 0x180 */ sceVu0FVECTOR* m_syncPos;
    /* 0x184 */ sceVu0FVECTOR* m_syncDirc;

    virtual ~ccEffectElement();
    /* 0x188: vtable pointer */
}; /* size 0x190 */

typedef char check_size_ccEffectElement[sizeof(ccEffectElement) == 0x190 ? 1 : -1];

class ccBossEffThunder2 : public ccIBossEff {
public:
    class CONNECTION_T {
    public:
        /* 0x00 */ ccEff* thunder;
        /* 0x04 */ ccClump* bow;
        /* 0x10 */ sceVu0FVECTOR pos;
        /* 0x20 */ int index;
    }; /* size 0x30 */

    /* 0x10 */ ccEffChunk* m_eChunk;
    /* 0x14 */ ccClutChunk* m_eClut;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ float m_eTransparency;
    /* 0x34 */ float m_eScale;
    /* 0x38 */ int m_actProccess;
    /* 0x3C */ int m_actCount;
    /* 0x40 */ int m_anmIndex;
    /* 0x44 */ int m_bShock;
    /* 0x50 */ CONNECTION_T m_connection[10];

    ccBossEffThunder2(float* pos, float scale, int type);
    int Shock();
    virtual ~ccBossEffThunder2();
    virtual void Draw();
}; /* size 0x230 */
typedef char check_size_ccBossEffThunder2[sizeof(ccBossEffThunder2) == 0x230 ? 1 : -1];

class NEEDLE_T {
public:
    /* 0x0 */ ccObj* needle;
    /* 0x10 */ sceVu0FVECTOR dirc;
}; /* size 0x20 */
typedef char check_size_NEEDLE_T[sizeof(NEEDLE_T) == 0x20 ? 1 : -1];

class ccBossEffNeedle : private ccIBossEff {
public:
    /* 0x10 */ NEEDLE_T* needle;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ float length;
    /* 0x34 */ float velocity;
    /* 0x38 */ float transparency;
    /* 0x3C */ int needleNum;
    /* 0x40 */ float trans1;
    /* 0x44 */ float trans2;
    /* 0x48 */ float trans3;
    /* 0x4C */ int actProccess;
    /* 0x50 */ char breturn;

    ccBossEffNeedle(float* p, float l, float v, float a, int n, short t1, short t2, short t3);
    virtual ~ccBossEffNeedle();
    virtual void Draw();
}; /* size 0x60 */
typedef char check_size_ccBossEffNeedle[sizeof(ccBossEffNeedle) == 0x60 ? 1 : -1];

class ccBossEffThunderStorm : public ccIBossEff {
public:
    class THUNDER_T {
    public:
        /* 0x00 */ ccBossEffThunder2* thunder;
        /* 0x04 */ char status;
        /* 0x08 */ int interval;
    }; /* size 0xC */

    /* 0x10 */ THUNDER_T* m_tbl;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ float m_radius;
    /* 0x34 */ int m_num;
    /* 0x38 */ int m_actCount;

    ccBossEffThunderStorm(float* pos, float radius, int n);
    virtual ~ccBossEffThunderStorm();
    virtual void Draw();
}; /* size 0x40 */
typedef char check_size_ccBossEffThunderStorm[sizeof(ccBossEffThunderStorm) == 0x40 ? 1 : -1];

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

    ccBossEffLight(float* vec, int mode, int time, int delay);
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
    virtual ~ccBossEffBrightMagicSquare();
    virtual void Draw();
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
        /* 0x3C */ float velocity;
    }; /* size 0x40 */

    /* 0x10 */ STAR_T* m_starTbl;
    /* 0x20 */ ccEff m_star;
    /* 0x90 */ int m_tblNum;
    /* 0x94 */ int m_actCount;
    /* 0x98 */ int m_actProccess;
    /* 0x9C */ float m_scale;
    /* 0xA0 */ sceVu0FVECTOR m_pos;
    /* 0xB0 */ sceVu0FVECTOR m_cp;
    /* 0xC0 */ int m_energyUp;
    /* 0xC4 */ float m_camV;
    /* 0xC8 */ float m_camA;
    /* 0xD0 */ sceVu0FVECTOR m_targetPos;
    /* 0xE0 */ sceVu0FVECTOR m_camPos;
    /* 0xF0 */ ccEff m_energy;
    /* 0x160 */ float m_transparency;
    /* 0x164 */ float m_eScale;
    /* 0x168 */ float m_camRot;
    /* 0x16C */ int m_oldCamID;
    /* 0x170 */ ccIBossEff* m_effRain;
    /* 0x174 */ int m_blurEnabled;
    /* 0x178 */ float m_blurScale;
    /* 0x17C */ float m_blurRot;
    /* 0x180 */ unsigned int m_blurABGR;
    /* 0x184 */ void (*m_blurFunc)(float*, float*, unsigned int*);

    ccBossEffStarDustFlash(float* pos, float* targetPos);
    virtual ~ccBossEffStarDustFlash();
    virtual void Draw();
    void _Generate();
    void _Concentrate(STAR_T* star);
    void _Birst();
    void _CameraDown();
    void _Fall();
}; /* size 0x190 */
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

class ccBossEffRefrectionLaser : public ccIBossEff {
public:
    class CONNECTION_T {
    public:
        /* 0x00 */ sceVu0FVECTOR pos;
        /* 0x10 */ float transparency;
        /* 0x14 */ int coStatus;
    }; /* size 0x20 */

    /* 0x10 */ CONNECTION_T m_connection[16];
    /* 0x210 */ void (*m_func)(ccChar*);
    /* 0x214 */ ccChar** m_refCharTbl;
    /* 0x218 */ ccObj* m_laserBlue;
    /* 0x21C */ ccObj* m_laserWhite;
    /* 0x220 */ ccAnm* m_anmHead;
    /* 0x224 */ ccClump* m_cmpHead;
    /* 0x230 */ sceVu0FVECTOR m_pos;
    /* 0x240 */ float (*m_refPoints)[4];
    /* 0x244 */ int m_refNum;
    /* 0x248 */ int m_refIndex;
    /* 0x24C */ float m_spd;

    ccBossEffRefrectionLaser(float* sp, float* ep, ccChar** tp, int tpNum, void (*func)(ccChar*));
    virtual ~ccBossEffRefrectionLaser();
    virtual void Draw();
    void OffEnabled();
}; /* size 0x250 */
typedef char check_size_ccBossEffRefrectionLaser[sizeof(ccBossEffRefrectionLaser) == 0x250 ? 1 : -1];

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
    /* 0xB4 */ int (*m_cbFunc)(float*, int);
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

    ccBossEffIceMissile(float (*vec)[4], int ModelFlg, int (*func)(float*, int), ccBossCam* Cam);
    virtual ~ccBossEffIceMissile();
    virtual void Draw();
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
    /* 0xB8 */ int (*m_cbFunc)(float*, int);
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

    ccBossEffBlazeMissile(float (*vec)[4], int ModelFlg, int (*func)(float*, int), ccBossCam* Cam);
    virtual ~ccBossEffBlazeMissile();
    virtual void Draw();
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
    /* 0xA0 */ int (*m_cbFunc)(float*, int);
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

    ccBossEffLightningMissile(float (*vec)[4], int ModelFlg, int (*func)(float*, int), ccBossCam* Cam);
    virtual ~ccBossEffLightningMissile();
    virtual void Draw();
    void Spline();
}; /* size 0xF0 */
typedef char check_size_ccBossEffLightningMissile[sizeof(ccBossEffLightningMissile) == 0xF0 ? 1 : -1];

class ccBossEffExplode : public ccIBossEff {
public:
    /* 0x10 */ ccAnm* anm;
    /* 0x14 */ ccClump* cmpDome;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ sceVu0FVECTOR scale;
    /* 0x40 */ float transparency;

    ccBossEffExplode(float* p);
    virtual ~ccBossEffExplode();
    virtual void Draw();
}; /* size 0x50 */
typedef char check_size_ccBossEffExplode[sizeof(ccBossEffExplode) == 0x50 ? 1 : -1];

class ccBossEffDead : public ccIBossEff {
public:
    /* 0x10 */ ccParticleGenerator* Pgp;
    /* 0x14 */ ccParticleGenerator* Pgp2;
    /* 0x18 */ ccParticleGenerator* Pgp3;
    /* 0x1C */ ccParticleGenerator* Pgp4;
    /* 0x20 */ ccParticleGenerator* Pgp5;
    /* 0x30 */ sceVu0FVECTOR Pos;
    /* 0x40 */ sceVu0FVECTOR Ran;
    /* 0x50 */ float Time;
    /* 0x54 */ int EffStep;
    /* 0x58 */ int EffCount;

    ccBossEffDead(float* pos, float* ran, int time)
    {
        sceVu0CopyVector(Pos, pos);
        if (ran) {
            sceVu0CopyVector(Ran, ran);
        }
        Time = time;
        EffStep = 1;
        EffCount = 0;
        m_bEnabled = 1;
    }
    virtual ~ccBossEffDead();
    virtual void Draw();
}; /* size 0x60 */
typedef char check_size_ccBossEffDead[sizeof(ccBossEffDead) == 0x60 ? 1 : -1];

class ccBossEffDrain : public ccIBossEff {
public:
    /* 0x10 */ ccParticleGenerator* m_gp;
    /* 0x20 */ sceVu0FVECTOR m_pos;
    /* 0x30 */ sceVu0FVECTOR m_radius;
    /* 0x40 */ float m_time;
    /* 0x44 */ int m_proccess;
    /* 0x48 */ int m_count;

    ccBossEffDrain(float* pos)
    {
        sceVu0CopyVector(m_pos, pos);
        m_time = 0.0f;
        m_gp = 0;
        m_proccess = 1;
        m_count = 0;
        m_bEnabled = 1;
    }
    virtual ~ccBossEffDrain();
    virtual void Draw();
}; /* size 0x50 */
typedef char check_size_ccBossEffDrain[sizeof(ccBossEffDrain) == 0x50 ? 1 : -1];

class ccBossEffEruption : public ccIBossEff {
public:
    ccBossEffEruption(float* pos, short tex);
    virtual ~ccBossEffEruption();
    virtual void Draw();
}; /* size 0x10 */
typedef char check_size_ccBossEffEruption[sizeof(ccBossEffEruption) == 0x10 ? 1 : -1];

class ccBossEffMeteo2 : public ccIBossEff {
public:
    /* 0x10 */ int (*m_cbFunc)(float*);
    /* 0x14 */ ccAnm* m_anmFire;
    /* 0x18 */ ccClump* m_cmpLight;
    /* 0x1C */ ccStream* m_ccsc;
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
    void Init(float* sp, float* ep, float v, int (*cbFunc)(float*), float accel);
}; /* size 0xA0 */
typedef char check_size_ccBossEffMeteo2[sizeof(ccBossEffMeteo2) == 0xA0 ? 1 : -1];

class ccBossEffMeteoSworm : public ccIBossEff {
public:
    class METEO_T {
    public:
        /* 0x00 */ char enabled;
        /* 0x04 */ int interval;
        /* 0x10 */ ccBossEffMeteo2 meteo;
        /* 0xB0 */ char bSEOn;
        /* 0xB2 */ signed short pad;

        METEO_T();
        ~METEO_T();
    }; /* size 0xC0 */

    /* 0x10 */ sceVu0FVECTOR m_startPos;
    /* 0x20 */ sceVu0FVECTOR m_endPos;
    /* 0x30 */ ccOmniLight* m_light;
    /* 0x34 */ float (*m_syncPos)[4];
    /* 0x40 */ sceVu0FVECTOR m_camPos;
    /* 0x50 */ sceVu0FVECTOR m_camView;
    /* 0x60 */ int m_camStatus;
    /* 0x64 */ METEO_T* m_meteoTbl;
    /* 0x68 */ int m_meteoNum;

    ccBossEffMeteoSworm(float* sp, float* ep, int n, float radius, float v, float (*syncPos)[4]);
    virtual ~ccBossEffMeteoSworm();
    virtual void Draw();
}; /* size 0x70 */
typedef char check_size_ccBossEffMeteoSworm[sizeof(ccBossEffMeteoSworm) == 0x70 ? 1 : -1];
typedef char check_size_ccBossEffMeteoSworm_METEO_T[sizeof(ccBossEffMeteoSworm::METEO_T) == 0xC0 ? 1 : -1];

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

        TOWER_T();
        ~TOWER_T();
    }; /* size 0xE0 */

    /* 0x10 */ TOWER_T* m_towerTbl;
    /* 0x14 */ int m_actCount;
    /* 0x18 */ int m_actProccess;
    /* 0x1C */ int m_tblNum;
    /* 0x20 */ sceVu0FVECTOR m_camView;
    /* 0x30 */ sceVu0FVECTOR m_camShakeWidth;

    ccBossEffRockTower(float* pos, int num);
    virtual ~ccBossEffRockTower();
    virtual void Draw();
}; /* size 0x40 */
typedef char check_size_ccBossEffRockTower[sizeof(ccBossEffRockTower) == 0x40 ? 1 : -1];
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

        SPIKE_T();
        ~SPIKE_T();
    }; /* size 0xE0 */

    /* 0x10 */ SPIKE_T m_spikeTbl[32];
    /* 0x1C10 */ ccChar* m_targetChar;
    /* 0x1C20 */ sceVu0FVECTOR m_tpos;
    /* 0x1C30 */ sceVu0FVECTOR m_tposP;
    /* 0x1C40 */ signed short m_dmg;
    /* 0x1C44 */ ccChar* m_master;
    /* 0x1C48 */ void (*m_funcCB)(ccChar*, float*, int);
    /* 0x1C4C */ int m_fallSEOne;

    ccBossEffSpikeRain(ccChar* ch, ccChar* master, void (*funcCB)(ccChar*, float*, int));
    virtual ~ccBossEffSpikeRain();
    virtual void Draw();
}; /* size 0x1C50 */
typedef char check_size_ccBossEffSpikeRain[sizeof(ccBossEffSpikeRain) == 0x1C50 ? 1 : -1];
typedef char check_size_ccBossEffSpikeRain_SPIKE_T[sizeof(ccBossEffSpikeRain::SPIKE_T) == 0xE0 ? 1 : -1];

CINEMASKILLNAME_T _g_cinemaSkillName[72] = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { "x11", "TEX_ske_skl", 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { "x21", 0, 0 },
    { "x21", 0, 0 },
    { "x21", 0, 0 },
    { "x21", 0, 0 },
    { "x31", 0, 0 },
    { "x31", 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { "x41", "TEX_fid_skl", 0 },
    { "x41", "TEX_fid_skl", 1 },
    { "x41", "TEX_fid_skl", 2 },
    { "x41", "TEX_fid_skl", 3 },
    { "x51", 0, 0 },
    { "x51", "TEX_gol_skl", 0 },
    { "x51", 0, 1 },
    { "x61", "TEX_mah_skl", 0 },
    { "x61", 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { "x71", "TEX_tal_skl", 0 },
    { "x71", 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { "x81", "TEX_col_skl", 0 },
    { "x81", "TEX_col_skl", 1 },
    { "x81", 0, 0 },
    { 0, "TEX_kbi_skl", 0 },
    { 0, "TEX_kbi_skl", 1 },
    { 0, "TEX_kbi_skl", 2 },
    { 0, 0, -1 },
    { 0, "TEX_kbi_skl", 1 },
    { 0, "TEX_kbi_skl", 0 },
    { 0, "TEX_kbi_skl", 2 },
    { 0, 0, -1 },
    { 0, "TEX_kbi_skl", 3 },
    { 0, "TEX_kbi_skl", 7 },
    { 0, "TEX_kbi_skl", 7 },
    { 0, "TEX_kbi_skl", 7 },
    { 0, "TEX_kbi_skl", 1 },
    { 0, "TEX_kbi_skl", 8 },
    { 0, "TEX_kbi_skl", 8 },
    { 0, "TEX_kbi_skl", 8 },
    { 0, "TEX_kbi_skl", 8 },
    { 0, "TEX_kbi_skl", 8 },
    { 0, "TEX_kbi_skl", 8 },
    { 0, "TEX_kbi_skl", 0 },
    { 0, "TEX_kbi_skl", 0 },
    { 0, "TEX_kbi_skl", 2 },
    { 0, 0, -1 },
    { 0, "TEX_kbi_skl", 3 },
    { "x81", "TEX_col_skl", 2 },
    { "x81", "TEX_col_skl", 3 },
    { "x81", "TEX_col_skl", 4 },
    { "x81", 0, 0 },
    { "x81", 0, 0 },
    { "x71", 0, 0 },
    { 0, "TEX_kbi_skl", 4 },
    { 0, "TEX_kbi_skl", 5 },
    { "x41", "TEX_fid_skl", 4 },
    { "x41", "TEX_fid_skl", 5 },
    { "x41", "TEX_fid_skl", 6 },
    { "x41", "TEX_fid_skl", 7 },
    { "x51", "TEX_gol_skl", 2 },
    { "x61", "TEX_mah_skl", 1 },
    { "x21", 0, 0 },
    { "x04", "TEX_kbi_skl", 6 },
};
ccBossEffManager* _g_bossEffManager;
ccBossCam* ccIBossEff::cmn_bossCam;
extern int compulsionGameOver;
extern ccParticleGeneratorParam MissileSmokeGenerator[];
extern ccParticleGeneratorParam g_thunderGenerator;
extern ccParticleForceFieldParam g_thunderForceField[];
extern ccParticleGeneratorParam g_energyChargeGenerator[];
extern ccParticleForceFieldParam g_energyChargeForceField[];
extern ccParticleGeneratorParam g_energyOutGenerator;
extern ccParticleForceFieldParam g_energyOutForceField[];
extern ccParticleGeneratorParam g_transEffGen;
extern ccParticleForceFieldParam g_transEffFF;
extern ccParticleGeneratorParam MagicSquareGenerator[];
extern ccParticleForceFieldParam MagicSquareForceField[];
extern ccParticleGeneratorParam BossDeadGenerator[];
extern ccParticleForceFieldParam BossDeadForceField[];
extern ccParticleGeneratorParam g_rootDrainGen[];
extern ccParticleForceFieldParam g_rootDrainFF[];
extern ccParticleGeneratorParam g_eruptionGenerator;
extern ccParticleForceFieldParam g_eruptionForceField[];
extern ccParticleGeneratorParam g_phantomGen[];
extern ccParticleForceFieldParam g_phantomFF[];
extern ccParticleGeneratorParam g_transformGen[];
extern ccParticleForceFieldParam g_transformFF[];
int ccCheckParticleGenerator(ccParticleGenerator* gp);
extern ccParticleGeneratorParam g_IceSmokeGenerator;
extern ccParticleForceFieldParam g_IceSmokeForceField[];
extern ccParticleGeneratorParam g_generateEyeGen[];
extern ccParticleForceFieldParam g_generateEyeFF[];
extern ccParticleGeneratorParam g_pollenGenerator[];
extern ccParticleForceFieldParam g_pollenFF[];
extern ccParticleForceFieldParam MissileSmokeForceField[];
extern ccParticleGeneratorParam BurstSmokeGenerator[];
extern ccParticleForceFieldParam BurstSmokeForceField[];
float ccHitCheckLM(float* sp, float* ep, unsigned int mask);
int ccBossEffMagicSquareCreate(float* pos, int type);
int ccBossEffExplodeCreate(float* pos);
int ccBossEffExplode2Create(float* pos);
int ccBossEffLightCreate(float* vec, int mode, int time, int delay);
int ccBossEffAutoSamonRingCreate(float* pos, float* dirc, float* param, int type);
int ccBossEffThunder3Create(float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int col);
void ccSeOnNote(int code, char note);
int checkPartyAnnihilation();
int ccTransPosW2P(float*, float*);
void ccEnemyEffDust(float*, int, float);
class ccEffect;
ccEffect* effIceRock(float*, float*, float, float, int);
ccEffect* effSmokeRock(float*, float*, float, int, int, int);
ccEffect* effFlareRing(float*, int);
ccEffectElement* effExplode3(float*, float*, float, int);
ccEffect* effRadiateSomething2(float*, float*, float, int, int);
int ccBossEffWaveShockCreate(float*, float*, float);
void ccThBossEffectDelete(void*);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1739_5EB3A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1744_5EB3B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit2599);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4089);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4711);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5344);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit6654);

inline ccBossEffEruption::ccBossEffEruption(float* pos, short tex)
{
    ccParticleGenerator* gp;
    float offset[4];

    gp = new ccParticleGenerator(&g_eruptionGenerator, &g_eruptionForceField[0], &g_eruptionForceField[1], 0, 0);
    sceVu0CopyVector(gp->pos, pos);
    ClearVector(offset);
    sceVu0CopyVector(gp->offset, offset);
    gp->pTexMod = tex;
    startParticleGenerator(gp);
}

inline ccBossEffFinalPhotonFlash::ccBossEffFinalPhotonFlash(float* pos)
{
    ccStream* ccsc;

    ccsc = ccStream::GetCCSAdrs("particle");
    m_scale = 1000.0f;
    m_corona = new ccEff(ccsc, "EFF_x000", 1);
    m_corona->tex.clutChunk = (ccClutChunk*)ccsc->GetChunkAdrsF("CLT_x000c5", 0);
    sceVu0CopyVector(m_pos, pos);
    m_actProccess = 0;
    m_actCount = 0;
    m_expSE = 0;
    m_flashSE = 0;
    m_bEnabled = 1;
}

inline ccBossEffWave::ccBossEffWave(float* pos, void (*func)(ccAnm*, float*))
{
    ccStream* ccsc;

    ccsc = ccStream::GetCCSAdrs("xeffect");
    m_anmWave = new ccAnm;
    m_anmWave->SetAnm(ccsc, "ANM_xx11wave", 0);
    m_anmWave->frameSpd = 512;
    sceVu0CopyVector(m_pos, pos);
    m_func = func;
    m_bEnabled = 1;
}


extern unsigned long alphaBlendTbl[];

// Inferred inline API, following the animation model blend helper.
static inline void SetObjBlendType(ccObj* obj, int type)
{
    ccModel* model = obj->model;
    if (model) {
        *reinterpret_cast<unsigned long*>(&model->alpha) = alphaBlendTbl[type];
        if (type == 0) {
            model->SetRenderState(S_ZWRITEENABLE, 1);
            model->flag &= ~0x20;
        }
        else {
            model->SetRenderState(S_ZWRITEENABLE, 0);
            model->flag |= 0x20;
        }
    }
}

static inline void SetFrameMatrix(ccCoord* c, sceVu0FMATRIX mat)
{
    sceVu0CopyMatrix(c->matrix, mat);
    c->matCalcSW = 1;
}


// Registers an effect in the first free slot. The name is ours.
static inline int RegisterBossEff(ccIBossEff* eff)
{
    ccIBossEff** tbl;
    int index;
    int i;

    tbl = _g_bossEffManager->m_effTbl;
    index = -1;
    for (i = 0; i < 1024; i++) {
        if (tbl[i] == 0) {
            index = i;
            tbl[i] = eff;
            break;
        }
    }
    return index;
}


void ccBoss03BlurParamCB(float* s, float* r, unsigned int* abgr)
{
    static float blurRad = 0.0f;
    blurRad += 0.10471976f;
    if (blurRad > 3.1415927f) {
        blurRad -= 6.2831855f;
    }
    *s = 1.0f + 0.01f * sinf(blurRad);
    *r = 3.1415927f * (sinf(blurRad) / 1800.0f);
    *abgr = 0x48808080;
}

void ccBossBlur::Main()
{
    int scaleEnd;
    int rotEnd;
    if (!m_exit) {
        if (m_func && m_enabled) {
            m_func(&m_scale, &m_rot, &m_abgr);
        }
        if (!m_enabled) {
            scaleEnd = 0;
            rotEnd = 0;
            if (m_endScale < 1.0f) {
                m_scale += (1.0f - m_endScale) / 30.0f;
                if (m_scale > 1.0f) {
                    m_scale = 1.0f;
                    scaleEnd = 1;
                }
            }
            else {
                m_scale -= (m_endScale - 1.0f) / 30.0f;
                if (m_scale < 1.0f) {
                    m_scale = 1.0f;
                    scaleEnd = 1;
                }
            }
            m_rot += -m_endRot / 30.0f;
            if (m_endRot < 0.0f && m_rot > 0.0f) {
                m_rot = 0.0f;
                rotEnd = 1;
            }
            else if (m_endRot > 0.0f && m_rot < 0.0f) {
                m_rot = 0.0f;
                rotEnd = 1;
            }
            if (scaleEnd && rotEnd) {
                m_exit = 1;
            }
        }
        m_bs->SetReflex(m_scale, m_rot, m_abgr);
        m_bs->MakePacket(m_setLayer);
    }
}

void ccThBossEffectDelete(void* data)
{
    delete (ccBossEffManager*)data;
    _g_bossEffManager = 0;
}

// Inferred thread cleanup setter.
inline void SetThreadCleanup(ccTscb* thread, void (*function)(void*), void* data)
{
    thread->func = function;
    thread->tmng = data;
}

void ccThBossEffect(void* data)
{
    ccTscb* tsm;

    tsm = static_cast<ccTscb*>(data);
    _g_bossEffManager = new ccBossEffManager;
    tsm->name = "BOSS EFFECT";
    SetThreadCleanup(tsm, ccThBossEffectDelete, _g_bossEffManager);
    while (1) {
        tsm->Breath(1);
        _g_bossEffManager->Draw();
    }
}


ccIBossEff* ccGetBossEffAdrs(int n)
{
    return _g_bossEffManager->m_effTbl[n];
}

#ifdef NON_MATCHING
ccBossEffManager::ccBossEffManager()
{
    int i;
    m_bInitialized = 0;
    for (i = 0; i < 1024; i++) {
        m_effTbl[i] = 0;
    }
    m_cinema = 0;
    m_cinema = new ccBossEffCinemaFade(0);
    Init();
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__16ccBossEffManagerFv);
#endif

ccBossEffManager::~ccBossEffManager()
{
    Release();
    delete m_cinema;
}

void ccBossEffManager::Init()
{
    int i;
    Release();
    m_bInitialized = 1;
    for (i = 0; i < 1024; i++) {
        m_effTbl[i] = 0;
    }
}

void ccBossEffManager::Draw()
{
    int i;
    ccIBossEff** tbl;
    ccIBossEff* eff;
    tbl = m_effTbl;
    worldman->SetActiveLayer(3);
    for (i = 0; i < 1024; i++) {
        eff = tbl[i];
        if (eff) {
            if (!eff->m_bEnabled) {
                delete eff;
                tbl[i] = 0;
            }
            else {
                eff->Draw();
            }
        }
    }
    worldman->SetActiveLayer(5);
    m_blur.Main();
    m_cinema->Draw();
}

ccIBossEff::~ccIBossEff()
{
}

void ccBossEffManager::OnCinemaMode(int skillID)
{
    int mode;
    mode = m_cinema->CineMode;
    if (mode != 2 && mode != 3 && mode != 1 && !checkPartyAnnihilation() && !compulsionGameOver) {
        m_cinema->CinemaOn(skillID);
    }
}

void ccBossEffManager::OffCinemaMode()
{
    int mode;
    mode = m_cinema->CineMode;
    if (mode != 4 && mode != 5 && mode != 0) {
        m_cinema->CinemaOff();
    }
}

void ccBossEffManager::Release()
{
    if (m_bInitialized == 1) {
        DeleteAllEffects();
    }
    m_bInitialized = 0;
}

void ccBossEffManager::DeleteAllEffects()
{
    int i;
    ccIBossEff** tbl;
    tbl = m_effTbl;
    for (i = 0; i < 1024; i++) {
        if (tbl[i]) {
            delete tbl[i];
        }
        tbl[i] = 0;
    }
}

unsigned char ccBossEffManager::IsEnabledEffect(ccIBossEff* eff)
{
    if (!eff) {
        return 0;
    }
    if (IsValidAdrs(eff) && eff->m_bEnabled) {
        return 1;
    }
    return 0;
}

inline ccIBossEff** BossEffectTable(ccBossEffManager* manager)
{
    return manager->m_effTbl;
}

unsigned char ccBossEffManager::IsValidAdrs(ccIBossEff* eff)
{
    ccIBossEff** tbl;
    int i;

    tbl = BossEffectTable(this);
    if (!eff) {
        return 0;
    }
    for (i = 0; i < 1024; i++) {
        if (tbl[i] == eff) {
            return 1;
        }
    }
    return 0;
}


ccEffSamonRing::~ccEffSamonRing()
{
    delete EffCmp;
}


#ifdef NON_MATCHING
void ccEffSamonRing::SetModel(int Mode)
{

    switch (Mode) {
    case 0xA1:
    case 0x20:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030";
        break;
    case 0xA2:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c1";
        break;
    case 0xA3:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c2";
        break;
    case 0xA4:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c3";
        break;
    case 0xA5:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c4";
        break;
    case 0xA6:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c5";
        break;
    case 0xA7:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c6";
        break;
    case 0xA8:
    case 0x21:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031";
        break;
    case 0xA9:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c1";
        break;
    case 0xAA:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c2";
        break;
    case 0xAB:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c3";
        break;
    case 0xAC:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c4";
        break;
    case 0xAD:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c5";
        break;
    case 0xAE:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c6";
        break;
    case 0x22:
        CMPSTR = "CMP_x032";
        break;
    case 0xAF:
    case 0x23:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033";
        break;
    case 0xB0:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c1";
        break;
    case 0xB1:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c2";
        break;
    case 0xB2:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c3";
        break;
    case 0xB3:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c4";
        break;
    case 0xB4:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c5";
        break;
    case 0xB5:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c6";
        break;
    case 0xBE:
    case 0x2A:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037";
        break;
    case 0xBF:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c1";
        break;
    case 0xC0:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c2";
        break;
    case 0xC1:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c3";
        break;
    case 0xC2:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c4";
        break;
    case 0xC3:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c5";
        break;
    case 0xC4:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c6";
        break;
    case 0xC5:
    case 0x2B:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003";
        break;
    case 0xC6:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c1";
        break;
    case 0xC7:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c2";
        break;
    case 0xC8:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c3";
        break;
    case 0xC9:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c4";
        break;
    case 0xCA:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c5";
        break;
    case 0xCB:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c6";
        break;
    }
    CCSSTR = "particle";
    if (((Mode >= 0xA1) && (Mode < 0xA8)) || ((Mode >= 0xAF) && (Mode < 0xB6)) || ((Mode >= 0xBE) && (Mode < 0xC5)) || ((Mode >= 0xC5) && (Mode < 0xCC))) {
        CCSSTR = "xeffect";
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", SetModel__14ccEffSamonRingFi);
#endif

ccEffSamonRing::ccEffSamonRing(float* VP, float* VR, float* VS, int Mode)
{
    int ClutFlg;
    ccClutChunk* tempChunk;
    ccClutChunk* old;
    EnyFlg = 0;
    Flg = 0;
    Transparency = 1.0f;
    Tpoint = 0.05f;
    CLUTSTR = 0;
    SetModel(Mode);
    Effccsc = ccStream::GetCCSAdrs(CCSSTR);
    EffCmp = new ccClump(Effccsc, CMPSTR);
    if (CLUTSTR) {
        EffCmp->Duplicate(0x2000);
        tempChunk = static_cast<ccClutChunk*>(Effccsc->GetChunkAdrsF(CLUTSTR, 0));
        old = static_cast<ccClutChunk*>(Effccsc->GetChunkAdrsF(CLUT, 0));
        EffCmp->ChangeClut(tempChunk, old);
    }
    sceVu0CopyVector(Pos, VP);
    sceVu0CopyVector(Rot, VR);
    sceVu0CopyVector(Scale, VS);
    Spoint[0] = Spoint[1] = Spoint[2] = Spoint[3] = 0.5f;
    m_bEnabled = 1;
}

void ccEffSamonRing::Draw()
{
    if (!EnyFlg) {
        EffCmp->SetMatrix_PosRotXYZScale(Pos, Rot, Scale);
    }
    else {
        Scale[0] += Spoint[0];
        Scale[1] += Spoint[1];
        Scale[2] += Spoint[2];
        EffCmp->SetMatrix_PosRotXYZScale(Pos, Rot, Scale);
        EffCmp->SetTransparency(Transparency);
        Transparency -= Tpoint;
    }
    if (Transparency < 0.0f) {
        m_bEnabled = 0;
    }
    EffCmp->Draw();
}

void ccEffSamonRing::BurstScale(float* scale)
{
    sceVu0CopyVector(Spoint, scale);
}

void ccEffSamonRing::BurstTransparency(float trans)
{
    Tpoint = trans;
}

void ccEffSamonRing::SetPosRot(float* pos, float* rot)
{
    sceVu0CopyVector(Rot, rot);
    sceVu0CopyVector(Pos, pos);
}

ccBossEffIceMissile::~ccBossEffIceMissile()
{
    if (EffCmp) {
        delete EffCmp;
    }
    if (EffEobj) {
        delete EffEobj;
    }
    if (EffAnm) {
        delete EffAnm;
    }
    if (EffAnm2) {
        delete EffAnm2;
    }
}


#ifdef NON_MATCHING
ccBossEffIceMissile::ccBossEffIceMissile(float (*vec)[4], int ModelFlg, int (*func)(float*, int), ccBossCam* Cam)
{
    char* CMPSTR;
    t = 0.0f;
    EnyFlg = 0;
    NO = ModelFlg;
    m_cbFunc = func;
    EffEobj = 0;
    EffAnm = 0;
    EffAnm2 = 0;
    Transparency = 1.0f;
    bossCam = Cam;
    ClearVector(Scale);
    ClearVector(Rot);
    sceVu0CopyVector(Vec1, vec[0]);
    sceVu0CopyVector(Vec2, vec[1]);
    sceVu0CopyVector(Vec3, vec[2]);
    sceVu0CopyVector(Vec4, vec[3]);
    Effccsc = ccStream::GetCCSAdrs("particle");
    CMPSTR = "CMP_x202a";
    EffCmp = new ccClump(Effccsc, CMPSTR);
    char* nameTbl[4] = { "OBJ_x048", "OBJ_x049", "OBJ_x050", "OBJ_x051" };
    char* cltTbl[4] = { "CLT_x048", "CLT_x049", "CLT_x050", "CLT_x051" };
    char buff[32];
    ccClutChunk* clut;
    ccObj* obj;
    int i;
    if (NO == 1) {
        EffAnm2 = new ccAnm;
        EffAnm2->SetAnm(Effccsc, "ANM_x305", 0);
        for (i = 0; i < 4; i++) {
            obj = (ccObj*)EffAnm2->GetSubstAdrsF(nameTbl[i], false);
            strcpy(buff, cltTbl[i]);
            strcat(buff, "c1");
            clut = static_cast<ccClutChunk*>(Effccsc->GetChunkAdrsF(buff, 0));
            obj->Duplicate(0x2000);
            if (obj->model) {
                obj->model->ChangeClut(clut, 0);
            }
        }
        Effccsc = ccStream::GetCCSAdrs("xeffect");
        EffAnm = new ccAnm;
        EffAnm->SetAnm(Effccsc, "ANM_ex31lhit", 0);
    }
    m_bEnabled = 1;
    sceVu0CopyVector(Pos, Vec1);
    Pgp = new ccParticleGenerator(&MissileSmokeGenerator[0], &MissileSmokeForceField[0], 0, 0, 0);
    Pgp->syncPosType = 0;
    Pgp->syncPos = Pos;
    Pgp->syncRot = Rot;
    if (Pgp) {
        Pgp->distSW = 0;
    }
    startParticleGenerator(Pgp);
    ClearVector(QuakeVector);
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 10.0f;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__19ccBossEffIceMissileFPA4_fiPFPfi_iP9ccBossCam);
#endif

void ccBossEffIceMissile::Draw()
{
    sceVu0FVECTOR PosP;
    sceVu0FVECTOR TPosP;
    sceVu0FVECTOR tempRot;
    sceVu0FVECTOR tempScale;
    sceVu0FVECTOR tempScale2;
    float Spoint;
    float Tpoint;
    int no;
    Spoint = 1.0f;
    Tpoint = 0.02f;
    ClearVector(PosP);
    ClearVector(TPosP);
    ClearVector(tempRot);
    ClearVector(tempScale);
    ClearVector(tempScale2);
    if (t == 0.0f) {
        ccSeOn3DNote(0x39, Pos, 60);
    }
    if (NO == 1 && t == 0.0f) {
        ccSeOn3DNote(0x3D, Pos, 65);
    }
    if (!EnyFlg) {
        Spline();
        ccTransPosW2P(PosP, Pos);
        ccTransPosW2P(TPosP, Vec4);
        Rot[2] = ccGetDirc(PosP, TPosP);
        tempScale[0] = 3.0f;
        tempScale[1] = 3.0f;
        tempScale[2] = 3.0f;
        EffCmp->SetMatrix_PosRotXYZScale(Pos, Rot, tempScale);
        EffCmp->Draw();
    }
    else {
        Scale[0] += Spoint;
        Scale[1] += Spoint;
        Scale[2] += Spoint;
        tempRot[0] = 5.0f;
        tempRot[1] = 5.0f;
        tempRot[2] = 5.0f;
        for (no = 0; no < 3; no++) {
            if (Scale[no] > 100.0f) {
                Scale[no] = 100.0f;
            }
        }
        Transparency -= Tpoint;
        if (NO == 1) {
            tempScale[0] = 2.5f;
            tempScale[1] = 2.5f;
            tempScale[2] = 2.5f;
            if (EffEobj) {
                EffEobj->SetMatrix_PosRotZYXScale(Pos, Rot, Scale);
            }
            if (EffEobj) {
                EffEobj->SetTransparency(Transparency);
            }
            Transparency -= Tpoint;
            EffAnm->SetMatrix_PosRotZYXScale(Pos, Rot, tempRot);
            EffAnm->AnimateForward();
            EffAnm2->SetMatrix_PosRotZYXScale(Pos, Rot, tempScale);
            EffAnm2->AnimateForward();
            EffAnm->Draw();
            EffAnm2->Draw();
        }
    }
    if (t > 0.984 && !EnyFlg) {
        Pgp->ParticleKill();
        ClearVector(Rot);
        EnyFlg = 1;
        if (NO == 1) {
            ccParticleGenerator* gp;
            gp = new ccParticleGenerator(&BurstSmokeGenerator[0], &BurstSmokeForceField[0], 0, 0, 0);
            sceVu0CopyVector(gp->pos, Pos);
            sceVu0CopyVector(gp->offset, offset);
            if (gp) {
                gp->distSW = 0;
            }
            startParticleGenerator(gp);
            ccParticleGenerator* gp2;
            gp2 = new ccParticleGenerator(&BurstSmokeGenerator[0], &BurstSmokeForceField[0], 0, 0, 0);
            sceVu0CopyVector(offset, Pos);
            offset[2] += 50.0f;
            sceVu0CopyVector(gp2->pos, offset);
            if (gp2) {
                gp2->distSW = 0;
            }
            startParticleGenerator(gp2);
            ccParticleGenerator* gp3;
            gp3 = new ccParticleGenerator(&BurstSmokeGenerator[5], &BurstSmokeForceField[4], &BurstSmokeForceField[0], &BurstSmokeForceField[9], 0);
            offset[2] += 150.0f;
            sceVu0CopyVector(gp3->pos, offset);
            if (gp3) {
                gp3->distSW = 0;
            }
            startParticleGenerator(gp3);
            Rot[0] = -1.5707964f;
            effIceRock(Pos, Rot, 50.0f, 1.0f, 20);
            effIceRock(Pos, Rot, 100.0f, 0.5f, 20);
            ccSeOn3DNote(0x23, Pos, 60);
            ccSeOn3DNote(0x42, Pos, 60);
            ccSeOn3DNote(0x42, Pos, 50);
            ccSeOn3DNote(0x23, Pos, 52);
            ccEnemyEffDust(Pos, 10, 5.0f);
            ClearVector(Rot);
        }
    }
    if (EnyFlg) {
        if (bossCam) {
            bossCam->QuakeCam(QuakeVector);
        }
    }
    if (Transparency < 0.0f) {
        if (m_cbFunc) {
            if (m_cbFunc(Pos, 5)) {
                m_bEnabled = 0;
            }
        }
        else {
            m_bEnabled = 0;
        }
    }
    t += 0.02f;
    if (t > 0.35) {
        t += 0.005f;
    }
}

void ccBossEffIceMissile::Spline()
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T;
    T = 1.0f - t;
    b1 = T * (T * T);
    b2 = t * (3.0f * T * T);
    b3 = t * (3.0f * T * t);
    b4 = t * (t * t);
    Pos[0] = Vec1[0] * b1 + Vec2[0] * b2 + Vec3[0] * b3 + Vec4[0] * b4;
    Pos[1] = Vec1[1] * b1 + Vec2[1] * b2 + Vec3[1] * b3 + Vec4[1] * b4;
    Pos[2] = Vec1[2] * b1 + Vec2[2] * b2 + Vec3[2] * b3 + Vec4[2] * b4;
    Pos[3] = 1.0f;
}

ccBossEffLightningMissile::~ccBossEffLightningMissile()
{
    if (EffCmp) {
        delete EffCmp;
    }
    if (EffEobj) {
        delete EffEobj;
    }
    if (EffAnm) {
        delete EffAnm;
    }
}


#ifdef NON_MATCHING
ccBossEffLightningMissile::ccBossEffLightningMissile(float (*vec)[4], int ModelFlg, int (*func)(float*, int), ccBossCam* Cam)
{
    char* CMPSTR;
    char* ANMSTR;
    t = 0.0f;
    EnyFlg = 0;
    Enyint = 0;
    NO = ModelFlg;
    m_cbFunc = func;
    EffCmp = 0;
    EffEobj = 0;
    EffAnm = 0;
    Transparency = 1.0f;
    bossCam = Cam;
    ClearVector(Scale);
    ClearVector(Rot);
    Rot[0] = 1.5707964f;
    sceVu0CopyVector(Vec1, vec[0]);
    sceVu0CopyVector(Vec2, vec[1]);
    sceVu0CopyVector(Vec3, vec[2]);
    sceVu0CopyVector(Vec4, vec[3]);
    Effccsc = ccStream::GetCCSAdrs("particle");
    CMPSTR = "CMP_x500";
    EffCmp = new ccClump(Effccsc, CMPSTR);
    m_bEnabled = 1;
    sceVu0CopyVector(Pos, Vec1);
    Pgp = 0;
    Pgp = new ccParticleGenerator(&MissileSmokeGenerator[1], &MissileSmokeForceField[12], 0, 0, 0);
    Pgp->syncPosType = 0;
    Pgp->syncPos = Pos;
    Pgp->syncRot = Rot;
    Pgp->distSW = 0;
    Pgp2 = new ccParticleGenerator(&MissileSmokeGenerator[2], &MissileSmokeForceField[1], 0, 0, 0);
    Pgp2->syncPosType = 0;
    Pgp2->syncPos = Pos;
    Pgp2->syncRot = Rot;
    if (Pgp2) {
        Pgp2->distSW = 0;
    }
    if (Pgp) {
        startParticleGenerator(Pgp);
    }
    startParticleGenerator(Pgp2);
    ClearVector(QuakeVector);
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 10.0f;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__25ccBossEffLightningMissileFPA4_fiPFPfi_iP9ccBossCam);
#endif

#ifdef NON_MATCHING
void ccBossEffLightningMissile::Draw()
{
    sceVu0FVECTOR PosP;
    sceVu0FVECTOR TPosP;
    sceVu0FVECTOR tempRot;
    sceVu0FVECTOR Tscale;
    float Spoint;
    float Tpoint;
    Tpoint = 0.02f;
    ClearVector(PosP);
    ClearVector(TPosP);
    ClearVector(tempRot);
    ClearVector(Tscale);
    Tscale[0] = 3.0f;
    Tscale[1] = 3.0f;
    Tscale[2] = 3.0f;
    if (t == 0.0f) {
        ccSeOn3DNote(0x39, Pos, 60);
    }
    if (!EnyFlg) {
        Spline();
        ccTransPosW2P(PosP, Pos);
        ccTransPosW2P(TPosP, Vec4);
        Rot[0] = ccGetDirc(PosP, TPosP);
        EffCmp->SetTransparency(0.5f);
        EffCmp->SetMatrix_PosRotXYZScale(Pos, Rot, Tscale);
        EffCmp->Draw();
    }
    if (t > 0.984 && !EnyFlg) {
        if (Pgp) {
            Pgp->ParticleKill();
        }
        Pgp2->ParticleKill();
        ClearVector(Rot);
        EnyFlg = 1;
        if (NO == 1) {
            ccBossEffWaveShockCreate(Pos, tempRot, 1.0f);
            ccParticleGenerator* gp;
            gp = new ccParticleGenerator(&BurstSmokeGenerator[1], &BurstSmokeForceField[1], 0, 0, 0);
            sceVu0CopyVector(gp->pos, Pos);
            sceVu0CopyVector(gp->offset, offset);
            if (gp) {
                gp->distSW = 0;
            }
            startParticleGenerator(gp);
            ccParticleGenerator* gp2;
            gp2 = new ccParticleGenerator(&BurstSmokeGenerator[6], &BurstSmokeForceField[5], 0, 0, 0);
            sceVu0CopyVector(gp2->pos, Pos);
            sceVu0CopyVector(offset, Pos);
            sceVu0CopyVector(gp2->offset, offset);
            if (gp2) {
                gp2->distSW = 0;
            }
            startParticleGenerator(gp2);
            ccParticleGenerator* gp3;
            gp3 = new ccParticleGenerator(&BurstSmokeGenerator[13], &BurstSmokeForceField[9], 0, 0, 0);
            sceVu0CopyVector(gp3->pos, Pos);
            if (gp3) {
                gp3->distSW = 0;
            }
            startParticleGenerator(gp3);
            ccSeOn3DNote(0x23, Pos, 53);
            ccSeOn3DNote(0x44, Pos, 60);
        }
    }
    if (EnyFlg) {
        Enyint++;
        if (bossCam) {
            bossCam->QuakeCam(QuakeVector);
        }
    }
    if (Enyint > 20) {
        if (m_cbFunc) {
            if (m_cbFunc(Pos, 6)) {
                m_bEnabled = 0;
            }
        }
        else {
            m_bEnabled = 0;
        }
    }
    t += 0.015f;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__25ccBossEffLightningMissileFv);
#endif

void ccBossEffLightningMissile::Spline()
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T;
    T = 1.0f - t;
    b1 = T * (T * T);
    b2 = t * (3.0f * T * T);
    b3 = t * (3.0f * T * t);
    b4 = t * (t * t);
    Pos[0] = Vec1[0] * b1 + Vec2[0] * b2 + Vec3[0] * b3 + Vec4[0] * b4;
    Pos[1] = Vec1[1] * b1 + Vec2[1] * b2 + Vec3[1] * b3 + Vec4[1] * b4;
    Pos[2] = Vec1[2] * b1 + Vec2[2] * b2 + Vec3[2] * b3 + Vec4[2] * b4;
    Pos[3] = 1.0f;
}

#ifdef NON_MATCHING
ccBossEffExplode::ccBossEffExplode(float* p)
{
    ccStream* ccsc;
    sceVu0FVECTOR offset;
    ccParticleGenerator* gp;
    ccParticleGenerator* gp2;
    ccsc = ccStream::GetCCSAdrs("xeffect");
    sceVu0CopyVector(pos, p);
    anm = new ccAnm;
    anm->SetAnm(ccsc, "ANM_ex31lhit", 0);
    m_bEnabled = 1;
    cmpDome = new ccClump(ccsc, "CMP_ex31exp1");
    ClearVector(scale);
    transparency = 1.0f;
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    gp = new ccParticleGenerator(&BurstSmokeGenerator[0], &BurstSmokeForceField[0], 0, 0, 0);
    sceVu0CopyVector(gp->pos, pos);
    sceVu0CopyVector(gp->offset, offset);
    startParticleGenerator(gp);
    gp2 = new ccParticleGenerator(&BurstSmokeGenerator[0], &BurstSmokeForceField[0], 0, 0, 0);
    sceVu0CopyVector(offset, pos);
    offset[2] += 50.0f;
    sceVu0CopyVector(gp2->pos, offset);
    startParticleGenerator(gp2);
    ccEnemyEffDust(pos, 10, 5.0f);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__16ccBossEffExplodeFPf);
#endif

ccBossEffExplode::~ccBossEffExplode()
{
    delete anm;
    delete cmpDome;
}

#ifdef NON_MATCHING
void ccBossEffExplode::Draw()
{
    int aws;
    sceVu0FVECTOR dirc;
    sceVu0FVECTOR s;
    aws = anm->AnimateForward();
    s[0] = 5.0f;
    s[1] = 5.0f;
    s[2] = 5.0f;
    s[3] = 1.0f;
    scale[0] += 1.5f;
    scale[1] += 1.5f;
    scale[2] += 1.5f;
    transparency -= 0.05f;
    if (transparency < 0.0f) {
        transparency = 0.0f;
    }
    // Retail uses dirc before copying the player's direction into it.
    cmpDome->SetMatrix_PosRotZYXScale(pos, dirc, scale);
    cmpDome->SetTransparency(transparency);
    cmpDome->Draw();
    sceVu0CopyVector(dirc, plw.pw->dirc);
    anm->SetMatrix_PosRotZYXScale(pos, dirc, s);
    anm->Draw();
    if (aws && transparency == 0.0f) {
        m_bEnabled = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__16ccBossEffExplodeFv);
#endif

ccBossEffBlazeMissile::~ccBossEffBlazeMissile()
{
    if (EffCmp) {
        delete EffCmp;
    }
    if (EffEobj) {
        delete EffEobj;
    }
    if (EffAnm) {
        delete EffAnm;
    }
}

#ifdef NON_MATCHING
ccBossEffBlazeMissile::ccBossEffBlazeMissile(float (*vec)[4], int ModelFlg, int (*func)(float*, int), ccBossCam* Cam)
{
    char* CMPSTR;

    t = 0.0f;
    EnyFlg = 0;
    Enyint = 0;
    NO = ModelFlg;
    m_cbFunc = func;
    EffEobj = 0;
    EffAnm = 0;
    EffCmp = 0;
    Transparency = 1.0f;
    ClearVector(Scale);
    ClearVector(Rot);
    Rot[0] = 1.5707964f;
    sceVu0CopyVector(Vec1, vec[0]);
    sceVu0CopyVector(Vec2, vec[1]);
    sceVu0CopyVector(Vec3, vec[2]);
    sceVu0CopyVector(Vec4, vec[3]);
    bossCam = Cam;
    Effccsc = ccStream::GetCCSAdrs("particle");
    EffAnm = new ccAnm;
    EffAnm->SetAnm(Effccsc, "ANM_x300", 0);
    m_bEnabled = 1;
    sceVu0CopyVector(Pos, Vec1);
    Pgp = new ccParticleGenerator(&MissileSmokeGenerator[3], &MissileSmokeForceField[2], 0, 0, 0);
    Pgp->syncPosType = 0;
    Pgp->syncPos = Pos;
    Pgp->syncRot = Rot;
    if (Pgp) {
        Pgp->distSW = 0;
    }
    Pgp2 = new ccParticleGenerator(&MissileSmokeGenerator[4], &MissileSmokeForceField[3], 0, 0, 0);
    Pgp2->syncPosType = 0;
    Pgp2->syncPos = Pos;
    Pgp2->syncRot = Rot;
    if (Pgp2) {
        Pgp2->distSW = 0;
    }
    startParticleGenerator(Pgp);
    startParticleGenerator(Pgp2);
    ClearVector(QuakeVector);
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 10.0f;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__21ccBossEffBlazeMissileFPA4_fiPFPfi_iP9ccBossCam);
#endif

#ifdef NON_MATCHING
void ccBossEffBlazeMissile::Draw()
{
    sceVu0FVECTOR PosP;
    sceVu0FVECTOR TPosP;
    sceVu0FVECTOR tempRot;
    sceVu0FVECTOR Tscale;
    float Spoint = 0.8f;
    float Tpoint = 0.013f;
    int anmFlg;
    int no;

    ClearVector(PosP);
    ClearVector(TPosP);
    ClearVector(tempRot);
    ClearVector(Tscale);
    Tscale[0] = 3.0f;
    Tscale[1] = 3.0f;
    Tscale[2] = 3.0f;
    if (t == 0.0f) {
        ccSeOn3DNote(57, Pos, 60);
    }
    if (!EnyFlg) {
        Spline();
        ccTransPosW2P(PosP, Pos);
        ccTransPosW2P(TPosP, Vec4);
        Rot[0] = ccGetDirc(PosP, TPosP);
        EffAnm->AnimateForward();
        EffAnm->localtp = 0.5f;
        EffAnm->SetMatrix_PosRotXYZScale(Pos, Rot, Tscale);
        EffAnm->Draw();
    }
    else {
        Scale[0] += Spoint;
        Scale[1] += Spoint;
        Scale[2] += Spoint;
        for (no = 0; no < 3; no++) {
            if (Scale[no] > 100.0f) {
                Scale[no] = 100.0f;
            }
        }
        Transparency -= Tpoint;
        Tscale[0] = Tscale[1] = Tscale[2] = 4.0f;
        if (NO == 1) {
            anmFlg = EffAnm->AnimateForward();
            EffAnm->SetMatrix_PosRotXYZScale(Pos, tempRot, Tscale);
            EffAnm->Draw();
            if (anmFlg) {
                EffAnm->SetAnm(Effccsc, "ANM_x305", EffAnm->anmChunk->frameMax);
            }
        }
    }
    if (t > 0.984 && !EnyFlg) {
        Pgp->ParticleKill();
        Pgp2->ParticleKill();
        ClearVector(Rot);
        EnyFlg = 1;
        if (NO == 1) {
            ccParticleGenerator* gp;
            ccParticleGenerator* gp2;
            ccParticleGenerator* gp3;
            ccParticleGenerator* gp4;
            ccParticleGenerator* gp5;

            sceVu0CopyVector(offset, Pos);
            gp = new ccParticleGenerator(&BurstSmokeGenerator[2], &BurstSmokeForceField[10], 0, 0, 0);
            sceVu0CopyVector(gp->pos, offset);
            if (gp) {
                gp->distSW = 0;
            }
            startParticleGenerator(gp);
            gp2 = new ccParticleGenerator(&BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0);
            if (gp2) {
                gp2->distSW = 0;
            }
            offset[2] += 70.0f;
            sceVu0CopyVector(gp2->pos, offset);
            startParticleGenerator(gp2);
            gp3 = new ccParticleGenerator(&BurstSmokeGenerator[3], &BurstSmokeForceField[16], &BurstSmokeForceField[2], 0, 0);
            if (gp3) {
                gp3->distSW = 0;
            }
            sceVu0CopyVector(gp3->pos, offset);
            startParticleGenerator(gp3);
            gp4 = new ccParticleGenerator(&BurstSmokeGenerator[4], &BurstSmokeForceField[3], &BurstSmokeForceField[2], 0, 0);
            offset[2] = 0.0f;
            sceVu0CopyVector(gp4->pos, offset);
            if (gp4) {
                gp4->distSW = 0;
            }
            startParticleGenerator(gp4);
            gp5 = new ccParticleGenerator(&BurstSmokeGenerator[7], &BurstSmokeForceField[6], &BurstSmokeForceField[7], &BurstSmokeForceField[8], 0);
            offset[2] += 90.0f;
            sceVu0CopyVector(gp5->pos, offset);
            if (gp5) {
                gp5->distSW = 0;
            }
            startParticleGenerator(gp5);
            ccEnemyEffDust(Pos, 10, 5.0f);
            ccSeOn3DNote(35, Pos, 60);
            EffAnm->SetAnm(Effccsc, "ANM_x305", 0);
        }
    }
    if (EnyFlg) {
        Enyint++;
        if (bossCam) {
            bossCam->QuakeCam(QuakeVector);
        }
    }
    if (Enyint >= 21) {
        if (m_cbFunc) {
            if (m_cbFunc(Pos, 7)) {
                m_bEnabled = 0;
            }
        }
        else {
            m_bEnabled = 0;
        }
    }
    t += Tpoint;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__21ccBossEffBlazeMissileFv);
#endif

void ccBossEffBlazeMissile::Spline()
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T;
    T = 1.0f - t;
    b1 = T * (T * T);
    b2 = t * (3.0f * T * T);
    b3 = t * (3.0f * T * t);
    b4 = t * (t * t);
    Pos[0] = Vec1[0] * b1 + Vec2[0] * b2 + Vec3[0] * b3 + Vec4[0] * b4;
    Pos[1] = Vec1[1] * b1 + Vec2[1] * b2 + Vec3[1] * b3 + Vec4[1] * b4;
    Pos[2] = Vec1[2] * b1 + Vec2[2] * b2 + Vec3[2] * b3 + Vec4[2] * b4;
    Pos[3] = 1.0f;
}

ccBossEffMeteoriteMissile::~ccBossEffMeteoriteMissile()
{
    if (EffCmp) {
        delete EffCmp;
    }
    if (EffEobj) {
        delete EffEobj;
    }
    if (EffAnm) {
        delete[] EffAnm;
    }
    delete[] End;
    delete[] Start;
    delete[] Pos2;
    delete[] Pos3;
    delete[] t;
    delete[] Time;
    delete[] NowPos;
    delete[] EnyFlg;
    delete[] Enyint;
}

#ifdef NON_MATCHING
ccBossEffMeteoriteMissile::ccBossEffMeteoriteMissile(float (*POS)[4], float range, int IN, int OUT, int (*func)(float*), ccBossCam* Cam)
{
    char* CMPSTR;
    int no;
    sceVu0FMATRIX mat;
    float rndRange;
    float Xrot;

    t = 0;
    EnyFlg = 0;
    Enyint = 0;
    bossCam = Cam;
    m_cbFunc = func;
    EffEobj = 0;
    EffAnm = 0;
    EffCmp = 0;
    Transparency = 1.0f;
    ClearVector(Scale);
    ClearVector(Rot);
    sceVu0CopyVector(Pos, POS[0]);
    INnum = IN;
    OUTnum = OUT;
    End = new float[INnum][4];
    rndRange = 0.5f;
    for (no = 0; no < INnum; no++) {
        sceVu0UnitMatrix(mat);
        ClearVector(End[no]);
        sceVu0RotMatrixZ(mat, mat, ccRandF(3.14f));
        End[no][1] = range * (1.0f - rndRange) + ccRandF(range * rndRange);
        End[no][1] = fabs(End[no][1]);
        sceVu0ApplyMatrix(End[no], mat, End[no]);
    }
    Start = new float[INnum][4];
    Pos2 = new float[INnum][4];
    Pos3 = new float[INnum][4];
    Xrot = -2.5525441f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, Xrot);
    for (no = 0; no < INnum; no++) {
        ClearVector(Start[no]);
        ClearVector(Pos2[no]);
        ClearVector(Pos3[no]);
        Start[no][1] = -500.0f;
        Pos2[no][1] = -500.0f;
        Pos3[no][1] = -500.0f;
        sceVu0ApplyMatrix(Start[no], mat, Start[no]);
        sceVu0ApplyMatrix(Pos2[no], mat, Pos2[no]);
        sceVu0ApplyMatrix(Pos3[no], mat, Pos3[no]);
        sceVu0AddVector(Pos3[no], End[no], Pos3[no]);
        sceVu0AddVector(Pos2[no], Pos3[no], Pos2[no]);
        sceVu0AddVector(Pos2[no], Pos3[no], Pos2[no]);
        sceVu0AddVector(Start[no], Pos2[no], Start[no]);
    }
    t = new float[INnum];
    Time = new float[INnum];
    for (no = 0; no < INnum; no++) {
        t[no] = ccRandF(0.03f);
        t[no] = 0.03f + fabs(t[no]);
        Time[no] = 0.0f;
    }
    Effccsc = ccStream::GetCCSAdrs("particle");
    EffAnm = new ccAnm[INnum];
    for (no = 0; no < INnum; no++) {
        EffAnm[no].SetAnm(Effccsc, "ANM_x300", 0);
    }
    m_bEnabled = 1;
    QuakeVector[0] = 30.0f;
    QuakeVector[1] = 40.0f;
    QuakeVector[2] = 50.0f;
    NowPos = new float[INnum][4];
    for (no = 0; no < INnum; no++) {
        Pgptemp[no] = 0;
        Pgptemp2[no] = 0;
        Pgptemp3[no] = 0;
    }
    for (no = 0; no < INnum; no++) {
        Pgptemp2[no] = new ccParticleGenerator(&MissileSmokeGenerator[6], &MissileSmokeForceField[5], 0, 0, 0);
        Pgptemp2[no]->syncPosType = 0;
        Pgptemp2[no]->syncPos = NowPos[no];
        if (Pgptemp2[no]) {
            Pgptemp2[no]->distSW = 0;
        }
        startParticleGenerator(Pgptemp2[no]);
        Pgptemp[no] = new ccParticleGenerator(&MissileSmokeGenerator[7], &MissileSmokeForceField[6], 0, 0, 0);
        Pgptemp[no]->syncPosType = 0;
        Pgptemp[no]->syncPos = NowPos[no];
        if (Pgptemp[no]) {
            Pgptemp[no]->distSW = 0;
        }
        startParticleGenerator(Pgptemp[no]);
    }
    EnyFlg = new unsigned char[INnum];
    Enyint = new int[INnum];
    for (no = 0; no < INnum; no++) {
        EnyFlg[no] = 0;
        Enyint[no] = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__25ccBossEffMeteoriteMissileFPA4_ffiiPFPf_iP9ccBossCam);
#endif

#ifdef NON_MATCHING
void ccBossEffMeteoriteMissile::Draw()
{
    sceVu0FVECTOR PosP;
    sceVu0FVECTOR TPosP;
    sceVu0FVECTOR tempRot;
    sceVu0FVECTOR Tscale;
    int no;
    float Spoint;
    float Tpoint;
    ccParticleGenerator* gp;
    ccParticleGenerator* killgp;
    ccParticleGenerator* killgp2;
    ccParticleGenerator* killgp3;
    sceVu0FVECTOR rot;
    int v;
    sceVu0FVECTOR dmy;

    ClearVector(PosP);
    ClearVector(TPosP);
    ClearVector(tempRot);
    ClearVector(Tscale);
    Tscale[0] = 3.0f;
    Tscale[1] = 3.0f;
    Tscale[2] = 3.0f;
    for (no = 0; no < INnum; no++) {
        if (!EnyFlg[no]) {
            Spline(NowPos[no], Start[no], Pos2[no], Pos3[no], End[no], Time[no]);
            sceVu0AddVector(NowPos[no], Pos, NowPos[no]);
            EffAnm[no].localtp = 0.5f;
            EffAnm[no].SetMatrix_PosRotXYZScale(NowPos[no], tempRot, Tscale);
            EffAnm[no].Draw();
        }
        if (Time[no] > 0.984 && !EnyFlg[no]) {
            ClearVector(rot);
            cameraGetRot(rot, 2);
            v = 75;
            killgp = Pgptemp[no];
            killgp->ParticleDelete();
            killgp2 = Pgptemp2[no];
            killgp2->ParticleDelete();
            EnyFlg[no] = 1;
            ccSeOn3DNote(35, Pos, 60);
            if (no == 0) {
                gp = new ccParticleGenerator(&BurstSmokeGenerator[8], &BurstSmokeForceField[11], &BurstSmokeForceField[12], &BurstSmokeForceField[13], 0);
                sceVu0CopyVector(gp->pos, Pos);
                if (gp) {
                    gp->distSW = 0;
                }
                startParticleGenerator(gp);
                gp = new ccParticleGenerator(&BurstSmokeGenerator[9], &BurstSmokeForceField[11], &BurstSmokeForceField[12], &BurstSmokeForceField[14], 0);
                sceVu0CopyVector(gp->pos, Pos);
                if (gp) {
                    gp->distSW = 0;
                }
                startParticleGenerator(gp);
                ClearVector(dmy);
                dmy[2] = 120.0f;
                gp = new ccParticleGenerator(&BurstSmokeGenerator[11], &BurstSmokeForceField[17], &BurstSmokeForceField[12], &BurstSmokeForceField[16], 0);
                sceVu0AddVector(dmy, dmy, Pos);
                sceVu0CopyVector(gp->pos, dmy);
                if (gp) {
                    gp->distSW = 0;
                }
                startParticleGenerator(gp);
                rot[2] -= 3.1415927f;
                rot[0] = 0.0f;
                rot[1] = 0.0f;
                if (rot[2] > 3.1415927f) {
                    rot[2] -= 6.2831855f;
                }
                if (rot[2] < -3.1415927f) {
                    rot[2] += 6.2831855f;
                }
                effSmokeRock(NowPos[no], rot, v, 0, 20, -1);
            }
        }
        if (EnyFlg[no]) {
            Enyint[no]++;
            if (bossCam && Enyint[no] < 60) {
                bossCam->QuakeCam(QuakeVector);
            }
        }
        if (no == 0 && (Enyint[no] == 20 || Enyint[no] == 60)) {
            if (m_cbFunc) {
                m_cbFunc(Pos);
            }
        }
        Time[no] += t[no];
    }
    for (no = 0; no < INnum; no++) {
        if (EnyFlg[no] != 1) {
            break;
        }
        if (Enyint[no] < 90) {
            break;
        }
    }
    if (no >= INnum) {
        m_bEnabled = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__25ccBossEffMeteoriteMissileFv);
#endif

void ccBossEffMeteoriteMissile::Spline(float* Pos, float* Vec1, float* Vec2, float* Vec3, float* Vec4, float t)
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T;
    T = 1.0f - t;
    b1 = T * (T * T);
    b2 = t * (3.0f * T * T);
    b3 = t * (3.0f * T * t);
    b4 = t * (t * t);
    Pos[0] = Vec1[0] * b1 + Vec2[0] * b2 + Vec3[0] * b3 + Vec4[0] * b4;
    Pos[1] = Vec1[1] * b1 + Vec2[1] * b2 + Vec3[1] * b3 + Vec4[1] * b4;
    Pos[2] = Vec1[2] * b1 + Vec2[2] * b2 + Vec3[2] * b3 + Vec4[2] * b4;
    Pos[3] = 1.0f;
}

ccBossEffThunderbolt::~ccBossEffThunderbolt()
{
    delete EffCmp;
    delete[] BreakPoint;
    delete[] Spot;
}


#ifdef NON_MATCHING
ccBossEffThunderbolt::ccBossEffThunderbolt(float* vec, int SetTime, int Ran, short num, ThunderData* dat)
{
    char* CLUT;
    char* CLUTSTR;
    char* CmpStr;
    char* PlaStr;
    ccClutChunk* tempChunk;
    ccClutChunk* old;

    Num = num;
    Time = SetTime;
    BottomRange = Ran;
    EndFlg = 0;
    if (dat) {
        DefaultScale = dat->DefaultScale;
        RandScale = dat->RandScale;
        DefaultAngle = dat->DefaultAngle;
        RandAngle = dat->RandAngle;
        Thunder_Mode = dat->Mode;
        flg = dat->EFF_SW;
        flg2 = dat->EFF_SW;
        sceVu0CopyVector(RndPoint, dat->RndPoint);
    }
    else {
        flg = 1;
        flg2 = 1;
        DefaultScale = 1;
        RandScale = 10;
        DefaultAngle = 0.0f;
        RandAngle = 3.1415927f;
        Thunder_Mode = 1;
        RndPoint[0] = 100.0f;
        RndPoint[1] = 100.0f;
        RndPoint[2] = 100.0f;
        RndPoint[3] = 1.0f;
        DefaultData.DefaultScale = DefaultScale;
        DefaultData.RandScale = RandScale;
        DefaultData.DefaultAngle = DefaultAngle;
        DefaultData.RandAngle = RandAngle;
        DefaultData.Mode = Thunder_Mode;
        DefaultData.EFF_SW = flg;
        ClearVector(DefaultData.OffSet);
        sceVu0CopyVector(DefaultData.RndPoint, RndPoint);
    }
    sceVu0CopyVector(CenterPos, vec);
    CLUT = "CLT_x012";
    switch (Thunder_Mode) {
    case 0:
        CLUTSTR = CLUT;
        break;
    case 1:
        CLUTSTR = "CLT_x012c1";
        break;
    default:
        CLUTSTR = CLUT;
        break;
    }
    Effccsc = ccStream::GetCCSAdrs("particle");
    CmpStr = "CMP_x012";
    EffCmp = new ccClump(Effccsc, CmpStr);
    EffCmp->Duplicate(0x2000);
    tempChunk = static_cast<ccClutChunk*>(Effccsc->GetChunkAdrsF(CLUTSTR, 0));
    old = static_cast<ccClutChunk*>(Effccsc->GetChunkAdrsF(CLUT, 0));
    EffCmp->ChangeClut(tempChunk, old);
    BreakPoint = new short[Num];
    SetBreakPoint();
    UnitPoint();
    m_bEnabled = 1;
    hoge = 0;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__20ccBossEffThunderboltFPfiisP11ThunderData);
#endif

void ccBossEffThunderbolt::UnitPoint()
{
    int i;
    float B;
    sceVu0FMATRIX mat;

    B = BottomRange / 10;
    Spot = new sceVu0FVECTOR[Num];
    for (i = 0; i < Num; i++) {
        sceVu0UnitMatrix(mat);
        ClearVector(Spot[i]);
        sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
        Spot[i][1] = BottomRange - ccRandF(B);
        sceVu0ApplyMatrix(Spot[i], mat, Spot[i]);
        sceVu0AddVector(Spot[i], CenterPos, Spot[i]);
    }
}

void ccBossEffThunderbolt::SetBreakPoint()
{
    int i;

    for (i = 0; i < Num; i++) {
        BreakPoint[i] = abs(ccRand() % 8) + 10;
    }
}

void ccBossEffThunderbolt::Draw()
{
    int tempBre;
    int i;
    sceVu0FVECTOR temp;
    sceVu0FVECTOR tempSpot;
    sceVu0FVECTOR tempSpotNew;
    sceVu0FVECTOR NewPos;
    sceVu0FVECTOR VecScale;
    sceVu0FVECTOR VecRot;
    float ModelRange;
    float range;
    float XRot;
    float YRot;
    float ZRot;
    float Rot;
    sceVu0FMATRIX NextMat;
    sceVu0FMATRIX Mat;
    sceVu0FMATRIX ModelMat;
    sceVu0FMATRIX TestMat;
    int scale;

    if (flg) {
        ccParticleGenerator* gp;
        MissileSmokeGenerator[8].gLife = Time;
        if (BottomRange + 100 < 350) {
            MissileSmokeGenerator[8].gRadius = 350.0f;
        }
        else {
            MissileSmokeGenerator[8].gRadius = BottomRange + 100;
        }
        gp = new ccParticleGenerator(&MissileSmokeGenerator[8], &MissileSmokeForceField[9], 0, 0, 0);
        sceVu0AddVector(CenterPos, CenterPos, DefaultData.OffSet);
        sceVu0CopyVector(gp->pos, CenterPos);
        if (gp) {
            gp->distSW = 0;
        }
        startParticleGenerator(gp);
        flg = 0;
    }
    for (i = 0; i < Num; i++) {
        ClearVector(tempSpotNew);
        ClearVector(temp);
        ClearVector(NewPos);
        ClearVector(VecScale);
        ClearVector(VecRot);
        sceVu0UnitMatrix(Mat);
        sceVu0UnitMatrix(NextMat);
        sceVu0UnitMatrix(TestMat);
        ModelRange = 200.0f;
        range = 0.0011111111f * ModelRange;
        scale = DefaultScale + abs(ccRand() % RandScale);
        YRot = ccRandF(3.1415927f);
        ZRot = ccRandF(3.1415927f);
        Mat[0][0] = scale;
        Mat[1][1] = range;
        Mat[2][2] = scale;
        NewPos[1] = ModelRange;
        Rot = ccRandF(3.1415927f);
        XRot = DefaultAngle + fabs(ccRandF(RandAngle));
        sceVu0RotMatrixX(Mat, Mat, XRot);
        sceVu0RotMatrixZ(Mat, Mat, Rot);
        sceVu0RotMatrixX(TestMat, TestMat, XRot);
        sceVu0RotMatrixZ(TestMat, TestMat, Rot);
        sceVu0CopyVector(tempSpot, Spot[i]);
        tempSpot[0] += ccRandF(RndPoint[0]);
        tempSpot[1] += ccRandF(RndPoint[1]);
        tempSpot[2] += ccRandF(RndPoint[2]);
        sceVu0TransMatrix(ModelMat, Mat, tempSpot);
        sceVu0ApplyMatrix(tempSpotNew, TestMat, NewPos);
        sceVu0AddVector(tempSpotNew, tempSpotNew, tempSpot);
        SetFrameMatrix(EffCmp, ModelMat);
        EffCmp->Draw();
        for (tempBre = 0; tempBre < BreakPoint[i]; tempBre++) {
            sceVu0UnitMatrix(Mat);
            sceVu0UnitMatrix(NextMat);
            sceVu0UnitMatrix(TestMat);
            ClearVector(NewPos);
            Mat[0][0] = scale;
            Mat[1][1] = range;
            Mat[2][2] = scale;
            NewPos[1] = ModelRange;
            Rot = ccRandF(3.1415927f);
            XRot = DefaultAngle + fabs(ccRandF(RandAngle));
            sceVu0RotMatrixX(Mat, Mat, XRot);
            sceVu0RotMatrixZ(Mat, Mat, Rot);
            sceVu0RotMatrixX(TestMat, TestMat, XRot);
            sceVu0RotMatrixZ(TestMat, TestMat, Rot);
            sceVu0CopyVector(tempSpot, tempSpotNew);
            sceVu0TransMatrix(ModelMat, Mat, tempSpot);
            sceVu0ApplyMatrix(tempSpotNew, TestMat, NewPos);
            sceVu0AddVector(tempSpotNew, tempSpotNew, tempSpot);
            SetFrameMatrix(EffCmp, ModelMat);
            EffCmp->Draw();
        }
    }
    if (hoge++ == Time) {
        m_bEnabled = 0;
        EndFlg = 1;
        if (flg2) {
            ccParticleGenerator* gp2;
            gp2 = new ccParticleGenerator(&BurstSmokeGenerator[10], &BurstSmokeForceField[15], 0, 0, 0);
            if (gp2) {
                gp2->distSW = 0;
            }
            sceVu0CopyVector(gp2->pos, CenterPos);
            startParticleGenerator(gp2);
        }
    }
}

#ifdef NON_MATCHING
ccBossEffLight::ccBossEffLight(float* vec, int setmode, int settime, int setdelay)
{
    sceVu0FVECTOR amb = { 0.4f, 0.4f, 0.4f, 2.0f };
    sceVu0FMATRIX Matrix;
    sceVu0FMATRIX tempMatrix;

    sceVu0CopyVector(Vec, vec);
    Time = settime;
    Delay = setdelay;
    Mode = setmode;
    count = 0;
    count2 = 0;
    EnyFlg = 0;
    Enyint = 0;
    Enyfloat = 0.0f;
    light = 0;
    light2 = 0;
    light3 = 0;
    light = new ccOmniLight;
    ClearVector(Lpos);
    ClearVector(Lrot);
    Lpos[0] = 0.0f;
    Lpos[1] = 200.0f;
    Lpos[2] = 200.0f;
    switch (Mode) {
    case 0:
        Lpos[2] += 100.0f;
        break;
    case 1:
    case 2:
        break;
    }
    sceVu0UnitMatrix(tempMatrix);
    sceVu0UnitMatrix(Matrix);
    sceVu0ApplyMatrix(Pos, Matrix, Lpos);
    sceVu0AddVector(Pos, Pos, Vec);
    Lrot[0] = 3.1415927f;
    {
        ccOmniLight* l = light;
        sceVu0UnitMatrix(l->matrix);
        sceVu0TransMatrix(l->matrix, l->matrix, Pos);
        l->matCalcSW = 1;
    }
    ccSetColor(light->color, 1, 1.0f);
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__14ccBossEffLightFPfiii);
#endif

#ifdef NON_MATCHING
ccBossEffLight::~ccBossEffLight()
{
    cc3d->lightGrp.DelGrp(light);
    delete light;
    if (light2) {
        cc3d->lightGrp.DelGrp(light2);
        delete light2;
    }
    if (light3) {
        cc3d->lightGrp.DelGrp(light3);
        delete light3;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __dt__14ccBossEffLightFv);
#endif

#ifdef NON_MATCHING
void ccBossEffLight::Draw()
{
    float color;
    sceVu0FMATRIX Matrix;
    sceVu0FMATRIX tempMatrix;
    sceVu0FVECTOR tempVec;

    if (Delay > 0) {
        Delay--;
    }
    else {
        if (Delay == 0) {
            Delay = -1;
            cc3d->lightGrp.AddGrp(light);
            if (light2) {
                cc3d->lightGrp.AddGrp(light2);
            }
            if (light3) {
                cc3d->lightGrp.AddGrp(light3);
            }
        }
        Time--;
        sceVu0UnitMatrix(tempMatrix);
        sceVu0UnitMatrix(Matrix);
        ClearVector(CamRot);
        ClearVector(tempVec);
        switch (Mode) {
        case 0:
            cameraGetRot(CamRot, camID);
            Enyfloat = CamRot[2];
            count2++;
            if (CamRot[2] > 3.1415927f) {
                CamRot[2] -= 6.2831855f;
            }
            if (CamRot[2] < -3.1415927f) {
                CamRot[2] += 6.2831855f;
            }
            if (Enyfloat > 3.1415927f) {
                Enyfloat -= 6.2831855f;
            }
            if (Enyfloat < -3.1415927f) {
                Enyfloat += 6.2831855f;
            }
            sceVu0RotMatrixX(Matrix, Matrix, -1.5707964f);
            sceVu0RotMatrixZ(Matrix, Matrix, Enyfloat);
            sceVu0ApplyMatrix(Pos, Matrix, Lpos);
            sceVu0AddVector(Pos, Pos, Vec);
            if (count >= 250) {
                EnyFlg = 1;
            }
            if (!EnyFlg) {
                count += 10;
            }
            else {
                count -= 10;
            }
            if (EnyFlg == 1) {
                if (Enyint < 15) {
                    Enyint++;
                    count = 255;
                }
            }
            // Retail uses a comparison when forming the green and blue channels.
            color = ((count >= 2) & 255) | ((count << 16) | (((count >= 2) & 255) << 8));
            light->SetColor(color, 1.0f);
            {
                ccOmniLight* l = light;
                sceVu0UnitMatrix(l->matrix);
                sceVu0TransMatrix(l->matrix, l->matrix, Pos);
                l->matCalcSW = 1;
            }
            break;
        case 1:
            cameraGetRot(CamRot, camID);
            CamRot[2] = CamRot[2];
            if (CamRot[2] > 3.1415927f) {
                CamRot[2] -= 6.2831855f;
            }
            if (CamRot[2] < -3.1415927f) {
                CamRot[2] += 6.2831855f;
            }
            sceVu0RotMatrixX(Matrix, tempMatrix, ccRandF(0.5f));
            sceVu0RotMatrixZ(Matrix, tempMatrix, CamRot[2]);
            count++;
            sceVu0ApplyMatrix(Pos, Matrix, Lpos);
            sceVu0AddVector(Pos, Pos, Vec);
            if (count % 3 == 0) {
                light->SetColor(0x555555, 1.0f);
                {
                    ccOmniLight* l = light;
                    sceVu0UnitMatrix(l->matrix);
                    sceVu0TransMatrix(l->matrix, l->matrix, Pos);
                    l->matCalcSW = 1;
                }
            }
            else {
                light->SetColor(0xFFAB44, 1.0f);
            }
            break;
        case 2:
            cameraGetRot(CamRot, camID);
            CamRot[2] = CamRot[2];
            count2++;
            if (count2 >= 15) {
                Enyfloat -= 0.6f;
                count2 = 15;
            }
            else {
                Enyfloat = CamRot[2];
            }
            if (CamRot[2] > 3.1415927f) {
                CamRot[2] -= 6.2831855f;
            }
            if (CamRot[2] < -3.1415927f) {
                CamRot[2] += 6.2831855f;
            }
            if (Enyfloat > 3.1415927f) {
                Enyfloat -= 6.2831855f;
            }
            if (Enyfloat < -3.1415927f) {
                Enyfloat += 6.2831855f;
            }
            sceVu0RotMatrixX(Matrix, Matrix, -1.5393804f);
            sceVu0RotMatrixZ(Matrix, Matrix, Enyfloat);
            sceVu0ApplyMatrix(Pos, Matrix, Lpos);
            sceVu0ApplyMatrix(tempVec, tempMatrix, Lpos);
            sceVu0AddVector(Pos, Pos, Vec);
            sceVu0AddVector(tempVec, tempVec, Vec);
            if (count >= 250) {
                EnyFlg = 1;
            }
            if (!EnyFlg) {
                count += 10;
            }
            else {
                count -= 10;
            }
            if (EnyFlg == 1) {
                if (Enyint < 15) {
                    Enyint++;
                    count = 255;
                }
            }
            color = count;
            light->SetColor(color, 1.0f);
            {
                ccOmniLight* l = light;
                sceVu0UnitMatrix(l->matrix);
                sceVu0TransMatrix(l->matrix, l->matrix, Pos);
                l->matCalcSW = 1;
            }
            break;
        }
    }
    if (Time < 0) {
        m_bEnabled = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__14ccBossEffLightFv);
#endif

ccBossEffMagicalBall::~ccBossEffMagicalBall()
{
    if (EffAnm) {
        delete EffAnm;
    }
    if (PlaEff) {
        delete PlaEff;
    }
    if (EffCmp) {
        delete EffCmp;
    }
    delete[] SBpoint1;
    delete[] SBpoint2;
    delete[] SBpoint3;
    delete[] SetT;
    delete[] TempT;
    delete[] RndSBpoint1;
    delete[] RndSBpoint2;
    delete[] RndSBpoint3;
    delete[] PlaPos;
    delete[] PlaPos2;
    delete[] Plasma_gp;
    delete[] Plasma_gp2;
    delete[] time;
    delete[] Mode;
}


#ifdef NON_MATCHING
void ccBossEffMagicalBall::InitData(float ran, float* Setpos, ccBossBlur* pblur, int (*func)(float*, int))
{
    char* AnmStr = "ANM_ex31exp3";
    char* CmpStr;
    char* PlaStr = "EFF_x007";
    char* ClutStr = "CLT_x007c1";
    int n;

    EffCmp = 0;
    EffAnm = 0;
    PlaEff = 0;
    m_cbFunc = 0;
    blur = 0;
    if (func) {
        m_cbFunc = func;
    }
    if (pblur) {
        blur = pblur;
    }
    Effccsc = ccStream::GetCCSAdrs("xeffect");
    EffAnm = new ccAnm;
    EffAnm->SetAnm(Effccsc, AnmStr, 0);
    EffAnm->AnimateForward();
    Effccsc = ccStream::GetCCSAdrs("particle");
    PlaEff = new ccEff(Effccsc, PlaStr, 1);
    PlaEff->tex.clutChunk = static_cast<ccClutChunk*>(Effccsc->GetChunkAdrsF(ClutStr, 0));
    PlaEff->scaleX = 1.5f;
    PlaEff->scaleY = 1.5f;
    EffMode = 1;
    NUM = 7;
    Count = 0;
    CFLG = 1;
    Transparency = 0.5f;
    ScalePoint = 0.0f;
    Delay = 0;
    MaxScale = ran;
    color = 0xF0F28;
    sceVu0CopyVector(Pos, Setpos);
    ClearVector(Scale);
    ClearVector(Rot);
    SBpoint1 = new float[NUM][4];
    SBpoint2 = new float[NUM][4];
    SBpoint3 = new float[NUM][4];
    RndSBpoint1 = new float[NUM][4];
    RndSBpoint2 = new float[NUM][4];
    RndSBpoint3 = new float[NUM][4];
    PlaPos = new float[NUM][4];
    PlaPos2 = new float[NUM][4];
    Plasma_gp = new ccParticleGenerator*[NUM];
    Plasma_gp2 = new ccParticleGenerator*[NUM];
    SetT = new float[NUM];
    TempT = new float[NUM];
    SetSpPoint();
    time = new float[NUM];
    Mode = new int[NUM];
    for (n = 0; n < NUM; n++) {
        time[n] = -fabs(ccRandF(2.0f));
        Mode[n] = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", InitData__20ccBossEffMagicalBallFfPfP10ccBossBlurPFPfi_i);
#endif

#ifdef NON_MATCHING
void ccBossEffMagicalBall::Draw()
{
    switch (EffMode) {
    case 1:
        if (EffCmp) {
            EffCmp->SetMatrix_PosRotXYZScale(Pos, Rot, Scale);
            EffCmp->SetTransparency(Transparency);
        }
        if (EffAnm) {
            EffAnm->SetMatrix_PosRotXYZScale(Pos, Rot, Scale);
            EffAnm->localtp = Transparency;
        }
        if (ScalePoint == 0.0f) {
            ccSeOnNote(60, 32);
            ccSeOnNote(56, 60);
        }
        ScalePoint += 1.5f;
        Scale[0] = ScalePoint;
        Scale[1] = ScalePoint;
        Scale[2] = ScalePoint;
        if (ScalePoint > MaxScale) {
            int n;
            ccParticleGenerator* gp;

            EffMode++;
            Delay = 0;
            MissileSmokeGenerator[12].gLife = 150;
            MissileSmokeGenerator[10].gLife = 120;
            gp = new ccParticleGenerator(&MissileSmokeGenerator[12], &MissileSmokeForceField[13], &MissileSmokeForceField[22], 0, 0);
            sceVu0CopyVector(gp->pos, Pos);
            gp->distSW = 0;
            startParticleGenerator(gp);
            gp = new ccParticleGenerator(&MissileSmokeGenerator[12], &MissileSmokeForceField[13], &MissileSmokeForceField[23], 0, 0);
            sceVu0CopyVector(gp->pos, Pos);
            gp->distSW = 0;
            startParticleGenerator(gp);
            for (n = 0; n < NUM; n++) {
                Plasma_gp[n] = new ccParticleGenerator(&MissileSmokeGenerator[10], &MissileSmokeForceField[11], 0, 0, 0);
                Plasma_gp[n]->syncPosType = 0;
                Plasma_gp[n]->syncPos = PlaPos[n];
                Plasma_gp[n]->distSW = 0;
                startParticleGenerator(Plasma_gp[n]);
                Plasma_gp2[n] = new ccParticleGenerator(&MissileSmokeGenerator[10], &MissileSmokeForceField[11], 0, 0, 0);
                Plasma_gp2[n]->syncPosType = 0;
                Plasma_gp2[n]->syncPos = PlaPos2[n];
                Plasma_gp2[n]->distSW = 0;
                startParticleGenerator(Plasma_gp2[n]);
            }
        }
        break;
    case 2:
        Delay++;
        if (Delay < 120) {
            if (Delay % 6 == 0) {
                ccSeOnNote(229, 60);
            }
            DrawPlasma();
        }
        if (Delay == 120) {
            ccParticleGenerator* gp;

            gp = new ccParticleGenerator(&MissileSmokeGenerator[14], &MissileSmokeForceField[14], &MissileSmokeForceField[22], 0, 0);
            sceVu0CopyVector(gp->pos, Pos);
            gp->distSW = 0;
            startParticleGenerator(gp);
        }
        if (Delay == 150) {
            EffMode++;
            Delay = 0;
            BlurDelay = 80;
        }
        break;
    case 3:
        if (Delay++ == BlurDelay) {
            if (blur) {
                blur->m_abgr = 0x30808080;
                blur->m_scale = 1.0f;
            }
            if (m_cbFunc) {
                m_cbFunc(Pos, 2);
            }
            m_bEnabled = 0;
        }
        if (Delay >= 21) {
            float trans = EffAnm->localtp - 0.05f;
            if (trans < 0.0f) {
                trans = 0.0f;
            }
            EffAnm->localtp = trans;
            if (blur) {
                DePoint = BlurDelay - Delay;
                if (DePoint >= 21) {
                    blur->m_scale = 1.0f + 0.001f * DePoint;
                }
                else {
                    ABGR += 0xFE000000;
                    blur->m_abgr = ABGR;
                }
            }
        }
        if (Delay == 35) {
            ccSeOnNote(35, 60);
        }
        if (Delay == 30) {
            if (m_cbFunc) {
                m_cbFunc(Pos, 1);
            }
            ccSeOnNote(40, 60);
        }
        if (Delay == 30) {
            ccSeOnNote(39, 60);
        }
        if (Delay == 20) {
            ccParticleGenerator* gp;

            ccSeOn(8);
            ccSeOnNote(39, 60);
            if (m_cbFunc) {
                m_cbFunc(Pos, 3);
            }
            if (blur) {
                blur->m_scale = 1.06f;
                ABGR = 0x60808080;
                blur->m_abgr = ABGR;
            }
            scFadeDef->EntryFlash(5, 0x50FFFFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            gp = new ccParticleGenerator(&MissileSmokeGenerator[15], &MissileSmokeForceField[15], &MissileSmokeForceField[22], 0, 0);
            sceVu0CopyVector(gp->pos, Pos);
            gp->distSW = 0;
            startParticleGenerator(gp);
            gp = new ccParticleGenerator(&MissileSmokeGenerator[15], &MissileSmokeForceField[15], &MissileSmokeForceField[23], 0, 0);
            sceVu0CopyVector(gp->pos, Pos);
            gp->distSW = 0;
            startParticleGenerator(gp);
            gp = new ccParticleGenerator(&MissileSmokeGenerator[16], &MissileSmokeForceField[15], 0, 0, 0);
            sceVu0CopyVector(gp->pos, Pos);
            gp->distSW = 0;
            startParticleGenerator(gp);
        }
        break;
    }
    if (EffAnm) {
        EffAnm->Draw();
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__20ccBossEffMagicalBallFv);
#endif

void ccBossEffMagicalBall::DrawPlasma()
{
    int n;
    int c;
    sceVu0FVECTOR PlPos;
    sceVu0FVECTOR SubScale;
    sceVu0FVECTOR Dammy;
    sceVu0FVECTOR PlPos2;
    sceVu0FMATRIX Mat;
    sceVu0FMATRIX Mat2;
    int nrot;

    SubScale[0] = 2.0f;
    SubScale[1] = 2.0f;
    SubScale[2] = 1.0f;
    ClearVector(Dammy);
    sceVu0UnitMatrix(Mat);
    for (n = 0; n < NUM; n++) {
        if (time[n] >= 0.0f) {
            if (time[n] > 1.0f) {
                time[n] = 0.0f;
                Mode[n]++;
            }
            // Retail retains the previous spline position in states without a spline call.
            switch (Mode[n]) {
            case 1:
                Spline(PlPos, SBpoint3[n], SBpoint3[n], SBpoint2[n], SBpoint1[n], time[n]);
                break;
            case 2:
                Spline(PlPos, SBpoint3[n], SBpoint2[n], SBpoint1[n], Dammy, time[n]);
                break;
            case 3:
                Spline(PlPos, SBpoint2[n], SBpoint1[n], Dammy, Dammy, time[n]);
                break;
            case 4:
                if (n != 0 && n % 3 == 0) {
                    if (m_cbFunc) {
                        m_cbFunc(Pos, 0);
                    }
                }
                Mode[n] = 0;
                SBpoint1[n][3] = 1.0f;
                SBpoint2[n][3] = 1.0f;
                SBpoint3[n][3] = 1.0f;
                SetT[n] -= TempT[n];
                break;
            }
            if (SetT[n] < 0.0f) {
                SetT[n] = 1.0f;
            }
            sceVu0CopyVector(PlPos2, PlPos);
            sceVu0UnitMatrix(Mat);
            sceVu0RotMatrixX(Mat, Mat, Rot[0]);
            sceVu0RotMatrixY(Mat, Mat, Rot[1]);
            sceVu0RotMatrixZ(Mat, Mat, Rot[2]);
            sceVu0RotMatrixX(Mat2, Mat, -3.1415927f);
            sceVu0ApplyMatrix(PlPos, Mat, PlPos);
            sceVu0ApplyMatrix(PlPos2, Mat2, PlPos2);
            sceVu0AddVector(PlaPos[n], Pos, PlPos);
            sceVu0AddVector(PlaPos2[n], Pos, PlPos2);
        }
        time[n] += 0.2f;
    }
    Count++;
    if (Count % 30 == 0) {
        CFLG = -CFLG;
    }
    for (nrot = 0; nrot < 3; nrot++) {
        Rot[nrot] += 0.03f;
        if (Rot[nrot] > 3.1415927f) {
            Rot[nrot] -= 6.2831855f;
        }
        if (Rot[nrot] < -3.1415927f) {
            Rot[nrot] += 6.2831855f;
        }
    }
}

void ccBossEffMagicalBall::SetSpPoint()
{
    int n;
    sceVu0FMATRIX Mat;

    for (n = 0; n < NUM; n++) {
        ClearVector(SBpoint1[n]);
        ClearVector(SBpoint2[n]);
        ClearVector(SBpoint3[n]);
        ClearVector(RndSBpoint1[n]);
        ClearVector(RndSBpoint2[n]);
        ClearVector(RndSBpoint3[n]);
        sceVu0UnitMatrix(Mat);
        sceVu0RotMatrixX(Mat, Mat, ccRandF(3.1415927f));
        sceVu0RotMatrixY(Mat, Mat, ccRandF(3.1415927f));
        SBpoint1[n][0] = 150.0 + fabs(ccRandF(100.0f));
        SBpoint1[n][1] = -fabs(ccRandF(100.0f)) - 350.0;
        SBpoint1[n][2] = 150.0 + fabs(ccRandF(100.0f));
        sceVu0ApplyMatrix(SBpoint1[n], Mat, SBpoint1[n]);
        SBpoint2[n][0] = 150.0 + fabs(ccRandF(100.0f));
        SBpoint2[n][1] = -fabs(ccRandF(100.0f)) - 750.0;
        SBpoint2[n][2] = 150.0 + fabs(ccRandF(100.0f));
        sceVu0ApplyMatrix(SBpoint2[n], Mat, SBpoint2[n]);
        SBpoint3[n][0] = ccRandF(100.0f);
        SBpoint3[n][1] = -17.5 * MaxScale;
        SBpoint3[n][2] = ccRandF(100.0f);
        sceVu0ApplyMatrix(SBpoint3[n], Mat, SBpoint3[n]);
        RndSBpoint1[n][0] = ccRandF(10.0f);
        RndSBpoint1[n][1] = ccRandF(10.0f);
        RndSBpoint1[n][2] = ccRandF(15.0f);
        RndSBpoint2[n][0] = ccRandF(10.0f);
        RndSBpoint2[n][1] = ccRandF(5.0f);
        RndSBpoint2[n][2] = ccRandF(5.0f);
        RndSBpoint3[n][0] = ccRandF(5.0f);
        RndSBpoint3[n][1] = ccRandF(10.0f);
        RndSBpoint3[n][2] = ccRandF(8.0f);
        SetT[n] = 1.0f;
        TempT[n] = fabs(ccRandF(0.1f));
    }
}

void ccBossEffMagicalBall::Spline(float* pos, float* p1, float* p2, float* p3, float* p4, float time)
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T3;
    float T2;

    T2 = time * time;
    T3 = time * T2;
    b1 = -0.5f * T3 + T2 - 0.5f * time;
    b2 = 1.0f + (1.5f * T3 + -2.5f * T2);
    b3 = 0.5f * time + (-1.5f * T3 + 2.0f * T2);
    b4 = 0.5f * T3 - 0.5f * T2;
    pos[0] = p1[0] * b1 + p2[0] * b2 + p3[0] * b3 + p4[0] * b4;
    pos[1] = p1[1] * b1 + p2[1] * b2 + p3[1] * b3 + p4[1] * b4;
    pos[2] = p1[2] * b1 + p2[2] * b2 + p3[2] * b3 + p4[2] * b4;
    pos[3] = 1.0f;
}

void HellSpecialExpress::Clear()
{
    int i;

    HellDataSet.blur = 0;
    HellDataSet.bossCam = 0;
    HellDataSet.cbFunc = 0;
    EndCount = 0;
    SoulNum = 0;
    ccsc = 0;
    BungAnm = 0;
    BungStartFlg = 0;
    target = 0;
    ClearVector(Spoint1);
    ClearVector(Spoint2);
    ClearVector(Spoint3);
    ClearVector(Spoint4);
    ClearVector(BungPos);
    ClearVector(BungRot);
    ClearVector(BungScale);
    ClearVector(targetCamPos);
    for (i = 0; i < 5; i++) {
        DCount[i] = 0;
        time[i] = 0.0f;
        ActProccess[i] = 0;
        Sgp[i] = 0;
        Kgp[i] = 0;
        Pgp[i] = 0;
        ClearVector(Pos[i]);
    }
}

#ifdef NON_MATCHING
void HellSpecialExpress::Init(float* pos, HeDataSet* dataSet)
{
    int n;
    sceVu0FVECTOR tmpPos;
    sceVu0FVECTOR tmpRot;
    sceVu0FMATRIX tmpMat;
    float Rot;
    float REflg;
    ccClutChunk* NewClt;
    ccClutChunk* OldClt;

    sceVu0CopyVector(Spoint1, pos);
    sceVu0CopyVector(Spoint2, pos);
    sceVu0CopyVector(Spoint3, pos);
    sceVu0CopyVector(Spoint4, pos);
    cameraGetRot(tmpRot, camID);
    REflg = 1.2f;
    if (dataSet->KyviaLV == 3) {
        REflg = -2.0f;
    }
    sceVu0UnitMatrix(tmpMat);
    ClearVector(tmpPos);
    tmpPos[1] = 800.0f * REflg;
    Rot = tmpRot[2] + (3.1415927f + ccRandF(0.5f));
    if (Rot > 3.1415927f) {
        Rot -= 6.2831855f;
    }
    if (Rot < -3.1415927f) {
        Rot += 6.2831855f;
    }
    sceVu0RotMatrixZ(tmpMat, tmpMat, Rot);
    sceVu0RotMatrixX(tmpMat, tmpMat, ccRandF(0.2f));
    sceVu0ApplyMatrix(tmpPos, tmpMat, tmpPos);
    tmpPos[2] += 200.0f;
    if (dataSet->KyviaLV == 2) {
        tmpPos[2] += 300.0f;
    }
    sceVu0AddVector(Spoint3, Spoint4, tmpPos);
    sceVu0UnitMatrix(tmpMat);
    ClearVector(tmpPos);
    tmpPos[1] = 800.0f * REflg;
    Rot = tmpRot[2] + (3.1415927f + ccRandF(0.5f));
    if (Rot > 3.1415927f) {
        Rot -= 6.2831855f;
    }
    if (Rot < -3.1415927f) {
        Rot += 6.2831855f;
    }
    sceVu0RotMatrixZ(tmpMat, tmpMat, Rot);
    sceVu0RotMatrixX(tmpMat, tmpMat, ccRandF(0.2f));
    sceVu0ApplyMatrix(tmpPos, tmpMat, tmpPos);
    tmpPos[2] += 200.0f;
    if (dataSet->KyviaLV == 2) {
        tmpPos[2] += 200.0f;
    }
    sceVu0AddVector(Spoint2, Spoint3, tmpPos);
    sceVu0UnitMatrix(tmpMat);
    ClearVector(tmpPos);
    tmpPos[1] = 800.0f * REflg;
    Rot = tmpRot[2] + (3.1415927f + ccRandF(0.5f));
    if (Rot > 3.1415927f) {
        Rot -= 6.2831855f;
    }
    if (Rot < -3.1415927f) {
        Rot += 6.2831855f;
    }
    sceVu0RotMatrixZ(tmpMat, tmpMat, Rot);
    sceVu0RotMatrixX(tmpMat, tmpMat, ccRandF(0.2f));
    sceVu0ApplyMatrix(tmpPos, tmpMat, tmpPos);
    tmpPos[2] -= 200.0f;
    sceVu0AddVector(Spoint1, Spoint2, tmpPos);
    sceVu0UnitMatrix(tmpMat);
    ClearVector(tmpPos);
    tmpPos[1] = 1600.0f;
    tmpPos[2] = 100.0f + 300.0f * (1.0f - REflg);
    sceVu0RotMatrixZ(tmpMat, tmpMat, tmpRot[2]);
    sceVu0ApplyMatrix(tmpPos, tmpMat, tmpPos);
    sceVu0AddVector(targetCamPos, Spoint4, tmpPos);
    for (n = 0; n < 5; n++) {
        ActProccess[n] = 1;
    }
    EndCount = 70;
    SoulNum = 3;
    ccsc = ccStream::GetCCSAdrs("xeffect");
    BungAnm = new ccAnm;
    BungAnm->SetAnm(ccsc, "ANM_ex31lhit", 0);
    NewClt = (ccClutChunk*)ccsc->GetChunkAdrsF("CLT_exx004c1", 0);
    OldClt = (ccClutChunk*)ccsc->GetChunkAdrsF("CLT_exx004", 0);
    BungAnm->ChangeClut(NewClt, OldClt);
    sceVu0CopyVector(BungPos, Spoint4);
    BungScale[0] = BungScale[1] = BungScale[2] = 8.0f;
    for (n = 0; n < SoulNum; n++) {
        Sgp[n] = new ccParticleGenerator(&MissileSmokeGenerator[18], &MissileSmokeForceField[13], 0, 0, 0);
        Sgp[n]->syncPosType = 0;
        Sgp[n]->syncPos = Pos[n];
        Sgp[n]->distSW = 0;
        startParticleGenerator(Sgp[n]);
        Kgp[n] = new ccParticleGenerator(&MissileSmokeGenerator[19], &MissileSmokeForceField[13], 0, 0, 0);
        Kgp[n]->syncPosType = 0;
        Kgp[n]->syncPos = Pos[n];
        Kgp[n]->distSW = 0;
        startParticleGenerator(Kgp[n]);
        Pgp[n] = new ccParticleGenerator(&MissileSmokeGenerator[21], &MissileSmokeForceField[17], 0, 0, 0);
        Pgp[n]->syncPosType = 0;
        Pgp[n]->syncPos = Pos[n];
        Pgp[n]->distSW = 0;
        startParticleGenerator(Pgp[n]);
    }
    Ogp = new ccParticleGenerator(&MissileSmokeGenerator[20], &MissileSmokeForceField[16], 0, 0, 0);
    Ogp->syncPosType = 0;
    Ogp->syncPos = Pos[SoulNum - 1];
    Ogp->distSW = 0;
    startParticleGenerator(Ogp);
    m_bEnabled = 1;
    time[1] = -0.3f;
    time[2] = -0.6f;
    if (dataSet) {
        HellDataSet.blur = dataSet->blur;
        HellDataSet.bossCam = dataSet->bossCam;
        HellDataSet.cbFunc = dataSet->cbFunc;
        HellDataSet.target = dataSet->target;
        HellDataSet.KyviaLV = dataSet->KyviaLV;
    }
    HellDataSet.blur->m_abgr = 0x65808080;
    HellDataSet.blur->m_scale = 1.01f;
    HellDataSet.bossCam->SetMode(5, 0.0f, 0, 0);
    HellAct = 0;
    HellCou = 0;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Init__18HellSpecialExpressFPfP9HeDataSet);
#endif

HellSpecialExpress::~HellSpecialExpress()
{
    if (BungAnm) {
        delete BungAnm;
    }
}

int HellSpecialExpress::HellStartScene()
{
    sceVu0FVECTOR damy;

    switch (HellAct) {
    case 0: {
        ccParticleGenerator* gp;
        ClearVector(damy);
        gp = new ccParticleGenerator(&MissileSmokeGenerator[26], &MissileSmokeForceField[19], &MissileSmokeForceField[20], 0, 0);
        sceVu0CopyVector(gp->pos, Spoint1);
        gp->distSW = 0;
        startParticleGenerator(gp);
        gp = new ccParticleGenerator(&MissileSmokeGenerator[27], &MissileSmokeForceField[10], &MissileSmokeForceField[21], 0, 0);
        sceVu0CopyVector(gp->pos, Spoint1);
        gp->distSW = 0;
        startParticleGenerator(gp);
        damy[2] = 200.0f;
        Spline(Pos[0], Spoint1, Spoint1, Spoint2, Spoint3, time[0]);
        sceVu0AddVector(damy, Pos[0], damy);
        HellDataSet.bossCam->SetFreeCamPosView(targetCamPos, damy);
        HellAct++;
        break;
    }
    case 1:
        HellCou++;
        if (HellCou == 90) {
            ccParticleGenerator* gp;
            HellAct++;
            HellCou = 0;
            gp = new ccParticleGenerator(&MissileSmokeGenerator[28], 0, 0, 0, 0);
            sceVu0CopyVector(gp->pos, Spoint1);
            gp->distSW = 0;
            startParticleGenerator(gp);
        }
        break;
    case 2:
        return 1;
    default:
        return 1;
    }
    return 0;
}

#ifdef NON_MATCHING
void HellSpecialExpress::Draw()
{
    unsigned int abgr;
    float scale;
    sceVu0FVECTOR damy;

    ClearVector(damy);
    if (HellStartScene()) {
        if (!BungStartFlg) {
            int num;

            for (num = 0; num < SoulNum; num++) {
                if (time[num] >= 0.0f) {
                    if (time[num] > 1.0f) {
                        time[num] = 0.0f;
                        ActProccess[num]++;
                    }
                    switch (ActProccess[num]) {
                    case 1:
                        Spline(Pos[num], Spoint1, Spoint1, Spoint2, Spoint3, time[num]);
                        break;
                    case 2:
                        Spline(Pos[num], Spoint1, Spoint2, Spoint3, Spoint4, time[num]);
                        break;
                    case 3:
                        Spline(Pos[num], Spoint2, Spoint3, Spoint4, Spoint4, time[num]);
                        break;
                    case 4:
                        if (num == 0) {
                            ccParticleGenerator* gp;

                            ActProccess[num]++;
                            gp = new ccParticleGenerator(&MissileSmokeGenerator[22], &MissileSmokeForceField[9], 0, 0, 0);
                            sceVu0CopyVector(gp->pos, Spoint4);
                            gp->distSW = 0;
                            startParticleGenerator(gp);
                        }
                        if (num == SoulNum - 1) {
                            abgr = HellDataSet.blur->m_abgr;
                            if (abgr >= 0x50808080) {
                                abgr -= 0x1000000;
                            }
                            HellDataSet.blur->m_abgr = abgr;
                            if (EndCount-- <= 0 && HellDataSet.blur->m_abgr <= 0x60808080U) {
                                ccParticleGenerator* gp;
                                int n;

                                BungStartFlg = 1;
                                gp = new ccParticleGenerator(&MissileSmokeGenerator[23], &MissileSmokeForceField[9], &MissileSmokeForceField[17], 0, 0);
                                sceVu0CopyVector(gp->pos, Spoint4);
                                gp->distSW = 0;
                                startParticleGenerator(gp);
                                gp = new ccParticleGenerator(&MissileSmokeGenerator[24], &MissileSmokeForceField[13], &MissileSmokeForceField[18], 0, 0);
                                sceVu0CopyVector(gp->pos, Spoint4);
                                gp->distSW = 0;
                                startParticleGenerator(gp);
                                gp = new ccParticleGenerator(&MissileSmokeGenerator[25], &MissileSmokeForceField[17], 0, 0, 0);
                                sceVu0CopyVector(gp->pos, Spoint4);
                                gp->distSW = 0;
                                startParticleGenerator(gp);
                                if (HellDataSet.cbFunc) {
                                    HellDataSet.cbFunc(HellDataSet.target);
                                }
                                if (ccCheckParticleGenerator(Ogp)) {
                                    Ogp->ParticleKill();
                                    Ogp = 0;
                                }
                                for (n = 0; n < SoulNum; n++) {
                                    if (ccCheckParticleGenerator(Sgp[n])) {
                                        Sgp[n]->ParticleKill();
                                        Sgp[n] = 0;
                                    }
                                    if (ccCheckParticleGenerator(Kgp[n])) {
                                        Kgp[n]->ParticleKill();
                                        Kgp[n] = 0;
                                    }
                                    if (ccCheckParticleGenerator(Pgp[n])) {
                                        Pgp[n]->ParticleKill();
                                        Pgp[n] = 0;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    if (num == 0) {
                        damy[2] = 200.0f;
                        sceVu0AddVector(damy, Pos[0], damy);
                        HellDataSet.bossCam->SetFreeCamPosView(targetCamPos, damy);
                    }
                }
                if (ActProccess[num] < 4) {
                    time[num] += 0.02f;
                }
            }
            return;
        }
        BungAnm->SetMatrix_PosRotXYZScale(BungPos, BungRot, BungScale);
        if (BungAnm->AnimateForward()) {
            abgr = HellDataSet.blur->m_abgr;
            scale = HellDataSet.blur->m_scale;
            if (scale >= 1.0f) {
                HellDataSet.blur->m_scale = scale - 0.001f;
            }
            if (abgr >= 0x30808080) {
                HellDataSet.blur->m_abgr = abgr - 0x1000000;
                return;
            }
            HellDataSet.blur->m_scale = 1.0f;
            m_bEnabled = 0;
            HellDataSet.bossCam->SetMode(6, 0.0f, 0, 0);
            return;
        }
        BungAnm->Draw();
        BungAnm->Draw();
        damy[0] = 20.0f;
        damy[1] = 20.0f;
        damy[2] = 40.0f;
        HellDataSet.bossCam->QuakeCam(damy);
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__18HellSpecialExpressFv);
#endif

void HellSpecialExpress::Spline(float* pos, float* p1, float* p2, float* p3, float* p4, float time)
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T3;
    float T2;

    T2 = time * time;
    T3 = time * T2;
    b1 = -0.5f * T3 + T2 - 0.5f * time;
    b2 = 1.0f + (1.5f * T3 + -2.5f * T2);
    b3 = 0.5f * time + (-1.5f * T3 + 2.0f * T2);
    b4 = 0.5f * T3 - 0.5f * T2;
    pos[0] = p1[0] * b1 + p2[0] * b2 + p3[0] * b3 + p4[0] * b4;
    pos[1] = p1[1] * b1 + p2[1] * b2 + p3[1] * b3 + p4[1] * b4;
    pos[2] = p1[2] * b1 + p2[2] * b2 + p3[2] * b3 + p4[2] * b4;
    pos[3] = 1.0f;
}

ccBossEffDead::~ccBossEffDead()
{
}

void ccBossEffDead::Draw()
{
    switch (EffStep) {
    case 1: {
        ccParticleGenerator* gp;
        EffStep++;
        gp = new ccParticleGenerator(BossDeadGenerator, BossDeadForceField, &BossDeadForceField[1], 0, 0);
        Pos[2] += 220.0f;
        gp->distSW = 0;
        sceVu0CopyVector(gp->pos, Pos);
        startParticleGenerator(gp);
        ccSeOnNote(56, 56);
        break;
    }
    case 2:
        if (EffCount++ == 35) {
            ccParticleGenerator* gp;
            EffStep++;
            gp = new ccParticleGenerator(&BossDeadGenerator[1], &BossDeadForceField[6], 0, 0, 0);
            Pos[2] += 20.0f;
            gp->distSW = 0;
            sceVu0CopyVector(gp->pos, Pos);
            startParticleGenerator(gp);
            EffCount = 0;
            ccSeOnNote(104, 36);
            break;
        }
        break;
    case 3:
        if (EffCount++ == 60) {
            ccParticleGenerator* gp;
            EffStep++;
            gp = new ccParticleGenerator(&BossDeadGenerator[1], &BossDeadForceField[3], &BossDeadForceField[2], 0, 0);
            Pos[2] += 20.0f;
            gp->distSW = 0;
            sceVu0CopyVector(gp->pos, Pos);
            startParticleGenerator(gp);
            EffCount = 0;
            break;
        }
        break;
    case 4:
        if (EffCount++ == 20) {
            EffStep++;
            Pgp = new ccParticleGenerator(&BossDeadGenerator[2], &BossDeadForceField[4], &BossDeadForceField[2], &BossDeadForceField[5], 0);
            Pos[2] += 20.0f;
            Pgp->distSW = 0;
            sceVu0CopyVector(Pgp->pos, Pos);
            startParticleGenerator(Pgp);
            break;
        }
        break;
    case 5:
        if (!ccCheckParticleGenerator(Pgp)) {
            m_bEnabled = 0;
        }
        break;
    }
}

ccBossEffCinemaFade::ccBossEffCinemaFade(CinemaDataSet* Data)
{
    Clear();
    Init(Data);
    m_name = new ccMask(128, 0);
    m_name->layer = m_layer;
    m_texTransparency = 0.0f;
    m_drawNameFlag = 0;
    m_cinemaName = 0;
}

#ifdef NON_MATCHING
void ccBossEffCinemaFade::SetupSkillName(CINEMASKILLNAME_T* c)
{
    char* ccsName;
    int field;

    if (c) {
        field = game->field;
        switch (field) {
        case 9:
            ccsName = "x01";
            break;
        case 10:
            ccsName = "x02";
            break;
        case 11:
            ccsName = "x03";
            break;
        case 12:
            ccsName = "x04";
            break;
        default:
            ccsName = c->ccsName;
            break;
        }
        m_name->SetTex(ccsName, c->texName, 1);
        m_texTransparency = 0.0f;
        m_drawNameFlag = 1;
        m_cinemaName = c;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", SetupSkillName__19ccBossEffCinemaFadeFP17CINEMASKILLNAME_T);
#endif

// Inferred cinema-name lookup.
inline CINEMASKILLNAME_T* CinemaSkillName(int skillID)
{
    CINEMASKILLNAME_T* name;

    if (skillID < 0 || skillID >= 61) {
        return 0;
    }
    name = &_g_cinemaSkillName[skillID];
    if (game->field >= 9 && game->field < 13) {
        return name;
    }
    if (!name->ccsName || !name->texName) {
        return 0;
    }
    return name;
}

void ccBossEffCinemaFade::CinemaOn(int skillID)
{
    CINEMASKILLNAME_T* c;

    c = CinemaSkillName(skillID);
    if (c) {
        SetupSkillName(c);
    }
    CineMode = 2;
}

void ccBossEffCinemaFade::CinemaOff()
{
    CineMode = 4;
}

#ifdef NON_MATCHING
void ccBossEffCinemaFade::Init(CinemaDataSet* Data)
{
    int i;

    m_layer = new ccLayer;
    m_layer->Init(241, sysLayer.view);
    m_layer->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
    scfade = new ccScFade[2];
    for (i = 0; i < 2; i++) {
        scfade[i].Init();
        scfade[i].layer = m_layer;
    }
    CinemaHight = 30;
    CinemaData.TopX = 0.0f;
    CinemaData.TopY = 0.0f;
    CinemaData.BotX = 0.0f;
    CinemaData.BotY = 354.0f;
    NowCinemaData.TopX = 0.0f;
    NowCinemaData.TopY = CinemaHight;
    NowCinemaData.BotX = 0.0f;
    NowCinemaData.BotY = -CinemaHight;
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Init__19ccBossEffCinemaFadeFP13CinemaDataSet);
#endif

void ccBossEffCinemaFade::Clear()
{
    m_layer = 0;
    scfade = 0;
    CineMode = 0;
    CinemaHight = 0;
}

ccBossEffCinemaFade::~ccBossEffCinemaFade()
{
    if (m_layer) {
        delete m_layer;
    }
    if (scfade) {
        delete[] scfade;
    }
    m_layer = 0;
    scfade = 0;
    CineMode = 0;
    CinemaHight = 0;
    delete m_name;
}


INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1514_6AA518);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1515_6AA528);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1596_6AA538);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1597_6AA548);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1598_6AA558);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1599_6AA568);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1600_6AA578);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1601_6AA588);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1602_6AA598);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1603_6AA5A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1604_6AA5B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1605_6AA5C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1606_6AA5D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1607_6AA5E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1608_6AA5F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1609_6AA608);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1610_6AA618);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1611_6AA628);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1612_6AA638);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1613_6AA648);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1614_6AA658);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1615_6AA668);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1616_6AA678);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1617_6AA688);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1618_6AA698);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1619_6AA6A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1620_6AA6B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1621_6AA6C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1622_6AA6D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1623_6AA6E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1624_6AA6F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1625_6AA708);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1626_6AA718);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1627_6AA728);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1628_6AA738);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1629_6AA748);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1630_6AA758);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1631_6AA768);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1632_6AA778);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1633_6AA788);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1634_6AA798);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1635_6AA7A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1636_6AA7B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1637_6AA7C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1735_6AA7D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1736_6AA7E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1737_6AA7F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1738_6AA800);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1740_6AA810);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1741_6AA820);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1742_6AA830);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1743_6AA840);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1796_6AA850);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1797_6AA860);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1798_6AA870);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1799_6AA878);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit1965_6AA888);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit2076_6AA898);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit2166_6AA8A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit2516);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit2517);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit2518);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit2815_6AA8E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit2817_6AA8F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit2818_6AA908);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit3211);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit3212);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit3481);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit3482);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit3483);

#ifdef NON_MATCHING
void ccBossEffCinemaFade::Draw()
{
    ccMask* n;
    int flg;
    int Color;

    if (m_drawNameFlag) {
        n = m_name;
        n->transp = m_texTransparency;
        n->SetTexPos(0, m_cinemaName->nameIndex * 20, 1);
        n->sx = 256.0f;
        n->sy = 20.0f;
        n->su = 256;
        n->sv = 20;
        n->dx = 128.0f;
        n->dy = 10.0f;
        n->MakePacket(0, 1);
        n->SendPacket();
    }
    flg = 0;
    Color = 0x80000000;
    switch (CineMode) {
    case 0:
        m_drawNameFlag = 0;
        break;
    case 1:
        flg = 1;
        scfade[0].EntryFlash(flg, Color, 0.0f, CinemaData.TopY, 512.0f, CinemaHight);
        scfade[1].EntryFlash(flg, Color, 0.0f, CinemaData.BotY, 512.0f, CinemaHight);
        if (m_texTransparency < 1.0f) {
            float t = m_texTransparency;
            t += 0.06666667f;
            if (t >= 1.0f) {
                t = 1.0f;
            }
            m_texTransparency = t;
        }
        break;
    case 2:
        flg = 1;
        CineMode = 3;
        scfade[0].EntryFlash(flg, Color, 0.0f, tempDat.TopY, 512.0f, CinemaHight);
        scfade[1].EntryFlash(flg, Color, 0.0f, tempDat.BotY, 512.0f, CinemaHight);
        break;
    case 3:
        if (NowCinemaData.TopY) {
            NowCinemaData.TopY /= 1.5f;
            if (fabs(NowCinemaData.TopY) < 1.0) {
                NowCinemaData.TopY = 0.0f;
            }
            flg++;
        }
        tempDat.TopY = CinemaData.TopY - NowCinemaData.TopY;
        if (NowCinemaData.BotY) {
            NowCinemaData.BotY /= 1.5f;
            if (fabs(NowCinemaData.BotY) < 1.0) {
                NowCinemaData.BotY = 0.0f;
            }
            flg++;
        }
        tempDat.BotY = CinemaData.BotY - NowCinemaData.BotY;
        scfade[0].EntryFlash(1, Color, 0.0f, tempDat.TopY, 512.0f, CinemaHight);
        scfade[1].EntryFlash(1, Color, 0.0f, tempDat.BotY, 512.0f, CinemaHight);
        if (!flg) {
            CineMode = 1;
            NowCinemaData.TopY = CinemaHight;
            NowCinemaData.BotY = -CinemaHight;
        }
        break;
    case 4:
        flg = 1;
        CineMode = 5;
        scfade[0].EntryFlash(flg, Color, 0.0f, tempDat.TopY, 512.0f, CinemaHight);
        scfade[1].EntryFlash(flg, Color, 0.0f, tempDat.BotY, 512.0f, CinemaHight);
        break;
    case 5:
        if (m_texTransparency > 0.0f) {
            float t = m_texTransparency;
            t -= 0.06666667f;
            if (t <= 0.0f) {
                t = 0.0f;
            }
            m_texTransparency = t;
        }
        if (NowCinemaData.TopY) {
            NowCinemaData.TopY /= 1.5f;
            if (fabs(NowCinemaData.TopY) < 1.0) {
                NowCinemaData.TopY = 0.0f;
            }
            flg++;
        }
        tempDat.TopY = CinemaData.TopY - (CinemaHight - NowCinemaData.TopY);
        if (NowCinemaData.BotY) {
            NowCinemaData.BotY /= 1.5f;
            if (fabs(NowCinemaData.BotY) < 1.0) {
                NowCinemaData.BotY = 0.0f;
            }
            flg++;
        }
        tempDat.BotY = CinemaData.BotY + (CinemaHight + NowCinemaData.BotY);
        scfade[0].EntryFlash(1, Color, 0.0f, tempDat.TopY, 512.0f, CinemaHight);
        scfade[1].EntryFlash(1, Color, 0.0f, tempDat.BotY, 512.0f, CinemaHight);
        if (!flg) {
            NowCinemaData.TopY = CinemaHight;
            NowCinemaData.BotY = -CinemaHight;
            CineMode = 0;
        }
        break;
    case 6:
        m_bEnabled = 0;
        break;
    }
    for (int i = 0; i < 2; i++) {
        scfade[i].SendPacket();
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__19ccBossEffCinemaFadeFv);
#endif

ccBossEffWaveShock::~ccBossEffWaveShock()
{
    delete anm;
}

void ccBossEffWaveShock::Draw()
{
    float s[4];
    int ret;

    s[0] = s[1] = s[2] = 5.0f * scale;
    s[3] = 1.0f;
    ret = anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale(pos, dirc, s);
    anm->Draw();
    if (ret) {
        m_bEnabled = 0;
    }
}

#ifdef NON_MATCHING
ccBossEffNeedle::ccBossEffNeedle(float* p, float l, float v, float a, int n, short t1, short t2, short t3)
{
    int i;
    NEEDLE_T* ndl;
    float dirc[4];
    ccStream* ccsc;

    ccsc = ccStream::GetCCSAdrs("xeffect");
    sceVu0CopyVector(pos, p);
    velocity = v;
    length = l;
    transparency = a;
    trans1 = (1.0f - a) / t1;
    trans2 = t2;
    trans3 = -1.0f / t2;
    needleNum = n;
    breturn = 0;
    ndl = new NEEDLE_T[n];
    needle = ndl;
    for (i = 0; i < n; ndl++, i++) {
        ndl->needle = new ccObj(ccsc, "OBJ_ex71body2");
        dirc[0] = ccRandF(3.1415927f);
        dirc[1] = ccRandF(3.1415927f);
        dirc[2] = ccRandF(3.1415927f);
        dirc[3] = 1.0f;
        sceVu0CopyVector(ndl->dirc, dirc);
    }
    actProccess = 0;
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__15ccBossEffNeedleFPffffisss);
#endif

ccBossEffNeedle::~ccBossEffNeedle()
{
    NEEDLE_T* ndl;
    int nmax;
    int i;

    ndl = needle;
    nmax = needleNum;
    for (i = 0; i < nmax; ndl++, i++) {
        delete ndl->needle;
    }
    delete[] needle;
}

void ccBossEffNeedle::Draw()
{
    int i;
    int nmax;
    NEEDLE_T* ndl;
    sceVu0FMATRIX mat;
    float alpha;
    float t1;
    float t3;
    float len;
    short t2;

    nmax = needleNum;
    alpha = transparency;
    t1 = trans1;
    t3 = trans3;
    len = length / 200.0f;
    t2 = trans2;
    if (len < 0.0f) {
        len = 0.0f;
    }
    ndl = needle;
    ccDrawEnv::active->SetFogBlend(75.0f, 0);
    for (i = 0; i < nmax; ndl++, i++) {
        sceVu0UnitMatrix(mat);
        mat[0][0] = 0.5f;
        mat[1][1] = 0.5f;
        mat[2][2] = len;
        sceVu0RotMatrixX(mat, mat, -1.5707964f);
        sceVu0RotMatrixX(mat, mat, ndl->dirc[0]);
        sceVu0RotMatrixY(mat, mat, ndl->dirc[1]);
        sceVu0RotMatrixZ(mat, mat, ndl->dirc[2]);
        sceVu0TransMatrix(mat, mat, pos);
        SetFrameMatrix(ndl->needle, mat);
        ndl->needle->SetTransparency(alpha);
        ndl->needle->Draw(1.0f);
    }
    ccDrawEnv::active->ResetFogBlend();
    switch (actProccess) {
    case 0:
        length += velocity;
        alpha += t1;
        if (alpha >= 1.0f) {
            ccSeOn3D(231, pos);
            alpha = 1.0f;
            actProccess++;
        }
        break;
    case 1:
        if (t2-- <= 0) {
            actProccess++;
        }
        break;
    case 2:
        length -= velocity;
        alpha += t3;
        if (alpha <= 0.0f) {
            m_bEnabled = 0;
        }
        break;
    }
    transparency = alpha;
    trans2 = t2;
}

#ifdef NON_MATCHING
ccBossEffMeteoSworm::ccBossEffMeteoSworm(float* sp, float* ep, int n, float radius, float v, float (*syncPos)[4])
{
    ccStream* ccsc;
    float rad;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR tposP;
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR offset;
    int i;
    METEO_T* meteo;
    sceVu0FMATRIX mat;
    ccOmniLight* light;

    ccsc = ccStream::GetCCSAdrs("particle");
    meteo = new METEO_T[n];
    m_meteoNum = n;
    m_meteoTbl = meteo;
    m_syncPos = syncPos;
    for (i = 0; i < n - 1; meteo++, i++) {
        ccTransPosW2P(posP, sp);
        ccTransPosW2P(tposP, ep);
        sceVu0UnitMatrix(mat);
        ClearVector(offset);
        rad = ccRandF(3.1415927f);
        offset[0] = ccRandF(radius);
        sceVu0TransMatrix(mat, mat, offset);
        sceVu0RotMatrixZ(mat, mat, rad);
        ClearVector(offset);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(tposP, tposP, offset);
        ccTransPosP2W(tpos, tposP);
        meteo->meteo.Init(sp, tpos, v, 0, 2.0 + fabs(ccRandF(2.0f)));
        meteo->interval = (ccRand() & 31) + 31;
        meteo->enabled = 0;
        meteo->bSEOn = 0;
        meteo->pad = 0;
    }
    meteo->meteo.Init(sp, ep, v, 0, 3.0f);
    meteo->interval = 31;
    meteo->enabled = 0;
    meteo->bSEOn = 0;
    meteo->pad = 0;
    m_syncPos = syncPos;
    light = new ccOmniLight;
    ccSetColor(light->color, 0x80FFFFFF, 1.0f);
    light->intensity = 1.0f;
    light->farDownStart = 0.0f;
    light->farDownEnd = 500.0f;
    light->farDownEnd2 = 250000.0f;
    sceVu0UnitMatrix(light->matrix);
    sceVu0TransMatrix(light->matrix, light->matrix, sp);
    light->matCalcSW = 1;
    cc3d->lightGrp.AddGrp(light);
    m_light = light;
    m_bEnabled = 1;
    m_camStatus = 0;
    ClearVector(m_camPos);
    ClearVector(m_camView);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__19ccBossEffMeteoSwormFPfPfiffPA4_f);
#endif

ccBossEffMeteoSworm::METEO_T::~METEO_T()
{
}

ccBossEffMeteoSworm::METEO_T::METEO_T()
{
}

ccBossEffMeteoSworm::~ccBossEffMeteoSworm()
{
    if (m_meteoNum < 2) {
        delete m_meteoTbl;
    }
    else {
        delete[] m_meteoTbl;
    }
    if (m_light) {
        cc3d->lightGrp.DelGrp(m_light);
        delete m_light;
        m_light = 0;
    }
}

void ccBossEffMeteoSworm::Draw()
{
    int i;
    int n;
    METEO_T* meteo;
    int alldie;
    int unborn;
    sceVu0FVECTOR pos;

    n = m_meteoNum;
    meteo = m_meteoTbl;
    alldie = 1;
    unborn = 0;
    for (i = 0; i < n; meteo++, i++) {
        if (meteo->interval-- <= 0) {
            meteo->enabled = 1;
            if (!meteo->meteo.m_endFlag) {
                alldie = 0;
                meteo->meteo.Move();
                meteo->meteo.Draw();
                if (i == n - 1) {
                    if (m_light) {
                        ccOmniLight* light = m_light;
                        sceVu0UnitMatrix(light->matrix);
                        sceVu0TransMatrix(light->matrix, light->matrix, meteo->meteo.m_pos);
                        light->matCalcSW = 1;
                    }
                    if (m_syncPos) {
                        sceVu0CopyVector(pos, meteo->meteo.m_pos);
                        pos[2] += 200.0f;
                        sceVu0CopyVector(*m_syncPos, pos);
                    }
                }
                if (!meteo->bSEOn) {
                    meteo->bSEOn = 1;
                    if (!(i & 7)) {
                        ccSeOn(57);
                    }
                }
            }
            else if (i == n - 1) {
                if (m_light) {
                    cc3d->lightGrp.DelGrp(m_light);
                    delete m_light;
                    m_light = 0;
                }
            }
        }
        else {
            unborn = 1;
        }
    }
    if (!unborn && alldie) {
        m_bEnabled = 0;
    }
}

ccBossEffMeteo2::~ccBossEffMeteo2()
{
    delete m_anmFire;
    delete m_cmpLight;
}


#ifdef NON_MATCHING
void ccBossEffMeteo2::Init(float* sp, float* ep, float v, int (*cbFunc)(float*), float accel)
{
    float tan;
    float targetDirc;
    float targetDist;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR tposP;
    sceVu0FMATRIX mat;

    m_ccsc = ccStream::GetCCSAdrs("particle");
    m_endHeight = ep[2];
    m_endFlag = 0;
    m_cbFunc = cbFunc;
    sceVu0CopyVector(m_pos, sp);
    ccTransPosW2P(posP, sp);
    ccTransPosW2P(tposP, ep);
    targetDirc = ccGetDirc(posP, tposP);
    targetDist = ccGetDist(posP, tposP);
    tan = atan2f(posP[2] - tposP[2], targetDist);
    if (tan < -3.1415927f) {
        tan += 6.2831855f;
    }
    if (tan > 3.1415927f) {
        tan -= 6.2831855f;
    }
    m_dirc[0] = 0.0f;
    m_dirc[1] = tan;
    m_dirc[2] = targetDirc;
    m_dirc[3] = 1.0f;
    *(u_long128*)m_velocity = 0;
    m_velocity[0] = v;
    m_velocity[3] = 1.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, tan);
    sceVu0RotMatrixZ(mat, mat, targetDirc);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0ApplyMatrix(m_velocity, mat, m_velocity);
    ClearVector(m_accel);
    if (accel > 0.0f) {
        m_accel[0] = accel;
        sceVu0ApplyMatrix(m_accel, mat, m_accel);
    }
    m_anmFire = new ccAnm;
    m_anmFire->SetAnm(m_ccsc, "ANM_x300", 0);
    m_cmpLight = new ccClump(m_ccsc, "CMP_x100");
    m_rotLight = 0.0f;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Init__15ccBossEffMeteo2FPfPffPFPf_if);
#endif

#ifdef NON_MATCHING
void ccBossEffMeteo2::Draw()
{
    sceVu0FMATRIX mat;
    ccAnm* anm;
    int anmEnd;

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, m_rotLight);
    sceVu0RotMatrixZ(mat, mat, 1.5707964f);
    sceVu0RotMatrixY(mat, mat, m_dirc[1]);
    sceVu0RotMatrixZ(mat, mat, m_dirc[2]);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0TransMatrix(mat, mat, m_pos);
    anm = m_anmFire;
    anmEnd = anm->AnimateForward();
    SetFrameMatrix(anm, mat);
    anm->Draw();
    if (anmEnd) {
        anm->SetAnm(m_ccsc, "ANM_x300", 0);
    }
    SetFrameMatrix(m_cmpLight, mat);
    m_cmpLight->Draw();
    m_rotLight += 0.10471976f;
    if (m_rotLight < -3.1415927f) {
        m_rotLight += 6.2831855f;
    }
    if (m_rotLight > 3.1415927f) {
        m_rotLight -= 6.2831855f;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__15ccBossEffMeteo2Fv);
#endif

void ccBossEffMeteo2::Move()
{
    float posP[4];
    float v;
    float r[4];
    float spd[4];
    float pos[4];

    ccTransPosW2P(posP, m_pos);
    sceVu0AddVector(posP, posP, m_velocity);
    ccTransPosP2W(m_pos, posP);
    sceVu0AddVector(m_velocity, m_velocity, m_accel);
    if (m_pos[2] <= m_endHeight) {
        m_endFlag = 1;
        sceVu0CopyVector(pos, m_pos);
        pos[2] = m_endHeight;
        ClearVector(r);
        ClearVector(spd);
        r[0] = DEG2RAD(-0x4000);
        effSmokeRock(pos, r, 45.0f, 2, 1, -1);
        spd[2] = 10.0f;
        ccParticleExplode(pos, spd, 5.0f, 1);
        spd[2] = 15.0f;
        ccParticleExplode(pos, spd, 5.0f, 1);
        ccSeOn3D(35, pos);
        ccSeOn3D(40, pos);
    }
}

#ifdef NON_MATCHING
ccBossEffIceBreak::ccBossEffIceBreak(float* tPos, float scale)
{
    ccStream* ccsc = ccStream::GetCCSAdrs("particle");
    char* cmpstr[4] = { "CMP_x201a", "CMP_x201b", "CMP_x201c", "CMP_x201d" };
    int n;
    ccParticleForceFieldParam* ff;
    float headPos[4];

    m_scale = scale;
    m_transparency = 0.0f;
    m_count = 0;
    m_proccess = 0;
    sceVu0CopyVector(m_tPos, tPos);
    n = abs(ccRand());
    m_cmpIce = new ccClump(ccsc, cmpstr[3]);
    ff = g_IceSmokeForceField;
    sceVu0CopyVector(headPos, tPos);
    headPos[2] = 180.0f;
    m_gp = new ccParticleGenerator(&g_IceSmokeGenerator, ff++, ff++, ff, 0);
    sceVu0CopyVector(m_gp->pos, headPos);
    headPos[2] += 100.0f;
    sceVu0CopyVector(m_gp->offset, headPos);
    startParticleGenerator(m_gp);
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__17ccBossEffIceBreakFPff);
#endif

ccBossEffIceBreak::~ccBossEffIceBreak()
{
    delete m_cmpIce;
    if (m_gp) {
        m_gp->ParticleKill();
    }
}

#ifdef NON_MATCHING
void ccBossEffIceBreak::Draw()
{
    switch (m_proccess) {
    case 0:
        scFadeDef->EntryFlash(60, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
        m_count = 0;
        m_proccess++;
        break;
    case 1:
        m_transparency = 1.0f;
        if (m_count++ == 60) {
            m_gp->ParticleKill();
            m_gp = 0;
            m_proccess++;
            m_count = 0;
        }
        break;
    case 2:
        if (m_count++ >= 60) {
            float tpos[4];
            float r[4];
            float dirc[4];
            int i;

            sceVu0CopyVector(tpos, m_tPos);
            m_proccess++;
            scFadeDef->EntryFlash(30, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            tpos[2] += 100.0f;
            dirc[0] = 0.0f;
            r[0] = 0.0f;
            r[1] = 1.5707964f;
            r[2] = -3.1415927f;
            r[3] = -1.5707964f;
            for (i = 0; i < 4; i++) {
                dirc[2] = r[i];
                effIceRock(tpos, dirc, 50.0f, 0.2f, 10);
                effIceRock(tpos, dirc, 25.0f, 1.0f, 5);
                effIceRock(tpos, dirc, 10.0f, 5.0f, 1);
            }
            m_bEnabled = 0;
        }
        break;
    }
    if (m_proccess == 2 || m_proccess == 1) {
        float pos[4];
        float scale[4];
        float dirc[4];

        // Retail initializes only the first rotation component.
        dirc[0] = 0.0f;
        scale[0] = scale[1] = scale[2] = m_scale;
        scale[3] = 1.0f;
        sceVu0CopyVector(pos, m_tPos);
        m_cmpIce->SetMatrix_PosRotZYXScale(pos, dirc, scale);
        m_cmpIce->SetTransparency(m_transparency);
        m_cmpIce->Draw();
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__17ccBossEffIceBreakFv);
#endif


#ifdef NON_MATCHING
ccBossEffThunder2::ccBossEffThunder2(float* pos, float scale, int type)
{
    ccStream* ccscEff;
    ccStream* ccscPtcl;
    sceVu0FVECTOR tpos;
    CONNECTION_T* co;
    ccEff* thunder;
    ccClump* bow;

    ccscEff = ccStream::GetCCSAdrs("xeffect");
    ccscPtcl = ccStream::GetCCSAdrs("particle");
    m_actCount = 0;
    m_actProccess = 0;
    m_eTransparency = 1.0f;
    m_eScale = 0.0f;
    m_anmIndex = 0;
    m_bShock = 0;
    sceVu0CopyVector(m_pos, pos);
    sceVu0CopyVector(tpos, pos);
    sceVu0CopyVector(m_connection[9].pos, tpos);
    tpos[2] = 1000.0f;
    sceVu0CopyVector(m_connection[0].pos, tpos);
    co = m_connection;
    char* cltStr[2] = { "CLT_x012", "CLT_x012c1" };
    ccClutChunk* clt = static_cast<ccClutChunk*>(ccscPtcl->GetChunkAdrsF(cltStr[type], 0));
    int i;
    for (i = 0; i < 10; co++, i++) {
        thunder = new ccEff(ccscPtcl, "EFF_x011", 1);
        thunder->tex.clutChunk = static_cast<ccClutChunk*>(ccscPtcl->GetChunkAdrsF("CLT_x011c2", 0));
        bow = new ccClump(ccscPtcl, "CMP_x012");
        bow->ChangeClut(clt, static_cast<ccClutChunk*>(0));
        co->thunder = thunder;
        co->bow = bow;
        co->index = ccRand() % thunder->patNum;
    }
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__17ccBossEffThunder2FPffi);
#endif

ccBossEffThunder2::~ccBossEffThunder2()
{
    CONNECTION_T* p;
    int i;

    p = m_connection;
    for (i = 0; i < 10; p++, i++) {
        delete p->thunder;
        delete p->bow;
    }
}

void ccBossEffThunder2::Draw()
{
    CONNECTION_T* co;
    CONNECTION_T* nco;
    int i;
    sceVu0FVECTOR pv;
    float rotz;
    sceVu0FMATRIX mat;
    float dist;
    float dist3D;
    float dircZ;
    sceVu0FVECTOR spos;
    sceVu0FVECTOR tposP;
    sceVu0FVECTOR posP;
    float tan;
    int anmIndex;
    ccClump* bow;
    ccEff* thunder;
    float t;

    anmIndex = m_anmIndex;
    sceVu0CopyVector(spos, m_connection[0].pos);
    co = &m_connection[1];
    for (int i = 0; i < 8; co++, i++) {
        pv[0] = ccRandF(100.0f);
        pv[1] = 0.0f;
        pv[2] = 100.0f * -i - 100.0f;
        pv[3] = 1.0f;
        rotz = ccRandF(3.1415927f);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, rotz);
        sceVu0ApplyMatrix(pv, mat, pv);
        sceVu0AddVector(co->pos, pv, spos);
    }
    co = m_connection;
    nco = co + 1;
    for (i = 0; i < anmIndex; co++, nco++, i++) {
        ccTransPosW2P(posP, co->pos);
        ccTransPosW2P(tposP, nco->pos);
        dircZ = ccGetDirc(posP, tposP);
        dist = ccGetDist(posP, tposP);
        dist3D = ccGetDist3D(posP, tposP);
        tan = atan2f(co->pos[2] - nco->pos[2], dist);
        if (tan < -3.1415927f) {
            tan += 6.2831855f;
        }
        if (tan > 3.1415927f) {
            tan -= 6.2831855f;
        }
        sceVu0UnitMatrix(mat);
        mat[0][0] = 3.0f;
        mat[1][1] = 0.0011111111f * dist3D;
        mat[2][2] = 3.0f;
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0RotMatrixY(mat, mat, tan);
        sceVu0RotMatrixZ(mat, mat, dircZ);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0TransMatrix(mat, mat, co->pos);
        bow = co->bow;
        SetFrameMatrix(bow, mat);
        bow->SetTransparency(m_eTransparency);
        bow->Draw();
        tan -= 1.5707964f;
        if (tan < -3.1415927f) {
            tan += 6.2831855f;
        }
        if (tan > 3.1415927f) {
            tan -= 6.2831855f;
        }
        thunder = co->thunder;
        thunder->scaleY = 0.025f * dist3D;
        thunder->scaleX = 3.0f;
        thunder->rotate = tan;
        thunder->transparency = m_eTransparency;
        thunder->Draw(co->pos, ccRand() % co->thunder->patNum);
    }
    if (anmIndex != 9) {
        anmIndex++;
        if (anmIndex == 9) {
            m_bShock = 1;
        }
    }
    if (m_bShock == 1) {
        Shock();
        m_bShock = 2;
    }
    else if (m_bShock >= 2) {
        t = m_eTransparency;
        t -= 0.06666667f;
        if (t < 0.0f) {
            t = 0.0f;
            if (m_actCount++ == 30) {
                m_bEnabled = 0;
            }
        }
        m_eTransparency = t;
        m_bShock = 3;
    }
    m_anmIndex = anmIndex;
}

int ccBossEffThunder2::Shock()
{
    float pos[4];
    float rot[4];
    float v;
    int i;
    float expPos[4];
    float expSpd[4];

    sceVu0CopyVector(pos, m_pos);
    pos[2] = 10.0f;
    effFlareRing(pos, 2);
    ClearVector(rot);
    rot[0] = DEG2RAD(-0x4000);
    rot[2] = ccRandF(3.1415927f);
    v = 45.0f;
    for (i = 0; i < 4; i++) {
        effRadiateSomething2(pos, rot, v, 4, 4);
    }
    sceVu0CopyVector(expPos, pos);
    ClearVector(expSpd);
    for (i = 0; i < 5; i++) {
        expSpd[0] = ccRandF(10.0f);
        expSpd[1] = ccRandF(10.0f);
        expSpd[2] = 10.0f * (ccRand() & 1);
        ccParticleExplode(expPos, expSpd, 5.0f, 1);
    }
    return 1;
}

ccBossEffThunderStorm::ccBossEffThunderStorm(float* sp, float radius, int num)
{
    THUNDER_T* tbl;
    int i;
    float pos[4];
    float offset[4];
    sceVu0FMATRIX mat;

    tbl = new THUNDER_T[num];
    sceVu0CopyVector(m_pos, sp);
    m_radius = radius;
    m_num = num;
    m_actCount = 0;
    m_tbl = tbl;
    for (i = 0; i < num; tbl++, i++) {
        sceVu0CopyVector(pos, sp);
        ClearVector(offset);
        offset[0] = m_radius;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(pos, pos, offset);
        tbl->thunder = new ccBossEffThunder2(pos, 3.0f, 0);
        tbl->interval = (i / 3) * 5 + 15;
        tbl->status = 0;
    }
    m_bEnabled = 1;
}

ccBossEffThunderStorm::~ccBossEffThunderStorm()
{
    THUNDER_T* tbl;
    int n;
    int i;

    tbl = m_tbl;
    n = m_num;
    for (i = 0; i < n; tbl++, i++) {
        delete tbl->thunder;
    }
    delete[] m_tbl;
}

void ccBossEffThunderStorm::Draw()
{
    THUNDER_T* tbl;
    int n;
    int bAll;
    int i;

    tbl = m_tbl;
    n = m_num;
    bAll = 1;
    for (i = 0; i < n; tbl++, i++) {
        if (tbl->status == 0) {
            if (tbl->interval-- == 0) {
                tbl->status = 1;
                ccSeOn(68);
                if (i & 1) {
                    ccSeOnNote(41, 67);
                }
            }
            bAll = 0;
        }
        else if (tbl->status == 1) {
            bAll = 0;
            if (tbl->thunder->m_bEnabled) {
                tbl->thunder->Draw();
                if ((i & 1) && tbl->thunder->m_bShock == 2) {
                    ccSeOn(35);
                }
            }
            else {
                tbl->status = -1;
                if (i == 0) {
                    ccBossEffMagicSquareCreate(m_pos, 1);
                    m_actProccess++;
                }
            }
        }
    }
    if (m_tbl->status == -1) {
        switch (m_actCount++) {
        case 4:
        case 23:
        case 39:
        case 48:
        case 57:
            m_actProccess++;
            ccSeOnNote(68, 63 - abs(ccRand() & 7));
            break;
        default:
            if (bAll && m_actCount >= 85) {
                m_bEnabled = 0;
            }
            break;
        }
    }
}


#ifdef NON_MATCHING
ccBossEffBrightMagicSquare::ccBossEffBrightMagicSquare(float* sp, float* dirc, float velocity, float genR, float outR, int num, int life, int type)
{
    FOTON_T* foton;
    int n;
    int i;
    char cltChar[32];
    ccEff* eff;
    ccStream* ccscPtcl;
    ccClutChunk* cltFoton;
    sceVu0FVECTOR pos;
    sceVu0FMATRIX mat;
    float height;
    ccParticleForceFieldParam* ff;

    foton = new FOTON_T[num];
    m_tblNum = num;
    m_tbl = foton;
    m_type = type - 3;
    m_velocity = velocity;
    m_genR = genR;
    m_outR = outR;
    m_actCount = 0;
    m_maxLife = life;
    sceVu0CopyVector(m_dirc, dirc);
    sceVu0CopyVector(m_cpos, sp);
    m_dirc[3] = 1.0f;
    if (type != 3) {
        sprintf(cltChar, "CLT_x000c%d", type - 3);
    }
    else {
        sprintf(cltChar, "CLT_x000");
    }
    ccscPtcl = ccStream::GetCCSAdrs("particle");
    cltFoton = static_cast<ccClutChunk*>(ccscPtcl->GetChunkAdrsF(cltChar, 0));
    for (i = 0; i < num; foton++, i++) {
        eff = new ccEff(ccscPtcl, "EFF_x000", 1);
        eff->tex.clutChunk = cltFoton;
        foton->foton = eff;
        ClearVector(pos);
        sceVu0UnitMatrix(mat);
        pos[0] = genR;
        ClearVector(foton->dirc);
        if (i & 1) {
            sceVu0RotMatrixZ(mat, mat, 3.1415927f);
            foton->dirc[2] = 3.1415927f;
        }
        else {
            sceVu0RotMatrixZ(mat, mat, 0.0f);
            foton->dirc[2] = 0.0f;
        }
        sceVu0ApplyMatrix(pos, mat, pos);
        sceVu0AddVector(foton->pos, sp, pos);
        foton->interval = (i / 2) * 10;
        foton->enabled = 0;
        sceVu0CopyVector(foton->cpos, sp);
        ff = g_energyOutForceField;
        height = dirc[3];
        if (height == 1.0f) {
            ff++;
            foton->gp = new ccParticleGenerator(&g_energyOutGenerator, ff++, ff, 0, 0);
        }
        else if (height == 0.0f) {
            ff++;
            foton->gp = new ccParticleGenerator(&g_energyOutGenerator, ff, 0, 0, 0);
        }
        else {
            foton->gp = new ccParticleGenerator(&g_energyOutGenerator, ff++, ff, 0, 0);
        }
        foton->gp->syncPosType = 0;
        foton->gp->syncPos = foton->pos;
        foton->bf = 0;
        foton->transparency = 0.0f;
        foton->radius = genR;
        foton->life = life;
    }
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__26ccBossEffBrightMagicSquareFPfPffffiii);
#endif

ccBossEffBrightMagicSquare::~ccBossEffBrightMagicSquare()
{
    int i;
    int m;
    FOTON_T* foton;

    m = m_tblNum;
    foton = m_tbl;
    for (i = 0; i < m; foton++, i++) {
        delete foton->foton;
    }
    foton = m_tbl;
    if (m > 1) {
        delete[] foton;
    }
    else {
        delete foton;
    }
}

void ccBossEffBrightMagicSquare::Draw()
{
    int m;
    FOTON_T* foton;
    ccEff* eff;
    sceVu0FVECTOR offset;
    float dirc;
    float genR;
    float outR;
    int maxLife;
    float radius;
    float velocity;
    int allEnd;
    float subR;
    int life;

    allEnd = 1;
    foton = m_tbl;
    m = m_tblNum;
    maxLife = m_maxLife;
    genR = m_genR;
    outR = m_outR;
    velocity = m_velocity;
    while (m--) {
        switch (foton->enabled) {
        case 0:
            if (foton->interval-- <= 0) {
                foton->enabled = 1;
                startParticleGenerator(foton->gp);
            }
            allEnd = 0;
            break;
        case 1:
            allEnd = 0;
            foton->cpos[2] -= velocity;
            dirc = foton->dirc[2];
            ClearVector(offset);
            offset[0] = foton->radius * cosf(dirc);
            offset[1] = foton->radius * sinf(dirc);
            sceVu0AddVector(foton->pos, foton->cpos, offset);
            dirc += 0.19634955f;
            if (dirc < -3.1415927f) {
                dirc += 6.2831855f;
            }
            if (dirc > 3.1415927f) {
                dirc -= 6.2831855f;
            }
            foton->dirc[2] = dirc;
            subR = outR - genR;
            radius = foton->radius + subR / maxLife;
            if (subR >= 0.0f) {
                if (radius > outR) {
                    radius = outR;
                }
            }
            else if (radius < outR) {
                radius = outR;
            }
            foton->radius = radius;
            life = foton->life;
            if (life-- <= 0) {
                if (ccCheckParticleGenerator(foton->gp)) {
                    foton->gp->ParticleKill();
                }
                foton->gp = 0;
                life = 0;
                foton->enabled = -1;
            }
            foton->life = life;
            eff = foton->foton;
            eff->scaleY = 10.0f;
            eff->scaleX = 10.0f;
            eff->Draw(foton->pos, 0);
            break;
        }
        foton++;
    }
    if (allEnd) {
        m_bEnabled = 0;
    }
}


#ifdef NON_MATCHING
ccBossEffRockTower::ccBossEffRockTower(float* pos, int num)
{
    int i;
    char cmpName[16];
    char typeName[5] = "abcd";
    ccStream* ccscPtcl;
    TOWER_T* tbl;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;
    ccClumpChunk* cmpChunk;

    ccscPtcl = ccStream::GetCCSAdrs("particle");
    sprintf(cmpName, "CMP_x101%c", typeName[1]);
    cmpChunk = static_cast<ccClumpChunk*>(ccscPtcl->GetChunkAdrsF(cmpName, 0));
    tbl = new TOWER_T[num];
    m_towerTbl = tbl;
    for (i = 0; i < num; tbl++, i++) {
        tbl->tower.Init(cmpChunk);
        ClearVector(offset);
        offset[0] = ccRandF(400.0f);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(tbl->pos, pos, offset);
        tbl->pos[2] = -1000.0f;
        ClearVector(tbl->scale);
        tbl->scale[0] = tbl->scale[1] = tbl->scale[2] = 1.0f + ccRandF(0.5f);
        ClearVector(tbl->dirc);
        tbl->dirc[2] = ccRandF(3.1415927f);
        tbl->interval = ((i * 5) >> 2) + 15;
        tbl->transparency = 1.0f;
        tbl->status = 0;
    }
    m_tblNum = num;
    m_actCount = 0;
    m_actProccess = 0;
    sceVu0CopyVector(m_camView, pos);
    ClearVector(m_camShakeWidth);
    m_camShakeWidth[0] = 50.0f + ccRandF(100.0f);
    m_camShakeWidth[2] = 50.0f + ccRandF(100.0f);
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__18ccBossEffRockTowerFPfi);
#endif

ccBossEffRockTower::TOWER_T::~TOWER_T()
{
}

ccBossEffRockTower::TOWER_T::TOWER_T()
{
}

ccBossEffRockTower::~ccBossEffRockTower()
{
    delete[] m_towerTbl;
}

#ifdef NON_MATCHING
void ccBossEffRockTower::Draw()
{
    TOWER_T* tbl;
    ccClump* cmp;
    int tblNum;
    int bAllEnd;
    int cnt;
    int reserveSE1;
    sceVu0FVECTOR spd;
    sceVu0FVECTOR r;
    float v;
    float t;

    tbl = m_towerTbl;
    tblNum = m_tblNum;
    bAllEnd = 1;
    m_actCount++;
    while (tblNum--) {
        cmp = &tbl->tower;
        cmp->SetMatrix_PosRotZYXScale(tbl->pos, tbl->dirc, tbl->scale);
        cmp->SetTransparency(tbl->transparency);
        cmp->Draw();
        switch (tbl->status) {
        case 0:
            if (tbl->interval-- == 0) {
                tbl->status++;
            }
            bAllEnd = 0;
            break;
        case 1:
            tbl->pos[2] += 33.333332f;
            if (tbl->pos[2] > -100.0f) {
                tbl->pos[2] = -100.0f;
                tbl->status++;
                ClearVector(spd);
                effSmoke(tbl->pos, spd, 10.0f, 60, 114, 512, 32);
                v = 45.0f;
                ClearVector(r);
                r[0] = DEG2RAD(-0x4000);
                r[2] = ccRandF(3.1415927f);
                effRadiateSomething2(tbl->pos, r, v, 4, 4);
                reserveSE1 = tblNum & 1;
            }
            bAllEnd = 0;
            break;
        case 2:
            t = tbl->transparency - 0.06666667f;
            if (t < 0.0f) {
                t = 0.0f;
                tbl->status++;
            }
            tbl->transparency = t;
            bAllEnd = 0;
            break;
        }
        tbl++;
    }
    if (m_actProccess++ >= 30 && m_actProccess % 12 == 0) {
        ccSeOnNote(56, (abs(ccRand()) & 7) + 60);
    }
    if (bAllEnd) {
        m_bEnabled = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__18ccBossEffRockTowerFv);
#endif

ccBossEffAutoSamonRing::~ccBossEffAutoSamonRing()
{
    if (m_ring) {
        delete m_ring;
    }
}

void ccBossEffAutoSamonRing::Draw()
{
    float v[4];

    v[0] = v[1] = v[2] = m_scaleSpd;
    v[3] = 1.0f;
    m_ring->BurstScale(v);
    m_ring->Draw();
    if (!m_ring->m_bEnabled) {
        m_bEnabled = 0;
        delete m_ring;
        m_ring = 0;
    }
}

#ifdef NON_MATCHING
ccBossEffTransform::ccBossEffTransform(float* pos)
{
    ccStream* ccsc;
    ccClutChunk* clt;
    ccClutChunk* old;
    LAY_T* lay;
    int i;

    ccsc = ccStream::GetCCSAdrs("x81");
    clt = (ccClutChunk*)ccsc->GetChunkAdrsF("CLT_ex8efc2c1", 0);
    old = (ccClutChunk*)ccsc->GetChunkAdrsF("CLT_ex8efc2", 0);
    m_cmpLay = new ccClump(ccsc, "CMP_ex8efc2");
    m_cmpLay->ChangeClut(clt, old);
    sceVu0CopyVector(m_pos, pos);
    m_count = 0;
    m_proccess = 0;
    lay = m_layTbl;
    for (i = 0; i < 8; lay++, i++) {
        lay->status = 0;
        lay->count = 0;
        lay->alpha = 0.0f;
        ClearVector(lay->dirc);
        lay->dirc[1] = ccRandF(3.1415927f);
        lay->dirc[2] = ccRandF(3.1415927f);
    }
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__18ccBossEffTransformFPf);
#endif

ccBossEffTransform::~ccBossEffTransform()
{
    delete m_cmpLay;
    m_cmpLay = 0;
}

#ifdef NON_MATCHING
void ccBossEffTransform::Draw()
{
    ccParticleGeneratorParam* gen = g_transformGen;
    ccParticleForceFieldParam* ff = g_transformFF;

    switch (m_proccess) {
    case 0: {
        ccParticleGenerator* gp;

        gp = new ccParticleGenerator(gen, ff, 0, 0, 0);
        sceVu0CopyVector(gp->pos, m_pos);
        startParticleGenerator(gp);
        m_proccess++;
        break;
    }
    case 1: {
        int count;

        count = m_count++;
        if (count >= 30) {
            if (!(count & 15)) {
                EntryLay(2);
            }
            if (count == 60) {
                scFadeDef->EntryFlash3(120, 30, 30, 0x80FFFFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            }
            else if (count >= 150) {
                m_count = 0;
                m_proccess++;
            }
        }
        break;
    }
    case 2:
        if (m_gp && !ccCheckParticleGenerator(m_gp)) {
            m_gp = 0;
        }
        if (!m_gp) {
            if (m_count++ >= 120) {
                m_bEnabled = 0;
            }
        }
        break;
    }
    LAY_T* lay = m_layTbl;
    ccClump* eff = m_cmpLay;
    float s[4] = { 0.5f, 2.0f, 0.5f, 1.0f };
    int i;

    for (i = 0; i < 8; lay++, i++) {
        if (lay->status > 0) {
            eff->SetMatrix_PosRotZYXScale(m_pos, lay->dirc, s);
            eff->SetTransparency(lay->alpha);
            eff->Draw();
            if (lay->status == 1) {
                lay->alpha += 0.033333335f;
                if (lay->alpha >= 1.0f) {
                    lay->alpha = 1.0f;
                    lay->status = 2;
                }
            }
            else if (lay->status == 2) {
                lay->alpha -= 0.033333335f;
                if (lay->alpha <= 0.0f) {
                    lay->alpha = 0.0f;
                    lay->status = 0;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__18ccBossEffTransformFv);
#endif

void ccBossEffTransform::EntryLay(int n)
{
    int index;
    LAY_T* lay;
    int i;

    lay = m_layTbl;
    for (i = 0; i < 8; lay++, i++) {
        if (n <= 0) {
            break;
        }
        if (lay->status == 0) {
            lay->status = 1;
            lay->alpha = 0.0f;
            n--;
        }
    }
}

ccBossEffFinalPhotonFlash::~ccBossEffFinalPhotonFlash()
{
    delete m_corona;
}

#ifdef NON_MATCHING
void ccBossEffFinalPhotonFlash::Draw()
{
    ccEff* eff;
    float s;
    float dirc[4];
    float param[4];

    switch (m_actProccess) {
    case 0:
        eff = m_corona;
        if (!m_flashSE) {
            m_flashSE = 1;
            ccSeOnNote(159, 70);
        }
        eff->scaleX = eff->scaleY = m_scale;
        eff->SetRenderState(S_ZENABLE, 0);
        eff->color = 0x80E0FFFF;
        eff->Draw(m_pos, 0);
        s = m_scale - 100.0f;
        if (s < 0.0f) {
            ClearVector(dirc);
            param[0] = 0.0f;
            param[1] = 0.6666667f;
            param[2] = 10.0f;
            s = 0.0f;
            ccBossEffAutoSamonRingCreate(m_pos, dirc, param, 176);
            Explode();
            m_actProccess++;
        }
        m_scale = s;
        break;
    case 1:
        if (m_actCount++ == 60) {
            m_bEnabled = 0;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__25ccBossEffFinalPhotonFlashFv);
#endif

void ccBossEffFinalPhotonFlash::Explode()
{
    float offset[4];
    ccParticleGenerator* gp;
    ccParticleGenerator* gp2;
    ccParticleGenerator* gp3;
    ccParticleGenerator* gp4;
    ccParticleGenerator* gp5;

    sceVu0CopyVector(offset, m_pos);
    if (!m_expSE) {
        m_expSE = 1;
        ccSeOnNote(35, 55);
        ccSeOnNote(40, 55);
    }
    gp = new ccParticleGenerator(&BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0);
    offset[2] += 100.0f;
    sceVu0CopyVector(gp->pos, offset);
    startParticleGenerator(gp);
    gp2 = new ccParticleGenerator(&BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0);
    offset[2] += 70.0f;
    sceVu0CopyVector(gp2->pos, offset);
    startParticleGenerator(gp2);
    gp3 = new ccParticleGenerator(&BurstSmokeGenerator[3], &BurstSmokeForceField[2], 0, 0, 0);
    sceVu0CopyVector(gp3->pos, offset);
    startParticleGenerator(gp3);
    gp4 = new ccParticleGenerator(&BurstSmokeGenerator[4], &BurstSmokeForceField[3], &BurstSmokeForceField[2], 0, 0);
    offset[2] = 0.0f;
    sceVu0CopyVector(gp4->pos, offset);
    startParticleGenerator(gp4);
    gp5 = new ccParticleGenerator(&BurstSmokeGenerator[7], &BurstSmokeForceField[6], &BurstSmokeForceField[7], &BurstSmokeForceField[8], 0);
    offset[2] += 90.0f;
    sceVu0CopyVector(gp5->pos, offset);
    startParticleGenerator(gp5);
    ccEnemyEffDust(m_pos, 10, 5.0f);
}


#ifdef NON_MATCHING
ccBossEffSpikeRain::ccBossEffSpikeRain(ccChar* ch, ccChar* master, void (*funcCB)(ccChar*, float*, int))
{
    int i;
    SPIKE_T* tbl;
    ccStream* ccscEff;
    ccClumpChunk* spikeChunk;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR base;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR tposP;
    sceVu0FVECTOR posP;
    float height;
    float rotZ;
    float rotY;
    float rad;

    tbl = m_spikeTbl;
    ccscEff = ccStream::GetCCSAdrs("xeffect");
    spikeChunk = static_cast<ccClumpChunk*>(ccscEff->GetChunkAdrsF("CMP_ex71body2", 0));
    sceVu0CopyVector(tpos, ch->pos);
    height = ch->base->height;
    sceVu0CopyVector(base, tpos);
    base[2] += 500.0f + height;
    tpos[2] += height / 2.0f;
    sceVu0CopyVector(m_tpos, tpos);
    ccTransPosW2P(m_tposP, tpos);
    m_dmg = 0;
    m_targetChar = ch;
    m_master = master;
    m_fallSEOne = 1;
    m_funcCB = funcCB;
    for (i = 0; i < 32; tbl++, i++) {
        tbl->spike.Init(spikeChunk);
        tbl->transparency = 1.0f;
        tbl->status = 0;
        tbl->interval = i * 60 / 32;
        tbl->rot = 0.0f;
        ClearVector(offset);
        offset[0] = 200.0f;
        sceVu0UnitMatrix(mat);
        rad = ccRandF(3.1415927f);
        if (rad < 0.0f) {
            rad += 3.1415927f;
        }
        sceVu0RotMatrixY(mat, mat, rad);
        sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(tbl->pos, base, offset);
        sceVu0CopyVector(pos, tbl->pos);
        ccTransPosW2P(posP, pos);
        ccTransPosW2P(tposP, tpos);
        rotY = atan2(posP[2] - tposP[2], ccGetDist(tposP, posP));
        rotZ = ccGetDirc(posP, tposP);
        ClearVector(offset);
        offset[0] = 50.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, rotY);
        sceVu0RotMatrixZ(mat, mat, rotZ);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(tbl->velocity, mat, offset);
    }
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__18ccBossEffSpikeRainFP6ccCharP6ccCharPFP6ccCharPfi_v);
#endif

ccBossEffSpikeRain::SPIKE_T::~SPIKE_T()
{
}

ccBossEffSpikeRain::SPIKE_T::SPIKE_T()
{
}

void ccBossEffSpikeRain::Draw()
{
    SPIKE_T* tbl;
    int i;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR tposP;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR tpos;
    float rotX;
    float rotZ;
    int bAllEnd;
    sceVu0FVECTOR offset;
    float t;

    bAllEnd = 1;
    sceVu0CopyVector(tpos, m_tpos);
    ccTransPosW2P(tposP, tpos);
    if (!ccCheckTarget(m_targetChar) || m_targetChar->condition.dead) {
        tbl = m_spikeTbl;
        i = 32;
        while (i--) {
            if (tbl->status != 3) {
                tbl->status = 2;
            }
            tbl++;
        }
    }
    i = 32;
    tbl = m_spikeTbl;
    while (i--) {
        if (tbl->status == 3) {
            tbl++;
            continue;
        }
        bAllEnd = 0;
        ccTransPosW2P(posP, tbl->pos);
        sceVu0UnitMatrix(mat);
        mat[0][0] = mat[1][1] = mat[2][2] = 0.25f;
        rotX = atan2(posP[2] - tposP[2], ccGetDist(posP, tposP));
        rotZ = ccGetDirc(posP, tposP);
        sceVu0RotMatrixX(mat, mat, -1.5707964f);
        sceVu0RotMatrixX(mat, mat, rotX);
        sceVu0RotMatrixZ(mat, mat, rotZ);
        sceVu0TransMatrix(mat, mat, tbl->pos);
        tbl->spike.SetTransparency(tbl->transparency);
        SetFrameMatrix(&tbl->spike, mat);
        tbl->spike.Draw();
        if (tbl->status == 0) {
            if (tbl->interval-- < 0) {
                tbl->interval = 0;
                tbl->status = 1;
                if (i == 31) {
                    ccSeOn3DNote(57, tbl->pos, 57);
                }
            }
        }
        else if (tbl->status == 1) {
            ccTransPosW2P(posP, tbl->pos);
            if (ccGetDist3D(posP, tposP) > 50.0f) {
                ClearVector(offset);
                offset[0] = 50.0f;
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixY(mat, mat, rotX);
                sceVu0RotMatrixZ(mat, mat, rotZ);
                sceVu0RotMatrixZ(mat, mat, -1.5707964f);
                sceVu0ApplyMatrix(offset, mat, offset);
                sceVu0AddVector(posP, posP, offset);
                ccTransPosP2W(tbl->pos, posP);
            }
            else {
                tbl->status = 2;
                if (m_funcCB) {
                    m_funcCB(m_targetChar, tbl->pos, i);
                }
            }
        }
        else if (tbl->status == 2) {
            t = tbl->transparency;
            t -= 0.06666667f;
            if (t < 0.0f) {
                t = 0.0f;
                tbl->status = 3;
            }
            tbl->transparency = t;
        }
        tbl++;
    }
    if (bAllEnd) {
        m_bEnabled = 0;
    }
}

#ifdef NON_MATCHING
ccBossEffLaserShot::ccBossEffLaserShot(float* sp, float* ep, float v)
{
    ccStream* ccsc;
    float offset[4];
    sceVu0FMATRIX mat;
    float spP[4];
    float epP[4];
    float rotY;
    float rotZ;

    ccsc = ccStream::GetCCSAdrs("xeffect");
    m_laser = new ccClump(ccsc, "CMP_ex31les0");
    sceVu0CopyVector(m_pos, sp);
    sceVu0CopyVector(m_sp, sp);
    sceVu0CopyVector(m_ep, ep);
    ccTransPosW2P(spP, sp);
    ccTransPosW2P(epP, ep);
    rotY = atan2f(spP[2] - epP[2], ccGetDist(spP, epP));
    rotZ = ccGetDirc(spP, epP);
    ClearVector(offset);
    offset[0] = v;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, rotY);
    sceVu0RotMatrixZ(mat, mat, rotZ);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0ApplyMatrix(m_velocity, mat, offset);
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__18ccBossEffLaserShotFPfPff);
#endif

ccBossEffLaserShot::~ccBossEffLaserShot()
{
    delete m_laser;
}

#ifdef NON_MATCHING

void ccBossEffLaserShot::Draw()
{
    sceVu0FMATRIX mat;
    float rotX;
    float rotZ;
    float spP[4];
    float epP[4];
    float sp[4];
    float ep[4];

    ccTransPosW2P(spP, m_sp);
    ccTransPosW2P(epP, m_ep);
    rotX = atan2f(spP[2] - epP[2], ccGetDist(spP, epP));
    rotZ = ccGetDirc(spP, epP);
    sceVu0UnitMatrix(mat);
    mat[2][2] = mat[1][1] = mat[0][0] = 0.1f;
    sceVu0RotMatrixX(mat, mat, -1.5707964f);
    sceVu0RotMatrixX(mat, mat, rotX);
    sceVu0RotMatrixZ(mat, mat, rotZ);
    sceVu0TransMatrix(mat, mat, m_pos);
    SetFrameMatrix(m_laser, mat);
    m_laser->Draw();
    sceVu0CopyVector(sp, m_sp);
    sceVu0CopyVector(ep, m_pos);
    if (ccHitCheckLM(sp, ep, 0x20000000) != -1.0f) {
        float spd[4];
        float rot[4];
        float v;

        ClearVector(rot);
        ClearVector(spd);
        spd[2] = 5.0f;
        ccParticleExplode(ep, spd, 5.0f, 1);
        spd[2] = 2.0f;
        ccParticleExplode(ep, spd, 5.0f, 1);
        rot[0] = DEG2RAD(-0x4000);
        rot[2] = ccRandF(3.1415927f);
        v = 45.0f;
        effSmokeRock(ep, rot, v, 2, 2, -1);
        m_bEnabled = 0;
    }
    ccTransPosW2P(m_pos, m_pos);
    sceVu0AddVector(m_pos, m_pos, m_velocity);
    ccTransPosP2W(m_pos, m_pos);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__18ccBossEffLaserShotFv);
#endif

ccBossEffLightBallShock::~ccBossEffLightBallShock()
{
    delete m_dome;
}

void ccBossEffLightBallShock::Draw()
{
    sceVu0FVECTOR s;
    sceVu0FVECTOR d;
    float t;
    sceVu0FVECTOR r;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR spd;
    float scale;
    float v;
    sceVu0FMATRIX mat;
    int i;

    ClearVector(s);
    ClearVector(d);
    s[0] = s[1] = s[2] = m_scale;
    m_dome->SetMatrix_PosRotZYXScale(m_pos, d, s);
    m_dome->SetTransparency(m_transparency);
    m_dome->Draw();
    m_scale += 3.3333333f;
    t = m_transparency - 0.033333335f;
    if (t < 0.0f) {
        m_bEnabled = 0;
    }
    m_transparency = t;
    if (m_actCount-- <= 0) {
        m_actCount = ccRand() & 15;
        for (i = 0; i < 8; i++) {
            sceVu0CopyVector(pos, m_pos);
            ClearVector(offset);
            ClearVector(spd);
            offset[0] = fabs(ccRandF(1000.0f));
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
            sceVu0ApplyMatrix(offset, mat, offset);
            sceVu0AddVector(pos, pos, offset);
            ClearVector(r);
            v = 15.0 + fabs(ccRandF(45.0f));
            r[0] = DEG2RAD(-0x4000);
            scale = 1.0 + fabs(ccRandF(20.0f));
            ccParticleExplode(pos, spd, scale, i & 1);
            effSmoke(pos, spd, scale, 30, 31, 512, 32);
            effSmokeRock(pos, r, v, 0, 1, -1);
        }
    }
}

#ifdef NON_MATCHING
ccBossEffStarDustFlash::ccBossEffStarDustFlash(float* p, float* tp)
{
    ccStream* ccsc;
    ccClutChunk* clut;
    ccEffChunk* chunk;
    ccEff* eff;
    STAR_T* tbl;
    int i;
    int n;
    sceVu0FVECTOR offset;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR pos;

    ccsc = ccStream::GetCCSAdrs("particle");
    chunk = (ccEffChunk*)ccsc->GetChunkAdrsF("EFF_x000", 0);
    clut = static_cast<ccClutChunk*>(ccsc->GetChunkAdrsF("CLT_x000c7", 0));
    n = 64;
    tbl = new STAR_T[n];
    m_tblNum = n;
    m_starTbl = tbl;
    m_actCount = 0;
    m_actProccess = 0;
    sceVu0CopyVector(pos, p);
    pos[2] += 200.0f;
    sceVu0CopyVector(m_pos, pos);
    sceVu0CopyVector(m_cp, pos);
    eff = &m_star;
    eff->Init(chunk, 1);
    eff->tex.clutChunk = clut;
    eff->scaleX = eff->scaleY = 10.0f;
    eff->color = 0x80E0FFFF;
    eff->SetBlendType(1);
    for (i = 0; i < n; tbl++, i++) {
        ClearVector(offset);
        offset[0] = 400.0f + ccRandF(100.0f);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, ccRandF(3.1415927f));
        sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(tbl->p, pos, offset);
        sceVu0CopyVector(tbl->bp, tbl->p);
        tbl->interval = (i / 5) * 5;
        tbl->status = 0;
        tbl->transparency = 1.0f;
        tbl->scale = 40.0f;
        tbl->velocity = 0.0f;
    }
    m_energy.Init((ccEffChunk*)ccsc->GetChunkAdrsF("EFF_x000", 0), 1);
    m_energy.tex.clutChunk = clut;
    m_energy.color = 0x80E0FFFF;
    m_energy.scaleX = m_energy.scaleY = 0.0f;
    m_eScale = 0.0f;
    m_transparency = 1.0f;
    m_energyUp = 0;
    m_oldCamID = camID;
    sceVu0CopyVector(m_targetPos, tp);
    tp[2] += 3000.0f;
    sceVu0CopyVector(m_camPos, tp);
    m_camV = -5.0f;
    m_camA = -4.9f;
    m_camRot = 0.0f;
    m_effRain = 0;
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__22ccBossEffStarDustFlashFPfPf);
#endif

ccBossEffStarDustFlash::~ccBossEffStarDustFlash()
{
    // Retail releases this array through scalar delete.
    delete m_starTbl;
    delete m_effRain;
}

void ccBossEffStarDustFlash::Draw()
{
    switch (m_actProccess) {
    case 0:
        _Generate();
        break;
    case 1:
        _Birst();
        break;
    case 2:
        _CameraDown();
        break;
    case 3:
        _Fall();
        break;
    default:
        m_bEnabled = 0;
        break;
    }
}


INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit3747);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit3866_6AA980);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4050);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4085);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4086);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4087);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4088);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4187);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4388);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4478);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4479);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4562);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4677);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4678);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4679);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4775);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4887);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit4955);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5121);

#ifdef NON_MATCHING
void ccBossEffStarDustFlash::_Generate()
{
    char allEnd;
    char allGen;
    char allUp;
    int i;
    int n;
    STAR_T* tbl;
    ccEff* eff;
    float s;
    sceVu0FVECTOR p0;
    sceVu0FVECTOR p1;

    allEnd = 1;
    allUp = 1;
    n = m_tblNum;
    tbl = m_starTbl;
    eff = &m_star;
    if (cmn_bossCam->ResetFlg == 5) {
        sceVu0CopyVector(cmn_bossCam->CamView, m_cp);
    }
    if (m_energyUp >= m_tblNum / 3) {
        if (m_actCount++ < 60) {
            m_cp[2] += (3000.0f - m_cp[2]) / 60.0f;
        }
    }
    for (i = 0; i < n; tbl++, i++) {
        switch (tbl->status) {
        case 0:
            if (tbl->interval-- < 0) {
                tbl->status++;
                tbl->interval = 0;
            }
            break;
        case 1:
            s = tbl->scale;
            s -= 8.0f;
            if (s < 10.0f) {
                s = 10.0f;
                m_energyUp++;
                tbl->status = 3;
                tbl->interval = 60;
                tbl->velocity = -45.0f;
            }
            tbl->scale = s;
            break;
        case 2:
            break;
        case 3:
            tbl->p[2] += (3000.0f - (tbl->p[2] - tbl->bp[2])) / 60.0f;
            if (tbl->interval-- < 0) {
                tbl->interval = (i >> 2) * 5;
                tbl->status++;
                ccTransPosW2P(p0, tbl->p);
                ccTransPosW2P(p1, m_cp);
                tbl->dist3D = ccGetDist3D(p0, p1);
            }
            break;
        case 4:
            break;
        case 5:
            if (tbl->interval-- < 0) {
                tbl->interval = 45;
                tbl->status++;
                ccBossEffThunder3Create(reinterpret_cast<float(*)[4]>(tbl->p), &m_cp, 1.0f, 15, 1, 1);
            }
            break;
        case 6:
            if (tbl->interval-- < 0) {
                _Concentrate(tbl);
            }
            break;
        }
        if (tbl->status != 7) {
            allEnd = 0;
        }
        if (tbl->status != 4) {
            allUp = 0;
        }
        if (tbl->status > 0) {
            eff->transparency = tbl->transparency;
            eff->scaleX = eff->scaleY = tbl->scale;
            eff->Draw(tbl->p, 0);
        }
    }
    if (m_eScale) {
        ccEff* eff = &m_energy;
        eff->scaleX = eff->scaleY = m_eScale;
        eff->Draw(m_cp, 0);
    }
    if (allUp) {
        tbl = m_starTbl;
        for (i = 0; i < m_tblNum; tbl++, i++) {
            tbl->interval = (i >> 2) * 5;
            tbl->status = 5;
        }
    }
    if (allEnd) {
        m_actProccess++;
        m_actCount = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", _Generate__22ccBossEffStarDustFlashFv);
#endif

void ccBossEffStarDustFlash::_Concentrate(STAR_T* star)
{
    sceVu0FVECTOR offset;
    sceVu0FMATRIX mat;
    float tan;
    float dirc;
    float dist;
    float dist3D;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR tposP;
    float t;
    sceVu0FVECTOR d;
    sceVu0FVECTOR param;
    int type;

    ccTransPosW2P(posP, star->p);
    ccTransPosW2P(tposP, m_cp);
    dirc = ccGetDirc(posP, tposP);
    dist = ccGetDist(posP, tposP);
    dist3D = ccGetDist3D(posP, tposP);
    tan = atan2f(posP[2] - tposP[2], dist);
    if (tan < -3.1415927f) {
        tan += 6.2831855f;
    }
    if (tan > 3.1415927f) {
        tan -= 6.2831855f;
    }
    if (dist3D > 25.0f) {
        ClearVector(offset);
        offset[0] = 25.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, tan);
        sceVu0RotMatrixZ(mat, mat, dirc);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(posP, posP, offset);
        ccTransPosP2W(star->p, posP);
        t = star->dist3D <= 0.0f ? 0.0f : dist3D / star->dist3D;
        if (t < 0.0f) {
            t = 0.0f;
        }
        star->transparency = t;
        return;
    }
    star->status++;
    ClearVector(param);
    ClearVector(d);
    d[0] = ccRandF(3.1415927f);
    d[2] = ccRandF(3.1415927f);
    type = ccRand() & 7;
    param[0] = 0.5f;
    param[1] = 1.0f;
    param[3] = 40.0f;
    ccBossEffAutoSamonRingCreate(star->p, d, param, type + 190);
    star->transparency = 0.0f;
    m_eScale += 200.0f / m_tblNum;
}

inline void FlashScreen(int time, int color)
{
    scFadeDef->EntryFlash(time, color, 0.0f, 0.0f, 512.0f, 384.0f);
}

void ccBossEffStarDustFlash::_Birst()
{
    ccEff* eff;

    if (m_actCount++ == 15) {
        FlashScreen(15, 0x80E0FFFF);
        m_actProccess++;
    }
    eff = &m_energy;
    eff->scaleX = eff->scaleY = m_eScale;
    eff->Draw(m_cp, 0);
}


void ccBossEffStarDustFlash::_CameraDown()
{
    float h;
    sceVu0FVECTOR centerPos;
    sceVu0FVECTOR centerPosP;
    sceVu0FVECTOR tposP;
    float centerDirc;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR cp;
    sceVu0FVECTOR vp;
    sceVu0FVECTOR camRot;
    float rot;

    h = m_camPos[2] + m_camV;
    if (h < 200.0f) {
        m_actProccess++;
        m_effRain = new ccBossEffLaserRain(m_targetPos);
        ClearVector(centerPos);
        ccTransPosW2P(centerPosP, centerPos);
        ccTransPosW2P(tposP, m_targetPos);
        centerDirc = ccGetDirc(tposP, centerPosP);
        ClearVector(offset);
        offset[0] = 2000.0f;
        offset[2] = 110.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, centerDirc);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(cp, tposP, offset);
        ccTransPosP2W(cp, cp);
        sceVu0CopyVector(vp, m_targetPos);
        vp[2] += 300.0f;
        cmn_bossCam->SetFreeCamPosView(cp, vp);
        return;
    }
    m_camPos[2] = h;
    m_camV += m_camA;
    cmn_bossCam->SetFreeCamPosView(m_camPos, m_targetPos);
    rot = m_camRot;
    ClearVector(camRot);
    camRot[0] = rot;
    cameraSetRot(camRot, 3);
    rot += 1.5707964f;
    if (rot > 3.1415927f) {
        rot -= 6.2831855f;
    }
    m_camRot = rot;
}

void ccBossEffStarDustFlash::_Fall()
{
    float v[4];

    m_effRain->Draw();
    if (!m_effRain->m_bEnabled) {
        m_actProccess++;
    }
    v[0] = v[1] = v[2] = 50.0f;
    v[3] = 1.0f;
    cmn_bossCam->QuakeCam(v);
}

#ifdef NON_MATCHING
ccBossEffThunder3::ccBossEffThunder3(float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int type)
{
    ccStream* ccsc;
    ccClumpChunk* cmp;
    ccClutChunk* clt;

    ccsc = ccStream::GetCCSAdrs("particle");
    char* cltstr[2] = { "CLT_x012", "CLT_x012c1" };
    if (type < 0) {
        type = 0;
    }
    else if (type >= 2) {
        type = 1;
    }
    cmp = static_cast<ccClumpChunk*>(ccsc->GetChunkAdrsF("CMP_x012", 0));
    clt = static_cast<ccClutChunk*>(ccsc->GetChunkAdrsF(cltstr[type], 0));
    m_spSync = 0;
    m_epSync = 0;
    sceVu0CopyVector(m_sp, *sp);
    sceVu0CopyVector(m_ep, *ep);
    switch (sync) {
    case 1:
        m_spSync = sp;
        break;
    case 2:
        m_epSync = ep;
        break;
    case 3:
        m_spSync = sp;
        m_epSync = ep;
        break;
    }
    m_thunder.Init(cmp);
    m_thunder.ChangeClut(clt, static_cast<ccClutChunk*>(0));
    m_transparency = 1.0f;
    m_anmIndex = 0;
    m_actProccess = 0;
    m_life = life;
    m_tblNum = 8;
    m_scale = scale;
    m_coTbl = new CONNECTION_T[m_tblNum];
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__17ccBossEffThunder3FPA4_fPA4_ffiii);
#endif

ccBossEffThunder3::~ccBossEffThunder3()
{
    delete[] m_coTbl;
}

#ifdef NON_MATCHING
void ccBossEffThunder3::Draw()
{
    CONNECTION_T* tbl;
    int i;
    int m;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR o;
    float rotz;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR sp;
    sceVu0FVECTOR ep;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR tposP;
    CONNECTION_T* nco;
    CONNECTION_T* co;
    float tan;
    float dircZ;
    float dist;
    float dist3D;
    float scale;
    float transparency;
    ccClump* bow;
    float t;

    tbl = m_coTbl;
    transparency = m_transparency;
    bow = &m_thunder;
    sceVu0CopyVector(sp, m_sp);
    sceVu0CopyVector(ep, m_ep);
    if (m_spSync) {
        sceVu0CopyVector(sp, *m_spSync);
    }
    if (m_epSync) {
        sceVu0CopyVector(ep, *m_epSync);
    }
    m = m_tblNum;
    ccTransPosW2P(posP, sp);
    ccTransPosW2P(tposP, ep);
    dist3D = ccGetDist3D(posP, tposP);
    dist3D /= m;
    dircZ = ccGetDirc(posP, tposP);
    tan = atan2f(posP[2] - tposP[2], ccGetDist(posP, tposP));
    for (i = 0; i < m; tbl++, i++) {
        ClearVector(offset);
        offset[0] = i * dist3D;
        ClearVector(o);
        o[1] = ccRandF(200.0f);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixX(mat, mat, ccRandF(3.1415927f));
        sceVu0ApplyMatrix(o, mat, o);
        sceVu0AddVector(offset, offset, o);
        rotz = ccRandF(3.1415927f);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, tan);
        sceVu0RotMatrixZ(mat, mat, dircZ);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(tbl->pos, sp, offset);
    }
    sceVu0CopyVector(m_coTbl[0].pos, sp);
    sceVu0CopyVector(m_coTbl[m_tblNum - 1].pos, ep);
    co = m_coTbl;
    nco = co + 1;
    scale = m_scale;
    for (i = 0; i < m_anmIndex - 1; co++, nco++, i++) {
        ccTransPosW2P(posP, co->pos);
        ccTransPosW2P(tposP, nco->pos);
        dircZ = ccGetDirc(posP, tposP);
        dist = ccGetDist(posP, tposP);
        dist3D = ccGetDist3D(posP, tposP);
        tan = atan2f(co->pos[2] - nco->pos[2], dist);
        if (tan < -3.1415927f) {
            tan += 6.2831855f;
        }
        if (tan > 3.1415927f) {
            tan -= 6.2831855f;
        }
        sceVu0UnitMatrix(mat);
        mat[0][0] = scale;
        mat[1][1] = 0.0011111111f * dist3D;
        mat[2][2] = scale;
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0RotMatrixY(mat, mat, tan);
        sceVu0RotMatrixZ(mat, mat, dircZ);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0TransMatrix(mat, mat, co->pos);
        SetFrameMatrix(bow, mat);
        bow->SetTransparency(transparency);
        bow->Draw();
    }
    if (m_anmIndex == m_tblNum) {
        if (m_life > 0) {
            m_life--;
            return;
        }
        t = m_transparency - 0.033333335f;
        if (t < 0.0f) {
            t = 0.0f;
            m_bEnabled = 0;
        }
        m_transparency = t;
        return;
    }
    m_anmIndex++;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__17ccBossEffThunder3Fv);
#endif


#ifdef NON_MATCHING
ccBossEffEnergyGrow::ccBossEffEnergyGrow(float* pos, float* gp, float* vp, float* rp, float* fp, int life, int type)
{
    int n;
    ENERGY_T* tbl;
    ccStream* ccscPtcl;
    ccEffChunk* eff;
    ccClutChunk* clt;
    char* cltStr;

    n = gp[2];
    tbl = new ENERGY_T[n];
    memset(tbl, 0, sizeof(ENERGY_T) * n);
    m_tblNum = n;
    m_energyTbl = tbl;
    sceVu0CopyVector(m_pos, pos);
    m_genV = gp[0];
    m_genA = gp[1];
    m_genRnd = gp[3];
    m_movV = vp[0];
    m_movA = vp[1];
    m_movMax = vp[2];
    m_movRnd = vp[3];
    m_radius = rp[0];
    m_radV = rp[1];
    m_radMax = rp[2];
    m_radRnd = rp[3];
    m_fadeIn = fp[0];
    m_noFade = fp[1];
    m_fadeOut = fp[2];
    m_fadeRnd = fp[3];
    m_life = life;
    ccscPtcl = ccStream::GetCCSAdrs("particle");
    eff = (ccEffChunk*)ccscPtcl->GetChunkAdrsF("EFF_x005", 0);
    cltStr = 0;
    if (type >= 134 && type < 141) {
        char* c[7] = { "CLT_x005", "CLT_x005c1", "CLT_x005c2", "CLT_x005c3", "CLT_x005c4", "CLT_x005c5", "CLT_x005c6" };
        cltStr = c[type - 134];
    }
    if (cltStr) {
        clt = (ccClutChunk*)ccscPtcl->GetChunkAdrsF(cltStr, 0);
    }
    m_energy.Init(eff, 1);
    // Retail leaves the CLUT pointer unset for types outside the table.
    m_energy.tex.clutChunk = clt;
    m_energy.scaleX = m_energy.scaleY = 5.0f;
    _Entry(1);
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__19ccBossEffEnergyGrowFPfPfPfPfPfii);
#endif

ccBossEffEnergyGrow::~ccBossEffEnergyGrow()
{
    delete[] m_energyTbl;
}

void ccBossEffEnergyGrow::Draw()
{
    int i;
    ENERGY_T* tbl;
    ccEff* eff;
    float t;
    int allend;
    float movA;
    float movMax;
    float movV;

    eff = &m_energy;
    allend = 1;
    movA = m_movA;
    movMax = m_movMax;
    movV = m_movV;
    tbl = m_energyTbl;
    for (i = 0; i < m_tblNum; tbl++, i++) {
        if (tbl->status) {
            allend = 0;
            eff->transparency = tbl->transparency;
            eff->Draw(tbl->pos, tbl->anmIndex);
            tbl->pos[2] += tbl->velocity;
            tbl->velocity += movA;
            if (movV < movMax && tbl->velocity > movMax) {
                tbl->velocity = movMax;
            }
        }
        switch (tbl->status) {
        case 1:
            t = tbl->transparency;
            t += 1.0f / tbl->fadeIn;
            if (t > 1.0f) {
                t = 1.0f;
                tbl->status++;
            }
            tbl->transparency = t;
            break;
        case 2:
            t = tbl->noFade;
            t -= 1.0f;
            if (t < 0.0f) {
                t = 0.0f;
                tbl->status++;
            }
            tbl->noFade = t;
            break;
        case 3:
            t = tbl->transparency;
            t -= 1.0f / tbl->fadeOut;
            if (t < 0.0f) {
                t = 0.0f;
                tbl->status = 0;
            }
            tbl->transparency = t;
            break;
        }
    }
    if (m_life) {
        _Entry(m_genV);
    }
    if (m_genA) {
        m_genV += m_genA;
    }
    if (m_genRnd) {
        m_genV = m_genV * ccRandF(1.0f, m_genRnd);
    }
    if (m_genV < 0) {
        m_genV = -m_genV;
    }
    if (m_radius < m_radMax) {
        m_radius += m_radV;
    }
    if (m_life > 0) {
        m_life--;
    }
    if (m_life <= 0 && allend) {
        m_bEnabled = 0;
    }
}

void ccBossEffEnergyGrow::_Entry(int n)
{
    int i;
    int k;
    int index;
    int tblNum;
    float pos[4];
    float offset[4];
    sceVu0FMATRIX mat;
    float radius;
    float velocity;
    float movRnd;
    ENERGY_T* tbl;
    float radRnd;
    float rnd;
    int fadeIn;
    int fadeOut;
    int noFade;
    float fadeRnd;

    index = 0;
    tblNum = m_tblNum;
    radius = m_radius;
    velocity = m_movV;
    movRnd = m_movRnd;
    tbl = m_energyTbl;
    radRnd = m_radRnd;
    fadeIn = m_fadeIn;
    fadeOut = m_fadeOut;
    noFade = m_noFade;
    fadeRnd = m_fadeRnd;
    sceVu0CopyVector(pos, m_pos);
    for (i = 0; i < n; i++) {
        for (k = index; k < tblNum; k++) {
            if (tbl->status == 0) {
                rnd = radRnd + fabs(ccRandF(1.0f - radRnd));
                ClearVector(offset);
                offset[0] = radius * rnd;
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
                sceVu0ApplyMatrix(offset, mat, offset);
                sceVu0AddVector(tbl->pos, pos, offset);
                rnd = 1.0f;
                if (movRnd) {
                    if (movRnd == 1.0f) {
                        rnd = fabs(ccRandF(1.0f));
                    }
                    else {
                        rnd = movRnd + fabs(ccRandF(1.0f - movRnd));
                    }
                }
                tbl->velocity = velocity * rnd;
                rnd = 1.0f;
                if (fadeRnd) {
                    if (fadeRnd == 1.0f) {
                        rnd = fabs(ccRandF(1.0f));
                    }
                    else {
                        rnd = fadeRnd + fabs(ccRandF(1.0f - fadeRnd));
                    }
                }
                tbl->fadeIn = fadeIn * rnd;
                tbl->noFade = noFade * rnd;
                tbl->fadeOut = fadeOut * rnd;
                tbl->status = 1;
                tbl->transparency = 1.0f;
                index++;
                tbl++;
                break;
            }
            index++;
            tbl++;
        }
    }
}

ccBossEffFlush::~ccBossEffFlush()
{
    delete m_corona;
    m_corona = 0;
}

void ccBossEffFlush::Draw()
{
    ccEff* eff;

    eff = m_corona;
    eff->scaleX = eff->scaleY = m_scale;
    eff->SetRenderState(S_ZENABLE, 0);
    eff->color = 0x80E0FFFF;
    eff->Draw(m_pos, 0);
    m_scale += (m_es - m_ss) / 10.0f;
    if (m_scale < m_es) {
        m_scale = m_ss;
        m_bEnabled = 0;
    }
}

#ifdef NON_MATCHING
ccBossEffRefrectionLaser::ccBossEffRefrectionLaser(float* sp, float* ep, ccChar** refChar, int tpNum, void (*func)(ccChar*))
{
    CONNECTION_T* co;
    float t;
    ccStream* ccscEff;

    m_refNum = tpNum + 2;
    m_refIndex = 1;
    m_spd = 200.0f;
    m_func = func;
    m_refCharTbl = new ccChar*[tpNum];
    memcpy(m_refCharTbl, refChar, tpNum * sizeof(ccChar*));
    m_refPoints = new float[tpNum + 2][4];
    for (int i = 1; i < tpNum + 1; i++) {
        sceVu0CopyVector(m_refPoints[i], m_refCharTbl[i - 1]->pos);
    }
    sceVu0CopyVector(m_refPoints[0], sp);
    sceVu0CopyVector(m_refPoints[tpNum + 1], ep);
    co = m_connection;
    t = 1.0f;
    for (int i = 0; i < 16; co++, i++) {
        sceVu0CopyVector(co->pos, sp);
        co->transparency = t;
        t -= 0.0625f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        co->coStatus = 0;
    }
    ccscEff = ccStream::GetCCSAdrs("xeffect");
    m_laserBlue = new ccObj(ccscEff, "OBJ_ex31les1");
    SetObjBlendType(m_laserBlue, 1);
    m_laserWhite = new ccObj(ccscEff, "OBJ_ex31les0");
    m_anmHead = new ccAnm;
    m_anmHead->SetAnm(ccscEff, "ANM_ex31les3", 0);
    m_anmHead->SetBlendType(1);
    m_cmpHead = new ccClump(ccscEff, "CMP_ex31les3");
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__24ccBossEffRefrectionLaserFPfPfPP6ccChariPFP6ccChar_v);
#endif

ccBossEffRefrectionLaser::~ccBossEffRefrectionLaser()
{
    delete[] m_refCharTbl;
    delete[] m_refPoints;
    delete m_laserBlue;
    delete m_laserWhite;
    delete m_anmHead;
    delete m_cmpHead;
}

#ifdef NON_MATCHING
void ccBossEffRefrectionLaser::Draw()
{
    CONNECTION_T* co;
    sceVu0FVECTOR spP;
    sceVu0FVECTOR npP;
    sceVu0FMATRIX mat;
    float s;
    ccObj* laserBlue;
    ccObj* laserWhite;
    sceVu0FMATRIX matAnm;
    sceVu0FMATRIX matObj;

    co = m_connection;
    laserBlue = m_laserBlue;
    laserWhite = m_laserWhite;
    if (co->coStatus == 0) {
        ccTransPosW2P(spP, co->pos);
        ccTransPosW2P(npP, (co + 1)->pos);
        sceVu0UnitMatrix(mat);
        sceVu0UnitMatrix(matObj);
        sceVu0UnitMatrix(matAnm);
        sceVu0RotMatrixX(mat, mat, atan2f(spP[2] - npP[2], ccGetDist(spP, npP)));
        sceVu0RotMatrixZ(mat, mat, ccGetDirc(spP, npP));
        sceVu0TransMatrix(mat, mat, co->pos);
        sceVu0RotMatrixX(matAnm, matAnm, 1.5707964f);
        sceVu0MulMatrix(matAnm, mat, matAnm);
        m_anmHead->AnimateForward();
        SetFrameMatrix(m_anmHead, matAnm);
        m_anmHead->Draw();
        matObj[1][1] = 2.0f;
        matObj[0][0] = 2.0f;
        matObj[2][2] = 3.0f;
        sceVu0RotMatrixX(matObj, matObj, -1.5707964f);
        sceVu0MulMatrix(matObj, mat, matObj);
        SetFrameMatrix(m_cmpHead, matObj);
        m_cmpHead->Draw();
    }
    for (int i = 0; i < 15; co++, i++) {
        if ((co + 1)->coStatus == 0) {
            ccTransPosW2P(spP, co->pos);
            ccTransPosW2P(npP, (co + 1)->pos);
            s = ccGetDist3D(spP, npP) / 2000.0f;
            sceVu0UnitMatrix(mat);
            mat[2][2] = s;
            sceVu0RotMatrixX(mat, mat, -1.5707964f);
            sceVu0RotMatrixX(mat, mat, atan2f(spP[2] - npP[2], ccGetDist(spP, npP)));
            sceVu0RotMatrixZ(mat, mat, ccGetDirc(spP, npP));
            sceVu0TransMatrix(mat, mat, co->pos);
            SetFrameMatrix(laserWhite, mat);
            laserWhite->SetTransparency(co->transparency);
            laserWhite->Draw(1.0f);
            ccDrawEnv::active->SetFogBlend(50.0f, 0xFF0000);
            SetFrameMatrix(laserBlue, mat);
            laserBlue->SetTransparency(co->transparency);
            laserBlue->Draw(1.0f);
            ccDrawEnv::active->ResetFogBlend();
        }
    }
    co = m_connection;
    if (m_refIndex == m_refNum - 1) {
        int allStop = 1;
        ccTransPosW2P(npP, m_refPoints[m_refIndex]);
        for (int i = 0; i < 16; co++, i++) {
            if (co->coStatus == 0) {
                ccTransPosW2P(spP, co->pos);
                if (ccGetDist3D(spP, npP) <= m_spd) {
                    co->coStatus = 1;
                    if (i == 0) {
                        sceVu0FVECTOR spd;
                        sceVu0FVECTOR offset;
                        sceVu0FVECTOR pos;
                        sceVu0FMATRIX mat;
                        sceVu0FVECTOR v;

                        ClearVector(offset);
                        offset[0] = ccRandF(100.0f);
                        sceVu0UnitMatrix(mat);
                        sceVu0RotMatrixY(mat, mat, ccRandF(3.1415927f));
                        sceVu0RotMatrixZ(mat, mat, ccRandF(3.1415927f));
                        sceVu0ApplyMatrix(offset, mat, offset);
                        ccTransPosW2P(pos, co->pos);
                        sceVu0AddVector(pos, pos, offset);
                        ccTransPosP2W(pos, pos);
                        ClearVector(spd);
                        effExplode3(pos, spd, 1.5f, -1);
                        if (cmn_bossCam) {
                            v[0] = v[1] = 35.0f;
                            v[2] = 50.0f;
                            v[3] = 1.0f;
                            cmn_bossCam->QuakeCam(v);
                        }
                    }
                }
                else {
                    allStop = 0;
                }
            }
        }
        if (allStop) {
            OffEnabled();
        }
    }
    else if (co->coStatus == 0) {
        ccTransPosW2P(spP, co->pos);
        ccTransPosW2P(npP, m_refPoints[m_refIndex]);
        if (ccGetDist3D(spP, npP) <= m_spd) {
            sceVu0CopyVector(co->pos, m_refPoints[m_refIndex]);
            if (m_func) {
                m_func(m_refCharTbl[m_refIndex - 1]);
            }
            m_refIndex++;
        }
    }
    co = &m_connection[15];
    for (int i = 15; i > 0; co--, i--) {
        sceVu0CopyVector(co->pos, (co - 1)->pos);
    }
    {
        sceVu0FVECTOR velocity;
        float(*points)[4] = m_refPoints;
        CONNECTION_T* co = m_connection;
        float speed = m_spd;
        float* target = points[m_refIndex];
        sceVu0FVECTOR targetP;
        sceVu0FVECTOR posP;
        sceVu0FMATRIX mat;
        sceVu0FVECTOR offset;

        ccTransPosW2P(posP, co->pos);
        ccTransPosW2P(targetP, target);
        sceVu0UnitMatrix(mat);
        ClearVector(offset);
        offset[0] = speed;
        sceVu0RotMatrixY(mat, mat, atan2f(posP[2] - targetP[2], ccGetDist(posP, targetP)));
        sceVu0RotMatrixZ(mat, mat, ccGetDirc(posP, targetP));
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(velocity, mat, offset);
        if (co->coStatus == 0) {
            ccTransPosW2P(spP, co->pos);
            sceVu0AddVector(spP, spP, velocity);
            ccTransPosP2W(co->pos, spP);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__24ccBossEffRefrectionLaserFv);
#endif

void ccBossEffRefrectionLaser::OffEnabled()
{
    m_bEnabled = 0;
}

ccBossEffWave::~ccBossEffWave()
{
    delete m_anmWave;
}

// Places a frame at pos with no rotation. The name is ours.
static inline void SetFramePos(ccCoord* c, float* pos)
{
    sceVu0UnitMatrix(c->matrix);
    sceVu0TransMatrix(c->matrix, c->matrix, pos);
    c->matCalcSW = 1;
}

void ccBossEffWave::Draw()
{
    int anmEnd;

    anmEnd = m_anmWave->AnimateForward();
    SetFramePos(m_anmWave, m_pos);
    m_anmWave->Draw();
    if (anmEnd) {
        m_bEnabled = 0;
    }
    m_func(m_anmWave, m_pos);
}


#ifdef NON_MATCHING
ccBossEffEnergyGrow2::ccBossEffEnergyGrow2(float* pos)
{
    ccStream* ccsc;
    ccClutChunk* clutR;
    ccClutChunk* clutW;
    ccClutChunk* cltOld;
    ccParticleGenerator* gp;
    ccParticleGeneratorParam* gen;
    ccParticleForceFieldParam* ff;

    sceVu0CopyVector(m_pos, pos);
    ClearVector(m_dirc);
    m_scale = 100.0f;
    m_transparency = 0.0f;
    m_actProccess = 0;
    m_actCount = 0;
    ccsc = ccStream::GetCCSAdrs("particle");
    clutR = (ccClutChunk*)ccsc->GetChunkAdrsF("CLT_x000c1", 0);
    clutW = (ccClutChunk*)ccsc->GetChunkAdrsF("CLT_x000c7", 0);
    cltOld = (ccClutChunk*)ccsc->GetChunkAdrsF("CLT_x000", 0);
    m_effPhoton = new ccEff(ccsc, "EFF_x000", 1);
    m_effPhoton->ChangeClut(clutR, cltOld);
    m_effPhoton->prim &= ~0x20;
    m_effPhoton->SetBlendType(1);
    m_effPhotonW = new ccEff(ccsc, "EFF_x000", 1);
    m_effPhotonW->ChangeClut(clutW, cltOld);
    m_effPhotonW->prim &= ~0x20;
    m_effPhotonW->SetBlendType(1);
    gen = &g_energyChargeGenerator[4];
    ff = &g_energyChargeForceField[5];
    gp = new ccParticleGenerator(gen, ff, &ff[2], 0, 0);
    gp->pTexMod = 108;
    sceVu0CopyVector(gp->pos, m_pos);
    startParticleGenerator(gp);
    m_shock = new ccAnm;
    m_shock->SetAnm(ccsc, "ANM_x501", 0);
    m_shock->SetBlendType(1);
    m_shock->frameSpd = 256;
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__20ccBossEffEnergyGrow2FPf);
#endif

ccBossEffEnergyGrow2::~ccBossEffEnergyGrow2()
{
    delete m_effPhoton;
    delete m_shock;
}

void ccBossEffEnergyGrow2::Draw()
{
    float t = m_transparency;
    ccEff* eff;
    float s[4];
    int anmEnd;

    switch (m_actProccess) {
    case 0:
        t += 0.006666667f;
        if (t > 1.0f) {
            t = 1.0f;
            m_actProccess++;
        }
        m_transparency = t;
        eff = m_effPhoton;
        eff->transparency = t;
        eff->scaleX = eff->scaleY = m_scale;
        eff->Draw(m_pos, 0);
        eff = m_effPhotonW;
        eff->transparency = t;
        eff->scaleX = eff->scaleY = m_scale;
        eff->Draw(m_pos, 0);
        break;
    case 1:
        s[0] = s[1] = s[2] = 5.0f;
        s[3] = 1.0f;
        anmEnd = m_shock->AnimateForward();
        if (!anmEnd) {
            m_shock->SetMatrix_PosRotZYXScale(m_pos, m_dirc, s);
            m_shock->Draw();
        }
        else {
            m_bEnabled = 0;
        }
        m_dirc[1] += 0.17453294f;
        if (m_dirc[1] > 3.1415927f) {
            m_dirc[1] -= 6.2831855f;
        }
        m_dirc[2] += 1.0471976f;
        if (m_dirc[2] > 3.1415927f) {
            m_dirc[2] -= 6.2831855f;
        }
        break;
    }
}

void ccBossEffDrain::Draw()
{
    ccParticleGeneratorParam* gen;
    ccParticleForceFieldParam* ff;

    gen = g_rootDrainGen;
    ff = g_rootDrainFF;
    switch (m_proccess) {
    case 1: {
        ccParticleGenerator* gp;
        m_proccess++;
        gp = new ccParticleGenerator(gen, ff, ff + 1, 0, 0);
        m_pos[2] += 50.0f;
        gp->distSW = 0;
        sceVu0CopyVector(gp->pos, m_pos);
        startParticleGenerator(gp);
        break;
    }
    case 2:
        if (m_count++ == 35) {
            ccParticleGenerator* gp;
            m_proccess++;
            gp = new ccParticleGenerator(gen + 1, ff + 6, 0, 0, 0);
            gp->distSW = 0;
            sceVu0CopyVector(gp->pos, m_pos);
            startParticleGenerator(gp);
            m_count = 0;
            break;
        }
        break;
    case 3:
        if (m_count++ == 60) {
            ccParticleGenerator* gp;
            m_proccess++;
            gp = new ccParticleGenerator(gen + 1, ff + 3, ff + 2, 0, 0);
            gp->distSW = 0;
            sceVu0CopyVector(gp->pos, m_pos);
            startParticleGenerator(gp);
            m_count = 0;
            break;
        }
        break;
    case 4:
        if (m_count++ == 20) {
            ccParticleGenerator* gp;
            m_proccess++;
            gp = new ccParticleGenerator(gen + 2, ff + 4, ff + 2, ff + 5, 0);
            gp->distSW = 0;
            sceVu0CopyVector(gp->pos, m_pos);
            startParticleGenerator(gp);
            m_gp = gp;
            break;
        }
        break;
    case 5:
        if (!ccCheckParticleGenerator(m_gp)) {
            m_gp = 0;
            m_bEnabled = 0;
        }
        break;
    }
}

#ifdef NON_MATCHING
ccBossEffTeraLaser::ccBossEffTeraLaser(float* pos, float* dirc, float* scale, float* tpos, int (*funcCB)(float*))
{
    ccStream* ccsc;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR cpP;
    sceVu0FVECTOR bpP;

    ccsc = ccStream::GetCCSAdrs("x81");
    m_cmpLaser = new ccClump(ccsc, "CMP_ex8efc3");
    sceVu0CopyVector(m_pos, pos);
    sceVu0CopyVector(m_targetPos, tpos);
    sceVu0CopyVector(m_dirc, dirc);
    sceVu0CopyVector(m_scale, scale);
    m_energyGrow = new ccBossEffEnergyGrow2(pos);
    m_laserBlend = 0.0f;
    cameraGetPos(m_camPos, camID);
    cameraGetView(m_camView, camID);
    ccTransPosW2P(posP, m_pos);
    ccTransPosW2P(cpP, m_camPos);
    sceVu0CopyVector(bpP, posP);
    bpP[1] = cpP[1];
    ccTransPosP2W(m_rotBasePos, bpP);
    m_radius = fabs(bpP[1] - posP[1]);
    m_rot = 0.0f;
    m_actCount = 0;
    m_actProccess = 0;
    m_funcCB = funcCB;
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__18ccBossEffTeraLaserFPfPfPfPfPFPf_i);
#endif

ccBossEffTeraLaser::~ccBossEffTeraLaser()
{
    delete m_cmpLaser;
    delete m_energyGrow;
}

#ifdef NON_MATCHING
void ccBossEffTeraLaser::Draw()
{
    ccClump* cmpLaser;
    sceVu0FMATRIX mat;
    int count;

    cmpLaser = m_cmpLaser;
    count = m_actCount++;
    switch (m_actProccess) {
    case 0:
        m_energyGrow->Draw();
        if (count >= 170) {
            sceVu0FVECTOR cp;
            sceVu0FVECTOR vp;
            sceVu0FVECTOR posP;
            ccTransPosW2P(posP, m_pos);
            sceVu0CopyVector(cp, posP);
            cp[0] += 200.0f;
            cp[1] -= 2400.0f;
            cp[2] += 30.0f;
            ccTransPosP2W(cp, cp);
            sceVu0CopyVector(vp, posP);
            vp[0] += 70.0f;
            vp[1] -= 2000.0f;
            ccTransPosP2W(vp, vp);
            scFadeDef->EntryFlash(15, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            m_actCount = 0;
            m_actProccess++;
        }
        break;
    case 1:
        if (count >= 15) {
            if (count < 46) {
                sceVu0FVECTOR cp;
                sceVu0CopyVector(cp, cmn_bossCam->CamPos);
                cp[2] += 33.333332f;
                if (cmn_bossCam->ResetFlg == 5) {
                    sceVu0CopyVector(cmn_bossCam->CamPos, cp);
                }
            }
            else if (count < 61) {
                sceVu0FVECTOR oldPos;
                sceVu0FVECTOR oldView;
                sceVu0FVECTOR vp;
                ccTransPosW2P(oldPos, m_camPos);
                ccTransPosW2P(oldView, m_camView);
                sceVu0CopyVector(vp, cmn_bossCam->CamView);
                ccTransPosW2P(vp, vp);
                vp[1] += (oldPos[1] - oldView[1]) / 15.0f;
                ccTransPosP2W(vp, vp);
                if (cmn_bossCam->ResetFlg == 5) {
                    sceVu0CopyVector(cmn_bossCam->CamView, vp);
                }
            }
            else if (count >= 90) {
                sceVu0FVECTOR tpP;
                sceVu0FVECTOR cpP;
                sceVu0FVECTOR vpP;
                sceVu0CopyVector(cpP, cmn_bossCam->CamPos);
                sceVu0CopyVector(vpP, cmn_bossCam->CamView);
                ccTransPosW2P(cpP, cpP);
                ccTransPosW2P(vpP, vpP);
                ccTransPosW2P(tpP, m_targetPos);
                sceVu0CopyVector(cpP, tpP);
                cpP[1] -= 2500.0f;
                cpP[2] += 174.0f;
                sceVu0CopyVector(vpP, tpP);
                vpP[1] -= 2000.0f;
                vpP[2] += 186.0f;
                sceVu0CopyVector(m_pos, m_targetPos);
                ClearVector(m_dirc);
                m_dirc[0] = -1.5707964f;
                ccTransPosP2W(cpP, cpP);
                ccTransPosP2W(vpP, vpP);
                cmn_bossCam->SetFreeCamPosView(cpP, vpP);
                m_actCount = 0;
                m_actProccess++;
            }
        }
        break;
    case 2:
        if (count == 5) {
            sceVu0FVECTOR d;
            sceVu0FVECTOR param;
            ccEffectElement* eff;
            ClearVector(d);
            param[0] = 0.0f;
            param[1] = 6.6666665f;
            param[2] = 1000.0f;
            param[3] = 1.0f;
            ccBossEffAutoSamonRingCreate(m_targetPos, d, param, 195);
            eff = effExplode3(m_targetPos, d, 0.0f, 0);
            if (eff) {
                eff->SetScaleAnm(0.0f, 4.0f, 15.0f);
            }
        }
        else if (count == 25) {
            sceVu0FVECTOR v;
            sceVu0FVECTOR p;
            float d;
            int i;
            ccEffectElement* eff;
            ccBossEffExplodeCreate(m_targetPos);
            d = 0.0f;
            for (i = 0; i < 3; i++) {
                d += 2.0943952f;
                if (d > 3.1415927f) {
                    d -= 6.2831855f;
                }
                ClearVector(v);
                ccTransPosW2P(p, m_targetPos);
                p[0] += 500.0f * sinf(d);
                p[1] += 500.0f * cosf(d);
                ccTransPosP2W(p, p);
                eff = effExplode3(p, v, 1.0f, 0);
                eff->SetScaleAnm(4.0f, 10.0f, 15.0 * fabs(ccRandF(5.0f)));
            }
        }
        else {
            if (count == 55) {
                ccEffectElement* eff;
                sceVu0FVECTOR v;
                ccBossEffExplode2Create(m_targetPos);
                ClearVector(v);
                eff = effExplode3(m_targetPos, v, 1.0f, 0);
                eff->SetScaleAnm(4.0f, 10.0f, 15.0f);
            }
            else if (count == 85) {
                if (m_funcCB) {
                    m_funcCB(m_targetPos);
                }
            }
            m_scale[0] -= 0.083333336f;
            if (m_scale[0] < 0.0f) {
                m_scale[0] = 0.0f;
                m_actCount = 0;
                m_actProccess++;
            }
            m_scale[1] = m_scale[0];
        }
        {
            sceVu0FVECTOR posP;
            ccTransPosW2P(posP, m_targetPos);
            posP[2] += 2000.0f * m_scale[2];
        }
        break;
    case 3:
        if (count == 60) {
            m_bEnabled = 0;
        }
        break;
    }
    if (m_actProccess) {
        sceVu0UnitMatrix(mat);
        mat[0][0] = m_scale[0];
        mat[1][1] = m_scale[1];
        mat[2][2] = m_scale[2];
        sceVu0RotMatrixX(mat, mat, -1.5707964f);
        sceVu0RotMatrixX(mat, mat, m_dirc[0]);
        sceVu0RotMatrixY(mat, mat, m_dirc[1]);
        sceVu0RotMatrixZ(mat, mat, m_dirc[2]);
        sceVu0CopyVector(mat[3], m_pos);
        SetFrameMatrix(cmpLaser, mat);
        cmpLaser->Draw();
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__18ccBossEffTeraLaserFv);
#endif

#ifdef NON_MATCHING
ccBossEffLaserRain2::ccBossEffLaserRain2(float* tpos, float range, float (*posTbl)[4], int posTblNum)
{
    ccStream* ccscEff;
    int i;

    ccscEff = ccStream::GetCCSAdrs("xeffect");
    m_laserBlue = new ccObj(ccscEff, "OBJ_ex31les1");
    SetObjBlendType(m_laserBlue, 1);
    m_laserWhite = new ccObj(ccscEff, "OBJ_ex31les0");
    m_anmHead = new ccAnm;
    m_anmHead->SetAnm(ccscEff, "ANM_ex31les3", 0);
    m_anmHead->SetBlendType(1);
    m_cmpHead = new ccClump(ccscEff, "CMP_ex31les3");
    sceVu0CopyVector(m_targetPos, tpos);
    m_range = range;
    m_laserNum = posTblNum;
    m_laserTbl = new LASER_T[m_laserNum];
    for (i = 0; i < m_laserNum; i++) {
        sceVu0CopyVector(m_laserTbl[i].sp, posTbl[i]);
        _Init(&m_laserTbl[i]);
        m_laserTbl[i].status = 3;
    }
    _Entry(4);
    m_actCount = 0;
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__19ccBossEffLaserRain2FPffPA4_fi);
#endif

ccBossEffLaserRain2::~ccBossEffLaserRain2()
{
    delete m_laserBlue;
    delete m_laserWhite;
    delete m_anmHead;
    delete m_cmpHead;
    if (m_laserNum > 1) {
        delete[] m_laserTbl;
    }
    else {
        delete m_laserTbl;
    }
}

#ifdef NON_MATCHING
void ccBossEffLaserRain2::Draw()
{
    LASER_T* tbl;
    CONNECTION_T* co;
    sceVu0FMATRIX mat;
    ccObj* laserWhite;
    ccObj* laserBlue;
    ccAnm* anmHead;
    ccClump* cmpHead;
    int coAllHit;
    int laserAllHit;
    int count;
    int laserNum;
    int i;
    int k;
    sceVu0FVECTOR cpP;
    sceVu0FVECTOR npP;
    float rotY;
    float rotZ;

    anmHead = m_anmHead;
    cmpHead = m_cmpHead;
    count = m_actCount++;
    laserNum = m_laserNum;
    laserWhite = m_laserWhite;
    laserBlue = m_laserBlue;
    tbl = m_laserTbl;
    for (i = 0; i < laserNum; tbl++, i++) {
        if (tbl->status < 2) {
            coAllHit = 1;
            co = tbl->co;
            for (k = 0; k < 15; co++, k++) {
                if (co->coStatus != 1 && (co + 1)->coStatus != 1) {
                    if (co->coStatus != 1) {
                        sceVu0CopyMatrix(mat, tbl->coMat);
                    }
                    else {
                        ccTransPosW2P(cpP, co->pos);
                        ccTransPosW2P(npP, (co + 1)->pos);
                        rotY = atan2f(cpP[2] - npP[2], ccGetDist(cpP, npP));
                        rotZ = ccGetDirc(cpP, npP);
                        sceVu0UnitMatrix(mat);
                        mat[2][2] = ccGetDist3D(cpP, npP) / 2000.0f;
                        sceVu0RotMatrixX(mat, mat, -1.5707964f);
                        sceVu0RotMatrixX(mat, mat, rotY);
                        sceVu0RotMatrixZ(mat, mat, rotZ);
                    }
                    sceVu0AddVector(co->pos, co->pos, tbl->velocity);
                    if (co->pos[2] <= 0.0f) {
                        co->coStatus = 1;
                        co->pos[2] = 0.0f;
                        tbl->status = 1;
                        if (k == 0 && !(i & 3)) {
                            _LaserHit(tbl);
                        }
                    }
                    else {
                        coAllHit = 0;
                    }
                    sceVu0TransMatrix(mat, mat, co->pos);
                    SetFrameMatrix(laserWhite, mat);
                    laserWhite->SetTransparency(co->transparency);
                    laserWhite->Draw(1.0f);
                    ccDrawEnv::active->SetFogBlend(50.0f, 0xFF0000);
                    SetFrameMatrix(laserBlue, mat);
                    laserBlue->SetTransparency(co->transparency);
                    laserBlue->Draw(1.0f);
                    ccDrawEnv::active->ResetFogBlend();
                }
            }
            if (tbl->status != 1) {
                sceVu0UnitMatrix(mat);
                sceVu0TransMatrix(mat, mat, tbl->co[0].pos);
                sceVu0MulMatrix(mat, mat, tbl->headMat);
                anmHead->AnimateForward();
                SetFrameMatrix(anmHead, mat);
                anmHead->Draw();
                sceVu0UnitMatrix(mat);
                sceVu0TransMatrix(mat, mat, tbl->co[0].pos);
                sceVu0MulMatrix(mat, mat, tbl->headMat2);
                SetFrameMatrix(cmpHead, mat);
                cmpHead->Draw();
            }
            if (coAllHit) {
                tbl->status = 3;
            }
        }
    }
    if (!(count & 3)) {
        _Entry(8);
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__19ccBossEffLaserRain2Fv);
#endif

#ifdef NON_MATCHING
void ccBossEffLaserRain2::_LaserHit(LASER_T* p)
{
    ccEffectElement* eff;
    float v[4];
    float r[4];

    ClearVector(v);
    eff = effExplode3(p->ep, v, 1.0f, -1);
    eff->SetScaleAnm(1.0f, 4.0f, 15.0f);
    if (m_actCount < 60) {
        ClearVector(r);
        r[1] = DEG2RAD(-0x4000);
        r[2] = ccRandF(3.1415927f);
        effRadiateSomething2(p->ep, r, 45.0f, 4, 4);
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", _LaserHit__19ccBossEffLaserRain2FPQ219ccBossEffLaserRain27LASER_T);
#endif

void ccBossEffLaserRain2::_Init(LASER_T* p)
{
    sceVu0FVECTOR offset;
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR spP;
    sceVu0FVECTOR epP;
    sceVu0FVECTOR laserLen;
    float dirc;
    float radius;
    float spd;
    sceVu0FMATRIX mat;
    float len;
    float rotY;
    float rotZ;
    CONNECTION_T* co;
    int k;

    sceVu0CopyVector(tpos, m_targetPos);
    ClearVector(offset);
    if (m_range == 0.0f) {
        ClearVector(offset);
    }
    else {
        radius = ccRandF(m_range);
        dirc = ccRandF(3.1415927f);
        offset[0] = radius * cosf(dirc);
        offset[1] = radius * sinf(dirc);
        offset[2] = 0.0f;
    }
    sceVu0AddVector(p->ep, tpos, offset);
    ccTransPosW2P(spP, p->sp);
    ccTransPosW2P(epP, p->ep);
    ClearVector(p->dirc);
    p->dirc[1] = atan2f(spP[2] - epP[2], ccGetDist(spP, epP));
    p->dirc[2] = ccGetDirc(spP, epP);
    spd = 200.0f;
    len = 100.0f;
    ClearVector(offset);
    offset[0] = spd;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, p->dirc[1]);
    sceVu0RotMatrixZ(mat, mat, p->dirc[2]);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0ApplyMatrix(p->velocity, mat, offset);
    rotY = atan2f(epP[2] - spP[2], ccGetDist(spP, epP));
    rotZ = ccGetDirc(epP, spP);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, rotY);
    sceVu0RotMatrixZ(mat, mat, rotZ);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    ClearVector(laserLen);
    laserLen[0] = len;
    sceVu0ApplyMatrix(laserLen, mat, laserLen);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, rotY);
    sceVu0RotMatrixZ(mat, mat, rotZ);
    sceVu0UnitMatrix(p->headMat);
    sceVu0RotMatrixX(p->headMat, p->headMat, 1.5707964f);
    sceVu0MulMatrix(p->headMat, mat, p->headMat);
    sceVu0UnitMatrix(p->headMat2);
    p->headMat2[1][1] = 2.0f;
    p->headMat2[0][0] = 2.0f;
    p->headMat2[2][2] = 3.0f;
    sceVu0RotMatrixX(p->headMat2, p->headMat2, -1.5707964f);
    sceVu0MulMatrix(p->headMat2, mat, p->headMat2);
    sceVu0UnitMatrix(p->coMat);
    p->coMat[2][2] = len / 2000.0f;
    sceVu0RotMatrixX(p->coMat, p->coMat, -1.5707964f);
    sceVu0RotMatrixX(p->coMat, p->coMat, rotY);
    sceVu0RotMatrixZ(p->coMat, p->coMat, rotZ);
    sceVu0CopyVector(p->co[0].pos, p->sp);
    p->co[0].transparency = 1.0f;
    p->co[0].coStatus = 0;
    co = &p->co[1];
    for (k = 1; k < 16; co++, k++) {
        co->transparency = 1.0f - (float)k / 16.0f;
        co->coStatus = 0;
        sceVu0AddVector(co->pos, (co - 1)->pos, laserLen);
    }
    p->status = 0;
}

void ccBossEffLaserRain2::_Entry(int num)
{
    LASER_T* p;
    int index;
    int i;
    int k;

    p = m_laserTbl;
    index = 0;
    for (i = 0; i < num; i++) {
        for (k = index; k < m_laserNum; k++) {
            if (p[k].status == 3) {
                _Init(&p[k]);
                index = k + 1;
                break;
            }
        }
    }
}

#ifdef NON_MATCHING
ccBossEffLaserRain::ccBossEffLaserRain(float* tpos)
{
    ccStream* ccscEff;
    int i;

    ccscEff = ccStream::GetCCSAdrs("xeffect");
    m_laserBlue = new ccObj(ccscEff, "OBJ_ex31les1");
    SetObjBlendType(m_laserBlue, 1);
    m_laserWhite = new ccObj(ccscEff, "OBJ_ex31les0");
    m_anmHead = new ccAnm;
    m_anmHead->SetAnm(ccscEff, "ANM_ex31les3", 0);
    m_anmHead->SetBlendType(1);
    m_cmpHead = new ccClump(ccscEff, "CMP_ex31les3");
    sceVu0CopyVector(m_targetPos, tpos);
    for (i = 0; i < 32; i++) {
        _Init(&m_laserTbl[i]);
        m_laserTbl[i].status = 3;
    }
    _Entry(4);
    m_actCount = 0;
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__18ccBossEffLaserRainFPf);
#endif

ccBossEffLaserRain::~ccBossEffLaserRain()
{
    delete m_laserWhite;
    delete m_laserBlue;
    delete m_anmHead;
    delete m_cmpHead;
}

#ifdef NON_MATCHING
void ccBossEffLaserRain::Draw()
{
    LASER_T* tbl;
    CONNECTION_T* co;
    sceVu0FMATRIX mat;
    ccObj* laserWhite;
    ccObj* laserBlue;
    ccAnm* anmHead;
    ccClump* cmpHead;
    int coAllHit;
    int laserAllHit;
    int count;
    int i;
    int k;
    sceVu0FVECTOR cpP;
    sceVu0FVECTOR npP;
    float rotY;
    float rotZ;

    tbl = m_laserTbl;
    anmHead = m_anmHead;
    cmpHead = m_cmpHead;
    laserAllHit = 1;
    count = m_actCount++;
    laserWhite = m_laserWhite;
    laserBlue = m_laserBlue;
    for (i = 0; i < 32; tbl++, i++) {
        if (tbl->status < 2) {
            coAllHit = 1;
            co = tbl->co;
            for (k = 0; k < 15; co++, k++) {
                if (co->coStatus != 1 && (co + 1)->coStatus != 1) {
                    if (co->coStatus != 1) {
                        sceVu0CopyMatrix(mat, tbl->coMat);
                    }
                    else {
                        ccTransPosW2P(cpP, co->pos);
                        ccTransPosW2P(npP, (co + 1)->pos);
                        rotY = atan2f(cpP[2] - npP[2], ccGetDist(cpP, npP));
                        rotZ = ccGetDirc(cpP, npP);
                        sceVu0UnitMatrix(mat);
                        mat[2][2] = ccGetDist3D(cpP, npP) / 2000.0f;
                        sceVu0RotMatrixX(mat, mat, -1.5707964f);
                        sceVu0RotMatrixX(mat, mat, rotY);
                        sceVu0RotMatrixZ(mat, mat, rotZ);
                    }
                    sceVu0AddVector(co->pos, co->pos, tbl->velocity);
                    if (co->pos[2] <= 0.0f) {
                        co->coStatus = 1;
                        co->pos[2] = 0.0f;
                        tbl->status = 1;
                        if (k == 0 && !(i & 3)) {
                            _LaserHit(tbl);
                        }
                    }
                    else {
                        coAllHit = 0;
                    }
                    sceVu0TransMatrix(mat, mat, co->pos);
                    SetFrameMatrix(laserWhite, mat);
                    laserWhite->SetTransparency(co->transparency);
                    laserWhite->Draw(1.0f);
                    ccDrawEnv::active->SetFogBlend(50.0f, 0xFF0000);
                    SetFrameMatrix(laserBlue, mat);
                    laserBlue->SetTransparency(co->transparency);
                    laserBlue->Draw(1.0f);
                    ccDrawEnv::active->ResetFogBlend();
                }
            }
            if (tbl->status != 1) {
                sceVu0UnitMatrix(mat);
                sceVu0TransMatrix(mat, mat, tbl->co[0].pos);
                sceVu0MulMatrix(mat, mat, tbl->headMat);
                anmHead->AnimateForward();
                SetFrameMatrix(anmHead, mat);
                anmHead->Draw();
                sceVu0UnitMatrix(mat);
                sceVu0TransMatrix(mat, mat, tbl->co[0].pos);
                sceVu0MulMatrix(mat, mat, tbl->headMat2);
                SetFrameMatrix(cmpHead, mat);
                cmpHead->Draw();
            }
            if (coAllHit) {
                tbl->status = 3;
            }
            else {
                laserAllHit = 0;
            }
        }
    }
    if (count < 120) {
        if (!(count & 3)) {
            _Entry(4);
        }
        if (count == 60) {
            scFadeDef->EntryFlash2(60, 30, 0x80E0FFFF, 0.0f, 0.0f, 512.0f, 384.0f);
        }
    }
    else if (laserAllHit) {
        m_bEnabled = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__18ccBossEffLaserRainFv);
#endif

#ifdef NON_MATCHING
void ccBossEffLaserRain::_LaserHit(LASER_T* p)
{
    ccEffectElement* eff;
    float v[4];
    float r[4];

    ClearVector(v);
    eff = effExplode3(p->ep, v, 1.0f, -1);
    eff->SetScaleAnm(1.0f, 4.0f, 15.0f);
    if (m_actCount < 60) {
        ClearVector(r);
        r[1] = DEG2RAD(-0x4000);
        r[2] = ccRandF(3.1415927f);
        effRadiateSomething2(p->ep, r, 45.0f, 4, 4);
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", _LaserHit__18ccBossEffLaserRainFPQ218ccBossEffLaserRain7LASER_T);
#endif

void ccBossEffLaserRain::_Init(LASER_T* p)
{
    sceVu0FVECTOR offset;
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR spP;
    sceVu0FVECTOR epP;
    sceVu0FVECTOR laserLen;
    float dirc;
    float radius;
    float spd;
    sceVu0FMATRIX mat;
    float len;
    float rotY;
    float rotZ;
    CONNECTION_T* co;
    int k;

    sceVu0CopyVector(tpos, m_targetPos);
    ClearVector(offset);
    radius = ccRandF(2000.0f);
    dirc = ccRandF(3.1415927f);
    offset[0] = radius * cosf(dirc);
    offset[1] = radius * sinf(dirc);
    offset[2] = 1000.0f;
    sceVu0AddVector(p->sp, tpos, offset);
    radius = ccRandF(1000.0f);
    dirc = ccRandF(3.1415927f);
    offset[0] = radius * cosf(dirc);
    offset[1] = radius * sinf(dirc);
    offset[2] = 0.0f;
    sceVu0AddVector(p->ep, tpos, offset);
    ccTransPosW2P(spP, p->sp);
    ccTransPosW2P(epP, p->ep);
    ClearVector(p->dirc);
    p->dirc[1] = atan2f(spP[2] - epP[2], ccGetDist(spP, epP));
    p->dirc[2] = ccGetDirc(spP, epP);
    spd = 200.0f;
    len = 100.0f;
    ClearVector(offset);
    offset[0] = spd;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, p->dirc[1]);
    sceVu0RotMatrixZ(mat, mat, p->dirc[2]);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0ApplyMatrix(p->velocity, mat, offset);
    rotY = atan2f(epP[2] - spP[2], ccGetDist(spP, epP));
    rotZ = ccGetDirc(epP, spP);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, rotY);
    sceVu0RotMatrixZ(mat, mat, rotZ);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    ClearVector(laserLen);
    laserLen[0] = len;
    sceVu0ApplyMatrix(laserLen, mat, laserLen);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, rotY);
    sceVu0RotMatrixZ(mat, mat, rotZ);
    sceVu0UnitMatrix(p->headMat);
    sceVu0RotMatrixX(p->headMat, p->headMat, 1.5707964f);
    sceVu0MulMatrix(p->headMat, mat, p->headMat);
    sceVu0UnitMatrix(p->headMat2);
    p->headMat2[1][1] = 2.0f;
    p->headMat2[0][0] = 2.0f;
    p->headMat2[2][2] = 3.0f;
    sceVu0RotMatrixX(p->headMat2, p->headMat2, -1.5707964f);
    sceVu0MulMatrix(p->headMat2, mat, p->headMat2);
    sceVu0UnitMatrix(p->coMat);
    p->coMat[2][2] = len / 2000.0f;
    sceVu0RotMatrixX(p->coMat, p->coMat, -1.5707964f);
    sceVu0RotMatrixX(p->coMat, p->coMat, rotY);
    sceVu0RotMatrixZ(p->coMat, p->coMat, rotZ);
    sceVu0CopyVector(p->co[0].pos, p->sp);
    p->co[0].transparency = 1.0f;
    p->co[0].coStatus = 0;
    co = &p->co[1];
    for (k = 1; k < 16; co++, k++) {
        co->transparency = 1.0f - (float)k / 16.0f;
        co->coStatus = 0;
        sceVu0AddVector(co->pos, (co - 1)->pos, laserLen);
    }
    p->status = 0;
}

void ccBossEffLaserRain::_Entry(int num)
{
    LASER_T* p;
    int index;
    int i;
    int k;

    p = m_laserTbl;
    index = 0;
    for (i = 0; i < num; i++) {
        for (k = index; k < 32; k++) {
            if (p[k].status == 3) {
                _Init(&p[k]);
                index = k + 1;
                break;
            }
        }
    }
}

#ifdef NON_MATCHING
ccBossEffPhantom::ccBossEffPhantom(float* pos, float dirc)
{
    ELEMENT_T* tbl;
    ccParticleGenerator* gp;
    ccParticleGeneratorParam* gen;
    ccParticleForceFieldParam* ff;
    float r;
    float rad;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR cp;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR posP;
    ccStream* ccscPtcl;
    sceVu0FVECTOR vp;

    tbl = m_elements;
    ccTransPosW2P(posP, pos);
    ClearVector(offset);
    offset[0] = 1500.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, dirc);
    sceVu0ApplyMatrix(offset, mat, offset);
    sceVu0AddVector(cp, posP, offset);
    ccTransPosP2W(cp, cp);
    cp[2] = 500.0f;
    m_camDirc = dirc;
    ELEMENT_RADIUS = 400.0f;
    m_radius = ELEMENT_RADIUS;
    sceVu0CopyVector(m_pos, pos);
    sceVu0CopyVector(m_basePos, pos);
    ccTransPosW2P(m_posP, pos);
    m_actCount = 0;
    m_actProccess = 0;
    m_firstExplodeFlag = 0;
    gen = g_phantomGen;
    ff = g_phantomFF;
    for (int i = 0; i < 14; tbl++, i++) {
        gp = new ccParticleGenerator(gen, ff, 0, 0, 0);
        if (gp) {
            gp->pTexMod = (i & 7) + 109;
            gp->syncPosType = 0;
            gp->syncPos = tbl->pos;
            startParticleGenerator(gp);
            gp->pauseFlag = 1;
        }
        tbl->gp = gp;
    }
    r = m_radius;
    ClearVector(offset);
    tbl = m_elements;
    for (int i = 0; i < 8; tbl++, i++) {
        rad = 0.7853982f * i;
        if (rad > 3.1415927f) {
            rad -= 6.2831855f;
        }
        tbl->rot = rad;
        offset[0] = r * cosf(rad);
        offset[1] = r * sinf(rad);
        offset[2] = 200.0f;
        sceVu0AddVector(tbl->pos, pos, offset);
        sceVu0CopyVector(tbl->basePos, tbl->pos);
        tbl->gp->pauseFlag = 0;
        tbl->interval = i * 15;
        tbl->colorIndex = i & 7;
        tbl->status = 0;
    }
    ccscPtcl = ccStream::GetCCSAdrs("particle");
    m_scale = 1000.0f;
    m_corona = new ccEff(ccscPtcl, "EFF_x000", 1);
    m_corona->tex.clutChunk = static_cast<ccClutChunk*>(ccscPtcl->GetChunkAdrsF("CLT_x000c7", 0));
    if (cmn_bossCam) {
        sceVu0CopyVector(m_camPos, cp);
        sceVu0CopyVector(cp, m_pos);
        cmn_bossCam->SetMode(5, 0.0f, 0, 0);
        // Retail passes the uninitialized view vector here.
        cmn_bossCam->SetFreeCamPosView(cp, vp);
    }
    m_bEnabled = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", __ct__16ccBossEffPhantomFPff);
#endif

ccBossEffPhantom::~ccBossEffPhantom()
{
    delete m_corona;
}

void ccBossEffPhantom::InitRadiateParam()
{
    sceVu0FMATRIX mat;
    ELEMENT_T* tbl;
    float d;

    tbl = m_elements;
    d = 0.0f;
    for (int i = 0; i < 14; tbl++, i++) {
        sceVu0CopyVector(tbl->pos, m_pos);
        tbl->gp->pauseFlag = 0;
    }
    tbl = m_elements;
    for (int i = 0; i < 4; tbl++, i++) {
        sceVu0UnitMatrix(mat);
        ClearVector(tbl->velocity);
        tbl->velocity[0] = 20.0f;
        sceVu0RotMatrixZ(mat, mat, d);
        sceVu0ApplyMatrix(tbl->velocity, mat, tbl->velocity);
        d += 1.5707964f;
        if (d > 3.1415927f) {
            d -= 6.2831855f;
        }
    }
    ClearVector(tbl->velocity);
    tbl->velocity[2] = 20.0f;
    tbl++;
    ClearVector(tbl->velocity);
    tbl->velocity[2] = -20.0f;
    tbl++;
    d = 0.7853982f;
    for (int i = 0; i < 2; i++) {
        sceVu0UnitMatrix(mat);
        ClearVector(tbl->velocity);
        tbl->velocity[0] = 20.0f;
        sceVu0RotMatrixY(mat, mat, 0.7853982f);
        sceVu0RotMatrixZ(mat, mat, d);
        sceVu0ApplyMatrix(tbl->velocity, mat, tbl->velocity);
        tbl++;
        sceVu0ScaleVector(tbl->velocity, (tbl - 1)->velocity, -1.0f);
        tbl++;
        sceVu0CopyVector(tbl->velocity, (tbl - 1)->velocity);
        tbl->velocity[2] *= -1.0f;
        tbl++;
        sceVu0ScaleVector(tbl->velocity, (tbl - 1)->velocity, -1.0f);
        d += 1.5707964f;
        if (d > 3.1415927f) {
            d -= 6.2831855f;
        }
        tbl++;
    }
    m_radiateTime = 25;
}

void ccBossEffPhantom::ChangePtclGenerator()
{
    ccParticleGeneratorParam* gen;
    ccParticleForceFieldParam* ff;
    ccParticleGenerator* gp;
    ELEMENT_T* elm;
    int i;
    int index;

    gen = &g_phantomGen[1];
    ff = g_phantomFF;
    elm = m_elements;
    for (i = 0; i < 14; elm++, i++) {
        if (elm->gp) {
            elm->gp->pauseFlag = 0;
            elm->gp->ParticleDelete();
        }
        elm->gp = 0;
    }
    elm = m_elements;
    for (index = 0; index < 14; elm++, index += 2) {
        gp = new ccParticleGenerator(gen, ff, 0, 0, 0);
        if (gp) {
            gp->pSyncFlag = 1;
            gp->pTexMod = (index & 7) + 109;
            gp->syncPosType = 0;
            gp->syncPos = elm->pos;
            startParticleGenerator(gp);
            elm->gp = gp;
        }
    }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5337_6AAAC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5338_6AAAD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5339_6AAAE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5340_6AAAF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5341_6AAB00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5342_6AAB10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5343_6AAB20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5358);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5646);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5647);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5648);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5881);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5950);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit5951);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/bosseff", lit6060);

#ifdef NON_MATCHING
void ccBossEffPhantom::Draw()
{
    ELEMENT_T* tbl;
    float radius;
    int tblNum;
    float vR;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR posP;
    ccBossCam* cam;
    sceVu0FVECTOR camView;

    tbl = m_elements;
    radius = m_radius;
    tblNum = 8;
    cam = cmn_bossCam;
    sceVu0CopyVector(camView, m_pos);
    sceVu0CopyVector(posP, m_posP);
    switch (m_actProccess) {
    case 0:
        if (m_actCount++ >= 31) {
            m_actCount = 0;
            m_actProccess++;
        }
        if (cam) {
            cam->SetFreeCamPosView(m_camPos, camView);
        }
        break;
    case 1:
    case 2:
        while (tblNum--) {
            sceVu0UnitMatrix(mat);
            ClearVector(offset);
            sceVu0RotMatrixZ(mat, mat, tbl->rot);
            offset[0] = radius;
            sceVu0ApplyMatrix(offset, mat, offset);
            sceVu0AddVector(tbl->pos, posP, offset);
            ccTransPosP2W(tbl->pos, tbl->pos);
            tbl->rot += 0.05235988f;
            if (tbl->rot > 3.1415927f) {
                tbl->rot -= 6.2831855f;
            }
            tbl++;
        }
        m_posP[2] += 66.666664f;
        if (m_actProccess == 1 && m_posP[2] > 2000.0f) {
            m_actProccess++;
        }
        else if (m_actProccess == 2) {
            m_radius -= ELEMENT_RADIUS / 60.0f;
            if (m_radius < 0.0f) {
                m_radius = 0.0f;
                m_actProccess++;
                m_camPos[2] = 5000.0f;
            }
        }
        ccTransPosP2W(m_pos, m_posP);
        if (m_actProccess == 2 && m_pos[2] > 2000.0f) {
            m_camPos[2] = 2500.0f;
            camView[2] -= 200.0f;
        }
        if (cam) {
            cam->SetFreeCamPosView(m_camPos, camView);
        }
        break;
    case 3: {
        ccEff* eff;
        float s;
        sceVu0FVECTOR dirc;
        sceVu0FVECTOR param;
        eff = m_corona;
        eff->scaleX = eff->scaleY = m_scale;
        eff->SetRenderState(S_ZENABLE, 0);
        eff->color = 0x80E0FFFF;
        eff->Draw(m_pos, 0);
        s = m_scale;
        s -= 100.0f;
        if (s < 0.0f) {
            ClearVector(dirc);
            param[0] = 0.0f;
            param[1] = 0.6666667f;
            param[2] = 10.0f;
            s = 0.0f;
            ccBossEffAutoSamonRingCreate(m_pos, dirc, param, 195);
            InitRadiateParam();
            m_actCount = 0;
            m_actProccess++;
        }
        m_scale = s;
        break;
    }
    case 4: {
        int cnt = m_radiateTime;
        if (cnt) {
            cnt--;
            tblNum = 14;
            while (tblNum--) {
                ccTransPosW2P(posP, tbl->pos);
                sceVu0AddVector(posP, posP, tbl->velocity);
                ccTransPosP2W(tbl->pos, posP);
                tbl++;
            }
        }
        else if (m_actCount++ == 30) {
            for (int i = 0; i < 14; tbl++, i++) {
                ClearVector(tbl->velocity);
                tbl->velocity[2] = -100.0f;
                tbl->interval = (i / 2) * 5;
                tbl->status = 3;
                tbl->colorIndex = i & 7;
            }
            ChangePtclGenerator();
            m_actCount = 0;
            m_actProccess++;
        }
        m_radiateTime = cnt;
        break;
    }
    case 5: {
        int idTbl[8] = { 2, 1, 0, 3, 4, 5, 1, 2 };
        sceVu0FVECTOR spd;
        int bAllEnd;
        sceVu0FVECTOR v;
        sceVu0FMATRIX mat;
        sceVu0FVECTOR offset;
        sceVu0FVECTOR r;
        bAllEnd = 1;
        ClearVector(spd);
        tblNum = 14;
        while (tblNum--) {
            if (tbl->status == 3 && tbl->interval-- == 0) {
                tbl->status = 2;
            }
            else if (tbl->status == 2) {
                ccTransPosW2P(posP, tbl->pos);
                sceVu0AddVector(posP, posP, tbl->velocity);
                ccTransPosP2W(tbl->pos, posP);
                tbl->velocity[2] -= 5.0f;
                if (posP[2] < 0.0f) {
                    ccEffectElement* eff = effExplode3(tbl->pos, spd, 1.0f, idTbl[tbl->colorIndex]);
                    if (eff) {
                        eff->SetScaleAnm(1.0f, 4.0f, 15.0f);
                    }
                    ccSeOnNote(35, 55);
                    ccSeOn(40);
                    if (tbl->gp) {
                        tbl->gp->ParticleDelete();
                    }
                    tbl->status = 5;
                    if (cam) {
                        v[0] = 30.0f;
                        v[1] = 15.0f;
                        v[2] = 20.0f;
                        v[3] = 1.0f;
                        cam->QuakeCam(v);
                    }
                }
            }
            if (tbl->status != 5) {
                bAllEnd = 0;
            }
            tbl++;
        }
        switch (m_actCount++) {
        case 11:
        case 20:
        case 23:
        case 27:
            ccSeOn(57);
            break;
        }
        if (cam) {
            camView[2] -= 200.0f;
            cam->SetFreeCamPosView(m_camPos, camView);
        }
        m_pos[2] -= 100.0f;
        if (m_elements[0].pos[2] < 1000.0f) {
            sceVu0FVECTOR posP;
            m_camPos[2] = 100.0f;
            m_pos[2] = 200.0f;
            ClearVector(offset);
            sceVu0UnitMatrix(mat);
            ccTransPosW2P(posP, m_basePos);
            offset[0] = 1000.0f;
            sceVu0RotMatrixZ(mat, mat, m_camDirc);
            sceVu0ApplyMatrix(offset, mat, offset);
            sceVu0AddVector(m_camPos, posP, offset);
            ccTransPosP2W(m_camPos, m_camPos);
            m_camPos[2] = 100.0f;
            m_pos[2] = 300.0f;
        }
        if (!m_firstExplodeFlag) {
            int fallNum = 0;
            tbl = m_elements;
            for (int i = 0; i < 14; tbl++, i++) {
                if (tbl->status == 5) {
                    fallNum++;
                }
            }
            if (fallNum >= 3) {
                ClearVector(r);
                r[1] = DEG2RAD(-0x4000);
                effRadiateSomething2(m_pos, r, 45.0f, 4, 16);
                ccBossEffExplode2Create(m_basePos);
                m_firstExplodeFlag = 1;
            }
        }
        if (bAllEnd) {
            m_actCount = 0;
            m_actProccess++;
        }
        break;
    }
    case 6:
        if (m_actCount++ == 25) {
            cam->SetMode(6, 0.0f, 0, 0);
            m_bEnabled = 0;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", Draw__16ccBossEffPhantomFv);
#endif

#ifdef NON_MATCHING
int ccBossEffEruptionCreate(float* pos, short tex, float, float)
{
    return RegisterBossEff(new ccBossEffEruption(pos, tex));
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffEruptionCreate__FPfsff);
#endif

#ifdef NON_MATCHING
int ccBossEffThunderCreate(float* pos)
{
    ccParticleGenerator* gp;
    ccParticleForceFieldParam* ff;

    ff = g_thunderForceField;
    gp = new ccParticleGenerator(&g_thunderGenerator, ff++, ff++, 0, 0);
    sceVu0CopyVector(gp->pos, pos);
    startParticleGenerator(gp);
    return -1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffThunderCreate__FPf);
#endif

int ccBossEffSamonRingCreate(float* pos, float* rot, float* scale, int mode)
{
    return RegisterBossEff(new ccEffSamonRing(pos, rot, scale, mode));
}

int ccBossEffIceMissileCreate(float (*Bdata)[4], int flg, int (*cbFunc)(float*, int), ccBossCam* Cam)
{
    return RegisterBossEff(new ccBossEffIceMissile(Bdata, flg, cbFunc, Cam));
}

int ccBossEffLightningMissileCreate(float (*Bdata)[4], int flg, int (*cbFunc)(float*, int), ccBossCam* Cam)
{
    return RegisterBossEff(new ccBossEffLightningMissile(Bdata, flg, cbFunc, Cam));
}

int ccBossEffBlazeMissileCreate(float (*Bdata)[4], int flg, int (*cbFunc)(float*, int), ccBossCam* Cam)
{
    return RegisterBossEff(new ccBossEffBlazeMissile(Bdata, flg, cbFunc, Cam));
}

int ccBossEffMeteoriteMissileCreate(float (*Bdata)[4], float ren, int IN, int OUT, int (*cbFunc)(float*), ccBossCam* Cam)
{
    return RegisterBossEff(new ccBossEffMeteoriteMissile(Bdata, ren, IN, OUT, cbFunc, Cam));
}

int ccBossEffThunderboltCreate(float* vec, int time, int ran, short num, ThunderData* dat)
{
    return RegisterBossEff(new ccBossEffThunderbolt(vec, time, ran, num, dat));
}

int HellSpecialExpressCreate(float* pos, HeDataSet* func)
{
    return RegisterBossEff(new HellSpecialExpress(pos, func));
}

inline ccBossEffWaveShock::ccBossEffWaveShock(float* p, float s)
{
    ccStream* ccsc;

    ccsc = ccStream::GetCCSAdrs("xeffect");
    sceVu0CopyVector(pos, p);
    ClearVector(dirc);
    scale = s;
    anm = new ccAnm;
    anm->SetAnm(static_cast<ccAnmChunk*>(ccsc->GetChunkAdrsF("ANM_ex31lhit", 0)), 0);
    m_bEnabled = 1;
    RegisterBossEff(new ccBossEffEruption(pos, 158));
}

#ifdef NON_MATCHING
int ccBossEffWaveShockCreate(float* pos, float* dirc, float scale)
{
    ccSeOn3DNote(36, pos, 60);
    ccSeOn3DNote(68, pos, 60);
    ccSeOn3DNote(56, pos, 60);
    return RegisterBossEff(new ccBossEffWaveShock(pos, scale));
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffWaveShockCreate__FPfPff);
#endif

#ifdef NON_MATCHING
int ccBossEffMagicSquareCreate(float* pos, int Mode)
{
    ccParticleGenerator* gp;
    ccParticleGenerator* gp2;
    ccParticleGenerator* gp3;
    sceVu0FVECTOR POS;
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR trot;
    sceVu0FMATRIX Mat;
    int time;
    int delay;

    gp = 0;
    gp2 = 0;
    gp3 = 0;
    sceVu0CopyVector(POS, pos);
    ClearVector(tpos);
    ClearVector(trot);
    sceVu0UnitMatrix(Mat);
    sceVu0CopyVector(tpos, POS);
    tpos[1] += 10.0f;
    switch (Mode) {
    case 0:
        ccSeOn3D(228, POS);
        gp2 = new ccParticleGenerator(&MagicSquareGenerator[1], &MagicSquareForceField[2], 0, 0, 0);
        gp = new ccParticleGenerator(&MagicSquareGenerator[7], &MagicSquareForceField[10], &MagicSquareForceField[1], 0, 0);
        gp3 = new ccParticleGenerator(&MagicSquareGenerator[0], &MagicSquareForceField[0], &MagicSquareForceField[12], 0, 0);
        if (gp3) {
            gp3->distSW = 0;
        }
        if (gp3) {
            sceVu0CopyVector(gp3->pos, POS);
        }
        if (gp3) {
            startParticleGenerator(gp3);
        }
        time = 80;
        delay = 10;
        break;
    case 1:
        if (game->field >= 4 && game->field < 9) {
            ccSeOn3D(68, POS);
        }
        else {
            ccSeOn3DNote(41, POS, 57);
        }
        gp = new ccParticleGenerator(&MagicSquareGenerator[2], &MagicSquareForceField[3], &MagicSquareForceField[4], 0, 0);
        POS[2] = 350.0f;
        if (gp3) {
            gp3->distSW = 0;
        }
        if (gp3) {
            sceVu0CopyVector(gp3->pos, POS);
        }
        if (gp3) {
            startParticleGenerator(gp3);
        }
        time = 60;
        delay = 10;
        break;
    case 2:
        time = 80;
        delay = 10;
        ccSeOn3DNote(35, POS, 48);
        gp2 = new ccParticleGenerator(&MagicSquareGenerator[6], &MagicSquareForceField[8], &MagicSquareForceField[7], 0, 0);
        gp = new ccParticleGenerator(&MagicSquareGenerator[5], &MagicSquareForceField[6], &MagicSquareForceField[10], &MagicSquareForceField[9], 0);
        break;
    }
    if (gp2) {
        gp2->distSW = 0;
    }
    if (gp) {
        gp->distSW = 0;
    }
    if (gp2) {
        sceVu0CopyVector(gp2->pos, POS);
    }
    if (gp) {
        sceVu0CopyVector(gp->pos, POS);
    }
    if (gp2) {
        startParticleGenerator(gp2);
    }
    if (gp) {
        startParticleGenerator(gp);
    }
    // Retail leaves the light timing uninitialized for other modes.
    ccBossEffLightCreate(pos, Mode, time, delay);
    return -1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffMagicSquareCreate__FPfi);
#endif

int ccBossEffExplodeCreate(float* pos)
{
    return RegisterBossEff(new ccBossEffExplode(pos));
}

int ccBossEffNeedleCreate(float* p, float l, float v, float a, int n, short t1, short t2, short t3)
{
    return RegisterBossEff((ccIBossEff*)new ccBossEffNeedle(p, l, v, a, n, t1, t2, t3));
}

int ccBossEffMeteoSwormCreate(float* sp, float* ep, int n, float radius, float v, float (*syncPos)[4])
{
    return RegisterBossEff(new ccBossEffMeteoSworm(sp, ep, n, radius, v, syncPos));
}

int ccBossEffIceBreakCreate(float* tpos, float scale)
{
    return RegisterBossEff(new ccBossEffIceBreak(tpos, scale));
}

int ccBossEffThunderStormCreate(float* pos, float radius, int n)
{
    ccSeOnNote(41, 67);
    return RegisterBossEff(new ccBossEffThunderStorm(pos, radius, n));
}

int ccBossEffLightCreate(float* vec, int mode, int time, int delay)
{
    return RegisterBossEff(new ccBossEffLight(vec, mode, time, delay));
}

int ccBossEffMagicalBallCreate(float ren, float* pos, ccBossBlur* blur, int (*cbFunc)(float*, int))
{
    return RegisterBossEff(new ccBossEffMagicalBall(ren, pos, blur, cbFunc));
}

#ifdef NON_MATCHING
int ccBossEffDeadCreate(float* pos, float* ran, int time)
{
    return RegisterBossEff(new ccBossEffDead(pos, ran, time));
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffDeadCreate__FPfPfi);
#endif

int ccBossEffRockTowerCreate(float* pos, int num)
{
    return RegisterBossEff((ccIBossEff*)new ccBossEffRockTower(pos, num));
}

int ccBossEffForceGeneratorCreate(float* pos, float* dirc, float velocity, float genR, float outR, int num, int life, int type)
{
    return RegisterBossEff(new ccBossEffBrightMagicSquare(pos, dirc, velocity, genR, outR, num, life, type));
}

#ifdef NON_MATCHING
int ccBossEffAutoSamonRingCreate(float* pos, float* dirc, float* param, int type)
{
    return RegisterBossEff(new ccBossEffAutoSamonRing(pos, dirc, param, type));
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffAutoSamonRingCreate__FPfPfPfi);
#endif

#ifdef NON_MATCHING
int ccBossEffFinalPhotonFlashCreate(float* pos)
{
    return RegisterBossEff(new ccBossEffFinalPhotonFlash(pos));
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffFinalPhotonFlashCreate__FPf);
#endif

int ccBossEffSpikeRainCreate(ccChar* ch, ccChar* master, void (*funcCB)(ccChar*, float*, int))
{
    return RegisterBossEff((ccIBossEff*)new ccBossEffSpikeRain(ch, master, funcCB));
}

int ccBossEffLaserShotCreate(float* sp, float* ep, float v)
{
    return RegisterBossEff(new ccBossEffLaserShot(sp, ep, v));
}

inline ccBossEffLightBallShock::ccBossEffLightBallShock(float* pos)
{
    ccStream* ccsc;
    sceVu0FVECTOR param;
    sceVu0FVECTOR dirc;

    ccsc = ccStream::GetCCSAdrs("xeffect");
    m_dome = new ccClump(ccsc, "CMP_ex31exp1");
    m_transparency = 1.0f;
    m_actCount = 0;
    m_scale = 0.0f;
    sceVu0CopyVector(m_pos, pos);
    ClearVector(param);
    param[0] = 0.0f;
    param[1] = 0.6666667f;
    param[2] = 10.0f;
    // Retail leaves the ring direction vector uninitialized.
    ccBossEffAutoSamonRingCreate(pos, dirc, param, 180);
    m_bEnabled = 1;
}

#ifdef NON_MATCHING
int ccBossEffLightBallShockCreate(float* pos)
{
    return RegisterBossEff(new ccBossEffLightBallShock(pos));
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffLightBallShockCreate__FPf);
#endif

int ccBossEffStarDustFlashCreate(float* pos, float* targetPos)
{
    return RegisterBossEff(new ccBossEffStarDustFlash(pos, targetPos));
}

int ccBossEffThunder3Create(float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int col)
{
    return RegisterBossEff(new ccBossEffThunder3(sp, ep, scale, life, sync, col));
}

int ccBossEffPollenCreate(float* pos)
{
    ccParticleGenerator* gp;
    ccParticleForceFieldParam* ff;
    ccParticleGeneratorParam* pp;

    ff = g_pollenFF;
    pp = g_pollenGenerator;
    gp = new ccParticleGenerator(pp, ff++, ff++, 0, 0);
    sceVu0CopyVector(gp->pos, pos);
    gp->pTexMod = 110;
    startParticleGenerator(gp);
    return -1;
}

int ccBossEffEnergyGrowCreate(float* pos, float* gp, float* vp, float* rp, float* fp, int life, int type)
{
    return RegisterBossEff(new ccBossEffEnergyGrow(pos, gp, vp, rp, fp, life, type));
}

int ccBossEffExplode2Create(float* pos)
{
    sceVu0FVECTOR offset;
    ccParticleGenerator* gp;
    ccParticleGenerator* gp2;
    ccParticleGenerator* gp3;
    ccParticleGenerator* gp4;
    ccParticleGenerator* gp5;

    sceVu0CopyVector(offset, pos);
    gp = new ccParticleGenerator(&BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0);
    offset[2] += 100.0f;
    sceVu0CopyVector(gp->pos, offset);
    startParticleGenerator(gp);
    gp2 = new ccParticleGenerator(&BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0);
    offset[2] += 70.0f;
    sceVu0CopyVector(gp2->pos, offset);
    startParticleGenerator(gp2);
    gp3 = new ccParticleGenerator(&BurstSmokeGenerator[3], &BurstSmokeForceField[2], 0, 0, 0);
    sceVu0CopyVector(gp3->pos, offset);
    startParticleGenerator(gp3);
    gp4 = new ccParticleGenerator(&BurstSmokeGenerator[4], &BurstSmokeForceField[3], &BurstSmokeForceField[2], 0, 0);
    offset[2] = 0.0f;
    sceVu0CopyVector(gp4->pos, offset);
    startParticleGenerator(gp4);
    gp5 = new ccParticleGenerator(&BurstSmokeGenerator[7], &BurstSmokeForceField[6], &BurstSmokeForceField[7], &BurstSmokeForceField[8], 0);
    offset[2] += 90.0f;
    sceVu0CopyVector(gp5->pos, offset);
    startParticleGenerator(gp5);
    ccEnemyEffDust(pos, 10, 5.0f);
    return -1;
}

int ccBossEffRefrectionLaserCreate(float* sp, float* ep, ccChar** tp, int tpNum, void (*func)(ccChar*))
{
    return RegisterBossEff(new ccBossEffRefrectionLaser(sp, ep, tp, tpNum, func));
}

#ifdef NON_MATCHING
int ccBossEffTransEffectCreate(float* pos)
{
    ccParticleGenerator* gp;
    ccParticleGenerator* gp2;

    gp = new ccParticleGenerator(&g_transEffGen, &g_transEffFF, 0, 0, 0);
    if (gp) {
        sceVu0CopyVector(gp->pos, pos);
        startParticleGenerator(gp);
    }
    gp = new ccParticleGenerator(&MagicSquareGenerator[6], &MagicSquareForceField[8], &MagicSquareForceField[7], 0, 0);
    gp2 = new ccParticleGenerator(&MagicSquareGenerator[5], &MagicSquareForceField[6], &MagicSquareForceField[10], &MagicSquareForceField[9], 0);
    if (gp2) {
        sceVu0CopyVector(gp2->pos, pos);
        gp2->pTexMod = 114;
        startParticleGenerator(gp2);
    }
    if (gp) {
        sceVu0CopyVector(gp->pos, pos);
        gp->pTexMod = 31;
        startParticleGenerator(gp);
    }
    return -1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffTransEffectCreate__FPf);
#endif

int ccBossEffPhantomCreate(float* pos, float dirc)
{
    return RegisterBossEff(new ccBossEffPhantom(pos, dirc));
}

#ifdef NON_MATCHING
int ccBossEffWaveCreate(float* pos, void (*func)(ccAnm*, float*))
{
    return RegisterBossEff(new ccBossEffWave(pos, func));
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffWaveCreate__FPfPFP5ccAnmPf_v);
#endif

#ifdef NON_MATCHING
int ccBossEffFlushCreate(float* pos, float ss, float es)
{
    return RegisterBossEff(new ccBossEffFlush(pos, ss, es));
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/bosseff", ccBossEffFlushCreate__FPfff);
#endif

ccIBossEff* ccBossEffLaserRainCreate2(float* tpos, float range, float (*posTbl)[4], int tblNum)
{
    ccIBossEff* eff;

    eff = new ccBossEffLaserRain2(tpos, range, posTbl, tblNum);
    RegisterBossEff(eff);
    return eff;
}

ccIBossEff* ccBossEffTeraLaserCreate(float* pos, float* dirc, float* scale, float* tpos, int (*func)(float*))
{
    ccIBossEff* eff;

    eff = new ccBossEffTeraLaser(pos, dirc, scale, tpos, func);
    RegisterBossEff(eff);
    return eff;
}

ccIBossEff* ccBossEffRootDrainCreate(float* pos)
{
    ccIBossEff* eff;
    int ret;

    eff = new ccBossEffDrain(pos);
    ret = RegisterBossEff(eff);
    if (ret < 0) {
        if (eff) {
            delete eff;
        }
        eff = 0;
    }
    return eff;
}


ccIBossEff* ccBossEffTransformCreate(float* pos)
{
    ccIBossEff* eff;

    eff = new ccBossEffTransform(pos);
    RegisterBossEff(eff);
    return eff;
}

void ccBossEffGenerateEyeCreate(float* pos)
{
    ccParticleGenerator* gp;
    ccParticleGeneratorParam* gen;
    ccParticleForceFieldParam* ff;

    gen = g_generateEyeGen;
    ff = g_generateEyeFF;
    gp = new ccParticleGenerator(gen, ff, 0, 0, 0);
    if (gp) {
        sceVu0CopyVector(gp->pos, pos);
        startParticleGenerator(gp);
    }
}

ccBossEffDrain::~ccBossEffDrain()
{
}

ccBossEffSpikeRain::~ccBossEffSpikeRain()
{
}

ccBossEffEruption::~ccBossEffEruption()
{
}

void ccBossEffEruption::Draw()
{
}
