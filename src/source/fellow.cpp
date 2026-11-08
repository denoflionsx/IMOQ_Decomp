#define CCCHAR_CHECK_LEVEL_UP
#define CCCHAR_ENEMY_PARAM
#define WORLD_MAN_TRANS_CENTER
#include "include_asm.h"
#include "math.h"
#include "stdlib.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
#include "source/mother.h"
#include "source/common.h"
#include "source/gamectrl.h"
#include "source/world_man.h"
#include "source/hit.h"
#include "source/event.h"
#include "source/effect.h"
#include "source/party.h"
#include "source/player.h"
#include "source/spcchar.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

class ccItemParam;

class ccAIParam {
public:
    /* 0x00 */ int job;
    /* 0x04 */ float cautionRange;
    /* 0x08 */ float territory;
    /* 0x0C */ float armsRange;
};

// Only the members this file uses.
class ccAI {
public:
    /* 0x00 bit 0 */ unsigned char manualSW : 1;
    /* 0x00 bit 1 */ unsigned char followSW : 1;
    /* 0x00 bit 2 */ unsigned char talkFlag : 1;
    /* 0x00 bit 3 */ unsigned char runFlag : 1;
    /* 0x00 bit 4 */ unsigned char remoteFlag : 1;
    /* 0x00 bit 5 */ unsigned char goBackFlag : 1;
    /* 0x00 bit 6 */ unsigned char inviteFlag : 1;
    /* 0x00 bit 7 */ unsigned char selfFlag : 1;
    /* 0x00 bit 8 */ int battleFlag : 2;
    /* 0x00 bit 10 */ int targetFlag : 2;
    /* 0x00 bit 12 */ int chatCmdFlag : 3;
    /* 0x01 bit 7 */ unsigned char firstTime : 1;
    /* 0x02 */ char unk_02[0x12]; // not reconstructed yet
    /* 0x14 */ ccAIParam* param;
    /* 0x18 */ char unk_18[0x68]; // not reconstructed yet
    /* 0x80 */ signed short arrivalChatCnt;
    /* 0x82 */ char unk_82[0x4]; // not reconstructed yet
    /* 0x86 */ signed short actType;
    /* 0x88 */ char unk_88[0x20]; // not reconstructed yet
    /* 0xA8 */ float distTg;
    /* 0xAC */ char unk_AC[0x6]; // not reconstructed yet
    /* 0xB2 */ signed short atkTargetCnt;

    int CheckSkillMask();
    int SelectAttackSkill(ccChar* tp);
    int UseItem(int iid, ccChar* tp);
    void Brains();
    void SysMsgWithdrawal();
    void ChatMessageAttack(ccChar* tp, int dmg, int sid);
};

extern ccFellow* nowFellowPtr;
extern int SelectAttackSkillResult;
extern ccSPC ccSpcManager;
extern int gateHackingOutID;

// Only the members this file uses; see spc.cpp.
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

extern STPOS StartPos[5];

typedef void (*ccNoteFunc)(ccAnmNote*);

// Inferred inline APIs; their names are ours.
inline void* GetChunk(ccStream* s, char* name)
{
    return s->GetChunkAdrsF(name, 0);
}

inline ccNoteFunc& NoteFunc(ccAnm* a)
{
    return a->funcNoteProcess;
}

inline void CopyVec(float* d, float* s)
{
    sceVu0CopyVector(d, s);
}

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

void ccSkillRequest(ccChar* cmnd, ccChar* target, int id);
void effLevelUp(ccChar* ch);
void ccEntryCmnd(ccChar* cmnd);
int ccCheckGtHackAnm();
int ccCheckGtHack();
void ccRestoreSpcCondition(ccChar* ch);
void ccSeSetParamSPC(unsigned int param, ccChar* ch);
void ccEffPawSmoke(ccChar* ch, float spd);
ccItemParam* ccGetItemParam(int i);
int ccSkillDamageValue(ccChar* ch, ccChar* tg, int sid);
int ccAISysMsgSendP(int name, short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, unsigned short time, int p,
                    void* data);
int ccSkillCostCheck(ccChar* ch, int sid);
int ccSkillRangeCheck(int sid, float range);
void fellowsAffectFunc(ccChar* ch);
void ccFellowCheckNote(ccAnmNote* note);

ccFellow::~ccFellow()
{
    int n;

    delete anm;
    delete clump;
    n = ccSpcManager.CheckSpc(base->id);
    if (n != -1) {
        ccSpcManager.registry[n].charPtr = 0;
    }
    n = ccPartyManager.CheckMemberID(base->id);
    if (n != -1) {
        ccPartyManager.memberChar[n] = 0;
    }
}

