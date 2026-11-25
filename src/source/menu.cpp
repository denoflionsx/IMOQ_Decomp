#line 2 "D:\\usr\\RpgUS\\prog\\source\\menu.cpp"
#include "source/menu.h"
#include "source/dtmenu.h"
#include "source/menuwin.h"
#include "source/message.h"

#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "string.h"

#include "source/effect.h"
#include "source/evmng.h"
#include "source/itemlist.h"
#include "source/shoplist.h"
#include "source/skill.h"
#include "source/trapitemlist.h"
#include "source/useitem.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/enemy.h"
#include "source/enetable.h"
#include "source/entctrl.h"
#include "source/event.h"
#include "source/filelib.h"
#include "source/gamectrl.h"
#include "source/gimmick.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/personal.h"
#include "source/pgbreed.h"
#include "source/pgrace.h"
#include "source/sdmng.h"
#include "source/skillparam.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/spcchar.h"
#include "source/stream.h"
#include "source/condition_icon.h"
#include "source/uprollstr.h"
#include "source/world_man.h"
#include "source/spc.h"
#include "source/merchan.h"
#include "source/evmsg.h"
#include "source/fetbl.h"
#include "source/menumsg.h"
#include "source/msgtbl.h"
#include "source/strdemo.h"
#include "source/strmsg.h"
#include "source/book.h"
#include "source/desktop_flags.h"

#include "system/fade.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccStrParty {
public:
    /* 0x00 */ ccClump* cmp[3];
    /* 0x0C */ ccAnm* anm[3];
}; /* size 0x18 */

// Gate hacking: four virus core counts set against the area's protect
class ccHackMenu {
public:
    /* 0x00 */ int crystal;
    /* 0x04 */ int frame;
    /* 0x08 */ int complete;
    /* 0x0C */ int fontStatus;
    /* 0x10 */ int fontAlpha;
    /* 0x14 */ int select;
    /* 0x18 */ int selectCnt;
    /* 0x1C */ int selectOld;
    /* 0x20 */ int setNum[4];
    /* 0x30 */ sceVu0FMATRIX mat;
    /* 0x70 */ ccStream* ccs;
    /* 0x74 */ ccLayer* layer;
    /* 0x78 */ ccLayer* maskLayer;
    /* 0x7C */ ccAnm* camAnm;
    /* 0x80 */ ccAnm* backAnm;
    /* 0x84 */ ccAnm* crystalAnm;
    /* 0x88 */ ccAnm* frameAnm;
    /* 0x8C */ ccAnm* compAnm;
    /* 0x90 */ ccSprite* hackMask;

    ccHackMenu(ccStream* c);
    ~ccHackMenu()
    {
        delete hackMask;
        delete compAnm;
        delete frameAnm;
        delete crystalAnm;
        delete backAnm;
        delete camAnm;
        delete maskLayer;
        delete layer;
    }

    void SetView(ccLayer* l)
    {
        ccAnm* a;
        ccCam* c;

        ccLayer::active = l;
        a = camAnm;
        c = a->cam;
        l->view->SetView(*c, 0);
    }

    void Draw();
    int Select();
}; /* size 0xA0 */
typedef char check_size_ccHackMenu[sizeof(ccHackMenu) == 0xa0 ? 1 : -1];

static void ccThEquipMenu(ccTscb* tscb);
static void ccThPartyAdd(ccTscb* tsm);
static void ccEquipChangeMenuSub(int spcNum, ccCondition* con, ccCharParamElement* real, short* sklist, int ca, int sid);
static void ccThStrParty(ccTscb* tscb);
static void ccThGtHackMenu(ccTscb* tsm);
static inline void SetSpeedValue(ccChar* c, float v)
{
    c->condition.speedValue = v;
}

static inline void SetConditionNum(ccChar* c, int n)
{
    c->conditionNum = n;
}

static char** ccCheckMenuFaceName(int n);
static char** ccCheckMenuFaceNameParty(int num);
static void ccThStrPartyDelete(void* t);
// Static: the main image has a function of the same name
static void ccThControllerMenu(ccTscb* tsm);

// scePadGetState's result; 0 is a disconnected pad
static inline int PadConnected(ccPad* pad)
{
    int ret = pad->status == 0 ? 0 : 1;
    return ret;
}

static inline int SelectedEntry(ccMenuList* l)
{
    return l->data[l->select];
}

static inline int CancelPush()
{
    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        ccSeOn(19);
        return saveData->assignPADcancel;
    }

    return 0;
}

static inline int OkPush()
{
    if (ccSys->pad[0].push & saveData->assignPADok) {
        ccSeOn(18);
        return saveData->assignPADok;
    }

    return 0;
}

static inline void SaveScreenOffset(ccSaveData* s, int x, int y)
{
    s->screenX = x;
    s->screenY = y;
}

// Restarts the help text fade-in
static inline void SetKanjiAlpha(ccMessage* m, int a)
{
    m->kanjiAlpha = a;
}

static inline int OkCancelPush()
{
    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        ccSeOn(19);
        return saveData->assignPADcancel;
    }

    if (ccSys->pad[0].push & saveData->assignPADok) {
        ccSeOn(18);
        return saveData->assignPADok;
    }

    return 0;
}

static inline void SetKanji(ccKanji* k, char* str)
{
    k->Extract(str);
}

static inline void OpenTalk(ccEvMsgData* m, char* name)
{
    ccMsg->Open(m, name, -1, -1);
}

static inline void OpenTalk(ccMsgData* m, char* name)
{
    ccMsg->Open(m, name, -1, -1);
}

static inline void ChangeTalk(ccMsgData* m, char* name)
{
    ccMsg->Change(m, name, -1, -1);
}

static inline void DispTalk(ccMsgData* m, char* name)
{
    ccMsg->DispMsg(m, name);
}

static inline void OpenEvMsg(ccEvMsgData* m, char* name, int grp, int msgnum)
{
    ccMsg->Open(m, name, grp, msgnum);
}

static inline void ChangeEvMsg(ccEvMsgData* m, char* name, int grp, int msgnum)
{
    ccMsg->Change(m, name, grp, msgnum);
}

static inline void OpenInfo1(char* m0)
{
    ccMsg->OpenInfo(m0, 0, 0, 0, -1, -1);
}

static inline void OpenInfo2(char* m0, char* m1)
{
    ccMsg->OpenInfo(m0, m1, 0, 0, -1, -1);
}

static inline void OpenInfo3(char* m0, char* m1, char* m2, int grp, int msgnum)
{
    ccMsg->OpenInfo(m0, m1, m2, 0, grp, msgnum);
}

static inline void ChangeInfo3(char* m0, char* m1, char* m2)
{
    ccMsg->ChangeInfo(m0, m1, m2, 0, -1, -1);
}

static inline void DispInfo2(char* m0, char* m1)
{
    ccMsg->DispInfo(m0, m1, 0, 0);
}

static inline void ChangeInfo3(char* m0, char* m1, char* m2, int grp, int msgnum)
{
    ccMsg->ChangeInfo(m0, m1, m2, 0, grp, msgnum);
}

static inline void ChangeInfo2(char* m0, char* m1)
{
    ccMsg->ChangeInfo(m0, m1, 0, 0, -1, -1);
}

// Outbreak loads the status and buff durations (frames) and the condition icon size from
// 8-byte-spaced read-only objects, and computes the face panel row at startup.
// FAKEMATCH: one-element arrays and aligned(8) stand in until the compiler build is known.
static const short poisonTime[1] __attribute__((aligned(8))) = { 5400 };
static const short paralysisTime[1] __attribute__((aligned(8))) = { 450 };
static const short charmTime[1] __attribute__((aligned(8))) = { 300 };
static const short confusionTime[1] __attribute__((aligned(8))) = { 300 };
static const short curseTime[1] __attribute__((aligned(8))) = { 5400 };
static const short sleepTime[1] __attribute__((aligned(8))) = { 450 };
static const short speedTime[1] __attribute__((aligned(8))) = { 900 };
static const short buffTime[1] __attribute__((aligned(8))) = { 900 };
static const int conIconWidth[1] __attribute__((aligned(8))) = { 32 };
static const int conIconHeight[1] __attribute__((aligned(8))) = { 32 };
static const int facePanelY __attribute__((aligned(8))) = 352 - conIconHeight[0];

static short defPersonalTownMenu[11] = { 7, 9, 8, 4, 5, 6, 7, 8, 63, 9, 11 };
static short defPersonalFieldMenu[11] = { 7, 9, 8, 4, 5, 6, 7, 8, 63, 87, 10 };
static short defPersonalDungeonMenu[10] = { 7, 9, 7, 4, 5, 6, 7, 8, 63, 87 };
static short defOptionMenu[11] = { 7, 9, 8, 13, 14, 15, 16, 18, 19, 20, 17 };
static short defPartyMenu[6] = { 7, 9, 3, 68, 69, 70 };
static short defSkillMenu[11] = { 4, 16, 8, -1, -1, -1, -1, -1, -1, -1, -1 };
static short defItemMenu[11] = { 4, 16, 8, -1, -1, -1, -1, -1, -1, -1, -1 };
static short defSellMenu[11] = { 4, 18, 8, -1, -1, -1, -1, -1, -1, -1, -1 };
static short defContMenu[7] = { 4, 6, 4, -1, -1, -1, -1 };
static short defSpcMenu[6] = { 6, 9, 3, 47, 48, 50 };
static short defPcMenu[5] = { 6, 9, 2, 47, 48 };
static short defVenderMenu[6] = { 6, 9, 3, 47, 52, 51 };
static short defRecorderMenu[5] = { 6, 9, 2, 47, 53 };
static short defFairyshopMenu[6] = { 6, 9, 3, 47, 54, 55 };
static short defBreederMenu[7] = { 6, 9, 4, 47, -1, -1, -1 };
static short defGateMenu[8] = { 6, 9, 5, 57, 58, 59, 60, 61 };

