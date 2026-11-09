#define CCCHAR_CHECK_LEVEL_UP
#define CCCHAR_ENEMY_PARAM
#define WORLD_MAN_TRANS_CENTER
#define CCMENU_PANEL_BURE
#include "include_asm.h"
#include "math.h"
#include "stdlib.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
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
    void ChatMessageDamage(int dmg);
    void ChatMessageResurrectPlz();
    void AffectMessages(int type, ccChar* tp, int p);
    void Greeting(ccChar* tp, int type);
    void ChatMessageAttack(ccChar* tp, int dmg, int sid);
    void SetDircZ(unsigned short d);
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

// Turns the fellow toward its target; the manual AI also turns its control direction.
#define FACE_TARGET()                                                                    \
    {                                                                                    \
        sceVu0FVECTOR tpos;                                                              \
                                                                                         \
        if (ccCheckTarget(targetChar) && targetChar != this) {                           \
            sceVu0CopyVector(tpos, targetChar->posP);                                    \
            dirc[2] = atan2f(tpos[0] - posP[0], -(tpos[1] - posP[1]));                   \
            if (ai->manualSW == 1) {                                                     \
                ai->SetDircZ(RAD2DEG(dirc[2]));                                          \
            }                                                                            \
        }                                                                                \
    }

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

void ccSkillRequest(ccChar* cmnd, ccChar* target, int id);
void effLevelUp(ccChar* ch);
void ccEntryCmnd(ccChar* cmnd);
int ccCheckGtHackAnm();
int ccCheckGtHack();
void ccRestoreSpcCondition(ccChar* ch);
void ccEntryFlyFontNew(int col, int num, float* pos, ccChar* ch, float sx = 1.0f, float sy = 1.0f);
void ccHitMarkDisp(ccChar* v, ccChar* p);
int ccSkillCheck(ccChar* ch);
void effAfterDrain(ccChar* ch, int type);
void effDrainCtrl(ccChar* tp, ccChar* ch, int a, int b, int c);
void ccAISysMsgDeleteDelay(unsigned int name, unsigned short receiver, unsigned short priority);
void ccSeSetParamSPC(unsigned int param, ccChar* ch);
void ccEffPawSmoke(ccChar* ch, float spd);
ccItemParam* ccGetItemParam(int i);
int ccSkillDamageValue(ccChar* ch, ccChar* tg, int sid);
int ccAISysMsgSendP(int name, short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, unsigned short time, int p,
                    void* data);
int ccSkillCostCheck(ccChar* ch, int sid);
int ccSkillRangeCheck(int sid, float range);
ccSkillParam* ccGetSkillParam(int id);
int ccSkillCheckType(int id);
void effSkillStart(ccChar* ch, int sid, int a, int b);
void effWarpTransfer(ccChar* ch);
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

// Inferred inline accessors.
static inline short HPOf(ccChar* character)
{
    return character->HP;
}

static inline short SPOf(ccChar* character)
{
    return character->SP;
}

static inline short Param0Of(ccChar* character)
{
    return character->affectParam[0];
}

static inline ccCondition* ConditionOf(ccChar* character)
{
    return &character->condition;
}

static inline short MaxHPOf(ccChar* character)
{
    return character->maxHP;
}

static inline short MaxSPOf(ccChar* character)
{
    return character->maxSP;
}

static inline ccChar* PersonOf(ccChar* character)
{
    return character->affectPerson;
}

