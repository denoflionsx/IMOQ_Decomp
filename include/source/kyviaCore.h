#line 2 "D:\\usr\\RpgUS\\prog\\source\\kyviaCore.h"
#ifndef KYVIACORE_H
#define KYVIACORE_H

#include "libvu0.h"
#include "source/boss.h"
#include "source/particle.h"

class ccAnm;
class ccBossCam;
class ccClump;
class kyviaGomora;

class kyviaCore : public ccBoss {
public:
#ifdef VERSION_JP
    /* 0x28330 */ ccClump* clumpx;
    /* 0x28334 */ ccClump* clumpw;
    /* 0x28338 */ ccAnm* anmw;
    /* 0x2833C */ int NO;
    /* 0x28340 */ int MoveFlg;
    /* 0x28344 */ int endFlg;
    /* 0x28348 */ int CoreState;
    /* 0x2834C */ int tempState;
    /* 0x28350 */ int AtkMeter;
    /* 0x28354 */ unsigned char DeadFlg;
    /* 0x28355 */ unsigned char ThinkLock;
    /* 0x28358 */ signed short* kAtkFlg;
    /* 0x2835C */ int AtkThink;
    /* 0x28360 */ int NowGomoraNum;
    /* 0x28364 */ int GomoraCount;
    /* 0x28368 */ unsigned char GomoraFlg[5];
    /* 0x2836D */ unsigned char Gomorahold;
    /* 0x28370 */ int GomoraMeter;
    /* 0x28374 */ int GomoraLock;
    /* 0x28378 */ signed short GomoraMode;
    /* 0x2837C */ float time;
    /* 0x28380 */ float timeCount;
    /* 0x28384 */ float timeFlg;
    /* 0x28388 */ float TempTime;
    /* 0x2838C */ int timeMode;
    /* 0x28390 */ int TempTimeMode;
    /* 0x283A0 */ sceVu0FVECTOR SpVec1;
    /* 0x283B0 */ sceVu0FVECTOR SpVec2;
    /* 0x283C0 */ sceVu0FVECTOR SpVec3;
    /* 0x283D0 */ sceVu0FVECTOR SpVec4;
    /* 0x283E0 */ sceVu0FVECTOR DeadPos;
    /* 0x283F0 */ sceVu0FVECTOR DeadRot;
    /* 0x28400 */ sceVu0FVECTOR OffSet;
    /* 0x28410 */ sceVu0FMATRIX Mat;
    /* 0x28450 */ ENTRYAFTERIMAGE_T t;
    /* 0x284A0 */ unsigned char StFlg;
    /* 0x284A4 */ float Alpha;
    /* 0x284B0 */ sceVu0FVECTOR DiscPos;
    /* 0x284C0 */ sceVu0FVECTOR fVec;
    /* 0x284D0 */ signed short EscapeCou;
    /* 0x284D4 */ int DmgCount;
    /* 0x284D8 */ int DmgWait;
    /* 0x284DC */ int Dmgtime;
    /* 0x284E0 */ int ThinkProccess;
    /* 0x284E4 */ unsigned char ImgFlg;
    /* 0x284E8 */ int AFcou;
    /* 0x284EC */ int AFtiming;
    /* 0x284F0 */ unsigned char FadeFlg;