static short defNorainuMenu[4] = { 6, 9, 1, 47 };
static short defOtonainuMenu[5] = { 6, 9, 2, 47, 48 };
static short defInuMenu[5] = { 6, 9, 2, 47, 56 };
// Unused; retail's link dropped it
static short defTargetMenu[3] = { 4, 9, 0 };
static short defDialogMenu[5] = { 11, 6, 2, -1, -1 };
static short defNothingMenu[3] = { 4, 0, 0 };
static short defPersonalMenuT[11] = { 7, 9, 8, 4, 5, 6, 7, 8, 63, 76, 11 };
static short defPartyMenuT[6] = { 7, 9, 3, 77, 69, 70 };
static short defGateMenuT[8] = { 6, 9, 5, 57, 79, 59, 60, 61 };
static short defPersonalMenuTS[11] = { 7, 9, 8, 81, 5, 6, 7, 8, 63, 87, 10 };
static short defSkillMenuT[11] = { 4, 16, 8, -1, -1, -1, -1, -1, -1, -1, -1 };
static short defTalkListMenu[5] = { 6, 9, 2, 47, 91 };
// Per menu: list name, window title, layout data
static ccMenuElement menuElementData[93] = {
    { 0, "PERSONAL", defPersonalTownMenu },
    { 0, "PERSONAL", defPersonalFieldMenu },
    { 0, "PERSONAL", defPersonalDungeonMenu },
    { "Chat", "CHAT", defTargetMenu },
    { "Skills", 0, defSkillMenu },
    { "Items", 0, defItemMenu },
    { "Key Items", 0, defItemMenu },
    { "Discard Item", 0, defItemMenu },
    { "Status", 0, defNothingMenu },
    { "Party", "PARTY", defPartyMenu },
    { "Gate Out", 0, defDialogMenu },
    { "Log Out", 0, defDialogMenu },
    { 0, "OPTION", defOptionMenu },
    { "Controller", "CONTROLLER", defContMenu },
    { "Vibrate", 0, defNothingMenu },
    { "Adjust Screen", 0, defNothingMenu },
    { "Sound", "SOUND", defNothingMenu },
    { "Title Screen", 0, defDialogMenu },
    { "Data Drain", 0, defNothingMenu },
    { "Voiceover", 0, defNothingMenu },
    { "Movie Text", 0, defNothingMenu },
    { 0, 0, defSpcMenu },
    { 0, 0, defPcMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defVenderMenu },
    { 0, 0, defRecorderMenu },
    { 0, 0, defFairyshopMenu },
    { 0, 0, defBreederMenu },
    { 0, 0, defGateMenu },
    { 0, 0, defDialogMenu },
    { 0, 0, defItemMenu },
    { 0, 0, defItemMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defDialogMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defDialogMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNorainuMenu },
    { 0, 0, defOtonainuMenu },
    { 0, 0, defInuMenu },
    { "Talk", 0, defNothingMenu },
    { "Trade", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { "Gift", 0, defItemMenu },
    { "Sell", 0, defSellMenu },
    { "Buy", 0, defNothingMenu },
    { "Save", 0, defNothingMenu },
    { "Store Items", 0, defItemMenu },
    { "Withdraw Items", 0, defItemMenu },
    { "Give Food", "FOODS", defNothingMenu },
    { "Random", 0, defNothingMenu },
    { "New Keyword", 0, defNothingMenu },
    { "Word List", 0, defNothingMenu },
    { "Warp History", 0, defNothingMenu },
    { "Other Servers", "SERVER", defTargetMenu },
    { 0, 0, defNothingMenu },
    { "Equipment", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defTargetMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { "Add", "PARTY", defTargetMenu },
    { "Remove", "PARTY", defTargetMenu },
    { "Disband", "PARTY", defDialogMenu },
    { 0, "CHAT", defTargetMenu },
    { 0, "CHAT", defSkillMenu },
    { 0, "CHAT", defTargetMenu },
    { 0, 0, defNothingMenu },
    { 0, "PERSONAL", defPersonalMenuT },
    { "Party", "PARTY", defPartyMenuT },
    { "Add", "PARTY", defTargetMenu },
    { 0, 0, defGateMenuT },
    { "New Keyword", 0, defNothingMenu },
    { 0, "PERSONAL", defPersonalMenuTS },
    { "Skills", 0, defSkillMenuT },
    { 0, 0, defTargetMenu },
    { "Chat", "CHAT", defTargetMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { "Area Information", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defTalkListMenu },
    { "Item List", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
};
// Side-effect ids per erosion band (erosion / 25); picked at random
static int dataDrainErosionTbl[5][16] = {
    { 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 23 },           { 0, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16, 21, 22, 24 },
    { 0, 7, 8, 9, 10, 11, 12, 14, 15, 16, 15, 20, 19, 21, 22, 25 },    { 0, 8, 12, 15, 19, 14, 15, 16, 17, 18, 19, 20, 21, 22, 26, 28 },
    { 0, 14, 15, 16, 17, 18, 19, 20, 21, 22, 27, 27, 28, 28, 29, 30 },
};
// Gauge colours per erosion band (erosion / 17): two pulsing RGB pairs
static int virusCol[6][4][3] = {
    { { 0, 192, 255 }, { 0, 128, 255 }, { 0, 160, 255 }, { 0, 160, 255 } }, { { 0, 255, 32 }, { 0, 255, 128 }, { 0, 255, 64 }, { 0, 255, 96 } },
    { { 96, 255, 0 }, { 0, 255, 64 }, { 32, 255, 32 }, { 32, 255, 32 } },   { { 255, 64, 0 }, { 96, 255, 0 }, { 160, 128, 0 }, { 128, 160, 0 } },
    { { 255, 32, 0 }, { 255, 192, 0 }, { 255, 128, 0 }, { 255, 160, 0 } },  { { 255, 0, 0 }, { 255, 64, 0 }, { 255, 0, 0 }, { 255, 32, 0 } },
};

static ccFileList flGtHackMenu = { 5, "XDHHACK.CCS" };
static ccFileList flContMenu = { 5, "XCONTROL.CCS" };

ccMenuCtrl* ccMenu;

static ccMenuList menuList[93];

inline void ccMenuCtrl::BackMenu()
{
    menuNext = menuList[menu].prev;
    menuStatus = 3;
    proccess = 0;
    waitCount = 0;
    menuWindow->InitCursol(1);
    menuWindowPr->InitCursol(1);
}

static inline void AddDrainCount(ccSaveData* s)
{
    s->drainCount++;
    if (s->drainCount > 10000) {
        s->drainCount = 10000;
    }
}

static inline void AddSymbolCount(ccSaveData* s)
{
    s->symbolCount++;
    if (s->symbolCount > 10000) {
        s->symbolCount = 10000;
    }
}

static inline void AddItemBoxCount(ccSaveData* s)
{
    s->itemBoxCount++;
    if (s->itemBoxCount > 10000) {
        s->itemBoxCount = 10000;
    }
}

static inline void AddItemIdolCount(ccSaveData* s)
{
    s->itemIdolCount++;
    if (s->itemIdolCount > 10000) {
        s->itemIdolCount = 10000;
    }
}

// Food ids start at 26
static inline void AddFoodCount(ccSaveData* s, int id)
{
    int n;

    n = id - 26;
    s->pucciFoodCount[n]++;
    if (s->pucciFoodCount[n] > 10000) {
        s->pucciFoodCount[n] = 10000;
    }
}

static inline int CheckWord(ccSaveData* s, int id)
{
    return s->wordList[id / 32] & (1 << (id % 32));
}

// Whether area code's protect is broken
static inline int CheckProtect(ccSaveData* s, int code)
{
    return s->protectArea[code / 32] & (1 << (code % 32));
}

static inline void AddFountainCount(ccSaveData* s, int n)
{
    s->fountainCount[n]++;
    if (s->fountainCount[n] > 10000) {
        s->fountainCount[n] = 10000;
    }
}

static inline void AddAreaCount(ccSaveData* s)
{
    s->areaCount++;
    if (s->areaCount > 10000) {
        s->areaCount = 10000;
    }
}

static inline void AddItemObjCount(ccSaveData* s)
{
    s->itemObjCount++;
    if (s->itemObjCount > 10000) {
        s->itemObjCount = 10000;
    }
}

static inline int CanInvite(int id)
{
    int ret = 0;

    if (saveData->partyMemberFlag & (1 << id)) {
        if (ccPartyManager.CheckMemberID(id) == -1) {
            ret = 1;
        }
    }

    return ret;
}

static inline void SetItemHelp(ccMsgData* m, int ca, int id)
{
    char* str;

    if (ca >= 0 && id >= 0) {
        str = ccGetItemComment(ca, id);
        m->str[0] = ccGetItemName(ca, id);
        m->str[1] = ccKanjiStrSeparate(str, 0);
        m->str[2] = ccKanjiStrSeparate(str, 1);
        m->str[3] = ccKanjiStrSeparate(str, 2);
    }
    else {
        m->str[0] = 0;
        m->str[1] = 0;
        m->str[2] = 0;
        m->str[3] = 0;
    }
}

static inline int CheckTradeCount(int charType, int id)
{
    return saveData->CheckTradeCount(charType, id);
}

static inline void AddTradeCount(int charType, int id)
{
    saveData->AddTradeCount(charType, id);
}

static inline void SetScale(ccSprite* s, float x, float y)
{
    s->sx = x;
    s->sy = y;
}

// Stock switches of a trader's three lists
static inline int TpcTradeSW(ccSaveData* s, int n, int list)
{
    return s->tpcTradeListSW[n][list];
}

static inline void SetTpcTradeSW(ccSaveData* s, int n, int list, int sw)
{
    s->tpcTradeListSW[n][list] = sw;
}

// A server's known areas and visit record
static inline short* GateRow(short (*l)[64], int server)
{
    return l[server];
}

static inline int GateRecord(ccSaveData* s, int server, int n)
{
    return s->gateRecord[server][n];
}

// The three Flag Race times of a course, counted from 1
static inline ccGusoRaceRank* RaceRecord(ccSaveData* s, int course)
{
    return s->raceRank[course - 1];
}

// How often a course's prize for a placing has been given; both count from 1
static inline int RacePrizeCount(ccSaveData* s, int course, int rank)
{
    return s->raceRankFlag[course - 1][rank - 1];
}

static inline void AddRacePrizeCount(ccSaveData* s, int course, int rank)
{
    s->raceRankFlag[course - 1][rank - 1]++;
}

// FAKEMATCH: the same count from the global save data, for the prize choice in GusoRaceMenu
static inline int RacePrizeCount(int course, int rank)
{
    return saveData->raceRankFlag[course - 1][rank - 1];
}

static inline int GetGold(ccChar* c)
{
    return c->base->gold;
}

// Capped to the seven digits the gold display shows
static inline void SetGold(ccChar* c, int gold)
{
    if (gold > 9999999) {
        gold = 9999999;
    }

    c->base->gold = gold;
}

static inline void UseItemSelf(int item)
{
    ccUseItemRequest(plw.pw, plw.pw, item, 0);
}

static inline void SetTactics(ccSaveData* s, int t)
{
    s->tactics = t;
}

static inline char* NameOf(ccChar* c)
{
    return c->base->name;
}

// Reachable by mail
static inline int CanCall(ccSaveData* s, int id)
{
    return s->partyMemberCall & (1 << id);
}

static inline char* TitleOf(ccMenuList* ml)
{
    return ml->element->strT;
}

static inline char* CharName(ccChar* c)
{
    return c->base->name;
}

// Unread mark of gate word n in town t
static inline int GateMark(ccSaveData* s, int t, int n)
{
    return s->gateListMark[t][n / 32] & (1 << (n % 32));
}

// Six field attributes per server
static inline int AreaListIndex(int server)
{
    int attr;

    attr = worldman->GetFieldAttrb();
    return attr + server * 6;
}

static inline char* NextListName(short*& d)
{
    ccMenuList* l = &menuList[*d];

    d++;
    return l->element->str;
}

static inline ccMenuList* CurList(ccMenuCtrl* m)
{
    return &menuList[m->menu];
}

// Joins the list's entry names into the menu text
static inline void ExtractListNames(ccMenuCtrl* m)
{
    short* data;
    char* str;
    short n;
    int i;

    str = (char*)ccSys->spadAdrs;
    ccSys->spadAdrs += 0xC0;
    data = CurList(m)->data;
    n = CurList(m)->y;
    str[0] = 0;
    for (i = 0; i < n; i++) {
        ccKanjiStrcat(str, NextListName(data), 16);
    }

    m->menuKanji->Extract(str);
    ccSys->spadAdrs = (upointer)str;
}

static void ccThMenuDelete(void* m);
static void ccThMenuDeleteInstant(void* m);

static void ccThMenuDelete(void* m)
{
    delete (ccMenuCtrl*)m;

    ccMenu = 0;
}

static void ccThMenuDeleteInstant(void* m)
{
    ccMenuCtrl* mc;
    mc = (ccMenuCtrl*)m;
    if (mc->still) {
        mc->StillOff();
    }
}

static inline void SetChatTex(ccChatMsg* c, ccSprite* s)
{
    c->window->CopyTex(s);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", __ct__10ccMenuCtrlFv);

ccMenuCtrl::~ccMenuCtrl()
{
    ccDamUprStr::ResetAll();

    delete ccMsg;
    delete ccChat;

    delete menuNoiz;
    delete menuMask;
    delete menuDrain;
    delete menuProtect;
    delete menuBg;
    delete itemIcon;
    delete conIcon;
    delete menuIcon;
    for (int i = 0; i < 3; i++) {
        delete menuFace[i];
    }
    delete menuFace[3];
    delete menuFade;
    delete flyFont;
    delete menuFont;
    for (int i = 0; i < 8; i++) {
        delete settingKanji[i];
    }
    delete nameKanjiPr;
    delete nameKanji;
    delete menuKanjiPr;
    delete menuKanji;
    delete targetCursol;
    delete eneLife;
    delete menuWindowA;
    delete menuWindowPr;
    delete menuWindow;
    delete menuWin;
    delete menuLayer;
}

void ccMenuCtrl::InitMenuList()
{
    int i;

    for (i = 0; i < 93; i++) {
        INIT_MENU_LIST_ENTRY(menuList[i], menuElementData[i]);
    }
}

// Added to a hit party panel as its flash fades
static const unsigned int panelFlashTbl[5] = { 0x2A2A2A, 0x3F3F3F, 0x545454, 0x696969, 0x7F7F7F };
// Every corner takes corner 0's alpha
static inline void SetColor4(ulong c0, ulong c1, ulong c2, ulong c3, ccSprite* s)
{
    s->color[0][0] = (c0 & 0xFF) | ((c0 & 0xFF00) << 24);
    s->color[0][1] = (s->color[0][1] & 0xFFFFFFFF00000000) | ((c0 & 0xFF0000) >> 16);
    s->color[1][0] = (c1 & 0xFF) | ((c1 & 0xFF00) << 24);
    s->color[1][1] = (s->color[0][1] & 0xFFFFFFFF00000000) | ((c1 & 0xFF0000) >> 16);
    s->color[2][0] = (c2 & 0xFF) | ((c2 & 0xFF00) << 24);
    s->color[2][1] = (s->color[0][1] & 0xFFFFFFFF00000000) | ((c2 & 0xFF0000) >> 16);
    s->color[3][0] = (c3 & 0xFF) | ((c3 & 0xFF00) << 24);
    s->color[3][1] = (s->color[0][1] & 0xFFFFFFFF00000000) | ((c3 & 0xFF0000) >> 16);
}

static inline void SetAlpha4(int a, ccSprite* s)
{
    s->color[0][1] = (s->color[0][1] & 0xFF) | ((ulong)a << 32);
    s->color[1][1] = (s->color[1][1] & 0xFF) | ((ulong)a << 32);
    s->color[2][1] = (s->color[2][1] & 0xFF) | ((ulong)a << 32);
    s->color[3][1] = (s->color[3][1] & 0xFF) | ((ulong)a << 32);
}

// Corner 0's colour as 0xAABBGGRR
static inline ulong GetColor(ccSprite* s)
{
    return (s->color[0][0] & 0xFF) | ((s->color[0][0] & 0xFF00000000) >> 24) | ((s->color[0][1] & 0xFF) << 16) | ((s->color[0][1] & 0xFF00000000) >> 8);
}

static inline void ScaleXY(ccSprite* s, float x, float y)
{
    s->sx *= x;
    s->sy *= y;
    s->cx *= x;
    s->cy *= y;
}

static inline ccBattleAbility* EnemyAbility(ccChar* c)
{
    return &((ccEnemyParam*)c->personality)->real.battleAbility;
}

static inline ccBattleAbility* BossAbility(ccChar* c)
{
    return &((ccBossParam*)c->personality)->real.battleAbility;
}

static inline void DrainAlpha4(ccMenuCtrl* m)
{
    int a = m->drainAlpha;

    SetAlpha4(a, m->menuDrain);
}

// Menu and HUD (minimap, gauges, party panels), every frame
// Random noise level, 4 to 13
static inline int NoizRand()
{
    return rand() % 10 + 4;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", Disp__10ccMenuCtrlFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B3D0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B3E0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B420);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B460);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B4A0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B4C0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B4E0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B500);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B520);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B5F0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", func_0053B630);

void ccMenuCtrl::SetPanelBure(int id, short bure)
{
    if (id >= 0 && id < 3) {
        panelBure[id] = bure;
    }

    panelFlash[id] = 4;
}

// Menus with their own display routine
void ccMenuCtrl::ExceptionDisp()
{
    switch (menu) {
    case 3:
        ChatMenuDisp();
        break;
    case 72:
        SkillMenuDisp();
        break;
    case 4:
        SkillMenuDisp();
        break;
    case 5:
        ItemMenuDisp();
        break;
    case 6:
        ImportantItemMenuDisp();
        break;
    case 7:
        ThrowItemMenuDisp();
        break;
    case 30:
        ItemMenuDisp();
        break;
    case 31:
        ItemStatusMenuDisp();
        break;
    case 8:
        StatusMenuDisp();
        break;
    case 63:
        EquipmentMenuDisp();
        break;
    case 64:
        EquipStatusMenuDisp();
        break;
    case 15:
        ScreenMenuDisp();
        break;
    case 13:
        ControllerMenuDisp();
        break;
    case 14:
        VibrationMenuDisp();
        break;
    case 18:
        DataDrainDemoMenuDisp();
        break;
    case 19:
        VoiceMenuDisp();
        break;
    case 20:
        StrwinMenuDisp();
        break;
    case 16:
        SoundMenuDisp();
        break;
    case 48:
    case 49:
        TradeMenuDisp();
        break;
    case 50:
        PresentMenuDisp();
        break;
    case 51:
        SellMenuDisp();
        break;
    case 52:
        BuyMenuDisp();
        break;
    case 53:
        RecordMenuDisp();
        break;
    case 54:
        ItemDepositMenuDisp();
        break;
    case 55:
        ItemDrawMenuDisp();
        break;
    case 41:
        FountainMenuDisp2();
        break;
    case 42:
        FountainMenuDisp3();
        break;
    case 56:
        BreedingMenuDisp();
        break;
    case 46:
        InuMenuDisp();
        break;
    case 57:
        GtNewMenuDisp();
        break;
    case 58:
        GtNewMenuDisp();
        break;
    case 59:
        GtListMenuDisp();
        break;
    case 60:
        GtRecordMenuDisp();
        break;
    case 61:
        GtTownMenuDisp();
        break;
    case 62:
        GtHackMenuDisp();
        break;
    case 68:
        PartyInMenuDisp();
        break;
    case 77:
        PartyInMenuDisp();
        break;
    case 79:
        GtNewMenuDisp();
        break;
    case 81:
        SkillMenuDisp();
        break;
    case 83:
        ChatMenuDisp();
        break;
    case 87:
        GtNewMenuDisp();
        break;
    case 88:
        GusoRaceMenuDisp();
        break;
    case 89:
        GusoRecordMenuDisp();
        break;
    case 91:
        RegistMenuDisp();
        break;
    }
}

// Five icons per row, growing upwards
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ConditionIconDisp__10ccMenuCtrlFP6ccCharffi);

static inline int NameLength(int id)
{
    return ccKanjiStrlen(saveData->GetSpcParam(id)->base.name);
}

// Column count, minimum two
static inline int Digits(int v)
{
    if (v > 999) {
        return 4;
    }
    else if (v > 99) {
        return 3;
    }

    return 2;
}

// fcol tints the portrait; fcol2 is added to every panel colour
#pragma opt_lifetimes on
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FacePanelDisp__10ccMenuCtrlFffiiiiiiiii);
#pragma opt_lifetimes reset
// Class, level, EXP and GP; wf draws the frame
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", LevelDisp__10ccMenuCtrlFffii);
#line 2899

// Tinted against the second set when given
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ParameterDisp__10ccMenuCtrlFffP15ccBattleAbilityP15ccBattleAbilityP11ccAttributeP11ccAttributeP11ccToleranceP11ccTolerance);
#line 3021

// sklist: (skill, colour) pairs; eight per column
#line 3341
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SkillDisp__10ccMenuCtrlFffPs);

// Either condition may be null
void ccMenuCtrl::BeffDisp(float x, float y, ccCondition* cono, ccCondition* con)
{
    ccBattleEffect bef;
    ccBattleEffect* befp;
    ccBattleEffect befo;
    ccBattleEffect* befop;
    befp = 0;
    befop = 0;

    if (cono) {
        befop = &befo;
        befo.drainHP = cono->drainHP;
        befo.drainSP = cono->drainSP;
        befo.critical = cono->critical;
        befo.dying = cono->dying;
        befo.invincible = cono->invincible;
    }

    if (con) {
        befp = &bef;
        bef.drainHP = con->drainHP;
        bef.drainSP = con->drainSP;
        bef.critical = con->critical;
        bef.dying = con->dying;
        bef.invincible = con->invincible;
    }

    BeffDisp(x, y, befop, befp);
}

// Old-only effects draw as lost, new-only as gained
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BeffDisp__10ccMenuCtrlFffP14ccBattleEffectP14ccBattleEffect);

void ccMenuCtrl::StillOff()
{
    still = 0;
    fontOnFlip();
    menuLayer->OnFlipExcept();
}

// Freezes the scene behind the menu
void ccMenuCtrl::StillOn()
{
    still = 1;
    fontOffFlip();
    menuLayer->OffFlipExcept();
    DecFlip(menuNoiz->noizLayer);
    DecFlip(&ccSys->stillLayer);
    DecFlip(game->layer);
}

void ccMenuCtrl::OpenMenu(int t)
{
    openReqNum = -1;
    menuNext = t;
    menu = t;
    menuList[menu].prev = -1;
    menuStatus = 1;
    panelStatus = 3;
    proccess = 0;
    waitCount = 0;
    reverseHead = 0;
    exceptionDisp = 0;
    if (mode == 0 && !still) {
        ccSleepAllThread();
        StillOn();
    }
    if (t != 75 && t != 78 && t != 80 && t != 83 && t != 84 && t != 85) {
        ccSeOn(16);
    }

    menuWindow->InitCursol(0);
    menuWindowPr->InitCursol(0);
}

// OpenMenu without the window animation
void ccMenuCtrl::OpenMenuNWD(int t)
{
    openReqNum = -1;
    menuNext = t;
    menu = t;
    menuList[menu].prev = -1;
    panelStatus = 3;
    proccess = 0;
    waitCount = 0;
    reverseHead = 0;
    exceptionDisp = 0;
    if (mode == 0 && !still) {
        ccSleepAllThread();
        StillOn();
    }

    menuWindow->InitCursol(0);
    menuWindowPr->InitCursol(0);
}

void ccMenuCtrl::CloseMenu()
{
    menuNext = -1;
    menuStatus = 3;
    bgStatus = 3;
    if (still == 1) {
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
    }
    else {
        Disp();
        ccBreathThread(1);
    }
    firstTime = 0;
}

void ccMenuCtrl::CloseMenuDisp()
{
    menuStatus = 3;
    bgStatus = 3;
    panelStatus = 1;
    panelAlpha = -24;
    if (still == 1) {
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
    }
    else {
        Disp();
        ccBreathThread(1);
    }
}

// Opens the selected entry; closes if the event forbids it
void ccMenuCtrl::ChangeMenu()
{
    int ev;
    menuNext = SelectedEntry(&menuList[menu]);

    ev = -1;
    switch (menuNext) {
    case 10:
        ev = 14;
        break;
    }
    if (eventMng->CheckOperate(ev, 0)) {
        if (menuNext != -1) {
            menuList[menuNext].prev = menu;
            proccess = 0;
            waitCount = 0;
        }
        menuStatus = 3;
        firstTime = 0;
    }
    else {
        CloseMenu();
    }

    menuWindow->InitCursol(1);
    menuWindowPr->InitCursol(1);
}

void ccMenuCtrl::ChangeMenu(int m)
{
    menuNext = m;
    menuList[menuNext].prev = menu;

    proccess = 0;
    waitCount = 0;

    menuStatus = 3;
    firstTime = 0;

    menuWindow->InitCursol(1);
    menuWindowPr->InitCursol(1);
}


// 92 means a menu change is pending
int ccMenuCtrl::CheckMenuType()
{
    return menu != menuNext ? 92 : menu;
}

