#include "include_asm.h"
#include "source/kyviaGomora.h"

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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", KyviaExModeOn_G__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", GomoraInit__11kyviaGomoraFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", GetAttribute__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", StartInit__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", __ct__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", __dt__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", SetGomoraState__11kyviaGomoraFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Affect__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Action__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Main__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Move__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", DepartureMove__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", NextGList__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", ListStepUp__11kyviaGomoraFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", Think__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", TargetSetting__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", ActionEnd__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", ActionDecision__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", TimeAuraCount__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", CheckCountAtkTime__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", RndTarget__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", GetRndSkill__11kyviaGomoraFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", MoveGomora__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", FadeGomora__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", SwitchActionPattern__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", MoveSpline__11kyviaGomoraFPfPfPfPff);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", SetSpPoint__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", SetAtkPoint__11kyviaGomoraFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", SetDiscPos__11kyviaGomoraFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaGomora", SetMasterPos__11kyviaGomoraFPA4_f);
