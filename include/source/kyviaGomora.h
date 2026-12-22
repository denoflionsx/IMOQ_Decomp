#line 2 "D:\\usr\\RpgUS\\prog\\source\\kyviaGomora.h"
#ifndef KYVIAGOMORA_H
#define KYVIAGOMORA_H

#include "libvu0.h"
#include "source/boss.h"

class ccAnm;
class ccBossCam;
class ccCharBaseParam;
class ccClump;
class ccParticleGenerator;

class kyviaGomora : public ccBoss {
public:
    /* 0x29350, JP 0x28330 */ ccClump* clumpx;
    /* 0x29354, JP 0x28334 */ ccClump* clumpw;
    /* 0x29358, JP 0x28338 */ ccAnm* anmw;
    /* 0x2935C, JP 0x2833C */ int NO;
    /* 0x29360, JP 0x28340 */ int MoveFlg;
    /* 0x29364, JP 0x28344 */ int endFlg;
    /* 0x29368, JP 0x28348 */ unsigned char LifeFlg;
    /* 0x29369, JP 0x28349 */ unsigned char EnyFlg;
    /* 0x2936C, JP 0x2834C */ int Enyint;
    /* 0x29370, JP 0x28350 */ float Enyfloat;
    /* 0x29380, JP 0x28360 */ ENTRYAFTERIMAGE_T t;
    /* 0x293D0, JP 0x283B0 */ int AtkFlg;
    /* 0x293D4, JP 0x283B4 */ int TmpAtkFlg;
#ifndef VERSION_JP
    /* 0x293D8 */ int MyAttribute;
    /* 0x293DC */ int AuraLv;
    /* 0x293E0 */ ccParticleGenerator* MyAuraGp;
    /* 0x293F0 */ sceVu0FVECTOR AuraPos;
    /* 0x29400 */ ccBossCam* DammyBossCam;
    /* 0x29404 */ int ripusNUM;
#endif
    /* 0x29408, JP 0x283B8 */ int AFcou;
    /* 0x2940C, JP 0x283BC */ int AFtiming;
#ifdef VERSION_JP
    /* 0x283C0 */ signed short AtkWait;
#else
    /* 0x29410 */ int AtkWait;
    /* 0x29414 */ int AtkTime;
    /* 0x29418 */ unsigned char AtkTmpFLg;
    /* 0x29420 */ sceVu0FVECTOR AtkTarPos;
    /* 0x29430 */ ccCharBaseParam* AtkTarBase;
    /* 0x29434 */ int DpCou;
    /* 0x29438 */ int StopMoveCount;
#endif
    /* 0x2943C, JP 0x283C4 */ float time;
    /* 0x29440, JP 0x283C8 */ float timeCount;
    /* 0x29444, JP 0x283CC */ int timeMode;
    /* 0x29448, JP 0x283D0 */ int timeFlg;
    /* 0x2944C, JP 0x283D4 */ int stopCount;
    /* 0x29450, JP 0x283D8 */ unsigned char FadeFlg;
#ifndef VERSION_JP
    /* 0x29452 */ signed short NowListNum;
    /* 0x29454 */ signed short** MasterList;
    /* 0x29458 */ signed short* GomoraList;
    /* 0x2945C */ signed short KyviaLV;
    /* 0x2945E */ signed short KyviaStep;
#endif
    /* 0x29460, JP 0x283E0 */ sceVu0FVECTOR SpVec1;
    /* 0x29470, JP 0x283F0 */ sceVu0FVECTOR SpVec2;
    /* 0x29480, JP 0x28400 */ sceVu0FVECTOR SpVec3;
    /* 0x29490, JP 0x28410 */ sceVu0FVECTOR SpVec4;
    /* 0x294A0, JP 0x28420 */ sceVu0FVECTOR AtkVec1;
    /* 0x294B0, JP 0x28430 */ sceVu0FVECTOR AtkVec2;
    /* 0x294C0, JP 0x28440 */ sceVu0FVECTOR AtkVec3;
    /* 0x294D0, JP 0x28450 */ sceVu0FVECTOR AtkVec4;
    /* 0x294E0, JP 0x28460 */ sceVu0FVECTOR AtkVec5;
    /* 0x294F0, JP 0x28470 */ sceVu0FVECTOR AtkVec6;
    /* 0x29500, JP 0x28480 */ sceVu0FVECTOR AtkVec7;
    /* 0x29510, JP 0x28490 */ sceVu0FVECTOR AtkVec8;
#ifndef VERSION_JP
    /* 0x29520 */ sceVu0FVECTOR DpVec1;
    /* 0x29530 */ sceVu0FVECTOR DpVec2;
    /* 0x29540 */ sceVu0FVECTOR DpVec3;
    /* 0x29550 */ sceVu0FVECTOR DpVec4;
#endif
    /* 0x29560, JP 0x284A0 */ sceVu0FVECTOR OffSet;
#ifdef VERSION_JP
    /* 0x284B0 */ float (*CorePos)[4];
#else
    /* 0x29570 */ sceVu0FVECTOR* CorePos;
#endif
    /* 0x29580, JP 0x284C0 */ sceVu0FVECTOR DiscPos;
    /* 0x29590, JP 0x284D0 */ sceVu0FVECTOR HitOffSet;
#ifndef VERSION_JP
    /* 0x295A0 */ sceVu0FVECTOR QuakeVector;
    /* 0x295B0 */ sceVu0FVECTOR EnterVec;
    /* 0x295C0 */ sceVu0FVECTOR Departure;
    /* 0x295D0 */ int MovePattern;
    /* 0x295D4 */ unsigned char DeadVoiceFlg;
#endif
    /* 0x295D8, JP 0x284E0 */ float Alpha;
#ifndef VERSION_JP
    /* 0x295DC */ int KyviaExFlg;
#endif
    /* 0x295E0, JP 0x284E4 */ unsigned char StFlg;
    /* 0x295E4, JP 0x284E8 */ int state;
    /* 0x295E8, JP 0x284EC */ int tmpstate;

#ifdef VERSION_JP
    void InitData();
    void SetGomoraState(int sta);
#endif
    kyviaGomora();
#ifdef VERSION_JP
    ~kyviaGomora();
#endif
    void Action();
#ifndef VERSION_JP
    void Think();
    void Move();
    void Affect();
#endif
    void Main();
#ifdef VERSION_JP
    void Move();
    void Think();
#else
    ~kyviaGomora();
    void InitData();
    void ResetData();
    void KyviaExModeOn_G();
    void GomoraInit(int kLv);
    int GetAttribute();
    int StartInit();
    void Start()
    {
        timeFlg = 1;
        state = 1;
    }