// lim: bit 1 clamps row, bit 0 page; af restarts the help fade
// Returns bit 0 = row moved, bit 1 = page moved
int ccMenuCtrl::Select(int pn, int lim, int af)
{
    ccMenuList* ml;
    int ret;
    int msn;
    int mpn;

    ml = &menuList[menu];
    ret = 0;
    msn = ml->select;
    mpn = ml->page;
    if (ml->y > 0) {
        if (ccSys->pad[0].repeat & 0x1000) {
            ml->select--;
            if (ml->select < 0) {
                if (lim & 2) {
                    ml->select = 0;
                }
                else {
                    ml->select = ml->y - 1;
                    ret = 1;
                    ccSeOn(17);
                }
            }
            else {
                ret = 1;
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            ml->select++;
            if (ml->select >= ml->y) {
                if (lim & 2) {
                    ml->select = ml->y - 1;
                }
                else {
                    ml->select = 0;
                    ret = 1;
                    ccSeOn(17);
                }
            }
            else {
                ret = 1;
                ccSeOn(17);
            }
        }
    }

    if (ml->select >= ml->y) {
        ml->select = ml->y - 1;
    }

    if (ml->select < 0) {
        ml->select = 0;
    }

    if (af && msn != ml->select) {
        SetKanjiAlpha(ccMsg, -32);
    }

    if (pn < 2) {
        return ret;
    }

    if (ccSys->pad[0].repeat & 0x8004) {
        ml->page--;
        if (ml->page < 0) {
            if (lim & 1) {
                ml->page = 0;
            }
            else {
                ml->page = pn - 1;
                kanjiAlpha = -24;
                ret |= 2;
                ccSeOn(17);
            }
        }
        else {
            kanjiAlpha = -24;
            ret |= 2;
            ccSeOn(17);
        }
    }
    else if (ccSys->pad[0].repeat & 0x2008) {
        ml->page++;
        if (ml->page >= pn) {
            if (lim & 1) {
                ml->page = pn - 1;
            }
            else {
                ml->page = 0;
                kanjiAlpha = -24;
                ret |= 2;
                ccSeOn(17);
            }
        }
        else {
            kanjiAlpha = -24;
            ret |= 2;
            ccSeOn(17);
        }
    }

    if (af && mpn != ml->page) {
        SetKanjiAlpha(ccMsg, -32);
    }

    return ret;
}

// Scrolling Select; ofs keeps rows above the cursor visible
int ccMenuCtrl::SelectScr(int pn, int lim, int ofs)
{
    ccMenuList* ml;
    int ret;
    int msn;
    int mpn;
    int sel;

    ml = &menuList[menu];
    ret = 0;
    msn = ml->select;
    mpn = ml->page;
    if (ccSys->pad[0].repeat & 0x1000) {
        ret = 1;
        ml->select--;
        ccSeOn(17);
    }
    else if (ccSys->pad[0].repeat & 0x4000) {
        ret = 1;
        ml->select++;
        ccSeOn(17);
    }

    if (ml->select < 0) {
        if (lim & 2) {
            ml->select = 0;
        }
        else {
            ml->select = ml->my - 1;
        }
    }
    else if (ml->select >= ml->my) {
        if (lim & 2) {
            ml->select = ml->my - 1;
        }
        else {
            ml->select = 0;
        }
    }

    sel = ml->select - ofs;
    if (sel < 0) {
        sel = 0;
    }

    if (sel < ml->dy) {
        ml->dy = sel;
    }
    else if (sel >= ml->dy + ml->y) {
        ml->dy = sel - (ml->y - 1);
    }

    if (msn != ml->select) {
        SetKanjiAlpha(ccMsg, -32);
    }

    if (pn < 2) {
        return ret;
    }

    if (ccSys->pad[0].repeat & 0x8004) {
        ret |= 2;
        ml->page--;
        ccSeOn(17);
    }
    else if (ccSys->pad[0].repeat & 0x2008) {
        ret |= 2;
        ml->page++;
        ccSeOn(17);
    }

    if (ml->page < 0) {
        if (lim & 1) {
            ml->page = 0;
        }
        else {
            ml->page = pn - 1;
        }
    }
    else if (ml->page >= pn) {
        if (lim & 1) {
            ml->page = pn - 1;
        }
        else {
            ml->page = 0;
        }
    }

    if (mpn != ml->page) {
        SetKanjiAlpha(ccMsg, -32);
    }

    return ret;
}

// lim: bit 0 clamps x, bit 1 clamps y
// Returns bit 0 = vertical move, bit 1 = horizontal move
int ccMenuCtrl::SelectXY(int x0, int x1, int y0, int y1, int lim, int xs, int ys)
{
    ccMenuList* ml = &menuList[menu];
    int ret = 0;
    if (ccSys->pad[0].repeat & 0x4000) {
        ret = 1;
        ccSeOn(17);
        ml->sy += ys;
        if (ml->sy > y1) {
            if (lim & 2) {
                ml->sy = y1;
            }
            else {
                ml->sy = y0;
            }
        }
    }
    else if (ccSys->pad[0].repeat & 0x1000) {
        ret = 1;
        ccSeOn(17);
        ml->sy -= ys;
        if (ml->sy < y0) {
            if (lim & 2) {
                ml->sy = y0;
            }
            else {
                ml->sy = y1;
            }
        }
    }
    if (ccSys->pad[0].repeat & 0x2000) {
        ret |= 2;
        ccSeOn(17);
        ml->sx += xs;
        if (ml->sx > x1) {
            if (lim & 1) {
                ml->sx = x1;
            }
            else {
                ml->sx = x0;
            }
        }
    }
    else if (ccSys->pad[0].repeat & 0x8000) {
        ret |= 2;
        ccSeOn(17);
        ml->sx -= xs;
        if (ml->sx < x0) {
            if (lim & 1) {
                ml->sx = x0;
            }
            else {
                ml->sx = x1;
            }
        }
    }
    return ret;
}

void ccMenuCtrl::SetMenuFace(int code)
{
    int num;
    char** strC;
    num = ccPartyManager.CheckMemberID(code);
    if (num != -1) {
        strC = ccCheckMenuFaceName(code);
        if (strC) {
            menuFace[num]->SetTex(strC[0], strC[1], 1);
        }
    }
}

// Breeders use a fixed camera per server
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SetMerchantCamera__10ccMenuCtrlFv);
#line 4147

// 240 behind the player, turned 12 degrees aside
void ccMenuCtrl::SetFountainCamera()
{
    class S {
    public:
        sceVu0FVECTOR pos;
        sceVu0FVECTOR view;
        sceVu0FVECTOR d;
        sceVu0FMATRIX m;
    };
    S* s;
    float dirc;

    s = (S*)ccSpadAlloc(sizeof(S));
    changeCamera(3);
    sceVu0CopyVector(s->view, cmndTargetPrev->pos);
    s->view[2] += 100.0f;
    if (s->view[2] < 0.0f) {
        s->view[2] = 0.0f;
    }
    else if (s->view[2] > 800.0f) {
        s->view[2] = 800.0f;
    }

    sceVu0CopyVector(s->pos, plw.pw->pos);
    s->pos[2] += 100.0f;
    ZERO_VECTOR(s->d);
    s->d[0] = 240.0f;
    dirc = atan2f(s->pos[1] - s->view[1], s->pos[0] - s->view[0]) - 0.20943952f;
    if (dirc < -3.1415927f) {
        dirc += 6.2831855f;
    }

    sceVu0UnitMatrix(s->m);
    sceVu0RotMatrixZ(s->m, s->m, dirc);
    sceVu0ApplyMatrix(s->d, s->m, s->d);
    sceVu0AddVector(s->pos, s->pos, s->d);
    cameraSetView(s->view, camID);
    cameraSetPos(s->pos, camID);
    cameraGetRot(s->d, camID);
    cameraSetRot(s->d, camID);
    ccSys->spadAdrs = (upointer)s;
}

// Protect marker pn on c for 60 frames
void ccMenuCtrl::SetProtect(int pn, ccChar* c)
{
    int i;

    if (!c->condition.dead) {
        for (i = 0; i < 12; i++) {
            if (!protectCnt[i]) {
                protectCnt[i] = 60;
                protect[i] = pn;
                protectChar[i] = c;
                break;
            }
        }
    }
}