void ccFellow::Initialize(char** mtbl)
{
    EVENTAREA_INFO* info;

    partyFlag = ccSpcManager.registry[SpcListNum].partyFlag;
    id = ccSpcManager.registry[SpcListNum].id;
    if (partyFlag == 1) {
        ccRestoreSpcCondition(this);
    }
    speed = ((ccSpcParam*)personality)->velocity;
    followSW = 1;
    targetChar = 0;
    targetFlag = 0;
    dispWait = 0;
    atkDellay = (rand() >> 3) & 0x1F;
    if (!HP) {
        SP = 0;
        condition.dead = 4;
        ghostFlag = 1;
        cloak = 0.5f;
    }
    switch (condition.dead) {
    case 5:
        condition.dead = 0;
        ghostFlag = 0;
        break;
    case 2:
    case 3:
    case 4:
        condition.dead = 4;
        ghostFlag = 1;
        cloak = 0.5f;
        break;
    }
    skillID = 0;
    skillStatus = 0;
    *(u_long128*)diskOffset = 0;
    CopyVec(pos, StartPos[SpcListNum].pos);
    CopyVec(dirc, StartPos[SpcListNum].dirc);
    if (worldman->GetTransMode()) {
        worldman->GetTransCenter(diskOffset);
        sceVu0SubVector(diskOffset, pos, diskOffset);
        diskOffset[3] = 1.0f;
    }
    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = ((ccSpcParam*)personality)->base.width;
    bodyHit.height = ((ccSpcParam*)personality)->base.height / 2.0f;
    bodyHit.type = 6;
    bodyHit.mask2 = 0x40000001;
    bodyHit.HitDisable();
    ccsc = ccSpcManager.registry[SpcListNum].body;
    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall", 0));
    anm = new ccAnm;
    anm->ApplyClump(clump, ccsc);
    if (worldman->GetFieldType() == 4 && !game->dungeon) {
        goto town;
    }
    switch (game->area) {
    case 1:
    town:
        if (!game->areaPrev) {
            info = worldman->GetEventAreaInfo();
            if (ccCheckGtHack() && gateHackingOutID != -1 && volumeNum < 4) {
                dispSW = 0;
                dispWait = 0x41;
                SetActNum(2);
                if (!condition.dead) {
                    bodyHit.HitEnable();
                }
            }
            else {
                transferLag = rand() % 4 * 5;
                SetActNum(13);
            }
        }
        else if (game->areaPrev == 2) {
            SetActNum(2);
            if (!condition.dead) {
                bodyHit.HitEnable();
            }
        }
        else {
            SetActNum(2);
            if (!condition.dead) {
                bodyHit.HitEnable();
            }
        }
        break;
    case 0:
        transferLag = rand() % 4 * 5;
        SetActNum(13);
        break;
    case 2:
        if (worldman->warpFlag) {
            SetActNum(13);
        }
        else {
            SetActNum(2);
            if (!condition.dead) {
                bodyHit.HitEnable();
            }
        }
        break;
    default:
        SetActNum(2);
        if (!condition.dead) {
            bodyHit.HitEnable();
        }
        break;
    }
    motionTbl = mtbl;
    anm->SetAnm((ccAnmChunk*)GetChunk(ccsc, motionTbl[actNum]), 0);
    NoteFunc(anm) = ccFellowCheckNote;
    objHandL = (ccObj*)clump->GetObjAdrsF("OBJ_t0 l hand", 0, 0);
    if (((ccSpcParam*)personality)->job == 4) {
        objHandR = (ccObj*)clump->GetObjAdrsF("OBJ_weaponr", 0, 0);
    }
    else {
        objHandR = (ccObj*)clump->GetObjAdrsF("OBJ_t0 r hand", 0, 0);
    }
    EquipWeapon();
    if (dispSW && !(CheckBootStatus() & 4)) {
        ccEntryCmnd(this);
    }
    if (CheckBootStatus() & 4) {
        ccCheckGtHack();
    }
    affectFunc = fellowsAffectFunc;
    SetBootStatus(CheckBootStatus());
    if (actNum != 2) {
        restraintSW = 1;
    }
}

