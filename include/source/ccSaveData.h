#line 2 "D:\\usr\\RpgUS\\prog\\source\\ccSaveData.h"
#ifndef CCSAVEDATA_H
#define CCSAVEDATA_H

#include "types.h"
#include "libvu0.h"
#include "source/common.h"

class ccItemList {
public:
    /* 0x00 */ signed short id;
    /* 0x02 */ char category;
    /* 0x03 */ char num;
}; /* size 0x4 */
typedef char check_size_ccItemList[sizeof(ccItemList) == 0x4 ? 1 : -1];

class ccTradeList {
public:
    /* 0x00 */ ccItemList lst;
    /* 0x04 */ int sw;
}; /* size 0x8 */
typedef char check_size_ccTradeList[sizeof(ccTradeList) == 0x8 ? 1 : -1];

class GROWTH_PARAM {
public:
    /* 0x00 */ signed short level;
    /* 0x02 */ signed short size;
    /* 0x04 */ signed short smell;
    /* 0x06 */ signed short crooked;
    /* 0x08 */ signed short cruel;
    /* 0x0A */ signed short iq;
    /* 0x0C */ signed short pure;
    /* 0x0E */ signed short type[3];
    /* 0x14 */ int foodNum;
}; /* size 0x18 */
typedef char check_size_GROWTH_PARAM[sizeof(GROWTH_PARAM) == 0x18 ? 1 : -1];

#ifndef VERSION_JP
class pgRaceResult {
public:
    /* 0x0 */ signed short time; // Race ticks. Zero selects the course default.
    /* 0x2 */ signed short pgid;
}; /* size 0x4 */
#endif

class ccSaveData {
public:
    /* 0x00 */ char plName[24];
    /* 0x18 */ char plRealName[24];
    /* 0x30 */ ccItemList itemList[18][40];
    /* 0xB70 */ ccItemList plItemList[99];
    /* 0xCFC */ char impItemList[320];
    /* 0xE3C */ ccItemList spcTradeList[17][16];
    /* 0x127C */ ccItemList npcTradeList[48][16];
    /* 0x1E7C */ char tpcTradeListSW[24][3];
    /* 0x1EC4 */ signed short skillList[18][20];
    /* 0x2194 */ GROWTH_PARAM growth[5];
    /* 0x220C */ char talkNum[18];
    /* 0x2220 */ int partyMemberFlag;
    /* 0x2224 */ int partyMemberCall;
    /* 0x2228 */ int partyMemberCallStore;
    /* 0x222C */ int partyMemberExp;
    /* 0x2230 */ int partyMemberSave;
    /* 0x2234 */ signed short townMoveFlag;
    /* 0x2236 */ char dtWallpaper;
    /* 0x2237 */ char dtBgm;
    /* 0x2238 */ int dtWallpaperList[3];
    /* 0x2244 */ int dtBgmList[3];
    /* 0x2250 */ int dtStrList[5];
    /* 0x2264 */ char mailList[512];
    /* 0x2464 */ signed short mailOrderList[512];
    /* 0x2864 */ char webnewsList[128];
    /* 0x28E4 */ char bbsList[128][48];
    /* 0x40E4 */ int eventEntry[160][6];
    /* 0x4FE4 */ int gateList[5][5];
    /* 0x5048 */ int gateListMark[5][5];
    /* 0x50AC */ int gateRecord[5][20];
    /* 0x523C */ int wordList[15];
    /* 0x5278 */ signed short gateOrderList[5][64];
    /* 0x54F8 */ slong eventFlag[512];
    /* 0x64F8 */ char eventStatus[80];
    /* 0x6548 */ char areaBan[32][4];
    /* 0x65C8 */ int protectArea[5];
    /* 0x65DC */ int fountainRecord[100];
    /* 0x676C */ signed short fountainNum;
    /* 0x676E */ signed short erosion;
    /* 0x6770 */ char newGameFlag;
    /* 0x6771 */ char plcol;
    /* 0x6772 */ char crisis;
    /* 0x6773 */ char tactics;
    /* 0x6774 */ char timeIdolRank;
    /* 0x6775 */ char timeIdolRankStr[5][2][20];
    /* 0x683D */ char hyProccess[8][4];
#ifdef VERSION_JP
    /* 0x685D */ char hyItem;
#else
    /* 0x685D */ unsigned char hyItem;
#endif
    /* 0x685E */ signed short drainCount;
    /* 0x6860 */ signed short drainEvolution;
    /* 0x6862 */ signed short areaCount;
    /* 0x6864 */ signed short circleCount;
    /* 0x6866 */ signed short circleCompleteFieldCount;
    /* 0x6868 */ signed short circleCompleteDungeonCount;
    /* 0x686A */ char pcTradeCount[77];
    /* 0x68B7 */ char enemyKillCount[313];
    /* 0x69F0 */ signed short enemyKillArea[313][4];
    /* 0x73B8 */ int partyTime[17];
    /* 0x73FC */ int spcPresent[17];
    /* 0x7440 */ signed short itemBoxCount;
    /* 0x7442 */ signed short itemObjCount;
    /* 0x7444 */ signed short symbolCount;
    /* 0x7446 */ signed short pucciFoodCount[20];
    /* 0x746E */ signed short itemIdolCount;
    /* 0x7470 */ signed short fountainCount[2];
    /* 0x7474 */ signed short inuCount[9];
    /* 0x7488 */ ccSpcParam spcParam[18];
    /* 0x8400 */ int playTime;
    /* 0x8404 */ signed short assignPADaction;
    /* 0x8406 */ signed short assignPADpersonal;
    /* 0x8408 */ signed short assignPADchat;
    /* 0x840A */ signed short assignPADoption;
    /* 0x840C */ signed short assignPADmap;
    /* 0x840E */ signed short assignPADok;
    /* 0x8410 */ signed short assignPADcancel;
    /* 0x8412 */ signed short assignPADcamIn;
    /* 0x8414 */ signed short assignPADcamOut;
    /* 0x8416 */ signed short assignPADcamReset;
    /* 0x8418 */ signed short assignPADcamMode;
    /* 0x841A */ signed short screenX;
    /* 0x841C */ signed short screenY;
    /* 0x841E */ signed short mainVol;
    /* 0x8420 */ signed short seVol;
    /* 0x8422 */ signed short bgmVol;
    /* 0x8424 */ signed short output;
    /* 0x8426 */ char lastTown;
    /* 0x8427 */ char drainDemo;
    /* 0x8428 */ char vibration;
    /* 0x8429 */ char camType;
    /* 0x842A */ char clearFlag;
    /* 0x842B */ char parodyFlag;
#ifdef VERSION_JP
    /* 0x842C */ char reserved[256];
#else
    /* 0x842C */ char voice;
    /* 0x842D */ char mapMode[3];
    /* 0x8430 */ char strWinMode;
    /* 0x8431 */ char cameraMode;
#ifdef VERSION_US
    // Reserved for race records. The union keeps MWCC's bitwise copy.
    union {
        struct {
            /* 0x8432 */ pgRaceResult pgRaceResultTown[4][3];
            /* 0x8462 */ char pgRacePrize[4][3]; // Prize claims per course and place, up to three.
            /* 0x846E */ char reservedTail[190];
        };
        /* 0x8432 */ char reserved[250];
    };
#else
    /* 0x8432 */ pgRaceResult pgRaceResultTown[4][3];
    /* 0x8462 */ char pgRacePrize[4][3]; // Prize claims per course and place, up to three.
    /* 0x846E */ char reserved[190];
#endif

