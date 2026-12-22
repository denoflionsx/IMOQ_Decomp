#line 2 "D:\\usr\\RpgUS\\prog\\source\\personal.cpp"
#include "source/personal.h"

#include "source/evmng.h"
#include "source/skill.h"
#include "source/useitem.h"
#include "source/vector.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/ccSaveData.h"
#include "source/common.h"
#include "source/enemy.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "source/enetable.h"
#endif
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
#include "source/fellow.h"
#include "source/world_man.h"
#include "source/spc.h"
#include "source/spcchat.h"

#include "system/libccs.h"
#include "system/libhit.h"
#include "system/syshelper.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

#include "math.h"
#include "stdlib.h"
#include "string.h"

// Unused
float PARTY_RANGE;
#ifdef VERSION_JP
char* naviPointNameTable[8] = { 0, "DMY_gate", "DMY_merchant1", "DMY_merchant2", "DMY_merchant3", "DMY_merchant4", "DMY_merchant5", "DMY_merchant6" };
#else
char* naviPointNameTable[8] = {
    0, "DMY_gate", "DMY_merchant1", "DMY_merchant2", "DMY_merchant3", "DMY_merchant4", "DMY_merchant5", "DMY_merchant6",
};
#endif

#if defined(VERSION_KR) || defined(VERSION_PAL)
ccAIParam spcAIParam[21] = {
    { 0, 2000.0f, 1500.0f, 180.0f, 150.0f, 30.0f, 100.0f, 50, 1, 0, 0 },    { 1, 2000.0f, 1400.0f, 200.0f, 100.0f, 80.0f, 100.0f, 40, 0, 0, 0 },
    { 1, 2000.0f, 1400.0f, 250.0f, 100.0f, 80.0f, 100.0f, 50, 0, 0, 0 },    { 1, 2000.0f, 1400.0f, 200.0f, 100.0f, 80.0f, 100.0f, 40, 1, 0, 0 },
    { 2, 2000.0f, 1400.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 1, 0, 0 },   { 4, 2000.0f, 1800.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 0, 0, 0 },
    { 1, 2000.0f, 1200.0f, 200.0f, 100.0f, 80.0f, 100.0f, 50, 1, 0, 0 },    { 0, 2000.0f, 1400.0f, 180.0f, 60.0f, 30.0f, 100.0f, 40, 1, 0, 0 },
    { 3, 2000.0f, 1900.0f, 300.0f, 160.0f, 120.0f, 100.0f, 20, 0, 0, 0 },   { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 1, 0, 0 },
    { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 1, 0, 0 }, { 0, 2000.0f, 1600.0f, 180.0f, 60.0f, 30.0f, 100.0f, 40, 1, 0, 0 },
    { 1, 2000.0f, 1400.0f, 200.0f, 100.0f, 80.0f, 100.0f, 20, 1, 0, 0 },    { 4, 2000.0f, 1800.0f, 300.0f, 160.0f, 120.0f, 100.0f, 40, 1, 0, 0 },
    { 3, 2000.0f, 1400.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 0, 0, 0 },   { 2, 2000.0f, 1900.0f, 250.0f, 120.0f, 100.0f, 100.0f, 40, 0, 0, 0 },
    { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 1, 0, 0 }, { 5, 2000.0f, 1900.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 0, 0, 0 },
    { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 0, 0, 0 }, { 3, 2000.0f, 1200.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 1, 0, 0 },
    { 0, 2000.0f, 1900.0f, 180.0f, 60.0f, 30.0f, 100.0f, 40, 0, 0, 0 },
};
#else
ccAIParam spcAIParam[18] = {
    { 0, 2000.0f, 1500.0f, 180.0f, 150.0f, 30.0f, 100.0f, 50, 1, 0, 0 },    { 1, 2000.0f, 1000.0f, 200.0f, 100.0f, 80.0f, 100.0f, 40, 0, 0, 0 },
    { 1, 2000.0f, 800.0f, 250.0f, 100.0f, 80.0f, 100.0f, 50, 0, 0, 0 },     { 1, 2000.0f, 1000.0f, 200.0f, 100.0f, 80.0f, 100.0f, 40, 1, 0, 0 },
    { 2, 2000.0f, 800.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 1, 0, 0 },    { 4, 2000.0f, 1000.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 0, 0, 0 },
    { 1, 2000.0f, 800.0f, 200.0f, 100.0f, 80.0f, 100.0f, 50, 1, 0, 0 },     { 0, 2000.0f, 1000.0f, 180.0f, 60.0f, 30.0f, 100.0f, 40, 1, 0, 0 },
    { 3, 2000.0f, 1800.0f, 300.0f, 160.0f, 120.0f, 100.0f, 20, 0, 0, 0 },   { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 1, 0, 0 },
    { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 1, 0, 0 }, { 0, 2000.0f, 1500.0f, 180.0f, 60.0f, 30.0f, 100.0f, 40, 1, 0, 0 },
    { 1, 2000.0f, 1000.0f, 200.0f, 100.0f, 80.0f, 100.0f, 20, 1, 0, 0 },    { 4, 2000.0f, 1000.0f, 300.0f, 160.0f, 120.0f, 100.0f, 40, 1, 0, 0 },
    { 3, 2000.0f, 1000.0f, 300.0f, 150.0f, 120.0f, 100.0f, 40, 0, 0, 0 },   { 2, 2000.0f, 1500.0f, 250.0f, 120.0f, 100.0f, 100.0f, 40, 0, 0, 0 },
    { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 1, 0, 0 }, { 5, 2000.0f, 1800.0f, 150.0f, 1900.0f, 1800.0f, 100.0f, 60, 0, 0, 0 },
};
#endif
short spcDebuffPriorityType[3][9] = {
    { -1, -2, 156, 162, 160, 157, 158, 159, 161 },
    { 162, 156, 161, 157, 160, 158, 159, -1, -2 },
    { 159, 161, 160, 157, -1, -2, 156, 158, 162 },
};

#if defined(VERSION_KR) || defined(VERSION_PAL)
short spcBuffPriorityType[3][5] = {
    { -1, 177, -2, 176, 175 },
    { 175, 176, 177, -1, -2 },
    { 177, 176, -1, -2, 175 },
};
short debuffTableIndex[21] = { 0, 2, 0, 1, 0, 2, 0, 1, 1, 1, 0, 0, 1, 2, 2, 1, 0, 2, 0, 2, 1 };
short buffTableIndex[21] = { 0, 2, 0, 0, 2, 2, 0, 2, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 2, 1, 0 };
#else
#ifdef VERSION_JP
short spcBuffPriorityType[3][5] = { { -1, 177, -2, 176, 175 }, { 175, 176, 177, -1, -2 }, { 177, 176, -1, -2, 175 } };
#else
short spcBuffPriorityType[3][5] = {
    { -1, 177, -2, 176, 175 },
    { 175, 176, 177, -1, -2 },
    { 177, 176, -1, -2, 175 },
};
#endif
short debuffTableIndex[18] = { 0, 2, 0, 1, 0, 2, 0, 1, 1, 1, 0, 0, 1, 2, 2, 1, 0, 2 };
short buffTableIndex[18] = { 0, 2, 0, 0, 2, 2, 0, 2, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0 };
#endif
short debuffSkillAbilityTable[6] = { 163, 164, 165, 166, 167, 168 };
short debuffSkillAttributeTable[6] = { 169, 170, 171, 172, 173, 174 };
short buffSkillAbilityTable[6] = { 181, 182, 183, 184, 185, 186 };
short buffSkillAttributeTable[6] = { 187, 188, 189, 190, 191, 192 };
#ifdef VERSION_KR
char* attributeStrTbl[8] = {
    "！", "？", "지", "수", "화", "목", "뇌", "암",
};
char* attributeStrTbl2[8] = {
    "！", "？", "목", "화", "수", "지", "암", "뇌",
};
#elif defined(VERSION_PAL)
char* attributeStrTbl[8] = {
    "!", "?", LOCALIZED("Earth", "Terre", "Erde", "Terra", "Tierra"), LOCALIZED("Water", "Eau", "Wasser", "Acqua", "Agua"), LOCALIZED("Fire", "Feu", "Feuer", "Fuoco", "Fuego"), LOCALIZED("Wood", "Bois", "Holz", "Legno", "Madera"), LOCALIZED("Thunder", "Tonnerre", "Donner", "Tuono", "Trueno"), LOCALIZED("Darkness", "Ténèbres", "Dunkelheit", "Buio", "Oscuridad"),
};
char* attributeStrTbl2[8] = {
    "!", "?", LOCALIZED("Wood", "Bois", "Holz", "Legno", "Madera"), LOCALIZED("Fire", "Feu", "Feuer", "Fuoco", "Fuego"), LOCALIZED("Water", "Eau", "Wasser", "Acqua", "Agua"), LOCALIZED("Earth", "Terre", "Erde", "Terra", "Tierra"), LOCALIZED("Darkness", "Ténèbres", "Dunkelheit", "Buio", "Oscuridad"), LOCALIZED("Thunder", "Tonnerre", "Donner", "Tuono", "Trueno"),
};
#elif defined(VERSION_US)
char* attributeStrTbl[8] = {
    "!", "?", "Earth", "Water", "Fire", "Wood", "Thunder", "Darkness",
};
char* attributeStrTbl2[8] = {
    "!", "?", "Wood", "Fire", "Water", "Earth", "Darkness", "Thunder",
};
#endif

ccAISystem* ccAISys;
// Unused
char aiMessageBuff[60];
float aiOpenDirc;
#ifdef VERSION_JP
short checkSkillOtherSPCFlag;
short checkHealSkillOtherSPCFlag;
#else
int checkHealSkillOtherSPCFlag;
int checkSkillOtherSPCFlag;
int ocarinaUseFlag;
int SelectAttackSkillResult;
int SkillDamageValueAttributeCritical;
int SkillDamageValueAttributeGuard;
#ifndef VERSION_US
// Candidates of the last buff or debuff target search, latest first: five fellows or 32 enemies,
// each list ended by a cleared entry
ccChar* SBUF_Buff[33];
#endif
#endif

static inline void SetMoveRun(ccAI* a, int f)
{
    ((ccSpcChar*)a->bodyPtr)->moveFlag = f;
    ((ccSpcChar*)a->bodyPtr)->runFlag = f;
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

// Character's AI message ID
static inline int MsgID(ccAI* a)
{
    return a->sysMsg.id;
}

static inline void SendWalkMessage(int id, ccChar* const& body)
{
    ccAISysMsgSendP(0x10014, -1, id, id, 0, (rand() >> 3) % 4 * 11, -1, body);
}

// Queued message of class n for receiver r
static inline ccAISysMsg* SearchMsg(unsigned int n, unsigned short r)
{
    return ccAISys->SearchMessage(n, r);
}

// True if alive and HP under rate percent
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (tp->HP < (int)(rate * tp->maxHP / 100.0f)) {
        result = 1;
    }
#else
    if ((int)(rate * tp->maxHP / 100.0f) > tp->HP) {
        result = 1;
    }
#endif

    return result;
}

static inline ccDummyPosChunk* NaviPoint(char* name)
{
    return (ccDummyPosChunk*)worldman->roottown->ccs->GetChunkAdrsF(name, 0);
}

static inline char* CharName(ccChar* p)
{
    return p->base->name;
}

static inline int LevelOf(ccChar* p)
{
    return p->base->level;
}

static inline int DeadOf(ccChar* p)
{
    return p->condition.dead;
}

static inline unsigned char GhostOf(ccSpcChar* p)
{
    return p->ghostFlag;
}

static inline ccChar* NextCmnd(ccChar* p)
{
    return p->cmndLink;
}

#ifdef VERSION_JP
static inline int SkillAt(short* sl, int n)
{
    return sl[n];
}
#elif defined(VERSION_US)
static inline int SkillAt(short* sl, int n)
{
    return sl[n];
}

static inline void DeleteDelay(unsigned int n, int s, int r)
{
    ccAISysMsgDeleteDelay(n, s, r);
}
#else
static inline void DeleteDelay(unsigned int n, int s, int r)
{
    ccAISysMsgDeleteDelay(n, s, r);
}
#endif

// HP below which it asks for healing
static inline float TargetGap(float* v, ccCharBaseParam* t)
{
    return sqrtf(sceVu0InnerProduct(v, v)) - t->width;
}

static inline void OpenChat(ccChar* c, char* m)
{
    ccChat->OpenChat(c, m);
}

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
#if defined(VERSION_KR) || defined(VERSION_PAL)
    targetPtrAssign = 0;
#endif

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

#ifdef VERSION_JP
    atkMsgCnt = rand();
    dmgMsgCnt = ~atkMsgCnt;
#else
    atkMsgCnt = (rand() >> 3) & 7;
    dmgMsgCnt = ~atkMsgCnt & 7;
#endif

    actDummy = 0;

    actSkill = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    damageMax = 0;
    damageMax2 = 0;
#endif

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

    // Skip the greeting on field re-entry and gate hacks.
    switch (game->area) {
#ifndef VERSION_JP
    case 2:
        if (worldman->GetFieldType() != 4 || game->dungeon) {
            break;
        }
#endif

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

// Per-frame AI update; result unset unless alive or a ghost
int ccAI::Brains()
{
    int result;
    ccSpcChar* bp;
    sceVu0FVECTOR dirc;

    if (!mode) {
        return -1;
    }

    if (!(bp = (ccSpcChar*)GetBodyPtr())) {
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

#ifndef VERSION_JP
    levelCheck();
#endif

    if (bp->partyFlag == 1) {
        ChatCommand();
    }
    else {
        skillMask = 3;
    }

    if (!DeadOf(bp)) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (mode == 7) {
            ChangeMode(1, 0);
        }
#else
        if (mode == 6) {
            ChangeMode(1, 0);
        }
#endif
    }

#ifdef VERSION_JP
    else if (bp->condition.dead == 4) {
        if (GhostOf(bp) == 0) {
            goto skip;
        }
        if (mode != 6) {
            ChangeMode(6, 0);
        }
    }
#elif defined(VERSION_US)
    else if (bp->condition.dead == 4 || bp->condition.dead == 5) {
        if (GhostOf(bp) == 0) {
            goto skip;
        }
        if (mode != 6) {
            ChangeMode(6, 0);
        }
    }
#else
    else if (DeadOf(bp) == 4 || DeadOf(bp) == 5) {
        if (GhostOf(bp) == 0) {
            goto skip;
        }
        if (mode != 7) {
            ChangeMode(7, 0);
        }
    }
#endif
    else {
        goto skip;
    }
    if (manualSW) {
        result = ManualControl();
    }
    else {
        switch (game->area) {
        case 0:

#ifdef VERSION_JP
            result = ActInTown();
#else
            if (game->field == 13) {
                result = ActInField();
            }
            else {
                result = ActInTown();
            }
#endif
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

static inline int UseCommandSkill(ccAI* ai)
{
    return ai->UseSkill(ai->chatCmdSkill, ai->targetPtr);
}

int ccAI::ActInField()
{
    ccChar* tt;
    ccSpcChar* bp;
#ifndef VERSION_JP
    ccCondition* cp;
#endif
    sceVu0FVECTOR mp;
    int n;
    float dt;

    bp = (ccSpcChar*)bodyPtr;
#ifndef VERSION_JP
    cp = bp->GetCondition();
#endif
    sceVu0CopyVector(mp, bp->pos);

    ChatCommandExecute();

#ifdef VERSION_JP
    if (bp->condition.sleep || bp->condition.hold || bp->condition.paralysis) {
        return 0;
    }
#elif defined(VERSION_US)
    if (cp->sleep || cp->hold || cp->paralysis) {
        return 0;
    }
#else
    if (cp->sleep || cp->paralysis) {
        return 0;
    }

    // A hold stops the member only in a boss fight
    if (cp->hold && CheckBossEntry(1)) {
        return 0;
    }
#endif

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
        if (Reconnoiter()) {
#ifndef VERSION_JP
            if (cp->charm || cp->confusion) {
                break;
            }
#endif
            if (!bp->partyFlag) {
                break;
            }
            if (bp->partyFlag == 1 && strategy != 3) {
                break;
            }
        }

        atkTargetCnt = 0;

        if (bp->partyFlag == 1) {
#ifdef VERSION_JP
            switch (strategy) {
            case 3:
                if (game->inBattle == 0) {
                    if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                        followSW = 1;
                    }

                    if (followSW) {
                        FollowPlayer();
                    }

                }
                else {
                    if (!CheckBossEntry() && game->area == 1 && !(distPl <= 3500.0f)) {
                        followSW = 1;
                        goBackFlag = 1;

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
                            bp->moveFlag = 0;
                            bp->runFlag = 0;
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

                break;
            }
#else
            if (cp->charm || cp->confusion) {
#ifdef VERSION_US
                if (followSW == 1) {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                }
#else
                if (bp->moveFlag == 1) {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                }

                goBackFlag = 0;
#endif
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

                        if (goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag
                            && bp->walkRunCnt == checkPartyMenberNum(CharacterIDOf(bp)) * 45 + 80) {
                            DeleteDelay(0x10014, sysMsg.id, sysMsg.id);

                            SendWalkMessage(n = MsgID(this), bodyPtr);
                        }
                    }
                    else {
                        if (goBackFlag != 1 && !CheckBossEntry(0) && game->area == 1 && !(distPl <= 3500.0f)) {
                            followSW = 1;
                            goBackFlag = 1;

                            DeleteDelay(0x10013, sysMsg.id, sysMsg.id);

                            ccAISysMsgSendP(0x10013, -1, MsgID(this), MsgID(this), 0, 40, -1, bodyPtr);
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
                                bp->moveFlag = 0;
                                bp->runFlag = 0;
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

                    if (game->inBattle == 0) {
                        if (goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag
                            && bp->walkRunCnt == checkPartyMenberNum(CharacterIDOf(bp)) * 45 + 80) {
                            DeleteDelay(0x10014, sysMsg.id, sysMsg.id);

                            SendWalkMessage(n = MsgID(this), bodyPtr);
                        }
                    }
                    break;
                }
            }
#endif
        }

#ifndef VERSION_JP
        else if (bp->moveFlag) {
            bp->moveFlag = 0;
            bp->runFlag = 0;
        }
#endif

        break;

    case 2:
        if (!Reconnoiter()) {
            atkTargetCnt = 0;

            if (bp->partyFlag == 1) {
#ifdef VERSION_JP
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
                            if (!CheckBossEntry() && game->area == 1 && !(distPl <= 3500.0f)) {
                                followSW = 1;
                                goBackFlag = 1;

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
                                    bp->moveFlag = 0;
                                    bp->runFlag = 0;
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
#elif defined(VERSION_US)
                if (cp->charm || cp->confusion) {
                    if (followSW == 1) {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }
                }
#else
                if (cp->charm || cp->confusion) {
                    if (bp->moveFlag == 1) {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }

                    goBackFlag = 0;
                }
#endif
                else {
#ifdef VERSION_JP
                    FollowTargetDirc(targetPtr);
                    static_cast<ccSpcChar*>(bodyPtr)->moveFlag = 0;
                    static_cast<ccSpcChar*>(bodyPtr)->runFlag = 0;
#else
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
                                    followSW = 1;
                                    goBackFlag = 1;

                                    DeleteDelay(0x10013, sysMsg.id, sysMsg.id);

                                    ccAISysMsgSendP(0x10013, -1, MsgID(this), MsgID(this), 0, 40, -1, bodyPtr);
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
                                        bp->moveFlag = 0;
                                        bp->runFlag = 0;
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
                        static_cast<ccSpcChar*>(bodyPtr)->moveFlag = 0;
                        static_cast<ccSpcChar*>(bodyPtr)->runFlag = 0;
                    }
#endif
                }
            }
            else {
                FollowTargetDirc(targetPtr);
            }
        }
        break;

    case 3:
#ifdef VERSION_JP
        if (bp->partyFlag == 1) {
            if (strategy == 3) {
                ChangeMode(2, 0);

                return 0;
            }

            else if (strategy == 2) {
                if (((ccSpcChar*)getPartyMenberChar(0))->CheckAction(4)) {
                    if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                        ChangeMode(1, 0);
                        return 0;
                    }
                }
            }

            else if (strategy == 1) {
                tt = (getPartyMenberChar(0))->GetTargetChar();

                if (ccCheckTarget(tt) && (tt->base->type & 0xE0) && tt->condition.dead < 2 && targetPtr != tt) {
                    if (bp->CheckAction(0)) {
                        bp->targetChar = 0;
                        targetPtr = 0;
                        targetFlag = 0;
                    }
                }
            }
        }

        if (goBackFlag) {
            ChangeMode(1, 0);
            return 0;
        }
#else
        if (!cp->charm && !cp->confusion) {
            if (bp->partyFlag == 1) {
                if (strategy == 3) {
                    ChangeMode(2, 0);

                    return 0;
                }

                else if (strategy == 2) {
                    if (((ccSpcChar*)getPartyMenberChar(0))->CheckAction(4)) {
                        if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                            ChangeMode(1, 0);
                            return 0;
                        }
                    }
                }

                else if (strategy == 1) {
                    tt = (getPartyMenberChar(0))->GetTargetChar();

                    if (ccCheckTarget(tt) && (tt->base->type & 0xE0) && tt->condition.dead < 2 && targetPtr != tt) {
                        if (bp->CheckAction(0)) {
                            bp->targetChar = 0;
                            targetPtr = 0;
                            targetFlag = 0;
                        }
                    }
                }
            }

            if (goBackFlag) {
                ChangeMode(1, 0);
                return 0;
            }
        }
#endif

        if (targetFlag) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            // A member never targets itself
            if (targetPtr != bp) {
                if (!atkTargetCnt) {
                    Reconnoiter();
                }

                if (CheckTarget(targetPtr) && targetPtr->condition.dead < 2) {
                    if ((targetPtr->base->type & 0xC0) || strategy == 1 || strategy == 4 || chatCmd == 11 || chatCmd == 5
                        || DistanceToTarget(targetPtr) <= param->cautionRange) {
                        AttackTarget(targetPtr);
                        goto attacked;
                    }
                }
                else if (!bp->CheckAction(0)) {
                    goto attacked;
                }
            }

            atkTargetCnt = 0;
            bp->targetChar = 0;
            targetPtr = 0;
            targetFlag = 0;
            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }

            if (strategy == 4) {
                ChangeStrategyCMD(strategyCMD);
            }
#else
            if (!atkTargetCnt) {
                Reconnoiter();
            }

            if (CheckTarget(targetPtr) && targetPtr->condition.dead < 2) {
#ifdef VERSION_JP
                AttackTarget(targetPtr);
#else
                if ((targetPtr->base->type & 0xC0) || strategy == 1 || strategy == 4 || chatCmd == 11 || chatCmd == 5
                    || DistanceToTarget(targetPtr) <= param->cautionRange) {
                    AttackTarget(targetPtr);
                }
                else {
                    goto lost;
                }
#endif
            }
            else if (bp->CheckAction(0)) {
#ifdef VERSION_US
            lost:
#endif
                atkTargetCnt = 0;

                bp->targetChar = 0;
                targetPtr = 0;
                targetFlag = 0;

#ifdef VERSION_US
                if (bp->moveFlag) {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                }
#endif

                if (strategy == 4) {
                    ChangeStrategyCMD(strategyCMD);
                }
            }
#endif
        }
        else if (bp->skillID < 2) {
            atkTargetCnt = 0;

            if (Reconnoiter()) {
                break;
            }

#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
#endif
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    attacked:
#endif

        attackCycle++;

        break;

    case 4:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        // Strategy 6 attack mode
        if (!cp->charm && !cp->confusion) {
            if (bp->partyFlag == 1 && strategy != 6) {
                ChangeMode(3, 0);
                return 0;
            }

            if (goBackFlag) {
                ChangeMode(1, 0);
                return 0;
            }
        }

        if (targetFlag) {
            if (targetPtr != bp) {
                if (!atkTargetCnt) {
                    Reconnoiter();
                }

                if (CheckTarget(targetPtr) && targetPtr->condition.dead < 2) {
                    if ((targetPtr->base->type & 0xC0) || strategy == 1 || strategy == 4 || chatCmd == 11 || chatCmd == 5
                        || DistanceToTarget(targetPtr) <= param->cautionRange) {
                        AttackTarget(targetPtr);
                        goto attacked4;
                    }
                }
                else if (!bp->CheckAction(0)) {
                    goto attacked4;
                }
            }

            atkTargetCnt = 0;
            bp->targetChar = 0;
            targetPtr = 0;
            targetFlag = 0;
            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
        }
        else if (bp->skillID < 2) {
            atkTargetCnt = 0;
            if (Reconnoiter()) {
                break;
            }

            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
        }
    attacked4:
        attackCycle++;
        break;

    case 5:
        if (cp->charm || cp->confusion) {
            chatCmd = -1;
            chatCmdFlag = 0;
            ChangeMode(3, 0);
            break;
        }
#endif
        if (goBackFlag) {
            ChangeMode(1, 0);
            return 0;
        }

#ifdef VERSION_JP
        if (strategy == 5) {
            ChangeMode(3, 0);
            return 0;
        }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
        if (!chatCmdSkill || ccCheckTarget(targetPtr) == 0) {
            ChangeMode(3, 0);
            return 0;
        }
#endif

        if (ccSkillRangeCheck(chatCmdSkill, DistanceToTarget(targetPtr) + 50.0f)) {
            n = UseCommandSkill(this);

            if (n == 1) {
                if (firstTime) {
                    firstTime = 0;
                }

                if (targetPtr->base->type & 0xE0) {
                    ChangeMode(3, 0);

                    ccAISysMsgSendP(0x10008, -1, MsgID(this), MsgID(this), 0, 0, ccSkillDamageValue(bp, targetPtr, chatCmdSkill), targetPtr);
                }
                else {
                    ChangeMode(3, 0);
                }
            }
            else if (n == 0) {
                navi.finishFlag = 1;

#ifdef VERSION_JP
                targetFlag = 0;
                targetPtr = 0;
                bp->targetChar = 0;
#else
                if (bp->CheckAction(0)) {
                    targetFlag = 0;
                    targetPtr = 0;
                    bp->targetChar = 0;
                }
#endif

                chatCmd = -1;
                chatCmdFlag = 0;

                ChangeMode(3, 0);
            }
        }
        else {
            FollowTarget(targetPtr);
        }
        break;

#ifdef VERSION_JP
    case 5:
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
            bp->targetChar = 0;

            targetPtr = 0;
            targetFlag = 0;

            ChangeMode(1, 0);
        }
        else {
            Reconnoiter();
        }

        break;

    case 6:
#elif defined(VERSION_US)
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
#else
    case 6:
        if (cp->charm || cp->confusion) {
            chatCmd = -1;
            chatCmdFlag = 0;
            ChangeMode(3, 0);
        }
        else {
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

    case 7:
#endif
        if (GhostOf(bp) != 0) {
            if (bp->partyFlag == 1) {
                if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                    followSW = 1;
                }

                if (followSW) {
                    FollowPlayer();
                }
            }
        }
        break;
    }

    return 0;
}

// Beacon route until near the leader, then follow
int ccAI::ActInDungeon()
{
    ccChar* tt;
    ccSpcChar* bp;
#ifndef VERSION_JP
    ccCondition* cp;
#endif
    sceVu0FVECTOR mp;
    int n;
    float dt;

    bp = (ccSpcChar*)bodyPtr;
#ifndef VERSION_JP
    cp = bodyPtr->GetCondition();
#endif
    sceVu0CopyVector(mp, bp->pos);

    ChatCommandExecute();

#ifdef VERSION_JP
    if (bp->condition.sleep || bp->condition.hold || bp->condition.paralysis) {
        return 0;
    }
#elif defined(VERSION_US)
    if (cp->sleep || cp->hold || cp->paralysis) {
        return 0;
    }
#else
    if (cp->sleep || cp->paralysis) {
        return 0;
    }

    // A hold stops the member only in a boss fight
    if (cp->hold && CheckBossEntry(1)) {
        return 0;
    }
#endif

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

        if (Reconnoiter()) {
#ifndef VERSION_JP
            if (cp->charm || cp->confusion) {
                break;
            }
#endif
            if (!bp->partyFlag) {
                break;
            }
            if (bp->partyFlag == 1 && strategy != 3) {
                break;
            }
        }

        atkTargetCnt = 0;

        if (bp->partyFlag == 1) {
#ifdef VERSION_JP
            switch (strategy) {
            case 3:

                if (game->inBattle == 0) {
                    if (!followSW && !(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                        sceVu0FVECTOR s;
                        sceVu0FVECTOR g;
                        sceVu0CopyVector(s, bp->pos);
                        sceVu0CopyVector(g, getPartyMenberChar(0)->pos);
                        if (navi.PathFindingInDungeon(s, g)) {
                            followSW = 1;
                        }
                    }

                    if (navi.finishFlag) {
                        FollowPlayer();
                    }
                    else {
                        FollowBeacon();

                        if (DistanceToTarget(getPartyMenberChar(0)) <= 150.0f) {
                            navi.finishFlag = 1;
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
                            bp->moveFlag = 0;
                            bp->runFlag = 0;
                        }
                    }

                    if (followSW) {
                        if (navi.finishFlag) {
                            FollowPlayer();
                        }
                        else {
                            FollowBeacon();

                            if (DistanceToTarget(getPartyMenberChar(0)) <= 150.0f) {
                                navi.finishFlag = 1;
                            }
                        }
                    }
                }
                break;
            default:

                if (!followSW && !(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                    sceVu0FVECTOR s;
                    sceVu0FVECTOR g;
                    sceVu0CopyVector(s, bp->pos);
                    sceVu0CopyVector(g, getPartyMenberChar(0)->pos);
                    if (navi.PathFindingInDungeon(s, g)) {
                        followSW = 1;
                    }
                }

                if (followSW || goBackFlag) {
                    if (navi.finishFlag) {
                        FollowPlayer();
                    }
                    else {
                        FollowBeacon();

                        if (DistanceToTarget(getPartyMenberChar(0)) <= 150.0f) {
                            navi.finishFlag = 1;
                        }
                    }
                }

                break;
            }
#else
            if (cp->charm || cp->confusion) {
#ifdef VERSION_US
                if (followSW == 1) {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                }
#else
                if (bp->moveFlag == 1) {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                }

                goBackFlag = 0;
#endif
            }
            else {
                switch (strategy) {
                case 3:

                    if (game->inBattle == 0) {
                        if (!followSW && !(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                            if (CheckEyeLineToTarget(getPartyMenberChar(0))) {
                                sceVu0FVECTOR s;
                                sceVu0FVECTOR g;
                                sceVu0CopyVector(s, bp->pos);
                                sceVu0CopyVector(g, getPartyMenberChar(0)->pos);
                                if (navi.PathFindingInDungeon(s, g)) {
                                    followSW = 1;
                                }
                            }
                            else {
                                followSW = 1;
                            }
                        }

                        if (navi.finishFlag) {
                            FollowPlayer();
                        }
                        else {
                            FollowBeacon();

                            if (DistanceToTarget(getPartyMenberChar(0)) <= 150.0f) {
                                navi.finishFlag = 1;
                            }
                            else if (count % 90 == 0) {
                                sceVu0FVECTOR a;

                                sceVu0CopyVector(a, getPartyMenberChar(0)->pos);
                                if (CheckGoalBeaconPos(a)) {
                                    navi.finishFlag = 1;
                                }
                            }
                        }

#ifdef VERSION_US
                        if (goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag
                            && (n = bp->walkRunCnt) == checkPartyMenberNum(CharacterIDOf(bp)) * 45 + 80) {
                            DeleteDelay(0x10014, sysMsg.id, sysMsg.id);

                            SendWalkMessage(n = MsgID(this), bp);
                        }
#else
                        if (goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag) {
                            int wr = bp->walkRunCnt;
                            if (wr == checkPartyMenberNum(CharacterIDOf(bp)) * 45 + 80) {
                                DeleteDelay(0x10014, sysMsg.id, sysMsg.id);

                                SendWalkMessage(n = MsgID(this), bp);
                            }
                        }
#endif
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
                                bp->moveFlag = 0;
                                bp->runFlag = 0;
                            }
                        }

                        if (followSW) {
                            if (navi.finishFlag) {
                                FollowPlayer();
                            }
                            else {
                                FollowBeacon();

                                if (DistanceToTarget(getPartyMenberChar(0)) <= 150.0f) {
                                    navi.finishFlag = 1;
                                }
                                else if (count % 90 == 0) {
                                    sceVu0FVECTOR a;

                                    sceVu0CopyVector(a, getPartyMenberChar(0)->pos);
                                    if (CheckGoalBeaconPos(a)) {
                                        navi.finishFlag = 1;
                                    }
                                }
                            }
                        }
                    }
                    break;
                default:

                    if (!followSW && !(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                        if (CheckEyeLineToTarget(getPartyMenberChar(0))) {
                            sceVu0FVECTOR s;
                            sceVu0FVECTOR g;
                            sceVu0CopyVector(s, bp->pos);
                            sceVu0CopyVector(g, getPartyMenberChar(0)->pos);
                            if (navi.PathFindingInDungeon(s, g)) {
                                followSW = 1;
                            }
                        }
                        else {
                            followSW = 1;
                        }
                    }

                    if (followSW || goBackFlag) {
                        if (navi.finishFlag) {
                            FollowPlayer();
                        }
                        else {
                            FollowBeacon();

                            if (DistanceToTarget(getPartyMenberChar(0)) <= 150.0f) {
                                navi.finishFlag = 1;
                            }
                            else if (count % 90 == 0) {
                                sceVu0FVECTOR a;

                                sceVu0CopyVector(a, getPartyMenberChar(0)->pos);
                                if (CheckGoalBeaconPos(a)) {
                                    navi.finishFlag = 1;
                                }
                            }
                        }
                    }

                    if (game->inBattle == 0) {
#ifdef VERSION_US
                        if (goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag
                            && (n = bp->walkRunCnt) == checkPartyMenberNum(CharacterIDOf(bp)) * 45 + 80) {
                            DeleteDelay(0x10014, sysMsg.id, sysMsg.id);

                            SendWalkMessage(n = MsgID(this), bp);
                        }
#else
                        if (goBackFlag != -1 && !CountTargetInArea(0xE0, 3000.0f) && plw.pw->moveFlag && bp->moveFlag) {
                            int wr = bp->walkRunCnt;
                            if (wr == checkPartyMenberNum(CharacterIDOf(bp)) * 45 + 80) {
                                DeleteDelay(0x10014, sysMsg.id, sysMsg.id);

                                SendWalkMessage(n = MsgID(this), bp);
                            }
                        }
#endif
                    }
                    break;
                }
            }
#endif
        }

#ifndef VERSION_JP
        else if (bp->moveFlag) {
            bp->moveFlag = 0;
            bp->runFlag = 0;
        }
#endif

        break;
    case 2:

        if (!Reconnoiter()) {
            atkTargetCnt = 0;

            if (bp->partyFlag == 1) {
#ifdef VERSION_JP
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
                            bp->moveFlag = 0;
                            bp->runFlag = 0;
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
#elif defined(VERSION_US)
                if (cp->charm || cp->confusion) {
                    if (followSW == 1) {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }
                }
#else
                if (cp->charm || cp->confusion) {
                    if (bp->moveFlag == 1) {
                        bp->moveFlag = 0;
                        bp->runFlag = 0;
                    }

                    goBackFlag = 0;
                }
#endif
                else {
#ifdef VERSION_JP
                    FollowTargetDirc(targetPtr);
                    ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                    ((ccSpcChar*)bodyPtr)->runFlag = 0;
#else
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
                                bp->moveFlag = 0;
                                bp->runFlag = 0;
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
                        ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                        ((ccSpcChar*)bodyPtr)->runFlag = 0;
                    }
#endif
                }
            }
            else {
                FollowTargetDirc(targetPtr);
            }
        }
        break;
    case 3:

#ifdef VERSION_JP
        if (bp->partyFlag == 1) {
            if (strategy == 3) {
                ChangeMode(2, 0);

                return 0;
            }

            else if (strategy == 2) {
                if (((ccSpcChar*)getPartyMenberChar(0))->CheckAction(4)) {
                    if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                        ChangeMode(1, 0);
                        return 0;
                    }
                }
            }

            else if (strategy == 1) {
                tt = (getPartyMenberChar(0))->GetTargetChar();

                if (ccCheckTarget(tt) && (tt->base->type & 0xE0) && tt->condition.dead < 2 && targetPtr != tt) {
                    if (bp->CheckAction(0)) {
                        bp->targetChar = 0;
                        targetPtr = 0;
                        targetFlag = 0;
                    }
                }
            }
        }

        if (goBackFlag) {
            ChangeMode(1, 0);
            return 0;
        }
#else
        if (!cp->charm && !cp->confusion) {
            if (bp->partyFlag == 1) {
                if (strategy == 3) {
                    ChangeMode(2, 0);

                    return 0;
                }

                else if (strategy == 2) {
                    if (((ccSpcChar*)getPartyMenberChar(0))->CheckAction(4)) {
                        if (!(DistanceToTarget(getPartyMenberChar(0)) < 280.0f)) {
                            ChangeMode(1, 0);
                            return 0;
                        }
                    }
                }

                else if (strategy == 1) {
                    tt = (getPartyMenberChar(0))->GetTargetChar();

                    if (ccCheckTarget(tt) && (tt->base->type & 0xE0) && tt->condition.dead < 2 && targetPtr != tt) {
                        if (bp->CheckAction(0)) {
                            bp->targetChar = 0;
                            targetPtr = 0;
                            targetFlag = 0;
                        }
                    }
                }
            }

            if (goBackFlag) {
                ChangeMode(1, 0);
                return 0;
            }
        }
#endif

        if (targetFlag) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            // A member never targets itself
            if (targetPtr != bp) {
                if (ccCheckTarget(targetPtr) && targetPtr->condition.dead < 2) {
                    AttackTarget(targetPtr);
                    goto attacked;
                }

                if (!bp->CheckAction(0)) {
                    goto attacked;
                }
            }

            atkTargetCnt = 0;
            bp->targetChar = 0;
            targetPtr = 0;
            targetFlag = 0;
            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }

            if (strategy == 4) {
                ChangeStrategyCMD(strategyCMD);
            }