    void SetGomoraState(int sta);
    int DepartureMove();
    void NextGList();
    void ListStepUp(int num);
    void TargetSetting();
#endif
    void ActionEnd();
    void ActionDecision();
#ifndef VERSION_JP
    void TimeAuraCount();
    void CheckCountAtkTime();
    ccChar* RndTarget();
    int GetRndSkill(int atb);
#endif
    void MoveGomora();
    void FadeGomora();
    void SwitchActionPattern();
    void MoveSpline(float* point1, float* point2, float* point3, float* point4, float SetT);
    void SetSpPoint();
    void SetAtkPoint();
    void SetDiscPos(float* POS);
    void SetMasterPos(float (*POS)[4]);
}; /* size 0x295F0, JP 0x284F0 */
#ifdef VERSION_JP
#ifdef __MWERKS__
typedef char check_size_kyviaGomora[sizeof(kyviaGomora) == 0x284F0 ? 1 : -1];
#endif

class kyviaGomora2 : public ccBoss {
public:
    /* 0x28330 */ ccClump* clumpx;
    /* 0x28334 */ ccClump* clumpw;
    /* 0x28338 */ ccAnm* anmw;
    /* 0x2833C */ int NO;
    /* 0x28340 */ int MoveFlg;
    /* 0x28344 */ int endFlg;
    /* 0x28348 */ unsigned char LifeFlg;
    /* 0x28349 */ unsigned char EnyFlg;
    /* 0x2834C */ int Enyint;
    /* 0x28350 */ float Enyfloat;
    /* 0x28360 */ ENTRYAFTERIMAGE_T t;
    /* 0x283B0 */ int AtkFlg;
    /* 0x283B4 */ int TmpAtkFlg;
    /* 0x283B8 */ int AFcou;
    /* 0x283BC */ int AFtiming;
    /* 0x283C0 */ signed short AtkWait;
    /* 0x283C4 */ float time;
    /* 0x283C8 */ float timeCount;
    /* 0x283CC */ int timeMode;
    /* 0x283D0 */ int timeFlg;
    /* 0x283D4 */ int stopCount;
    /* 0x283D8 */ unsigned char FadeFlg;
    /* 0x283E0 */ sceVu0FVECTOR SpVec1;
    /* 0x283F0 */ sceVu0FVECTOR SpVec2;
    /* 0x28400 */ sceVu0FVECTOR SpVec3;
    /* 0x28410 */ sceVu0FVECTOR SpVec4;
    /* 0x28420 */ sceVu0FVECTOR AtkVec1;
    /* 0x28430 */ sceVu0FVECTOR AtkVec2;
    /* 0x28440 */ sceVu0FVECTOR AtkVec3;
    /* 0x28450 */ sceVu0FVECTOR AtkVec4;
    /* 0x28460 */ sceVu0FVECTOR AtkVec5;
    /* 0x28470 */ sceVu0FVECTOR AtkVec6;
    /* 0x28480 */ sceVu0FVECTOR AtkVec7;
    /* 0x28490 */ sceVu0FVECTOR AtkVec8;
    /* 0x284A0 */ sceVu0FVECTOR OffSet;
    /* 0x284B0 */ float (*CorePos)[4];
    /* 0x284C0 */ sceVu0FVECTOR DiscPos;
    /* 0x284D0 */ sceVu0FVECTOR HitOffSet;
    /* 0x284E0 */ float Alpha;
    /* 0x284E4 */ unsigned char StFlg;
    /* 0x284E8 */ int state;
    /* 0x284EC */ int tmpstate;

