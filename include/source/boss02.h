#line 2 "D:\\usr\\RpgUS\\prog\\source\\boss02.h"
#ifndef BOSS02_H
#define BOSS02_H

#include "source/boss.h"
#include "source/bosseff.h"

class ccTscb;

class ccSkillParam;
class BreakMirror;
class ccBoss02Slave;

class ccBoss02 : public ccBoss {
public:
    /* 0x29350, JP 0x28330 */ ccAnm* anmw;
    /* 0x29360, JP 0x28340 */ sceVu0FVECTOR InitVector;
    /* 0x29370, JP 0x28350 */ int ActionFlg;
    /* 0x29374, JP 0x28354 */ unsigned char Escape;
    /* 0x29375, JP 0x28355 */ unsigned char EnyFlg;
    /* 0x29378, JP 0x28358 */ int Enyint;
    /* 0x2937C, JP 0x2835C */ float Enyfloat;
    /* 0x29380, JP 0x28360 */ int EntryFlg;
    /* 0x29384, JP 0x28364 */ int EPITAPH_FLG;
    /* 0x29388, JP 0x28368 */ int ddFlg;
    /* 0x2938C, JP 0x2836C */ float Hipos;
    /* 0x29390, JP 0x28370 */ ENTRYAFTERIMAGE_T t;
    /* 0x293E0, JP 0x283C0 */ ccEffSamonRing* samon;
    /* 0x293E4, JP 0x283C4 */ int samonID;
    /* 0x293E8, JP 0x283C8 */ int NowMode;
    /* 0x293EC, JP 0x283CC */ int PatEndMode[3];
    /* 0x293F8, JP 0x283D8 */ unsigned char PatEndFlg;
    /* 0x293FC, JP 0x283DC */ int LockTargetFlg;
    /* 0x29400, JP 0x283E0 */ int flg;
    /* 0x29404, JP 0x283E4 */ int MoveFlg;
    /* 0x29408, JP 0x283E8 */ int endFlg;
    /* 0x2940C, JP 0x283EC */ int temphi;
    /* 0x29410, JP 0x283F0 */ float Rotate;
    /* 0x29414, JP 0x283F4 */ float Dircsub;
    /* 0x29418, JP 0x283F8 */ float SubHi;
    /* 0x2941C, JP 0x283FC */ float ActionStartFlg;
    /* 0x29420, JP 0x28400 */ float m;
    /* 0x29424, JP 0x28404 */ float PosB;
    /* 0x29428, JP 0x28408 */ float PosA;
    /* 0x2942C, JP 0x2840C */ unsigned char PFlg;
    /* 0x29430, JP 0x28410 */ float pDist;
    /* 0x29434, JP 0x28414 */ float MAXRangeX;
    /* 0x29438, JP 0x28418 */ float MAXRangeY;
    /* 0x2943C, JP 0x2841C */ int cou;
    /* 0x29440, JP 0x28420 */ int DMGcou;
    /* 0x29444, JP 0x28424 */ int AFcou;
    /* 0x29448, JP 0x28428 */ int AFtiming;
    /* 0x2944C, JP 0x2842C */ int NO;
    /* 0x29450, JP 0x28430 */ int SubNO;
    /* 0x29454, JP 0x28434 */ int MirrorPros;
    /* 0x29458, JP 0x28438 */ int MonsterID;
    /* 0x2945C, JP 0x2843C */ float SubSpeed;
    /* 0x29460, JP 0x28440 */ float Alpha;
    /* 0x29464, JP 0x28444 */ int BackStepDist;
    /* 0x29468, JP 0x28448 */ unsigned char ExSpinBackFlg;
#ifndef VERSION_JP
    /* 0x2946C */ int EscapeActCou;
#endif
    /* 0x29470, JP 0x2844C */ int DmgCount;
    /* 0x29474, JP 0x28450 */ int DmgWait;
    /* 0x29478, JP 0x28454 */ int Dmgtime;
    /* 0x2947C, JP 0x28458 */ ccSkillParam* SkAtk;
    /* 0x29480, JP 0x2845C */ unsigned int DefaultARGB;
    /* 0x29484, JP 0x28460 */ unsigned int ExARGB;
    /* 0x29488, JP 0x28464 */ float CamDist;
    /* 0x29490, JP 0x28470 */ sceVu0FVECTOR ZoomVec;
    /* 0x294A0, JP 0x28480 */ sceVu0FVECTOR ZoomView;
    /* 0x294B0, JP 0x28490 */ sceVu0FVECTOR CamPos;
    /* 0x294C0, JP 0x284A0 */ sceVu0FVECTOR CamView;
    /* 0x294D0, JP 0x284B0 */ sceVu0FMATRIX CamMat;
    /* 0x29510, JP 0x284F0 */ int SkillID;
    /* 0x29520, JP 0x28500 */ sceVu0FVECTOR QuakeVector;
    /* 0x29530, JP 0x28510 */ sceVu0FVECTOR Tdirc;
    /* 0x29540, JP 0x28520 */ sceVu0FVECTOR Tdist;
    /* 0x29550, JP 0x28530 */ sceVu0FVECTOR CamRot;
    /* 0x29560, JP 0x28540 */ sceVu0FVECTOR RotVec;
    /* 0x29570, JP 0x28550 */ sceVu0FVECTOR SubVec;
    /* 0x29580, JP 0x28560 */ float Rot;
    /* 0x29584, JP 0x28564 */ float SubRot;
    /* 0x29590, JP 0x28570 */ sceVu0FVECTOR vecCenter;
    /* 0x295A0, JP 0x28580 */ sceVu0FVECTOR vecCenterP;
    /* 0x295B0, JP 0x28590 */ sceVu0FVECTOR* targetPOS;
    /* 0x295B4, JP 0x28594 */ ccBossParam* bparam;
    /* 0x295B8, JP 0x28598 */ ccBossParamData* bdata;
    /* 0x295BC, JP 0x2859C */ ccIBossEff* DeadEff;

