#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow.cpp"
#include "source/fellow.h"
#include "source/timing.h"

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

#ifndef VERSION_JP
#include "source/condition_time.inc"
#endif

#include "math.h"
#include "stdlib.h"

ccFellow* nowFellowPtr;

// Partial; see spc.cpp

typedef void (*ccNoteFunc)(ccAnmNote*);

#ifdef VERSION_US
#pragma stale_helper_args(a0, a1)
#endif

inline ccNoteFunc& NoteFunc(ccAnm* a)
{
    return a->funcNoteProcess;
}

inline void CopyVec(float* d, float* s)
{
    sceVu0CopyVector(d, s);
}

#ifdef VERSION_JP
ccFellow::~ccFellow()
{
    delete anm;
    delete clump;
}
#else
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
#endif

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

#ifndef VERSION_JP
    if (!HP) {
        SP = 0;
        condition.dead = 4;
        ghostFlag = 1;
        cloak = 0.5f;
    }
#endif

    switch (condition.dead) {
    case 5:

        condition.dead = 0;
        ghostFlag = 0;
        break;
    case 2:
    case 3:
#ifndef VERSION_JP
    case 4:
#endif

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
#ifdef VERSION_JP
    bodyHit.height = ((ccSpcParam*)personality)->base.height / 2.0f;
    bodyHit.type = 2;
#elif defined(VERSION_US)
    bodyHit.height = ((ccSpcParam*)personality)->base.height / 2.0f;
    bodyHit.type = 6;
#else
    bodyHit.height = ((ccSpcParam*)personality)->base.height / 1.66f;
    bodyHit.type = 6;
#endif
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

#ifdef VERSION_JP
            if (ccCheckGtHack() && volumeNum < 3) {
                dispSW = 0;

                dispWait = 0x41;

                SetActNum(2);
            }
#elif defined(VERSION_US)
            if (ccCheckGtHack() && gateHackingOutID != -1 && volumeNum < 4) {
                dispSW = 0;

                dispWait = 0x41;

                SetActNum(2);

                EnableLivingBodyHit(this);
            }
#else
            if (ccCheckGtHack() && gateHackingOutID != -1) {
                dispSW = 0;

                dispWait = 0x41;

                SetActNum(2);

                EnableLivingBodyHit(this);
            }
#endif
            else {
                transferLag = rand() % 4 * 5;

                SetActNum(13);
            }
        }
        else if (game->areaPrev == 2) {
            SetActNum(2);

#ifndef VERSION_JP
            EnableLivingBodyHit(this);
#endif
        }
        else {
            SetActNum(2);

#ifndef VERSION_JP
            EnableLivingBodyHit(this);
#endif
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

#ifndef VERSION_JP
            EnableLivingBodyHit(this);
#endif
        }
        break;
    default:

        SetActNum(2);

#ifndef VERSION_JP
        EnableLivingBodyHit(this);
#endif
        break;
    }

    motionTbl = mtbl;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    {
        char* name = motionTbl[actNum];
        anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(name, 0), 0);
    }
#else
    anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(motionTbl[actNum], 0), 0);
#endif

    NoteFunc(anm) = ccFellowCheckNote;

    objHandL = (ccObj*)clump->GetObjAdrsF("OBJ_t0 l hand", 0, 0);

#ifdef VERSION_JP
    objHandR = (ccObj*)clump->GetObjAdrsF("OBJ_t0 r hand", 0, 0);
#else
    if (((ccSpcParam*)personality)->job == 4) {
        objHandR = (ccObj*)clump->GetObjAdrsF("OBJ_weaponr", 0, 0);
    }
    else {
        objHandR = (ccObj*)clump->GetObjAdrsF("OBJ_t0 r hand", 0, 0);
    }
#endif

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
#ifndef VERSION_JP
    int p;
#endif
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

#ifdef VERSION_JP
    CalcReal(condition.dead);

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
#else
    if (base->id == 8 && eventMng->puppetShow == 1 && CheckControlMode() == 1 && (unsigned char)noDeathFlag == 1) {
        p = -1;
    }
    else {
        p = condition.dead;
    }

    CalcReal(p);
