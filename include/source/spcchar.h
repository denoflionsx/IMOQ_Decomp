#ifndef SPCCHAR_H
#define SPCCHAR_H

#include "source/constants.h"
#include "imoq/pool.h"
#include "libvu0.h"
#include "source/common.h"
#include "source/lattice.h"
#include "source/personal.h"

class ccAnmNote;
class ccDummyPosRotChunk;
class ccModel;
class ccObj;
class ccStream;
class ccTscb;

class ccSpcChar : public ccChar {
public:
    /* 0xD8 bit 0 */ unsigned char pauseSW : 1;
    /* 0xD8 bit 1 */ unsigned char dispSW : 1;
    /* 0xD8 bit 2 */ unsigned char restraintSW : 1;
    /* 0xD8 bit 3 */ unsigned char moveFlag : 1;
    /* 0xD8 bit 4 */ unsigned char stopFlag : 1;
    /* 0xD8 bit 5 */ unsigned char runFlag : 1;
    /* 0xD8 bit 6 */ unsigned char ghostFlag : 1;
    /* 0xD8 bit 7 */ unsigned char noDeathFlag : 1;
    /* 0xD8 bit 8 */ int weaponChangeSW : 2;
    /* 0xD9 bit 2 */ unsigned char exitFlag : 1;
    /* 0xD9 bit 3 */ unsigned char trajectorySW : 1;
    /* 0xD9 bit 4 */ unsigned char recallFlag : 1;
    /* 0xD9 bit 5 */ unsigned char lostHeadFlag : 1;
    /* 0xD8 bit 14 */ int partyFlag : 3;
    /* 0xDC */ int armsEffectSW;
    /* 0xE0 */ int SpcListNum;
    /* 0xE4 */ signed short status;
    /* 0xE6 */ signed short actNum;
    /* 0xE8 */ signed short actNumOld;
    /* 0xEA */ signed short atkAnmCnt;
    /* 0xEC */ signed short anmFlag;
    /* 0xEE */ signed short deathCnt;
    /* 0xF0 */ signed short actCnt;
    /* 0xF2 */ signed short reactCnt;
    /* 0xF4 */ signed short stopCnt;
    /* 0xF6 */ signed short attack;
    /* 0x0F8 */ signed short transferLag;
    /* 0x0FC */ float speed;
    /* 0x100 */ float speedRate;
    /* 0x104 */ float nowSpeed;
    /* 0x108 */ float cloak;
    /* 0x10C */ int cnt;
    /* 0x110 */ int id;
    /* 0x114 */ int cycle;
    /* 0x118 */ int consecutiveCnt;
    /* 0x11C */ int walkRunCnt;
    /* 0x120 */ ccAI* ai;
    /* 0x124 */ ccObj* objHandL;
    /* 0x128 */ ccObj* objHandR;
    /* 0x12C */ ccStream* ccsWeapon;
    /* 0x130 */ ccModel* modelWeaponL;
    /* 0x134 */ ccModel* modelWeaponR;
    /* 0x138 */ ccDummyPosRotChunk* weaponPos[4];
    /* 0x148 */ ccLattice* weaponEffL;
    /* 0x14C */ ccLattice* weaponEffR;
    /* 0x150 */ sceVu0FVECTOR weaponEffPos[4];
    /* 0x190 */ ccCharHit bodyHit;
    /* 0x1E0 */ ccTscb* tptr;

    ccSpcChar();
    virtual ~ccSpcChar();
    void SetActNum(int n);
    void SetActNumOld(int n);
    void EquipWeapon();
    void DeleteWeaponCCS();
    void ArmsEffect();
    void ClearArmsEffect();
    void SetArmsEffectColor(int sid);
    void _SetArmsEffectColor(int c);
    void StartArmsEffect(int sid);
    float DistanceToTarget(ccChar* tt);
    int CheckBootStatus();
    void SetBootStatus(int cmd);
    void RequestChatCmd(int cmd, ccChar* tp, int sid);
    void TransferIn();
    void TransferOut();
    void ManualModeAI(int ev);
    void ConditionAdjustment();
    int HitCheck(float* movePos);
    int CheckSpRegeneSpeed();
    int CheckChangeEquip();
    void ChangeEquipReport(int stat);
    int CheckSysMsgID();
    int CheckControlMode();
    virtual int CheckAction(int actType);
    void Brains();
    void Move();
    void Privately();
    void Main();
    int Attack(ccChar* tp, int);
    void Influence();
    void CheckNote(ccAnmNote* note);
    int UseSkill(int sid, ccChar* tp);
}; /* size 0x1F0 */
static_assert(sizeof(ccSpcChar) == 0x1f0);

class ccSPCRegistry {
public:
    /* 0x00 */ int id; // Unsigned 16-bit character ID; -1 when unused
    /* 0x04 */ int partyFlag;
    /* 0x08 */ int bootParam;
    /* 0x0C */ signed short reserveWeapon;
    /* 0x0E */ signed short oldWeapon;
    /* 0x10 */ ccEquipment equip;
    /* 0x1C */ ccSpcChar* charPtr;
    /* 0x20 */ ccStream* body;
    /* 0x24 */ ccStream* weapon;
    /* 0x28 */ ccStream* weaponNew;
    ccSpcChar* GetCharPtr()
    {
        return charPtr;
    }
}; /* size 0x2c */
static_assert(sizeof(ccSPCRegistry) == 0x2c);

class ccSPC {
public:
    // Loaded characters; slots never move and new blocks are added when all are taken
    imoq::BlockPool<ccSPCRegistry> registry{ imoq::kSpcRegistryMax };
    /* 0x10 */ int registryNum;

    // Initialise runs at game start, after the heap is up
    ccSPC() = default;

    ~ccSPC();
    void Initialise();
    int CheckSpc(int spcID);
    int EntrySpc(int spcID);
    int AddSpc(int spcID);
    void DelSpc(int listNum);
    ccStream* AddBodyCcs(int spcID);
    void DelBodyCcs(int spcID);
    void DelWeaponCcs(int listNum, int weaponID);
    void ChangeEquip(int category, int listNum, int newEquipID);
    void ChangeHelmet(int listNum, int newHelmetID);
    void ChangeArmor(int listNum, int newArmorID);
    void ChangeGlove(int listNum, int newGloveID);
    void ChangeBoots(int listNum, int newBootsID);
    void ChangeWeapon(int listNum, int newWeaponID);
    void ChangeWeaponOldNewCcs(int listNum);
    void ClearReserveWeapon(int listNum);
    void SetParty();
    void Reboot();
    void DeleteNoPartyMember();
    void Wakeup(int p);
    void Sleep(int p);
    ccSpcChar* GetCharPtr(int n)
    {
        return registry[n].charPtr;
    }

    int GetSpcID(int n)
    {
        return registry[n].id;
    }
}; /* size 0x14 */

extern ccSPC ccSpcManager;

ccSpcParam* ccGetCharParam(int i);
void expulsionSpc(int listNum);

inline void EnableLivingBodyHit(ccSpcChar* character)
{
    if (!character->condition.dead) {
        character->bodyHit.HitEnable();
    }
}

#endif