    void InitData();
    void SetGomoraState(int sta);
    kyviaGomora2();
    ~kyviaGomora2();
    void Action();
    void Main();
    void Move();
    void Think();
    void ActionEnd();
    void ActionDecision();
    void MoveGomora();
    void FadeGomora();
    void SwitchActionPattern();
    void MoveSpline(float* point1, float* point2, float* point3, float* point4, float SetT);
    void SetSpPoint();
    void SetAtkPoint();
    void SetDiscPos(float* POS);
    void SetMasterPos(float (*POS)[4]);
}; /* size 0x284F0 */
#ifdef __MWERKS__
typedef char check_size_kyviaGomora2[sizeof(kyviaGomora2) == 0x284F0 ? 1 : -1];
#endif

class kyviaGomora3 : public ccBoss {
public:
    /* 0x28330 */ ccClump* clumpx;
    /* 0x28334 */ ccClump* clumpw;
    /* 0x28338 */ ccAnm* anmw;
    /* 0x2833C */ int NO;
    /* 0x28340 */ int MoveFlg;
    /* 0x28344 */ int endFlg;
    /* 0x28348 */ unsigned char LifeFlg;
    /* 0x28349 */ unsigned char EnyFlg;
    /* 0x2834C */ int Enyint;
    /* 0x28350 */ float Enyfloat;
    /* 0x28360 */ ENTRYAFTERIMAGE_T t;
    /* 0x283B0 */ int AtkFlg;
    /* 0x283B4 */ int TmpAtkFlg;
    /* 0x283B8 */ int AFcou;
    /* 0x283BC */ int AFtiming;
    /* 0x283C0 */ signed short AtkWait;
    /* 0x283C4 */ float time;
    /* 0x283C8 */ float timeCount;
    /* 0x283CC */ int timeMode;
    /* 0x283D0 */ int timeFlg;
    /* 0x283D4 */ int stopCount;
    /* 0x283D8 */ unsigned char FadeFlg;
    /* 0x283E0 */ sceVu0FVECTOR SpVec1;
    /* 0x283F0 */ sceVu0FVECTOR SpVec2;
    /* 0x28400 */ sceVu0FVECTOR SpVec3;
    /* 0x28410 */ sceVu0FVECTOR SpVec4;
    /* 0x28420 */ sceVu0FVECTOR AtkVec1;
    /* 0x28430 */ sceVu0FVECTOR AtkVec2;
    /* 0x28440 */ sceVu0FVECTOR AtkVec3;
    /* 0x28450 */ sceVu0FVECTOR AtkVec4;
    /* 0x28460 */ sceVu0FVECTOR AtkVec5;
    /* 0x28470 */ sceVu0FVECTOR AtkVec6;
    /* 0x28480 */ sceVu0FVECTOR AtkVec7;
    /* 0x28490 */ sceVu0FVECTOR AtkVec8;
    /* 0x284A0 */ sceVu0FVECTOR OffSet;
    /* 0x284B0 */ float (*CorePos)[4];
    /* 0x284C0 */ sceVu0FVECTOR DiscPos;
    /* 0x284D0 */ sceVu0FVECTOR HitOffSet;
    /* 0x284E0 */ float Alpha;
    /* 0x284E4 */ unsigned char StFlg;
    /* 0x284E8 */ int state;
    /* 0x284EC */ int tmpstate;

