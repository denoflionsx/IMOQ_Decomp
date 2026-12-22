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
    /* 0x29350, JP 0x29340 */ ccClump* clumpx;
    /* 0x29354, JP 0x29344 */ ccClump* clumpw;
    /* 0x29358, JP 0x29348 */ ccAnm* anmw;
    /* 0x2935C, JP 0x2934C */ int NO;
    /* 0x29360, JP 0x29350 */ int MoveFlg;
    /* 0x29364, JP 0x29354 */ int endFlg;
    /* 0x29368, JP 0x29358 */ unsigned char LifeFlg;
    /* 0x29369, JP 0x29359 */ unsigned char EnyFlg;
    /* 0x2936C, JP 0x2935C */ int Enyint;
    /* 0x29370, JP 0x29360 */ float Enyfloat;
    /* 0x29380, JP 0x29370 */ ENTRYAFTERIMAGE_T t;
    /* 0x293D0, JP 0x293C0 */ int AtkFlg;
    /* 0x293D4, JP 0x293C4 */ int TmpAtkFlg;
    /* 0x293D8, JP 0x293C8 */ int MyAttribute;
    /* 0x293DC, JP 0x293CC */ int AuraLv;
    /* 0x293E0, JP 0x293D0 */ ccParticleGenerator* MyAuraGp;
    /* 0x293F0, JP 0x293E0 */ sceVu0FVECTOR AuraPos;
    /* 0x29400, JP 0x293F0 */ ccBossCam* DammyBossCam;
    /* 0x29404, JP 0x293F4 */ int ripusNUM;
    /* 0x29408, JP 0x293F8 */ int AFcou;
    /* 0x2940C, JP 0x293FC */ int AFtiming;
    /* 0x29410, JP 0x29400 */ int AtkWait;
    /* 0x29414, JP 0x29404 */ int AtkTime;
    /* 0x29418, JP 0x29408 */ unsigned char AtkTmpFLg;
    /* 0x29420, JP 0x29410 */ sceVu0FVECTOR AtkTarPos;
    /* 0x29430, JP 0x29420 */ ccCharBaseParam* AtkTarBase;
    /* 0x29434, JP 0x29424 */ int DpCou;
    /* 0x29438, JP 0x29428 */ int StopMoveCount;
    /* 0x2943C, JP 0x2942C */ float time;
    /* 0x29440, JP 0x29430 */ float timeCount;
    /* 0x29444, JP 0x29434 */ int timeMode;
    /* 0x29448, JP 0x29438 */ int timeFlg;
    /* 0x2944C, JP 0x2943C */ int stopCount;
    /* 0x29450, JP 0x29440 */ unsigned char FadeFlg;
    /* 0x29452, JP 0x29442 */ signed short NowListNum;
    /* 0x29454, JP 0x29444 */ signed short** MasterList;
    /* 0x29458, JP 0x29448 */ signed short* GomoraList;
    /* 0x2945C, JP 0x2944C */ signed short KyviaLV;
    /* 0x2945E, JP 0x2944E */ signed short KyviaStep;
    /* 0x29460, JP 0x29450 */ sceVu0FVECTOR SpVec1;
    /* 0x29470, JP 0x29460 */ sceVu0FVECTOR SpVec2;
    /* 0x29480, JP 0x29470 */ sceVu0FVECTOR SpVec3;
    /* 0x29490, JP 0x29480 */ sceVu0FVECTOR SpVec4;
    /* 0x294A0, JP 0x29490 */ sceVu0FVECTOR AtkVec1;
    /* 0x294B0, JP 0x294A0 */ sceVu0FVECTOR AtkVec2;
    /* 0x294C0, JP 0x294B0 */ sceVu0FVECTOR AtkVec3;
    /* 0x294D0, JP 0x294C0 */ sceVu0FVECTOR AtkVec4;
    /* 0x294E0, JP 0x294D0 */ sceVu0FVECTOR AtkVec5;
    /* 0x294F0, JP 0x294E0 */ sceVu0FVECTOR AtkVec6;
    /* 0x29500, JP 0x294F0 */ sceVu0FVECTOR AtkVec7;
    /* 0x29510, JP 0x29500 */ sceVu0FVECTOR AtkVec8;
    /* 0x29520, JP 0x29510 */ sceVu0FVECTOR DpVec1;
    /* 0x29530, JP 0x29520 */ sceVu0FVECTOR DpVec2;
    /* 0x29540, JP 0x29530 */ sceVu0FVECTOR DpVec3;
    /* 0x29550, JP 0x29540 */ sceVu0FVECTOR DpVec4;
    /* 0x29560, JP 0x29550 */ sceVu0FVECTOR OffSet;
    /* 0x29570, JP 0x29560 */ sceVu0FVECTOR* CorePos;
    /* 0x29580, JP 0x29570 */ sceVu0FVECTOR DiscPos;
    /* 0x29590, JP 0x29580 */ sceVu0FVECTOR HitOffSet;
    /* 0x295A0, JP 0x29590 */ sceVu0FVECTOR QuakeVector;
    /* 0x295B0, JP 0x295A0 */ sceVu0FVECTOR EnterVec;
    /* 0x295C0, JP 0x295B0 */ sceVu0FVECTOR Departure;
    /* 0x295D0, JP 0x295C0 */ int MovePattern;
    /* 0x295D4, JP 0x295C4 */ unsigned char DeadVoiceFlg;
    /* 0x295D8, JP 0x295C8 */ float Alpha;
