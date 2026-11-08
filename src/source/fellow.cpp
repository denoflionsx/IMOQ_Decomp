#include "include_asm.h"
#include "math.h"
#include "source/common.h"
#include "source/gamectrl.h"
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
    /* 0x18 */ char unk_18[0x90]; // not reconstructed yet
    /* 0xA8 */ float distTg;
    /* 0xAC */ char unk_AC[0x6]; // not reconstructed yet
    /* 0xB2 */ signed short atkTargetCnt;

    int CheckSkillMask();
    int SelectAttackSkill(ccChar* tp);
    int UseItem(int iid, ccChar* tp);
    void ChatMessageAttack(ccChar* tp, int dmg, int sid);
};

extern ccFellow* nowFellowPtr;
extern int SelectAttackSkillResult;
extern ccSPC ccSpcManager;

void ccSkillRequest(ccChar* cmnd, ccChar* target, int id);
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

INCLUDE_ASM("asm/gcmn/nonmatchings/source/fellow", Initialize__8ccFellowFPPc);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fellow", Main__8ccFellowFv);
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