// ca: 0 physical, 1 magic, 2 recovery, 3 buff, 4 debuff, 5 data drain
void ccMenuCtrl::SetSkillList(int sid, int ca, short* sklist, int flag)
{
    short* sl;
    ccSkillParam* skp;
    int sn;
    sl = saveData->GetSkillList(sid);

    sn = 0;

    if (ca == 5) {
        int i;
        int de;
        for (i = 0; i < 20; i++) {
            sklist[i] = -1;
            if (sl[i] >= 2 && sl[i] < 6) {
                sn++;
            }
        }

        if (sn) {
            de = saveData->GetDrainEvolution();
            sn = 0;
            sklist[sn] = 2;
            sn++;
            if (de >= 9) {
                sklist[sn] = 3;
                sn++;
            }
            if (de >= 10) {
                sklist[2] = 4;
                sn++;
            }
            if (de >= 11) {
                sklist[3] = 5;
                sn++;
            }
        }
    }
    else {
        int i;
        for (i = 0; i < 20; i++) {
            sklist[i] = -1;
            if (sl[i] >= 0) {
                skp = ccGetSkillParam(sl[i]);
                switch (ca) {
                case 0:

                    if (skp->type & 1) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                case 1:

                    if ((skp->type & 2) && !(skp->type & 0x10000) && !(skp->type & 0x20000) && !(skp->type & 0x40000) && (sl[i] < 2 || sl[i] > 5)) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                case 2:

                    if ((skp->type & 0x40000) || (sl[i] >= 178 && sl[i] < 181)) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                case 3:

                    if ((skp->type & 0x10000) && (sl[i] < 178 || sl[i] > 180)) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                case 4:

                    if (skp->type & 0x20000) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                }
            }
        }
    }

    if (flag) {
        ccMenuList* ml;
        int sel;
        ml = &menuList[menu];
        ml->my = sn;
        if (ml->my <= 0) {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if (ml->my - ml->y < ml->dy) {
            ml->dy = ml->my - ml->y;
            if (ml->dy < 0) {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if (ml->select > ml->my - 1) {
            ml->select = ml->my - 1;
        }
        else if (ml->select < 0) {
            ml->select = 0;
        }
    }
}

// ca selects usable items, one equipment category, or all equipment
void ccMenuCtrl::SetItemList(int sid, int ca, ccItemList* itlist, int flag)
{
    int caTbl[5] = { -1, 11, 12, 14, -2 };

    ccItemList* il;
    int in;
    int i;
    ccMenuList* ml;
    int sel;

    il = saveData->GetItemList(sid);
    in = 0;
    ca = caTbl[ca];

    for (i = 0; i < 40; i++) {
        itlist[i].category = -1;
        itlist[i].id = -1;
        itlist[i].num = 0;
        if (ca == -1) {
            if (il[i].category == 10 || il[i].category == 13) {
                itlist[in] = il[i];
                in++;
            }
        }
        else if (ca == -2) {
            if (il[i].category >= 0 && il[i].category < 10) {
                itlist[in] = il[i];
                in++;
            }
        }
        else if (ca == il[i].category) {
            itlist[in] = il[i];
            in++;
        }
    }
    if (flag) {
        ml = &menuList[menu]; // Keep the cursor row when the list shrinks.
        ml->my = in;
        if (ml->my <= 0) {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if (ml->my - ml->y < ml->dy) {
            ml->dy = ml->my - ml->y;
            if (ml->dy < 0) {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if (ml->select > ml->my - 1) {
            ml->select = ml->my - 1;
        }
        else if (ml->select < 0) {
            ml->select = 0;
        }
    }
}

// Key items are category 15, numbered by slot
void ccMenuCtrl::SetImportantItemList(int ca, ccItemList* itlist, int flag)
{
    char* il;
    int in;
    int i;
    ccMenuList* ml;
    int sel;

    il = saveData->GetImpItemList();
    in = 0;

    for (i = 0; i < 291; i++) {
        itlist[i].category = -1;
        itlist[i].id = -1;
        itlist[i].num = 0;
        if (il[i] > 0) {
            switch (ca) {
            case 0:

                if ((i >= 42 && i <= 73) || i >= 281) {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;

            case 1:
                if (i >= 26 && i < 42) {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;

            case 2:
                if (i >= 0 && i < 26) {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;
            case 3:

                if (i >= 273 && i < 281) {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;
            }
        }
    }
    if (flag) {
        ml = &menuList[menu];
        ml->my = in;
        if (ml->my <= 0) {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if (ml->my - ml->y < ml->dy) {
            ml->dy = ml->my - ml->y;
            if (ml->dy < 0) {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if (ml->select > ml->my - 1) {
            ml->select = ml->my - 1;
        }
        else if (ml->select < 0) {
            ml->select = 0;
        }
    }
}

// SetItemList for the shared storage
void ccMenuCtrl::SetPlItemList(int ca, ccItemList* itlist, int flag)
{
    int caTbl[5] = { -1, 11, 12, 14, -2 };

    ccItemList* il;
    int in;
    int i;
    ccMenuList* ml;
    int sel;

    il = saveData->GetPlItemList();
    in = 0;
    ca = caTbl[ca];

    for (i = 0; i < 99; i++) {
        itlist[i].category = -1;
        itlist[i].id = -1;
        itlist[i].num = 0;
        if (ca == -1) {
            if (il[i].category == 10 || il[i].category == 13) {
                itlist[in] = il[i];
                in++;
            }
        }
        else if (ca == -2) {
            if (il[i].category >= 0 && il[i].category < 10) {
                itlist[in] = il[i];
                in++;
            }
        }
        else if (ca == il[i].category) {
            itlist[in] = il[i];
            in++;
        }
    }
    if (flag) {
        ml = &menuList[menu]; // Keep the cursor row when the list shrinks.
        ml->my = in;
        if (ml->my <= 0) {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if (ml->my - ml->y < ml->dy) {
            ml->dy = ml->my - ml->y;
            if (ml->dy < 0) {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if (ml->select > ml->my - 1) {
            ml->select = ml->my - 1;
        }
        else if (ml->select < 0) {
            ml->select = 0;
        }
    }
}

// Returns 2: scroll used, 1: equipped. tf plays the equip change
int ccMenuCtrl::AddSpcItem(ccChar* spc, int ca, int id, int num, int tf)
{
    int ret;
    int sid;
    int i;
    int cao;
    int ido;
    int numo;
    int elv;
    ccEquipment* eq;
    ret = 0;
    sid = spc->base->id;

    if (ca == 12) {
        for (i = 0; i < num; i++) {
            ccUseItemRequest(spc, spc, (ca << 16) | (id & 0xFFFF), 0);
        }
        return 2;
    }

    cao = -1;
    ido = -1;
    numo = 1;

    if (ca < 10) {
        elv = -1;
        if (ca < 6) {
            switch (((ccSpcParam*)spc->personality)->job) {
            case 0:
                if (ca == 0) {
                    elv = 0;
                }
                break;
            case 1:
                if (ca == 1) {
                    elv = 0;
                }
                break;
            case 2:
                if (ca == 2) {
                    elv = 0;
                }
                break;
            case 3:
                if (ca == 3) {
                    elv = 0;
                }
                break;
            case 4:
                if (ca == 4) {
                    elv = 0;
                }
                break;
            case 5:
                if (ca == 5) {
                    elv = 0;
                }
                break;
            }
        }
        else {
            switch (((ccSpcParam*)spc->personality)->job) {
            case 0:
                elv = 2;
                break;
            case 1:
            case 2:
            case 3:
                elv = 3;
                break;
            case 4:
                elv = 2;
                break;
            case 5:
                elv = 1;
                break;
            }
        }
        if (elv >= ccGetEquipParam(ca, id)->level) {
            eq = &((ccSpcParam*)spc->personality)->equipment;
            switch (ca) {
            case 6:
                ido = eq->head;
                break;
            case 7:
                ido = eq->body;
                break;
            case 8:
                ido = eq->arm;
                break;
            case 9:
                ido = eq->leg;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                ido = eq->weapon;
                break;
            }
            cao = ca;

            if (ccGetItemPrice(ca, id) > ccGetItemPrice(ca, ido)) {
                ret = 1;
                saveData->ChangeEquipment(sid, ca, id);
                spc->CalcReal(1);

                if (tf) {
                    tscb = ccStartThread(ccThEquipMenu, 0x22, 0x800);
                    tscb->SetParam(0, 1);
                    tscb->SetParam(1, ca);
                    tscb->SetParam(2, ccSpcManager.CheckSpc(sid));
                    tscb->SetParam(3, id);

                    if (tscb) {
                        while (tscb->param[0]) {
                            Disp();
                            ccBreathThread(1);
                        }
                        ccDeleteThread(tscb);
                    }
                }

                num--;
                if (num <= 0) {
                    ca = -1;
                    id = -1;
                }
            }
            else {
                cao = -1;
                ido = -1;
            }
        }
    }
    if (ca >= 0 && id >= 0) {
        AddSpcItemSub(spc, ca, id, num);
    }
    if (cao >= 0 && ido >= 0) {
        AddSpcItemSub(spc, cao, ido, numo);
    }

    return ret;
}

// Overflow sells at half price: surplus over 99, or the cheapest stack
void ccMenuCtrl::AddSpcItemSub(ccChar* spc, int ca, int id, int num)
{
    int sid;
    int pr;
    int in;

    sid = spc->base->id;
    pr = ccGetItemPrice(ca, id);
    in = saveData->GetItemNum(sid, ca, id);
    if (in && in + num > 99) {
        if (!game->area) {
            in = in + num - 99;
            pr = GetGold(spc) + pr * in / 2;
            if (pr > 9999999) {
                pr = 9999999;
            }

            SetGold(spc, pr);
        }
    }
    else if (saveData->GetItemSlot(sid) < 0 && saveData->GetItemNum(sid, ca, id) <= 0) {
        ccItemList* il = saveData->GetItemList(sid);
        int vp = 9999999;
        int vpn;
        int i;
        int vpr;

        vp = pr;
        if (spc->base->id == 1 && ca == 14 && id == 10) {
            vp = 9999999;
        }

        vpn = -1;
        for (i = 0; i < 40; i++, il++) {
            if ((il->category != 10 || il->id < 0 || il->id > 5) && (spc->base->id != 1 || il->category != 14 || il->id != 10)) {
                vpr = ccGetItemPrice(il->category, il->id);
                if (vp >= vpr) {
                    vp = vpr;
                    vpn = i;
                }
            }
        }

        if (vpn < 0) {
            vp = pr;
            vpn = num;
            num = 0;
        }
        else {
            il = &saveData->GetItemList(sid)[vpn];
            vpn = il->num;
            saveData->DelItem(sid, il->category, il->id, il->num);
        }

        if (!game->area) {
            pr = GetGold(spc) + vp * vpn / 2;
            if (pr > 9999999) {
                pr = 9999999;
            }

            SetGold(spc, pr);
        }
    }

    saveData->AddItem(sid, ca, id, num);
}
// FAKEMATCH: cursor reset mode parameter is provisional
static inline void ApplyMenuChange(ccMenuCtrl* mc, int cursor_reset_mode)
{
    if (!mc->menuStatus) {
        mc->menu = mc->menuNext;
        if (mc->menu != -1) {
            mc->menuStatus = 1;
            mc->reverseHead = 0;
        }
        else {
            if (!mc->forbid || mc->forbidChatExcept) {
                mc->panelStatus = 1;
            }

            cmndTargetFix = 0;
        }
    }

    mc->menuWindow->InitCursol(cursor_reset_mode);
    mc->menuWindowPr->InitCursol(cursor_reset_mode);
}

#line 4811
// Owns ccMenu; opens requested menus and draws each frame
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccThMenu__FPv);
#line 5112

// Root lists: personal, party command, item, option
void ccMenuCtrl::SystemMenu()
{
    ccMenuList* ml;
    int i;
    int sel;
    char* str;
    ccMsgData m;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        ExtractListNames(this);
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        bgStatus = 1;
        switch (menu) {
        case 2:
            if ((worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9) && (game->inBattle || !eventMng->CheckOperate(14, 1))) {
                reverseHead |= 0x80;
            }
            break;
        case 1:
            if (game->inBattle || !eventMng->CheckOperate(14, 1)) {
                reverseHead |= 0x80;
            }
            break;
        }

        if (menu != 12) {
            if (plw.pw->condition.dead) {
                reverseHead |= 7;
            }

            // Row 6 is unavailable in fields 8 and 13
            if (game->field == 8 || game->field == 13) {
                reverseHead |= 0x40;
            }
        }

        if (ml->select >= ml->y) {
            ml->select = ml->y - 1;
        }

        if (ml->select < 0) {
            ml->select = 0;
        }

        proccess++;
        break;
    case 1:
        Select(0, 0, 1);
        if (menu != 12 && (game->field == 8 || game->field == 13) && ml->select == 6 && (ccSys->pad[0].push & saveData->assignPADok)) {
            ccSeOn(20);
            break;
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (menuList[menu].prev == -1) {
                CloseMenu();
            }
            else {
                BackMenu();
            }
        }
        else if (i == saveData->assignPADok) {
            if (menu != 12) {
                if ((ml->select == 0 || ml->select == 1 || ml->select == 2) && plw.pw->condition.dead) {
                    menuStatus = 3;
                    proccess++;
                }
                else {
                    ChangeMenu();
                    if (ml->select == 5) {
                        firstTime = 1;
                        equipSpcNum = 0;
                    }
                }
            }
            else {
                ChangeMenu();
            }
        }
        break;
    case 2:
        if (!menuStatus) {
            OpenInfo1(deadInfo);
            proccess++;
        }
        break;
    case 3:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 4:
        if (waitCount++ > 10) {
            menuStatus = 1;
            proccess = 1;
        }
        break;
    }

    if (proccess < 2) {
        sel = ml->select;
        str = 0;
        switch (menu) {
        case 0:
            if (sel >= 7) {
                sel = 8;
            }

            str = personalMenuHelp[sel];
            break;
        case 1:
            if (sel == 6) {
                sel = 9;
            }
            else if (sel >= 7) {
                sel = 7;
            }

            str = personalMenuHelp[sel];
            break;
        case 2:
            if (sel >= 6) {
                sel = 9;
            }

            str = personalMenuHelp[sel];
            break;
        case 12:
            if (sel < 0) {
                sel = 0;
            }
            else if (sel > 7) {
                sel = 7;
            }

            str = optionMenuHelp[sel];
            break;
        }

        if (str) {
            m.emode = 0x100;
            m.str[0] = 0;
            m.str[1] = ccKanjiStrSeparate(str, 0);
            m.str[2] = ccKanjiStrSeparate(str, 1);
            m.str[3] = ccKanjiStrSeparate(str, 2);
            ccMsg->DispMsg(&m, 0);
        }
    }
}

static inline ccSpcParam* SpcParamOf(ccSpcChar* cmnd)
{
    return (ccSpcParam*)cmnd->personality;
}

static int townChatAct[2] = { 9, 12 };

// Chat command per order; 8..11 (strategy page) double as tactics
static int btInChatAct[12] = { 0, 16, 17, 18, 15, 13, 14, 19, 7, 8, 9, 10 };

static inline void OpenChat(ccChar* c, char* m)
{
    ccChat->OpenChat(c, m);
}

static inline void ClampMenuIndex(short& index, const short& count)
{
    if (index > count - 1) {
        index = count - 1;
    }
}

// Town chat handles greetings. Field chat handles orders and strategy.
void ccMenuCtrl::ChatMenu()
{
    ccMenuList* ml;
    int i;
    char str[64];
    ccSpcChar* cmnd;
    ml = &menuList[menu];

    cmnd = 0;

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget(cmnd);
        bgStatus = 1;

        if ((ml->y = ccPartyManager.GetNum()) < 2) {
            menuStatus = 3;
            ml->disp = 4;
            OpenInfo2(ccKanjiStrSeparate(partyMenuWarn[1], 0), ccKanjiStrSeparate(partyMenuWarn[1], 1));
            proccess = 50;
        }
        else {
            if (game->area == 0) {
                menuStatus = 1;
                ml->disp = 9;
                ml->pageNum = 2;
                ml->x = 12;
                ml->y = 2;
                ml->my = 2;
                ClampMenuIndex(ml->select, ml->my);
                ClampMenuIndex(ml->page, ml->pageNum);
                ml->dy = 0;
                exceptionDisp = 1;
                proccess = 10;
            }
            else {
                menuStatus = 1;
                ml->disp = 9;
                ml->pageNum = 3;
                ml->x = 12;
                if (game->area != 2 || (game->area == 2 && (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9)) || game->inBattle
                    || !eventMng->CheckOperate(14, 1)) {
                    ml->y = 7;
                    ml->my = 7;
                }
                else {
                    ml->y = 8;
                    ml->my = 8;
                }
                ClampMenuIndex(ml->select, ml->my);
                ClampMenuIndex(ml->page, ml->pageNum);
                exceptionDisp = 2;
                proccess = 20;
            }
            if (firstTime) {
                for (i = 1; i < 3; i++) {
                    chatEquipStatus[i - 1] = -1;
                    if ((cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i)))) {
                        chatEquip[i - 1] = SpcParamOf(cmnd)->equipment;
                    }
                }
            }
        }
        break;
    case 10: {
        ccEquipment* eq;
        int y;
        i = ml->page;

        Select(2, 0, 1);

        if (i != ml->page) {
            kanjiAlpha = -24;
        }
        switch (ml->page) {
        case 0:
            ml->my = ml->y;
            break;
        case 1:
            if (ccPartyManager.GetNum() < 3) {
                ml->my = 1;
            }
            else {
                ml->my = 2;
            }
            if (ml->select >= ml->my) {
                ml->select = ml->my - 1;
            }
            break;
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            for (i = 1; i < 3; i++) {
                if (chatEquipStatus[i - 1] >= 0) {
                    if ((cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i)))) {
                        if (!chatEquipStatus[i - 1]) {
                            eq = &SpcParamOf(cmnd)->equipment;
                            if (chatEquip[i - 1].weapon != eq->weapon || chatEquip[i - 1].head != eq->head || chatEquip[i - 1].body != eq->body
                                || chatEquip[i - 1].arm != eq->arm || chatEquip[i - 1].leg != eq->leg) {
                                cmnd->ChangeEquipReport(chatEquipStatus[i - 1]);
                            }
                        }
                        else {
                            cmnd->ChangeEquipReport(chatEquipStatus[i - 1]);
                        }
                    }
                }
            }

            CloseMenu();
        }
        else if (i == saveData->assignPADok) {
            switch (ml->page) {
            case 0:
                for (i = 1; i < 3; i++) {
                    cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
                    if (cmnd) {
                        cmnd->RequestChatCmd(townChatAct[ml->select], 0, 0);
                    }
                }
                OpenChat(plw.pw, ccKanjiStrSeparate(chatMenuStr, ml->select + 16));
                CloseMenu();
                break;
            case 1:

                y = 0;
                for (i = 1; i < 3; i++) {
                    cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
                    if (cmnd) {
                        if (y == ml->select) {
                            chatMember = ml->select;
                            menuList[71].select = 0;
                            ChangeMenu(71);
                            break;
                        }
                        y++;
                    }
                }
                break;
            }
        }
        break;
    }
    case 20: {
        ccEquipment* eq;
        int y;
        i = ml->page;
        SelectScr(3, 0, 0);
        if (i != ml->page) {
            kanjiAlpha = -24;
        }
        switch (ml->page) {
        case 0:
            ml->my = ml->y;
            break;
        case 1:
            ml->my = 4;
            if (ml->select >= ml->my) {
                ml->select = ml->my - 1;
            }
            break;
        case 2:
            if (ccPartyManager.GetNum() < 3) {
                ml->my = 1;
            }
            else {
                ml->my = 2;
            }
            if (ml->select >= ml->my) {
                ml->select = ml->my - 1;
            }
            break;
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            for (i = 1; i < 3; i++) {
                if (chatEquipStatus[i - 1] >= 0) {
                    if ((cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i)))) {
                        if (!chatEquipStatus[i - 1]) {
                            eq = &SpcParamOf(cmnd)->equipment;
                            if (chatEquip[i - 1].weapon != eq->weapon || chatEquip[i - 1].head != eq->head || chatEquip[i - 1].body != eq->body
                                || chatEquip[i - 1].arm != eq->arm || chatEquip[i - 1].leg != eq->leg) {
                                cmnd->ChangeEquipReport(chatEquipStatus[i - 1]);
                            }
                        }
                        else {
                            cmnd->ChangeEquipReport(chatEquipStatus[i - 1]);
                        }
                    }
                }
            }

            CloseMenu();
        }
        else if (i == saveData->assignPADok) {
            switch (ml->page) {
            case 0:

                for (i = 1; i < 3; i++) {
                    cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
                    if (cmnd) {
                        cmnd->RequestChatCmd(btInChatAct[ml->select], 0, 0);
                    }
                }
                strcpy(str, ccKanjiStrSeparate(chatActionStr, 5));
                strcat(str, ccKanjiStrSeparate(chatMenuStr, ml->select));
                OpenChat(plw.pw, str);
                CloseMenu();
                break;
            case 1:

                if (ml->select < 4) {
                    for (i = 1; i < 3; i++) {
                        cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
                        if (cmnd) {
                            cmnd->RequestChatCmd(btInChatAct[ml->select + 8], 0, 0);
                        }
                    }
                    strcpy(str, ccKanjiStrSeparate(chatActionStr, 5));
                    strcat(str, ccKanjiStrSeparate(chatMenuStr, ml->select + 8));
                    strcat(str, ccKanjiStrSeparate(chatActionStr, 6));
                    OpenChat(plw.pw, str);
                    SetTactics(saveData, btInChatAct[ml->select + 8]);
                    CloseMenu();
                }
                break;
            case 2:

                y = 0;
                for (i = 1; i < 3; i++) {
                    cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
                    if (cmnd) {
                        if (y == ml->select) {
                            chatMember = ml->select;
                            menuList[71].select = 0;
                            ChangeMenu(71);
                            break;
                        }
                        y++;
                    }
                }
                break;
            }
        }

        break;
    }
    case 50:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            CloseMenu();
        }
        break;
    }

    if (proccess < 50) {
        char* strH;
        ccMsgData m;
        i = 0;
        switch (exceptionDisp) {
        case 1:
            switch (ml->page) {
            case 0:
                i = ml->select + 14;
                break;
            case 1:
                i = 16;
                break;
            }
            break;
        case 2:
            switch (ml->page) {
            case 0:
                i = ml->select;
                break;
            case 1:
                i = ml->select + 8;
                break;
            case 2:
                i = 16;
                break;
            }
            break;
        }
        strH = chatMenuHelp[i];

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(strH, 0);
        m.str[2] = ccKanjiStrSeparate(strH, 1);
        m.str[3] = ccKanjiStrSeparate(strH, 2);
        ccMsg->DispMsg(&m, 0);
    }
}

// Pages: skill orders, tactics, members
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenuDisp__10ccMenuCtrlFv);
#line 5747

// Orders for the chosen party member
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenu1__10ccMenuCtrlFv);

// Picks the skill a member is ordered to use
void ccMenuCtrl::ChatMenu2()
{
    ccMenuList* ml;
    short sl[20];
    int i;
    int y;
    ccChar* cmnd;
    short* sl0;
    int x;
    ml = &menuList[menu];

    y = 0;
    cmnd = 0;
    for (i = 1; i < 3; i++) {
        cmnd = ccPartyManager.GetMemberChar(i);
        if (cmnd) {
            if (chatMember == y) {
                break;
            }
            y++;
        }
    }

    switch (proccess) {
    case 0:
        if (!cmnd) {
            BackMenu();
            break;
        }
        sl0 = saveData->GetSkillList(cmnd->base->id);
        y = 0;
        for (i = 0; i < 20; i++) {
            if (sl0[i] >= 0) {
                y++;
            }
        }
        if (y <= 0) {
            OpenInfo1(chatMenuWarn[0]);
            proccess = 11;
            break;
        }
        exceptionDisp = 1;
        ml->pageNum = 5;
        menuStatus = 1;
        bgStatus = 1;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetSkillList(cmnd->base->id, ml->page, sl, 1);
        proccess++;

        break;
    case 1:

        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = 0;
        }

        SetSkillList(cmnd->base->id, ml->page, sl, 1);
        {
            int i;
            i = OkCancelPush();
            if (i == saveData->assignPADcancel) {
                BackMenu();
                break;
            }
            if (i == saveData->assignPADok) {
                if (sl[ml->select] >= 0) {
                    if (ccGetSkillParam(sl[ml->select])->cost > cmnd->GetSP()) {
                        menuStatus = 3;
                        waitCount = 1;
                        proccess = 10;
                    }
                    else {
                        chatSkill = sl[ml->select];
                        ChangeMenu(73);
                        break;
                    }
                }
            }
        }
        ccMsgData m;
        ccSkillParam* skp;
        m.emode = 0x100;
        if (sl[ml->select] >= 0) {
            skp = ccGetSkillParam(sl[ml->select]);
            m.str[0] = skp->name;
            m.str[1] = ccKanjiStrSeparate(skp->str, 0);
            m.str[2] = ccKanjiStrSeparate(skp->str, 1);
            m.str[3] = ccKanjiStrSeparate(skp->str, 2);
        }
        else {
            m.str[0] = 0;
            m.str[1] = 0;
            m.str[2] = 0;
            m.str[3] = 0;
        }
        ccMsg->DispMsg(&m, 0);
        break;
    case 10:

        if (!menuStatus) {
            ccMsg->OpenInfo(ccKanjiStrSeparate(skillMenuHelp[waitCount], 0), 0, 0, 0, -1, -1);
            proccess++;
        }
        break;
    case 11:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if (waitCount++ > 6) {
            BackMenu();
        }
        break;
    }
}

// Picks the order's target; area skills fill subTarget
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenu3__10ccMenuCtrlFv);

void ccMenuCtrl::SkillMenu()
{
    ccMenuList* ml;
    short sl[20];
    int x;
    int i;
    ccMsgData m;
    ccSkillParam* skp;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        exceptionDisp = 1;
        if (!saveData->plcol) {
            ml->pageNum = 5;
        }
        else {
            ml->pageNum = 6;
            if (ml->page == 5) {
                drainStatus = 1;
            }
            else {
                drainStatus = 3;
            }
        }

        bgStatus = 1;
        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }

        if (ml->page < 0) {
            ml->page = 0;
        }

        SetSkillList(0, ml->page, sl, 1);
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
            if (ml->page == 5) {
                drainStatus = 1;
            }
            else {
                drainStatus = 3;
            }
        }

        SetSkillList(0, ml->page, sl, 1);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            drainStatus = 3;
            BackMenu();
            break;
        }

        if (i == saveData->assignPADok) {
            if (sl[ml->select] >= 0) {
                if (!game->area) {
                    menuStatus = 3;
                    drainStatus = 3;
                    waitCount = 0;
                    proccess++;
                    break;
                }

                if (ccGetSkillParam(sl[ml->select])->cost > plw.pw->GetSP()) {
                    menuStatus = 3;
                    drainStatus = 3;
                    waitCount = 1;
                    proccess++;
                    break;
                }

                if ((sl[ml->select] == 2 || sl[ml->select] == 3 || sl[ml->select] == 4 || sl[ml->select] == 5)
                    && (!eventMng->CheckOperate(17, 0) || saveData->eventStatus[40])) {
                    menuStatus = 3;
                    drainStatus = 3;
                    if (volumeNum >= 4) {
                        waitCount = 3;
                    }
                    else {
                        waitCount = 2;
                    }

                    proccess++;
                    break;
                }

                ChangeMenu(65);
                break;
            }
        }

        m.emode = 0x100;
        if (sl[ml->select] >= 0) {
            skp = ccGetSkillParam(sl[ml->select]);
            m.str[0] = skp->name;
            m.str[1] = ccKanjiStrSeparate(skp->str, 0);
            m.str[2] = ccKanjiStrSeparate(skp->str, 1);
            m.str[3] = ccKanjiStrSeparate(skp->str, 2);
        }
        else {
            m.str[0] = 0;
            m.str[1] = 0;
            m.str[2] = 0;
            m.str[3] = 0;
        }

        ccMsg->DispMsg(&m, 0);
        break;
    case 2:
        if (!menuStatus) {
            if (waitCount == 2) {
                OpenInfo2(ccKanjiStrSeparate(skillMenuHelp[waitCount], 0), ccKanjiStrSeparate(skillMenuHelp[waitCount], 1));
            }
            else {
                ccMsg->OpenInfo(ccKanjiStrSeparate(skillMenuHelp[waitCount], 0), 0, 0, 0, -1, -1);
            }

            proccess++;
        }
        break;
    case 3:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 4:
        if (waitCount++ > 6) {
            if (ml->page == 5) {
                drainStatus = 1;
            }
            else {
                drainStatus = 3;
            }

            menuStatus = 1;
            exceptionDisp = 1;
            proccess = 1;
        }
        break;
    }
}

// Unusable skills are greyed and flagged in reverseHead
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SkillMenuDisp__10ccMenuCtrlFv);

// Sprite Ocarina (13, 1) leaves the dungeon after a confirmation
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemMenu__10ccMenuCtrlFv);
#line 7023

static inline int ItemCode(int category, int id)
{
    return (category << 16) + (id & 0xFFFF);
}

// Shared by the item, shop, storage and party item screens
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemMenuDisp__10ccMenuCtrlFv);

// Grunty Flute is (15, 49); books are (15, 273..280). Mutation: the flute picks one of the callable grunties
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ImportantItemMenu__10ccMenuCtrlFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ImportantItemMenuDisp__10ccMenuCtrlFv);

#line 7617
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ThrowItemMenu__10ccMenuCtrlFv);

#line 7824
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ThrowItemMenuDisp__10ccMenuCtrlFv);
#line 7935

static inline float& WidthOf(ccCharBaseParam* base)
{
    return base->width;
}

// Target of the last menu's skill or item; area skills fill subTarget
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TargetMenu__10ccMenuCtrlFv);

