#define EVMNG_IMPL
#define DUNGEON_IMPL
#define SDMNG_IMPL
#define CCCHAR_CHECK_LEVEL_UP
#define CCSAVEDATA_MAIL

#include "include_asm.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "source/event.h"
#include "source/entctrl.h"
#include "source/spcchar.h"
#include "source/party.h"
#include "source/menu.h"
#include "source/player.h"
#include "source/calc.h"
#include "source/mother.h"
#include "source/ccSaveData.h"
#include "source/world_man.h"
#include "source/camera.h"
#include "system/thread.h"
#include "system/system.h"
#include "system/syslayer_ctor.h"
#include "system/sprite.h"
#include "system/font.h"
#include "system/libccs.h"
#include "source/message.h"
#include "source/dtmenu.h"
#include "source/stream.h"
#include "source/roottown.h"
#include "source/dungeon.h"
#include "source/enemy.h"
#include "system/syshelper.h"
#include "system/fade.h"
#include "source/gimmick.h"
#include "source/area.h"
#include "source/NameEntry.h"
#include "source/effect.h"
#include "source/skill.h"
#include "source/gamectrl.h"
#include "source/sndlib.h"
#include "source/personal.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

class ccMerchan : public ccGimmick {
public:
    /* 0x1E0 */ char unk_1E0[0x14];
    /* 0x1F4 */ int actNum;
    /* 0x1F8 */ int actProcess;
    /* 0x1FC */ char unk_1FC[0x14];
}; /* size 0x210 */

class ccRtownPC : public ccGimmick {
public:
    /* 0x1E0 */ char unk_1E0[0xA0];
    /* 0x280 */ sceVu0FVECTOR evNextPos;
    /* 0x290 */ char unk_290[0x18];
    /* 0x2A8 */ short evActNum;
    /* 0x2AA */ short evActProcess;
    /* 0x2AC */ char unk_2AC[0x44];
}; /* size 0x2f0 */

class ccEvTown {
public:
    signed short town;
};

class ccEvField {
public:
    signed short town;
    signed short field;
};

class ccEvDungeon {
public:
    signed short town;
    signed short field;
    signed short dungeon;
};

class ccEvPointNum {
public:
    signed short num;
};

class ccEvNumComp {
public:
    signed short num;
    signed short comp;
};

class ccEvMember {
public:
    signed short code;
};

class ccEvInput {
public:
    signed short pad;
};

class ccEvOpenFriendship {
public:
    signed short code;
    signed short num;
    signed short comp;
};

class ccEvItem {
public:
    signed short code;
    signed short category;
    signed short id;
    signed short num;
    signed short comp;
};

class ccEvNews {
public:
    signed short news;
};

class ccEvMail {
public:
    signed short msg;
};

class ccEvBbs {
public:
    signed short thread;
    signed short msg;
};

class ccEvSelect {
public:
    signed short num;
    signed short select;
};

class ccEvMarker {
public:
    signed short marker;
    signed short bounds;
    signed short comp;
};

class ccEvOperate {
public:
    signed short num;
    signed short except;
};

class ccEvRoom {
public:
    signed short floor;
    signed short block;
};

class ccEvFlagGrp {
public:
    signed short grp;
};

class ccEvAddGold {
public:
    signed short code;
    signed short num;
};

class ccEvAddItem {
public:
    signed short code;
    signed short category;
    signed short id;
    signed short num;
};

class ccEvAffect {
public:
    signed short type;
    signed short code;
    signed short param;
};

class ccEvAreaCodeAdd {
public:
    signed short code;
};

class ccEvBossSmoke {
public:
    signed short floor;
    signed short block;
    signed short px;
    signed short py;
    signed short pz;
};

class ccEvCamChgCp {
public:
    signed short rot[2];
    signed short dist;
    signed short rate;
};

class ccEvCamChgVpChar {
public:
    signed short type;
    signed short code;
    signed short height;
    signed short rate;
};

class ccEvCamChgVpMarker {
public:
    signed short marker;
    signed short rate;
};

class ccEvCamChgVpPos {
public:
    signed short p0;
    signed short p1;
    signed short p2;
    signed short rate;
};

class ccEvCamSetCp {
public:
    signed short rot[2];
    signed short dist;
};

class ccEvCamSetVpChar {
public:
    signed short type;
    signed short code;
    signed short height;
};

class ccEvCamSetVpMarker {
public:
    signed short marker;
};

class ccEvCamSetVpPos {
public:
    signed short p0;
    signed short p1;
    signed short p2;
};

class ccEvCamera {
public:
    signed short type;
    signed short code;
    signed short height;
    signed short rot[2];
    signed short dist;
};

class ccEvCamzChg {
public:
    signed short v0;
    signed short v1;
    signed short v2;
    signed short c0;
    signed short c1;
    signed short c2;
    signed short vpRate;
    signed short cpRate;
};

class ccEvCamzInpChg {
public:
    signed short num;
    signed short vpRate;
    signed short cpRate;
    signed short alpha;
};

class ccEvCamzInpSet {
public:
    signed short num;
    signed short v0;
    signed short v1;
    signed short v2;
    signed short c0;
    signed short c1;
    signed short c2;
};

class ccEvCamzSet {
public:
    signed short v0;
    signed short v1;
    signed short v2;
    signed short c0;
    signed short c1;
    signed short c2;
};

class ccEvCamzType {
public:
    signed short vsType;
    signed short csType;
};

class ccEvChangeReq {
public:
    signed short num;
};

class ccEvCondition {
public:
    signed short code;
    signed short skill;
};

class ccEvDtItem {
public:
    signed short type;
    signed short id;
};

class ccEvDtList {
public:
    signed short num;
};

class ccEvExecFriendship {
public:
    signed short code;
    signed short num;
};

class ccEvExecStatus {
public:
    signed short index;
    signed short num;
};

class ccEvFade {
public:
    signed short cnt;
    signed short alpha;
};

class ccEvFrameRate {
public:
    signed short rate;
};

class ccEvMailMemSave {
public:
    signed short msg;
    signed short code;
};

class ccEvMarker2Pos {
public:
    signed short marker;
    signed short posnum;
};

class ccEvMenuReq {
public:
    signed short num;
};

class ccEvMessage {
public:
    signed short msg;
};

class ccEvNum {
public:
    signed short num;
};

class ccEvOverlay {
public:
    signed short num;
};

class ccEvPcAct {
public:
    signed short code;
    signed short param;
};

class ccEvPcMoveChar {
public:
    signed short code;
    signed short typet;
    signed short codet;
    signed short rot;
    signed short dist;
};

class ccEvPcMoveMarker {
public:
    signed short code;
    signed short marker;
};

class ccEvPcMovePos {
public:
    signed short code;
    signed short p0;
    signed short p1;
    signed short p2;
};

class ccEvPcMoveRD {
public:
    signed short code;
    signed short rot;
    signed short dist;
};

class ccEvPcPos {
public:
    signed short code;
    signed short marker;
};

class ccEvPcPosDirect {
public:
    signed short code;
    signed short p0;
    signed short p1;
    signed short p2;
};

class ccEvPcRot {
public:
    signed short code;
    signed short dirc;
    signed short chg;
};

class ccEvPcRotChar {
public:
    signed short code;
    signed short typet;
    signed short codet;
    signed short chg;
};

class ccEvPiroCol {
public:
    signed short code;
};

class ccEvRadiator {
public:
    signed short rtype;
    signed short type;
    signed short code;
    signed short px;
    signed short py;
    signed short pz;
    signed short dy;
    signed short dz;
};

class ccEvRoomBan {
public:
    signed short field;
    signed short dungeon;
    signed short floor;
    signed short block;
};

class ccEvSetPoint {
public:
    signed short floor;
    signed short block;
    signed short evnum;
};

class ccEvSetPos {
public:
    signed short floor;
    signed short block;
    signed short posnum;
    signed short dirc;
    signed short pos[3];
};

class ccEvSoundCtrl {
public:
    signed short cmd;
    signed short param0;
    signed short param1;
    signed short param2;
};

class ccEvSpcCol {
public:
    signed short code;
    signed short r;
    signed short g;
    signed short b;
    signed short rate;
};

class ccEvStream {
public:
    signed short num;
};

class ccEvTalkNum {
public:
    signed short code;
    signed short num;
};

class ccEvWait {
public:
    signed short count;
};

class ccEvTbl {
public:
    signed short* tbl;
    char* str;
};

extern ccEvTbl* eventTbl[10];

ccMessage* ccMsg;
ccChatMsg* ccChat;
ccEvent* eventMng;
int gtHackFlag;
extern ccChar* cmndTarget;
extern int menuClrWait;
extern int compulsionGameOver;
extern int camCtrlType;
extern int camRevLR;
extern int camRevUD;
extern ccEvMsgData** evMsgTbl[10];
extern ccEvMsgData** evMsgTblp[10];
extern short camResetFlag;
extern int cmndTargetFix;
extern char* getItemMenuStr;
extern char* serverStr;
extern char* bookWallPaperAdd;
extern char* bookBgmAdd;
extern char* bookMovieAdd;
extern char* bookItemAddMsg;

extern ccEvMsgData* evStrMsgTbl[];
extern ccEvMsgData* evStrMsgTblp[];
extern ccSprite* menuWin;
extern char* markerEvTbl[33];

int ccLoadOverlay(int num, char* fn);
void ccSndEvRequest(int cmd, int param1, int param2, int param3);
void ccSndBgmCtrl();
void ccSkillRequest(ccChar* cp, ccChar* tp, int id);
void ccItemSkillCompel(ccChar* cp, ccChar* tp, int id, int anm);
void ccThStaffRoll(void*);
void fieldSel();
void dungeonSel();
void ccSetFileListTown();
void ccSetFileListTownDel();
void ccSetFileListField();
void ccSetFileListFieldDel();
void ccSetFileListDungeon();
void ccSetFileListDungeonDel();
static void ccThCameraExecute(ccTscb* tscb);
static void ccThEvHold(ccTscb* tscb);
void ccEventStream(int num, int mf);

void ccRegisterInu();
void ccRegisterMerchant();
ccChar* ccSetRtownPC(int npcId, int marker);
void ccClearGtHack();
void ccEventFlagSet(int grp);
static void eventSub(int grp);
void ccStoreSpcCondition();
void ccSpcConditionEffectOFF();
void ccDeleteCmnd(ccChar* ch);
void ccRegisterEnemyList(int lsv, int ltp, int lrk);
void ccEntryCmnd(ccChar* ch);
void ccRestoreSpcCondition(ccChar* ch);
void ccSpcConditionEffectON();
ccChar* ccCheckTargetTypeId(int type, int id);
void ccInitRegisterAll();
void ccRegisterEnemyOne(int id);
void ccRegisterGimmick(int id);
void ccSetFileListBoss(int id);
static void ccRegisterRegularGimmick();
static void ccRegisterDifficultyEnemy();
static void ccRegisterRegularNpc();
static void ccRegisterRandomNpc(int entNum);
static void ccEntryRandomNpc();
ccTscb* ccBossEntryStart(int bn);
ccEntryObj* ccSetMerchant(int flag);
void ccSetChaosGate();
void ccSetDog();
void ccSetChibiGuso();
unsigned char ccCheckActiveObject();
void ccInitMenuWindow(ccLayer* layer);
int ccGetStreamDemoMsg();
void eneSplineB(float* p, float* p0, float* p1, float* p2, float* p3, float alpha);
void eneSplineH(float* p, float* p0, float* p1, float* p2, float* p3, float alpha, float tension);

inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq = (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

// Inferred message-record name accessor; the name is ours.
static inline char* MessageNameOf(ccEvMsgData* msg)
{
    return msg->name;
}

// Frame forwarding follows the matched BBS controller.
static inline void SetFrameOf(ccLayer* layer, float x, float y, float w, float h, float cx, float cy, float sx, float sy)
{
    layer->view->SetFrame(x, y, w, h, cx, cy, sx, sy);
}

// Inferred event-thread state and time APIs; the names are ours.
static inline void ClearOperateState(ccEvent* event)
{
    event->operateSet = -1;
    event->operateTarget = 0;
}

static inline void ClearAreaCodeSet(ccEvent* event)
{
    event->areaCodeSet[0] = -1;
    event->areaCodeSet[1] = -1;
    event->areaCodeSet[2] = -1;
}

static inline void UpdatePartyTime(ccSaveData* data, int id)
{
    int time = ccSys->GetFrameRate();
    data->partyTime[id - 1] += time;
    if (data->partyTime[id - 1] > 215999940) {
        data->partyTime[id - 1] = 215999940;
    }
}

// Inferred desktop-menu setter; the name is ours.
static inline void SetExternFlag(ccDtMenu* menu, int flag)
{
    menu->externFlag = flag;
}

inline ccCharBaseParam* ccChar::GetBaseParam()
{
    return base;
}

// Inferred indexed target accessor; the name is ours.
static inline ccEvTarget* EventTarget(ccEvent* event, int index)
{
    return &event->target[index];
}

// Follows the matched SPC and town-character accessors.
static inline int RegistryIDOf(ccSPC* manager, int listNum)
{
    return manager->registry[listNum].id;
}

static inline ccDummyPosRotChunk* EventMarker(char* name)
{
    return (ccDummyPosRotChunk*)worldman->roottown->ccs->GetChunkAdrsF(name, 0);
}

// Inferred event field setters; the names are ours.
static inline void SetEntryType(ccEvent* event, int index, int type)
{
    event->entry[index].type = type;
}

static inline void SetEntryMcType(ccEvent* event, int index, int type)
{
    event->entryMc[index].type = type;
}

static inline void SetBossEntry(ccEvent* event, int id)
{
    event->bossEntry = id;
}

// Inferred registration-count update; the name is ours.
static inline void AddRegistNpcNum(ccEvent* event, int num)
{
    event->registNpcNum += num;
}

// Inferred indexed event-record accessors; the names are ours.
static inline ccEvPos* EventPosition(ccEvent* event, int index)
{
    return &event->evPos[index];
}

static inline ccEvEntry* EventEntry(ccEvent* event, int index)
{
    return &event->entry[index];
}

static inline ccEvEntryMc* EventEntryMc(ccEvent* event, int index)
{
    return &event->entryMc[index];
}

// Inferred event registration setter; the name is ours.
static inline void SetRegistNpc(ccEvent* event, int index, int id)
{
    event->registNpc[index] = id;
}

// Inferred inline phase-control API. The name is ours.
static inline void SetEnablePhase(ccEvent* event, int phase)
{
    event->enablePhase = phase;
}

// Inferred menu-control inline APIs; the names are ours.
inline void SetForbid(short f, ccMenuCtrl* m)
{
    m->forbid = f;
}

inline void SetTargetForbid(short f, ccMenuCtrl* m)
{
    m->targetForbid = f;
}

inline void SetPanelStatus(short st, ccMenuCtrl* m)
{
    m->panelStatus = st;
}

inline void SetMapStatus(short st, ccMenuCtrl* m)
{
    m->mapStatus = st;
}

static inline int GameStatus(ccGame* g)
{
    return g->status;
}

inline char EventStatus(ccSaveData* s, int id)
{
    return s->eventStatus[id];
}

// Inferred event-status writer; the name is ours.
static inline void SetEventStatus(ccSaveData* data, int index, int num)
{
    data->eventStatus[index] = num;
}

// Inferred saved-state and party accessors; the names are ours.
// Shared news-state writer from matched webnews code.
static inline void SetNewsState(ccSaveData* data, int id, int state)
{
    data->webnewsList[id] = state;
}

static inline int NewsState(ccSaveData* data, int id)
{
    return data->webnewsList[id];
}

static inline int CheckPartyMemberCall(ccSaveData* data, int member)
{
    return data->partyMemberCall & (1 << member);
}

// Inferred party-call flag writer; the name is ours.
static inline void ClearPartyMemberCall(ccSaveData* data, int member)
{
    data->partyMemberCall &= ~(1 << member);
}

static inline int CheckPartyMemberSave(ccSaveData* data, int member)
{
    return data->partyMemberSave & (1 << member);
}

static inline int FriendshipOf(ccSaveData* data, int id)
{
    return data->spcParam[id].friendship;
}

static inline int PartyNumOf(ccParty* party)
{
    return party->num;
}

// Shared saved-state accessors from matched common and personal code.
static inline int CheckPartyMemberFlag(ccSaveData* data, int member)
{
    return data->partyMemberFlag & (1 << member);
}

static inline ccItemList* ItemListOf(ccSaveData* data, int id)
{
    return data->itemList[id];
}

// Inferred flag helper, following CheckPartyMemberFlag; the name is ours.
inline unsigned long CheckEventFlag(ccSaveData* data, int grp, int num)
{
    return data->eventFlag[grp] & (1L << num);
}

// Inferred thread-parameter inline API, as in audio.cpp.
static inline int GetParam(ccTscb* t, int i)
{
    return t->param[i];
}

// Inferred boss-entry accessor; the name is ours.
static inline int BossEntry(ccEvent* e)
{
    return e->bossEntry;
}

// Operation-mask ranges; names are inferred.
static const signed char OPERATE_FIRST = 0;
static const signed char OPERATE_END = 18;
static const signed char OPERATE_SF_FIRST = 19;
static const signed char OPERATE_SF_END = 29;

// Inferred saved-data inline APIs; the names are ours.
static inline ccSaveData* SaveOf()
{
    return saveData;
}

// Shared desktop-list readers from matched access and audio code.
static inline int WallOn(ccSaveData* sd, int no)
{
    return *(no / 32 + sd->dtWallpaperList) & (1 << (no % 32));
}

static inline int BgmOn(ccSaveData* sd, int no)
{
    return *(no / 32 + sd->dtBgmList) & (1 << (no % 32));
}

static inline int BbsFlag(int th, int msg)
{
    return SaveOf()->bbsList[th][msg];
}

static inline void SetBbsFlag(int th, int msg, int value)
{
    SaveOf()->bbsList[th][msg] = value;
}

ccEvent::ccEvent()
{
    Init();
}

void ccEvent::Init()
{
    int i;

    enablePhase = -1;
    for (i = 0; i < 16; i++) {
        ccEvEntry* ent = &entry[i];
        ent->type = -1;
        ent->code = -1;
        ent->marker = -1;
    }
    for (i = 0; i < 16; i++) {
        ccEvEntryMc* ent = &entryMc[i];
        ent->type = -1;
        ent->code = -1;
        ent->marker = -1;
    }
    for (i = 0; i < 16; i++) {
        ccEvTarget* t = &target[i];
        t->type = -1;
        t->code = -1;
    }
    for (i = 0; i < 16; i++) {
        ccEvPos* ep = &evPos[i];
        ep->floor = -1;
        ep->block = -1;
        ep->posnum = -1;
    }
    for (i = 0; i < 16; i++) {
        ccEvPoint* ep = &evPoint[i];
        ep->floor = -1;
        ep->block = -1;
        ep->evnum = -1;
    }
    for (i = 0; i < 16; i++) {
        ccEvAreaCode* ea = &areaCode[i];
        ea->code = -1;
        ea->except = -1;
    }
    ClearCurrentOpen();
    entryNpcNum = 0;
    registNpcNum = 0;
    operateSet = -1;
    operate = 0;
    operateTarget = 0;
    areaCodeSet[0] = -1;
    areaCodeSet[1] = -1;
    areaCodeSet[2] = -1;
    msgSelect = 0;
    msgNum = 0;
    crisis = 0;
    fadeNum = -1;
    puppetShow = 0;
    actEvent = -1;
    status = 0;
    bossEntry = -1;
    bossTscb = 0;
    camTscb = 0;
    holdTscb = 0;
}

void ccEvent::ClearCurrentOpen()
{
    currentOpen.phase.phase = -1;
    currentOpen.phase.comp = -1;
    currentOpen.status.status = -1;
    currentOpen.scene.area = -1;
    currentOpen.scene.town = -1;
    currentOpen.scene.field = -1;
    currentOpen.scene.dungeon = -1;
    currentOpen.scene.floor = -1;
    currentOpen.scene.block = -1;
    currentOpen.flag.num = -1;
    currentOpen.openStatus.index = -1;
    currentOpen.openStatus.num = -1;
    currentOpen.openStatus.comp = -1;
    currentOpen.openStatusRangeFlag = 0;
}

INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1061_3558A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1062_3558C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1063_3558E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1064_355910);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1065_355930);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1068_355950);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1072_3559C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1073_355A00);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1074_355A30);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1075_355A60);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1076_355AA0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1077_355AC0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1078_355AE0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1106_355B18);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1107_355B30);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1108_355B40);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1109_355B50);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1110_355B60);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1111_355B70);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1112_355B80);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1113_355B90);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1114_355BA0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1115_355BB0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1116_355BC0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1117_355BD0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1118_355BE0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1119_355BF0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1120_355C00);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1121_355C10);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1122_355C20);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1123_355C30);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1124_355C40);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1125_355C50);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1126_355C60);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1127_355C70);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1128_355C80);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1129_355C90);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1130_355CA0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1131_355CB0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1132_355CC0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1133_355CD0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1134_355CE0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1135_355CF0);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1136_355D00);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1137_355D10);
INCLUDE_RODATA("asm/main/nonmatchings/source/evmng", lit1138_355D20);