#else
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
#endif
        }
        else if (bp->skillID < 2) {
            if (Reconnoiter()) {
                break;
            }

#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
#endif
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    attacked:
#endif

        attackCycle++;

        break;
    case 4:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        // Strategy 6 attack mode
        if (!cp->charm && !cp->confusion) {
            if (bp->partyFlag == 1 && strategy != 6) {
                ChangeMode(3, 0);
                return 0;
            }

            if (goBackFlag) {
                ChangeMode(1, 0);
                return 0;
            }
        }

        if (targetFlag) {
            if (targetPtr != bp) {
                if (!atkTargetCnt) {
                    Reconnoiter();
                }

                if (CheckTarget(targetPtr) && targetPtr->condition.dead < 2) {
                    AttackTarget(targetPtr);
                    goto attacked4;
                }

                if (!bp->CheckAction(0)) {
                    goto attacked4;
                }
            }

            atkTargetCnt = 0;
            bp->targetChar = 0;
            targetPtr = 0;
            targetFlag = 0;
            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
        }
        else if (bp->skillID < 2) {
            atkTargetCnt = 0;
            if (Reconnoiter()) {
                break;
            }

            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
        }
    attacked4:
        attackCycle++;
        break;
    case 5:
#endif

        if (goBackFlag) {
            ChangeMode(1, 0);
            return 0;
        }

#ifdef VERSION_JP
        if (strategy == 5) {
            ChangeMode(3, 0);
            return 0;
        }
#else
        if (!chatCmdSkill || ccCheckTarget(targetPtr) == 0) {
            ChangeMode(3, 0);
            return 0;
        }
#endif

        if (ccSkillRangeCheck(chatCmdSkill, DistanceToTarget(targetPtr) + 50.0f)) {
            n = UseCommandSkill(this);

            if (n == 1) {
                if (firstTime) {
                    firstTime = 0;
                }

                if (targetPtr->base->type & 0xE0) {
                    ChangeMode(3, 0);

                    ccAISysMsgSendP(0x10008, -1, MsgID(this), MsgID(this), 0, 0, ccSkillDamageValue(bp, targetPtr, chatCmdSkill), targetPtr);
                }
                else {
                    ChangeMode(3, 0);
                }
            }
            else if (n == 0) {
                navi.finishFlag = 1;

#ifdef VERSION_JP
                targetFlag = 0;
                targetPtr = 0;
                bp->targetChar = 0;
#else
                if (bp->CheckAction(0)) {
                    targetFlag = 0;
                    targetPtr = 0;
                    bp->targetChar = 0;
                }
#endif

                chatCmd = -1;
                chatCmdFlag = 0;

                ChangeMode(3, 0);
            }
        }

        else if (navi.finishFlag) {
            FollowTarget(targetPtr);
        }
        else {
            FollowBeacon();

            if (DistanceToTarget(targetPtr) <= 150.0f) {
                navi.finishFlag = 1;
            }

#ifndef VERSION_JP
            else if (count % 90 == 0) {
                sceVu0FVECTOR a;

                sceVu0CopyVector(a, targetPtr->pos);
                if (CheckGoalBeaconPos(a)) {
                    navi.finishFlag = 1;
                }
            }
#endif
        }

        break;
#ifdef VERSION_JP
    case 5:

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
            bp->targetChar = 0;

            targetPtr = 0;
            targetFlag = 0;

            ChangeMode(1, 0);
        }
        else {
            Reconnoiter();
        }

        break;
    case 6:
#else
#ifdef VERSION_US
    case 5:
#else
    case 6:
#endif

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
#ifdef VERSION_US
    case 6:
#else
    case 7:
#endif
#endif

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