static inline int HalfUp(int v)
{
    return (v + 1) / 2;
}

// Drains the target, rolls erosion effects, evolves the bracelet
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", DataDrainMenu__10ccMenuCtrlFv);

#line 9240
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", DataDrainSubMenu__10ccMenuCtrlFv);

#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1)
// streamFlag bits 0..2 add the party actors
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", StreamMenu__10ccMenuCtrlFv);
#line 9327

// L1/R1 switch the member
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", StatusMenu__10ccMenuCtrlFv);

// ml->page is the party member
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", StatusMenuDisp__10ccMenuCtrlFv);
#line 9957

static inline void SetThreadParam(ccTscb* t, int n, int v)
{
    t->param[n] = v;
}

// Member equipSpcNum; slots are tabs; changes play through ccThEquipMenu
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", EquipmentMenu__10ccMenuCtrlFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", EquipmentMenuDisp__10ccMenuCtrlFv);

static void ccThEquipMenu(ccTscb* tscb)
{
    tscb->mask |= 2;
    tscb->name = "EQUIP CHANGE";

    ccSpcManager.ChangeEquip(tscb->GetParamValue(1), tscb->GetParamValue(2), tscb->GetParamValue(3));
    tscb->param[0] = 0;
    for (;;) {
        tscb->Breath(1);
    }
}

// Equip preview; skl gets (skill, colour) pairs: kept, lost, gained
static void ccEquipChangeMenuSub(int spcNum, ccCondition* con, ccCharParamElement* real, short* sklist, int ca, int sid)
{
    ccSpcParam* b = saveData->GetSpcParam(spcNum);

    ccEquipment eq = b->equipment;

    short* sl = saveData->GetSkillList(spcNum);
    short sln[20];
    int ix;
    int i;
    int sn;
    for (i = 0; i < 20; i++) {
        sln[i] = sl[i];
        sklist[i * 2] = -1;
    }
    ccChangeEquipment(&eq, sln, ca, sid, b);

    sn = 0;
    {
        int i;
        int j;
        for (i = 0; i < 20; i++) {
            if (sl[i] > 0) {
                sklist[sn * 2] = sl[i];
                sklist[sn * 2 + 1] = 23;
                for (j = 0; j < 20; j++) {
                    if (sl[i] == sln[j]) {
                        sklist[sn * 2 + 1] = 7;
                        break;
                    }
                }
                sn++;
                if (sn >= 20) {
                    break;
                }
            }
        }
    }
    {
        int i;
        int df;
        int j;
        for (i = 0; i < 20; i++) {
            if (sln[i] > 0) {
                df = 0;
                for (j = 0; j < 20; j++) {
                    if (sln[i] == sl[j]) {
                        df = 1;
                        break;
                    }
                }
                if (!df) {
                    sklist[sn * 2] = sln[i];
                    sklist[sn * 2 + 1] = 20;
                    sn++;
                    if (sn >= 20) {
                        break;
                    }
                }
            }
        }
    }

    con->drainHP = 0;
    con->drainSP = 0;
    con->critical = 0;
    con->dying = 0;
    con->invincible = 0;
    ccEquipmentParam* eqp;
    ccCharParamElement tune;

    eqp = ccGetEquipHeadParam(eq.head);
    ccSetBeffToCondition(con, &eqp->beff);

    eqp = ccGetEquipBodyParam(eq.body);
    ccSetBeffToCondition(con, &eqp->beff);

    eqp = ccGetEquipArmParam(eq.arm);
    ccSetBeffToCondition(con, &eqp->beff);

    eqp = ccGetEquipLegParam(eq.leg);
    ccSetBeffToCondition(con, &eqp->beff);

    switch (b->job) {
    case 0:
        eqp = ccGetEquipWeapon1Param(eq.weapon);
        break;
    case 1:
        eqp = ccGetEquipWeapon2Param(eq.weapon);
        break;
    case 2:
        eqp = ccGetEquipWeapon3Param(eq.weapon);
        break;
    case 3:
        eqp = ccGetEquipWeapon4Param(eq.weapon);
        break;
    case 4:
        eqp = ccGetEquipWeapon5Param(eq.weapon);
        break;
    case 5:
        eqp = ccGetEquipWeapon6Param(eq.weapon);
        break;
    }
    ccSetBeffToCondition(con, &eqp->beff);

    *real = b->elm;

    eqp = ccGetEquipHeadParam(eq.head);
    tune = eqp->elm;

    eqp = ccGetEquipBodyParam(eq.body);
    ccAddParamElement(&tune, &eqp->elm, 999, -999);

    eqp = ccGetEquipLegParam(eq.leg);
    ccAddParamElement(&tune, &eqp->elm, 999, -999);

    eqp = ccGetEquipArmParam(eq.arm);
    ccAddParamElement(&tune, &eqp->elm, 999, -999);

    switch (b->job) {
    case 0:
        eqp = ccGetEquipWeapon1Param(eq.weapon);
        break;
    case 1:
        eqp = ccGetEquipWeapon2Param(eq.weapon);
        break;
    case 2:
        eqp = ccGetEquipWeapon3Param(eq.weapon);
        break;
    case 3:
        eqp = ccGetEquipWeapon4Param(eq.weapon);
        break;
    case 4:
        eqp = ccGetEquipWeapon5Param(eq.weapon);
        break;
    case 5:
        eqp = ccGetEquipWeapon6Param(eq.weapon);
        break;
    }
    ccAddParamElement(&tune, &eqp->elm, 999, -999);

    ccAddParamElement(real, &tune, 999, -999);

    ccAddParamElement(real, &b->temp, 999, -999);
}

// Equipment detail page
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", EquipStatusMenu__10ccMenuCtrlFv);

#line 11115
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", EquipStatusMenuDisp__10ccMenuCtrlFv);

void ccMenuCtrl::PartyMenu()
{
    ccMenuList* ml;
    int pn;
    int i;
    char* strh;
    ccMsgData m;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        if (game->area) { // Town only
            ml->disp = 4;
            OpenInfo1(partyMenuWarn[0]);
            proccess = 10;
        }
        else {
            pn = ccPartyManager.GetNum();
            if (pn < 2) {
                reverseHead &= ~1;
                reverseHead |= 6;
            }
            else if (pn == 3) {
                reverseHead |= 1;
                reverseHead &= ~6;
            }
            ml->disp = 7;
            ExtractListNames(this);

            cmndTargetFix = 1;
            ccChangeCmndTarget(0);
            proccess++;
        }
        break;
    case 1:

        Select(0, 0, 1);

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            ChangeMenu();
        }
        break;
    case 10:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    }

    if (proccess < 2) {
        strh = partyMenuHelp[ml->select];

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(strh, 0);
        m.str[2] = ccKanjiStrSeparate(strh, 1);
        m.str[3] = ccKanjiStrSeparate(strh, 2);
        ccMsg->DispMsg(&m, 0);
    }
}

// Refused if unreachable or no free slot; joins via ccThPartyAdd
void ccMenuCtrl::PartyInMenu()
{
    ccMenuList* ml;
    char str[145];
    int i;
    int y;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        ml->disp = 4;
        if (ccPartyManager.num >= 3) {
            OpenInfo3(ccKanjiStrSeparate(partyMenuWarn[2], 0), ccKanjiStrSeparate(partyMenuWarn[2], 1), ccKanjiStrSeparate(partyMenuWarn[2], 2), -1, -1);
            proccess = 10;
            break;
        }

        ml->my = 0;
        for (i = 0; i < 21; i++) {
            if (CanInvite(i)) {
                ml->my++;
            }
        }

        if (ml->my == 0) {
            OpenInfo2(ccKanjiStrSeparate(partyMenuWarn[3], 0), ccKanjiStrSeparate(partyMenuWarn[3], 1));
            proccess = 10;
            break;
        }

        ml->index = 0;
        ml->dy = 0;
        proccess++;
        break;
    case 1:
        ml->select = ml->index;
        if (ml->my > 8) {
            ml->y = 8;
        }
        else {
            ml->y = ml->my;
        }

        ml->disp = 7;
        panelStatus = 1;
        menuStatus = 1;
        exceptionDisp = 1;
        proccess++;
    case 2:
        SelectScr(0, 0, 0);
        y = 0;
        for (i = 0; i < 21; i++) {
            if (CanInvite(i)) {
                if (y >= ml->dy) {
                    if (y - ml->dy > ml->y) {
                        break;
                    }

                    if (ml->select == y) {
                        faceNum = i;
                        break;
                    }
                }

                y++;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            panelStatus = 3;
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            panelStatus = 3;
            ml->index = ml->select;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 3:
        if (!menuStatus) {
            exceptionDisp = 0;
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->select = 0;
        SetKanji(menuKanji, dialogDefault);
        strcpy(str, ccKanjiStrSeparate(partyInMenuInfo[0], 0));
        strcat(str, saveData->GetSpcParam(faceNum)->base.name);
        strcat(str, ccKanjiStrSeparate(partyInMenuInfo[0], 1));
        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 5:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccMsg->Close();
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccMsg->Close();
            if (ml->select == 1) {
                proccess++;
                break;
            }

            panelStatus = 3;
            if (!CanCall(saveData, faceNum)) {
                proccess = 20;
            }
            else if (ccSpcManager.registryNum < 5) {
                proccess = 30;
            }
            else if (ccSpcManager.CheckSpc(faceNum) < 0) {
                proccess = 20;
            }
            else {
                proccess = 30;
            }
        }
        break;
    case 6:
        if (!menuStatus) {
            ml->x = 9;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 10:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    case 20:
        if (!menuStatus) {
            ml->x = 9;
            waitCount = 0;
            OpenInfo2(ccKanjiStrSeparate(partyInMenuInfo[1], 0), ccKanjiStrSeparate(partyInMenuInfo[1], 1));
            proccess++;
        }
        break;
    case 21:
        if (waitCount++ > 40) {
            if (ccSpcManager.registryNum < 5) {
                ChangeInfo3(ccKanjiStrSeparate(partyMenuWarn[4], 0), ccKanjiStrSeparate(partyMenuWarn[4], 1), ccKanjiStrSeparate(partyMenuWarn[4], 2));
            }
            else {
                ChangeInfo3(ccKanjiStrSeparate(partyMenuWarn[4], 0), ccKanjiStrSeparate(partyMenuWarn[4], 1), ccKanjiStrSeparate(partyMenuWarn[4], 2));
            }

            proccess++;
        }
        break;
    case 22:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 30:
        if (!menuStatus) {
            ml->x = 9;
            temp[0] = 0;
            if ((i = ccSpcManager.CheckSpc(faceNum)) >= 0 && ccSpcManager.registry[i].bootParam == 0) {
                temp[0] = -1;
            }

            OpenInfo2(ccKanjiStrSeparate(partyInMenuInfo[1], 0), ccKanjiStrSeparate(partyInMenuInfo[1], 1));
            waitCount = 0;
            tscb = ccStartThread(ccThPartyAdd, 0x22, 0x1000);
            if (tscb) {
                tscb->SetParam(0, 1);
                tscb->SetParam(1, faceNum);
            }

            proccess++;
        }
        break;
    case 31:
        if (tscb) {
            if (!tscb->param[0]) {
                ccDeleteThread(tscb);
                SetMenuFace(faceNum);
                proccess++;
            }

            if (waitCount < 40) {
                waitCount++;
            }
        }
        else {
            ccMsg->Close();
            BackMenu();
        }
        break;
    case 32:
        if (waitCount == 40) {
            ccMsg->Close();
        }
        else if (waitCount > 50) {
            // Not yet in a character slot: first-meeting greeting
            if (temp[0] == 0) {
                if (!saveData->GetTalkNum(faceNum)) {
                    OpenEvMsg(spcMsgPartyIn10[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3);
                }
                else {
                    OpenEvMsg(spcMsgPartyIn11[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3);
                }
            }
            else if (!saveData->GetTalkNum(faceNum)) {
                OpenEvMsg(spcMsgPartyIn20[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3 + 1);
            }
            else {
                OpenEvMsg(spcMsgPartyIn21[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3 + 1);
            }

            proccess++;
        }

        waitCount++;
        break;
    case 33:
        if (ccMsg->Check(1)) {
            CloseMenu();
        }
        break;
    }
}

#line 11590
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyInMenuDisp__10ccMenuCtrlFv);
#line 11559

#line 11647
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccThPartyAdd__FP6ccTscb);
#line 11573

#line 11670
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyOutMenu__10ccMenuCtrlFv);
#line 11717

void ccMenuCtrl::PartyDisbandMenu()
{
    ccMenuList* ml;
    int i;
    ccChar* cmnd;
    ccCharBaseParam* b;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        ml->disp = 4;
        if (ccPartyManager.num < 2) {
            OpenInfo2(ccKanjiStrSeparate(partyMenuWarn[1], 0), ccKanjiStrSeparate(partyMenuWarn[1], 1));
            proccess = 10;
        }
        else {
            panelStatus = 1;
            ml->disp = 11;
            OpenInfo1(ccKanjiStrSeparate(partyOutMenuInfo[1], 0));
            SetKanji(menuKanji, dialogDefault);
            ml->select = 0;
            waitCount = 0;
            proccess++;
        }
        break;
    case 1:

        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                panelStatus = 3;
                BackMenu();
            }
            else {
                menuStatus = 3;
                panelStatus = 3;
                menuWindow->InitCursol(1);
                menuWindowPr->InitCursol(1);
                proccess = 20;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            panelStatus = 3;
            BackMenu();
        }
        break;
    case 10:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    case 20:

        if (menuStatus == 0) {
            ml->x = 9;
            ml->index = 1;
            proccess++;
        }
        break;
    case 21:
        if (ml->index > 2) {
            CloseMenu();
        }
        else {
            cmnd = ccPartyManager.GetMemberChar(ml->index);
            if (cmnd) {
                b = cmnd->GetBaseParam();
                if (!saveData->GetTalkNum(b->id)) {
                    OpenEvMsg(spcMsgPartyOut10[b->id], b->name, -30, b->id * 3 + 2);
                }
                else {
                    OpenEvMsg(spcMsgPartyOut11[b->id], b->name, -30, b->id * 3 + 2);
                }
                proccess++;
            }
            else {
                ml->index++;
            }
        }
        break;
    case 22:
        if (ccMsg->Check(1)) {
            ccPartyManager.DelMember(ml->index);
            ml->index++;
            proccess--;
        }
        break;
    }
}

// Return to town; refused in battle
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GateoutMenu__10ccMenuCtrlFv);

#line 11983
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", LogoutMenu__10ccMenuCtrlFv);

// Camera control type; the diagram loads on its own thread
void ccMenuCtrl::ControllerMenu()
{
    ccMenuList* ml;
    ccStream* ccs;
    char* str;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        exceptionDisp = 0;
        menuStatus = 3;
        SetKanji(menuKanji, ctrlMenuStr);
        ml->select = saveData->camType;
        ml->index = ml->select;
        proccess++;
        break;
    case 1:

        tscb = ccStartThread(ccThControllerMenu, 0x22, 0x800);
        tscb->SetParam(0, 1);
        for (;;) {
            if (!tscb->param[0]) {
                ccDeleteThread(tscb);
                break;
            }
            Disp();
            ccBreathThread(1);
        }

        ccs = ccStream::GetCCSAdrs("xcontrol");
        menuMask->SetTex("xcontrol", "TEX_xcontrol", 1);

        menuStatus = 1;
        exceptionDisp = 1;

        str = ctrlMenuHelp[ml->index];
        ChangeInfo2(ccKanjiStrSeparate(str, 0), ccKanjiStrSeparate(str, 1));
        ccMsg->SetDispPos(39.0f, 444.0f);

        proccess++;
        break;
    case 2:
        Select(0, 0, 0);

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuStatus = 3;
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            char* str;
            ml->index = ml->select;
            SetCamType(saveData, ml->select);
            setCameraCtrlType(ml->select);

            str = ctrlMenuHelp[ml->index];
            ChangeInfo2(ccKanjiStrSeparate(str, 0), ccKanjiStrSeparate(str, 1));
            ccMsg->SetDispPos(39.0f, 444.0f);
        }
        break;
    case 3:
        if (!menuStatus) {
            exceptionDisp = 0;
            Disp();
            ccBreathThread(1);
            Disp();
            ccBreathThread(1);
            ccFileListDeleteOne(&flContMenu);
            BackMenu();
        }
        break;
    }
}

static void ccThControllerMenu(ccTscb* tscb)
{
    tscb->mask |= 2;
    tscb->name = "CONTROLLER LOAD";

    ccLoadFLAddOne(&flContMenu);
    tscb->param[0] = 0;
    for (;;) {
        tscb->Breath(1);
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ControllerMenuDisp__10ccMenuCtrlFv);
#line 12426

void ccMenuCtrl::VibrationMenu()
{
    ccMenuList* ml;
    char* str;
    int i;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        SetKanji(menuKanji, dialogOnOff);
        ml->select = saveData->vibration ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if (saveData->vibration) {
            str = ccKanjiStrSeparate(vibrationMenuInfo[0], 0);
        }
        else {
            str = ccKanjiStrSeparate(vibrationMenuInfo[1], 0);
        }

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        exceptionDisp = 1;
        proccess++;
    case 1:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select == 0) {
                ccPad::actuaterSw = saveData->vibration = 1;
                ccSys->pad[0].SetActuater(1, 160, 200);
                str = ccKanjiStrSeparate(vibrationMenuInfo[0], 0);
            }
            else {
                ccPad::actuaterSw = saveData->vibration = 0;
                str = ccKanjiStrSeparate(vibrationMenuInfo[1], 0);
            }

            ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
        }
        break;
    }
}

#line 12559
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VibrationMenuDisp__10ccMenuCtrlFv);

// sx/sy hold the screen offset biased by (48, 16)
void ccMenuCtrl::ScreenMenu()
{
    ccMenuList* ml;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        bgStatus = 1;
        ml->sx = saveData->screenX + 48;
        ml->sy = saveData->screenY + 16;
        exceptionDisp = 1;
        waitCount = 0;
        proccess++;
        break;
    case 1:
        waitCount++;
        waitCount %= 30;

        SelectXY(0, 96, 0, 32, 3, 3, 1);
        ccSys->SetDisplayOffset(ml->sx - 48, ml->sy - 16);
        SaveScreenOffset(saveData, ml->sx - 48, ml->sy - 16);

        i = CancelPush();
        if (i == saveData->assignPADcancel) {
            BackMenu();
        }
        break;
    }
}