#endif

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

#ifdef VERSION_JP
    if (ai) {
        ai->Brains();
    }
#else
#ifdef VERSION_US
    if (condition.dead == 2) {
        if (cnt-- < 0) {
            cnt = 0;
            anmFlag = 1;
            SetActNum(10);
            SetActNumOld(10);
            condition.dead = 3;

            effOpenBox(pos);
            effOpenBox(pos);
        }
    }
#else
    if (condition.dead == 2 && cnt-- < 0) {
        cnt = 0;
        anmFlag = 1;
        SetActNum(10);
        SetActNumOld(10);
        condition.dead = 3;
        effOpenBox(pos);
        effOpenBox(pos);
    }
#endif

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
#endif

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
#ifdef VERSION_JP
        Draw();
        if ((condition.dead == 0 || condition.dead == 4) && actNum != 12 && actNum != 13 && actNum != 14) {
            ArmsEffect();
        }
#else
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
#endif
    }

#ifdef VERSION_US
    if (dispWait) {
        if (--dispWait <= 0) {
            dispWait = 0;
            dispSW = 1;

            ccEntryCmnd(this);
        }
    }
#else
    if (dispWait && --dispWait <= 0) {
        dispWait = 0;
        dispSW = 1;
        ccEntryCmnd(this);
    }
#endif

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
#ifdef VERSION_JP
        ccEntryFlyFontNum(2, p0, pos, 1.4f, 1.5f, -20);
#else
        ccEntryFlyFontNew(2, p0, pos, this);
#endif
        if (p0 == -1) {
            break;
        }

        ccHitMarkDisp(this, GetAffectPerson());
        hp -= p0;
        if (hp < 0) {
            hp = 0;
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        ai->receiveDamage(p0);
#endif

        if (condition.dead) {
            break;
        }

#ifdef VERSION_US
        if (partyFlag) {
            if (ccMenu) {
                ccMenu->SetPanelBure(checkPartyMenberNum(base->id), 10);
            }
        }

        if (affectType == 1) {
            if (!targetFlag) {
                targetFlag = 1;
                followSW = 0;
                targetChar = affectPerson;
            }
        }
#else
#ifndef VERSION_JP
        if (partyFlag && ccMenu) {
            ccMenu->SetPanelBure(checkPartyMenberNum(base->id), 10);
        }
#endif


        if (affectType == 1 && !targetFlag) {
            targetFlag = 1;
            followSW = 0;
            targetChar = affectPerson;
        }
#endif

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
#ifndef VERSION_JP
        ccAISysMsgSendP(0x1000C, -1, CheckSysMsgID(), 0xFFFF, 0, 30, -1, this);
#endif
        break;
    case 2:
    case 4:
#ifdef VERSION_JP
        ccEntryFlyFontNum(3, p0, pos, 1.4f, 1.5f, -20);
#else
        ccEntryFlyFontNew(3, p0, pos, this);
#endif
        if (p0 == -1) {
            break;
        }

        ccHitMarkDisp(this, GetAffectPerson());
        if (condition.dead) {
            break;
        }

        sp -= p0;
        if (sp < 0) {
            sp = 0;
        }
        break;
    case 7:
    case 9:
        if (condition.dead) {
            p0 = -1;
        }

#ifdef VERSION_JP
        ccEntryFlyFontNum(20, p0, pos, 1.4f, 1.5f, -20);
#else
        ccEntryFlyFontNew(20, p0, pos, this);
#endif
        if (p0 == -1) {
            break;
        }

        hp += p0;
        if (hp > GetMaxHP()) {
            hp = GetMaxHP();
        }

        if (affectPerson->base->id != CharacterIDOf(this)) {
#ifdef VERSION_JP
            ai->AffectMessages(affectType, affectPerson);
#else
            ai->AffectMessages(affectType, affectPerson, hp);
#endif
        }
        break;
    case 8:
    case 10:
        if (condition.dead) {
            p0 = -1;
        }

#ifdef VERSION_JP
        ccEntryFlyFontNum(5, p0, pos, 1.4f, 1.5f, -20);
#else
        ccEntryFlyFontNew(5, p0, pos, this);
#endif
        if (p0 == -1) {
            break;
        }

        sp += p0;
        if (sp > this->GetMaxSP()) {
            sp = maxSP;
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
#ifdef VERSION_JP
        if (ccCheckTarget(affectPerson) && affectPerson->base->id != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson);
        }
#elif defined(VERSION_US)
        if (ccCheckTarget(affectPerson)) {
            if (affectPerson->base->id != CharacterIDOf(this)) {
                ai->AffectMessages(affectType, affectPerson, 0);
            }
        }

        ccAISysMsgDeleteDelay(0x1000D, CheckSysMsgID(), CheckSysMsgID());
#else
        if (ccCheckTarget(affectPerson) && affectPerson->base->id != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, 0);
        }

        ccAISysMsgDeleteDelay(0x1000D, CheckSysMsgID(), CheckSysMsgID());