int ccAI::ActInTown()
{
    ccSpcChar* bp;
#ifndef VERSION_JP
    ccSpcChar* leaderPtr;
#endif
    sceVu0FVECTOR mp;
    sceVu0FVECTOR tp;
    float dd;
    float dt;
    int n;
    int i;
    ccDummyPosChunk* dp;

    bp = (ccSpcChar*)bodyPtr;
    sceVu0CopyVector(mp, bp->pos);
#ifndef VERSION_JP
    leaderPtr = (ccSpcChar*)getPartyMenberChar(0);
#endif
    if (bp->recallFlag && bp->partyFlag < 0) {
#ifdef VERSION_JP
        if (bp->actNum != 12 && bp->actNum != 14) {
            bp->recallFlag = 0;
            bp->partyFlag = 1;
            actTypeOld = actType;
            actType = 0;
            actCnt = 0;
            navi.finishFlag = 1;
        }
#else
        if (bp->actNum != 12 && bp->actNum != 13 && bp->actNum != 14) {
            bp->recallFlag = 0;
            bp->partyFlag = 1;
            actTypeOld = actType;
            actType = 3;
            actCnt = 0;
            navi.finishFlag = 1;
        }
#endif
    }

    if (bp->partyFlag == -1) {
#ifdef VERSION_JP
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
            ChatMessage(byebyeMessages[bodyPtr->base->id], 0);
        }
#else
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
#endif
    }

    if (chatCmdFlag > 0) {
        switch (chatCmd) {
        case 9:
#ifdef VERSION_JP
            if (actType != 3 && actType != 97) {
                navi.finishFlag = 1;
                actType = 3;
            }
#else
            if (actType != 3 && actType != 94 && actType != 97) {
                navi.finishFlag = 1;
                actType = 3;
                ChangeMode(1, 0);
            }
#endif
            break;
        case 12:
            if (actType) {
                navi.finishFlag = 1;
                actType = 0;
#ifndef VERSION_JP
                ChangeMode(1, 0);
#endif
            }

            chatCmd = -1;
            chatCmdFlag = 0;
            break;
        }
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    // Wait while the leader or this member is in action 12
    if (bp->partyFlag == 1 && actType != 100 && (plw.pw->actNum == 12 || bp->actNum == 12)) {
        ChangeMode(1, 0);
        SetBodyMoveRun(bp, 0);
        actTime = 100;
        actTypeOld = actType;
        actType = 100;
        actCnt = 0;
    }
#endif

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

#ifdef VERSION_JP
            dd = MoveP2P(mp, naviMapPtr[navi.route[navi.landmark]].pos);
            if (dd < 50.0f) {
                navi.landmark++;
                if (navi.step <= navi.landmark) {
                    navi.finishFlag = 1;
                    SetBodyMoveRun(bp, 0);
                    actTypeOld = actType;
                    actType = 1;
                    actCnt = 0;
                    actTime = (rand() >> 3) % 10 * 4 + 30;
                    ChatMessage(byebyeMessages[bodyPtr->base->id], 0);
                }
            }
#else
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
#endif

            if (noMoveCnt > 200) {
                noMoveCnt = 0;
                navi.finishFlag = 1;
            }
            break;
        case 3:
#ifdef VERSION_JP
            if (navi.finishFlag) {
                sceVu0CopyVector(tp, getPartyMenberChar(0)->pos);
                TownNavigatorPos(mp, tp);
            }

            if (ccCheckTarget(getPartyMenberChar(0)) == 0) {
                navi.finishFlag = 1;
                actType = 0;
                break;
            }

            navi.GetDestination(tp);
            dd = MoveP2P(mp, tp);
            if (distPl <= 200.0f) {
                navi.finishFlag = 1;
                lastMarker = navi.name;
                sceVu0CopyVector(tp, getPartyMenberChar(0)->pos);
                SetTargetPosDirc(tp);
                if (((ccSpcChar*)getPartyMenberChar(0))->stopFlag) {
                    SetBodyMoveRun(bp, 0);
                }

                actTime = (rand() >> 3) % 15 * 30 + 100;
                actTypeOld = actType;
                actType = 97;
                actCnt = 0;
                followSW = 1;
                if (inviteFlag) {
                    ChatMessageReencounter();
                    inviteFlag = 0;
                }
            }

            if (dd < 150.0f) {
                if (!navi.finishFlag) {
                    navi.landmark++;
                }
                if (navi.step <= navi.landmark) {
                    navi.finishFlag = 1;
                    lastMarker = navi.name;
                    if (!(distPl <= 200.0f)) {
                        sceVu0CopyVector(tp, getPartyMenberChar(0)->pos);
                        TownNavigatorPos(mp, tp);
                    }
                }
            }

            if (noMoveCnt > 200) {
                noMoveCnt = 0;
                sceVu0CopyVector(tp, getPartyMenberChar(0)->pos);
                TownNavigatorPos(mp, tp);
            }
            navi.DispNaviRoute(bp->SpcListNum);
#else
            if (ccCheckTarget(leaderPtr) == 0) {
                navi.finishFlag = 1;
                actType = 0;
#ifndef VERSION_US
                SetBodyMoveRun(bp, 0);
                chatCmd = -1;
                chatCmdFlag = 0;
#endif
            }
            else if (((ccSpcChar*)bodyPtr)->partyFlag != 1) {
                navi.finishFlag = 1;
                actType = 0;
#ifndef VERSION_US
                SetBodyMoveRun(bp, 0);
#endif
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
#endif
            break;
        case 4:
            ccNaviGetLandmarkPos(tp, actDummy);
#ifdef VERSION_JP
            dd = MoveP2P(mp, tp);
            if (dd < 50.0f) {
#else
            if (MoveP2P(mp, tp, 1) < 50.0f) {
#endif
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
#ifdef VERSION_JP
                    ChatMessage(gotoWeaponShopMessages[bodyPtr->base->id], 0);
#else
                    ChatMessage(gotoWeaponShopMessages[MessageIndex()], 0, 0, 0);
#endif
                }
            }

            goto move;
        case 6:
            if (navi.finishFlag) {
                noMoveCnt = 0;
                TownNavigator(tp, mp, 3);
                if (lastMarker != 3) {
#ifdef VERSION_JP
                    ChatMessage(gotoMagicShopMessages[bodyPtr->base->id], 0);
#else
                    ChatMessage(gotoMagicShopMessages[MessageIndex()], 0, 0, 0);
#endif
                }
            }

            goto move;
        case 7:
            if (navi.finishFlag) {
                noMoveCnt = 0;
                TownNavigator(tp, mp, 6);
                if (lastMarker != 6) {
#ifdef VERSION_JP
                    ChatMessage(gotoRecordShopMessages[bodyPtr->base->id], 0);
#else
                    ChatMessage(gotoRecordShopMessages[MessageIndex()], 0, 0, 0);
#endif
                }
            }

            goto move;
        case 8:
            if (navi.finishFlag) {
                noMoveCnt = 0;
                TownNavigator(tp, mp, 4);
                if (lastMarker != 4) {
#ifdef VERSION_JP
                    ChatMessage(gotoGoodsShopMessages[bodyPtr->base->id], 0);
#else
                    ChatMessage(gotoGoodsShopMessages[MessageIndex()], 0, 0, 0);
#endif
                }
            }

            goto move;
        case 9:
            if (navi.finishFlag) {
                noMoveCnt = 0;
                TownNavigator(tp, mp, 5);
                if (lastMarker != 5) {
#ifdef VERSION_JP
                    ChatMessage(gotoFairyShopMessages[bodyPtr->base->id], 0);
#else
                    ChatMessage(gotoFairyShopMessages[MessageIndex()], 0, 0, 0);
#endif
                }
            }

            goto move;
        case 10:
            if (navi.finishFlag) {
                ccNaviGetLandmarkPos(tp, (rand() >> 3) % (landMarkNum - 1) + 1);
                navi.RouteSearchByMap(mp, tp);
#ifdef VERSION_JP
                ChatMessage(gotoEtcMessages[bodyPtr->base->id], 0);
#else
                ChatMessage(gotoEtcMessages[MessageIndex()], 0, 0, 0);
#endif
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
#ifdef VERSION_JP
            dd = MoveP2P(mp, tp);
            if (dd < 50.0f) {
#else
            if (MoveP2P(mp, tp, 1) < 50.0f) {
#endif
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
#ifdef VERSION_JP
            dd = MoveP2P(mp, tp);
            if (dd < 50.0f) {
#else
            dd = MoveP2P(mp, tp, 1);
            if (dd < 2.0f * ((ccSpcParam*)bodyPtr->personality)->velocity) {
#endif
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
#ifndef VERSION_JP
        case 94:
            if (ccCheckTarget(leaderPtr) == 0) {
                navi.finishFlag = 1;
                actType = 0;
#ifndef VERSION_US
                SetBodyMoveRun(bp, 0);
#endif
            }
            else if (((ccSpcChar*)bodyPtr)->partyFlag != 1) {
                navi.finishFlag = 1;
                actType = 0;
#ifndef VERSION_US
                SetBodyMoveRun(bp, 0);
#endif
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
#endif
        case 95:
            SetBodyMoveRun(bp, 0);
#ifdef VERSION_JP
            actTime = (rand() >> 3) % 4 * 45 + 100;
#else
            actTime = 100;
#endif
            actTypeOld = actType;
            actType = 96;
            actCnt = 0;
            break;
        case 96:
#ifdef VERSION_JP
            if (--actTime <= 0) {
                rand();
                actTime = (rand() >> 3) % 10 * 30 + 300;
                actTypeOld = actType;
                actType = 99;
                actCnt = 0;
            }
#else
            if (bp->actNum != 13 || --actTime <= 0) {
                if (distPl < 280.0f) {
                    actTypeOld = actType;
                    actCnt = 0;
#ifdef VERSION_US
                    if (inviteFlag && bp->CheckAction(1)) {
#else
                    if (inviteFlag && bp->CheckAction(1) && !pgRideFlag) {
#endif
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

#ifdef VERSION_US
                else if (inviteFlag) {
                    actTime = 0;
                    actTypeOld = actType;
                    actType = 3;
                    actCnt = 0;
                }
#else
                else if (inviteFlag && !pgRideFlag) {
                    actTime = 0;
                    actTypeOld = actType;
                    actType = 3;
                    actCnt = 0;
                }
#endif
                else {
                    actTime = 10;
                    actTypeOld = actType;
                    actType = 99;
                    followSW = 0;
                    actCnt = 0;
                }
            }
#endif
            break;
        case 97:
            if (ccCheckTarget(getPartyMenberChar(0)) == 0) {
                navi.finishFlag = 1;
                actType = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                SetBodyMoveRun(bp, 0);
#endif
            }

#ifdef VERSION_US
            else if (((ccSpcChar*)bodyPtr)->partyFlag != 1) {
                navi.finishFlag = 1;
                actType = 0;
            }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
            else if (((ccSpcChar*)bodyPtr)->partyFlag != 1) {
                navi.finishFlag = 1;
                actType = 0;
                SetBodyMoveRun(bp, 0);
            }
#endif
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
                int n = (rand() >> 3) % 6 + 5;

                if (bodyPtr->base->id == 1 && n == 7) {
                    actTime = 1;
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                else if (CharacterIDOf(bodyPtr) >= 18 && n == 7) {
                    actTime = 1;
                }
#endif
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

#ifndef VERSION_JP
            break;
        case 101:
            if (actTypeOld == 97 || --actTime <= 0) {
                actTime = 0;
                actType = actTypeOld;
                actCnt = 0;
            }
#endif
            break;
        }

        actCnt++;
        sceVu0CopyVector(tp, bodyPtr->pos);
#ifdef VERSION_JP
        if ((int)(tp[0] - posOld[0]) == 0 && (int)(tp[1] - posOld[1]) == 0) {
            noMoveCnt++;
        }
#else
        if (((ccSpcChar*)bodyPtr)->moveFlag && (int)(tp[0] - posOld[0]) == 0 && (int)(tp[1] - posOld[1]) == 0) {
            if (noMoveCnt < 0x7FFF) {
                noMoveCnt++;
            }
        }
#endif

        sceVu0CopyVector(posOld, bodyPtr->pos);
        break;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    case 6:
#else
    case 5:
#endif
        dt = DistanceToTarget(getPartyMenberChar(0));
        if (!followSW && dt < 150.0f) {
            followSW = 1;
        }

#ifdef VERSION_JP
        else if (followSW) {
            if (!(dt < 170.0f)) {
                if (((ccSpcChar*)bodyPtr)->CheckAction(2)) {
                    sceVu0CopyVector(mp, bodyPtr->dirc);
                    mp[2] = DEG2RAD(RAD2DEG(mp[2]) + 0x8000);
                    sceVu0CopyVector(bodyPtr->dirc, mp);
                    ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                    followSW = 0;
                }
            }
        }
#endif

        if (followSW) {
            LeavePlayer();
#ifndef VERSION_JP
            if (!(dt < 170.0f)) {
                if (((ccSpcChar*)bodyPtr)->CheckAction(2)) {
                    sceVu0CopyVector(mp, bodyPtr->dirc);
                    mp[2] = DEG2RAD(RAD2DEG(mp[2]) + 0x8000);
                    sceVu0CopyVector(bodyPtr->dirc, mp);
                    SetMoveRun(this, 0);
                    followSW = 0;
                }
            }
#endif
        }
        else if (!(dt <= 260.0f)) {
#ifdef VERSION_JP
            bp->targetChar = 0;
#else
            if (bp->CheckAction(0)) {
                bp->targetChar = 0;
            }
#endif

            targetPtr = 0;
            targetFlag = 0;
            ChangeMode(1, 0);
        }

#ifdef VERSION_JP
        else {
            Reconnoiter();
        }
#endif
        break;
    }

    return 0;
}

// Scripted remote command; remoteFlag set while running
int ccAI::ManualControl()
{
    ccSpcChar* sp;
    sceVu0FVECTOR dirc;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR tp;
    float dd;
#ifndef VERSION_JP
    int rflag;
#endif

    sp = (ccSpcChar*)bodyPtr;
    sceVu0CopyVector(dirc, sp->dirc);
    sceVu0CopyVector(pos, sp->pos);

    switch (remoteCmd) {
    case 0:

        sp->moveFlag = 0;
        sp->runFlag = 0;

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
#ifndef VERSION_JP
    case 2:
        if (remoteCmd == 2) {
            rflag = 0;
        }
        else {
            rflag = 1;
        }
#endif
        if (gPoint == -1) {
#ifdef VERSION_JP
            if ((dd = MoveP2P(pos, gPos)) < 50.0f) {
#else
            if ((dd = MoveP2P(pos, gPos, rflag)) < 50.0f) {
#endif
                sp->moveFlag = 0;
                sp->runFlag = 0;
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
#ifdef VERSION_JP
            dd = MoveP2P(pos, tp);
#else
            dd = MoveP2P(pos, tp, rflag);
#endif

            if (dd < 50.0f) {
                if (!navi.finishFlag) {
                    navi.landmark++;
                }

                if (navi.step <= navi.landmark) {
                    navi.finishFlag = 1;
                    lastMarker = navi.name;

                    sp->moveFlag = 0;
                    sp->runFlag = 0;
                    remoteCmd = 0;
                    remoteFlag = 1;
                    gDeg = RAD2DEG(dirc[2]);
                }
            }
        }
        break;
#ifdef VERSION_JP
    case 2:
#else
    case 3:
#endif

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
#ifdef VERSION_JP
    case 3:
#else
    case 4:
#endif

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
#ifdef VERSION_JP
    case 4:
#else
    case 5:
#endif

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
#ifdef VERSION_JP
    case 5:
#else
    case 6:
#endif

        if (sp->actNum != 14) {
            sp->actNum = 14;
            sp->actNumOld = -1;
        }
        SetTransparencyOf(sp, 0.0f);
        sp->cloak = 0.0f;
        remoteCmd = 0;
        remoteFlag = 0;
        break;
#ifdef VERSION_JP
    case 6:
#else
    case 7:
#endif

        if (sp->actNum == 14) {
            sp->actNum = 2;
            sp->actNumOld = -1;

#ifndef VERSION_JP
            if (sp->condition.dead == 0 || sp->condition.dead == 5) {
                sp->bodyHit.HitEnable();
            }
#endif
        }
        SetTransparencyOf(sp, 1.0f);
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
    ccSpcChar* sp;
    sceVu0FVECTOR dirc;

    sp = (ccSpcChar*)bodyPtr;
    sceVu0CopyVector(dirc, sp->dirc);

    gDeg = dd;
    dirc[2] = DEG2RAD(dd);
    sceVu0CopyVector(sp->dirc, dirc);
}

unsigned short fpAngleOffset[4] = { 0x0000, 0x5000, 0xB000, 0x8000 };
#ifndef VERSION_JP
float fpOkRange = 120.0f;
#endif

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

#ifdef VERSION_JP
    sceVu0CopyVector(posP, bodyPtr->posP);
    sceVu0CopyVector(dirc, bodyPtr->dirc);

    if (((ccSpcChar*)bodyPtr)->moveFlag) {
        sceVu0CopyVector(pp, getPartyMenberChar(0)->dirc);
        angle = RAD2DEG(pp[2]);

        dd = DEG2RAD(angle + fpAngleOffset[checkPartyMenberNum(bodyPtr->base->id)]);

        sceVu0UnitVector(tp);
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
#else
    ccSpcChar* bp;
    ccSpcChar* lp;
    lp = (ccSpcChar*)getPartyMenberChar(0);
    bp = (ccSpcChar*)bodyPtr;

    if (ccCheckTarget(lp) == 0) {
        bp->moveFlag = 0;
        bp->runFlag = 0;
        followSW = 0;
        goBackFlag = 0;
        return;
    }

    sceVu0CopyVector(posP, bp->posP);
    sceVu0CopyVector(dirc, bp->dirc);

    if (bp->moveFlag) {
        // Party slot, offset from the leader's facing

        sceVu0CopyVector(pp, lp->dirc);
        angle = RAD2DEG(pp[2]);

        dd = DEG2RAD(angle + fpAngleOffset[checkPartyMenberNum(bp->base->id)]);

        sceVu0UnitVector(tp);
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
#endif
    else {
        dist = distPl;
    }

    switch (game->area) {
    case 2:
        if (CheckFrontObstacle(dirc[2])) {
            sceVu0FVECTOR s;
            sceVu0FVECTOR g;
#ifdef VERSION_JP
            sceVu0CopyVector(s, bodyPtr->pos);

            sceVu0CopyVector(g, getPartyMenberChar(0)->pos);

            if (navi.PathFindingInDungeon(s, g)) {
                return;
            }

            if (((ccSpcChar*)bodyPtr)->moveFlag) {
                sceVu0CopyVector(pp, getPartyMenberChar(0)->dirc);
                dirc[2] = pp[2];
                sceVu0CopyVector(bodyPtr->dirc, dirc);
                ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                ((ccSpcChar*)bodyPtr)->runFlag = 0;
            }
#else
            int n;
            sceVu0CopyVector(s, bp->pos);

            sceVu0CopyVector(g, lp->pos);

            n = navi.PathFindingInDungeon(s, g);
            if (n > 0) {
                return;
            }

            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
#endif
            return;
        }
        break;
    case 1: {
        int n;
        sceVu0FVECTOR g;

#ifdef VERSION_JP
        sceVu0CopyVector(g, getPartyMenberChar(0)->pos);
#else
        sceVu0CopyVector(g, lp->pos);
#endif
        n = CheckFrontObstacleF(g);

        if (n > 0) {
            if (detourCnt <= 0) {
                dirc[2] = aiOpenDirc;

#ifdef VERSION_JP
                sceVu0CopyVector(bodyPtr->dirc, dirc);
#else
                sceVu0CopyVector(bp->dirc, dirc);
#endif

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

#ifdef VERSION_JP
        else if (n == 0) {
            detourCnt = 0;
        }
#else
        else if (n == 0 && detourCnt > 5) {
            detourCnt = 5;
        }
#endif
        break;
    }
    }

#ifdef VERSION_JP
    if (((ccSpcChar*)bodyPtr)->moveFlag) {
        if (dist < 70.0f) {
            goBackFlag = 0;

            if (((ccSpcChar*)getPartyMenberChar(0))->moveFlag == 1 && !((ccSpcChar*)getPartyMenberChar(0))->runFlag && dist > 20.0f) {
                ((ccSpcChar*)bodyPtr)->runFlag = 0;
            }
            else {
                sceVu0CopyVector(pp, getPartyMenberChar(0)->dirc);
                dirc[2] = pp[2];
                ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                ((ccSpcChar*)bodyPtr)->runFlag = 0;
            }
        }
        else {
            ((ccSpcChar*)bodyPtr)->moveFlag = 1;

            if (dist < 50.0f && ((ccSpcChar*)bodyPtr)->runFlag == 1) {
                ((ccSpcChar*)bodyPtr)->runFlag = 0;
            }
            else if (dist > 250.0f && !((ccSpcChar*)bodyPtr)->runFlag) {
                if (!((ccSpcChar*)getPartyMenberChar(0))->moveFlag || ((ccSpcChar*)getPartyMenberChar(0))->runFlag == 1) {
                    ((ccSpcChar*)bodyPtr)->runFlag = 1;
                }
            }
        }
    }
#else
    if (bp->moveFlag) {
        if (dist < 70.0f || distPl < fpOkRange) {
            goBackFlag = 0;

            if (lp->moveFlag == 1 && !lp->runFlag && dist > 20.0f) {
                bp->runFlag = 0;
            }
            else {
                sceVu0CopyVector(pp, lp->dirc);
                dirc[2] = pp[2];
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
        }
        else {
            bp->moveFlag = 1;

            if (dist < 50.0f && bp->runFlag == 1) {
                bp->runFlag = 0;
            }
            else if (dist > 250.0f && !bp->runFlag) {
                if (!lp->moveFlag || lp->runFlag == 1) {
                    bp->runFlag = 1;
                }
            }
        }
    }
#endif
    else if (dist > 280.0f) {
#ifdef VERSION_JP
        if (((ccSpcChar*)bodyPtr)->CheckAction(1)) {
            ((ccSpcChar*)bodyPtr)->moveFlag = 1;

            if (!((ccSpcChar*)getPartyMenberChar(0))->moveFlag || ((ccSpcChar*)getPartyMenberChar(0))->runFlag == 1) {
                ((ccSpcChar*)bodyPtr)->runFlag = 1;
            }

            if (dist > 350.0f) {
                ((ccSpcChar*)bodyPtr)->runFlag = 1;
            }
        }
#else
        if (bp->CheckAction(1)) {
            bp->moveFlag = 1;

            if (!lp->moveFlag || lp->runFlag == 1) {
                bp->runFlag = 1;
            }

            if (dist > 350.0f) {
                bp->runFlag = 1;
            }
        }
#endif
    }
    else {
        goBackFlag = 0;

#ifdef VERSION_JP
        ((ccSpcChar*)bodyPtr)->moveFlag = 0;
#else
        bp->moveFlag = 0;
#endif
    }

    if (detourCnt <= 0) {
#ifdef VERSION_JP
        sceVu0CopyVector(bodyPtr->dirc, dirc);
#else
        sceVu0CopyVector(bp->dirc, dirc);
#endif
    }
}

// Backs away to about 260 units
void ccAI::LeavePlayer()
{
    short angle;
    float dd;
    float dist;
    sceVu0FVECTOR tp;
    sceVu0FVECTOR pp;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR dirc;

#ifdef VERSION_JP
    sceVu0CopyVector(posP, bodyPtr->posP);
    sceVu0CopyVector(dirc, bodyPtr->dirc);

    sceVu0CopyVector(posP, bodyPtr->posP);
    sceVu0CopyVector(tp, getPartyMenberChar(0)->posP);
#else
    ccSpcChar* bp;
    ccSpcChar* lp;
    lp = (ccSpcChar*)getPartyMenberChar(0);
    bp = (ccSpcChar*)bodyPtr;

    if (ccCheckTarget(lp) == 0) {
        bp->moveFlag = 0;
        bp->runFlag = 0;
        followSW = 0;
        goBackFlag = 0;
        return;
    }

    sceVu0CopyVector(posP, bp->posP);
    sceVu0CopyVector(dirc, bp->dirc);

    sceVu0CopyVector(posP, bp->posP);
    sceVu0CopyVector(tp, lp->posP);
#endif
    sceVu0SubVector(pp, posP, tp);
    dd = atan2f(pp[1], pp[0]);
    angle = RAD2DEG(dd);
    dd = DEG2RAD(angle + 0x4000);
    dist = distPl;

#ifdef VERSION_JP
    if (((ccSpcChar*)bodyPtr)->moveFlag) {
        if (dist < 200.0f) {
            dirc[2] = dd;
        }
    }
#else
    if (bp->moveFlag) {
        if (dist < 200.0f) {
            dirc[2] = dd;
        }
    }
#endif
    else {
        dirc[2] = dd;
    }

    switch (game->area) {
    case 2:
        if (CheckFrontObstacle(dirc[2])) {
#ifdef VERSION_JP
            sceVu0CopyVector(posP, bodyPtr->pos);
            sceVu0CopyVector(tp, getPartyMenberChar(0)->pos);
#else
            sceVu0CopyVector(posP, bp->pos);
            sceVu0CopyVector(tp, lp->pos);
#endif
            sceVu0SubVector(pp, posP, tp);
            sceVu0Normalize(pp, pp);
            sceVu0ScaleVector(pp, pp, 280.0f);

            if (navi.PathFindingInDungeon(posP, pp)) {
                return;
            }

#ifdef VERSION_JP
            if (((ccSpcChar*)bodyPtr)->moveFlag) {
                ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                ((ccSpcChar*)bodyPtr)->runFlag = 0;
            }
#else
            if (bp->moveFlag) {
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
#endif
            return;
        }
    default:

#ifdef VERSION_JP
        if (((ccSpcChar*)bodyPtr)->moveFlag) {
            if (dist > 260.0f) {
                goBackFlag = 0;

                dirc[2] = DEG2RAD(RAD2DEG(dirc[2]) + 0x7FFF + 1);
                sceVu0CopyVector(bodyPtr->dirc, dirc);
                ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                ((ccSpcChar*)bodyPtr)->runFlag = 0;
            }
        }
#else
        if (bp->moveFlag) {
            if (dist > 260.0f) {
                goBackFlag = 0;

                dirc[2] = DEG2RAD(RAD2DEG(dirc[2]) + 0x7FFF + 1);
                sceVu0CopyVector(bp->dirc, dirc);
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
        }
#endif
        else if (dist < 150.0f) {
#ifdef VERSION_JP
            if (((ccSpcChar*)bodyPtr)->CheckAction(1)) {
                ((ccSpcChar*)bodyPtr)->moveFlag = 1;
            }
#else
            if (bp->CheckAction(1)) {
                bp->moveFlag = 1;
            }
#endif
        }

#ifdef VERSION_JP
        if (((ccSpcChar*)bodyPtr)->moveFlag) {
            sceVu0CopyVector(bodyPtr->dirc, dirc);
        }
#else
        if (bp->moveFlag) {
            sceVu0CopyVector(bp->dirc, dirc);
        }
#endif
        break;
    }
}

// Detours: path finding in dungeons, open direction on fields
void ccAI::FollowTarget(ccChar* target)
{
    short ds;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccSpcChar* bp;
#endif
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR dirc;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    bp = (ccSpcChar*)bodyPtr;
#endif

    if (ccCheckTarget(target) != 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        sceVu0CopyVector(posP, bp->posP);
        sceVu0CopyVector(dirc, bp->dirc);
#else
        sceVu0CopyVector(posP, bodyPtr->posP);
        sceVu0CopyVector(dirc, bodyPtr->dirc);
#endif

        sceVu0CopyVector(tp, target->pos);
        ccTransPosW2P(tp, tp);
        sceVu0SubVector(ap, tp, posP);
        ds = RAD2DEG(atan2f(ap[1], ap[0]));
        ds += 0x4000;
        dircTg = DEG2RAD(ds);

        ap[2] = 0.0f;

#if defined(VERSION_KR) || defined(VERSION_PAL)
        distTg = (int)(sqrtf(sceVu0InnerProduct(ap, ap)) - bp->GetBaseParam()->width - target->GetBaseParam()->width);

        if (bp->CheckAction(2)) {
            dirc[2] = dircTg;
        }
#else
        distTg = (int)(sqrtf(sceVu0InnerProduct(ap, ap)) - bodyPtr->GetBaseParam()->width - target->GetBaseParam()->width);

        if (((ccSpcChar*)bodyPtr)->CheckAction(2) && distTg > param->noTurnRange) {
            dirc[2] = dircTg;
        }
#endif

        switch (game->area) {
        case 2:
            if (CheckFrontObstacle(dirc[2])) {
                sceVu0FVECTOR s;
                sceVu0FVECTOR g;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                sceVu0CopyVector(s, bp->pos);
#else
                sceVu0CopyVector(s, bodyPtr->pos);
#endif
                sceVu0CopyVector(g, target->pos);

                if (navi.PathFindingInDungeon(s, g)) {
                    return;
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (bp->moveFlag) {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                }
#else
                if (((ccSpcChar*)bodyPtr)->moveFlag) {
                    ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                    ((ccSpcChar*)bodyPtr)->runFlag = 0;
                }
#endif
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
                    sceVu0CopyVector(bp->dirc, dirc);
#else
                    sceVu0CopyVector(bodyPtr->dirc, dirc);
#endif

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

#ifdef VERSION_JP
            else if (n == 0) {
                detourCnt = 0;
            }
#else
            else if (n == 0 && detourCnt > 5) {
                detourCnt = 5;
            }
#endif
            break;
        }
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (bp->skillID <= 1) {
            if (detourCnt <= 0) {
                sceVu0CopyVector(bp->dirc, dirc);
            }
        }
#else
        if (bodyPtr->skillID <= 1) {
            if (detourCnt <= 0) {
                sceVu0CopyVector(bodyPtr->dirc, dirc);
            }
        }
#endif

        if (mode == 2) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (bp->moveFlag) {
                if (distTg < param->stopRange) {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;

                    return;
                }
                if (DistanceToTarget(getPartyMenberChar(0)) >= param->territory) {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                    return;
                }
                bp->runFlag = 1;

                return;
            }
            if (bp->CheckAction(1) && (distTg > param->stopRange || DistanceToTarget(getPartyMenberChar(0)) < param->territory)) {
                bp->moveFlag = 1;

                bp->runFlag = 1;
            }
#else
            if (((ccSpcChar*)bodyPtr)->moveFlag) {
                if (distTg < param->stopRange) {
                    ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                    ((ccSpcChar*)bodyPtr)->runFlag = 0;

                    return;
                }
                if (DistanceToTarget(getPartyMenberChar(0)) >= param->territory) {
                    ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                    ((ccSpcChar*)bodyPtr)->runFlag = 0;
                    return;
                }

#ifdef VERSION_US
                ((ccSpcChar*)bodyPtr)->runFlag = 1;
#endif

                return;
            }
            if (((ccSpcChar*)bodyPtr)->CheckAction(1) && (distTg > param->stopRange || DistanceToTarget(getPartyMenberChar(0)) < param->territory)) {
                ((ccSpcChar*)bodyPtr)->moveFlag = 1;

                ((ccSpcChar*)bodyPtr)->runFlag = 1;
            }
#endif
        }
        else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (bp->moveFlag) {
                if (distTg < param->stopRange) {
                    bp->moveFlag = 0;
                    bp->runFlag = 0;
                    return;
                }
                bp->runFlag = 1;

                return;
            }

            if (bp->CheckAction(1) && distTg > param->attackRange) {
                bp->moveFlag = 1;

                bp->runFlag = 1;
            }
#else
            if (((ccSpcChar*)bodyPtr)->moveFlag) {
                if (distTg < param->stopRange) {
                    ((ccSpcChar*)bodyPtr)->moveFlag = 0;
                    ((ccSpcChar*)bodyPtr)->runFlag = 0;
                    return;
                }

#ifdef VERSION_US
                ((ccSpcChar*)bodyPtr)->runFlag = 1;
#endif

                return;
            }

            if (((ccSpcChar*)bodyPtr)->CheckAction(1) && distTg > param->attackRange) {
                ((ccSpcChar*)bodyPtr)->moveFlag = 1;

                ((ccSpcChar*)bodyPtr)->runFlag = 1;
            }
#endif
        }
    }
}

#ifndef VERSION_JP
void ccAI::FollowTargetTown(ccChar* target)
{
    short ds;
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR dirc;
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
                ((ccSpcChar*)bodyPtr)->moveFlag = 0;

                ((ccSpcChar*)bodyPtr)->runFlag = 0;
            }
        }

        else if (((ccSpcChar*)bodyPtr)->CheckAction(1) && distTg > 180.0f) {
            ((ccSpcChar*)bodyPtr)->moveFlag = 1;

            ((ccSpcChar*)bodyPtr)->runFlag = 1;
        }
    }
}
#endif

void ccAI::FollowBeacon()
{
    ccSpcChar* bp;
    sceVu0FVECTOR mp;
    sceVu0FVECTOR tp;
    float dd;
    ccDummyPosChunk* dp;

    bp = (ccSpcChar*)bodyPtr;
    sceVu0CopyVector(mp, bp->pos);

    navi.GetDestination(tp);
#ifdef VERSION_JP
    dd = MoveP2P(mp, tp);
#else
    dd = MoveP2P(mp, tp, 1);
#endif

    if (dd < 150.0f) {
        if (!navi.finishFlag) {
            navi.landmark++;
        }

        if (navi.step <= navi.landmark) {
            navi.finishFlag = 1;
            lastMarker = navi.name;

            if (navi.GetName()) {
                dp = NaviPoint(naviPointNameTable[navi.GetName()]);
                SetTargetPosDirc(dp->pos);
            }

            bp->moveFlag = 0;
            bp->runFlag = 0;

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
    short ds;
    sceVu0FVECTOR ap;
    sceVu0FVECTOR tp;
    sceVu0FVECTOR posP;
    sceVu0FVECTOR dirc;
    if (ccCheckTarget(target) != 0) {
#ifdef VERSION_JP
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
#else
        if (target->condition.dead != 1) {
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
#endif
    }
}

#ifdef VERSION_JP
float ccAI::TownNavigator(float* goal, float* start, int dest)
{
    ccNaviGetLandmarkPos(goal, ccNaviSearchLandmark(dest));
    navi.RouteSearchByMap(start, goal);
    return 1.0f;
}

float ccAI::TownNavigatorPoint(float* goal, float* start, int n)
{
    ccNaviGetLandmarkPos(goal, n);
    navi.RouteSearchByMap(start, goal);
    return 1.0f;
}

float ccAI::TownNavigatorPos(float* start, float* goal)
{
    navi.RouteSearchByMap(start, goal);
    return 1.0f;
}
#else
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
#endif

// Returns remaining distance less body radius
#ifdef VERSION_JP
float ccAI::MoveP2P(float* p1, float* p2)
#else
float ccAI::MoveP2P(float* p1, float* p2, int runFlag)
#endif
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

#ifdef VERSION_JP
    distP = (int)(sqrtf(sceVu0InnerProduct(ap, ap)) - 25.0f);

    if (((ccSpcChar*)bodyPtr)->CheckAction(2) && distP > param->noTurnRange) {
        deg[2] = dircP;
    }
#else
    distP = (int)(sqrtf(sceVu0InnerProduct(ap, ap)) - ((ccSpcChar*)bodyPtr)->bodyHit.radius);

    if (((ccSpcChar*)bodyPtr)->CheckAction(2) && distP >= ((ccSpcParam*)bodyPtr->personality)->velocity) {
        deg[2] = dircP;
    }
#endif

    if (!((ccSpcChar*)bodyPtr)->moveFlag) {
#ifdef VERSION_JP
        if (((ccSpcChar*)bodyPtr)->CheckAction(1) && distP > 25.0f) {
            ((ccSpcChar*)bodyPtr)->moveFlag = 1;

            ((ccSpcChar*)bodyPtr)->runFlag = 1;
        }
#else
        if (((ccSpcChar*)bodyPtr)->CheckAction(1) && distP > ((ccSpcParam*)bodyPtr->personality)->velocity) {
            ((ccSpcChar*)bodyPtr)->moveFlag = 1;

            ((ccSpcChar*)bodyPtr)->runFlag = runFlag != 0;
        }
#endif
    }

#ifndef VERSION_JP
    else if (runFlag) {
        ((ccSpcChar*)bodyPtr)->runFlag = runFlag != 0;
    }
#endif

    sceVu0CopyVector(bodyPtr->dirc, deg);

    return distP;
}

// Gap between body cylinders; 100000 if invalid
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
#ifdef VERSION_JP
    sceVu0CopyVector(tp, targetPtr->posP);
#else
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
#endif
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

#if defined(VERSION_US) || defined(VERSION_JP)
    targetPtr = target;
#endif
    talkFlag = 1;

    sceVu0CopyVector(ap, bodyPtr->posP);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    sceVu0CopyVector(tp, target->posP);
#else
    sceVu0CopyVector(tp, targetPtr->posP);
#endif
    sceVu0SubVector(ap, tp, ap);
    gDeg = RAD2DEG(atan2f(ap[0], -ap[1]));

    ((ccSpcChar*)bodyPtr)->moveFlag = 0;
    ((ccSpcChar*)bodyPtr)->runFlag = 0;
}

void ccAI::ManualMode()
{
    sceVu0FVECTOR dirc;

    manualSW = 1;

    sceVu0CopyVector(dirc, bodyPtr->dirc);
    gDeg = RAD2DEG(dirc[2]);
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

#ifdef VERSION_JP
    else if (cmd == 4) {
        if (((ccSpcChar*)bodyPtr)->partyFlag == 0) {
            ((ccSpcChar*)bodyPtr)->partyFlag = -2;
        }
    }
#else
    else if (cmd == 5) {
        if (((ccSpcChar*)bodyPtr)->partyFlag == 0) {
            ((ccSpcChar*)bodyPtr)->partyFlag = -2;
        }
    }
#endif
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

void ccAI::RequestChatCmd(int cmd, ccChar* tp, int skillID)
{
#ifndef VERSION_JP
    ccCondition* cp;

    cp = bodyPtr->GetCondition();

    if (bodyPtr->condition.paralysis || cp->sleep || cp->confusion || cp->charm) {
        ChatMessageConditionMinus();

        return;
    }
#endif

#if defined(VERSION_KR) || defined(VERSION_PAL)
    switch (cmd) {
    case 7:

        strategyCMD = 0;
    case 1:
        if (strategyCMD == 6) {
            ChangeStrategyCMD(3);
        }
        ChangeStrategy(0);
        skillMask = 0;
        break;
    case 8:

        strategyCMD = 1;
    case 2:
        if (strategyCMD == 6) {
            ChangeStrategyCMD(3);
        }
        ChangeStrategy(1);
        skillMask = 0;
        break;
    case 9:

        strategyCMD = 2;
    case 3:
        if (strategyCMD == 6) {
            ChangeStrategyCMD(3);
        }
        ChangeStrategy(2);
        skillMask = 0;
        break;
    case 10:

        strategyCMD = 3;
    case 4:
        if (strategyCMD == 6) {
            ChangeStrategyCMD(3);
        }
        ChangeStrategy(3);
        skillMask = 4;
        selfFlag = 1;
        break;
    case 0: {
        int sc = strategyCMD;
        if (sc == 1 || sc == 4) {
            ChangeStrategy(sc);
        }
        else {
            ChangeStrategyCMD(0);
        }
    }

        skillMask = 3;
        break;
    case 13: {
        int sc = strategyCMD;
        if (sc == 1 || sc == 4) {
            ChangeStrategy(sc);
        }
        else {
            ChangeStrategyCMD(0);
        }
    }

        skillMask = 1;
        break;
    case 14:

        if (strategyCMD == 2 || strategyCMD == 0) {
            if (strategy == 3) {
                goto toStrategy6;
            }
            ChangeStrategyCMD(0);
        }
        else if (strategyCMD == 3 || strategy == 3) {
        toStrategy6:
            ChangeStrategyCMD(6);
        }

        skillMask = 2;
        break;
    case 15:
        if (strategyCMD == 6) {
            ChangeStrategyCMD(3);
        }
        skillMask = 0;
        break;
    case 16:
        if (strategyCMD == 6) {
            ChangeStrategyCMD(3);
        }
        skillMask = 4;
        selfFlag = 0;
        break;
    case 17:
        if (strategyCMD == 6) {
            ChangeStrategyCMD(3);
        }
        skillMask = 8;
        break;
    case 18:
        if (strategyCMD == 6) {
            ChangeStrategyCMD(3);
        }
        skillMask = 16;
        selfFlag = 0;
        break;
    case 11:
        if (strategyCMD == 6) {
            ChangeStrategyCMD(3);
        }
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
#else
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
#endif
    chatCmdNew = cmd;
    chatCmdSkill = skillID;
    targetPtrCCmd = tp;
    chatCmdFlag = 6;
}

// Refuses with a line; acknowledge-only commands just close
int ccAI::ChatCommandFulfilCheck()
{
    int n;
    ccCondition* cp;
    int i;

    if ((cp = bodyPtr->GetCondition())->dead) {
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
#ifdef VERSION_JP
            if (!CheckSkillList2(1, 0xE0)) {
                ChatMessageCanNot();
                goto deny;
            }
#else
            if (!CheckSkillList2(1, 0xE0) && !SearchItemListByMagicAttack()) {
                ChatMessageCanNot();
                goto deny;
            }
#endif
        }

        if (chatCmdNew == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (!CheckSkillList2(0, 0xE0) && !CheckSkillList2(1, 0xE0) && !SearchItemListByMagicAttack()) {
                ChatMessageCanNot();
                goto deny;
            }
#else
            if (!CheckSkillList2(0, 0xE0) && !CheckSkillList2(1, 0xE0)) {
                ChatMessageCanNot();
                goto deny;
            }
#endif
        }

        firstTime = 1;
    }
    else if (chatCmdNew == 16) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        i = CheckHealParty(100.0f);
#else
        i = CheckHealParty(1);
#endif

        if (i == -2) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (game->inBattle != 1) {
                ChatMessageAccept();
                goto cancel;
            }
#else
            ChatMessageAccept();
            goto cancel;
#endif
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        else if (i == -1) {
            ChatMessageOOM();
            goto deny;
        }
        else if (i == 0) {
            ChatMessageCanNot();
            goto deny;
        }
#else
        if (i == -1) {
            ChatMessageOOM();
            goto deny;
        }
        if (i == 0) {
            ChatMessageCanNot();
            goto deny;
        }
#endif

        firstTime = 1;
    }
    else if (chatCmdNew == 18) {
        if (!CheckBuffSkillListNum() && !SearchItemListByBuff()) {
            ChatMessageCanNot();
            goto deny;
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (CheckBuff() == -1 && !ccAISysMsgSearchDelayBuff(sysMsg.id)) {
            ChatMessageOutOfBuff();
            goto cancel;
        }
#endif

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (CheckDeBuff() == -1 && !ccAISysMsgSearchDelayDebuff(sysMsg.id)) {
            ChatMessageOutOfDebuff();
            goto cancel;
        }
#endif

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

#ifndef VERSION_JP
        if (((ccSpcChar*)bodyPtr)->CheckAction(0) != 1 || bodyPtr->skillID) {
            ChatMessageEquipNOT(1);
            goto cancel;
        }
#endif
    }
ok:

    return 1;
deny:

#ifdef VERSION_JP
    skillMask = 0;
#elif defined(VERSION_US)
    if (strategyCMD == 3) {
        skillMask = 4;
        selfFlag = 1;
    }
    else {
        skillMask = 0;
    }
#else
    if (strategyCMD == 6) {
        ChangeStrategyCMD(3);
        skillMask = 4;
        selfFlag = 1;
    }
    else {
        skillMask = 0;
    }
#endif

    chatCmd = -1;
    chatCmdFlag = -1;
    return 0;
cancel:

#ifndef VERSION_JP
    if (strategy == 3) {
        skillMask = 4;
        selfFlag = 1;
    }
    else {
        skillMask = 0;
    }
#endif

    chatCmd = -1;
    chatCmdFlag = 0;
    return 0;
}

// State machine; restores party strategy after battle
void ccAI::ChatCommand()
{
#if defined(VERSION_US) || defined(VERSION_JP)
    ccCondition* cp;
#endif

    if (!((ccSpcChar*)bodyPtr)->SpcListNum) {
        if (strategy != 0) {
            strategy = 0;
        }
    }

    if (chatCmdFlag == 2) {
        if (((ccSpcChar*)bodyPtr)->CheckAction(0)) {
            chatCmdFlag = 1;
        }
    }
    else if (chatCmdFlag == -2) {
        if (!goBackFlag || distPl <= 1750.0f) {
            goBackFlag = 0;

#if defined(VERSION_US) || defined(VERSION_JP)
            if (chatCmd == chatCmdNew) {
                // Repeating a command only needs an able body

                if ((cp = bodyPtr->GetCondition())->dead) {
                    if (!((rand() >> 3) & 3)) {
                        ChatMessageGhost();
                    }
                }

                else if (cp->paralysis || cp->sleep || cp->confusion || cp->charm) {
                    ChatMessageConditionMinus();
                }
                else {
#ifdef VERSION_US
                    firstTime = 1;
#endif

                    goto accept;
                }

                chatCmd = -1;
                chatCmdFlag = -1;
            }
#endif

            if (ChatCommandFulfilCheck()) {
#if defined(VERSION_US) || defined(VERSION_JP)
            accept:
#endif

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
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    targetPtrAssign = targetPtrCCmd;
#endif

                    if (((ccSpcParam*)bodyPtr->personality)->job == 5) {
                        skillMask = 2;
                    }
                    break;
                }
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
#ifdef VERSION_JP
            if (chatCmdSkill == bodyPtr->GetSkillID()) {
                goto clear;
            }
#else
            if (chatCmdSkill == bodyPtr->GetSkillID() && bodyPtr->targetChar == targetPtrCCmd) {
                goto clear;
            }
#endif

            if (bodyPtr->GetCondition()->confusion || bodyPtr->GetCondition()->charm) {
                goto clear;
            }
            break;
        }
        case 3:
        case 9:
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (game->GetArea() == 0) {
                if (chatCmdTime >= 900) {
                    goto clear;
                }
            }
#else
            if (game->area == 0) {
                if (chatCmdTime > 899) {
                    goto clear;
                }
            }
#endif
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
#ifndef VERSION_JP
        if (strategy == 3) {
            skillMask = 0;
            selfFlag = 0;
        }
#endif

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

#ifndef VERSION_JP
    else if (spcBattleCondition == 1) {
        if (strategy == 3) {
            skillMask = 4;
            selfFlag = 1;
        }
    }
#endif

    if (spcBattleCondition == 5) {
        if (battleFlag) {
            ChatMessageVictory();
            battleFlag = 0;
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        damageMax = 0;
        damageMax2 = 0;
#endif
    }
}

#ifdef VERSION_JP
int ccAI::ChatCommandHealPlz()
{
    int c;
    int i;
    int r;
    int nm;
    int nm2;
    int n;
    int iid;
    int pt;
    int result;
    ccChar* p;
    ccChar* cp;
    ccChar* tp;
    ccCondition* cd;

    result = 0;
    if (!(skillMask & 4)) {
        return result;
    }

    cd = bodyPtr->GetCondition();
    if (bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead) {
        return 0;
    }
    if (bodyPtr->skillID > 1) {
        return result;
    }

    if (!selfFlag) {
        for (i = 0; i < getPartyMenberNum(); i++) {
            if (getPartyMenberID(i) == CharacterIDOf(bodyPtr)) {
                continue;
            }

            tp = getPartyMenberChar(i);
            if (!tp || !tp->condition.dead) {
                continue;
            }

            nm = ((ccSpcChar*)tp)->CheckSysMsgID() | 0x50000;
            nm2 = ((ccSpcChar*)tp)->CheckSysMsgID() | 0xB0000;
            if (ccAISysMsgSearchHistory(nm, 90) || ccAISysMsgSearchDelay(nm) || ccAISysMsgSearchHistory(nm2, 180) || ccAISysMsgSearchDelay(nm2)) {
                continue;
            }

            if (CheckSkillList(180) && ccSkillCostCheck(bodyPtr, 180)) {
                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                ccAISysMsgSend(nm, -1, n, n, 0, 30);
                ChatMessageResurrectStart();
                if (firstTime) {
                    firstTime = 0;
                }
                goto done;
            }

            iid = SearchItemListBySkill(180);
            if (iid != -1) {
                if (!game->inBattle) {
                    p = checkSkillOtherSPC(bodyPtr, 180);
                    if (p && ((rand() >> 3) & 1)) {
                        if (checkSkillOtherSPCFlag) {
                            nm = nm2;
                        }
                        ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), ((ccSpcChar*)p)->CheckSysMsgID(), 0, 60, iid, 0);
                        break;
                    }
                }

                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                ccAISysMsgSendP(nm2, -1, n, n, 0, 60, iid, 0);
                ChatMessageResurrectStart();
                if (firstTime) {
                    firstTime = 0;
                }
                goto done;
            }
        }
    }

    if (CheckNeedHealing(bodyPtr, chatCmdFlag == 2 ? 1 : 0)) {
        nm = ((ccSpcChar*)bodyPtr)->CheckSysMsgID() | 0x20000;
        nm2 = ((ccSpcChar*)bodyPtr)->CheckSysMsgID() | 0x80000;
        if (!ccAISysMsgSearchHistory(nm, 90) && !ccAISysMsgSearchDelay(nm) && !ccAISysMsgSearchHistory(nm2, 180) && !ccAISysMsgSearchDelay(nm2)) {
            if (CheckHealHpSkill()) {
                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                ccAISysMsgSend(nm, -1, n, n, 0, 30);
                if (firstTime) {
                    firstTime = 0;
                }
                goto done;
            }

            iid = SearchItemListByHeal(bodyPtr->GetMaxHP() - bodyPtr->GetHP());
            if (iid != -1) {
                if (!game->inBattle) {
                    p = checkHealSkillOtherSPC(bodyPtr);
                    if (p && ((rand() >> 3) & 1)) {
                        if (checkHealSkillOtherSPCFlag) {
                            nm = nm2;
                        }
                        ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), ((ccSpcChar*)p)->CheckSysMsgID(), 0, 60, iid, 0);
                        goto healParty;
                    }
                }

                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                ccAISysMsgSendP(nm2, -1, n, n, 0, 60, iid, 0);
                if (firstTime) {
                    firstTime = 0;
                }
                goto done;
            }
        }
    }

healParty:
    if (!selfFlag) {
        pt = 9999;
        tp = 0;
        for (i = 0; i < getPartyMenberNum(); i++) {
            if (getPartyMenberID(i) == CharacterIDOf(bodyPtr)) {
                continue;
            }

            cp = getPartyMenberChar(i);
            if (!cp || cp->condition.dead || !CheckNeedHealing(cp, chatCmdFlag == 2 ? 1 : 0)) {
                continue;
            }
            nm = ((ccSpcChar*)cp)->CheckSysMsgID() | 0x20000;
            nm2 = ((ccSpcChar*)cp)->CheckSysMsgID() | 0x80000;
            if (!ccAISysMsgSearchHistory(nm, 90) && !ccAISysMsgSearchDelay(nm) && !ccAISysMsgSearchHistory(nm2, 180) && !ccAISysMsgSearchDelay(nm2)) {
                if (pt >= cp->GetHP()) {
                    pt = cp->GetHP();
                    tp = cp;
                }
            }
        }

        if (tp) {
            if (CheckHealHpSkill()) {
                nm = ((ccSpcChar*)tp)->CheckSysMsgID() | 0x20000;
                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                ccAISysMsgSend(nm, -1, n, n, 0, 30);
                ChatMessageHealStart();
                if (firstTime) {
                    firstTime = 0;
                }
                goto done;
            }

            iid = SearchItemListByHeal(tp->GetMaxHP() - tp->GetHP());
            if (iid != -1) {
                if (!game->inBattle) {
                    p = checkHealSkillOtherSPC(bodyPtr);
                    if (p && ((rand() >> 3) & 1)) {
                        if (checkHealSkillOtherSPCFlag) {
                            nm = ((ccSpcChar*)tp)->CheckSysMsgID() | 0x80000;
                        }
                        else {
                            nm = ((ccSpcChar*)tp)->CheckSysMsgID() | 0x20000;
                        }
                        ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), ((ccSpcChar*)p)->CheckSysMsgID(), 0, 60, iid, 0);
                        goto cure;
                    }
                }

                nm2 = ((ccSpcChar*)tp)->CheckSysMsgID() | 0x80000;
                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                ccAISysMsgSendP(nm2, -1, n, n, 0, 60, iid, 0);
                ChatMessageHealStart();
                if (firstTime) {
                    firstTime = 0;
                }
                goto done;
            }
        }
    }

cure:
    c = CheckConditionMinus(0, -3);
    if (c) {
        r = ccSkillRecoveryCheck(c);
        if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
            nm = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
            if (r == 178) {
                nm |= 0x30000;
            }
            else if (r == 179) {
                nm |= 0x40000;
            }
            else {
                nm |= 0x10000;
            }
            if (!ccAISysMsgSearchHistory(nm, 90) && !ccAISysMsgSearchDelay(nm)) {
                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                ccAISysMsgSend(nm, -1, n, n, 0, 30);
                if (firstTime) {
                    firstTime = 0;
                }
                goto done;
            }
        }

        iid = SearchItemListBySkill(r);
        if (iid > 0) {
            nm = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
            if (r == 178) {
                nm |= 0x90000;
            }
            else if (r == 179) {
                nm |= 0xA0000;
            }
            else {
                nm |= 0x10000;
            }
            if (!ccAISysMsgSearchHistory(nm, 90) && !ccAISysMsgSearchDelay(nm)) {
                if (!game->inBattle) {
                    p = checkSkillOtherSPC(bodyPtr, r);
                    if (p && ((rand() >> 3) & 1)) {
                        nm = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                        if (checkSkillOtherSPCFlag) {
                            if (r == 178) {
                                nm |= 0x90000;
                            }
                            else if (r == 179) {
                                nm |= 0xA0000;
                            }
                            else {
                                nm |= 0x10000;
                            }
                        }
                        else {
                            if (r == 178) {
                                nm |= 0x30000;
                            }
                            else if (r == 179) {
                                nm |= 0x40000;
                            }
                            else {
                                nm |= 0x10000;
                            }
                        }
                        ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), ((ccSpcChar*)p)->CheckSysMsgID(), 0, 60, iid, 0);
                        goto cureParty;
                    }
                }
                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                ccAISysMsgSendP(nm, -1, n, n, 0, 60, iid, 0);
                if (firstTime) {
                    firstTime = 0;
                }
                goto done;
            }
        }
    }

cureParty:
    if (!selfFlag) {
        for (i = 0; i < getPartyMenberNum(); i++) {
            if (getPartyMenberID(i) == CharacterIDOf(bodyPtr)) {
                continue;
            }

            tp = getPartyMenberChar(i);
            if (!tp || tp->condition.dead) {
                continue;
            }
            c = CheckConditionMinus(tp, -3);
            if (!c) {
                continue;
            }

            r = ccSkillRecoveryCheck(c);
            if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
                nm = ((ccSpcChar*)tp)->CheckSysMsgID();
                if (r == 178) {
                    nm |= 0x30000;
                }
                else if (r == 179) {
                    nm |= 0x40000;
                }
                else {
                    nm |= 0x10000;
                }
                if (!ccAISysMsgSearchHistory(nm, 90) && !ccAISysMsgSearchDelay(nm)) {
                    n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                    ccAISysMsgSend(nm, -1, n, n, 0, 30);
                    ChatMessageCureStart();
                    if (firstTime) {
                        firstTime = 0;
                    }
                    goto done;
                }
            }
            else {
                iid = SearchItemListBySkill(r);
                if (iid > 0) {
                    nm = ((ccSpcChar*)tp)->CheckSysMsgID();
                    if (r == 178) {
                        nm |= 0x90000;
                    }
                    else if (r == 179) {
                        nm |= 0xA0000;
                    }
                    else {
                        nm |= 0x10000;
                    }
                    if (!ccAISysMsgSearchHistory(nm, 90) && !ccAISysMsgSearchDelay(nm)) {
                        if (!game->inBattle) {
                            p = checkSkillOtherSPC(bodyPtr, r);
                            if (p && ((rand() >> 3) & 1)) {
                                nm = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                                if (checkSkillOtherSPCFlag) {
                                    if (r == 178) {
                                        nm |= 0x90000;
                                    }
                                    else if (r == 179) {
                                        nm |= 0xA0000;
                                    }
                                    else {
                                        nm |= 0x10000;
                                    }
                                }
                                else {
                                    if (r == 178) {
                                        nm |= 0x30000;
                                    }
                                    else if (r == 179) {
                                        nm |= 0x40000;
                                    }
                                    else {
                                        nm |= 0x10000;
                                    }
                                }
                                ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), ((ccSpcChar*)p)->CheckSysMsgID(), 0, 60, iid, 0);
                                goto done;
                            }
                        }
                        n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                        ccAISysMsgSendP(nm, -1, n, n, 0, 60, iid, 0);
                        ChatMessageCureStart();
                        if (firstTime) {
                            firstTime = 0;
                        }
                        goto done;
                    }
                }
            }
        }
    }

done:
    if (game->inBattle != 1) {
        skillMask = 0;
        chatCmd = -1;
        chatCmdFlag = 0;
    }
    if (firstTime) {
        firstTime = 0;
    }
    return result;
}
#else
// Returns 1 if it acts itself; sid 0 means any curable
int ccAI::CureSPC(ccChar* target, int sid)
{
    int c;
    int r;
    int nm;
    int nm2;
    int iid;
    ccSpcChar* tp;
    ccSpcChar* op;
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
        if (!selfFlag) {
            if (game->inBattle != 1) {
                op = (ccSpcChar*)CheckSkillOtherSPC(r);
                if (op) {
                    if (checkSkillOtherSPCFlag == -1 && ((rand() >> 3) & 1)) {
                        nm2 = tp->CheckSysMsgID();
                        if (r == 178) {
                            nm2 |= 0x90000;
                        }
                        else if (r == 179) {
                            nm2 |= 0xA0000;
                        }

#ifdef VERSION_US
                        ccAISysMsgSend(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30);
#else
                        ccAISysMsgSend(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, GetFirstTime() ? 30 : 1);
#endif
                        return 0;
                    }
                }
            }
        }

#ifdef VERSION_US
        SysMsgFromMeToMe(nm, tp, 30, 0, 0);
#else
        SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, 0, 0);
#endif

        if (firstTime) {
            firstTime = 0;
        }

        return 1;
    }

    iid = SearchItemListBySkill(r);
    if (iid == -1) {
        return 0;
    }

    if (!selfFlag) {
        if (game->inBattle != 1) {
            op = (ccSpcChar*)CheckSkillOtherSPC(r);
            if (op) {
                if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                    nm2 = tp->CheckSysMsgID();
                    if (checkSkillOtherSPCFlag != -1) {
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

#ifdef VERSION_US
                    ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, checkSkillOtherSPCFlag, 0);
#else
                    ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, GetFirstTime() ? 30 : 1, checkSkillOtherSPCFlag, 0);
#endif
                    return 0;
                }
            }
        }
    }

    if (r == 178) {
        nm = 0x90000;
    }
    else if (r == 179) {
        nm = 0xA0000;
    }

#ifdef VERSION_US
    SysMsgFromMeToMe(nm, tp, 30, iid, 0);
#else
    SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, iid, 0);
#endif

    if (firstTime) {
        firstTime = 0;
    }

    return 1;
}

// Any curable condition when sid is 0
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
    if (selfFlag) {
        return 0;
    }

    for (i = 0; i < 3; i++) {
        if (getPartyMenberID(i) != CharacterIDOf(bodyPtr)) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp) {
                if (tp->partyFlag > 0) {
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
#ifdef VERSION_US
                                SysMsgFromMeToMe(nm, tp, 30, 0, 0);
#else
                                SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, 0, 0);
#endif

                                if (firstTime) {
                                    firstTime = 0;
                                }

                                return 1;
                            }

                            iid = SearchItemListBySkill(r);

                            if (iid != -1) {
                                if (!selfFlag) {
                                    if (game->inBattle != 1) {
                                        op = (ccSpcChar*)CheckSkillOtherSPC(r);
                                        if (op) {
                                            if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                                nm2 = tp->CheckSysMsgID();
                                                if (checkSkillOtherSPCFlag != -1) {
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

#ifdef VERSION_US
                                                ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, checkSkillOtherSPCFlag, 0);
#else
                                                ccAISysMsgSendP(
                                                    nm2,
                                                    -1,
                                                    ((ccSpcChar*)bodyPtr)->CheckSysMsgID(),
                                                    op->CheckSysMsgID(),
                                                    0,
                                                    GetFirstTime() ? 30 : 1,
                                                    checkSkillOtherSPCFlag,
                                                    0
                                                );
#endif

                                                continue;
                                            }
                                        }
                                    }
                                }

                                if (r == 178) {
                                    nm = 0x90000;
                                }
                                else if (r == 179) {
                                    nm = 0xA0000;
                                }

#ifdef VERSION_US
                                SysMsgFromMeToMe(nm, tp, 30, iid, 0);
#else
                                SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, iid, 0);
#endif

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
    }

    return 0;
}

// Returns 1 if it acts itself
#ifdef VERSION_US
int ccAI::CureOnlyCharmConfusionOtherSPC()
#else
int ccAI::CureOnlyCharmConfusionOtherSPC(int sw)
#endif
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
    if (selfFlag) {
        return 0;
    }

    for (i = 0; i < 3; i++) {
        if (getPartyMenberID(i) != CharacterIDOf(bodyPtr)) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp) {
                if (tp->partyFlag > 0) {
                    cd = tp->GetCondition();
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
#ifdef VERSION_US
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
                                    if (op) {
                                        if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                            nm2 = tp->CheckSysMsgID();

                                            if (checkSkillOtherSPCFlag != -1) {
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

                                            ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, checkSkillOtherSPCFlag, 0);

                                            continue;
                                        }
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
#else
                            if (!sw) {
                                if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
                                    SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, 0, 0);

                                    if (firstTime) {
                                        firstTime = 0;
                                    }

                                    return 1;
                                }

                                iid = SearchItemListBySkill(r);

                                if (iid != -1) {
                                    if (game->inBattle != 1) {
                                        op = (ccSpcChar*)CheckSkillOtherSPC(r);
                                        if (op) {
                                            if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                                nm2 = tp->CheckSysMsgID();

                                                if (checkSkillOtherSPCFlag != -1) {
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

                                                ccAISysMsgSendP(
                                                    nm2,
                                                    -1,
                                                    ((ccSpcChar*)bodyPtr)->CheckSysMsgID(),
                                                    op->CheckSysMsgID(),
                                                    0,
                                                    GetFirstTime() ? 30 : 1,
                                                    checkSkillOtherSPCFlag,
                                                    0
                                                );

                                                continue;
                                            }
                                        }
                                    }

                                    if (r == 178) {
                                        nm = 0x90000;
                                    }
                                    else if (r == 179) {
                                        nm = 0xA0000;
                                    }
                                    SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, iid, 0);

                                    if (firstTime) {
                                        firstTime = 0;
                                    }

                                    return 1;
                                }
                            }
                            else {
                                iid = SearchItemListBySkill(r);

                                if (iid != -1) {
                                    if (game->inBattle != 1) {
                                        op = (ccSpcChar*)CheckSkillOtherSPC(r);
                                        if (op) {
                                            if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                                nm2 = tp->CheckSysMsgID();

                                                if (checkSkillOtherSPCFlag != -1) {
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

                                                ccAISysMsgSendP(
                                                    nm2,
                                                    -1,
                                                    ((ccSpcChar*)bodyPtr)->CheckSysMsgID(),
                                                    op->CheckSysMsgID(),
                                                    0,
                                                    GetFirstTime() ? 30 : 1,
                                                    checkSkillOtherSPCFlag,
                                                    0
                                                );

                                                continue;
                                            }
                                        }
                                    }

                                    if (r == 178) {
                                        nm = 0x90000;
                                    }
                                    else if (r == 179) {
                                        nm = 0xA0000;
                                    }
                                    SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, iid, 0);

                                    if (firstTime) {
                                        firstTime = 0;
                                    }

                                    return 1;
                                }
                                else if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
                                    SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, 0, 0);

                                    if (firstTime) {
                                        firstTime = 0;
                                    }

                                    return 1;
                                }
                            }
#endif
                        }
                    }
                }
            }
        }
    }

    return 0;
}

