#include "include_asm.h"
#include "libvu0.h"
#include "stdlib.h"
#include "source/gamectrl.h"
#include "source/skill.h"
#include "math.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/party.h"
#include "source/player.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

class ccDummyPosChunk;
class ccParticleGenerator;

class ccBoss08KillerEye : public ccBoss {
public:
    /* 0x29350 */ int m_pauseFlag;
    /* 0x29354 */ ccIBossEff* m_bossEff;
    /* 0x29360 */ ENTRYAFTERIMAGE_T m_eai;
    /* 0x293B0 */ unsigned short m_rotSpeed[4];

    ccBoss08KillerEye();
    ~ccBoss08KillerEye();
    void Main();
    void Affect();
    void Think();
    void ChangeNextPattern();
    int ExecPatternIndex(int* _patTbl, int _index);
    void Generate();
    void Attack();
    void OnThinkNeutral();
    void OnThinkGenerate();
    void OnThinkBodyPress();
    void OnThinkDead();
}; /* size 0x293c0 */
typedef char check_size_ccBoss08KillerEye[sizeof(ccBoss08KillerEye) == 0x293c0 ? 1 : -1];

class ccBoss08Eye : public ccBoss {
public:
    /* 0x29350 */ sceVu0FVECTOR m_posB;
    /* 0x29360 */ sceVu0FVECTOR m_posBP;
    /* 0x29370 */ sceVu0FVECTOR m_moveVectorB;
    /* 0x29380 */ sceVu0FVECTOR m_rotDirc;
    /* 0x29390 */ float m_moveDircB;
    /* 0x29394 */ float m_moveSpdB;
    /* 0x29398 */ float m_colorBlend;

    ccBoss08Eye();
    ~ccBoss08Eye();
    void Main();
    void Move();
    void PreDrawAnm();
    void Think();
    void Order(int cmd);
    void OnThinkNeutral();
    void OnThinkTeraLaser();
    void OnThinkLaser();
    void CalcMasterCoord();
}; /* size 0x293a0 */
typedef char check_size_ccBoss08Eye[sizeof(ccBoss08Eye) == 0x293a0 ? 1 : -1];

class ccBoss08_c : public ccBoss {
public:
    /* 0x29350 */ ccAnm* anmw;
    /* 0x29354 */ ccDummyPosChunk* dmyEye;
    /* 0x29358 */ ccIBossEff* m_effLaser[16];
    /* 0x29398 */ ccParticleGenerator* m_genEnergy;
    /* 0x293A0 */ ccBoss08KillerEye m_killerEyeTbl[3];
    /* 0xA4EE0 */ int m_stageEff;
    /* 0xA4EE4 */ int m_patMode;
    /* 0xA4EE8 */ ccIBossEff* m_bossEff;
    /* 0xA4EF0 */ sceVu0FVECTOR m_camSpeed;
    /* 0xA4F00 */ sceVu0FVECTOR m_eyeCenterOffset;
    /* 0xA4F10 */ sceVu0FVECTOR m_oldPos;
    /* 0xA4F20 */ int m_pauseSlaveFlag;
    /* 0xA4F24 */ int m_attackIndex;
    /* 0xA4F28 */ int m_attackSlave;
    /* 0xA4F2C */ int m_slvAtkMode;

    static ccBoss08_c* cmn_thisPtr;

    ccBoss08_c();
    ~ccBoss08_c();
    void Affect();
    void OnExit();
    void Main();
    void PreDrawAnm();
    void Think();
    int IsValidArea(float* _posP);
    int ExecPatternIndex(int* _patTbl, int _index);
    void ChangeAction(short n, short forbid, int af);
    void Slave();
    static int TeraLaserDamageCB(float* p);
    void SetPatternMode(int m);
    void OnMagicCamera(float* vp, float* d, float* offset, int id);
    void OnPauseSlave();
    void OffPauseSlave();
    void OnThinkNeutral();
    void OnThinkDmg();
    void OnThinkDataDrain();
    void OnThinkEntryEye();
    void OnThinkWave();
    void OnThinkTeraLaser();
    void OnThinkSlaveAttack();
    void OnThinkWander();
    void OnThinkLaser();
    void SetupSlave();
    void EntryKiller(int n);
    void CalcTeraLaserPos();
    void SetupRefrectLaserPos();
    void ResetRefrectLaserPos();
    void CalcLaserTurningPoints(ccChar** chTbl, int* ptNum);
}; /* size 0xa4f30 */
typedef char check_size_ccBoss08_c[sizeof(ccBoss08_c) == 0xa4f30 ? 1 : -1];

