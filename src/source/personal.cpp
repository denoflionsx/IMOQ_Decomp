#include "include_asm.h"

// Auto-inlined wrappers expand their own inline helpers here, as in sndlib and audio.
#pragma inline_depth(4)

#include "source/personal.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/ccSaveData.h"
#include "source/common.h"
#include "source/enemy.h"
#include "source/entctrl.h"
#include "source/event.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/message.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/player.h"
#include "source/roottown.h"
#include "source/skillparam.h"
#include "source/spcchar.h"
#include "source/world_man.h"
#include "system/libccs.h"
#include "system/libhit.h"
#include "system/syshelper.h"
#include "system/system.h"
#include "system/thread.h"
#include "math.h"
#include "stdlib.h"
#include "string.h"

extern ccChar* cmndEneRoot;
extern ccChar* cmndPcRoot;
extern int ocarinaUseFlag;
extern int landMarkNum;
extern ccLandmark* naviMapPtr;
extern int partyStrategy;
extern float aiOpenDirc;
extern unsigned short fpAngleOffset[4];
extern float fpOkRange;
extern float CFOFP;
extern short spcBattleCondition;
extern int checkSkillOtherSPCFlag;
extern int SkillDamageValueAttributeCritical;
extern int SkillDamageValueAttributeGuard;
extern int checkHealSkillOtherSPCFlag;

// Chat lines per character, defined with the other party messages.
extern char* deadOtherFellowMessages[];
extern char* gotoWeaponShopMessages[];
extern char* gotoMagicShopMessages[];
extern char* gotoRecordShopMessages[];
extern char* gotoGoodsShopMessages[];
extern char* gotoFairyShopMessages[];
extern char* gotoEtcMessages[];
extern char* byebyeMessages[];
extern char* thxBuffMessages[];
extern char* thxResurrectMessages[];
extern char* attributeGuardMessages[];
extern char* attributeFollowMessages[];
extern char* betterWeaponMessages[];
extern char* worseWeaponMessages[];
extern char* fellowIsHighLevelMessages[];
extern char* resurrectPlzMessages[];
extern char* chatCmdCureStartMessages[];
extern char* chatCmdHealStartMessages[];
extern char* chatCmdResurrectStartMessages[];
extern char* chatCmdGhostDenyMessages[];
extern char* quitPuccigusoMessages[];
extern char* waitPlzMessages[];
extern char* aLotOfEnemyMessages[];
extern char* chatCmdAcceptMessages[][3];
extern char* enteredFieldMessages[][3];
extern char* victoryMessages[][3];
extern char* changeEquipNotSkillMessages[];
extern char* changeEquipNotEtcMessages[];
extern char* thxHealMessages[];
extern char* reencounterMessages[][3];
extern char* chatCmdAssignAcceptMessages[];
extern char* attributeCriticalMessages[];
extern char* chatCmdNothingDenyMessages[];
extern char* conditionRedMessages[];
extern char* conditionModifyEnemyMessages[];
extern char* chatCmdDisableOcarinaDenyMessages[];
extern char* changeEquipOkMessages[];
extern char* ghostConditionMessages[];
extern char* chatCmdHealPlzAcceptMessages[];
extern char* healPlzMessages[];
extern char* levelDownMessages[];
extern char* levelUpMessages[];
extern char* chatCmdNoBattleModeDenyMessages[];
extern char* chatCmdNoOcarinaDenyMessages[];
extern char* shortOfSpMessages[];
extern char* chatCmdSkillAcceptMessages[];
extern char* treatmentPlzMessages[];
extern char* chatCmdUseOcarinaMessages[];
extern char* presentOtherFellowMessages[];
extern char* openTrapBoxMessages[];
extern char* gratsLevelUpMessages[];
extern char* openTreasureBoxMessages[];
extern char* walkingTalkMessages[][3];
extern char* neutralMessages[][3];
extern char* chatCmdStandbyAcceptMessages[];
extern char* chatCmdUseAllAttackSkillAcceptMessages[][3];
extern char* chatCmdUsePhysicalSkillAcceptMessages[];
extern char* chatCmdUseMagicSkillAcceptMessages[];
extern char* chatCmdNotUseSkillAcceptMessages[];
extern char* chatCmdBuffAcceptMessages[];
extern char* chatCmdDebuffAcceptMessages[];
extern char* smallDamagedMessages[][3];
extern char* damagedMessages[][3];
extern char* fatalDamagedMessages[][3];
extern char* poisonCurseMessages[];
extern char* paralysisSleepMessages[];
extern char* charmConfusionMessages[];
extern char* attackFatalHitMessages[][3];
extern char* attackSmallHitMessages[][3];
extern char* attackHitMessages[][3];
extern char* bullMessages[][3];
extern char* dashForEnemyMessages[][3];
extern char* timidMessages[][3];
extern char* arriveDeltaMessages[];
extern char* arriveLambdaMessages[];
extern char* arriveSigmaMessages[];
extern char* arriveOmegaMessages[];
extern char* arriveThetaMessages[];

int ccCheckTargetConditionBySkill(ccChar* tp, int sid);
void ccSkillRequest(ccChar* p, ccChar* tp, int sid);
int ccSkillCheckType(int id);
int ccSkillCostCheck(ccChar* p, int sid);
int ccAISysMsgDeleteDelay(unsigned int n, unsigned short s, unsigned short r);
char* getAttributeStr(int atype, int sw);
int ccAISysMsgEntry(ccAI* a, ccAIEntry* p);
void ccAISysMsgWithdrawal(int id);
void ccThAISystemDelete(void*);
ccChar* ccAISysMsgCheckEntryChar(int n);
int ccAISysMsgSend(int name, short, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime);
int ccAISysMsgSendP(int name, short, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, int param, void* ptr);
ccSkillParam* ccGetSkillParam(int id);
ccItemParam* ccGetItemParam(int id);
int ccSkillCheckType(ccSkillParam* param);
int ccCheckGtHack();
// ccChar::CheckCharAttribute; common.h only declares the member for its own unit.
extern "C" int CheckCharAttribute__6ccCharFi(ccChar*, int);
int ccSkillRecoveryCheck(int sid);
void disbandSpc(int spcID);
ccEquipmentParam* ccGetEquipParam(int type, int id);
int ccSkillAttributeCheck(int id);
int ccSkillDamageValue(ccChar* p, ccChar* tp, int sid);
int ccSkillRangeCheck(int sid, float range);
int ccSpcRegistryNum();
int ccAISysMsgReceiveTop(ccAIEntry* receiver, ccAISysMsg* message);
int ccAISysMsgReceiveTail(ccAIEntry* receiver, ccAISysMsg* message);
void ccUseItemRequest(ccChar* cp, ccChar* tp, int itemID, int pn);

char* naviPointNameTable[8] = {
    0,
    "DMY_gate",
    "DMY_merchant1",
    "DMY_merchant2",
    "DMY_merchant3",
    "DMY_merchant4",
    "DMY_merchant5",
    "DMY_merchant6",
};
// job, cautionRange, territory, armsRange, attackRange, stopRange, noTurnRange, healRate, mercy, savingSP
ccAIParam spcAIParam[18] = {
    { 0, 2000.0f, 1500.0f, 180.0f, 150.0f, 30.0f, 100.0f, 50, 1, 0, 0 },
    { 1, 2000.0f, 1000.0f, 200.0f, 100.0f, 80.0f, 100.0f, 40, 0, 0, 0 },
    { 1, 2000.0f, 800.0f, 250.0f, 100.0f, 80.0f, 100.0f, 50, 0, 0, 0 },
    { 1, 2000.0f, 1000.0f, 200.0f, 100.0f, 80.0f, 100.0f, 40, 1, 0, 0 },
    { 2, 2000.0f, 800.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 1, 0, 0 },
    { 4, 2000.0f, 1000.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 0, 0, 0 },
    { 1, 2000.0f, 800.0f, 200.0f, 100.0f, 80.0f, 100.0f, 50, 1, 0, 0 },
    { 0, 2000.0f, 1000.0f, 180.0f, 60.0f, 30.0f, 100.0f, 40, 1, 0, 0 },
    { 3, 2000.0f, 1800.0f, 300.0f, 160.0f, 120.0f, 100.0f, 20, 0, 0, 0 },
    { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 1, 0, 0 },
    { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 1, 0, 0 },
    { 0, 2000.0f, 1500.0f, 180.0f, 60.0f, 30.0f, 100.0f, 40, 1, 0, 0 },
    { 1, 2000.0f, 1000.0f, 200.0f, 100.0f, 80.0f, 100.0f, 20, 1, 0, 0 },
    { 4, 2000.0f, 1000.0f, 300.0f, 160.0f, 120.0f, 100.0f, 40, 1, 0, 0 },
    { 3, 2000.0f, 1000.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 0, 0, 0 },
    { 2, 2000.0f, 1500.0f, 250.0f, 120.0f, 100.0f, 100.0f, 40, 0, 0, 0 },
    { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 1, 0, 0 },
    { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 0, 0, 0 },
};
short spcDebuffPriorityType[3][9] = {
    { -1, -2, 156, 162, 160, 157, 158, 159, 161 },
    { 162, 156, 161, 157, 160, 158, 159, -1, -2 },
    { 159, 161, 160, 157, -1, -2, 156, 158, 162 },
};
short spcBuffPriorityType[3][5] = {
    { -1, 177, -2, 176, 175 },
    { 175, 176, 177, -1, -2 },
    { 177, 176, -1, -2, 175 },
};
short debuffTableIndex[18] = { 0, 2, 0, 1, 0, 2, 0, 1, 1, 1, 0, 0, 1, 2, 2, 1, 0, 2 };
short buffTableIndex[18] = { 0, 2, 0, 0, 2, 2, 0, 2, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0 };
short debuffSkillAbilityTable[6] = { 163, 164, 165, 166, 167, 168 };
short debuffSkillAttributeTable[6] = { 169, 170, 171, 172, 173, 174 };
short buffSkillAbilityTable[6] = { 181, 182, 183, 184, 185, 186 };
short buffSkillAttributeTable[6] = { 187, 188, 189, 190, 191, 192 };
char* attributeStrTbl[8] = {
    "!",
    "?",
    "Earth",
    "Water",
    "Fire",
    "Wood",
    "Thunder",
    "Darkness",
};
char* attributeStrTbl2[8] = {
    "!",
    "?",
    "Wood",
    "Fire",
    "Water",
    "Earth",
    "Darkness",
    "Thunder",
};

// Inferred inline APIs; the names are ours.
static inline void SetMoveRun(ccAI* a, int f)
{
    ((ccSpcChar*)a->bodyPtr)->moveFlag = f;
    ((ccSpcChar*)a->bodyPtr)->runFlag = f;
}

static inline void SetFollowBack(ccAI* a, int f)
{
    a->followSW = f;
    a->goBackFlag = f;
}

static inline void SetBodyMoveRun(ccSpcChar* p, int f)
{
    p->moveFlag = f;
    p->runFlag = f;
}

static inline int SysMsgSendP(int name, int p, int sender, int receiver, int priority, int delayTime, int param, void* ptr)
{
    return ccAISysMsgSendP(name, p, sender, receiver, priority, delayTime, param, ptr);
}

static inline int LevelGap(int target, int self)
{
    return target - self;
}

// Inferred inline helper; the name is ours.
static inline int CountSkillType(ccChar* c, int type)
{
    ccEnemy* e = (ccEnemy*)c;
    int i;
    int n;
    int t;

    n = 0;
    for (i = 0; i < e->skillNum; i++) {
        t = e->skillList[i].skiParam->type;
        if (t & type) {
            n++;
        }
    }
    return n;
}

// This character's ID in the AI message system.
static inline int MsgID(ccAI* a)
{
    return a->sysMsg.id;
}

// Finds a queued message of class n addressed to r.
static inline ccAISysMsg* SearchMsg(unsigned int n, unsigned short r)
{
    return ccAISys->SearchMessage(n, r);
}

// Inferred inline APIs for the per-command acknowledgements; the names are ours.
static inline void SayLine(ccAI* a, char** table)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)a->bodyPtr;
    if (bp->partyFlag == 1) {
        a->ChatMessage(table[a->MessageIndex()], 0, 0, 0);
    }
}

static inline void SkillUseAccept(ccAI* a)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)a->bodyPtr;
    if (bp->partyFlag == 1) {
        switch (a->chatCmd) {
        case 0:
            a->ChatMessage(chatCmdUseAllAttackSkillAcceptMessages[a->MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
            break;
        case 13:
            if ((rand() >> 3) & 7) {
                a->ChatMessage(chatCmdUsePhysicalSkillAcceptMessages[a->MessageIndex()], 0, 0, 0);
            }
            break;
        case 14:
            if ((rand() >> 3) & 7) {
                a->ChatMessage(chatCmdUseMagicSkillAcceptMessages[a->MessageIndex()], 0, 0, 0);
            }
            break;
        }
    }
}

// True when tp (the body when null) is alive with HP under rate percent of its maximum.
static inline int HpUnderRate(ccAI* a, ccChar* tp, float rate)
{
    int result;

    result = 0;
    if (!tp) {
        tp = a->bodyPtr;
    }
    if (tp->condition.dead != 0 && tp->condition.dead != 5) {
        return 0;
    }
    if ((int)(rate * tp->maxHP / 100.0f) > tp->HP) {
        result = 1;
    }
    return result;
}

static inline int SkillOf(ccChar* p)
{
    return p->skillID;
}

static inline ccDummyPosChunk* NaviPoint(char* name)
{
    return (ccDummyPosChunk*)worldman->roottown->ccs->GetChunkAdrsF(name, 0);
}

static inline char* CharName(ccChar* p)
{
    return p->base->name;
}

static inline int TypeOf(ccChar* c)
{
    return c->base->type;
}

static inline ccChar* TargetOf(ccChar* p)
{
    return p->targetChar;
}

static inline ccCondition* ConditionOf(ccChar* p)
{
    return &p->condition;
}

static inline short MaxHPOf(ccChar* c)
{
    return c->maxHP;
}

static inline int LevelOf(ccChar* p)
{
    return p->base->level;
}

static inline int LostHP(int maxHP, int hp)
{
    return maxHP - hp;
}

static inline int DeadOf(ccChar* p)
{
    return p->condition.dead;
}

static inline void CopyMsg(ccAISysMsg* d, ccAISysMsg* s)
{
    d->name = s->name;
    d->param = s->param;
    d->pointer = s->pointer;
    d->state = s->state;
    d->sender = s->sender;
    d->receiver = s->receiver;
    d->priority = s->priority;
    d->deliveryTime = s->deliveryTime;
}

static inline unsigned char GhostOf(ccSpcChar* p)
{
    return p->ghostFlag;
}

static inline short CharID(ccChar* p)
{
    return p->base->id;
}

static inline ccChar* NextCmnd(ccChar* p)
{
    return p->cmndLink;
}

static inline int SkillAt(short* sl, int n)
{
    return sl[n];
}

static inline void DeleteDelay(unsigned int n, int s, int r)
{
    ccAISysMsgDeleteDelay(n, s, r);
}

// HP below which a character with this ID asks for healing in battle.
static inline int HealLine(int maxHP, int id)
{
    return maxHP * spcAIParam[id].healRate / 100;
}

static inline float TargetGap(float* v, ccCharBaseParam* t)
{
    return sqrtf(sceVu0InnerProduct(v, v)) - t->width;
}

inline ccCharBaseParam* ccChar::GetBaseParam()
{
    return base;
}

static inline void OpenChat(ccChar* c, char* m)
{
    ccChat->OpenChat(c, m);
}

// Retail widens the IDs before these calls.
static inline int SysMsgSend(int name, int p, int sender, int receiver, int priority, int delayTime)
{
    return ccAISysMsgSend(name, p, sender, receiver, priority, delayTime);
}

ccAI::ccAI(int spcID)
{
    manualSW = 0;
    followSW = 0;
    targetFlag = 0;
    talkFlag = 0;
    runFlag = 0;
    battleFlag = 0;
    remoteFlag = 0;
    goBackFlag = 0;
    inviteFlag = 0;
    firstTime = 0;
    selfFlag = 0;
    chatCmdFlag = 0;
    strategy = strategyCMD = partyStrategy;
    skillMask = 0;
    chatRequest = 0;
    mode = 0;
    modeOld = 0;
    count = rand() >> 3;
    bodyPtr = 0;
    targetPtr = 0;
    targetPtrCCmd = 0;
    chatText[0] = 0;
    remoteCmd = 0;
    chatCmd = -1;
    chatCmdNew = -1;
    chatCmdSkill = 0;
    arrivalChatCnt = -1;
    chatRequest = 0;
    chatCmdTime = 0;
    atkDellay = 0;
    actType = 95;
    actTime = 0;
    actStep = 0;
    actCnt = 0;
    atkMsgCnt = (rand() >> 3) & 7;
    dmgMsgCnt = ~atkMsgCnt & 7;
    actDummy = 0;
    actSkill = 1;
    lastMarker = 0;
    noMoveCnt = 0;
    gDeg = 0;
    gRotSp = 0x40;
    attackCycle = 0;
    atkTargetCnt = 0;
    detourCnt = 0;
    Imprint(spcID);
    navi.finishFlag = 1;
    sysMsg.id = -1;
    // Greet on arrival, except when re-entering a field or during a gate hack.
    switch (game->area) {
    case 2:
        if (worldman->GetFieldType() != 4 || game->dungeon) {
            break;
        }
    case 1:
        if (!game->areaPrev) {
            if (ccCheckGtHack()) {
                arrivalChatCnt = -1;
            }
            else {
                arrivalChatCnt = 150;
            }
        }
        break;
    case 0:
        arrivalChatCnt = 150;
        break;
    default:
        arrivalChatCnt = -1;
        break;
    }
}
void ccAI::Imprint(int spcID)
{
    param = &spcAIParam[spcID];
}
// Per-frame AI update. The result is only set when the body is alive or a ghost.
int ccAI::Brains()
{
    int result;
    ccSpcChar* bp;
    sceVu0FVECTOR dirc;

    if (!mode) {
        return -1;
    }
    bp = (ccSpcChar*)bodyPtr;
    if (!bp) {
        return -1;
    }
    if ((bp->base->type & 0xFFFF) != 1) {
        distPl = DistanceToTarget(getPartyMenberChar(0));
        if (targetPtr) {
            dircTg = DirectionOfTarget(targetPtr);
        }
    }
    if (talkFlag) {
        sceVu0CopyVector(dirc, bp->dirc);
        ccSetDirc(&dirc[2], DEG2RAD(gDeg), 0x40);
        sceVu0CopyVector(bp->dirc, dirc);
        return 0;
    }
    if (sysMsg.id == -1) {
        SysMsgEntry();
    }
    else {
        ReadSysMsg();
    }
    levelCheck();
    if (bp->partyFlag == 1) {
        ChatCommand();
    }
    else {
        skillMask = 3;
    }
    if (!DeadOf(bp)) {
        if (mode == 6) {
            ChangeMode(1, 0);
        }
    }
    else if ((DeadOf(bp) == 4 || DeadOf(bp) == 5) && GhostOf(bp) != 0) {
        if (mode != 6) {
            ChangeMode(6, 0);
        }
    }
    else {
        goto skip;
    }
    if (manualSW) {
        result = ManualControl();
    }
    else {
        switch (game->area) {
        case 0:
            if (game->field == 13) {
                result = ActInField();
            }
            else {
                result = ActInTown();
            }
            break;
        case 1:
            result = ActInField();
            break;
        case 2:
            result = ActInDungeon();
            break;
        }
    }
skip:
    ChatMessageSender();
    count++;
    if (detourCnt > 0) {
        detourCnt--;
    }
    return result;
}
// Field behaviour for one frame, dispatched on mode.
int ccAI::ActInField()
{
    ccChar* tt;
    ccSpcChar* bp;
    ccCondition* cp;
    sceVu0FVECTOR mp;
    int n;
    float dt;

    bp = (ccSpcChar*)bodyPtr;
    cp = ConditionOf(bp);
    sceVu0CopyVector(mp, bp->pos);
    ChatCommandExecute();
    if (cp->sleep || cp->hold || cp->paralysis) {
        return 0;
    }
    if (ChatCommandHealPlz()) {
        return 0;
    }
    if (ChatCommandDeBuffPlz()) {
        return 0;
    }
    if (ChatCommandBuffPlz()) {
        return 0;
    }
    switch (mode) {
    case 1:
        if (!Reconnoiter() || (!cp->charm && !cp->confusion && bp->partyFlag && (bp->partyFlag != 1 || strategy == 3))) {
            atkTargetCnt = 0;
            if (bp->partyFlag == 1) {
                if (cp->charm || cp->confusion) {
                    if (followSW == 1) {
                        SetBodyMoveRun(bp, 0);
                    }
                }
                else {
                    switch (strategy) {
                    case 3:
                        if (game->inBattle == 0) {
                            if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                                followSW = 1;
                            }
                            if (followSW) {
                                FollowPlayer();
                            }
                            if (goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag) {
                                if ((n = bp->walkRunCnt) == checkPartyMenberNum(CharID(bp)) * 45 + 80) {
                                    DeleteDelay(0x10014, sysMsg.id, sysMsg.id);
                                    n = sysMsg.id;
                                    ccAISysMsgSendP(0x10014, -1, n, n, 0, (rand() >> 3) % 4 * 11, -1, bodyPtr);
                                }
                            }
                        }
                        else {
                            if (goBackFlag != 1 && !CheckBossEntry(0) && game->area == 1 && !(distPl <= 3500.0f)) {
                                SetFollowBack(this, 1);
                                DeleteDelay(0x10013, sysMsg.id, sysMsg.id);
                                {
                                    int id = sysMsg.id;

                                    ccAISysMsgSendP(0x10013, -1, id, id, 0, 40, -1, bodyPtr);
                                }
                            }
                            if (followSW && !goBackFlag) {
                                if (distPl < 280.0f) {
                                    followSW = 0;
                                }
                                if (DistanceToTarget(targetPtr) < param->cautionRange) {
                                    followSW = 0;
                                }
                                if (bp->stopFlag) {
                                    followSW = 0;
                                }
                                if (!followSW) {
                                    SetBodyMoveRun(bp, 0);
                                }
                            }
                            if (followSW || goBackFlag) {
                                FollowPlayer();
                            }
                        }
                        break;
                    default:
                        if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                            followSW = 1;
                        }
                        if (followSW || goBackFlag) {
                            FollowPlayer();
                        }
                        if (game->inBattle == 0 && goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag) {
                            if ((n = bp->walkRunCnt) == checkPartyMenberNum(CharID(bp)) * 45 + 80) {
                                DeleteDelay(0x10014, sysMsg.id, sysMsg.id);
                                n = sysMsg.id;
                                ccAISysMsgSendP(0x10014, -1, n, n, 0, (rand() >> 3) % 4 * 11, -1, bodyPtr);
                            }
                        }
                        break;
                    }
                }
            }
            else if (bp->moveFlag) {
                SetBodyMoveRun(bp, 0);
            }
        }
        break;
    case 2:
        if (!Reconnoiter()) {
            atkTargetCnt = 0;
            if (bp->partyFlag == 1) {
                if (cp->charm || cp->confusion) {
                    if (followSW == 1) {
                        SetBodyMoveRun(bp, 0);
                    }
                }
                else {
                    {
                        switch (strategy) {
                        case 3:
                            if (bp->skillID == 1) {
                                StopNormalAttack();
                            }
                            if (game->inBattle == 0) {
                                if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                                    followSW = 1;
                                }
                                if (followSW) {
                                    FollowPlayer();
                                }
                            }
                            else {
                                if (goBackFlag != 1 && !CheckBossEntry(0) && game->area == 1 && !(distPl <= 3500.0f)) {
                                    SetFollowBack(this, 1);
                                    DeleteDelay(0x10013, sysMsg.id, sysMsg.id);
                                    {
                                        int id = sysMsg.id;

                                        ccAISysMsgSendP(0x10013, -1, id, id, 0, 40, -1, bodyPtr);
                                    }
                                }
                                if (followSW && !goBackFlag) {
                                    if (distPl < 280.0f) {
                                        followSW = 0;
                                    }
                                    if (DistanceToTarget(targetPtr) < param->cautionRange) {
                                        followSW = 0;
                                    }
                                    if (bp->stopFlag) {
                                        followSW = 0;
                                    }
                                    if (!followSW) {
                                        SetBodyMoveRun(bp, 0);
                                    }
                                }
                            }
                            break;
                        default:
                            if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                                followSW = 1;
                            }
                            break;
                        }
                    }
                    if (followSW || goBackFlag) {
                        FollowPlayer();
                    }
                    else {
                        FollowTargetDirc(targetPtr);
                        SetMoveRun(this, 0);
                    }
                }
            }
            else {
                FollowTargetDirc(targetPtr);
            }
        }
        break;
    case 3:
        if (!cp->charm && !cp->confusion) {
            if (bp->partyFlag == 1) {
                if (strategy == 3) {
                    ChangeMode(2, 0);
                    return 0;
                }
                else if (strategy == 2) {
                    if (((ccSpcChar*)getPartyMenberChar(0))->CheckAction(4) && !(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                        ChangeMode(1, 0);
                        return 0;
                    }
                }
                else if (strategy == 1) {
                    tt = TargetOf(getPartyMenberChar(0));
                    if (ccCheckTarget(tt) && (tt->base->type & 0xE0) && tt->condition.dead < 2 && targetPtr != tt && bp->CheckAction(0)) {
                        bp->targetChar = 0;
                        targetPtr = 0;
                        targetFlag = 0;
                    }
                }
            }
            if (goBackFlag) {
                ChangeMode(1, 0);
                return 0;
            }
        }
        if (targetFlag) {
            if (!atkTargetCnt) {
                Reconnoiter();
            }
            if (CheckTarget(targetPtr) && targetPtr->condition.dead < 2) {
                if ((targetPtr->base->type & 0xC0) || strategy == 1 || strategy == 4 || chatCmd == 11 || chatCmd == 5 || DistanceToTarget(targetPtr) <= param->cautionRange) {
                    AttackTarget(targetPtr);
                }
                else {
                    goto lost;
                }
            }
            else if (bp->CheckAction(0)) {
lost:
                atkTargetCnt = 0;
                bp->targetChar = 0;
                targetPtr = 0;
                targetFlag = 0;
                if (bp->moveFlag) {
                    SetBodyMoveRun(bp, 0);
                }
                if (strategy == 4) {
                    ChangeStrategyCMD(strategyCMD);
                }
            }
        }
        else if (bp->skillID < 2) {
            atkTargetCnt = 0;
            if (Reconnoiter()) {
                break;
            }
        }
        attackCycle++;
        break;
    case 4:
        if (goBackFlag) {
            ChangeMode(1, 0);
            return 0;
        }
        if (ccSkillRangeCheck(chatCmdSkill, DistanceToTarget(targetPtr) + 50.0f)) {
            int result = UseSkill(chatCmdSkill, targetPtr);

            if (result == 1) {
                if (firstTime) {
                    firstTime = 0;
                }
                if (targetPtr->base->type & 0xE0) {
                    ChangeMode(3, 0);
                    {
                        int id = sysMsg.id;

                        ccAISysMsgSendP(0x10008, -1, id, id, 0, 0, ccSkillDamageValue(bp, targetPtr, chatCmdSkill), targetPtr);
                    }
                }
                else {
                    ChangeMode(3, 0);
                }
            }
            else if (result == 0) {
                navi.finishFlag = 1;
                if (bp->CheckAction(0)) {
                    targetFlag = 0;
                    targetPtr = 0;
                    bp->targetChar = 0;
                }
                chatCmd = -1;
                chatCmdFlag = 0;
                ChangeMode(3, 0);
            }
        }
        else {
            FollowTarget(targetPtr);
        }
        break;
    case 5:
        if (!cp->charm && !cp->confusion) {
            dt = DistanceToTarget(getPartyMenberChar(0));
            if (!followSW && dt < 150.0f) {
                followSW = 1;
            }
            if (followSW) {
                LeavePlayer();
                if (!((ccSpcChar*)bodyPtr)->moveFlag) {
                    followSW = 0;
                }
            }
            else if (!(dt <= 260.0f)) {
                if (bp->CheckAction(0)) {
                    bp->targetChar = 0;
                }
                targetPtr = 0;
                targetFlag = 0;
                ChangeMode(1, 0);
            }
            else {
                Reconnoiter();
            }
        }
        break;
    case 6:
        if (GhostOf(bp) != 0 && bp->partyFlag == 1) {
            if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                followSW = 1;
            }
            if (followSW) {
                FollowPlayer();
            }
        }
        break;
    }
    return 0;
}
// Inferred inline helpers; the names are ours. In dungeons the party member walks the beacon
// route until it is close to the leader, and only follows once a path to the leader exists.
static inline void FollowLeaderInDungeon(ccAI* ai)
{
    sceVu0FVECTOR a;

    if (ai->navi.finishFlag) {
        ai->FollowPlayer();
    }
    else {
        ai->FollowBeacon();
        if (ai->DistanceToTarget(getPartyMenberChar(0)) <= 150.0f) {
            ai->navi.finishFlag = 1;
        }
        else if (ai->count % 90 == 0) {
            sceVu0CopyVector(a, getPartyMenberChar(0)->pos);
            if (ai->CheckGoalBeaconPos(a)) {
                ai->navi.finishFlag = 1;
            }
        }
    }
}