#ifdef VERSION_US
int ccAI::CureOnlyParalysisSleepOtherSPC()
#else
int ccAI::CureOnlyParalysisSleepOtherSPC(int sw)
#endif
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
    if (selfFlag) {
        return 0;
    }

    for (i = 0; i < 3; i++) {
        if (getPartyMenberID(i) != CharacterIDOf(bodyPtr)) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp) {
                if (tp->partyFlag > 0) {
                    cd = tp->GetCondition();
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
#ifdef VERSION_US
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
                                    if (op) {
                                        if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                            nm2 = tp->CheckSysMsgID();

                                            if (checkSkillOtherSPCFlag != -1) {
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

                                            ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, checkSkillOtherSPCFlag, 0);

                                            continue;
                                        }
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
#else
                            if (!sw) {
                                if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
                                    SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, 0, 0);

                                    if (firstTime) {
                                        firstTime = 0;
                                    }

                                    return 1;
                                }

                                iid = SearchItemListBySkill(r);

                                if (iid != -1) {
                                    if (game->inBattle != 1) {
                                        op = (ccSpcChar*)CheckSkillOtherSPC(r);
                                        if (op) {
                                            if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                                nm2 = tp->CheckSysMsgID();

                                                if (checkSkillOtherSPCFlag != -1) {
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

                                                ccAISysMsgSendP(
                                                    nm2,
                                                    -1,
                                                    ((ccSpcChar*)bodyPtr)->CheckSysMsgID(),
                                                    op->CheckSysMsgID(),
                                                    0,
                                                    GetFirstTime() ? 30 : 1,
                                                    checkSkillOtherSPCFlag,
                                                    0
                                                );

                                                continue;
                                            }
                                        }
                                    }

                                    if (r == 178) {
                                        nm = 0x90000;
                                    }
                                    else if (r == 179) {
                                        nm = 0xA0000;
                                    }
                                    SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, iid, 0);

                                    if (firstTime) {
                                        firstTime = 0;
                                    }

                                    return 1;
                                }
                            }
                            else {
                                iid = SearchItemListBySkill(r);

                                if (iid != -1) {
                                    if (game->inBattle != 1) {
                                        op = (ccSpcChar*)CheckSkillOtherSPC(r);
                                        if (op) {
                                            if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                                nm2 = tp->CheckSysMsgID();

                                                if (checkSkillOtherSPCFlag != -1) {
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

                                                ccAISysMsgSendP(
                                                    nm2,
                                                    -1,
                                                    ((ccSpcChar*)bodyPtr)->CheckSysMsgID(),
                                                    op->CheckSysMsgID(),
                                                    0,
                                                    GetFirstTime() ? 30 : 1,
                                                    checkSkillOtherSPCFlag,
                                                    0
                                                );

                                                continue;
                                            }
                                        }
                                    }

                                    if (r == 178) {
                                        nm = 0x90000;
                                    }
                                    else if (r == 179) {
                                        nm = 0xA0000;
                                    }
                                    SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, iid, 0);

                                    if (firstTime) {
                                        firstTime = 0;
                                    }

                                    return 1;
                                }
                                else if (CheckSkillList(r) && ccSkillCostCheck(bodyPtr, r)) {
                                    SysMsgFromMeToMe(nm, tp, GetFirstTime() ? 30 : 1, 0, 0);

                                    if (firstTime) {
                                        firstTime = 0;
                                    }

                                    return 1;
                                }
                            }
#endif
                        }
                    }
                }
            }
        }
    }

    return 0;
}

// Lowest-HP poisoned member; returns 1 if it acts itself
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
            if (cp) {
                if (cp->partyFlag > 0) {
                    cd = cp->GetCondition();
                    if (cp->condition.dead == 0 || cp->condition.dead == 5) {
                        if (cd->poison) {
                            if (!CheckSolution(0x30000, cp)) {
                                if (mhp > cp->HP) {
                                    mhp = cp->HP;
                                    tp = cp;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (!tp) {
        return 0;
    }

    sid = ccSkillRecoveryCheck(156);

    if (CheckSkillList(sid) && ccSkillCostCheck(bodyPtr, sid)) {
#ifdef VERSION_US
        SysMsgFromMeToMe(0x30000, tp, 30, 0, 0);
#else
        SysMsgFromMeToMe(0x30000, tp, GetFirstTime() ? 30 : 1, 0, 0);
#endif

        if (firstTime) {
            firstTime = 0;
        }

        return 1;
    }

    iid = SearchItemListBySkill(sid);

    if (iid == -1) {
        return 0;
    }

    if (!selfFlag) {
        if (game->inBattle != 1) {
            op = (ccSpcChar*)CheckSkillOtherSPC(sid);
            if (op) {
                if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                    nm2 = tp->CheckSysMsgID();
                    if (checkSkillOtherSPCFlag != -1) {
                        nm2 |= 0x90000;
                    }
                    else {
                        nm2 |= 0x30000;
                    }

#ifdef VERSION_US
                    ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, checkSkillOtherSPCFlag, 0);
#else
                    ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, GetFirstTime() ? 30 : 1, checkSkillOtherSPCFlag, 0);
#endif
                    return 0;
                }
            }
        }
    }

#ifdef VERSION_US
    SysMsgFromMeToMe(0x90000, tp, 30, iid, 0);
#else
    SysMsgFromMeToMe(0x90000, tp, GetFirstTime() ? 30 : 1, iid, 0);
#endif

    if (firstTime) {
        firstTime = 0;
    }

    return 1;
}

#ifndef VERSION_US
int ccAI::CurePoisonSanityCurseSPC(int sw)
{
    int n;
    int st;
    int it;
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

        if (!tp->condition.poison && !tp->condition.curse) {
            return 0;
        }

        if ((tp->condition.poison && CheckSolution(0x30000, tp)) || (tp->condition.curse && CheckSolution(0x40000, tp))) {
            return 0;
        }
    }
    else {
        for (n = 0; n < 3; n++) {
            cp = (ccSpcChar*)getPartyMenberChar(n);
            if (cp) {
                if (cp->partyFlag > 0) {
                    cd = cp->GetCondition();
                    if (cp->condition.dead == 0 || cp->condition.dead == 5) {
                        if (cd->poison || cd->curse) {
                            if (cd->poison && CheckSolution(0x30000, cp)) {
                                continue;
                            }
                            if (cd->curse && CheckSolution(0x40000, cp)) {
                                continue;
                            }

                            if (mhp > cp->HP) {
                                mhp = cp->HP;
                                tp = cp;
                            }
                        }
                    }
                }
            }
        }
    }

    if (!tp) {
        return 0;
    }

    cd = tp->GetCondition();
    if (tp->condition.poison) {
        sid = ccSkillRecoveryCheck(156);
        st = 0x30000;
        it = 0x90000;
    }
    else if (cd->curse) {
        sid = ccSkillRecoveryCheck(162);
        st = 0x40000;
        it = 0xA0000;
    }
    else {
        return 0;
    }

    if (!sw) {
        if (CheckSkillList(sid) && ccSkillCostCheck(bodyPtr, sid)) {
            SysMsgFromMeToMe(st, tp, GetFirstTime() ? 30 : 1, 0, 0);

            if (firstTime) {
                firstTime = 0;
            }

            return 1;
        }

        iid = SearchItemListBySkill(sid);
        if (iid == -1) {
            return 0;
        }

        if (!selfFlag) {
            if (game->inBattle != 1) {
                op = (ccSpcChar*)CheckSkillOtherSPC(sid);
                if (op) {
                    if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                        nm2 = tp->CheckSysMsgID();
                        if (checkSkillOtherSPCFlag != -1) {
                            nm2 |= it;
                        }
                        else {
                            nm2 |= st;
                        }
                        ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, GetFirstTime() ? 30 : 1, checkSkillOtherSPCFlag, 0);
                        return 0;
                    }
                }
            }
        }

        SysMsgFromMeToMe(it, tp, GetFirstTime() ? 30 : 1, iid, 0);

        if (firstTime) {
            firstTime = 0;
        }

        return 1;
    }
    else {
        iid = SearchItemListBySkill(sid);
        if (iid != -1) {
            if (!selfFlag) {
                if (game->inBattle != 1) {
                    op = (ccSpcChar*)CheckSkillOtherSPC(sid);
                    if (op) {
                        if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                            nm2 = tp->CheckSysMsgID();
                            if (checkSkillOtherSPCFlag != -1) {
                                nm2 |= it;
                            }
                            else {
                                nm2 |= st;
                            }
                            ccAISysMsgSendP(nm2, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, GetFirstTime() ? 30 : 1, checkSkillOtherSPCFlag, 0);
                            return 0;
                        }
                    }
                }
            }

            SysMsgFromMeToMe(it, tp, GetFirstTime() ? 30 : 1, iid, 0);

            if (firstTime) {
                firstTime = 0;
            }

            return 1;
        }

        if (CheckSkillList(sid) && ccSkillCostCheck(bodyPtr, sid)) {
            SysMsgFromMeToMe(st, tp, GetFirstTime() ? 30 : 1, 0, 0);

            if (firstTime) {
                firstTime = 0;
            }

            return 1;
        }
    }

    return 0;
}
#endif

// Table: -1 ability group, -2 attribute group; returns 1 if scheduled
#endif
int ccAI::ChatCommandDeBuffPlz()
{
    int i;
    int j;
    int si;
    int sid;
    int debuffSkillMax;
    short* myTbl;
    ccCondition* cd;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccSpcChar* bp;
#endif

    if (!(skillMask & 8)) {
        return 0;
    }

    if (!firstTime) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (count % 35 != 0) {
            return 0;
        }
#else
        if (count % 55 != 0) {
            return 0;
        }
#endif
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    bp = static_cast<ccSpcChar*>(bodyPtr);
    cd = bp->GetCondition();
    if (bp->condition.confusion || cd->sleep || cd->charm || cd->paralysis || cd->dead) {
        return 0;
    }

    if (bp->skillID > 1) {
        return 0;
    }

    if (!bp->CheckAction(6) && !bp->CheckAction(7)) {
        return 0;
    }

    if (CheckSchedule()) {
        return 0;
    }
#else
    cd = bodyPtr->GetCondition();
    if (bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead) {
        return 0;
    }

    if (bodyPtr->skillID > 1) {
        return 0;
    }

#ifdef VERSION_US
    if (CheckSchedule()) {
        return 0;
    }
#endif
#endif

    if (!(debuffSkillMax = CheckDebuffSkillListNum()) && !SearchItemListByDebuff()) {
        return 0;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    myTbl = spcDebuffPriorityType[debuffTableIndex[bp->base->id]];
#else
    myTbl = spcDebuffPriorityType[debuffTableIndex[bodyPtr->base->id]];
#endif

    for (i = 0; i < 9; i++) {
        sid = myTbl[i];

        if (sid < 0) {
            if (sid == -1) {
                for (j = 0; j < 6; j++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (DebuffForUnusedEnemy(debuffSkillAbilityTable[j], 0)) {
                        if (firstTime) {
                            firstTime = 0;
                        }
                        return 1;
                    }
#else
                    if (DebuffForUnusedEnemy(debuffSkillAbilityTable[j])) {
                        if (firstTime) {
                            firstTime = 0;
                        }
                        return 1;
                    }
#endif
                }
            }
            else if (sid == -2) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (DebuffForUnusedEnemy(debuffSkillAttributeTable[si = worldman->GetFieldAttrb()], 0)) {
                    if (firstTime) {
                        firstTime = 0;
                    }

                    return 1;
                }
#else
                if (DebuffForUnusedEnemy(debuffSkillAttributeTable[si = worldman->GetFieldAttrb()])) {
#ifdef VERSION_US
                    if (firstTime) {
                        firstTime = 0;
                    }
#endif

                    return 1;
                }
#endif

                for (j = 0; j < 6; j++) {
                    if (j != worldman->GetFieldAttrb()) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        if (DebuffForUnusedEnemy(debuffSkillAttributeTable[j], 0)) {
                            if (firstTime) {
                                firstTime = 0;
                            }
                            return 1;
                        }
#else
                        if (DebuffForUnusedEnemy(debuffSkillAttributeTable[j])) {
                            if (firstTime) {
                                firstTime = 0;
                            }
                            return 1;
                        }
#endif
                    }
                }
            }
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        else if (DebuffForUnusedEnemy(sid, 0)) {
            if (firstTime) {
                firstTime = 0;
            }
            return 1;
        }
#else
        else if (DebuffForUnusedEnemy(sid)) {
            if (firstTime) {
                firstTime = 0;
            }
            return 1;
        }
#endif
    }

    if (game->inBattle != 1) {
#ifdef VERSION_JP
        skillMask = 0;
        chatCmd = -1;
        chatCmdFlag = 0;
        if (firstTime) {
            firstTime = 0;
        }
#else
#ifndef VERSION_US
        if (CheckDeBuff() != -1) {
            return 0;
        }
#endif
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

#ifndef VERSION_US
        ChatMessageOutOfDebuff();
#endif
#endif
    }

    return 0;
}

// Also closes the command on success
int ccAI::ChatCommandBuffPlz()
{
    int i;
    int j;
    int si;
    int sid;
    int buffSkillMax;
#ifndef VERSION_JP
    int result;
#endif
    short* myTbl;
    ccCondition* cd;
#ifdef VERSION_US
    result = 0;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    ccSpcChar* bp;
    result = 0;
#endif

    if (!(skillMask & 16)) {
        return 0;
    }

    if (!firstTime) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (count % 35 != 0) {
            return 0;
        }
#else
        if (count % 90 != 0) {
            return 0;
        }
#endif
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    bp = static_cast<ccSpcChar*>(bodyPtr);
    cd = bp->GetCondition();
    if (bp->condition.confusion || cd->sleep || cd->charm || cd->paralysis || cd->dead) {
        return 0;
    }

    if (bp->skillID > 1) {
        return 0;
    }

    if (!bp->CheckAction(6) && !bp->CheckAction(7)) {
        return 0;
    }

    if (CheckSchedule()) {
        return 0;
    }
#else
    cd = bodyPtr->GetCondition();
    if (bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead) {
        return 0;
    }

    if (bodyPtr->skillID > 1) {
        return 0;
    }

#ifdef VERSION_US
    if (CheckSchedule()) {
        return 0;
    }
#endif
#endif

    if (!(buffSkillMax = CheckBuffSkillListNum()) && !SearchItemListByBuff()) {
        return 0;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    myTbl = spcBuffPriorityType[buffTableIndex[bp->base->id]];
#else
    myTbl = spcBuffPriorityType[buffTableIndex[bodyPtr->base->id]];
#endif

    for (i = 0; i < 5; i++) {
        sid = myTbl[i];

        if (sid < 0) {
            if (sid == -1) {
                for (j = 0; j < 6; j++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (BuffForUnusedFellow(buffSkillAbilityTable[j], 0)) {
                        if (firstTime) {
                            firstTime = 0;
                        }

                        result = 1;
                        goto done;
                    }
#else
                    if (BuffForUnusedFellow(buffSkillAbilityTable[j])) {
                        if (firstTime) {
                            firstTime = 0;
                        }

#ifdef VERSION_JP
                        return 1;
#else
                        result = 1;
                        goto done;
#endif
                    }
#endif
                }
            }
            else if (sid == -2) {
#ifdef VERSION_JP
                if (BuffForUnusedFellow(buffSkillAttributeTable[si = worldman->GetFieldAttrb()])) {
                    return 1;
                }
#elif defined(VERSION_US)
                if (BuffForUnusedFellow(buffSkillAttributeTable[si = worldman->GetFieldAttrb()])) {
                    if (firstTime) {
                        firstTime = 0;
                    }

                    result = 1;
                    goto done;
                }
#else
                if (BuffForUnusedFellow(buffSkillAttributeTable[si = worldman->GetFieldAttrb()], 0)) {
                    if (firstTime) {
                        firstTime = 0;
                    }

                    result = 1;
                    goto done;
                }
#endif

                for (j = 0; j < 6; j++) {
                    if (j != worldman->GetFieldAttrb()) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        if (BuffForUnusedFellow(buffSkillAttributeTable[j], 0)) {
                            if (firstTime) {
                                firstTime = 0;
                            }

                            result = 1;
                            goto done;
                        }
#else
                        if (BuffForUnusedFellow(buffSkillAttributeTable[j])) {
                            if (firstTime) {
                                firstTime = 0;
                            }

#ifdef VERSION_JP
                            return 1;
#else
                            result = 1;
                            goto done;
#endif
                        }
#endif
                    }
                }
            }
        }

#ifdef VERSION_JP
        else if (BuffForUnusedFellow(sid)) {
            if (firstTime) {
                firstTime = 0;
            }
            return 1;
        }
#elif defined(VERSION_US)
        else if (BuffForUnusedFellow(sid)) {
            if (firstTime) {
                firstTime = 0;
            }

            result = 1;
            goto done;
        }
#else
        else if (BuffForUnusedFellow(sid, 0)) {
            if (firstTime) {
                firstTime = 0;
            }

            result = 1;
            goto done;
        }
#endif
    }

#ifdef VERSION_US
done:
#endif

    if (game->inBattle != 1) {
#ifdef VERSION_JP
        skillMask = 0;
        chatCmd = -1;
        chatCmdFlag = 0;
        if (firstTime) {
            firstTime = 0;
        }
#elif defined(VERSION_US)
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
#else
        if (CheckBuff() != -1) {
            return 0;
        }

        if (ccAISysMsgSearchBuff(sysMsg.id, 37)) {
            return 0;
        }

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
        }

        ChatMessageOutOfBuff();
#endif
    }

#ifdef VERSION_JP
    return 0;
#elif defined(VERSION_US)
    return result;
#else
done:
    if (firstTime) {
        firstTime = 0;
    }

    return result;
#endif
}

#ifdef VERSION_JP
void ccAI::ChatMessage(char* message, char* temp)
{
    if (!manualSW) {
        if (message) {
            ChatMessageModify(message, temp);

            chatRequest = 1;
        }
    }
}

// #0 player, #1 name (player if null)
void ccAI::ChatMessageModify(char* message, char* temp)
#else
void ccAI::ChatMessage(char* message, char* temp, char* arg1, char* arg2)
{
    if (!manualSW) {
        if (message) {
            ChatMessageModify(message, temp, arg1, arg2);

            chatRequest = 1;
        }
    }
}

// Escapes: #0 player, #1 name (player if null), #a/#b args
void ccAI::ChatMessageModify(char* message, char* name, char* arg1, char* arg2)
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
                {
                    char* p0 = getPartyMenberChar(0)->base->name;
                    strcpy(np, p0);
                }
#else
                strcpy(np, getPartyMenberChar(0)->base->name);
#endif
                while (*np) {
#ifdef VERSION_JP
                    np += 2;
                    n += 2;
#elif defined(VERSION_KR)
                    if (*np >= 0x20 && *np < 0x7F) {
                        np++;
                        n++;
                    }
                    else {
                        np += 2;
                        n += 2;
                    }
#else
                    np++;
                    n++;
#endif
                }
                mp += 2;
            }
            else if (mp[1] == '1') {
#ifdef VERSION_JP
                if (temp) {
                    strcpy(np, temp);
                }
#else
                if (name) {
                    strcpy(np, name);
                }
#endif
                else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    {
                        char* p0 = getPartyMenberChar(0)->base->name;
                        strcpy(np, p0);
                    }
#else
                    strcpy(np, getPartyMenberChar(0)->base->name);
#endif
                }
                while (*np) {
#ifdef VERSION_JP
                    np += 2;
                    n += 2;
#elif defined(VERSION_KR)
                    if (*np >= 0x20 && *np < 0x7F) {
                        np++;
                        n++;
                    }
                    else {
                        np += 2;
                        n += 2;
                    }
#else
                    np++;
                    n++;
#endif
                }
                mp += 2;
            }

#ifndef VERSION_JP
            else if (mp[1] == 'a') {
                if (arg1) {
                    strcpy(np, arg1);
                }
                else {
#ifdef VERSION_KR
                    strcpy(np, "　");
#else
                    strcpy(np, " ");
#endif
                }

                while (*np) {
#ifdef VERSION_KR
                    if (*np >= 0x20 && *np < 0x7F) {
                        np++;
                        n++;
                    }
                    else {
                        np += 2;
                        n += 2;
                    }
#else
                    np++;
                    n++;
#endif
                }
                mp += 2;
            }
            else if (mp[1] == 'b') {
                if (arg2) {
                    strcpy(np, arg2);
                }
                else {
#ifdef VERSION_KR
                    strcpy(np, "　");
#else
                    strcpy(np, " ");
#endif
                }

                while (*np) {
#ifdef VERSION_KR
                    if (*np >= 0x20 && *np < 0x7F) {
                        np++;
                        n++;
                    }
                    else {
                        np += 2;
                        n += 2;
                    }
#else
                    np++;
                    n++;
#endif
                }
                mp += 2;
            }

#ifndef VERSION_US
            else {
                mp += 2;
            }
#endif
#endif
        }
        else {
#ifdef VERSION_JP
            np[0] = mp[0];
            np[1] = mp[1];
            mp += 2;
            np += 2;
            n += 2;
#elif defined(VERSION_KR)
            if (*mp >= 0x20 && *mp < 0x7F) {
                *np = *mp;
                mp++;
                np++;
                n++;
            }
            else {
                *np = *mp;
                np[1] = mp[1];
                mp += 2;
                np += 2;
                n += 2;
            }
#else
            *np = *mp;
            mp++;
            np++;
            n++;
#endif
        }

#ifdef VERSION_PAL
        if (n >= 70) {
            break;
        }
#else
        if (n >= 79) {
            break;
        }
#endif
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
        if (arrivalChatCnt == 0) {
            if (!game->inBattle) {
                switch (game->area) {
#ifndef VERSION_JP
                case 2:
                    if (worldman->GetFieldType() != 4 || game->dungeon) {
                        break;
                    }
#endif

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
        }

        arrivalChatCnt--;
    }
}

// Thanks the caster, or remarks on a status
#ifdef VERSION_JP
void ccAI::AffectMessages(int words, ccChar* pp)
#else
void ccAI::AffectMessages(int words, ccChar* pp, int sid)
#endif
{
    switch (words) {
    case 7:
    case 8:
    case 16:
#ifdef VERSION_JP
        ChatMessageThanksHeal(pp);
#else
        ChatMessageThanksHeal(pp, sid);
#endif
        break;

    case 20:
        ChatMessageThanksResurrect(pp);
        break;

    case 17:
        ChatMessageThanksBuff(pp);
        break;

    case 18:
#ifdef VERSION_JP
        ChatMessageTreatmentPlz();
        break;
#elif defined(VERSION_US)
        ChatMessageConditionModify(sid);
        break;
#else
        ChatMessageConditionModify(sid);
        break;

    case 13:
        ChatMessageConditionModify(sid);
        break;
#endif
    }
}

// On fields, breaks off if too far from the leader
void ccAI::AttackTarget(ccChar* target)
{
    ccSpcChar* bp;
#ifdef VERSION_US
    sceVu0FVECTOR a;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    ccCondition* cp;
    sceVu0FVECTOR a;
#endif

    bp = (ccSpcChar*)bodyPtr;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    cp = bp->GetCondition();
#endif

    if (!bp->condition.confusion && !bp->condition.charm) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (targetPtr && (TypeOf(targetPtr) & 0x0700000F)) {
#else
        if (targetPtr && (targetPtr->base->type & 0x0700000F)) {
#endif
            targetFlag = 0;
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            return;
        }
    }

    else if (bp->condition.charm) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (targetPtr && (TypeOf(targetPtr) & 0xE0)) {
#else
        if (targetPtr && (targetPtr->base->type & 0xE0)) {
#endif
            targetFlag = 0;
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            return;
        }
    }

#ifdef VERSION_JP
    if (bp->partyFlag == 1) {
        if (goBackFlag) {
            return;
        }
        if (!CheckBossEntry() && game->area == 1 && distPl > 3500.0f) {
            goBackFlag = 1;
            followSW = 1;
            targetFlag = 0;
            targetPtr = 0;
            bp->targetChar = 0;
            return;
        }
    }

    if (navi.finishFlag) {
        FollowTarget(target);
    }
#elif defined(VERSION_US)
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
#else
    if (bp->partyFlag == 1 && !cp->charm && !cp->confusion) {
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

    if (!bp->condition.confusion && !bp->condition.charm && strategy == 6 && DistanceToTarget(target) <= 1900.0f) {
        if (!navi.finishFlag) {
            navi.finishFlag = 1;
        }

        if (bp->moveFlag) {
            SetBodyMoveRun(bp, 0);
        }
    }
    else if (navi.finishFlag) {
        FollowTarget(target);
    }
#endif
    else {
        FollowBeacon();

#ifndef VERSION_JP
        if (DistanceToTarget(target) <= 150.0f) {
            navi.finishFlag = 1;
        }
        else if (count % 90 == 0) {
            sceVu0CopyVector(a, target->pos);
            if (CheckGoalBeaconPos(a)) {
                navi.finishFlag = 1;
            }
        }
#endif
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccSpcChar* bp;
    ccCondition* cp;

    bp = static_cast<ccSpcChar*>(bodyPtr);
    cp = bp->GetCondition();
    if (bp->partyFlag == 1) {
        switch (strategy) {
        case 0:
        case 3:
            rp = SearchTargetNear(targetType, forceFlag);
            break;

        case 1:
            rp = getPartyMenberChar(0)->GetTargetChar();
            if (ccCheckTarget(rp) && !rp->condition.dead) {
                int myType = bp->GetBaseParam()->type;
                int rpType = rp->GetBaseParam()->type;
                if (rpType & myType) {
                    if (!cp->charm && !cp->confusion) {
                        rp = 0;
                    }
                    else if (rp == bp) {
                        rp = 0;
                    }
                }
                else {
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
#else
    if (((ccSpcChar*)bodyPtr)->partyFlag == 1) {
        switch (strategy) {
        case 0:
        case 3:
            rp = SearchTargetNear(targetType, forceFlag);
            break;

        case 1:
            rp = getPartyMenberChar(0)->GetTargetChar();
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
#endif
    else {
        rp = SearchTargetNear(targetType, forceFlag);
    }

    return rp;
}

// Field bosses always count; forceFlag ignores caution range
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
    S* s;
    ccChar* cmnd;
    ccChar* ret;
    ccCondition* cp;
    float zOfst;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    float chkRange;
    int eventBossEntryFlag;
#endif
    s = (S*)ccSpadAlloc(sizeof(S));

    ret = 0;

    sceVu0CopyVector(s->posP0, bodyPtr->posP);
    sceVu0CopyVector(s->posW0, bodyPtr->pos);
    zOfst = 0.8f * bodyPtr->base->height;
    s->posW0[2] += zOfst;
    s->distm = -1.0f;

    cp = bodyPtr->GetCondition();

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
            while (cmnd) {
                if ((targetType & cmnd->base->type) && cmnd != bodyPtr) {
                    if (cmnd->condition.dead <= 1) {
#ifdef VERSION_JP
                        if (game->area == 2) {
                            sceVu0CopyVector(s->posWS, s->posW0);
                            sceVu0CopyVector(s->posW1, cmnd->pos);
                            s->posW1[2] += 0.8f * bodyPtr->base->height;

                            if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                                goto nextPc;
                            }
                        }

                        sceVu0CopyVector(s->posP1, cmnd->posP);
                        sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                        s->posP1[2] = 0.0f;
                        s->posP1[3] = 1.0f;
                        s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));

                        if (forceFlag || s->dist < param->cautionRange) {
                            if (s->distm >= s->dist || s->distm < 0.0f) {
                                ret = cmnd;
                                s->distm = s->dist;
                            }
                        }
#else
                        if (((ccSpcChar*)cmnd)->partyFlag) {
                            if (game->area == 2) {
                                sceVu0CopyVector(s->posWS, s->posW0);
                                sceVu0CopyVector(s->posW1, cmnd->pos);
                                s->posW1[2] += 0.8f * bodyPtr->base->height;

                                if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                                    goto nextPc;
                                }
                            }

                            sceVu0CopyVector(s->posP1, cmnd->posP);
                            sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                            s->posP1[2] = 0.0f;
                            s->posP1[3] = 1.0f;
                            s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));

#ifdef VERSION_US
                            if (forceFlag || s->dist < param->cautionRange) {
                                if (s->distm >= s->dist || s->distm < 0.0f) {
                                    ret = cmnd;
                                    s->distm = s->dist;
                                }
                            }
#else
                            if (forceFlag || cp->charm || cp->confusion || s->dist < param->cautionRange) {
                                if (s->distm >= s->dist || s->distm < 0.0f) {
                                    ret = cmnd;
                                    s->distm = s->dist;
                                }
                            }
#endif
                        }
#endif
                    }
                }
            nextPc:
                cmnd = cmnd->cmndLink;
            }
        }
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (chatCmdFlag == 2 && chatCmd == 0xE && strategy == 6) {
        chkRange = 2000.0f;
    }
    else {
        chkRange = param->cautionRange;
    }
#endif

    if (targetType & 0xE0) {
        cmnd = cmndEneRoot;
        if (cmnd) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            eventBossEntryFlag = CheckBossEntry(0) ? 1 : 0;
#endif
            while (cmnd) {
                if ((targetType & cmnd->base->type) && cmnd != bodyPtr) {
                    if (cmnd->condition.dead <= 1) {
                        if (game->area == 2) {
                            sceVu0CopyVector(s->posWS, s->posW0);
                            sceVu0CopyVector(s->posW1, cmnd->pos);
                            s->posW1[2] += 0.8f * bodyPtr->base->height;

                            if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                                goto nextEnemy;
                            }
                        }

                        sceVu0CopyVector(s->posP1, cmnd->posP);
                        sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                        s->posP1[2] = 0.0f;
                        s->posP1[3] = 1.0f;
                        s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));

#if defined(VERSION_KR) || defined(VERSION_PAL)
                        if (eventBossEntryFlag || forceFlag || s->dist < chkRange) {
                            if (s->distm >= s->dist || s->distm < 0.0f) {
                                ret = cmnd;
                                s->distm = s->dist;
                            }
                        }
#else
#ifdef VERSION_JP
                        if (CheckBossEntry()) {
                            goto foundEnemy;
                        }
#else
                        if (CheckBossEntry(0)) {
                            goto foundEnemy;
                        }
#endif

                        if (forceFlag || s->dist < param->cautionRange) {
                            if (s->distm >= s->dist || s->distm < 0.0f) {
                            foundEnemy:
                                ret = cmnd;
                                s->distm = s->dist;
                            }
                        }
#endif
                    }
                }
            nextEnemy:
                cmnd = cmnd->cmndLink;
            }
        }
    }

    ccSys->spadAdrs = (upointer)s;

    return ret;
}

#ifndef VERSION_JP
// Charm swaps sides; confusion targets everyone
int ccAI::CountTargetInArea(int targetType, float range)
{
    class S {
    public:
        float dist;
        sceVu0FVECTOR posP0;
        sceVu0FVECTOR posP1;
        sceVu0FVECTOR posW0;
        sceVu0FVECTOR posW1;
        sceVu0FVECTOR posWS;
    };
    S* s;
    ccChar* cmnd;
    ccEntryObj* cmndE;
    ccCondition* cp;
    float zOfst;
    int result;
    s = (S*)ccSpadAlloc(sizeof(S));

    result = 0;

    sceVu0CopyVector(s->posP0, bodyPtr->posP);
    sceVu0CopyVector(s->posW0, bodyPtr->pos);
    zOfst = 0.8f * bodyPtr->base->height;
    s->posW0[2] += zOfst;

    cp = bodyPtr->GetCondition();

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
            while (cmnd) {
                if ((targetType & cmnd->base->type) && cmnd != bodyPtr) {
                    if (!cmnd->condition.dead) {
                        if (game->area == 2) {
                            sceVu0CopyVector(s->posWS, s->posW0);
                            sceVu0CopyVector(s->posW1, cmnd->pos);
                            s->posW1[2] += 0.8f * bodyPtr->base->height;

                            if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                                goto nextPc;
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
            nextPc:
                cmnd = cmnd->cmndLink;
            }
        }
    }

    if (targetType & 0xE0) {
        if (g_entCtrl->enNum) {
            cmndE = g_entCtrl->enHead;

            while (cmndE) {
                if ((targetType & cmndE->base->type) && cmndE != bodyPtr) {
                    if (cmndE->condition.dead <= 1) {
                        if (game->area == 2) {
                            sceVu0CopyVector(s->posWS, s->posW0);
                            sceVu0CopyVector(s->posW1, cmndE->pos);
                            s->posW1[2] += 0.8f * bodyPtr->base->height;

                            if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                                goto nextEnemy;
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
            nextEnemy:
                cmndE = cmndE->next;
            }
        }
    }

    ccSys->spadAdrs = (upointer)s;

    return result;
}

// Tells the party; returns -1 on level loss, 1 on gain
int ccAI::levelCheck()
{
    int result = 0;
    ccSpcChar* bp = (ccSpcChar*)bodyPtr;

    if (!manualSW && bp->actNum != 14) {
#ifdef VERSION_US
        if (bp->base->level < levelOld) {
            ccAISysMsgSendP(0x10009, -1, bp->CheckSysMsgID(), 0xFFFF, 0, 30, -1, bp);
            result = -1;
        }
        else if (levelOld < bp->base->level) {
            ccAISysMsgSendP(0x1000A, -1, bp->CheckSysMsgID(), 0xFFFF, 0, 30, -1, bp);
            result = 1;
        }
#else
        if (levelOld > bp->base->level) {
            ccAISysMsgSendP(0x10009, -1, bp->CheckSysMsgID(), 0xFFFF, 0, 30, -1, bp);
            result = -1;
        }
        else if (bp->base->level > levelOld) {
            ccAISysMsgSendP(0x1000A, -1, bp->CheckSysMsgID(), 0xFFFF, 0, 30, -1, bp);
            result = 1;
        }
#endif
    }

    levelOld = bp->base->level;
    return result;
}
#endif

// Nearest living enemy in caution range without sid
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
    S* s;
    ccChar* cmnd;
    ccChar* ret;
    float zOfst;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int i;
#endif

    s = (S*)ccSpadAlloc(sizeof(S));
    ret = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    SBUF_Buff[0] = 0;
    SBUF_Buff[32] = 0;
#endif
    sceVu0CopyVector(s->posP0, bodyPtr->posP);
    sceVu0CopyVector(s->posW0, bodyPtr->pos);
    zOfst = 0.8f * bodyPtr->base->height;
    s->posW0[2] += zOfst;
    s->distm = -1.0f;
    cmnd = cmndEneRoot;
    if (cmnd) {
        for (; cmnd; cmnd = cmnd->cmndLink) {
            if (cmnd->condition.dead <= 1) {
                // Dungeons also need line of sight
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
                    if (s->dist < param->cautionRange) {
                        if (s->distm >= s->dist || s->distm < 0.0f) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                            for (i = 31; i > 0; i--) {
                                SBUF_Buff[i] = SBUF_Buff[i - 1];
                            }

                            SBUF_Buff[0] = cmnd;
#endif
                            ret = cmnd;
                            s->distm = s->dist;
                        }
                    }
                }
            }
        }
    }

    ccSys->spadAdrs = (upointer)s;
    return ret;
}

// Nearest living ally in caution range without sid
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
    S* s;
    ccChar* cmnd;
    ccChar* ret;
    float zOfst;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int i;
#endif

    s = (S*)ccSpadAlloc(sizeof(S));
    ret = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    SBUF_Buff[0] = 0;
    SBUF_Buff[5] = 0;
#endif
    sceVu0CopyVector(s->posP0, bodyPtr->posP);
    sceVu0CopyVector(s->posW0, bodyPtr->pos);
    zOfst = 0.8f * bodyPtr->base->height;
    s->posW0[2] += zOfst;
    s->distm = -1.0f;
    cmnd = cmndPcRoot;
    if (cmnd) {
        for (; cmnd; cmnd = cmnd->cmndLink) {
            if (!cmnd->condition.dead) {
#if defined(VERSION_US) || defined(VERSION_JP)
                // Dungeons also need line of sight
                if (game->area == 2) {
                    sceVu0CopyVector(s->posWS, s->posW0);
                    sceVu0CopyVector(s->posW1, cmnd->pos);
                    s->posW1[2] += 0.8f * bodyPtr->base->height;
                    if (ccHitCheckLM(s->posWS, s->posW1, 8) != -1.0f) {
                        continue;
                    }
                }
#endif

                if (!CheckTargetConditionBySkill(cmnd, sid)) {
                    sceVu0CopyVector(s->posP1, cmnd->posP);
                    sceVu0SubVector(s->posP1, s->posP1, s->posP0);
                    s->posP1[2] = 0.0f;
                    s->posP1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->posP1, s->posP1));
                    if (s->dist < param->cautionRange) {
                        if (s->distm >= s->dist || s->distm < 0.0f) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                            for (i = 4; i > 0; i--) {
                                SBUF_Buff[i] = SBUF_Buff[i - 1];
                            }

                            SBUF_Buff[0] = cmnd;
#endif
                            ret = cmnd;
                            s->distm = s->dist;
                        }
                    }
                }
            }
        }
    }

    ccSys->spadAdrs = (upointer)s;
    return ret;
}