#line 12633
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ScreenMenuDisp__10ccMenuCtrlFv);
#line 12638

// Volumes: 0..32 in temp[], 0..256 saved; temp[3] is output 0..1
void ccMenuCtrl::SoundMenu()
{
    ccMenuList* ml = &menuList[menu];
    int sel;
    int m;
    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        ml->y = 4;
        temp[0] = saveData->mainVol * 32 / 256;
        temp[1] = saveData->bgmVol * 32 / 256;
        temp[2] = saveData->seVol * 32 / 256;
        temp[3] = saveData->output;
        proccess++;
        break;
    case 1:
        Select(0, 0, 0);
        sel = 0;
        if (ccSys->pad[0].repeat & 0x8000) {
            if (temp[ml->select] > 0) {
                temp[ml->select]--;
                if (temp[ml->select] < 0) {
                    temp[ml->select] = 0;
                }
                ccSeOn(17);
                sel++;
            }
            else {
                temp[ml->select] = 0;
            }
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
            m = 0;
            switch (ml->select) {
            case 0:
                m = 32;
                break;
            case 1:
                m = 32;
                break;
            case 2:
                m = 32;
                break;
            case 3:
                m = 1;
                break;
            }
            if (temp[ml->select] < m) {
                temp[ml->select]++;
                ccSeOn(17);
                sel++;
            }
            else {
                temp[ml->select] = m;
            }
        }

        int i = CancelPush();
        if (i == saveData->assignPADcancel) {
            BackMenu();
        }

        if (sel) {
            saveData->mainVol = temp[0] * 256 / 32;
            saveData->bgmVol = temp[1] * 256 / 32;
            saveData->seVol = temp[2] * 256 / 32;
            saveData->output = temp[3];
            saveData->SetSoundEnv();
        }
        break;
    }
}

#line 12814
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SoundMenuDisp__10ccMenuCtrlFv);
#line 12889

// Returns to the title after two confirmations
void ccMenuCtrl::ResetMenu()
{
    ccMenuList* ml = &menuList[menu];

    int i;
    switch (proccess) {
    case 0:
        bgStatus = 1;
        SetKanji(menuKanji, dialogDefault);
        ml->select = 1;
        waitCount = 0;
        OpenInfo1(resetMenuInfo[0]);
        proccess++;
        break;

    case 1:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                BackMenu();
            }
            else {
                menuStatus = 3;
                proccess++;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        break;

    case 2:
        if (menuStatus == 0) {
            menuStatus = 1;
            OpenInfo2(ccKanjiStrSeparate(resetMenuInfo[1], 0), ccKanjiStrSeparate(resetMenuInfo[1], 1));
            ml->select = 1;
            waitCount = 0;
            proccess++;
        }
        break;

    case 3:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                BackMenu();
            }
            else {
                game->ChangeRequest(1, 7);
                proccess++;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    }
}

#line 12980
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", DataDrainDemoMenu__10ccMenuCtrlFv);
#line 13044

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", DataDrainDemoMenuDisp__10ccMenuCtrlFv);

void ccMenuCtrl::VoiceMenu()
{
    ccMenuList* ml = &menuList[menu];
    char* str;
    int i;
    switch (proccess) {
    case 0:
        SetKanji(menuKanji, dialogVoice);
        ml->select = saveData->voice == 1 ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if (saveData->voice == 1) {
            str = ccKanjiStrSeparate(voiceMenuInfo[0], 0);
        }
        else {
            str = ccKanjiStrSeparate(voiceMenuInfo[1], 0);
        }
        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        exceptionDisp = 1;
        proccess++;

    case 1:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select == 0) {
                saveData->voice = 1;
                str = ccKanjiStrSeparate(voiceMenuInfo[0], 0);
            }
            else {
                saveData->voice = 0;
                str = ccKanjiStrSeparate(voiceMenuInfo[1], 0);
            }
            ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
        }
        break;
    }
}

#line 13133
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VoiceMenuDisp__10ccMenuCtrlFv);

void ccMenuCtrl::StrwinMenu()
{
    ccMenuList* ml = &menuList[menu];
    char* str;
    int i;
    switch (proccess) {
    case 0:
        SetKanji(menuKanji, dialogOnOff);
        ml->select = saveData->strWinMode ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if (saveData->strWinMode) {
            str = ccKanjiStrSeparate(strwinMenuInfo[0], 0);
        }
        else {
            str = ccKanjiStrSeparate(strwinMenuInfo[1], 0);
        }
        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        exceptionDisp = 1;
        proccess++;

    case 1:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select == 0) {
                saveData->strWinMode = 1;
                str = ccKanjiStrSeparate(strwinMenuInfo[0], 0);
            }
            else {
                saveData->strWinMode = 0;
                str = ccKanjiStrSeparate(strwinMenuInfo[1], 0);
            }
            ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
        }
        break;
    }
}

#line 13219
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", StrwinMenuDisp__10ccMenuCtrlFv);

// Player-character talk; the first opens their trade record
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SpcMenu__10ccMenuCtrlFv);
#line 13340

// Town PCs: IDs 66..79 trade; 30..65, 120, 121 and 180..183 only chat
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PcMenu__10ccMenuCtrlFv);

// Closes on talk end, lost target, or battle
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", NpcMenu__10ccMenuCtrlFv);
#line 13488

#line 13474
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VenderMenu__10ccMenuCtrlFv);
#line 13560

#line 13542
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", RecorderMenu__10ccMenuCtrlFv);
#line 13631

#line 13608
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FairyshopMenu__10ccMenuCtrlFv);
#line 13702

// Grunty breeder: trade or one of three lessons
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BreederMenu__10ccMenuCtrlFv);
#line 13809

// A full stack loses the item; no free slot offers a swap
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GetItemMenu__10ccMenuCtrlFv);
#line 14023

// item < 0 rolls from the table that type selects
int ccMenuCtrl::AreaItem(int in, int ltype)
{
    int ofs;
    int* il;
    EVENTAREA_INFO* info;
    WORDPARAM* wp;
    ofs = 0;

    if (in < 0) {
        switch (ltype) {
        case 0:
            il = ItemBoxList[AreaListIndex(game->server)];
            break;
        case 1:
            il = DangerItemBoxList[AreaListIndex(game->server)];
            break;
        case 2:
            il = SukaItemBoxList[game->server];
            break;
        case 3:
        default:
            il = areaItemList[AreaListIndex(game->server)];
            break;
        case 4:
            il = idolItemList[AreaListIndex(game->server)];
            break;
        case 5:
            il = idolSubItemList[game->server];
            break;
        }

        if (game->field) {
            info = worldman->GetEventAreaInfo();
            ofs += info->item;
        }
        else {
            wp = worldman->wordparam;
            ofs += (wp->areaLevel - 1) * 25 + 10;
            ofs += wp->itemOfs;
        }
        ofs += game->floor + 1;
        ofs += rand() % 5;
        if (ofs > 129) {
            ofs = 129;
        }
        il += ofs;
        in = *il;
    }

    return in;
}

// Bag full: discard a stack to take the item in trapNum
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ReplaceItemMenu__10ccMenuCtrlFv);

// temp[0] picks the party member; Triangle opens equipment details
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemStatusMenu__10ccMenuCtrlFv);
#line 14417

#line 14457
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemStatusMenuDisp__10ccMenuCtrlFv);
#line 14446

// trapNum set, or 1 in 8, rolls from the danger list
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemBoxMenu__10ccMenuCtrlFv);
#line 14494

#line 14548
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TrapBoxMenu__10ccMenuCtrlFv);
#line 14580

// Reports the skill effect the symbol grants
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SymbolMenu__10ccMenuCtrlFv);
#line 14635

// Collects the target's virus core
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VirusMenu__10ccMenuCtrlFv);
#line 14676

// Breaks the object; 1 in 3 yields an area item
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemObjMenu__10ccMenuCtrlFv);
#line 14740

#line 14803
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TrapObjMenu__10ccMenuCtrlFv);
#line 14841

// Three items, shown by the data drain sub menu
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemIdolMenu__10ccMenuCtrlFv);
#line 14884

// Time-ranking prizes, first place first; category << 16 | ID
static int timeIdolItem[5] = { 0x00000040, 0x00090042, 0x00080041, 0x00070042, 0x00060043 };

// Dungeon clear time; prizes for a new ranking
void ccMenuCtrl::TimeIdolMenu()
{
    int t;
    int th;
    int tm;
    int ts;
    char strT[20];
    char strTemp[33];
    int ro;
    int r;
    int i;
    char str[3][64];
    ccMsgData m;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
        }
        ccChangeCmndTarget(0);
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 20) {
            if (!still) {
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            bgStatus = 1;
            proccess++;
        }
        break;
    case 2:

        t = game->GetGameCnt(2);
        th = t / 216000;
        if (th > 99) {
            th = 99;
        }
        tm = t % 216000 / 3600;
        ts = t % 3600 / 60;

        dec2sjis(th, strTemp, 2, 2);
        strcpy(strT, strTemp);
        strcat(strT, ":");
        dec2sjis(tm, strTemp, 2, 2);
        strcat(strT, strTemp);
        strcat(strT, ":");
        dec2sjis(ts, strTemp, 2, 2);
        strcat(strT, strTemp);

        ro = saveData->GetTimeIdolRank();
        if (ro < 0) {
            ro = 5;
        }

        r = saveData->CheckTimeIdolRankIn(t);
        if (r >= 0) {
            if (r < ro) {
                // One prize per place gained
                t = 2;
                drainItemCnt = ro - r;
                for (i = 0; i < drainItemCnt; i++) {
                    drainItem[i] = timeIdolItem[r + i];
                }
                saveData->SetTimeIdolRank(r, saveData->plName, strT);
                proccess++;
            }
            else {
                t = 1;
                drainItemCnt = 1;
                drainItem[0] = 0xB0036;
                if (r == ro) {
                    saveData->SetTimeIdolRank(r, saveData->plName, strT);
                }
                proccess++;
            }
        }
        else {
            t = 0;
            drainItemCnt = 1;
            drainItem[0] = 0xB0038;
            proccess++;
        }

        strcpy(str[0], ccKanjiStrSeparate(timeIdolMenuHelp[3], 0));
        strcat(str[0], strT);
        if (t == 2) {
            strcpy(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 0));
            strcat(str[1], ccKanjiStrSeparate(timeIdolMenuStr, r));
            strcat(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));

            strcpy(str[2], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));
            strcpy(str[2], ccKanjiStrSeparate(timeIdolMenuStr, r + 5));
        }
        else {
            strcpy(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 0));
            strcpy(str[2], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = str[0];
        m.str[2] = str[1];
        m.str[3] = str[2];
        ccMsg->Open(&m, 0, -1, -1);

        break;
    case 3:

        if (ccMsg->Check(0)) {
            ChangeMenu(67);
        }
        break;
    }
}

// Asks whether to throw an item in
void ccMenuCtrl::FountainMenu()
{
    ccMenuList* ml;
    char* strH;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:

        bgStatus = 1;
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);

        strH = fountainMenuHelp[0];
        OpenInfo3(ccKanjiStrSeparate(strH, 0), ccKanjiStrSeparate(strH, 1), ccKanjiStrSeparate(strH, 2), -20, 0);

        SetKanji(menuKanji, dialogDefault);
        ml->select = 0;
        proccess++;
        break;
    case 1:

        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            ccEvVoiceStop();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                cmndTargetFix = 0;
                CloseMenu();
            }
            else {
                ChangeMenu(41);
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            cmndTargetFix = 0;
            ccEvVoiceStop();
            CloseMenu();
        }
        break;
    }
}

// Picks the equipment to throw in
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FountainMenu2__10ccMenuCtrlFv);

// Spirit's question; honesty upgrades the piece by ground affinity
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FountainMenu3__10ccMenuCtrlFv);

// The spring only accepts equipment
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FountainMenuDisp2__10ccMenuCtrlFv);

// Spirit's name tag; area level 4+ uses the second name set
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FountainMenuDisp3__10ccMenuCtrlFv);
#line 15641

// Grunty food: item 0xF0000 | (object ID + 4)
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FoodMenu__10ccMenuCtrlFv);
#line 15683

// Wild grunty: one of three random lines
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", NorainuMenu__10ccMenuCtrlFv);
#line 15754

// Grown grunty; msgNum picks its line
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", OtonainuMenu__10ccMenuCtrlFv);
#line 15824

// Raised grunty: talk, or feed if food is carried
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", InuMenu__10ccMenuCtrlFv);
#line 15993

// This town's grunty status panel
#line 16125
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", InuMenuDisp__10ccMenuCtrlFv);

// Feeds the grunty; evolving may give a Grunty Flute
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BreedingMenu__10ccMenuCtrlFv);
#line 16477

// Preview: green where a parameter rises, red where it falls
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BreedingMenuDisp__10ccMenuCtrlFv);
#line 16672

// Opens the chosen line; traders describe an offer instead
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TalkMenu__10ccMenuCtrlFv);
#line 16839

// Saved trade lists; town traders 66..79 have three fixed deals
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TradeMenu__10ccMenuCtrlFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TradeSubMenu__10ccMenuCtrlFv);


// Deal rating: 0..4 marks from prices, trade rates and friendship
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TradeMenuDisp__10ccMenuCtrlFv);

// Friendship thresholds for a gift value: equipment upgrades, then other items
static int D_00680CA0[8] = { -3000, 0, 600, 1300, 100, 2000, 4000, 8000 };

// The gift's trade value sets the friendship gained and the reply
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PresentMenu__10ccMenuCtrlFv);

// ThrowItemMenuDisp, labelled for giving
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PresentMenuDisp__10ccMenuCtrlFv);
#line 18815

// Sells at half price
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SellMenu__10ccMenuCtrlFv);

#line 19110
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SellMenuDisp__10ccMenuCtrlFv);
#line 19093

// Shop kind comes from the previous menu
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BuyMenu__10ccMenuCtrlFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BuyMenuDisp__10ccMenuCtrlFv);

static inline void ClearEmptyLine(char*& line)
{
    if (!*line) {
        line = 0;
    }
}

// Saving; card work runs in saveSys and reports through result
void ccMenuCtrl::RecordMenu()
{
    ccMenuList* ml = &menuList[menu];
    int i;
    switch (proccess) {
    case 0:

        saveSys->StartReq(3);
        menuStatus = 0;
        bgStatus = 1;
        ml->disp = 4;
        ml->index = saveSys->GetPort();
        ml->page = saveSys->GetFileNum();
        ml->select = ml->index;
        ml->sx = 4;
        waitCount = 0;
        proccess++;
    case 1:

        if (menuStatus == 0 && waitCount == 0) {
            exceptionDisp = 1;
            menuStatus = 1;
            ml->disp = 4;

            ml->x = 11;

            ml->y = 2;
            saveSys->SlotSelectReq();
            menuWindow->InitCursol(1);
            proccess++;
        }
        break;
    case 2:

        ml->select = ml->index;
        Select(0, 0, 0);
        ml->index = ml->select;
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            saveSys->LoadInfoReq(ml->index);
            menuStatus = 3;
            ml->select = 0;
            waitCount = 10;
            proccess++;
        }
        else if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            proccess = 100;
        }
        break;
    case 3:
        if (saveSys->result == 1) {
            proccess++;
        }
        break;
    case 4:

        if (menuStatus == 0 && waitCount == 0) {
            exceptionDisp = 0;

            ml->disp = 4;
            ml->x = 27;
            ml->y = 12;
            ml->select = ml->page;
            menuWindow->InitCursol(1);
            saveSys->SaveSelectReq();
            proccess++;
        }
        break;
    case 5:

        if (saveSys->result == 0x19) {
            exceptionDisp = 2;
            menuStatus = 1;

            ml->select = ml->page;
            Select(0, 0, 0);
            ml->page = ml->select;

            i = OkCancelPush();
            if (i == saveData->assignPADok) {
                menuWindow->InitCursol(1);

                saveSys->SaveDataReq(ml->page);
                menuStatus = 3;
                ml->select = 0;
                waitCount = 10;
                proccess++;
            }
            else if (i == saveData->assignPADcancel) {
                menuWindow->InitCursol(1);

                menuStatus = 3;
                waitCount = 10;
                proccess = 1;
            }
        }
        break;
    case 6:
        if (saveSys->result == 1) {
            proccess++;
        }
        break;
    case 7:

        if (waitCount == 0) {
            if (saveSys->result == 1) {
                proccess = 4;
            }
        }
        break;
    case 100:

        saveSys->EndReq();
        menuStatus = 3;
        bgStatus = 3;
        proccess++;
        break;
    case 101:
        if (menuStatus == 0) {
            exceptionDisp = 0;
            ccChangeCmndTarget(cmndTargetPrev);
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();

            BackMenu();
        }
        break;
    }

    if (waitCount > 0) {
        waitCount--;
    }
    else {
        waitCount = 0;
    }

    if (proccess && (int)proccess < 100) {
        int pn;
        int pns;
        int i;
        char* str;
        char* str0;
        char* str1;
        char* str2;
        char* str3;
        ccMsgData m;
        pn = saveSys->GetResult();
        pns = pn & 0xFFF;

        if (pns == 0) {
            if (proccess != 1) {
                saveSys->NextProccess(0);
                menuStatus = 3;
                waitCount = 10;
                proccess = 1;
            }
        }

        if (pns == 2) {
            saveSys->LoadInfoReq(ml->index);
        }

        // Keep the full previous result so each error sounds once.
        if (pns == 0x1C) {
            if (pn != ml->sx) {
                ccSeOn(0x4A);
                waitCount = 10;
                if (!game->pauseFlag && !PadConnected(&ccSys->pad[0])) {
                    waitCount = 0;
                }
            }
        }
        else if (pns == 0x26) {
            if (pn != ml->sx) {
                ccSeOn(0x4A);
                waitCount = 10;
                if (!game->pauseFlag && !PadConnected(&ccSys->pad[0])) {
                    waitCount = 0;
                }
            }
        }
        else if (pns == 0x22) {
            if (pn != ml->sx) {
                ccSeOn(0x4A);
                waitCount = 10;
                if (!game->pauseFlag && !PadConnected(&ccSys->pad[0])) {
                    waitCount = 0;
                }
            }
        }
        else if (pns == 0 || pns == 0x1D || pns == 0x18 || pns == 0x27 || pns == 0x23) {
            if (pn != ml->sx) {
                waitCount = 10;
            }
        }

        if ((pns = pn & 0x3000) != 0) {
            if (menuStatus != 0 && menuStatus != 3) {
                menuStatus = 3;
                waitCount = 10;
            }
            if (waitCount == 0) {
                if (OkPush()) {
                    saveSys->NextProccess(0);
                    waitCount = 10;
                    ccMsg->cursol = 0;
                }
            }
        }

        if (pn & 0x8000) {
            if (menuStatus == 0 && waitCount == 0) {
                exceptionDisp = 0;
                menuStatus = 1;
                ml->disp = 11;
                ml->x = 6;
                ml->y = 2;
                ml->select = 1;
                menuWindow->InitCursol(1);
                SetKanji(menuKanji, dialogDefault);
            }

            if (waitCount == 0) {
                Select(0, 0, 0);

                i = OkCancelPush();
                if (i == saveData->assignPADok) {
                    saveSys->NextProccess(1 - ml->select);
                    menuStatus = 3;
                    waitCount = 10;
                }
                else if (i == saveData->assignPADcancel) {
                    saveSys->NextProccess(0);
                    menuStatus = 3;
                    waitCount = 10;
                }
            }
        }
        ml->sx = pn;

        if (waitCount == 0) {
            str = saveSys->GetMessage(pn);
            if (str) {
                if (pn & 0x1B000) {
                    str0 = ccKanjiStrSeparate(str, 0);
                    str1 = ccKanjiStrSeparate(str, 1);
                    str2 = ccKanjiStrSeparate(str, 2);
                    str3 = ccKanjiStrSeparate(str, 3);
                    ClearEmptyLine(str0);
                    ClearEmptyLine(str1);
                    ClearEmptyLine(str2);
                    ClearEmptyLine(str3);
                    ccMsg->DispInfo(str0, str1, str2, str3);
                    if (pn & 0x3000) {
                        SetCursol(ccMsg, 1);
                    }
                    else if (!(pn & 0x8000)) {
                        SetCursol(ccMsg, 3);
                    }
                }
                else if (menuStatus) {
                    m.emode = 0x100;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate(str, 0);
                    m.str[2] = ccKanjiStrSeparate(str, 1);
                    m.str[3] = ccKanjiStrSeparate(str, 2);
                    ccMsg->DispMsg(&m, 0);
                }
            }
        }
    }
}