    void InitData();
    void SetGomoraState(int sta);
    kyviaGomora3();
    ~kyviaGomora3();
    void Action();
    void Main();
    void Move();
    void Think();
    void ActionEnd();
    void ActionDecision();
    void MoveGomora();
    void FadeGomora();
    void SwitchActionPattern();
    void MoveSpline(float* point1, float* point2, float* point3, float* point4, float SetT);
    void SetSpPoint();
    void SetAtkPoint();
    void SetDiscPos(float* POS);
    void SetMasterPos(float (*POS)[4]);
}; /* size 0x284F0 */
#ifdef __MWERKS__
typedef char check_size_kyviaGomora3[sizeof(kyviaGomora3) == 0x284F0 ? 1 : -1];
#endif

class kyviaGomora4 : public ccBoss {
public:
    /* 0x28330 */ ccClump* clumpx;
    /* 0x28334 */ ccClump* clumpw;
    /* 0x28338 */ ccAnm* anmw;
    /* 0x2833C */ int NO;
    /* 0x28340 */ int MoveFlg;
    /* 0x28344 */ int endFlg;
    /* 0x28348 */ unsigned char LifeFlg;
    /* 0x28349 */ unsigned char EnyFlg;
    /* 0x2834C */ int Enyint;
    /* 0x28350 */ float Enyfloat;
    /* 0x28360 */ ENTRYAFTERIMAGE_T t;
    /* 0x283B0 */ int AtkFlg;
    /* 0x283B4 */ int TmpAtkFlg;
    /* 0x283B8 */ int AFcou;
    /* 0x283BC */ int AFtiming;
    /* 0x283C0 */ signed short AtkWait;
    /* 0x283C4 */ float time;
    /* 0x283C8 */ float timeCount;
    /* 0x283CC */ int timeMode;
    /* 0x283D0 */ int timeFlg;
    /* 0x283D4 */ int stopCount;
    /* 0x283D8 */ unsigned char FadeFlg;
    /* 0x283E0 */ sceVu0FVECTOR SpVec1;
    /* 0x283F0 */ sceVu0FVECTOR SpVec2;
    /* 0x28400 */ sceVu0FVECTOR SpVec3;
    /* 0x28410 */ sceVu0FVECTOR SpVec4;
    /* 0x28420 */ sceVu0FVECTOR AtkVec1;
    /* 0x28430 */ sceVu0FVECTOR AtkVec2;
    /* 0x28440 */ sceVu0FVECTOR AtkVec3;
    /* 0x28450 */ sceVu0FVECTOR AtkVec4;
    /* 0x28460 */ sceVu0FVECTOR AtkVec5;
    /* 0x28470 */ sceVu0FVECTOR AtkVec6;
    /* 0x28480 */ sceVu0FVECTOR AtkVec7;
    /* 0x28490 */ sceVu0FVECTOR AtkVec8;
    /* 0x284A0 */ sceVu0FVECTOR OffSet;
    /* 0x284B0 */ float (*CorePos)[4];
    /* 0x284C0 */ sceVu0FVECTOR DiscPos;
    /* 0x284D0 */ sceVu0FVECTOR HitOffSet;
    /* 0x284E0 */ float Alpha;
    /* 0x284E4 */ unsigned char StFlg;
    /* 0x284E8 */ int state;
    /* 0x284EC */ int tmpstate;

    void InitData();
    void SetGomoraState(int sta);
    kyviaGomora4();
    ~kyviaGomora4();
    void Action();
    void Main();
    void Move();
    void Think();
    void ActionEnd();
    void ActionDecision();
    void MoveGomora();
    void FadeGomora();
    void SwitchActionPattern();
    void MoveSpline(float* point1, float* point2, float* point3, float* point4, float SetT);
    void SetSpPoint();
    void SetAtkPoint();
    void SetDiscPos(float* POS);
    void SetMasterPos(float (*POS)[4]);
}; /* size 0x284F0 */
#ifdef __MWERKS__
typedef char check_size_kyviaGomora4[sizeof(kyviaGomora4) == 0x284F0 ? 1 : -1];
#endif
#else
typedef char check_size_kyviaGomora[sizeof(kyviaGomora) == 0x295F0 ? 1 : -1];

