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
    /* 0x2934C */ ccAnm* anmw;
    /* 0x29350 */ sceVu0FVECTOR InitVector;
    /* 0x29360 */ int ActionFlg;
    /* 0x29364 */ unsigned char Escape;
    /* 0x29365 */ unsigned char EnyFlg;
    /* 0x29368 */ int Enyint;
    /* 0x2936C */ float Enyfloat;
    /* 0x29370 */ int EntryFlg;
    /* 0x29374 */ int EPITAPH_FLG;
    /* 0x29378 */ int ddFlg;
    /* 0x2937C */ float Hipos;
    /* 0x29380 */ ENTRYAFTERIMAGE_T t;
    /* 0x293D0 */ ccEffSamonRing* samon;
    /* 0x293D4 */ int samonID;
    /* 0x293D8 */ int NowMode;
    /* 0x293DC */ int PatEndMode[3];
    /* 0x293E8 */ unsigned char PatEndFlg;
    /* 0x293EC */ int LockTargetFlg;
    /* 0x293F0 */ int flg;
    /* 0x293F4 */ int MoveFlg;
    /* 0x293F8 */ int endFlg;
    /* 0x293FC */ int temphi;
    /* 0x29400 */ float Rotate;
    /* 0x29404 */ float Dircsub;
    /* 0x29408 */ float SubHi;
    /* 0x2940C */ float ActionStartFlg;
    /* 0x29410 */ float m;
    /* 0x29414 */ float PosB;
    /* 0x29418 */ float PosA;
    /* 0x2941C */ unsigned char PFlg;
    /* 0x29420 */ float pDist;
    /* 0x29424 */ float MAXRangeX;
    /* 0x29428 */ float MAXRangeY;
    /* 0x2942C */ int cou;
    /* 0x29430 */ int DMGcou;
    /* 0x29434 */ int AFcou;
    /* 0x29438 */ int AFtiming;
    /* 0x2943C */ int NO;
    /* 0x29440 */ int SubNO;
    /* 0x29444 */ int MirrorPros;
    /* 0x29448 */ int MonsterID;
    /* 0x2944C */ float SubSpeed;
    /* 0x29450 */ float Alpha;
    /* 0x29454 */ int BackStepDist;
    /* 0x29458 */ unsigned char ExSpinBackFlg;
    /* 0x2945C */ int EscapeActCou;
    /* 0x29460 */ int DmgCount;
    /* 0x29464 */ int DmgWait;
    /* 0x29468 */ int Dmgtime;
    /* 0x2946C */ ccSkillParam* SkAtk;
    /* 0x29470 */ unsigned int DefaultARGB;
    /* 0x29474 */ unsigned int ExARGB;
    /* 0x29478 */ float CamDist;
    /* 0x29480 */ sceVu0FVECTOR ZoomVec;
    /* 0x29490 */ sceVu0FVECTOR ZoomView;
    /* 0x294A0 */ sceVu0FVECTOR CamPos;
    /* 0x294B0 */ sceVu0FVECTOR CamView;
    /* 0x294C0 */ sceVu0FMATRIX CamMat;
    /* 0x29500 */ int SkillID;
    /* 0x29510 */ sceVu0FVECTOR QuakeVector;
    /* 0x29520 */ sceVu0FVECTOR Tdirc;
    /* 0x29530 */ sceVu0FVECTOR Tdist;
    /* 0x29540 */ sceVu0FVECTOR CamRot;
    /* 0x29550 */ sceVu0FVECTOR RotVec;
    /* 0x29560 */ sceVu0FVECTOR SubVec;
    /* 0x29570 */ float Rot;
    /* 0x29574 */ float SubRot;
    /* 0x29580 */ sceVu0FVECTOR vecCenter;
    /* 0x29590 */ sceVu0FVECTOR vecCenterP;
    /* 0x295A0 */ sceVu0FVECTOR* targetPOS;
    /* 0x295A4 */ ccBossParam* bparam;
    /* 0x295A8 */ ccBossParamData* bdata;
    /* 0x295AC */ ccIBossEff* DeadEff;

    static ccBoss02* THIS;

    ccBoss02();
    virtual void Action();
    virtual void Think();
    virtual void Move();
    virtual void Affect();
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
}; /* size 0x295B0 */
static_assert(sizeof(ccBoss02) == 0x295b0);

class ccBoss02Slave : public ccBoss {
public:
    /* 0x2934C */ ccEffSamonRing* samon;
    /* 0x29350 */ int samonID;
    /* 0x29354 */ float Dist;
    /* 0x29358 */ float Dirc;
    /* 0x2935C */ float Transparency;
    /* 0x29360 */ unsigned char EnyFlg;
    /* 0x29370 */ sceVu0FVECTOR Pos;
    /* 0x29380 */ sceVu0FVECTOR Rot;
    /* 0x29390 */ sceVu0FVECTOR scale;
    /* 0x293A0 */ ccStream* Effccsc;
    /* 0x293A4 */ ccAnm* EffAnm;
    /* 0x293A8 */ ccClump* EffCmp;
    /* 0x293B0 */ sceVu0FVECTOR spin;
    /* 0x293C0 */ sceVu0FVECTOR TargetPOS;
    /* 0x293D0 */ int StartCount;
    /* 0x293D4 */ int MyNo;
    /* 0x293D8 */ int flg;
    /* 0x293DC */ unsigned char EndFlg;
    /* 0x293E0 */ BreakMirror* Mirror;
    /* 0x293E4 */ ccBossCam* bcamera;
    /* 0x293F0 */ sceVu0FVECTOR QuakeVector;
    /* 0x29400 */ int QuakeTime;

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
}; /* size 0x29410 */

void ccThBoss02(ccTscb* tscb);

#endif