int ccAI::CheckTarget(ccChar* tp)
{
    return ccCheckTarget(tp);
}

int ccAI::CheckSkillList(int skillID)
{
    int i;
    short* sl;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    sl = saveData->GetSkillList(bodyPtr->base->id);
#else
    sl = SkillListOf(saveData, bodyPtr->base->id);
#endif

    for (i = 0; i < 20; i++) {
        if (skillID == sl[i]) {
            return 1;
        }
    }

    return 0;
}

// Counts known stype skills whose targets match ttype
int ccAI::CheckSkillList2(int stype, int ttype)
{
    int i;
    int result;
    short* sl;
    result = 0;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    sl = saveData->GetSkillList(bodyPtr->base->id);
#else
    sl = SkillListOf(saveData, bodyPtr->base->id);
#endif

    for (i = 0; i < 20; i++) {
        if (sl[i] != -1) {
            if (stype == ccSkillCheckType(sl[i]) && (ttype & ccGetSkillParam(sl[i])->targetType)) {
                result++;
            }
        }
    }

    return result;
}

// Skips skills 178-180
int ccAI::CheckBuffSkillListNum()
{
    int i;
    int j;
    int result;
    short* sl;
    result = 0;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    sl = saveData->GetSkillList(bodyPtr->base->id);
#else
    sl = SkillListOf(saveData, bodyPtr->base->id);
#endif

    for (i = 0; i < 20; i++) {
        if ((j = sl[i]) != -1) {
            if ((unsigned int)(j - 178) > 2) {
                if (ccSkillCheckType(j) == 2) {
                    result++;
                }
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    sl = saveData->GetSkillList(bodyPtr->base->id);
#else
    sl = SkillListOf(saveData, bodyPtr->base->id);
#endif

    for (i = 0; i < 20; i++) {
        if (sl[i] != -1) {
            if ((j = ccSkillCheckType(sl[i])) == -2) {
                result++;
            }
        }
    }

    return result;
}

#ifdef VERSION_JP
#pragma auto_inline off
#endif
int ccAI::CheckHealHpSkill()
{
    int i;
    int j;
#ifdef VERSION_JP
    int sid;
    short* sl;

    sl = SkillListOf(saveData, bodyPtr->base->id);
#elif defined(VERSION_US)
    int sid;
    int chp;
    int result;
    short* sl;
    result = 0;

    sl = SkillListOf(saveData, bodyPtr->base->id);
#else
    int chp;
    int result;
    short* sl;
    result = 0;

    sl = saveData->GetSkillList(bodyPtr->base->id);
#endif

    for (i = 0; i < 20; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (sl[i] != -1) {
            j = sl[i];

            if ((unsigned int)(j - 150) <= 4 || j == 155) {
                if (ccSkillCostCheck(bodyPtr, j)) {
                    switch (j) {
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
        }
#else
        if ((j = sl[i]) != -1) {
            sid = SkillAt(sl, i);

            if ((unsigned int)(sid - 150) <= 4 || sid == 155) {
                if (ccSkillCostCheck(bodyPtr, sid)) {
#ifdef VERSION_JP
                    return 1;
#else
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
#endif
                }
            }
        }
#endif
    }

#ifdef VERSION_JP
    return 0;
#else
    return result;
#endif
}

#ifdef VERSION_JP
#pragma auto_inline reset
#endif

// Need bits: 1 revive, 2 heal, 4/8 cures
// Returns 2 all, 1 some, 0 none, -1 no SP, -2 no need
#if defined(VERSION_KR) || defined(VERSION_PAL)
int ccAI::CheckHealParty(float rate)
#else
int ccAI::CheckHealParty(int flag)
#endif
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
            cp = pp->GetCondition();

            if (pp->condition.dead) {
                m |= 1;
            }

#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (!pp->condition.dead && CheckNeedHealingByRate(pp, rate)) {
                m |= 2;
            }
#else
            if (!pp->condition.dead && CheckNeedHealing(pp, flag)) {
                m |= 2;
            }
#endif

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    sl = saveData->GetSkillList(bodyPtr->base->id);
#else
    sl = SkillListOf(saveData, bodyPtr->base->id);
#endif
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

    il = saveData->GetItemList(bodyPtr->base->id);

    for (i = 0; i < 40; i++) {
        if (CheckUsableItem(il[i].category << 16)) {
            if (il[i].id != -1) {
                n = (il[i].category << 16) | il[i].id;

                if (ccGetItemParam(n)->skillID == 180) {
                    m &= ~1;
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (il[i].category == 10 && (il[i].id == 21 || il[i].id == 22)) {
                    m &= ~2;
                }
#else
                if (il[i].category == 0 && (il[i].id == 21 || il[i].id == 22)) {
                    m &= ~2;
                }
#endif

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

// Cheapest heal covering the missing HP, else the strongest
int ccAI::SearchHealSkill(ccChar* tp)
{
    int nhp;
    int rhp;
    int thp = 9999, mhp = 0;
    int i;
    int m = -1, n = m, result = 0;
    short* sl;
#ifdef VERSION_JP
    int HEAL_TYPE1 = 150;
    int HEAL_TYPE2 = 400;
#endif

    nhp = tp->GetMaxHP() - tp->GetHP();

#if defined(VERSION_KR) || defined(VERSION_PAL)
    sl = saveData->GetSkillList(bodyPtr->base->id);
#else
    sl = SkillListOf(saveData, bodyPtr->base->id);
#endif

    for (i = 0; i < 20; i++) {
        if (sl[i] != -1) {
            switch (sl[i]) {
            case 150:
            case 153:
#ifdef VERSION_JP
                rhp = HEAL_TYPE1;
#else
                rhp = 150;
#endif
                break;
            case 151:

            case 154:
#ifdef VERSION_JP
                rhp = HEAL_TYPE2;
#else
                rhp = 400;
#endif
                break;
            case 152:

            case 155:
                rhp = tp->maxHP;
                break;

            default:
                rhp = 0;
                break;
            }

            if (rhp) {
                if (ccSkillCostCheck(bodyPtr, sl[i])) {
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
    }

    if (n != -1) {
        result = n;
    }
    else if (m != -1) {
        result = m;
    }

    return result;
}

// Item ID high half is the category; 10-15 are field-usable
int ccAI::CheckUsableItem(int itemID)
{
    int c;
    int result;

    c = itemID >> 16;

    switch (c) {
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        result = 1;
        break;
    default:

        result = 0;
        break;
    }

    return result;
}

int ccAI::CheckItemList(int itemID)
{
    int i;
    int c;
    int n;
    ccItemList* il;

    i = itemID & 0xFFFF;
    c = itemID >> 16;

    il = saveData->GetItemList(bodyPtr->base->id);

    for (n = 0; n < 40; n++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (c == il[n].category && i == il[n].id) {
            return il[n].num;
        }
#else
        if (c == il[n].category) {
            if (i == il[n].id) {
                return il[n].num;
            }
        }
#endif
    }

    return 0;
}

// Kinds: 0 revive, 2 heal, 4/5 cures, 6 buff, 7 debuff, 8 attack
int ccAI::CheckItemList2(int itype)
{
    int i;
    int m;
#ifndef VERSION_JP
    int sid;
#endif
    int result;
    ccItemList* il;
#ifndef VERSION_JP
    ccItemParam* ip;
    ccSkillParam* sp;
    il = saveData->GetItemList(bodyPtr->base->id);
#endif

    result = 0;
#ifdef VERSION_JP
    il = saveData->GetItemList(bodyPtr->base->id);
#endif

    for (i = 0; i < 40; i++) {
        if (CheckUsableItem(m = il[i].category << 16)) {
            if (il[i].id != -1) {
                m |= il[i].id;
#ifndef VERSION_JP
                ip = ccGetItemParam(m);
                sid = ip->skillID;
                if (sid != -1) {
                    sp = ccGetSkillParam(sid);
                }
                else {
                    sp = 0;
                }
#endif
                switch (itype) {
                case 0:

#ifdef VERSION_JP
                    if (ccGetItemParam(m)->skillID != 180) {
                        continue;
                    }
                    goto found;
#else
                    if (sid == 180) {
                        result++;
                    }
                    break;
#endif
                case 1:

                    if (il[i].category == 0 && (il[i].id == 21 || il[i].id == 22)) {
#ifdef VERSION_JP
                        goto found;
#else
                        result++;
#endif
                    }
                    break;

                case 2:
#ifdef VERSION_JP
                    if (ccGetSkillParam(ccGetItemParam(m)->skillID)->type & 0x40000) {
                        goto found;
                    }
#else
                    if (sp && (sp->type & 0x40000)) {
                        result++;
                    }
#endif
                    break;
                case 3:

                    if (il[i].category == 0 && (il[i].id == 21 || il[i].id == 22 || il[i].id == 18 || il[i].id == 19 || il[i].id == 20)) {
#ifdef VERSION_JP
                        goto found;
#else
                        result++;
#endif
                    }
                    break;

                case 4:
#ifdef VERSION_JP
                    if (ccGetItemParam(m)->skillID != 178) {
                        continue;
                    }
                    goto found;
                case 5:
                    if (ccGetItemParam(m)->skillID != 179) {
                        continue;
                    }
                    goto found;
                case 6:
                    if (ccGetSkillParam(ccGetItemParam(m)->skillID)->type & 0x10000) {
                        goto found;
                    }
#else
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
#endif
                    break;
                case 7:

#ifdef VERSION_JP
                    if (ccGetSkillParam(ccGetItemParam(m)->skillID)->type & 0x20000) {
                        goto found;
                    }
#else
                    if (sp && (sp->type & 0x20000)) {
                        result++;
                    }
#endif
                    break;
                case 8:

#ifndef VERSION_JP
                    if (sp && sp->atk > 0 && (sp->targetType & 0xE0)) {
                        result++;
                    }
#endif
                    break;
                }
            }
        }

#ifdef VERSION_JP
        continue;
    found:
        result++;
#endif
    }

    return result;
}

// Returns the count left, -1 if none
int ccAI::ConsumeItemList(int itemID)
{
    int c;
    int i;
    int n;
    ccItemList* il;

    i = itemID & 0xFFFF;
    c = itemID >> 16;
    il = saveData->GetItemList(bodyPtr->base->id);

    for (n = 0; n < 40; n++) {
        if (c != il[n].category) {
            continue;
        }

        if (i != il[n].id) {
            continue;
        }

        if (--il[n].num <= 0) {
            il[n].id = -1;
            il[n].category = -1;
            il[n].num = 0;
        }

        return il[n].num;
    }

    return -1;
}

// Returns an item casting skill n, or -1
int ccAI::SearchItemListBySkill(int n)
{
    ccItemList* il;
    int i;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int result;
    int m;
#else
    int m;
    int result;
#endif

    il = saveData->GetItemList(bodyPtr->base->id);

    for (i = 0; i < 40; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (CheckUsableItem(il[i].category << 16)) {
            if (il[i].id != -1 && il[i].num) {
                m = (il[i].category << 16) | il[i].id;

                if (n == ccGetItemParam(m)->skillID) {
                    return m;
                }
            }
        }
#else
        if (CheckUsableItem(m = il[i].category << 16)) {
            if (il[i].id != -1 && il[i].num) {
                result = m | il[i].id;

                if (n == ccGetItemParam(result)->skillID) {
                    return result;
                }
            }
        }
#endif
    }

    return -1;
}

// Sized for n missing HP; falls back to the last healing item
int ccAI::SearchItemListByHeal(int n)
{
    ccItemList* il;
    int i;
    int m;
    int result;
    result = -1;

    il = saveData->GetItemList(bodyPtr->base->id);

    for (i = 0; i < 40; i++) {
        if (CheckUsableItem(il[i].category << 16)) {
            if (il[i].id != -1 && il[i].num) {
                m = (il[i].category << 16) | il[i].id;

                if (ccGetSkillParam(ccGetItemParam(m)->skillID)->type & 0x40000) {
                    switch (ccGetItemParam(m)->skillID) {
                    case 150:
                    case 153:
#ifdef VERSION_JP
                        if (n <= 300) {
                            return m;
                        }
#else
                        if (n <= 150) {
                            return m;
                        }
#endif
                        result = m;
                        break;
                    case 151:

                    case 154:
#ifdef VERSION_JP
                        if (n <= 1000) {
                            return m;
                        }
#else
                        if (n > 150 && n <= 400) {
                            return m;
                        }
#endif
                        result = m;
                        break;
                    case 152:

                    case 155:
#ifdef VERSION_JP
                        return m;
#else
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
#endif
                    }
                }

#ifndef VERSION_JP
                else if (il[i].category == 10) {
                    if (il[i].id == 21 || il[i].id == 22) {
                        if (n > 800) {
                            return m;
                        }
                        result = m;
                    }
                }
#endif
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

    il = saveData->GetItemList(bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        m = il[i].category;
        if (CheckUsableItem(m << 16)) {
            if (il[i].id != -1 && il[i].num) {
                s = ccGetItemParam((m << 16) | il[i].id)->skillID;
                if (ccGetSkillParam(s)->type & 0x10000) {
                    if (s != 178 && s != 179 && s != 180) {
                        return 1;
                    }
                }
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

    il = saveData->GetItemList(bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        m = il[i].category;
        if (CheckUsableItem(m << 16)) {
            if (il[i].id != -1 && il[i].num) {
                if (ccGetSkillParam(ccGetItemParam((m << 16) | il[i].id)->skillID)->type & 0x20000) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

#ifndef VERSION_JP
int ccAI::SearchItemListByMagicAttack()
{
    ccItemList* il;
    int i;
    int m;

    il = saveData->GetItemList(bodyPtr->base->id);
    for (i = 0; i < 40; i++) {
        m = il[i].category;
        if (CheckUsableItem(m << 16)) {
            if (il[i].id != -1 && il[i].num) {
                if (ccSkillCheckType(ccGetSkillParam(ccGetItemParam((m << 16) | il[i].id)->skillID)) == 1) {
                    return 1;
                }
            }
        }
    }

    return 0;
}
#endif

int ccAI::StopNormalAttack()
{
    int result;

    result = bodyPtr->skillID;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if ((short)result == 1) {
        ccSkillRequest(bodyPtr, 0, 0);
    }
#else
    if (result == 1) {
        ccSkillRequest(bodyPtr, 0, 0);
    }
#endif

    return result;
}

// Returns -1 if unable or out of range, 1 once started
int ccAI::UseSkill(int sid, ccChar* target)
{
    int result = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccSpcChar* bp = (ccSpcChar*)bodyPtr;
    ccCondition* cp = bp->GetCondition();

    if (bodyPtr->condition.sleep || cp->paralysis || cp->charm || cp->confusion) {
        return -1;
    }
#endif

    if (sid < 0 || sid >= 304) {
        return 0;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (!((ccSpcChar*)bodyPtr)->CheckAction(6)) {
        return -1;
    }

    if (bp->condition.hold && CheckBossEntry(1)) {
        return -1;
    }
#else
    ccSpcChar* bp = (ccSpcChar*)bodyPtr;

    if (!bp->CheckAction(3)) {
        return -1;
    }
#endif

    if (target && ccCheckTarget(target)) {
        if (!DeadOf(target)) {
            if (!(bp->base->type & 1)) {
                if (bp->base->type & 4) {
                    result = ((ccFellow*)bodyPtr)->UseSkill(sid, target);
                    if (result == -1) {
                        FollowTarget(target);
                    }
                    else if (result == 1) {
                        if (chatCmd == 5) {
                            chatCmd = -1;
                            chatCmdFlag = 0;
                        }
                    }
                }
            }
        }
        else if (sid == 180 && target->condition.dead != 0 && target->condition.dead != 5) {
            // Skill 180 revives, so it may target the dead

            if (!(bp->base->type & 1)) {
                if (bp->base->type & 4) {
                    result = ((ccFellow*)bodyPtr)->UseSkill(sid, target);
                    if (result == -1) {
                        FollowTarget(target);
                    }
                    else if (result == 1) {
                        if (chatCmd == 5) {
                            chatCmd = -1;
                            chatCmdFlag = 0;
                        }
                    }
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

#ifdef VERSION_JP
        bp->targetChar = 0;
#else
        if (bp->CheckAction(0)) {
            bp->targetChar = 0;
        }
#endif
    }

    return result;
}

// Returns 1 if the caller must follow up
int ccAI::UseItem(int iid, ccChar* target)
{
    int i;
    int c;
    int result;
#ifdef VERSION_US
    ccSpcChar* bp;
    ccCondition* cp;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    int n;
    ccSpcChar* bp;
    ccCondition* cp;
#endif
    result = 0;

#ifdef VERSION_JP
    if (CheckUsableItem(iid) && CheckItemList(iid) && ccCheckTarget(target) &&
        (target->condition.dead <= 1 || (target->condition.dead != 0 && ccGetItemParam(iid)->skillID == 180))) {
        ccUseItemRequest(bodyPtr, target, iid);

        ConsumeItemList(iid);

        if (chatCmd == 99) {
            chatCmd = -1;
            chatCmdFlag = 0;

            c = iid >> 16;

            switch (c) {
            case 10:
                i = iid & 0xFFFF;
                switch (i) {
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
    }
#elif defined(VERSION_US)
    bp = (ccSpcChar*)bodyPtr;

    cp = bp->GetCondition();

    if (!bp->condition.sleep && !cp->hold && !cp->paralysis && !cp->charm && !cp->confusion) {
        if (!CheckUsableItem(iid)) {
            goto cancel;
        }

        if (!CheckItemList(iid)) {
            goto cancel;
        }

        if (!ccCheckTarget(target)) {
            goto cancel;
        }

        if (!(target->condition.dead <= 1 || (target->condition.dead != 0 && ccGetItemParam(iid)->skillID == 180))) {
            goto cancel;
        }

        ccUseItemRequest(bodyPtr, target, iid, 0);

        ConsumeItemList(iid);

        if (chatCmd == 99) {
            chatCmd = -1;
            chatCmdFlag = 0;
        }

        c = iid >> 16;

        switch (c) {
        case 10:
            i = iid & 0xFFFF;
            switch (i) {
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
#else
    bp = (ccSpcChar*)bodyPtr;

    cp = bp->GetCondition();

    if (!bp->condition.sleep && !cp->paralysis && !cp->charm && !cp->confusion && ((ccSpcChar*)bodyPtr)->CheckAction(7)) {
        if (cp->hold && CheckBossEntry(1)) {
            return -1;
        }

        if (!CheckUsableItem(iid)) {
            goto cancel;
        }

        if (!(n = CheckItemList(iid))) {
            goto cancel;
        }

        if (!ccCheckTarget(target)) {
            goto cancel;
        }

        if (!(target->condition.dead <= 1 || (target->condition.dead != 0 && ccGetItemParam(iid)->skillID == 180))) {
            goto cancel;
        }

        ccUseItemRequest(bodyPtr, target, iid, 0);

        ConsumeItemList(iid);

        if (n == 1) {
            ChatMessageUseLastItem(iid);
        }
        else {
            ChatMessageUseItem(iid);
        }

        if (chatCmd == 99) {
            chatCmd = -1;
            chatCmdFlag = 0;
        }

        c = iid >> 16;

        switch (c) {
        case 10:
            i = iid & 0xFFFF;
            switch (i) {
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
#endif
    else {
#ifndef VERSION_JP
    cancel:
#endif

        if (chatCmd != -1) {
            chatCmd = -1;
            chatCmdFlag = 0;
        }

        targetFlag = 0;
        targetPtr = 0;

#ifdef VERSION_JP
        bodyPtr->targetChar = 0;
#else
        if (bp->CheckAction(0)) {
            bp->targetChar = 0;
        }
#endif
    }

    return result;
}

// Unless f, announces the change to its own queue
void ccAI::ChangeMode(int n, int f)
{
    int i;

    // Re-entering battle would reset the current attack cycle.
    if (mode == n) {
        return;
    }
    if (!f) {
        // The same queue ID supplies both endpoints of the mode-change message.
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

// Below full HP, or below healRate percent in battle
#ifdef VERSION_JP
int ccAI::CheckNeedHealing(ccChar* p, int flag)
{
    int result;
    int n;

    result = 0;

    if (!p) {
        p = bodyPtr;
    }

    if (flag || !game->inBattle || (strategy == 3 && bodyPtr == p)) {
        n = p->maxHP;
    }
    else {
        n = p->maxHP * spcAIParam[CharacterIDOf(bodyPtr)].healRate / 100;
    }

    if (p->HP < n) {
        result = 1;
    }

    return result;
}
#elif defined(VERSION_US)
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
        n = tp->maxHP * spcAIParam[CharacterIDOf(bodyPtr)].healRate / 100;
    }

    if (tp->HP < n) {
        result = 1;
    }

    return result;
}
#else
int ccAI::CheckNeedHealingByRate(ccChar* tp, float rate)
{
    int result;
    int n;

    result = 0;
    if (!tp) {
        tp = bodyPtr;
    }

    ccCondition* cd = tp->GetCondition();
    if (cd->dead != 0 && cd->dead != 5) {
        return 0;
    }

    n = rate * tp->maxHP / 100.0f;
    if (tp->HP < n) {
        result = 1;
    }

    return result;
}
#endif

// Returns status ID or 0; n: -1 physical, -2 magical, -3 all
int ccAI::CheckConditionMinus(ccChar* p, int n)
{
    int result;
    ccCondition* cp;
    ccBattleAbility* bp;
    ccAttribute* ap;

    result = 0;

    if (!p) {
        p = bodyPtr;
    }

    cp = p->GetCondition();
#ifdef VERSION_JP
    if (p->condition.dead != 0) {
        return 0;
    }
#else
    if (p->condition.dead != 0 && p->condition.dead != 5) {
        return 0;
    }
#endif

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

// Heading d; -999 means current facing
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

#ifdef VERSION_JP
    sp[2] += bp->bodyHit.height;

    dd = bp->base->width + ((ccSpcParam*)bp->personality)->velocity;
#elif defined(VERSION_US)
    sp[2] += 99.0f;

    dd = bp->bodyHit.radius + 1.1f * bp->speed;
#else
    sp[2] += 99.0f;

    dd = 1.5f * bp->bodyHit.radius;
#endif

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

float CFOFP = 2.5f;

// Returns 0 clear, 1/2 detour (aiOpenDirc), -1 boxed in
int ccAI::CheckFrontObstacleF(float* goal)
{
    int result;
    short d;
    float dd;
    float hh;
    float ww;
#ifdef VERSION_JP
    sceVu0FVECTOR bp;
#else
    sceVu0FVECTOR pp;
#endif
    sceVu0FVECTOR sp;
    sceVu0FVECTOR ep;
    sceVu0FVECTOR rt;
    char tt[6];
#ifndef VERSION_JP
    ccSpcChar* bp;
#endif
    result = 0;

#ifdef VERSION_JP
    hh = ((ccSpcChar*)bodyPtr)->bodyHit.height;

    ww = CFOFP * ((ccSpcChar*)bodyPtr)->bodyHit.radius;

    sceVu0CopyVector(bp, ((ccSpcChar*)bodyPtr)->pos);

    sceVu0SubVector(sp, goal, bp);
#else
    bp = (ccSpcChar*)bodyPtr;
    hh = bp->bodyHit.height;

    ww = CFOFP * bp->bodyHit.radius;

    sceVu0CopyVector(pp, bp->pos);

    sceVu0SubVector(sp, goal, pp);
#endif
    ZeroVector(rt);
    d = RAD2DEG(atan2f(sp[1], sp[0]));
    d += 0x4000;
    rt[2] = ::DEG2RAD(d);

#ifdef VERSION_JP
    bp[2] += hh;

    sceVu0CopyVector(sp, bp);
#else
    pp[2] += hh;

    sceVu0CopyVector(sp, pp);
#endif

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

#ifdef VERSION_JP
    sceVu0CopyVector(sp, bp);
#else
    sceVu0CopyVector(sp, pp);
#endif

    dd = ww * sqrt(2.0);
    ep[2] = ::DEG2RAD(RAD2DEG(rt[2]) - 0x2000);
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

#ifdef VERSION_JP
    sceVu0CopyVector(sp, bp);
#else
    sceVu0CopyVector(sp, pp);
#endif

    dd = ww * sqrt(2.0);
    ep[2] = ::DEG2RAD(RAD2DEG(rt[2]) + 0x2000);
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

#ifdef VERSION_JP
    sceVu0CopyVector(sp, bp);
#else
    sceVu0CopyVector(sp, pp);
#endif

    dd = ww * sqrt(5.0);
    ep[2] = ::DEG2RAD(RAD2DEG(rt[2]) - RAD2DEG(atan2(2.0, 1.0)));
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

#ifdef VERSION_JP
    sceVu0CopyVector(sp, bp);
#elif defined(VERSION_US)
    sceVu0CopyVector(sp, pp);
#pragma stale_hascall(0, 0, 0, 0, 1)
#else
    sceVu0CopyVector(sp, pp);
#endif
    dd = ww * sqrt(5.0);
    ep[2] = ::DEG2RAD(RAD2DEG(rt[2]) + RAD2DEG(atan2(2.0, 1.0)));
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

#ifdef VERSION_JP
    sceVu0CopyVector(sp, bp);
#else
    sceVu0CopyVector(sp, pp);
#endif

    dd = 2.0f * ww;
    ep[2] = ::DEG2RAD(RAD2DEG(rt[2]) - 0x4800);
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

#ifdef VERSION_JP
    sceVu0CopyVector(sp, bp);
#else
    sceVu0CopyVector(sp, pp);
#endif

    dd = 2.0f * ww;
    ep[2] = ::DEG2RAD(RAD2DEG(rt[2]) + 0x4800);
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
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1)
#endif
    if (tt[0] != 2) {
        if (tt[1] == 0 && tt[0] != 0) {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) + 0x2000);
        }
        else {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) - 0x2000);
        }
    }
    else if (tt[1] != 2) {
        if (tt[2] == 0 && tt[1] != 0) {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) - RAD2DEG(atan2(2.0, 1.0)));
        }
        else {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) + 0x2000);
        }
    }
    else if (tt[2] != 2) {
        if (tt[3] == 0 && tt[2] != 0) {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) + RAD2DEG(atan2(2.0, 1.0)));
        }
        else {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) - RAD2DEG(atan2(2.0, 1.0)));
        }
    }
    else if (tt[3] != 2) {
        if (tt[4] == 0 && tt[3]) {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) - 0x4800);
        }
        else {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) + RAD2DEG(atan2(2.0, 1.0)));
        }
    }
    else if (tt[4] != 2) {
        result = 2;
        if (tt[5] == 0 && tt[4] != 0) {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) + 0x4800);
        }
        else {
            aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) - 0x4800);
        }
    }
    else if (tt[5] != 2) {
        result = 2;
        aiOpenDirc = ::DEG2RAD(RAD2DEG(rt[2]) + 0x4800);
    }
    else {
        result = -1;
    }

    return result;
}

void ccAI::SysMsgEntry()
{
    ccAISysMsgEntry(this, &sysMsg);
}

void ccAI::SysMsgWithdrawal()
{
    ccAISysMsgWithdrawal(sysMsg.id);
}

// Returns the last skill or item result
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
#ifdef VERSION_JP
                if (((ccSpcChar*)bodyPtr)->CheckAction(5)) {
                    ((ccSpcChar*)bodyPtr)->actNum = 1;
                    n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                    if (m->sender != n) {
                        ccAISysMsgSend(0x10002, -1, n, m->sender, 0, 0);
                    }
                }
#elif defined(VERSION_US)
                if (((ccSpcChar*)bodyPtr)->partyFlag) {
                    if (((ccSpcChar*)bodyPtr)->CheckAction(5)) {
                        ((ccSpcChar*)bodyPtr)->actNum = 1;
                        if (!of) {
                            ccAISysMsgSend(0x10002, -1, sysMsg.id, m->sender, 0, 0);
                        }
                    }
                }
#else
                if (((ccSpcChar*)bodyPtr)->partyFlag && ((ccSpcChar*)bodyPtr)->CheckAction(5)) {
                    ((ccSpcChar*)bodyPtr)->actNum = 1;
                    if (!of) {
                        ccAISysMsgSend(0x10002, -1, sysMsg.id, m->sender, 0, 0);
                    }
                }
#endif
                break;
            case 7:
#ifdef VERSION_JP
                ((ccSpcChar*)bodyPtr)->TransferOut();
                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                if (m->sender != n) {
                    ccAISysMsgSend(0x10002, -1, n, m->sender, 0, 0);
                }
#else
                if (((ccSpcChar*)bodyPtr)->partyFlag) {
                    ((ccSpcChar*)bodyPtr)->TransferOut();
                    if (!of) {
                        ccAISysMsgSend(0x10002, -1, sysMsg.id, m->sender, 0, 0);
                    }
                }
                break;
            case 23:
            case 24:
#endif
                break;
            }
            break;
        case 0x10000:
#ifdef VERSION_JP
            switch (m->name & 0xFFFF) {
            case 0:
                break;
            case 1:
                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                ccAISysMsgSend(0x10003, -1, n, m->sender, 0, 0);
                break;
            case 4:
                n = ((ccSpcChar*)bodyPtr)->CheckSysMsgID();
                if (mode == 1 || mode == 2) {
                    if (n != m->sender) {
                        ChangeMode(5, 0);
                        if (!navi.finishFlag) {
                            navi.finishFlag = 1;
                        }

                        ccAISysMsgSend(0x10002, -1, n, m->sender, 0, 0);
                    }
                }
                else {
                    ccAISysMsgSend(0x10003, -1, n, m->sender, 0, 0);
                }
                break;
            }
#else
            if (!ocarinaUseFlag) {
                switch (m->name & 0xFFFF) {
                case 1:
                    ccAISysMsgSend(0x10003, -1, sysMsg.id, m->sender, 0, 0);
                    break;
                case 4:
                    if (mode == 1 || mode == 2) {
                        if (!of) {
#ifdef VERSION_US
                            ChangeMode(5, 0);
#else
                            ChangeMode(6, 0);
#endif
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
                        // Always true: one-bit flag vs -1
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
                    if (bodyPtr->HP < bodyPtr->GetMaxHP() / 3 && !(CheckSkillMask() & 4)) {
                        if (GhostOf((ccSpcChar*)bodyPtr) == 0) {
                            ChatMessageHealPlz();
                        }

                        ccAISysMsgSendP(0x10016, -1, m->sender, m->receiver, 0, (rand() >> 3) % 3 * 11 + 500, -1, m->pointer);
                    }
                    break;
                }
            }
#endif
            break;
        case 0x20000:
#ifdef VERSION_JP
            n = m->name & 0xFFFF;
            tp = ccAISysMsgCheckEntryChar(n);
            UseSkill(SearchHealSkill(tp), tp);
            if (chatCmd == 16 && game->inBattle != 1) {
                skillMask = 0;
                chatCmd = -1;
                chatCmdFlag = 0;
            }
#elif defined(VERSION_US)
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                result = UseSkill(SearchHealSkill(tp), tp);
                if (result == -1) {
                    ccAISysMsgSend(m->name, m->state, m->sender, m->receiver, m->priority, 45);
                }
                else if (result == 1) {
                    if (sysMsg.id != n) {
                        ChatMessageHealStart();
                    }
                }

                if (chatCmd == 16 && game->inBattle != 1) {
                    skillMask = 0;
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
#else
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                int dead = tp->condition.dead;
                if ((dead == 0 || dead == 5) && tp->HP != tp->GetMaxHP()) {
                    result = UseSkill(SearchHealSkill(tp), tp);
                    if (result == -1) {
                        ccAISysMsgSend(m->name, m->state, m->sender, m->receiver, m->priority, 45);
                    }
                    else if (result == 1 && sysMsg.id != n) {
                        ChatMessageHealStart();
                    }
                }
            }
#endif
            break;
        case 0x30000:
#ifdef VERSION_JP
            n = m->name & 0xFFFF;
            tp = ccAISysMsgCheckEntryChar(n);
            UseSkill(0xB2, tp);
            if (chatCmd == 16 && game->inBattle != 1) {
                skillMask = 0;
                chatCmd = -1;
                chatCmdFlag = 0;
            }
#elif defined(VERSION_US)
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
#else
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                int dead = tp->condition.dead;
                if ((dead == 0 || dead == 5) && CheckConditionMinus(tp, -1)) {
                    result = UseSkill(0xB2, tp);
                    if (result == -1) {
                        ccAISysMsgSend(m->name, m->state, m->sender, m->receiver, m->priority, 45);
                    }
                    else if (result == 1 && sysMsg.id != n) {
                        ChatMessageCureStart();
                    }
                }
            }
#endif
            break;
        case 0x40000:
#ifdef VERSION_JP
            n = m->name & 0xFFFF;
            tp = ccAISysMsgCheckEntryChar(n);
            UseSkill(0xB3, tp);
            if (chatCmd == 16 && game->inBattle != 1) {
                skillMask = 0;
                chatCmd = -1;
                chatCmdFlag = 0;
            }
#elif defined(VERSION_US)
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
#else
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                int dead = tp->condition.dead;
                if ((dead == 0 || dead == 5) && CheckConditionMinus(tp, -2)) {
                    result = UseSkill(0xB3, tp);
                    if (result == -1) {
                        ccAISysMsgSend(m->name, m->state, m->sender, m->receiver, m->priority, 45);
                    }
                    else if (result == 1 && sysMsg.id != n) {
                        ChatMessageCureStart();
                    }
                }
            }
#endif
            break;
        case 0x50000:
#ifdef VERSION_JP
            n = m->name & 0xFFFF;
            tp = ccAISysMsgCheckEntryChar(n);
            UseSkill(0xB4, tp);
            if (chatCmd == 16 && game->inBattle != 1) {
                skillMask = 0;
                chatCmd = -1;
                chatCmdFlag = 0;
            }
#elif defined(VERSION_US)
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
#else
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                int dead;
                if ((dead = tp->condition.dead) == 2 || dead == 3 || dead == 4) {
                    result = UseSkill(0xB4, tp);
                    if (result == -1) {
                        ccAISysMsgSend(m->name, m->state, m->sender, m->receiver, m->priority, 45);
                    }
                    else if (result == 1 && sysMsg.id != n) {
                        ChatMessageResurrectStart();
                    }
                }
            }
#endif
            break;
        case 0x60000:
#ifdef VERSION_JP
            UseSkill(m->param, (ccChar*)m->pointer);
            if ((chatCmd == 18 || chatCmd == 17) && game->inBattle != 1) {
                skillMask = 0;
                chatCmd = -1;
                chatCmdFlag = 0;
            }
#elif defined(VERSION_US)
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
#else
            if (!ocarinaUseFlag) {
                tp = (ccChar*)m->pointer;
                // Skip targets the skill cannot help
                if (m->param == 0xB4) {
                    int dead = tp->condition.dead;
                    if (dead != 2 && dead != 3 && dead != 4) {
                        break;
                    }
                }
                else {
                    int dead = tp->condition.dead;
                    if ((dead != 0 && dead != 5) || ((ccGetSkillParam(m->param)->type & 0x40000) && tp->HP == tp->GetMaxHP())
                        || (m->param == 0xB2 && !CheckConditionMinus(tp, -1)) || (m->param == 0xB3 && !CheckConditionMinus(tp, -2))) {
                        break;
                    }
                }

                result = UseSkill(m->param, tp);
                if (result == -1) {
                    ccAISysMsgSendP(m->name, m->state, m->sender, m->receiver, m->priority, 45, m->param, m->pointer);
                }

                if (chatCmd == 17 && game->inBattle != 1) {
                    if (strategy == 3) {
                        selfFlag = 1;
                        skillMask = 4;
                    }
                    else {
                        skillMask = 0;
                    }

                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
#endif
            break;
        case 0x70000:
#ifdef VERSION_JP
            UseItem(m->param, (ccChar*)m->pointer);
            if (chatCmd == 16 && game->inBattle != 1) {
                skillMask = 0;
                chatCmd = -1;
                chatCmdFlag = 0;
            }
#elif defined(VERSION_US)
            if (!ocarinaUseFlag) {
                result = UseItem(m->param, (ccChar*)m->pointer);
                if (chatCmd == 16 && game->inBattle != 1) {
                    skillMask = 0;
                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
#else
            if (!ocarinaUseFlag) {
                tp = (ccChar*)m->pointer;
                if (ccGetItemParam(m->param)->skillID == 0xB4) {
                    int dead = tp->condition.dead;
                    if (dead != 2 && dead != 3 && dead != 4) {
                        break;
                    }
                }
                else {
                    int s;
                    int dead = tp->condition.dead;
                    if ((dead != 0 && dead != 5)
                        || ((s = ccGetItemParam(m->param)->skillID) != -1 && (ccGetSkillParam(s)->type & 0x40000) && tp->HP == tp->GetMaxHP())
                        || (ccGetItemParam(m->param)->skillID == 0xB2 && !CheckConditionMinus(tp, -1))
                        || (ccGetItemParam(m->param)->skillID == 0xB3 && !CheckConditionMinus(tp, -2))) {
                        break;
                    }
                }

                result = UseItem(m->param, tp);
                if (chatCmd == 17 && game->inBattle != 1) {
                    if (strategy == 3) {
                        selfFlag = 1;
                        skillMask = 4;
                    }
                    else {
                        skillMask = 0;
                    }

                    chatCmd = -1;
                    chatCmdFlag = 0;
                }
            }
#endif
            break;
        case 0x80000:
        case 0x90000:
        case 0xA0000:
        case 0xB0000:
#ifdef VERSION_JP
            n = m->name & 0xFFFF;
            tp = ccAISysMsgCheckEntryChar(n);
            UseItem(m->param, tp);
            if (chatCmd == 16 && game->inBattle != 1) {
                skillMask = 0;
                chatCmd = -1;
                chatCmdFlag = 0;
            }
            break;
#elif defined(VERSION_US)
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
#else
            if (!ocarinaUseFlag) {
                n = m->name & 0xFFFF;
                tp = ccAISysMsgCheckEntryChar(n);
                if ((m->name & 0xFFFF0000) == 0xB0000) {
                    int dead = tp->condition.dead;
                    if (dead != 2 && dead != 3 && dead != 4) {
                        break;
                    }
                }
                else {
                    int dead = tp->condition.dead;
                    if ((dead != 0 && dead != 5) || ((m->name & 0xFFFF0000) == 0x80000 && tp->HP == tp->GetMaxHP())
                        || ((m->name & 0xFFFF0000) == 0x90000 && !CheckConditionMinus(tp, -1)) || ((m->name & 0xFFFF0000) == 0xA0000 && !CheckConditionMinus(tp, -2))) {
                        break;
                    }
                }

                result = UseItem(m->param, tp);
            }
            break;
        case 0xC0000:
            break;
#endif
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

// Drains the queue without acting
int ccAI::ReadSysMsg2()
{
    ccAISysMsg* m;
#ifndef VERSION_JP
    int of;
#endif
    int result;
#ifndef VERSION_JP
    ccChar* sp;
#endif
    result = 0;
#ifndef VERSION_JP
    of = 0;
#endif
    while (sysMsg.msgNum) {
#ifndef VERSION_JP
        m = &sysMsg.msgBuff[sysMsg.msgTop];

        if (m->sender == sysMsg.id) {
            of = 1;
        }

        sp = ccAISysMsgCheckEntryChar(m->sender);
#endif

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (spcBattleCondition == 5) {
        if (battleFlag) {
            battleFlag = 0;
        }

        damageMax = 0;
    }
#endif

    return result;
}

ccAISystem::ccAISystem()
{
    int i;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    time = 1800;
#else
    time = 0;
#endif
    entryNum = 0;
    nextID = 0;
    historyTop = 0;

#ifdef VERSION_JP
    for (i = 0; i < 50; i++) {
        msgBuff[i].name = -1;
    }

    for (i = 0; i < 50; i++) {
        msgHistory[i].name = -1;
    }
#else
    ocarinaUseFlag = 0;

    for (i = 0; i < 16; i++) {
        msgBuff[i].state = 0;
        msgBuff[i].name = -1;
    }

    for (i = 0; i < 16; i++) {
        msgHistory[i].name = -1;
    }
#endif

    for (i = 0; i < 5; i++) {
        entry[i] = 0;
    }
}

// Returns the ID, or -1 when full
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
        if (entry[j]) {
            if (entry[j]->id == nextID) {
                nextID++;
                nextID &= 0x7FFF;
                goto retry;
            }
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

#ifdef VERSION_US
static inline ccAI* FindMessageSender(ccAISystem* system, int sender, int& slot)
{
    int index = 0;
    slot = -1;

    while (index < 5) {
        if (system->entry[index] && system->entry[index]->id == sender) {
            slot = index;
            return system->entryAI[slot];
        }
        ++index;
    }

    return 0;
}

// Receiver 0xFFFF broadcasts; -1 if not due or sender gone
#elif defined(VERSION_KR) || defined(VERSION_PAL)
static inline ccAI* FindMessageSender(ccAISystem* system, unsigned short sender, int& slot)
{
    int s = sender;
    int index;
    slot = -1;

    for (index = 0; index < 5; ++index) {
        if (system->entry[index] && system->entry[index]->id == s) {
            slot = index;
            return system->entryAI[slot];
        }
    }

    return 0;
}

// Receiver 0xFFFF broadcasts; -1 if not due or sender gone
#endif
int ccAISystem::SendMessage(ccAISysMsg* m)
{
    int i;
    int result;
    result = 0;
#ifdef VERSION_US
    i = m->sender;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    unsigned short sid = m->sender;
#endif

    if (m->deliveryTime != Time()) {
        return -1;
    }

#ifdef VERSION_JP
    if (!EntryAI(m->sender)) {
        m->name = -1;
        return -1;
    }
#elif defined(VERSION_US)
    // FAKEMATCH
    if (!FindMessageSender(this, i, i)) {
        m->name = -1;
        m->state = 0;
        return -1;
    }
#else
    // FAKEMATCH
    if (!FindMessageSender(this, sid, i)) {
        m->name = -1;
        m->state = 0;
        return -1;
    }
#endif

    if (m->priority) {
        if (m->receiver == 0xFFFF) {
            for (i = 0; i < 5; i++) {
                if (entry[i]) {
                    if (ccAISysMsgReceiveTop(entry[i], m)) {
                        result = 1;
                    }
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
                if (entry[i]) {
                    if (ccAISysMsgReceiveTail(entry[i], m)) {
                        result = 1;
                    }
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
        msgHistory[historyTop] = *m;
#ifdef VERSION_JP
        if (++historyTop >= 50) {
            historyTop = 0;
        }
#else
        if (++historyTop >= 16) {
            historyTop = 0;
        }
#endif
    }

    m->name = -1;
#ifndef VERSION_JP
    m->state = 0;
#endif

    return result;
}

// Searches the last t ticks; -1 searches all
ccAISysMsg* ccAISystem::SearchHistoryMessage(unsigned int n, int t)
{
    int i;
    int c;
    unsigned int e;

    if (t == -1) {
#ifdef VERSION_JP
        for (i = 0; i < 50; i++) {
            if (msgHistory[i].name == n) {
                return &msgHistory[i];
            }
        }
#else
        for (i = 0; i < 16; i++) {
            if (msgHistory[i].name == n) {
                return &msgHistory[i];
            }
        }
#endif
    }
    else {
        e = time - t;
        i = historyTop - 1;
        if (i < 0) {
#ifdef VERSION_JP
            i = 49;
#else
            i = 15;
#endif
        }
        c = 0;

        while (msgHistory[i].deliveryTime >= e) {
            if (msgHistory[i].name == n) {
                return &msgHistory[i];
            }
            if (--i < 0) {
#ifdef VERSION_JP
                i = 49;
#else
                i = 15;
#endif
            }

#ifdef VERSION_JP
            if (++c > 49) {
                break;
            }
#else
            if (++c > 15) {
                break;
            }
#endif
        }
    }

    return 0;
}

// Also matches p, and ptr if given
ccAISysMsg* ccAISystem::SearchHistoryMessageP(unsigned int n, int p, int t, void* ptr)
{
    int i;
    int c;
    unsigned int e;

    if (t == -1) {
#ifdef VERSION_JP
        for (i = 0; i < 50; i++) {
            if (msgHistory[i].name == n && msgHistory[i].param == p) {
                if (msgHistory[i].pointer == ptr) {
                    return &msgHistory[i];
                }
            }
        }
#else
        for (i = 0; i < 16; i++) {
            if (msgHistory[i].name == n && msgHistory[i].param == p) {
                if (!ptr || msgHistory[i].pointer == ptr) {
                    return &msgHistory[i];
                }
            }
        }
#endif
    }
    else {
        e = time - t;
        i = historyTop - 1;
        if (i < 0) {
#ifdef VERSION_JP
            i = 49;
#else
            i = 15;
#endif
        }
        c = 0;

        while (msgHistory[i].deliveryTime >= e) {
            if (msgHistory[i].name == n && msgHistory[i].param == p) {
#ifdef VERSION_JP
                if (msgHistory[i].pointer == ptr) {
                    return &msgHistory[i];
                }
#else
                if (!ptr || msgHistory[i].pointer == ptr) {
                    return &msgHistory[i];
                }
#endif
            }
            if (--i < 0) {
#ifdef VERSION_JP
                i = 49;
#else
                i = 15;
#endif
            }

#ifdef VERSION_JP
            if (++c > 49) {
                break;
            }
#else
            if (++c > 15) {
                break;
            }
#endif
        }
    }

    return 0;
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
// A queued skill or item message for r whose skill has type 2
ccAISysMsg* ccAISystem::SearchDelayMessageBuff(unsigned short r)
{
    int i;
    int sid;

    for (i = 0; i < 16; i++) {
        if (msgBuff[i].state) {
            if ((msgBuff[i].name & 0xFFFF0000) == 0x60000 && msgBuff[i].receiver == r && ccSkillCheckType(msgBuff[i].param) == 2) {
                return &msgBuff[i];
            }

            if ((msgBuff[i].name & 0xFFFF0000) == 0x70000 && msgBuff[i].receiver == r) {
                if ((sid = ccGetItemParam(msgBuff[i].param)->skillID) == -1) {
                    continue;
                }

                if (ccSkillCheckType(sid) == 2) {
                    return &msgBuff[i];
                }
            }
        }
    }

    return 0;
}

// A queued skill or item message for r whose skill has type -2
ccAISysMsg* ccAISystem::SearchDelayMessageDebuff(unsigned short r)
{
    int i;
    int sid;

    for (i = 0; i < 16; i++) {
        if (msgBuff[i].state) {
            if ((msgBuff[i].name & 0xFFFF0000) == 0x60000 && msgBuff[i].receiver == r && ccSkillCheckType(msgBuff[i].param) == -2) {
                return &msgBuff[i];
            }

            if ((msgBuff[i].name & 0xFFFF0000) == 0x70000 && msgBuff[i].receiver == r) {
                if ((sid = ccGetItemParam(msgBuff[i].param)->skillID) == -1) {
                    continue;
                }

                if (ccSkillCheckType(sid) == -2) {
                    return &msgBuff[i];
                }
            }
        }
    }

    return 0;
}

// As SearchDelayMessageBuff, then through the history (the last t ticks, or all for -1)
ccAISysMsg* ccAISystem::SearchMessageBuff(unsigned short r, int t)
{
    for (int i = 0; i < 16; i++) {
        if (msgBuff[i].state) {
            if ((msgBuff[i].name & 0xFFFF0000) == 0x60000 && msgBuff[i].receiver == r && ccSkillCheckType(msgBuff[i].param) == 2) {
                return &msgBuff[i];
            }

            if ((msgBuff[i].name & 0xFFFF0000) == 0x70000 && msgBuff[i].receiver == r) {
                int sid = ccGetItemParam(msgBuff[i].param)->skillID;
                if (sid == -1) {
                    continue;
                }

                if (ccSkillCheckType(sid) == 2) {
                    return &msgBuff[i];
                }
            }
        }
    }

    if (t == -1) {
        for (int i = 0; i < 16; i++) {
            if ((msgHistory[i].name & 0xFFFF0000) == 0x60000 && msgHistory[i].receiver == r && ccSkillCheckType(msgHistory[i].param) == 2) {
                return &msgHistory[i];
            }

            if ((msgHistory[i].name & 0xFFFF0000) == 0x70000 && msgHistory[i].receiver == r) {
                int sid = ccGetItemParam(msgHistory[i].param)->skillID;
                if (sid == -1) {
                    continue;
                }

                if (ccSkillCheckType(sid) == 2) {
                    return &msgHistory[i];
                }
            }
        }
    }
    else {
        unsigned int e;
        int i;
        int c;

        e = time - t;
        i = historyTop - 1;
        if (i < 0) {
            i = 15;
        }
        c = 0;

        while (msgHistory[i].deliveryTime >= e) {
            if ((msgHistory[i].name & 0xFFFF0000) == 0x60000 && msgHistory[i].receiver == r && ccSkillCheckType(msgHistory[i].param) == 2) {
                return &msgHistory[i];
            }

            if ((msgHistory[i].name & 0xFFFF0000) == 0x70000 && msgHistory[i].receiver == r) {
                int sid = ccGetItemParam(msgHistory[i].param)->skillID;
                if (sid == -1) {
                    continue;
                }

                if (ccSkillCheckType(sid) == 2) {
                    return &msgHistory[i];
                }
            }
            if (--i < 0) {
                i = 15;
            }
            if (++c > 15) {
                break;
            }
        }
    }

    return 0;
}

ccAISysMsg* ccAISystem::SearchMessageResurrect(unsigned short tid, unsigned short rid, int t)
{
    for (int i = 0; i < 16; i++) {
        if (msgBuff[i].state) {
            if ((msgBuff[i].name & 0xFFFF0000) == 0x50000 && (tid == 0xFFFF || (msgBuff[i].name & 0xFFFF) == tid) && (rid == 0xFFFF || msgBuff[i].receiver == rid)) {
                return &msgBuff[i];
            }

            if ((msgBuff[i].name & 0xFFFF0000) == 0xB0000 && (tid == 0xFFFF || (msgBuff[i].name & 0xFFFF) == tid) && (rid == 0xFFFF || msgBuff[i].receiver == rid)) {
                return &msgBuff[i];
            }

            if ((msgBuff[i].name & 0xFFFF0000) == 0x60000 && msgBuff[i].param == 180 && (tid == 0xFFFF || (msgBuff[i].name & 0xFFFF) == tid)
                && (rid == 0xFFFF || msgBuff[i].receiver == rid)) {
                return &msgBuff[i];
            }

            if ((msgBuff[i].name & 0xFFFF0000) == 0x70000 && ccGetItemParam(msgBuff[i].param)->skillID == 180 && (tid == 0xFFFF || (msgBuff[i].name & 0xFFFF) == tid)
                && (rid == 0xFFFF || msgBuff[i].receiver == rid)) {
                return &msgBuff[i];
            }
        }
    }

    if (t == -1) {
        for (int i = 0; i < 16; i++) {
            if ((msgHistory[i].name & 0xFFFF0000) == 0x50000 && (tid == 0xFFFF || (msgHistory[i].name & 0xFFFF) == tid) && (rid == 0xFFFF || msgHistory[i].receiver == rid)) {
                return &msgHistory[i];
            }

            if ((msgHistory[i].name & 0xFFFF0000) == 0xB0000 && (tid == 0xFFFF || (msgHistory[i].name & 0xFFFF) == tid) && (rid == 0xFFFF || msgHistory[i].receiver == rid)) {
                return &msgHistory[i];
            }

            if ((msgHistory[i].name & 0xFFFF0000) == 0x60000 && msgHistory[i].param == 180 && (tid == 0xFFFF || (msgHistory[i].name & 0xFFFF) == tid)
                && (rid == 0xFFFF || msgHistory[i].receiver == rid)) {
                return &msgHistory[i];
            }

            if ((msgHistory[i].name & 0xFFFF0000) == 0x70000 && ccGetItemParam(msgHistory[i].param)->skillID == 180 && (tid == 0xFFFF || (msgHistory[i].name & 0xFFFF) == tid)
                && (rid == 0xFFFF || msgHistory[i].receiver == rid)) {
                return &msgHistory[i];
            }
        }
    }
    else {
        unsigned int e;
        int i;
        int c;

        e = time - t;
        i = historyTop - 1;
        if (i < 0) {
            i = 15;
        }
        c = 0;

        while (msgHistory[i].deliveryTime >= e) {
            if ((msgHistory[i].name & 0xFFFF0000) == 0x50000 && (tid == 0xFFFF || (msgHistory[i].name & 0xFFFF) == tid) && (rid == 0xFFFF || msgHistory[i].receiver == rid)) {
                return &msgHistory[i];
            }

            if ((msgHistory[i].name & 0xFFFF0000) == 0xB0000 && (tid == 0xFFFF || (msgHistory[i].name & 0xFFFF) == tid) && (rid == 0xFFFF || msgHistory[i].receiver == rid)) {
                return &msgHistory[i];
            }

            if ((msgHistory[i].name & 0xFFFF0000) == 0x60000 && msgHistory[i].param == 180 && (tid == 0xFFFF || (msgHistory[i].name & 0xFFFF) == tid)
                && (rid == 0xFFFF || msgHistory[i].receiver == rid)) {
                return &msgHistory[i];
            }

            if ((msgHistory[i].name & 0xFFFF0000) == 0x70000 && ccGetItemParam(msgHistory[i].param)->skillID == 180 && (tid == 0xFFFF || (msgHistory[i].name & 0xFFFF) == tid)
                && (rid == 0xFFFF || msgHistory[i].receiver == rid)) {
                return &msgHistory[i];
            }
            if (--i < 0) {
                i = 15;
            }
            if (++c > 15) {
                break;
            }
        }
    }

    return 0;
}

// A queued or delivered message of class n (name's high 16 bits) with parameter p
ccAISysMsg* ccAISystem::SearchMessageUseSomething(int n, int p, int t)
{
    for (int i = 0; i < 16; i++) {
        if (msgBuff[i].state && (msgBuff[i].name & 0xFFFF0000) == n && msgBuff[i].param == p) {
            return &msgBuff[i];
        }
    }

    if (t == -1) {
        for (int i = 0; i < 16; i++) {
            if ((msgHistory[i].name & 0xFFFF0000) == n && msgHistory[i].param == p) {
                return &msgHistory[i];
            }
        }
    }
    else {
        unsigned int e;
        int i;
        int c;

        e = time - t;
        i = historyTop - 1;
        if (i < 0) {
            i = 15;
        }
        c = 0;

        while (msgHistory[i].deliveryTime >= e) {
            if ((msgHistory[i].name & 0xFFFF0000) == n && msgHistory[i].param == p) {
                return &msgHistory[i];
            }
            if (--i < 0) {
                i = 15;
            }
            if (++c > 15) {
                break;
            }
        }
    }

    return 0;
}
#endif

// Sums damage reports (0x10008) on p in the last t ticks
int ccAISystem::CalcEstimateDamage(ccChar* p, int t)
{
    int i;
    int c;
    int result;
    unsigned int e;

    result = 0;

    if (t == -1) {
#ifdef VERSION_JP
        for (i = 0; i < 50; i++) {
            if (msgHistory[i].name == 0x10008 && msgHistory[i].pointer == p) {
                result += msgHistory[i].param;
            }
        }
#else
        for (i = 0; i < 16; i++) {
            if (msgHistory[i].name == 0x10008 && msgHistory[i].pointer == p) {
                result += msgHistory[i].param;
            }
        }
#endif
    }
    else {
        e = time - t;
        i = historyTop - 1;
        if (i < 0) {
#ifdef VERSION_JP
            i = 49;
#else
            i = 15;
#endif
        }
        c = 0;

        while (msgHistory[i].deliveryTime >= e) {
            if (msgHistory[i].name == 0x10008 && msgHistory[i].pointer == p) {
                result += msgHistory[i].param;
            }
            if (--i < 0) {
#ifdef VERSION_JP
                i = 49;
#else
                i = 15;
#endif
            }

#ifdef VERSION_JP
            if (++c > 49) {
                break;
            }
#else
            if (++c > 15) {
                break;
            }
#endif
        }
    }

    return result;
}

// Retail does not inline this
#pragma dont_inline on
#ifndef VERSION_JP
// Sender or receiver 0xFFFF matches any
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
#endif
#pragma dont_inline reset

void ccThAISystem(void* data)
{
    ccTscb* tsm = (ccTscb*)data;
    tsm->name = "AI_SYSTEM";
    SetDeleteFunc(tsm, ccThAISystemDelete, 0);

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

// Pushes to the front; drops the oldest when full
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

#ifdef VERSION_JP
int ccAISysMsgSend(int name, short state, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime)
#else
int ccAISysMsgSend(int name, short, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime)
#endif
{
    ccAISysMsg* msg;

    msg = ccAISys->NewMessage();
    if (msg) {
        msg->name = name;
        msg->param = 0;

#ifdef VERSION_JP
        msg->state = state;
#endif

        msg->sender = sender;
        msg->receiver = receiver;
        msg->priority = priority;
        msg->deliveryTime = delayTime + ccAISys->Time();
        return ccAISys->SendMessage(msg);
    }

    return -1;
}

#ifdef VERSION_JP
int ccAISysMsgSendP(int name, short state, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, int param, void* ptr)
#else
int ccAISysMsgSendP(int name, short, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, int param, void* ptr)
#endif
{
    ccAISysMsg* msg;

    msg = ccAISys->NewMessage();
    if (msg) {
        msg->name = name;
        msg->param = param;
        msg->pointer = ptr;

#ifdef VERSION_JP
        msg->state = state;
#endif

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

#ifdef VERSION_JP
ccAISysMsg* ccAISysMsgSearchHistory(unsigned int n, int t)
{
    return ccAISys->SearchHistoryMessage(n, t);
}

ccAISysMsg* ccAISysMsgSearchDelay(unsigned int n)
{
    return ccAISys->SearchQueued(n);
}
#else
#ifndef VERSION_US
ccAISysMsg* ccAISysMsgSearchDelayBuff(unsigned short r)
{
    return ccAISys->SearchDelayMessageBuff(r);
}

ccAISysMsg* ccAISysMsgSearchDelayDebuff(unsigned short r)
{
    return ccAISys->SearchDelayMessageDebuff(r);
}

ccAISysMsg* ccAISysMsgSearchBuff(unsigned short r, int t)
{
    return ccAISys->SearchMessageBuff(r, t);
}
#endif

int ccAISysMsgDeleteDelay(unsigned int n, unsigned short s, unsigned short r)
{
    return ccAISys->DeleteDelayMessage(n, s, r);
}
#endif

// Returns 0 when normal behaviour continues
int ccAI::ChatCommandExecute()
{
    ccChar* tp;
    ccSpcChar* bp;
    ccCondition* cp;

    if (chatCmdFlag != 2 && chatCmdFlag != 1) {
        return 0;
    }

    bp = (ccSpcChar*)bodyPtr;
    cp = bp->GetCondition();

    if (bp->partyFlag != 1) {
        return 0;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (mode == 7) {
        return 0;
    }
#else
    if (mode == 6) {
        return 0;
    }
#endif

    if (cp->confusion || cp->sleep || cp->charm || cp->hold || cp->paralysis) {
        return 0;
    }

    if (goBackFlag) {
        return 0;
    }

    switch (chatCmd) {
    case 11:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (targetPtr != targetPtrAssign || mode != 3) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            if (!bp->skillID) {
                targetFlag = 1;
                targetPtr = targetPtrAssign;
                if (bp->CheckAction(0)) {
                    bp->targetChar = targetPtr;
                }
                ChangeMode(3, 0);
            }
        }
#else
        if (targetPtr != targetPtrCCmd || mode != 3) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }

            if (!bp->skillID) {
                targetFlag = 1;
                targetPtr = targetPtrCCmd;

#ifdef VERSION_JP
                bp->targetChar = targetPtr;
#else
                if (bp->CheckAction(0)) {
                    bp->targetChar = targetPtr;
                }
#endif

                ChangeMode(3, 0);
            }
        }
#endif
        break;

    case 2:
    case 8:
        tp = (getPartyMenberChar(0))->GetTargetChar();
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
            if ((!followSW || !goBackFlag) && mode != 6) {
                targetFlag = 0;
                followSW = 0;
                targetPtr = 0;
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }
            if (mode != 1 && mode != 2 && mode != 6) {
                ChangeMode(1, 0);
            }
#else
            if ((!followSW || !goBackFlag) && mode != 5) {
                targetFlag = 0;
                followSW = 0;
                targetPtr = 0;
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }

#ifdef VERSION_US
            if (mode != 1 && mode != 2 && mode != 5) {
                ChangeMode(1, 0);
            }
#endif
#endif
        }
        return 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    case 14:
        // Strategy 6 holds position in battle
        if (game->inBattle == 1 && strategy == 6) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }

            if ((!followSW || !goBackFlag) && mode != 4) {
                targetFlag = 0;
                followSW = 0;
                targetPtr = 0;
                bp->moveFlag = 0;
                bp->runFlag = 0;
            }

            if (mode != 4) {
                ChangeMode(4, 0);
            }
            return 0;
        }
        break;
#endif

    case 5:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (mode != 5) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }
            if (!bp->skillID) {
                ChangeMode(5, 0);
                navi.finishFlag = 1;
                targetFlag = 1;
                targetPtr = targetPtrCCmd;
                if (bp->CheckAction(0)) {
                    bp->targetChar = targetPtr;
                }
                targetPtrCCmd = 0;
            }
        }
#else
        if (mode != 4) {
            if (bp->skillID == 1) {
                StopNormalAttack();
            }

            if (!bp->skillID) {
                ChangeMode(4, 0);

                navi.finishFlag = 1;

                targetFlag = 1;
                targetPtr = targetPtrCCmd;

#ifdef VERSION_JP
                bp->targetChar = targetPtr;
#else
                if (bp->CheckAction(0)) {
                    bp->targetChar = targetPtr;
                }
#endif
            }
        }
#endif
        else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (targetPtrCCmd && targetPtr != targetPtrCCmd) {
                navi.finishFlag = 1;
                targetFlag = 1;
                targetPtr = targetPtrCCmd;
                if (bp->CheckAction(0)) {
                    bp->targetChar = targetPtr;
                }
                targetPtrCCmd = 0;
            }
#else
            if (targetPtr != targetPtrCCmd) {
                navi.finishFlag = 1;

                targetFlag = 1;
                targetPtr = targetPtrCCmd;

#ifdef VERSION_JP
                bp->targetChar = targetPtr;
#else
                if (bp->CheckAction(0)) {
                    bp->targetChar = targetPtr;
                }
#endif
            }
#endif

            if (ccCheckTarget(targetPtr) == 0) {
                navi.finishFlag = 1;

                targetFlag = 0;
                targetPtr = 0;

#ifdef VERSION_JP
                bp->targetChar = 0;
#else
                if (bp->CheckAction(0)) {
                    bp->targetChar = 0;
                }
#endif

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

        if (!bp->skillID) {
            if (UseItem(chatCmdItem, targetPtrCCmd)) {
                if (firstTime) {
                    firstTime = 0;
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                targetPtrCCmd = 0;
#endif

                return 0;
            }
        }
        break;
    case 19:
        // Ocarina, unless another member is using it

#ifndef VERSION_JP
        if (ocarinaUseFlag) {
            goto rejectOcarina;
        }
        if (eventMng->puppetShow == 1) {
            goto rejectOcarina;
        }
#endif

        if (ccAISys->SearchHistoryMessage(7, 90)) {
            goto rejectOcarina;
        }

        if (ccAISys->SearchQueued(7)) {
            goto rejectOcarina;
        }

        if (bp->skillID == 1) {
            StopNormalAttack();
        }

#ifdef VERSION_JP
        if (bp->skillID) {
            break;
        }

        ccUseItemRequest(bodyPtr, bodyPtr, 0xD0001);

        ConsumeItemList(0xD0001);

        ChatMessageUseOcarina();

        if (!plw.pw->ai->manualSW) {
            plw.pw->ManualModeAI(0);
        }

        ccAISysMsgSend(6, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), 0xFFFF, 0, 1);
        ccAISysMsgSend(7, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), 0xFFFF, 0, 50);
#elif defined(VERSION_US)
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
        break;
#else
        if (!ccMenu->boxOpen && ccMenu->CheckMenuType() == -1 && !bp->skillID && bp->CheckAction(0)) {
            ccUseItemRequest(bodyPtr, bodyPtr, 0xD0001, 0);
            if (!ConsumeItemList(0xD0001)) {
                ChatMessageUseLastItem(0xD0001);
            }
            else {
                ChatMessageUseOcarina();
            }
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
        break;
#endif

    rejectOcarina:
        chatCmd = -1;
        chatCmdFlag = 0;
#ifdef VERSION_JP
        return 0;
#else
        break;
#endif
    }

    return 1;
}

#ifdef VERSION_JP
inline void ccAI::ChatMessageStandbyAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdStandbyAcceptMessages[bp->base->id], 0);
    }
}
#else
// Returns the kind of line, 0 for none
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
            a = tp->CheckCharAttribute(0);

            if (a != -1 && ((rand() >> 3) & 1)) {
                ChatMessageAttributeFollow(a);
                result = 4;
                return result;
            }

            if (CountTargetInArea(0xE0, 1000.0f) > 5) {
#ifdef VERSION_US
                if (n == 3 || (unsigned int)(n - 9) <= 3 || n == 15) {
                    ChatMessageALotOfEnemy();
                    result = 5;
                    return result;
                }
#else
                if (n == 3 || (unsigned int)(n - 9) <= 3 || n == 15 || (unsigned int)(n - 18) <= 1 || n == 20) {
                    ChatMessageALotOfEnemy();
                    result = 5;
                    return result;
                }
#endif
            }
            else {
                if (CountSkillType(tp, 0x20000)) {
#ifdef VERSION_US
                    if (n == 2 || (unsigned int)(n - 5) <= 1 || n == 9 || (unsigned int)(n - 13) <= 1 || n == 17) {
                        ChatMessageConditionModifyEnemy();
                        result = 6;
                        return result;
                    }
#else
                    if (n == 2 || (unsigned int)(n - 5) <= 1 || n == 9 || (unsigned int)(n - 13) <= 1 || (unsigned int)(n - 17) <= 2 || n == 20) {
                        ChatMessageConditionModifyEnemy();
                        result = 6;
                        return result;
                    }
#endif
                }
            }
        }
        if (!tp) {
            if (!(tp = targetPtr)) {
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

void ccAI::ChatMessageStandbyAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdStandbyAcceptMessages[MessageIndex()], 0, 0, 0);
    }
}

// Row in the per-character message tables
int ccAI::MessageIndex()
{
    int result;

    result = bodyPtr->base->id;

#ifdef VERSION_US
    if (result == 1 && saveData->talkNum[1]) {
        result = 18;
    }
#else
    if (result == 1 && saveData->CheckTalkNum(1)) {
        result = 21;
    }
#endif

    return result;
}
#endif

void ccAI::ChatMessageAccept()
{
    ccSpcChar* bp;
    int m;
    int n;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 7) {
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

#ifdef VERSION_JP
            ChatMessage(chatCmdAcceptMessages[bp->base->id][n], 0);
#else
            ChatMessage(chatCmdAcceptMessages[MessageIndex()][n], 0, 0, 0);
#endif
        }
    }
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
#pragma auto_inline off
#endif

#ifdef VERSION_JP
inline void ccAI::ChatMessageSkillAttackAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 7) {
            switch (chatCmd) {
            case 0:
                ChatMessage(chatCmdUseAllAttackSkillAcceptMessages[bp->base->id], 0);
                break;
            case 13:
                ChatMessage(chatCmdUsePhysicalSkillAcceptMessages[bp->base->id], 0);
                break;
            case 14:
                ChatMessage(chatCmdUseMagicSkillAcceptMessages[bp->base->id], 0);
                break;
            }
        }
    }
}
#else
void ccAI::ChatMessageSkillAttackAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        switch (chatCmd) {
        case 0:
            ChatMessage(chatCmdUseAllAttackSkillAcceptMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
            break;
        case 13:
            if ((rand() >> 3) & 7) {
                ChatMessage(chatCmdUsePhysicalSkillAcceptMessages[MessageIndex()], 0, 0, 0);
            }
            break;
        case 14:
            if ((rand() >> 3) & 7) {
                ChatMessage(chatCmdUseMagicSkillAcceptMessages[MessageIndex()], 0, 0, 0);
            }
            break;
        }
    }
}
#endif
#if defined(VERSION_KR) || defined(VERSION_PAL)
#pragma auto_inline reset
#endif

#ifdef VERSION_JP
inline void ccAI::ChatMessageNotUseSkillAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdNotUseSkillAcceptMessages[bp->base->id], 0);
    }
}

inline void ccAI::ChatMessageBuffAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdBuffAcceptMessages[bp->base->id], 0);
    }
}

inline void ccAI::ChatMessageDebuffAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdDebuffAcceptMessages[bp->base->id], 0);
    }
}
#else
void ccAI::ChatMessageNotUseSkillAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdNotUseSkillAcceptMessages[MessageIndex()], 0, 0, 0);
    }
}