    static ccBoss02* THIS;

    ccBoss02();
    virtual void Action();
    virtual void Think();
    virtual void Move();
#ifndef VERSION_JP
    virtual void Affect();
#endif
    virtual void Main();
    virtual ~ccBoss02();
    void ResetData();
    void ActionDecision();
    void ActionEnd();
    void SwitchActionPattern(int pattern);
    void Pattern01();
    void Pattern02();
    void Pattern03(int time);
    void Pattern05(int dist);
    void Pattern06();
    void Pattern07();
    void Pattern08();
    void Pattern10();
    void Pattern11(int dist);
    void SkillAttack();
    void DataDrainAtk();
    int GetRndSkill_INIS(int atb);
    void Checkstate();
    unsigned char CheckRange(float* pos);
    ccChar* RndTarget();
    void ParticularCount();
    void SetCameraEyes();
    void CharALLHold();
    void CharRangeHold();
    void LockTarget();
    void UnLockTarget();
    void DmgCheckCount();
    void MagicSquare();
    static int MagicDamage(float*, int mode);
    void EnemyAttack();
    void AllAttack();
    void IceAttack();
    void ThunderAttack();
    void BlazeAttack();
    virtual void Slave();
    int EntrySlave(int sn, int on);
}; /* size 0x295C0, JP 0x285A0 */
#ifdef VERSION_JP
typedef char check_size_ccBoss02[sizeof(ccBoss02) == 0x285A0 ? 1 : -1];
#else
typedef char check_size_ccBoss02[sizeof(ccBoss02) == 0x295C0 ? 1 : -1];
#endif

class ccBoss02Slave : public ccBoss {
public:
    /* 0x29350, JP 0x28330 */ ccEffSamonRing* samon;
    /* 0x29354, JP 0x28334 */ int samonID;
    /* 0x29358, JP 0x28338 */ float Dist;
    /* 0x2935C, JP 0x2833C */ float Dirc;
    /* 0x29360, JP 0x28340 */ float Transparency;
    /* 0x29364, JP 0x28344 */ unsigned char EnyFlg;
    /* 0x29370, JP 0x28350 */ sceVu0FVECTOR Pos;
    /* 0x29380, JP 0x28360 */ sceVu0FVECTOR Rot;
    /* 0x29390, JP 0x28370 */ sceVu0FVECTOR scale;
    /* 0x293A0, JP 0x28380 */ ccStream* Effccsc;
    /* 0x293A4, JP 0x28384 */ ccAnm* EffAnm;
    /* 0x293A8, JP 0x28388 */ ccClump* EffCmp;
    /* 0x293B0, JP 0x28390 */ sceVu0FVECTOR spin;
    /* 0x293C0, JP 0x283A0 */ sceVu0FVECTOR TargetPOS;
    /* 0x293D0, JP 0x283B0 */ int StartCount;
    /* 0x293D4, JP 0x283B4 */ int MyNo;
    /* 0x293D8, JP 0x283B8 */ int flg;
    /* 0x293DC, JP 0x283BC */ unsigned char EndFlg;
    /* 0x293E0, JP 0x283C0 */ BreakMirror* Mirror;
    /* 0x293E4, JP 0x283C4 */ ccBossCam* bcamera;
    /* 0x293F0, JP 0x283D0 */ sceVu0FVECTOR QuakeVector;
    /* 0x29400, JP 0x283E0 */ int QuakeTime;

    ccBoss02Slave();
    void SetMonster(int ID);
    void EnemyAttackStream(int ID);
    virtual void Think();
    void SetStartPosition();
    virtual ~ccBoss02Slave();
    void EnemyBurst();
    void GetPosRot(float (*Getpos)[4], float (*Getrot)[4]);
    void GetMasterTarget();
    void SetTan();
    void SetLotate();
    int GetEndFlg()
    {
        return EndFlg;
    }
}; /* size 0x29410, JP 0x283F0 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_ccBoss02Slave[sizeof(ccBoss02Slave) == 0x283F0 ? 1 : -1];
#else
typedef char check_size_ccBoss02Slave[sizeof(ccBoss02Slave) == 0x29410 ? 1 : -1];
#endif
#endif

void ccThBoss02(ccTscb* tscb);

#endif
