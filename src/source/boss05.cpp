#define CCCHAR_BOSS_PARAM

#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "source/area.h"
#include "source/boss.h"
#include "source/bosscam.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/system.h"
#include "system/thread.h"

class ccBoss05Brother;
class ccEffect;
class ccTscb;

class ccBoss05 : public ccBoss {
public:
    /* 0x29350 */ ccBoss05Brother* m_brotherP;
    /* 0x29354 */ ccBoss05Brother* m_brotherM;
    /* 0x29358 */ ccClump* clumpx;
    /* 0x2935C */ ccClump* clumpw;
    /* 0x29360 */ ccAnm* anmw;
    /* 0x29364 */ ccIBossEff* m_effDead;
    /* 0x29368 */ ccEffect* m_effStart;
    /* 0x2936C */ int m_skillID;
    /* 0x29370 */ sceVu0FMATRIX m_bwMatrix;
    /* 0x293B0 */ ccIBossEff* m_effAdrs;
    /* 0x293B4 */ int m_stageEff;
    /* 0x293B8 */ int m_slaveHold;
    /* 0x293C0 */ sceVu0FVECTOR m_prevPos;
    /* 0x293D0 */ float m_transparency;
    /* 0x293E0 */ sceVu0FVECTOR m_talkPos;
    /* 0x293F0 */ sceVu0FVECTOR m_talkDirc;
    /* 0x29400 */ int m_actSubCount;
    /* 0x29404 */ int m_actSubProccess;
    /* 0x29408 */ int m_patMode;

    ccBoss05();
    ~ccBoss05();
    void CalcRealEx(int flag);
    void TransPosB2W(float* o, float* i);
    void PreDrawAnm();
    int ExecPatternIndex(int* patTbl, int index);
    void SetPatternMode(int m);
    int IsValidArea(float* _posP);
    void Affect();
    void Main();
    void Move();
    void ChangeAction(short act, short forbid, int af);
    void Think();
    void OnThinkNeutral();
    void OnThinkDrain();
    void OnThinkDead();
    void OnThinkEscape();
    void OnThinkDmg();
    void OnThinkKerse();
    void OnThinkWander();
    void OnThinkMagic();
    void OnThinkDataDrainAtk();
    void OnThinkDashCenter();
    void OnThinkTornade();
    void OnThinkSkill();
    void OnThinkTalk();
    void OnThinkWave();
    void OnThinkChase();
    void OnThinkEpitaph();
    void OnThinkEpitaphWave();
    void Slave();
    int EntrySlave(int sn, int on);
    void SendMessage(ccBoss05Brother* br, int msg);
}; /* size 0x29410 */
typedef char check_size_ccBoss05[sizeof(ccBoss05) == 0x29410 ? 1 : -1];

class ccBoss05Brother : public ccBoss {
public:
    /* 0x29350 */ ccBoss05* m_parent;
    /* 0x29354 */ ccIBossEff* m_effDead;
    /* 0x29358 */ ccBossParamData m_originalParam;
    /* 0x293C0 */ float m_moveSpdB;
    /* 0x293D0 */ sceVu0FVECTOR m_moveVectorB;
    /* 0x293E0 */ float m_moveDircB;
    /* 0x293F0 */ sceVu0FVECTOR m_dircB;
    /* 0x29400 */ sceVu0FVECTOR m_posB;
    /* 0x29410 */ sceVu0FVECTOR m_invOffset;
    /* 0x29420 */ sceVu0FVECTOR m_tornadeStartPos;
    /* 0x29430 */ sceVu0FVECTOR m_prevPosB;
    /* 0x29440 */ int m_bTornadeGenFlag;
    /* 0x29444 */ int m_sendMsgFlag[8];
    /* 0x29464 */ float m_fRadAccel;
    /* 0x29468 */ float m_fRadSpd;
    /* 0x2946C */ float m_fRad;
    /* 0x29470 */ float m_fRadius;
    /* 0x29474 */ ccAnm* anmw;
    /* 0x29480 */ ENTRYAFTERIMAGE_T m_ai;
    /* 0x294D0 */ int m_bWaveEnd;
    /* 0x294D4 */ int m_bTransInvOffset;