void ccAI::ChatMessageBuffAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdBuffAcceptMessages[MessageIndex()], 0, 0, 0);
    }
}

void ccAI::ChatMessageDebuffAccept()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(chatCmdDebuffAcceptMessages[MessageIndex()], 0, 0, 0);
    }
}
#endif

void ccAI::ChatMessageHealStart()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 7) {
#ifdef VERSION_JP
            ChatMessage(chatCmdHealStartMessages[bp->base->id], 0);
#else
            ChatMessage(chatCmdHealStartMessages[MessageIndex()], 0, 0, 0);
#endif
        }
    }
}

void ccAI::ChatMessageCureStart()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 7) {
#ifdef VERSION_JP
            ChatMessage(chatCmdCureStartMessages[bp->base->id], 0);
#else
            ChatMessage(chatCmdCureStartMessages[MessageIndex()], 0, 0, 0);
#endif
        }
    }
}

void ccAI::ChatMessageResurrectStart()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 7) {
#ifdef VERSION_JP
            ChatMessage(chatCmdResurrectStartMessages[bp->base->id], 0);
#else
            ChatMessage(chatCmdResurrectStartMessages[MessageIndex()], 0, 0, 0);
#endif
        }
    }
}

void ccAI::ChatMessageOOM()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(shortOfSpMessages[bp->base->id], 0);
#else
        ChatMessage(shortOfSpMessages[MessageIndex()], 0, 0, 0);