#ifndef VERSION_JP
    /* 0x295DC */ int KyviaExFlg;
#endif
    /* 0x295E0, JP 0x295CC */ unsigned char StFlg;
    /* 0x295E4, JP 0x295D0 */ int state;
    /* 0x295E8, JP 0x295D4 */ int tmpstate;

    kyviaGomora();
    // Overrides in vtable order
    void Action();
    void Think();
    void Move();
    void Affect();
    void Main();
    ~kyviaGomora();
    void InitData();
    void ResetData();
#ifndef VERSION_JP
    void KyviaExModeOn_G();
#endif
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
    void ActionEnd();
    void ActionDecision();
    void TimeAuraCount();
    void CheckCountAtkTime();
    ccChar* RndTarget();
    int GetRndSkill(int atb);
    void MoveGomora();
    void FadeGomora();
    void SwitchActionPattern();
    void MoveSpline(float* point1, float* point2, float* point3, float* point4, float SetT);
    void SetSpPoint();
    void SetAtkPoint();
    void SetDiscPos(float* POS);
    void SetMasterPos(float (*POS)[4]);
}; /* size 0x295F0, JP 0x295E0 */
#ifdef VERSION_JP
typedef char check_size_kyviaGomora[sizeof(kyviaGomora) == 0x295E0 ? 1 : -1];
#else
typedef char check_size_kyviaGomora[sizeof(kyviaGomora) == 0x295F0 ? 1 : -1];
#endif

static signed short GomoList1_1[5] = { 3, 3, 3, 2, 0 };
static signed short GomoList1_2[5] = { 0, 1, 1, 1, 2 };
static signed short GomoList1_3[5] = { 3, 3, 0, 1, 2 };
#ifdef VERSION_JP
static signed short* Gomora1[4] = { GomoList1_1, GomoList1_2, GomoList1_3, 0 };
#endif
static signed short GomoList2_11[5] = { 3, 3, 3, 4, 4 };
static signed short GomoList2_12[5] = { 0, 3, 3, 3, 4 };
static signed short GomoList2_21[5] = { 1, 3, 3, 3, 4 };
static signed short GomoList2_22[5] = { 0, 3, 3, 3, 4 };
static signed short GomoList2_23[5] = { 0, 0, 3, 3, 1 };
#ifndef VERSION_JP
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
#ifndef VERSION_JP
static signed short GomoList4_EX_1[5] = { 3, 3, 3, 4, 4 };
static signed short GomoList4_EX_2[5] = { 1, 3, 3, 4, 4 };
static signed short* Gomora1[4] = { GomoList1_1, GomoList1_2, GomoList1_3, 0 };
#endif
static signed short* Gomora2_1[4] = { GomoList2_11, GomoList2_11, GomoList2_12, 0 };
static signed short* Gomora2_2[4] = { GomoList2_21, GomoList2_22, GomoList2_23, 0 };
#ifndef VERSION_JP
static signed short* Gomora3_1[3] = { GomoList3_11, GomoList3_12, 0 };
static signed short* Gomora3_2[3] = { GomoList3_21, GomoList3_22, 0 };
static signed short* Gomora3_3[4] = { GomoList3_31, GomoList3_32, GomoList3_33, 0 };
#endif
static signed short* Gomora4_1[4] = { GomoList4_11, GomoList4_12, GomoList2_21, 0 };
static signed short* Gomora4_2[4] = { GomoList4_21, GomoList4_22, GomoList4_23, 0 };
static signed short* Gomora4_3[4] = { GomoList2_21, GomoList2_22, GomoList2_23, 0 };
#ifndef VERSION_JP
static signed short* Gomora4_EX[4] = { GomoList4_EX_1, GomoList4_EX_2, GomoList4_EX_2, 0 };
#endif
static signed short** AllGomoraList_1[2] = { Gomora1, 0 };
static signed short** AllGomoraList_2[3] = { Gomora2_1, Gomora2_2, 0 };
#ifdef VERSION_JP
static signed short** AllGomoraList_4[4] = { Gomora4_1, Gomora4_2, Gomora4_3, 0 };
#else
static signed short** AllGomoraList_3[4] = { Gomora3_1, Gomora3_2, Gomora3_3, 0 };
static signed short** AllGomoraList_4[5] = { Gomora4_1, Gomora4_2, Gomora4_3, Gomora4_EX, 0 };
#endif
static signed short Skill_VARIOUS[7] = { 156, 157, 158, 159, 160, 161, 162 };
static signed short Skill_DOWNER[12] = { 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174 };