    void InitData();
    void ResetData();
    kyviaCore();
    ~kyviaCore();
#else
    /* 0x29350 */ ccClump* clumpx;
    /* 0x29354 */ ccClump* clumpw;
    /* 0x29358 */ ccAnm* anmw;
    /* 0x2935C */ int Myattribute;
    /* 0x29360 */ ccParticleGenerator* Aura;
    /* 0x29364 */ ccParticleGenerator* Aura2;
    /* 0x29370 */ ccParticleForceField ff;
    /* 0x293A0 */ int NO;
    /* 0x293A4 */ int MoveFlg;
    /* 0x293A8 */ int endFlg;
    /* 0x293AC */ int CoreState;
    /* 0x293B0 */ int tempState;
    /* 0x293B4 */ int AtkMeter;
    /* 0x293B8 */ unsigned char DeadFlg;
    /* 0x293BC */ int DeadCount;
    /* 0x293C0 */ unsigned char ThinkLock;
    /* 0x293C2 */ signed short kAtkFlg;
    /* 0x293C4 */ signed short kDmgFlg;
    /* 0x293C8 */ int AtkThink;
    /* 0x293CC */ signed short KyviaLV;
    /* 0x293CE */ signed short KyviaStep;
    /* 0x293D0 */ signed short ConeVoiceCou;
    /* 0x293D4 */ int KyviaExFlg;
    /* 0x293D8 */ ccBossCam* DammyBossCam;
    /* 0x293DC */ int NowGomoraNum;
    /* 0x293E0 */ int GomoraCount;
    /* 0x293E4 */ int GcuntRimit;
    /* 0x293E8 */ int GsCount;
    /* 0x293EC */ int GsRimit;
    /* 0x293F0 */ unsigned char GomoraFlg[5];
    /* 0x293F6 */ signed short Gomorahold;
    /* 0x293F8 */ int GomoraMeter;
    /* 0x293FC */ int GomoraLock;
    /* 0x29400 */ signed short GomoraMode;
    /* 0x29410 */ sceVu0FVECTOR GomoraKpos;
    /* 0x29420 */ float time;
    /* 0x29424 */ float timeCount;
    /* 0x29428 */ float timeFlg;
    /* 0x2942C */ float TempTime;
    /* 0x29430 */ int timeMode;
    /* 0x29434 */ int TempTimeMode;
    /* 0x29440 */ sceVu0FVECTOR SpVec1;
    /* 0x29450 */ sceVu0FVECTOR SpVec2;
    /* 0x29460 */ sceVu0FVECTOR SpVec3;
    /* 0x29470 */ sceVu0FVECTOR SpVec4;
    /* 0x29480 */ sceVu0FVECTOR DeadPos;
    /* 0x29490 */ sceVu0FVECTOR DeadRot;
    /* 0x294A0 */ sceVu0FVECTOR OffSet;
    /* 0x294B0 */ sceVu0FMATRIX Mat;
    /* 0x294F0 */ ENTRYAFTERIMAGE_T t;
    /* 0x29540 */ unsigned char StFlg;
    /* 0x29544 */ float Alpha;
    /* 0x29550 */ sceVu0FVECTOR DiscPos;
    /* 0x29560 */ sceVu0FVECTOR fVec;
    /* 0x29570 */ signed short EscapeCou;
    /* 0x29574 */ int DmgCount;
    /* 0x29578 */ int DmgWait;
    /* 0x2957C */ int NowDmgtime;
    /* 0x29580 */ int Dmgtime;
    /* 0x29584 */ int ThinkProccess;
    /* 0x29588 */ unsigned char ImgFlg;
    /* 0x2958C */ int AFcou;
    /* 0x29590 */ int AFtiming;
    /* 0x29594 */ unsigned char FadeFlg;
    /* 0x29598 */ int db_Flg;
    /* 0x2959C */ int MovePattern;

    kyviaCore();
    // Overrides in vtable order
#endif
    void Action();
#ifndef VERSION_JP
    void Think();
    void Affect();
    void Slave();
#endif
    void Main();
#ifdef VERSION_JP
    void Think();
    void ThinkHEALTH();
    void ThinkNORMAL();
    void ThinkDYING();
#else
    ~kyviaCore();
    void InitData();
    void ResetData();
    void CoreInit(signed short kLv);
    void SetCoreBaseParam(int kLv, int attribute);
    void StartInit();
    void ActionStart();
    void ActionStart_K();
    void KyviaExModeOn();
    void CoreVoice(int Mode);
#endif
    void ThinkESCAPE();
#ifndef VERSION_JP
    void ChangeAttribute();
#endif
    void CharHoldON(float* Vec, int RangeX, int RangeY);
    void FadeCore();
#ifndef VERSION_JP
    void EndFadeEX();
#endif
    unsigned char FadeCheck();
#ifdef VERSION_JP
    unsigned char GetGomoraState();
#else
    unsigned char GetGomoraState(int CheckCase);
    void JudgmentDmgAnm();
    void CheckCountAtkTime();
    void CheckCountGomora();
    void CheckCountAtkTimeEX();
    void CheckCountGomoraEX();
#endif
    void SetCoreState(int ste);
    int GetActNum();
    void ActionEnd();
    void ActionDecision();
    void SwitchActionPattern();
    void MoveSpline(float* point1, float* point2, float* point3, float* point4);
    void SetEnterPos(float* Setpos);
    void SetSpPoint();
#ifdef VERSION_JP
    void Slave();
#else
    int EntrySlave(int sn, int on);
    kyviaGomora* GetGomoraTbl();
    void StepGomoraList();
    void StepAllGomoraList();
#endif
    int KillGomora();
    int AtkGomora();
    void FadeOutGomora();
    void FadeInGomora();
    void EntryGomora();
    void StartGomora();
#ifndef VERSION_JP
    int CheckGomoraSkillAct(int ID);