static inline short CharacterIDOf(ccChar* character)
{
    return character->base->id;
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

    hp = HPOf(this);
    sp = SPOf(this);
    cd = ConditionOf(this);
    p0 = Param0Of(this);
    switch (affectType) {
    case 1:
    case 3:
        ccEntryFlyFontNew(2, p0, pos, this);
        if (p0 == -1) {
            break;
        }
        ccHitMarkDisp(this, PersonOf(this));
        hp -= p0;
        if (hp < 0) {
            hp = 0;
        }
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
        ccHitMarkDisp(this, PersonOf(this));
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
        ccEntryFlyFontNew(20, p0, pos, this);
        if (p0 == -1) {
            break;
        }
        hp += p0;
        if (hp > MaxHPOf(this)) {
            hp = MaxHPOf(this);
        }
        if (CharacterIDOf(affectPerson) != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, hp);
        }
        break;
    case 8:
    case 10:
        if (condition.dead) {
            p0 = -1;
        }
        ccEntryFlyFontNew(5, p0, pos, this);
        if (p0 == -1) {
            break;
        }
        sp += p0;
        if (sp > MaxSPOf(this)) {
            sp = MaxSPOf(this);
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
        if (ccCheckTarget(affectPerson) && CharacterIDOf(affectPerson) != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, 0);
        }
        ccAISysMsgDeleteDelay(0x1000D, CheckSysMsgID(), CheckSysMsgID());
        break;
    case 16:
    case 17:
        if (ccCheckTarget(affectPerson) && CharacterIDOf(affectPerson) != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, 0);
        }
        break;
    case 18:
        if (ccCheckTarget(affectPerson) && CharacterIDOf(affectPerson) != CharacterIDOf(this)) {
            ai->AffectMessages(affectType, affectPerson, Param1Of(this));
        }
        break;
    case 14:
        ai->Greeting(PersonOf(this), 0);
        break;
    case 15:
        ai->Greeting(PersonOf(this), 1);
        break;
    case 13:
        effAfterDrain(this, 0);
        effDrainCtrl(affectPerson, this, 0, 5, 3);
        effDrainCtrl(affectPerson, this, 1, 5, 3);
        cd->poison = 5400;
        cd->paralysis = 450;
        conditionNum = 1;
        cd->sleep = 450;
        cd->confusion = 300;
        cd->charm = 300;
        cd->speed = 900;
        cd->speedValue = 0.5f;
        cd->curse = 5400;
        if (hp > MaxHPOf(this) / 2) {
            hp = MaxHPOf(this) / 2;
        }
        if (sp > MaxSPOf(this) / 2) {
            sp = MaxSPOf(this) / 2;
        }
        break;
    case 0:
        ai->talkFlag = 0;
        break;
    }
    if (noDeathFlag) {
        if (HP < hp) {
            HP = hp;
        }
        if (SP < sp) {
            SP = sp;
        }
    }
    else {
        HP = hp;
        SP = sp;
    }
}


