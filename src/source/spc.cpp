#define CCOBJ_SET_MODEL
#define CCMODEL_INIT_CTOR
#include "cchalt.h"
#include "include_asm.h"
#include "libvu0.h"
#include "source/calc.h"
#include "source/filelib.h"
#include "source/gmgate.h"
#include "system/libhit.h"
#include "source/hit.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/syshelper.h"
#include "source/world_man.h"
#include "source/mother.h"
#include "source/message.h"
#include "source/event.h"
#include "source/ccnavi.h"
#include "system/thread.h"
#include "source/lattice.h"
#include "stdlib.h"
#include "string.h"
#include "source/skillparam.h"
#include "source/player.h"
#include "source/gamectrl.h"
#include "source/ccSaveData.h"
#include "math.h"
#include "source/party.h"
#include "source/spc.h"
#include "source/spcchar.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

// Only the members this file uses.
class ccAIEntry {
public:
    /* 0x00 */ short id;
    /* 0x02 */ char unk_002[0xFA];
}; /* size 0xfc */

typedef char check_size_ccAIEntry[sizeof(ccAIEntry) == 0xFC ? 1 : -1];

class ccAI {
public:
    /* 0x000 bit 0 */ unsigned char manualSW : 1;
    /* 0x000 bit 1 */ unsigned char followSW : 1;
    /* 0x000 bit 2 */ unsigned char talkFlag : 1;
    /* 0x000 bit 3 */ unsigned char runFlag : 1;
    /* 0x000 bit 4 */ unsigned char remoteFlag : 1;
    /* 0x000 bit 5 */ unsigned char goBackFlag : 1;
    /* 0x000 bit 6 */ unsigned char inviteFlag : 1;
    /* 0x001 */ char unk_001[0x17];
    /* 0x018 */ ccChar* bodyPtr;
    /* 0x01C */ char unk_01C[0x64];
    /* 0x080 */ signed short arrivalChatCnt;
    /* 0x082 */ char unk_082[0x4];
    /* 0x086 */ signed short actType;
    /* 0x088 */ char unk_088[0x2E];
    /* 0x0B6 */ signed short levelOld;
    /* 0x0B8 */ char unk_0B8[0x38];
    /* 0x0F0 */ ccNavi navi;
    /* 0x160 */ ccAIEntry sysMsg;

    void SetLevelOld(int level)
    {
        levelOld = level;
    }

    ccAI(int id);
    void ChangeMode(int mode, int f);
    void RequestChatCmd(int cmd, ccChar* tp, int sid);
    void ManualMode();
    void ChatMessageEquipOK();
    void ChatMessageEquipNOT(int type);
}; /* size 0x260 */

typedef char check_size_ccAI[sizeof(ccAI) == 0x260 ? 1 : -1];

// The name is ours.
inline void StopLattice(ccLattice* l)
{
    l->cFlag = 1;
}

// The first five floats form WORLD_MAN::SetCharPosition's input/output record.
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
ccEquipmentParam* ccGetJobWeaponParam(int job, int i);
ccSkillParam* ccGetSkillParam(int id);
int ccSkillCheckTypeAttribute(int type);
int ccSkillCheckType(int id);
int ccGetArmsEffectAttribute(int a);
void startParticleEffect2(float (*s)[4], float (*e)[4], int num, int* sw);
void ccThAISystem(void* data);
void ccThSpcDelete(void* data);
void ccSpcCheckLevelUp();
void ccSpcShoutOperationName();
void ccSpcSetOperation();
void ccSpcConditionEffectON();
int ccCheckGtHack();
void ccAddRequestFileListEquip(int spcID);
extern char* chatActionStr;
extern char* chatMenuStr;
extern "C" void ClearCondition__6ccCharFP10ccSpcParam(ccChar* c, ccSpcParam* p);
int ccAISysMsgSendP(int name, short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, unsigned short time, int p,
                    void* data);
int ccAISysMsgSend(int name, short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, unsigned short time);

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

ccSpcChar::ccSpcChar()
{
    int i;

    pauseSW = 0;
    dispSW = 1;
    restraintSW = 0;
    moveFlag = 0;
    stopFlag = 1;
    runFlag = 0;
    ghostFlag = 0;
    noDeathFlag = 0;
    weaponChangeSW = 0;
    exitFlag = 0;
    trajectorySW = 0;
    recallFlag = 0;
    lostHeadFlag = 0;
    partyFlag = 0;
    armsEffectSW = 0;
    status = 0;
    actNum = 0;
    actNumOld = 0;
    atkAnmCnt = 0;
    anmFlag = 0;
    deathCnt = 0;
    actCnt = 0;
    reactCnt = 0;
    stopCnt = 0;
    transferLag = 0;
    speed = 0.0f;
    speedRate = 1.0f;
    nowSpeed = 0.0f;
    cloak = 1.0f;
    cnt = 0;
    id = -1;
    cycle = rand() >> 3;
    consecutiveCnt = 30;
    walkRunCnt = 0;
    attack = 0;
    ai = 0;
    modelWeaponL = 0;
    modelWeaponR = 0;
    weaponEffL = 0;
    weaponEffR = 0;
    for (i = 0; i < 4; i++) {
        weaponPos[i] = 0;
    }
}
ccSpcChar::~ccSpcChar()
{
    if (modelWeaponL != 0) {
        delete modelWeaponL;
    }
    if (modelWeaponR != 0) {
        delete modelWeaponR;
    }
    if (weaponEffL != 0) {
        delete weaponEffL;
    }
    if (weaponEffR != 0) {
        delete weaponEffR;
    }
    if (ai != 0) {
        delete ai;
    }
}
void ccSpcChar::SetActNum(int n)
{
    actNum = n;
}
void ccSpcChar::SetActNumOld(int n)
{
    actNumOld = n;
}
void ccMakeModelName(char* name, char* file, int cmd);