// exceptionDisp: 1 lists card slots, 2 lists files
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", RecordMenuDisp__10ccMenuCtrlFv);
#line 20143

// Stack cap 99; rows that cannot be deposited set reverseHead bits
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemDepositMenu__10ccMenuCtrlFv);

#line 20430
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemDepositMenuDisp__10ccMenuCtrlFv);
#line 20496

// Withdraws from storage; same limits as depositing
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemDrawMenu__10ccMenuCtrlFv);
#line 20622

// Two columns of eight; reverseHead bits dim uncarriable items
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemDrawMenuDisp__10ccMenuCtrlFv);

// Chaos Gate; greys out entries with nothing to show
#line 21001
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GateMenu__10ccMenuCtrlFv);

// Event areas the gates refuse once event 40 has run
static int gtClosedAreaTbl[16] = { 101, 92, 93, 94, 95, 96, 97, 98, 99, 118, 119, 123, 108, 16, 66, 91 };
static int gtClosedAreaNum = 16;

static inline int GtClosedArea(int area)
{
    int closed;
    int i;

    closed = 0;
    if (EventStatus(saveData, 40)) {
        for (i = 0; i < gtClosedAreaNum; i++) {
            if (area == gtClosedAreaTbl[i]) {
                closed = 1;
                break;
            }
        }
    }

    return closed;
}

// Random learned words until unused; protected areas hack first
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtRandomMenu__10ccMenuCtrlFv);

// Address from one learned word per list; protected areas hack first
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtNewMenu__10ccMenuCtrlFv);

// Colour of word n by how many other chosen words exceed it
static int ccGetGtNewColor(int w0, int w1, int w2, int x0, int x1, int x2, int n)
{
    int col[3] = { 2, 4, 17 };
    int i;
    i = 0;

    switch (n) {
    case 0:
        if (x1 != 255 && w0 < w1) {
            i++;
        }
        if (x2 != 255 && w0 < w2) {
            i++;
        }
        break;
    case 1:
        if (x0 != 255 && w1 < w0) {
            i++;
        }
        if (x2 != 255 && w1 < w2) {
            i++;
        }
        break;
    case 2:
        if (x0 != 255 && w2 < w0) {
            i++;
        }
        if (x1 != 255 && w2 < w1) {
            i++;
        }
        break;
    }
    return col[i];
}

// Markers coloured by rank against the other two words
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtNewMenuDisp__10ccMenuCtrlFv);

// Gate from the order list; protected areas hack first
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtListMenu__10ccMenuCtrlFv);

// Marks gates already opened
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtListMenuDisp__10ccMenuCtrlFv);
#line 22442

// Record = w0 * 1000000 + w1 * 1000 + w2
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtRecordMenu__10ccMenuCtrlFv);

#line 22911
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtRecordMenuDisp__10ccMenuCtrlFv);
#line 22706

// Travel to another root town
void ccMenuCtrl::GtTownMenu()
{
    ccMenuList* ml;
    short townList[5];
    char str[177];
    int i;
    int y;
    ccMsgData m;
    char* strh;
    ccSpcChar* spc;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        if (!eventMng->CheckOperate(16, 0)) {
            if (ccCheckTarget(cmndTargetPrev)) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
            }

            cmndTargetFix = 0;
            CloseMenu();
            break;
        }

        bgStatus = 1;
        ml->y = 0;
        str[0] = 0;
        for (i = 0; i < 5; i++) {
            if ((saveData->townMoveFlag & (1 << i)) && i != game->town) {
                townList[ml->y] = i;
                ml->y++;
                ccKanjiStrcat(str, ccKanjiStrSeparate(gtTownMenuStr, i), 16);
            }
        }

        if (ml->y == 0) {
            OpenInfo1(gtTownMenuWarn);
            proccess = 1;
            break;
        }

        ml->disp = 8;
        menuStatus = 1;
        exceptionDisp = 1;
        menuKanji->Extract(str);
        proccess = 2;
        break;
    case 1:
        if (ccMsg->Check(0)) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccMsg->Close();
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        break;
    case 2:
        y = 0;
        for (i = 0; i < 5; i++) {
            if ((saveData->townMoveFlag & (1 << i)) && i != game->town) {
                townList[y] = i;
                y++;
            }
        }

        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            ml->index = townList[ml->select];
            proccess++;
        }

        m.emode = 0x100;
        strh = gtTownMenuHelp[townList[ml->select]];
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(strh, 0);
        m.str[2] = ccKanjiStrSeparate(strh, 1);
        m.str[3] = ccKanjiStrSeparate(strh, 2);
        ccMsg->DispMsg(&m, 0);
        break;
    case 3:
        if (!menuStatus) {
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->page = ml->select;
        ml->select = 0;
        SetKanji(menuKanji, dialogDefault);
        strcpy(str, gtMenuInfo);
        strcat(str, ccKanjiStrSeparate(gtTownMenuStr, ml->index));
        strcat(str, ".");
        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 5:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                menuStatus = 3;
                proccess++;
            }
            else {
                ccWakeAllThread();
                Disp();
                ccBreathThread(1);
                StillOff();
                bgStatus = 3;
                menuStatus = 3;
                waitCount = 0;
                proccess = 10;
            }
        }
        break;
    case 6:
        if (!menuStatus) {
            ml->x = 9;
            ml->select = ml->page;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 0;
        }
        break;
    case 10:
        waitCount++;
        for (i = 0; i < 3; i++) {
            if (waitCount == i * 30 + 5) {
                spc = (ccSpcChar*)ccPartyManager.memberChar[i];
                if (spc) {
                    spc->TransferOut();
                }
            }
        }

        if (waitCount++ > 210) {
            ccSpcManager.DeleteNoPartyMember();
            if (ml->index == 4 && saveData->eventStatus[51]) {
                ml->index = 5;
            }

            game->ChangeArea(0, ml->index);
        }
        break;
    }
}

// Marks towns with an unread gate word
#line 23168
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtTownMenuDisp__10ccMenuCtrlFv);

static char* hackCrystalOn[16] = {
    "OBJ_xdhon05", "OBJ_xdhon06", "OBJ_xdhon07", "OBJ_xdhon08", "OBJ_xdhon09", "OBJ_xdhon10", "OBJ_xdhon11", "OBJ_xdhon12",
    "OBJ_xdhon13", "OBJ_xdhon14", "OBJ_xdhon15", "OBJ_xdhon16", "OBJ_xdhon01", "OBJ_xdhon02", "OBJ_xdhon03", "OBJ_xdhon04",
};
static char* hackCrystalOnF[16] = {
    "OBJ_xdhon05f", "OBJ_xdhon06f", "OBJ_xdhon07f", "OBJ_xdhon08f", "OBJ_xdhon09f", "OBJ_xdhon10f", "OBJ_xdhon11f", "OBJ_xdhon12f",
    "OBJ_xdhon13f", "OBJ_xdhon14f", "OBJ_xdhon15f", "OBJ_xdhon16f", "OBJ_xdhon01f", "OBJ_xdhon02f", "OBJ_xdhon03f", "OBJ_xdhon04f",
};
static char* hackCrystalOff[16] = {
    "OBJ_xdhoff05", "OBJ_xdhoff06", "OBJ_xdhoff07", "OBJ_xdhoff08", "OBJ_xdhoff09", "OBJ_xdhoff10", "OBJ_xdhoff11", "OBJ_xdhoff12",
    "OBJ_xdhoff13", "OBJ_xdhoff14", "OBJ_xdhoff15", "OBJ_xdhoff16", "OBJ_xdhoff01", "OBJ_xdhoff02", "OBJ_xdhoff03", "OBJ_xdhoff04",
};
// Hides crystals beyond each core's protect count
ccHackMenu::ccHackMenu(ccStream* c)
{
    int i;
    ccObj* obj;
    EVENTAREA_INFO* info;

    crystal = 0;
    frame = 0;
    complete = 0;
    fontStatus = 0;
    fontAlpha = 0;
    select = 0;
    selectOld = 0;
    selectCnt = 0;
    info = worldman->GetEventAreaInfo();
    for (i = 0; i < 4; i++) {
        setNum[i] = 0;
    }

    ccs = c;
    layer = new ccLayer(127, 0);
    maskLayer = new ccLayer(128, 0);
    camAnm = new ccAnm;
    camAnm->SetAnm(ccs, "ANM_xdhcamer", 0);
    camAnm->AnimateForward();
    backAnm = new ccAnm;
    backAnm->SetAnm(ccs, "ANM_xdhback0", 0);
    backAnm->AnimateForward();
    backAnm->SetFogSw(0);
    crystalAnm = new ccAnm;
    crystalAnm->SetAnm(ccs, "ANM_xdhcrys0", 0);
    crystalAnm->AnimateForward();
    crystalAnm->SetFogSw(0);
    ccSubstSearchResult resultOn;
    int s;

    crystalAnm->GetSubstAdrs("OBJ_xdhon*", &resultOn);
    for (i = 0; i < 32; i++) {
        ((ccObj*)resultOn.tbl[i].adrs)->dispSW = 0;
    }

    for (s = 0; s < 4; s++) {
        for (i = 0; i < 4; i++) {
            if (i >= info->protect[s * 2 + 1]) {
                obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOff[s * 4 + i], 0);
                obj->dispSW = 0;
            }
        }
    }

    sceVu0CopyMatrix(mat, ((ccObj*)crystalAnm->GetSubstAdrsF("OBJ_xdhroll", 0))->matrix);
    frameAnm = new ccAnm;
    frameAnm->SetAnm(ccs, "ANM_xdhfram0", 0);
    frameAnm->AnimateForward();
    frameAnm->SetFogSw(0);
    compAnm = new ccAnm;
    compAnm->SetAnm(ccs, "ANM_xdhcomp0", 0);
    compAnm->AnimateForward();
    compAnm->SetFogSw(0);
    hackMask = new ccSprite;
    hackMask->SetPrim(4, 0);
    SetAlphaBlendType(hackMask, 1);
    hackMask->SetTex("xdhhack", "TEX_xdhroma1", 1);
    hackMask->SetDrawLayer(maskLayer);
    hackMask->SetTexPos(0, 0, 4);
    hackMask->SetTexelSize(56, 48);
    hackMask->SetDrawSize(56.0f, 50.0f);
}

// Crystals show as unused, set, or beyond the protect count
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", Draw__10ccHackMenuFv);

// Returns the pressed button; confirm needs every count to match
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", Select__10ccHackMenuFv);

// GtHackMenu: a cleared gate uses the virus cores and breaks the protect
static inline void SetSetupMode(ccGame* g, int mode)
{
    g->setupMode = mode;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtHackMenu__10ccMenuCtrlFv);

static void ccThGtHackMenu(ccTscb* tscb)
{
    tscb->mask |= 2;
    tscb->name = "GATE HACK";

    ccLoadFLAddOne(&flGtHackMenu);
    tscb->param[0] = 0;
    for (;;) {
        tscb->Breath(1);
    }
}

// Button legend only
#line 23904
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtHackMenuDisp__10ccMenuCtrlFv);

// Tutorial: only the seventh entry is accepted
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PersonalMenuT__10ccMenuCtrlFv);

// Tutorial: only the first entry is accepted
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyMenuT__10ccMenuCtrlFv);

// Tutorial: invites the first companion
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyInMenuT__10ccMenuCtrlFv);
#line 24288

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GateMenuT__10ccMenuCtrlFv);

// Tutorial: only the first word of each list is accepted
void ccMenuCtrl::GtNewMenuT()
{
    ccMenuList* ml;
    ccEvMsgData* em;
    int i;

    ml = &menuList[menu];
    if (saveData->parodyFlag) {
        em = evMsgTblM1p[2];
    }
    else {
        em = evMsgTblM1[2];
    }

    switch (proccess) {
    case 0:
        ml->disp = 4;
        exceptionDisp = 0;
        menuStatus = 0;
        bgStatus = 1;
        temp[0] = 0;
        temp[1] = 0;
        temp[2] = 0;
        temp[3] = 0;
        temp[4] = 0;
        temp[5] = 0;
        menuStatus = 1;
        exceptionDisp = 1;
        ml->select = 0;
        ml->index = 0;
        ml->y = 8;
        ml->dy = temp[3];
        ml->my = 0;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i) && worldman->GetWordParamPart(i) == 0 && worldman->GetWordParamPtr(i)) {
                ml->my++;
            }
        }

        reverseHead = 0xFE;
        waitCount = 0;
        OpenInfo3(ccKanjiStrSeparate(em[35].str, 0), ccKanjiStrSeparate(em[35].str, 1), ccKanjiStrSeparate(em[35].str, 2), -1, -1);
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 35);
        proccess++;
        break;
    case 1:
        if (ccMsg->Check(0)) {
            if (waitCount++ > 3) {
                proccess++;
            }
            else {
                em += waitCount + 35;
                ChangeInfo3(ccKanjiStrSeparate(em->str, 0), ccKanjiStrSeparate(em->str, 1), ccKanjiStrSeparate(em->str, 2));
                ccMsg->SetDispPos(39.0f, 444.0f);
                ccEvVoiceRequest(2, waitCount + 35);
            }
        }
        break;
    case 2:
        ChangeInfo3(ccKanjiStrSeparate(em[40].str, 0), ccKanjiStrSeparate(em[40].str, 1), ccKanjiStrSeparate(em[40].str, 2));
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 40);
        ml->my = 0;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i)) {
                if (ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (temp[ml->index] == i) {
                        ml->select = ml->my;
                    }

                    ml->my++;
                }
            }
        }

        proccess++;
        break;
    case 3:
        SelectScr(0, 0, 0);
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                int my;

                ccEvVoiceStop();
                ccSeOn(18);
                my = 0;
                for (i = 0; i < 480; i++) {
                    if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                        if (my == ml->select) {
                            temp[ml->index] = i;
                            temp[ml->index + 3] = ml->dy;
                            break;
                        }

                        my++;
                    }
                }

                proccess++;
            }
            else {
                ccSeOn(20);
            }
        }

        if (ml->dy == 0) {
            reverseHead = 0xFE;
        }
        else {
            reverseHead = 0xFF;
        }
        break;
    case 4:
        ChangeInfo3(ccKanjiStrSeparate(em[41].str, 0), ccKanjiStrSeparate(em[41].str, 1), ccKanjiStrSeparate(em[41].str, 2));
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 41);
        exceptionDisp = 2;
        ml->index = 1;
        ml->y = 8;
        ml->dy = temp[4];
        ml->my = 0;
        ml->select = 0;
        reverseHead = 0xFE;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i)) {
                if (ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (temp[ml->index] == i) {
                        ml->select = ml->my;
                    }

                    ml->my++;
                }
            }
        }

        proccess++;
        break;
    case 5:
        SelectScr(0, 0, 0);
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                int my;

                ccEvVoiceStop();
                ccSeOn(18);
                my = 0;
                for (i = 0; i < 480; i++) {
                    if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                        if (my == ml->select) {
                            temp[ml->index] = i;
                            temp[ml->index + 3] = ml->dy;
                            break;
                        }

                        my++;
                    }
                }

                proccess++;
            }
            else {
                ccSeOn(20);
            }
        }

        if (ml->dy == 0) {
            reverseHead = 0xFE;
        }
        else {
            reverseHead = 0xFF;
        }
        break;
    case 6:
        ChangeInfo3(ccKanjiStrSeparate(em[42].str, 0), ccKanjiStrSeparate(em[42].str, 1), ccKanjiStrSeparate(em[42].str, 2));
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 42);
        exceptionDisp = 3;
        ml->index = 2;
        ml->y = 8;
        ml->dy = temp[5];
        ml->my = 0;
        ml->select = 0;
        reverseHead = 0xFE;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i)) {
                if (ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (temp[ml->index] == i) {
                        ml->select = ml->my;
                    }

                    ml->my++;
                }
            }
        }

        proccess++;
        break;
    case 7:
        SelectScr(0, 0, 0);
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                int my;

                ccEvVoiceStop();
                ccSeOn(18);
                my = 0;
                for (i = 0; i < 480; i++) {
                    if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                        if (my == ml->select) {
                            temp[ml->index] = i;
                            temp[ml->index + 3] = ml->dy;
                            break;
                        }

                        my++;
                    }
                }

                proccess++;
            }
            else {
                ccSeOn(20);
            }
        }

        if (ml->dy == 0) {
            reverseHead = 0xFE;
        }
        else {
            reverseHead = 0xFF;
        }
        break;
    case 8:
        exceptionDisp = 4;
        ml->y = 2;
        ml->select = 0;
        reverseHead = 2;
        worldman->SimGenerateCode(temp[0], temp[1], temp[2]);
        waitCount = 0;
        ChangeInfo3(ccKanjiStrSeparate(em[43].str, 0), ccKanjiStrSeparate(em[43].str, 1), ccKanjiStrSeparate(em[43].str, 2));
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 43);
        proccess++;
        break;
    case 9:
        if (ccMsg->Check(0)) {
            if (waitCount++ > 11) {
                proccess++;
            }
            else {
                em += waitCount + 43;
                ChangeInfo3(ccKanjiStrSeparate(em->str, 0), ccKanjiStrSeparate(em->str, 1), ccKanjiStrSeparate(em->str, 2));
                ccMsg->SetDispPos(39.0f, 444.0f);
                ccEvVoiceRequest(2, waitCount + 43);
            }
        }
        break;
    case 10:
        ChangeInfo3(ccKanjiStrSeparate(em[56].str, 0), ccKanjiStrSeparate(em[56].str, 1), ccKanjiStrSeparate(em[56].str, 2));
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 56);
        waitCount = 0;
        proccess++;
        break;
    case 11:
        if (waitCount++ > 10) {
            proccess++;
        }
        break;
    case 12:
        Select(0, 0, 0);
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                ccEvVoiceStop();
                ccSeOn(18);
                proccess++;
            }
            else {
                ccSeOn(20);
            }
        }
        break;
    case 13:
        ccMsg->Close();
        worldman->SimGenerateCode(temp[0], temp[1], temp[2]);
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 14:
        waitCount++;
        for (i = 0; i < 3; i++) {
            if (waitCount == i * 30 + 5) {
                ccSpcChar* spc = (ccSpcChar*)ccPartyManager.memberChar[i];

                if (spc) {
                    spc->TransferOut();
                }
            }
        }

        if (waitCount++ > 210) {
            CloseMenu();
            panelStatus = 3;
        }
        break;
    }
}