#endif
        break;
    case 16:
    case 17:
#ifndef VERSION_JP
        if (ccCheckTarget(affectPerson) && affectPerson->base->id != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, 0);
        }
        break;
#endif
    case 18:
        if (ccCheckTarget(affectPerson) && affectPerson->base->id != CharacterIDOf(this)) {
#ifdef VERSION_JP
            ai->AffectMessages(affectType, affectPerson);
#else
            ai->AffectMessages(affectType, affectPerson, Param1Of(this));
#endif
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
#ifdef VERSION_JP
        {
            short CURSE_TIME = 90.0f * 60;
            short SLEEP_TIME = 10.0f * 60;
            short CONFUSION_TIME = 5.0f * 60;
            short CHARM_TIME = 5.0f * 60;
            short POISON_TIME = 90.0f * 60;
            short PARALYSIS_TIME = 10.0f * 60;
            short SPEED_TIME = 150.0f * 60;

            cd->poison = POISON_TIME;
            cd->paralysis = PARALYSIS_TIME;
            conditionNum = 1;
            cd->sleep = SLEEP_TIME;
            cd->confusion = CONFUSION_TIME;
            cd->charm = CHARM_TIME;
            cd->speed = SPEED_TIME;
            cd->speedValue = 0.5f;
            cd->curse = CURSE_TIME;
        }
#else
        cd->poison = POISON_TIME;
        cd->paralysis = PARALYSIS_TIME;
        conditionNum = 1;
        cd->sleep = SLEEP_TIME;
        cd->confusion = CONFUSION_TIME;
        cd->charm = CHARM_TIME;
        cd->speed = SPEED_DOWN_TIME;
        cd->speedValue = FRAME_STEP(0.5f);
        cd->curse = CURSE_TIME;
#endif
        if (hp > GetMaxHP() / 2) {
            hp = GetMaxHP() / 2;
        }

        if (sp > this->GetMaxSP() / 2) {
            sp = this->GetMaxSP() / 2;
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (ccCheckTarget(affectPerson) && affectPerson->base->id != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, Param1Of(this));
        }
#endif
        break;
    case 0:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ai->EndOfTalk();
#else
        ai->talkFlag = 0;
#endif
        break;
    }

    if (noDeathFlag) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (hp > HP) {
            HP = hp;
        }

        if (sp > SP) {
            SP = sp;
        }
#else
        if (HP < hp) {
            HP = hp;
        }

        if (SP < sp) {
            SP = sp;
        }
#endif
    }
    else {
        HP = hp;
        SP = sp;
    }
}

#ifdef VERSION_US
void ccFellow::SetTargetDirc()
#else
// Retail has no out-of-line copy, and Action no longer calls it.