#endif
    }
}

void ccAI::ChatMessageCanNot()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(chatCmdNothingDenyMessages[bp->base->id], 0);
#else
        ChatMessage(chatCmdNothingDenyMessages[MessageIndex()], 0, 0, 0);
#endif
    }
}

void ccAI::ChatMessageNoBattleModeDeny()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(chatCmdNoBattleModeDenyMessages[bp->base->id], 0);
#else
        ChatMessage(chatCmdNoBattleModeDenyMessages[MessageIndex()], 0, 0, 0);
#endif
    }
}

void ccAI::ChatMessageGhost()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 7) {
#ifdef VERSION_JP
            ChatMessage(chatCmdGhostDenyMessages[bp->base->id], 0);
#else
            ChatMessage(chatCmdGhostDenyMessages[MessageIndex()], 0, 0, 0);
#endif
        }
    }
}

void ccAI::ChatMessageConditionMinus()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(conditionRedMessages[bp->base->id], 0);
#else
        ChatMessage(conditionRedMessages[MessageIndex()], 0, 0, 0);
#endif
    }
}

#ifdef VERSION_JP
void ccAI::ChatMessageThanksHeal(ccChar* tp)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 7) {
            ChatMessage(thxHealMessages[bp->base->id], tp->base->name);
        }
    }
}
#else
void ccAI::ChatMessageThanksHeal(ccChar* tp, int hp)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 7) {
            ChatMessage(thxHealMessages[MessageIndex()], tp->base->name, 0, 0);
        }
    }

    if (hp > bp->HP / 2 || (CheckSkillMask() & 4)) {
        DeleteDelay(0x10016, sysMsg.id, sysMsg.id);
    }
}
#endif

void ccAI::ChatMessageThanksResurrect(ccChar* tp)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(thxResurrectMessages[bp->base->id], tp->base->name);
#else
        ChatMessage(thxResurrectMessages[MessageIndex()], tp->base->name, 0, 0);
#endif
    }
}

void ccAI::ChatMessageThanksBuff(ccChar* tp)
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(thxBuffMessages[bp->base->id], tp->base->name);
#else
        ChatMessage(thxBuffMessages[MessageIndex()], tp->base->name, 0, 0);
#endif
    }
}

void ccAI::ChatMessageUseOcarina()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(chatCmdUseOcarinaMessages[bp->base->id], 0);
#else
        ChatMessage(chatCmdUseOcarinaMessages[MessageIndex()], 0, 0, 0);
#endif
    }
}

void ccAI::ChatMessageNoOcarinaDeny()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(chatCmdNoOcarinaDenyMessages[bp->base->id], 0);
#else
        ChatMessage(chatCmdNoOcarinaDenyMessages[MessageIndex()], 0, 0, 0);
#endif
    }
}

void ccAI::ChatMessageDisableOcarinaDeny()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(chatCmdDisableOcarinaDenyMessages[bp->base->id], 0);
#else
        ChatMessage(chatCmdDisableOcarinaDenyMessages[MessageIndex()], 0, 0, 0);
#endif
    }
}

void ccAI::ChatMessageEnteredField()
{
    ccSpcChar* bp;
    int m;
    int n;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 7) {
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

#ifdef VERSION_JP
            ChatMessage(enteredFieldMessages[bp->base->id][n], 0);
#else
            ChatMessage(enteredFieldMessages[MessageIndex()][n], 0, 0, 0);
#endif
        }
    }
}

void ccAI::ChatMessageVictory()
{
    ccSpcChar* bp;
    int m;
    int n;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if (!((rand() >> 3) & 3)) {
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

#ifdef VERSION_JP
            ChatMessage(victoryMessages[bp->base->id][n], 0);
#else
            ChatMessage(victoryMessages[MessageIndex()][n], 0, 0, 0);
#endif
        }
    }
}

// Idle chatter outside battle
void ccAI::ChatMessageNeutral()
{
    ccSpcChar* bp;
#ifndef VERSION_JP
    ccSpcChar* tp;
    int i;
#endif
    int m;
    int n;
#ifndef VERSION_JP
    int pn;
    if (game->inBattle || manualSW) {
        return;
    }
#endif

    bp = (ccSpcChar*)bodyPtr;

    if (!game->inBattle && bp->partyFlag == 1) {
#ifndef VERSION_JP
        if (bp->HP < bp->GetMaxHP() / 3 && !(CheckSkillMask() & 4)) {
            if (!SearchMsg(0x10000, sysMsg.id)) {
#ifdef VERSION_US
                ccAISysMsgSendP(0x10016, -1, sysMsg.id, MsgID(this), 0, (rand() >> 3) % 4 * 11, -1, bodyPtr);
#else
                ccAISysMsgSendP(0x10016, -1, MsgID(this), MsgID(this), 0, (rand() >> 3) % 4 * 11, -1, bodyPtr);
#endif
            }
        }
        else if (bp->HP > bp->HP / 2 || (CheckSkillMask() & 4)) {
            DeleteDelay(0x10016, sysMsg.id, sysMsg.id);
        }
#endif

        if ((rand() >> 3) & 7) {
#ifndef VERSION_JP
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
#ifdef VERSION_US
                    do {
                        n = (rand() >> 3) % pn;
                        if (++i > 4) {
                            goto giveup11;
                        }
                    } while (m == n);
#else
                    for (;;) {
                        n = (rand() >> 3) % pn;
                        if (++i > 4) {
                            goto giveup11;
                        }
                        if (m == n) {
                            continue;
                        }
                        break;
                    }
#endif
                    goto found11;
                giveup11:
                    n = 0;
                found11:
                    tp = (ccSpcChar*)getPartyMenberChar(n);
                }

#ifdef VERSION_US
                if (LevelOf(bp) + 1 < LevelOf(tp)) {
#else
                if (LevelOf(tp) > LevelOf(bp) + 1) {
#endif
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
#ifdef VERSION_US
                    do {
                        n = (rand() >> 3) % pn;
                        if (++i > 4) {
                            goto giveup12;
                        }
                    } while (m == n);
#else
                    for (;;) {
                        n = (rand() >> 3) % pn;
                        if (++i > 4) {
                            goto giveup12;
                        }
                        if (m == n) {
                            continue;
                        }
                        break;
                    }
#endif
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
#endif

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

#ifdef VERSION_JP
            ChatMessage(neutralMessages[bp->base->id][n], 0);
#else
            ChatMessage(neutralMessages[MessageIndex()][n], 0, 0, 0);
#endif
        }
    }
}

#ifndef VERSION_JP
void ccAI::ChatMessageHealPlz()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        ChatMessage(healPlzMessages[MessageIndex()], 0, 0, 0);
    }
}
#endif

void ccAI::ChatMessageTreatmentPlz()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(treatmentPlzMessages[bp->base->id], 0);
#else
        ChatMessage(treatmentPlzMessages[MessageIndex()], 0, 0, 0);
#endif
    }
}

void ccAI::ChatMessageResurrectPlz()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        ChatMessage(resurrectPlzMessages[bp->base->id], 0);
#else
        ChatMessage(resurrectPlzMessages[MessageIndex()], 0, 0, 0);
#endif
    }

#ifndef VERSION_JP
    DeleteDelay(0x10016, sysMsg.id, sysMsg.id);
#endif
}

void ccAI::ChatMessageReencounter()
{
    ccSpcChar* bp;
    int m;
    int n;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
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

#ifdef VERSION_JP
        ChatMessage(reencounterMessages[bp->base->id][n], 0);
#else
        ChatMessage(reencounterMessages[MessageIndex()][n], 0, 0, 0);
#endif
    }
}

void ccAI::ChatMessageEnteredTown()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        switch (game->server) {
        case 0:
#ifdef VERSION_JP
            ChatMessage(arriveDeltaMessages[bp->base->id], 0);
#else
            ChatMessage(arriveDeltaMessages[MessageIndex()], 0, 0, 0);
#endif

            break;

        case 1:
#ifdef VERSION_JP
            ChatMessage(arriveThetaMessages[bp->base->id], 0);
#else
            ChatMessage(arriveThetaMessages[MessageIndex()], 0, 0, 0);
#endif

            break;

        case 2:
#ifdef VERSION_JP
            ChatMessage(arriveLambdaMessages[bp->base->id], 0);
#else
            ChatMessage(arriveLambdaMessages[MessageIndex()], 0, 0, 0);
#endif

            break;

        case 3:
#ifdef VERSION_JP
            ChatMessage(arriveSigmaMessages[bp->base->id], 0);
#else
            ChatMessage(arriveSigmaMessages[MessageIndex()], 0, 0, 0);
#endif

            break;

        case 4:
#ifdef VERSION_JP
            ChatMessage(arriveOmegaMessages[bp->base->id], 0);
#else
            ChatMessage(arriveOmegaMessages[MessageIndex()], 0, 0, 0);
#endif
            break;
        }
    }
}

void ccAI::ChatMessageChatCmdAccept(int cmd)
{
    switch (cmd) {
#ifdef VERSION_JP
    case 10:
    case 4:
#else
    case 4:
    case 10:
#endif
        ChatMessageStandbyAccept();
        break;

    case 17:
        ChatMessageDebuffAccept();
        break;

    case 18:
        ChatMessageBuffAccept();
        break;

    case 0:
    case 13:
    case 14:
        ChatMessageSkillAttackAccept();
        break;

    case 15:
        ChatMessageNotUseSkillAccept();
        break;

#ifndef VERSION_JP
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
#endif
    default:
        ChatMessageAccept();
        break;
    }
}

// Every third hit; low HP queues note 0x10016, light hits cancel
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

    if (bp->partyFlag == 1) {
        if (dmgMsgCnt == 0) {
            max = bp->maxHP;
            fatal = max / 3;
            small = max / 100;
            if (small <= 0) {
                small = 1;
            }

            if (dmg > fatal) {
#ifdef VERSION_JP
                ChatMessage(fatalDamagedMessages[bp->base->id], 0);
#else
                if ((rand() >> 3) & 1) {
                    ChatMessage(fatalDamagedMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                }
#endif
            }
            else if (dmg < small && max > 30) {
#ifdef VERSION_JP
                ChatMessage(smallDamagedMessages[bp->base->id], 0);
#else
                if ((rand() >> 3) & 1) {
                    ChatMessage(smallDamagedMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                }
#endif
            }

#ifdef VERSION_JP
            else {
                ChatMessage(damagedMessages[bp->base->id], 0);
            }
#else
            else if (dmg > 9 && ((rand() >> 3) & 1)) {
                ChatMessage(damagedMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
            }
#endif
        }
    }

#ifndef VERSION_JP
#ifdef VERSION_US
    max = bp->maxHP;
    if (bp->HP - dmg < max / 3 && !(CheckSkillMask() & 4)) {
        if (!SearchMsg(0x10000, sysMsg.id)) {
            ccAISysMsgSendP(0x10016, -1, sysMsg.id, MsgID(this), 0, (rand() >> 3) % 4 * 11, -1, bodyPtr);
        }
    }
#else
    if (bp->HP - dmg < bp->maxHP / 3 && !(CheckSkillMask() & 4)) {
        if (!SearchMsg(0x10000, sysMsg.id)) {
            ccAISysMsgSendP(0x10016, -1, MsgID(this), MsgID(this), 0, (rand() >> 3) % 4 * 11, -1, bodyPtr);
        }
    }
#endif
    else if (bp->HP - dmg > bp->HP / 2 || (CheckSkillMask() & 4)) {
        DeleteDelay(0x10016, sysMsg.id, sysMsg.id);
    }
#endif
}

// Every third hit dealt
#ifdef VERSION_JP
void ccAI::ChatMessageAttack(ccChar* tp, int dmg)
#else
void ccAI::ChatMessageAttack(ccChar* tp, int dmg, int sid)
#endif
{
    ccSpcChar* bp;
    int fatal;
    int small;
    int max;
#ifdef VERSION_US
    int atr;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    int n;
#endif
    bp = (ccSpcChar*)bodyPtr;

    if (dmg < 0) {
        return;
    }
    if (++atkMsgCnt > 2) {
        atkMsgCnt = 0;
    }

    if (bp->partyFlag == 1) {
#ifdef VERSION_US
        if (sid > 1) {
            if (tp->base->type & 0xE0) {
                atr = ccSkillAttributeCheck(sid);

                if (atr != -1) {
                    if (atkMsgCnt >= 0 && dmg == 0 && atr == tp->CheckCharAttribute(0)) {
                        ChatMessageAttributeGuard(atr);

                        atkMsgCnt = -3;
                        return;
                    }
                }
            }
        }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
        if (dmg == 0) {
            n = ccCheckResist(tp, sid);

            if (n & 1) {
                ChatMessagePhysicGuard();
                return;
            }

            if (n & 2) {
                ChatMessageMagicGuard();
                return;
            }

            if (n && atkMsgCnt >= 0) {
                ChatMessageAttributeGuard(ccSkillAttributeCheck(sid));

                atkMsgCnt = -3;
                return;
            }
        }
#endif
        if (atkMsgCnt == 0) {
            max = tp->maxHP;
            fatal = max / 3;
            small = max / 100;
            if (small <= 0) {
                small = 1;
            }

            if (dmg > fatal) {
#ifdef VERSION_JP
                ChatMessage(attackFatalHitMessages[bp->base->id], 0);
#else
                if ((rand() >> 3) & 1) {
                    ChatMessage(attackFatalHitMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                }
#endif
            }
            else if (dmg < small && max > 30) {
                if (tp->base->type & 0xC0) {
                    if (!((rand() >> 3) & 3)) {
#ifdef VERSION_JP
                        ChatMessage(attackSmallHitMessages[bp->base->id], 0);
#else
                        ChatMessage(attackSmallHitMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
#endif
                    }
                }

#ifdef VERSION_JP
                else {
                    ChatMessage(attackSmallHitMessages[bp->base->id], 0);
                }
#else
                else if ((rand() >> 3) & 1) {
                    ChatMessage(attackSmallHitMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
                }
#endif
            }

#ifdef VERSION_JP
            else {
                ChatMessage(attackHitMessages[bp->base->id], 0);
            }
#else
            else if ((rand() >> 3) & 1) {
                ChatMessage(attackHitMessages[MessageIndex()][(rand() >> 3) % 3], 0, 0, 0);
            }
#endif
        }
    }
}

#ifdef VERSION_JP
inline void ccAI::ChatMessageAttackTarget()
{
    ccSpcChar* bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        int diff = targetPtr->base->level - bp->base->level;
        if (diff > 2) {
            ChatMessage(timidMessages[bp->base->id], 0);
        }
        else if (diff < -2) {
            ChatMessage(bullMessages[bp->base->id], 0);
        }
        else {
            ChatMessage(dashForEnemyMessages[bp->base->id], 0);
        }
    }
}
#else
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

// Restarts the delayed 0x10012 note to itself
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

#ifdef VERSION_US
            ccAISysMsgSendP(0x10012, -1, sysMsg.id, MsgID(this), 0, 150, -1, bp);
#else
            ccAISysMsgSendP(0x10012, -1, MsgID(this), MsgID(this), 0, 150, -1, bp);
#endif
            break;

        case 157:
        case 160:
            ChatMessage(paralysisSleepMessages[MessageIndex()], 0, 0, 0);

            DeleteDelay(0x10012, sysMsg.id, sysMsg.id);

#ifdef VERSION_US
            ccAISysMsgSendP(0x10012, -1, sysMsg.id, MsgID(this), 0, 150, -1, bp);
#else
            ccAISysMsgSendP(0x10012, -1, MsgID(this), MsgID(this), 0, 150, -1, bp);
#endif
            break;

        case 159:
        case 161:
            ChatMessage(charmConfusionMessages[MessageIndex()], 0, 0, 0);

            DeleteDelay(0x10012, sysMsg.id, sysMsg.id);

#ifdef VERSION_US
            ccAISysMsgSendP(0x10012, -1, sysMsg.id, MsgID(this), 0, 150, -1, bp);
#else
            ccAISysMsgSendP(0x10012, -1, MsgID(this), MsgID(this), 0, 150, -1, bp);
#endif
            break;

        default:
            DeleteDelay(0x10012, sysMsg.id, sysMsg.id);

#ifdef VERSION_US
            ccAISysMsgSendP(0x10012, -1, sysMsg.id, MsgID(this), 0, 150, -1, bp);
#else
            ccAISysMsgSendP(0x10012, -1, MsgID(this), MsgID(this), 0, 150, -1, bp);
#endif
            break;
        }
    }
}

void ccAI::ChatMessageWaitPlz()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 1) {
            ChatMessage(waitPlzMessages[MessageIndex()], 0, 0, 0);
        }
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
    ccSpcChar* bp;
    sceVu0FVECTOR r;

    if (ccCheckTarget(tp) != 0) {
        bp = (ccSpcChar*)bodyPtr;

        if (bp->partyFlag == 1) {
            if ((rand() >> 3) & 1) {
                ChatMessage(presentOtherFellowMessages[MessageIndex()], tp->base->name, 0, 0);

                if (bp->CheckAction(1)) {
                    sceVu0CopyVector(r, bp->dirc);
                    r[2] = DirectionOfTarget(getPartyMenberChar(0));
                    sceVu0CopyVector(bp->dirc, r);
                }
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
    ccSpcChar* bp;
    sceVu0FVECTOR r;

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

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) & 1) {
            ChatMessage(quitPuccigusoMessages[MessageIndex()], 0, 0, 0);
        }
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
    ccSpcChar* bp;
    sceVu0FVECTOR r;

    bp = (ccSpcChar*)bodyPtr;

    if (bp->partyFlag == 1) {
        if ((rand() >> 3) % 3 == 0) {
            ChatMessage(openTreasureBoxMessages[MessageIndex()], 0, 0, 0);

            if (bp->CheckAction(1)) {
                sceVu0CopyVector(r, bp->dirc);
                r[2] = DirectionOfTarget(getPartyMenberChar(0));
                sceVu0CopyVector(bp->dirc, r);
            }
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
    ccSpcChar* bp;
    sceVu0FVECTOR r;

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
        else { // Pick another member; give up after five draws
#ifdef VERSION_US
            do {
                tt = (rand() >> 3) % pn;
                if (++i > 4) {
                    goto giveup;
                }
            } while (tt == mn);
#else
            for (;;) {
                tt = (rand() >> 3) % pn;
                if (++i > 4) {
                    goto giveup;
                }
                if (tt == mn) {
                    continue;
                }
                break;
            }
#endif
            goto found;
        giveup:

            tt = 0;
        found:;
        }

        ChatMessage(walkingTalkMessages[MessageIndex()][(rand() >> 3) % 3], CharName(getPartyMenberChar(tt)), 0, 0);
    }
}

#ifndef VERSION_US
void ccAI::ChatMessagePhysicGuard()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(physicGuardMessages[MessageIndex()], 0, 0, 0);
    }
}

void ccAI::ChatMessageMagicGuard()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(magicGuardMessages[MessageIndex()], 0, 0, 0);
    }
}

void ccAI::ChatMessageUseItem(int iid)
{
    ccSpcChar* bp;
    ccItemParam* ip;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ip = ccGetItemParam(iid);
        ChatMessage(useItemMessages[MessageIndex()], 0, ip->name, 0);
    }
}

void ccAI::ChatMessageUseLastItem(int iid)
{
    ccSpcChar* bp;
    ccItemParam* ip;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ip = ccGetItemParam(iid);
        ChatMessage(useLastItemMessages[MessageIndex()], 0, ip->name, 0);
    }
}

void ccAI::ChatMessageOutOfBuff()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(outOfBuffMessages[MessageIndex()], 0, 0, 0);
    }
}

void ccAI::ChatMessageOutOfDebuff()
{
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (bp->partyFlag == 1) {
        ChatMessage(outOfDebuffMessages[MessageIndex()], 0, 0, 0);
    }
}
#endif

