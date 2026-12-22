#line 2 "D:\\usr\\RpgUS\\prog\\source\\personal.h"
#ifndef PERSONAL_H
#define PERSONAL_H

#include "libvu0.h"
#include "source/ccnavi.h"

class ccAI;
class ccChar;

class ccAIParam {
public:
    /* 0x00 */ int job;
    /* 0x04 */ float cautionRange;
    /* 0x08 */ float territory;
    /* 0x0C */ float armsRange;
    /* 0x10 */ float attackRange;
    /* 0x14 */ float stopRange;
    /* 0x18 */ float noTurnRange;
    /* 0x1C */ short healRate;
    /* 0x1E */ short mercy;
    /* 0x20 */ short savingSP;
    /* 0x22 */ short dymmyParam3;
}; /* size 0x24 */
typedef char check_size_ccAIParam[sizeof(ccAIParam) == 0x24 ? 1 : -1];

class ccAISysMsg {
public:
    /* 0x00 */ int name;
    /* 0x04 */ int param;
    /* 0x08 */ void* pointer;
    /* 0x0C */ short state;
    /* 0x0E */ unsigned short sender;
    /* 0x10 */ unsigned short receiver;
    /* 0x12 */ unsigned short priority;
    /* 0x14 */ unsigned int deliveryTime;
}; /* size 0x18 */
typedef char check_size_ccAISysMsg[sizeof(ccAISysMsg) == 0x18 ? 1 : -1];

class ccAIEntry {
public:
    /* 0x00 */ short id;
    /* 0x02 */ short msgMax;
    /* 0x04 */ short msgNum;
    /* 0x06 */ short msgTop;
    /* 0x08 */ short msgTail;
    /* 0x0C */ ccAISysMsg msgBuff[10];
}; /* size 0xFC */
typedef char check_size_ccAIEntry[sizeof(ccAIEntry) == 0xFC ? 1 : -1];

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
#ifdef VERSION_JP
    /* 0x02 bit 0 */ unsigned char skillMask : 5;
    /* 0x02 bit 5 */ unsigned char chatRequest : 1;
#else
    /* 0x02 bit 0 */ unsigned char chatRequest : 1;
    /* 0x03 */ unsigned char skillMask;
#endif
    /* 0x04 */ short strategyCMD;
    /* 0x06 */ short strategy;
    /* 0x08 */ int mode;
    /* 0x0C */ int modeOld;
    /* 0x10 */ int count;
    /* 0x14 */ ccAIParam* param;
    /* 0x18 */ ccChar* bodyPtr;
    /* 0x1C */ ccChar* targetPtr;
    /* 0x20 */ ccChar* targetPtrCCmd;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x24 */ ccChar* targetPtrAssign;
#endif
    /* 0x24, KR/PAL 0x28 */ char chatText[80];
    /* 0x74, KR/PAL 0x78 */ short remoteCmd;
    /* 0x76, KR/PAL 0x7A */ short chatCmd;
    /* 0x78, KR/PAL 0x7C */ short chatCmdNew;
    /* 0x7A, KR/PAL 0x7E */ short chatCmdSkill;
    /* 0x7C, KR/PAL 0x80 */ int chatCmdItem;
    /* 0x80, KR/PAL 0x84 */ short arrivalChatCnt;
    /* 0x82, KR/PAL 0x86 */ short chatCmdTime;
    /* 0x84, KR/PAL 0x88 */ short atkDellay;
    /* 0x86, KR/PAL 0x8A */ short actType;
    /* 0x88, KR/PAL 0x8C */ short actTypeOld;
    /* 0x8A, KR/PAL 0x8E */ short actTime;
    /* 0x8C, KR/PAL 0x90 */ short actStep;
    /* 0x8E, KR/PAL 0x92 */ short actCnt;
    /* 0x90, KR/PAL 0x94 */ char atkMsgCnt;
    /* 0x91, KR/PAL 0x95 */ char dmgMsgCnt;
    /* 0x92, KR/PAL 0x96 */ short actDummy;
    /* 0x94, KR/PAL 0x98 */ short actSkill;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x9A */ short damageMax;
    /* 0x9C */ short damageMax2;
