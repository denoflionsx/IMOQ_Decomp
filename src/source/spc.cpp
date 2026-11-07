#include "include_asm.h"
#include "libvu0.h"
#include "source/filelib.h"
#include "source/party.h"
#include "source/spc.h"
#include "source/spcchar.h"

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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", SetActNum__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", SetActNumOld__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", EquipWeapon__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", DeleteWeaponCCS__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ArmsEffect__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ClearArmsEffect__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", SetArmsEffectColor__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", _SetArmsEffectColor__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", StartArmsEffect__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", CheckAction__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", DistanceToTarget__9ccSpcCharFP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", CheckBootStatus__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", SetBootStatus__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", RequestChatCmd__9ccSpcCharFiP6ccChari);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", TransferIn__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", TransferOut__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ManualModeAI__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ConditionAdjustment__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", HitCheck__9ccSpcCharFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", CheckSpRegeneSpeed__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", CheckChangeEquip__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeEquipReport__9ccSpcCharFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", CheckSysMsgID__9ccSpcCharFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", CheckControlMode__9ccSpcCharFv);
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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", CheckSpc__5ccSPCFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", EntrySpc__5ccSPCFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", DelSpc__5ccSPCFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", DelBodyCcs__5ccSPCFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", DelWeaponCcs__5ccSPCFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeEquip__5ccSPCFiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeHelmet__5ccSPCFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeArmor__5ccSPCFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeGlove__5ccSPCFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeBoots__5ccSPCFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeWeapon__5ccSPCFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ChangeWeaponOldNewCcs__5ccSPCFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ClearReserveWeapon__5ccSPCFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", SetParty__5ccSPCFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccGetStartPositions__Fiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", Reboot__5ccSPCFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", DeleteNoPartyMember__5ccSPCFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", Wakeup__5ccSPCFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccThSpc__FPv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccThSpcDelete__FPv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", rebootSpcManager__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcSleep__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcWakeup__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcConditionEffectON__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcConditionEffectOFF__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcConditionEffectSW__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcGetCharPtr__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", inviteSpc__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", disbandSpc__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", expulsionSpc__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccAddRequestFileListSpc__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccGateHackOutCcsName__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccAddRequestFileListEquip__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccMakeModelName__FPcPci);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccMakeName__FPcPcPci);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcRegistryNum__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcCheckLevelUp__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcShoutOperationName__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcSetOperation__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcMessageOpenTrapBox__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcMessageOpenTreasureBox__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", ccSpcMessagePresentOtherFellow__FP6ccChar);