// Tutorial skill lesson: only the first entry is accepted
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PersonalMenuTS__10ccMenuCtrlFv);

// Tutorial: only the third page's first skill is accepted
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SkillMenuT__10ccMenuCtrlFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TargetMenuT__10ccMenuCtrlFv);

// Tutorial: order "First Aid!" from the party commands
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenuT__10ccMenuCtrlFv);

// Tutorial treasure box
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemBoxMenuT__10ccMenuCtrlFv);

void ccMenuCtrl::TransFieldMenu()
{
    switch (proccess) {
    case 0:
        menuStatus = 3;
        bgStatus = 3;

        if (still == 1) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
        }
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 120) {
            waitCount = 120;
            if (!checkPartyAnnihilation() && !compulsionGameOver) {
                CloseMenu();

                worldman->GoField();
            }
        }
        break;
    }
}

void ccOpenGameOverMenu()
{
    game->ChangeRequest(1, 7);
}

void ccMenuCtrl::AreaInfoMenu()
{
    switch (proccess) {
    case 0:
        exceptionDisp = 4;
        temp[0] = worldman->A;
        temp[1] = worldman->B;
        temp[2] = worldman->C;
        proccess++;
        break;
    case 1:
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            ccSeOn(19);
            BackMenu();
        }
        break;
    }
}

static ccItemList D_00680DD0[4][5] = {
    { { 0, 13, 1 }, { 30, 12, 1 }, { 31, 12, 1 }, { 59, 11, 1 }, { 56, 11, 1 } },
    { { 0, 13, 1 }, { 30, 12, 1 }, { 31, 12, 1 }, { 20, 10, 1 }, { 2, 13, 1 } },
    { { 0, 13, 1 }, { 30, 12, 1 }, { 31, 12, 1 }, { 59, 11, 1 }, { 54, 11, 1 } },
    { { 0, 13, 1 }, { 30, 12, 1 }, { 31, 12, 1 }, { 20, 10, 1 }, { 55, 11, 1 } },
};
static ccItemList D_00680E20[4][5] = {
    { { 0, 13, 1 }, { 4, 14, 1 }, { 3, 14, 1 }, { 2, 14, 1 }, { 56, 11, 1 } },
    { { 0, 13, 1 }, { 66, 11, 1 }, { 61, 11, 1 }, { 57, 11, 1 }, { 2, 13, 1 } },
    { { 0, 13, 1 }, { 68, 11, 1 }, { 63, 11, 1 }, { 58, 11, 1 }, { 54, 11, 1 } },
    { { 0, 13, 1 }, { 70, 11, 1 }, { 65, 11, 1 }, { 59, 11, 1 }, { 55, 11, 1 } },
};
static short D_00680E70[5] = { 55, 51, 52, 53, 54 };

// The Flag Race desk. Entry costs 100GP; then a rival Grunty is chosen, the race
// runs with a pause menu, and the result pays out a prize, the first first place a wallpaper
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GusoRaceMenu__10ccMenuCtrlFv);

// Mutation: the Flag Race course list beside each course's three rivals and their placings
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GusoRaceMenuDisp__10ccMenuCtrlFv);

// The Flag Race records stay up until a button is pressed
void ccMenuCtrl::GusoRecordMenu()
{
    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        ccChangeCmndTarget(0);
        proccess++;
        break;
    case 1:
        if (OkCancelPush()) {
            ccChangeCmndTarget(cmndTargetPrev);
            ccSeOn(19);
            BackMenu();
        }
        break;
    }
}

// The current course's best three Flag Race times, filled up with the default
// rankings; the line just set blinks after a race
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GusoRecordMenuDisp__10ccMenuCtrlFv);

// Mutation: the registry keeper; talk, or open the item registry
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", RegistNpcMenu__10ccMenuCtrlFv);

static int ccGetRegistItemEnd(int type);
static int ccGetRegistItemStart(int type);
static int ccCheckRegistItem(int type, int id);
static void ccUpdateRegistItem(int type, int* newNum, int* newBoxNum, int* num, int* max);

static short D_00680E80[4][2] = { { 6, 0 }, { 4, 0 }, { 3, 0 }, { 2, 0 } };
static int D_00680E90[4][6] = {
    { 0, 1, 2, 3, 4, 5 },
    { 6, 7, 8, 9, -1, -1 },
    { -2, 11, 14, -1, -1, -1 },
    { -3, -4, -1, -1, -1, -1 },
};

// The item registry. Opening it flags everything the player holds, reports the new
// entries, and completing it once gives a wallpaper, a BGM and seven movies
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", RegistMenu__10ccMenuCtrlFv);

// Mutation: one page of a registry list; ids the player never had stay dark
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", RegistMenuDisp__10ccMenuCtrlFv);

// End of registry list type's item ids
static int ccGetRegistItemEnd(int type)
{
    int n;

    n = 0;
    switch (type) {
    case 0:
        n = 83;
        break;
    case 1:
        n = 77;
        break;
    case 2:
        n = 97;
        break;
    case 3:
        n = 76;
        break;
    case 4:
        n = 74;
        break;
    case 5:
        n = 77;
        break;
    case 6:
        n = 69;
        break;
    case 7:
        n = 68;
        break;
    case 8:
        n = 67;
        break;
    case 9:
        n = 68;
        break;
    case 11:
        n = 72;
        break;
    case 14:
        n = 22;
        break;
    case -2:
        n = 27;
        break;
    case -3:
        n = 16;
        break;
    case -4:
        n = 12;
        break;
    }

    return n;
}

// First item id of registry list type
static int ccGetRegistItemStart(int type)
{
    int n;

    n = 0;
    switch (type) {
    case 0:
        n = 60;
        break;
    case 1:
        n = 60;
        break;
    case 2:
        n = 80;
        break;
    case 3:
        n = 62;
        break;
    case 4:
        n = 60;
        break;
    case 5:
        n = 60;
        break;
    case 6:
        n = 60;
        break;
    case 7:
        n = 60;
        break;
    case 8:
        n = 60;
        break;
    case 9:
        n = 60;
        break;
    case 11:
        n = 72;
        break;
    case 14:
        n = 10;
        break;
    case -2:
        n = 26;
        break;
    case -3:
        n = 16;
        break;
    case -4:
        n = 12;
        break;
    }

    return n;
}

static short D_00680EF0[9] = { 60, 61, 62, 63, 64, 65, 66, 67, 68 };
static short D_00680F10[8] = { 60, 61, 62, 63, 64, 65, 66, 67 };
static short D_00680F20[7] = { 60, 61, 62, 63, 64, 65, 66 };
static short D_00680F30[8] = { 60, 61, 62, 63, 64, 65, 66, 67 };
static short D_00680F40[23] = { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82 };
static short D_00680F70[17] = { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76 };
static short D_00680FA0[17] = { 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96 };
static short D_00680FD0[14] = { 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75 };
static short D_00680FF0[14] = { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73 };
static short D_00681010[17] = { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76 };
static short D_00681040[12] = { 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 };
static short D_0038654C[1] = { 22 };

// Whether id is on the registry list of type
static int ccCheckRegistItem(int type, int id)
{
    short* list;
    int num;
    int ret;
    int i;

    list = 0;
    num = 0;
    ret = 0;
    switch (type) {
    case -4:
        break;
    case 0:
        list = D_00680F40;
        num = 23;
        break;
    case 1:
        list = D_00680F70;
        num = 17;
        break;
    case 2:
        list = D_00680FA0;
        num = 17;
        break;
    case 3:
        list = D_00680FD0;
        num = 14;
        break;
    case 4:
        list = D_00680FF0;
        num = 14;
        break;
    case 5:
        list = D_00681010;
        num = 17;
        break;
    case 6:
        list = D_00680EF0;
        num = 9;
        break;
    case 7:
        list = D_00680F10;
        num = 8;
        break;
    case 8:
        list = D_00680F20;
        num = 7;
        break;
    case 9:
        list = D_00680F30;
        num = 8;
        break;
    case 14:
        list = D_00681040;
        num = 12;
        break;
    case -2:
        if (id < 24) {
            list = D_0038654C;
            num = 1;
        }
        break;
    }

    if (num) {
        for (i = 0; i < num; i++) {
            if (id == list[i]) {
                ret = 1;
                break;
            }
        }
    }

    return ret;
}

// Flags the type's items that the player carries or keeps in the item box, counting
// the newly flagged ones, then counts the type's flagged and flaggable ids
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccUpdateRegistItem__FiPiPiPiPi);

// Stream and clump names per character; row 21: alternate player
static char* menuFaceCcsList[44] = {
    "xwin_f00",     "TEX_xwin_f00", "xwin_f00",     "TEX_xwin_f01", "xwin_f00",     "TEX_xwin_f02", "xwin_f00",     "TEX_xwin_f03", "xwin_f00",
    "TEX_xwin_f04", "xwin_f00",     "TEX_xwin_f05", "xwin_f00",     "TEX_xwin_f06", "xwin_f00",     "TEX_xwin_f07", "xwin_f00",     "TEX_xwin_f08",
    "xwin_f00",     "TEX_xwin_f09", "xwin_f00",     "TEX_xwin_f10", "xwin_f00",     "TEX_xwin_f11", "xwin_f00",     "TEX_xwin_f12", "xwin_f00",
    "TEX_xwin_f13", "xwin_f00",     "TEX_xwin_f14", "xwin_f00",     "TEX_xwin_f15", "xwin_f00",     "TEX_xwin_f16", "xwin_f00",     "TEX_xwin_f17",
    "xwin_f00",     "TEX_xwin_f19", "xwin_f00",     "TEX_xwin_f20", "xwin_f00",     "TEX_xwin_f21", "xwin_f00",     "TEX_xwin_f18",
};
// Character 0 uses row 21 until the player colour is chosen
static char** ccCheckMenuFaceName(int num)
{
    if (num == 0 && !saveData->plcol) {
        num = 21;
    }
    return &menuFaceCcsList[num * 2];
}

static char** ccCheckMenuFaceNameParty(int num)
{
    int id;

    id = ccPartyManager.GetMemberID(num);
    if (id == -1) {
        return 0;
    }

    if (id == 0 && !saveData->plcol) {
        id = 21;
    }
    return &menuFaceCcsList[id * 2];
}

// Colour of a stat against its base
int ccGetParamColor(int n0, int n1)
{
    int col;

    if (n0 > 990) {
        n0 = 990;
    }
    if (n1 > 990) {
        n1 = 990;
    }

    if (n0 > n1) {
        col = 20;
    }
    else if (n0 < n1) {
        col = 23;
    }
    else {
        col = 7;
    }

    return col;
}

// Gauge colour by fill percentage
int ccGetNowMaxColor(int n, int m)
{
    int col;

    n = n * 100 / m;

    if (n < 20) {
        col = 2;
    }
    else if (n < 40) {
        col = 23;
    }
    else if (n < 60) {
        col = 6;
    }
    else {
        col = 22;
    }
    return col;
}

static char* spcAnmTbl[21] = {
    "ANM_ctu1nut2", "ANM_cbu3nut2", "ANM_cbu4nut2", "ANM_cbu2nut2", "ANM_chb2nut2", "ANM_cla1nut2", "ANM_cbu1nut2",
    "ANM_ctu3nut2", "ANM_cha1nut2", "ANM_cwm3nut2", "ANM_cwm1nut2", "ANM_ctu2nut2", "ANM_cbu5nut2", "ANM_cla2nut2",
    "ANM_cha2nut2", "ANM_chb1nut2", "ANM_cwm4nut2", "ANM_cwm2nut2", "ANM_cwm5nut2", "ANM_cha3nut2", "ANM_ctu4nut2",
};
static char* spcDmyTbl[3] = {
    "OBJ_dmy_spc0",
    "OBJ_dmy_spc1",
    "OBJ_dmy_spc2",
};

static void ccThStrPartyDelete(void* t)
{
    ccStrParty* wk;
    int i;
    wk = (ccStrParty*)t;

    for (i = 0; i < 3; i++) {
        delete wk->anm[i];
        delete wk->cmp[i];
    }
    delete wk;
}

static inline int LayerReady(ccLayer* layer)
{
    if (layer->flipFlag > 0) {
        return 0;
    }
    else {
        return 1;
    }
}

// param: [0] draw switch, [1] party slot bits, [2] scene stream
static void ccThStrParty(ccTscb* tscb)
{
    ccStrParty* wk;
    int i;
    int strFlag;
    ccStream* strmccs;

    wk = new ccStrParty;
    for (i = 0; i < 3; i++) {
        wk->cmp[i] = 0;
        wk->anm[i] = 0;
    }

    tscb->mask |= 2;
    tscb->name = "STR PARTY";
    SetDeleteFunc(tscb, ccThStrPartyDelete, wk);
    strFlag = tscb->GetParamValue(1);
    strmccs = (ccStream*)tscb->GetParamValue(2);
    while (!(strmccs->state & 8)) {
        tscb->Breath(1);
    }

    {
        int dn;
        int i;
        ccChar* ch;
        ccStream* ccs;

        dn = 0;
        for (i = 0; i < 3; i++) {
            if (strFlag & (1 << i)) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ccs = ch->ccsc;
                    wk->cmp[i] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_trall", 0));
                    wk->anm[i] = new ccAnm;
                    wk->anm[i]->ApplyClump(wk->cmp[i], ccs);
                    wk->anm[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(spcAnmTbl[ch->base->id], 0), 0);
                    wk->anm[i]->AnimateForward();
                    wk->anm[i]->SetShadowSw(0);
                    dn++;
                }
            }
        }
    }

    for (;;) {
        tscb->Breath(1);
        if (!strPtr || !ccStream::GetCCSAdrs(strmccs) || !(strmccs->state & 0x40)) {
            break;
        }

        if (strmccs->defaultLayer) {
            if (!LayerReady(strmccs->defaultLayer)) {
                continue;
            }

            ccLayer::active = strmccs->defaultLayer;
        }

        switch (tscb->param[0]) {
        case 0:
            break;
        case 1: {
            int pn;
            int i;
            ccObj* obj;

            ccDrawEnv::active = strmccs->drawEnv;
            pn = 0;
            for (i = 0; i < 3; i++) {
                if (wk->anm[i]) {
                    obj = (ccObj*)strmccs->GetSubstAdrsF(spcDmyTbl[pn], 0);
                    if (obj) {
                        int frame;

                        sceVu0CopyMatrix(wk->anm[i]->matrix, obj->matrix);
                        frame = ccGetStreamFrame();
                        // Stream 0x67 grows the party in from frame 70
                        if (tscb->param[3] == 0x67) {
                            float sz;
                            sceVu0FMATRIX m;

                            sz = frame;
                            sz -= 70.0f;
                            if (sz < 0.0f) {
                                sz = 0.0f;
                            }

                            sz *= 2.0f;
                            sz += 40.0f;
                            if (!(sz < 100.0f)) {
                                sz = 100.0f;
                            }

                            sceVu0UnitMatrix(m);
                            m[0][0] = 1.0f;
                            m[1][1] = 1.0f;
                            m[2][2] = sz / 100.0f;
                            sceVu0MulMatrix(wk->anm[i]->matrix, wk->anm[i]->matrix, m);
                        }

                        wk->anm[i]->AnimateForward();
                        wk->anm[i]->UpdateLWMatrix();
                        // and fades it out into fog from frame 410
                        if (tscb->param[3] == 0x67) {
                            float fog;

                            fog = frame;
                            fog -= 410.0f;
                            if (fog < 0.0f) {
                                fog = 0.0f;
                            }

                            if (!(fog <= 40.0f)) {
                                fog = 40.0f;
                            }

                            fog = 80.0f - 2.0f * fog;
                            ccDrawEnv::active->SetFogBlend(fog, 0x103090);
                            wk->anm[i]->Draw();
                            ccDrawEnv::active->ResetFogBlend();
                        }
                        else {
                            wk->anm[i]->Draw();
                        }
                    }

                    pn++;
                }
            }
            break;
        }
        }
    }

    for (;;) { tscb->Breath(1); }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", D_00721FB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", D_00721FC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", D_00721FC8);