#endif
    /* 0x96, KR/PAL 0x9E */ short lastMarker;
    /* 0x98, KR/PAL 0xA0 */ short noMoveCnt;
    /* 0x9A, KR/PAL 0xA2 */ unsigned short gDeg;
    /* 0x9C, KR/PAL 0xA4 */ short gRotSp;
    /* 0x9E, KR/PAL 0xA6 */ short gPoint;
    /* 0xA0, KR/PAL 0xA8 */ float distPl;
    /* 0xA4, KR/PAL 0xAC */ float dircPl;
    /* 0xA8, KR/PAL 0xB0 */ float distTg;
    /* 0xAC, KR/PAL 0xB4 */ float dircTg;
    /* 0xB0, KR/PAL 0xB8 */ short attackCycle;
    /* 0xB2, KR/PAL 0xBA */ short atkTargetCnt;
    /* 0xB4, KR/PAL 0xBC */ short detourCnt;
#ifndef VERSION_JP
    /* 0xBE, US 0xB6 */ short levelOld;
#endif
    /* 0xB8, KR/PAL 0xC0 */ float territory;
    /* 0xBC, KR/PAL 0xC4 */ float attackRange;
    /* 0xC0, KR/PAL 0xC8 */ float stopRange;
    /* 0xC4, KR/PAL 0xCC */ float noTurnRange;
    /* 0xD0 */ sceVu0FVECTOR posOld;
    /* 0xE0 */ sceVu0FVECTOR gPos;
    /* 0xF0 */ ccNavi navi;
    /* 0x160 */ ccAIEntry sysMsg;

    ccAI(int spcID);

#if defined(VERSION_KR) || defined(VERSION_PAL)
    void ChangeRotSp(short n)
    {
        gRotSp = n;
    }

    void ChangeDircZ(unsigned short d)
    {
        gDeg = d;
    }

    void NormalMode()
    {
        manualSW = 0;
    }
#endif
    void Imprint(int spcID);
    int Brains();
    int ActInField();
    int ActInDungeon();
    int ActInTown();
    int ManualControl();
    void SetDircZ(unsigned short dd);
    void FollowPlayer();
    void LeavePlayer();
    void FollowTarget(ccChar* target);
#ifndef VERSION_JP
    void FollowTargetTown(ccChar* target);
#endif
    void FollowBeacon();
    void FollowTargetDirc(ccChar* target);
#ifdef VERSION_JP
    float TownNavigator(float* goal, float* start, int dest);
    float TownNavigatorPoint(float* goal, float* start, int n);
    float TownNavigatorPos(float* start, float* goal);
    float MoveP2P(float* p1, float* p2);
#else
    int TownNavigator(float* goal, float* start, int dest);
    int TownNavigatorPoint(float* goal, float* start, int n);
    int TownNavigatorPos(float* start, float* goal);
    float MoveP2P(float* p1, float* p2, int runFlag);
#endif
    float DistanceToTarget(ccChar* tt);
    float DirectionOfTarget(ccChar* tt);
    void SetTargetPosDirc(float* tp);
    void Greeting(ccChar* target, int n);
    void ManualMode();
    void SetRemoteCmd(int cmd);
    void SetGoalPos(float* v, int t);
    void RequestChatCmd(int cmd, ccChar* tp, int skillID);
    int ChatCommandFulfilCheck();
    void ChatCommand();
    int CureSPC(ccChar* target, int sid);
    int CureOtherSPC(int sid);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int CureOnlyCharmConfusionOtherSPC(int sw);
    int CureOnlyParalysisSleepOtherSPC(int sw);
#else
    int CureOnlyCharmConfusionOtherSPC();
    int CureOnlyParalysisSleepOtherSPC();
#endif
    int CurePoisonSPC();
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int CurePoisonSanityCurseSPC(int sw);
#endif
    int ChatCommandDeBuffPlz();
    int ChatCommandBuffPlz();
#ifdef VERSION_JP
    void ChatMessage(char* message, char* temp);
    void ChatMessageModify(char* message, char* temp);
    void ChatMessageSender();
    void AffectMessages(int words, ccChar* pp);
#else
    void ChatMessage(char* message, char* temp, char* arg1, char* arg2);
    void ChatMessageModify(char* message, char* name, char* arg1, char* arg2);
    void ChatMessageSender();
    void AffectMessages(int words, ccChar* pp, int sid);