#ifdef NON_MATCHING
// The weapon-ID store swaps v1/a0 for the value and personality pointer.
void ccSpcChar::EquipWeapon()
{
    char name[32];

    if (weaponChangeSW == 1) {
        ccsWeapon = ccSpcManager.registry[SpcListNum].weaponNew;
        ((ccSpcParam*)personality)->equipment.weapon = ccSpcManager.registry[SpcListNum].equip.weapon;
    }
    else {
        ccsWeapon = ccSpcManager.registry[SpcListNum].weapon;
        ccSpcManager.ClearReserveWeapon(SpcListNum);
    }
    switch (((ccSpcParam*)personality)->job) {
    case 1:
    case 2:
        ccMakeModelName(name, ccsWeapon->ccsName, 0);
        if (modelWeaponR != 0) {
            delete modelWeaponR;
        }
        modelWeaponR = new ccModel((ccModelChunk*)ccsWeapon->GetChunkAdrsF(name, 0), 0, 0);
        objHandR->SetModel(modelWeaponR);
        weaponPos[0] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w01", 1);
        weaponPos[1] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w02", 1);
        if (weaponEffR == 0) {
            weaponEffR = new ccLattice(2, 0);
        }
        break;
    case 0:
        ccMakeModelName(name, ccsWeapon->ccsName, 1);
        if (modelWeaponR != 0) {
            delete modelWeaponR;
        }
        modelWeaponR = new ccModel((ccModelChunk*)ccsWeapon->GetChunkAdrsF(name, 0), 0, 0);
        objHandR->SetModel(modelWeaponR);
        ccMakeModelName(name, ccsWeapon->ccsName, 2);
        if (modelWeaponL != 0) {
            delete modelWeaponL;
        }
        modelWeaponL = new ccModel((ccModelChunk*)ccsWeapon->GetChunkAdrsF(name, 0), 0, 0);
        objHandL->SetModel(modelWeaponL);
        weaponPos[0] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w01", 1);
        weaponPos[1] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w02", 1);
        weaponPos[2] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w03", 1);
        weaponPos[3] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w04", 1);
        if (weaponEffL == 0) {
            weaponEffL = new ccLattice(2, 0);
        }
        if (weaponEffR == 0) {
            weaponEffR = new ccLattice(2, 0);
        }
        break;
    case 3:
        ccMakeModelName(name, ccsWeapon->ccsName, 0);
        if (modelWeaponL != 0) {
            delete modelWeaponL;
        }
        modelWeaponL = new ccModel((ccModelChunk*)ccsWeapon->GetChunkAdrsF(name, 0), 0, 0);
        objHandL->SetModel(modelWeaponL);
        weaponPos[0] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w01", 1);
        weaponPos[1] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w02", 1);
        if (weaponEffL == 0) {
            weaponEffL = new ccLattice(2, 0);
        }
        break;
    case 5:
        ccMakeModelName(name, ccsWeapon->ccsName, 0);
        if (modelWeaponR != 0) {
            delete modelWeaponR;
        }
        modelWeaponR = new ccModel((ccModelChunk*)ccsWeapon->GetChunkAdrsF(name, 0), 0, 0);
        objHandR->SetModel(modelWeaponR);
        weaponPos[0] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w01", 1);
        weaponPos[1] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w02", 1);
        if (weaponEffR == 0) {
            weaponEffR = new ccLattice(2, 0);
        }
        break;
    case 4:
        ccMakeModelName(name, ccsWeapon->ccsName, 0);
        if (modelWeaponR != 0) {
            delete modelWeaponR;
        }
        modelWeaponR = new ccModel((ccModelChunk*)ccsWeapon->GetChunkAdrsF(name, 0), 0, 0);
        objHandR->SetModel(modelWeaponR);
        weaponPos[0] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w02", 1);
        weaponPos[1] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w01", 1);
        weaponPos[2] = (ccDummyPosRotChunk*)ccsWeapon->GetChunkAdrsF("DMY_xdummy_w03", 1);
        if (weaponEffR == 0) {
            weaponEffR = new ccLattice(3, 0);
        }
        break;
    default:
        ccHalt();
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/spc", EquipWeapon__9ccSpcCharFv);
#endif
void ccSpcChar::DeleteWeaponCCS()
{
    ccSpcManager.ChangeWeaponOldNewCcs(SpcListNum);
}
ccEquipmentParam* ccGetEquipParam(int type, int id);

void ccSpcChar::ArmsEffect()
{
    int asw;

    if (weaponPos[0] == 0 && weaponPos[1] == 0 && weaponPos[2] == 0 && weaponPos[3] == 0) {
        return;
    }
    switch (((ccSpcParam*)personality)->job) {
    case 0:
        sceVu0ApplyMatrix(weaponEffPos[0], objHandR->lwMatrix, weaponPos[0]->pos);
        sceVu0ApplyMatrix(weaponEffPos[1], objHandL->lwMatrix, weaponPos[1]->pos);
        sceVu0ApplyMatrix(weaponEffPos[2], objHandR->lwMatrix, weaponPos[2]->pos);
        sceVu0ApplyMatrix(weaponEffPos[3], objHandL->lwMatrix, weaponPos[3]->pos);
        weaponEffPos[0][3] = 1.0f;
        weaponEffPos[1][3] = 1.0f;
        weaponEffPos[2][3] = 1.0f;
        weaponEffPos[3][3] = 1.0f;
        weaponEffR->ClearCnt();
        weaponEffL->ClearCnt();
        asw = ccGetEquipParam(0, ((ccSpcParam*)personality)->equipment.weapon)->auraSW;
        if (trajectorySW || asw != -1) {
            weaponEffR->NextVertex();
            weaponEffR->SetPos(weaponEffPos[0], 0);
            weaponEffR->SetPos(weaponEffPos[2], 1);
            weaponEffL->NextVertex();
            weaponEffL->SetPos(weaponEffPos[1], 0);
            weaponEffL->SetPos(weaponEffPos[3], 1);
            if (!trajectorySW || (trajectorySW == true && asw != -1 && skillID == 1)) {
                _SetArmsEffectColor(asw);
            }
        }
        weaponEffR->Disp();
        weaponEffL->Disp();
        break;
    case 4:
        sceVu0ApplyMatrix(weaponEffPos[0], objHandR->lwMatrix, weaponPos[0]->pos);
        sceVu0ApplyMatrix(weaponEffPos[1], objHandR->lwMatrix, weaponPos[1]->pos);
        sceVu0ApplyMatrix(weaponEffPos[2], objHandR->lwMatrix, weaponPos[2]->pos);
        weaponEffPos[0][3] = 1.0f;
        weaponEffPos[1][3] = 1.0f;
        weaponEffPos[3][3] = 1.0f;
        weaponEffR->ClearCnt();
        asw = ccGetEquipParam(4, ((ccSpcParam*)personality)->equipment.weapon)->auraSW;
        if (trajectorySW || asw != -1) {
            weaponEffR->NextVertex();
            weaponEffR->SetPos(weaponEffPos[1], 0);
            weaponEffR->SetPos(weaponEffPos[0], 1);
            weaponEffR->SetPos(weaponEffPos[2], 2);
            if (!trajectorySW || (trajectorySW == true && asw != -1 && skillID == 1)) {
                _SetArmsEffectColor(asw);
            }
        }
        weaponEffR->Disp();
        break;
    case 1:
        asw = ccGetEquipParam(1, ((ccSpcParam*)personality)->equipment.weapon)->auraSW;
        goto oneHand;
    case 2:
        asw = ccGetEquipParam(2, ((ccSpcParam*)personality)->equipment.weapon)->auraSW;
        goto oneHand;
    case 5:
        asw = ccGetEquipParam(5, ((ccSpcParam*)personality)->equipment.weapon)->auraSW;
    oneHand:
        sceVu0ApplyMatrix(weaponEffPos[0], objHandR->lwMatrix, weaponPos[0]->pos);
        sceVu0ApplyMatrix(weaponEffPos[1], objHandR->lwMatrix, weaponPos[1]->pos);
        weaponEffPos[0][3] = 1.0f;
        weaponEffPos[1][3] = 1.0f;
        weaponEffR->ClearCnt();
        if (trajectorySW || asw != -1) {
            weaponEffR->NextVertex();
            weaponEffR->SetPos(weaponEffPos[1], 0);
            weaponEffR->SetPos(weaponEffPos[0], 1);
            if (!trajectorySW || (trajectorySW == true && asw != -1 && skillID == 1)) {
                _SetArmsEffectColor(asw);
            }
        }
        weaponEffR->Disp();
        break;
    case 3:
        sceVu0ApplyMatrix(weaponEffPos[0], objHandL->lwMatrix, weaponPos[0]->pos);
        sceVu0ApplyMatrix(weaponEffPos[1], objHandL->lwMatrix, weaponPos[1]->pos);
        weaponEffPos[0][3] = 1.0f;
        weaponEffPos[1][3] = 1.0f;
        weaponEffL->ClearCnt();
        asw = ccGetEquipParam(3, ((ccSpcParam*)personality)->equipment.weapon)->auraSW;
        if (trajectorySW || asw != -1) {
            weaponEffL->NextVertex();
            weaponEffL->SetPos(weaponEffPos[1], 0);
            weaponEffL->SetPos(weaponEffPos[0], 1);
            if (!trajectorySW || (trajectorySW == true && asw != -1 && skillID == 1)) {
                _SetArmsEffectColor(asw);
            }
        }
        weaponEffL->Disp();
        break;
    default:
        ccHalt();
        break;
    }
}
void ccSpcChar::ClearArmsEffect()
{
    if (weaponPos[0] || weaponPos[1] || weaponPos[2] || weaponPos[3]) {
        switch (((ccSpcParam*)personality)->job) {
        case 0:
            StopLattice(weaponEffR);
            StopLattice(weaponEffL);
            break;
        case 1:
        case 2:
        case 4:
        case 5:
            StopLattice(weaponEffR);
            break;
        case 3:
            StopLattice(weaponEffL);
            break;
        }
    }
}
void ccSpcChar::SetArmsEffectColor(int sid)
{
    _SetArmsEffectColor(ccSkillCheckTypeAttribute(ccGetSkillParam(sid)->type));
}
void ccSpcChar::_SetArmsEffectColor(int c)
{
    switch (((ccSpcParam*)personality)->job) {
    case 0:
        weaponEffL->color = c;
        weaponEffR->color = c;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        weaponEffR->color = c;
        break;
    case 3:
        weaponEffL->color = c;
        break;
    default:
        ccHalt();
        break;
    }
}
void ccSpcChar::StartArmsEffect(int sid)
{
    int n;

    if (ccSkillCheckType(sid) == 0) {
        n = ccGetArmsEffectAttribute(ccSkillCheckTypeAttribute(ccGetSkillParam(sid)->type));
        if (n) {
            if (!armsEffectSW) {
                armsEffectSW = 1;
                switch (((ccSpcParam*)personality)->job) {
                case 0:
                    startParticleEffect2(&weaponEffPos[0], &weaponEffPos[2], n, &armsEffectSW);
                    startParticleEffect2(&weaponEffPos[1], &weaponEffPos[3], n, &armsEffectSW);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    startParticleEffect2(&weaponEffPos[0], &weaponEffPos[1], n, &armsEffectSW);
                    break;
                default:
                    ccHalt();
                    break;
                }
            }
        }
        else {
            armsEffectSW = 0;
        }
    }
}
int ccSpcChar::CheckAction(int actType)
{
    switch (actType) {
    case 0:
        if (!skillStatus && actNum < 7) {
            return 1;
        }
        break;
    case 3:
        if (skillID < 2) {
            if (actNum == 15 || actNum == 16) {
                return 1;
            }
            if (!skillStatus && actNum < 7) {
                return 1;
            }
        }
        break;
    case 6:
    case 7:
        if (skillID < 2) {
            if (actNum == 15 || actNum == 16) {
                return 1;
            }
            if (!skillStatus && actNum < 9) {
                return 1;
            }
        }
        break;
    case 1:
        if (skillID < 2 && !skillStatus && actNum < 5) {
            return 1;
        }
        break;
    case 2:
        if (actNum != 15 && actNum != 16 && actNum != 7 && actNum != 8 && actNum != 9) {
            return 1;
        }
        break;
    case 4:
        if (skillID < 2 && !skillStatus && (actNum == 6 || actNum == 5)) {
            return 1;
        }
        break;
    case 5:
        if (actNum == 0) {
            return 1;
        }
        break;
    }
    return 0;
}
// Inferred inline accessor; original name unknown.
inline ccCharBaseParam* ccChar::GetBaseParam()
{
    return base;
}

float ccSpcChar::DistanceToTarget(ccChar* tt)
{
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;
    float result = 100000.0f;

    if (ccCheckTarget(tt)) {
        sceVu0CopyVector(tp, tt->posP);
        sceVu0SubVector(ap, tp, posP);
        ap[2] = 0.0f;
        ap[3] = 1.0f;
        result = sqrtf(sceVu0InnerProduct(ap, ap)) - (tt->GetBaseParam()->width + GetBaseParam()->width);
    }
    return result;
}
int ccSpcChar::CheckBootStatus()
{
    return ccSpcManager.registry[SpcListNum].bootParam;
}
void ccSpcChar::SetBootStatus(int cmd)
{
    if (cmd & 4) {
        if (ai) {
            ai->ManualMode();
        }
    }
    if (cmd & 1) {
        actNum = 2;
        if (!condition.dead) {
            bodyHit.HitEnable();
        }
    }
    if (cmd & 2) {
        actNum = 14;
        transferLag = 0;
        transparency = 0.0f;
        cloak = 0.0f;
        bodyHit.HitDisable();
    }
    if (cmd & 8) {
        actNum = 13;
        transferLag = 1;
        transparency = 0.0f;
        cloak = 0.0f;
        bodyHit.HitDisable();
    }
}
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
void ccSpcChar::TransferOut()
{
    if (dispSW && cloak != 0.0f) {
        ConditionAdjustment();
        if (condition.dead == 4 || (actNum != 2 && actNum != 4)) {
            actNum = 12;
            actNumOld = -1;
        }
        else {
            actNum = 12;
            actNumOld = 12;
        }
        anmFlag = 0;
        actCnt = 0;
        moveFlag = 0;
        bodyHit.HitDisable();
    }
    if (ai) {
        if (!ai->manualSW) {
            ccDeleteCmnd(this);
        }
    }
    else {
        ccDeleteCmnd(this);
    }
}
void ccSpcChar::ManualModeAI(int ev)
{
    if (ev == 1 && checkPartyAnnihilation() == 0) {
        if (condition.dead) {
            condition.dead = 0;
            cloak = 1.0f;
            ghostFlag = 0;
            bodyHit.HitEnable();
        }
        if (actNum == 9 || actNum == 10 || actNum == 11) {
            actNum = 2;
            actNumOld = -1;
        }
    }
    if (ai) {
        ai->ManualMode();
    }
}
void ccSpcChar::ConditionAdjustment()
{
    switch (condition.dead) {
    case 5:
        HP = maxHP;
        SP = 0;
        bodyHit.HitEnable();
        condition.dead = 0;
        ghostFlag = 0;
        cloak = 1.0f;
        restraintSW = 0;
        cnt = 0;
        if (actNum != 2) {
            actNum = 2;
            actNumOld = -1;
        }
        break;
    case 2:
    case 3:
    case 4:
        HP = 0;
        SP = 0;
        bodyHit.HitDisable();
        ClearCondition__6ccCharFP10ccSpcParam(this, (ccSpcParam*)personality);
        ClearConditionEffect();
        condition.dead = 4;
        ghostFlag = 1;
        cloak = 0.5f;
        restraintSW = 0;
        moveFlag = 0;
        trajectorySW = 0;
        cnt = 0;
        if (actNum == 9 || actNum == 10) {
            actNum = 2;
            actNumOld = -1;
        }
        break;
    }
}
extern unsigned int hitResultCharType;

// Inferred helper; the XY length of a screen-relative position.
inline float PlaneLength(float* p)
{
    float v[4];

    sceVu0CopyVector(v, p);
    v[2] = 0.0f;
    v[3] = 1.0f;
    return sqrtf(sceVu0InnerProduct(v, v));
}

int ccSpcChar::HitCheck(float* movePos)
{
    int result;
    int msk;
    float dd;
    float spd;
    float ap[4];
    float bp[4];
    float hp1[4];
    float hp2[4];

    result = 0;
    sceVu0CopyVector(hp1, movePos);
    hp1[0] += pos[0];
    hp1[1] += pos[1];
    hp1[2] += pos[2];
    hp1[3] = 1.0f;
    hp1[2] = ccLandHitCheck(hp1, 0x20000001);
    sceVu0CopyVector(bodyHit.pos, hp1);
    bodyHit.radius = base->width + nowSpeed;
    if (!(base->type & 1) && game->area == 1 && !worldman->CheckEventArea()) {
        if (PlaneLength(posP) > 7000.0f) {
            return result;
        }
    }
    if (actNum == 14 || condition.dead == 4) {
        bodyHit.HitDisable();
    }
    if (CheckControlMode()) {
        msk = bodyHit.mask;
        bodyHit.mask = -8;
    }
    if (bodyHit.CollisionDetection()) {
        if (hitResultCharType & 2) {
            result |= 1;
        }
        sceVu0AddVector(hp1, movePos, bodyHit.offset);
        hp1[0] += pos[0];
        hp1[1] += pos[1];
        hp1[2] += pos[2];
        hp1[3] = 1.0f;
        hp1[2] = ccLandHitCheck(hp1, 0x20000001);
        sceVu0CopyVector(bodyHit.pos, hp1);
        if (bodyHit.CollisionDetection()) {
            if (hitResultCharType & 2) {
                result |= 1;
            }
            sceVu0AddVector(hp2, hp1, bodyHit.offset);
            hp2[2] = ccLandHitCheck(hp2, 0x20000001);
            hp2[3] = 1.0f;
            sceVu0AddVector(hp1, hp1, hp2);
            sceVu0ScaleVector(hp1, hp1, 0.5f);
            hp1[3] = 1.0f;
            hp1[2] = ccLandHitCheck(hp1, 0x20000001);
        }
        sceVu0CopyVector(ap, pos);
        sceVu0CopyVector(bp, hp1);
        ap[2] += bodyHit.height;
        bp[2] += bodyHit.height;
        if (ccHitCheckLM2(ap, bp, 0x40000001) != -1.0f) {
            ZERO_VECTOR(movePos);
        }
        else {
            sceVu0SubVector(movePos, hp1, pos);
            sceVu0SubVector(ap, hp1, pos);
            ap[2] = 0.0f;
            ap[3] = sqrtf(sceVu0InnerProduct(ap, ap));
        }
        sceVu0CopyVector(ap, pos);
        sceVu0AddVector(bp, pos, movePos);
        ap[2] += bodyHit.height;
        bp[2] += bodyHit.height;
        bp[3] = 1.0f;
        if (ccHitCheckLM2(ap, bp, 0x40000001) != -1.0f) {
            ZERO_VECTOR(movePos);
        }
        spd = runFlag ? 8.0f : 1.0f;
        if (movePos[0] < spd && movePos[0] > -spd && movePos[1] < spd && movePos[1] > -spd) {
            result |= 2;
        }
    }
    else {
        sceVu0CopyVector(ap, pos);
        sceVu0CopyVector(bp, hp1);
        ap[2] += bodyHit.height;
        bp[2] += bodyHit.height;
        if (ccHitCheckLM2(ap, bp, 0x40000001) != -1.0f) {
            ZERO_VECTOR(movePos);
        }
    }
    if (CheckControlMode()) {
        bodyHit.mask = msk;
    }
    return result;
}
int ccSpcChar::CheckSpRegeneSpeed()
{
    if (moveFlag || skillID) {
        return 0;
    }
    return 1;
}
int ccSpcChar::CheckChangeEquip()
{
    if (condition.hold) {
        return 1;
    }
    if (condition.sleep) {
        return 2;
    }
    if (condition.paralysis) {
        return 3;
    }
    if (condition.charm) {
        return 4;
    }
    if (condition.confusion) {
        return 5;
    }
    if (skillID > 1) {
        return 7;
    }
    if (actNum == 12 || actNum == 13) {
        return 8;
    }
    if (actNum == 14) {
        return 9;
    }
    return 0;
}
void ccSpcChar::ChangeEquipReport(int stat)
{
    if (base->id) {
        switch (stat) {
        case 0:
            ai->ChatMessageEquipOK();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
            ai->ChatMessageEquipNOT(0);
            break;
        case 7:
            ai->ChatMessageEquipNOT(1);
            break;
        }
    }
}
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
    rp->id = (unsigned short)ccGetCharParam(0)->base.id;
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
// The first unused registry slot, or -1. The name is ours.
inline int FreeSlot(ccSPC* spc)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (spc->registry[i].id == -1) {
            return i;
        }
    }
    return -1;
}