    void SetAtkFlag(short f)
    {
        kAtkFlg = f;
    }

#ifndef VERSION_US
    // Mutation
    short GetAtkFlag()
    {
        return kAtkFlg;
    }

    // Kyvia04 reads the core count through a getter.
    int GetDeadCount()
    {
        return DeadCount;
    }
#endif

    void SetDammyBossCam(ccBossCam* c)
    {
        DammyBossCam = c;
    }
#endif
}; /* size 0x295A0, JP 0x28500 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_kyviaCore[sizeof(kyviaCore) == 0x28500 ? 1 : -1];
#else
typedef char check_size_kyviaCore[sizeof(kyviaCore) == 0x295A0 ? 1 : -1];
#endif
#endif

// Catmull-Rom point; zero time gives *base
inline void Spline(float* pos, float* p1, float* p2, float* p3, float* p4, float time, float* base)
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T2;
    float T3;

    if (time == 0.0f) {
        time = *base;
    }

    T2 = time * time;
    T3 = T2 * time;
    b1 = -0.5f * T3 + T2 - 0.5f * time;
    b2 = 1.0f + (1.5f * T3 + -2.5f * T2);
    b3 = 0.5f * time + (-1.5f * T3 + 2.0f * T2);
    b4 = 0.5f * T3 - 0.5f * T2;
    pos[0] = p1[0] * b1 + p2[0] * b2 + p3[0] * b3 + p4[0] * b4;
    pos[1] = p1[1] * b1 + p2[1] * b2 + p3[1] * b3 + p4[1] * b4;
    pos[2] = p1[2] * b1 + p2[2] * b2 + p3[2] * b3 + p4[2] * b4;
    pos[3] = 1.0f;
}

#ifdef VERSION_JP
class kyviaCore2 : public ccBoss {
public:
    /* 0x28330 */ ccClump* clumpx;
    /* 0x28334 */ ccClump* clumpw;
    /* 0x28338 */ ccAnm* anmw;
    /* 0x2833C */ int NO;
    /* 0x28340 */ int MoveFlg;
    /* 0x28344 */ int endFlg;
    /* 0x28348 */ int CoreState;
    /* 0x2834C */ int tempState;
    /* 0x28350 */ int AtkMeter;
    /* 0x28354 */ unsigned char ThinkLock;
    /* 0x28356 */ signed short kAtkFlg;
    /* 0x28358 */ int AtkThink;
    /* 0x2835C */ unsigned char LifeFlg;
    /* 0x28360 */ int NowGomoraNum;
    /* 0x28364 */ int GomoraCount;
    /* 0x28368 */ unsigned char GomoraFlg[5];
    /* 0x2836D */ unsigned char Gomorahold;
    /* 0x28370 */ int GomoraMeter;
    /* 0x28374 */ int GomoraLock;
    /* 0x28378 */ signed short GomoraMode;
    /* 0x2837C */ float time;
    /* 0x28380 */ float timeCount;
    /* 0x28384 */ float timeFlg;
    /* 0x28388 */ float TempTime;
    /* 0x2838C */ int timeMode;
    /* 0x28390 */ int TempTimeMode;
    /* 0x283A0 */ sceVu0FVECTOR SpVec1;
    /* 0x283B0 */ sceVu0FVECTOR SpVec2;
    /* 0x283C0 */ sceVu0FVECTOR SpVec3;
    /* 0x283D0 */ sceVu0FVECTOR SpVec4;
    /* 0x283E0 */ sceVu0FVECTOR DeadPos;
    /* 0x283F0 */ sceVu0FVECTOR DeadRot;
    /* 0x28400 */ sceVu0FVECTOR OffSet;
    /* 0x28410 */ sceVu0FMATRIX Mat;
    /* 0x28450 */ ENTRYAFTERIMAGE_T t;
    /* 0x284A0 */ unsigned char StFlg;
    /* 0x284A4 */ float Alpha;
    /* 0x284B0 */ sceVu0FVECTOR DiscPos;
    /* 0x284C0 */ signed short EscapeCou;
    /* 0x284C4 */ int DmgCount;
    /* 0x284C8 */ int DmgWait;
    /* 0x284CC */ int Dmgtime;
    /* 0x284D0 */ int ThinkProccess;
    /* 0x284D4 */ unsigned char ImgFlg;
    /* 0x284D8 */ int AFcou;
    /* 0x284DC */ int AFtiming;
    /* 0x284E0 */ unsigned char FadeFlg;

    void InitData();
    void ResetData();
    kyviaCore2();
    ~kyviaCore2();
    void Action();
    void Main();
    void Think();
    void ThinkHEALTH();
    void ThinkNORMAL();
    void ThinkDYING();
    void ThinkESCAPE();
    void CharHoldON(float* Vec, int RangeX, int RangeY);
    void FadeCore();
    unsigned char FadeCheck();
    unsigned char GetGomoraState();
    void SetCoreState(int ste);
    int GetActNum();
    void ActionEnd();
    void ActionDecision();
    void SwitchActionPattern();
    void MoveSpline(float* point1, float* point2, float* point3, float* point4);
    void SetEnterPos(float* Setpos);
    void SetSpPoint();
    void Slave();
    int KillGomora();
    int AtkGomora();
    void FadeOutGomora();
    void FadeInGomora();
    void EntryGomora();
    void StartGomora();
}; /* size 0x284F0 */
#ifdef __MWERKS__
typedef char check_size_kyviaCore2[sizeof(kyviaCore2) == 0x284F0 ? 1 : -1];
#endif

