#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow.cpp"
#include "source/fellow.h"

#include "source/menu.h"
#include "source/mother.h"
#include "source/common.h"
#include "source/gamectrl.h"
#include "source/calc.h"
#include "source/skillparam.h"
#include "source/world_man.h"
#include "source/hit.h"
#include "source/event.h"
#include "source/effect.h"
#include "source/party.h"
#include "source/player.h"
#include "source/spc.h"
#include "source/evmng.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/personal.h"
#include "source/vector.h"

#include "system/libccs.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

// Outbreak loads status durations from 8-byte-aligned read-only objects.
static const short curseTime[1] __attribute__((aligned(8))) = { 5400 };
static const short sleepTime[1] __attribute__((aligned(8))) = { 450 };
static const short confusionTime[1] __attribute__((aligned(8))) = { 300 };
static const short charmTime[1] __attribute__((aligned(8))) = { 300 };
static const short poisonTime[1] __attribute__((aligned(8))) = { 5400 };
static const short paralysisTime[1] __attribute__((aligned(8))) = { 450 };
static const short speedTime[1] __attribute__((aligned(8))) = { 900 };


#include "math.h"
#include "stdlib.h"
#include "include_asm.h"

ccFellow* nowFellowPtr;

// Partial; see spc.cpp

typedef void (*ccNoteFunc)(ccAnmNote*);

// FAKEMATCH
static double DroppedDouble(double a, double b)
{
    return a + b;
}

inline ccNoteFunc& NoteFunc(ccAnm* a)
{
    return a->funcNoteProcess;
}

inline void CopyVec(float* d, float* s)
{
    sceVu0CopyVector(d, s);
}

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

    ZeroVector(diskOffset);

    CopyVec(pos, StartPos[SpcListNum].pos);
    CopyVec(dirc, StartPos[SpcListNum].dirc);

    if (worldman->GetTransMode()) {
        worldman->GetTransCenter(diskOffset);
        sceVu0SubVector(diskOffset, pos, diskOffset);
        diskOffset[3] = 1.0f;
    }

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = ((ccSpcParam*)personality)->base.width;
    bodyHit.height = ((ccSpcParam*)personality)->base.height / 1.66f;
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

            if (ccCheckGtHack() && gateHackingOutID != -1) {
                dispSW = 0;

                dispWait = 0x41;

                SetActNum(2);

                EnableLivingBodyHit(this);
            }
            else {
                transferLag = rand() % 4 * 5;

                SetActNum(13);
            }
        }
        else if (game->areaPrev == 2) {
            SetActNum(2);

            EnableLivingBodyHit(this);
        }
        else {
            SetActNum(2);

            EnableLivingBodyHit(this);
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

            EnableLivingBodyHit(this);
        }
        break;
    default:

        SetActNum(2);

        EnableLivingBodyHit(this);
        break;
    }

    motionTbl = mtbl;
    {
        char* name = motionTbl[actNum];
        anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(name, 0), 0);
    }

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
    int p;
    sceVu0FVECTOR dc;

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
        ai->Invite();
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

void ccFellow::Move()
{
    float ff;
    float sp;
    float pow;

    ccTransPosW2P(posP, pos);

    if (condition.dead == 2 || condition.dead == 3) {
        return;
    }

    if (moveFlag) {
        if (skillStatus & 2) {
            ccSkillRequest(this, 0, 0);
        }

        pow = 1.0f;
    }
    else {
        pow = 0.0f;
    }

    ff = dirc[2];
    if (runFlag == 0) {
        sp = 3.0f;
    }
    else {
        sp = speed;
    }

    movePos[0] = pow * speedRate * (condition.speedValue * sp * sinf(ff));
    movePos[1] = pow * speedRate * (condition.speedValue * -sp * cosf(ff));

    nowSpeed = condition.speedValue * sp * (pow * speedRate);
}

static inline short Param1Of(ccChar* character)
{
    return character->affectParam[1];
}