extern int compulsionGameOver;

void ccEntryCmnd(ccChar* cmnd);
void ccItemSkillCompel(ccChar* cp, ccChar* tp, int id, int anm);

static char* boss08cAnmTbl[23] = { "ANM_ex8lnut1", 0, 0, 0, 0, 0, "ANM_ex8tea1", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static char* boss08KillerEyeAnmTbl[20] = { "ANM_ex8nut7", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static int boss08CNormalActTbl[44] = { 2, 90, 17, 7, 18, 45, 2, 150, 1, 2, 300, 18, 47, 7, 2, 150, 2, -3, 14, 2, 150, 1, 2, 150, 18, 45, 2, 150, 18, 46, 7, 2, 150, 2, -3, 16, 2, 150, 17, 7, 2, -3, 15, -1 };

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", ccThBoss08cDelete__FPv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", ccThBoss08c_Main__FP6ccTscb);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", _RefrectLaserCB__FP6ccChar);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08_c", lit1152_6AB828);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", __ct__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", __dt__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", TeraLaserDamageCB__10ccBoss08_cFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Affect__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnExit__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Main__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", PreDrawAnm__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Think__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", SetPatternMode__10ccBoss08_cFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", ExecPatternIndex__10ccBoss08_cFPii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnMagicCamera__10ccBoss08_cFPfPfPfi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnPauseSlave__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OffPauseSlave__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", IsValidArea__10ccBoss08_cFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkNeutral__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkDmg__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkDataDrain__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkEntryEye__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkWave__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkTeraLaser__10ccBoss08_cFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08_c", lit1714_5ECA50);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkSlaveAttack__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkWander__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkLaser__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", ChangeAction__10ccBoss08_cFssi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Slave__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", SetupSlave__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", EntryKiller__10ccBoss08_cFi);
static char* boss08EyeAnmTbl[15] = { "ANM_ex8nut6", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08_c", lit1979_5ECAA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08_c", lit1980_5ECAB0);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", CalcTeraLaserPos__10ccBoss08_cFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08_c", lit2016_5ECAC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08_c", lit2017_5ECAD0);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", SetupRefrectLaserPos__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", ResetRefrectLaserPos__10ccBoss08_cFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", CalcLaserTurningPoints__10ccBoss08_cFPP6ccCharPi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", __ct__11ccBoss08EyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", __dt__11ccBoss08EyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Main__11ccBoss08EyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Move__11ccBoss08EyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", PreDrawAnm__11ccBoss08EyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Think__11ccBoss08EyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkNeutral__11ccBoss08EyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkTeraLaser__11ccBoss08EyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkLaser__11ccBoss08EyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Order__11ccBoss08EyeFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", CalcMasterCoord__11ccBoss08EyeFv);
static int boss08KillerEyeActTbl[4] = { 2, 240, 17, -1 };
static int boss08DownnerEyeActTbl[4] = { 2, 480, 17, -1 };
static int boss08RipsEyeActTbl[4] = { 2, 960, 17, -1 };

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", __ct__17ccBoss08KillerEyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", __dt__17ccBoss08KillerEyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Main__17ccBoss08KillerEyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Affect__17ccBoss08KillerEyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Generate__17ccBoss08KillerEyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Think__17ccBoss08KillerEyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", Attack__17ccBoss08KillerEyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", ChangeNextPattern__17ccBoss08KillerEyeFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08_c", lit2388_5ECB10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08_c", lit2391_5ECB48);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", ExecPatternIndex__17ccBoss08KillerEyeFPii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkNeutral__17ccBoss08KillerEyeFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss08_c", lit2448_5ECB58);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkGenerate__17ccBoss08KillerEyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkBodyPress__17ccBoss08KillerEyeFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss08_c", OnThinkDead__17ccBoss08KillerEyeFv);