inline void ccFellow::SetTargetDirc()
#endif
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
void ccFellow::Action()
{
    if (skillID == 1 && targetChar && ccCheckTarget(targetChar)) {
        if (!condition.confusion && !condition.charm && !(targetChar->base->type & 0xE0)) {
            ccSkillRequest(this, 0, 0);
        }

        if (condition.charm && !(targetChar->base->type & 0x700000F)) {
            ccSkillRequest(this, 0, 0);
        }

        if (condition.confusion && !(targetChar->base->type & 0x70000EF)) {
            ccSkillRequest(this, 0, 0);
        }
    }

    if (skillStatus & 1) {
#ifndef VERSION_JP
        if (skillID != 180 && (!targetChar || ccCheckTarget(targetChar) == 0 || targetChar->condition.dead)) {
            ccSkillRequest(this, 0, 0);
            attack = 0;
        }
        else {
#endif
            switch (skillID) {
            case 1:
                if (actNum < 7) {
                    skillStatus ^= 1;
                    skillStatus |= 2;

                    SetActNum(15);
                    anmFlag = 0;
                    restraintSW = 1;
                    attack = 1;
                    atkAnmCnt = 0;
                    trajectorySW = 1;
                    moveFlag = 0;
                    stopFlag = 1;
                    runFlag = 0;
                    SetTargetDirc();

                    SetArmsEffectColor(skillID);

                    ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, 1), targetChar);
                }

                break;
            default: {
                int mt = ccGetSkillParam(skillID)->type;
                if (mt & 0x100) {
                    SetActNum(17);
                }
                else if (mt & 0x200) {
                    SetActNum(18);
                }
                else if (mt & 0x400) {
                    SetActNum(19);
                }
                else if (mt & 0x800) {
                    SetActNum(20);
                }
                else if (mt & 0x1000) {
                    SetActNum(21);
                }
                else {
                    break;
                }
                skillStatus ^= 1;
                skillStatus |= 2;

                SetActNumOld(-1);
                anmFlag = 0;
                atkAnmCnt = 0;
                restraintSW = 1;
                trajectorySW = 1;
                moveFlag = 0;
                stopFlag = 1;
                runFlag = 0;
                SetTargetDirc();

                effSkillStart(this, skillID, (skillStatus & 8) ? 1 : 0, 0);

                SetArmsEffectColor(skillID);

                StartArmsEffect(skillID);
#ifndef VERSION_JP

                if (!ai->manualSW && !condition.charm && !condition.confusion) {
                    int st = ccSkillCheckType(skillID);

                    if (st == 0 || st == 1) {
                        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, skillID), targetChar);
                    }
                }
#endif
                break;
            }
            }
#ifndef VERSION_JP
        }