// Picks the target; returns 1 if the mode changed
#endif
int ccAI::Reconnoiter()
{
    int result;
    ccSpcChar* bp;
#ifndef VERSION_JP
    ccCondition* cp;
#endif
    ccChar* tt;
    result = 0;

    tt = 0;

    bp = (ccSpcChar*)bodyPtr;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    cp = bp->GetCondition();

    if (bp->partyFlag == 1 && !cp->charm && !cp->confusion) {
        if (ocarinaUseFlag) {
            tt = 0;
        }
        else if (goBackFlag) {
            tt = 0;
        }
        else if (pgRideFlag == 1) {
            tt = 0;
        }
        else if (strategy == 0 || bp->condition.charm || bp->condition.confusion || strategy == 3) {
            tt = SearchTarget(0xE0, 0);
        }
        else if (strategy == 1) {
            tt = (getPartyMenberChar(0))->GetTargetChar();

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
            if (targetPtr != targetPtrAssign || mode != 3) {
                if (bp->skillID == 1) {
                    StopNormalAttack();
                }

                if (!bp->skillID) {
                    followSW = 0;
                    targetFlag = 1;
                    targetPtr = targetPtrAssign;

                    if (bp->CheckAction(0)) {
                        bp->targetChar = targetPtr;
                    }

                    ChangeMode(3, 0);
                }
            }

            tt = targetPtr;
        }
        else if (strategy == 6) {
            tt = SearchTarget(0xE0, 0);
        }
    }
#else
#ifdef VERSION_US
    cp = bp->GetCondition();
#endif

    if (bp->partyFlag == 1) {
#ifdef VERSION_JP
        if (goBackFlag) {
            tt = 0;
        }
        else if (strategy == 0 || strategy == 3) {
            tt = SearchTarget(0xE0, 0);
        }
#else
        if (ocarinaUseFlag) {
            tt = 0;
        }
        else if (goBackFlag) {
            tt = 0;
        }
        else if (pgRideFlag == 1) {
            tt = 0;
        }
        else if (strategy == 0 || bp->condition.charm || bp->condition.confusion || strategy == 3) {
            tt = SearchTarget(0xE0, 0);
        }
#endif
        else if (strategy == 1) {
            tt = (getPartyMenberChar(0))->GetTargetChar();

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
#ifdef VERSION_US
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
#endif

            tt = targetPtr;
        }
    }
#endif
    else {
        tt = SearchTarget(0xE0, 0);
    }

    if (tt) {
        if (!bp->CheckAction(0)) {
            return 0;
        }

#ifdef VERSION_JP
        if (bp->partyFlag == 0) {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            followSW = 0;
#else
        if (cp->charm || cp->confusion || bp->partyFlag == 0) {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            followSW = 0;

            navi.finishFlag = 1;
#endif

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

#ifndef VERSION_JP
            navi.finishFlag = 1;
#endif

            distTg = DistanceToTarget(tt);

            if (mode != 3) {
                ChangeMode(3, 0);
                result = 1;

#ifdef VERSION_JP
                ChatMessageAttackTarget();
#else
                ChatMessageAttackTarget(0);
#endif
            }
        }
        else if (strategy == 3) {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            distTg = DistanceToTarget(tt);
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        else if (strategy == 6) {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            distTg = DistanceToTarget(tt);
        }
#endif
        else if (strategy == 4) {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            distTg = DistanceToTarget(tt);
        }
        else if (DistanceToTarget(tt) <= param->territory) {
#ifndef VERSION_JP
            if (mode != 3) {
                ChangeMode(3, 0);
                result = 1;

                ChatMessageAttackTarget(tt);
            }
#endif

            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            followSW = 0;

#ifndef VERSION_JP
            navi.finishFlag = 1;
#endif

            distTg = DistanceToTarget(tt);

#ifdef VERSION_JP
            if (mode != 3) {
                ChangeMode(3, 0);
                result = 1;

                ChatMessageAttackTarget();
            }
#endif
        }

#ifdef VERSION_JP
        else if (mode == 2 && !(tt->base->type) && !(DistanceToTarget(tt) <= param->cautionRange)) {
            bp->targetChar = 0;
            targetPtr = 0;
            targetFlag = 0;
            followSW = 0;

            if (mode != 1) {
                ChangeMode(1, 0);
                result = 1;
            }
        }
#else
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
#endif
        else {
            bp->targetChar = tt;
            targetPtr = tt;
            targetFlag = 1;
            followSW = 0;

#ifndef VERSION_JP
            navi.finishFlag = 1;
#endif

            distTg = DistanceToTarget(tt);

#ifdef VERSION_JP
            if (tt->base->type) {
                if (mode != 3) {
                    ChangeMode(3, 0);
                    result = 1;

                    ChatMessageAttackTarget();
                }
            }
#else
            if (tt->base->type & 0xC0) {
                if (mode != 3) {
                    ChangeMode(3, 0);
                    result = 1;

                    ChatMessageAttackTarget(0);
                }
            }
#endif

            else if (mode != 2) {
                ChangeMode(2, 0);
                result = 1;
            }
        }
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    else if (mode != 1 && mode != 6 && mode != 4 && bp->CheckAction(0)) {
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
#else
    else if (mode != 1 && mode != 5 && bp->CheckAction(0)) {
        bp->targetChar = 0;
        targetPtr = 0;
        targetFlag = 0;
        followSW = 0;

#ifdef VERSION_US
        navi.finishFlag = 1;
#endif

        if (mode != 1) {
            ChangeMode(1, 0);
            result = 1;
        }
    }
#endif

    return result;
}

void ccAI::ChangeStrategyCMD(int n)
{
    strategy = strategyCMD = n;
}

// The leader keeps the commanded strategy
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

// By skill or item, on the nearest enemy without sid
#if defined(VERSION_KR) || defined(VERSION_PAL)
int ccAI::DebuffForUnusedEnemy(int sid, int sw)
{
    int si;
    int iid;
    int nm;
    int m;
    int nn;
    ccChar* p;
    si = 0;
    nn = 0;
    p = 0;

    if (CheckSkillList(sid) && ((sw == 2 && ccSkillCostCheckMax(bodyPtr, sid)) || ccSkillCostCheck(bodyPtr, sid))) {
        si = 1;
    }

    iid = SearchItemListBySkill(sid);
    if (iid != -1) {
        si = 2;
    }

    if (ccGetSkillParam(sid)->type & 0x6000) {
        if (ccAISys->SearchMessageUseSomething(0x60000, sid, 90)) {
            return 0;
        }
        if (iid != -1 && ccAISys->SearchMessageUseSomething(0x70000, iid, 90)) {
            return 0;
        }
    }

    if (si) {
    next:
        if (!p) {
            p = SearchDebuffUnusedEnemy(sid);
        }
        else {
            p = SBUF_Buff[++nn];
        }
        if (!p) {
            return 0;
        }

        if (sw) {
            return 1;
        }

        if (si == 1) {
            nm = 0x60000;
            if (ccAISys->SearchHistoryMessageP(nm, sid, 90, p) || ccAISys->SearchQueuedP(nm, sid, p)) {
                goto next;
            }
            m = MsgID(this);
            ccAISysMsgSendP(nm, -1, m, m, 0, GetFirstTime() ? 30 : 1, sid, p);
        }
        else if (si == 2) {
            nm = 0x70000;
            if (ccAISys->SearchHistoryMessageP(nm, iid, 180, p) || ccAISys->SearchQueuedP(nm, iid, p)) {
                goto next;
            }
            m = MsgID(this);
            ccAISysMsgSendP(nm, -1, m, m, 0, GetFirstTime() ? 30 : 1, iid, p);
        }
        return 1;
    }

    return 0;
}

int ccAI::BuffForUnusedFellow(int sid, int sw)
{
    int si;
    int iid;
    int nm;
    int m;
    int nn;
    ccChar* p;
    si = 0;
    nn = 0;
    p = 0;

    if (CheckSkillList(sid) && ((sw == 2 && ccSkillCostCheckMax(bodyPtr, sid)) || ccSkillCostCheck(bodyPtr, sid))) {
        si = 1;
    }

    iid = SearchItemListBySkill(sid);
    if (iid != -1) {
        si = 2;
    }

    if (ccGetSkillParam(sid)->type & 0x6000) {
        if (ccAISys->SearchMessageUseSomething(0x60000, sid, 90)) {
            return 0;
        }
        if (iid != -1 && ccAISys->SearchMessageUseSomething(0x70000, iid, 90)) {
            return 0;
        }
    }

    if (si) {
    next:
        if (!p) {
            p = SearchBuffUnusedFellow(sid);
        }
        else {
            p = SBUF_Buff[++nn];
        }
        if (!p) {
            return 0;
        }

        if (sw) {
            return 1;
        }

        if (si == 1) {
            nm = 0x60000;
            if (ccAISys->SearchHistoryMessageP(nm, sid, 90, p) || ccAISys->SearchQueuedP(nm, sid, p)) {
                goto next;
            }
            m = MsgID(this);
            ccAISysMsgSendP(nm, -1, m, m, 0, GetFirstTime() ? 30 : 1, sid, p);
        }
        else if (si == 2) {
            nm = 0x70000;
            if (ccAISys->SearchHistoryMessageP(nm, iid, 180, p) || ccAISys->SearchQueuedP(nm, iid, p)) {
                goto next;
            }
            m = MsgID(this);
            ccAISysMsgSendP(nm, -1, m, m, 0, GetFirstTime() ? 30 : 1, iid, p);
        }
        return 1;
    }

    return 0;
}
#else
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
#endif

static inline int UsableSkillNum(ccAI* ai, int stype)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int i;
    int sid;
#else
    int sid;
    int i;
#endif
    short* sl;
    int result;

    result = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    sl = saveData->GetSkillList(ai->bodyPtr->base->id);
#else
    sl = SkillListOf(saveData, ai->bodyPtr->base->id);
#endif
    for (i = 0; i < 20; i++) {
        sid = sl[i];
        if (sid != -1 && ccSkillCheckType(sid) == stype && ccSkillCostCheck(ai->bodyPtr, sid)) {
            result++;
        }
    }

    return result;
}

// SelectAttackSkillResult holds the choice. Return 1 for skill, 2 for item or -1 for none.
int ccAI::SelectAttackSkill(ccChar* tp)
{
#ifndef VERSION_JP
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
#endif
    int i;
    int j;
#ifdef VERSION_JP
    int tHP;
    int nDmg;
    int cDmg;
    int cSP;
    int mSP;
    int sDmg;
    int sSP;
    int sArea;
    int limSP;
    int sSkill;
    int sItem;
    int sw;
#else
    int k;
    int sid;
#endif
    int result;
#ifdef VERSION_JP
    short* sl;

    sDmg = 0;
    sSP = 99999;
    sArea = 0;
    sSkill = -1;
    sItem = -1;
    if (!UsableSkillNum(this, 0) && !UsableSkillNum(this, 1) && !CheckItemList2(8)) {
        return -1;
    }

    tHP = tp->HP;
    tHP -= ccAISys->CalcEstimateDamage(tp, 5);
    if (tHP <= 0) {
        return -1;
    }

    mSP = bodyPtr->SP;
    nDmg = ccSkillDamageValue(bodyPtr, tp, 1);
    if (tHP < nDmg * 3 && param->mercy && ((ccSpcParam*)bodyPtr->personality)->job != 5) {
        return -1;
    }

    if (mSP < param->savingSP * bodyPtr->GetMaxSP() / 100) {
        if (mSP < param->savingSP * bodyPtr->maxSP / 400) {
            goto item;
        }
        limSP = bodyPtr->GetMaxSP() * param->savingSP / 400;
    }
#else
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

#ifdef VERSION_US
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

    if (sp->mSP < param->savingSP * bodyPtr->GetMaxSP() / 100) {
        if (sp->mSP < param->savingSP * bodyPtr->maxSP / 400) {
            goto item;
        }

        sp->limSP = bodyPtr->GetMaxSP() * param->savingSP / 400;
    }
#else
    // The chance (j) of a random pick falls as the target's level lead (i) grows
    i = LevelOf(tp) - LevelOf(bodyPtr);
    if (i < -3) {
        j = 42;
    }
    else if (i > 3) {
        j = 2;
    }
#endif
#endif
    else {
#ifdef VERSION_JP
        limSP = mSP;
#elif defined(VERSION_US)
        sp->limSP = sp->mSP;
#else
        switch (i) {
        case -3:
            j = 37;
            break;
        case -2:
            j = 32;
            break;
        case -1:
            j = 27;
            break;
        case 0:
            j = 22;
            break;
        case 1:
            j = 17;
            break;
        case 2:
            j = 12;
            break;
        case 3:
            j = 7;
            break;
        }
#endif
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (bodyPtr->base->id == 18) {
        rFlag = (rand() >> 3) % 5;
    }
    else if (bodyPtr->base->id == 19 || bodyPtr->base->id == 20) {
        rFlag = -1;
    }
    else if ((rand() >> 3) % 100 < j) {
        rFlag = (rand() >> 3) % 4 + 1;
    }

    if (CheckBossEntry(0)) {
        beFlag = 1;
    }

    if (beFlag && rFlag == 4 && bodyPtr->base->id != 18) {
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

    if (sp->mSP < param->savingSP * bodyPtr->GetMaxSP() / 100) {
        if (sp->mSP < param->savingSP * bodyPtr->maxSP / 400) {
            goto item;
        }

        sp->limSP = bodyPtr->GetMaxSP() * param->savingSP / 400;
    }
    else {
        sp->limSP = sp->mSP;
    }

    sl = saveData->GetSkillList(bodyPtr->base->id);
#else
    sl = SkillListOf(saveData, bodyPtr->base->id);
#endif
    if (CheckSkillMask() & 2) {
        for (i = 0; i < 20; i++) {
#ifdef VERSION_JP
            j = sl[i];
            if (j != -1 && ccSkillCheckType(j) == 1 && (unsigned int)(j - 2) > 2 && j != 5) {
                cSP = ccGetSkillParam(j)->cost;
                if (cSP <= limSP) {
                    cDmg = ccSkillDamageValue(bodyPtr, tp, j);
                    if (cDmg >= sDmg) {
                        if (cSP > sSP) {
                            int dmm = cDmg / sDmg;
                            int spm = cSP / sSP;
                            if (dmm < spm) {
                                continue;
                            }
                        }

                        if (((ccSpcParam*)bodyPtr->personality)->job == 5 || !param->mercy || tHP >= sDmg || tHP >= cDmg) {
                            sDmg = cDmg;
                            sSP = cSP;
                            sSkill = j;
                        }
                    }
                }
            }
#elif defined(VERSION_US)
            sid = sl[i];
            if (sid != -1) {
                if (ccSkillCheckType(sid) == 1) {
                    if ((unsigned int)(sid - 2) > 2 && sid != 5) {
                        sp->cSP = ccGetSkillParam(sid)->cost;
                        if (sp->cSP <= sp->limSP) {
                            sp->cDmg = ccSkillDamageValue(bodyPtr, tp, sid);
                            for (j = 0; j < max; j++) {
                                if (sp->cDmg < sp->sDmg[j]) {
                                    continue;
                                }

                                if (sp->sDmg[j] != 0) {
                                    if (sp->cSP > sp->sSP[j]) {
                                        goto ratioMagic;
                                    }
                                }
                            insertMagic:
                                if (((ccSpcParam*)bodyPtr->personality)->job == 5 || !param->mercy || sp->tHP >= sp->sDmg[j] || sp->tHP >= sp->cDmg || firstTime) {
                                    k = max - 1;
                                    for (; k > j; k--) {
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
                            ratioMagic: {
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
#else
            sid = sl[i];
            if (sid != -1 && ccSkillCheckType(sid) == 1 && (unsigned int)(sid - 2) > 2 && sid != 5) {
                sp->cSP = ccGetSkillParam(sid)->cost;
                if (sp->cSP <= sp->limSP) {
                    sp->cDmg = ccSkillDamageValue(bodyPtr, tp, sid);
                    for (j = 0; j < max; j++) {
                        if (sp->cDmg < sp->sDmg[j]) {
                            continue;
                        }

                        // An empty slot takes a no-damage skill only if it is no costlier
                        if (sp->sDmg[j] == 0) {
                            if (sp->cDmg > 0 || (sp->cDmg == 0 && sp->cSP <= sp->sSP[j])) {
                                goto insertMagic;
                            }

                            continue;
                        }
                        else if (sp->cSP > sp->sSP[j]) {
                            goto ratioMagic;
                        }
                    insertMagic:
                        if (((ccSpcParam*)bodyPtr->GetPersonality())->job == 5 || !param->mercy || sp->tHP >= sp->sDmg[j] || sp->tHP >= sp->cDmg || firstTime) {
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
                    ratioMagic: {
                        int dmm;
                        int spm;

                        if (bodyPtr->base->id == 18 || bodyPtr->base->id == 20) {
                            goto insertMagic;
                        }
                        dmm = sp->cDmg / sp->sDmg[j];
                        spm = sp->cSP / sp->sSP[j];
                        if (dmm >= spm) {
                            goto insertMagic;
                        }
                    }
                    }
                }
            }
#endif
        }
    }

#ifdef VERSION_JP
    if (((ccSpcParam*)bodyPtr->personality)->job != 5 && (CheckSkillMask() & 1)) {
        for (i = 0; i < 20; i++) {
            j = sl[i];
            if (j != -1 && ccSkillCheckType(j) == 0) {
                cSP = ccGetSkillParam(j)->cost;
                if (cSP <= limSP) {
                    cDmg = ccSkillDamageValue(bodyPtr, tp, j);
                    if (cDmg >= sDmg) {
                        if (cSP > sSP) {
                            int dmm = cDmg / sDmg;
                            int spm = cSP / sSP;
                            if (dmm < spm) {
                                continue;
                            }
                        }

                        if (!param->mercy || tHP >= sDmg || tHP >= cDmg) {
                            sDmg = cDmg;
                            sSP = cSP;
                            sSkill = j;
                        }
                    }
                }
            }
        }
    }

item:
    if (sSkill != -1) {
        return sSkill;
    }

    return -1;
#else
#ifdef VERSION_US
    if (((ccSpcParam*)bodyPtr->personality)->job != 5) {
        if (CheckSkillMask() & 1) {
            for (i = 0; i < 20; i++) {
                sid = sl[i];
                if (sid != -1) {
                    if (ccSkillCheckType(sid) == 0) {
                        sp->cSP = ccGetSkillParam(sid)->cost;
                        if (sp->cSP <= sp->limSP) {
                            sp->cDmg = ccSkillDamageValue(bodyPtr, tp, sid);
                            for (j = 0; j < max; j++) {
                                if (sp->cDmg < sp->sDmg[j]) {
                                    continue;
                                }

                                if (sp->sDmg[j] != 0) {
                                    if (sp->cSP > sp->sSP[j]) {
                                        goto ratioPhysical;
                                    }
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
                            ratioPhysical: {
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
        }
    }
#else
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

                        // An empty slot takes a no-damage skill only if it is no costlier
                        if (sp->sDmg[j] == 0) {
                            if (sp->cDmg > 0 || (sp->cDmg == 0 && sp->cSP <= sp->sSP[j])) {
                                goto insertPhysical;
                            }

                            continue;
                        }
                        else if (sp->cSP > sp->sSP[j]) {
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
                    ratioPhysical: {
                        int dmm;
                        int spm;

                        if (bodyPtr->base->id == 18 || bodyPtr->base->id == 20) {
                            goto insertPhysical;
                        }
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
#endif
item:
    if (CheckSkillMask() & 2) {
        il = saveData->GetItemList(bodyPtr->base->id);
        for (i = 0; i < 40; i++) {
#ifdef VERSION_US
            if (CheckUsableItem(il[i].category << 16)) {
                if (il[i].id != -1) {
                    sp->cItem = (il[i].category << 16) | il[i].id;
                    sid = ccGetItemParam(sp->cItem)->skillID;
                    if (ccSkillCheckType(sid) == 1) {
                        sp->cDmg = ccSkillDamageValue(bodyPtr, tp, sid);
                        for (j = 0; j < max; j++) {
                            if (sp->cDmg >= sp->sDmg[j]) {
                                if (((ccSpcParam*)bodyPtr->personality)->job == 5 || !param->mercy || sp->tHP >= sp->sDmg[j] || sp->cDmg <= sp->tHP) {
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
#else
            if (CheckUsableItem(il[i].category << 16) && il[i].id != -1) {
                sp->cItem = (il[i].category << 16) | il[i].id;
                sid = ccGetItemParam(sp->cItem)->skillID;
                if (ccSkillCheckType(sid) == 1) {
                    sp->cDmg = ccSkillDamageValue(bodyPtr, tp, sid);
                    for (j = 0; j < max; j++) {
                        if (sp->cDmg >= sp->sDmg[j]
                            && (((ccSpcParam*)bodyPtr->personality)->job == 5 || !param->mercy || sp->tHP >= sp->sDmg[j] || sp->cDmg <= sp->tHP)) {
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
#endif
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

#ifdef VERSION_US
    if (static_cast<unsigned char>(firstTime) == 0 && sp->sDmg[0] <= 0) {
        result = -2;
    }
#else
    if (!firstTime && sp->sDmg[0] <= 0) {
        result = -2;
    }
#endif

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
    ccSys->spadAdrs = (upointer)sp;
    return result;
#endif
}

int ccAI::CheckSkillMask()
{
    return skillMask;
}
int ccSkillDamageValue(ccChar* cp, ccChar* tp, int sid)
{
    int dmg;
    int tt;
    int job;

#ifdef VERSION_JP
    dmg = cp->CalcBattleDamage(tp, sid, 100);
#else
    float dmgRate;
    int atr;
    dmgRate = 1.0f;

    SkillDamageValueAttributeCritical = 0;
    SkillDamageValueAttributeGuard = 0;

    if (ccCheckTarget(tp) == 0 || tp->condition.dead) {
        return 0;
    }

    if ((cp->base->type & 5) && (tp->base->type & 0xE0)) {
        atr = ccSkillAttributeCheck(sid);

        if (atr != -1) {
            if (atr == tp->CheckCharAttribute(1)) {
                dmgRate = 2.0f;

                SkillDamageValueAttributeCritical = 1;
            }
            else if (atr == tp->CheckCharAttribute(0)) {
                SkillDamageValueAttributeGuard = 1;
            }
        }
    }

    dmg = cp->CalcBattleDamage(tp, sid, dmgRate, 0);
#endif

    tt = ccGetSkillParam(sid)->type;

    if (tt & 1) {
        job = ((ccSpcParam*)cp->personality)->job;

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

// Another member who can use sid, by skill or item
#ifdef VERSION_JP
ccChar* checkSkillOtherSPC(ccChar* mp, int sid)
{
    int i;
    int myID;
    ccSpcChar* tp;

    checkSkillOtherSPCFlag = 0;
    if (getPartyMenberNum() < 3) {
        return 0;
    }

    myID = checkPartyMenberNum(mp->base->id);
    for (i = 1; i < 3; i++) {
        if (i != myID) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp->ai->CheckSkillList(sid) && ccSkillCostCheck(tp, sid)) {
                return tp;
            }
        }
    }

    return 0;
}

// Another member who can heal hp, by skill or item
ccChar* checkHealSkillOtherSPC(ccChar* mp)
{
    int i;
    int myID;
    ccSpcChar* tp;

    checkHealSkillOtherSPCFlag = 0;
    if (getPartyMenberNum() < 3) {
        return 0;
    }

    myID = checkPartyMenberNum(mp->base->id);
    for (i = 1; i < 3; i++) {
        if (i != myID) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp->ai->CheckHealHpSkill()) {
                return tp;
            }
            if (tp->ai->SearchItemListByHeal(1) != -1) {
                checkHealSkillOtherSPCFlag = 1;
                return tp;
            }
        }
    }

    return 0;
}
#else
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
                cd = tp->GetCondition();

                if (tp->condition.dead == 0 || tp->condition.dead == 5) {
                    if (!cd->hold && !cd->sleep && !cd->paralysis && !cd->charm && !cd->confusion) {
                        if (tp->ai->skillMask) {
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

                            if (mk & tp->ai->skillMask) {
                                if (!tp->ai->CheckHealingSchedule()) {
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
            }
        }
    }

    return 0;
}

// Another member who can heal hp, by skill or item
ccChar* ccAI::CheckHealSkillOtherSPC(int hp)
{
    ccSpcChar* tp;
    ccCondition* cd;
    int i;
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
                cd = tp->GetCondition();

                if (!tp->condition.dead) {
                    if (!cd->sleep && !cd->hold && !cd->paralysis && !cd->charm && !cd->confusion) {
                        if (tp->ai->skillMask & 4) {
                            if (!tp->ai->CheckHealingSchedule()) {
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
        }
    }

    return 0;
}
#endif

// With n 0, also type-0x40 enemies with no spawner
#ifdef VERSION_JP
ccChar* ccAI::CheckBossEntry()
{
    ccChar* cmndE;
    ccChar* result;
    int targetType;

    result = 0;
    targetType = 0xC0;

    cmndE = cmndEneRoot;

    while (cmndE) {
        if (targetType & cmndE->base->type) {
            result = cmndE;
            break;
        }
        cmndE = NextCmnd(cmndE);
    }

    return result;
}
#else
ccChar* ccAI::CheckBossEntry(int n)
{
    ccChar* cmndE;
    ccChar* result;
    ccEntryObj* ep;
    int targetType;

    result = 0;

    if (n == 0) {
        targetType = 0xC0;
    }
    else {
        targetType = 0x80;
    }

    cmndE = cmndEneRoot;

    while (cmndE) {
        if (targetType & cmndE->base->type) {
            ep = (ccEntryObj*)cmndE;

            if ((cmndE->base->type & 0x80) || !ep->entParam.entRoot) {
                result = cmndE;
                break;
            }
        }
        cmndE = NextCmnd(cmndE);
    }

    return result;
}

// True if request n about tp is queued or recent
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
#ifdef VERSION_US
        nm = c | 0x50000;
        nm2 = c | 0xB0000;
        break;
#else
        return ccAISys->SearchMessageResurrect(c, 0xFFFF, 90) != 0;
#endif

    default:
        return 0;
    }

#ifdef VERSION_US
    if (ccAISys->SearchHistoryMessage(nm, 90) || ccAISys->SearchQueued(nm) || ccAISys->SearchHistoryMessage(nm2, 180) || ccAISys->SearchQueued(nm2)) {
        return 1;
    }
#else
    if (ccAISys->SearchHistoryMessage(nm, 90) || ccAISys->SearchQueued(nm) || ccAISys->SearchHistoryMessage(nm2, 20) || ccAISys->SearchQueued(nm2)) {
        return 1;
    }
#endif
    return 0;
}

// Class of the first queued heal, cure or revive request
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
    unsigned short m;

    int n;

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
    int result = 0;

    if (!(skillMask & 4)) {
        return result;
    }

#ifdef VERSION_US
    ccCondition* cd = bodyPtr->GetCondition();
    if (bodyPtr->condition.confusion || cd->sleep || cd->charm || cd->hold || cd->paralysis || cd->dead) {
        return 0;
    }

    if (bodyPtr->skillID > 1) {
        return result;
    }
#else
    if (!firstTime) {
        if (count % 10 != 0) {
            return 0;
        }
    }

    ccSpcChar* bp = static_cast<ccSpcChar*>(bodyPtr);
    ccCondition* cd = bp->GetCondition();
    if (bp->condition.confusion || cd->sleep || cd->charm || cd->paralysis || cd->dead) {
        return 0;
    }

    if (bp->skillID > 1) {
        return result;
    }

    if (!bp->CheckAction(6) && !bp->CheckAction(7)) {
        return 0;
    }
#endif

    if (CheckHealingSchedule()) {
        return 0;
    }

    if (InBattle(game) == 1) {
        result = HealPlzBattleMode();
    }
    else {
        result = HealPlzNormalMode();
    }

#ifdef VERSION_US
    if (game->inBattle != 1) {
#else
    if (game->inBattle != 1 && CheckHealParty(100.0f) <= 0) {
#endif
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

// Returns 1 if it acts itself
#ifdef VERSION_US
int ccAI::ResurrectSPC()
#else
int ccAI::ResurrectSPC(int sw)
#endif
{
    int i;
    int nm;
    int sid;
    int iid;
    ccSpcChar* op;
    ccSpcChar* tp;
    ccCondition* cd;
    if (selfFlag) {
        return 0;
    }

    iid = SearchItemListBySkill(180);

    sid = CheckSkillList(180) && ccSkillCostCheck(bodyPtr, 180) ? 1 : 0;

    if (iid == -1 && !sid) {
        return 0;
    }

#ifdef VERSION_US
    for (i = 0; i < getPartyMenberNum(); i++) {
        if (getPartyMenberID(i) != CharacterIDOf(bodyPtr)) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp) {
                cd = &tp->condition;

                if (cd->dead != 0 && cd->dead != 5) {
                    if (!CheckSolution(0x50000, tp)) {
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
                                if (op) {
                                    if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                        nm = tp->CheckSysMsgID();
                                        if (checkSkillOtherSPCFlag != -1) {
                                            nm |= 0xB0000;
                                        }
                                        else {
                                            nm |= 0x50000;
                                        }
                                        ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, checkSkillOtherSPCFlag, 0);
                                        return 0;
                                    }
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
    }
#else
    for (i = 0; i < 3; i++) {
        if (getPartyMenberID(i) != CharacterIDOf(bodyPtr)) {
            tp = (ccSpcChar*)getPartyMenberChar(i);
            if (tp && tp->partyFlag > 0) {
                cd = &tp->condition;
                if (cd->dead != 0 && cd->dead != 5) {
                    if (!CheckSolution(0x50000, tp)) {
                        if (!sw) {
                            if (sid == 1) {
                                SysMsgFromMeToMe(0x50000, tp, GetFirstTime() ? 30 : 1, 0, 0);

                                if (firstTime) {
                                    firstTime = 0;
                                }
                                return 1;
                            }

                            if (iid != -1) {
                                if (game->inBattle != 1) {
                                    op = (ccSpcChar*)CheckSkillOtherSPC(180);
                                    if (op) {
                                        if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                            nm = tp->CheckSysMsgID();
                                            if (checkSkillOtherSPCFlag != -1) {
                                                nm |= 0xB0000;
                                            }
                                            else {
                                                nm |= 0x50000;
                                            }
                                            ccAISysMsgSendP(
                                                nm,
                                                -1,
                                                ((ccSpcChar*)bodyPtr)->CheckSysMsgID(),
                                                op->CheckSysMsgID(),
                                                0,
                                                GetFirstTime() ? 30 : 1,
                                                checkSkillOtherSPCFlag,
                                                0
                                            );
                                            continue;
                                        }
                                    }
                                }

                                SysMsgFromMeToMe(0xB0000, tp, GetFirstTime() ? 30 : 1, iid, 0);

                                if (firstTime) {
                                    firstTime = 0;
                                }
                                return 1;
                            }
                        }
                        else {
                            if (iid != -1) {
                                if (game->inBattle != 1) {
                                    op = (ccSpcChar*)CheckSkillOtherSPC(180);
                                    if (op) {
                                        if (checkSkillOtherSPCFlag == -1 || ((rand() >> 3) & 1)) {
                                            nm = tp->CheckSysMsgID();
                                            if (checkSkillOtherSPCFlag != -1) {
                                                nm |= 0xB0000;
                                            }
                                            else {
                                                nm |= 0x50000;
                                            }
                                            ccAISysMsgSendP(
                                                nm,
                                                -1,
                                                ((ccSpcChar*)bodyPtr)->CheckSysMsgID(),
                                                op->CheckSysMsgID(),
                                                0,
                                                GetFirstTime() ? 30 : 1,
                                                checkSkillOtherSPCFlag,
                                                0
                                            );
                                            continue;
                                        }
                                    }
                                }

                                SysMsgFromMeToMe(0xB0000, tp, GetFirstTime() ? 30 : 1, iid, 0);

                                if (firstTime) {
                                    firstTime = 0;
                                }
                                return 1;
                            }
                            else if (sid == 1) {
                                SysMsgFromMeToMe(0x50000, tp, GetFirstTime() ? 30 : 1, 0, 0);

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
    }
#endif

    return 0;
}

// Null target: lowest HP under rate%; 1 if it acts itself
#ifdef VERSION_US
int ccAI::HealSPC(ccChar* target, float rate)
#else
int ccAI::HealSPC(ccChar* target, float rate, int sw)
#endif
{
    int i;
    int nm;
    int iid;
#ifdef VERSION_US
    int result;
#endif
    int mhp;
#ifndef VERSION_US
    int msp;
    int bf;
    int thp;
#endif
    ccSpcChar* tp;
    ccSpcChar* cp;
    ccSpcChar* op;
    ccCondition* cd;
    mhp = 9999;
#ifndef VERSION_US
    msp = 0;
    bf = 0;
#endif
    tp = 0;

#ifndef VERSION_US
    if (game->inBattle == 1) {
        bf = 1;
    }
#endif

    if (selfFlag) {
        target = bodyPtr;
    }

    if (!target) {
        for (i = 0; i < 3; i++) {
            cp = (ccSpcChar*)getPartyMenberChar(i);
            if (cp) {
                if (cp->partyFlag > 0) {
                    cd = &cp->condition;

                    if (cp->condition.dead == 0 || cp->condition.dead == 5) {
                        if (HpUnderRate(this, cp, rate)) {
                            if (!CheckSolution(0x20000, cp)) {
#ifdef VERSION_US
                                if (mhp > cp->HP) {
                                    mhp = cp->HP;
                                    tp = cp;
                                }
#else
                                // In battle, an HP tie goes to the one with more SP
                                if (mhp >= cp->HP) {
                                    if (bf && mhp == cp->HP && msp > cp->SP) {
                                        continue;
                                    }

                                    mhp = cp->HP;
                                    msp = cp->SP;
                                    tp = cp;
                                }
#endif
                            }
                        }
                    }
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

#ifdef VERSION_US
    if ((result = CheckHealHpSkill())) {
        if (!selfFlag) {
            if (game->inBattle != 1) {
                op = (ccSpcChar*)CheckHealSkillOtherSPC(1);
                if (op) {
                    if (checkHealSkillOtherSPCFlag == -1 && ((rand() >> 3) & 1)) {
                        nm = tp->CheckSysMsgID() | 0x20000;
                        ccAISysMsgSend(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30);
                        return 0;
                    }
                }
            }
        }

        SysMsgFromMeToMe(0x20000, tp, 30, 0, 0);

        if (firstTime) {
            firstTime = 0;
        }

        return 1;
    }

    iid = SearchItemListByHeal(tp->GetMaxHP() - tp->GetHP());
    if (iid == -1) {
        return 0;
    }

    if (!selfFlag) {
        if (game->inBattle != 1) {
            op = (ccSpcChar*)CheckHealSkillOtherSPC(1);
            if (op) {
                if (checkHealSkillOtherSPCFlag == -1 || (rand() >> 3)) {
                    nm = tp->CheckSysMsgID();
                    if (checkHealSkillOtherSPCFlag != -1) {
                        nm |= 0x80000;
                    }
                    else {
                        nm |= 0x20000;
                    }
                    ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, 30, checkHealSkillOtherSPCFlag, 0);
                    return 0;
                }
            }
        }
    }

    SysMsgFromMeToMe(0x80000, tp, 30, iid, 0);

    if (firstTime) {
        firstTime = 0;
    }

    return 1;
#else
    thp = tp->GetMaxHP() - tp->GetHP();

    // A heal skill is tried before an item unless in danger. mhp now holds
    // the skill's recovery.
    if (!sw) {
        mhp = CheckHealHpSkill();
        if (mhp) {
            if (!selfFlag && mhp < thp && game->inBattle != 1) {
                op = (ccSpcChar*)CheckHealSkillOtherSPC(mhp);
                if (op) {
                    if (checkHealSkillOtherSPCFlag == -1 && ((rand() >> 3) & 1)) {
                        nm = tp->CheckSysMsgID() | 0x20000;
                        ccAISysMsgSend(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, GetFirstTime() ? 30 : 1);
                        return 0;
                    }
                }
            }

            SysMsgFromMeToMe(0x20000, tp, GetFirstTime() ? 30 : 1, 0, 0);

            if (firstTime) {
                firstTime = 0;
            }

            return 1;
        }

        iid = SearchItemListByHeal(thp);
        if (iid == -1) {
            return 0;
        }

        if (!selfFlag) {
            if (game->inBattle != 1) {
                op = (ccSpcChar*)CheckHealSkillOtherSPC(ccCheckItemRecoveryValue(iid));
                if (op) {
                    if (checkHealSkillOtherSPCFlag == -1 || (rand() >> 3)) {
                        nm = tp->CheckSysMsgID();
                        if (checkHealSkillOtherSPCFlag != -1) {
                            nm |= 0x80000;
                        }
                        else {
                            nm |= 0x20000;
                        }
                        ccAISysMsgSendP(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, GetFirstTime() ? 30 : 1, checkHealSkillOtherSPCFlag, 0);
                        return 0;
                    }
                }
            }
        }

        SysMsgFromMeToMe(0x80000, tp, GetFirstTime() ? 30 : 1, iid, 0);

        if (firstTime) {
            firstTime = 0;
        }

        return 1;
    }
    else {
        iid = SearchItemListByHeal(thp);
        if (iid != -1) {
            if (!selfFlag) {
                if (game->inBattle != 1) {
                    op = (ccSpcChar*)CheckHealSkillOtherSPC(ccCheckItemRecoveryValue(iid));
                    if (op) {
                        if (checkHealSkillOtherSPCFlag == -1 || (rand() >> 3)) {
                            nm = tp->CheckSysMsgID();
                            if (checkHealSkillOtherSPCFlag != -1) {
                                nm |= 0x80000;
                            }
                            else {
                                nm |= 0x20000;
                            }
                            ccAISysMsgSendP(
                                nm,
                                -1,
                                ((ccSpcChar*)bodyPtr)->CheckSysMsgID(),
                                op->CheckSysMsgID(),
                                0,
                                GetFirstTime() ? 30 : 1,
                                checkHealSkillOtherSPCFlag,
                                0
                            );
                            return 0;
                        }
                    }
                }
            }

            SysMsgFromMeToMe(0x80000, tp, GetFirstTime() ? 30 : 1, iid, 0);

            if (firstTime) {
                firstTime = 0;
            }

            return 1;
        }

        mhp = CheckHealHpSkill();
        if (mhp) {
            if (!selfFlag && mhp < thp && game->inBattle != 1) {
                op = (ccSpcChar*)CheckHealSkillOtherSPC(mhp);
                if (op) {
                    if (checkHealSkillOtherSPCFlag == -1 && ((rand() >> 3) & 1)) {
                        nm = tp->CheckSysMsgID() | 0x20000;
                        ccAISysMsgSend(nm, -1, ((ccSpcChar*)bodyPtr)->CheckSysMsgID(), op->CheckSysMsgID(), 0, GetFirstTime() ? 30 : 1);
                        return 0;
                    }
                }
            }

            SysMsgFromMeToMe(0x20000, tp, GetFirstTime() ? 30 : 1, 0, 0);

            if (firstTime) {
                firstTime = 0;
            }

            return 1;
        }
    }

    return 0;
#endif
}

// Out of battle; returns 1 if a recovery started
int ccAI::HealPlzNormalMode()
{
#ifdef VERSION_US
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
#else
    int eFlag;

    eFlag = 0;
    if (EmergencyCheck() == 1) {
        eFlag = 1;
    }

    if (CureOnlyCharmConfusionOtherSPC(eFlag)) {
        return 1;
    }
    if (ResurrectSPC(eFlag)) {
        return 1;
    }
    if (CurePoisonSanityCurseSPC(eFlag)) {
        return 1;
    }
    if (HealSPC(0, 100.0f, eFlag)) {
        return 1;
    }
    if (CureOnlyParalysisSleepOtherSPC(0)) {
        return 1;
    }
#endif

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
#ifdef VERSION_US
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
#else
    int eFlag;

    eFlag = 0;
    if (EmergencyCheck() == 1) {
        eFlag = 1;
    }

    if (ResurrectSPC(eFlag)) {
        return 1;
    }
    if (CureOnlyCharmConfusionOtherSPC(eFlag)) {
        return 1;
    }
    if (CureOnlyParalysisSleepOtherSPC(eFlag)) {
        return 1;
    }
    if (HealSPC(0, chatCmdFlag == 2 ? 100.0f : 33.333f, eFlag)) {
        return 1;
    }
#endif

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

#ifdef VERSION_US
    if (HealSPC(0, 75.0f)) {
        return 1;
    }
#else
    if (HealSPC(0, 75.0f, 0)) {
        return 1;
    }
#endif
    return 0;
}

// True when p is off the last beacon's cell
int ccAI::CheckGoalBeaconPos(float* p)
{
    sceVu0FVECTOR t;
    short gx;
    short gy;
    short px;
    worldman->Get2DPos(p, t);
    px = t[0];
    short py = t[1];
    navi.CheckBeaconPos2D(t, navi.beacon.num - 1);
    gx = t[0];
    gy = t[1];

    if (px != gx || py != gy) {
        return 1;
    }

    return 0;
}

#ifndef VERSION_US
static inline ccCharBaseParam* BaseOfChar(ccChar* c)
{
    return c->base;
}
#endif

float ccAI::CheckEyeLineToTarget(ccChar* tp)
{
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;
    float d;

    sceVu0CopyVector(a, bodyPtr->pos);
    sceVu0CopyVector(b, tp->pos);
#ifdef VERSION_US
    a[2] += 0.75f * bodyPtr->base->height;
#else
    a[2] += 0.75f * BaseOfChar(bodyPtr)->height;
#endif
    b[2] = a[2];
    d = ccHitCheckLM(a, b, 8);

    return d;
}

#ifndef VERSION_US
// Keeps the largest hit taken, capped at half the body's maximum HP
void ccAI::receiveDamage(int dmg)
{
    if (bodyPtr->GetMaxHP() / 2 < dmg) {
        dmg = bodyPtr->GetMaxHP() / 2;
    }

    if (damageMax < dmg) {
        damageMax = dmg;
    }

    if (damageMax2 < dmg) {
        damageMax2 = dmg;
    }
}

// -1 if this body cannot act, 1 if it is alone or most of the party is down or badly hurt
int ccAI::EmergencyCheck()
{
    ccCondition* cd;
    ccSpcChar* p;
    int i;
    int n;
    int h;
    int m;

    cd = bodyPtr->GetCondition();
    m = getPartyMenberNum();
    if ((cd->dead != 0 && cd->dead != 5) || cd->sleep || cd->confusion || cd->charm || cd->paralysis) {
        return -1;
    }

    if (getPartyAliveMemberNum() != 1) {
        for (i = 0, h = 0, n = 0; i < 3; i++) {
            if ((p = static_cast<ccSpcChar*>(getPartyMenberChar(i))) && p != bodyPtr) {
                cd = p->GetCondition();
                if ((DeadOf(p) != 0 && DeadOf(p) != 5) || cd->sleep || cd->confusion || cd->charm || cd->paralysis) {
                    n++;
                }

                int hp;
                if (p->ai->damageMax >= (hp = p->HP) || hp <= p->maxHP / 10) {
                    h++;
                }
            }
        }

        if (n < m - 1 && h < m - 1) {
            return 0;
        }
    }

    return 1;
}

// Tries the character's debuff priority list; 0 without debuff skills or items, -1 if none applied
int ccAI::CheckDeBuff()
{
    int i;
    int j;
    int sid;
    short* myTbl;
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (!CheckDebuffSkillListNum() && !SearchItemListByDebuff()) {
        return 0;
    }

    myTbl = spcDebuffPriorityType[debuffTableIndex[bp->base->id]];

    for (i = 0; i < 9; i++) {
        sid = myTbl[i];

        if (sid < 0) {
            if (sid == -1) {
                for (j = 0; j < 6; j++) {
                    if (DebuffForUnusedEnemy(debuffSkillAbilityTable[j], 2)) {
                        return 1;
                    }
                }
            }
            else if (sid == -2) {
                if (DebuffForUnusedEnemy(debuffSkillAttributeTable[worldman->GetFieldAttrb()], 2)) {
                    return 1;
                }

                for (j = 0; j < 6; j++) {
                    if (j != worldman->GetFieldAttrb()) {
                        if (DebuffForUnusedEnemy(debuffSkillAttributeTable[j], 2)) {
                            return 1;
                        }
                    }
                }
            }
        }
        else if (DebuffForUnusedEnemy(sid, 2)) {
            return 1;
        }
    }

    return -1;
}

// Tries the character's buff priority list; 0 without buff skills or items, -1 if none applied
int ccAI::CheckBuff()
{
    int i;
    int j;
    int sid;
    short* myTbl;
    ccSpcChar* bp;

    bp = (ccSpcChar*)bodyPtr;
    if (!CheckBuffSkillListNum() && !SearchItemListByBuff()) {
        return 0;
    }

    myTbl = spcBuffPriorityType[buffTableIndex[bp->base->id]];

    for (i = 0; i < 5; i++) {
        sid = myTbl[i];

        if (sid < 0) {
            if (sid == -1) {
                for (j = 0; j < 6; j++) {
                    if (BuffForUnusedFellow(buffSkillAbilityTable[j], 2)) {
                        return 1;
                    }
                }
            }
            else if (sid == -2) {
                if (BuffForUnusedFellow(buffSkillAttributeTable[worldman->GetFieldAttrb()], 2)) {
                    return 1;
                }

                for (j = 0; j < 6; j++) {
                    if (j != worldman->GetFieldAttrb()) {
                        if (BuffForUnusedFellow(buffSkillAttributeTable[j], 2)) {
                            return 1;
                        }
                    }
                }
            }
        }
        else if (BuffForUnusedFellow(sid, 2)) {
            return 1;
        }
    }

    return -1;
}

void ccAI::EndOfTalk()
{
    talkFlag = 0;
    actTime = 90;
    if (actType != 101) {
        actTypeOld = actType;
        actType = 101;
    }
}

// HP restored by a healing item's skill
int ccCheckItemRecoveryValue(int iid)
{
    int result;

    result = 0;
    switch (ccGetItemParam(iid)->skillID) {
    case 150:
    case 153:
        result = 150;
        break;
    case 151:
    case 154:
        result = 400;
        break;
    case 152:
    case 155:
        result = 9999;
        break;
    case 295:
        result = 800;
        break;
    }

    return result;
}
#endif

char* getAttributeStr(int atype, int sw)
{
    int i;
    char* result;

    i = atype;
    if (i < 2) {
        i = 0;
    }
    else if (i > 7) {
        i = 1;
    }

#ifndef VERSION_US
    else {
        i = atype;
    }
#endif

    if (sw) {
        result = attributeStrTbl2[i];
    }
    else {
        result = attributeStrTbl[i];
    }

    return result;
}

#ifndef VERSION_US
// Bits of the target's special defenses that hold against the skill (-1: normal attack)
int ccCheckResist(ccChar* tp, int sid)
{
    int result;
    int type;
    int adef;
    ccBattleAbility* tbt;
    ccAttribute* tat;
    ccAttribute* tatElm;
    ccBattleAbility* tbtElm;

    result = 0;
    if (ccCheckTarget(tp) == 0) {
        return 0;
    }

    if (tp->base->type & 0x60) {
        tbt = &((ccEnemyParam*)tp->personality)->real.battleAbility;
        tbtElm = &ccGetEnemyParam(tp->base->id)->elm.battleAbility;
        tat = &((ccEnemyParam*)tp->personality)->real.attribute;
        tatElm = &ccGetEnemyParam(tp->base->id)->elm.attribute;
        adef = ccGetEnemyParam(tp->base->id)->Exdefense;
    }
    else if (tp->base->type & 0x80) {
        tbt = &((ccBossParam*)tp->personality)->real.battleAbility;
        tbtElm = &ccGetBossParam(tp->base->id)->elm.battleAbility;
        tat = &((ccBossParam*)tp->personality)->real.attribute;
        tatElm = &ccGetBossParam(tp->base->id)->elm.attribute;
        adef = ccGetBossParam(tp->base->id)->Exdefense;
    }
    else {
        return 0;
    }

    if (sid == -1) {
        if ((adef & 1) && tbt->pDef >= tbtElm->pDef) {
            result |= 1;
        }
        if ((adef & 2) && tbt->mDef >= tbtElm->mDef) {
            result |= 2;
        }
        if ((adef & 0x4) && tat->soil >= tatElm->soil) {
            result |= 0x4;
        }
        if ((adef & 0x8) && tat->water >= tatElm->water) {
            result |= 0x8;
        }
        if ((adef & 0x10) && tat->fire >= tatElm->fire) {
            result |= 0x10;
        }
        if ((adef & 0x20) && tat->wind >= tatElm->wind) {
            result |= 0x20;
        }
        if ((adef & 0x40) && tat->thunder >= tatElm->thunder) {
            result |= 0x40;
        }
        if ((adef & 0x80) && tat->dark >= tatElm->dark) {
            result |= 0x80;
        }
    }
    else {
        type = ccGetSkillParam(sid)->type;
        if (!(type & 0x70000) && ccCheckTarget(tp) && (tp->base->type & 0xE0)) {
            if ((adef & 1) && (type & 1) && tbt->pDef >= tbtElm->pDef) {
                result |= 1;
            }
            if ((adef & 2) && (type & 2) && tbt->mDef >= tbtElm->mDef) {
                result |= 2;
            }

            if (sid < 2) {
                return result;
            }
            if (ccSkillAttributeCheck(sid) == -1) {
                return result;
            }

            if ((adef & 0x4) && (type & 0x4) && tat->soil >= tatElm->soil) {
                result |= 0x4;
            }
            if ((adef & 0x8) && (type & 0x8) && tat->water >= tatElm->water) {
                result |= 0x8;
            }
            if ((adef & 0x10) && (type & 0x10) && tat->fire >= tatElm->fire) {
                result |= 0x10;
            }
            if ((adef & 0x20) && (type & 0x20) && tat->wind >= tatElm->wind) {
                result |= 0x20;
            }
            if ((adef & 0x40) && (type & 0x40) && tat->thunder >= tatElm->thunder) {
                result |= 0x40;
            }
            if ((adef & 0x80) && (type & 0x80) && tat->dark >= tatElm->dark) {
                result |= 0x80;
            }
        }
    }

    return result;
}
#endif
#endif
