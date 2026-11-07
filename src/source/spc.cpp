#include "include_asm.h"
#include "libvu0.h"
#include "source/filelib.h"
#include "source/party.h"
#include "source/spc.h"
#include "source/spcchar.h"

// Only the members this file uses.
class ccAIEntry {
public:
    /* 0x00 */ short id;
}; /* size 0xfc */

class ccAI {
public:
    /* 0x000 bit 0 */ unsigned char manualSW : 1;
    /* 0x001 */ char unk_001[0x15F]; // not reconstructed yet
    /* 0x160 */ ccAIEntry sysMsg;

    void RequestChatCmd(int cmd, ccChar* tp, int sid);
};

class STPOS {
public:
    /* 0x00 */ float type;
    /* 0x04 */ float xp;
    /* 0x08 */ float yp;
    /* 0x0C */ float zp;
    /* 0x10 */ float rot_z;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ sceVu0FVECTOR dirc;
}; /* size 0x40 */

ccSpcChar* ccPlayerStart(int a, int b);
ccSpcChar* ccFellow01Start(int a, int b);
ccSpcChar* ccFellow02Start(int a, int b);
ccSpcChar* ccFellow03Start(int a, int b);
ccSpcChar* ccFellow04Start(int a, int b);
ccSpcChar* ccFellow05Start(int a, int b);
ccSpcChar* ccFellow06Start(int a, int b);
ccSpcChar* ccFellow07Start(int a, int b);
ccSpcChar* ccFellow08Start(int a, int b);
ccSpcChar* ccFellow09Start(int a, int b);
ccSpcChar* ccFellow10Start(int a, int b);
ccSpcChar* ccFellow11Start(int a, int b);
ccSpcChar* ccFellow12Start(int a, int b);
ccSpcChar* ccFellow13Start(int a, int b);
ccSpcChar* ccFellow14Start(int a, int b);
ccSpcChar* ccFellow15Start(int a, int b);
ccSpcChar* ccFellow16Start(int a, int b);
ccSpcChar* ccFellow17Start(int a, int b);

void ccMakeName(char* header, char* name, char* file, int cmd);

ccSPC ccSpcManager;
STPOS StartPos[5];
// The small-BSS variables stay assembly until their layout is reconstructed.
extern int partyStrategy;
extern unsigned char spcConditionEffectFlag;
extern int spcMotherFlag;
extern ccFileList spcTempFileList;
extern int gateHackingOutID;
short spcOpnCnt = 60;
extern short spcCheckInBattleOld;
extern short spcBattleCondition;

static ccSpcChar* (*ccSpcStart[18])(int, int) = {
    ccPlayerStart, ccFellow01Start, ccFellow02Start, ccFellow03Start,
    ccFellow04Start, ccFellow05Start, ccFellow06Start, ccFellow07Start,
    ccFellow08Start, ccFellow09Start, ccFellow10Start, ccFellow11Start,
    ccFellow12Start, ccFellow13Start, ccFellow14Start, ccFellow15Start,
    ccFellow16Start, ccFellow17Start,
};

ccFileList GateHackOutFileList = { 18, 0 };

char* GateHackOutCcsName[27] = {
    "7404cam", "7407cam", "7408cam", "7410cam",
    "7412cam", "7424cam", "7429cam", "7430cam",
    "7431cam", "7433cam", "7435cam", "7437cam",
    "7447cam", "7451cam", "7453cam", "7454cam",
    "7456cam", "7457cam", "7467cam", "7476cam",
    "7477cam", "7478cam", "7479cam", "7480cam",
    "7481cam", "7482cam", "7484cam",
};

unsigned short inviteOffsetTbl[5] = { 0x0000, 0x2000, 0xE000, 0x4000, 0xA000 };

INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", __ct__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", __dt__9ccSpcCharFv);
void ccSpcChar::SetActNum(int n)
{
    actNum = n;
}
void ccSpcChar::SetActNumOld(int n)
{
    actNumOld = n;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", EquipWeapon__9ccSpcCharFv);
void ccSpcChar::DeleteWeaponCCS()
{
    ccSpcManager.ChangeWeaponOldNewCcs(SpcListNum);
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ArmsEffect__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ClearArmsEffect__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", SetArmsEffectColor__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", _SetArmsEffectColor__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", StartArmsEffect__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", CheckAction__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", DistanceToTarget__9ccSpcCharFP6ccChar);
int ccSpcChar::CheckBootStatus()
{
    return ccSpcManager.registry[SpcListNum].bootParam;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", SetBootStatus__9ccSpcCharFi);
void ccSpcChar::RequestChatCmd(int cmd, ccChar* tp, int sid)
{
    if (ai) {
        ai->RequestChatCmd(cmd, tp, sid);
    }
}
void ccSpcChar::TransferIn()
{
    actNum = 13;
    actNumOld = 13;
    actCnt = 0;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", TransferOut__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ManualModeAI__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ConditionAdjustment__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", HitCheck__9ccSpcCharFPf);
int ccSpcChar::CheckSpRegeneSpeed()
{
    if (moveFlag || skillID) {
        return 0;
    }
    return 1;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", CheckChangeEquip__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeEquipReport__9ccSpcCharFi);
int ccSpcChar::CheckSysMsgID()
{
    int id = -1;

    if (ai) {
        id = ai->sysMsg.id;
    }
    return id;
}
int ccSpcChar::CheckControlMode()
{
    int mode = 0;

    if (ai) {
        mode = ai->manualSW;
    }
    return mode;
}
ccSPC::~ccSPC()
{
    int i;

    for (i = 0; i < 3; i++) {
        ccPartyManager.memberChar[i] = 0;
    }
}
void ccSPC::Initialise()
{
    int i;
    ccSPCRegistry* rp;

    registryNum = 1;
    spcConditionEffectFlag = 1;
    rp = registry;
    rp->id = (unsigned short)ccGetCharParam(0)->base.id; // FAKEMATCH: retail loads the id unsigned
    rp->partyFlag = 1;
    rp->bootParam = 0;
    rp->reserveWeapon = -1;
    rp->oldWeapon = -1;
    rp->equip.head = rp->equip.body = rp->equip.arm = rp->equip.leg = rp->equip.weapon = -1;
    rp->charPtr = 0;
    rp->body = 0;
    rp->weapon = 0;
    rp->weaponNew = 0;
    for (i = 1; i < 5; i++) {
        rp = &registry[i];
        rp->id = -1;
        rp->partyFlag = 0;
        rp->bootParam = 0;
        rp->reserveWeapon = -1;
        rp->oldWeapon = -1;
        rp->equip.head = rp->equip.body = rp->equip.arm = rp->equip.leg = rp->equip.weapon = -1;
        rp->charPtr = 0;
        rp->body = 0;
        rp->weapon = 0;
        rp->weaponNew = 0;
    }
}
int ccSPC::CheckSpc(int spcID)
{
    int i;

    for (i = 0; i < 5; i++) {
        if ((unsigned short)spcID == registry[i].id) {
            return i;
        }
    }
    return -1;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", EntrySpc__5ccSPCFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", DelSpc__5ccSPCFi);
void ccSPC::DelBodyCcs(int spcID)
{
    if (spcID >= 0) {
        spcTempFileList.category = 9;
        spcTempFileList.name = ccGetCharParam((unsigned short)spcID)->base.ccsname;
        ccFileListDeleteOne(&spcTempFileList);
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", DelWeaponCcs__5ccSPCFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeEquip__5ccSPCFiii);
void ccSPC::ChangeHelmet(int listNum, int newHelmetID)
{
    ccSPCRegistry* rp = &registry[listNum];

    if (rp->equip.head != newHelmetID) {
        rp->equip.head = newHelmetID;
    }
}
void ccSPC::ChangeArmor(int listNum, int newArmorID)
{
    ccSPCRegistry* rp = &registry[listNum];

    if (rp->equip.body != newArmorID) {
        rp->equip.body = newArmorID;
    }
}
void ccSPC::ChangeGlove(int listNum, int newGloveID)
{
    ccSPCRegistry* rp = &registry[listNum];

    if (rp->equip.arm != newGloveID) {
        rp->equip.arm = newGloveID;
    }
}
void ccSPC::ChangeBoots(int listNum, int newBootsID)
{
    ccSPCRegistry* rp = &registry[listNum];

    if (rp->equip.leg != newBootsID) {
        rp->equip.leg = newBootsID;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeWeapon__5ccSPCFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeWeaponOldNewCcs__5ccSPCFi);
void ccSPC::ClearReserveWeapon(int listNum)
{
    ccSPCRegistry* rp = &registry[listNum];

    rp->reserveWeapon = -1;
    rp->oldWeapon = -1;
    rp->weaponNew = 0;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", SetParty__5ccSPCFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccGetStartPositions__Fiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", Reboot__5ccSPCFv);
void ccSPC::DeleteNoPartyMember()
{
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", Wakeup__5ccSPCFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccThSpc__FPv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccThSpcDelete__FPv);
void rebootSpcManager()
{
    spcMotherFlag = 1;
    ccSpcManager.Reboot();
    spcMotherFlag = 0;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcSleep__Fv);
void ccSpcWakeup()
{
    ccSpcManager.Wakeup();
}
void ccSpcConditionEffectON()
{
    spcConditionEffectFlag = 1;
}
void ccSpcConditionEffectOFF()
{
    spcConditionEffectFlag = 0;
}
unsigned char ccSpcConditionEffectSW()
{
    return spcConditionEffectFlag;
}
ccSpcChar* ccSpcGetCharPtr(int n)
{
    return ccSpcManager.registry[n].charPtr;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", inviteSpc__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", disbandSpc__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", expulsionSpc__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccAddRequestFileListSpc__Fv);
char* ccGateHackOutCcsName()
{
    return GateHackOutCcsName[gateHackingOutID];
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccAddRequestFileListEquip__Fi);
void ccMakeModelName(char* name, char* file, int cmd)
{
    ccMakeName("MDL_", name, file, cmd);
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccMakeName__FPcPcPci);
int ccSpcRegistryNum()
{
    return ccSpcManager.registryNum;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcCheckLevelUp__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcShoutOperationName__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcSetOperation__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcMessageOpenTrapBox__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcMessageOpenTreasureBox__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcMessagePresentOtherFellow__FP6ccChar);
