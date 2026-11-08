#include "include_asm.h"
#include "source/kyviaCore.h"

static char* kyviaCoreAnmTbl[18] = {
    "ANM_ex0cnut0", "ANM_ex0cdmg0", "ANM_ex0cdmg0", "ANM_ex0cmag0", "ANM_ex0cmag0", 0, 0, 0, 0,
    0, 0, 0, "ANM_ex0cnut0", 0, "ANM_ex0cdwn0", 0, "ANM_ex0cnut0", "ANM_ex0cnut0",
};

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/kyviaCore", lit1147_6ABE40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/kyviaCore", lit1148_6ABE48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/kyviaCore", lit1149_6ABE50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/kyviaCore", lit1150_6ABE58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/kyviaCore", lit1151_6ABE60);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", InitData__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ResetData__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CoreInit__9kyviaCoreFs);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", SetCoreBaseParam__9kyviaCoreFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", __ct__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", __dt__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", Action__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", Main__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", Affect__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", StartInit__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ActionStart__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ActionStart_K__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", KyviaExModeOn__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CoreVoice__9kyviaCoreFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", Think__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ThinkESCAPE__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ChangeAttribute__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CharHoldON__9kyviaCoreFPfii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", FadeCore__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", EndFadeEX__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", FadeCheck__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", GetGomoraState__9kyviaCoreFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", JudgmentDmgAnm__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CheckCountAtkTime__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CheckCountGomora__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CheckCountAtkTimeEX__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CheckCountGomoraEX__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", SetCoreState__9kyviaCoreFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", GetActNum__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ActionEnd__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ActionDecision__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", SwitchActionPattern__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", MoveSpline__9kyviaCoreFPfPfPfPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", SetEnterPos__9kyviaCoreFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", SetSpPoint__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", Slave__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", EntrySlave__9kyviaCoreFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", StepGomoraList__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", StepAllGomoraList__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", KillGomora__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", AtkGomora__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", FadeOutGomora__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", FadeInGomora__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", EntryGomora__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", StartGomora__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CheckGomoraSkillAct__9kyviaCoreFi);
