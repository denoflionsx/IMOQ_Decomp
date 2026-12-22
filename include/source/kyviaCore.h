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
    /* 0x29350, JP 0x29340 */ ccClump* clumpx;
    /* 0x29354, JP 0x29344 */ ccClump* clumpw;
    /* 0x29358, JP 0x29348 */ ccAnm* anmw;
    /* 0x2935C, JP 0x2934C */ int Myattribute;
    /* 0x29360, JP 0x29350 */ ccParticleGenerator* Aura;
    /* 0x29364, JP 0x29354 */ ccParticleGenerator* Aura2;
    /* 0x29370, JP 0x29360 */ ccParticleForceField ff;
    /* 0x293A0, JP 0x29390 */ int NO;
    /* 0x293A4, JP 0x29394 */ int MoveFlg;
    /* 0x293A8, JP 0x29398 */ int endFlg;
    /* 0x293AC, JP 0x2939C */ int CoreState;
    /* 0x293B0, JP 0x293A0 */ int tempState;
    /* 0x293B4, JP 0x293A4 */ int AtkMeter;
    /* 0x293B8, JP 0x293A8 */ unsigned char DeadFlg;
    /* 0x293BC, JP 0x293AC */ int DeadCount;
    /* 0x293C0, JP 0x293B0 */ unsigned char ThinkLock;
    /* 0x293C2, JP 0x293B2 */ signed short kAtkFlg;
    /* 0x293C4, JP 0x293B4 */ signed short kDmgFlg;
    /* 0x293C8, JP 0x293B8 */ int AtkThink;
    /* 0x293CC, JP 0x293BC */ signed short KyviaLV;
    /* 0x293CE, JP 0x293BE */ signed short KyviaStep;
    /* 0x293D0, JP 0x293C0 */ signed short ConeVoiceCou;
#ifndef VERSION_JP
    /* 0x293D4 */ int KyviaExFlg;
#endif
    /* 0x293D8, JP 0x293C4 */ ccBossCam* DammyBossCam;
    /* 0x293DC, JP 0x293C8 */ int NowGomoraNum;
    /* 0x293E0, JP 0x293CC */ int GomoraCount;
    /* 0x293E4, JP 0x293D0 */ int GcuntRimit;
    /* 0x293E8, JP 0x293D4 */ int GsCount;
    /* 0x293EC, JP 0x293D8 */ int GsRimit;
    /* 0x293F0, JP 0x293DC */ unsigned char GomoraFlg[5];
    /* 0x293F6, JP 0x293E2 */ signed short Gomorahold;
    /* 0x293F8, JP 0x293E4 */ int GomoraMeter;
    /* 0x293FC, JP 0x293E8 */ int GomoraLock;
    /* 0x29400, JP 0x293EC */ signed short GomoraMode;
#ifndef VERSION_JP
    /* 0x29410 */ sceVu0FVECTOR GomoraKpos;
#endif
    /* 0x29420, JP 0x293F0 */ float time;
    /* 0x29424, JP 0x293F4 */ float timeCount;
    /* 0x29428, JP 0x293F8 */ float timeFlg;
    /* 0x2942C, JP 0x293FC */ float TempTime;
    /* 0x29430, JP 0x29400 */ int timeMode;
    /* 0x29434, JP 0x29404 */ int TempTimeMode;
    /* 0x29440, JP 0x29410 */ sceVu0FVECTOR SpVec1;
    /* 0x29450, JP 0x29420 */ sceVu0FVECTOR SpVec2;
    /* 0x29460, JP 0x29430 */ sceVu0FVECTOR SpVec3;
    /* 0x29470, JP 0x29440 */ sceVu0FVECTOR SpVec4;
    /* 0x29480, JP 0x29450 */ sceVu0FVECTOR DeadPos;
    /* 0x29490, JP 0x29460 */ sceVu0FVECTOR DeadRot;
    /* 0x294A0, JP 0x29470 */ sceVu0FVECTOR OffSet;
    /* 0x294B0, JP 0x29480 */ sceVu0FMATRIX Mat;
    /* 0x294F0, JP 0x294C0 */ ENTRYAFTERIMAGE_T t;
    /* 0x29540, JP 0x29510 */ unsigned char StFlg;
    /* 0x29544, JP 0x29514 */ float Alpha;
    /* 0x29550, JP 0x29520 */ sceVu0FVECTOR DiscPos;
    /* 0x29560, JP 0x29530 */ sceVu0FVECTOR fVec;
    /* 0x29570, JP 0x29540 */ signed short EscapeCou;
    /* 0x29574, JP 0x29544 */ int DmgCount;
    /* 0x29578, JP 0x29548 */ int DmgWait;
    /* 0x2957C, JP 0x2954C */ int NowDmgtime;
    /* 0x29580, JP 0x29550 */ int Dmgtime;
    /* 0x29584, JP 0x29554 */ int ThinkProccess;
    /* 0x29588, JP 0x29558 */ unsigned char ImgFlg;
    /* 0x2958C, JP 0x2955C */ int AFcou;
    /* 0x29590, JP 0x29560 */ int AFtiming;
    /* 0x29594, JP 0x29564 */ unsigned char FadeFlg;
    /* 0x29598, JP 0x29568 */ int db_Flg;
    /* 0x2959C, JP 0x2956C */ int MovePattern;

    kyviaCore();
    // Overrides in vtable order
    void Action();
    void Think();
    void Affect();
    void Slave();
    void Main();
    ~kyviaCore();
    void InitData();
    void ResetData();
    void CoreInit(signed short kLv);
    void SetCoreBaseParam(int kLv, int attribute);
    void StartInit();
    void ActionStart();