int ccSPC::EntrySpc(int spcID)
{
    int n;
    ccSPCRegistry* rp;

    if (registryNum == 5) {
        return -1;
    }
    n = CheckSpc(spcID);
    if (n != -1) {
        return n;
    }
    n = FreeSlot(this);
    registryNum++;
    rp = &registry[n];
    rp->id = (unsigned short)spcID;
    return n;
}
void ccSPC::DelSpc(int listNum)
{
    ccSPCRegistry* rp = &registry[listNum];

    DelWeaponCcs(listNum, rp->equip.weapon);
    rp->equip.weapon = -1;
    rp->weapon = 0;
    DelBodyCcs(rp->id);
    rp->body = 0;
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
    registryNum--;
}
void ccSPC::DelBodyCcs(int spcID)
{
    if (spcID >= 0) {
        spcTempFileList.category = 9;
        spcTempFileList.name = ccGetCharParam((unsigned short)spcID)->base.ccsname;
        ccFileListDeleteOne(&spcTempFileList);
    }
}
void ccSPC::DelWeaponCcs(int listNum, int weaponID)
{
    if (weaponID >= 0) {
        ccSPCRegistry* rp = &registry[listNum];

        spcTempFileList.category = 7;
        spcTempFileList.name = ccGetJobWeaponParam(ccGetCharParam(rp->id)->job, weaponID)->ccsname;
        ccFileListDeleteOne(&spcTempFileList);
    }
}
void ccSPC::ChangeEquip(int category, int listNum, int newEquipID)
{
    switch (category) {
    case 6:
        ChangeHelmet(listNum, newEquipID);
        break;
    case 7:
        ChangeArmor(listNum, newEquipID);
        break;
    case 8:
        ChangeGlove(listNum, newEquipID);
        break;
    case 9:
        ChangeBoots(listNum, newEquipID);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        ChangeWeapon(listNum, newEquipID);
        break;
    }
}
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
// Inferred helper; loads and returns a registry member's weapon stream.
inline ccStream* LoadWeaponCcs(ccSPCRegistry* rp, int weaponID)
{
    ccEquipmentParam* ep;

    if (weaponID < 0) {
        return 0;
    }
    spcTempFileList.category = 7;
    ep = ccGetJobWeaponParam(ccGetCharParam(rp->id)->job, weaponID);
    spcTempFileList.name = ep->ccsname;
    ccLoadFLAddOne(&spcTempFileList);
    return ccStream::GetCCSAdrs(ep->ccsname);
}