void ccFellow::Main()
{
    float dc[4];
    int p;

    nowFellowPtr = this;
    switch (weaponChangeSW) {
    case 1:
        EquipWeapon();
        weaponChangeSW = -1;
        break;
    case -1:
        DeleteWeaponCCS();
        weaponChangeSW = 0;
        break;
    }
    // FAKEMATCH: the redundant noDeathFlag cast keeps retail's byte mask.
    if (base->id == 8 && eventMng->puppetShow == 1 && CheckControlMode() == 1 && (unsigned char)noDeathFlag == 1) {
        p = -1;
    }
    else {
        p = condition.dead;
    }
    CalcReal(p);
    if (CheckLevelUp() && actNum != 14) {
        effLevelUp(this);
    }
    ccTransPosW2P(posP, pos);
    ccTransPosP2W(pos, posP);
    ZERO_VECTOR(movePos);
    if (!ai->manualSW && worldman->GetTransMode()) {
        worldman->GetTransCenter(dc);
        ccTransPosW2P(dc, dc);
        sceVu0AddVector(posP, dc, diskOffset);
        posP[3] = 1.0f;
        ccTransPosP2W(pos, posP);
    }
    if (condition.dead == 2 && cnt-- < 0) {
        cnt = 0;
        anmFlag = 1;
        SetActNum(10);
        SetActNumOld(10);
        condition.dead = 3;
        effOpenBox(pos);
        effOpenBox(pos);
    }
    if (recallFlag && partyFlag < 0 && actNum == 14) {
        recallFlag = 0;
        partyFlag = 1;
        SetActNum(13);
        ccAI* a = ai;

        a->inviteFlag = 1;
        a->actType = 0x5F;
        a->arrivalChatCnt = -1;
    }
    if (partyFlag == -2 && actNum == 14) {
        ai->SysMsgWithdrawal();
        ccDeleteCmnd(this);
        bodyHit.~ccCharHit();
        exitFlag = 1;
        return;
    }
    if (ai && !ccCheckGtHackAnm()) {
        ai->Brains();
    }
    if (condition.hold || condition.sleep || condition.paralysis) {
        moveFlag = 0;
        nowSpeed = 0.0f;
    }
    else {
        Move();
    }
    HitCheck(movePos);
    pos[0] += movePos[0];
    pos[1] += movePos[1];
    pos[2] = ccLandHitCheck(pos, 0x20000001);
    hitAttribute = checkHitResultAttlibute();
    ccTransPosW2P(posP, pos);
    ccTransPosP2W(pos, posP);
    Action();
    anm->NoteProcess();
    anm->SetMatrix_PosRotZYX(pos, dirc);
    setTransparency = transparency = cloak;
    if (dispSW) {
        if (Draw()) {
            if ((condition.dead == 0 || (ghostFlag == 1 && condition.dead == 4)) && actNum != 12 && actNum != 13 && actNum != 14) {
                ArmsEffect();
            }
            else {
                ClearArmsEffect();
            }
        }
        else {
            ClearArmsEffect();
        }
    }
    if (dispWait && --dispWait <= 0) {
        dispWait = 0;
        dispSW = 1;
        ccEntryCmnd(this);
    }
    if (!ai->manualSW && worldman->GetTransMode()) {
        worldman->GetTransCenter(diskOffset);
        sceVu0SubVector(diskOffset, pos, diskOffset);
        diskOffset[3] = 1.0f;
    }
    condition.hold = 0;
    Privately();
    if (moveFlag) {
        stopCnt = 0;
    }
    else if (stopCnt < 0x7FFF) {
        stopCnt++;
    }
    cycle++;
}

void ccFellow::Privately()
{
}

void ccFellow::Move()
{
    float spd;
    float d;
    float rate;

    ccTransPosW2P(posP, pos);
    if (condition.dead == 2 || condition.dead == 3) {
        return;
    }
    if (moveFlag) {
        if (skillStatus & 2) {
            ccSkillRequest(this, 0, 0);
        }
        rate = 1.0f;
    }
    else {
        rate = 0.0f;
    }
    d = dirc[2];
    if (runFlag == 0) {
        spd = 3.0f;
    }
    else {
        spd = speed;
    }
    movePos[0] = rate * speedRate * (condition.speedValue * spd * sinf(d));
    movePos[1] = rate * speedRate * (condition.speedValue * -spd * cosf(d));
    nowSpeed = condition.speedValue * spd * (rate * speedRate);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/fellow", Influence__8ccFellowFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fellow", Action__8ccFellowFv);