#ifndef VERSION_JP
    void ActionStart_K();
    void KyviaExModeOn();
#endif
    void CoreVoice(int Mode);
    void ThinkESCAPE();
    void ChangeAttribute();
    void CharHoldON(float* Vec, int RangeX, int RangeY);
    void FadeCore();
#ifndef VERSION_JP
    void EndFadeEX();
#endif
    unsigned char FadeCheck();
    unsigned char GetGomoraState(int CheckCase);
    void JudgmentDmgAnm();
    void CheckCountAtkTime();
    void CheckCountGomora();
#ifndef VERSION_JP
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
    int EntrySlave(int sn, int on);
    kyviaGomora* GetGomoraTbl();
    void StepGomoraList();
    void StepAllGomoraList();
    int KillGomora();
    int AtkGomora();
    void FadeOutGomora();
    void FadeInGomora();
    void EntryGomora();
    void StartGomora();
    int CheckGomoraSkillAct(int ID);

    void SetAtkFlag(short f)
    {
        kAtkFlg = f;
    }

    // Mutation
    short GetAtkFlag()
#ifndef VERSION_US
    {
        return kAtkFlg;
    }

    // Kyvia04 reads the core count through a getter.
    int GetDeadCount()
#endif
    {
#ifdef VERSION_US
        return kAtkFlg;
#else
        return DeadCount;
#endif
    }

    void SetDammyBossCam(ccBossCam* c)
    {
        DammyBossCam = c;
    }
}; /* size 0x295A0, JP 0x29570 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_kyviaCore[sizeof(kyviaCore) == 0x29570 ? 1 : -1];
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
class kyviaCore4 : public ccBoss {
public:
    /* 0x29340 */ ccClump* clumpx;
    /* 0x29344 */ ccClump* clumpw;
    /* 0x29348 */ ccAnm* anmw;
    /* 0x2934C */ int NO;
    /* 0x29350 */ int MoveFlg;
    /* 0x29354 */ int endFlg;
    /* 0x29358 */ int CoreState;
    /* 0x2935C */ int tempState;
    /* 0x29360 */ int AtkMeter;
    /* 0x29364 */ unsigned char ThinkLock;
    /* 0x29368 */ signed short* kAtkFlg;
    /* 0x2936C */ int AtkThink;
    /* 0x29370 */ int NowGomoraNum;
    /* 0x29374 */ int GomoraCount;
    /* 0x29378 */ unsigned char GomoraFlg[5];
    /* 0x2937D */ unsigned char Gomorahold;
    /* 0x29380 */ int GomoraMeter;
    /* 0x29384 */ int GomoraLock;
    /* 0x29388 */ signed short GomoraMode;
    /* 0x2938C */ float time;
    /* 0x29390 */ float timeCount;
    /* 0x29394 */ float timeFlg;
    /* 0x29398 */ float TempTime;
    /* 0x2939C */ int timeMode;
    /* 0x293A0 */ int TempTimeMode;
    /* 0x293B0 */ sceVu0FVECTOR SpVec1;
    /* 0x293C0 */ sceVu0FVECTOR SpVec2;
    /* 0x293D0 */ sceVu0FVECTOR SpVec3;
    /* 0x293E0 */ sceVu0FVECTOR SpVec4;
    /* 0x293F0 */ sceVu0FVECTOR DeadPos;
    /* 0x29400 */ sceVu0FVECTOR DeadRot;
    /* 0x29410 */ sceVu0FVECTOR OffSet;
    /* 0x29420 */ sceVu0FMATRIX Mat;
    /* 0x29460 */ ENTRYAFTERIMAGE_T t;
    /* 0x294B0 */ unsigned char StFlg;
    /* 0x294B4 */ float Alpha;
    /* 0x294C0 */ sceVu0FVECTOR DiscPos;
    /* 0x294D0 */ signed short EscapeCou;
    /* 0x294D4 */ int DmgCount;
    /* 0x294D8 */ int DmgWait;
    /* 0x294DC */ int Dmgtime;
    /* 0x294E0 */ int ThinkProccess;
    /* 0x294E4 */ unsigned char ImgFlg;
    /* 0x294E8 */ int AFcou;
    /* 0x294EC */ int AFtiming;
    /* 0x294F0 */ unsigned char FadeFlg;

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
}; /* size 0x29500 */
#ifdef __MWERKS__
typedef char check_size_kyviaCore4[sizeof(kyviaCore4) == 0x29500 ? 1 : -1];
#endif
#endif

#endif