class kyviaCore3 : public ccBoss {
public:
    /* 0x28330 */ ccClump* clumpx;
    /* 0x28334 */ ccClump* clumpw;
    /* 0x28338 */ ccAnm* anmw;
    /* 0x2833C */ int NO;
    /* 0x28340 */ int MoveFlg;
    /* 0x28344 */ int endFlg;
    /* 0x28348 */ int CoreState;
    /* 0x2834C */ int tempState;
    /* 0x28350 */ int AtkMeter;
    /* 0x28354 */ unsigned char ThinkLock;
    /* 0x28356 */ signed short kAtkFlg;
    /* 0x28358 */ int AtkThink;
    /* 0x2835C */ unsigned char LifeFlg;
    /* 0x28360 */ int NowGomoraNum;
    /* 0x28364 */ int GomoraCount;
    /* 0x28368 */ unsigned char GomoraFlg[5];
    /* 0x2836D */ unsigned char Gomorahold;
    /* 0x28370 */ int GomoraMeter;
    /* 0x28374 */ int GomoraLock;
    /* 0x28378 */ signed short GomoraMode;
    /* 0x2837C */ float time;
    /* 0x28380 */ float timeCount;
    /* 0x28384 */ float timeFlg;
    /* 0x28388 */ float TempTime;
    /* 0x2838C */ int timeMode;
    /* 0x28390 */ int TempTimeMode;
    /* 0x283A0 */ sceVu0FVECTOR SpVec1;
    /* 0x283B0 */ sceVu0FVECTOR SpVec2;
    /* 0x283C0 */ sceVu0FVECTOR SpVec3;
    /* 0x283D0 */ sceVu0FVECTOR SpVec4;
    /* 0x283E0 */ sceVu0FVECTOR DeadPos;
    /* 0x283F0 */ sceVu0FVECTOR DeadRot;
    /* 0x28400 */ sceVu0FVECTOR OffSet;
    /* 0x28410 */ sceVu0FMATRIX Mat;
    /* 0x28450 */ ENTRYAFTERIMAGE_T t;
    /* 0x284A0 */ unsigned char StFlg;
    /* 0x284A4 */ float Alpha;
    /* 0x284B0 */ sceVu0FVECTOR DiscPos;
    /* 0x284C0 */ sceVu0FVECTOR fVec;
    /* 0x284D0 */ signed short EscapeCou;
    /* 0x284D4 */ int DmgCount;
    /* 0x284D8 */ int DmgWait;
    /* 0x284DC */ int Dmgtime;
    /* 0x284E0 */ int ThinkProccess;
    /* 0x284E4 */ unsigned char ImgFlg;
    /* 0x284E8 */ int AFcou;
    /* 0x284EC */ int AFtiming;
    /* 0x284F0 */ unsigned char FadeFlg;