    void SetDefaultWord();
#endif
    void InitTradeItem();
    int GetEquipmentNum(int id, int type);
    void ChangeEquipment(int id, int type, int e);
    void AddSkill(int pid, int n);
    void AddItem(int pid, int ca, int iid, int n);
    int GetItemSlot(int pid);
    int GetPlItemSlot();
    void DelItem(int pid, int ca, int iid, int n);
    void AddPlItem(int ca, int iid, int n);
    void DelPlItem(int ca, int iid, int n);
    int GetPlItemNum(int ca, int iid);
    void AddFriendship(int sid, int num);
    void DelSpcTradeList(int pid, int n);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    void DelNpcTradeList(int id, int n);
#else
    void DelNpcTradeList(int pid, int n);
#endif
    int CheckEventEntry(int num);
    void ClearEventEntry(int num);
    void SetGateList(int t, int n);
    void SetGateRecord(int t, int n);
    int CheckFountain(int w);
    int CheckAreaBan(int field, int dungeon, int floor, int block);
    void SetAreaBan(int field, int dungeon, int floor, int block);
    void ClearAreaBan(int field, int dungeon, int floor, int block);
    int CheckTradeCount(int charType, int id);
    void AddTradeCount(int charType, int id);
    void AddLvErosion(int n, float f);
    void SetTimeIdolRank(int r, char* n, char* t);
    int CheckTimeIdolRankIn(int t);
    void NewMail(int num);
    void ReadNewMail(int num);
    ccSaveData();
    ~ccSaveData();
#ifdef VERSION_JP
    void Init();
#else
    void Init(int flag);
#endif
    void InitSpcParam();
    void SetSpcBaseMsg();
    void SetSpcItemTown();
    void SetTradeItemTown();
#ifdef VERSION_JP
    void NewGame();
#else
    void NewGame(int f);
#endif
    void LoadGame();
#ifndef VERSION_JP
    void ConvGame();
#endif