static inline void FollowBeaconToTarget(ccAI* ai)
{
    sceVu0FVECTOR a;

    ai->FollowBeacon();
    if (ai->DistanceToTarget(ai->targetPtr) <= 150.0f) {
        ai->navi.finishFlag = 1;
    }
    else if (ai->count % 90 == 0) {
        sceVu0CopyVector(a, ai->targetPtr->pos);
        if (ai->CheckGoalBeaconPos(a)) {
            ai->navi.finishFlag = 1;
        }
    }
}

static inline void CheckLeaderPath(ccAI* ai, ccSpcChar* bp)
{
    sceVu0FVECTOR g;
    sceVu0FVECTOR s;

    if (!ai->followSW && !(ai->DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
        if (ai->CheckEyeLineToTarget(getPartyMenberChar(0))) {
            sceVu0CopyVector(s, bp->pos);
            sceVu0CopyVector(g, getPartyMenberChar(0)->pos);
            if (ai->navi.PathFindingInDungeon(s, g)) {
                ai->followSW = 1;
            }
        }
        else {
            ai->followSW = 1;
        }
    }
}

// Dungeon behaviour for one frame, dispatched on mode.
int ccAI::ActInDungeon()
{
    ccChar* tt;
    ccSpcChar* bp;
    ccCondition* cp;
    sceVu0FVECTOR mp;
    int n;
    float dt;

    bp = (ccSpcChar*)bodyPtr;
    cp = ConditionOf(bodyPtr);
    sceVu0CopyVector(mp, bp->pos);
    ChatCommandExecute();
    if (cp->sleep || cp->hold || cp->paralysis) {
        return 0;
    }
    if (ChatCommandHealPlz()) {
        return 0;
    }
    if (ChatCommandDeBuffPlz()) {
        return 0;
    }
    if (ChatCommandBuffPlz()) {
        return 0;
    }
    switch (mode) {
    case 1:
        if (!Reconnoiter() || (!cp->charm && !cp->confusion && bp->partyFlag && (bp->partyFlag != 1 || strategy == 3))) {
            atkTargetCnt = 0;
            if (bp->partyFlag == 1) {
                if (cp->charm || cp->confusion) {
                    if (followSW == 1) {
                        SetBodyMoveRun(bp, 0);
                    }
                }
                else {
                    switch (strategy) {
                    case 3:
                        if (game->inBattle == 0) {
                            CheckLeaderPath(this, bp);
                            FollowLeaderInDungeon(this);
                            if (goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag) {
                                if ((n = bp->walkRunCnt) == checkPartyMenberNum(CharID(bp)) * 45 + 80) {
                                    DeleteDelay(0x10014, sysMsg.id, sysMsg.id);
                                    n = sysMsg.id;
                                    ccAISysMsgSendP(0x10014, -1, n, n, 0, (rand() >> 3) % 4 * 11, -1, bp);
                                }
                            }
                        }
                        else {
                            if (followSW) {
                                if (distPl < 280.0f) {
                                    followSW = 0;
                                }
                                if (DistanceToTarget(targetPtr) < param->cautionRange) {
                                    followSW = 0;
                                }
                                if (bp->stopFlag) {
                                    followSW = 0;
                                }
                                if (!followSW) {
                                    SetBodyMoveRun(bp, 0);
                                }
                            }
                            if (followSW) {
                                FollowLeaderInDungeon(this);
                            }
                        }
                        break;
                    default:
                        CheckLeaderPath(this, bp);
                        if (followSW || goBackFlag) {
                            FollowLeaderInDungeon(this);
                        }
                        if (game->inBattle == 0 && goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag) {
                            if ((n = bp->walkRunCnt) == checkPartyMenberNum(CharID(bp)) * 45 + 80) {
                                DeleteDelay(0x10014, sysMsg.id, sysMsg.id);
                                n = sysMsg.id;
                                ccAISysMsgSendP(0x10014, -1, n, n, 0, (rand() >> 3) % 4 * 11, -1, bp);
                            }
                        }
                        break;
                    }
                }
            }
            else if (bp->moveFlag) {
                SetBodyMoveRun(bp, 0);
            }
        }
        break;
    case 2:
        if (!Reconnoiter()) {
            atkTargetCnt = 0;
            if (bp->partyFlag == 1) {
                if (cp->charm || cp->confusion) {
                    if (followSW == 1) {
                        SetBodyMoveRun(bp, 0);
                    }
                }
                else {
                    switch (strategy) {
                    case 3:
                        if (bp->skillID == 1) {
                            StopNormalAttack();
                        }
                        if (game->inBattle == 0) {
                            if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                                followSW = 1;
                            }
                            if (followSW) {
                                FollowPlayer();
                            }
                        }
                        else if (followSW && !goBackFlag) {
                            if (distPl < 280.0f) {
                                followSW = 0;
                            }
                            if (DistanceToTarget(targetPtr) < param->cautionRange) {
                                followSW = 0;
                            }
                            if (bp->stopFlag) {
                                followSW = 0;
                            }
                            if (!followSW) {
                                SetBodyMoveRun(bp, 0);
                            }
                        }
                        break;
                    default:
                        if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                            followSW = 1;
                        }
                        break;
                    }
                    if (followSW || goBackFlag) {
                        FollowPlayer();
                    }
                    else {
                        FollowTargetDirc(targetPtr);
                        SetMoveRun(this, 0);
                    }
                }
            }
            else {
                FollowTargetDirc(targetPtr);
            }
        }
        break;
    case 3:
        if (!cp->charm && !cp->confusion) {
            if (bp->partyFlag == 1) {
                if (strategy == 3) {
                    ChangeMode(2, 0);
                    return 0;
                }
                else if (strategy == 2) {
                    if (((ccSpcChar*)getPartyMenberChar(0))->CheckAction(4) && !(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                        ChangeMode(1, 0);
                        return 0;
                    }
                }
                else if (strategy == 1) {
                    tt = TargetOf(getPartyMenberChar(0));
                    if (ccCheckTarget(tt) && (tt->base->type & 0xE0) && tt->condition.dead < 2 && targetPtr != tt && bp->CheckAction(0)) {
                        bp->targetChar = 0;
                        targetPtr = 0;
                        targetFlag = 0;
                    }
                }
            }
            if (goBackFlag) {
                ChangeMode(1, 0);
                return 0;
            }
        }
        if (targetFlag) {
            if (ccCheckTarget(targetPtr) && targetPtr->condition.dead < 2) {
                AttackTarget(targetPtr);
            }
            else if (bp->CheckAction(0)) {
                atkTargetCnt = 0;
                bp->targetChar = 0;
                targetPtr = 0;
                targetFlag = 0;
                if (strategy == 4) {
                    ChangeStrategyCMD(strategyCMD);
                }
            }
        }
        else if (bp->skillID < 2 && Reconnoiter()) {
            break;
        }
        attackCycle++;
        break;
    case 4:
        if (goBackFlag) {
            ChangeMode(1, 0);
            return 0;
        }
        if (!chatCmdSkill || ccCheckTarget(targetPtr) == 0) {
            ChangeMode(3, 0);
            return 0;
        }
        if (ccSkillRangeCheck(chatCmdSkill, DistanceToTarget(targetPtr) + 50.0f)) {
            int result = UseSkill(chatCmdSkill, targetPtr);

            if (result == 1) {
                if (firstTime) {
                    firstTime = 0;
                }
                if (targetPtr->base->type & 0xE0) {
                    ChangeMode(3, 0);
                    {
                        int id = sysMsg.id;

                        ccAISysMsgSendP(0x10008, -1, id, id, 0, 0, ccSkillDamageValue(bp, targetPtr, chatCmdSkill), targetPtr);
                    }
                }
                else {
                    ChangeMode(3, 0);
                }
            }
            else if (result == 0) {
                navi.finishFlag = 1;
                if (bp->CheckAction(0)) {
                    targetFlag = 0;
                    targetPtr = 0;
                    bp->targetChar = 0;
                }
                chatCmd = -1;
                chatCmdFlag = 0;
                ChangeMode(3, 0);
            }
        }
        else if (navi.finishFlag) {
            FollowTarget(targetPtr);
        }
        else {
            FollowBeaconToTarget(this);
        }
        break;
    case 5:
        if (!cp->charm && !cp->confusion) {
            dt = DistanceToTarget(getPartyMenberChar(0));
            if (!followSW && dt < 150.0f) {
                followSW = 1;
            }
            if (followSW) {
                if (navi.finishFlag) {
                    LeavePlayer();
                }
                else {
                    FollowBeacon();
                }
                if (!((ccSpcChar*)bodyPtr)->moveFlag) {
                    followSW = 0;
                }
            }
            else if (!(dt <= 260.0f)) {
                if (bp->CheckAction(0)) {
                    bp->targetChar = 0;
                }
                targetPtr = 0;
                targetFlag = 0;
                ChangeMode(1, 0);
            }
            else {
                Reconnoiter();
            }
        }
        break;
    case 6:
        if (bp->partyFlag == 1) {
            if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                followSW = 1;
            }
            if (followSW) {
                FollowPlayer();
            }
        }
        break;
    }
    return 0;
}
// Town behaviour for one frame: party members wander between landmarks and shops, rejoin the
// leader, or leave the party.
int ccAI::ActInTown()
{
    ccSpcChar* bp;
    ccSpcChar* leaderPtr;
    sceVu0FVECTOR mp;
    sceVu0FVECTOR tp;
    float dd;
    float dt;
    int n;
    int i;
    ccDummyPosChunk* dp;

    bp = (ccSpcChar*)bodyPtr;
    sceVu0CopyVector(mp, bp->pos);
    leaderPtr = (ccSpcChar*)getPartyMenberChar(0);
    if (bp->recallFlag && bp->partyFlag < 0) {
        if (bp->actNum != 12 && bp->actNum != 13 && bp->actNum != 14) {
            bp->recallFlag = 0;
            bp->partyFlag = 1;
            actTypeOld = actType;
            actType = 3;
            actCnt = 0;
            navi.finishFlag = 1;
        }
    }
    if (bp->partyFlag == -1) {
        if (bp->actNum != 12 && bp->actNum != 13 && bp->actNum != 14) {
            bp->partyFlag = -2;
            actTime = 0;
            actTypeOld = actType;
            actType = 2;
            actCnt = 0;
            navi.finishFlag = 1;
            chatCmd = -1;
            chatCmdFlag = 0;
            if (ccSpcRegistryNum() == 5) {
                SetBodyMoveRun(bp, 0);
                actTypeOld = actType;
                actType = 1;
                actCnt = 0;
                actTime = (rand() >> 3) % 10 * 4 + 30;
                ChatMessage(byebyeMessages[MessageIndex()], 0, 0, 0);
            }
        }
    }
    if (chatCmdFlag > 0) {
        switch (chatCmd) {
        case 9:
            if (actType != 3 && actType != 94 && actType != 97) {
                navi.finishFlag = 1;
                actType = 3;
                ChangeMode(1, 0);
            }
            break;
        case 12:
            if (actType) {
                navi.finishFlag = 1;
                actType = 0;
                ChangeMode(1, 0);
            }
            chatCmd = -1;
            chatCmdFlag = 0;
            break;
        }
    }
    switch (mode) {
    case 1:
        switch (actType) {
        case 0:
            SetBodyMoveRun(bp, 0);
            actTime = (rand() >> 3) % 10 * 30 + 30;
            actTypeOld = actType;
            actType = 99;
            actCnt = 0;
            break;
        case 1:
            if (--actTime <= 0) {
                bp->TransferOut();
                actTypeOld = actType;
                actType = 98;
                actCnt = 0;
            }
            break;
        case 2:
            if (navi.finishFlag) {
                TownNavigator(tp, mp, 1);
            }
            if (MoveP2P(mp, naviMapPtr[navi.route[navi.landmark]].pos, 1) < 50.0f) {
                navi.landmark++;
                if (navi.step <= navi.landmark) {
                    navi.finishFlag = 1;
                    SetBodyMoveRun(bp, 0);
                    actTypeOld = actType;
                    actType = 1;
                    actCnt = 0;
                    actTime = (rand() >> 3) % 10 * 4 + 30;
                    ChatMessage(byebyeMessages[MessageIndex()], 0, 0, 0);
                }
            }
            if (noMoveCnt > 200) {
                noMoveCnt = 0;
                navi.finishFlag = 1;
            }
            break;
        case 3:
            if (ccCheckTarget(leaderPtr) == 0) {
                navi.finishFlag = 1;
                actType = 0;
            }
            else if (((ccSpcChar*)bodyPtr)->partyFlag != 1) {
                navi.finishFlag = 1;
                actType = 0;
            }
            else if (DistanceToTarget(leaderPtr) <= 200.0f) {
                navi.finishFlag = 1;
                lastMarker = navi.name;
                sceVu0CopyVector(tp, leaderPtr->pos);
                SetTargetPosDirc(tp);
                if (leaderPtr->stopFlag) {
                    SetBodyMoveRun(bp, 0);
                }
                actTime = 0;
                actTypeOld = actType;
                actType = 94;
                actCnt = 0;
                followSW = 1;
                if (inviteFlag) {
                    ChatMessageReencounter();
                    inviteFlag = 0;
                }
            }
            else {
                if (navi.finishFlag) {
                    sceVu0CopyVector(tp, leaderPtr->pos);
                    TownNavigatorPos(mp, tp);
                }
                else {
                    navi.GetDestination(tp);
                    dd = MoveP2P(mp, tp, 1);
                    if (dd < 150.0f) {
                        if (!navi.finishFlag) {
                            navi.landmark++;
                        }
                        if (navi.step <= navi.landmark) {
                            navi.finishFlag = 1;
                            lastMarker = navi.name;
                            sceVu0CopyVector(tp, leaderPtr->pos);
                            i = navi.step - 1;
                            if (navi.route[i] == ccNaviSearchNearLandmark(tp)) {
                                if (!(DistanceToTarget(leaderPtr) <= 200.0f)) {
                                    actTime = 0;
                                    actTypeOld = actType;
                                    actType = 94;
                                    actCnt = 0;
                                    followSW = 1;
                                    if (inviteFlag) {
                                        ChatMessageReencounter();
                                        inviteFlag = 0;
                                    }
                                }
                            }
                            else {
                                sceVu0CopyVector(tp, leaderPtr->pos);
                                TownNavigatorPos(mp, tp);
                            }
                        }
                    }
                }
                if (noMoveCnt > 200) {
                    navi.finishFlag = 1;
                    noMoveCnt = 0;
                }
                navi.DispNaviRoute(bp->SpcListNum);
            }
            break;
        case 4:
            ccNaviGetLandmarkPos(tp, actDummy);
            if (MoveP2P(mp, tp, 1) < 50.0f) {
                SetBodyMoveRun(bp, 0);
                actTime = (rand() >> 3) % 10 * 30 + 30;
                actTypeOld = actType;
                actType = 99;
                actCnt = 0;
            }
            if (noMoveCnt > 200) {
                noMoveCnt = 0;
                actDummy = ccNaviSearchNearLandmarkN(mp, 3);
            }
            break;
        case 5:
            if (navi.finishFlag) {
                noMoveCnt = 0;
                TownNavigator(tp, mp, 2);
                if (lastMarker != 2) {
                    ChatMessage(gotoWeaponShopMessages[MessageIndex()], 0, 0, 0);
                }
            }
            goto move;
        case 6:
            if (navi.finishFlag) {
                noMoveCnt = 0;
                TownNavigator(tp, mp, 3);
                if (lastMarker != 3) {
                    ChatMessage(gotoMagicShopMessages[MessageIndex()], 0, 0, 0);
                }
            }
            goto move;
        case 7:
            if (navi.finishFlag) {
                noMoveCnt = 0;
                TownNavigator(tp, mp, 6);
                if (lastMarker != 6) {
                    ChatMessage(gotoRecordShopMessages[MessageIndex()], 0, 0, 0);
                }
            }
            goto move;
        case 8:
            if (navi.finishFlag) {
                noMoveCnt = 0;
                TownNavigator(tp, mp, 4);
                if (lastMarker != 4) {
                    ChatMessage(gotoGoodsShopMessages[MessageIndex()], 0, 0, 0);
                }
            }
            goto move;
        case 9:
            if (navi.finishFlag) {
                noMoveCnt = 0;
                TownNavigator(tp, mp, 5);
                if (lastMarker != 5) {
                    ChatMessage(gotoFairyShopMessages[MessageIndex()], 0, 0, 0);
                }
            }
            goto move;
        case 10:
            if (navi.finishFlag) {
                ccNaviGetLandmarkPos(tp, (rand() >> 3) % (landMarkNum - 1) + 1);
                navi.RouteSearchByMap(mp, tp);
                ChatMessage(gotoEtcMessages[MessageIndex()], 0, 0, 0);
                noMoveCnt = 0;
            }
            goto move;
        case 11:
            if (--actTime <= 0) {
                actTime = 10;
                actTypeOld = actType;
                actType = 99;
                actCnt = 0;
            }
            break;
        case 12:
            ccNaviGetLandmarkPos(tp, actDummy);
            if (MoveP2P(mp, tp, 1) < 50.0f) {
                SetBodyMoveRun(bp, 0);
                actTime = (rand() >> 3) % 10 * 30 + 30;
                actTypeOld = actType;
                actType = 99;
                actCnt = 0;
            }
            if (noMoveCnt > 200) {
                noMoveCnt = 0;
                actDummy = ccNaviSearchNearLandmarkN(mp, 3);
            }
            break;
        case 20:
move:
            navi.GetDestination(tp);
            dd = MoveP2P(mp, tp, 1);
            if (dd < 2.0f * ((ccSpcParam*)bodyPtr->personality)->velocity) {
                if (!navi.finishFlag) {
                    navi.landmark++;
                }
                if (navi.step <= navi.landmark) {
                    navi.finishFlag = 1;
                    lastMarker = navi.name;
                    n = navi.name;
                    if (n) {
                        dp = NaviPoint(naviPointNameTable[n]);
                        SetTargetPosDirc(dp->pos);
                    }
                    SetBodyMoveRun(bp, 0);
                    actTime = (rand() >> 3) % 15 * 30 + 100;
                    actTypeOld = actType;
                    actType = 11;
                    actCnt = 0;
                }
            }
            navi.DispNaviRoute(bp->SpcListNum);
            if (noMoveCnt > 200) {
                navi.finishFlag = 1;
                noMoveCnt = 0;
                actTypeOld = actType;
                actType = 12;
                actCnt = 0;
                actDummy = ccNaviSearchNearLandmark(mp);
            }
            break;
        case 94:
            if (ccCheckTarget(leaderPtr) == 0) {
                navi.finishFlag = 1;
                actType = 0;
            }
            else if (((ccSpcChar*)bodyPtr)->partyFlag != 1) {
                navi.finishFlag = 1;
                actType = 0;
            }
            else {
                FollowTargetTown(leaderPtr);
                if (DistanceToTarget(leaderPtr) < 150.0f) {
                    if (leaderPtr->stopFlag) {
                        SetBodyMoveRun(bp, 0);
                    }
                    followSW = 0;
                    navi.finishFlag = 1;
                    noMoveCnt = 0;
                    actTime = 0;
                    actTypeOld = actType;
                    actType = 97;
                    actCnt = 0;
                }
                if (noMoveCnt > 200 && !(DistanceToTarget(leaderPtr) <= 500.0f)) {
                    followSW = 0;
                    navi.finishFlag = 1;
                    noMoveCnt = 0;
                    actTypeOld = actType;
                    actType = 3;
                    actCnt = 0;
                }
            }
            break;
        case 95:
            SetBodyMoveRun(bp, 0);
            actTime = 100;
            actTypeOld = actType;
            actType = 96;
            actCnt = 0;
            break;
        case 96:
            if (bp->actNum != 13 || --actTime <= 0) {
                if (distPl < 280.0f) {
                    actTypeOld = actType;
                    actCnt = 0;
                    if (inviteFlag && bp->CheckAction(1)) {
                        ChatMessageReencounter();
                        inviteFlag = 0;
                        actTime = 0;
                        actType = 94;
                        followSW = 1;
                    }
                    else {
                        actTime = 100;
                        actType = 99;
                        followSW = 0;
                    }
                }
                else if (inviteFlag) {
                    actTime = 0;
                    actTypeOld = actType;
                    actType = 3;
                    actCnt = 0;
                }
                else {
                    actTime = 10;
                    actTypeOld = actType;
                    actType = 99;
                    followSW = 0;
                    actCnt = 0;
                }
            }
            break;
        case 97:
            if (ccCheckTarget(getPartyMenberChar(0)) == 0) {
                navi.finishFlag = 1;
                actType = 0;
            }
            else if (((ccSpcChar*)bodyPtr)->partyFlag != 1) {
                navi.finishFlag = 1;
                actType = 0;
            }
            else {
                FollowPlayer();
                if (noMoveCnt > 200 && !(distPl <= 500.0f)) {
                    followSW = 0;
                    navi.finishFlag = 1;
                    noMoveCnt = 0;
                    actTypeOld = actType;
                    actType = 3;
                    actCnt = 0;
                }
            }
            break;
        case 98:
            break;
        case 99:
            if (--actTime <= 0) {
                n = (rand() >> 3) % 6 + 5;
                if (bodyPtr->base->id == 1 && n == 7) {
                    actTime = 1;
                }
                else if (actTypeOld == n) {
                    actTime = 1;
                }
                else {
                    actTime = 0;
                    actTypeOld = actType;
                    actType = n;
                    actCnt = 0;
                }
            }
            break;
        case 100:
            if (bp->actNum == 2) {
                actTime = 0;
                actTypeOld = actType;
                actType = 0;
                actCnt = 0;
            }
            break;
        case 101:
            if (actTypeOld == 97 || --actTime <= 0) {
                actTime = 0;
                actType = actTypeOld;
                actCnt = 0;
            }
            break;
        }
        actCnt++;
        sceVu0CopyVector(tp, bodyPtr->pos);
        if (((ccSpcChar*)bodyPtr)->moveFlag && (int)(tp[0] - posOld[0]) == 0 && (int)(tp[1] - posOld[1]) == 0) {
            if (noMoveCnt < 0x7FFF) {
                noMoveCnt++;
            }
        }
        sceVu0CopyVector(posOld, bodyPtr->pos);
        break;
    case 5:
        dt = DistanceToTarget(getPartyMenberChar(0));
        if (!followSW && dt < 150.0f) {
            followSW = 1;
        }
        if (followSW) {
            LeavePlayer();
            if (!(dt < 170.0f)) {
                if (((ccSpcChar*)bodyPtr)->CheckAction(2)) {
                    sceVu0CopyVector(mp, bodyPtr->dirc);
                    mp[2] = DEG2RAD(RAD2DEG(mp[2]) + 0x8000);
                    sceVu0CopyVector(bodyPtr->dirc, mp);
                    SetMoveRun(this, 0);
                    followSW = 0;
                }
            }
        }
        else if (!(dt <= 260.0f)) {
            if (bp->CheckAction(0)) {
                bp->targetChar = 0;
            }
            targetPtr = 0;
            targetFlag = 0;
            ChangeMode(1, 0);
        }
        break;
    }
    return 0;
}
// Runs the scripted remote command; remoteFlag stays set while the command is in progress.
int ccAI::ManualControl()
{
    ccSpcChar* sp;
    sceVu0FVECTOR dirc;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR tp;
    float dd;
    int rflag;

    sp = (ccSpcChar*)bodyPtr;
    sceVu0CopyVector(dirc, sp->dirc);
    sceVu0CopyVector(pos, sp->pos);
    switch (remoteCmd) {
    case 0:
        SetBodyMoveRun(sp, 0);
        ccSetDirc(&dirc[2], DEG2RAD(gDeg), gRotSp);
        if (sp->stopFlag & (gDeg == RAD2DEG(dirc[2]))) {
            remoteFlag = 0;
        }
        else {
            remoteFlag = 1;
        }
        sceVu0CopyVector(sp->dirc, dirc);
        break;
    case 1:
    case 2:
        if (remoteCmd == 2) {
            rflag = 0;
        }
        else {
            rflag = 1;
        }
        if (gPoint == -1) {
            dd = MoveP2P(pos, gPos, rflag);
            if (dd < 50.0f) {
                SetBodyMoveRun(sp, 0);
                remoteCmd = 0;
                remoteFlag = 1;
                gDeg = RAD2DEG(dirc[2]);
            }
        }
        else {
            if (gPoint != -2) {
                TownNavigatorPoint(gPos, pos, gPoint);
                gPoint = -2;
            }
            navi.GetDestination(tp);
            dd = MoveP2P(pos, tp, rflag);
            if (dd < 50.0f) {
                if (!navi.finishFlag) {
                    navi.landmark++;
                }
                if (navi.step <= navi.landmark) {
                    navi.finishFlag = 1;
                    lastMarker = navi.name;
                    SetBodyMoveRun(sp, 0);
                    remoteCmd = 0;
                    remoteFlag = 1;
                    gDeg = RAD2DEG(dirc[2]);
                }
            }
        }
        break;
    case 3:
        if (sp->actNum == 2) {
            remoteCmd = 0;
            remoteFlag = 0;
        }
        else if (sp->actNum == 14) {
            sp->TransferIn();
            remoteFlag = 1;
        }
        else {
            remoteFlag = 1;
        }
        break;
    case 4:
        if (sp->actNum == 14) {
            remoteCmd = 0;
            remoteFlag = 0;
        }
        else if (sp->actNum != 12) {
            sp->TransferOut();
            remoteFlag = 1;
        }
        else {
            remoteFlag = 1;
        }
        break;
    case 5:
        if (sp->actNum != 14) {
            if (sp->actNum != 12) {
                sp->TransferOut();
                if (sp->partyFlag == 1) {
                    resignParty(sp->base->id);
                }
                else {
                    disbandSpc(sp->base->id);
                }
                sp->partyFlag = -2;
                remoteFlag = 1;
            }
            else {
                remoteFlag = 1;
            }
        }
        break;
    case 6:
        if (sp->actNum != 14) {
            sp->actNum = 14;
            sp->actNumOld = -1;
        }
        sp->transparency = 0.0f;
        sp->setTransparency = 0.0f;
        sp->cloak = 0.0f;
        remoteCmd = 0;
        remoteFlag = 0;
        break;
    case 7:
        if (sp->actNum == 14) {
            sp->actNum = 2;
            sp->actNumOld = -1;
            if (sp->condition.dead == 0 || sp->condition.dead == 5) {
                sp->bodyHit.HitEnable();
            }
        }
        sp->transparency = 1.0f;
        sp->setTransparency = 1.0f;
        sp->cloak = 1.0f;
        sp->dispSW = 1;
        remoteCmd = 0;
        remoteFlag = 0;
        break;
    }
    return 0;
}
void ccAI::SetDircZ(unsigned short dd)
{
    ccChar* p;
    sceVu0FVECTOR d;

    p = bodyPtr;
    sceVu0CopyVector(d, p->dirc);
    gDeg = dd;
    d[2] = DEG2RAD(dd);
    sceVu0CopyVector(p->dirc, d);
}
// Keeps formation behind the party leader: walks or runs to match, stops when close, and
// detours around obstacles as FollowTarget does.
void ccAI::FollowPlayer()
{
    short angle;
    float dd;
    float xx;
    float yy;
    float dist;
    sceVu0FVECTOR tp;
    sceVu0FVECTOR pp;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR dirc;
    ccSpcChar* bp;
    ccSpcChar* lp;

    lp = (ccSpcChar*)getPartyMenberChar(0);
    bp = (ccSpcChar*)bodyPtr;
    if (ccCheckTarget(lp) == 0) {
        SetBodyMoveRun(bp, 0);
        followSW = 0;
        goBackFlag = 0;
        return;
    }
    sceVu0CopyVector(posP, bp->posP);
    sceVu0CopyVector(dirc, bp->dirc);
    if (bp->moveFlag) {
        // Aim for this member's slot, offset from the leader's facing by party position.
        sceVu0CopyVector(pp, lp->dirc);
        angle = RAD2DEG(pp[2]);
        dd = DEG2RAD(angle + fpAngleOffset[checkPartyMenberNum(bp->base->id)]);
        ClearVector(tp);
        tp[0] += 200.0f * sinf(dd);
        tp[1] -= 200.0f * cosf(dd);
        xx = tp[0] - posP[0];
        yy = tp[1] - posP[1];
        dd = atan2f(yy, xx);
        angle = RAD2DEG(dd);
        dd = DEG2RAD(angle + 0x4000);
        sceVu0SubVector(tp, tp, posP);
        tp[2] = 0.0f;
        dist = sqrtf(sceVu0InnerProduct(tp, tp));
        if (distPl > 200.0f) {
            dirc[2] = dd;
        }
    }
    else {
        dist = distPl;
    }
    switch (game->area) {
    case 2:
        if (CheckFrontObstacle(dirc[2])) {
            sceVu0FVECTOR s;
            sceVu0FVECTOR g;

            sceVu0CopyVector(s, bp->pos);
            sceVu0CopyVector(g, lp->pos);
            if (navi.PathFindingInDungeon(s, g) > 0) {
                return;
            }
            if (bp->moveFlag) {
                SetBodyMoveRun(bp, 0);
            }
            return;
        }
        break;
    case 1: {
        int n;
        sceVu0FVECTOR g;

        sceVu0CopyVector(g, lp->pos);
        n = CheckFrontObstacleF(g);
        if (n > 0) {
            if (detourCnt <= 0) {
                dirc[2] = aiOpenDirc;
                sceVu0CopyVector(bp->dirc, dirc);
                if (n == 2) {
                    detourCnt = 60;
                }
                else if (detourCnt <= 0) {
                    detourCnt = 30;
                }
            }
            else if (n == 2) {
                detourCnt = 60;
            }
        }
        else if (n == 0 && detourCnt > 5) {
            detourCnt = 5;
        }
        break;
    }
    }
    if (bp->moveFlag) {
        if (dist < 70.0f || distPl < fpOkRange) {
            goBackFlag = 0;
            if (lp->moveFlag == 1 && !lp->runFlag && dist > 20.0f) {
                bp->runFlag = 0;
            }
            else {
                sceVu0CopyVector(pp, lp->dirc);
                dirc[2] = pp[2];
                SetBodyMoveRun(bp, 0);
            }
        }
        else {
            bp->moveFlag = 1;
            if (dist < 50.0f && bp->runFlag == 1) {
                bp->runFlag = 0;
            }
            else if (dist > 250.0f && !bp->runFlag && (!lp->moveFlag || lp->runFlag == 1)) {
                bp->runFlag = 1;
            }
        }
    }
    else if (dist > 280.0f) {
        if (bp->CheckAction(1)) {
            bp->moveFlag = 1;
            if (!lp->moveFlag || lp->runFlag == 1) {
                bp->runFlag = 1;
            }
            if (dist > 350.0f) {
                bp->runFlag = 1;
            }
        }
    }
    else {
        goBackFlag = 0;
        bp->moveFlag = 0;
    }
    if (detourCnt <= 0) {
        sceVu0CopyVector(bp->dirc, dirc);
    }
}
// Backs away from the party leader until about 260 units apart.
void ccAI::LeavePlayer()
{
    float dd;
    float dist;
    sceVu0FVECTOR tp;
    sceVu0FVECTOR pp;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR dirc;
    ccSpcChar* bp;
    ccSpcChar* lp;

    lp = (ccSpcChar*)getPartyMenberChar(0);
    bp = (ccSpcChar*)bodyPtr;
    if (ccCheckTarget(lp) == 0) {
        SetBodyMoveRun(bp, 0);
        followSW = 0;
        goBackFlag = 0;
        return;
    }
    sceVu0CopyVector(posP, bp->posP);
    sceVu0CopyVector(dirc, bp->dirc);
    sceVu0CopyVector(posP, bp->posP);
    sceVu0CopyVector(tp, lp->posP);
    sceVu0SubVector(pp, posP, tp);
    dd = DEG2RAD(RAD2DEG(atan2f(pp[1], pp[0])) + 0x4000);
    dist = distPl;
    if (bp->moveFlag) {
        if (dist < 200.0f) {
            dirc[2] = dd;
        }
    }
    else {
        dirc[2] = dd;
    }
    switch (game->area) {
    case 2:
        if (CheckFrontObstacle(dirc[2])) {
            sceVu0CopyVector(posP, bp->pos);
            sceVu0CopyVector(tp, lp->pos);
            sceVu0SubVector(pp, posP, tp);
            sceVu0Normalize(pp, pp);
            sceVu0ScaleVector(pp, pp, 280.0f);
            if (navi.PathFindingInDungeon(posP, pp)) {
                return;
            }
            if (bp->moveFlag) {
                SetBodyMoveRun(bp, 0);
            }
            return;
        }
    default:
        if (bp->moveFlag) {
            if (dist > 260.0f) {
                goBackFlag = 0;
                dirc[2] = DEG2RAD(RAD2DEG(dirc[2]) + 0x7FFF + 1);
                sceVu0CopyVector(bp->dirc, dirc);
                SetBodyMoveRun(bp, 0);
            }
        }
        else if (dist < 150.0f && bp->CheckAction(1)) {
            bp->moveFlag = 1;
        }
        if (bp->moveFlag) {
            sceVu0CopyVector(bp->dirc, dirc);
        }
        break;
    }
}
// Faces target and starts or stops moving toward it, detouring around obstacles: by path
// finding in dungeons, by the open direction CheckFrontObstacleF reports on fields.
void ccAI::FollowTarget(ccChar* target)
{
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR dirc;
    short ds;

    if (ccCheckTarget(target) != 0) {
        sceVu0CopyVector(posP, bodyPtr->posP);
        sceVu0CopyVector(dirc, bodyPtr->dirc);
        sceVu0CopyVector(tp, target->pos);
        ccTransPosW2P(tp, tp);
        sceVu0SubVector(ap, tp, posP);
        ds = RAD2DEG(atan2f(ap[1], ap[0]));
        ds += 0x4000;
        dircTg = DEG2RAD(ds);
        ap[2] = 0.0f;
        distTg = (int)(sqrtf(sceVu0InnerProduct(ap, ap)) - bodyPtr->GetBaseParam()->width - target->GetBaseParam()->width);
        if (((ccSpcChar*)bodyPtr)->CheckAction(2) && distTg > param->noTurnRange) {
            dirc[2] = dircTg;
        }
        switch (game->area) {
        case 2:
            if (CheckFrontObstacle(dirc[2])) {
                sceVu0FVECTOR s;
                sceVu0FVECTOR g;

                sceVu0CopyVector(s, bodyPtr->pos);
                sceVu0CopyVector(g, target->pos);
                if (navi.PathFindingInDungeon(s, g)) {
                    return;
                }
                if (((ccSpcChar*)bodyPtr)->moveFlag) {
                    SetMoveRun(this, 0);
                }
                return;
            }
            break;
        case 1: {
            int n;
            sceVu0FVECTOR g;

            sceVu0CopyVector(g, target->pos);
            n = CheckFrontObstacleF(g);
            if (n > 0) {
                if (detourCnt <= 0) {
                    dirc[2] = aiOpenDirc;
                    sceVu0CopyVector(bodyPtr->dirc, dirc);
                    if (n == 2) {
                        detourCnt = 60;
                    }
                    else if (detourCnt <= 0) {
                        detourCnt = 30;
                    }
                }
                else if (n == 2) {
                    detourCnt = 60;
                }
            }
            else if (n == 0 && detourCnt > 5) {
                detourCnt = 5;
            }
            break;
        }
        }
        if (bodyPtr->skillID <= 1 && detourCnt <= 0) {
            sceVu0CopyVector(bodyPtr->dirc, dirc);
        }
        if (mode == 2) {
            if (((ccSpcChar*)bodyPtr)->moveFlag) {
                if (distTg < param->stopRange) {
                    SetMoveRun(this, 0);
                    return;
                }
                if (DistanceToTarget(getPartyMenberChar(0)) >= param->territory) {
                    SetMoveRun(this, 0);
                    return;
                }
                ((ccSpcChar*)bodyPtr)->runFlag = 1;
                return;
            }
            if (((ccSpcChar*)bodyPtr)->CheckAction(1) && (distTg > param->stopRange || DistanceToTarget(getPartyMenberChar(0)) < param->territory)) {
                ((ccSpcChar*)bodyPtr)->moveFlag = 1;
                ((ccSpcChar*)bodyPtr)->runFlag = 1;
            }
        }
        else {
            if (((ccSpcChar*)bodyPtr)->moveFlag) {
                if (distTg < param->stopRange) {
                    SetMoveRun(this, 0);
                    return;
                }
                ((ccSpcChar*)bodyPtr)->runFlag = 1;
                return;
            }
            if (((ccSpcChar*)bodyPtr)->CheckAction(1) && distTg > param->attackRange) {
                ((ccSpcChar*)bodyPtr)->moveFlag = 1;
                ((ccSpcChar*)bodyPtr)->runFlag = 1;
            }
        }
    }
}
void ccAI::FollowTargetTown(ccChar* target)
{
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR dirc;
    short ds;

    if (ccCheckTarget(target) != 0) {
        sceVu0CopyVector(posP, bodyPtr->posP);
        sceVu0CopyVector(dirc, bodyPtr->dirc);
        sceVu0CopyVector(tp, target->pos);
        ccTransPosW2P(tp, tp);
        sceVu0SubVector(ap, tp, posP);
        ds = RAD2DEG(atan2f(ap[1], ap[0]));
        ds += 0x4000;
        dircTg = DEG2RAD(ds);
        ap[2] = 0.0f;
        distTg = (int)(sqrtf(sceVu0InnerProduct(ap, ap)) - bodyPtr->GetBaseParam()->width - target->GetBaseParam()->width);
        if (((ccSpcChar*)bodyPtr)->CheckAction(2) && distTg > param->noTurnRange) {
            dirc[2] = dircTg;
        }
        sceVu0CopyVector(bodyPtr->dirc, dirc);
        if (((ccSpcChar*)bodyPtr)->moveFlag) {
            if (distTg < 50.0f) {
                SetMoveRun(this, 0);
            }
        }
        else if (((ccSpcChar*)bodyPtr)->CheckAction(1) && distTg > 180.0f) {
            ((ccSpcChar*)bodyPtr)->moveFlag = 1;
            ((ccSpcChar*)bodyPtr)->runFlag = 1;
        }
    }
}
void ccAI::FollowBeacon()
{
    ccDummyPosChunk* dp;
    float dd;
    sceVu0FVECTOR mp;
    sceVu0FVECTOR tp;
    ccSpcChar* bp;
    int n; // not in the retail locals; an int copy keeps the index unextended

    bp = (ccSpcChar*)bodyPtr;
    sceVu0CopyVector(mp, bp->pos);
    navi.GetDestination(tp);
    dd = MoveP2P(mp, tp, 1);
    if (dd < 150.0f) {
        if (!navi.finishFlag) {
            navi.landmark++;
        }
        if (navi.step <= navi.landmark) {
            navi.finishFlag = 1;
            lastMarker = navi.name;
            n = navi.name;
            if (n) {
                dp = NaviPoint(naviPointNameTable[n]);
                SetTargetPosDirc(dp->pos);
            }
            SetBodyMoveRun(bp, 0);
            if (game->area == 0) {
                actTime = (rand() >> 3) % 15 * 30 + 100;
                actTypeOld = actType;
                actType = 11;
                actCnt = 0;
            }
        }
    }
}
void ccAI::FollowTargetDirc(ccChar* target)
{
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR dirc;
    short ds;

    if (ccCheckTarget(target) != 0 && target->condition.dead != 1) {
        sceVu0CopyVector(posP, bodyPtr->posP);
        sceVu0CopyVector(dirc, bodyPtr->dirc);
        sceVu0CopyVector(tp, target->posP);
        sceVu0SubVector(ap, tp, posP);
        ds = RAD2DEG(atan2f(ap[1], ap[0]));
        ds += 0x4000;
        dircTg = DEG2RAD(ds);
        ap[2] = 0.0f;
        distTg = (int)TargetGap(ap, target->base);
        if (((ccSpcChar*)bodyPtr)->CheckAction(2) && distTg > param->noTurnRange) {
            dirc[2] = dircTg;
        }
        sceVu0CopyVector(bodyPtr->dirc, dirc);
    }
}
int ccAI::TownNavigator(float* goal, float* start, int dest)
{
    ccNaviGetLandmarkPos(goal, ccNaviSearchLandmark(dest));
    return navi.RouteSearchByMap(start, goal);
}
int ccAI::TownNavigatorPoint(float* goal, float* start, int n)
{
    ccNaviGetLandmarkPos(goal, n);
    return navi.RouteSearchByMap(start, goal);
}
int ccAI::TownNavigatorPos(float* start, float* goal)
{
    return navi.RouteSearchByMap(start, goal);
}
// Turns toward p2 and starts moving; returns the remaining distance less the body radius.
float ccAI::MoveP2P(float* p1, float* p2, int runFlag)
{
    short ds;
    float distP;
    float dircP;
    sceVu0FVECTOR ap;
    sceVu0FVECTOR deg;

    sceVu0CopyVector(deg, bodyPtr->dirc);
    sceVu0SubVector(ap, p2, p1);
    ds = RAD2DEG(atan2f(ap[0], -ap[1]));
    dircP = DEG2RAD(ds);
    ap[2] = 0.0f;
    distP = (int)(sqrtf(sceVu0InnerProduct(ap, ap)) - ((ccSpcChar*)bodyPtr)->bodyHit.radius);
    if (((ccSpcChar*)bodyPtr)->CheckAction(2) && distP >= ((ccSpcParam*)bodyPtr->personality)->velocity) {
        deg[2] = dircP;
    }
    if (!((ccSpcChar*)bodyPtr)->moveFlag) {
        if (((ccSpcChar*)bodyPtr)->CheckAction(1) && distP > ((ccSpcParam*)bodyPtr->personality)->velocity) {
            ((ccSpcChar*)bodyPtr)->moveFlag = 1;
            ((ccSpcChar*)bodyPtr)->runFlag = runFlag != 0;
        }
    }
    else if (runFlag) {
        ((ccSpcChar*)bodyPtr)->runFlag = runFlag != 0;
    }
    sceVu0CopyVector(bodyPtr->dirc, deg);
    return distP;
}