#endif
    }
    else if (skillStatus & 2) {
        switch (skillID) {
        case 1:

            if (condition.sleep || condition.paralysis) {
                break;
            }
            if (attack == 1 || attack == 2) {
                if (actNum == 15 && anmFlag) {
#ifdef VERSION_JP
                    if (!targetChar || ccCheckTarget(targetChar) == 0) {
                        ccSkillRequest(this, 0, 0);
                        attack = 0;
                        break;
                    }
#else
                    if (!targetChar || ccCheckTarget(targetChar) == 0 || targetChar->condition.dead) {
                        ccSkillRequest(this, 0, 0);
                        attack = 0;
                        break;
                    }
#endif

                    if (!ai->CheckArmsRange(DistanceToTarget(targetChar))) {
                        ccSkillRequest(this, 0, 0);
                        attack = 0;
                        break;
                    }

                    SetActNum(16);
                    SetActNumOld(-1);
                    atkAnmCnt = 0;
                    anmFlag = 0;
                    restraintSW = 1;
                    trajectorySW = 1;
                    attack = 3;
                    SetTargetDirc();
                    if (moveFlag) {
                        moveFlag = 0;
                    }

                    ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, 1), targetChar);
                }

#ifndef VERSION_JP
                else if (actNum < 7) {
                    attack = 3;
                }
#endif
            }
            else if (attack == 3) {
                if (actNum < 5 && atkAnmCnt >= consecutiveCnt) {
                    attack = 4;
                }
            }
            else if (attack == 4) {
                if (actNum < 7) {
#ifdef VERSION_JP
                    if (!targetChar || ccCheckTarget(targetChar) == 0) {
                        ccSkillRequest(this, 0, 0);
                        attack = 0;
                        break;
                    }
#else
                    if (!targetChar || ccCheckTarget(targetChar) == 0 || targetChar->condition.dead) {
                        ccSkillRequest(this, 0, 0);
                        attack = 0;
                        break;
                    }
#endif

                    if (!ai->CheckArmsRange(DistanceToTarget(targetChar))) {
                        ccSkillRequest(this, 0, 0);
                        attack = 0;
                        break;
                    }

                    SetActNum(15);
                    atkAnmCnt = 0;
                    anmFlag = 0;
                    restraintSW = 1;
                    trajectorySW = 1;
                    attack = 2;
                    SetTargetDirc();
                    if (moveFlag) {
                        moveFlag = 0;
                    }

                    ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, 1), targetChar);
                }
            }
            break;
        }
    }
    else if (skillStatus == 0) {
        switch (skillID) {
        case 1:
            skillID = 0;
            restraintSW = 0;
            attack = 0;
            trajectorySW = 0;

            break;
        default:

            attack = 0;
            break;
        }
    }

    if ((skillStatus & 2) && skillID == 1) {
        atkAnmCnt++;
    }
    // Idle reaction and chat
    if (!ai->manualSW && !condition.hold && !condition.sleep && !condition.paralysis && !condition.dead && actNum < 4 && game->inBattle != 1) {
        if (++reactCnt > 450) {
            reactCnt = rand() % 60;

            switch (actNum) {
            case 0:
                SetActNum(1);

#ifdef VERSION_US
                if (ai && game->area && game->inBattle != 1 && (unsigned char)ghostFlag == 0) {
                    ccAISysMsgDeleteDelay(0x10015, CheckSysMsgID(), CheckSysMsgID());

                    ccAISysMsgSendP(0x10015, -1, CheckSysMsgID(), CheckSysMsgID(), 0, (rand() >> 3) % 3 * 11, -1, this);
                }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
                if (ai && game->GetArea() != 0 && game->inBattle != 1 && ghostFlag == 0) {
                    ccAISysMsgDeleteDelay(0x10015, CheckSysMsgID(), CheckSysMsgID());

                    ccAISysMsgSendP(0x10015, -1, CheckSysMsgID(), CheckSysMsgID(), 0, (rand() >> 3) % 3 * 11, -1, this);
                }
#endif
                break;
            case 2:

                SetActNum(3);

#ifdef VERSION_JP
                if (ai && game->area) {
                    ai->ChatMessageNeutral();
                }
#elif defined(VERSION_US)
                if (ai && game->area && game->inBattle != 1 && (unsigned char)ghostFlag == 0) {
                    ccAISysMsgDeleteDelay(0x10015, CheckSysMsgID(), CheckSysMsgID());

                    ccAISysMsgSendP(0x10015, -1, CheckSysMsgID(), CheckSysMsgID(), 0, (rand() >> 3) % 3 * 11, -1, this);
                }
#else
                if (ai && game->GetArea() != 0 && game->inBattle != 1 && ghostFlag == 0) {
                    ccAISysMsgDeleteDelay(0x10015, CheckSysMsgID(), CheckSysMsgID());

                    ccAISysMsgSendP(0x10015, -1, CheckSysMsgID(), CheckSysMsgID(), 0, (rand() >> 3) % 3 * 11, -1, this);
                }
#endif
                break;
            }
        }
    }
    else {
        reactCnt = 0;
    }

    // Advance finished one-shot animations
    if (anmFlag) {
        switch (actNum) {
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:

            if (moveFlag) {
                SetActNum(5);
            }
            if (stopFlag) {
                SetActNum(0);
            }
            armsEffectSW = 0;
            restraintSW = 0;
            trajectorySW = 0;

            pauseSW = 0;
            atkDellay = ((rand() >> 3) & 31) + 70;
            atkAnmCnt = 0;
            break;
        case 15:
        case 16:

            if (moveFlag) {
                SetActNum(5);
            }
            if (stopFlag) {
                SetActNum(0);
            }
            restraintSW = 0;
            trajectorySW = 0;

            pauseSW = 0;
            atkDellay = ((rand() >> 3) & 31) + 70;
            atkAnmCnt = 0;
            break;
        case 1:

            SetActNum(2);
            break;
        case 3:

            SetActNum(4);
            break;
        case 12:

            SetActNum(14);
            restraintSW = 1;
            moveFlag = 0;
            trajectorySW = 0;
            actCnt = 0;
            break;
        case 13:

            SetActNum(2);
            SetActNumOld(2);
            restraintSW = 0;
            actCnt = 0;

            if (!ai->manualSW) {
                ccEntryCmnd(this);
            }

#ifdef VERSION_JP
            bodyHit.HitEnable();
#else
            if (!condition.dead) {
                bodyHit.HitEnable();
            }
#endif
            break;
        case 0:
        case 2:
        case 5:
        case 9:
        case 10:
        case 11:
            break;
        default:
            SetActNum(0);
            pauseSW = 0;
            break;
        }
    }

    // Dead 3/4 fade out, then linger half-transparent
    if (condition.dead == 3 || condition.dead == 4) {
        switch (actNum) {
        case 10: {
            float t;

            int FO_TIME = 50;

            if (cnt < FO_TIME) {
                t = (FO_TIME - cnt) / 50.0f;
                cnt++;
            }
            else if (cnt >= FO_TIME) {
                anmFlag = 0;
                SetActNum(2);
                SetActNumOld(-1);
                restraintSW = 1;
                moveFlag = 0;
                trajectorySW = 0;
                t = 0.0f;
                condition.dead = 4;
                cnt = 0;

                if (checkPartyAnnihilation()) {
                    dispSW = 0;
                }
            }

            cloak = t;

            break;
        }
        case 0:
        case 2:
        case 5:
        case 6:

            if (condition.dead == 4 && !ghostFlag) {
                float t;
                int FI_TIME = 30;

                if (cnt < FI_TIME) {
                    t = 0.5f * (cnt / 30.0f);
                    cnt++;
                }
                else if (cnt >= FI_TIME) {
                    t = 0.5f;

                    restraintSW = 0;
                    cnt = 0;
                    ghostFlag = 1;
#ifndef VERSION_JP
                    ClearArmsEffect();
#endif
                }

                cloak = t;
            }
            else {
                cloak = 0.5f;
            }
            break;
        }
    }

    // Dead 5: revival fade-in
    if (condition.dead == 5) {
        float t;
        int FI_WAIT = 18;
        int FI_TIME = 60;

        if (cnt < FI_WAIT) {
            t = 0.0f;
            cnt++;
        }
        else if (cnt < FI_WAIT + FI_TIME) {
            t = cnt / 78.0f;
            cnt++;
        }
        else if (cnt >= FI_WAIT + FI_TIME) {
            t = 1.0f;
            restraintSW = 0;
            cnt = 0;
            ghostFlag = 0;

            condition.dead = 0;
#ifndef VERSION_JP
            ClearArmsEffect();
#endif
        }

        cloak = t;
    }

    // Stand, walk, run switching

    if (stopFlag == 1 && moveFlag == 1) {
        stopFlag = 0;
        if (actNum < 5) {
            SetActNum(6);
        }
    }
    else if (stopFlag == 0 && !moveFlag) {
        stopFlag = 1;
        if (actNum == 5 || actNum == 6) {
            if (!game->area || (ai && ai->manualSW) || condition.dead == 4) {
                SetActNum(2);
            }
            else {
                SetActNum(0);
            }
        }
    }

    if (!stopFlag && moveFlag == 1) {
        if (runFlag == 1 && actNum == 6) {
            SetActNum(5);
        }
        else if (runFlag == 0 && actNum == 5) {
            SetActNum(6);
        }
    }