    void CheckWriteBbs(int& t, int& m);
    void SetSoundEnv();
    int GetItemNum(int pid, int ca, int iid);
    int CheckMail(int num);
    int GetMailStatus(int number) const
    {
        return mailList[number];
    }

    void SetMailStatus(int number, int status)
    {
        mailList[number] = status;
    }

    int GetMailOrder(int no) const
    {
        return mailOrderList[no];
    }

    void AddEnemyKill(int id)
    {
        enemyKillCount[id]++;
        if (enemyKillCount[id] > 99) {
            enemyKillCount[id] = 99;
        }
    }

    void SetEnemyKillArea(int id, int server, int a, int b, int c)
    {
        enemyKillArea[id][0] = server;
        enemyKillArea[id][1] = a;
        enemyKillArea[id][2] = b;
        enemyKillArea[id][3] = c;
    }

    void SetFountain(int w);

    int IsPartyMember(int n)
    {
        return partyMemberFlag & (1 << n);
    }

#ifdef VERSION_JP
    ccItemList* GetItemList(int id)
    {
        return itemList[id];
    }

    short* GetSkillList(int id)
    {
        return skillList[id];
    }

    ccSpcParam* GetSpcParam(int id)
    {
        return &spcParam[id];
    }
#elif defined(VERSION_US)
    ccItemList* GetItemList(int n)
    {
        return itemList[n];
    }

    ccSpcParam* GetSpcParam(int n)
    {
        return &spcParam[n];
    }
#else
    ccItemList* GetItemList(int id);
    short* GetSkillList(int id);
    ccSpcParam* GetSpcParam(int id);
#endif

    int GetDrainEvolution()
    {
        return drainEvolution;
    }

    int GetDtWallpaper()
    {
        return dtWallpaper;
    }

    GROWTH_PARAM* GetGrowth(int n)
    {
        return &growth[n];
    }

    int GetTimeIdolRank()
    {
        return timeIdolRank;
    }

    int GetDrainCount()
    {
        return drainCount;
    }

    int GetAreaCount()
    {
        return areaCount;
    }

    int GetErosion()
    {
        return erosion;
    }

    char* GetImpItemList()
    {
        return impItemList;
    }

#ifdef VERSION_JP
    ccItemList* GetSpcTradeList(int id)
    {
        return spcTradeList[id];
    }
#elif defined(VERSION_US)
    ccItemList* GetSpcTradeList(int n)
    {
        return spcTradeList[n];
    }
#else
    // Trade rows omit the player. Row 17 is member 18 in ccSaveData4.
    ccItemList* GetSpcTradeList(int id);
#endif

    int GetCircleCount()
    {
        return circleCount;
    }

    int GetItemBoxCount()
    {
        return itemBoxCount;
    }

    int GetFountainCount(int n)
    {
        return fountainCount[n];
    }

    int GetCrisis()
    {
        return crisis;
    }

    ccItemList* GetPlItemList()
    {
        return plItemList;
    }

#ifdef VERSION_JP
    int CheckTalkNum(int id)
    {
        return talkNum[id];
    }

    int CheckPartyTime(int id);
    void AddPartyTime(int id);
#elif defined(VERSION_US)
    char GetMapMode(int n)
    {
        return mapMode[n];
    }

    int CheckTalkNum(int id)
    {
        return talkNum[id];
    }
#else
    char GetMapMode(int n)
    {
        return mapMode[n];
    }

    int CheckTalkNum(int id);
    int CheckPartyTime(int id);
    void AddPartyTime(int id);
#endif

    int GetTactics()
    {
        return tactics;
    }

    int GetWebnewsList(int id)
    {
        return webnewsList[id];
    }

#ifdef VERSION_US
    ccItemList* GetNpcTradeList(int n)
    {
        return npcTradeList[n];
    }
#else
#ifdef VERSION_JP
    ccItemList* GetNpcTradeList(int id)
    {
        return npcTradeList[id];
    }
#else
    // GetNpcTradeListIndex maps NPC IDs to trade rows.
    ccItemList* GetNpcTradeList(int id);
#endif

    int GetNpcTradeListIndex(int id);

    int CheckSpcPresent(int id);
#endif

    int GetInuCount(int n)
    {
        return inuCount[n];
    }

    short* GetEnemyKillArea(int n)
    {
        return enemyKillArea[n];
    }

    int GetPucciFoodCount(int n)
#ifdef VERSION_JP
    {
        return pucciFoodCount[n];
    }