// Gap between the two body cylinders on the ground plane; 100000 when the target is invalid.
float ccAI::DistanceToTarget(ccChar* tt)
{
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;
    float result;

    result = 100000.0f;
    if (ccCheckTarget(tt)) {
        sceVu0CopyVector(ap, bodyPtr->posP);
        sceVu0CopyVector(tp, tt->posP);
        sceVu0SubVector(ap, tp, ap);
        ap[2] = 0.0f;
        ap[3] = 1.0f;
        result = sqrtf(sceVu0InnerProduct(ap, ap)) - (tt->GetBaseParam()->width + bodyPtr->GetBaseParam()->width);
    }
    return result;
}
float ccAI::DirectionOfTarget(ccChar* tt)
{
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;

    sceVu0CopyVector(ap, bodyPtr->posP);
    if (!tt) {
        if (targetPtr) {
            tt = targetPtr;
        }
        else {
            sceVu0CopyVector(ap, bodyPtr->dirc);
            return ap[2];
        }
    }
    sceVu0CopyVector(tp, tt->posP);
    sceVu0SubVector(ap, tp, ap);
    return atan2f(ap[0], -ap[1]);
}
void ccAI::SetTargetPosDirc(float* tp)
{
    sceVu0FVECTOR ap;
    sceVu0FVECTOR bp;

    ccTransPosW2P(bp, tp);
    sceVu0CopyVector(ap, bodyPtr->posP);
    sceVu0SubVector(ap, bp, ap);
    dircTg = atan2f(ap[0], -ap[1]);
    sceVu0CopyVector(ap, bodyPtr->dirc);
    ap[2] = dircTg;
    sceVu0CopyVector(bodyPtr->dirc, ap);
}
void ccAI::Greeting(ccChar* target, int n)
{
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;

    targetPtr = target;
    talkFlag = 1;
    sceVu0CopyVector(ap, bodyPtr->posP);
    sceVu0CopyVector(tp, targetPtr->posP);
    sceVu0SubVector(ap, tp, ap);
    gDeg = RAD2DEG(atan2f(ap[0], -ap[1]));
    SetMoveRun(this, 0);
}
void ccAI::ManualMode()
{
    sceVu0FVECTOR d;

    manualSW = 1;
    sceVu0CopyVector(d, bodyPtr->dirc);
    gDeg = RAD2DEG(d[2]);
    gRotSp = 64;
    remoteCmd = 0;
}
void ccAI::SetRemoteCmd(int cmd)
{
    sceVu0FVECTOR dirc;

    remoteCmd = cmd;
    remoteFlag = 1;
    if (cmd == 0) {
        sceVu0CopyVector(dirc, bodyPtr->dirc);
        gDeg = RAD2DEG(dirc[2]);
    }
    else if (cmd == 5) {
        if (((ccSpcChar*)bodyPtr)->partyFlag == 0) {
            ((ccSpcChar*)bodyPtr)->partyFlag = -2;
        }
    }
}
void ccAI::SetGoalPos(float* v, int t)
{
    sceVu0FVECTOR pos;

    switch (t) {
    case 0:
        gPoint = -1;
        break;
    case 1:
        sceVu0CopyVector(pos, bodyPtr->pos);
        navi.RouteSearchByMap(pos, v);
        gPoint = -2;
        break;
    }
    sceVu0CopyVector(gPos, v);
}
// Accepts a chat command from the player: sets the strategy and the kinds of skill allowed.
void ccAI::RequestChatCmd(int cmd, ccChar* tp, int skillID)
{
    ccCondition* cp;

    cp = &bodyPtr->condition;
    if (bodyPtr->condition.paralysis || cp->sleep || cp->confusion || cp->charm) {
        ChatMessageConditionMinus();
        return;
    }
    switch (cmd) {
    case 7:
        strategyCMD = 0;
    case 1:
        ChangeStrategy(0);
        skillMask = 0;
        break;
    case 8:
        strategyCMD = 1;
    case 2:
        ChangeStrategy(1);
        skillMask = 0;
        break;
    case 9:
        strategyCMD = 2;
    case 3:
        ChangeStrategy(2);
        skillMask = 0;
        break;
    case 10:
        strategyCMD = 3;
    case 4:
        ChangeStrategy(3);
        skillMask = 4;
        selfFlag = 1;
        break;
    case 0:
        if (strategyCMD == 2 || strategyCMD == 0 || strategyCMD == 3) {
            ChangeStrategyCMD(0);
        }
        skillMask = 3;
        break;
    case 13:
        if (strategyCMD == 2 || strategyCMD == 0 || strategyCMD == 3) {
            ChangeStrategyCMD(0);
        }
        skillMask = 1;
        break;
    case 14:
        if (strategyCMD == 2 || strategyCMD == 0 || strategyCMD == 3) {
            ChangeStrategyCMD(0);
        }
        skillMask = 2;
        break;
    case 15:
        skillMask = 0;
        break;
    case 16:
        skillMask = 4;
        selfFlag = 0;
        break;
    case 17:
        skillMask = 8;
        break;
    case 18:
        skillMask = 16;
        selfFlag = 0;
        break;
    case 11:
        ChangeStrategy(4);
        if (((ccSpcParam*)bodyPtr->personality)->job == 5) {
            skillMask = 3;
        }
        break;
    default:
        ChangeStrategy(0);
        skillMask = 0;
        break;
    case 5:
    case 12:
    case 19:
        break;
    }
    chatCmdNew = cmd;
    chatCmdSkill = skillID;
    targetPtrCCmd = tp;
    chatCmdFlag = 6;
}
// Decides whether the requested chat command can be carried out, answering with a refusal line
// when it cannot. A command that only needs acknowledging is closed without the refused state.
int ccAI::ChatCommandFulfilCheck()
{
    int n;
    ccCondition* cp;
    int i;

    cp = &bodyPtr->condition;
    if (bodyPtr->condition.dead) {
        if (!((rand() >> 3) & 3)) {
            ChatMessageGhost();
        }
        goto deny;
    }
    if (cp->paralysis || cp->sleep || cp->confusion || cp->charm) {
        ChatMessageConditionMinus();
        goto deny;
    }
    if (chatCmdNew == 5) {
        if (!CheckSkillList(chatCmdSkill)) {
            n = SearchItemListBySkill(chatCmdSkill);
            if (n != -1) {
                chatCmdNew = 99;
                chatCmdItem = n;
                goto ok;
            }
            ChatMessageCanNot();
            goto deny;
        }
        if (!ccSkillCostCheck(bodyPtr, chatCmdSkill)) {
            n = SearchItemListBySkill(chatCmdSkill);
            if (n != -1) {
                chatCmdNew = 99;
                chatCmdItem = n;
                goto ok;
            }
            ChatMessageOOM();
            goto deny;
        }
        firstTime = 1;
    }
    else if (chatCmdNew == 13 || chatCmdNew == 14 || chatCmdNew == 0) {
        if (game->inBattle != 1) {
            ChatMessageNoBattleModeDeny();
            goto deny;
        }
        if (chatCmdNew == 13) {
            if (!CheckSkillList2(0, 0xE0)) {
                ChatMessageCanNot();
                goto deny;
            }
        }
        else if (chatCmdNew == 14) {
            if (!CheckSkillList2(1, 0xE0) && !SearchItemListByMagicAttack()) {
                ChatMessageCanNot();
                goto deny;
            }
        }
        if (chatCmdNew == 0 && !CheckSkillList2(0, 0xE0) && !CheckSkillList2(1, 0xE0)) {
            ChatMessageCanNot();
            goto deny;
        }
        firstTime = 1;
    }
    else if (chatCmdNew == 16) {
        i = CheckHealParty(1);
        if (i == -2) {
            ChatMessageAccept();
            goto cancel;
        }
        if (i == -1) {
            ChatMessageOOM();
            goto deny;
        }
        if (i == 0) {
            ChatMessageCanNot();
            goto deny;
        }
        firstTime = 1;
    }
    else if (chatCmdNew == 18) {
        if (!CheckBuffSkillListNum() && !SearchItemListByBuff()) {
            ChatMessageCanNot();
            goto deny;
        }
        firstTime = 1;
    }
    else if (chatCmdNew == 17) {
        if (game->inBattle != 1) {
            ChatMessageNoBattleModeDeny();
            goto cancel;
        }
        if (!CheckSkillList2(-2, 0xE0) && !CheckItemList2(7)) {
            ChatMessageCanNot();
            goto deny;
        }
        firstTime = 1;
    }
    else if (chatCmdNew == 19) {
        if (game->area != 2 || (worldman->GetFieldType() == 4 && !game->dungeon)) {
            ChatMessageDisableOcarinaDeny();
            goto cancel;
        }
        if (!CheckItemList(0xD0001)) {
            ChatMessageNoOcarinaDeny();
            goto deny;
        }
        if (((ccSpcChar*)bodyPtr)->CheckAction(0) != 1 || bodyPtr->skillID) {
            ChatMessageEquipNOT(1);
            goto cancel;
        }
    }
ok:
    return 1;
deny:
    if (strategyCMD == 3) {
        skillMask = 4;
        selfFlag = 1;
    }
    else {
        skillMask = 0;
    }
    chatCmd = -1;
    chatCmdFlag = -1;
    return 0;
cancel:
    if (strategy == 3) {
        skillMask = 4;
        selfFlag = 1;
    }
    else {
        skillMask = 0;
    }
    chatCmd = -1;
    chatCmdFlag = 0;
    return 0;
}
// Chat command state machine: takes up a newly requested command, drops the current one once it
// no longer applies, and restores the party strategy when a battle ends.
void ccAI::ChatCommand()
{
    ccCondition* cp;

    if (!((ccSpcChar*)bodyPtr)->SpcListNum && strategy != 0) {
        strategy = 0;
    }
    if (chatCmdFlag == 2) {
        if (((ccSpcChar*)bodyPtr)->CheckAction(0)) {
            chatCmdFlag = 1;
        }
    }
    else if (chatCmdFlag == -2 && (!goBackFlag || distPl <= 1750.0f)) {
        goBackFlag = 0;
        if (chatCmd == chatCmdNew) {
            // Repeating the current command only needs the body to be able to act.
            cp = &bodyPtr->condition;
            if (bodyPtr->condition.dead) {
                if (!((rand() >> 3) & 3)) {
                    ChatMessageGhost();
                }
            }
            else if (cp->paralysis || cp->sleep || cp->confusion || cp->charm) {
                ChatMessageConditionMinus();
            }
            else {
                firstTime = 1;
                goto accept;
            }
            chatCmd = -1;
            chatCmdFlag = -1;
        }
        if (ChatCommandFulfilCheck()) {
accept:
            chatCmd = chatCmdNew;
            chatCmdTime = 0;
            chatCmdFlag = 2;
            ChatMessageChatCmdAccept(chatCmd);
            navi.finishFlag = 1;
            switch (chatCmd) {
            case 3:
            case 9:
                if (game->area != 0) {
                    goBackFlag = 1;
                }
                break;
            case 12:
            case 19:
                break;
            case 11:
                if (((ccSpcParam*)bodyPtr->personality)->job == 5) {
                    skillMask = 2;
                }
                break;
            }
        }
    }
    if (chatCmd != -1) {
        switch (chatCmd) {
        case 11:
            if (ccCheckTarget(targetPtrCCmd) == 0 || targetPtrCCmd->condition.dead || (game->area != 2 && distPl > 3500.0f)) {
                goto clear;
            }
            break;
        case 5: {
            if (chatCmdSkill == SkillOf(bodyPtr) && bodyPtr->targetChar == targetPtrCCmd) {
                goto clear;
            }
            // Not in the retail locals; retail keeps this pointer apart from cp.
            ccCondition* cd = &bodyPtr->condition;

            if (bodyPtr->condition.confusion || cd->charm) {
                goto clear;
            }
            break;
        }
        case 3:
        case 9:
            if (game->area == 0) {
                if (chatCmdTime > 899) {
                    goto clear;
                }
            }
            else if (game->inBattle != 1) {
                goto clear;
            }
            break;
        case 16:
        case 18:
            break;
        case 13:
        case 14:
        case 17:
        case 4:
        case 2:
        case 1:
            if (game->inBattle == 1) {
                break;
            }
            if (strategy != 3) {
                skillMask = 0;
            }
clear:
            chatCmd = -1;
            chatCmdFlag = 0;
            break;
        }
        chatCmdTime++;
    }
    if (spcBattleCondition == 3) {
        if (strategy == 3) {
            skillMask = 0;
            selfFlag = 0;
        }
        ChangeStrategyCMD(partyStrategy);
        if (strategy == 3) {
            skillMask = 4;
            selfFlag = 1;
        }
        else {
            skillMask &= ~3;
            selfFlag = 0;
        }
        if (chatCmd != 16 && chatCmd != 18) {
            chatCmd = -1;
            chatCmdFlag = 0;
        }
    }
    else if (spcBattleCondition == 1 && strategy == 3) {
        skillMask = 4;
        selfFlag = 1;
    }
    if (spcBattleCondition == 5 && battleFlag) {
        ChatMessageVictory();
        battleFlag = 0;
    }
}
// Schedules a cure for target's condition sid (any curable one for 0), by skill, by item, or by
// asking another member. Returns 1 when it acts itself.
int ccAI::CureSPC(ccChar* target, int sid)
{
    int c;
    int r;
    int nm;
    int nm2;
    int iid;
    ccSpcChar* tp;
    ccSpcChar* op;
    int item; // not in the retail locals; retail reads the helper flag once

    if (selfFlag && target != bodyPtr) {
        return 0;
    }
    tp = (ccSpcChar*)target;
    if (sid == 0) {
        c = CheckConditionMinus(target, -3);
    }
    else {
        c = CheckConditionMinus(target, sid);
    }
    if (!c) {
        return 0;
    }
    r = ccSkillRecoveryCheck(c);
    if (r == 178) {
        nm = 0x30000;
    }
    else if (r == 179) {
        nm = 0x40000;
    }
    else {
        return 0;
    }
    if (CheckSolution(nm, tp)) {
        return 0;
    }
    if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
        if (!selfFlag && game->inBattle != 1) {
            op = (ccSpcChar*)CheckSkillOtherSPC(r);
            if (op && checkSkillOtherSPCFlag == -1 && ((rand() >> 3) & 1)) {
                nm2 = tp->CheckSysMsgID();
                if (r == 178) {
                    nm2 |= 0x90000;
                }
                else if (r == 179) {
                    nm2 |= 0xA0000;
                }
                ccAISysMsgSend(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30);
                return 0;
            }
        }
        SysMsgFromMeToMe(nm, tp, 30, 0, 0);
        if (firstTime) {
            firstTime = 0;
        }
        return 1;
    }
    iid = SearchItemListBySkill(r);
    if (iid == -1) {
        return 0;
    }
    if (!selfFlag && game->inBattle != 1) {
        op = (ccSpcChar*)CheckSkillOtherSPC(r);
        if (op && (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1))) {
            nm2 = tp->CheckSysMsgID();
            item = checkSkillOtherSPCFlag;
            if (item != -1) {
                if (r == 178) {
                    nm2 |= 0x90000;
                }
                else if (r == 179) {
                    nm2 |= 0xA0000;
                }
            }
            else {
                if (r == 178) {
                    nm2 |= 0x30000;
                }
                else if (r == 179) {
                    nm2 |= 0x40000;
                }
            }
            ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, item, 0);
            return 0;
        }
    }
    if (r == 178) {
        nm = 0x90000;
    }
    else if (r == 179) {
        nm = 0xA0000;
    }
    SysMsgFromMeToMe(nm, tp, 30, iid, 0);
    if (firstTime) {
        firstTime = 0;
    }
    return 1;
}
// Schedules a cure for another party member suffering condition sid, or any curable one for 0.
int ccAI::CureOtherSPC(int sid)
{
    int c;
    int i;
    int r;
    int nm;
    int nm2;
    int iid;
    ccSpcChar* op;
    ccSpcChar* tp;
    ccCondition* cd;
    int item; // not in the retail locals; retail reads the helper flag once

    if (selfFlag) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (getPartyMenberID(i) != CharID(bodyPtr)) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp && tp->partyFlag > 0) {
                cd = &tp->condition;
                if (tp->condition.dead == 0 || tp->condition.dead == 5) {
                    if (sid == 0) {
                        c = CheckConditionMinus(tp, -3);
                    }
                    else {
                        c = CheckConditionMinus(tp, sid);
                    }
                    if (!c) {
                        continue;
                    }
                    r = ccSkillRecoveryCheck(c);
                    if (r == 178) {
                        nm = 0x30000;
                    }
                    else if (r == 179) {
                        nm = 0x40000;
                    }
                    else {
                        continue;
                    }
                    if (!CheckSolution(nm, tp)) {
                        if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
                            SysMsgFromMeToMe(nm, tp, 30, 0, 0);
                            if (firstTime) {
                                firstTime = 0;
                            }
                            return 1;
                        }
                        iid = SearchItemListBySkill(r);
                        if (iid != -1) {
                            if (!selfFlag && game->inBattle != 1) {
                                op = (ccSpcChar*)CheckSkillOtherSPC(r);
                                if (op && (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1))) {
                                    nm2 = tp->CheckSysMsgID();
                                    item = checkSkillOtherSPCFlag;
                                    if (item != -1) {
                                        if (r == 178) {
                                            nm2 |= 0x90000;
                                        }
                                        else if (r == 179) {
                                            nm2 |= 0xA0000;
                                        }
                                    }
                                    else {
                                        if (r == 178) {
                                            nm2 |= 0x30000;
                                        }
                                        else if (r == 179) {
                                            nm2 |= 0x40000;
                                        }
                                    }
                                    ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, item, 0);
                                    continue;
                                }
                            }
                            if (r == 178) {
                                nm = 0x90000;
                            }
                            else if (r == 179) {
                                nm = 0xA0000;
                            }
                            SysMsgFromMeToMe(nm, tp, 30, iid, 0);
                            if (firstTime) {
                                firstTime = 0;
                            }
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
// Schedules a cure for another party member who is charmed or confused. Returns 1 when it acts itself.
int ccAI::CureOnlyCharmConfusionOtherSPC()
{
    int c;
    int i;
    int r;
    int nm;
    int nm2;
    int iid;
    ccSpcChar* op;
    ccSpcChar* tp;
    ccCondition* cd;
    int item; // not in the retail locals; retail reads the helper flag once

    if (selfFlag) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (getPartyMenberID(i) != CharID(bodyPtr)) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp && tp->partyFlag > 0) {
                cd = &tp->condition;
                if (tp->condition.dead == 0 || tp->condition.dead == 5) {
                    if (cd->charm) {
                        c = 159;
                    }
                    else if (cd->confusion) {
                        c = 161;
                    }
                    else {
                        continue;
                    }
                    r = ccSkillRecoveryCheck(c);
                    if (r == 178) {
                        nm = 0x30000;
                    }
                    else if (r == 179) {
                        nm = 0x40000;
                    }
                    else {
                        continue;
                    }
                    if (!CheckSolution(nm, tp)) {
                        if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
                            SysMsgFromMeToMe(nm, tp, 30, 0, 0);
                            if (firstTime) {
                                firstTime = 0;
                            }
                            return 1;
                        }
                        iid = SearchItemListBySkill(r);
                        if (iid != -1) {
                            if (game->inBattle != 1) {
                                op = (ccSpcChar*)CheckSkillOtherSPC(r);
                                if (op && (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1))) {
                                    nm2 = tp->CheckSysMsgID();
                                    item = checkSkillOtherSPCFlag;
                                    if (item != -1) {
                                        if (r == 178) {
                                            nm2 |= 0x90000;
                                        }
                                        else if (r == 179) {
                                            nm2 |= 0xA0000;
                                        }
                                    }
                                    else {
                                        if (r == 178) {
                                            nm2 |= 0x30000;
                                        }
                                        else if (r == 179) {
                                            nm2 |= 0x40000;
                                        }
                                    }
                                    ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, item, 0);
                                    continue;
                                }
                            }
                            if (r == 178) {
                                nm = 0x90000;
                            }
                            else if (r == 179) {
                                nm = 0xA0000;
                            }
                            SysMsgFromMeToMe(nm, tp, 30, iid, 0);
                            if (firstTime) {
                                firstTime = 0;
                            }
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
// As CureOnlyCharmConfusionOtherSPC, for paralysis and sleep.
int ccAI::CureOnlyParalysisSleepOtherSPC()
{
    int c;
    int i;
    int r;
    int nm;
    int nm2;
    int iid;
    ccSpcChar* op;
    ccSpcChar* tp;
    ccCondition* cd;
    int item; // not in the retail locals; retail reads the helper flag once

    if (selfFlag) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (getPartyMenberID(i) != CharID(bodyPtr)) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp && tp->partyFlag > 0) {
                cd = &tp->condition;
                if (tp->condition.dead == 0 || tp->condition.dead == 5) {
                    if (cd->paralysis) {
                        c = 157;
                    }
                    else if (cd->sleep) {
                        c = 160;
                    }
                    else {
                        continue;
                    }
                    r = ccSkillRecoveryCheck(c);
                    if (r == 178) {
                        nm = 0x30000;
                    }
                    else if (r == 179) {
                        nm = 0x40000;
                    }
                    else {
                        continue;
                    }
                    if (!CheckSolution(nm, tp)) {
                        if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
                            SysMsgFromMeToMe(nm, tp, 30, 0, 0);
                            if (firstTime) {
                                firstTime = 0;
                            }
                            return 1;
                        }
                        iid = SearchItemListBySkill(r);
                        if (iid != -1) {
                            if (game->inBattle != 1) {
                                op = (ccSpcChar*)CheckSkillOtherSPC(r);
                                if (op && (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1))) {
                                    nm2 = tp->CheckSysMsgID();
                                    item = checkSkillOtherSPCFlag;
                                    if (item != -1) {
                                        if (r == 178) {
                                            nm2 |= 0x90000;
                                        }
                                        else if (r == 179) {
                                            nm2 |= 0xA0000;
                                        }
                                    }
                                    else {
                                        if (r == 178) {
                                            nm2 |= 0x30000;
                                        }
                                        else if (r == 179) {
                                            nm2 |= 0x40000;
                                        }
                                    }
                                    ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, item, 0);
                                    continue;
                                }
                            }
                            if (r == 178) {
                                nm = 0x90000;
                            }
                            else if (r == 179) {
                                nm = 0xA0000;
                            }
                            SysMsgFromMeToMe(nm, tp, 30, iid, 0);
                            if (firstTime) {
                                firstTime = 0;
                            }
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
// Schedules a poison cure for the poisoned party member with the lowest HP (only itself when
// selfFlag is set), by skill, by item, or by asking another member. Returns 1 when it acts itself.
int ccAI::CurePoisonSPC()
{
    int i;
    int nm2;
    int sid;
    int iid;
    int mhp;
    ccSpcChar* op;
    ccSpcChar* cp;
    ccSpcChar* tp;
    ccCondition* cd;

    mhp = 9999;
    tp = 0;
    if (selfFlag) {
        tp = (ccSpcChar*)bodyPtr;
        if (!tp->condition.poison) {
            return 0;
        }
        if (CheckSolution(0x30000, tp)) {
            return 0;
        }
    }
    else {
        for (i = 0; i < 3; i++) {
            cp = (ccSpcChar*)getPartyMenberChar(i);
            if (cp && cp->partyFlag > 0) {
                cd = &cp->condition;
                if ((cp->condition.dead == 0 || cp->condition.dead == 5) && cd->poison && !CheckSolution(0x30000, cp) && mhp > cp->HP) {
                    mhp = cp->HP;
                    tp = cp;
                }
            }
        }
    }
    if (!tp) {
        return 0;
    }
    sid = ccSkillRecoveryCheck(156);
    if (CheckSkillList(sid) && ccSkillCostCheck(bodyPtr, sid)) {
        SysMsgFromMeToMe(0x30000, tp, 30, 0, 0);
        if (firstTime) {
            firstTime = 0;
        }
        return 1;
    }
    iid = SearchItemListBySkill(sid);
    if (iid == -1) {
        return 0;
    }
    if (!selfFlag && game->inBattle != 1) {
        op = (ccSpcChar*)CheckSkillOtherSPC(sid);
        if (op && (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1))) {
            nm2 = tp->CheckSysMsgID();
            iid = checkSkillOtherSPCFlag;
            if (iid != -1) {
                nm2 |= 0x90000;
            }
            else {
                nm2 |= 0x30000;
            }
            ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, iid, 0);
            return 0;
        }
    }
    SysMsgFromMeToMe(0x90000, tp, 30, iid, 0);
    if (firstTime) {
        firstTime = 0;
    }
    return 1;
}
// Works through this character's debuff priority table; -1 and -2 stand for the ability and
// attribute skill groups. Returns 1 once a debuff is scheduled.
int ccAI::ChatCommandDeBuffPlz()
{
    int i;
    int j;
    int si;
    int sid;
    int debuffSkillMax;
    short* myTbl;
    ccCondition* cd;

    if (!(skillMask & 8)) {
        return 0;
    }
    if (!firstTime && count % 55 != 0) {
        return 0;
    }
    cd = &bodyPtr->condition;
    if (bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead) {
        return 0;
    }
    if (bodyPtr->skillID > 1) {
        return 0;
    }
    if (CheckSchedule()) {
        return 0;
    }
    debuffSkillMax = CheckDebuffSkillListNum();
    if (!debuffSkillMax && !SearchItemListByDebuff()) {
        return 0;
    }
    myTbl = spcDebuffPriorityType[debuffTableIndex[bodyPtr->base->id]];
    for (i = 0; i < 9; i++) {
        sid = myTbl[i];
        if (sid < 0) {
            if (sid == -1) {
                for (j = 0; j < 6; j++) {
                    if (DebuffForUnusedEnemy(debuffSkillAbilityTable[j])) {
                        if (firstTime) {
                            firstTime = 0;
                        }
                        return 1;
                    }
                }
            }
            else if (sid == -2) {
                si = worldman->GetFieldAttrb();
                if (DebuffForUnusedEnemy(debuffSkillAttributeTable[si])) {
                    if (firstTime) {
                        firstTime = 0;
                    }
                    return 1;
                }
                for (j = 0; j < 6; j++) {
                    if (j != worldman->GetFieldAttrb() && DebuffForUnusedEnemy(debuffSkillAttributeTable[j])) {
                        if (firstTime) {
                            firstTime = 0;
                        }
                        return 1;
                    }
                }
            }
        }
        else if (DebuffForUnusedEnemy(sid)) {
            if (firstTime) {
                firstTime = 0;
            }
            return 1;
        }
    }
    if (game->inBattle != 1) {
        if (strategy == 3) {
            selfFlag = 1;
            skillMask = 4;
        }
        else {
            skillMask = 0;
        }
        if (chatCmd == 17) {
            chatCmd = -1;
            chatCmdFlag = 0;
            if (firstTime) {
                firstTime = 0;
            }
        }
    }
    return 0;
}
// As ChatCommandDeBuffPlz, for buffs on allies; the command is also closed after a success.
int ccAI::ChatCommandBuffPlz()
{
    int i;
    int j;
    int si;
    int sid;
    int buffSkillMax;
    int result;
    short* myTbl;
    ccCondition* cd;

    result = 0;
    if (!(skillMask & 16)) {
        return 0;
    }
    if (!firstTime && count % 90 != 0) {
        return 0;
    }
    cd = &bodyPtr->condition;
    if (bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead) {
        return 0;
    }
    if (bodyPtr->skillID > 1) {
        return 0;
    }
    if (CheckSchedule()) {
        return 0;
    }
    buffSkillMax = CheckBuffSkillListNum();
    if (!buffSkillMax && !SearchItemListByBuff()) {
        return 0;
    }
    myTbl = spcBuffPriorityType[buffTableIndex[bodyPtr->base->id]];
    for (i = 0; i < 5; i++) {
        sid = myTbl[i];
        if (sid < 0) {
            if (sid == -1) {
                for (j = 0; j < 6; j++) {
                    if (BuffForUnusedFellow(buffSkillAbilityTable[j])) {
                        if (firstTime) {
                            firstTime = 0;
                        }
                        result = 1;
                        goto done;
                    }
                }
            }
            else if (sid == -2) {
                si = worldman->GetFieldAttrb();
                if (BuffForUnusedFellow(buffSkillAttributeTable[si])) {
                    if (firstTime) {
                        firstTime = 0;
                    }
                    result = 1;
                    goto done;
                }
                for (j = 0; j < 6; j++) {
                    if (j != worldman->GetFieldAttrb() && BuffForUnusedFellow(buffSkillAttributeTable[j])) {
                        if (firstTime) {
                            firstTime = 0;
                        }
                        result = 1;
                        goto done;
                    }
                }
            }
        }
        else if (BuffForUnusedFellow(sid)) {
            if (firstTime) {
                firstTime = 0;
            }
            result = 1;
            goto done;
        }
    }
done:
    if (game->inBattle != 1) {
        if (strategy == 3) {
            selfFlag = 1;
            skillMask = 4;
        }
        else {
            skillMask = 0;
        }
        if (chatCmd == 18) {
            chatCmd = -1;
            chatCmdFlag = 0;
            if (firstTime) {
                firstTime = 0;
            }
        }
    }
    return result;
}
void ccAI::ChatMessage(char* message, char* temp, char* arg1, char* arg2)
{
    if (!manualSW && message) {
        ChatMessageModify(message, temp, arg1, arg2);
        chatRequest = 1;
    }
}
// Expands a chat template into chatText: #0 is the player's name, #1 is name (the player's when
// null), #a and #b are the two arguments.
void ccAI::ChatMessageModify(char* message, char* name, char* arg1, char* arg2)
{
    int n;
    char* mp;
    char* np;

    n = 0;
    mp = message;
    np = chatText;
    while (*mp) {
        if (*mp == '#') {
            if (mp[1] == '0') {
                strcpy(np, getPartyMenberChar(0)->base->name);
                while (*np) {
                    np++;
                    n++;
                }
                mp += 2;
            }
            else if (mp[1] == '1') {
                if (name) {
                    strcpy(np, name);
                }
                else {
                    strcpy(np, getPartyMenberChar(0)->base->name);
                }
                while (*np) {
                    np++;
                    n++;
                }
                mp += 2;
            }
            else if (mp[1] == 'a') {
                if (arg1) {
                    strcpy(np, arg1);
                }
                else {
                    strcpy(np, " ");
                }
                while (*np) {
                    np++;
                    n++;
                }
                mp += 2;
            }
            else if (mp[1] == 'b') {
                if (arg2) {
                    strcpy(np, arg2);
                }
                else {
                    strcpy(np, " ");
                }
                while (*np) {
                    np++;
                    n++;
                }
                mp += 2;
            }
        }
        else {
            *np = *mp;
            mp++;
            np++;
            n++;
        }
        if (n >= 79) {
            break;
        }
    }
    *np = 0;
}
void ccAI::ChatMessageSender()
{
    if (checkPartyAnnihilation()) {
        return;
    }
    if (chatRequest) {
        OpenChat(bodyPtr, chatText);
        chatRequest = 0;
    }
    if (arrivalChatCnt >= 0) {
        if (arrivalChatCnt == 0 && !game->inBattle) {
            switch (game->area) {
            case 2:
                if (worldman->GetFieldType() != 4 || game->dungeon) {
                    break;
                }
            case 1:
                if (!game->areaPrev) {
                    if (ccCheckGtHack()) {
                        ChatMessageEnteredField();
                    }
                    else {
                        ChatMessageEnteredField();
                    }
                }
                break;
            case 0:
                ChatMessageEnteredTown();
                break;
            }
        }
        arrivalChatCnt--;
    }
}
// Thanks the caster after a heal, revive or buff, or comments on a status effect.
void ccAI::AffectMessages(int words, ccChar* pp, int sid)
{
    switch (words) {
    case 7:
    case 8:
    case 16:
        ChatMessageThanksHeal(pp, sid);
        break;
    case 20:
        ChatMessageThanksResurrect(pp);
        break;
    case 17:
        ChatMessageThanksBuff(pp);
        break;
    case 18:
        ChatMessageConditionModify(sid);
        break;
    }
}
// Closes on target and attacks. A party member too far from the leader on a field breaks off
// and returns instead.
void ccAI::AttackTarget(ccChar* target)
{
    ccSpcChar* bp;
    sceVu0FVECTOR a;

    bp = (ccSpcChar*)bodyPtr;
    if (!bp->condition.confusion && !bp->condition.charm) {
        if (targetPtr && (targetPtr->base->type & 0x0700000F)) {
            targetFlag = 0;
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            return;
        }
    }
    else if (bp->condition.charm) {
        if (targetPtr && (targetPtr->base->type & 0xE0)) {
            targetFlag = 0;
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            return;
        }
    }
    if (bp->partyFlag == 1) {
        if (goBackFlag) {
            return;
        }
        if (!CheckBossEntry(0) && game->area == 1 && distPl > 3500.0f) {
            goBackFlag = 1;
            DeleteDelay(0x10013, sysMsg.id, sysMsg.id);
            SysMsgSendP(0x10013, -1, sysMsg.id, sysMsg.id, 0, 40, -1, bp);
            followSW = 1;
            targetFlag = 0;
            targetPtr = 0;
            if (bp->CheckAction(0)) {
                bp->targetChar = 0;
            }
            return;
        }
    }
    if (navi.finishFlag) {
        FollowTarget(target);
    }
    else {
        FollowBeacon();
        if (DistanceToTarget(target) <= 150.0f) {
            navi.finishFlag = 1;
        }
        else if (count % 90 == 0) {
            sceVu0CopyVector(a, target->pos);
            if (CheckGoalBeaconPos(a)) {
                navi.finishFlag = 1;
            }
        }
    }
    if (bp->base->type & 1) {
        ((ccPlayer*)bodyPtr)->Attack(target, strategy);
    }
    else if (bp->base->type & 4) {
        ((ccFellow*)bodyPtr)->Attack(target, strategy);
    }
}
ccChar* ccAI::SearchTarget(int targetType, int forceFlag)
{
    ccChar* rp;

    if (((ccSpcChar*)bodyPtr)->partyFlag == 1) {
        switch (strategy) {
        case 0:
        case 3:
            rp = SearchTargetNear(targetType, forceFlag);
            break;
        case 1:
            rp = getPartyMenberChar(0)->targetChar;
            if (ccCheckTarget(rp) && !rp->condition.dead) {
                if (rp->GetBaseParam()->type & bodyPtr->GetBaseParam()->type) {
                    rp = 0;
                }
            }
            else {
                rp = 0;
            }
            if (!rp) {
                rp = SearchTargetNear(targetType, forceFlag);
            }
            break;
        case 2:
            rp = SearchTargetNear(targetType, forceFlag);
            break;
        default:
            rp = SearchTargetNear(targetType, forceFlag);
            break;
        }
    }
    else {
        rp = SearchTargetNear(targetType, forceFlag);
    }
    return rp;
}
// Nearest living target of the given types; forceFlag ignores the caution range. A boss on the
// field is always eligible.
ccChar* ccAI::SearchTargetNear(int targetType, int forceFlag)
{
    class S {
    public:
        float dist;
        float distm;
        sceVu0FVECTOR posP0;
        sceVu0FVECTOR posP1;
        sceVu0FVECTOR posW0;
        sceVu0FVECTOR posW1;
        sceVu0FVECTOR posWS;
    };
    ccChar* ret;
    S* s;
    ccChar* cmnd;
    ccCondition* cp;

    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof(S);
    ret = 0;
    sceVu0CopyVector(s->posP0, bodyPtr->posP);
    sceVu0CopyVector(s->posW0, bodyPtr->pos);
    s->posW0[2] += 0.8f * bodyPtr->base->height;
    s->distm = -1.0f;
    cp = &bodyPtr->condition;
    if (bodyPtr->condition.charm) {
        if (targetType & 6) {
            targetType = 0xE0;
        }
        else if (targetType & 0xE0) {
            targetType = 6;
        }
    }
    if (cp->confusion) {
        targetType = 0xE6;
    }
    if (targetType & 6) {
        cmnd = cmndPcRoot;
        if (cmnd) {
            for (; cmnd; cmnd = cmnd->cmndLink) {
                if ((targetType & cmnd->base->type) && cmnd != bodyPtr && cmnd->condition.dead <= 1 && ((ccSpcChar*)cmnd)->partyFlag) {
                    if (game->area == 2) {
                        sceVu0CopyVector(s->posWS, s->posW0);
                        sceVu0CopyVector(s->posW1, cmnd->pos);
                        s->posW1[2] += 0.8f * bodyPtr->base->height;
                        if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                            continue;
                        }
                    }
                    sceVu0CopyVector(s->posP1, cmnd->posP);
                    sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                    s->posP1[2] = 0.0f;
                    s->posP1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));
                    if ((forceFlag || s->dist < param->cautionRange) && (s->distm >= s->dist || s->distm < 0.0f)) {
                        ret = cmnd;
                        s->distm = s->dist;
                    }
                }
            }
        }
    }
    if (targetType & 0xE0) {
        cmnd = cmndEneRoot;
        if (cmnd) {
            for (; cmnd; cmnd = cmnd->cmndLink) {
                if ((targetType & cmnd->base->type) && cmnd != bodyPtr && cmnd->condition.dead <= 1) {
                    if (game->area == 2) {
                        sceVu0CopyVector(s->posWS, s->posW0);
                        sceVu0CopyVector(s->posW1, cmnd->pos);
                        s->posW1[2] += 0.8f * bodyPtr->base->height;
                        if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                            continue;
                        }
                    }
                    sceVu0CopyVector(s->posP1, cmnd->posP);
                    sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                    s->posP1[2] = 0.0f;
                    s->posP1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));
                    if (CheckBossEntry(0) || ((forceFlag || s->dist < param->cautionRange) && (s->distm >= s->dist || s->distm < 0.0f))) {
                        ret = cmnd;
                        s->distm = s->dist;
                    }
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}
// Counts living targets of the given types within range. Charm swaps allies and enemies;
// confusion targets everyone.
int ccAI::CountTargetInArea(int targetType, float range)
{
    class S {
    public:
        float dist;
        float distm;
        sceVu0FVECTOR posP0;
        sceVu0FVECTOR posP1;
        sceVu0FVECTOR posW0;
        sceVu0FVECTOR posW1;
        sceVu0FVECTOR posWS;
    };
    ccEntryObj* cmndE;
    int result;
    S* s;
    ccChar* cmnd;
    ccCondition* cp;

    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof(S);
    result = 0;
    sceVu0CopyVector(s->posP0, bodyPtr->posP);
    sceVu0CopyVector(s->posW0, bodyPtr->pos);
    s->posW0[2] += 0.8f * bodyPtr->base->height;
    cp = &bodyPtr->condition;
    if (bodyPtr->condition.charm) {
        if (targetType & 6) {
            targetType = 0xE0;
        }
        else if (targetType & 0xE0) {
            targetType = 6;
        }
    }
    if (cp->confusion) {
        targetType = 0xE6;
    }
    if (targetType & 6) {
        cmnd = cmndPcRoot;
        if (cmnd) {
            for (; cmnd; cmnd = cmnd->cmndLink) {
                if ((targetType & cmnd->base->type) && cmnd != bodyPtr && !cmnd->condition.dead) {
                    if (game->area == 2) {
                        sceVu0CopyVector(s->posWS, s->posW0);
                        sceVu0CopyVector(s->posW1, cmnd->pos);
                        s->posW1[2] += 0.8f * bodyPtr->base->height;
                        if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                            continue;
                        }
                    }
                    sceVu0CopyVector(s->posP1, cmnd->posP);
                    sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                    s->posP1[2] = 0.0f;
                    s->posP1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));
                    if (s->dist <= range) {
                        result++;
                    }
                }
            }
        }
    }
    if ((targetType & 0xE0) && g_entCtrl->enNum) {
        for (cmndE = g_entCtrl->enHead; cmndE; cmndE = cmndE->next) {
            if ((targetType & cmndE->base->type) && cmndE != bodyPtr && cmndE->condition.dead <= 1) {
                if (game->area == 2) {
                    sceVu0CopyVector(s->posWS, s->posW0);
                    sceVu0CopyVector(s->posW1, cmndE->pos);
                    s->posW1[2] += 0.8f * bodyPtr->base->height;
                    if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                        continue;
                    }
                }
                sceVu0CopyVector(s->posP1, cmndE->pos);
                ccTransPosW2P(s->posP1, s->posP1);
                sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                s->posP1[2] = 0.0f;
                s->posP1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));
                if (s->dist <= range) {
                    result++;
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
// Reports a level change since the last check to the party: -1 for a loss, 1 for a gain.
int ccAI::levelCheck()
{
    int result;
    ccSpcChar* bp;

    result = 0;
    bp = (ccSpcChar*)bodyPtr;
    if (!manualSW && bp->actNum != 14) {
        if (bp->base->level < levelOld) {
            ccAISysMsgSendP(0x10009, -1, bp->CheckSysMsgID(), 0xFFFF, 0, 30, -1, bp);
            result = -1;
        }
        else if (levelOld < bp->base->level) {
            ccAISysMsgSendP(0x1000A, -1, bp->CheckSysMsgID(), 0xFFFF, 0, 30, -1, bp);
            result = 1;
        }
    }
    levelOld = bp->base->level;
    return result;
}
// Nearest living enemy in caution range that skill sid has not yet affected.
ccChar* ccAI::SearchDebuffUnusedEnemy(int sid)
{
    class S {
    public:
        float dist;
        float distm;
        sceVu0FVECTOR posP0;
        sceVu0FVECTOR posP1;
        sceVu0FVECTOR posW0;
        sceVu0FVECTOR posW1;
        sceVu0FVECTOR posWS;
    };
    ccChar* ret;
    S* s;
    ccChar* cmnd;

    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof(S);
    ret = 0;
    sceVu0CopyVector(s->posP0, bodyPtr->posP);
    sceVu0CopyVector(s->posW0, bodyPtr->pos);
    s->posW0[2] += 0.8f * bodyPtr->base->height;
    s->distm = -1.0f;
    cmnd = cmndEneRoot;
    if (cmnd) {
        for (; cmnd; cmnd = cmnd->cmndLink) {
            if (cmnd->condition.dead <= 1) {
                // In dungeons the target must also be in line of sight.
                if (game->area == 2) {
                    sceVu0CopyVector(s->posWS, s->posW0);
                    sceVu0CopyVector(s->posW1, cmnd->pos);
                    s->posW1[2] += 0.8f * bodyPtr->base->height;
                    if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                        continue;
                    }
                }
                if (!CheckTargetConditionBySkill(cmnd, sid)) {
                    sceVu0CopyVector(s->posP1, cmnd->posP);
                    sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                    s->posP1[2] = 0.0f;
                    s->posP1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));
                    if (s->dist < param->cautionRange && (s->distm >= s->dist || s->distm < 0.0f)) {
                        ret = cmnd;
                        s->distm = s->dist;
                    }
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}
// Nearest living ally in caution range that skill sid has not yet affected.
ccChar* ccAI::SearchBuffUnusedFellow(int sid)
{
    class S {
    public:
        float dist;
        float distm;
        sceVu0FVECTOR posP0;
        sceVu0FVECTOR posP1;
        sceVu0FVECTOR posW0;
        sceVu0FVECTOR posW1;
        sceVu0FVECTOR posWS;
    };
    ccChar* ret;
    S* s;
    ccChar* cmnd;

    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof(S);
    ret = 0;
    sceVu0CopyVector(s->posP0, bodyPtr->posP);
    sceVu0CopyVector(s->posW0, bodyPtr->pos);
    s->posW0[2] += 0.8f * bodyPtr->base->height;
    s->distm = -1.0f;
    cmnd = cmndPcRoot;
    if (cmnd) {
        for (; cmnd; cmnd = cmnd->cmndLink) {
            if (!cmnd->condition.dead) {
                // In dungeons the target must also be in line of sight.
                if (game->area == 2) {
                    sceVu0CopyVector(s->posWS, s->posW0);
                    sceVu0CopyVector(s->posW1, cmnd->pos);
                    s->posW1[2] += 0.8f * bodyPtr->base->height;
                    if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                        continue;
                    }
                }
                if (!CheckTargetConditionBySkill(cmnd, sid)) {
                    sceVu0CopyVector(s->posP1, cmnd->posP);
                    sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                    s->posP1[2] = 0.0f;
                    s->posP1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));
                    if (s->dist < param->cautionRange && (s->distm >= s->dist || s->distm < 0.0f)) {
                        ret = cmnd;
                        s->distm = s->dist;
                    }
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}
int ccAI::CheckTarget(ccChar* tp)
{
    return ccCheckTarget(tp);
}
// Inferred inline APIs; the names are ours.
static inline short* SkillListOf(ccSaveData* s, int id)
{
    return s->skillList[id];
}

static inline ccItemList* ItemListOf(ccSaveData* s, int id)
{
    return s->itemList[id];
}

int ccAI::CheckSkillList(int skillID)
{
    int i;
    short* list;

    list = SkillListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 20; i++) {
        if (skillID == list[i]) {
            return 1;
        }
    }
    return 0;
}
// Counts known skills of the given type whose target type intersects ttype.
int ccAI::CheckSkillList2(int stype, int ttype)
{
    int i;
    int result;
    short* sl;

    result = 0;
    sl = SkillListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 20; i++) {
        if (sl[i] != -1 && stype == ccSkillCheckType(sl[i]) && (ttype & ccGetSkillParam(sl[i])->targetType)) {
            result++;
        }
    }
    return result;
}
// Counts the buff skills this character knows, leaving out skills 178 to 180.
int ccAI::CheckBuffSkillListNum()
{
    int i;
    int j;
    int result;
    short* sl;

    result = 0;
    sl = SkillListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 20; i++) {
        j = sl[i];
        if (j != -1 && (unsigned int)(j - 178) > 2) {
            if (ccSkillCheckType(j) == 2) {
                result++;
            }
        }
    }
    return result;
}
int ccAI::CheckDebuffSkillListNum()
{
    int i;
    int j;
    int result;
    short* sl;

    result = 0;
    sl = SkillListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 20; i++) {
        if (sl[i] != -1) {
            j = ccSkillCheckType(sl[i]);
            if (j == -2) {
                result++;
            }
        }
    }
    return result;
}
// Largest HP amount this character can currently heal with its own skills.
int ccAI::CheckHealHpSkill()
{
    int i;
    int j;
    int chp;
    int result;
    short* sl;
    int sid;

    result = 0;
    sl = SkillListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 20; i++) {
        sid = SkillAt(sl, i);
        if (sid != -1 && ((unsigned int)(sid - 150) <= 4 || sid == 155) && ccSkillCostCheck(bodyPtr, sid)) {
            switch (sid) {
            case 150:
            case 153:
                chp = 150;
                break;
            case 151:
            case 154:
                chp = 400;
                break;
            case 152:
            case 155:
                chp = 9999;
                break;
            }
            if (result < chp) {
                result = chp;
            }
        }
    }
    return result;
}
// Party needs as bits: 1 revive, 2 heal, 4 and 8 cures. Returns 2 when this character can meet
// all of them, 1 for some, 0 for none, -1 when only short of SP, and -2 when nothing is needed.
int ccAI::CheckHealParty(int flag)
{
    int i;
    int j;
    int n;
    int m;
    int m2;
    int m3;
    int result;
    short* sl;
    ccChar* pp;
    ccCondition* cp;
    ccItemList* il;

    for (i = 0, m = 0; i < 3; i++) {
        pp = getPartyMenberChar(i);
        if (pp) {
            cp = &pp->condition;
            if (pp->condition.dead) {
                m |= 1;
            }
            if (!pp->condition.dead && CheckNeedHealing(pp, flag)) {
                m |= 2;
            }
            if (!cp->dead && CheckConditionMinus(pp, -1)) {
                m |= 4;
            }
            if (!cp->dead && CheckConditionMinus(pp, -2)) {
                m |= 8;
            }
        }
    }
    if (!m) {
        return -2;
    }
    m2 = m;
    m3 = 0;
    sl = SkillListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 20; i++) {
        j = sl[i];
        if (j != -1) {
            if (j == 180) {
                if (ccSkillCostCheck(bodyPtr, j)) {
                    m &= ~1;
                }
                else {
                    m3 |= 1;
                }
            }
            else if ((unsigned int)(j - 150) <= 4 || j == 155) {
                if (ccSkillCostCheck(bodyPtr, j)) {
                    m &= ~2;
                }
                else {
                    m3 |= 2;
                }
            }
            else if (j == 178) {
                if (ccSkillCostCheck(bodyPtr, j)) {
                    m &= ~4;
                }
                else {
                    m3 |= 4;
                }
            }
            else if (j == 179) {
                if (ccSkillCostCheck(bodyPtr, j)) {
                    m &= ~8;
                }
                else {
                    m3 |= 8;
                }
            }
        }
    }
    il = ItemListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        if (CheckUsableItem(il[i].category << 16) && il[i].id != -1) {
            n = (il[i].category << 16) | il[i].id;
            if (ccGetItemParam(n)->skillID == 180) {
                m &= ~1;
            }
            if (il[i].category == 0 && (il[i].id == 21 || il[i].id == 22)) {
                m &= ~2;
            }
            if (ccGetSkillParam(ccGetItemParam(n)->skillID)->type & 0x40000) {
                m &= ~2;
            }
            if (ccGetItemParam(n)->skillID == 178) {
                m &= ~4;
            }
            if (ccGetItemParam(n)->skillID == 179) {
                m &= ~8;
            }
        }
    }
    if (!m) {
        result = 2;
    }
    else if (m != m2) {
        result = 1;
    }
    else if (m == m2) {
        if (m3) {
            result = -1;
        }
        else {
            result = 0;
        }
    }
    return result;
}
// Picks the cheapest affordable heal covering tp's missing HP, else the strongest one available.
int ccAI::SearchHealSkill(ccChar* tp)
{
    int nhp;
    int rhp;
    int thp;
    int mhp;
    int i;
    int m;
    int n;
    int result;
    short* sl;

    thp = 9999;
    mhp = 0;
    n = m = -1;
    result = 0;
    nhp = LostHP(tp->maxHP, tp->HP);
    sl = SkillListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 20; i++) {
        if (sl[i] != -1) {
            switch (sl[i]) {
            case 150:
            case 153:
                rhp = 150;
                break;
            case 151:
            case 154:
                rhp = 400;
                break;
            case 152:
            case 155:
                rhp = tp->maxHP;
                break;
            default:
                rhp = 0;
                break;
            }
            if (rhp && ccSkillCostCheck(bodyPtr, sl[i])) {
                if (nhp <= rhp) {
                    if (thp >= rhp) {
                        n = sl[i];
                        thp = rhp;
                    }
                }
                else if (rhp > mhp) {
                    m = sl[i];
                    mhp = rhp;
                }
            }
        }
    }
    if (n != -1) {
        result = n;
    }
    else if (m != -1) {
        result = m;
    }
    return result;
}
// Item IDs carry the category in the high half; categories 10 to 15 can be used in the field.
int ccAI::CheckUsableItem(int itemID)
{
    switch (itemID >> 16) {
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        return 1;
    }
    return 0;
}
int ccAI::CheckItemList(int itemID)
{
    int i;
    int c;
    int n;
    ccItemList* il;

    n = itemID & 0xFFFF;
    c = itemID >> 16;
    il = ItemListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        if (c == il[i].category && n == il[i].id) {
            return il[i].num;
        }
    }
    return 0;
}
// Counts the usable items of one kind: 0 revive, 2 heal, 4/5 by skill, 6 buff, 7 debuff, 8 attack.
int ccAI::CheckItemList2(int itype)
{
    int i;
    int m;
    int sid;
    int result;
    ccItemList* il;
    ccItemParam* ip;
    ccSkillParam* sp;

    il = ItemListOf(saveData, bodyPtr->base->id);
    result = 0;
    for (i = 0; i < 40; i++) {
        m = il[i].category << 16;
        if (CheckUsableItem(m) && il[i].id != -1) {
            ip = ccGetItemParam(m | il[i].id);
            sid = ip->skillID;
            if (sid != -1) {
                sp = ccGetSkillParam(sid);
            }
            else {
                sp = 0;
            }
            switch (itype) {
            case 0:
                if (sid == 180) {
                    result++;
                }
                break;
            case 1:
                if (il[i].category == 0 && (il[i].id == 21 || il[i].id == 22)) {
                    result++;
                }
                break;
            case 2:
                if (sp && (sp->type & 0x40000)) {
                    result++;
                }
                break;
            case 3:
                if (il[i].category == 0 && (il[i].id == 21 || il[i].id == 22 || il[i].id == 18 || il[i].id == 19 || il[i].id == 20)) {
                    result++;
                }
                break;
            case 4:
                if (sid == 178) {
                    result++;
                }
                break;
            case 5:
                if (sid == 179) {
                    result++;
                }
                break;
            case 6:
                if (sp && (sp->type & 0x10000)) {
                    result++;
                }
                break;
            case 7:
                if (sp && (sp->type & 0x20000)) {
                    result++;
                }
                break;
            case 8:
                if (sp && sp->atk > 0 && (sp->targetType & 0xE0)) {
                    result++;
                }
                break;
            }
        }
    }
    return result;
}
// Uses one of an item; returns the number left, or -1 when the character has none.
int ccAI::ConsumeItemList(int itemID)
{
    int c;
    int i;
    int n;
    ccItemList* il;

    n = itemID & 0xFFFF;
    c = itemID >> 16;
    il = ItemListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        if (c != il[i].category || n != il[i].id) {
            continue;
        }
        if (--il[i].num <= 0) {
            il[i].id = -1;
            il[i].category = -1;
            il[i].num = 0;
        }
        return il[i].num;
    }
    return -1;
}
// Returns the ID of a carried item that casts skill n, or -1.
int ccAI::SearchItemListBySkill(int n)
{
    ccItemList* il;
    int i;
    int m;
    int result;

    il = ItemListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        m = il[i].category << 16;
        if (CheckUsableItem(m) && il[i].id != -1 && il[i].num) {
            result = m | il[i].id;
            if (n == ccGetItemParam(result)->skillID) {
                return result;
            }
        }
    }
    return -1;
}
// Finds a healing item sized for n missing HP; falls back to the last healing item seen.
int ccAI::SearchItemListByHeal(int n)
{
    ccItemList* il;
    int i;
    int m;
    int result;

    result = -1;
    il = ItemListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        if (CheckUsableItem(il[i].category << 16) && il[i].id != -1 && il[i].num) {
            m = (il[i].category << 16) | il[i].id;
            if (ccGetSkillParam(ccGetItemParam(m)->skillID)->type & 0x40000) {
                switch (ccGetItemParam(m)->skillID) {
                case 150:
                case 153:
                    if (n <= 150) {
                        return m;
                    }
                    result = m;
                    break;
                case 151:
                case 154:
                    if (n > 150 && n <= 400) {
                        return m;
                    }
                    result = m;
                    break;
                case 152:
                case 155:
                    if (n > 800) {
                        return m;
                    }
                    result = m;
                    break;
                case 295:
                    if (n > 400 && n <= 800) {
                        return m;
                    }
                    result = m;
                    break;
                }
            }
            else if (il[i].category == 10 && (il[i].id == 21 || il[i].id == 22)) {
                if (n > 800) {
                    return m;
                }
                result = m;
            }
        }
    }
    return result;
}
int ccAI::SearchItemListByBuff()
{
    ccItemList* il;
    int i;
    int m;
    int s;

    il = ItemListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        m = il[i].category << 16;
        if (CheckUsableItem(m) && il[i].id != -1 && il[i].num) {
            s = ccGetItemParam(m | il[i].id)->skillID;
            if ((ccGetSkillParam(s)->type & 0x10000) && s != 178 && s != 179 && s != 180) {
                return 1;
            }
        }
    }
    return 0;
}
int ccAI::SearchItemListByDebuff()
{
    ccItemList* il;
    int i;
    int m;

    il = ItemListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        m = il[i].category << 16;
        if (CheckUsableItem(m) && il[i].id != -1 && il[i].num) {
            if (ccGetSkillParam(ccGetItemParam(m | il[i].id)->skillID)->type & 0x20000) {
                return 1;
            }
        }
    }
    return 0;
}
int ccAI::SearchItemListByMagicAttack()
{
    ccItemList* il;
    int i;
    int m;

    il = ItemListOf(saveData, bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        m = il[i].category << 16;
        if (CheckUsableItem(m) && il[i].id != -1 && il[i].num) {
            if (ccSkillCheckType(ccGetSkillParam(ccGetItemParam(m | il[i].id)->skillID)) == 1) {
                return 1;
            }
        }
    }
    return 0;
}
int ccAI::StopNormalAttack()
{
    int sid;

    sid = bodyPtr->skillID;
    if (sid == 1) {
        ccSkillRequest(bodyPtr, 0, 0);
    }
    return sid;
}
// Returns the cast result: -1 when the body cannot act or is out of range, 1 once the skill starts.
int ccAI::UseSkill(int sid, ccChar* target)
{
    int result;
    ccSpcChar* bp;

    result = 0;
    if (sid < 0 || sid >= 304) {
        return 0;
    }
    bp = (ccSpcChar*)bodyPtr;
    if (!bp->CheckAction(3)) {
        return -1;
    }
    if (target && ccCheckTarget(target)) {
        if (!DeadOf(target)) {
            if (!(bp->base->type & 1) && (bp->base->type & 4)) {
                result = ((ccFellow*)bodyPtr)->UseSkill(sid, target);
                if (result == -1) {
                    FollowTarget(target);
                }
                else if (result == 1 && chatCmd == 5) {
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
        }
        // Skill 180 revives, so it alone may target the dead.
        else if (sid == 180 && DeadOf(target) != 0 && DeadOf(target) != 5) {
            if (!(bp->base->type & 1) && (bp->base->type & 4)) {
                result = ((ccFellow*)bodyPtr)->UseSkill(sid, target);
                if (result == -1) {
                    FollowTarget(target);
                }
                else if (result == 1 && chatCmd == 5) {
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
        }
        else {
            goto cancel;
        }
    }
    else {
cancel:
        if (chatCmd != -1) {
            chatCmd = -1;
            chatCmdFlag = 0;
            if (strategyCMD == 5) {
                ChangeStrategyCMD(strategyCMD);
            }
        }
        targetFlag = 0;
        targetPtr = 0;
        if (bp->CheckAction(0)) {
            bp->targetChar = 0;
        }
    }
    return result;
}
// Returns 1 when the item's effect needs follow-up by the caller.
int ccAI::UseItem(int iid, ccChar* target)
{
    int result;
    ccSpcChar* bp;
    ccCondition* cp;

    result = 0;
    bp = (ccSpcChar*)bodyPtr;
    cp = &bp->condition;
    if (!bp->condition.sleep && !cp->hold && !cp->paralysis && !cp->charm && !cp->confusion && CheckUsableItem(iid) && CheckItemList(iid) && ccCheckTarget(target)
        && (DeadOf(target) <= 1 || (DeadOf(target) != 0 && ccGetItemParam(iid)->skillID == 180))) {
        ccUseItemRequest(bodyPtr, target, iid, 0);
        ConsumeItemList(iid);
        if (chatCmd == 99) {
            chatCmd = -1;
            chatCmdFlag = 0;
        }
        switch (iid >> 16) {
        case 10:
            switch (iid & 0xFFFF) {
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
                break;
            default:
                result = 1;
                break;
            }
            break;
        case 11:
            result = 1;
            break;
        case 13:
        case 14:
        case 15:
            break;
        default:
            result = 1;
            break;
        }
    }
    else {
        if (chatCmd != -1) {
            chatCmd = -1;
            chatCmdFlag = 0;
        }
        targetFlag = 0;
        targetPtr = 0;
        if (bp->CheckAction(0)) {
            bp->targetChar = 0;
        }
    }
    return result;
}
// Switches the AI mode; unless f is set the change is announced to this character's own queue first.
void ccAI::ChangeMode(int n, int f)
{
    int i;

    if (mode == n) {
        return;
    }
    if (!f) {
        i = sysMsg.id;
        if (i == -1) {
            return;
        }
        SysMsgSend(n | 0xC0000, mode, i, i, 0, 0);
    }
    modeOld = mode;
    mode = n;
    if (n == 3) {
        battleFlag = 1;
        attackCycle = 0;
    }
    else if (n == 1) {
        battleFlag = -1;
    }
}
// True when tp (or this character) is below full HP, or below its healRate percentage in battle.
int ccAI::CheckNeedHealing(ccChar* tp, int flag)
{
    int result;
    int n;
    ccCondition* cd;

    result = 0;
    if (!tp) {
        tp = bodyPtr;
    }
    cd = &tp->condition;
    if (cd->dead != 0 && cd->dead != 5) {
        return 0;
    }
    if (flag || game->inBattle != 1 || (strategy == 3 && bodyPtr == tp)) {
        n = tp->maxHP;
    }
    else {
        n = HealLine(tp->maxHP, bodyPtr->base->id);
    }
    if (tp->HP < n) {
        result = 1;
    }
    return result;
}
// Returns the ID of a debuff or bad status on p (this character when null), or 0. n names one
// status to test; -1 selects the physical group, -2 the magical group and -3 all of them.
int ccAI::CheckConditionMinus(ccChar* p, int n)
{
    ccAttribute* ap;
    ccBattleAbility* bp;
    ccCondition* cp;
    int result;

    result = 0;
    if (!p) {
        p = bodyPtr;
    }
    cp = &p->condition;
    if (p->condition.dead != 0 && p->condition.dead != 5) {
        return 0;
    }
    if (p->base->type & 0x60) {
        bp = &((ccEnemyParam*)p->personality)->temp.battleAbility;
        ap = &((ccEnemyParam*)p->personality)->temp.attribute;
    }
    else if (p->base->type & 0x80) {
        bp = &((ccBossParam*)p->personality)->temp.battleAbility;
        ap = &((ccBossParam*)p->personality)->temp.attribute;
    }
    else if (p->base->type & 4) {
        bp = &((ccSpcParam*)p->personality)->temp.battleAbility;
        ap = &((ccSpcParam*)p->personality)->temp.attribute;
    }
    else {
        return 0;
    }
    if (n == -1) {
        if (ap->soil < 0) {
            result = 169;
        }
        if (ap->water < 0) {
            result = 170;
        }
        if (ap->fire < 0) {
            result = 171;
        }
        if (ap->wind < 0) {
            result = 172;
        }
        if (ap->thunder < 0) {
            result = 173;
        }
        if (ap->dark < 0) {
            result = 174;
        }
        if (bp->pAtk < 0) {
            result = 163;
        }
        if (bp->pDef < 0) {
            result = 164;
        }
        if (bp->pHit < 0) {
            result = 165;
        }
        if (cp->poison) {
            result = 156;
        }
        if (cp->speedValue < 1.0f) {
            result = 158;
        }
        if (cp->paralysis) {
            result = 157;
        }
    }
    else if (n == -2) {
        if (bp->mAtk < 0) {
            result = 166;
        }
        if (bp->mDef < 0) {
            result = 167;
        }
        if (bp->mHit < 0) {
            result = 168;
        }
        if (cp->curse) {
            result = 162;
        }
        if (cp->sleep) {
            result = 160;
        }
        if (cp->confusion) {
            result = 161;
        }
        if (cp->charm) {
            result = 159;
        }
    }
    else if (n == -3) {
        if (ap->soil < 0) {
            result = 169;
        }
        if (ap->water < 0) {
            result = 170;
        }
        if (ap->fire < 0) {
            result = 171;
        }
        if (ap->wind < 0) {
            result = 172;
        }
        if (ap->thunder < 0) {
            result = 173;
        }
        if (ap->dark < 0) {
            result = 174;
        }
        if (bp->pAtk < 0) {
            result = 163;
        }
        if (bp->pDef < 0) {
            result = 164;
        }
        if (bp->pHit < 0) {
            result = 165;
        }
        if (bp->mAtk < 0) {
            result = 166;
        }
        if (bp->mDef < 0) {
            result = 167;
        }
        if (bp->mHit < 0) {
            result = 168;
        }
        if (cp->speedValue < 1.0f) {
            result = 158;
        }
        if (cp->curse) {
            result = 162;
        }
        if (cp->paralysis) {
            result = 157;
        }
        if (cp->sleep) {
            result = 160;
        }
        if (cp->poison) {
            result = 156;
        }
        if (cp->confusion) {
            result = 161;
        }
        if (cp->charm) {
            result = 159;
        }
    }
    else {
        switch (n) {
        case 156:
            if (cp->poison) {
                result = 156;
            }
            break;
        case 157:
            if (cp->paralysis) {
                result = 157;
            }
            break;
        case 158:
            if (cp->speedValue < 1.0f) {
                result = 158;
            }
            break;
        case 159:
            if (cp->charm) {
                result = 159;
            }
            break;
        case 160:
            if (cp->sleep) {
                result = 160;
            }
            break;
        case 161:
            if (cp->confusion) {
                result = 161;
            }
            break;
        case 163:
            if (bp->pAtk < 0) {
                result = 163;
            }
            break;
        case 162:
            if (cp->curse) {
                result = 162;
            }
            break;
        case 164:
            if (bp->pDef < 0) {
                result = 164;
            }
            break;
        case 165:
            if (bp->pHit < 0) {
                result = 165;
            }
            break;
        case 166:
            if (bp->mAtk < 0) {
                result = 166;
            }
            break;
        case 167:
            if (bp->mDef < 0) {
                result = 167;
            }
            break;
        case 168:
            if (bp->mHit < 0) {
                result = 168;
            }
            break;
        case 169:
            if (ap->soil < 0) {
                result = 169;
            }
            break;
        case 170:
            if (ap->water < 0) {
                result = 170;
            }
            break;
        case 171:
            if (ap->fire < 0) {
                result = 171;
            }
            break;
        case 172:
            if (ap->wind < 0) {
                result = 172;
            }
            break;
        case 173:
            if (ap->thunder < 0) {
                result = 173;
            }
            break;
        case 174:
            if (ap->dark < 0) {
                result = 174;
            }
            break;
        }
    }
    return result;
}
// Casts a ray ahead of the body along d (or the current facing for -999) and reports a wall hit.
int ccAI::CheckFrontObstacle(float d)
{
    float dd;
    sceVu0FVECTOR sp;
    sceVu0FVECTOR ep;
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    sceVu0CopyVector(sp, bp->pos);
    if (d == -999.0f) {
        sceVu0CopyVector(ep, bp->dirc);
    }
    else {
        ep[2] = d;
    }
    sp[2] += 99.0f;
    dd = bp->bodyHit.radius + 1.1f * bp->speed;
    ep[0] = dd * sinf(ep[2]);
    ep[1] = -1.0f * dd * cosf(ep[2]);
    ep[2] = 0.0f;
    sceVu0AddVector(ep, ep, sp);
    ep[3] = 1.0f;
    dd = ccHitCheckLM(sp, ep, 1);
    if (-1.0f != dd) {
        return 1;
    }
    return 0;
}
#ifdef NON_MATCHING
// Probes six rays fanned around the goal direction and picks an open heading into aiOpenDirc.
// Returns 0 when the way ahead is clear, 1 or 2 when a detour was chosen, and -1 when boxed in.
int ccAI::CheckFrontObstacleF(float* goal)
{
    int result;
    short d;
    float dd;
    float hh;
    float ww;
    sceVu0FVECTOR pp;
    sceVu0FVECTOR sp;
    sceVu0FVECTOR ep;
    sceVu0FVECTOR rt;
    char tt[6];
    ccSpcChar* bp;

    result = 0;
    bp = (ccSpcChar*)bodyPtr;
    hh = bp->bodyHit.height;
    ww = CFOFP * bp->bodyHit.radius;
    sceVu0CopyVector(pp, bp->pos);
    sceVu0SubVector(sp, goal, pp);
    __asm__ volatile("sq $zero, 0x0(%0)" : : "r"(rt) : "memory");
    d = RAD2DEG(atan2f(sp[1], sp[0]));
    d += 0x4000;
    rt[2] = DEG2RAD(d);
    pp[2] += hh;
    sceVu0CopyVector(sp, pp);
    dd = 1.5f * ww;
    ep[0] = dd * sinf(rt[2]);
    ep[1] = -1.0f * dd * cosf(rt[2]);
    ep[2] = 0.0f;
    sceVu0AddVector(ep, ep, sp);
    ep[3] = 1.0f;
    dd = ccHitCheckLM(sp, ep, 1);
    if (-1.0f == dd) {
        return result;
    }
    sceVu0CopyVector(sp, pp);
    dd = ww * sqrt(2.0);
    ep[2] = DEG2RAD(RAD2DEG(rt[2]) - 0x2000);
    ep[0] = dd * sinf(ep[2]);
    ep[1] = -1.0f * dd * cosf(ep[2]);
    ep[2] = 0.0f;
    sceVu0AddVector(ep, ep, sp);
    ep[3] = 1.0f;
    dd = ccHitCheckLM(sp, ep, 1);
    if (-1.0f == dd) {
        sceVu0CopyVector(sp, ep);
        sceVu0CopyVector(ep, goal);
        dd = ccHitCheckLM(sp, ep, 1);
        if (-1.0f == dd) {
            tt[0] = 0;
        }
        else {
            tt[0] = 1;
        }
    }
    else {
        tt[0] = 2;
    }
    sceVu0CopyVector(sp, pp);
    dd = ww * sqrt(2.0);
    ep[2] = DEG2RAD(RAD2DEG(rt[2]) + 0x2000);
    ep[0] = dd * sinf(ep[2]);
    ep[1] = -1.0f * dd * cosf(ep[2]);
    ep[2] = 0.0f;
    sceVu0AddVector(ep, ep, sp);
    ep[3] = 1.0f;
    dd = ccHitCheckLM(sp, ep, 1);
    if (-1.0f == dd) {
        sceVu0CopyVector(sp, ep);
        sceVu0CopyVector(ep, goal);
        dd = ccHitCheckLM(sp, ep, 1);
        if (-1.0f == dd) {
            tt[1] = 0;
        }
        else {
            tt[1] = 1;
        }
    }
    else {
        tt[1] = 2;
    }
    sceVu0CopyVector(sp, pp);
    dd = ww * sqrt(5.0);
    ep[2] = DEG2RAD(RAD2DEG(rt[2]) - RAD2DEG(atan2(2.0, 1.0)));
    ep[0] = dd * sinf(ep[2]);
    ep[1] = -1.0f * dd * cosf(ep[2]);
    ep[2] = 0.0f;
    sceVu0AddVector(ep, ep, sp);
    ep[3] = 1.0f;
    dd = ccHitCheckLM(sp, ep, 1);
    if (-1.0f == dd) {
        sceVu0CopyVector(sp, ep);
        sceVu0CopyVector(ep, goal);
        dd = ccHitCheckLM(sp, ep, 1);
        if (-1.0f == dd) {
            tt[2] = 0;
        }
        else {
            tt[2] = 1;
        }
    }
    else {
        tt[2] = 2;
    }
    sceVu0CopyVector(sp, pp);
    dd = ww * sqrt(5.0);
    ep[2] = DEG2RAD(RAD2DEG(rt[2]) + RAD2DEG(atan2(2.0, 1.0)));
    ep[0] = dd * sinf(ep[2]);
    ep[1] = -1.0f * dd * cosf(ep[2]);
    ep[2] = 0.0f;
    sceVu0AddVector(ep, ep, sp);
    ep[3] = 1.0f;
    dd = ccHitCheckLM(sp, ep, 1);
    if (-1.0f == dd) {
        sceVu0CopyVector(sp, ep);
        sceVu0CopyVector(ep, goal);
        dd = ccHitCheckLM(sp, ep, 1);
        if (-1.0f == dd) {
            tt[3] = 0;
        }
        else {
            tt[3] = 1;
        }
    }
    else {
        tt[3] = 2;
    }
    sceVu0CopyVector(sp, pp);
    dd = 2.0f * ww;
    ep[2] = DEG2RAD(RAD2DEG(rt[2]) - 0x4800);
    ep[0] = dd * sinf(ep[2]);
    ep[1] = -1.0f * dd * cosf(ep[2]);
    ep[2] = 0.0f;
    sceVu0AddVector(ep, ep, sp);
    ep[3] = 1.0f;
    dd = ccHitCheckLM(sp, ep, 1);
    if (-1.0f == dd) {
        sceVu0CopyVector(sp, ep);
        sceVu0CopyVector(ep, goal);
        dd = ccHitCheckLM(sp, ep, 1);
        if (-1.0f == dd) {
            tt[4] = 0;
        }
        else {
            tt[4] = 1;
        }
    }
    else {
        tt[4] = 2;
    }
    sceVu0CopyVector(sp, pp);
    dd = 2.0f * ww;
    ep[2] = DEG2RAD(RAD2DEG(rt[2]) + 0x4800);
    ep[0] = dd * sinf(ep[2]);
    ep[1] = -1.0f * dd * cosf(ep[2]);
    ep[2] = 0.0f;
    sceVu0AddVector(ep, ep, sp);
    ep[3] = 1.0f;
    dd = ccHitCheckLM(sp, ep, 1);
    if (-1.0f == dd) {
        sceVu0CopyVector(sp, ep);
        sceVu0CopyVector(ep, goal);
        dd = ccHitCheckLM(sp, ep, 1);
        if (-1.0f == dd) {
            tt[5] = 0;
        }
        else {
            tt[5] = 1;
        }
    }
    else {
        tt[5] = 2;
    }
    result = 1;
    if (tt[0] != 2) {
        if (tt[1] == 0 && tt[0] != 0) {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) + 0x2000);
        }
        else {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) - 0x2000);
        }
    }
    else if (tt[1] != 2) {
        if (tt[2] == 0 && tt[1] != 0) {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) - RAD2DEG(atan2(2.0, 1.0)));
        }
        else {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) + 0x2000);
        }
    }
    else if (tt[2] != 2) {
        if (tt[3] == 0 && tt[2] != 0) {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) + RAD2DEG(atan2(2.0, 1.0)));
        }
        else {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) - RAD2DEG(atan2(2.0, 1.0)));
        }
    }
    else if (tt[3] != 2) {
        if (tt[4] == 0 && tt[3] != 0) {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) - 0x4800);
        }
        else {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) + RAD2DEG(atan2(2.0, 1.0)));
        }
    }
    else if (tt[4] != 2) {
        result = 2;
        if (tt[5] == 0 && tt[4] != 0) {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) + 0x4800);
        }
        else {
            aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) - 0x4800);
        }
    }
    else if (tt[5] != 2) {
        result = 2;
        aiOpenDirc = DEG2RAD(RAD2DEG(rt[2]) + 0x4800);
    }
    else {
        result = -1;
    }
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/personal", CheckFrontObstacleF__4ccAIFPf);
#endif
void ccAI::SysMsgEntry()
{
    ccAISysMsgEntry(this, &sysMsg);
}
void ccAI::SysMsgWithdrawal()
{
    ccAISysMsgWithdrawal(sysMsg.id);
}
// Handles every queued AI system message for this character. Returns the last skill/item result.
int ccAI::ReadSysMsg()
{
    ccAISysMsg* m;
    int n;
    int of;
    int result;
    ccChar* sp;
    ccChar* tp;

    of = 0;
    result = 0;
    while (sysMsg.msgNum) {
        m = &sysMsg.msgBuff[sysMsg.msgTop];
        if (m->sender == sysMsg.id) {
            of = 1;
        }
        sp = ccAISysMsgCheckEntryChar(m->sender);
        switch (m->name & 0xFFFF0000) {
        case 0x00000:
            switch (m->name & 0xFFFF) {
            case 6:
                if (((ccSpcChar*)bodyPtr)->partyFlag && ((ccSpcChar*)bodyPtr)->CheckAction(5)) {
                    ((ccSpcChar*)bodyPtr)->actNum = 1;
                    if (!of) {
                        ccAISysMsgSend(0x10002, -1, sysMsg.id, m->sender, 0, 0);
                    }
                }
                break;
            case 7:
                if (((ccSpcChar*)bodyPtr)->partyFlag) {
                    ((ccSpcChar*)bodyPtr)->TransferOut();
                    if (!of) {
                        ccAISysMsgSend(0x10002, -1, sysMsg.id, m->sender, 0, 0);
                    }
                }
                break;
            case 23:
            case 24:
                break;
            }
            break;
        case 0x10000:
            if (!ocarinaUseFlag) {
                switch (m->name & 0xFFFF) {
                case 1:
                    ccAISysMsgSend(0x10003, -1, sysMsg.id, m->sender, 0, 0);
                    break;
                case 4:
                    if (mode == 1 || mode == 2) {
                        if (!of) {
                            ChangeMode(5, 0);
                            if (!navi.finishFlag) {
                                navi.finishFlag = 1;
                            }
                            ccAISysMsgSend(0x10002, -1, sysMsg.id, m->sender, 0, 0);
                        }
                    }
                    else {
                        ccAISysMsgSend(0x10003, -1, sysMsg.id, m->sender, 0, 0);
                    }
                    break;
                case 9:
                    if (of) {
                        ChatMessageLevelDown();
                    }
                    break;
                case 10:
                    if (of) {
                        ChatMessageLevelUp();
                    }
                    else {
                        ccAISysMsgSendP(0x1000B, -1, sysMsg.id, sysMsg.id, 0, 15, -1, m->pointer);
                    }
                    break;
                case 11:
                    ChatMessageGratsLevelUp((ccChar*)m->pointer);
                    break;
                case 12:
                    if (of) {
                        ccAISysMsgDeleteDelay(0x1000D, sysMsg.id, sysMsg.id);
                        ccAISysMsgSendP(0x1000D, -1, sysMsg.id, sysMsg.id, 0, 60, -1, bodyPtr);
                    }
                    else {
                        ChatMessageDeadOtherFellow(CharName((ccChar*)m->pointer));
                    }
                    break;
                case 13:
                    if (bodyPtr->condition.dead == 2 || bodyPtr->condition.dead == 3 || bodyPtr->condition.dead == 4) {
                        if ((rand() >> 3) & 1) {
                            ChatMessageGhostCondition();
                        }
                        ccAISysMsgSendP(0x1000D, -1, sysMsg.id, sysMsg.id, 0, 90, -1, bodyPtr);
                    }
                    break;
                case 14:
                    ChatMessageQuitPucciguso();
                    break;
                case 15:
                    if (!of && game->inBattle != 1) {
                        ChatMessageOpenTrapBox();
                    }
                    break;
                case 16:
                    if (!of && game->inBattle != 1) {
                        ChatMessageOpenTreasureBox();
                    }
                    break;
                case 17:
                    if (game->inBattle != 1) {
                        ChatMessagePresentOtherFellow((ccChar*)m->pointer);
                    }
                    break;
                case 18:
                    if (CheckConditionMinus(bodyPtr, -3)) {
                        if ((rand() >> 3) & 1) {
                            ChatMessageTreatmentPlz();
                        }
                        ccAISysMsgSendP(0x10012, -1, m->sender, m->receiver, 0, 150, -1, m->pointer);
                    }
                    break;
                case 19:
                    if (goBackFlag) {
                        ChatMessageWaitPlz();
                        ccAISysMsgSendP(0x10013, -1, m->sender, m->receiver, 0, 300, -1, m->pointer);
                    }
                    break;
                case 20:
                    if (((ccSpcChar*)bodyPtr)->moveFlag && game->inBattle != 1) {
                        // Always true: the one-bit flag is compared with -1.
                        if (goBackFlag != -1) {
                            ChatMessageWalkingTalk();
                        }
                        ccAISysMsgSendP(0x10014, -1, m->sender, m->receiver, 0, (rand() >> 3) % 3 * 11 + 300, -1, m->pointer);
                    }
                    break;
                case 21:
                    if (game->area) {
                        if (((ccSpcChar*)bodyPtr)->CheckAction(1) && game->inBattle != 1) {
                            if (GhostOf((ccSpcChar*)bodyPtr) == 0) {
                                ChatMessageNeutral();
                            }
                            ccAISysMsgSendP(0x10015, -1, m->sender, m->receiver, 0, (rand() >> 3) % 3 * 11 + 500, -1, m->pointer);
                        }
                    }
                    break;
                case 22:
                    if (bodyPtr->HP < MaxHPOf(bodyPtr) / 3 && !(CheckSkillMask() & 4)) {
                        if (GhostOf((ccSpcChar*)bodyPtr) == 0) {
                            ChatMessageHealPlz();
                        }
                        ccAISysMsgSendP(0x10016, -1, m->sender, m->receiver, 0, (rand() >> 3) % 3 * 11 + 500, -1, m->pointer);
                    }
                    break;
                }
            }
            break;
        case 0x20000:
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                result = UseSkill(SearchHealSkill(tp), tp);
                if (result == -1) {
                    ccAISysMsgSend(m->name, m->state, m->sender, m->receiver, m->priority, 45);
                }
                else if (result == 1 && sysMsg.id != n) {
                    ChatMessageHealStart();
                }
                if (chatCmd == 16 && game->inBattle != 1) {
                    skillMask = 0;
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
            break;
        case 0x30000:
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                result = UseSkill(0xB2, tp);
                if (result == -1) {
                    ccAISysMsgSend(m->name, m->state, m->sender, m->receiver, m->priority, 45);
                }
                else if (result == 1 && sysMsg.id != n) {
                    ChatMessageCureStart();
                }
                if (chatCmd == 16 && game->inBattle != 1) {
                    skillMask = 0;
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
            break;
        case 0x40000:
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                result = UseSkill(0xB3, tp);
                if (result == -1) {
                    ccAISysMsgSend(m->name, m->state, m->sender, m->receiver, m->priority, 45);
                }
                else if (result == 1 && sysMsg.id != n) {
                    ChatMessageCureStart();
                }
                if (chatCmd == 16 && game->inBattle != 1) {
                    skillMask = 0;
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
            break;
        case 0x50000:
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                result = UseSkill(0xB4, tp);
                if (result == -1) {
                    ccAISysMsgSend(m->name, m->state, m->sender, m->receiver, m->priority, 45);
                }
                else if (result == 1 && sysMsg.id != n) {
                    ChatMessageResurrectStart();
                }
                if (chatCmd == 16 && game->inBattle != 1) {
                    skillMask = 0;
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
            break;
        case 0x60000:
            if (!ocarinaUseFlag) {
                result = UseSkill(m->param, (ccChar*)m->pointer);
                if (result == -1) {
                    ccAISysMsgSendP(m->name, m->state, m->sender, m->receiver, m->priority, 45, m->param, m->pointer);
                }
                if ((chatCmd == 18 || chatCmd == 17) && game->inBattle != 1) {
                    skillMask = 0;
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
            break;
        case 0x70000:
            if (!ocarinaUseFlag) {
                result = UseItem(m->param, (ccChar*)m->pointer);
                if (chatCmd == 16 && game->inBattle != 1) {
                    skillMask = 0;
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
            break;
        case 0x80000:
        case 0x90000:
        case 0xA0000:
        case 0xB0000:
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                result = UseItem(m->param, tp);
                if (result == 1 && sysMsg.id != n) {
                    switch (m->name & 0xFFFF0000) {
                    case 0x80000:
                        ChatMessageHealStart();
                        break;
                    case 0x90000:
                    case 0xA0000:
                        ChatMessageCureStart();
                        break;
                    case 0xB0000:
                        ChatMessageResurrectStart();
                        break;
                    }
                }
                if (chatCmd == 16 && game->inBattle != 1) {
                    skillMask = 0;
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
            break;
        }
        sysMsg.msgNum--;
        if (sysMsg.msgTop == sysMsg.msgTail) {
            if (++sysMsg.msgTail >= sysMsg.msgMax) {
                sysMsg.msgTail = 0;
            }
        }
        if (++sysMsg.msgTop >= sysMsg.msgMax) {
            sysMsg.msgTop = 0;
        }
    }
    return result;
}
// Drains the message queue without acting on it.
int ccAI::ReadSysMsg2()
{
    ccAISysMsg* m;
    int of;
    int result;
    ccChar* sp;

    result = 0;
    of = 0;
    while (sysMsg.msgNum) {
        m = &sysMsg.msgBuff[sysMsg.msgTop];
        if (m->sender == sysMsg.id) {
            of = 1;
        }
        sp = ccAISysMsgCheckEntryChar(m->sender);
        sysMsg.msgNum--;
        if (sysMsg.msgTop == sysMsg.msgTail) {
            if (++sysMsg.msgTail >= sysMsg.msgMax) {
                sysMsg.msgTail = 0;
            }
        }
        if (++sysMsg.msgTop >= sysMsg.msgMax) {
            sysMsg.msgTop = 0;
        }
    }
    return result;
}
ccAISystem::ccAISystem()
{
    int i;

    time = 0;
    entryNum = 0;
    nextID = 0;
    historyTop = 0;
    ocarinaUseFlag = 0;
    for (i = 0; i < 16; i++) {
        msgBuff[i].state = 0;
        msgBuff[i].name = -1;
    }
    for (i = 0; i < 16; i++) {
        msgHistory[i].name = -1;
    }
    for (i = 0; i < 5; i++) {
        entry[i] = 0;
    }
}
// Registers a character's queue under a fresh ID; returns the ID, or -1 when all five slots are taken.
int ccAISystem::AddEntry(ccAI* a, ccAIEntry* p)
{
    int i;
    int j;

    if (entryNum >= 5) {
        return -1;
    }
    for (i = 0; i < 5; i++) {
        if (!entry[i]) {
            break;
        }
    }
retry:
    for (j = 0; j < 5; j++) {
        if (entry[j] && entry[j]->id == nextID) {
            nextID++;
            nextID &= 0x7FFF;
            goto retry;
        }
    }
    entry[i] = p;
    p->id = nextID;
    p->msgMax = 10;
    p->msgNum = 0;
    p->msgTop = 0;
    p->msgTail = 0;
    entryAI[i] = a;
    nextID++;
    entryNum++;
    return entry[i]->id;
}
// Delivers a due message to its receiver, or to every entry for 0xFFFF, and logs it in the history.
// Returns -1 while the message is not due or its sender has left.
int ccAISystem::SendMessage(ccAISysMsg* m)
{
    int i;
    int result;
    int sender; // not in the retail locals; retail reads the sender before the time check

    result = 0;
    sender = m->sender;
    if (m->deliveryTime != Time()) {
        return -1;
    }
    if (!EntryAI(sender)) {
        m->name = -1;
        m->state = 0;
        return -1;
    }
    if (m->priority) {
        if (m->receiver == 0xFFFF) {
            for (i = 0; i < 5; i++) {
                if (entry[i] && ccAISysMsgReceiveTop(entry[i], m)) {
                    result = 1;
                }
            }
        }
        else if (EntryAI(m->receiver)) {
            if (ccAISysMsgReceiveTop(entry[EntryIndex(m->receiver)], m)) {
                result = 1;
            }
        }
    }
    else {
        if (m->receiver == 0xFFFF) {
            for (i = 0; i < 5; i++) {
                if (entry[i] && ccAISysMsgReceiveTail(entry[i], m)) {
                    result = 1;
                }
            }
        }
        else if (EntryAI(m->receiver)) {
            if (ccAISysMsgReceiveTail(entry[EntryIndex(m->receiver)], m)) {
                result = 1;
            }
        }
    }
    if (result) {
        CopyMsg(&msgHistory[historyTop], m);
        if (++historyTop >= 16) {
            historyTop = 0;
        }
    }
    m->name = -1;
    m->state = 0;
    return result;
}
// Finds a delivered message by name; t limits the search to the last t ticks, -1 searches everything.
ccAISysMsg* ccAISystem::SearchHistoryMessage(unsigned int n, int t)
{
    int i;
    int c;
    unsigned int e;

    if (t == -1) {
        for (i = 0; i < 16; i++) {
            if (msgHistory[i].name == n) {
                return &msgHistory[i];
            }
        }
    }
    else {
        e = time - t;
        i = historyTop - 1;
        if (i < 0) {
            i = 15;
        }
        c = 0;
        while (msgHistory[i].deliveryTime >= e) {
            if (msgHistory[i].name == n) {
                return &msgHistory[i];
            }
            i--;
            if (i < 0) {
                i = 15;
            }
            c++;
            if (c > 15) {
                break;
            }
        }
    }
    return 0;
}
// As SearchHistoryMessage, also matching the parameter and, when given, the pointer.
ccAISysMsg* ccAISystem::SearchHistoryMessageP(unsigned int n, int p, int t, void* ptr)
{
    int i;
    int c;
    unsigned int e;

    if (t == -1) {
        for (i = 0; i < 16; i++) {
            if (msgHistory[i].name == n && msgHistory[i].param == p && (!ptr || msgHistory[i].pointer == ptr)) {
                return &msgHistory[i];
            }
        }
    }
    else {
        e = time - t;
        i = historyTop - 1;
        if (i < 0) {
            i = 15;
        }
        c = 0;
        while (msgHistory[i].deliveryTime >= e) {
            if (msgHistory[i].name == n && msgHistory[i].param == p && (!ptr || msgHistory[i].pointer == ptr)) {
                return &msgHistory[i];
            }
            i--;
            if (i < 0) {
                i = 15;
            }
            c++;
            if (c > 15) {
                break;
            }
        }
    }
    return 0;
}
// Sums the damage reports (0x10008) about p in the history; t limits them to the last t ticks.
int ccAISystem::CalcEstimateDamage(ccChar* p, int t)
{
    int i;
    int c;
    int result;
    unsigned int e;

    result = 0;
    if (t == -1) {
        for (i = 0; i < 16; i++) {
            if (msgHistory[i].name == 0x10008 && msgHistory[i].pointer == p) {
                result += msgHistory[i].param;
            }
        }
    }
    else {
        e = time - t;
        i = historyTop - 1;
        if (i < 0) {
            i = 15;
        }
        c = 0;
        while (msgHistory[i].deliveryTime >= e) {
            if (msgHistory[i].name == 0x10008 && msgHistory[i].pointer == p) {
                result += msgHistory[i].param;
            }
            i--;
            if (i < 0) {
                i = 15;
            }
            c++;
            if (c > 15) {
                break;
            }
        }
    }
    return result;
}
// Retail calls this from ccAISysMsgDeleteDelay; MWCC would expand it there.
#pragma dont_inline on
// Cancels queued messages matching the name; 0xFFFF matches any sender or receiver.
int ccAISystem::DeleteDelayMessage(unsigned int n, unsigned short s, unsigned short r)
{
    int i;
    int num;

    num = 0;
    for (i = 0; i < 16; i++) {
        if (msgBuff[i].state) {
            if (msgBuff[i].name == n) {
                if (s == 0xFFFF || msgBuff[i].sender == s) {
                    if (r == 0xFFFF || msgBuff[i].receiver == r) {
                        msgBuff[i].state = 0;
                        num++;
                    }
                }
            }
        }
    }
    return num;
}
#pragma dont_inline reset
// AI message thread: advances the clock and delivers queued messages each frame.
void ccThAISystem(void* data)
{
    ccTscb* tsm = (ccTscb*)data;

    tsm->name = "AI_SYSTEM";
    tsm->func = ccThAISystemDelete;
    tsm->tmng = 0;
    ccAISys = new ccAISystem;
    for (;;) {
        tsm->Breath(1);
        ccAISys->time++;
        ccAISys->Deliver();
    }
}
void ccThAISystemDelete(void*)
{
    delete ccAISys;
}
// Pushes a message onto the front of the receiver's ring buffer, dropping the oldest when full.
int ccAISysMsgReceiveTop(ccAIEntry* receiver, ccAISysMsg* message)
{
    int result;
    ccAISysMsg* mp;

    result = 0;
    if (receiver->msgNum < receiver->msgMax) {
        receiver->msgNum++;
        result = 1;
    }
    else {
        if (--receiver->msgTail < 0) {
            receiver->msgTail = 9;
        }
    }
    if (--receiver->msgTop < 0) {
        receiver->msgTop = 9;
    }
    mp = &receiver->msgBuff[receiver->msgTop];
    *mp = *message;
    return result;
}
// Appends a message to the receiver's ring buffer.
int ccAISysMsgReceiveTail(ccAIEntry* receiver, ccAISysMsg* message)
{
    int result;
    ccAISysMsg* mp;

    result = 0;
    if (receiver->msgNum < receiver->msgMax) {
        receiver->msgNum++;
        if (receiver->msgNum > 1) {
            if (++receiver->msgTail >= 10) {
                receiver->msgTail = 0;
            }
        }
        mp = &receiver->msgBuff[receiver->msgTail];
        *mp = *message;
        result = 1;
    }
    return result;
}
int ccAISysMsgSend(int name, short, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime)
{
    ccAISysMsg* msg;

    msg = ccAISys->NewMessage();
    if (msg) {
        msg->name = name;
        msg->param = 0;
        msg->sender = sender;
        msg->receiver = receiver;
        msg->priority = priority;
        msg->deliveryTime = delayTime + ccAISys->Time();
        return ccAISys->SendMessage(msg);
    }
    return -1;
}
int ccAISysMsgSendP(int name, short, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, int param, void* ptr)
{
    ccAISysMsg* msg;

    msg = ccAISys->NewMessage();
    if (msg) {
        msg->name = name;
        msg->param = param;
        msg->pointer = ptr;
        msg->sender = sender;
        msg->receiver = receiver;
        msg->priority = priority;
        msg->deliveryTime = delayTime + ccAISys->Time();
        return ccAISys->SendMessage(msg);
    }
    return -1;
}
int ccAISysMsgEntry(ccAI* a, ccAIEntry* p)
{
    return ccAISys->AddEntry(a, p);
}
void ccAISysMsgWithdrawal(int id)
{
    ccAISys->Withdrawal(id);
}
ccChar* ccAISysMsgCheckEntryChar(int n)
{
    return ccAISys->CheckEntryChar(n);
}
int ccAISysMsgDeleteDelay(unsigned int n, unsigned short s, unsigned short r)
{
    return ccAISys->DeleteDelayMessage(n, s, r);
}
// Carries out the accepted chat command for this frame. Returns 0 when the command leaves the
// normal behaviour in charge.
int ccAI::ChatCommandExecute()
{
    ccChar* tp;
    ccSpcChar* bp;
    ccCondition* cp;

    if (chatCmdFlag != 2 && chatCmdFlag != 1) {
        return 0;
    }
    bp = (ccSpcChar*)bodyPtr;
    cp = ConditionOf(bp);
    if (bp->partyFlag != 1) {
        return 0;
    }
    if (mode == 6) {
        return 0;
    }
    if (cp->confusion || cp->sleep || cp->charm || cp->hold || cp->paralysis) {
        return 0;
    }
    if (goBackFlag) {
        return 0;
    }
    switch (chatCmd) {
    case 11:
        if (targetPtr != targetPtrCCmd || mode != 3) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            if (!bp->skillID) {
                targetFlag = 1;
                targetPtr = targetPtrCCmd;
                if (bp->CheckAction(0)) {
                    bp->targetChar = targetPtr;
                }
                ChangeMode(3, 0);
            }
        }
        break;
    case 2:
    case 8:
        tp = TargetOf(getPartyMenberChar(0));
        if (ccCheckTarget(tp) && (TypeOf(tp) & 0xE0) && tp->condition.dead <= 1 && targetPtr != tp) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            if (!bp->skillID) {
                targetFlag = 0;
                targetPtr = 0;
            }
        }
        break;
    case 4:
    case 10:
        if (game->inBattle == 1) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            if ((!followSW || !goBackFlag) && mode != 5) {
                targetFlag = 0;
                followSW = 0;
                targetPtr = 0;
                SetBodyMoveRun(bp, 0);
            }
            if (mode != 1 && mode != 2 && mode != 5) {
                ChangeMode(1, 0);
            }
        }
        return 0;
    case 5:
        if (mode != 4) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            if (!bp->skillID) {
                ChangeMode(4, 0);
                navi.finishFlag = 1;
                targetFlag = 1;
                targetPtr = targetPtrCCmd;
                if (bp->CheckAction(0)) {
                    bp->targetChar = targetPtr;
                }
            }
        }
        else {
            if (targetPtr != targetPtrCCmd) {
                navi.finishFlag = 1;
                targetFlag = 1;
                targetPtr = targetPtrCCmd;
                if (bp->CheckAction(0)) {
                    bp->targetChar = targetPtr;
                }
            }
            if (ccCheckTarget(targetPtr) == 0) {
                navi.finishFlag = 1;
                targetFlag = 0;
                targetPtr = 0;
                if (bp->CheckAction(0)) {
                    bp->targetChar = 0;
                }
                chatCmd = -1;
                chatCmdFlag = 0;
                ChangeMode(1, 0);
            }
        }
        break;
    case 99:
        if (bp->skillID == 1) {
            StopNormalAttack();
        }
        if (!bp->skillID && UseItem(chatCmdItem, targetPtrCCmd)) {
            if (firstTime) {
                firstTime = 0;
            }
            return 0;
        }
        break;
    case 19:
        // Use the ocarina once no other member is already doing so.
        if (!ocarinaUseFlag && eventMng->puppetShow != 1 && !ccAISys->SearchHistoryMessage(7, 90) && !ccAISys->SearchQueued(7)) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            if (ccMenu->CheckMenuType() == -1 && !bp->skillID && bp->CheckAction(0)) {
                ccUseItemRequest(bodyPtr, bodyPtr, 0xD0001, 0);
                ConsumeItemList(0xD0001);
                ChatMessageUseOcarina();
                if (!plw.pw->ai->manualSW) {
                    plw.pw->ManualModeAI(0);
                }
                ccAISysMsgSend(6, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), 0xFFFF, 0, 1);
                ccAISysMsgSend(7, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), 0xFFFF, 0, 50);
                ocarinaUseFlag = bodyPtr->base->id;
                chatCmd = -1;
                chatCmdFlag = 0;
                return 0;
            }
        }
        else {
            chatCmd = -1;
            chatCmdFlag = 0;
        }
        break;
    }
    return 1;
}
// Comments on the enemy being engaged. Returns which kind of line was chosen, or 0 for none.
int ccAI::ChatMessageAttackTarget(ccChar* tp)
{
    int result;
    ccSpcChar* bp;
    int n;
    int a;

    result = 0;
    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        if (tp && !(tp->base->type & 0xE0)) {
            return 0;
        }
        if (tp && !(tp->base->type & 0xC0)) {
            n = bp->base->id;
            a = CheckCharAttribute__6ccCharFi(tp, 0);
            if (a != -1 && ((rand() >> 3) & 1)) {
                ChatMessageAttributeFollow(a);
                result = 4;
                return result;
            }
            if (CountTargetInArea(0xE0, 1000.0f) > 5) {
                if (n == 3 || (unsigned int)(n - 9) <= 3 || n == 15) {
                    ChatMessageALotOfEnemy();
                    result = 5;
                    return result;
                }
            }
            else {
                if (CountSkillType(tp, 0x20000) && (n == 2 || (unsigned int)(n - 5) <= 1 || n == 9 || (unsigned int)(n - 13) <= 1 || n == 17)) {
                    ChatMessageConditionModifyEnemy();
                    result = 6;
                    return result;
                }
            }
        }
        if (!tp) {
            tp = targetPtr;
            if (!tp) {
                return 0;
            }
        }
        if ((rand() >> 3) % 3) {
            if (LevelGap(tp->base->level, bp->base->level) > 2) {
                ChatMessage(timidMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                result = 1;
            }
            else if (LevelGap(tp->base->level, bp->base->level) < -2) {
                ChatMessage(bullMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                result = 2;
            }
            else {
                ChatMessage(dashForEnemyMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                result = 3;
            }
        }
    }
    return result;
}
// Message tables are indexed by character ID; ID 1 switches to row 18 once talkNum[1] is set.
int ccAI::MessageIndex()
{
    int id;

    id = bodyPtr->base->id;
    if (id == 1 && saveData->talkNum[1]) {
        id = 18;
    }
    return id;
}
void ccAI::ChatMessageAccept()
{
    ccSpcChar* bp;
    int m;
    int n;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && ((rand() >> 3) & 7)) {
        n = (rand() >> 3) % 100;
        if (n < 60) {
            m = 0;
        }
        else if (n < 90) {
            m = 1;
        }
        else {
            m = 2;
        }
        ChatMessage(chatCmdAcceptMessages[MessageIndex()][m], 0, 0, 0);
    }
}
void ccAI::ChatMessageHealStart()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && ((rand() >> 3) & 7)) {
        ChatMessage(chatCmdHealStartMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageCureStart()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && ((rand() >> 3) & 7)) {
        ChatMessage(chatCmdCureStartMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageResurrectStart()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && ((rand() >> 3) & 7)) {
        ChatMessage(chatCmdResurrectStartMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageOOM()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(shortOfSpMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageCanNot()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdNothingDenyMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageNoBattleModeDeny()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdNoBattleModeDenyMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageGhost()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && ((rand() >> 3) & 7)) {
        ChatMessage(chatCmdGhostDenyMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageConditionMinus()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(conditionRedMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageThanksHeal(ccChar* tp, int hp)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && ((rand() >> 3) & 7)) {
        ChatMessage(thxHealMessages[MessageIndex()], tp->base->name, 0, 0);
    }
    if (hp > bp->HP / 2 || (CheckSkillMask() & 4)) {
        DeleteDelay(0x10016, sysMsg.id, sysMsg.id);
    }
}
void ccAI::ChatMessageThanksResurrect(ccChar* tp)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(thxResurrectMessages[MessageIndex()], tp->base->name, 0, 0);
    }
}
void ccAI::ChatMessageThanksBuff(ccChar* tp)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(thxBuffMessages[MessageIndex()], tp->base->name, 0, 0);
    }
}
void ccAI::ChatMessageUseOcarina()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdUseOcarinaMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageNoOcarinaDeny()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdNoOcarinaDenyMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageDisableOcarinaDeny()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdDisableOcarinaDenyMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageEnteredField()
{
    ccSpcChar* bp;
    int m;
    int n;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && ((rand() >> 3) & 7)) {
        n = (rand() >> 3) % 100;
        if (n < 60) {
            m = 0;
        }
        else if (n < 90) {
            m = 1;
        }
        else {
            m = 2;
        }
        ChatMessage(enteredFieldMessages[MessageIndex()][m], 0, 0, 0);
    }
}
void ccAI::ChatMessageVictory()
{
    ccSpcChar* bp;
    int m;
    int n;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && !((rand() >> 3) & 3)) {
        n = (rand() >> 3) % 100;
        if (n < 60) {
            m = 0;
        }
        else if (n < 90) {
            m = 1;
        }
        else {
            m = 2;
        }
        ChatMessage(victoryMessages[MessageIndex()][m], 0, 0, 0);
    }
}
// Idle chatter outside battle. Characters 11 and 12 may instead remark on another member's
// level or weapon.
void ccAI::ChatMessageNeutral()
{
    ccSpcChar* bp;
    ccSpcChar* tp;
    int i;
    int m;
    int n;
    int pn;

    if (game->inBattle || manualSW) {
        return;
    }
    bp = (ccSpcChar*)bodyPtr;
    if (!game->inBattle && bp->partyFlag == 1) {
        if (bp->HP < MaxHPOf(bp) / 3 && !(CheckSkillMask() & 4)) {
            if (!SearchMsg(0x10000, sysMsg.id)) {
                ccAISysMsgSendP(0x10016, -1, MsgID(this), MsgID(this), 0, (rand() >> 3) % 4 * 11, -1, bodyPtr);
            }
        }
        else if (bp->HP > bp->HP / 2 || (CheckSkillMask() & 4)) {
            DeleteDelay(0x10016, sysMsg.id, sysMsg.id);
        }
        if ((rand() >> 3) & 7) {
            switch (bp->base->id) {
            case 11:
                if (!((rand() >> 3) & 1)) {
                    break;
                }
                pn = getPartyMenberNum();
                m = checkPartyMenberNum(11);
                if (pn <= 2) {
                    tp = (ccSpcChar*)getPartyMenberChar(0);
                }
                else {
                    i = 0;
                    do {
                        n = (rand() >> 3) % pn;
                        i++;
                        if (i > 4) {
                            goto giveup11;
                        }
                    } while (m == n);
                    goto found11;
giveup11:
                    n = 0;
found11:
                    tp = (ccSpcChar*)getPartyMenberChar(n);
                }
                if (LevelOf(bp) + 1 < LevelOf(tp)) {
                    ChatMessageFellowIsHighLevel(CharName(tp));
                    if (bp->CheckAction(1)) {
                        sceVu0FVECTOR r;

                        sceVu0CopyVector(r, bp->dirc);
                        r[2] = DirectionOfTarget(tp);
                        sceVu0CopyVector(bp->dirc, r);
                    }
                    return;
                }
                break;
            case 12:
                if (!((rand() >> 3) & 1)) {
                    break;
                }
                pn = getPartyMenberNum();
                m = checkPartyMenberNum(12);
                if (pn <= 2) {
                    tp = (ccSpcChar*)getPartyMenberChar(0);
                }
                else {
                    i = 0;
                    do {
                        n = (rand() >> 3) % pn;
                        i++;
                        if (i > 4) {
                            goto giveup12;
                        }
                    } while (m == n);
                    goto found12;
giveup12:
                    n = 0;
found12:
                    tp = (ccSpcChar*)getPartyMenberChar(n);
                }
                int mep;
                int tep;

                mep = ccGetEquipParam(((ccSpcParam*)bp->personality)->job, ((ccSpcParam*)bp->personality)->equipment.weapon)->price;
                tep = ccGetEquipParam(((ccSpcParam*)tp->personality)->job, ((ccSpcParam*)tp->personality)->equipment.weapon)->price;
                if (mep < tep) {
                    ChatMessageBetterWeapon(CharName(tp));
                    if (bp->CheckAction(1)) {
                        sceVu0FVECTOR r;

                        sceVu0CopyVector(r, bp->dirc);
                        r[2] = DirectionOfTarget(tp);
                        sceVu0CopyVector(bp->dirc, r);
                    }
                    return;
                }
                if (tep < mep) {
                    ChatMessageWorseWeaponMessages(CharName(tp));
                    if (bp->CheckAction(1)) {
                        sceVu0FVECTOR r;

                        sceVu0CopyVector(r, bp->dirc);
                        r[2] = DirectionOfTarget(tp);
                        sceVu0CopyVector(bp->dirc, r);
                    }
                    return;
                }
                break;
            }
            m = (rand() >> 3) % 100;
            if (m < 60) {
                n = 0;
            }
            else if (m < 90) {
                n = 1;
            }
            else {
                n = 2;
            }
            ChatMessage(neutralMessages[MessageIndex()][n], 0, 0, 0);
        }
    }
}
void ccAI::ChatMessageHealPlz()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(healPlzMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageTreatmentPlz()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(treatmentPlzMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageResurrectPlz()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(resurrectPlzMessages[MessageIndex()], 0, 0, 0);
    }
    DeleteDelay(0x10016, sysMsg.id, sysMsg.id);
}
void ccAI::ChatMessageReencounter()
{
    ccSpcChar* bp;
    int m;
    int n;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        n = (rand() >> 3) % 100;
        if (n < 60) {
            m = 0;
        }
        else if (n < 90) {
            m = 1;
        }
        else {
            m = 2;
        }
        ChatMessage(reencounterMessages[MessageIndex()][m], 0, 0, 0);
    }
}
void ccAI::ChatMessageEnteredTown()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        switch (game->server) {
        case 0:
            ChatMessage(arriveDeltaMessages[MessageIndex()], 0, 0, 0);
            break;
        case 1:
            ChatMessage(arriveThetaMessages[MessageIndex()], 0, 0, 0);
            break;
        case 2:
            ChatMessage(arriveLambdaMessages[MessageIndex()], 0, 0, 0);
            break;
        case 3:
            ChatMessage(arriveSigmaMessages[MessageIndex()], 0, 0, 0);
            break;
        case 4:
            ChatMessage(arriveOmegaMessages[MessageIndex()], 0, 0, 0);
            break;
        }
    }
}
// Acknowledges chat command cmd with the line that fits it.
void ccAI::ChatMessageChatCmdAccept(int cmd)
{
    switch (cmd) {
    case 4:
    case 10:
        SayLine(this, chatCmdStandbyAcceptMessages);
        break;
    case 17:
        SayLine(this, chatCmdDebuffAcceptMessages);
        break;
    case 18:
        SayLine(this, chatCmdBuffAcceptMessages);
        break;
    case 0:
    case 13:
    case 14:
        SkillUseAccept(this);
        break;
    case 15:
        SayLine(this, chatCmdNotUseSkillAcceptMessages);
        break;
    case 16:
        ChatMessageHealPlzAccept();
        break;
    case 5:
        ChatMessageSkillAccept();
        break;
    case 11:
        ChatMessageAssignAccept();
        break;
    case 1:
    case 2:
    case 3:
    case 7:
    case 8:
    case 9:
    default:
        ChatMessageAccept();
        break;
    }
}
// Comments on every third hit taken. When the hit leaves HP under a third, schedules the delayed
// 0x10016 note to itself; a light hit cancels it.
void ccAI::ChatMessageDamage(int dmg)
{
    ccSpcChar* bp;
    int fatal;
    int small;
    int max;

    bp = (ccSpcChar*)bodyPtr;
    if (++dmgMsgCnt > 2) {
        dmgMsgCnt = 0;
    }
    if (bp->partyFlag == 1 && dmgMsgCnt == 0) {
        max = bp->maxHP;
        fatal = max / 3;
        small = max / 100;
        if (small <= 0) {
            small = 1;
        }
        if (dmg > fatal) {
            if ((rand() >> 3) & 1) {
                ChatMessage(fatalDamagedMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
            }
        }
        else if (dmg < small && max > 30) {
            if ((rand() >> 3) & 1) {
                ChatMessage(smallDamagedMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
            }
        }
        else if (dmg > 9 && ((rand() >> 3) & 1)) {
            ChatMessage(damagedMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
        }
    }
    max = bp->maxHP;
    if (bp->HP - dmg < max / 3 && !(CheckSkillMask() & 4)) {
        if (!SearchMsg(0x10000, sysMsg.id)) {
            ccAISysMsgSendP(0x10016, -1, MsgID(this), MsgID(this), 0, (rand() >> 3) % 4 * 11, -1, bodyPtr);
        }
    }
    else if (bp->HP - dmg > bp->HP / 2 || (CheckSkillMask() & 4)) {
        DeleteDelay(0x10016, sysMsg.id, sysMsg.id);
    }
}
// Comments on every third hit dealt: a guarded attribute, or how large the damage was.
void ccAI::ChatMessageAttack(ccChar* tp, int dmg, int sid)
{
    ccSpcChar* bp;
    int fatal;
    int small;
    int max;
    int atr;

    bp = (ccSpcChar*)bodyPtr;
    if (dmg < 0) {
        return;
    }
    if (++atkMsgCnt > 2) {
        atkMsgCnt = 0;
    }
    if (bp->partyFlag == 1) {
        if (sid > 1 && (tp->base->type & 0xE0)) {
            atr = ccSkillAttributeCheck(sid);
            if (atr != -1 && atkMsgCnt >= 0 && dmg == 0 && atr == CheckCharAttribute__6ccCharFi(tp, 0)) {
                ChatMessageAttributeGuard(atr);
                atkMsgCnt = -3;
                return;
            }
        }
        if (atkMsgCnt == 0) {
            max = tp->maxHP;
            fatal = max / 3;
            small = max / 100;
            if (small <= 0) {
                small = 1;
            }
            if (dmg > fatal) {
                if ((rand() >> 3) & 1) {
                    ChatMessage(attackFatalHitMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                }
            }
            else if (dmg < small && max > 30) {
                if (tp->base->type & 0xC0) {
                    if (!((rand() >> 3) & 3)) {
                        ChatMessage(attackSmallHitMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                    }
                }
                else if ((rand() >> 3) & 1) {
                    ChatMessage(attackSmallHitMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                }
            }
            else if ((rand() >> 3) & 1) {
                ChatMessage(attackHitMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
            }
        }
    }
}
void ccAI::ChatMessageEquipOK()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(changeEquipOkMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageEquipNOT(int stat)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        if (stat == 1) {
            ChatMessage(changeEquipNotSkillMessages[MessageIndex()], 0, 0, 0);
        }
        else {
            ChatMessage(changeEquipNotEtcMessages[MessageIndex()], 0, 0, 0);
        }
    }
}
void ccAI::ChatMessageAttributeCritical()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(attributeCriticalMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageAttributeGuard(int atype)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(attributeGuardMessages[MessageIndex()], 0, getAttributeStr(atype, 0), 0);
    }
}
void ccAI::ChatMessageAttributeFollow(int atype)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(attributeFollowMessages[MessageIndex()], 0, getAttributeStr(atype, 0), getAttributeStr(atype, 1));
    }
}
void ccAI::ChatMessageHealPlzAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdHealPlzAcceptMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageSkillAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdSkillAcceptMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageAssignAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdAssignAcceptMessages[MessageIndex()], 0, 0, 0);
    }
}
// Remarks on a status ailment just received and restarts the delayed 0x10012 note to itself.
void ccAI::ChatMessageConditionModify(int sid)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        switch (sid) {
        case 156:
        case 162:
            ChatMessage(poisonCurseMessages[MessageIndex()], 0, 0, 0);
            DeleteDelay(0x10012, sysMsg.id, sysMsg.id);
            ccAISysMsgSendP(0x10012, -1, MsgID(this), MsgID(this), 0, 150, -1, bp);
            break;
        case 157:
        case 160:
            ChatMessage(paralysisSleepMessages[MessageIndex()], 0, 0, 0);
            DeleteDelay(0x10012, sysMsg.id, sysMsg.id);
            ccAISysMsgSendP(0x10012, -1, MsgID(this), MsgID(this), 0, 150, -1, bp);
            break;
        case 159:
        case 161:
            ChatMessage(charmConfusionMessages[MessageIndex()], 0, 0, 0);
            DeleteDelay(0x10012, sysMsg.id, sysMsg.id);
            ccAISysMsgSendP(0x10012, -1, MsgID(this), MsgID(this), 0, 150, -1, bp);
            break;
        default:
            DeleteDelay(0x10012, sysMsg.id, sysMsg.id);
            ccAISysMsgSendP(0x10012, -1, MsgID(this), MsgID(this), 0, 150, -1, bp);
            break;
        }
    }
}
void ccAI::ChatMessageWaitPlz()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && ((rand() >> 3) & 1)) {
        ChatMessage(waitPlzMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageGhostCondition()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(ghostConditionMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageLevelDown()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(levelDownMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageLevelUp()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(levelUpMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessagePresentOtherFellow(ccChar* tp)
{
    sceVu0FVECTOR r;
    ccSpcChar* bp;

    if (ccCheckTarget(tp) != 0) {
        bp = (ccSpcChar*)bodyPtr;
        if (bp->partyFlag == 1 && ((rand() >> 3) & 1)) {
            ChatMessage(presentOtherFellowMessages[MessageIndex()], tp->base->name, 0, 0);
            if (bp->CheckAction(1)) {
                sceVu0CopyVector(r, bp->dirc);
                r[2] = DirectionOfTarget(getPartyMenberChar(0));
                sceVu0CopyVector(bp->dirc, r);
            }
        }
    }
}
void ccAI::ChatMessageDeadOtherFellow(char* tname)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(deadOtherFellowMessages[MessageIndex()], tname, 0, 0);
    }
}
void ccAI::ChatMessageOpenTrapBox()
{
    sceVu0FVECTOR r;
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(openTrapBoxMessages[MessageIndex()], 0, 0, 0);
        if (bp->CheckAction(1)) {
            sceVu0CopyVector(r, bp->dirc);
            r[2] = DirectionOfTarget(getPartyMenberChar(0));
            sceVu0CopyVector(bp->dirc, r);
        }
    }
}
void ccAI::ChatMessageQuitPucciguso()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && ((rand() >> 3) & 1)) {
        ChatMessage(quitPuccigusoMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageConditionModifyEnemy()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(conditionModifyEnemyMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageOpenTreasureBox()
{
    sceVu0FVECTOR r;
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1 && (rand() >> 3) % 3 == 0) {
        ChatMessage(openTreasureBoxMessages[MessageIndex()], 0, 0, 0);
        if (bp->CheckAction(1)) {
            sceVu0CopyVector(r, bp->dirc);
            r[2] = DirectionOfTarget(getPartyMenberChar(0));
            sceVu0CopyVector(bp->dirc, r);
        }
    }
}
void ccAI::ChatMessageALotOfEnemy()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(aLotOfEnemyMessages[MessageIndex()], 0, 0, 0);
    }
}
void ccAI::ChatMessageBetterWeapon(char* tname)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->base->id == 12) {
        if (bp->partyFlag == 1) {
            ChatMessage(betterWeaponMessages[(rand() >> 3) % 3], tname, 0, 0);
        }
    }
}
void ccAI::ChatMessageWorseWeaponMessages(char* tname)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->base->id == 12) {
        if (bp->partyFlag == 1) {
            ChatMessage(worseWeaponMessages[(rand() >> 3) % 3], tname, 0, 0);
        }
    }
}
void ccAI::ChatMessageFellowIsHighLevel(char* tname)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->base->id == 11) {
        if (bp->partyFlag == 1) {
            ChatMessage(fellowIsHighLevelMessages[(rand() >> 3) % 3], tname, 0, 0);
        }
    }
}
void ccAI::ChatMessageGratsLevelUp(ccChar* tp)
{
    sceVu0FVECTOR r;
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(gratsLevelUpMessages[MessageIndex()], tp->base->name, 0, 0);
        if (bp->CheckAction(1)) {
            sceVu0CopyVector(r, bp->dirc);
            r[2] = DirectionOfTarget(tp);
            sceVu0CopyVector(bp->dirc, r);
        }
    }
}
void ccAI::ChatMessageWalkingTalk()
{
    int i;
    int tt;
    int mn;
    int pn;
    ccSpcChar* bp;

    i = 0;
    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        pn = getPartyMenberNum();
        mn = checkPartyMenberNum(bp->base->id);
        if (pn <= 2) {
            tt = 0;
        }
        else {
            // Pick another party member to address, giving up after five draws.
            do {
                tt = (rand() >> 3) % pn;
                i++;
                if (i > 4) {
                    goto giveup;
                }
            } while (tt == mn);
            goto found;
giveup:
            tt = 0;
found:;
        }
        ChatMessage(walkingTalkMessages[MessageIndex()][(rand() >> 3) % 3], CharName(getPartyMenberChar(tt)), 0, 0);
    }
}
// Chooses this frame's target. Returns 1 when the mode changed.
int ccAI::Reconnoiter()
{
    int result;
    ccSpcChar* bp;
    ccCondition* cp;
    ccChar* tt;

    result = 0;
    tt = 0;
    bp = (ccSpcChar*)bodyPtr;
    cp = ConditionOf(bp);
    if (bp->partyFlag == 1) {
        if (ocarinaUseFlag) {
            tt = 0;
        }
        else if (goBackFlag) {
            tt = 0;
        }
        else if (pgRideFlag == 1) {
            tt = 0;
        }
        else {
            if (strategy == 0 || bp->condition.charm || bp->condition.confusion || strategy == 3) {
                tt = SearchTarget(0xE0, 0);
            }
            else {
                if (strategy == 1) {
                    tt = TargetOf(getPartyMenberChar(0));
                    if (!ccCheckTarget(tt) || (tt->base->type & 0x0700000F) || (tt->condition.dead != 0 && tt->condition.dead != 1)) {
                        tt = SearchTarget(0xE0, 0);
                    }
                }
                else if (strategy == 2) {
                    if (mode == 1 || mode == 3) {
                        if (((ccSpcChar*)getPartyMenberChar(0))->CheckAction(4)) {
                            tt = 0;
                        }
                        else if (((ccSpcChar*)getPartyMenberChar(0))->stopCnt < 15) {
                            tt = 0;
                        }
                        else {
                            tt = SearchTarget(0xE0, 0);
                        }
                    }
                    else {
                        tt = SearchTarget(0xE0, 0);
                    }
                }
                else if (strategy == 4) {
                    if (targetPtr != targetPtrCCmd || mode != 3) {
                        if (bp->skillID == 1) {
                            StopNormalAttack();
                        }
                        if (!bp->skillID) {
                            followSW = 0;
                            targetFlag = 1;
                            targetPtr = targetPtrCCmd;
                            if (bp->CheckAction(0)) {
                                bp->targetChar = targetPtr;
                            }
                            ChangeMode(3, 0);
                        }
                    }
                    tt = targetPtr;
                }
            }
        }
    }
    else {
        tt = SearchTarget(0xE0, 0);
    }
    if (tt) {
        if (!bp->CheckAction(0)) {
            return 0;
        }
        if (cp->charm || cp->confusion || bp->partyFlag == 0) {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            followSW = 0;
            navi.finishFlag = 1;
            distTg = DistanceToTarget(tt);
            if (mode != 3) {
                ChangeMode(3, 0);
                result = 1;
            }
            return result;
        }
        if (strategy == 1) {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            followSW = 0;
            navi.finishFlag = 1;
            distTg = DistanceToTarget(tt);
            if (mode != 3) {
                ChangeMode(3, 0);
                result = 1;
                ChatMessageAttackTarget(0);
            }
        }
        else if (strategy == 3) {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            distTg = DistanceToTarget(tt);
        }
        else if (strategy == 4) {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            distTg = DistanceToTarget(tt);
        }
        else {
            if (DistanceToTarget(tt) <= param->territory) {
                if (mode != 3) {
                    ChangeMode(3, 0);
                    result = 1;
                    ChatMessageAttackTarget(tt);
                }
                bp->targetChar = tt;
                targetPtr = tt;
                targetFlag = 1;
                followSW = 0;
                navi.finishFlag = 1;
                distTg = DistanceToTarget(tt);
            }
            else if (mode == 2 && !(tt->base->type & 0xC0) && !(DistanceToTarget(tt) <= param->cautionRange)) {
                bp->targetChar = 0;
                targetPtr = 0;
                targetFlag = 0;
                followSW = 0;
                navi.finishFlag = 1;
                if (mode != 1) {
                    ChangeMode(1, 0);
                    result = 1;
                }
            }
            else {
                bp->targetChar = tt;
                targetPtr = tt;
                targetFlag = 1;
                followSW = 0;
                navi.finishFlag = 1;
                distTg = DistanceToTarget(tt);
                if (tt->base->type & 0xC0) {
                    if (mode != 3) {
                        ChangeMode(3, 0);
                        result = 1;
                        ChatMessageAttackTarget(0);
                    }
                }
                else if (mode != 2) {
                    ChangeMode(2, 0);
                    result = 1;
                }
            }
        }
    }
    else if (mode != 1 && mode != 5 && bp->CheckAction(0)) {
        bp->targetChar = 0;
        targetPtr = 0;
        targetFlag = 0;
        followSW = 0;
        navi.finishFlag = 1;
        if (mode != 1) {
            ChangeMode(1, 0);
            result = 1;
        }
    }
    return result;
}
void ccAI::ChangeStrategyCMD(int n)
{
    strategyCMD = n;
    strategy = n;
}
// The party leader keeps the commanded strategy.
void ccAI::ChangeStrategy(int n)
{
    if (((ccSpcChar*)bodyPtr)->SpcListNum) {
        strategy = n;
    }
}
int ccAI::CheckTargetConditionBySkill(ccChar* tp, int sid)
{
    return ccCheckTargetConditionBySkill(tp, sid);
}
// Schedules skill sid, cast or from an item, on the nearest enemy that does not have it yet.
int ccAI::DebuffForUnusedEnemy(int sid)
{
    int si;
    int iid;
    int nm;
    int m;
    ccChar* p;

    si = 0;
    if (CheckSkillList(sid) && ccSkillCostCheck(bodyPtr, sid)) {
        si = 1;
    }
    iid = SearchItemListBySkill(sid);
    if (iid != -1) {
        si = 2;
    }
    if (si) {
        p = SearchDebuffUnusedEnemy(sid);
        if (!p) {
            return 0;
        }
        if (si == 1) {
            nm = 0x60000;
            if (ccAISys->SearchHistoryMessageP(nm, sid, 90, p) || ccAISys->SearchQueuedP(nm, sid, p)) {
                return 0;
            }
            m = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
            ccAISysMsgSendP(nm, -1, m, m, 0, 30, sid, p);
        }
        else if (si == 2) {
            nm = 0x70000;
            if (ccAISys->SearchHistoryMessageP(nm, iid, 180, p) || ccAISys->SearchQueuedP(nm, iid, p)) {
                return 0;
            }
            m = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
            ccAISysMsgSendP(nm, -1, m, m, 0, 30, iid, p);
        }
        return 1;
    }
    return 0;
}
// As DebuffForUnusedEnemy, for the nearest ally.
int ccAI::BuffForUnusedFellow(int sid)
{
    int si;
    int iid;
    int nm;
    int m;
    ccChar* p;

    si = 0;
    if (CheckSkillList(sid) && ccSkillCostCheck(bodyPtr, sid)) {
        si = 1;
    }
    iid = SearchItemListBySkill(sid);
    if (iid != -1) {
        si = 2;
    }
    if (si) {
        p = SearchBuffUnusedFellow(sid);
        if (!p) {
            return 0;
        }
        if (si == 1) {
            nm = 0x60000;
            if (ccAISys->SearchHistoryMessageP(nm, sid, 90, p) || ccAISys->SearchQueuedP(nm, sid, p)) {
                return 0;
            }
            m = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
            ccAISysMsgSendP(nm, -1, m, m, 0, 30, sid, p);
        }
        else if (si == 2) {
            nm = 0x70000;
            if (ccAISys->SearchHistoryMessageP(nm, iid, 180, p) || ccAISys->SearchQueuedP(nm, iid, p)) {
                return 0;
            }
            m = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
            ccAISysMsgSendP(nm, -1, m, m, 0, 30, iid, p);
        }
        return 1;
    }
    return 0;
}
extern int SelectAttackSkillResult;

