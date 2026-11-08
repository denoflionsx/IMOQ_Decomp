#include "include_asm.h"
#include "source/kyviaGomora.h"
#include "source/calc.h"
#include "stdlib.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

extern ccChar* cmndPcRoot;

static signed short GomoList1_1[5] = { 3, 3, 3, 2, 0 };
static signed short GomoList1_2[5] = { 0, 1, 1, 1, 2 };
static signed short GomoList1_3[5] = { 3, 3, 0, 1, 2 };
static signed short* Gomora1[4] = { GomoList1_1, GomoList1_2, GomoList1_3, 0 };
static signed short GomoList2_11[5] = { 3, 3, 3, 4, 4 };
static signed short GomoList2_12[5] = { 0, 3, 3, 3, 4 };
static signed short GomoList2_21[5] = { 1, 3, 3, 3, 4 };
static signed short GomoList2_22[5] = { 0, 3, 3, 3, 4 };
static signed short GomoList2_23[5] = { 0, 0, 3, 3, 1 };
static signed short GomoList4_11[5] = { 3, 3, 3, 4, 4 };
static signed short GomoList4_12[5] = { 0, 3, 3, 4, 4 };
static signed short GomoList4_21[5] = { 1, 3, 3, 3, 4 };
static signed short GomoList4_22[5] = { 0, 3, 3, 3, 4 };
static signed short GomoList4_23[5] = { 0, 3, 3, 3, 1 };
static signed short GomoList4_EX_1[5] = { 3, 3, 3, 4, 4 };
static signed short GomoList4_EX_2[5] = { 1, 3, 3, 4, 4 };
static signed short* Gomora2_1[4] = { GomoList2_11, GomoList2_11, GomoList2_12, 0 };
static signed short* Gomora2_2[4] = { GomoList2_21, GomoList2_22, GomoList2_23, 0 };
static signed short* Gomora4_1[4] = { GomoList4_11, GomoList4_12, GomoList2_21, 0 };
static signed short* Gomora4_2[4] = { GomoList4_21, GomoList4_22, GomoList4_23, 0 };
static signed short* Gomora4_3[4] = { GomoList2_21, GomoList2_22, GomoList2_23, 0 };
static signed short* Gomora4_EX[3] = { GomoList4_EX_1, GomoList4_EX_2, 0 };
// Small enough for main's .sdata.
static signed short** AllGomoraList_1[2] = { Gomora1, 0 };
static signed short** AllGomoraList_2[3] = { Gomora2_1, Gomora2_2, 0 };
static signed short** AllGomoraList_4[5] = { Gomora4_1, Gomora4_2, Gomora4_3, Gomora4_EX, 0 };
static signed short Skill_VARIOUS[7] = { 156, 157, 158, 159, 160, 161, 162 };
static signed short Skill_DOWNER[12] = { 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174 };
static char* kyviaGomoraAnmTbl[15] = {
    "ANM_ex0gnut0", "ANM_ex0gdmg0", "ANM_ex0gdmg0", "ANM_ex0gatc0", "ANM_ex0gmag0", 0, 0, 0, 0, 0, 0, "ANM_ex0gnut0", 0, 0, "ANM_ex0gmag0",
};

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/kyviaGomora", lit1141_6ABEE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/kyviaGomora", lit1142_6ABEF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/kyviaGomora", lit1143_6ABEF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/kyviaGomora", lit1144_6ABF00);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", InitData__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", ResetData__11kyviaGomoraFv);
void kyviaGomora::KyviaExModeOn_G()
{
    KyviaExFlg = 1;
    switch (MyAttribute) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        AtkWait = 90;
        AtkTime = AtkWait;
        break;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", GomoraInit__11kyviaGomoraFi);
// Returns this slave's entry in the current move list.
int kyviaGomora::GetAttribute()
{
    signed short* List;

    List = MasterList[NowListNum];
    return List[slaveID];
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", StartInit__11kyviaGomoraFv);
kyviaGomora::kyviaGomora()
{
    t.color = -1;
    t.colorAlpha = 0.0f;
    t.colorSpd = 0.0f;
    t.maxFrame = 0.0f;
    t.transparency = 0.0f;
    t.transSpd = 0.0f;
    ZERO_VECTOR(t.ss);
    ZERO_VECTOR(t.es);
    t.scaleTime = 0.0f;
    InitData();
}

kyviaGomora::~kyviaGomora()
{
    if (clump) {
        delete clump;
    }
    delete anm;
    delete anmw;
}

void kyviaGomora::SetGomoraState(int sta)
{
    switch (sta) {
    case 6:
        timeFlg = 0;
        tmpstate = state;
        FadeFlg = 0;
        EraseCmndTarget();
        break;
    case 5:
        FadeFlg = 0;
        break;
    }
    state = sta;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Affect__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Action__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Main__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Move__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", DepartureMove__11kyviaGomoraFv);
void kyviaGomora::NextGList()
{
    if (MasterList[NowListNum + 1]) {
        NowListNum++;
    }
    else {
        NowListNum = 0;
    }
}

// Selects move list num for the current level when it exists.
void kyviaGomora::ListStepUp(int num)
{
    switch (KyviaLV) {
    case 1:
        if (AllGomoraList_1[num]) {
            MasterList = AllGomoraList_1[num];
        }
        break;
    case 2:
        if (AllGomoraList_2[num]) {
            MasterList = AllGomoraList_2[num];
        }
        break;
    case 4:
        if (AllGomoraList_4[num]) {
            MasterList = AllGomoraList_4[num];
        }
        break;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Think__11kyviaGomoraFv);
void kyviaGomora::TargetSetting()
{
    if (StopMoveCount == 150) {
        targetChar = RndTarget();
    }
    if (!timeFlg) {
        timeFlg = 1;
    }
}

void kyviaGomora::ActionEnd()
{
    endFlg = 1;
    NO++;
}

void kyviaGomora::ActionDecision()
{
    targetChar = RndTarget();
    endFlg = 2;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", TimeAuraCount__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", CheckCountAtkTime__11kyviaGomoraFv);
// Picks a random target; falls back to the first living player.
ccChar* kyviaGomora::RndTarget()
{
    ccChar* target;
    int Retake;
    int num;
    int CharFlg;
    int n;
    ccChar* pc;

    Retake = 0;
    num = 0;
    for (pc = cmndPcRoot; pc; pc = pc->cmndLink) {
        num++;
    }
retry:
    CharFlg = abs(ccRand() % 15);
    target = SelectTarget(CharFlg, 999999.0f);
    if (Retake > 0 && !target) {
        Retake--;
        ccInitRand();
        goto retry;
    }
    if (Retake <= 0 && !target) {
        pc = cmndPcRoot;
        for (n = 0; n < num; n++) {
            if (pc->HP > 0) {
                target = pc;
                break;
            }
            pc = pc->cmndLink;
        }
    }
    return target;
}

// Picks a random skill ID from the support (1) or debuff (2) list.
int kyviaGomora::GetRndSkill(int type)
{
    int skill;

    skill = 1;
    switch (type) {
    case 1:
        skill = Skill_VARIOUS[abs(ccRand() % 7)];
        break;
    case 2:
        skill = Skill_DOWNER[abs(ccRand() % 12)];
        break;
    }
    return skill;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", MoveGomora__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", FadeGomora__11kyviaGomoraFv);
void kyviaGomora::SwitchActionPattern()
{
    if (!state) {
        if (TmpAtkFlg) {
            AtkFlg = TmpAtkFlg;
        }
        if (AtkFlg) {
            ChangeAction(3, 0, 4);
        }
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", MoveSpline__11kyviaGomoraFPfPfPfPff);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", SetSpPoint__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", SetAtkPoint__11kyviaGomoraFv);
void kyviaGomora::SetDiscPos(float* POS)
{
    sceVu0CopyVector(DiscPos, POS);
}

void kyviaGomora::SetMasterPos(float (*POS)[4])
{
    CorePos = POS;
    sceVu0CopyVector(pos, *CorePos);
    sceVu0AddVector(pos, pos, OffSet);
}