// Runs skill and attack phases, idle reactions, death and revival fades, and the animation.
void ccFellow::Action()
{
    float rate;
    float rate2;
    float alpha;
    float d;
    bool hit;
    int type;
    ccSkillParam* spp;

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
        if (skillID != 180 && (!targetChar || ccCheckTarget(targetChar) == 0 || targetChar->condition.dead)) {
            ccSkillRequest(this, 0, 0);
            attack = 0;
        }
        else {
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
                    FACE_TARGET();
                    SetArmsEffectColor(skillID);
                    {
                        ccChar* tg = targetChar;

                        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, tg, 1), tg);
                    }
                }
                break;
            default:
                spp = ccGetSkillParam(skillID);
                if (spp->type & 0x100) {
                    SetActNum(17);
                }
                else if (spp->type & 0x200) {
                    SetActNum(18);
                }
                else if (spp->type & 0x400) {
                    SetActNum(19);
                }
                else if (spp->type & 0x800) {
                    SetActNum(20);
                }
                else if (spp->type & 0x1000) {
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
                FACE_TARGET();
                effSkillStart(this, skillID, (skillStatus & 8) ? 1 : 0, 0);
                SetArmsEffectColor(skillID);
                StartArmsEffect(skillID);
                if (!ai->manualSW && !condition.charm && !condition.confusion) {
                    type = ccSkillCheckType(skillID);
                    if (type == 0 || type == 1) {
                        ccChar* tg = targetChar;

                        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, tg, skillID), tg);
                    }
                }
                break;
            }
        }
    }
    else if (skillStatus & 2) {
        switch (skillID) {
        case 1:
            if (condition.sleep || condition.paralysis) {
                break;
            }
            if (attack == 1 || attack == 2) {
                if (actNum == 15 && anmFlag) {
                    if (!targetChar || ccCheckTarget(targetChar) == 0 || targetChar->condition.dead) {
                        ccSkillRequest(this, 0, 0);
                        attack = 0;
                        break;
                    }
                    d = DistanceToTarget(targetChar);
                    {
                        ccAI* a = ai;

                        if (-1.0f == d) {
                            hit = a->distTg <= a->param->armsRange;
                        }
                        else {
                            hit = d <= a->param->armsRange;
                        }
                    }
                    if (!hit) {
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
                    FACE_TARGET();
                    if (moveFlag) {
                        moveFlag = 0;
                    }
                    {
                        ccChar* tg = targetChar;

                        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, tg, 1), tg);
                    }
                }
                else if (actNum < 7) {
                    attack = 3;
                }
            }
            else if (attack == 3) {
                if (actNum < 5 && atkAnmCnt >= consecutiveCnt) {
                    attack = 4;
                }
            }
            else if (attack == 4) {
                if (actNum < 7) {
                    if (!targetChar || ccCheckTarget(targetChar) == 0 || targetChar->condition.dead) {
                        ccSkillRequest(this, 0, 0);
                        attack = 0;
                        break;
                    }
                    d = DistanceToTarget(targetChar);
                    {
                        ccAI* a = ai;

                        if (-1.0f == d) {
                            hit = a->distTg <= a->param->armsRange;
                        }
                        else {
                            hit = d <= a->param->armsRange;
                        }
                    }
                    if (!hit) {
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
                    FACE_TARGET();
                    if (moveFlag) {
                        moveFlag = 0;
                    }
                    {
                        ccChar* tg = targetChar;

                        ccAISysMsgSendP(0x10008, -1, CheckSysMsgID(), CheckSysMsgID(), 0, 0, ccSkillDamageValue(this, tg, 1), tg);
                    }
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

    // Idle reactions: after a while standing still, play a reaction and chat.
    if (!ai->manualSW && !condition.hold && !condition.sleep && !condition.paralysis && !condition.dead && actNum < 4 && game->inBattle != 1) {
        if (++reactCnt > 450) {
            reactCnt = rand() % 60;
            switch (actNum) {
            case 0:
                SetActNum(1);
                // FAKEMATCH: the cast keeps retail's byte mask.
                if (ai && game->area && game->inBattle != 1 && (unsigned char)ghostFlag == 0) {
                    ccAISysMsgDeleteDelay(0x10015, CheckSysMsgID(), CheckSysMsgID());
                    ccAISysMsgSendP(0x10015, -1, CheckSysMsgID(), CheckSysMsgID(), 0, (rand() >> 3) % 3 * 11, -1, this);
                }
                break;
            case 2:
                SetActNum(3);
                // FAKEMATCH: the cast keeps retail's byte mask.
                if (ai && game->area && game->inBattle != 1 && (unsigned char)ghostFlag == 0) {
                    ccAISysMsgDeleteDelay(0x10015, CheckSysMsgID(), CheckSysMsgID());
                    ccAISysMsgSendP(0x10015, -1, CheckSysMsgID(), CheckSysMsgID(), 0, (rand() >> 3) % 3 * 11, -1, this);
                }
                break;
            }
        }
    }
    else {
        reactCnt = 0;
    }

    // Advance finished one-shot animations.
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
            if (!condition.dead) {
                bodyHit.HitEnable();
            }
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

    // Death fades the fellow out; a dead fellow lingers as a half-transparent ghost.
    if (condition.dead == 3 || condition.dead == 4) {
        switch (actNum) {
        case 10: {
            int fadeEnd;

            fadeEnd = 50;
            if (cnt < fadeEnd) {
                rate = (fadeEnd - cnt) / 50.0f;
                cnt++;
            }
            else if (cnt >= fadeEnd) {
                anmFlag = 0;
                SetActNum(2);
                SetActNumOld(-1);
                restraintSW = 1;
                moveFlag = 0;
                trajectorySW = 0;
                rate = 0.0f;
                condition.dead = 4;
                cnt = 0;
                if (checkPartyAnnihilation()) {
                    dispSW = 0;
                }
            }
            cloak = rate;
            break;
        }
        case 0:
        case 2:
        case 5:
        case 6:
            if (condition.dead == 4 && !ghostFlag) {
                if (cnt < 30) {
                    rate = 0.5f * (cnt / 30.0f);
                    cnt++;
                }
                else if (cnt >= 30) {
                    rate = 0.5f;
                    restraintSW = 0;
                    cnt = 0;
                    ghostFlag = 1;
                    ClearArmsEffect();
                }
                cloak = rate;
            }
            else {
                cloak = 0.5f;
            }
            break;
        }
    }

    // Revival fades the fellow back in.
    if (condition.dead == 5) {
        if (cnt < 18) {
            rate2 = 0.0f;
            cnt++;
        }
        else if (cnt < 78) {
            rate2 = cnt / 78.0f;
            cnt++;
        }
        else if (cnt >= 78) {
            rate2 = 1.0f;
            restraintSW = 0;
            cnt = 0;
            ghostFlag = 0;
            condition.dead = 0;
            ClearArmsEffect();
        }
        cloak = rate2;
    }

    // Switch between standing, walking, and running.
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
    if (moveFlag) {
        walkRunCnt++;
    }
    else {
        walkRunCnt = 0;
    }
    if (ai && ai->manualSW && actNum == 0) {
        SetActNum(1);
    }
    if (actNumOld != actNum) {
        anm->SetAnm((ccAnmChunk*)GetChunk(ccsc, motionTbl[actNum]), 0);
    }

    // frameSpd is 8.8 fixed point.
    if (actNum == 5) {
        anm->frameSpd = 256.0f * (1.375f * speedRate * condition.speedValue);
    }
    else if (actNum == 6) {
        anm->frameSpd = 256.0f * (speedRate * condition.speedValue);
    }
    else {
        anm->frameSpd = 256;
    }
    anmFlag = anm->AnimateForward();

    // Transfer in (12) and out (13).
    switch (actNum) {
    case 12: {
        int start;
        int fadeEnd;

        start = 1;
        fadeEnd = 41;
        alpha = 0.0f;
        if (actCnt == start) {
            effTransfer(this);
            bodyHit.HitDisable();
        }
        else if (actCnt > 140) {
            anmFlag = 1;
        }
        else if (actCnt > 21) {
            alpha = (fadeEnd - actCnt) / 20.0f;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
        }
        if (actCnt < 22) {
            if (ghostFlag) {
                cloak = 0.5f;
            }
            else {
                cloak = 1.0f;
            }
        }
        else {
            if (ghostFlag) {
                alpha *= 0.5f;
            }
            cloak = alpha;
        }
        break;
    }
    case 13: {
        int start;
        int fadeStart;
        int fadeEnd;

        alpha = 0.0f;
        if (worldman->warpFlag) {
            start = 0;
            fadeStart = 20;
            fadeEnd = 40;
        }
        else {
            start = 30;
            fadeStart = 50;
            fadeEnd = 70;
        }
        if (actCnt == start) {
            if (worldman->warpFlag) {
                effWarpTransfer(this);
            }
            else {
                effTransfer(this);
            }
        }
        else if (actCnt > fadeEnd) {
            anmFlag = 1;
            if (ghostFlag) {
                alpha = 0.5f;
            }
            else {
                alpha = 1.0f;
            }
        }
        else if (actCnt > fadeStart) {
            alpha = (float)(actCnt - fadeStart) / (float)(fadeEnd - fadeStart);
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
            if (ghostFlag) {
                alpha *= 0.5f;
            }
        }
        if (actCnt < fadeStart) {
            cloak = 0.0f;
        }
        else {
            cloak = alpha;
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

