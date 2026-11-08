#include "include_asm.h"
#include "math.h"
#include "source/party.h"
#include "source/player.h"
#include "source/spcchar.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

extern ccFellow* nowFellowPtr;
extern ccSPC ccSpcManager;

void ccSkillRequest(ccChar* cmnd, ccChar* target, int id);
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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fellow", CheckNote__8ccFellowFP9ccAnmNote);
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