#endif
    void AttackTarget(ccChar* target);
    ccChar* SearchTarget(int targetType, int forceFlag);
    ccChar* SearchTargetNear(int targetType, int forceFlag);
    int CountTargetInArea(int targetType, float range);
#ifndef VERSION_JP
    int levelCheck();
#endif
    ccChar* SearchDebuffUnusedEnemy(int sid);
    ccChar* SearchBuffUnusedFellow(int sid);
    int CheckTarget(ccChar* tp);
    int CheckSkillList(int skillID);
    int CheckSkillList2(int stype, int ttype);
    int CheckBuffSkillListNum();
    int CheckDebuffSkillListNum();
    int CheckHealHpSkill();
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int CheckHealParty(float rate);
#else
    int CheckHealParty(int flag);
#endif
    int SearchHealSkill(ccChar* tp);
    int CheckUsableItem(int itemID);
    int CheckItemList(int itemID);
    int CheckItemList2(int itype);
    int ConsumeItemList(int itemID);
    int SearchItemListBySkill(int n);
    int SearchItemListByHeal(int n);
    int SearchItemListByBuff();
    int SearchItemListByDebuff();
#ifndef VERSION_JP
    int SearchItemListByMagicAttack();
#endif
    int StopNormalAttack();
    int UseSkill(int sid, ccChar* target);
    int UseItem(int iid, ccChar* target);
    void ChangeMode(int n, int f);
#ifdef VERSION_JP
    int CheckNeedHealing(ccChar* p, int flag);
#elif defined(VERSION_US)
    int CheckNeedHealing(ccChar* tp, int flag);
#else
    int CheckNeedHealingByRate(ccChar* tp, float rate);
#endif
    int CheckConditionMinus(ccChar* p, int n);
    int CheckFrontObstacle(float d);
    int CheckFrontObstacleF(float* goal);
    void SysMsgEntry();
    void SysMsgWithdrawal();
    int ReadSysMsg();
    int ReadSysMsg2();
    int ChatCommandExecute();
#ifdef VERSION_JP
    void ChatMessageAttackTarget();
#else
    int ChatMessageAttackTarget(ccChar* tp);
#endif
    void ChatMessageStandbyAccept();
#ifndef VERSION_JP
    int MessageIndex();
#endif
    void ChatMessageAccept();
    void ChatMessageSkillAttackAccept();
    void ChatMessageNotUseSkillAccept();
    void ChatMessageBuffAccept();
    void ChatMessageDebuffAccept();
    void ChatMessageHealStart();
    void ChatMessageCureStart();
    void ChatMessageResurrectStart();
    void ChatMessageOOM();
    void ChatMessageCanNot();
    void ChatMessageNoBattleModeDeny();
    void ChatMessageGhost();
    void ChatMessageConditionMinus();
#ifdef VERSION_JP
    void ChatMessageThanksHeal(ccChar* tp);
#else
    void ChatMessageThanksHeal(ccChar* tp, int hp);
#endif
    void ChatMessageThanksResurrect(ccChar* tp);
    void ChatMessageThanksBuff(ccChar* tp);
    void ChatMessageUseOcarina();
    void ChatMessageNoOcarinaDeny();
    void ChatMessageDisableOcarinaDeny();
    void ChatMessageEnteredField();
    void ChatMessageVictory();
    void ChatMessageNeutral();
#ifndef VERSION_JP
    void ChatMessageHealPlz();
#endif
    void ChatMessageTreatmentPlz();
    void ChatMessageResurrectPlz();
    void ChatMessageReencounter();
    void ChatMessageEnteredTown();
    void ChatMessageChatCmdAccept(int cmd);
    void ChatMessageDamage(int dmg);
#ifdef VERSION_JP
    void ChatMessageAttack(ccChar* tp, int dmg);
#else
    void ChatMessageAttack(ccChar* tp, int dmg, int sid);
#endif
    void ChatMessageEquipOK();
#ifndef VERSION_JP
    void ChatMessageEquipNOT(int stat);
#endif
    void ChatMessageAttributeCritical();
    void ChatMessageAttributeGuard(int atype);
    void ChatMessageAttributeFollow(int atype);
#ifndef VERSION_JP
    void ChatMessageHealPlzAccept();
    void ChatMessageSkillAccept();
    void ChatMessageAssignAccept();
#endif
    void ChatMessageConditionModify(int sid);