signed short* ccEvent::SetCurrentOpen(signed short* tbl)
{
    signed short* eot;
    signed short tag;

    eot = tbl + 1;
    tag = *eot++;
    switch (tag) {
    case 3: {
        ccEvPhase* eos = (ccEvPhase*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.phase.phase = eos->phase;
        currentOpen.phase.comp = eos->comp;
        break;
    }
    case 4: {
        ccEvGstatus* eos = (ccEvGstatus*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.status.status = eos->status;
        if (eos->status != 5) {
            currentOpen.scene.area = -1;
            currentOpen.scene.town = -1;
            currentOpen.scene.field = -1;
            currentOpen.scene.dungeon = -1;
            currentOpen.scene.floor = -1;
            currentOpen.scene.block = -1;
        }
        break;
    }
    case 6: {
        ccEvScene* eos = (ccEvScene*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.scene.area = eos->area;
        currentOpen.scene.town = eos->town;
        currentOpen.scene.field = eos->field;
        currentOpen.scene.dungeon = eos->dungeon;
        currentOpen.scene.floor = eos->floor;
        currentOpen.scene.block = eos->block;
        break;
    }
    case 7: {
        ccEvTown* eos = (ccEvTown*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.scene.area = 0;
        currentOpen.scene.town = eos->town;
        currentOpen.scene.field = -1;
        currentOpen.scene.dungeon = -1;
        currentOpen.scene.floor = -1;
        currentOpen.scene.block = -1;
        break;
    }
    case 8: {
        ccEvField* eos = (ccEvField*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.scene.area = 1;
        currentOpen.scene.town = eos->town;
        currentOpen.scene.field = eos->field;
        currentOpen.scene.dungeon = -1;
        currentOpen.scene.floor = -1;
        currentOpen.scene.block = -1;
        break;
    }
    case 9: {
        ccEvDungeon* eos = (ccEvDungeon*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.scene.area = 2;
        currentOpen.scene.town = eos->town;
        currentOpen.scene.field = eos->field;
        currentOpen.scene.dungeon = eos->dungeon;
        currentOpen.scene.floor = -1;
        currentOpen.scene.block = -1;
        break;
    }
    case 2: {
        ccEvFlagLocal* eos = (ccEvFlagLocal*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.flag.num = eos->num;
        break;
    }
    case 5: {
        ccEvPointNum* eos = (ccEvPointNum*)eot;
        eot = (signed short*)(eos + 1);
        for (int i = 0; i < 16; i++) {
            ccEvPoint* p = &evPoint[i];
            if (p->evnum == eos->num) {
                currentOpen.scene.floor = p->floor;
                currentOpen.scene.block = p->block;
                break;
            }
        }
        break;
    }
    case 10: {
        ccEvOpenStatus* eos = (ccEvOpenStatus*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.openStatus.index = eos->index;
        currentOpen.openStatus.num = eos->num;
        currentOpen.openStatus.comp = eos->comp;
        currentOpen.openStatusRangeFlag = 0;
        break;
    }
    case 11: {
        ccEvOpenStatus* eos = (ccEvOpenStatus*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.openStatus.index = eos->index;
        currentOpen.openStatus.num = eos->num;
        currentOpen.openStatus.comp = eos->comp;
        currentOpen.openStatusRangeFlag = 1;
        break;
    }
    }
    return eot;
}

int ccEvent::CheckCurrentOpen(int grp)
{
    int ret;
    int onum0;
    int onum1;
    int phase;
    ccEvScene* sc;
    int num;

    ret = 0;
    onum0 = 0;
    onum1 = 0;
    if (currentOpen.phase.phase >= 0) {
        onum0++;
        phase = eventMng->enablePhase;
        switch (currentOpen.phase.comp) {
        case 0:
            if (phase == currentOpen.phase.phase) {
                onum1++;
            }
            break;
        case 1:
            if (phase >= currentOpen.phase.phase) {
                onum1++;
            }
            break;
        case 2:
            if (phase <= currentOpen.phase.phase) {
                onum1++;
            }
            break;
        }
        if (onum0 != onum1) {
            return 0;
        }
    }
    if (currentOpen.status.status >= 0) {
        onum0++;
        if (currentOpen.status.status == GameStatus(game)) {
            onum1++;
        }
        if (onum0 != onum1) {
            return 0;
        }
    }
    if (currentOpen.scene.area >= 0) {
        onum0++;
        sc = &currentOpen.scene;
        if (sc->area == game->GetArea() && (sc->town < 0 || sc->town == game->GetTown()) && (sc->field < 0 || sc->field == game->GetField())
            && (sc->dungeon < 0 || sc->dungeon == game->GetDungeon()) && (sc->floor < 0 || sc->floor == game->GetFloor())
            && (sc->block < 0 || sc->block == game->GetBlock())) {
            onum1++;
        }
        if (onum0 != onum1) {
            return 0;
        }
    }
    num = currentOpen.flag.num;
    if (num >= 0) {
        onum0++;
        if (CheckEventFlag(saveData, grp, num)) {
            onum1++;
        }
        if (onum0 != onum1) {
            return 0;
        }
    }
    if (currentOpen.openStatus.index >= 0) {
        onum0++;
        num = EventStatus(saveData, currentOpen.openStatus.index);
        if (!currentOpen.openStatusRangeFlag) {
            switch (currentOpen.openStatus.comp) {
            case 0:
                if (num == currentOpen.openStatus.num) {
                    onum1++;
                }
                break;
            case 1:
                if (num >= currentOpen.openStatus.num) {
                    onum1++;
                }
                break;
            case 2:
                if (num <= currentOpen.openStatus.num) {
                    onum1++;
                }
                break;
            }
            if (onum0 != onum1) {
                return 0;
            }
        }
        else {
            if (num >= currentOpen.openStatus.num && num <= currentOpen.openStatus.comp) {
                onum1++;
            }
            if (onum0 != onum1) {
                return 0;
            }
        }
    }
    if (onum0 == onum1) {
        ret = 1;
    }
    return ret;
}

#ifdef NON_MATCHING
int ccEvent::CheckOpen(signed short*& eot, int grp, int ev, int lv)
{
    int ret;
    int i;
    int onum0;
    int onum1;
    int tag;

    ret = 0;
    onum0 = 0;
    onum1 = 0;
    if (ev >= 0 && lv > 0) {
        onum0++;
        if (CheckCurrentOpen(grp) == 1) {
            onum1++;
        }
    }
    for (;;) {
        tag = *eot++;
        if (!tag) {
            break;
        }
        switch (tag) {
        case 1: {
            ccEvFlagGrp* eos = (ccEvFlagGrp*)eot;
            eot += sizeof(ccEvFlagGrp) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (CheckEventFlag(saveData, eos->grp, 62)) {
                    onum1++;
                }
            }
            break;
        }
        case 2: {
            ccEvFlagLocal* eos = (ccEvFlagLocal*)eot;
            eot += sizeof(ccEvFlagLocal) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (CheckEventFlag(saveData, grp, eos->num)) {
                    onum1++;
                }
            }
            break;
        }
        case 3: {
            ccEvPhase* eos = (ccEvPhase*)eot;
            eot += sizeof(ccEvPhase) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                int phase = eventMng->enablePhase;
                switch (eos->comp) {
                case 0:
                    if (phase == eos->phase) {
                        onum1++;
                    }
                    break;
                case 1:
                    if (phase >= eos->phase) {
                        onum1++;
                    }
                    break;
                case 2:
                    if (phase <= eos->phase) {
                        onum1++;
                    }
                    break;
                }
            }
            break;
        }
        case 4: {
            ccEvGstatus* eos = (ccEvGstatus*)eot;
            eot += sizeof(ccEvGstatus) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (eos->status == GameStatus(game)) {
                    onum1++;
                }
            }
            break;
        }
        case 5: {
            ccEvPointNum* eos = (ccEvPointNum*)eot;
            eot += sizeof(ccEvPointNum) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                for (int i = 0; i < 16; i++) {
                    ccEvPoint* p = &evPoint[i];
                    if (p->evnum == eos->num) {
                        if (p->floor == game->GetFloor() && p->block == game->GetBlock()) {
                            onum1++;
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 6: {
            ccEvScene* eos = (ccEvScene*)eot;
            eot += sizeof(ccEvScene) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (eos->area == game->GetArea() && eos->town == game->GetTown() && eos->field == game->GetField() && eos->dungeon == game->GetDungeon() && eos->floor == game->GetFloor()
                    && eos->block == game->GetBlock()) {
                    onum1++;
                }
            }
            break;
        }
        case 7: {
            ccEvTown* eos = (ccEvTown*)eot;
            eot += sizeof(ccEvTown) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (game->GetArea() == 0 && eos->town == game->GetTown()) {
                    onum1++;
                }
            }
            break;
        }
        case 8: {
            ccEvField* eos = (ccEvField*)eot;
            eot += sizeof(ccEvField) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (game->GetArea() == 1 && eos->town == game->GetTown() && eos->field == game->GetField()) {
                    onum1++;
                }
            }
            break;
        }
        case 9: {
            ccEvDungeon* eos = (ccEvDungeon*)eot;
            eot += sizeof(ccEvDungeon) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (game->GetArea() == 2 && eos->town == game->GetTown() && eos->field == game->GetField() && eos->dungeon == game->GetDungeon()) {
                    onum1++;
                }
            }
            break;
        }
        case 40: {
            ccEvRoom* eos = (ccEvRoom*)eot;
            eot += sizeof(ccEvRoom) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (eos->floor == game->GetFloor() && eos->block == game->GetBlock()) {
                    onum1++;
                }
            }
            break;
        }
        case 10: {
            ccEvOpenStatus* eos = (ccEvOpenStatus*)eot;
            eot += sizeof(ccEvOpenStatus) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                int num = EventStatus(saveData, eos->index);
                switch (eos->comp) {
                case 0:
                    if (num == eos->num) {
                        onum1++;
                    }
                    break;
                case 1:
                    if (num >= eos->num) {
                        onum1++;
                    }
                    break;
                case 2:
                    if (num <= eos->num) {
                        onum1++;
                    }
                    break;
                }
            }
            break;
        }
        case 11: {
            ccEvOpenStatus* eos = (ccEvOpenStatus*)eot;
            eot += sizeof(ccEvOpenStatus) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                int num = EventStatus(saveData, eos->index);
                if (num >= eos->num && num <= eos->comp) {
                    onum1++;
                }
            }
            break;
        }
        case 12: {
            ccEvAreaCode* eos = (ccEvAreaCode*)eot;
            eot += sizeof(ccEvAreaCode) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                EVENTAREA_INFO* info = worldman->GetEventAreaInfo(eos->code);
                WORDPARAM* a = worldman->GetWordParamFromEvCode(eos->code, 0);
                WORDPARAM* b = worldman->GetWordParamFromEvCode(eos->code, 1);
                WORDPARAM* c = worldman->GetWordParamFromEvCode(eos->code, 2);
                if (areaCodeSet[0] >= 0 && areaCodeSet[1] >= 0 && areaCodeSet[2] >= 0) {
                    if (info->server == game->GetServer()) {
                        if (areaCodeSet[0] == a->ID && areaCodeSet[1] == b->ID && areaCodeSet[2] == c->ID) {
                            if (!eos->except) {
                                onum1++;
                            }
                        }
                        else if (eos->except == 1) {
                            onum1++;
                        }
                    }
                    else if (eos->except == 1) {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 13: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (operateSet == 9 && ccCheckTarget(operateTarget)) {
                    ccCharBaseParam* bp = operateTarget->GetBaseParam();
                    if ((bp->type & (1 << eos->type)) && bp->id == eos->code) {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 14: {
            ccEvOperate* eos = (ccEvOperate*)eot;
            eot += sizeof(ccEvOperate) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                int except = eos->except;
                if (!except) {
                    if (eos->num == -1) {
                        if (!(operate & (1 << operateSet))) {
                            onum1++;
                        }
                    }
                    else if (eos->num == operateSet) {
                        onum1++;
                    }
                }
                else if (except == 1) {
                    if (eos->num == -1) {
                        if (operate & (1 << operateSet)) {
                            onum1++;
                        }
                    }
                    else if (operateSet != -1 && eos->num != operateSet) {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 15: {
            ccEvMarker* eos = (ccEvMarker*)eot;
            eot += sizeof(ccEvMarker) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                sceVu0FVECTOR pos;
                sceVu0FVECTOR posP;
                sceVu0FVECTOR posPl;
                switch (game->GetArea()) {
                case 0: {
                    ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[eos->marker]);
                    sceVu0CopyVector(pos, dmy->pos);
                    break;
                }
                case 1:
                case 2:
                    for (int i = 0; i < 16; i++) {
                        ccEvPos* ep = &evPos[i];
                        if (ep->posnum == eos->marker) {
                            sceVu0CopyVector(pos, ep->pos);
                            break;
                        }
                    }
                    break;
                }
                ccTransPosW2P(posP, pos);
                sceVu0CopyVector(posPl, plw.pw->posP);
                float dist = ccGetDist(posP, posPl);
                float bounds = 10.0f * eos->bounds;
                switch (eos->comp) {
                case 0:
                    if (bounds == dist) {
                        onum1++;
                    }
                    break;
                case 2:
                    if (!(bounds < dist)) {
                        onum1++;
                    }
                    break;
                case 1:
                    if (bounds <= dist) {
                        onum1++;
                    }
                    break;
                }
            }
            break;
        }
        case 16: {
            ccEvSelect* eos = (ccEvSelect*)eot;
            eot += sizeof(ccEvSelect) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (msgNum == eos->num && msgSelect == eos->select) {
                    onum1++;
                }
            }
            break;
        }
        case 17: {
            ccEvBbs* eos = (ccEvBbs*)eot;
            eot += sizeof(ccEvBbs) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (BbsFlag(eos->thread, eos->msg) == 3) {
                    onum1++;
                }
            }
            break;
        }
        case 18: {
            ccEvMail* eos = (ccEvMail*)eot;
            eot += sizeof(ccEvMail) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                int msg = saveData->GetMailStatus(eos->msg);
                if (msg == 4 || msg == 5 || msg == 6) {
                    onum1++;
                }
            }
            break;
        }
        case 19: {
            ccEvMail* eos = (ccEvMail*)eot;
            eot += sizeof(ccEvMail) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (saveData->GetMailStatus(eos->msg) == 4) {
                    onum1++;
                }
            }
            break;
        }
        case 20: {
            ccEvMail* eos = (ccEvMail*)eot;
            eot += sizeof(ccEvMail) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (saveData->GetMailStatus(eos->msg) == 5) {
                    onum1++;
                }
            }
            break;
        }
        case 21: {
            ccEvMail* eos = (ccEvMail*)eot;
            eot += sizeof(ccEvMail) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (saveData->GetMailStatus(eos->msg) == 6) {
                    onum1++;
                }
            }
            break;
        }
        case 22: {
            ccEvNews* eos = (ccEvNews*)eot;
            eot += sizeof(ccEvNews) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (NewsState(saveData, eos->news) == 3) {
                    onum1++;
                }
            }
            break;
        }
        case 23: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (eos->code == -1) {
                    if (PartyNumOf(&ccPartyManager) >= 2) {
                        onum1++;
                    }
                }
                else if (ccPartyManager.CheckMemberID(eos->code) != -1) {
                    onum1++;
                }
            }
            break;
        }
        case 24: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (eos->code == -1) {
                    if (PartyNumOf(&ccPartyManager) < 2) {
                        onum1++;
                    }
                }
                else if (ccPartyManager.CheckMemberID(eos->code) == -1) {
                    onum1++;
                }
            }
            break;
        }
        case 25: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (PartyNumOf(&ccPartyManager) == 2 && ccPartyManager.CheckMemberID(eos->code) != -1) {
                    onum1++;
                }
            }
            break;
        }
        case 26: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                for (int i = 1; i < 3; i++) {
                    int id = ccPartyManager.memberID[i];
                    if (id != -1 && id != eos->code) {
                        onum1++;
                        break;
                    }
                }
            }
            break;
        }
        case 27: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (CheckPartyMemberCall(saveData, eos->code)) {
                    onum1++;
                }
            }
            break;
        }
        case 28: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                ccEntryObj* lobj = 0;
                int num = 0;
                int type = eos->type;
                switch (type) {
                case 2:
                    for (int i = 0; i < 5; i++) {
                        if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                            onum1++;
                            break;
                        }
                    }
                    break;
                case 6:
                case 5:
                    lobj = g_entCtrl->enHead;
                    num = g_entCtrl->enNum;
                    break;
                case 20:
                    lobj = g_entCtrl->gimHead;
                    num = g_entCtrl->gimNum;
                    break;
                case 7:
                    if (bossEntry == eos->code) {
                        ccTscb* tscb = bossTscb;
                        if (tscb && GetParam(tscb, 0) == 0) {
                            onum1++;
                        }
                    }
                    break;
                }
                if (type != 2 && type != 7) {
                    int en = 0;
                    if (num) {
                        for (int i = 0; i < num; i++) {
                            ccCharBaseParam* bp = lobj->GetBaseParam();
                            if ((bp->type & (1 << type)) && bp->id == eos->code) {
                                en++;
                                break;
                            }
                            lobj = lobj->next;
                        }
                    }
                    if (en) {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 29: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                ccEntryObj* lobj = 0;
                int num = 0;
                int type = eos->type;
                switch (type) {
                case 6:
                case 5:
                    lobj = g_entCtrl->enHead;
                    num = g_entCtrl->enNum;
                    break;
                case 20:
                    lobj = g_entCtrl->gimHead;
                    num = g_entCtrl->gimNum;
                    break;
                case 7:
                    if (bossEntry == eos->code) {
                        ccTscb* tscb = bossTscb;
                        if (tscb && GetParam(tscb, 0) != 0) {
                            onum1++;
                        }
                    }
                    break;
                }
                if (type != 7) {
                    int en = 0;
                    if (num) {
                        for (int i = 0; i < num; i++) {
                            ccCharBaseParam* bp = lobj->GetBaseParam();
                            if ((bp->type & (1 << type)) && bp->id == eos->code) {
                                en++;
                                break;
                            }
                            lobj = lobj->next;
                        }
                    }
                    if (!en) {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 30: {
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                int ret = 0;
                if (ccCheckActiveObject() == 0) {
                    ret++;
                }
                if (!ret) {
                    ccEntryObj* lobj = g_entCtrl->gimHead;
                    for (int i = 0; i < g_entCtrl->gimNum; i++) {
                        if (lobj->objFlag && (lobj->base->type & 0x100000) && lobj->cmndFlag != 1) {
                            ret++;
                            break;
                        }
                        lobj = lobj->next;
                    }
                }
                if (!ret) {
                    onum1++;
                }
            }
            break;
        }
        case 31: {
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (!g_entCtrl->enNum && !g_entCtrl->mcNum) {
                    onum1++;
                }
            }
            break;
        }
        case 32: {
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (ccMenu->CheckMenuType() == -1) {
                    onum1++;
                }
            }
            break;
        }
        case 33: {
            ccEvItem* eos = (ccEvItem*)eot;
            eot += sizeof(ccEvItem) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                ccItemList* il;
                int ret = 0;
                int num = eos->num;
                if (!num && (eos->comp == 2 || eos->comp == 0)) {
                    il = ItemListOf(saveData, eos->code);
                    for (int i = 0; i < 40; i++, il++) {
                        if (il->category == eos->category && il->id == eos->id) {
                            ret++;
                            break;
                        }
                    }
                    if (!eos->code && !ret) {
                        char* imp = saveData->impItemList;
                        if (eos->category == 15 && imp[eos->id] > 0) {
                            break;
                        }
                    }
                    if (!ret) {
                        onum1++;
                    }
                }
                else {
                    il = ItemListOf(saveData, eos->code);
                    for (int i = 0; i < 40; i++, il++) {
                        if (il->category == eos->category && il->id == eos->id) {
                            switch (eos->comp) {
                            case 0:
                                if (il->num == num) {
                                    ret++;
                                }
                                break;
                            case 1:
                                if (il->num >= num) {
                                    ret++;
                                }
                                break;
                            case 2:
                                if (il->num <= num) {
                                    ret++;
                                }
                                break;
                            }
                            break;
                        }
                    }
                    if (!eos->code && !ret) {
                        char* imp = saveData->impItemList;
                        if (eos->category == 15) {
                            imp += eos->id;
                            if (*imp > 0) {
                                switch (eos->comp) {
                                case 0:
                                    if (*imp == num) {
                                        ret++;
                                    }
                                    break;
                                case 1:
                                    if (*imp >= num) {
                                        ret++;
                                    }
                                    break;
                                case 2:
                                    if (*imp <= num) {
                                        ret++;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    if (ret) {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 34: {
            ccEvOpenFriendship* eos = (ccEvOpenFriendship*)eot;
            eot += sizeof(ccEvOpenFriendship) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                int num = FriendshipOf(saveData, eos->code);
                switch (eos->comp) {
                case 0:
                    if (num == eos->num) {
                        onum1++;
                    }
                    break;
                case 1:
                    if (num >= eos->num) {
                        onum1++;
                    }
                    break;
                case 2:
                    if (num <= eos->num) {
                        onum1++;
                    }
                    break;
                }
            }
            break;
        }
        case 35: {
            ccEvInput* eos = (ccEvInput*)eot;
            eot += sizeof(ccEvInput) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (ccSys->pad[0].push & eos->pad) {
                    onum1++;
                }
            }
            break;
        }
        case 36: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                ccChar* ch = GetEnemy(eos->code);
                if (ch) {
                    ccEnemyParam* ep = (ccEnemyParam*)ch->personality;
                    if (ep->PPcount) {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 37: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (CheckPartyMemberFlag(saveData, eos->code)) {
                    onum1++;
                }
            }
            break;
        }
        case 38: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (CheckPartyMemberSave(saveData, eos->code)) {
                    onum1++;
                }
            }
            break;
        }
        case 39: {
            ccEvNumComp* eos = (ccEvNumComp*)eot;
            eot += sizeof(ccEvNumComp) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                switch (eos->comp) {
                case 0:
                    if (volumeNum == eos->num) {
                        onum1++;
                    }
                    break;
                case 1:
                    if (volumeNum >= eos->num) {
                        onum1++;
                    }
                    break;
                case 2:
                    if (volumeNum <= eos->num) {
                        onum1++;
                    }
                    break;
                }
            }
            break;
        }
        }
    }
    if (onum0 == onum1) {
        ret = 1;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/evmng", CheckOpen__7ccEventFRPsiii);
#endif

#ifdef NON_MATCHING
int ccEvent::Execute(signed short*& eot, int grp, int ev, int lv)
{
    int i;
    int ret;
    int fset;
    int tag;

    status = 1;
    fset = 0;
    if (lv > 0) {
        fset = 1;
    }
    for (;;) {
        tag = *eot++;
        if (!tag) {
            break;
        }
        switch (tag) {
        case 0x1: {
            ccEvFlagGrp* eos = (ccEvFlagGrp*)eot;
            eot += sizeof(ccEvFlagGrp) / sizeof(signed short);
            if (lv >= 1) {
                int ig = eos->grp;
                if (ig < 0) {
                    ig = grp;
                }
                saveData->eventFlag[ig] |= 0x8000000000000000L;
                if (eos->grp == -2) {
                    saveData->eventFlag[ig] |= 0x4000000000000000L;
                }
            }
            break;
        }
        case 0x2: {
            ccEvFlagLocal* eos = (ccEvFlagLocal*)eot;
            eot += sizeof(ccEvFlagLocal) / sizeof(signed short);
            if (lv >= 1) {
                if (eos->num >= 30) {
                    asm {
                        sw zero, 0(zero)
                        nop
                    }
                }
                else if (eos->num >= 0) {
                    saveData->eventFlag[grp] |= 1L << eos->num;
                }
                else {
                    for (i = 0; i < ev; i++) {
                        saveData->eventFlag[grp] |= 1L << i;
                    }
                }
            }
            break;
        }
        case 0x3: {
            ccEvFlagLocal* eos = (ccEvFlagLocal*)eot;
            eot += sizeof(ccEvFlagLocal) / sizeof(signed short);
            if (lv >= 1) {
                saveData->eventFlag[grp] &= ~(1L << eos->num);
            }
            break;
        }
        case 0x4: {
            if (lv >= 1) {
                fset = 0;
            }
            break;
        }
        case 0x5: {
            ccEvWait* eos = (ccEvWait*)eot;
            eot += sizeof(ccEvWait) / sizeof(signed short);
            if (lv >= 2) {
                i = 0;
                while (eos->count >= i++) {
                    ccBreathThread(1);
                }
            }
            break;
        }
        case 0x6: {
            ccEvMessage* eos = (ccEvMessage*)eot;
            eot += sizeof(ccEvMessage) / sizeof(signed short);
            if (lv >= 2) {
                ccEvMsgData** table;
                ccEvMsgData* sm;
                if (saveData->parodyFlag) {
                    table = evMsgTblp[grp / 50];
                }
                else {
                    table = evMsgTbl[grp / 50];
                }
                sm = &table[grp % 50][eos->msg];
                ccMsgData m;
                int dmt;
                int dmr;
                ccLayer* msgLayer;
                if (sm) {
                    m.emode = sm->emode;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate(sm->str, 0);
                    m.str[2] = ccKanjiStrSeparate(sm->str, 1);
                    m.str[3] = ccKanjiStrSeparate(sm->str, 2);
                }
                else {
                    m.emode = 0;
                    m.str[0] = 0;
                    m.str[1] = 0;
                    m.str[2] = 0;
                    m.str[3] = 0;
                }
                if (eventMng->enablePhase >= 4) {
                    i = GameStatus(game);
                    if (i == 2 || i == 3) {
                        for (;;) {
                            dmt = dtMenu->CheckMenuType();
                            dmr = dtMenu->openReqNum;
                            if (dmr < 0 && (dmt == -1 || dmt == 7)) {
                                break;
                            }
                            ccBreathThread(1);
                        }
                        if (dtMenu->menu == -1) {
                            dtMenu->openReqNum = 7;
                        }
                        ccMsg->Change(&m, MessageNameOf(sm), grp, eos->msg);
                        ccBreathThread(5);
                        while (!ccMsg->Check(0)) {
                            ccBreathThread(1);
                        }
                        if ((unsigned char)m.emode == 0) {
                            SetExternFlag(dtMenu, 1);
                            ccBreathThread(10);
                        }
                    }
                    else {
                        while (ccMenu->CheckMenuType() != -1 && ccMenu->CheckMenuType() != 62) {
                            ccBreathThread(1);
                        }
                        ccMsg->Change(&m, MessageNameOf(sm), grp, eos->msg);
                        ccBreathThread(5);
                        while (!(ret = ccMsg->Check(0))) {
                            ccBreathThread(1);
                        }
                        if ((unsigned char)m.emode == 3) {
                            msgNum = eos->msg;
                            msgSelect = ret;
                            ccBreathThread(10);
                        }
                        else if ((unsigned char)m.emode == 0) {
                            ccBreathThread(10);
                        }
                    }
                    ccBreathThread(1);
                }
                else {
                    if (sm) {
                        msgLayer = new ccLayer(242, 0);
                        SetFrameOf(msgLayer, 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
                        ccInitMenuWindow(msgLayer);
                        ccMsg = new ccMessage;
                        ccMsg->layer = msgLayer;
                    }
                    ccMsg->Change(&m, MessageNameOf(sm), grp, eos->msg);
                    for (i = 0; i < 10; i++) {
                        ccBreathThread(1);
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    while (!(ret = ccMsg->Check(0))) {
                        ccBreathThread(1);
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    if ((unsigned char)m.emode == 3) {
                        msgNum = eos->msg;
                        msgSelect = ret;
                    }
                    for (i = 0; i < 15; i++) {
                        ccBreathThread(1);
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    ccBreathThread(2);
                    if (sm) {
                        delete ccMsg;
                        delete menuWin;
                        delete msgLayer;
                    }
                }
            }
            break;
        }
        case 0x7: {
            if (lv >= 2) {
                msgNum = 0;
                msgSelect = 0;
            }
            break;
        }
        case 0x8: {
            ccEvMessage* eos = (ccEvMessage*)eot;
            eot += sizeof(ccEvMessage) / sizeof(signed short);
            if (lv >= 2) {
                ccEvMsgData** table;
                ccEvMsgData* sm;
                if (saveData->parodyFlag) {
                    table = evMsgTblp[grp / 50];
                }
                else {
                    table = evMsgTbl[grp / 50];
                }
                sm = &table[grp % 50][eos->msg];
                ccLayer* msgLayer;
                char* m0 = ccKanjiStrSeparate(sm->str, 0);
                if (!*m0) {
                    m0 = 0;
                }
                char* m1 = ccKanjiStrSeparate(sm->str, 1);
                if (!*m1) {
                    m1 = 0;
                }
                char* m2 = ccKanjiStrSeparate(sm->str, 2);
                if (!*m2) {
                    m2 = 0;
                }
                if (eventMng->enablePhase >= 4) {
                    i = GameStatus(game);
                    if (i == 2 || i == 3) {
                        while (dtMenu->CheckMenuType() != -1 && dtMenu->CheckMenuType() != 7) {
                            ccBreathThread(1);
                        }
                        if (dtMenu->menu == -1) {
                            dtMenu->openReqNum = 7;
                        }
                        ccMsg->ChangeInfo(m0, m1, m2, 0, grp, eos->msg);
                        ccBreathThread(5);
                        while (!ccMsg->Check(0)) {
                            ccBreathThread(1);
                        }
                        if ((unsigned char)sm->emode == 0) {
                            ccMsg->Close();
                            SetExternFlag(dtMenu, 1);
                        }
                    }
                    else {
                        while (ccMenu->CheckMenuType() != -1) {
                            ccBreathThread(1);
                        }
                        ccMsg->ChangeInfo(m0, m1, m2, 0, grp, eos->msg);
                        ccBreathThread(5);
                        while (!ccMsg->Check(0)) {
                            ccBreathThread(1);
                        }
                        ccMsg->Close();
                    }
                    ccBreathThread(10);
                }
                else {
                    if (sm) {
                        msgLayer = new ccLayer(242, 0);
                        SetFrameOf(msgLayer, 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
                        ccInitMenuWindow(msgLayer);
                        ccMsg = new ccMessage;
                        ccMsg->layer = msgLayer;
                    }
                    ccMsg->ChangeInfo(m0, m1, m2, 0, grp, eos->msg);
                    for (i = 0; i < 10; i++) {
                        ccBreathThread(1);
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    while (!ccMsg->Check(0)) {
                        ccBreathThread(1);
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    if (sm) {
                        for (i = 0; i < 8; i++) {
                            ccBreathThread(1);
                            ccLayer::active = msgLayer;
                            ccMsg->Disp();
                            menuWin->Trans();
                        }
                        ccBreathThread(2);
                        delete ccMsg;
                        delete menuWin;
                        delete msgLayer;
                    }
                    else {
                        ccBreathThread(1);
                    }
                }
            }
            break;
        }
        case 0x9: {
            ccEvMessage* eos = (ccEvMessage*)eot;
            eot += sizeof(ccEvMessage) / sizeof(signed short);
            if (lv >= 2) {
                ccEvMsgData** table;
                ccEvMsgData* sm;
                if (saveData->parodyFlag) {
                    table = evMsgTblp[grp / 50];
                }
                else {
                    table = evMsgTbl[grp / 50];
                }
                sm = &table[grp % 50][eos->msg];
                ccLayer* msgLayer;
                char* m0 = ccKanjiStrSeparate(sm->str, 0);
                if (!*m0) {
                    m0 = 0;
                }
                char* m1 = ccKanjiStrSeparate(sm->str, 1);
                if (!*m1) {
                    m1 = 0;
                }
                char* m2 = ccKanjiStrSeparate(sm->str, 2);
                if (!*m2) {
                    m2 = 0;
                }
                if (eventMng->enablePhase >= 4) {
                    i = GameStatus(game);
                    if (i == 2 || i == 3) {
                        while (dtMenu->CheckMenuType() != -1 && dtMenu->CheckMenuType() != 7) {
                            ccBreathThread(1);
                        }
                        if (dtMenu->menu == -1) {
                            dtMenu->openReqNum = 7;
                        }
                        ccMessage* msg = ccMsg;
                        msg->ChangeInfo(m0, m1, m2, 0, grp, eos->msg);
                        msg->windowStatus = 0;
                        msg->windowAlpha = 0;
                        ccBreathThread(10);
                        while (!ccMsg->Check(0)) {
                            ccBreathThread(1);
                        }
                        if ((unsigned char)sm->emode == 0) {
                            ccMsg->Close();
                            SetExternFlag(dtMenu, 1);
                        }
                    }
                    else {
                        while (ccMenu->CheckMenuType() != -1) {
                            ccBreathThread(1);
                        }
                        ccMessage* msg = ccMsg;
                        msg->ChangeInfo(m0, m1, m2, 0, grp, eos->msg);
                        msg->windowStatus = 0;
                        msg->windowAlpha = 0;
                        ccBreathThread(10);
                        while (!ccMsg->Check(0)) {
                            ccBreathThread(1);
                        }
                        ccMsg->Close();
                    }
                    ccBreathThread(10);
                }
                else {
                    if (sm) {
                        msgLayer = new ccLayer(242, 0);
                        SetFrameOf(msgLayer, 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
                        ccInitMenuWindow(msgLayer);
                        ccMsg = new ccMessage;
                        ccMsg->layer = msgLayer;
                    }
                    ccMessage* msg = ccMsg;
                    msg->ChangeInfo(m0, m1, m2, 0, grp, eos->msg);
                    msg->windowStatus = 0;
                    msg->windowAlpha = 0;
                    for (i = 0; i < 10; i++) {
                        ccBreathThread(1);
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    while (!ccMsg->Check(0)) {
                        ccBreathThread(1);
                        ccLayer::active = msgLayer;
                        ccMsg->Disp();
                        menuWin->Trans();
                    }
                    if (sm) {
                        for (i = 0; i < 8; i++) {
                            ccBreathThread(1);
                            ccLayer::active = msgLayer;
                            ccMsg->Disp();
                            menuWin->Trans();
                        }
                        ccBreathThread(2);
                        delete ccMsg;
                        delete menuWin;
                        delete msgLayer;
                    }
                    else {
                        ccBreathThread(1);
                    }
                }
            }
            break;
        }
        case 0xa: {
            ccEvStream* eos = (ccEvStream*)eot;
            eot += sizeof(ccEvStream) / sizeof(signed short);
            if (lv >= 2) {
                if (GameStatus(game) == 5) {
                    if (game->GetArea() == game->areaPrev) {
                        switch (game->GetArea()) {
                        case 0:
                            ccSetFileListTownDel();
                            break;
                        case 1:
                            fieldSel();
                            ccSetFileListFieldDel();
                            break;
                        case 2:
                            dungeonSel();
                            ccSetFileListDungeonDel();
                            break;
                        }
                        ccFileExistCheck(0);
                    }
                }
                ccEventStream(eos->num, 1);
                if (GameStatus(game) == 5) {
                    if (game->GetArea() == game->areaPrev) {
                        switch (game->GetArea()) {
                        case 0:
                            ccSetFileListTown();
                            break;
                        case 1:
                            fieldSel();
                            ccSetFileListField();
                            break;
                        case 2:
                            dungeonSel();
                            ccSetFileListDungeon();
                            break;
                        }
                        ccFileExistCheck(0);
                    }
                }
            }
            break;
        }
        case 0xb: {
            ccEvEntry* eos = (ccEvEntry*)eot;
            eot += sizeof(ccEvEntry) / sizeof(signed short);
            if (lv >= 2) {
                if (AddEntry(eos) == -1) {
                    asm {
                        sw zero, 0(zero)
                        nop
                    }
                }
            }
            break;
        }
        case 0xc: {
            ccEvEntryMc* eos = (ccEvEntryMc*)eot;
            eot += sizeof(ccEvEntryMc) / sizeof(signed short);
            if (lv >= 2) {
                if (AddEntryMc(eos) == -1) {
                    asm {
                        sw zero, 0(zero)
                        nop
                    }
                }
            }
            break;
        }
        case 0xd: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->type == 2) {
                    for (int i = 0; i < 3; i++) {
                        if (eos->code == ccPartyManager.memberID[i]) {
                            ccPartyManager.DelMember(i);
                            break;
                        }
                    }
                    for (int i = 0; i < 5; i++) {
                        if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                            ccSpcManager.DelSpc(i);
                        }
                    }
                }
                else if (eos->type == 6 || eos->type == 5) {
                    ccEntryObj* ch = GetEnemy(eos->code);
                    if (ch) {
                        g_entCtrl->deleteEnemy(ch);
                    }
                }
                else if (eos->type == -1) {
                    g_entCtrl->deleteAllObject();
                }
            }
            break;
        }
        case 0xe: {
            ccEvOperate* eos = (ccEvOperate*)eot;
            eot += sizeof(ccEvOperate) / sizeof(signed short);
            if (lv >= 2) {
                AddOperate(eos->num, eos->except, 0);
            }
            break;
        }
        case 0xf: {
            ccEvOperate* eos = (ccEvOperate*)eot;
            eot += sizeof(ccEvOperate) / sizeof(signed short);
            if (lv >= 2) {
                DelOperate(eos->num, eos->except, 0);
            }
            break;
        }
        case 0xa5: {
            ccEvOperate* eos = (ccEvOperate*)eot;
            eot += sizeof(ccEvOperate) / sizeof(signed short);
            if (lv >= 2) {
                AddOperate(eos->num, eos->except, 1);
            }
            break;
        }
        case 0xa6: {
            ccEvOperate* eos = (ccEvOperate*)eot;
            eot += sizeof(ccEvOperate) / sizeof(signed short);
            if (lv >= 2) {
                DelOperate(eos->num, eos->except, 1);
            }
            break;
        }
        case 0x10: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv >= 2) {
                AddTarget(eos);
            }
            break;
        }
        case 0x11: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv >= 2) {
                DelTarget(eos);
            }
            break;
        }
        case 0x12: {
            if (lv >= 2) {
                MenuBan();
            }
            break;
        }
        case 0x13: {
            if (lv >= 2) {
                MenuClr();
            }
            break;
        }
        case 0x14: {
            ccEvAreaCode* eos = (ccEvAreaCode*)eot;
            eot += sizeof(ccEvAreaCode) / sizeof(signed short);
            if (lv >= 2) {
                AddAreaCode(eos);
            }
            break;
        }
        case 0x15: {
            ccEvAreaCode* eos = (ccEvAreaCode*)eot;
            eot += sizeof(ccEvAreaCode) / sizeof(signed short);
            if (lv >= 2) {
                DelAreaCode(eos);
            }
            break;
        }
        case 0x66: {
            ccEvDtList* eos = (ccEvDtList*)eot;
            eot += sizeof(ccEvDtList) / sizeof(signed short);
            if (lv >= 1) {
                if (!WallOn(saveData, eos->num)) {
                    saveData->dtWallpaperList[eos->num / 32] |= 1 << (eos->num % 32);
                }
            }
            break;
        }
        case 0x67: {
            ccEvDtList* eos = (ccEvDtList*)eot;
            eot += sizeof(ccEvDtList) / sizeof(signed short);
            if (lv >= 1) {
                if (!BgmOn(saveData, eos->num)) {
                    saveData->dtBgmList[eos->num / 32] |= 1 << (eos->num % 32);
                }
            }
            break;
        }
        case 0x68: {
            ccEvBbs* eos = (ccEvBbs*)eot;
            eot += sizeof(ccEvBbs) / sizeof(signed short);
            if (lv >= 2) {
                if (!BbsFlag(eos->thread, eos->msg)) {
                    SetBbsFlag(eos->thread, eos->msg, 1);
                }
            }
            else if (lv > 0) {
                SetBbsFlag(eos->thread, eos->msg, 3);
            }
            break;
        }
        case 0x69: {
            ccEvBbs* eos = (ccEvBbs*)eot;
            eot += sizeof(ccEvBbs) / sizeof(signed short);
            if (lv >= 1) {
                SetBbsFlag(eos->thread, eos->msg, 0);
            }
            break;
        }
        case 0x6a: {
            ccEvBbs* eos = (ccEvBbs*)eot;
            eot += sizeof(ccEvBbs) / sizeof(signed short);
            if (lv >= 2) {
                if (!BbsFlag(eos->thread, eos->msg)) {
                    SetBbsFlag(eos->thread, eos->msg, 7);
                }
            }
            else if (lv > 0) {
                SetBbsFlag(eos->thread, eos->msg, 3);
            }
            break;
        }
        case 0x6b: {
            ccEvMail* eos = (ccEvMail*)eot;
            eot += sizeof(ccEvMail) / sizeof(signed short);
            if (lv >= 2) {
                if (!saveData->GetMailStatus(eos->msg)) {
                    saveData->NewMail(eos->msg);
                }
            }
            else if (lv > 0) {
                saveData->ReadNewMail(eos->msg);
            }
            break;
        }
        case 0x6c: {
            ccEvMail* eos = (ccEvMail*)eot;
            eot += sizeof(ccEvMail) / sizeof(signed short);
            if (lv >= 2) {
                if (!saveData->GetMailStatus(eos->msg)) {
                    if ((grp / 50) / 2 >= saveData->clearFlag) {
                        saveData->NewMail(eos->msg);
                    }
                }
            }
            else if (lv > 0) {
                if ((grp / 50) / 2 >= saveData->clearFlag) {
                    saveData->ReadNewMail(eos->msg);
                }
            }
            break;
        }
        case 0x6d: {
            ccEvMailMemSave* eos = (ccEvMailMemSave*)eot;
            eot += sizeof(ccEvMailMemSave) / sizeof(signed short);
            if (lv >= 2) {
                if (!saveData->GetMailStatus(eos->msg) && (CheckPartyMemberSave(saveData, eos->code))) {
                    saveData->NewMail(eos->msg);
                }
            }
            else if (lv > 0 && (CheckPartyMemberSave(saveData, eos->code))) {
                saveData->ReadNewMail(eos->msg);
            }
            break;
        }
        case 0x6e: {
            ccEvMail* eos = (ccEvMail*)eot;
            eot += sizeof(ccEvMail) / sizeof(signed short);
            if (lv >= 1) {
                saveData->SetMailStatus(eos->msg, 0);
            }
            break;
        }
        case 0x6f: {
            ccEvNews* eos = (ccEvNews*)eot;
            eot += sizeof(ccEvNews) / sizeof(signed short);
            if (lv >= 1) {
                if (!NewsState(saveData, eos->news)) {
                    SetNewsState(saveData, eos->news, 1);
                }
            }
            break;
        }
        case 0x70: {
            ccEvNews* eos = (ccEvNews*)eot;
            eot += sizeof(ccEvNews) / sizeof(signed short);
            if (lv >= 1) {
                SetNewsState(saveData, eos->news, 0);
            }
            break;
        }
        case 0x16: {
            ccEvCamSetVpPos* eos = (ccEvCamSetVpPos*)eot;
            eot += sizeof(ccEvCamSetVpPos) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                cam.vpTarget[0] = 10.0f * eos->p0;
                cam.vpTarget[1] = 10.0f * eos->p1;
                cam.vpTarget[2] = 10.0f * eos->p2;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x17: {
            ccEvCamSetVpChar* eos = (ccEvCamSetVpChar*)eot;
            eot += sizeof(ccEvCamSetVpChar) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                int t = 1 << eos->type;
                ccChar* ch;
                if (t & 4) {
                    ch = GetSpc(eos->code);
                }
                else if (t & 0x18) {
                    ch = GetNpc(eos->code);
                }
                else if (t & 0x60) {
                    ch = GetEnemy(eos->code);
                }
                else {
                    ch = ccCheckTargetTypeId(t, eos->code);
                }
                if (!ch) {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0CopyVector(cam.vpTarget, ch->pos);
                cam.vpTarget[2] += 10.0f * eos->height;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x18: {
            ccEvCamSetVpChar* eos = (ccEvCamSetVpChar*)eot;
            eot += sizeof(ccEvCamSetVpChar) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 1;
                cam.vpRate = 0.0f;
                cam.charType = eos->type;
                cam.charID = eos->code;
                cam.height = 10.0f * eos->height;
                int t = 1 << eos->type;
                ccChar* ch;
                if (t & 4) {
                    ch = GetSpc(eos->code);
                }
                else if (t & 0x18) {
                    ch = GetNpc(eos->code);
                }
                else if (t & 0x60) {
                    ch = GetEnemy(eos->code);
                }
                else {
                    ch = ccCheckTargetTypeId(t, eos->code);
                }
                if (!ch) {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0CopyVector(cam.vpTarget, ch->pos);
                cam.vpTarget[2] += 10.0f * eos->height;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x19: {
            ccEvCamSetVpMarker* eos = (ccEvCamSetVpMarker*)eot;
            eot += sizeof(ccEvCamSetVpMarker) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                switch (game->GetArea()) {
                case 0: {
                    ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[eos->marker]);
                    sceVu0CopyVector(cam.vpTarget, dmy->pos);
                    break;
                }
                case 2:
                case 1:
                    for (int i = 0; i < 16; i++) {
                        if (evPos[i].posnum == eos->marker) {
                            sceVu0CopyVector(cam.vpTarget, evPos[i].pos);
                            break;
                        }
                    }
                    break;
                }
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x1a: {
            ccEvCamSetVpPos* eos = (ccEvCamSetVpPos*)eot;
            eot += sizeof(ccEvCamSetVpPos) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                sceVu0FVECTOR pos;
                pos[0] = 10.0f * eos->p0;
                pos[1] = 10.0f * eos->p1;
                pos[2] = 10.0f * eos->p2;
                sceVu0SubVector(pos, pos, cam.vpTarget);
                pos[0] /= 2.0f;
                pos[1] /= 2.0f;
                pos[2] /= 2.0f;
                sceVu0AddVector(cam.vpTarget, cam.vpTarget, pos);
                cam.vpTarget[3] = 1.0f;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x1b: {
            ccEvCamSetVpChar* eos = (ccEvCamSetVpChar*)eot;
            eot += sizeof(ccEvCamSetVpChar) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                int t = 1 << eos->type;
                ccChar* ch;
                if (t & 4) {
                    ch = GetSpc(eos->code);
                }
                else if (t & 0x18) {
                    ch = GetNpc(eos->code);
                }
                else if (t & 0x60) {
                    ch = GetEnemy(eos->code);
                }
                else {
                    ch = ccCheckTargetTypeId(t, eos->code);
                }
                if (!ch) {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0FVECTOR pos;
                sceVu0CopyVector(pos, ch->pos);
                pos[2] += 10.0f * eos->height;
                sceVu0SubVector(pos, pos, cam.vpTarget);
                pos[0] /= 2.0f;
                pos[1] /= 2.0f;
                pos[2] /= 2.0f;
                sceVu0AddVector(cam.vpTarget, cam.vpTarget, pos);
                cam.vpTarget[3] = 1.0f;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x1c: {
            ccEvCamSetVpMarker* eos = (ccEvCamSetVpMarker*)eot;
            eot += sizeof(ccEvCamSetVpMarker) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 0;
                cam.vpRate = 0.0f;
                sceVu0FVECTOR pos;
                switch (game->GetArea()) {
                case 0: {
                    ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[eos->marker]);
                    sceVu0CopyVector(pos, dmy->pos);
                    break;
                }
                case 2:
                case 1:
                    for (int i = 0; i < 16; i++) {
                        if (evPos[i].posnum == eos->marker) {
                            sceVu0CopyVector(pos, evPos[i].pos);
                            break;
                        }
                    }
                    break;
                }
                sceVu0SubVector(pos, pos, cam.vpTarget);
                pos[0] /= 2.0f;
                pos[1] /= 2.0f;
                pos[2] /= 2.0f;
                sceVu0AddVector(cam.vpTarget, cam.vpTarget, pos);
                cam.vpTarget[3] = 1.0f;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x1d: {
            ccEvCamChgVpPos* eos = (ccEvCamChgVpPos*)eot;
            eot += sizeof(ccEvCamChgVpPos) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 0;
                cam.vpRate = eos->rate;
                cam.vpTarget[0] = 10.0f * eos->p0;
                cam.vpTarget[1] = 10.0f * eos->p1;
                cam.vpTarget[2] = 10.0f * eos->p2;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x1e: {
            ccEvCamChgVpChar* eos = (ccEvCamChgVpChar*)eot;
            eot += sizeof(ccEvCamChgVpChar) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 0;
                cam.vpRate = eos->rate;
                int t = 1 << eos->type;
                ccChar* ch;
                if (t & 4) {
                    ch = GetSpc(eos->code);
                }
                else if (t & 0x18) {
                    ch = GetNpc(eos->code);
                }
                else if (t & 0x60) {
                    ch = GetEnemy(eos->code);
                }
                else {
                    ch = ccCheckTargetTypeId(t, eos->code);
                }
                if (!ch) {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0CopyVector(cam.vpTarget, ch->pos);
                cam.vpTarget[2] += 10.0f * eos->height;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x1f: {
            ccEvCamChgVpChar* eos = (ccEvCamChgVpChar*)eot;
            eot += sizeof(ccEvCamChgVpChar) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 1;
                cam.vpRate = eos->rate;
                cam.charType = eos->type;
                cam.charID = eos->code;
                cam.height = 10.0f * eos->height;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x20: {
            ccEvCamChgVpMarker* eos = (ccEvCamChgVpMarker*)eot;
            eot += sizeof(ccEvCamChgVpMarker) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 0;
                cam.vpRate = eos->rate;
                switch (game->GetArea()) {
                case 0: {
                    ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[eos->marker]);
                    sceVu0CopyVector(cam.vpTarget, dmy->pos);
                    break;
                }
                case 2:
                case 1:
                    for (int i = 0; i < 16; i++) {
                        if (evPos[i].posnum == eos->marker) {
                            sceVu0CopyVector(cam.vpTarget, evPos[i].pos);
                            break;
                        }
                    }
                    break;
                }
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x21: {
            ccEvCamSetCp* eos = (ccEvCamSetCp*)eot;
            eot += sizeof(ccEvCamSetCp) / sizeof(signed short);
            if (lv >= 2) {
                cam.cpCtrl = 2;
                cam.cpRate = 0.0f;
                cam.rotTarget[0] = eos->rot[0];
                cam.rotTarget[1] = eos->rot[1];
                cam.distTarget = 10.0f * eos->dist;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x22: {
            ccEvCamChgCp* eos = (ccEvCamChgCp*)eot;
            eot += sizeof(ccEvCamChgCp) / sizeof(signed short);
            if (lv >= 2) {
                cam.cpCtrl = 2;
                cam.cpRate = eos->rate;
                cam.rotTarget[0] = eos->rot[0];
                cam.rotTarget[1] = eos->rot[1];
                cam.distTarget = 10.0f * eos->dist;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x23: {
            ccEvCamChgCp* eos = (ccEvCamChgCp*)eot;
            eot += sizeof(ccEvCamChgCp) / sizeof(signed short);
            if (lv >= 2) {
                cam.cpCtrl = 3;
                cam.cpRate = DEG2RAD(eos->rate);
                cam.rotTarget[0] = eos->rot[0];
                cam.rotTarget[1] = eos->rot[1];
                cam.distTarget = 10.0f * eos->dist;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x24: {
            if (lv >= 2) {
                cam.cpCtrl = 4;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x25: {
            if (lv >= 2) {
                ccEvMsgData** table;
                ccEvMsgData* sm;
                ccMsgData m;
                if (saveData->parodyFlag) {
                    table = evMsgTblp[grp / 50];
                }
                else {
                    table = evMsgTbl[grp / 50];
                }
                ccEvMsgData* messages = table[grp % 50];
                if (camCtrlType) {
                    sm = &messages[55];
                }
                else {
                    sm = &messages[7];
                }
                m.emode = sm->emode;
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate(sm->str, 0);
                m.str[2] = ccKanjiStrSeparate(sm->str, 1);
                m.str[3] = ccKanjiStrSeparate(sm->str, 2);
                if (camCtrlType) {
                    ccMsg->Open(&m, MessageNameOf(sm), 3, 55);
                }
                else {
                    ccMsg->Open(&m, MessageNameOf(sm), 3, 7);
                }
                cam.cpCtrl = 5;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
                int i = 0;
                while (i < 150) {
                    if (camCtrlType) {
                        if (ccSys->pad[0].direct & 12) {
                            i++;
                        }
                    }
                    else if (ccSys->pad[0].powR >= 32) {
                        i++;
                    }
                    ccBreathThread(1);
                }
                ccEvVoiceStop();
                ccMsg->Close();
            }
            break;
        }
        case 0x26: {
            if (lv >= 2) {
                ccEvMsgData** table;
                ccEvMsgData* sm;
                ccMsgData m;
                if (saveData->parodyFlag) {
                    table = evMsgTblp[grp / 50];
                }
                else {
                    table = evMsgTbl[grp / 50];
                }
                ccEvMsgData* messages = table[grp % 50];
                if (camCtrlType) {
                    sm = &messages[56];
                }
                else {
                    sm = &messages[9];
                }
                m.emode = sm->emode;
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate(sm->str, 0);
                m.str[2] = ccKanjiStrSeparate(sm->str, 1);
                m.str[3] = ccKanjiStrSeparate(sm->str, 2);
                if (camCtrlType) {
                    ccMsg->Open(&m, MessageNameOf(sm), 3, 56);
                }
                else {
                    ccMsg->Open(&m, MessageNameOf(sm), 3, 9);
                }
                cam.cpCtrl = 6;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
                int i = 0;
                while (i < 150) {
                    if (camCtrlType) {
                        if (ccSys->pad[0].powR >= 32) {
                            i++;
                        }
                    }
                    else if (ccSys->pad[0].direct & 10) {
                        i++;
                    }
                    ccBreathThread(1);
                }
                ccEvVoiceStop();
                ccMsg->Close();
            }
            break;
        }
        case 0x27: {
            if (lv >= 2) {
                ccEvMsgData** table;
                ccEvMsgData* sm;
                ccMsgData m;
                if (saveData->parodyFlag) {
                    table = evMsgTblp[grp / 50];
                }
                else {
                    table = evMsgTbl[grp / 50];
                }
                ccEvMsgData* messages = table[grp % 50];
                if (camCtrlType) {
                    sm = &messages[57];
                }
                else {
                    sm = &messages[11];
                }
                m.emode = sm->emode;
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate(sm->str, 0);
                m.str[2] = ccKanjiStrSeparate(sm->str, 1);
                m.str[3] = ccKanjiStrSeparate(sm->str, 2);
                if (camCtrlType) {
                    ccMsg->Open(&m, MessageNameOf(sm), 3, 57);
                }
                else {
                    ccMsg->Open(&m, MessageNameOf(sm), 3, 11);
                }
                while (!(ccSys->pad[0].push & (camCtrlType ? 2 : 4))) {
                    ccBreathThread(1);
                }
                cam.cpCtrl = 7;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
                ccBreathThread(45);
                ccEvVoiceStop();
                ccMsg->Close();
            }
            break;
        }
        case 0x30: {
            ccEvCamera* eos = (ccEvCamera*)eot;
            eot += sizeof(ccEvCamera) / sizeof(signed short);
            if (lv >= 2) {
                cam.vpCtrl = 1;
                cam.vpRate = 0.0f;
                cam.charType = eos->type;
                cam.charID = eos->code;
                cam.height = 10.0f * eos->height;
                int t = 1 << eos->type;
                ccChar* ch;
                if (t & 4) {
                    ch = GetSpc(eos->code);
                }
                else if (t & 0x18) {
                    ch = GetNpc(eos->code);
                }
                else if (t & 0x60) {
                    ch = GetEnemy(eos->code);
                }
                else {
                    ch = ccCheckTargetTypeId(t, eos->code);
                }
                if (!ch) {
                    ch = ccPartyManager.memberChar[0];
                }
                sceVu0CopyVector(cam.vpTarget, ch->pos);
                cam.vpTarget[2] += 10.0f * eos->height;
                cam.cpCtrl = 2;
                cam.cpRate = 0.0f;
                cam.rotTarget[0] = eos->rot[0];
                cam.rotTarget[1] = eos->rot[1];
                cam.distTarget = 10.0f * eos->dist;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x28: {
            ccEvCamzSet* eos = (ccEvCamzSet*)eot;
            eot += sizeof(ccEvCamzSet) / sizeof(signed short);
            if (lv >= 2) {
                sceVu0FVECTOR pos;
                cam.zcam[0].ctrlType = 8;
                cam.zcam[0].spdType = 0;
                cam.zcam[0].rate = 0.0f;
                cam.zcam[0].cnt = 0.0f;
                pos[0] = 10.0f * eos->v0;
                pos[1] = 10.0f * eos->v1;
                pos[2] = 10.0f * eos->v2;
                pos[3] = 1.0f;
                sceVu0CopyVector(cam.zcam[0].target, pos);
                cam.vpCtrl = 8;
                cam.vpRate = 0.0f;
                sceVu0CopyVector(cam.vpTarget, pos);
                cam.zcam[1].ctrlType = 8;
                cam.zcam[1].spdType = 0;
                cam.zcam[1].rate = 0.0f;
                cam.zcam[1].cnt = 0.0f;
                pos[0] = 10.0f * eos->c0;
                pos[1] = 10.0f * eos->c1;
                pos[2] = 10.0f * eos->c2;
                pos[3] = 1.0f;
                sceVu0CopyVector(cam.zcam[1].target, pos);
                cam.cpCtrl = 8;
                cam.cpRate = 0.0f;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x29: {
            ccEvCamzChg* eos = (ccEvCamzChg*)eot;
            eot += sizeof(ccEvCamzChg) / sizeof(signed short);
            if (lv >= 2) {
                sceVu0FVECTOR pos;
                cam.zcam[0].ctrlType = 8;
                cam.zcam[0].rate = eos->vpRate;
                cam.zcam[0].cnt = 0.0f;
                pos[0] = 10.0f * eos->v0;
                pos[1] = 10.0f * eos->v1;
                pos[2] = 10.0f * eos->v2;
                pos[3] = 1.0f;
                sceVu0CopyVector(cam.zcam[0].target, pos);
                sceVu0CopyVector(cam.zcam[0].start, cam.vp);
                sceVu0CopyVector(cam.zcam[0].now, cam.vp);
                cam.vpCtrl = 8;
                cam.vpRate = eos->vpRate;
                sceVu0CopyVector(cam.vpTarget, pos);
                cam.zcam[1].ctrlType = 8;
                cam.zcam[1].rate = eos->cpRate;
                cam.zcam[1].cnt = 0.0f;
                pos[0] = 10.0f * eos->c0;
                pos[1] = 10.0f * eos->c1;
                pos[2] = 10.0f * eos->c2;
                pos[3] = 1.0f;
                sceVu0CopyVector(cam.zcam[1].target, pos);
                sceVu0CopyVector(cam.zcam[1].start, cam.cp);
                sceVu0CopyVector(cam.zcam[1].now, cam.cp);
                cam.cpCtrl = 8;
                cam.vpRate = eos->cpRate;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x2a: {
            ccEvCamzType* eos = (ccEvCamzType*)eot;
            eot += sizeof(ccEvCamzType) / sizeof(signed short);
            if (lv >= 2) {
                cam.zcam[0].spdType = eos->vsType;
                cam.zcam[1].spdType = eos->csType;
            }
            break;
        }
        case 0x2b: {
            ccEvCamzInpSet* eos = (ccEvCamzInpSet*)eot;
            eot += sizeof(ccEvCamzInpSet) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->num > 16) {
                    eos->num = 16;
                }
                sceVu0FVECTOR pos;
                pos[0] = 10.0f * eos->v0;
                pos[1] = 10.0f * eos->v1;
                pos[2] = 10.0f * eos->v2;
                pos[3] = 1.0f;
                sceVu0CopyVector(cam.zcam[0].inpPos[eos->num], pos);
                pos[0] = 10.0f * eos->c0;
                pos[1] = 10.0f * eos->c1;
                pos[2] = 10.0f * eos->c2;
                pos[3] = 1.0f;
                sceVu0CopyVector(cam.zcam[1].inpPos[eos->num], pos);
            }
            break;
        }
        case 0x2c: {
            ccEvCamzInpChg* eos = (ccEvCamzInpChg*)eot;
            eot += sizeof(ccEvCamzInpChg) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->num > 16) {
                    eos->num = 16;
                }
                cam.zcam[0].ctrlType = 9;
                cam.zcam[0].inpNum = eos->num;
                cam.zcam[0].inpAlpha = eos->alpha / 10.0f;
                cam.zcam[0].rate = eos->vpRate;
                cam.zcam[0].cnt = 0.0f;
                cam.vpCtrl = 9;
                cam.vpRate = eos->vpRate;
                cam.zcam[1].ctrlType = 9;
                cam.zcam[1].inpNum = eos->num;
                cam.zcam[1].inpAlpha = eos->alpha / 10.0f;
                cam.zcam[1].rate = eos->cpRate;
                cam.zcam[1].cnt = 0.0f;
                cam.cpCtrl = 9;
                cam.vpRate = eos->cpRate;
                if (!camTscb) {
                    camTscb = ccStartThread((void (*)(void*))ccThCameraExecute, 33, 0x800);
                }
            }
            break;
        }
        case 0x2d: {
            ccEvRadiator* eos = (ccEvRadiator*)eot;
            eot += sizeof(ccEvRadiator) / sizeof(signed short);
            if (lv >= 2) {
                ccChar* ch = 0;
                if (eos->type) {
                    int t = 1 << eos->type;
                    if (t & 4) {
                        ch = GetSpc(eos->code);
                    }
                    else if (t & 0x18) {
                        ch = GetNpc(eos->code);
                    }
                    else if (t & 0x60) {
                        ch = GetEnemy(eos->code);
                    }
                    else {
                        ch = ccCheckTargetTypeId(t, eos->code);
                    }
                }
                ccEntryParam param;
                ccEntryParamClear(&param);
                param.pos[0] = 10.0f * eos->px;
                param.pos[1] = 10.0f * eos->py;
                param.pos[2] = 10.0f * eos->pz;
                param.dirc[0] = 0.0f;
                param.dirc[1] = DEG2RAD(eos->dy);
                param.dirc[2] = DEG2RAD(eos->dz);
                param.type = 1;
                param.id = 19;
                param.area = game->GetArea();
                param.floor = game->GetFloor();
                param.block = game->GetBlock();
                param.entRoot = 0;
                param.param[2] = eos->rtype;
                param.param[3] = (int)ch;
                switch (game->GetArea()) {
                case 0:
                    param.areaNum = game->GetTown();
                    break;
                case 1:
                    param.areaNum = game->GetField();
                    break;
                case 2:
                    param.areaNum = game->GetDungeon();
                    break;
                }
                g_entCtrl->entryObject(&param, 1);
            }
            break;
        }
        case 0x2e: {
            ccEvBossSmoke* eos = (ccEvBossSmoke*)eot;
            eot += sizeof(ccEvBossSmoke) / sizeof(signed short);
            if (lv >= 2) {
                ccEntryObj* ch = g_entCtrl->gimHead;
                int i;
                for (i = 0; i < g_entCtrl->gimNum; i++) {
                    if (ch->entParam.id == 19) {
                        break;
                    }
                    ch = ch->next;
                }
                if (i >= g_entCtrl->gimNum) {
                    ccEntryParam param;
                    ccEntryParamClear(&param);
                    param.pos[0] = 10.0f * eos->px;
                    param.pos[1] = 10.0f * eos->py;
                    param.pos[2] = 10.0f * eos->pz;
                    param.dirc[0] = 0.0f;
                    param.dirc[1] = 0.0f;
                    param.dirc[2] = 0.0f;
                    param.type = 1;
                    param.id = 19;
                    param.area = 2;
                    param.floor = eos->floor;
                    param.block = eos->block;
                    param.entRoot = 0;
                    param.areaNum = game->GetDungeon();
                    g_entCtrl->entryObject(&param, 1);
                }
            }
            break;
        }
        case 0x2f: {
            if (lv >= 2) {
                ccEntryObj* ch = g_entCtrl->gimHead;
                for (int i = 0; i < g_entCtrl->gimNum; i++) {
                    if (ch->entParam.id == 19) {
                        g_entCtrl->deleteGimmick(ch);
                    }
                    ch = ch->next;
                }
            }
            break;
        }
        case 0x31: {
            if (lv >= 2) {
                changeCamera(1);
                camResetFlag = 0;
                if (camTscb) {
                    ccDeleteThread(camTscb);
                    camTscb = 0;
                }
            }
            break;
        }
        case 0x32: {
            if (lv >= 2) {
                changeCamera(normalCamID);
                camResetFlag = 0;
                cameraSoftReset();
                if (camTscb) {
                    ccDeleteThread(camTscb);
                    camTscb = 0;
                }
            }
            break;
        }
        case 0x33: {
            ccEvPcAct* eos = (ccEvPcAct*)eot;
            eot += sizeof(ccEvPcAct) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->code == 29 || eos->code == 158) {
                    ccMerchan* ch = (ccMerchan*)GetNpc(eos->code);
                    if (ch) {
                        ch->actNum = eos->param;
                        ch->actProcess = 0;
                    }
                }
                else {
                    ccRtownPC* ch = (ccRtownPC*)GetNpc(eos->code);
                    if (ch) {
                        ch->evActNum = eos->param;
                        ch->evActProcess = 0;
                    }
                }
            }
            break;
        }
        case 0x34: {
            ccEvPcMovePos* eos = (ccEvPcMovePos*)eot;
            eot += sizeof(ccEvPcMovePos) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->code != 29 && eos->code != 158) {
                    ccRtownPC* ch = (ccRtownPC*)GetNpc(eos->code);
                    if (ch) {
                        ch->evActNum = -1;
                        ch->evActProcess = 0;
                        sceVu0FVECTOR pos;
                        pos[0] = 10.0f * eos->p0;
                        pos[1] = 10.0f * eos->p1;
                        pos[2] = 10.0f * eos->p2;
                        pos[3] = 1.0f;
                        sceVu0CopyVector(ch->evNextPos, pos);
                    }
                }
            }
            break;
        }
        case 0x35: {
            ccEvPcMoveRD* eos = (ccEvPcMoveRD*)eot;
            eot += sizeof(ccEvPcMoveRD) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->code != 29 && eos->code != 158) {
                    ccRtownPC* ch = (ccRtownPC*)GetNpc(eos->code);
                    if (ch) {
                        ch->evActNum = -1;
                        ch->evActProcess = 0;
                        sceVu0FVECTOR pos;
                        sceVu0CopyVector(pos, ch->pos);
                        float r = DEG2RAD(eos->rot);
                        float dist = 10.0f * eos->dist;
                        pos[0] += dist * sinf(r);
                        pos[1] -= dist * cosf(r);
                        sceVu0CopyVector(ch->evNextPos, pos);
                    }
                }
            }
            break;
        }
        case 0x36: {
            ccEvPcMoveMarker* eos = (ccEvPcMoveMarker*)eot;
            eot += sizeof(ccEvPcMoveMarker) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->code != 29 && eos->code != 158) {
                    ccRtownPC* ch = (ccRtownPC*)GetNpc(eos->code);
                    if (ch) {
                        ch->evActNum = -1;
                        ch->evActProcess = 0;
                        sceVu0FVECTOR pos;
                        switch (game->GetArea()) {
                        case 0: {
                            ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[eos->marker]);
                            sceVu0CopyVector(pos, dmy->pos);
                            break;
                        }
                        case 2:
                        case 1:
                            for (int i = 0; i < 16; i++) {
                                if (evPos[i].posnum == eos->marker) {
                                    sceVu0CopyVector(pos, evPos[i].pos);
                                    break;
                                }
                            }
                            break;
                        }
                        pos[3] = 1.0f;
                        sceVu0CopyVector(ch->evNextPos, pos);
                    }
                }
            }
            break;
        }
        case 0x37: {
            ccEvPcMoveChar* eos = (ccEvPcMoveChar*)eot;
            eot += sizeof(ccEvPcMoveChar) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->code != 29 && eos->code != 158) {
                    ccRtownPC* ch = (ccRtownPC*)GetNpc(eos->code);
                    if (ch) {
                        ch->evActNum = -1;
                        ch->evActProcess = 0;
                        sceVu0FVECTOR pos;
                        ccChar* tp = 0;
                        int t = 1 << eos->typet;
                        if (t & 4) {
                            tp = GetSpc(eos->codet);
                        }
                        else if (t & 0x18) {
                            tp = GetNpc(eos->codet);
                        }
                        else if (t & 0x60) {
                            tp = GetEnemy(eos->codet);
                        }
                        if (tp) {
                            sceVu0CopyVector(pos, tp->pos);
                            float r = DEG2RAD(eos->rot);
                            float dist = 10.0f * eos->dist;
                            pos[0] += dist * sinf(r);
                            pos[1] -= dist * cosf(r);
                            sceVu0CopyVector(ch->evNextPos, pos);
                        }
                    }
                }
            }
            break;
        }
        case 0x3c: {
            ccEvPcAct* eos = (ccEvPcAct*)eot;
            eot += sizeof(ccEvPcAct) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->code >= 0) {
                    ccSpcChar* ch = 0;
                    for (int i = 0; i < 5; i++) {
                        if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                            ch = ccSpcManager.registry[i].charPtr;
                            break;
                        }
                    }
                    if (ch) {
                        switch (eos->param) {
                        case 0:
                            ch->ai->manualSW = 0;
                            break;
                        case 1:
                            if (ch->GetBaseParam()->id == 0) {
                                ch->ManualModeAI(1);
                            }
                            else {
                                ch->ai->manualSW = 0;
                            }
                            break;
                        case 2:
                        case 8:
                            ch->ManualModeAI(1);
                            ch->ai->SetRemoteCmd(0);
                            break;
                        case 3:
                            ch->ManualModeAI(1);
                            ch->ai->SetRemoteCmd(3);
                            break;
                        case 4:
                            ch->ManualModeAI(1);
                            ch->ai->SetRemoteCmd(4);
                            break;
                        case 5:
                            ch->ManualModeAI(1);
                            ch->ai->SetRemoteCmd(5);
                            break;
                        case 6:
                            ch->ManualModeAI(1);
                            ch->ai->SetRemoteCmd(6);
                            break;
                        case 7:
                            ch->ManualModeAI(1);
                            ch->ai->SetRemoteCmd(7);
                            break;
                        }
                        switch (eos->param) {
                        case 8:
                        case 1:
                            ch->noDeathFlag = 1;
                            ccEntryCmnd(ch);
                            break;
                        case 5:
                            ch->noDeathFlag = 1;
                            break;
                        default:
                            ch->noDeathFlag = 0;
                            break;
                        }
                    }
                }
                else if (eos->code == -3) {
                    for (int i = 0; i < 3; i++) {
                        int id = ccPartyManager.memberID[i];
                        if (id >= 0) {
                            for (int j = 0; j < 5; j++) {
                                if (id == RegistryIDOf(&ccSpcManager, j)) {
                                    ccSpcChar* ch = ccSpcManager.registry[j].charPtr;
                                    if (ch) {
                                        switch (eos->param) {
                                        case 0:
                                        case 1:
                                            ch->ai->manualSW = 0;
                                            break;
                                        case 2:
                                        case 8:
                                            ch->ManualModeAI(1);
                                            ch->ai->SetRemoteCmd(0);
                                            break;
                                        case 3:
                                            ch->ManualModeAI(1);
                                            ch->ai->SetRemoteCmd(3);
                                            break;
                                        case 4:
                                            ch->ManualModeAI(1);
                                            ch->ai->SetRemoteCmd(4);
                                            break;
                                        case 5:
                                            ch->ManualModeAI(1);
                                            ch->ai->SetRemoteCmd(5);
                                            break;
                                        case 6:
                                            ch->ManualModeAI(1);
                                            ch->ai->SetRemoteCmd(6);
                                            break;
                                        case 7:
                                            ch->ManualModeAI(1);
                                            ch->ai->SetRemoteCmd(7);
                                            break;
                                        }
                                        switch (eos->param) {
                                        case 8:
                                        case 1:
                                            ch->noDeathFlag = 1;
                                            ccEntryCmnd(ch);
                                            break;
                                        case 5:
                                            ch->noDeathFlag = 1;
                                            break;
                                        default:
                                            ch->noDeathFlag = 0;
                                            break;
                                        }
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                else {
                    int id = ccPartyManager.memberID[-eos->code];
                    if (id >= 0) {
                        for (int i = 0; i < 5; i++) {
                            if (id == RegistryIDOf(&ccSpcManager, i)) {
                                ccSpcChar* ch = ccSpcManager.registry[i].charPtr;
                                if (ch) {
                                    switch (eos->param) {
                                    case 0:
                                    case 1:
                                        ch->ai->manualSW = 0;
                                        break;
                                    case 2:
                                    case 8:
                                        ch->ManualModeAI(1);
                                        ch->ai->SetRemoteCmd(0);
                                        break;
                                    case 3:
                                        ch->ManualModeAI(1);
                                        ch->ai->SetRemoteCmd(3);
                                        break;
                                    case 4:
                                        ch->ManualModeAI(1);
                                        ch->ai->SetRemoteCmd(4);
                                        break;
                                    case 5:
                                        ch->ManualModeAI(1);
                                        ch->ai->SetRemoteCmd(5);
                                        break;
                                    case 6:
                                        ch->ManualModeAI(1);
                                        ch->ai->SetRemoteCmd(6);
                                        break;
                                    case 7:
                                        ch->ManualModeAI(1);
                                        ch->ai->SetRemoteCmd(7);
                                        break;
                                    }
                                    switch (eos->param) {
                                    case 8:
                                    case 1:
                                        ch->noDeathFlag = 1;
                                        ccEntryCmnd(ch);
                                        break;
                                    case 5:
                                        ch->noDeathFlag = 1;
                                        break;
                                    default:
                                        ch->noDeathFlag = 0;
                                        break;
                                    }
                                }
                                break;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 0x3d: {
            ccEvPcMovePos* eos = (ccEvPcMovePos*)eot;
            eot += sizeof(ccEvPcMovePos) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch;
                if (eos->code >= 0) {
                    ch = GetSpc(eos->code);
                }
                else {
                    ch = (ccSpcChar*)ccPartyManager.memberChar[-eos->code];
                }
                if (ch) {
                    ch->ManualModeAI(1);
                    ch->ai->SetRemoteCmd(1);
                    sceVu0FVECTOR pos;
                    pos[0] = 10.0f * eos->p0;
                    pos[1] = 10.0f * eos->p1;
                    pos[2] = 10.0f * eos->p2;
                    pos[3] = 1.0f;
                    ch->ai->SetGoalPos(pos, 0);
                }
            }
            break;
        }
        case 0xa4: {
            ccEvPcMovePos* eos = (ccEvPcMovePos*)eot;
            eot += sizeof(ccEvPcMovePos) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch;
                if (eos->code >= 0) {
                    ch = GetSpc(eos->code);
                }
                else {
                    ch = (ccSpcChar*)ccPartyManager.memberChar[-eos->code];
                }
                if (ch) {
                    ch->ManualModeAI(1);
                    ch->ai->SetRemoteCmd(2);
                    sceVu0FVECTOR pos;
                    pos[0] = 10.0f * eos->p0;
                    pos[1] = 10.0f * eos->p1;
                    pos[2] = 10.0f * eos->p2;
                    pos[3] = 1.0f;
                    ch->ai->SetGoalPos(pos, 0);
                }
            }
            break;
        }
        case 0x3e: {
            ccEvPcMoveRD* eos = (ccEvPcMoveRD*)eot;
            eot += sizeof(ccEvPcMoveRD) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch = 0;
                for (int i = 0; i < 5; i++) {
                    if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                        ch = ccSpcManager.registry[i].charPtr;
                        break;
                    }
                }
                if (ch) {
                    ch->ManualModeAI(1);
                    ch->ai->SetRemoteCmd(1);
                    sceVu0FVECTOR pos;
                    sceVu0CopyVector(pos, ch->pos);
                    float r = DEG2RAD(eos->rot);
                    float dist = 10.0f * eos->dist;
                    pos[0] += dist * sinf(r);
                    pos[1] -= dist * cosf(r);
                    ch->ai->SetGoalPos(pos, 0);
                }
            }
            break;
        }
        case 0x3f: {
            ccEvPcMoveMarker* eos = (ccEvPcMoveMarker*)eot;
            eot += sizeof(ccEvPcMoveMarker) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch = 0;
                for (int i = 0; i < 5; i++) {
                    if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                        ch = ccSpcManager.registry[i].charPtr;
                        break;
                    }
                }
                if (ch) {
                    ch->ManualModeAI(1);
                    ch->ai->SetRemoteCmd(1);
                    sceVu0FVECTOR pos;
                    switch (game->GetArea()) {
                    case 0: {
                        ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[eos->marker]);
                        sceVu0CopyVector(pos, dmy->pos);
                        break;
                    }
                    case 2:
                    case 1:
                        for (int i = 0; i < 16; i++) {
                            if (evPos[i].posnum == eos->marker) {
                                sceVu0CopyVector(pos, evPos[i].pos);
                                break;
                            }
                        }
                        break;
                    }
                    pos[3] = 1.0f;
                    ch->ai->SetGoalPos(pos, 0);
                }
            }
            break;
        }
        case 0x40: {
            ccEvPcMoveChar* eos = (ccEvPcMoveChar*)eot;
            eot += sizeof(ccEvPcMoveChar) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch = 0;
                for (int i = 0; i < 5; i++) {
                    if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                        ch = ccSpcManager.registry[i].charPtr;
                        break;
                    }
                }
                if (ch) {
                    ch->ManualModeAI(1);
                    ch->ai->SetRemoteCmd(1);
                    ccChar* tp = 0;
                    int t = 1 << eos->typet;
                    if (t & 4) {
                        tp = GetSpc(eos->codet);
                    }
                    else if (t & 0x18) {
                        tp = GetNpc(eos->codet);
                    }
                    else if (t & 0x60) {
                        tp = GetEnemy(eos->codet);
                    }
                    if (tp) {
                        sceVu0FVECTOR pos;
                        sceVu0CopyVector(pos, tp->pos);
                        float r = DEG2RAD(eos->rot);
                        float dist = 10.0f * eos->dist;
                        pos[0] += dist * sinf(r);
                        pos[1] -= dist * cosf(r);
                        ch->ai->SetGoalPos(pos, 0);
                    }
                }
            }
            break;
        }
        case 0x41: {
            ccEvPcAct* eos = (ccEvPcAct*)eot;
            eot += sizeof(ccEvPcAct) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->code >= 0) {
                    for (int i = 0; i < 5; i++) {
                        if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                            ccSpcManager.registry[i].bootParam = eos->param;
                            break;
                        }
                    }
                }
                else if (eos->code == -3) {
                    for (int i = 0; i < 3; i++) {
                        int id = ccPartyManager.memberID[i];
                        if (id >= 0) {
                            for (int j = 0; j < 5; j++) {
                                if (id == RegistryIDOf(&ccSpcManager, j)) {
                                    ccSpcManager.registry[j].bootParam = eos->param;
                                    break;
                                }
                            }
                        }
                    }
                }
                else {
                    int id = ccPartyManager.memberID[-eos->code];
                    if (id >= 0) {
                        for (int i = 0; i < 5; i++) {
                            if (id == RegistryIDOf(&ccSpcManager, i)) {
                                ccSpcManager.registry[i].bootParam = eos->param;
                                break;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 0x42: {
            ccEvPcAct* eos = (ccEvPcAct*)eot;
            eot += sizeof(ccEvPcAct) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->code >= 0) {
                    for (int i = 0; i < 5; i++) {
                        if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                            ccSpcChar* ch = ccSpcManager.registry[i].charPtr;
                            if (ch) {
                                if (eos->param) {
                                    ccEntryCmnd(ch);
                                }
                                else {
                                    ccDeleteCmnd(ch);
                                }
                            }
                            break;
                        }
                    }
                }
                else if (eos->code == -3) {
                    for (int i = 0; i < 3; i++) {
                        int id = ccPartyManager.memberID[i];
                        if (id >= 0) {
                            for (int j = 0; j < 5; j++) {
                                if (id == RegistryIDOf(&ccSpcManager, j)) {
                                    ccSpcChar* ch = ccSpcManager.registry[j].charPtr;
                                    if (ch) {
                                        if (eos->param) {
                                            ccEntryCmnd(ch);
                                        }
                                        else {
                                            ccDeleteCmnd(ch);
                                        }
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                else {
                    int id = ccPartyManager.memberID[-eos->code];
                    if (id >= 0) {
                        for (int i = 0; i < 5; i++) {
                            if (id == RegistryIDOf(&ccSpcManager, i)) {
                                ccSpcChar* ch = ccSpcManager.registry[i].charPtr;
                                if (ch) {
                                    if (eos->param) {
                                        ccEntryCmnd(ch);
                                    }
                                    else {
                                        ccDeleteCmnd(ch);
                                    }
                                }
                                break;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 0x38: {
            ccEvPcPos* eos = (ccEvPcPos*)eot;
            eot += sizeof(ccEvPcPos) / sizeof(signed short);
            if (lv >= 2) {
                ccChar* ch = GetNpc(eos->code);
                if (ch) {
                    switch (game->GetArea()) {
                    case 0: {
                        ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[eos->marker]);
                        sceVu0CopyVector(ch->pos, dmy->pos);
                        sceVu0CopyVector(ch->dirc, dmy->rot);
                        break;
                    }
                    case 2:
                    case 1:
                        for (int i = 0; i < 16; i++) {
                            ccEvPos* ep = &evPos[i];
                            if (ep->posnum == eos->marker) {
                                sceVu0CopyVector(ch->pos, ep->pos);
                                sceVu0FVECTOR rot;
                                rot[0] = 0.0f;
                                rot[1] = 0.0f;
                                rot[2] = ep->dirc;
                                rot[3] = 1.0f;
                                sceVu0CopyVector(ch->dirc, rot);
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 0x39: {
            ccEvPcPosDirect* eos = (ccEvPcPosDirect*)eot;
            eot += sizeof(ccEvPcPosDirect) / sizeof(signed short);
            if (lv >= 2) {
                ccChar* ch = GetNpc(eos->code);
                if (ch) {
                    sceVu0FVECTOR pos;
                    pos[0] = 10.0f * eos->p0;
                    pos[1] = 10.0f * eos->p1;
                    pos[2] = 10.0f * eos->p2;
                    pos[3] = 1.0f;
                    sceVu0CopyVector(ch->pos, pos);
                }
            }
            break;
        }
        case 0x3a: {
            ccEvPcRot* eos = (ccEvPcRot*)eot;
            eot += sizeof(ccEvPcRot) / sizeof(signed short);
            if (lv >= 2) {
                ccEntryObj* ch = GetNpc(eos->code);
                if (ch) {
                    sceVu0FVECTOR rot;
                    rot[0] = 0.0f;
                    rot[1] = 0.0f;
                    rot[2] = DEG2RAD(eos->dirc);
                    rot[3] = 1.0f;
                    if (eos->chg) {
                        short r = eos->chg;
                        if (r == 1) {
                            r = 64;
                        }
                        ch->grotDeg = eos->dirc;
                        ch->grotSpd = r;
                    }
                    else {
                        sceVu0CopyVector(ch->dirc, rot);
                    }
                }
            }
            break;
        }
        case 0x3b: {
            ccEvPcRotChar* eos = (ccEvPcRotChar*)eot;
            eot += sizeof(ccEvPcRotChar) / sizeof(signed short);
            if (lv >= 2) {
                ccEntryObj* ch = GetNpc(eos->code);
                if (ch) {
                    ccChar* tp = 0;
                    int t = 1 << eos->typet;
                    if (t & 4) {
                        tp = GetSpc(eos->codet);
                    }
                    else if (t & 0x18) {
                        tp = GetNpc(eos->codet);
                    }
                    else if (t & 0x60) {
                        tp = GetEnemy(eos->codet);
                    }
                    if (tp) {
                        sceVu0FVECTOR pos0;
                        sceVu0FVECTOR pos1;
                        sceVu0FVECTOR rot;
                        sceVu0CopyVector(pos0, ch->pos);
                        sceVu0CopyVector(pos1, tp->pos);
                        rot[0] = 0.0f;
                        rot[1] = 0.0f;
                        rot[2] = ccGetDirc(pos0, pos1);
                        rot[3] = 1.0f;
                        if (eos->chg) {
                            short r = eos->chg;
                            if (r == 1) {
                                r = 64;
                            }
                            ch->grotDeg = RAD2DEG(rot[2]);
                            ch->grotSpd = r;
                        }
                        else {
                            sceVu0CopyVector(ch->dirc, rot);
                        }
                    }
                }
            }
            break;
        }
        case 0x43: {
            ccEvPcPos* eos = (ccEvPcPos*)eot;
            eot += sizeof(ccEvPcPos) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch;
                if (eos->code >= 0) {
                    ch = GetSpc(eos->code);
                }
                else {
                    ch = (ccSpcChar*)ccPartyManager.memberChar[-eos->code];
                }
                if (ch) {
                    switch (game->GetArea()) {
                    case 0: {
                        ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[eos->marker]);
                        sceVu0CopyVector(ch->pos, dmy->pos);
                        ch->ai->SetDircZ(RAD2DEG(dmy->rot[2]));
                        break;
                    }
                    case 2:
                    case 1:
                        if (eos->marker >= 0) {
                            for (int i = 0; i < 16; i++) {
                                ccEvPos* ep = &evPos[i];
                                if (ep->posnum == eos->marker) {
                                    sceVu0CopyVector(ch->pos, ep->pos);
                                    ch->ai->SetDircZ(RAD2DEG(ep->dirc));
                                    break;
                                }
                            }
                        }
                        else {
                            sceVu0FVECTOR pos;
                            sceVu0CopyVector(pos, ch->pos);
                            float r = ccGetDircPL(pos);
                            pos[0] = -200.0f * sinf(r);
                            pos[1] = 200.0f * cosf(r);
                            ccTransPosP2W(pos, pos);
                            sceVu0CopyVector(ch->pos, pos);
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 0x44: {
            ccEvPcPos* eos = (ccEvPcPos*)eot;
            eot += sizeof(ccEvPcPos) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch = (ccSpcChar*)ccPartyManager.memberChar[1];
                if (ch) {
                    if (eos->code == ch->GetBaseParam()->id) {
                        ch = (ccSpcChar*)ccPartyManager.memberChar[2];
                    }
                }
                else {
                    ch = (ccSpcChar*)ccPartyManager.memberChar[2];
                }
                if (ch && eos->code == ch->GetBaseParam()->id) {
                    ch = 0;
                }
                if (ch) {
                    switch (game->GetArea()) {
                    case 0: {
                        ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[eos->marker]);
                        sceVu0CopyVector(ch->pos, dmy->pos);
                        ch->ai->SetDircZ(RAD2DEG(dmy->rot[2]));
                        break;
                    }
                    case 2:
                    case 1:
                        for (int i = 0; i < 16; i++) {
                            ccEvPos* ep = &evPos[i];
                            if (ep->posnum == eos->marker) {
                                sceVu0CopyVector(ch->pos, ep->pos);
                                ch->ai->SetDircZ(RAD2DEG(ep->dirc));
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 0x46: {
            ccEvPcPosDirect* eos = (ccEvPcPosDirect*)eot;
            eot += sizeof(ccEvPcPosDirect) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch;
                if (eos->code >= 0) {
                    ch = GetSpc(eos->code);
                }
                else {
                    ch = (ccSpcChar*)ccPartyManager.memberChar[-eos->code];
                }
                if (ch) {
                    sceVu0FVECTOR pos;
                    pos[0] = 10.0f * eos->p0;
                    pos[1] = 10.0f * eos->p1;
                    pos[2] = 10.0f * eos->p2;
                    pos[3] = 1.0f;
                    sceVu0CopyVector(ch->pos, pos);
                }
            }
            break;
        }
        case 0x45: {
            ccEvPcPosDirect* eos = (ccEvPcPosDirect*)eot;
            eot += sizeof(ccEvPcPosDirect) / sizeof(signed short);
            if (lv >= 2) {
                ccChar* ch = ccPartyManager.memberChar[1];
                if (ch) {
                    if (eos->code == ch->GetBaseParam()->id) {
                        ch = ccPartyManager.memberChar[2];
                    }
                }
                else {
                    ch = ccPartyManager.memberChar[2];
                }
                if (ch && eos->code == ch->GetBaseParam()->id) {
                    ch = 0;
                }
                if (ch) {
                    sceVu0FVECTOR pos;
                    pos[0] = 10.0f * eos->p0;
                    pos[1] = 10.0f * eos->p1;
                    pos[2] = 10.0f * eos->p2;
                    pos[3] = 1.0f;
                    sceVu0CopyVector(ch->pos, pos);
                }
            }
            break;
        }
        case 0x47: {
            ccEvPcRot* eos = (ccEvPcRot*)eot;
            eot += sizeof(ccEvPcRot) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch;
                if (eos->code >= 0) {
                    ch = GetSpc(eos->code);
                }
                else {
                    ch = (ccSpcChar*)ccPartyManager.memberChar[-eos->code];
                }
                if (ch) {
                    if (eos->chg) {
                        if (eos->chg == 1) {
                            ch->ai->gRotSp = 64;
                        }
                        else {
                            ch->ai->gRotSp = eos->chg;
                        }
                        ch->ai->gDeg = eos->dirc;
                    }
                    else {
                        ch->ai->SetDircZ(eos->dirc);
                    }
                }
            }
            break;
        }
        case 0x48: {
            ccEvPcRotChar* eos = (ccEvPcRotChar*)eot;
            eot += sizeof(ccEvPcRotChar) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch;
                if (eos->code >= 0) {
                    ch = GetSpc(eos->code);
                }
                else {
                    ch = (ccSpcChar*)ccPartyManager.memberChar[-eos->code];
                }
                if (ch) {
                    ccChar* tp = 0;
                    int t = 1 << eos->typet;
                    if (t & 4) {
                        tp = GetSpc(eos->codet);
                    }
                    else if (t & 0x18) {
                        tp = GetNpc(eos->codet);
                    }
                    else if (t & 0x60) {
                        tp = GetEnemy(eos->codet);
                    }
                    if (tp) {
                        sceVu0FVECTOR pos0;
                        sceVu0FVECTOR pos1;
                        sceVu0CopyVector(pos0, ch->pos);
                        sceVu0CopyVector(pos1, tp->pos);
                        float r = ccGetDirc(pos0, pos1);
                        if (eos->chg) {
                            if (eos->chg == 1) {
                                ch->ai->gRotSp = 64;
                            }
                            else {
                                ch->ai->gRotSp = eos->chg;
                            }
                            ch->ai->gDeg = RAD2DEG(r);
                        }
                        else {
                            ch->ai->SetDircZ(RAD2DEG(r));
                        }
                    }
                }
            }
            break;
        }
        case 0x49: {
            ccEvCondition* eos = (ccEvCondition*)eot;
            eot += sizeof(ccEvCondition) / sizeof(signed short);
            if (lv >= 2) {
                ccSpcChar* ch = GetSpc(eos->code);
                if (ch) {
                    ccItemSkillCompel(ch, ch, eos->skill, 0);
                }
            }
            break;
        }
        case 0x4a: {
            ccEvPcPos* eos = (ccEvPcPos*)eot;
            eot += sizeof(ccEvPcPos) / sizeof(signed short);
            if (lv >= 2) {
                ccEntryObj* ch = GetEnemy(eos->code);
                if (ch) {
                    for (int i = 0; i < 16; i++) {
                        ccEvPos* ep = &evPos[i];
                        if (ep->posnum == eos->marker) {
                            sceVu0CopyVector(ch->pos, ep->pos);
                            sceVu0FVECTOR rot;
                            rot[0] = 0.0f;
                            rot[1] = 0.0f;
                            rot[2] = ep->dirc;
                            rot[3] = 1.0f;
                            sceVu0CopyVector(ch->dirc, rot);
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 0x4b: {
            ccEvAffect* eos = (ccEvAffect*)eot;
            eot += sizeof(ccEvAffect) / sizeof(signed short);
            if (lv >= 2) {
                ccChar* ch = 0;
                int t = 1 << eos->type;
                if (t & 4) {
                    ch = GetSpc(eos->code);
                }
                else if (t & 0x18) {
                    ch = GetNpc(eos->code);
                }
                else if (t & 0x60) {
                    ch = GetEnemy(eos->code);
                }
                if (ch) {
                    ch->affectMask |= 1 << eos->param;
                }
            }
            break;
        }
        case 0x4c: {
            ccEvAffect* eos = (ccEvAffect*)eot;
            eot += sizeof(ccEvAffect) / sizeof(signed short);
            if (lv >= 2) {
                ccChar* ch = 0;
                int t = 1 << eos->type;
                if (t & 4) {
                    ch = GetSpc(eos->code);
                }
                else if (t & 0x18) {
                    ch = GetNpc(eos->code);
                }
                else if (t & 0x60) {
                    ch = GetEnemy(eos->code);
                }
                if (ch) {
                    ch->affectMask &= ~(1 << eos->param);
                }
            }
            break;
        }
        case 0x4d: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 2) {
                ccPartyManager.AddMember(eos->code);
                if (enablePhase >= 4) {
                    ccMenu->SetMenuFace(eos->code);
                }
            }
            break;
        }
        case 0x4e: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->code >= 0) {
                    for (i = 0; i < 3; i++) {
                        if (eos->code == ccPartyManager.memberID[i]) {
                            ccPartyManager.DelMember(i);
                            break;
                        }
                    }
                }
                else if (eos->code == -3) {
                    for (i = 0; i < 3; i++) {
                        ccPartyManager.DelMember(i);
                    }
                }
                else {
                    for (i = 0; i < 3; i++) {
                        if (-eos->code == i) {
                            ccPartyManager.DelMember(i);
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 0x4f: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 1) {
                saveData->partyMemberFlag |= 1 << eos->code;
                saveData->partyMemberExp |= 1 << eos->code;
            }
            break;
        }
        case 0x50: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 1) {
                if (lv >= 2) {
                    ccSeOn(74);
                    char str0[64];
                    strcpy(str0, "#Y");
                    char* str1 = ccKanjiStrSeparate(getItemMenuStr, 0);
                    strcat(str0, saveData->spcParam[eos->code].base.name);
                    strcat(str0, ccKanjiStrSeparate(getItemMenuStr, 6));
                    DispInfo(str1, str0, 0);
                }
                saveData->partyMemberFlag |= 1 << eos->code;
                saveData->partyMemberExp |= 1 << eos->code;
            }
            break;
        }
        case 0x51: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 1) {
                saveData->partyMemberCall |= 1 << eos->code;
                if (saveData->partyMemberCall & 0x80000000) {
                    saveData->partyMemberCallStore |= 1 << eos->code;
                }
            }
            break;
        }
        case 0x52: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 1) {
                if (!(saveData->partyMemberCall & 0x80000000)) {
                    saveData->partyMemberCall |= 1 << eos->code;
                }
                else {
                    saveData->partyMemberCallStore |= 1 << eos->code;
                }
            }
            break;
        }
        case 0x53: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 1) {
                ClearPartyMemberCall(saveData, eos->code);
                if (saveData->partyMemberCall & 0x80000000) {
                    saveData->partyMemberCallStore &= ~(1 << eos->code);
                }
            }
            break;
        }
        case 0x54: {
            if (lv >= 1) {
                saveData->partyMemberCallStore = saveData->partyMemberCall;
                saveData->partyMemberCall |= 0x80000000;
                for (i = 0; i < 18; i++) {
                    ClearPartyMemberCall(saveData, i);
                }
            }
            break;
        }
        case 0x55: {
            if (lv >= 1) {
                saveData->partyMemberCall = saveData->partyMemberCallStore;
                saveData->partyMemberCallStore = 0;
            }
            break;
        }
        case 0x56: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 1) {
                saveData->partyMemberExp |= 1 << eos->code;
            }
            break;
        }
        case 0x57: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 1) {
                saveData->partyMemberExp &= ~(1 << eos->code);
            }
            break;
        }
        case 0x58: {
            if (lv >= 2) {
                saveData->partyMemberSave = 0;
                for (i = 0; i < 3; i++) {
                    int id = ccPartyManager.memberID[i];
                    if (id >= 0) {
                        saveData->partyMemberSave |= 1 << id;
                    }
                }
            }
            break;
        }
        case 0x59: {
            ccEvAreaCodeAdd* eos = (ccEvAreaCodeAdd*)eot;
            eot += sizeof(ccEvAreaCodeAdd) / sizeof(signed short);
            if (lv >= 1) {
                EVENTAREA_INFO* info = worldman->GetEventAreaInfo(eos->code);
                WORDPARAM* a = worldman->GetWordParamFromEvCode(eos->code, 0);
                WORDPARAM* b = worldman->GetWordParamFromEvCode(eos->code, 1);
                WORDPARAM* c = worldman->GetWordParamFromEvCode(eos->code, 2);
                saveData->SetGateList(info->server, eos->code);
                saveData->wordList[a->ID / 32] |= 1 << (a->ID % 32);
                saveData->wordList[b->ID / 32] |= 1 << (b->ID % 32);
                saveData->wordList[c->ID / 32] |= 1 << (c->ID % 32);
            }
            break;
        }
        case 0x5a: {
            ccEvAreaCodeAdd* eos = (ccEvAreaCodeAdd*)eot;
            eot += sizeof(ccEvAreaCodeAdd) / sizeof(signed short);
            if (lv >= 1) {
                EVENTAREA_INFO* info = worldman->GetEventAreaInfo(eos->code);
                WORDPARAM* a = worldman->GetWordParamFromEvCode(eos->code, 0);
                WORDPARAM* b = worldman->GetWordParamFromEvCode(eos->code, 1);
                WORDPARAM* c = worldman->GetWordParamFromEvCode(eos->code, 2);
                if (lv >= 2) {
                    ccSeOn(74);
                    char str0[64];
                    strcpy(str0, "#B");
                    strcat(str0, ccKanjiStrSeparate(serverStr, info->server));
                    strcat(str0, " ");
                    strcat(str0, info->wordA);
                    strcat(str0, " ");
                    strcat(str0, info->wordB);
                    strcat(str0, " ");
                    strcat(str0, info->wordC);
                    DispInfo(str0, ccKanjiStrSeparate(getItemMenuStr, 7), 0);
                }
                saveData->SetGateList(info->server, eos->code);
                saveData->wordList[a->ID / 32] |= 1 << (a->ID % 32);
                saveData->wordList[b->ID / 32] |= 1 << (b->ID % 32);
                saveData->wordList[c->ID / 32] |= 1 << (c->ID % 32);
            }
            break;
        }
        case 0x5b: {
            ccEvAreaCodeAdd* eos = (ccEvAreaCodeAdd*)eot;
            eot += sizeof(ccEvAreaCodeAdd) / sizeof(signed short);
            if (lv >= 1) {
                int sv = worldman->GetEventAreaInfo(eos->code)->server;
                saveData->gateListMark[sv][eos->code / 32] |= 1 << (eos->code % 32);
            }
            break;
        }
        case 0x5c: {
            ccEvAreaCodeAdd* eos = (ccEvAreaCodeAdd*)eot;
            eot += sizeof(ccEvAreaCodeAdd) / sizeof(signed short);
            if (lv >= 1) {
                int sv = worldman->GetEventAreaInfo(eos->code)->server;
                saveData->gateListMark[sv][eos->code / 32] &= ~(1 << (eos->code % 32));
            }
            break;
        }
        case 0x5d: {
            ccEvAddItem* eos = (ccEvAddItem*)eot;
            eot += sizeof(ccEvAddItem) / sizeof(signed short);
            if (lv >= 1) {
                ccSpcChar* spc = 0;
                if (lv >= 2 && eos->code && eos->category >= 0 && eos->category < 10) {
                    spc = GetSpc(eos->code);
                }
                if (spc) {
                    ccMenu->AddSpcItem(spc, eos->category, eos->id, eos->num, 0);
                }
                else {
                    saveData->AddItem(eos->code, eos->category, eos->id, eos->num);
                }
            }
            break;
        }
        case 0x5e: {
            ccEvAddItem* eos = (ccEvAddItem*)eot;
            eot += sizeof(ccEvAddItem) / sizeof(signed short);
            if (lv >= 1) {
                if (lv >= 2) {
                    ccMenu->itemNum = (eos->category << 16) | (unsigned short)eos->id;
                    ccMenu->openReqNum = 29;
                    ccMenu->mode = 0;
                    ccMenu->firstTime = 1;
                    ccBreathThread(1);
                    while (ccMenu->CheckMenuType() != -1) {
                        ccBreathThread(1);
                    }
                    ccMenu->panelStatus = 3;
                }
                else {
                    saveData->AddItem(eos->code, eos->category, eos->id, eos->num);
                }
            }
            break;
        }
        case 0x5f: {
            ccEvAddItem* eos = (ccEvAddItem*)eot;
            eot += sizeof(ccEvAddItem) / sizeof(signed short);
            if (lv >= 1) {
                saveData->DelItem(eos->code, eos->category, eos->id, eos->num);
            }
            break;
        }
        case 0x60: {
            ccEvAddGold* eos = (ccEvAddGold*)eot;
            eot += sizeof(ccEvAddGold) / sizeof(signed short);
            if (lv >= 1) {
                ccSpcParam* ch = &saveData->spcParam[eos->code];
                ch->base.gold += eos->num;
                if (ch->base.gold > 9999999) {
                    ch->base.gold = 9999999;
                }
                else if (ch->base.gold < 0) {
                    ch->base.gold = 0;
                }
            }
            break;
        }
        case 0xa7: {
            ccEvDtItem* eos = (ccEvDtItem*)eot;
            eot += sizeof(ccEvDtItem) / sizeof(signed short);
            if (lv >= 1) {
                if (lv >= 2) {
                    ccSeOn(74);
                    char str0[64];
                    char str1[8];
                    str0[0] = 0;
                    switch (eos->type) {
                    case 0:
                        strcpy(str0, bookWallPaperAdd);
                        break;
                    case 1:
                        strcpy(str0, bookBgmAdd);
                        break;
                    case 2:
                        strcpy(str0, bookMovieAdd);
                        break;
                    }
                    dec2sjis(eos->id, str1, 3, 0);
                    strcat(str0, str1);
                    strcat(str0, bookItemAddMsg);
                    DispInfo(str0, 0, 0);
                }
                int dtid = eos->id - 1;
                if (dtid < 0) {
                    dtid = 0;
                }
                switch (eos->type) {
                case 0:
                    saveData->dtWallpaperList[dtid / 32] |= 1 << (dtid % 32);
                    break;
                case 1:
                    saveData->dtBgmList[dtid / 32] |= 1 << (dtid % 32);
                    break;
                case 2:
                    saveData->dtStrList[dtid / 32] |= 1 << (dtid % 32);
                    break;
                }
            }
            break;
        }
        case 0x61: {
            if (lv >= 2) {
                ccMenu->interNoiz = 2;
            }
            break;
        }
        case 0x62: {
            if (lv >= 2) {
                ccMenu->interNoiz = 1;
            }
            break;
        }
        case 0x63: {
            if (lv >= 2) {
                ccMenu->interNoiz = 3;
            }
            break;
        }
        case 0x64: {
            ccEvScene* eos = (ccEvScene*)eot;
            eot += sizeof(ccEvScene) / sizeof(signed short);
            if (lv >= 2) {
                game->ChangeScene(eos->area, eos->town, eos->field, eos->dungeon, eos->floor, eos->block);
            }
            break;
        }
        case 0x65: {
            ccEvChangeReq* eos = (ccEvChangeReq*)eot;
            eot += sizeof(ccEvChangeReq) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->num == 5) {
                    game->ChangeRequest(5, 8);
                    game->ChangeArea(0, saveData->lastTown);
                }
                else {
                    game->ChangeRequest(eos->num, 7);
                }
            }
            break;
        }
        case 0x73: {
            ccEvNum* eos = (ccEvNum*)eot;
            eot += sizeof(ccEvNum) / sizeof(signed short);
            if (lv >= 1) {
                if (eos->num) {
                    saveData->crisis = 1;
                }
                else {
                    saveData->crisis = 0;
                }
            }
            break;
        }
        case 0x71: {
            ccEvFrameRate* eos = (ccEvFrameRate*)eot;
            eot += sizeof(ccEvFrameRate) / sizeof(signed short);
            if (lv >= 2) {
                ccSys->SetFrameRate(eos->rate);
            }
            break;
        }
        case 0x72: {
            ccEvOverlay* eos = (ccEvOverlay*)eot;
            eot += sizeof(ccEvOverlay) / sizeof(signed short);
            if (lv >= 2) {
                switch (eos->num) {
                case 0:
                    ccLoadOverlay(1, "cdrom0:\\DATA\\DEMO.PRG");
                    break;
                case 1:
                    ccLoadOverlay(1, "cdrom0:\\DATA\\DESKTOP.PRG");
                    break;
                case 2:
                    ccLoadOverlay(1, "cdrom0:\\DATA\\TOPPAGE.PRG");
                    break;
                case 3:
                    ccLoadOverlay(1, "cdrom0:\\DATA\\GCMN.PRG");
                    break;
                }
            }
            break;
        }
        case 0x74: {
            ccEvSetPoint* eos = (ccEvSetPoint*)eot;
            eot += sizeof(ccEvSetPoint) / sizeof(signed short);
            if (lv >= 2) {
                SetEventPoint(eos->floor, eos->block, eos->evnum);
            }
            break;
        }
        case 0x75: {
            ccEvSetPos* eos = (ccEvSetPos*)eot;
            eot += sizeof(ccEvSetPos) / sizeof(signed short);
            if (lv >= 2) {
                sceVu0FVECTOR pos;
                pos[0] = 10.0f * eos->pos[0];
                pos[1] = 10.0f * eos->pos[1];
                pos[2] = 10.0f * eos->pos[2];
                pos[3] = 1.0f;
                SetEventPos(eos->floor, eos->block, eos->posnum, DEG2RAD(eos->dirc), pos);
            }
            break;
        }
        case 0x76: {
            ccEvAreaCodeAdd* eos = (ccEvAreaCodeAdd*)eot;
            eot += sizeof(ccEvAreaCodeAdd) / sizeof(signed short);
            if (lv >= 2) {
                switch (eos->code) {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                    if (game->GetArea()) {
                        worldman->Quit();
                    }
                    worldman->eventAreaNumber = eos->code;
                    break;
                default: {
                    WORDPARAM* a = worldman->GetWordParamFromEvCode(eos->code, 0);
                    WORDPARAM* b = worldman->GetWordParamFromEvCode(eos->code, 1);
                    WORDPARAM* c = worldman->GetWordParamFromEvCode(eos->code, 2);
                    worldman->SimGenerateCode(a->ID, b->ID, c->ID);
                    break;
                }
                }
            }
            break;
        }
        case 0x77: {
            if (lv >= 2) {
                operateSet = -1;
                operateTarget = 0;
            }
            break;
        }
        case 0x78: {
            if (lv >= 2) {
                areaCodeSet[0] = -1;
                areaCodeSet[1] = -1;
                areaCodeSet[2] = -1;
            }
            break;
        }
        case 0x79: {
            if (lv >= 2) {
                ccMenu->mapStatus = 1;
            }
            break;
        }
        case 0x7a: {
            if (lv >= 2) {
                ccSeOn(97);
                while (!worldman->ShowMap()) {
                    ccBreathThread(1);
                }
            }
            break;
        }
        case 0x7b: {
            if (lv >= 2) {
                ccSeOn(228);
                sceVu0FVECTOR pos;
                sceVu0CopyVector(pos, cmndTarget->pos);
                effRemoveTrap(pos, -1, -1);
                ccBreathThread(20);
                cmndTarget->EntryAffect(plw.pw, 12, 0, 0, 0);
            }
            break;
        }
        case 0x7c: {
            ccEvAreaCodeAdd* eos = (ccEvAreaCodeAdd*)eot;
            eot += sizeof(ccEvAreaCodeAdd) / sizeof(signed short);
            if (lv < 2 && lv > 0) {
                WORDPARAM* a = worldman->GetWordParamFromEvCode(eos->code, 0);
                WORDPARAM* b = worldman->GetWordParamFromEvCode(eos->code, 1);
                WORDPARAM* c = worldman->GetWordParamFromEvCode(eos->code, 2);
                worldman->SimGenerateCode(a->ID, b->ID, c->ID);
                EVENTAREA_INFO* info = worldman->GetEventAreaInfo(eos->code);
                saveData->protectArea[eos->code / 32] |= 1 << (eos->code % 32);
                if (info->protect[1]) {
                    saveData->DelItem(0, 15, info->protect[0], info->protect[1]);
                }
                if (info->protect[3]) {
                    saveData->DelItem(0, 15, info->protect[2], info->protect[3]);
                }
                if (info->protect[5]) {
                    saveData->DelItem(0, 15, info->protect[4], info->protect[5]);
                }
                if (info->protect[7]) {
                    saveData->DelItem(0, 15, info->protect[6], info->protect[7]);
                }
            }
            break;
        }
        case 0x7d: {
            ccEvTown* eos = (ccEvTown*)eot;
            eot += sizeof(ccEvTown) / sizeof(signed short);
            if (lv >= 1) {
                saveData->townMoveFlag |= 1 << eos->town;
            }
            break;
        }
        case 0x7e: {
            if (lv >= 1) {
                saveData->plcol = 1;
                saveData->AddSkill(0, 2);
            }
            break;
        }
        case 0x7f: {
            if (lv >= 2) {
                worldman->GoPrevRoom();
            }
            break;
        }
        case 0x80: {
            ccEvRoomBan* eos = (ccEvRoomBan*)eot;
            eot += sizeof(ccEvRoomBan) / sizeof(signed short);
            if (lv >= 1) {
                saveData->SetAreaBan(eos->field, eos->dungeon, eos->floor, eos->block);
            }
            break;
        }
        case 0x81: {
            ccEvRoomBan* eos = (ccEvRoomBan*)eot;
            eot += sizeof(ccEvRoomBan) / sizeof(signed short);
            if (lv >= 1) {
                saveData->ClearAreaBan(eos->field, eos->dungeon, eos->floor, eos->block);
            }
            break;
        }
        case 0x82: {
            ccEvRoom* eos = (ccEvRoom*)eot;
            eot += sizeof(ccEvRoom) / sizeof(signed short);
            if (lv >= 2) {
                worldman->RoomSelect(eos->floor, eos->block);
            }
            break;
        }
        case 0x83: {
            ccEvPointNum* eos = (ccEvPointNum*)eot;
            eot += sizeof(ccEvPointNum) / sizeof(signed short);
            if (lv >= 2) {
                for (int i = 0; i < 16; i++) {
                    ccEvPoint* p = &evPoint[i];
                    if (p->evnum == eos->num) {
                        worldman->RoomSelect(p->floor, p->block);
                        break;
                    }
                }
            }
            break;
        }
        case 0x84: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv >= 2) {
                if (!holdTscb) {
                    holdTscb = ccStartThread((void (*)(void*))ccThEvHold, 33, 0x800);
                    if (holdTscb) {
                        holdTscb->param[0] = eos->type;
                        holdTscb->param[1] = eos->code;
                    }
                }
            }
            break;
        }
        case 0x85: {
            if (lv >= 2) {
                if (holdTscb) {
                    ccDeleteThread(holdTscb);
                    holdTscb = 0;
                }
            }
            break;
        }
        case 0x87: {
            ccEvSpcCol* eos = (ccEvSpcCol*)eot;
            eot += sizeof(ccEvSpcCol) / sizeof(signed short);
            if (lv >= 2) {
                for (int i = 0; i < 5; i++) {
                    if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                        ccSpcChar* ch = ccSpcManager.registry[i].charPtr;
                        if (ch) {
                            ch->affectColorFix = 1;
                            ch->affectColor = eos->r | (eos->b << 16) | (eos->g << 8);
                            ch->affectColorRate = eos->rate;
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 0x88: {
            ccEvMember* eos = (ccEvMember*)eot;
            eot += sizeof(ccEvMember) / sizeof(signed short);
            if (lv >= 2) {
                for (int i = 0; i < 5; i++) {
                    if (eos->code == RegistryIDOf(&ccSpcManager, i)) {
                        ccSpcChar* ch = ccSpcManager.registry[i].charPtr;
                        if (ch) {
                            ch->affectColorFix = 0;
                            ch->affectColor = 0;
                            ch->affectColorRate = 0;
                        }
                        break;
                    }
                }
            }
            break;
        }
        case 0x89: {
            ccEvPiroCol* eos = (ccEvPiroCol*)eot;
            eot += sizeof(ccEvPiroCol) / sizeof(signed short);
            if (lv >= 2) {
                ccEvMsgData** table;
                ccEvMsgData* sm;
                if (saveData->parodyFlag) {
                    table = evMsgTblp[grp / 50];
                }
                else {
                    table = evMsgTbl[grp / 50];
                }
                sm = table[grp % 50];
                ccSpcChar* ch = 0;
                for (int i = 0; i < 5; i++) {
                    if (RegistryIDOf(&ccSpcManager, i) == 8) {
                        ch = ccSpcManager.registry[i].charPtr;
                        break;
                    }
                }
                if (ch) {
                    switch (saveData->eventStatus[1]) {
                    case 0:
                        ch->affectColorFix = 0;
                        ch->affectColor = 0;
                        ch->affectColorRate = 0;
                        break;
                    case 1:
                        scFadeDef->EntryFlash(8, 0x602080ff, 0.0f, 0.0f, 512.0f, 384.0f);
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x2080ff;
                        ch->affectColorRate = 65;
                        ccBreathThread(5);
                    case 2:
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x2080ff;
                        ch->affectColorRate = 65;
                        break;
                    case 3:
                        ccSeOn(74);
                        DispInfo(ccKanjiStrSeparate(sm[saveData->eventStatus[24]].str, 0), 0, 0);
                        scFadeDef->EntryFlash(8, 0x608080ff, 0.0f, 0.0f, 512.0f, 384.0f);
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x8080ff;
                        ch->affectColorRate = 65;
                        ccBreathThread(5);
                    case 4:
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x8080ff;
                        ch->affectColorRate = 65;
                        break;
                    case 5:
                        ccSeOn(74);
                        DispInfo(ccKanjiStrSeparate(sm[saveData->eventStatus[24]].str, 0), 0, 0);
                        scFadeDef->EntryFlash(8, 0x6000ffff, 0.0f, 0.0f, 512.0f, 384.0f);
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x40c8ff;
                        ch->affectColorRate = 65;
                        ccBreathThread(5);
                    case 6:
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x40c8ff;
                        ch->affectColorRate = 65;
                        break;
                    case 7: {
                        ccSeOn(74);
                        DispInfo(ccKanjiStrSeparate(sm[saveData->eventStatus[24]].str, 0), 0, 0);
                        scFadeDef->EntryFlash(8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f);
                        int cnt = 1;
                        for (int i = 0; i < 13; i++) {
                            if (i & 1) {
                                for (int j = 0; j <= cnt; j++) {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x2080ff;
                                    ch->affectColorRate = (65.0f * j) / cnt;
                                    ccBreathThread(1);
                                }
                            }
                            else {
                                for (int j = cnt; j >= 0; j--) {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x2080ff;
                                    ch->affectColorRate = (65.0f * j) / cnt;
                                    ccBreathThread(1);
                                }
                            }
                            cnt++;
                        }
                        break;
                    }
                    case 8:
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x2080ff;
                        ch->affectColorRate = 65;
                        break;
                    case 9: {
                        int col;
                        switch (eos->code) {
                        case 0:
                            ccSeOn(74);
                            DispInfo(ccKanjiStrSeparate(sm[saveData->eventStatus[24]].str, 0), 0, 0);
                            scFadeDef->EntryFlash(8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f);
                            break;
                        case 1:
                            col = 0x2080ff;
                            break;
                        case 2:
                            col = 0x8080ff;
                            break;
                        case 3:
                            col = 0x204070;
                            break;
                        case 4:
                            col = 0xff;
                            break;
                        case 5:
                            scFadeDef->EntryFlash(20, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f);
                            ch->affectColorFix = 0;
                            ch->affectColor = 0;
                            ch->affectColorRate = 0;
                            break;
                        }
                        if (eos->code != 0 && eos->code != 5) {
                            scFadeDef->EntryFlash(8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f);
                            for (int i = 6; i >= 0; i--) {
                                ch->affectColorFix = 1;
                                ch->affectColor = col;
                                ch->affectColorRate = (65.0f * i) / 6.0f;
                                ccBreathThread(1);
                            }
                            for (int i = 0; i < 7; i++) {
                                ch->affectColorFix = 1;
                                ch->affectColor = col;
                                ch->affectColorRate = (65.0f * i) / 6.0f;
                                ccBreathThread(1);
                            }
                        }
                        break;
                    }
                    case 10:
                        ch->affectColorFix = 0;
                        ch->affectColor = 0;
                        ch->affectColorRate = 0;
                        break;
                    case 11: {
                        scFadeDef->EntryFlash(8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f);
                        int cnt = 1;
                        for (int i = 0; i < 13; i++) {
                            if (i & 1) {
                                for (int j = 0; j <= cnt; j++) {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x2080ff;
                                    ch->affectColorRate = (65.0f * j) / cnt;
                                    ccBreathThread(1);
                                }
                            }
                            else {
                                for (int j = cnt; j >= 0; j--) {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x2080ff;
                                    ch->affectColorRate = (65.0f * j) / cnt;
                                    ccBreathThread(1);
                                }
                            }
                            cnt++;
                        }
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x2080ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    case 12: {
                        scFadeDef->EntryFlash(8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f);
                        int cnt = 1;
                        for (int i = 0; i < 13; i++) {
                            if (i & 1) {
                                for (int j = 0; j <= cnt; j++) {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x8080ff;
                                    ch->affectColorRate = (65.0f * j) / cnt;
                                    ccBreathThread(1);
                                }
                            }
                            else {
                                for (int j = cnt; j >= 0; j--) {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x8080ff;
                                    ch->affectColorRate = (65.0f * j) / cnt;
                                    ccBreathThread(1);
                                }
                            }
                            cnt++;
                        }
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x8080ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    case 13: {
                        scFadeDef->EntryFlash(8, 0x60ffffff, 0.0f, 0.0f, 512.0f, 384.0f);
                        int cnt = 1;
                        for (int i = 0; i < 13; i++) {
                            if (i & 1) {
                                for (int j = 0; j <= cnt; j++) {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x40c8ff;
                                    ch->affectColorRate = (65.0f * j) / cnt;
                                    ccBreathThread(1);
                                }
                            }
                            else {
                                for (int j = cnt; j >= 0; j--) {
                                    ch->affectColorFix = 1;
                                    ch->affectColor = 0x40c8ff;
                                    ch->affectColorRate = (65.0f * j) / cnt;
                                    ccBreathThread(1);
                                }
                            }
                            cnt++;
                        }
                        ch->affectColorFix = 1;
                        ch->affectColor = 0x40c8ff;
                        ch->affectColorRate = 65;
                        break;
                    }
                    }
                }
            }
            break;
        }
        case 0x8a: {
            ccEvExecStatus* eos = (ccEvExecStatus*)eot;
            eot += sizeof(ccEvExecStatus) / sizeof(signed short);
            if (lv >= 1) {
                SetEventStatus(saveData, eos->index, eos->num);
            }
            break;
        }
        case 0x8b: {
            ccEvExecStatus* eos = (ccEvExecStatus*)eot;
            eot += sizeof(ccEvExecStatus) / sizeof(signed short);
            if (lv >= 1) {
                SetEventStatus(saveData, eos->index, EventStatus(saveData, eos->index) + eos->num);
            }
            break;
        }
        case 0x8c: {
            ccEvExecStatus* eos = (ccEvExecStatus*)eot;
            eot += sizeof(ccEvExecStatus) / sizeof(signed short);
            if (lv >= 1) {
                SetEventStatus(saveData, eos->index, EventStatus(saveData, eos->index) - eos->num);
            }
            break;
        }
        case 0x8d: {
            ccEvAreaCodeAdd* eos = (ccEvAreaCodeAdd*)eot;
            eot += sizeof(ccEvAreaCodeAdd) / sizeof(signed short);
            if (lv >= 1) {
                saveData->protectArea[eos->code / 32] |= 1 << (eos->code % 32);
            }
            break;
        }
        case 0x8e: {
            ccEvTalkNum* eos = (ccEvTalkNum*)eot;
            eot += sizeof(ccEvTalkNum) / sizeof(signed short);
            if (lv >= 1) {
                int tn = eos->num;
                if (eos->code == 1 && saveData->parodyFlag) {
                    tn = 0;
                }
                saveData->talkNum[eos->code] = tn;
            }
            break;
        }
        case 0x8f: {
            if (lv >= 2) {
                registNpcNum = 16;
            }
            break;
        }
        case 0x90: {
            ccEvMarker2Pos* eos = (ccEvMarker2Pos*)eot;
            eot += sizeof(ccEvMarker2Pos) / sizeof(signed short);
            if (lv >= 2) {
                ccDummyPosRotChunk* dmy;
                switch (game->GetArea()) {
                case 0:
                    dmy = EventMarker(markerEvTbl[eos->marker]);
                    break;
                case 1:
                    if (game->GetField()) {
                        dmy = (ccDummyPosRotChunk*)worldman->eventmap->ccs->GetChunkAdrsF(markerEvTbl[eos->marker], 0);
                    }
                    else {
                        asm {
                            sw zero, 0(zero)
                            nop
                        }
                    }
                    break;
                case 2:
                    dmy = (ccDummyPosRotChunk*)worldman->dungeon[game->GetDungeon()]->ccs->GetChunkAdrsF(markerEvTbl[eos->marker], 0);
                    break;
                }
                SetEventPos(game->GetFloor(), game->GetBlock(), eos->posnum, dmy->rot[2], dmy->pos);
            }
            break;
        }
        case 0x91: {
            ccEvFade* eos = (ccEvFade*)eot;
            eot += sizeof(ccEvFade) / sizeof(signed short);
            if (lv >= 2) {
                eventMng->fadeNum = ccMenu->menuFade->EntryFade(eos->cnt, 0, eos->alpha << 24, 0.0f, 0.0f, 512.0f, 448.0f);
            }
            break;
        }
        case 0x92: {
            ccEvFade* eos = (ccEvFade*)eot;
            eot += sizeof(ccEvFade) / sizeof(signed short);
            if (lv >= 2) {
                ccMenu->menuFade->ContinueFade(eventMng->fadeNum, eos->cnt, eos->alpha << 24);
            }
            break;
        }
        case 0x93: {
            if (lv >= 2) {
                game->pauseFlag = 1;
                dtMenu->forbid = 1;
                ccSleepAllThread();
                ccTscb* tscb = ccStartThread(ccThStaffRoll, 33, 0x800);
                tscb->param[0] = 0;
                while (!tscb->param[0]) {
                    ccBreathThread(1);
                }
                ccDeleteThread(tscb);
                ccBreathThread(30);
                game->pauseFlag = 0;
                ccSys->SetFrameRate(2);
                if (!saveData->parodyFlag) {
                    dtMenu->openReqNum = 8;
                    ccBreathThread(1);
                    while (dtMenu->CheckMenuType() != -1) {
                        ccBreathThread(1);
                    }
                }
                ccSndBgmCtrl();
                ccBreathThread(1);
                ccWakeAllThread();
                dtMenu->forbid = 0;
            }
            break;
        }
        case 0x94: {
            if (lv >= 2) {
                if (!saveData->parodyFlag) {
                    saveData->clearFlag++;
                }
            }
            break;
        }
        case 0x95: {
            ccEvExecFriendship* eos = (ccEvExecFriendship*)eot;
            eot += sizeof(ccEvExecFriendship) / sizeof(signed short);
            if (lv >= 1) {
                saveData->AddFriendship(eos->code, eos->num);
            }
            break;
        }
        case 0x96: {
            ccEvMenuReq* eos = (ccEvMenuReq*)eot;
            eot += sizeof(ccEvMenuReq) / sizeof(signed short);
            if (lv >= 2) {
                ccMenu->openReqNum = eos->num;
                ccMenu->mode = 1;
                ccMenu->firstTime = 1;
                ccBreathThread(2);
                while (ccMenu->CheckMenuType() != -1) {
                    ccBreathThread(1);
                }
            }
            break;
        }
        case 0x97: {
            if (lv >= 2) {
                ccSpcConditionEffectON();
            }
            break;
        }
        case 0x98: {
            if (lv >= 2) {
                ccSpcConditionEffectOFF();
            }
            break;
        }
        case 0x99: {
            if (lv >= 2) {
                ccMenu->panelStatus = 1;
                ccMenu->targetForbid = 0;
                cmndTargetFix = 1;
                ccEnemy* ene = (ccEnemy*)cmndTarget;
                ene->entParam.param[2] = 0;
                while (!cmndTarget->condition.dead) {
                    ccBreathThread(1);
                    if (!ccSkillCheck(plw.pw)) {
                        if (ccSys->pad[0].push & saveData->assignPADok) {
                            ccSkillRequest(plw.pw, cmndTarget, 1);
                            ccMenu->plAttack = 1;
                        }
                        else {
                            ccMenu->plAttack = 0;
                        }
                    }
                }
                cmndTargetFix = 0;
                ccMenu->plAttack = 0;
                ccMenu->panelStatus = 3;
                ccMenu->mapStatus = 3;
            }
            break;
        }
        case 0x9a: {
            ccEvNum* eos = (ccEvNum*)eot;
            eot += sizeof(ccEvNum) / sizeof(signed short);
            if (lv >= 2) {
                if (eos->num) {
                    ccMenu->targetForbid = 1;
                }
                else {
                    ccMenu->targetForbid = 0;
                }
            }
            break;
        }
        case 0x9b: {
            ccEvNum* eos = (ccEvNum*)eot;
            eot += sizeof(ccEvNum) / sizeof(signed short);
            if (lv >= 1) {
                saveData->lastTown = eos->num;
            }
            break;
        }
        case 0x9c: {
            if (lv >= 2) {
                NameEntry_Control* nameEntry = new NameEntry_Control;
                int flg = 0;
                while (!flg) {
                    ccBreathThread(1);
                    flg = nameEntry->Main();
                }
                ccBreathThread(2);
                delete nameEntry;
            }
            break;
        }
        case 0x9d: {
            if (lv >= 2) {
                ccMenu->forbid = 1;
                ccMenu->targetForbid = 1;
                ccMenu->panelStatus = 3;
                ccMenu->mapStatus = 3;
                while (ccCheckGtHackAnm()) {
                    ccBreathThread(1);
                }
                ccMenu->forbid = 0;
                ccMenu->targetForbid = 0;
                ccMenu->panelStatus = 1;
                ccMenu->mapStatus = 1;
            }
            break;
        }
        case 0x9e: {
            if (lv >= 2) {
                worldman->dungeon[game->GetDungeon()]->OpenDoor(game->GetFloor(), game->GetBlock());
            }
            break;
        }
        case 0x9f: {
            if (lv >= 2) {
                worldman->dungeon[game->GetDungeon()]->CloseDoor2(game->GetFloor(), game->GetBlock());
            }
            break;
        }
        case 0xa0: {
            ccEvSoundCtrl* eos = (ccEvSoundCtrl*)eot;
            eot += sizeof(ccEvSoundCtrl) / sizeof(signed short);
            if (lv >= 2) {
                ccSndEvRequest(eos->cmd, eos->param0, eos->param1, eos->param2);
            }
            break;
        }
        case 0xa1: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv >= 2) {
                ccChar* ch = 0;
                int t = 1 << eos->type;
                if (t & 4) {
                    ch = GetSpc(eos->code);
                }
                else if (t & 0x18) {
                    ch = GetNpc(eos->code);
                }
                else if (t & 0x60) {
                    ch = GetEnemy(eos->code);
                }
                if (ch) {
                    ch->transDist = 0;
                }
            }
            break;
        }
        case 0xa2: {
            ccEvTarget* eos = (ccEvTarget*)eot;
            eot += sizeof(ccEvTarget) / sizeof(signed short);
            if (lv >= 2) {
                ccChar* ch = 0;
                int t = 1 << eos->type;
                if (t & 4) {
                    ch = GetSpc(eos->code);
                }
                else if (t & 0x18) {
                    ch = GetNpc(eos->code);
                }
                else if (t & 0x60) {
                    ch = GetEnemy(eos->code);
                }
                if (ch) {
                    ch->transDist = 1;
                }
            }
            break;
        }
        case 0xa3: {
            if (lv >= 2) {
                game->inBattleDist = -1.0f;
                AddOperate(14, 0, 0);
            }
            break;
        }
        }
    }
    if (fset) {
        saveData->eventFlag[grp] |= 1L << ev;
    }
    status = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/evmng", Execute__7ccEventFRPsiii);
#endif

void ccEvent::MenuBan()
{
    int i;

    puppetShow = 1;
    dneFlag = 1;
    normalCamID = checkCameraID();
    SetForbid(1, ccMenu);
    SetTargetForbid(1, ccMenu);
    SetPanelStatus(0, ccMenu);
    SetMapStatus(0, ccMenu);
    ccStoreSpcCondition();
    for (i = 0; i < 3; i++) {
        ccSpcChar* ch = (ccSpcChar*)ccPartyManager.memberChar[i];
        if (ch) {
            spcMode[i] = ch->ai->manualSW;
            ch->ManualModeAI(1);
            ch->ai->SetRemoteCmd(0);
        }
    }
    ccSpcConditionEffectOFF();
    for (i = 0; i < 5; i++) {
        ccSpcChar* ch = ccSpcManager.registry[i].charPtr;
        if (ch) {
            ccDeleteCmnd(ch);
            ch->ClearCondition((ccSpcParam*)ch->personality);
            ch->transDist = 0;
        }
    }
}

void ccEvent::MenuClr()
{
    int i;

    puppetShow = 0;
    dneFlag = 0;
    SetForbid(0, ccMenu);
    SetTargetForbid(0, ccMenu);
    SetPanelStatus(1, ccMenu);
    SetMapStatus(1, ccMenu);
    for (i = 0; i < 5; i++) {
        ccSpcChar* ch = ccSpcManager.registry[i].charPtr;
        if (ch) {
            if (ch->actNum != 14) {
                ccEntryCmnd(ch);
            }
            ccRestoreSpcCondition(ch);
            ch->ConditionAdjustment();
            ch->transDist = 1;
            ch->skillID = 0;
            ch->skillStatus = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        ccSpcChar* ch = (ccSpcChar*)ccPartyManager.memberChar[i];
        if (ch) {
            if (game->area == 0) {
                if (spcMode[i]) {
                    ch->ManualModeAI(1);
                }
                else {
                    ch->ai->manualSW = 0;
                }
                if (i == 0) {
                    ch->ai->manualSW = 0;
                }
            }
            else {
                ch->ai->manualSW = 0;
            }
        }
    }
    ccSpcConditionEffectON();
    menuClrWait = 2;
}

#ifdef NON_MATCHING
void ccEvent::DispInfo(char* str0, char* str1, char* str2)
{
    int i;
    ccLayer* msgLayer;

    i = eventMng->enablePhase;
    if (i >= 4) {
        i = GameStatus(game);
        if (i == 2 || i == 3) {
            while (dtMenu->CheckMenuType() != -1 && dtMenu->CheckMenuType() != 7) {
                ccBreathThread(1);
            }
            if (dtMenu->menu == -1) {
                dtMenu->openReqNum = 7;
            }
            ccMsg->ChangeInfo(str0, str1, str2, 0, -1, -1);
            ccBreathThread(5);
            while (!ccMsg->Check(0)) {
                ccBreathThread(1);
            }
            ccMsg->Close();
            SetExternFlag(dtMenu, 1);
        }
        else {
            while (ccMenu->CheckMenuType() != -1) {
                ccBreathThread(1);
            }
            ccMsg->ChangeInfo(str0, str1, str2, 0, -1, -1);
            ccBreathThread(5);
            while (!ccMsg->Check(0)) {
                ccBreathThread(1);
            }
            ccMsg->Close();
        }
        ccBreathThread(10);
        return;
    }
    msgLayer = new ccLayer(242, 0);
    SetFrameOf(msgLayer, 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
    ccInitMenuWindow(msgLayer);
    ccMsg = new ccMessage;
    ccMsg->layer = msgLayer;
    ccMsg->ChangeInfo(str0, str1, str2, 0, -1, -1);
    for (i = 0; i < 10; i++) {
        ccBreathThread(1);
        ccLayer::active = msgLayer;
        ccMsg->Disp();
        menuWin->Trans();
    }
    while (!ccMsg->Check(0)) {
        ccBreathThread(1);
        ccLayer::active = msgLayer;
        ccMsg->Disp();
        menuWin->Trans();
    }
    for (i = 0; i < 8; i++) {
        ccBreathThread(1);
        ccLayer::active = msgLayer;
        ccMsg->Disp();
        menuWin->Trans();
    }
    ccBreathThread(2);
    delete ccMsg;
    delete menuWin;
    delete msgLayer;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/evmng", DispInfo__7ccEventFPcPcPc);
#endif

ccSpcChar* ccEvent::GetSpc(int code)
{
    ccSpcChar* ch;

    ch = 0;
    if (code >= 0) {
        for (int i = 0; i < 5; i++) {
            if (code == ccSpcManager.registry[i].id) {
                ch = ccSpcManager.registry[i].charPtr;
                break;
            }
        }
    }
    else {
        int n = -code;
        code = ccPartyManager.memberID[n];
        if (code >= 0) {
            for (int i = 0; i < 5; i++) {
                if (code == ccSpcManager.registry[i].id) {
                    ch = ccSpcManager.registry[i].charPtr;
                    break;
                }
            }
        }
    }
    return ch;
}

ccEntryObj* ccEvent::GetNpc(int code)
{
    ccEntryObj* ch;
    ccEntryObj* ret;
    int t;
    int i;

    ch = g_entCtrl->npcHead;
    ret = 0;
    if (code == 29 || code == 158) {
        t = 0x10;
    }
    else {
        t = 8;
    }
    for (i = 0; i < g_entCtrl->npcNum; i++) {
        if ((t & ch->base->type) && code == ch->base->id) {
            ret = ch;
            break;
        }
        ch = ch->next;
    }
    return ret;
}

ccEntryObj* ccEvent::GetEnemy(int code)
{
    ccEntryObj* ch;
    ccEntryObj* ret;
    int i;

    ch = g_entCtrl->enHead;
    ret = 0;
    for (i = 0; i < g_entCtrl->enNum; i++) {
        if ((ch->GetBaseParam()->type & 0x60) && code == ch->GetBaseParam()->id) {
            ret = ch;
            break;
        }
        ch = ch->next;
    }
    return ret;
}

int ccEvent::AddTarget(ccEvTarget* e)
{
    int ret = -1;
    for (int i = 0; i < 16; i++) {
        ccEvTarget* t = &target[i];
        if (t->type == e->type && t->code == e->code) {
            return -1;
        }
    }
    for (int i = 0; i < 16; i++) {
        ccEvTarget* t = &target[i];
        if (t->type == -1) {
            t->type = e->type;
            t->code = e->code;
            ret = 0;
            break;
        }
    }
    return ret;
}

void ccEvent::DelTarget(ccEvTarget* e)
{
    int i;
    ccEvTarget* t;

    for (i = 0; i < 16; i++) {
        t = &target[i];
        if (t->type == e->type && t->code == e->code) {
            t->type = -1;
            t->code = -1;
            break;
        }
    }
}

int ccEvent::AddEntry(ccEvEntry* e)
{
    int ret;
    int i;
    ccEvEntry* ent;

    ret = -1;
    for (i = 0; i < 16; i++) {
        ent = &entry[i];
        if (ent->type == -1) {
            ent->type = e->type;
            ent->code = e->code;
            ent->marker = e->marker;
            ent->param = e->param;
            ret = 0;
            break;
        }
    }
    return ret;
}

int ccEvent::AddEntryMc(ccEvEntryMc* e)
{
    int ret;
    int i;
    ccEvEntryMc* ent;

    ret = -1;
    for (i = 0; i < 16; i++) {
        ent = &entryMc[i];
        if (ent->type == -1) {
            ent->type = e->type;
            ent->code = e->code;
            ent->marker = e->marker;
            ent->param = e->param;
            ret = 0;
            break;
        }
    }
    return ret;
}

void ccEvent::AddAreaCode(ccEvAreaCode* e)
{
    for (int i = 0; i < 16; i++) {
        ccEvAreaCode* ac = &areaCode[i];
        if (ac->code == e->code && ac->except == e->except) {
            return;
        }
    }
    for (int i = 0; i < 16; i++) {
        ccEvAreaCode* ac = &areaCode[i];
        if (ac->code < 0) {
            ac->code = e->code;
            ac->except = e->except;
            break;
        }
    }
}

#ifdef NON_MATCHING
void ccEvent::DelAreaCode(ccEvAreaCode* e)
{
    int i;
    ccEvAreaCode* ent;

    for (i = 0; i < 16; i++) {
        ent = &areaCode[i];
        if (ent->code == e->code && ent->except == e->except) {
            ent->code = -1;
            ent->except = -1;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/evmng", DelAreaCode__7ccEventFP12ccEvAreaCode);
#endif

int ccEvent::CheckAreaCode(signed short c0, signed short c1, signed short c2)
{
    int ret;
    int i;
    ccEvAreaCode* t;
    int ac;
    int bc;
    int cc;
    int sv;
    EVENTAREA_INFO* info;
    WORDPARAM* a;
    WORDPARAM* b;
    WORDPARAM* c;

    areaCodeSet[0] = c0;
    areaCodeSet[1] = c1;
    areaCodeSet[2] = c2;
    ret = 1;
    for (i = 0; i < 16; i++) {
        t = &areaCode[i];
        ac = -1;
        bc = -1;
        cc = -1;
        sv = -1;
        if (t->code >= 0) {
            info = worldman->GetEventAreaInfo(t->code);
            a = worldman->GetWordParamFromEvCode(t->code, 0);
            b = worldman->GetWordParamFromEvCode(t->code, 1);
            c = worldman->GetWordParamFromEvCode(t->code, 2);
            ac = a->ID;
            bc = b->ID;
            cc = c->ID;
            sv = info->server;
        }
        if (t->except == 0) {
            if (ac == c0 && bc == c1 && cc == c2 && sv == game->GetServer()) {
                ret = 0;
            }
        }
        else if (t->except == 1) {
            if (ac != c0 || bc != c1 || cc != c2 || sv != game->GetServer()) {
                ret = 0;
            }
        }
    }
    return ret;
}

int ccEvent::CheckOperate(int num, int flag)
{
    int ret;
    ccCharBaseParam* b;
    int i;
    ccEvTarget* t;

    ret = 1;
    if (num >= 0) {
        if (!flag && operateSet < 0) {
            operateSet = num;
        }
        if (operate && (operate & (1 << num))) {
            ret = 0;
        }
        if (num == 9 && cmndTarget) {
            operateTarget = cmndTarget;
            b = operateTarget->GetBaseParam();
            for (i = 0; i < 16; i++) {
                t = EventTarget(this, i);
                if ((b->type & (1 << t->type)) && b->id == t->code) {
                    ret = 0;
                    break;
                }
            }
        }
    }
    return ret;
}

void ccEvent::AddOperate(int num, int except, int sf)
{
    int m0;
    int m1;

    m0 = sf ? OPERATE_SF_FIRST : OPERATE_FIRST;
    m1 = sf ? OPERATE_SF_END : OPERATE_END;
    if (!except) {
        if (num < 0) {
            for (int i = m0; i < m1; i++) {
                operate |= (1 << i);
            }
        }
        else {
            operate |= (1 << num);
        }
    }
    else {
        for (int i = m0; i < m1; i++) {
            if (num != i) {
                operate |= (1 << i);
            }
        }
    }
}

void ccEvent::DelOperate(int num, int except, int sf)
{
    int m0;
    int m1;

    m0 = sf ? OPERATE_SF_FIRST : OPERATE_FIRST;
    m1 = sf ? OPERATE_SF_END : OPERATE_END;
    if (!except) {
        if (num < 0) {
            for (int i = m0; i < m1; i++) {
                operate &= ~(1 << i);
            }
        }
        else {
            operate &= ~(1 << num);
        }
    }
    else {
        for (int i = m0; i < m1; i++) {
            if (num != i) {
                operate &= ~(1 << i);
            }
        }
    }
}

void ccEvent::SetEventPos(int floor, int block, int posnum, float dirc, float* pos)
{
    int i;
    ccEvPos* ep;

    for (i = 0; i < 16; i++) {
        ep = &evPos[i];
        if (ep->posnum < 0) {
            ep->floor = floor;
            ep->block = block;
            ep->posnum = posnum;
            ep->dirc = dirc;
            sceVu0CopyVector(ep->pos, pos);
            ep->pos[3] = 1.0f;
            break;
        }
    }
}

void ccEvent::SetEventPoint(int floor, int block, int evnum)
{
    int i;
    ccEvPoint* ep;

    for (i = 0; i < 16; i++) {
        ep = &evPoint[i];
        if (evPoint[i].evnum < 0) {
            ep->floor = floor;
            ep->block = block;
            ep->evnum = evnum;
            break;
        }
    }
}

#ifdef NON_MATCHING
void ccEvent::CamCtrl()
{
    struct S {
        sceVu0FVECTOR pos;
        sceVu0FVECTOR view;
        sceVu0FVECTOR rot;
        sceVu0FMATRIX m;
    };
    S* s;

    if (cam.vpCtrl == 8) {
        CamzCtrl();
        return;
    }
    if (cam.vpCtrl == 9) {
        CamzInpCtrl();
        return;
    }
    s = (S*)ccSpadAlloc(sizeof(S));
    if (cam.vpCtrl == 1) {
        ccChar* ch = 0;
        int t = 1 << cam.charType;
        if (t & 4) {
            ch = GetSpc(cam.charID);
        }
        else if (t & 0x18) {
            ch = GetNpc(cam.charID);
        }
        else if (t & 0x60) {
            ch = GetEnemy(cam.charID);
        }
        else {
            ch = ccCheckTargetTypeId(t, cam.charID);
        }
        if (!ch) {
            ch = ccPartyManager.memberChar[0];
        }
        sceVu0CopyVector(cam.vpTarget, ch->pos);
        cam.vpTarget[2] += cam.height;
    }
    if (cam.vpRate) {
        sceVu0SubVector(s->view, cam.vpTarget, cam.vp);
        float rate = cam.vpRate;
        s->view[0] /= rate;
        s->view[1] /= rate;
        s->view[2] /= rate;
        sceVu0AddVector(cam.vp, cam.vp, s->view);
        cam.vp[3] = 1.0f;
        cam.vpRate -= 1.0f;
        if (cam.vpRate < 0.0f) {
            cam.vpRate = 0.0f;
        }
    }
    else {
        sceVu0CopyVector(cam.vp, cam.vpTarget);
    }
    sceVu0CopyVector(s->view, cam.vp);
    cameraSetView(s->view, camID);
    switch (cam.cpCtrl) {
    case 3:
        cam.rotTarget[1] += RAD2DEG(cam.cpRate);
        cam.rot[0] = DEG2RAD(cam.rotTarget[0]);
        cam.rot[1] = DEG2RAD(cam.rotTarget[1]);
        cam.dist = cam.distTarget;
        break;
    case 2:
        if (cam.cpRate) {
            {
                float r = DEG2RAD(cam.rotTarget[0]) - cam.rot[0];
                s->rot[0] = r;
                if (r > 3.1415927f) {
                    s->rot[0] = -(6.2831855f - r);
                }
                else if (r < -3.1415927f) {
                    s->rot[0] = 6.2831855f + r;
                }
            }
            {
                float r = DEG2RAD(cam.rotTarget[1]) - cam.rot[1];
                s->rot[1] = r;
                if (r > 3.1415927f) {
                    s->rot[1] = -(6.2831855f - r);
                }
                else if (r < -3.1415927f) {
                    s->rot[1] = 6.2831855f + r;
                }
            }
            s->rot[2] = cam.distTarget - cam.dist;
            float rate = cam.cpRate;
            s->rot[0] /= rate;
            s->rot[1] /= rate;
            s->rot[2] /= rate;
            cam.rot[0] += s->rot[0];
            {
                float r = s->rot[0];
                if (r > 1.5707964f) {
                    s->rot[0] = -(3.1415927f - r);
                }
                else if (r < 1.5707964f) {
                    s->rot[0] = 3.1415927f + r;
                }
            }
            cam.rot[1] += s->rot[1];
            {
                float r = s->rot[1];
                if (r > 1.5707964f) {
                    s->rot[1] = -(3.1415927f - r);
                }
                else if (r < 1.5707964f) {
                    s->rot[1] = 3.1415927f + r;
                }
            }
            cam.dist += s->rot[2];
            cam.cpRate -= 1.0f;
            if (cam.cpRate < 0.0f) {
                cam.cpRate = 0.0f;
            }
        }
        else {
            cam.rot[0] = DEG2RAD(cam.rotTarget[0]);
            cam.rot[1] = DEG2RAD(cam.rotTarget[1]);
            cam.dist = cam.distTarget;
        }
        break;
    case 4:
        break;
    case 5:
        if (camCtrlType) {
            short pow = 0;
            if (ccSys->pad[0].direct & 8) {
                if (ccSys->pad[0].pow[9] > 10) {
                    pow += (ccSys->pad[0].pow[9] - 10) * 2 + 0x180;
                }
                else if (!ccSys->pad[0].pow[9]) {
                    pow += 500;
                }
            }
            if (ccSys->pad[0].direct & 4) {
                if (ccSys->pad[0].pow[8] > 10) {
                    pow += -0x180 - (ccSys->pad[0].pow[8] - 10) * 2;
                }
                else if (!ccSys->pad[0].pow[8]) {
                    pow -= 500;
                }
            }
            if (camRevLR) {
                pow = -pow;
            }
            cam.rot[1] = DEG2RAD(pow + RAD2DEG(cam.rot[1]));
            cam.rot[0] = DEG2RAD(0x5E8);
        }
        else {
            short pow;
            short r;

            pow = 2.0f * sinf(ccSys->pad[0].dircR) * ccSys->pad[0].powR;
            if (camRevLR) {
                pow = -pow;
            }
            cam.rot[1] = DEG2RAD(RAD2DEG(cam.rot[1]) - pow);
            pow = 2.0f * cosf(ccSys->pad[0].dircR) * ccSys->pad[0].powR;
            if (camRevUD) {
                pow = -pow;
            }
            r = RAD2DEG(cam.rot[0]);
            r -= pow;
            if (r < 0x7FFF && r > 0x1FFF) {
                r = 0x1FFF;
            }
            if (r < 0x380) {
                r = 0x380;
            }
            cam.rot[0] = DEG2RAD(r);
        }
        break;
    case 6:
        if (camCtrlType) {
            short pow = 0;
            if (ccSys->pad[0].direct & 8) {
                if (ccSys->pad[0].pow[9] > 10) {
                    pow += (ccSys->pad[0].pow[9] - 10) * 2 + 0x180;
                }
                else if (!ccSys->pad[0].pow[9]) {
                    pow += 500;
                }
            }
            if (ccSys->pad[0].direct & 4) {
                if (ccSys->pad[0].pow[8] > 10) {
                    pow += -0x180 - (ccSys->pad[0].pow[8] - 10) * 2;
                }
                else if (!ccSys->pad[0].pow[8]) {
                    pow -= 500;
                }
            }
            if (camRevLR) {
                pow = -pow;
            }
            cam.rot[1] = DEG2RAD(pow + RAD2DEG(cam.rot[1]));
            cam.rot[0] = DEG2RAD(0x5E8);
            float powUD = ccSys->pad[0].powR * cosf(ccSys->pad[0].dircR);
            if (fabs(powUD) > 64.0) {
                if (powUD > 0.0f) {
                    powUD -= 32.0f;
                }
                else {
                    powUD += 32.0f;
                }
                powUD *= 0.4f;
                if (camRevUD) {
                    powUD = -powUD;
                }
                cam.dist += powUD;
            }
        }
        else {
            short pow;
            short r;

            pow = 2.0f * sinf(ccSys->pad[0].dircR) * ccSys->pad[0].powR;
            if (camRevLR) {
                pow = -pow;
            }
            cam.rot[1] = DEG2RAD(RAD2DEG(cam.rot[1]) - pow);
            pow = 2.0f * cosf(ccSys->pad[0].dircR) * ccSys->pad[0].powR;
            if (camRevUD) {
                pow = -pow;
            }
            r = RAD2DEG(cam.rot[0]);
            r -= pow;
            if (r < 0x7FFF && r > 0x1FFF) {
                r = 0x1FFF;
            }
            if (r < 0x380) {
                r = 0x380;
            }
            cam.rot[0] = DEG2RAD(r);
            if (ccSys->pad[0].direct & saveData->assignPADcamIn) {
                float pow = 30.0f;
                if (ccSys->pad[0].pow[9] > 128) {
                    pow += 0.75f * (ccSys->pad[0].pow[9] - 128);
                }
                else if (!ccSys->pad[0].pow[9]) {
                    pow += 95.25f;
                }
                cam.dist -= pow;
            }
            if (ccSys->pad[0].direct & saveData->assignPADcamOut) {
                float pow = 30.0f;
                if (ccSys->pad[0].pow[11] > 128) {
                    pow += 0.75f * (ccSys->pad[0].pow[11] - 128);
                }
                else if (!ccSys->pad[0].pow[11]) {
                    pow += 95.25f;
                }
                cam.dist += pow;
            }
        }
        if (cam.dist < 280.0f) {
            cam.dist = 280.0f;
        }
        if (cam.dist > 1950.0f) {
            cam.dist = 1950.0f;
        }
        break;
    case 7: {
        short tr1;
        short r0;
        short r1;
        short dv;

        sceVu0CopyVector(s->rot, plw.pw->dirc);
        tr1 = RAD2DEG(s->rot[2]);
        r0 = RAD2DEG(cam.rot[0]);
        r1 = RAD2DEG(cam.rot[1]);
        dv = tr1 - r1;
        if (abs(dv) > 0x5000) {
            if (dv > 0) {
                dv = 0x5000;
            }
            else {
                dv = -0x5000;
            }
        }
        if (abs(dv) < 0x80) {
            if (dv > 0) {
                dv = 0x80;
            }
            else {
                dv = -0x80;
            }
        }
        r1 += (short)(dv >> 2);
        if (abs(tr1 - r1) < 33) {
            r1 = tr1;
        }
        r0 += (short)((0x5E8 - r0) >> 2);
        if (abs(0x5E8 - r0) < 0x80) {
            r0 = 0x5E8;
        }
        cam.rot[0] = DEG2RAD(r0);
        cam.rot[1] = DEG2RAD(r1);
        if (fabs(970.0f - cam.dist) < 4.0) {
            cam.dist = 970.0f;
        }
        cam.dist += 0.25f * (970.0f - cam.dist);
        break;
    }
    }
    if (cam.cpCtrl != 4) {
        ZERO_VECTOR(s->pos);
        s->pos[1] = cam.dist;
        sceVu0UnitMatrix(s->m);
        sceVu0RotMatrixX(s->m, s->m, cam.rot[0]);
        sceVu0RotMatrixZ(s->m, s->m, cam.rot[1]);
        sceVu0ApplyMatrix(s->pos, s->m, s->pos);
        sceVu0AddVector(s->pos, s->view, s->pos);
        cameraSetPos(s->pos, camID);
    }
    sceVu0CopyVector(cam.cp, s->pos);
    cameraGetRot(s->rot, camID);
    cameraSetRot(s->rot, camID);
    ccSys->spadAdrs = (unsigned int)s;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/evmng", CamCtrl__7ccEventFv);
#endif

void ccEvent::CamzCtrl()
{
    struct S {
        sceVu0FVECTOR pos;
        sceVu0FVECTOR view;
    };
    S* s;
    ccEvCamz* lzp;

    s = (S*)ccSpadAlloc(sizeof(S));
    lzp = &cam.zcam[0];
    if (cam.zcam[0].rate) {
        CamzMovMain(lzp);
    }
    else {
        sceVu0CopyVector(lzp->now, lzp->target);
    }
    sceVu0CopyVector(s->view, lzp->now);
    cameraSetView(s->view, camID);
    sceVu0CopyVector(cam.vp, lzp->now);
    lzp = &cam.zcam[1];
    if (cam.zcam[1].rate) {
        CamzMovMain(lzp);
    }
    else {
        sceVu0CopyVector(lzp->now, lzp->target);
    }
    sceVu0CopyVector(s->pos, lzp->now);
    cameraSetPos(s->pos, camID);
    sceVu0CopyVector(cam.cp, lzp->now);
    cameraGetRot(s->pos, camID);
    cameraSetRot(s->pos, camID);
    ccSys->spadAdrs = (unsigned int)s;
}

void ccEvent::CamzMovMain(ccEvCamz* lzp)
{
    struct S {
        sceVu0FVECTOR pos;
    };
    S* s;
    float lper;
    float rate;

    s = (S*)ccSpadAlloc(sizeof(S));
    if (lzp->cnt < lzp->rate) {
        lzp->cnt += 1.0f;
    }
    rate = lzp->rate;
    lper = lzp->cnt / rate;
    switch (lzp->spdType) {
    default:
    case 0:
    case 1:
        sceVu0SubVector(s->pos, lzp->target, lzp->now);
        s->pos[0] /= rate;
        s->pos[1] /= rate;
        s->pos[2] /= rate;
        sceVu0AddVector(lzp->now, lzp->now, s->pos);
        lzp->now[3] = 1.0f;
        if (lzp->spdType != 1) {
            lzp->rate -= 1.0f;
            if (lzp->rate < 0.0f) {
                lzp->rate = 0.0f;
            }
        }
        break;
    case 2:
        lper = sinf(3.1415927f * (0.5f * lper));
        sceVu0SubVector(s->pos, lzp->target, lzp->start);
        s->pos[0] *= lper;
        s->pos[1] *= lper;
        s->pos[2] *= lper;
        sceVu0AddVector(lzp->now, lzp->start, s->pos);
        lzp->now[3] = 1.0f;
        break;
    case 3:
        sceVu0SubVector(s->pos, lzp->target, lzp->start);
        s->pos[0] *= lper;
        s->pos[1] *= lper;
        s->pos[2] *= lper;
        sceVu0AddVector(lzp->now, lzp->start, s->pos);
        lzp->now[3] = 1.0f;
        break;
    }
    ccSys->spadAdrs = (unsigned int)s;
}

void ccEvent::CamzInpCtrl()
{
    struct S {
        sceVu0FVECTOR pos;
        sceVu0FVECTOR view;
    };
    S* s;
    ccEvCamz* lzp;

    s = (S*)ccSpadAlloc(sizeof(S));
    lzp = &cam.zcam[0];
    if (cam.zcam[0].rate) {
        CamzInpMain(lzp);
    }
    else {
        sceVu0CopyVector(lzp->now, lzp->target);
    }
    sceVu0CopyVector(s->view, lzp->now);
    cameraSetView(s->view, camID);
    sceVu0CopyVector(cam.vp, lzp->now);
    lzp = &cam.zcam[1];
    if (cam.zcam[1].rate) {
        CamzInpMain(lzp);
    }
    else {
        sceVu0CopyVector(lzp->now, lzp->target);
    }
    sceVu0CopyVector(s->pos, lzp->now);
    cameraSetPos(s->pos, camID);
    sceVu0CopyVector(cam.cp, lzp->now);
    cameraGetRot(s->pos, camID);
    cameraSetRot(s->pos, camID);
    ccSys->spadAdrs = (unsigned int)s;
}

void ccEvent::CamzInpMain(ccEvCamz* lzp)
{
    float lper0;
    float lper1;
    int lnum;
    float f;
    float i;
    struct S {
        sceVu0FVECTOR p0;
        sceVu0FVECTOR p1;
        sceVu0FVECTOR p2;
        sceVu0FVECTOR p3;
    };
    S* s;

    s = (S*)ccSpadAlloc(sizeof(S));
    if (lzp->cnt < lzp->rate) {
        lzp->cnt += 1.0f;
    }
    lper0 = lzp->cnt / lzp->rate;
    lper1 = (lzp->inpNum - 1) * lper0;
    f = modff(lper1, &i);
    lnum = (int)i;
    switch (lzp->spdType) {
    case 4:
        lnum--;
        if (lnum < 0) {
            lnum = 0;
        }
        if (lnum > lzp->inpNum - 4) {
            lnum = lzp->inpNum - 4;
        }
        i = lnum;
        lper1 -= i;
        lper1 /= 3.0f;
        eneSplineB(lzp->now, lzp->inpPos[lnum], lzp->inpPos[lnum + 1], lzp->inpPos[lnum + 2], lzp->inpPos[lnum + 3], lper1);
        break;
    default:
    case 5:
        lnum--;
        if (lnum < 0) {
            float* p1 = lzp->inpPos[1];
            float* p2 = lzp->inpPos[2];

            sceVu0SubVector(s->p0, p1, p2);
            sceVu0AddVector(s->p0, s->p0, p1);
            sceVu0CopyVector(s->p1, lzp->inpPos[0]);
            sceVu0CopyVector(s->p2, p1);
            sceVu0CopyVector(s->p3, p2);
        }
        else if (lnum > lzp->inpNum - 4) {
            i = 1.0f + lnum;
            lper1 -= i;
            sceVu0CopyVector(s->p0, lzp->inpPos[lnum]);
            sceVu0CopyVector(s->p1, lzp->inpPos[lnum + 1]);
            sceVu0CopyVector(s->p2, lzp->inpPos[lnum + 2]);
            sceVu0SubVector(s->p3, lzp->inpPos[lnum + 1], lzp->inpPos[lnum + 2]);
            sceVu0AddVector(s->p3, s->p3, lzp->inpPos[lnum + 2]);
        }
        else {
            i = 1.0f + lnum;
            lper1 -= i;
            sceVu0CopyVector(s->p0, lzp->inpPos[lnum]);
            sceVu0CopyVector(s->p1, lzp->inpPos[lnum + 1]);
            sceVu0CopyVector(s->p2, lzp->inpPos[lnum + 2]);
            sceVu0CopyVector(s->p3, lzp->inpPos[lnum + 3]);
        }
        eneSplineH(lzp->now, s->p0, s->p1, s->p2, s->p3, lper1, lzp->inpAlpha);
        break;
    }
    ccSys->spadAdrs = (unsigned int)s;
}

static void ccThCameraExecute(ccTscb* tscb)
{
    tscb->name = "EV CAM EXEC";
    changeCamera(3);
    for (;;) {
        eventMng->CamCtrl();
        tscb->Breath(1);
    }
}

static void ccThEvHold(ccTscb* tscb)
{
    int cate;
    int id;

    tscb->name = "EVENT HOLD";
    cate = GetParam(tscb, 0);
    id = GetParam(tscb, 1);
    for (;;) {
        tscb->Breath(1);
        switch (cate) {
        case 5:
        case 6: {
            ccEntryObj* lobj = g_entCtrl->enHead;
            int num = g_entCtrl->enNum;
            if (num) {
                for (int i = 0; i < num; i++) {
                    ccCharBaseParam* bp = lobj->base;
                    if ((bp->type & (1 << cate)) && bp->id == id) {
                        lobj->EntryAffect(0, 5, 0, 0, 0);
                        if (id == 130) {
                            sceVu0FVECTOR pos0;
                            sceVu0FVECTOR pos1;
                            sceVu0CopyVector(pos0, plw.pw->pos);
                            sceVu0CopyVector(pos1, lobj->pos);
                            pos0[2] = ccGetDirc(pos1, pos0);
                            pos0[0] = 0.0f;
                            pos0[1] = 0.0f;
                            pos0[3] = 1.0f;
                            sceVu0CopyVector(lobj->dirc, pos0);
                        }
                    }
                    lobj = lobj->next;
                }
            }
            break;
        }
        case 7: {
            ccTscb* bossTscb = eventMng->bossTscb;
            if (id == BossEntry(eventMng) && bossTscb && GetParam(bossTscb, 0)) {
                ccChar* ch = ccCheckTargetTypeId(1 << cate, id);
                ch->EntryAffect(0, 5, 0, 0, 0);
            }
            break;
        }
        default:
            for (;;) {
                tscb->Breath(1);
            }
        }
    }
}

void ccStartThEvent()
{
    int grp;

    eventMng->registNpcNum = 0;
    eventMng->Init();
    ccClearGtHack();
    for (grp = 0; grp < 450; grp++) {
        if (saveData->eventFlag[grp] & 0x8000000000000000L) {
            saveData->eventFlag[grp] |= 0x4000000000000000L;
        }
    }
}

void ccEnableThEvent(int lv)
{
    SetEnablePhase(eventMng, lv);
    switch (lv) {
    case 0:
        for (;;) {
            int ph = eventMng->enablePhase;
            if (ph == 1 || ph < 0) {
                break;
            }
            ccBreathThread(1);
        }
        break;
    case 2:
        for (;;) {
            int ph = eventMng->enablePhase;
            if (ph == 3 || ph < 0) {
                break;
            }
            ccBreathThread(1);
        }
        break;
    }
}

void ccDisableThEvent()
{
    SetEnablePhase(eventMng, -1);
}

void ccStartEvent(int vol, int sf)
{
    int i;
    int grp;

    for (i = 1; i < vol; i++) {
        SaveOf()->clearFlag++;
    }
    grp = 0;
    if (vol >= 2) {
        for (grp = 0; grp < 50; grp++) {
            ccEventFlagSet(grp);
        }
        if (!sf) {
            SaveOf()->eventFlag[62] |= 0x4000000000000000L;
        }
        else {
            for (grp = 50; grp < 100; grp++) {
                ccEventFlagSet(grp);
            }
        }
        grp = 100;
    }
    if (vol >= 3) {
        SaveOf()->crisis = 1;
        for (grp = 100; grp < 150; grp++) {
            ccEventFlagSet(grp);
        }
        if (!sf) {
            SaveOf()->eventFlag[163] |= 0x4000000000000000L;
        }
        else {
            for (grp = 150; grp < 200; grp++) {
                ccEventFlagSet(grp);
            }
        }
        grp = 200;
    }
    if (vol >= 4) {
        for (grp = 200; grp < 250; grp++) {
            ccEventFlagSet(grp);
        }
        if (!sf) {
            SaveOf()->eventFlag[263] |= 0x4000000000000000L;
        }
        else {
            for (grp = 250; grp < 300; grp++) {
                ccEventFlagSet(grp);
            }
        }
        grp = 300;
    }
    SaveOf()->eventFlag[grp] |= 0x4000000000000000L;
}

void ccStartEventConvert()
{
    int grp = 0;

    switch (volumeNum) {
    case 2:
        grp = 100;
        break;
    case 3:
        grp = 200;
        break;
    case 4:
        grp = 300;
        break;
    }
    saveData->eventFlag[grp] |= 0x4000000000000000L;
}

#ifdef NON_MATCHING
void ccEventStream(int num, int mf)
{
    unsigned int bgcol;
    ccTscb* tsmStrm;
    ccStream* ccs;
    ccEvMsgData* sm;
    ccLayer* msgLayer;
    ccMsgData m;

    bgcol = ccSys->bgColor;
    SetBgColor(ccSys, 0);
    tsmStrm = ccStartThread((void (*)(void*))ccThExecuteStream, 33, 0x1000);
    tsmStrm->param[0] = num;
    while (!(ccs = ccGetStreamAdrs())) {
        ccBreathThread(1);
    }
    while (!(ccs->state & 8)) {
        ccBreathThread(1);
    }
    sm = 0;
    if (mf) {
        if (saveData->parodyFlag) {
            sm = evStrMsgTblp[num];
        }
        else {
            sm = evStrMsgTbl[num];
        }
    }
    if (sm) {
        msgLayer = new ccLayer(242, 0);
        SetFrameOf(msgLayer, 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
        ccInitMenuWindow(msgLayer);
        ccMsg = new ccMessage;
        ccMsg->layer = msgLayer;
    }
    for (;;) {
        if (tsmStrm->param[0] == -1) {
            if (sm) {
                ccMsg->Close();
            }
            goto finished;
        }
        if (sm) {
            int msg = ccGetStreamDemoMsg();
            if (msg == -1) {
                ccMsg->Close();
            }
            else if (msg != -2) {
                ccEvMsgData* smn = &sm[msg];
                if (saveData->strWinMode || (smn->emode & 0x800)) {
                    m.emode = 512;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate(smn->str, 0);
                    m.str[2] = ccKanjiStrSeparate(smn->str, 1);
                    m.str[3] = ccKanjiStrSeparate(smn->str, 2);
                    ccMsg->Change(&m, MessageNameOf(smn), -1, -1);
                }
            }
            ccLayer::active = msgLayer;
            ccMsg->Disp();
            menuWin->Trans();
        }
        ccBreathThread(1);
    }
finished:
    ccDeleteThread(tsmStrm);
    if (sm) {
        ccBreathThread(3);
        delete ccMsg;
        delete menuWin;
        delete msgLayer;
    }
    SetBgColor(ccSys, bgcol & 0xFFFFFF);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/evmng", ccEventStream__Fii);
#endif

void ccThEvent(ccTscb* tscb)
{
    tscb->name = "EVENT";
    tscb->mask |= 3;
    for (;;) {
        ClearOperateState(eventMng);
        ClearAreaCodeSet(eventMng);
        tscb->Breath(1);
        if (GameStatus(game) == 5 && eventMng->enablePhase >= 4 && compulsionGameOver) {
            continue;
        }
        if (GameStatus(game) == 5 && !game->gameCntStop && eventMng->enablePhase >= 4) {
            for (int i = 1; i < 3; i++) {
                int id = ccPartyManager.memberID[i];
                if (id > 0) {
                    UpdatePartyTime(saveData, id);
                    if (saveData->partyTime[id - 1] % 7560 == 0) {
                        saveData->AddFriendship(id, 1);
                    }
                }
            }
        }
        if (eventMng->enablePhase < 0) {
            continue;
        }
        eventMng->actEvent = -1;
        int grp;
        if (volumeNum == 1) {
            for (grp = 0; grp < 50; grp++) {
                eventSub(grp);
            }
        }
        for (grp = 50; grp < 100; grp++) {
            eventSub(grp);
        }
        for (grp = 150; grp < 200; grp++) {
            eventSub(grp);
        }
        for (grp = 250; grp < 300; grp++) {
            eventSub(grp);
        }
        for (grp = 350; grp < 400; grp++) {
            eventSub(grp);
        }
        if (!saveData->parodyFlag) {
            int m = 1;
            if ((saveData->eventFlag[100] & 0x4000000000000000L) && !(saveData->eventFlag[101] & 0x4000000000000000L)) {
                m = 0;
            }
            else if ((saveData->eventFlag[200] & 0x4000000000000000L) && !(saveData->eventFlag[203] & 0x4000000000000000L)) {
                m = 0;
            }
            if ((saveData->eventFlag[203] & 0x4000000000000000L) && !(saveData->eventFlag[308] & 0x4000000000000000L)) {
                m = 2;
            }
            if (m) {
                for (grp = 400; grp < 500; grp++) {
                    if (grp < 407 || grp >= 411 || m != 2) {
                        eventSub(grp);
                    }
                }
            }
        }
        switch (eventMng->enablePhase) {
        case 0:
            SetEnablePhase(eventMng, 1);
            while (eventMng->enablePhase == 1) {
                tscb->Breath(1);
            }
            break;
        case 2:
            SetEnablePhase(eventMng, 3);
            while (eventMng->enablePhase == 3) {
                tscb->Breath(1);
            }
            break;
        case 4:
            if (worldman->hackFlag == 3 && ccMenu) {
                ccMenu->interNoiz = 1;
            }
            SetEnablePhase(eventMng, 5);
            break;
        }
    }
}

#ifdef NON_MATCHING
static void eventSub(int grp)
{
    ccEvTbl* tbl;
    signed short* eot;
    int ev;

    if (!(saveData->eventFlag[grp] & 0x4000000000000000L) && !(saveData->eventFlag[grp] & 0x8000000000000000L)) {
        tbl = eventTbl[grp / 50];
        eot = tbl[grp % 50].tbl;
        if (eot && eventMng->CheckOpen(eot, grp, -1, 2)) {
            eventMng->ClearCurrentOpen();
            for (ev = 0; ev < 62; ev++) {
                if (*eot == -1) {
                    break;
                }
                while (*eot == -2) {
                    eot = eventMng->SetCurrentOpen(eot);
                }
                if (!(saveData->eventFlag[grp] & (1L << ev))) {
                    if (eventMng->CheckOpen(eot, grp, ev, 2)) {
                        eventMng->Execute(eot, grp, ev, 2);
                    }
                    else {
                        eventMng->Execute(eot, grp, ev, 0);
                    }
                }
                else {
                    eventMng->CheckOpen(eot, grp, ev, 0);
                    eventMng->Execute(eot, grp, ev, 0);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/evmng", eventSub__Fi);
#endif

#ifdef NON_MATCHING
void ccEventFlagSet(int grp)
{
    ccEvTbl* tbl;
    signed short* eot;
    int ev;

    if (!(saveData->eventFlag[grp] & 0x4000000000000000L) && !(saveData->eventFlag[grp] & 0x8000000000000000L)) {
        tbl = eventTbl[grp / 50];
        eot = tbl[grp % 50].tbl;
        if (eot) {
            eventMng->CheckOpen(eot, grp, -1, 0);
            for (ev = 0; ev < 62; ev++) {
                if (*eot == -1) {
                    break;
                }
                while (*eot == -2) {
                    eot = eventMng->SetCurrentOpen(eot);
                }
                eventMng->CheckOpen(eot, grp, ev, 0);
                eventMng->Execute(eot, grp, ev, 1);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/evmng", ccEventFlagSet__Fi);
#endif

void ccEntryEventMng()
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR rot;

    for (int i = 0; i < 16; i++) {
        ccEvEntry* ent = EventEntry(eventMng, i);
        if (ent->type != -1) {
            int t = 1 << ent->type;
            if (t & 7) {
                for (int i = 0; i < 5; i++) {
                    if (ent->code == RegistryIDOf(&ccSpcManager, i)) {
                        ccSpcChar* ch = ccSpcManager.registry[i].charPtr;
                        if (ent->marker >= 0) {
                            switch (game->GetArea()) {
                            case 0: {
                                ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[ent->marker]);
                                sceVu0CopyVector(pos, dmy->pos);
                                sceVu0CopyVector(rot, dmy->rot);
                                break;
                            }
                            case 1:
                            case 2: {
                                ccEvPos* ep = 0;
                                for (int i = 0; i < 16; i++) {
                                    ep = EventPosition(eventMng, i);
                                    if (ep->posnum == ent->marker) {
                                        sceVu0CopyVector(pos, ep->pos);
                                        break;
                                    }
                                }
                                if (ep->floor >= 9999 && ep->block >= 9999) {
                                    sceVu0FVECTOR posP;
                                    sceVu0CopyVector(posP, plw.pw->pos);
                                    sceVu0AddVector(pos, pos, posP);
                                }
                                rot[0] = 0.0f;
                                rot[1] = 0.0f;
                                rot[2] = ep->dirc;
                                rot[3] = 1.0f;
                                break;
                            }
                            }
                        }
                        else {
                            ZERO_VECTOR(pos);
                            ZERO_VECTOR(rot);
                        }
                        sceVu0CopyVector(ch->pos, pos);
                        ch->ai->SetDircZ(RAD2DEG(rot[2]));
                        if (ent->param == 5) {
                            ccEntryCmnd(ch);
                        }
                        break;
                    }
                }
            }
            else if (t & 0x60) {
                ccEvPos* ep = 0;
                for (int i = 0; i < 16; i++) {
                    ep = EventPosition(eventMng, i);
                    if (ep->posnum == ent->marker) {
                        break;
                    }
                }
                ccEntryParam param;
                ccEntryParamClear(&param);
                if (ep->posnum == ent->marker) {
                    sceVu0CopyVector(param.pos, ep->pos);
                    if (ep->floor >= 9999 && ep->block >= 9999) {
                        sceVu0FVECTOR posP;
                        sceVu0CopyVector(posP, plw.pw->pos);
                        sceVu0AddVector(param.pos, param.pos, posP);
                    }
                    param.dirc[0] = 0.0f;
                    param.dirc[1] = 0.0f;
                    param.dirc[2] = ep->dirc;
                    param.dirc[3] = 1.0f;
                }
                else {
                    ZERO_VECTOR(param.pos);
                    ZERO_VECTOR(param.dirc);
                }
                param.type = 0;
                param.id = ent->code;
                param.area = game->GetArea();
                param.floor = game->GetFloor();
                param.block = game->GetBlock();
                param.entRoot = 0;
                param.param[2] = 0;
                switch (game->GetArea()) {
                case 1:
                    param.areaNum = game->GetField();
                    break;
                case 2:
                    worldman->dungeon[game->GetDungeon()]->CloseDoor(game->GetFloor(), game->GetBlock());
                    param.areaNum = game->GetDungeon();
                    break;
                }
                if (ent->param == 0 || ent->param == 1) {
                    g_entCtrl->entryObject(&param, 1);
                }
                else {
                    g_entCtrl->entryObject(&param, ent->param);
                }
                SetEntryType(eventMng, i, -1);
            }
            else if (t & 0x80) {
                ccTscb* tscb = ccBossEntryStart(ent->code);
                eventMng->bossTscb = tscb;
                SetBossEntry(eventMng, ent->code);
            }
            else if (t & 0x18) {
                ccChar* ch;
                if (t & 0x10) {
                    ch = ccSetMerchant(ent->code);
                }
                else {
                    ch = ccSetRtownPC(ent->code, -1);
                }
                if (ch) {
                    if (ent->marker >= 0) {
                        switch (game->GetArea()) {
                        case 0: {
                            ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[ent->marker]);
                            sceVu0CopyVector(pos, dmy->pos);
                            sceVu0CopyVector(rot, dmy->rot);
                            break;
                        }
                        case 1:
                        case 2: {
                            ccEvPos* ep = 0;
                            for (int i = 0; i < 16; i++) {
                                ep = EventPosition(eventMng, i);
                                if (ep->posnum == ent->marker) {
                                    break;
                                }
                            }
                            sceVu0CopyVector(pos, ep->pos);
                            if (ep->floor >= 9999 && ep->block >= 9999) {
                                sceVu0FVECTOR posP;
                                sceVu0CopyVector(posP, plw.pw->pos);
                                sceVu0AddVector(pos, pos, posP);
                            }
                            rot[0] = 0.0f;
                            rot[1] = 0.0f;
                            rot[2] = ep->dirc;
                            rot[3] = 1.0f;
                            break;
                        }
                        }
                    }
                    else {
                        ZERO_VECTOR(pos);
                        ZERO_VECTOR(rot);
                    }
                    sceVu0CopyVector(ch->pos, pos);
                    sceVu0CopyVector(ch->dirc, rot);
                }
            }
            SetEntryType(eventMng, i, -1);
        }
    }
    for (int i = 0; i < 16; i++) {
        ccEvEntryMc* ent = EventEntryMc(eventMng, i);
        if (ent->type != -1) {
            if (ent->type == 0 || ent->type == 1) {
                ccEvPos* ep = 0;
                for (int i = 0; i < 16; i++) {
                    ep = EventPosition(eventMng, i);
                    if (ep->posnum == ent->marker) {
                        break;
                    }
                }
                ccEntryParam param;
                ccEntryParamClear(&param);
                if (ep->posnum == ent->marker) {
                    sceVu0CopyVector(param.pos, ep->pos);
                    if (ep->floor >= 9999 && ep->block >= 9999) {
                        sceVu0FVECTOR posP;
                        sceVu0CopyVector(posP, plw.pw->pos);
                        sceVu0AddVector(param.pos, param.pos, posP);
                    }
                }
                else {
                    ZERO_VECTOR(param.pos);
                }
                param.type = 1;
                param.id = 15;
                param.area = game->GetArea();
                param.floor = game->GetFloor();
                param.block = game->GetBlock();
                param.entRoot = 0;
                param.x = (int)(param.pos[0] / 600.0f);
                param.y = (int)(param.pos[1] / 600.0f);
                switch (game->GetArea()) {
                case 1:
                    param.areaNum = game->GetField();
                    break;
                case 2:
                    param.areaNum = game->GetDungeon();
                    worldman->dungeon[game->GetDungeon()]->CloseDoor(game->GetFloor(), game->GetBlock());
                    break;
                }
                param.param[0] = -1;
                param.param[1] = ent->type;
                param.param[2] = ent->code;
                if (ent->param == 0 || ent->param == 1) {
                    param.param[3] = 1;
                }
                else {
                    param.param[3] = ent->param;
                }
                g_entCtrl->entryObject(&param);
                SetEntryMcType(eventMng, i, -1);
            }
        }
    }
    if (game->GetArea() == 0) {
        ccSetMerchant(0);
        ccSetChaosGate();
        switch (game->GetTown()) {
        case 0:
            ccEntryRandomNpc();
            break;
        case 1:
            ccSetDog();
        case 2:
        case 3:
            ccSetChibiGuso();
            ccEntryRandomNpc();
            break;
        case 4:
            ccSetChibiGuso();
            break;
        }
    }
}

static void ccEntryRandomNpc()
{
    int i;
    int id;

    if (game->area == 0) {
        for (i = 0; i < 16; i++) {
            id = eventMng->registNpc[i];
            if (id != -1) {
                ccSetRtownPC(id, i);
            }
        }
    }
}

void ccRegisterEventMng(int flag)
{
    ccInitRegisterAll();
    if (flag) {
        ccRegisterRegularGimmick();
        return;
    }
    switch (game->field) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    default:
    case 0: {
        int de = 0;
        for (int i = 0; i < 16; i++) {
            ccEvEntry* ent = EventEntry(eventMng, i);
            int t = ent->type;
            if (t != -1 && (t & 0x40)) {
                de = 1;
                break;
            }
        }
        if (!de) {
            ccRegisterDifficultyEnemy();
        }
        break;
    }
    }
    ccRegisterRegularGimmick();
    ccRegisterRegularNpc();
    for (int i = 0; i < 16; i++) {
        ccEvEntry* ent = EventEntry(eventMng, i);
        if (ent->type != -1) {
            int t = 1 << ent->type;
            if (t & 7) {
                int sn = ccSpcManager.EntrySpc(ent->code);
                if (sn >= 0) {
                    ccSpcManager.registry[sn].bootParam = ent->param;
                }
            }
            else if (t & 0x60) {
                int lid = ent->code;
                ccRegisterEnemyOne(lid);
            }
            else if (t & 0x80) {
                ccSetFileListBoss(ent->code);
            }
            else if (t & 0x18) {
                ccRegisterNpc(ent->code);
                eventMng->registNpcNum++;
            }
        }
    }
    for (int i = 0; i < 16; i++) {
        ccEvEntryMc* ent = EventEntryMc(eventMng, i);
        if (ent->type != -1) {
            if (ent->type == 0) {
                int lid = ent->code;
                ccRegisterEnemyOne(lid);
            }
            else if (ent->type == 1) {
                int lid = ent->code;
                ccRegisterGimmick(lid);
            }
        }
    }
    AddRegistNpcNum(eventMng, ccSpcManager.registryNum);
    ccRegisterRandomNpc(eventMng->registNpcNum);
}

static void ccRegisterDifficultyEnemy()
{
    int lsv;
    int ltp;
    int lrk;

    switch (game->area) {
    case 0:
        break;
    case 1:
    case 2:
        if (game->field > 0) {
            lsv = game->GetServer();
            ltp = 6;
            EVENTAREA_INFO* info = worldman->GetEventAreaInfo();
            lrk = info->enemy;
            switch (lrk) {
            case 255: {
                WORDPARAM* wp = worldman->wordparam;
                lrk = (wp->areaLevel - 1) * 25 + 10 + wp->enemyOfs;
                break;
            }
            }
            if (lrk < 0) {
                lrk = 0;
            }
            if (game->area == 2) {
                int fl = game->floor + 1;
                if (fl < 0) {
                    fl = 0;
                }
                lrk += fl;
            }
        }
        else {
            lsv = game->GetServer();
            ltp = worldman->GetFieldAttrb();
            WORDPARAM* wp = worldman->wordparam;
            lrk = (wp->areaLevel - 1) * 25 + 10 + wp->enemyOfs;
            if (game->area == 2) {
                int fl = game->floor + 1;
                if (fl < 0) {
                    fl = 0;
                }
                lrk += fl;
            }
        }
        eventMng->entServer = lsv;
        eventMng->entWorldType = ltp;
        eventMng->entWorldRank = lrk;
        ccRegisterEnemyList(lsv, ltp, lrk);
        break;
    }
}

static void ccRegisterRegularGimmick()
{
    switch (game->area) {
    case 0:
        ccRegisterGimmick(0x10);
        return;
    case 1:
        ccRegisterGimmick(0);
        ccRegisterGimmick(1);
        ccRegisterGimmick(6);
        ccRegisterGimmick(0xF);
        ccRegisterGimmick(0x12);
        ccRegisterGimmick(0x14);
        ccRegisterGimmick(0x15);
        switch (worldman->GetFieldType()) {
        case 0:
            ccRegisterGimmick(0x17);
            break;
        case 1:
            ccRegisterGimmick(0x18);
            break;
        case 2:
            ccRegisterGimmick(0x19);
            break;
        case 3:
            ccRegisterGimmick(0x1A);
            break;
        case 5:
            ccRegisterGimmick(0x1B);
            break;
        case 6:
            ccRegisterGimmick(0x1C);
            break;
        case 7:
            ccRegisterGimmick(0x1D);
            break;
        case 8:
            ccRegisterGimmick(0x1E);
            break;
        case 9:
            ccRegisterGimmick(0x1F);
            break;
        case 10:
            ccRegisterGimmick(0x20);
            break;
        }
        break;
    case 2:
        ccRegisterGimmick(0);
        ccRegisterGimmick(1);
        ccRegisterGimmick(2);
        ccRegisterGimmick(3);
        ccRegisterGimmick(4);
        ccRegisterGimmick(5);
        ccRegisterGimmick(6);
        ccRegisterGimmick(0xF);
        ccRegisterGimmick(0x11);
        ccRegisterGimmick(0x13);
        ccRegisterGimmick(0x16);
        switch (worldman->GetDungeonType()) {
        case 0:
        case 4:
            ccRegisterGimmick(0x22);
            ccRegisterGimmick(7);
            ccRegisterGimmick(8);
            ccRegisterGimmick(0xA);
            ccRegisterGimmick(0xC);
            break;
        case 1:
        case 5:
            ccRegisterGimmick(0x23);
            ccRegisterGimmick(7);
            ccRegisterGimmick(8);
            ccRegisterGimmick(9);
            ccRegisterGimmick(0xC);
            break;
        case 2:
        case 6:
            ccRegisterGimmick(0x24);
            ccRegisterGimmick(9);
            ccRegisterGimmick(0xA);
            ccRegisterGimmick(0xB);
            ccRegisterGimmick(0xC);
            break;
        case 3:
        case 7:
            ccRegisterGimmick(0x25);
            ccRegisterGimmick(0xB);
            ccRegisterGimmick(0xC);
            ccRegisterGimmick(0xD);
            ccRegisterGimmick(0xE);
            break;
        case 8:
        case 9:
            ccRegisterGimmick(0x21);
            break;
        }
        if (worldman->timeSym != 0) {
            ccRegisterGimmick(0x2C);
        }
        else {
            switch (worldman->GetFieldAttrb()) {
            case 1:
                ccRegisterGimmick(0x26);
                break;
            case 2:
                ccRegisterGimmick(0x27);
                break;
            case 3:
                ccRegisterGimmick(0x28);
                break;
            case 4:
                ccRegisterGimmick(0x29);
                break;
            case 0:
                ccRegisterGimmick(0x2A);
                break;
            case 5:
                ccRegisterGimmick(0x2B);
                break;
            }
        }
        if (worldman->GetFieldType() == 4) {
            ccRegisterGimmick(0x14);
        }
        break;
    }
}

static void ccRegisterRegularNpc()
{
    switch (game->area) {
    case 0:
        ccRegisterInu();
        ccRegisterMerchant();
        break;
    }
}


static void ccRegisterRandomNpc(int entNum)
{
    if (game->area == 0) {
        for (int i = 0; i < 16; i++) {
            SetRegistNpc(eventMng, i, -1);
        }
        int m = 16 - entNum;
        if (m > 0) {
            char list[50];
            for (int i = 0; i < 50; i++) {
                list[i] = 0;
            }
            for (int i = 0; i < m; i++) {
                int id = ccRand() % 50;
                if (id < 0) {
                    id = -id;
                }
                for (;;) {
                    if (!list[id]) {
                        list[id] = 1;
                        SetRegistNpc(eventMng, i, id + 30);
                        ccRegisterNpc(id + 30);
                        break;
                    }
                    id++;
                    if (id >= 50) {
                        id = 0;
                    }
                }
            }
        }
    }
}

void ccClearGtHack()
{
    if (game->area == 1 || (game->area == 2 && (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9))) {
        if (game->areaPrev == 0) {
            return;
        }
    }
    gtHackFlag = 0;
}

void ccSetGtHack()
{
    gtHackFlag = 1;
}

int ccCheckGtHack()
{
    return gtHackFlag;
}