    void AddSpcPresent(int id, int n)
#endif
    {
#ifdef VERSION_JP
        spcPresent[id - 1] += n;
        if (spcPresent[id - 1] > 9999999) {
            spcPresent[id - 1] = 9999999;
        }
#else
        return pucciFoodCount[n];
#endif
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    void SetTradeCount(int charType, int id, int n);
    int SetPgRaceResult(int tn, short time, short pgid);
    void SetTalkNum(int id, int n);
    void SetPartyTime(int id, int n);
    void SetSpcPresent(int id, int n);
    void AddSpcPresent(int id, int n);
#endif
}; /* size 0x8530 */
typedef char check_size_ccSaveData[sizeof(ccSaveData) == 0x8530 ? 1 : -1];

inline void SetWordFlag(ccSaveData* data, int id)
{
    data->wordList[id / 32] |= 1U << (id % 32);
}

extern ccSaveData* saveData;

#if defined(VERSION_KR) || defined(VERSION_PAL)
#ifdef VERSION_PAL
extern slong volumeClearFlag;
extern slong bootCheckEndFlag;
#endif

// Party members 18 to 20 and NPC trade rows 48 to 53.
class ccSaveData4 {
public:
    /* 0x000 */ ccItemList itemList[3][40];
    /* 0x1E0 */ ccItemList spcTradeList[3][16];
    /* 0x2A0 */ ccItemList npcTradeList[6][16];
    /* 0x420 */ signed short skillList[3][20];
    /* 0x498 */ char talkNum[3];
    /* 0x49C */ int partyTime[3];
    /* 0x4A8 */ int spcPresent[3];
    /* 0x4B4 */ ccSpcParam spcParam[3];
    // Party members first, then NPCs.
    /* 0x748 */ char pcTradeCount[9];
    /* 0x754 */ int itemComplete[16][4];

    ccItemList* GetItemList(int n)
    {
        return itemList[n];
    }

    ccItemList* GetSpcTradeList(int n)
    {
        return spcTradeList[n];
    }

    ccItemList* GetNpcTradeList(int n)
    {
        return npcTradeList[n];
    }

    short* GetSkillList(int n)
    {
        return skillList[n];
    }

    ccSpcParam* GetSpcParam(int n)
    {
        return &spcParam[n];
    }

    void UpdatePartyTime(int n);

    void AddTradeCount(int n)
    {
        pcTradeCount[n]++;
        if (pcTradeCount[n] > 99) {
            pcTradeCount[n] = 99;
        }
    }

    void AddSpcPresent(int n, int add)
    {
        spcPresent[n] += add;
        if (spcPresent[n] > 9999999) {
            spcPresent[n] = 9999999;
        }
    }

    ccSaveData4();
    int GetItemCompleteIndex(int category);
    void InitItemComplete();
    void SetItemComplete(int ca, int id);
    int CheckItemComplete(int ca, int id);
}; /* size 0x854 */
typedef char check_size_ccSaveData4[sizeof(ccSaveData4) == 0x854 ? 1 : -1];

// A slot stores both blocks consecutively, with no trailing struct alignment.
enum { SAVE_SLOT_BYTES = sizeof(ccSaveData) + sizeof(ccSaveData4) };

extern ccSaveData4* saveData4;
#endif

extern ccItemList tpcTradeList[][3][4];

extern ccTradeList npcDefTradeList[][16];
extern signed short npcTradeRateTbl[][14];
extern ccTradeList spcDefTradeList[][16];
extern signed short spcTradeRateTbl[][14];
#if defined(VERSION_KR) || defined(VERSION_PAL)
extern signed short spcPresentRateTbl[][14];
extern ccItemList spcPresentExceptList[][16];
#endif

inline ccSaveData* SaveOf()
{
    return saveData;
}

// "#0" and "#1" in messages expand to these
inline char* PlName()
{
    return saveData->plName;
}

inline char* PlRealName()
{
    return saveData->plRealName;
}

inline char EventStatus(ccSaveData* s, int id)
{
    return s->eventStatus[id];
}

inline int WallOn(ccSaveData* sd, int no)
{
    return *(no / 32 + sd->dtWallpaperList) & (1 << (no % 32));
}

inline int BgmOn(ccSaveData* sd, int no)
{
    return *(no / 32 + sd->dtBgmList) & (1 << (no % 32));
}

inline int BbsFlag(int th, int msg)
{
    return SaveOf()->bbsList[th][msg];
}

inline int CheckPartyMemberExp(ccSaveData* data, int member)
{
    return data->partyMemberExp & (1 << member);
}

inline int GetCamType(ccSaveData* sd)
{
    return sd->camType;
}

inline void SetCamType(ccSaveData* sd, int t)
{
    sd->camType = t;
}

inline void BreakProtect(ccSaveData* s, int code)
{
    s->protectArea[code / 32] |= 1 << (code % 32);
}

inline short* SkillListOf(ccSaveData* s, int id)
{
#ifdef VERSION_US
    return s->skillList[id];
#else
    return s->GetSkillList(id);
#endif
}

// Each row holds present values by item kind and favorites padded with -1.

#endif
