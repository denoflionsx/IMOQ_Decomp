#include "include_asm.h"
#include "source/kyviaCore.h"
#include "source/kyviaGomora.h"
#include "source/calc.h"
#include "source/sndlib.h"
#include "stdlib.h"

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
kyviaCore::~kyviaCore()
{
    if (clump) {
        delete clump;
    }
    delete anm;
    delete anmw;
    delete[] (kyviaGomora*)slaveCtrl[0];
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", Action__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", Main__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", Affect__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", StartInit__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ActionStart__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ActionStart_K__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", KyviaExModeOn__9kyviaCoreFv);
void kyviaCore::CoreVoice(int Mode)
{
    ConeVoiceCou++;
    if (Mode) {
        if (ConeVoiceCou == 1) {
            ccSeOn3DNote(0xC1, pos, 0x3A);
        }
        if (ConeVoiceCou == 5) {
            ccSeOn3DNote(0xC2, pos, 0x40);
        }
        if (ConeVoiceCou == 12) {
            ccSeOn3DNote(0xC1, pos, 0x39);
        }
    }
    else {
        if (ConeVoiceCou == 1) {
            ccSeOn3DNote(0xC1, pos, 0x38);
        }
        if (ConeVoiceCou == 5) {
            ccSeOn3DNote(0xC2, pos, 0x3C);
        }
        if (ConeVoiceCou == 12) {
            ccSeOn3DNote(0xC1, pos, 0x3A);
        }
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", Think__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", ThinkESCAPE__9kyviaCoreFv);
// Toggles the core's attribute and reloads its parameters, keeping HP and death state.
void kyviaCore::ChangeAttribute()
{
    int TempDead;

    if (!KyviaExFlg) {
        TempDead = 0;
        if (condition.dead == 1) {
            TempDead = 1;
        }
        if (!Myattribute) {
            Myattribute = 1;
        }
        else {
            Myattribute = 0;
        }
        SetCoreBaseParam(KyviaLV, Myattribute);
        HP = DmgCount;
        if (TempDead) {
            condition.dead = 1;
        }
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CharHoldON__9kyviaCoreFPfii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", FadeCore__9kyviaCoreFv);
void kyviaCore::EndFadeEX()
{
    timeFlg = 1.0f;
    CoreState = tempState;
    Alpha = 1.0f;
    FadeFlg = 1;
    EntryCmndTarget();
}

// Returns 0 while a living slave has not finished fading.
unsigned char kyviaCore::FadeCheck()
{
    int flg;
    kyviaGomora* slv;
    int i;

    slv = (kyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        flg = slv->FadeFlg;
        if (slv->state != 2 && slv->state != 3 && !flg) {
            return 0;
        }
        slv++;
    }
    return FadeFlg;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", GetGomoraState__9kyviaCoreFi);
void kyviaCore::JudgmentDmgAnm()
{
    switch (actNum) {
    case 2:
        if (abs(ccRand() % 10) < 2) {
            kDmgFlg = 4;
        }
        break;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CheckCountAtkTime__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CheckCountGomora__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CheckCountAtkTimeEX__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", CheckCountGomoraEX__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", SetCoreState__9kyviaCoreFi);
int kyviaCore::GetActNum()
{
    int check;
    unsigned char Gcheck;

    check = 0;
    Gcheck = GetGomoraState(0);
    if (actNum == 0 || actNum == 14) {
        check = 1;
    }
    return check && Gcheck;
}

void kyviaCore::ActionEnd()
{
    endFlg = 1;
    NO++;
}

void kyviaCore::ActionDecision()
{
    int CharFlg;

    CharFlg = ccRand() % 15;
    targetChar = SelectTarget(CharFlg, 999999.0f);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", SwitchActionPattern__9kyviaCoreFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", MoveSpline__9kyviaCoreFPfPfPfPf);
void kyviaCore::SetEnterPos(float* Setpos)
{
    sceVu0CopyVector(DiscPos, Setpos);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", SetSpPoint__9kyviaCoreFv);
void kyviaCore::Slave()
{
    int i;
    kyviaGomora* slv;
    int sn;

    for (i = 0; i < 4; i++) {
        if (slaveNum[i]) {
            slv = (kyviaGomora*)slaveCtrl[i];
            for (sn = 0; sn < slaveNum[i]; sn++) {
                slv->Main();
                slv++;
            }
        }
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/kyviaCore", EntrySlave__9kyviaCoreFii);
void kyviaCore::StepGomoraList()
{
    int i;
    kyviaGomora* slv;

    slv = (kyviaGomora*)slaveCtrl[0];
    for (i = 0; i < 5; i++) {
        slv->NextGList();
        slv++;
    }
}

void kyviaCore::StepAllGomoraList()
{
    kyviaGomora* slv;
    int i;

    slv = (kyviaGomora*)slaveCtrl[0];
    for (i = 0; i < 5; i++) {
        slv->ListStepUp(DeadCount);
        slv->KyviaStep++;
        slv++;
    }
}

// Kills every living slave and returns how many slaves had not exited.
int kyviaCore::KillGomora()
{
    int DeadCou;
    int i;
    int voiceFlg;
    kyviaGomora* slv;

    DeadCou = 0;
    voiceFlg = 1;
    GomoraCount = 0;
    Gomorahold = 0;
    GomoraMeter = 0;
    slv = (kyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (!slv->CheckExit()) {
            if (slv->state != 2 && slv->state != 3) {
                slv->HP = 0;
                slv->ChangeAction(14, 2, 4);
                slv->DeadVoiceFlg = 0;
                if (voiceFlg) {
                    ccSeOn3DNote(0xC2, pos, 0x30);
                    voiceFlg = 0;
                }
            }
            DeadCou++;
        }
        slv++;
    }
    return DeadCou;
}

// Orders every living slave to attack.
int kyviaCore::AtkGomora()
{
    int DeadCou;
    kyviaGomora* slv;
    int i;

    DeadCou = 0;
    slv = (kyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (slv->state != 2 && slv->state != 3) {
            slv->TmpAtkFlg = 1;
        }
        slv++;
    }
    return DeadCou;
}

void kyviaCore::FadeOutGomora()
{
    kyviaGomora* slv;
    int i;

    slv = (kyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (slv->state != 2 && slv->state != 3) {
            slv->SetGomoraState(6);
        }
        slv++;
    }
}

void kyviaCore::FadeInGomora()
{
    kyviaGomora* slv;
    int i;

    slv = (kyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (slv->state != 2 && slv->state != 3) {
            slv->SetGomoraState(5);
        }
        slv++;
    }
}

// Revives the first dead slave at DiscPos, skipping attribute 4 slaves.
void kyviaCore::EntryGomora()
{
    kyviaGomora* slv;
    int i;

    slv = (kyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (slv->GetAttribute() == 4) {
            slv++;
            continue;
        }
        if (slv->state == 2 || slv->state == 3) {
            slv->SetDiscPos(DiscPos);
            NowGomoraNum = EntrySlave(0, 1);
            return;
        }
        slv++;
    }
}

void kyviaCore::StartGomora()
{
    kyviaGomora* slv;
    kyviaGomora* now;

    slv = (kyviaGomora*)slaveCtrl[0];
    if (slv[NowGomoraNum].GetAttribute() != 4) {
        now = &slv[NowGomoraNum];
        now->timeFlg = 1;
        now->state = 1;
    }
}

// Returns 1 if a slave other than ID is in action 4.
int kyviaCore::CheckGomoraSkillAct(int ID)
{
    kyviaGomora* slv;
    int i;

    slv = (kyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (i != ID && slv->CheckActNum() == 4) {
            return 1;
        }
        slv++;
    }
    return 0;
}