void ccSPC::ChangeWeapon(int listNum, int newWeaponID)
{
    ccSPCRegistry* rp;
    int reserveWeapon;
    int oldWeapon;

    rp = &registry[listNum];
    oldWeapon = rp->equip.weapon;
    reserveWeapon = rp->reserveWeapon;
    if (reserveWeapon == -1) {
        if (oldWeapon == newWeaponID) {
            return;
        }
    }
    else if (oldWeapon == newWeaponID) {
        DelWeaponCcs(listNum, reserveWeapon);
        rp->equip.weapon = rp->oldWeapon;
        rp->reserveWeapon = -1;
        rp->oldWeapon = -1;
        rp->weaponNew = 0;
        rp->charPtr->weaponChangeSW = 0;
        return;
    }
    else {
        if (reserveWeapon == newWeaponID) {
            return;
        }
        DelWeaponCcs(listNum, reserveWeapon);
    }
    rp->reserveWeapon = newWeaponID;
    if (rp->oldWeapon == -1) {
        rp->oldWeapon = rp->equip.weapon;
    }
    rp->equip.weapon = newWeaponID;
    if (rp->charPtr != 0) {
        rp->weaponNew = LoadWeaponCcs(rp, newWeaponID);
        rp->charPtr->weaponChangeSW = 1;
    }
    else {
        rp->weapon = LoadWeaponCcs(rp, newWeaponID);
    }
}
void ccSPC::ChangeWeaponOldNewCcs(int listNum)
{
    ccSPCRegistry* rp = &registry[listNum];

    DelWeaponCcs(listNum, rp->oldWeapon);
    rp->reserveWeapon = -1;
    rp->oldWeapon = -1;
    rp->weapon = rp->weaponNew;
    rp->weaponNew = 0;
}
void ccSPC::ClearReserveWeapon(int listNum)
{
    ccSPCRegistry* rp = &registry[listNum];

    rp->reserveWeapon = -1;
    rp->oldWeapon = -1;
    rp->weaponNew = 0;
}
// Inferred party setter; its original name is unknown.
inline void SetPartyMemberChar(int index, ccChar* character)
{
    ccPartyManager.memberChar[index] = character;
}