    ccBoss05Brother();
    ~ccBoss05Brother();
    void Init(ccBoss05* _master, float* offset, int id);
    void Move();
    void Main();
    void Think();
    void OnThinkNeutral();
    void OnThinkEpitaph();
    void OnThinkEpitaphWave();
    void OnThinkTornade();
    void OnThinkWave();
    void OnThinkDead();
    void Order(int on);
    void Affect();
    void OnExit();
}; /* size 0x294E0 */
typedef char check_size_ccBoss05Brother[sizeof(ccBoss05Brother) == 0x294E0 ? 1 : -1];

static char* Boss05AnmTbl[25] = {
    0, 0, 0, "ANM_ex51act1", 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex5xnut", "ANM_ex5xact", "ANM_ex5xdea0", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static char* boss05SlaveAnmTbl1[25] = {
    "ANM_ex51nut", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex5xnut", 0, "ANM_ex5xdea0", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static char* boss05SlaveAnmTbl2[25] = {
    "ANM_ex52nut", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "ANM_ex5xnut", 0, "ANM_ex5xdea0", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static int boss05NormalActTbl[39] = {
    2, 90, 4, 2, 60, 1, 2, 150, 10, -1, 2, 60,
    3, 2, 150, 15, 2, 60, 4, 2, 90, 1, 3, 17,
    2, 120, 10, -1, 2, 150, 4, 2, 60, 1, 3, 2,
    150, 16, -1,
};

static int boss05SuperActTbl[47] = {
    2, 90, 18, 2, 120, 3, 4, 2, 60, 1, 3, 10,
    -1, 4, 1, 2, 120, 17, 2, 150, 4, 2, 90, 1,
    3, 15, 3, 10, -1, 17, 2, 60, 4, 2, 60, 1,
    3, 2, 60, 10, -1, 16, 2, 150, 4, 1, -1,
};

static int boss05EpitaphActTbl[26] = {
    2, 90, 4, 2, 60, 1, 3, 10, -1, 2, 60, 3,
    11, 151, 2, 150, 3, 19, 2, 60, 4, 2, 60, 1,
    19, -1,
};

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", ccThBoss05Delete__FPv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", ccThBoss05__FP6ccTscb);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss05", lit1106_6AB320);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", __ct__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", __dt__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", CalcRealEx__8ccBoss05Fi);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", TransPosB2W__8ccBoss05FPfPf);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", PreDrawAnm__8ccBoss05Fv);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss05", lit1261_5EC228);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", ExecPatternIndex__8ccBoss05FPii);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", SetPatternMode__8ccBoss05Fi);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", IsValidArea__8ccBoss05FPf);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Affect__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Main__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Move__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", ChangeAction__8ccBoss05Fssi);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Think__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkNeutral__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkDrain__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkDead__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkEscape__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkDmg__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkKerse__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkWander__8ccBoss05Fv);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss05", lit1672_5EC240);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkMagic__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkDataDrainAtk__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkDashCenter__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkTornade__8ccBoss05Fv);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss05", lit1777_5EC250);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkSkill__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkTalk__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkWave__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkChase__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkEpitaph__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkEpitaphWave__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Slave__8ccBoss05Fv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", EntrySlave__8ccBoss05Fii);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss05", lit2074_5EC260);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", SendMessage__8ccBoss05FP15ccBoss05Brotheri);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", __ct__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", __dt__15ccBoss05BrotherFv);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/boss05", lit2351_6AB3E0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Init__15ccBoss05BrotherFP8ccBoss05Pfi);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Move__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Main__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Think__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkNeutral__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkEpitaph__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkEpitaphWave__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkTornade__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkWave__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnThinkDead__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Order__15ccBoss05BrotherFi);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", Affect__15ccBoss05BrotherFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss05", OnExit__15ccBoss05BrotherFv);