// Inferred helper; counts the known skills of one type that the character can afford.
static inline int UsableSkillNum(ccAI* ai, int stype)
{
    int sid;
    int i;
    short* sl;
    int result;

    result = 0;
    sl = SkillListOf(saveData, ai->bodyPtr->base->id);
    for (i = 0; i < 20; i++) {
        sid = sl[i];
        if (sid != -1 && ccSkillCheckType(sid) == stype && ccSkillCostCheck(ai->bodyPtr, sid)) {
            result++;
        }
    }
    return result;
}

// Inferred inline accessor; the name is ours.
static inline int MaxSPOf(ccChar* character)
{
    return character->maxSP;
}

// Ranks the four strongest affordable attacks against tp and picks one; the choice is left in
// SelectAttackSkillResult. Returns 1 for a skill, 2 for an item, and -1 for none.
int ccAI::SelectAttackSkill(ccChar* tp)
{
    class SP {
    public:
        /* 0x00 */ int nDmg;
        /* 0x04 */ int limSP;
        /* 0x08 */ int tHP;
        /* 0x0C */ int mobT;
        /* 0x10 */ int mobM;
        /* 0x14 */ int sw;
        /* 0x18 */ int cDmg;
        /* 0x1C */ int cSP;
        /* 0x20 */ int cArea;
        /* 0x24 */ int mSP;
        /* 0x28 */ int cItem;
        /* 0x2C */ int sDmg[4];
        /* 0x3C */ int sSP[4];
        /* 0x4C */ int sArea[4];
        /* 0x5C */ int sSkill[4];
        /* 0x6C */ int sItem[4];
        /* 0x7C */ int agDmg;
        /* 0x80 */ int agSP;
        /* 0x84 */ int agSkill;
        /* 0x88 */ int agItem;
    }; /* size 0x8C */
    SP* sp;
    short* sl;
    ccItemList* il;
    int i;
    int j;
    int k;
    int sid;
    int result;
    int max;
    int rFlag;
    int beFlag;

    result = -1;
    rFlag = -1;
    beFlag = 0;
    SelectAttackSkillResult = -1;
    if (tp->base->type == 0) {
        return -1;
    }
    if (UsableSkillNum(this, 0) == 0 && UsableSkillNum(this, 1) == 0 && !CheckItemList2(8)) {
        return -1;
    }
    sp = (SP*)ccSpadAlloc(sizeof(SP));
    max = 4;
    for (i = 0; i < max; i++) {
        sp->sDmg[i] = 0;
        sp->sSP[i] = 99999;
        sp->sArea[i] = 0;
        sp->sSkill[i] = -1;
        sp->sItem[i] = -1;
    }
    sp->agDmg = 0;
    sp->agSP = 99999;
    sp->agSkill = -1;
    sp->agItem = -1;
    if ((rand() >> 3) % 100 < 22) {
        rFlag = (rand() >> 3) % 4 + 1;
    }
    if (CheckBossEntry(0)) {
        beFlag = 1;
    }
    if (beFlag && rFlag == 4) {
        rFlag = 1;
    }
    sp->tHP = tp->HP;
    sp->tHP -= ccAISys->CalcEstimateDamage(tp, 5);
    if (sp->tHP <= 0) {
        goto out;
    }
    sp->mSP = bodyPtr->SP;
    sp->nDmg = ccSkillDamageValue(bodyPtr, tp, 1);
    if (sp->tHP < sp->nDmg * 3 && param->mercy && !firstTime && ((ccSpcParam*)bodyPtr->personality)->job != 5) {
        goto out;
    }
    if (sp->mSP < param->savingSP * MaxSPOf(bodyPtr) / 100) {
        if (sp->mSP < param->savingSP * MaxSPOf(bodyPtr) / 400) {
            goto item;
        }
        sp->limSP = MaxSPOf(bodyPtr) * param->savingSP / 400;
    }
    else {
        sp->limSP = sp->mSP;
    }
    sl = SkillListOf(saveData, bodyPtr->base->id);
    if (CheckSkillMask() & 2) {
        for (i = 0; i < 20; i++) {
            sid = sl[i];
            if (sid != -1 && ccSkillCheckType(sid) == 1 && (unsigned int)(sid - 2) > 2 && sid != 5) {
                sp->cSP = ccGetSkillParam(sid)->cost;
                if (sp->cSP <= sp->limSP) {
                    sp->cDmg = ccSkillDamageValue(bodyPtr, tp, sid);
                    for (j = 0; j < max; j++) {
                        if (sp->cDmg < sp->sDmg[j]) {
                            continue;
                        }
                        if (sp->sDmg[j] != 0 && sp->cSP > sp->sSP[j]) {
                            goto ratioMagic;
                        }
                    insertMagic:
                        if (((ccSpcParam*)bodyPtr->personality)->job == 5 || !param->mercy || sp->tHP >= sp->sDmg[j] || sp->tHP >= sp->cDmg || firstTime) {
                            for (k = max - 1; k > j; k--) {
                                sp->sDmg[k] = sp->sDmg[k - 1];
                                sp->sSP[k] = sp->sSP[k - 1];
                                sp->sSkill[k] = sp->sSkill[k - 1];
                            }
                            sp->sDmg[j] = sp->cDmg;
                            sp->sSP[j] = sp->cSP;
                            sp->sSkill[j] = sid;
                            break;
                        }
                        continue;
                    ratioMagic:
                        {
                            int dmm;
                            int spm;

                            dmm = sp->cDmg / sp->sDmg[j];
                            spm = sp->cSP / sp->sSP[j];
                            if (dmm >= spm) {
                                goto insertMagic;
                            }
                        }
                    }
                }
            }
        }
    }
    if (((ccSpcParam*)bodyPtr->personality)->job != 5 && (CheckSkillMask() & 1)) {
        for (i = 0; i < 20; i++) {
            sid = sl[i];
            if (sid != -1 && ccSkillCheckType(sid) == 0) {
                sp->cSP = ccGetSkillParam(sid)->cost;
                if (sp->cSP <= sp->limSP) {
                    sp->cDmg = ccSkillDamageValue(bodyPtr, tp, sid);
                    for (j = 0; j < max; j++) {
                        if (sp->cDmg < sp->sDmg[j]) {
                            continue;
                        }
                        if (sp->sDmg[j] != 0 && sp->cSP > sp->sSP[j]) {
                            goto ratioPhysical;
                        }
                    insertPhysical:
                        if (!param->mercy || sp->tHP >= sp->sDmg[j] || sp->tHP >= sp->cDmg || firstTime) {
                            for (k = max - 1; k > j; k--) {
                                sp->sDmg[k] = sp->sDmg[k - 1];
                                sp->sSP[k] = sp->sSP[k - 1];
                                sp->sSkill[k] = sp->sSkill[k - 1];
                            }
                            sp->sDmg[j] = sp->cDmg;
                            sp->sSP[j] = sp->cSP;
                            sp->sSkill[j] = sid;
                            break;
                        }
                        continue;
                    ratioPhysical:
                        {
                            int dmm;
                            int spm;

                            dmm = sp->cDmg / sp->sDmg[j];
                            spm = sp->cSP / sp->sSP[j];
                            if (dmm >= spm) {
                                goto insertPhysical;
                            }
                        }
                    }
                }
            }
        }
    }
item:
    if (CheckSkillMask() & 2) {
        il = ItemListOf(saveData, bodyPtr->base->id);
        for (i = 0; i < 40; i++) {
            if (CheckUsableItem(il[i].category << 16) && il[i].id != -1) {
                sp->cItem = (il[i].category << 16) | il[i].id;
                sid = ccGetItemParam(sp->cItem)->skillID;
                if (ccSkillCheckType(sid) == 1) {
                    sp->cDmg = ccSkillDamageValue(bodyPtr, tp, sid);
                    for (j = 0; j < max; j++) {
                        if (sp->cDmg >= sp->sDmg[j] && (((ccSpcParam*)bodyPtr->personality)->job == 5 || !param->mercy || sp->tHP >= sp->sDmg[j] || sp->cDmg <= sp->tHP)) {
                            for (k = max - 1; k > j; k--) {
                                sp->sDmg[k] = sp->sDmg[k - 1];
                                sp->sSP[k] = sp->sSP[k - 1];
                                sp->sSkill[k] = sp->sSkill[k - 1];
                                sp->sItem[k] = sp->sItem[k - 1];
                            }
                            sp->sDmg[j] = sp->cDmg;
                            sp->sSP[k] = 0;
                            sp->sSkill[k] = sid;
                            sp->sItem[j] = sp->cItem;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (rFlag == 4) {
        if (sp->agSkill == -1 && sp->agItem == -1) {
            rFlag = (rand() >> 3) % 3 + 1;
            goto pick;
        }
        if (sp->agSP == 0) {
            sp->sw = 2;
            SelectAttackSkillResult = sp->agItem;
            result = sp->sw;
        }
        else {
            sp->sw = 1;
            SelectAttackSkillResult = sp->agSkill;
            result = sp->sw;
        }
        goto done;
    }
    if (rFlag != -1) {
    pick:
        if (sp->sSkill[rFlag] != -1 || sp->sItem[rFlag] != -1) {
            if (sp->sSP[rFlag] == 0) {
                sp->sw = 2;
                SelectAttackSkillResult = sp->sItem[rFlag];
                result = sp->sw;
            }
            else {
                sp->sw = 1;
                SelectAttackSkillResult = sp->sSkill[rFlag];
                result = sp->sw;
            }
            if (beFlag && sp->sDmg[rFlag] == 0) {
                rFlag--;
                if (rFlag > -1) {
                    goto pick;
                }
                result = -2;
            }
            goto done;
        }
    }
    if (static_cast<unsigned char>(firstTime) == 0 && sp->sDmg[0] <= 0) {
        result = -2;
    }
    if (sp->sItem[0] != -1) {
        sp->sw = 2;
        SelectAttackSkillResult = sp->sItem[0];
        if (result != -2) {
            result = sp->sw;
        }
    }
    else if (sp->sSkill[0] != -1) {
        sp->sw = 1;
        SelectAttackSkillResult = sp->sSkill[0];
        if (result != -2) {
            result = sp->sw;
        }
    }
    else {
        result = -1;
        sp->sw = 0;
    }
done:
    if (result == -2) {
        result = -1;
    }
out:
    ccSys->spadAdrs = (unsigned int)sp;
    return result;
}

int ccAI::CheckSkillMask()
{
    return skillMask;
}
// Estimates the damage of skill sid from p on tp, scaled by how well the skill suits p's job.
// Also records whether the skill hits tp's weak or guarded attribute.
int ccSkillDamageValue(ccChar* p, ccChar* tp, int sid)
{
    int dmg;
    int tt;
    int job;
    float dmgRate;
    int atr;

    dmgRate = 1.0f;
    SkillDamageValueAttributeCritical = 0;
    SkillDamageValueAttributeGuard = 0;
    if (ccCheckTarget(tp) == 0 || tp->condition.dead) {
        return 0;
    }
    if ((p->base->type & 5) && (tp->base->type & 0xE0)) {
        atr = ccSkillAttributeCheck(sid);
        if (atr != -1) {
            if (atr == CheckCharAttribute__6ccCharFi(tp, 1)) {
                dmgRate = 2.0f;
                SkillDamageValueAttributeCritical = 1;
            }
            else if (atr == CheckCharAttribute__6ccCharFi(tp, 0)) {
                SkillDamageValueAttributeGuard = 1;
            }
        }
    }
    dmg = p->CalcBattleDamage(tp, sid, dmgRate, 0);
    tt = ccGetSkillParam(sid)->type;
    if (tt & 1) {
        job = ((ccSpcParam*)p->personality)->job;
        switch (job) {
        case 0:
            if (tt & 0x400) {
                dmg *= 4;
            }
            else if (tt & 0x800) {
                dmg *= 6;
            }
            else if (tt & 0x1000) {
                dmg *= 16;
            }
            break;
        case 1:
            if (tt & 0x400) {
                dmg *= 2;
            }
            else if (tt & 0x1000) {
                dmg *= 4;
            }
            break;
        case 2:
            if (tt & 0x800) {
                dmg *= 3;
            }
            else if (tt & 0x1000) {
                dmg *= 3;
            }
            break;
        case 3:
            if (tt & 0x800) {
                dmg *= 2;
            }
            break;
        case 4:
            if (tt & 0x400) {
                dmg *= 3;
            }
            else if (tt & 0x800) {
                dmg *= 4;
            }
            else if (tt & 0x1000) {
                dmg *= 2;
            }
            break;
        }
    }
    else if (tt & 2) {
        switch (sid) {
        case 194:
        case 195:
        case 196:
            dmg *= sid - 192;
            break;
        case 226:
        case 227:
        case 228:
            dmg *= sid - 224;
            break;
        case 258:
        case 259:
        case 260:
            dmg *= sid - 256;
            break;
        case 274:
        case 275:
        case 276:
            dmg *= sid - 272;
            break;
        case 197:
        case 198:
        case 199:
        case 200:
        case 209:
        case 210:
        case 211:
        case 212:
        case 229:
        case 230:
        case 231:
        case 232:
        case 241:
        case 242:
        case 243:
        case 244:
        case 261:
        case 262:
        case 263:
        case 264:
            dmg *= 9;
            break;
        case 202:
        case 203:
        case 204:
            dmg *= sid - 200;
            break;
        case 218:
        case 219:
        case 220:
            dmg *= sid - 216;
            break;
        case 250:
        case 251:
        case 252:
            dmg *= sid - 248;
            break;
        case 282:
        case 283:
        case 284:
            dmg *= sid - 280;
            break;
        }
    }
    return dmg;
}
// Finds another party member allowed and able to use skill sid, by casting or by item.
ccChar* ccAI::CheckSkillOtherSPC(int sid)
{
    ccSpcChar* tp;
    ccCondition* cd;
    int i;
    int mk;
    int myID;

    checkSkillOtherSPCFlag = -1;
    if (getPartyMenberNum() < 3) {
        return 0;
    }
    myID = checkPartyMenberNum(bodyPtr->base->id);
    for (i = 1; i < 3; i++) {
        if (i != myID) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp) {
                cd = &tp->condition;
                if ((tp->condition.dead == 0 || tp->condition.dead == 5) && !cd->hold && !cd->sleep && !cd->paralysis && !cd->charm && !cd->confusion && tp->ai->skillMask) {
                    switch (ccSkillCheckType(sid)) {
                    case 0:
                        mk = 1;
                        break;
                    case 1:
                        mk = 2;
                        break;
                    case 2:
                        mk = 16;
                        break;
                    case 3:
                        mk = 4;
                        break;
                    case -2:
                        mk = 8;
                        break;
                    default:
                        continue;
                    }
                    if ((mk & tp->ai->skillMask) && !tp->ai->CheckHealingSchedule()) {
                        if (tp->ai->CheckSkillList(sid) && ccSkillCostCheck(tp, sid)) {
                            return tp;
                        }
                        checkSkillOtherSPCFlag = tp->ai->SearchItemListBySkill(sid);
                        if (checkSkillOtherSPCFlag != -1) {
                            return tp;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
// Finds another party member able to heal hp points by skill or item.
ccChar* ccAI::CheckHealSkillOtherSPC(int hp)
{
    ccSpcChar* tp;
    int i;
    ccCondition* cd;
    int myID;

    checkHealSkillOtherSPCFlag = -1;
    if (getPartyMenberNum() < 3) {
        return 0;
    }
    myID = checkPartyMenberNum(bodyPtr->base->id);
    for (i = 1; i < 3; i++) {
        if (i != myID) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp) {
                cd = &tp->condition;
                if (!tp->condition.dead && !cd->sleep && !cd->hold && !cd->paralysis && !cd->charm && !cd->confusion) {
                    if ((tp->ai->skillMask & 4) && !tp->ai->CheckHealingSchedule()) {
                        if (hp < tp->ai->CheckHealHpSkill()) {
                            return tp;
                        }
                        checkHealSkillOtherSPCFlag = tp->ai->SearchItemListByHeal(hp);
                        if (checkHealSkillOtherSPCFlag != -1) {
                            return tp;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
// Finds a boss on the field; n == 0 also accepts type-0x40 enemies that were not spawned by another.
ccChar* ccAI::CheckBossEntry(int n)
{
    int targetType;
    ccEntryObj* ep;
    ccChar* result;
    ccChar* cmndE;

    result = 0;
    if (n == 0) {
        targetType = 0xC0;
    }
    else {
        targetType = 0x80;
    }
    for (cmndE = cmndEneRoot; cmndE; cmndE = NextCmnd(cmndE)) {
        if (targetType & cmndE->base->type) {
            ep = (ccEntryObj*)cmndE;
            if ((cmndE->base->type & 0x80) || !ep->entParam.entRoot) {
                result = cmndE;
                break;
            }
        }
    }
    return result;
}
// True when request n about tp, or its answer, is already queued or was handled recently.
int ccAI::CheckSolution(int n, ccChar* tp)
{
    int nm;
    int nm2;
    int c;

    if (tp) {
        c = ((ccSpcChar*)tp)->CheckSysMsgID();
    }
    else {
        c = 0;
    }
    switch (n & 0xFFFF0000) {
    case 0x20000:
    case 0x80000:
        nm = c | 0x20000;
        nm2 = c | 0x80000;
        break;
    case 0x30000:
    case 0x90000:
        nm = c | 0x30000;
        nm2 = c | 0x90000;
        break;
    case 0x40000:
    case 0xA0000:
        nm = c | 0x40000;
        nm2 = c | 0xA0000;
        break;
    case 0x50000:
    case 0xB0000:
        nm = c | 0x50000;
        nm2 = c | 0xB0000;
        break;
    default:
        return 0;
    }
    if (ccAISys->SearchHistoryMessage(nm, 90) || ccAISys->SearchQueued(nm) || ccAISys->SearchHistoryMessage(nm2, 180) || ccAISys->SearchQueued(nm2)) {
        return 1;
    }
    return 0;
}
// Returns the class of the first heal, cure or revive request already queued for this character.
int ccAI::CheckHealingSchedule()
{
    unsigned short m;

    m = sysMsg.id;
    if (ccAISys->SearchMessage(0x20000, m)) {
        return 0x20000;
    }
    if (ccAISys->SearchMessage(0x80000, m)) {
        return 0x80000;
    }
    if (ccAISys->SearchMessage(0x30000, m)) {
        return 0x30000;
    }
    if (ccAISys->SearchMessage(0x90000, m)) {
        return 0x90000;
    }
    if (ccAISys->SearchMessage(0x40000, m)) {
        return 0x40000;
    }
    if (ccAISys->SearchMessage(0xA0000, m)) {
        return 0xA0000;
    }
    if (ccAISys->SearchMessage(0x50000, m)) {
        return 0x50000;
    }
    if (ccAISys->SearchMessage(0xB0000, m)) {
        return 0xB0000;
    }
    return 0;
}
int ccAI::CheckSchedule()
{
    int n;
    unsigned short m;

    m = sysMsg.id;
    n = CheckHealingSchedule();
    if (n) {
        return n;
    }
    if (ccAISys->SearchMessage(0x60000, m)) {
        return 0x60000;
    }
    if (ccAISys->SearchMessage(0x70000, m)) {
        return 0x70000;
    }
    return 0;
}
// Queues a delayed note to this character's own queue about tp.
int ccAI::SysMsgFromMeToMe(int n, ccChar* tp, int t, int p, ccChar* pp)
{
    int nm;
    int me;

    nm = n | ((ccSpcChar*)tp)->CheckSysMsgID();
    me = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
    return ccAISysMsgSendP(nm, -1, me, me, 0, t, p, pp);
}
int ccAI::ChatCommandHealPlz()
{
    ccCondition* cd;
    int result;

    result = 0;
    if (!(skillMask & 4)) {
        return result;
    }
    cd = &bodyPtr->condition;
    if (bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead) {
        return 0;
    }
    if (bodyPtr->skillID > 1) {
        return result;
    }
    if (CheckHealingSchedule()) {
        return 0;
    }
    if (game->inBattle == 1) {
        result = HealPlzBattleMode();
    }
    else {
        result = HealPlzNormalMode();
    }
    if (game->inBattle != 1) {
        if (strategy == 3) {
            selfFlag = 1;
            skillMask = 4;
        }
        else {
            skillMask = 0;
        }
        if (chatCmd == 16) {
            chatCmd = -1;
            chatCmdFlag = 0;
        }
    }
    if (firstTime) {
        firstTime = 0;
    }
    return result;
}
// Schedules a revival (skill 180 or an item casting it) for a dead party member, or asks
// another member to do it. Returns 1 when it acts itself.
int ccAI::ResurrectSPC()
{
    int i;
    int nm;
    int sid;
    int iid;
    ccSpcChar* op;
    ccSpcChar* tp;
    ccCondition* cd;
    int item; // not in the retail locals; retail reads the helper flag once

    if (selfFlag) {
        return 0;
    }
    iid = SearchItemListBySkill(180);
    sid = CheckSkillList(180) && ccSkillCostCheck(bodyPtr, 180) ? 1 : 0;
    if (iid == -1 && !sid) {
        return 0;
    }
    for (i = 0; i < getPartyMenberNum(); i++) {
        if (getPartyMenberID(i) != CharID(bodyPtr)) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp) {
                cd = &tp->condition;
                if (cd->dead != 0 && cd->dead != 5 && !CheckSolution(0x50000, tp)) {
                    if (sid == 1) {
                        SysMsgFromMeToMe(0x50000, tp, 30, 0, 0);
                        if (firstTime) {
                            firstTime = 0;
                        }
                        return 1;
                    }
                    if (iid != -1) {
                        if (game->inBattle != 1) {
                            op = (ccSpcChar*)CheckSkillOtherSPC(180);
                            if (op && (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1))) {
                                nm = tp->CheckSysMsgID();
                                item = checkSkillOtherSPCFlag;
                                if (item != -1) {
                                    nm |= 0xB0000;
                                }
                                else {
                                    nm |= 0x50000;
                                }
                                ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, item, 0);
                                return 0;
                            }
                        }
                        SysMsgFromMeToMe(0xB0000, tp, 30, iid, 0);
                        if (firstTime) {
                            firstTime = 0;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
// Schedules healing for target, or for the member with the lowest HP under rate percent when
// target is null, by skill, by item, or by asking another member. Returns 1 when it acts itself.
int ccAI::HealSPC(ccChar* target, float rate)
{
    int i;
    int nm;
    int iid;
    int result;
    int mhp;
    ccSpcChar* tp;
    ccSpcChar* cp;
    ccSpcChar* op;
    ccCondition* cd;
    int item; // not in the retail locals; retail reads the helper flag once

    mhp = 9999;
    tp = 0;
    if (selfFlag) {
        target = bodyPtr;
    }
    if (!target) {
        for (i = 0; i < 3; i++) {
            cp = (ccSpcChar*)getPartyMenberChar(i);
            if (cp && cp->partyFlag > 0) {
                cd = &cp->condition;
                if ((cp->condition.dead == 0 || cp->condition.dead == 5) && HpUnderRate(this, cp, rate) && !CheckSolution(0x20000, cp) && mhp > cp->HP) {
                    mhp = cp->HP;
                    tp = cp;
                }
            }
        }
    }
    else {
        if (!HpUnderRate(this, target, rate)) {
            return 0;
        }
        if (CheckSolution(0x20000, target)) {
            return 0;
        }
        tp = (ccSpcChar*)target;
    }
    if (!tp) {
        return 0;
    }
    if (CheckHealHpSkill()) {
        if (!selfFlag && game->inBattle != 1) {
            op = (ccSpcChar*)CheckHealSkillOtherSPC(1);
            if (op && checkHealSkillOtherSPCFlag == -1 && ((rand() >> 3) & 1)) {
                nm = tp->CheckSysMsgID() | 0x20000;
                ccAISysMsgSend(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30);
                return 0;
            }
        }
        SysMsgFromMeToMe(0x20000, tp, 30, 0, 0);
        if (firstTime) {
            firstTime = 0;
        }
        return 1;
    }
    iid = SearchItemListByHeal(LostHP(tp->maxHP, tp->HP));
    if (iid == -1) {
        return 0;
    }
    if (!selfFlag && game->inBattle != 1) {
        op = (ccSpcChar*)CheckHealSkillOtherSPC(1);
        if (op && (checkHealSkillOtherSPCFlag == -1 || (rand() >> 3))) {
            nm = tp->CheckSysMsgID();
            item = checkHealSkillOtherSPCFlag;
            if (item != -1) {
                nm |= 0x80000;
            }
            else {
                nm |= 0x20000;
            }
            ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, item, 0);
            return 0;
        }
    }
    SysMsgFromMeToMe(0x80000, tp, 30, iid, 0);
    if (firstTime) {
        firstTime = 0;
    }
    return 1;
}
// Out of battle: tries each kind of recovery in priority order and reports whether one was started.
int ccAI::HealPlzNormalMode()
{
    if (CureOnlyCharmConfusionOtherSPC()) {
        return 1;
    }
    if (ResurrectSPC()) {
        return 1;
    }
    if (CurePoisonSPC()) {
        return 1;
    }
    if (HealSPC(0, 100.0f)) {
        return 1;
    }
    if (CureOnlyParalysisSleepOtherSPC()) {
        return 1;
    }
    if (CureSPC(getPartyMenberChar(0), 0)) {
        return 1;
    }
    if (CureSPC(bodyPtr, 0)) {
        return 1;
    }
    if (CureOtherSPC(0)) {
        return 1;
    }
    return 0;
}
int ccAI::HealPlzBattleMode()
{
    if (ResurrectSPC()) {
        return 1;
    }
    if (CureOnlyCharmConfusionOtherSPC()) {
        return 1;
    }
    if (HealSPC(0, chatCmdFlag == 2 ? 100.0f : 33.333f)) {
        return 1;
    }
    if (CureOnlyParalysisSleepOtherSPC()) {
        return 1;
    }
    if (CurePoisonSPC()) {
        return 1;
    }
    if (CureSPC(getPartyMenberChar(0), 0)) {
        return 1;
    }
    if (CureSPC(bodyPtr, 0)) {
        return 1;
    }
    if (CureOtherSPC(0)) {
        return 1;
    }
    if (HealSPC(0, 75.0f)) {
        return 1;
    }
    return 0;
}
// True when p is not on the same map cell as the last beacon of the current route.
int ccAI::CheckGoalBeaconPos(float* p)
{
    sceVu0FVECTOR t;
    short gx;
    short gy;
    short px;
    short py;

    worldman->Get2DPos(p, t);
    px = t[0];
    py = t[1];
    navi.CheckBeaconPos2D(t, navi.beacon.num - 1);
    gx = t[0];
    gy = t[1];
    if (px != gx || py != gy) {
        return 1;
    }
    return 0;
}
// Casts a ray between the two characters at three quarters of this character's height.
float ccAI::CheckEyeLineToTarget(ccChar* tp)
{
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;
    float d;

    sceVu0CopyVector(a, bodyPtr->pos);
    sceVu0CopyVector(b, tp->pos);
    a[2] += 0.75f * bodyPtr->base->height;
    b[2] = a[2];
    d = ccHitCheckLM(a, b, 8);
    return d;
}
char* getAttributeStr(int atype, int sw)
{
    if (atype < 2) {
        atype = 0;
    }
    else if (atype > 7) {
        atype = 1;
    }
    if (sw) {
        return attributeStrTbl2[atype];
    }
    return attributeStrTbl[atype];
}