#pragma push
#pragma auto_inline off
void ccSPC::SetParty()
{
    int i;
    int j;
    int n;

    for (i = 0; i < 3; i++) {
        if (ccPartyManager.memberID[i] != -1) {
            for (j = 0; j < 5; j++) {
                if (ccPartyManager.memberID[i] == registry[j].id) {
                    goto found;
                }
            }
            ccHalt();
        found:
            SetPartyMemberChar(i, registry[j].charPtr);
        }
    }
}
#pragma pop
void ccGetStartPositions(int f1, int f2, int f3)
{
    STPOS* sp = StartPos;
    int i;
    int n;
    int spcID;

    sp[0].type = 0.0f;
    sp[1].type = f1;
    sp[2].type = f2;
    sp[3].type = f3;
    worldman->SetCharPosition(
        reinterpret_cast<float*>(&sp[0]),
        reinterpret_cast<float*>(&sp[1]),
        reinterpret_cast<float*>(&sp[2]),
        reinterpret_cast<float*>(&sp[3])
    );
    sp[0].pos[0] = sp[0].xp;
    sp[0].pos[1] = sp[0].yp;
    sp[0].pos[2] = sp[0].zp;
    sp[0].pos[3] = 1.0f;
    *(u_long128*)sp[0].dirc = 0;
    sp[0].dirc[2] = sp[0].rot_z;
    for (i = 1; i < 5; i++) {
        spcID = ccSpcManager.registry[i].id;
        if (spcID != -1) {
            n = ccPartyManager.CheckMemberID(spcID);
            if (n == -1) {
                ZERO_VECTOR(sp[i].pos);
                *(u_long128*)sp[i].dirc = 0;
            }
            else {
                sp[i].pos[0] = sp[n].xp;
                sp[i].pos[1] = sp[n].yp;
                sp[i].pos[2] = sp[n].zp;
                sp[i].pos[3] = 1.0f;
                *(u_long128*)sp[i].dirc = 0;
                sp[i].dirc[2] = sp[n].rot_z;
            }
        }
    }
}
// Inferred registry loader.
inline void LoadRegistry(ccSPC* manager, int listNum)
{
    ccSPCRegistry* rp;

    rp = &manager->registry[listNum];
    rp->body = 0;
    rp->weapon = 0;
    rp->body = ccStream::GetCCSAdrs(ccGetCharParam(rp->id)->base.ccsname);
    rp->equip = ccGetCharParam(rp->id)->equipment;
    rp->weapon = ccStream::GetCCSAdrs(ccGetJobWeaponParam(ccGetCharParam(rp->id)->job, rp->equip.weapon)->ccsname);
}