#ifndef VERSION_JP
    void ChatMessageWaitPlz();
    void ChatMessageGhostCondition();
    void ChatMessageLevelDown();
    void ChatMessageLevelUp();
    void ChatMessagePresentOtherFellow(ccChar* tp);
    void ChatMessageDeadOtherFellow(char* tname);
    void ChatMessageOpenTrapBox();
    void ChatMessageQuitPucciguso();
#endif
    void ChatMessageConditionModifyEnemy();
#ifndef VERSION_JP
    void ChatMessageOpenTreasureBox();
#endif
    void ChatMessageALotOfEnemy();
    void ChatMessageBetterWeapon(char* tname);
    void ChatMessageWorseWeaponMessages(char* tname);
    void ChatMessageFellowIsHighLevel(char* tname);
#ifdef VERSION_US
    void ChatMessageGratsLevelUp(ccChar* tp);
    void ChatMessageWalkingTalk();
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    void ChatMessageGratsLevelUp(ccChar* tp);
    void ChatMessageWalkingTalk();
    void ChatMessagePhysicGuard();
    void ChatMessageMagicGuard();
    void ChatMessageUseItem(int iid);
    void ChatMessageUseLastItem(int iid);
    void ChatMessageOutOfBuff();
    void ChatMessageOutOfDebuff();
#endif
    int Reconnoiter();
    void ChangeStrategyCMD(int n);
    void ChangeStrategy(int n);
    int CheckTargetConditionBySkill(ccChar* tp, int sid);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int DebuffForUnusedEnemy(int sid, int sw);
    int BuffForUnusedFellow(int sid, int sw);
#else
    int DebuffForUnusedEnemy(int sid);
    int BuffForUnusedFellow(int sid);
#endif
    int SelectAttackSkill(ccChar* tp);
    int CheckSkillMask();
#ifdef VERSION_JP
    ccChar* CheckBossEntry();
#else
    ccChar* CheckSkillOtherSPC(int sid);
    ccChar* CheckHealSkillOtherSPC(int hp);
    ccChar* CheckBossEntry(int n);
#endif
    int CheckSolution(int n, ccChar* tp);
#ifndef VERSION_JP
    int CheckHealingSchedule();
    int CheckSchedule();
#endif
    int SysMsgFromMeToMe(int n, ccChar* tp, int t, int p, ccChar* pp);
    int ChatCommandHealPlz();
#ifdef VERSION_JP
    int ResurrectSPC();
    int HealSPC(ccChar* target, float rate);
#else
#ifdef VERSION_US
    int ResurrectSPC();
    int HealSPC(ccChar* target, float rate);
#else
    int ResurrectSPC(int sw);
    int HealSPC(ccChar* target, float rate, int sw);
#endif
    int HealPlzNormalMode();
    int HealPlzBattleMode();
    int CheckGoalBeaconPos(float* p);
    float CheckEyeLineToTarget(ccChar* tp);
#ifndef VERSION_US
    void receiveDamage(int dmg);
    int EmergencyCheck();
    int CheckDeBuff();
    int CheckBuff();
    void EndOfTalk();
#endif
    void SetLevelOld(int level)
    {
        levelOld = level;
    }
#endif

    void Invite()
    {
        inviteFlag = 1;
#ifdef VERSION_JP
        actType = 3;
#else
        actType = 0x5F;
#endif
        arrivalChatCnt = -1;
    }

    bool CheckArmsRange(float d)
#ifndef VERSION_US
    {
        bool hit;

        if (-1.0f == d) {
            hit = distTg <= param->armsRange;
        }
        else {
            hit = d <= param->armsRange;
        }

        return hit;
    }

#ifdef VERSION_JP
    bool CheckAttackRange(float d)
#else
    ccChar* GetBodyPtr()
#endif
#endif
    {
#ifdef VERSION_JP
        bool hit;

        if (-1.0f == d) {
            hit = distTg <= param->attackRange;
        }
        else {
            hit = d <= param->attackRange;
        }

        return hit;
#elif defined(VERSION_US)
        bool hit;

        if (-1.0f == d) {
            hit = distTg <= param->armsRange;
        }
        else {
            hit = d <= param->armsRange;
        }

        return hit;
#else
        return bodyPtr;
#endif
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    unsigned char GetFirstTime()
#else
    ccChar* GetBodyPtr()
#endif
    {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        return firstTime;
#else
        return bodyPtr;
#endif
    }
}; /* size 0x260 */
typedef char check_size_ccAI[sizeof(ccAI) == 0x260 ? 1 : -1];