void ccFellow::Influence()
{
    ccCondition* cd;
    signed short p0;
    signed short hp;
    signed short sp;

    hp = GetHP();
    sp = GetSP();
    cd = GetCondition();
    p0 = GetAffectParam(0);
    switch (affectType) {
    case 1:
    case 3:
        ccEntryFlyFontNew(2, p0, pos, this);
        if (p0 == -1) {
            break;
        }

        ccHitMarkDisp(this, GetAffectPerson());
        hp -= p0;
        if (hp < 0) { hp = 0;
        }

        ai->RecordDamage(p0);
        if (condition.dead) {
            break;
        }

        if (partyFlag && ccMenu) {
            ccMenu->SetPanelBure(checkPartyMenberNum(base->id), 10);
        }

        if (affectType == 1 && !targetFlag) {
            targetFlag = 1;
            followSW = 0;
            targetChar = affectPerson;
        }

        if (hp > 0 && affectType != 1) {
            break;
        }

        if (ccSkillCheck(this) == 1) {
            ccSkillRequest(this, 0, 0);
        }

        if (hp > 0 || (hp == 0 && base->exp > 999)) {
react:
            if (actNum < 7 && affectType == 1) {
                SetActNum(static_cast<short>(7 + ((rand() >> 3) & 1)));
                pauseSW = 1;
                stopFlag = 1;
                moveFlag = 0;
                trajectorySW = 0;
            }

            if (ai && (affectPerson->base->type & 0xE0)) {
                ai->ChatMessageDamage(p0);
            }
            break;
        }

        if (noDeathFlag) {
            goto react;
        }

        SetActNum(9);
        pauseSW = 1;
        stopFlag = 1;
        moveFlag = 0;
        skillStatus = 0;
        skillID = 0;
        restraintSW = 0;
        attack = 0;
        trajectorySW = 0;
        armsEffectSW = 0;
        cd->dead = 2;
        cnt = 90;
        bodyHit.HitDisable();
        ClearCondition((ccSpcParam*)personality);
        sp = 0;
        ClearConditionEffect();
        ai->ChatMessageResurrectPlz();
        ccAISysMsgSendP(0x1000C, -1, CheckSysMsgID(), 0xFFFF, 0, 30, -1, this);
        break;
    case 2:
    case 4:
        ccEntryFlyFontNew(3, p0, pos, this);
        if (p0 == -1) {
            break;
        }

        ccHitMarkDisp(this, GetAffectPerson());
        if (condition.dead) {
            break;
        }

        sp -= p0;
        if (sp < 0) { sp = 0;
        }
        break;
    case 7:
    case 9:
        if (condition.dead) { p0 = -1;
        }

        ccEntryFlyFontNew(20, p0, pos, this);
        if (p0 == -1) {
            break;
        }

        hp += p0;
        if (hp > GetMaxHP()) { hp = GetMaxHP();
        }

        if (affectPerson->base->id != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, hp);
        }
        break;
    case 8:
    case 10:
        if (condition.dead) { p0 = -1;
        }

        ccEntryFlyFontNew(5, p0, pos, this);
        if (p0 == -1) {
            break;
        }

        sp += p0;
        if (sp > this->GetMaxSP()) { sp = maxSP;
        }
        break;
    case 20:
        if (condition.dead == 0 || condition.dead == 5) {
            break;
        }

        if (actNum == 9 || actNum == 10) {
            SetActNum(2);
        }

        skillID = 0;
        skillStatus = 0;
        cd->dead = 5;
        bodyHit.HitEnable();
        cnt = 0;
        cloak = 0.0f;
        if (ccCheckTarget(affectPerson) && affectPerson->base->id != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, 0);
        }

        ccAISysMsgDeleteDelay(0x1000D, CheckSysMsgID(), CheckSysMsgID());
        break;
    case 16:
    case 17:
        if (ccCheckTarget(affectPerson) && affectPerson->base->id != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, 0);
        }
        break;
    case 18:
        if (ccCheckTarget(affectPerson) && affectPerson->base->id != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, Param1Of(this));
        }
        break;
    case 14:
        ai->Greeting(GetAffectPerson(), 0);
        break;
    case 15:
        ai->Greeting(GetAffectPerson(), 1);
        break;
    case 13:
        effAfterDrain(this, 0);
        effDrainCtrl(affectPerson, this, 0, 5, 3);
        effDrainCtrl(affectPerson, this, 1, 5, 3);
        cd->poison = poisonTime[0];
        cd->paralysis = paralysisTime[0];
        conditionNum = 1;
        cd->sleep = sleepTime[0];
        cd->confusion = confusionTime[0];
        cd->charm = charmTime[0];
        cd->speed = speedTime[0];
        cd->speedValue = 0.5f;
        cd->curse = curseTime[0];
        if (hp > GetMaxHP() / 2) {
            hp = GetMaxHP() / 2;
        }

        if (sp > this->GetMaxSP() / 2) {
            sp = this->GetMaxSP() / 2;
        }

        if (ccCheckTarget(affectPerson) && affectPerson->base->id != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, Param1Of(this));
        }
        break;
    case 0:
        ai->InterruptTalk();
        break;
    }

    if (noDeathFlag) {
        if (hp > HP) { HP = hp;
        }

        if (sp > SP) { SP = sp;
        }
    }
    else {
        HP = hp;
        SP = sp;
    }
}