// Handles animation notes: 0x8005 lands the attack, 1 and 2 are footsteps.
void ccFellow::CheckNote(ccAnmNote* note)
{
    bool hit;
    float d;
    int dmg;

    switch (note->event) {
    case 0x8001:
    case 0x8002:
    case 0x8003:
    case 0x8004:
        break;
    case 0x8005:
        if (ccCheckTarget(targetChar) && !targetChar->condition.dead && targetChar->HP) {
            ccAI* a;

            d = DistanceToTarget(targetChar);
            a = ai;
            if (-1.0f == d) {
                hit = a->distTg <= a->param->armsRange;
            }
            else {
                hit = d <= a->param->armsRange;
            }
            if (hit) {
                dmg = CalcBattleDamage(targetChar, skillID, 1.0f, -1);
                targetChar->EntryAffect(this, 1, dmg, skillID, 0);
                if (ai && (targetChar->base->type & 0xE0)) {
                    ai->ChatMessageAttack(targetChar, dmg, skillID);
                }
            }
            else {
                targetChar->EntryAffect(this, 1, -1, skillID, 0);
            }
        }
        break;
    case 1:
    case 2:
        if (dispSW) {
            ccSeSetParamSPC(note->param, this);
        }
        if (actNum == 5) {
            ccEffPawSmoke(this, speed);
        }
        break;
    case 3:
        break;
    }
}

void fellowsAffectFunc(ccChar* ch)
{
    ((ccFellow*)ch)->Influence();
}

void ccFellowCheckNote(ccAnmNote* note)
{
    nowFellowPtr->CheckNote(note);
}

int ccFellow::UseSkill(int sid, ccChar* tp)
{
    ccCondition* con;

    con = &condition;
    if (con->sleep || con->paralysis || con->charm || con->confusion) {
        return 0;
    }
    if (!CheckAction(6)) {
        return 0;
    }
    targetChar = tp;
    distTg = DistanceToTarget(targetChar);
    if (!ccSkillCostCheck(this, sid)) {
        return -1;
    }
    if (!ccSkillRangeCheck(sid, distTg)) {
        return -1;
    }
    ccSkillRequest(this, targetChar, sid);
    return 1;
}

// Attacks tp with a normal attack, a skill, or an item chosen by the AI.
int ccFellow::Attack(ccChar* tp, int)
{
    int sid;
    int item;
    float d;
    bool hit;

    sid = 1;
    item = 0;
    if (skillID > 1) {
        return 1;
    }
    if ((ai->firstTime || !(cycle % 180)) && !condition.confusion && !condition.charm && (CheckAction(6) || CheckAction(7))
        && (ai->CheckSkillMask() & 3)) {
        sid = ai->SelectAttackSkill(tp);
        if (sid < 0) {
            sid = 1;
        }
        else {
            if (sid == 2) {
                item = 1;
            }
            sid = SelectAttackSkillResult;
        }
    }
    targetChar = tp;
    d = DistanceToTarget(targetChar);
    if (sid == 1) {
        if (!CheckAction(3)) {
            return 0;
        }
        if (skillID == 1) {
            if (tp->condition.dead == 1) {
                ccSkillRequest(this, targetChar, 0);
            }
            return 1;
        }
        if (tp->condition.dead == 1) {
            return 0;
        }
        if (moveFlag) {
            if (!(d - nowSpeed < 30.0f)) {
                return -1;
            }
        }
        else {
            ccAI* a = ai;

            if (-1.0f == d) {
                hit = a->distTg <= a->param->armsRange;
            }
            else {
                hit = d <= a->param->armsRange;
            }
            if (hit == 0) {
                return -1;
            }
        }
    }
    else if (item) {
        if (!CheckAction(7)) {
            return 0;
        }
        if (!ccSkillRangeCheck(ccGetItemParam(sid)->skillID, d)) {
            return -1;
        }
        if (tp->condition.dead == 1) {
            return 0;
        }
        if (ai->UseItem(sid, tp) == 1 && ai->firstTime) {
            ai->firstTime = 0;
        }
        goto counted;
    }
    else {
        if (!CheckAction(6)) {
            return 0;
        }
        if (!ccSkillRangeCheck(sid, d)) {
            return -1;
        }
        if (tp->condition.dead == 1) {
            return 0;
        }
        if (ai->firstTime) {
            ai->firstTime = 0;
        }
    }
    ccSkillRequest(this, targetChar, sid);
counted:
    ai->atkTargetCnt++;
    if (item) {
        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, ccGetItemParam(sid)->skillID), targetChar);
    }
    else if (sid != 1) {
        ccChar* tg = targetChar;

        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, tg, sid), tg);
    }
    return 1;
}

void ccFellow::Brains()
{
}