class ccAISystem {
public:
    /* 0x00 */ unsigned int time;
    /* 0x04 */ short entryNum;
    /* 0x06 */ short historyTop;
    /* 0x08 */ short nextID;
#ifdef VERSION_JP
    /* 0x0C */ ccAISysMsg msgBuff[50];
    /* 0x4BC */ ccAISysMsg msgHistory[50];
#else
    /* 0x0C */ ccAISysMsg msgBuff[16];
    /* 0x18C */ ccAISysMsg msgHistory[16];
#endif
    /* 0x30C, JP 0x96C */ ccAIEntry* entry[5];
    /* 0x320, JP 0x980 */ ccAI* entryAI[5];

    ccAISystem();
    int AddEntry(ccAI* a, ccAIEntry* p);
    int SendMessage(ccAISysMsg* m);
    ccAISysMsg* SearchHistoryMessage(unsigned int n, int t);
    ccAISysMsg* SearchHistoryMessageP(unsigned int n, int p, int t, void* ptr);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccAISysMsg* SearchDelayMessageBuff(unsigned short r);
    ccAISysMsg* SearchDelayMessageDebuff(unsigned short r);
    ccAISysMsg* SearchMessageBuff(unsigned short r, int t);
    ccAISysMsg* SearchMessageResurrect(unsigned short tid, unsigned short rid, int t);
    ccAISysMsg* SearchMessageUseSomething(int n, int p, int t);
#endif
    int CalcEstimateDamage(ccChar* p, int t);
    int DeleteDelayMessage(unsigned int n, unsigned short s, unsigned short r);

    unsigned int Time()
    {
        return time;
    }