#ifndef VERSION_JP
    if (moveFlag) {
        walkRunCnt++;
    }
    else {
        walkRunCnt = 0;
    }
#endif

    if (ai && ai->manualSW && actNum == 0) {
        SetActNum(1);
    }

    if (actNumOld != actNum) {
        anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(motionTbl[actNum], 0), 0);
    }

    // frameSpd is 8.8 fixed point
    if (actNum == 5) {
#ifdef VERSION_JP
        anm->frameSpd = 256.0f * (speedRate * condition.speedValue);
#else
        anm->frameSpd = 256.0f * (1.375f * speedRate * condition.speedValue);
#endif
    }

#ifndef VERSION_JP
    else if (actNum == 6) {
        anm->frameSpd = 256.0f * (speedRate * condition.speedValue);
    }
#endif
    else {
#ifdef VERSION_PAL
        anm->frameSpd = 307;
#else
        anm->frameSpd = 256;
#endif
    }

    anmFlag = anm->AnimateForward();

    // 12 transfers in, 13 out
    switch (actNum) {
    case 12: {
        int waitTime = 1;
        int startTime = 21;
        int endTime = 41;
        int exitTime = 140;
        float t = 0.0f;

        if (actCnt == waitTime) {
            effTransfer(this);

#ifndef VERSION_JP
            bodyHit.HitDisable();
#endif
        }
        else if (actCnt > exitTime) {
            anmFlag = 1;
        }
        else if (actCnt > startTime) {
            t = (endTime - actCnt) / 20.0f;
            if (t < 0.0f) {
                t = 0.0f;
            }
        }

        if (actCnt <= startTime) {
#ifdef VERSION_JP
            cloak = 1.0f;
#else
            if (ghostFlag) {
                cloak = 0.5f;
            }
            else {
                cloak = 1.0f;
            }
#endif
        }
        else {
#ifndef VERSION_JP
            if (ghostFlag) {
                t *= 0.5f;
            }
#endif
            cloak = t;
        }

        break;
    }
    case 13: {
        int waitTime;
        int startTime;
        int endTime;
        float t = 0.0f;

        if (worldman->warpFlag) {
            waitTime = 0;
            startTime = 20;
            endTime = 40;
        }
        else {
            waitTime = 30;
            startTime = 50;
            endTime = 70;
        }

        if (actCnt == waitTime) {
            if (worldman->warpFlag) {
                effWarpTransfer(this);
            }
            else {
                effTransfer(this);
            }
        }
        else if (actCnt > endTime) {
            anmFlag = 1;

#ifdef VERSION_JP
            t = 1.0f;
#else
            if (ghostFlag) {
                t = 0.5f;
            }
            else {
                t = 1.0f;
            }
#endif
        }
        else if (actCnt > startTime) {
            t = (float)(actCnt - startTime) / (endTime - startTime);
            if (!(t <= 1.0f)) {
                t = 1.0f;
            }

#ifndef VERSION_JP
            if (ghostFlag) {
                t *= 0.5f;
            }
#endif
        }

        if (actCnt < startTime) {
            cloak = 0.0f;
        }
        else {
            cloak = t;
        }
        break;
    }
    }

    SetActNumOld(actNum);

    if (transferLag > 0) {
        transferLag--;
    }
    else {
        actCnt++;
    }
    if (atkDellay > 0) {
        atkDellay--;
    }
}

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