// Inferred registry ID accessor.
inline int RegistryIDOf(ccSPC* manager, int listNum)
{
    return manager->registry[listNum].id;
}

void ccSPC::Reboot()
{
    int i;
    int spcID;
    ccSpcChar* sp;
    ccAI* ap;

    for (i = 0; i < 5; i++) {
        spcID = RegistryIDOf(this, i);
        if (spcID != -1) {
            registry[i].charPtr = 0;
            LoadRegistry(this, i);
            sp = ccSpcStart[spcID & 0xFFFF](i, 0);
            registry[i].charPtr = sp;
            ap = new ccAI(spcID & 0xFFFF);
            sp->ai = ap;
            sp->ai->bodyPtr = sp;
            sp->ai->SetLevelOld(sp->base->level);
            sp->ai->ChangeMode(1, 1);
            if (ccSpcManager.registry[sp->SpcListNum].bootParam & 4) {
                sp->ai->ManualMode();
            }
        }
    }
    SetParty();
}

void ccSPC::DeleteNoPartyMember()
{
}
// Inferred helper; the AI message ID of a character, or -1 without AI.
inline int AIMsgIdOf(ccSpcChar* c)
{
    int id;
    ccAI* ai;

    id = -1;
    ai = c->ai;
    if (ai != 0) {
        id = ai->sysMsg.id;
    }
    return id;
}

// Inferred helper, the counterpart of StopLattice.
inline void ResetLattice(ccLattice* l)
{
    l->iNum = 0;
    l->iFlag = 0;
}

void ccSPC::Wakeup()
{
    int i;
    int spcID;
    ccSpcChar* sp;

    for (i = 0; i < 5; i++) {
        spcID = registry[i].id;
        if (spcID != -1) {
            sp = registry[i].charPtr;
            if (sp->partyFlag == 1) {
                sp->skillID = 0;
                sp->skillStatus = 0;
                sp->actNum = 0;
                sp->actNumOld = -1;
                sp->armsEffectSW = 0;
                sp->restraintSW = 0;
                sp->trajectorySW = 0;
                sp->pauseSW = 0;
                sp->moveFlag = 0;
                sp->stopFlag = 1;
                sp->runFlag = 0;
                sp->ConditionAdjustment();
                if (sp->weaponPos[0] != 0 || sp->weaponPos[1] != 0 || sp->weaponPos[2] != 0 || sp->weaponPos[3] != 0) {
                    switch (((ccSpcParam*)sp->personality)->job) {
                    case 0:
                        ResetLattice(sp->weaponEffR);
                        ResetLattice(sp->weaponEffL);
                        break;
                    case 1:
                    case 2:
                    case 4:
                    case 5:
                        ResetLattice(sp->weaponEffR);
                        break;
                    case 3:
                        ResetLattice(sp->weaponEffL);
                        break;
                    }
                }
                ccEntryCmnd(sp);
                ccWakeThread(sp->tptr);
            }
        }
    }
    ccAISysMsgSend(0x1000E, -1, AIMsgIdOf(registry[0].charPtr), 0xFFFF, 0, 15);
}
// The name is ours.
inline int InBattle()
{
    return game->inBattle;
}

void ccThSpc(void* data)
{
    ccTscb* tsm = (ccTscb*)data;

    tsm->name = "SPC";
    tsm->func = ccThSpcDelete;
    tsm->tmng = 0;
    spcMotherFlag = 0;
    ccSpcConditionEffectON();
    ccSpcSetOperation();
    ccStartThread(ccThAISystem, 0x30, 0x800);
    SetPathFindingMap();
    spcCheckInBattleOld = InBattle();
    for (;;) {
        ccSpcCheckLevelUp();
        ccSpcSetOperation();
        ccSpcShoutOperationName();
        switch (game->inBattle) {
        case 0:
            if (spcCheckInBattleOld == 2) {
                spcBattleCondition = 5;
            }
            else if (spcCheckInBattleOld == 0) {
                spcBattleCondition = 0;
            }
            else {
                spcBattleCondition = 0;
            }
            break;
        case 1:
            if (spcCheckInBattleOld == 0) {
                spcBattleCondition = 1;
            }
            else if (spcCheckInBattleOld == 1) {
                spcBattleCondition = 2;
            }
            else {
                spcBattleCondition = 2;
            }
            break;
        case 2:
            if (spcCheckInBattleOld == 1) {
                spcBattleCondition = 3;
            }
            else if (spcCheckInBattleOld == 2) {
                spcBattleCondition = 4;
            }
            else {
                spcBattleCondition = 4;
            }
            break;
        }
        spcCheckInBattleOld = InBattle();
        tsm->Breath(1);
    }
}
void ccThSpcDelete(void* data)
{
    int i;

    for (i = 0; i < 5; i++) {
        ccSpcManager.registry[i].bootParam = 0;
    }
}
void rebootSpcManager()
{
    spcMotherFlag = 1;
    ccSpcManager.Reboot();
    spcMotherFlag = 0;
}
void ccSpcSleep()
{
    ccSpcChar* pc;
    int i;

    for (i = 0; i < 5; i++) {
        if (ccSpcManager.registry[i].id != -1) {
            pc = ccSpcManager.registry[i].charPtr;
            pc->moveFlag = 0;
            pc->stopFlag = 1;
            pc->runFlag = 0;
            ccDeleteCmnd(pc);
            ccSleepThread(pc->tptr);
        }
    }
}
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
ccChar* ccSpcGetCharPtr(int n)
{
    return ccSpcManager.registry[n].charPtr;
}
// Inferred helper, the load counterpart of DelBodyCcs.
inline ccStream* LoadBodyCcs(int spcID)
{
    if (spcID < 0) {
        return 0;
    }
    spcTempFileList.category = 9;
    spcTempFileList.name = ccGetCharParam((unsigned short)spcID)->base.ccsname;
    ccLoadFLAddOne(&spcTempFileList);
    return ccStream::GetCCSAdrs(ccGetCharParam((unsigned short)spcID)->base.ccsname);
}