// Outbreak: retail has no out-of-line copy, and Action no longer calls it.
inline void ccFellow::SetTargetDirc()
{
    sceVu0FVECTOR tpos;

    if (ccCheckTarget(targetChar) && targetChar != this) {
        sceVu0CopyVector(tpos, targetChar->posP);
        dirc[2] = atan2f(tpos[0] - posP[0], -(tpos[1] - posP[1]));
        if (ai->manualSW == 1) {
            ai->SetDircZ(RAD2DEG(dirc[2]));
        }
    }
}

// Skill and attack phases, idle reactions, death fades, animation
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fellow", Action__8ccFellowFv);
#line 1088

// 0x8005 lands the attack; 1 and 2 are footsteps
void ccFellow::CheckNote(ccAnmNote* note)
{
    int dmg;

    switch (note->event) {
    case 0x8001:
    case 0x8002:
    case 0x8003:
    case 0x8004:
        break;
    case 0x8005:
        if (ccCheckTarget(targetChar) && !targetChar->condition.dead && targetChar->HP) {
            if (ai->CheckArmsRange(DistanceToTarget(targetChar))) {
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

void fellowsAffectFunc(ccChar* p)
{
    ccFellow* fw = (ccFellow*)p;

    fw->Influence();
}

void ccFellowCheckNote(ccAnmNote* note)
{
    nowFellowPtr->CheckNote(note);
}

int ccFellow::UseSkill(int sid, ccChar* tp)
{
    ccCondition* cp;

    cp = GetCondition();

    if (cp->sleep || cp->paralysis || cp->charm || cp->confusion) {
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

// Normal attack, or an AI-chosen skill or item
int ccFellow::Attack(ccChar* tp, int strategy)
{
    int n;
    int a;
    int result;
    int itemUse;
    float dist;

    result = 1;
    itemUse = 0;
    if (skillID > 1) {
        return 1;
    }

    if ((ai->firstTime || !(strategy == 6 ? cycle % 120 : cycle % 180)) && !condition.confusion && !condition.charm && (CheckAction(6) || CheckAction(7))
        && (ai->CheckSkillMask() & 3)) {
        result = ai->SelectAttackSkill(tp);
        if (result < 0) {
            result = 1;
        }
        else {
            if (result == 2) {
                itemUse = 1;
            }

            result = SelectAttackSkillResult;
        }
    }

    targetChar = tp;
    dist = DistanceToTarget(targetChar);
    if (result == 1) {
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
            if (!(dist - nowSpeed < 30.0f)) {
                return -1;
            }
        }
        else {
            a = ai->CheckArmsRange(dist);
            if (a == 0) {
                return -1;
            }
        }
    }
    else if (itemUse) {
        if (!CheckAction(7)) {
            return 0;
        }

        if (!ccSkillRangeCheck(ccGetItemParam(result)->skillID, dist)) {
            return -1;
        }

        if (tp->condition.dead == 1) {
            return 0;
        }

        n = ai->UseItem(result, tp);
        if (n == 1 && ai->firstTime) {
            ai->firstTime = 0;
        }

        goto counted;
    }
    else {
        if (!CheckAction(6)) {
            return 0;
        }

        if (!ccSkillRangeCheck(result, dist)) {
            return -1;
        }

        if (tp->condition.dead == 1) {
            return 0;
        }

        if (ai->firstTime) {
            ai->firstTime = 0;
        }
    }

    ccSkillRequest(this, targetChar, result);
counted:
    ai->atkTargetCnt++;
    if (itemUse) {
        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, ccGetItemParam(result)->skillID), targetChar);
    }
    else if (result != 1) {
        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, result), targetChar);
    }

    return 1;
}
