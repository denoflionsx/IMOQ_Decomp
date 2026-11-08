#include "include_asm.h"
#include "math.h"
#include "source/gamectrl.h"
#include "source/party.h"
#include "source/player.h"
#include "source/spcchar.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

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
    /* 0x00 */ char unk_00[0x14]; // not reconstructed yet
    /* 0x14 */ ccAIParam* param;
    /* 0x18 */ char unk_18[0x90]; // not reconstructed yet
    /* 0xA8 */ float distTg;

    void ChatMessageAttack(ccChar* tp, int dmg, int sid);
};

extern ccFellow* nowFellowPtr;
extern ccSPC ccSpcManager;

void ccSkillRequest(ccChar* cmnd, ccChar* target, int id);
void ccSeSetParamSPC(unsigned int param, ccChar* ch);
void ccEffPawSmoke(ccChar* ch, float spd);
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

INCLUDE_ASM("asm/gcmn/nonmatchings/source/fellow", Attack__8ccFellowFP6ccChari);
void ccFellow::Brains()
{
}