    void InitData();
    void ResetData();
    kyviaCore3();
    ~kyviaCore3();
    void Action();
    void Main();
    void Think();
    void ThinkHEALTH();
    void ThinkNORMAL();
    void ThinkDYING();
    void ThinkESCAPE();
    void CharHoldON(float* Vec, int RangeX, int RangeY);
    void FadeCore();
    unsigned char FadeCheck();
    unsigned char GetGomoraState();
    void SetCoreState(int ste);
    int GetActNum();
    void ActionEnd();
    void ActionDecision();
    void SwitchActionPattern();
    void MoveSpline(float* point1, float* point2, float* point3, float* point4);
    void SetEnterPos(float* Setpos);
    void SetSpPoint();
    void Slave();
    int KillGomora();
    int AtkGomora();
    void FadeOutGomora();
    void FadeInGomora();
    void EntryGomora();
    void StartGomora();
}; /* size 0x28500 */
#ifdef __MWERKS__
typedef char check_size_kyviaCore3[sizeof(kyviaCore3) == 0x28500 ? 1 : -1];
#endif

class kyviaCore4 : public ccBoss {
public:
    /* 0x28330 */ ccClump* clumpx;
    /* 0x28334 */ ccClump* clumpw;
    /* 0x28338 */ ccAnm* anmw;
    /* 0x2833C */ int NO;
    /* 0x28340 */ int MoveFlg;
    /* 0x28344 */ int endFlg;
    /* 0x28348 */ int CoreState;
    /* 0x2834C */ int tempState;
    /* 0x28350 */ int AtkMeter;
    /* 0x28354 */ unsigned char ThinkLock;
    /* 0x28358 */ signed short* kAtkFlg;
    /* 0x2835C */ int AtkThink;
    /* 0x28360 */ int NowGomoraNum;
    /* 0x28364 */ int GomoraCount;
    /* 0x28368 */ unsigned char GomoraFlg[5];
    /* 0x2836D */ unsigned char Gomorahold;
    /* 0x28370 */ int GomoraMeter;
    /* 0x28374 */ int GomoraLock;
    /* 0x28378 */ signed short GomoraMode;
    /* 0x2837C */ float time;
    /* 0x28380 */ float timeCount;
    /* 0x28384 */ float timeFlg;
    /* 0x28388 */ float TempTime;
    /* 0x2838C */ int timeMode;
    /* 0x28390 */ int TempTimeMode;
    /* 0x283A0 */ sceVu0FVECTOR SpVec1;
    /* 0x283B0 */ sceVu0FVECTOR SpVec2;
    /* 0x283C0 */ sceVu0FVECTOR SpVec3;
    /* 0x283D0 */ sceVu0FVECTOR SpVec4;
    /* 0x283E0 */ sceVu0FVECTOR DeadPos;
    /* 0x283F0 */ sceVu0FVECTOR DeadRot;
    /* 0x28400 */ sceVu0FVECTOR OffSet;
    /* 0x28410 */ sceVu0FMATRIX Mat;
    /* 0x28450 */ ENTRYAFTERIMAGE_T t;
    /* 0x284A0 */ unsigned char StFlg;
    /* 0x284A4 */ float Alpha;
    /* 0x284B0 */ sceVu0FVECTOR DiscPos;
    /* 0x284C0 */ signed short EscapeCou;
    /* 0x284C4 */ int DmgCount;
    /* 0x284C8 */ int DmgWait;
    /* 0x284CC */ int Dmgtime;
    /* 0x284D0 */ int ThinkProccess;
    /* 0x284D4 */ unsigned char ImgFlg;
    /* 0x284D8 */ int AFcou;
    /* 0x284DC */ int AFtiming;
    /* 0x284E0 */ unsigned char FadeFlg;

    void InitData();
    void ResetData();
    kyviaCore4();
    ~kyviaCore4();
    void Action();
    void Main();
    void Think();
    void ThinkHEALTH();
    void ThinkNORMAL();
    void ThinkDYING();
    void ThinkESCAPE();
    void CharHoldON(float* Vec, int RangeX, int RangeY);
    void FadeCore();
    unsigned char FadeCheck();
    unsigned char GetGomoraState();
    void SetCoreState(int ste);
    int GetActNum();
    void ActionEnd();
    void ActionDecision();
    void SwitchActionPattern();
    void MoveSpline(float* point1, float* point2, float* point3, float* point4);
    void SetEnterPos(float* Setpos);
    void SetSpPoint();
    void Slave();
    int KillGomora();
    int AtkGomora();
    void FadeOutGomora();
    void FadeInGomora();
    void EntryGomora();
    void StartGomora();
}; /* size 0x284F0 */
#ifdef __MWERKS__
typedef char check_size_kyviaCore4[sizeof(kyviaCore4) == 0x284F0 ? 1 : -1];
#endif
#endif

#endif