#pragma push
#pragma inline_depth(2)
// Inferred equipment loader.
inline void LoadSpcEquipment(int spcID, int listNum)
{
    ccSPCRegistry* rp;

    rp = &ccSpcManager.registry[listNum];
    rp->body = LoadBodyCcs(spcID);
    ccSpcManager.ChangeHelmet(listNum, ccGetCharParam(rp->id)->equipment.head);
    ccSpcManager.ChangeArmor(listNum, ccGetCharParam(rp->id)->equipment.body);
    ccSpcManager.ChangeGlove(listNum, ccGetCharParam(rp->id)->equipment.arm);
    ccSpcManager.ChangeBoots(listNum, ccGetCharParam(rp->id)->equipment.leg);
    ccSpcManager.ChangeWeapon(listNum, ccGetCharParam(rp->id)->equipment.weapon);
}

ccChar* inviteSpc(int spcID)
{
    int listNum;
    int angle;
    ccSpcChar* sw;
    ccAI* ap;

    listNum = ccSpcManager.CheckSpc(spcID);
    if (listNum == -1) {
        listNum = ccSpcManager.EntrySpc(spcID);
        if (listNum != -1) {
            LoadSpcEquipment(spcID, listNum);
        }
        if (listNum == -1) {
            return 0;
        }
        ccGetChgatePosDirc(StartPos[listNum].pos, StartPos[listNum].dirc);
        angle = DEG2RAD(RAD2DEG(StartPos[listNum].dirc[2]) + inviteOffsetTbl[listNum]);
        StartPos[listNum].pos[0] += 150.0f * sinf(angle);
        StartPos[listNum].pos[1] -= 150.0f * cosf(angle);
        StartPos[listNum].pos[3] = 1.0f;
        StartPos[listNum].dirc[2] = DEG2RAD(RAD2DEG(StartPos[listNum].dirc[2]) + 0x8000);
        ccSpcManager.registry[listNum].partyFlag = 1;
        sw = ccSpcStart[spcID & 0xFFFF](listNum, 0);
        ccSpcManager.registry[listNum].charPtr = sw;
        if ((spcID & 0xFFFF) != 0) {
            ap = new ccAI(spcID & 0xFFFF);
            sw->ai = ap;
            sw->ai->bodyPtr = sw;
            sw->ai->SetLevelOld(sw->base->level);
            sw->ai->ChangeMode(1, 1);
            if (ccSpcManager.registry[sw->SpcListNum].bootParam & 4) {
                sw->ai->ManualMode();
            }
            ap->inviteFlag = 1;
            ap->actType = 0x5F;
            ap->arrivalChatCnt = -1;
        }
    }
    else {
        ccSpcManager.registry[listNum].partyFlag = 1;
        sw = static_cast<ccSpcChar*>(ccSpcGetCharPtr(listNum));
        if (sw != 0) {
            if (sw->partyFlag == -2) {
                sw->recallFlag = 1;
            }
            else if (sw->partyFlag == -1) {
                sw->recallFlag = 0;
                sw->partyFlag = 1;
            }
            else if (sw->partyFlag == 0) {
                sw->partyFlag = 1;
            }
        }
    }
    return sw;
}
#pragma pop