static signed short GomoList1_1[5] = { 3, 3, 3, 2, 0 };
static signed short GomoList1_2[5] = { 0, 1, 1, 1, 2 };
static signed short GomoList1_3[5] = { 3, 3, 0, 1, 2 };
#ifdef VERSION_US
static signed short* Gomora1[4] = { GomoList1_1, GomoList1_2, GomoList1_3, 0 };
#endif
static signed short GomoList2_11[5] = { 3, 3, 3, 4, 4 };
static signed short GomoList2_12[5] = { 0, 3, 3, 3, 4 };
static signed short GomoList2_21[5] = { 1, 3, 3, 3, 4 };
static signed short GomoList2_22[5] = { 0, 3, 3, 3, 4 };
static signed short GomoList2_23[5] = { 0, 0, 3, 3, 1 };
#ifndef VERSION_US
static signed short GomoList3_11[5] = { 3, 3, 3, 4, 4 };
static signed short GomoList3_12[5] = { 1, 1, 3, 4, 4 };
static signed short GomoList3_21[5] = { 1, 3, 3, 3, 4 };
static signed short GomoList3_22[5] = { 0, 3, 3, 4, 4 };
static signed short GomoList3_31[5] = { 3, 3, 3, 3, 3 };
static signed short GomoList3_32[5] = { 0, 3, 3, 3, 4 };
static signed short GomoList3_33[5] = { 0, 3, 3, 1, 1 };
#endif
static signed short GomoList4_11[5] = { 3, 3, 3, 4, 4 };
static signed short GomoList4_12[5] = { 0, 3, 3, 4, 4 };
static signed short GomoList4_21[5] = { 1, 3, 3, 3, 4 };
static signed short GomoList4_22[5] = { 0, 3, 3, 3, 4 };
static signed short GomoList4_23[5] = { 0, 3, 3, 3, 1 };
static signed short GomoList4_EX_1[5] = { 3, 3, 3, 4, 4 };
static signed short GomoList4_EX_2[5] = { 1, 3, 3, 4, 4 };
#ifndef VERSION_US
static signed short* Gomora1[4] = { GomoList1_1, GomoList1_2, GomoList1_3, 0 };
#endif
static signed short* Gomora2_1[4] = { GomoList2_11, GomoList2_11, GomoList2_12, 0 };
static signed short* Gomora2_2[4] = { GomoList2_21, GomoList2_22, GomoList2_23, 0 };
#ifndef VERSION_US
static signed short* Gomora3_1[3] = { GomoList3_11, GomoList3_12, 0 };
static signed short* Gomora3_2[3] = { GomoList3_21, GomoList3_22, 0 };
static signed short* Gomora3_3[4] = { GomoList3_31, GomoList3_32, GomoList3_33, 0 };
#endif
static signed short* Gomora4_1[4] = { GomoList4_11, GomoList4_12, GomoList2_21, 0 };
static signed short* Gomora4_2[4] = { GomoList4_21, GomoList4_22, GomoList4_23, 0 };
static signed short* Gomora4_3[4] = { GomoList2_21, GomoList2_22, GomoList2_23, 0 };
#ifdef VERSION_US
static signed short* Gomora4_EX[3] = { GomoList4_EX_1, GomoList4_EX_2, 0 };
#else
static signed short* Gomora4_EX[4] = { GomoList4_EX_1, GomoList4_EX_2, GomoList4_EX_2, 0 };
#endif
static signed short** AllGomoraList_1[2] = { Gomora1, 0 };
static signed short** AllGomoraList_2[3] = { Gomora2_1, Gomora2_2, 0 };
#ifndef VERSION_US
static signed short** AllGomoraList_3[4] = { Gomora3_1, Gomora3_2, Gomora3_3, 0 };
#endif
static signed short** AllGomoraList_4[5] = { Gomora4_1, Gomora4_2, Gomora4_3, Gomora4_EX, 0 };
static signed short Skill_VARIOUS[7] = { 156, 157, 158, 159, 160, 161, 162 };
static signed short Skill_DOWNER[12] = { 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174 };
#endif

#endif