#ifdef VERSION_JP
class kyviaGomora4 : public ccBoss {
public:
    /* 0x29340 */ ccClump* clumpx;
    /* 0x29344 */ ccClump* clumpw;
    /* 0x29348 */ ccAnm* anmw;
    /* 0x2934C */ int NO;
    /* 0x29350 */ int MoveFlg;
    /* 0x29354 */ int endFlg;
    /* 0x29358 */ unsigned char LifeFlg;
    /* 0x29359 */ unsigned char EnyFlg;
    /* 0x2935C */ int Enyint;
    /* 0x29360 */ float Enyfloat;
    /* 0x29370 */ ENTRYAFTERIMAGE_T t;
    /* 0x293C0 */ int AtkFlg;
    /* 0x293C4 */ int TmpAtkFlg;
    /* 0x293C8 */ int AFcou;
    /* 0x293CC */ int AFtiming;
    /* 0x293D0 */ signed short AtkWait;
    /* 0x293D4 */ float time;
    /* 0x293D8 */ float timeCount;
    /* 0x293DC */ int timeMode;
    /* 0x293E0 */ int timeFlg;
    /* 0x293E4 */ int stopCount;
    /* 0x293E8 */ unsigned char FadeFlg;
    /* 0x293F0 */ sceVu0FVECTOR SpVec1;
    /* 0x29400 */ sceVu0FVECTOR SpVec2;
    /* 0x29410 */ sceVu0FVECTOR SpVec3;
    /* 0x29420 */ sceVu0FVECTOR SpVec4;
    /* 0x29430 */ sceVu0FVECTOR AtkVec1;
    /* 0x29440 */ sceVu0FVECTOR AtkVec2;
    /* 0x29450 */ sceVu0FVECTOR AtkVec3;
    /* 0x29460 */ sceVu0FVECTOR AtkVec4;
    /* 0x29470 */ sceVu0FVECTOR AtkVec5;
    /* 0x29480 */ sceVu0FVECTOR AtkVec6;
    /* 0x29490 */ sceVu0FVECTOR AtkVec7;
    /* 0x294A0 */ sceVu0FVECTOR AtkVec8;
    /* 0x294B0 */ sceVu0FVECTOR OffSet;
    /* 0x294C0 */ float (*CorePos)[4];
    /* 0x294D0 */ sceVu0FVECTOR DiscPos;
    /* 0x294E0 */ sceVu0FVECTOR HitOffSet;
    /* 0x294F0 */ float Alpha;
    /* 0x294F4 */ unsigned char StFlg;
    /* 0x294F8 */ int state;
    /* 0x294FC */ int tmpstate;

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
}; /* size 0x29500 */
#ifdef __MWERKS__
typedef char check_size_kyviaGomora4[sizeof(kyviaGomora4) == 0x29500 ? 1 : -1];
#endif
#endif

#endif