    ccAISysMsg* NewMessage()
    {
        int i;

#ifdef VERSION_JP
        for (i = 0; i < 50; i++) {
            if (msgBuff[i].name == -1) {
                msgBuff[i].param = 0;
                msgBuff[i].pointer = 0;
                msgBuff[i].state = 0;
#else
        for (i = 0; i < 16; i++) {
            if (!msgBuff[i].state) {
                msgBuff[i].param = 0;
                msgBuff[i].pointer = 0;
                msgBuff[i].state = 1;
#endif
                msgBuff[i].sender = 0xFFFF;
                msgBuff[i].receiver = 0xFFFF;
                msgBuff[i].priority = 0;
                return &msgBuff[i];
            }
        }

        return 0;
    }

    ccAISysMsg* SearchQueued(unsigned int n)
    {
        int i;

#ifdef VERSION_JP
        for (i = 0; i < 50; i++) {
            if (msgBuff[i].name == n) {
                return &msgBuff[i];
            }
        }
#else
        for (i = 0; i < 16; i++) {
            if (msgBuff[i].state && msgBuff[i].name == n) {
                return &msgBuff[i];
            }
        }
#endif

        return 0;
    }

    ccAISysMsg* SearchQueuedP(int n, int p, void* ptr)
    {
        int i;

#ifdef VERSION_JP
        for (i = 0; i < 50; i++) {
            if (msgBuff[i].name == n && msgBuff[i].param == p && msgBuff[i].pointer == ptr) {
                return &msgBuff[i];
            }
        }
#elif defined(VERSION_US)
        for (i = 0; i < 16; i++) {
            if (msgBuff[i].state && msgBuff[i].name == n && msgBuff[i].param == p && msgBuff[i].pointer == ptr) {
                return &msgBuff[i];
            }
        }
#else
        for (i = 0; i < 16; i++) {
            if (msgBuff[i].state && msgBuff[i].name == n && msgBuff[i].param == p) {
                if (!ptr || msgBuff[i].pointer == ptr) {
                    return &msgBuff[i];
                }
            }
        }
#endif

        return 0;
    }

    // n is the message class (name's high 16 bits)
    ccAISysMsg* SearchMessage(unsigned int n, unsigned short r)
    {
        int i;

#ifdef VERSION_JP
        for (i = 0; i < 50; i++) {
            if ((msgBuff[i].name & 0xFFFF0000) == n && msgBuff[i].receiver == r) {
                return &msgBuff[i];
            }
        }
#else
        for (i = 0; i < 16; i++) {
            if (msgBuff[i].state && (msgBuff[i].name & 0xFFFF0000) == n && msgBuff[i].receiver == r) {
                return &msgBuff[i];
            }
        }
#endif

        return 0;
    }

    void Deliver()
    {
        int i;

#ifdef VERSION_JP
        for (i = 0; i < 50; i++) {
            if (msgBuff[i].name != -1 && SendMessage(&msgBuff[i]) == 1) {
                msgBuff[i].name = -1;
            }
        }
#else
        for (i = 0; i < 16; i++) {
            if (msgBuff[i].state && SendMessage(&msgBuff[i]) == 1) {
                msgBuff[i].name = -1;
                msgBuff[i].state = 0;
            }
        }
#endif
    }

    ccAI* EntryAI(int n)
    {
        int i;

        for (i = 0; i < 5; i++) {
            if (entry[i] && entry[i]->id == n) {
                return entryAI[i];
            }
        }

        return 0;
    }

    int EntryIndex(int n)
    {
        int i;

        for (i = 0; i < 5; i++) {
            if (entry[i] && entry[i]->id == n) {
                return i;
            }
        }

        return -1;
    }

    ccChar* CheckEntryChar(int n)
    {
        int i;

        for (i = 0; i < 5; i++) {
            if (entry[i] && entry[i]->id == n) {
                return entryAI[i]->bodyPtr;
            }
        }

        return 0;
    }

    void Withdrawal(int id)
    {
        int i;

        for (i = 0; i < 5; i++) {
            if (entry[i] && entry[i]->id == id) {
                entry[i]->id = -1;
                entry[i] = 0;
                entryAI[i] = 0;
                entryNum--;
                break;
            }
        }
    }
}; /* size 0x334, JP 0x994 */
#ifdef VERSION_JP
typedef char check_size_ccAISystem[sizeof(ccAISystem) == 0x994 ? 1 : -1];

extern ccAISystem* ccAISys;

int ccAISysMsgSend(int name, short state, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime);
int ccAISysMsgSendP(int name, short state, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, int param, void* ptr);
#else
typedef char check_size_ccAISystem[sizeof(ccAISystem) == 0x334 ? 1 : -1];

extern ccAISystem* ccAISys;

extern int SelectAttackSkillResult;

int ccAISysMsgSend(int name, short, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime);
int ccAISysMsgSendP(int name, short, unsigned short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, int param, void* ptr);
#endif
int ccSkillDamageValue(ccChar* cp, ccChar* tp, int sid);

ccChar* ccAISysMsgCheckEntryChar(int n);
#if defined(VERSION_KR) || defined(VERSION_PAL)
ccAISysMsg* ccAISysMsgSearchDelayBuff(unsigned short r);
ccAISysMsg* ccAISysMsgSearchDelayDebuff(unsigned short r);
ccAISysMsg* ccAISysMsgSearchBuff(unsigned short r, int t);
#endif
int ccAISysMsgEntry(ccAI* a, ccAIEntry* p);
int ccAISysMsgReceiveTail(ccAIEntry* receiver, ccAISysMsg* message);
int ccAISysMsgReceiveTop(ccAIEntry* receiver, ccAISysMsg* message);
void ccAISysMsgWithdrawal(int id);
void ccThAISystem(void* data);
void ccThAISystemDelete(void*);
#if defined(VERSION_KR) || defined(VERSION_PAL)
int ccCheckItemRecoveryValue(int iid);
#endif
char* getAttributeStr(int atype, int sw);

#ifdef VERSION_JP
ccAISysMsg* ccAISysMsgSearchHistory(unsigned int n, int t);
ccAISysMsg* ccAISysMsgSearchDelay(unsigned int n);
ccChar* checkSkillOtherSPC(ccChar* mp, int sid);
ccChar* checkHealSkillOtherSPC(ccChar* mp);
#elif defined(VERSION_US)
int ccAISysMsgDeleteDelay(unsigned int n, unsigned short s, unsigned short r);
#else
int ccCheckResist(ccChar* tp, int sid);

int ccAISysMsgDeleteDelay(unsigned int n, unsigned short s, unsigned short r);
#endif

#endif