#ifdef VERSION_US
        if (ccCheckTarget(targetChar)) {
            if (!targetChar->condition.dead && targetChar->HP) {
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
        }
#else
        if (ccCheckTarget(targetChar) && !targetChar->condition.dead && targetChar->HP) {
            if (ai->CheckArmsRange(DistanceToTarget(targetChar))) {
#ifdef VERSION_JP
                dmg = CalcBattleDamage(targetChar, skillID, -1);
#else
                dmg = CalcBattleDamage(targetChar, skillID, 1.0f, -1);
#endif
                targetChar->EntryAffect(this, 1, dmg, skillID, 0);
                if (ai && (targetChar->base->type & 0xE0)) {
#ifdef VERSION_JP
                    ai->ChatMessageAttack(targetChar, dmg);
#else
                    ai->ChatMessageAttack(targetChar, dmg, skillID);
#endif
                }
            }
            else {
                targetChar->EntryAffect(this, 1, -1, skillID, 0);
            }
        }
#endif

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
#ifdef VERSION_JP
    if (!CheckAction(3)) {
        return 0;
    }
#else
    ccCondition* cp;

    cp = GetCondition();

    if (cp->sleep || cp->paralysis || cp->charm || cp->confusion) {
        return 0;
    }

    if (!CheckAction(6)) {
        return 0;
    }
#endif

    targetChar = tp;
#ifndef VERSION_JP
    distTg = DistanceToTarget(targetChar);
#endif

    if (!ccSkillCostCheck(this, sid)) {
        return -1;
    }

#ifdef VERSION_JP
    if (!ccSkillRangeCheck(sid, DistanceToTarget(targetChar))) {
        return -1;
    }
#else
    if (!ccSkillRangeCheck(sid, distTg)) {
        return -1;
    }
#endif

    ccSkillRequest(this, targetChar, sid);

    return 1;
}