void disbandSpc(int spcID)
{
    int n = ccSpcManager.CheckSpc(spcID);
    ccSpcChar* pc;

    ccSpcManager.registry[n].partyFlag = 0;
    pc = ccSpcManager.registry[n].charPtr;
    if (pc) {
        if (pc->recallFlag) {
            pc->partyFlag = 6;
            pc->recallFlag = 0;
        }
        else {
            pc->partyFlag = 7;
        }
    }
}
void expulsionSpc(int listNum)
{
    int id = ccSpcManager.registry[listNum].id;
    int n = ccPartyManager.CheckMemberID(id);

    if (n != -1) {
        ccPartyManager.DelMember(n);
    }
}
void ccAddRequestFileListSpc()
{
    char tempName[20];
    EVENTAREA_INFO* info;
    int evn;
    int spcID;
    int i;

    for (i = 0; i < 5; i++) {
        spcID = ccSpcManager.registry[i].id;
        if (spcID != -1) {
            spcTempFileList.category = 9;
            spcTempFileList.name = ccGetCharParam((unsigned short)spcID)->base.ccsname;
            ccAddFileListOne(&spcTempFileList);
            ccAddRequestFileListEquip(spcID);
        }
    }
    if ((game->area == 1 || (worldman->GetFieldType() == 4 && game->dungeon == 0)) && game->areaPrev == 0) {
        info = worldman->GetEventAreaInfo();
        if (ccCheckGtHack()) {
            evn = game->field;
            switch (evn) {
        case 0x13:
            gateHackingOutID = 0;
            break;
        case 0x16:
            gateHackingOutID = 1;
            break;
        case 0x17:
            gateHackingOutID = 2;
            break;
        case 0x19:
            gateHackingOutID = 3;
            break;
        case 0x1B:
            gateHackingOutID = 4;
            break;
        case 0x10:
            gateHackingOutID = 5;
            break;
        case 0x2C:
            gateHackingOutID = 6;
            break;
        case 0x2D:
            gateHackingOutID = 7;
            break;
        case 0x2E:
            gateHackingOutID = 8;
            break;
        case 0x30:
            gateHackingOutID = 9;
            break;
        case 0x32:
            gateHackingOutID = 10;
            break;
        case 0x34:
            gateHackingOutID = 11;
            break;
        case 0x42:
            gateHackingOutID = 12;
            break;
        case 0x47:
            gateHackingOutID = 13;
            break;
        case 0x49:
            gateHackingOutID = 14;
            break;
        case 0x4A:
            gateHackingOutID = 15;
            break;
        case 0x4C:
            gateHackingOutID = 16;
            break;
        case 0x4D:
            gateHackingOutID = 17;
            break;
        case 0x5B:
            gateHackingOutID = 18;
            break;
            default:
                gateHackingOutID = -1;
                break;
            }
            if (gateHackingOutID != -1) {
                strcpy(tempName, "x");
                strcat(tempName, GateHackOutCcsName[gateHackingOutID]);
                strcat(tempName, ".ccs");
                GateHackOutFileList.name = tempName;
                ccAddFileListOne(&GateHackOutFileList);
            }
        }
    }
}
char* ccGateHackOutCcsName()
{
    return GateHackOutCcsName[gateHackingOutID];
}
void ccAddRequestFileListEquip(int spcID)
{
    int w = ccGetCharParam(spcID)->equipment.weapon;
    ccEquipmentParam* ep = ccGetJobWeaponParam(ccGetCharParam(spcID)->job, w);

    spcTempFileList.category = 7;
    if ((spcTempFileList.name = ep->ccsname) != 0) {
        ccAddFileListOne(&spcTempFileList);
    }
}
void ccMakeModelName(char* name, char* file, int cmd)
{
    ccMakeName("MDL_", name, file, cmd);
}
void ccMakeName(char* header, char* name, char* file, int cmd)
{
    strcpy(name, header);
    strcat(name, file);
    switch (cmd) {
    case 1:
        strcat(name, "r");
        break;
    case 2:
        strcat(name, "l");
        break;
    }
}
int ccSpcRegistryNum()
{
    return ccSpcManager.registryNum;
}
class ccLevelUpTbl {
public:
    /* 0x00 */ short maxHP;
    /* 0x02 */ short maxSP;
    /* 0x04 */ ccBattleAbility battleAbility;
    /* 0x14 */ ccAttribute attribute;
    /* 0x20 */ ccTolerance tolerance;
}; /* size 0x24 */

extern ccLevelUpTbl LevelUpParamTbl[];
void ccAddBattleAbility(ccBattleAbility*, ccBattleAbility*, int, int);
void ccAddAttribute(ccAttribute*, ccAttribute*, int, int);
void ccAddTolerance(ccTolerance*, ccTolerance*, int, int);

// Inferred helpers, as in common.cpp.
inline int CheckPartyMemberFlag(ccSaveData* data, int member)
{
    return data->partyMemberFlag & (1 << member);
}

inline int CheckPartyMemberExp(ccSaveData* data, int member)
{
    return data->partyMemberExp & (1 << member);
}

void ccSpcCheckLevelUp()
{
    int n;
    ccSpcParam* p;
    ccLevelUpTbl* tbl;
    ccCharParamElement* elm;

    if (game->area == 0) {
        return;
    }
    for (n = 1; n < 18; n++) {
        if (CheckPartyMemberFlag(saveData, n) && CheckPartyMemberExp(saveData, n) && checkPartyMenberNum(n) == -1) {
            p = &saveData->spcParam[n];
            tbl = &LevelUpParamTbl[p->base.id];
            elm = &p->elm;
            while (p->base.exp - 999 > 0) {
                p->base.exp -= 1000;
                p->base.level++;
                ccAddBattleAbility(&elm->battleAbility, &tbl->battleAbility, 999, 0);
                ccAddAttribute(&elm->attribute, &tbl->attribute, 999, 0);
                ccAddTolerance(&elm->tolerance, &tbl->tolerance, 999, 0);
                p->maxHP += tbl->maxHP;
                p->maxSP += tbl->maxSP;
                if (p->base.level >= 99) {
                    p->base.level = 99;
                    p->base.exp = 0;
                    break;
                }
            }
        }
    }
}
void ccSpcShoutOperationName()
{
    char str[48];

    if (game->area && getPartyMenberNum() > 1) {
        switch (game->inBattle) {
        case 0:
        case 2:
            spcOpnCnt = 60;
            break;
        case 1:
            if (!eventMng->puppetShow) {
                if (spcOpnCnt == 20) {
                    strcpy(str, ccKanjiStrSeparate(chatActionStr, 5));
                    strcat(str, ccKanjiStrSeparate(chatMenuStr, saveData->tactics + 1));
                    strcat(str, ccKanjiStrSeparate(chatActionStr, 6));
                    ccChat->OpenChat(getPartyMenberChar(0), str);
                }
                if (spcOpnCnt > 0) {
                    spcOpnCnt--;
                }
            }
            break;
        }
    }
    else {
        spcOpnCnt = 60;
    }
}
void ccSpcSetOperation()
{
    switch (saveData->tactics) {
    case 10:
        partyStrategy = 3;
        break;
    case 9:
        partyStrategy = 2;
        break;
    case 8:
        partyStrategy = 1;
        break;
    case 7:
    default:
        partyStrategy = 0;
        break;
    }
}
void ccSpcMessageOpenTrapBox()
{
    ccSpcChar* pc = (ccSpcChar*)plw.pw;
    int id = -1;

    if (pc->ai) {
        id = pc->ai->sysMsg.id;
    }
    ccAISysMsgSend(0x1000F, -1, id, 0xFFFF, 0, 30);
}
void ccSpcMessageOpenTreasureBox()
{
    ccSpcChar* pc = (ccSpcChar*)plw.pw;
    int id = -1;

    if (pc->ai) {
        id = pc->ai->sysMsg.id;
    }
    ccAISysMsgSend(0x10010, -1, id, 0xFFFF, 0, 30);
}
void ccSpcMessagePresentOtherFellow(ccChar* target)
{
    int i;
    int n;
    ccSpcChar* pc;
    int id;

    if (getPartyMenberNum() < 3) {
        return;
    }
    n = checkPartyMenberNum(target->base->id);
    if (n == -1) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if (i != 0 && i != n) {
            pc = (ccSpcChar*)getPartyMenberChar(i);
            id = -1;
            if (pc->ai) {
                id = pc->ai->sysMsg.id;
            }
            ccAISysMsgSendP(0x10011, -1, id, id, 0, 30, -1, target);
        }
    }
}