// JP excludes items from the AI's attack choices.
#if defined(VERSION_KR) || defined(VERSION_PAL)
int ccFellow::Attack(ccChar* tp, int strategy)
#else
int ccFellow::Attack(ccChar* tp, int)
#endif
{
    int n;
#ifndef VERSION_JP
    int a;
#endif
    int result;
#ifndef VERSION_JP
    int itemUse;
#endif
    float dist;

    result = 1;
#ifndef VERSION_JP
    itemUse = 0;
#endif
    if (skillID > 1) {
#ifdef VERSION_JP
        return result;
#else
        return 1;
#endif
    }

#ifdef VERSION_JP
    if (!CheckAction(3)) {
        return 0;
    }

    if (ai->firstTime) {
        ai->firstTime = 0;
    }
    else if (cycle % 180) {
        goto target;
    }

    if (!condition.confusion && !condition.charm && (ai->CheckSkillMask() & 3)) {
        result = ai->SelectAttackSkill(tp);
        if (result == -1) {
            result = 0;
        }
    }

target:
#elif defined(VERSION_US)
    if (ai->firstTime || !(cycle % 180)) {
        if (!condition.confusion && !condition.charm) {
            if (CheckAction(6) || CheckAction(7)) {
                if (ai->CheckSkillMask() & 3) {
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
            }
        }
    }
#else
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
#endif

    targetChar = tp;
    dist = DistanceToTarget(targetChar);
    if (result == 1) {
#ifndef VERSION_JP
        if (!CheckAction(3)) {
            return 0;
        }
#endif

        if (skillID == 1) {
            if (tp->condition.dead == 1) {
                ccSkillRequest(this, targetChar, 0);
            }

            return 1;
        }

        if (tp->condition.dead == 1) {
            return 0;
        }

#ifdef VERSION_JP
        n = ai->CheckArmsRange(dist);
        if (n == 0) {
            return -1;
        }
#else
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
#endif
    }

#ifndef VERSION_JP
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
#endif
    else {
#ifndef VERSION_JP
        if (!CheckAction(6)) {
            return 0;
        }
#endif

        if (!ccSkillRangeCheck(result, dist)) {
            return -1;
        }

        if (tp->condition.dead == 1) {
            return 0;
        }

#ifndef VERSION_JP
        if (ai->firstTime) {
            ai->firstTime = 0;
        }
#endif
    }

    ccSkillRequest(this, targetChar, result);
#ifndef VERSION_JP
counted:
#endif
    ai->atkTargetCnt++;
#ifdef VERSION_JP
    if (result != 1) {
        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, result), targetChar);
    }
#else
    if (itemUse) {
        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, ccGetItemParam(result)->skillID), targetChar);
    }
    else if (result != 1) {
        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, targetChar, result), targetChar);
    }
#endif

    return 1;
}
