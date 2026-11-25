#line 2 "D:\\usr\\RpgUS\\prog\\source\\evmng.cpp"
#include "source/evmng.h"
#include "cchalt.h"
#include "source/common.h"
#include "source/desktop_flags.h"
#include "source/dog.h"
#include "source/enesub.h"
#include "source/gmgate.h"
#include "source/menuwin.h"
#include "source/pgbreed.h"
#include "source/pgrace.h"
#include "source/stfroll.h"
#include "source/strdemo.h"
#include "source/strmsg.h"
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
#include "system/syslayer.h"
#include "system/sprite.h"
#include "system/font.h"
#include "system/libccs.h"
#include "source/message.h"
#include "source/dtmenu.h"
#include "source/stream.h"
#include "source/dungeon.h"
#include "source/enemy.h"
#include "system/syshelper.h"
#include "system/fade.h"
#include "source/NameEntry.h"
#include "source/effect.h"
#include "source/skill.h"
#include "source/gamectrl.h"
#include "source/sndlib.h"
#include "source/personal.h"
#include "source/merchan.h"
#include "source/rtownnpc.h"
#include "source/spc.h"
#include "source/book.h"
#include "source/boss.h"
#include "source/evmsg.h"
#include "source/evtbl.h"
#include "source/menumsg.h"
#include "include_asm.h"
#include "include_asm.h"

#ifdef __MWERKS__
typedef char check_size_ccRtownPC[sizeof(ccRtownPC) == 0x2f0 ? 1 : -1];
#endif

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

    int GetExcept()
    {
        return except;
    }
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

class ccEvVirus {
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

extern ccEvTbl* eventTbl[10];

extern ccEvMsgData** evMsgTbl[10];
extern ccEvMsgData** evMsgTblp[10];

static void ccThCameraExecute(ccTscb* tscb);
static void ccThEvHold(ccTscb* tscb);

static void eventSub(int grp);
static void ccRegisterRegularGimmick();
static void ccRegisterDifficultyEnemy();
static void ccRegisterRegularNpc();
static void ccRegisterRandomNpc(int entNum);
static void ccEntryRandomNpc();

// Empty line reads as null
inline char* MessageLineOrNull(ccEvMsgData* msg, int n)
{
    char* s;

    s = ccKanjiStrSeparate(msg->str, n);
    if (!*s) {
        s = 0;
    }

    return s;
}

static inline void ChangeMessage(ccMessage* message, ccMsgData* m, char* name, int grp, int msgnum)
{
    message->Change(m, name, grp, msgnum);
}

// FAKEMATCH
static inline void ChangeInfoInstant(ccMessage* message, char*& m0, char* m1, char* m2, int grp, int msgnum)
{
    message->ChangeInfo(m0, m1, m2, 0, grp, msgnum);
    message->windowStatus = 0;
    message->windowAlpha = 0;
}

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

static inline void SetExternFlag(ccDtMenu* menu, int flag)
{
    menu->externFlag = flag;
}

static inline void SetAffectColor(ccChar* ch, unsigned int color, int rate)
{
    ch->affectColorFix = 1;
    ch->affectColor = color;
    ch->affectColorRate = rate;
}

static inline int RegistryIDOf(ccSPC* manager, int listNum)
{
    return manager->registry[listNum].id;
}

static inline ccSpcChar* RegistryCharOf(ccSPC* manager, int listNum)
{
    return manager->registry[listNum].charPtr;
}

static inline ccDummyPosRotChunk* EventMarker(char* name)
{
    return (ccDummyPosRotChunk*)worldman->roottown->ccs->GetChunkAdrsF(name, 0);
}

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

static inline void AddRegistNpcNum(ccEvent* event, int num)
{
    event->registNpcNum += num;
}

static inline void SetRegistNpc(ccEvent* event, int index, int id)
{
    event->registNpc[index] = id;
}

static inline void SetEnablePhase(ccEvent* event, int phase)
{
    event->enablePhase = phase;
}

static inline void SetDtForbid(ccDtMenu* menu, int f)
{
    menu->forbid = f;
}

static inline void RequestDtMenu(ccDtMenu* menu, int request)
{
    menu->openReqNum = request;
}

static inline void SetRotSpeed(ccAI* ai, int sp)
{
    ai->gRotSp = sp;
}

static inline void SetEventFlag(ccSaveData* data, int grp, int num)
{
    data->eventFlag[grp] |= (slong)1 << num;
}

static inline void ClearEventFlag(ccSaveData* data, int grp, int num)
{
    data->eventFlag[grp] &= ~((slong)1 << num);
}

static inline void RequestMenu(ccMenuCtrl* menu, int request, int mode)
{
    menu->openReqNum = request;
    menu->mode = mode;
    menu->firstTime = 1;
}

inline void SetTargetForbid(short f, ccMenuCtrl* m)
{
    m->targetForbid = f;
}

static inline void SetEventStatus(ccSaveData* data, int index, int num)
{
    data->eventStatus[index] = num;
}

static inline void SetNewsState(ccSaveData* data, int id, int state)
{
    data->webnewsList[id] = state;
}

static inline int CheckPartyMemberCall(ccSaveData* data, int member)
{
    return data->partyMemberCall & (1 << member);
}

static inline void ClearPartyMemberCall(ccSaveData* data, int member)
{
    data->partyMemberCall &= ~(1 << member);
}

static inline void SetPartyMemberFlag(ccSaveData* data, int member)
{
    data->partyMemberFlag |= 1 << member;
}

static inline void SetPartyMemberCall(ccSaveData* data, int member)
{
    data->partyMemberCall |= 1 << member;
}

static inline void SetPartyMemberExp(ccSaveData* data, int member)
{
    data->partyMemberExp |= 1 << member;
}

static inline void ClearPartyMemberExp(ccSaveData* data, int member)
{
    data->partyMemberExp &= ~(1 << member);
}

static inline void StorePartyMemberCall(ccSaveData* data)
{
    data->partyMemberCallStore = data->partyMemberCall;
    data->partyMemberCall |= 0x80000000;
}

static inline void RestorePartyMemberCall(ccSaveData* data)
{
    data->partyMemberCall = data->partyMemberCallStore;
    data->partyMemberCallStore = 0;
}

static inline void SetGateMark(ccSaveData* s, int t, int n)
{
    s->gateListMark[t][n / 32] |= 1 << (n % 32);
}

static inline void ClearGateMark(ccSaveData* s, int t, int n)
{
    s->gateListMark[t][n / 32] &= ~(1 << (n % 32));
}

static inline void SetInterNoiz(ccMenuCtrl* menu, int type)
{
    menu->interNoiz = type;
}

static inline void SetCrisis(ccSaveData* data, int crisis)
{
    data->crisis = crisis;
}

static inline void SetPlayerColor(ccSaveData* data, int col)
{
    data->plcol = col;
}

static inline void SetTownMoveFlag(ccSaveData* data, int town)
{
    data->townMoveFlag |= 1 << town;
}

static inline int CheckPartyMemberSave(ccSaveData* data, int member)
{
    return data->partyMemberSave & (1 << member);
}

static inline int FriendshipOf(ccSaveData* data, int id)
{
    ccSpcParam* d;

    d = data->GetSpcParam(id);
    return d->friendship;
}

static inline int CheckPartyMemberFlag(ccSaveData* data, int member)
{
    return data->partyMemberFlag & (1 << member);
}

inline ulong CheckEventFlag(ccSaveData* data, int grp, int num)
{
    return data->eventFlag[grp] & ((slong)1 << num);
}

// Operation-mask ranges
static const signed char OPERATE_FIRST = 0;
static const signed char OPERATE_END = 18;
static const signed char OPERATE_SF_FIRST = 19;
static const signed char OPERATE_SF_END = 29;

static inline void SetBbsFlag(int th, int msg, int value)
{
    SaveOf()->bbsList[th][msg] = value;
}

// Pointer form of SetBbsFlag
static inline void MarkBbsFlag(int th, int msg, int value)
{
    char* flag = &saveData->bbsList[th][msg];

    *flag = value;
}

#include "source/namemsg.h"

static char* markerEvTbl[33] = {
    "DMY_gate",        "DMY_marker_ev01", "DMY_marker_ev02", "DMY_marker_ev03", "DMY_marker_ev04", "DMY_marker_ev05", "DMY_marker_ev06",
    "DMY_marker_ev07", "DMY_marker_ev08", "DMY_marker_ev09", "DMY_marker_ev10", "DMY_marker_ev11", "DMY_marker_ev12", "DMY_marker_ev13",
    "DMY_marker_ev14", "DMY_marker_ev15", "DMY_marker_ev16", "DMY_marker_ev17", "DMY_marker_ev18", "DMY_marker_ev19", "DMY_marker_ev20",
    "DMY_marker_ev21", "DMY_marker_ev22", "DMY_marker_ev23", "DMY_marker_ev24", "DMY_marker_ev25", "DMY_marker_ev26", "DMY_marker_ev27",
    "DMY_marker_ev28", "DMY_marker_ev29", "DMY_marker_ev30", "DMY_marker71",    "DMY_marker30",
};

ccEvTbl* eventTbl[10] = {
    eventTblM1, eventTblS1, eventTblM2, eventTblS2, eventTblM3, eventTblS3, eventTblM4, eventTblS4, eventTblM, eventTblM + 50,
};

ccEvMsgData** evMsgTbl[10] = {
    evMsgTblM1, evMsgTblS1, evMsgTblM2, evMsgTblS2, evMsgTblM3, evMsgTblS3, evMsgTblM4, evMsgTblS4, 0, 0,
};

ccEvMsgData** evMsgTblp[10] = {
    evMsgTblM1p, evMsgTblS1, evMsgTblM2p, evMsgTblS2, evMsgTblM3p, evMsgTblS3, evMsgTblM4p, evMsgTblS4, 0, 0,
};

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
        currentOpen.phase = *eos;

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
        currentOpen.scene = *eos;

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
            ccEvPoint* p = this->GetEvPoint(i);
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
        currentOpen.openStatus = *eos;
        currentOpen.openStatusRangeFlag = 0;

        break;
    }
    case 11: {
        ccEvOpenStatus* eos = (ccEvOpenStatus*)eot;
        eot = (signed short*)(eos + 1);
        currentOpen.openStatus = *eos;
        currentOpen.openStatusRangeFlag = 1;
        break;
    }
    }
    return eot;
}

ccEvent* eventMng;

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
        phase = eventMng->GetEnablePhase();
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
        if (currentOpen.status.status == game->GetStatus()) {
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

    if ((num = currentOpen.flag.num) >= 0) {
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
    if (ev >= 0) {
        if (lv > 0) {
            onum0++;
            if (CheckCurrentOpen(grp) == 1) {
                onum1++;
            }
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
            if (lv > 0) {
                if (onum0 == onum1) {
                    onum0++;
                    if (CheckEventFlag(saveData, eos->grp, 62)) {
                        onum1++;
                    }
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
                i = eventMng->GetEnablePhase();
                switch (eos->comp) {
                case 0:
                    if (i == eos->phase) {
                        onum1++;
                    }
                    break;
                case 1:
                    if (i >= eos->phase) {
                        onum1++;
                    }
                    break;
                case 2:
                    if (i <= eos->phase) {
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
                if (eos->status == game->GetStatus()) {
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
                for (i = 0; i < 16; i++) {
                    ccEvPoint* p = this->GetEvPoint(i);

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
                if (eos->area == game->GetArea() && eos->town == game->GetTown() && eos->field == game->GetField() && eos->dungeon == game->GetDungeon()
                    && eos->floor == game->GetFloor() && eos->block == game->GetBlock()) {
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
                if (game->GetArea() == 0) {
                    if (eos->town == game->GetTown()) {
                        onum1++;
                    }
                }
            }
            break;
        }
        case 8: {
            ccEvField* eos = (ccEvField*)eot;

            eot += sizeof(ccEvField) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (game->GetArea() == 1) {
                    if (eos->town == game->GetTown()) {
                        if (eos->field == game->GetField()) {
                            onum1++;
                        }
                    }
                }
            }
            break;
        }
        case 9: {
            ccEvDungeon* eos = (ccEvDungeon*)eot;

            eot += sizeof(ccEvDungeon) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (game->GetArea() == 2) {
                    if (eos->town == game->GetTown()) {
                        if (eos->field == game->GetField()) {
                            if (eos->dungeon == game->GetDungeon()) {
                                onum1++;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 40: {
            ccEvRoom* eos = (ccEvRoom*)eot;

            eot += sizeof(ccEvRoom) / sizeof(signed short);
            if (lv > 0 && onum0 == onum1) {
                onum0++;
                if (eos->floor == game->GetFloor()) {
                    if (eos->block == game->GetBlock()) {
                        onum1++;
                    }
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
                if (operateSet == 9) {
                    if (ccCheckTarget(operateTarget)) {
                        ccCharBaseParam* bp = operateTarget->GetBaseParam();

                        if ((bp->type & (1 << eos->type)) && bp->id == eos->code) {
                            onum1++;
                        }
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
                if (!eos->GetExcept()) {
                    if (eos->num == -1) {
                        if (!(operate & (1 << operateSet))) {
                            onum1++;
                        }
                    }
                    else if (eos->num == operateSet) {
                        onum1++;
                    }
                }
                else if (eos->GetExcept() == 1) {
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
                        ccEvPos* ep = this->GetEvPos(i);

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
                if (saveData->GetWebnewsList(eos->news) == 3) {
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
                    if (ccPartyManager.GetNum() >= 2) {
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
                    if (ccPartyManager.GetNum() < 2) {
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
                if (ccPartyManager.GetNum() == 2) {
                    if (ccPartyManager.CheckMemberID(eos->code) != -1) {
                        onum1++;
                    }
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
                    int id = ccPartyManager.GetMemberID(i);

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
                switch (eos->type) {
                case 2:
                    for (i = 0; i < 5; i++) {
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
                        if (bossTscb) {
                            if (bossTscb->GetParamValue(0) == 0) {
                                onum1++;
                            }
                        }
                    }
                    break;
                }

                if (eos->GetType() != 2 && eos->GetType() != 7) {
                    int en = 0;

                    if (num) {
                        for (i = 0; i < num; i++) {
                            ccCharBaseParam* bp = lobj->GetBaseParam();

                            if ((bp->type & (1 << eos->GetType())) && bp->id == eos->code) {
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
                switch (eos->GetType()) {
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
                        if (bossTscb) {
                            if (bossTscb->GetParamValue(0) != 0) {
                                onum1++;
                            }
                        }
                    }
                    break;
                }

                if (eos->GetType() != 7) {
                    int en = 0;

                    if (num) {
                        for (i = 0; i < num; i++) {
                            ccCharBaseParam* bp = lobj->GetBaseParam();

                            if ((bp->type & (1 << eos->GetType())) && bp->id == eos->code) {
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

                    for (i = 0; i < g_entCtrl->gimNum; i++) {
                        if (lobj->objFlag) {
                            if (lobj->base->type & 0x100000) {
                                if (lobj->cmndFlag != 1) {
                                    ret++;
                                    break;
                                }
                            }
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
                if (static_cast<int>(eos->num) == 0 && (eos->comp == 2 || eos->comp == 0)) {
                    il = saveData->GetItemList(eos->code);
                    for (i = 0; i < 40; il++, i++) {
                        if (il->category == eos->category && il->id == eos->id) {
                            ret++;
                            break;
                        }
                    }

                    if (eos->code == 0 && ret == 0) {
                        char* imp = saveData->GetImpItemList();

                        if (eos->category == 15 && imp[eos->id] > 0) {
                            break;
                        }
                    }

                    if (!ret) {
                        onum1++;
                    }
                }
                else {
                    il = saveData->GetItemList(eos->code);
                    for (i = 0; i < 40; il++, i++) {
                        if (il->category == eos->category && il->id == eos->id) {
                            switch (eos->comp) {
                            case 0:
                                if (il->num == static_cast<int>(eos->num)) {
                                    ret++;
                                }
                                break;
                            case 1:
                                if (il->num >= static_cast<int>(eos->num)) {
                                    ret++;
                                }
                                break;
                            case 2:
                                if (il->num <= static_cast<int>(eos->num)) {
                                    ret++;
                                }
                                break;
                            }
                            break;
                        }
                    }

                    if (eos->code == 0 && ret == 0) {
                        char* imp = saveData->GetImpItemList();

                        if (eos->category == 15) {
                            if (imp[eos->id] > 0) {
                                switch (eos->comp) {
                                case 0:
                                    if (imp[eos->id] == static_cast<int>(eos->num)) {
                                        ret++;
                                    }
                                    break;
                                case 1:
                                    if (imp[eos->id] >= static_cast<int>(eos->num)) {
                                        ret++;
                                    }
                                    break;
                                case 2:
                                    if (imp[eos->id] <= static_cast<int>(eos->num)) {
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

// Info-window message command, event tag 8
static inline void ShowInfo8(ccEvMsgData* sm, ccLayer*& msgLayer, int grp, ccEvMessage* eos, int& i)
{
    char* m0 = ccKanjiStrSeparate(sm->str, 0);

    if (!*m0) {
        m0 = 0;
    }

    char* m1 = MessageLineOrNull(sm, 1);
    char* m2 = MessageLineOrNull(sm, 2);

    i = eventMng->enablePhase;
    if (i >= 4) {
        i = game->GetStatus();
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
            msgLayer->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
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

// FAKEMATCH
static inline void ShowInfo9(ccEvMsgData* sm, ccLayer*& msgLayer, int grp, ccEvMessage* eos, int& i)
{
    char* m0 = ccKanjiStrSeparate(sm->str, 0);

    if (!*m0) {
        m0 = 0;
    }

    char* m1 = MessageLineOrNull(sm, 1);
    char* m2 = MessageLineOrNull(sm, 2);

    do {
        i = eventMng->enablePhase;
        if (i >= 4) {
            i = game->GetStatus();
            if (i == 2 || i == 3) {
                while (dtMenu->CheckMenuType() != -1 && dtMenu->CheckMenuType() != 7) {
                    ccBreathThread(1);
                }

                if (dtMenu->menu == -1) {
                    dtMenu->openReqNum = 7;
                }

                ChangeInfoInstant(ccMsg, m0, m1, m2, grp, eos->msg);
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

                ChangeInfoInstant(ccMsg, m0, m1, m2, grp, eos->msg);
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
#pragma stale_hascall(0, 0, 1, 0, 1, 0, 1)
                msgLayer->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
                ccInitMenuWindow(msgLayer);
                ccMsg = new ccMessage;
                ccMsg->layer = msgLayer;
            }

            ChangeInfoInstant(ccMsg, m0, m1, m2, grp, eos->msg);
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
    } while (0);
}

// FAKEMATCH
static inline void Wrap9(ccEvMsgData* sm, ccLayer*& msgLayer, int grp, ccEvMessage* eos, int& i)
{
    ShowInfo9(sm, msgLayer, grp, eos, i);
}

INCLUDE_ASM("asm/main/nonmatchings/source/evmng", Execute__7ccEventFRPsiii);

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
        ccSpcChar* ch = (ccSpcChar*)ccPartyManager.GetMemberChar(i);
        if (ch) {
            spcMode[i] = ch->ai->manualSW;

            ch->ManualModeAI(1);
            ch->ai->SetRemoteCmd(0);
        }
    }

    ccSpcConditionEffectOFF();

    for (i = 0; i < 5; i++) {
        ccSpcChar* ch = ccSpcManager.GetCharPtr(i);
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
        ccSpcChar* ch = ccSpcManager.GetCharPtr(i);
        if (ch) {
            if (ch->actNum != 14) {
                ccEntryCmnd(ch);
            }

            ccRestoreSpcCondition(ch);

            ch->ConditionAdjustment();

            ch->transDist = 1;

            ch->skillStatus = ch->skillID = 0;
        }
    }

    for (i = 0; i < 3; i++) {
        ccSpcChar* ch = (ccSpcChar*)ccPartyManager.GetMemberChar(i);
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

void ccEvent::DispInfo(char* str0, char* str1, char* str2)
{
    int i;
    ccLayer* msgLayer;
    i = eventMng->enablePhase;
    if (i >= 4) {
        i = game->GetStatus();
        if (i == 2 || i == 3) {
            // Mutation: the desktop menu may be gone
            if (!dtMenu) {
                return;
            }
            while (dtMenu->CheckMenuType() != -1 && dtMenu->CheckMenuType() != 7) {
                ccBreathThread(1);
                if (!dtMenu) {
                    return;
                }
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
            ccBreathThread(1);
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

#pragma stale_hascall(0, 0, 1, 0, 1, 0, 1, 0, 0, 1)
    msgLayer = new ccLayer(242, 0);
    msgLayer->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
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
        int n;
        code = ccPartyManager.GetMemberID(n = -code);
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
        ccEvTarget* t = GetTarget(i);
        if (t->type == e->type && t->code == e->code) {
            return -1;
        }
    }
    for (int i = 0; i < 16; i++) {
        ccEvTarget* t = GetTarget(i);
        if (t->type == -1) {
            *t = *e;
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
        t = GetTarget(i);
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
        ent = GetEntry(i);
        if (ent->type == -1) {
            *ent = *e;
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
        ent = GetEntryMc(i);
        if (ent->type == -1) {
            *ent = *e;
            ret = 0;
            break;
        }
    }
    return ret;
}

void ccEvent::AddAreaCode(ccEvAreaCode* e)
{
    for (int i = 0; i < 16; i++) {
        ccEvAreaCode* ac = GetAreaCode(i);
        if (ac->code == e->code && ac->except == e->except) {
            return;
        }
    }
    for (int i = 0; i < 16; i++) {
        ccEvAreaCode* ac = GetAreaCode(i);
        if (ac->code < 0) {
            *ac = *e;

            break;
        }
    }
}

void ccEvent::DelAreaCode(ccEvAreaCode* e)
{
    int i;
    ccEvAreaCode* ent;

    for (i = 0; i < 16; i++) {
        if (areaCode[i].code == e->code && areaCode[i].except == e->except) {
            ent = &areaCode[i];

            ent->code = -1;
            ent->except = -1;
        }
    }
}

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
        t = GetAreaCode(i);

        sv = cc = bc = ac = -1;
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
        if (!flag) {
            if (operateSet < 0) {
                operateSet = num;
            }
        }
        if (operate) {
            if (operate & (1 << num)) {
                ret = 0;
            }
        }

        if (num == 9) {
            if (cmndTarget) {
                operateTarget = cmndTarget;
                b = operateTarget->GetBaseParam();
                for (i = 0; i < 16; i++) {
                    t = this->GetTarget(i);
                    if ((b->type & (1 << t->type)) && b->id == t->code) {
                        ret = 0;
                        break;
                    }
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
    for (int i = 0; i < 16; i++) {
        ccEvPos* ep = GetEvPos(i);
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
        ep = this->GetEvPoint(i);
        if (evPoint[i].evnum < 0) {
            ep->floor = floor;
            ep->block = block;
            ep->evnum = evnum;
            break;
        }
    }
}

// FAKEMATCH: GetEnemy copy
static inline ccEntryObj* CamGetEnemy(int code)
{
    ccEntryObj* ch;
    ccEntryObj* ret;
    int i;

    ch = g_entCtrl->enHead;
    ret = 0;
    for (i = 0; i < g_entCtrl->enNum; i++) {
        if ((ch->GetBaseParam()->type & 0x60) && code == (*(ccCharBaseParam* volatile*)&ch->base)->id) {
            ret = ch;
            break;
        }

        ch = ch->next;
    }

    return ret;
}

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
            ch = CamGetEnemy(cam.charID);
        }
        else {
            ch = ccCheckTargetTypeId(t, cam.charID);
        }
        if (!ch) {
            ch = ccPartyManager.GetMemberChar(0);
        }
        sceVu0CopyVector(cam.vpTarget, ch->pos);
        cam.vpTarget[2] += cam.height;
    }

    if (cam.vpRate) {
        float r;
        sceVu0SubVector(s->view, cam.vpTarget, cam.vp);
        r = cam.vpRate;
        s->view[0] /= r;
        s->view[1] /= r;
        s->view[2] /= r;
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
            s->rot[0] = DEG2RAD(cam.rotTarget[0]) - cam.rot[0];
            if (s->rot[0] > 3.1415927f) {
                s->rot[0] = -(6.2831855f - s->rot[0]);
            }
            else if (s->rot[0] < -3.1415927f) {
                s->rot[0] = 6.2831855f + s->rot[0];
            }
            s->rot[1] = DEG2RAD(cam.rotTarget[1]) - cam.rot[1];
            if (s->rot[1] > 3.1415927f) {
                s->rot[1] = -(6.2831855f - s->rot[1]);
            }
            else if (s->rot[1] < -3.1415927f) {
                s->rot[1] = 6.2831855f + s->rot[1];
            }
            s->rot[2] = cam.distTarget - cam.dist;
            float r = cam.cpRate;
            s->rot[0] /= r;
            s->rot[1] /= r;
            s->rot[2] /= r;
            cam.rot[0] += s->rot[0];
            if (s->rot[0] > 1.5707964f) {
                s->rot[0] = -(3.1415927f - s->rot[0]);
            }
            else if (s->rot[0] < 1.5707964f) {
                s->rot[0] = 3.1415927f + s->rot[0];
            }
            cam.rot[1] += s->rot[1];
            if (s->rot[1] > 1.5707964f) {
                s->rot[1] = -(3.1415927f - s->rot[1]);
            }
            else if (s->rot[1] < 1.5707964f) {
                s->rot[1] = 3.1415927f + s->rot[1];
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

    ccSys->spadAdrs = (upointer)s;
}

void ccEvent::CamzCtrl()
{
    struct S {
        sceVu0FVECTOR pos;
        sceVu0FVECTOR view;
    };
    ccEvCamz* lzp;
    S* s;
    sceVu0FVECTOR cp;
    sceVu0FVECTOR vp;
    sceVu0FVECTOR vo;
    sceVu0FVECTOR vd;
    sceVu0FMATRIX mm;
    float dz;
    float dd;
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

    // Mutation: apply the camera shake, as cameraSet does for the field camera
    sceVu0SubVector(vo, activeCamPtr->view, activeCamPtr->pos);
    vo[2] = 0.0f;
    dz = atan2(vo[0], -1.0f * vo[1]);
    sceVu0UnitMatrix(mm);
    sceVu0RotMatrixZ(mm, mm, dz);
    sceVu0MulMatrix(mm, mm, vibrateMatrix);
    sceVu0ApplyMatrix(vo, mm, vibrateOffset);
    sceVu0ScaleVector(vo, vo, 0.5f);
    sceVu0SubVector(vd, activeCamPtr->view, activeCamPtr->pos);
    dd = sqrtf(sceVu0InnerProduct(vd, vd));
    if (dd < 280.0f) {
        dd = dd / 280.0f;
    }
    else {
        dd = 1.0f;
    }
    sceVu0AddVector(cp, activeCamPtr->pos, vo);
    sceVu0AddVector(vp, activeCamPtr->view, vo);
    sceVu0ScaleVector(vo, vo, dd);
    sceVu0AddVector(vp, vp, vo);
    cameraSetView(vp, camID);
    cameraSetPos(cp, camID);

    cameraGetRot(s->pos, camID);
    cameraSetRot(s->pos, camID);
    ccSys->spadAdrs = (upointer)s;
}

void ccEvent::CamzMovMain(ccEvCamz* lzp)
{
    struct S {
        sceVu0FVECTOR pos;
    };
    float lper;
    S* s;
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

    ccSys->spadAdrs = (upointer)s;
}

void ccEvent::CamzInpCtrl()
{
    struct S {
        sceVu0FVECTOR pos;
        sceVu0FVECTOR view;
    };
    ccEvCamz* lzp;
    S* s;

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
    ccSys->spadAdrs = (upointer)s;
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
            lnum = 0;

            sceVu0SubVector(s->p0, lzp->inpPos[lnum + 1], lzp->inpPos[lnum + 2]);
            sceVu0AddVector(s->p0, s->p0, lzp->inpPos[lnum + 1]);
            sceVu0CopyVector(s->p1, lzp->inpPos[lnum]);
            sceVu0CopyVector(s->p2, lzp->inpPos[lnum + 1]);
            sceVu0CopyVector(s->p3, lzp->inpPos[lnum + 2]);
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

    ccSys->spadAdrs = (upointer)s;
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
    cate = tscb->GetParamValue(0);
    id = tscb->GetParamValue(1);
    for (;;) {
        tscb->Breath(1);

        switch (cate) {
        case 5:
        case 6: {
            ccEntryObj* lobj = g_entCtrl->enHead;
            int num = g_entCtrl->enNum;
            if (num) {
                for (int i = 0; i < num; i++) {
                    ccCharBaseParam* bp = lobj->GetBaseParam();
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
            if (id == eventMng->GetBossEntry() && bossTscb) {
                if (bossTscb->param[0]) {
                    ccChar* ch = ccCheckTargetTypeId(1 << cate, id);
                    ch->EntryAffect(0, 5, 0, 0, 0);
                }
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
    eventMng->enablePhase = lv;
    switch (lv) {
    case 0:
        for (;;) {
            int ph = eventMng->GetEnablePhase();
            if (ph == 1 || ph < 0) {
                break;
            }
            ccBreathThread(1);
        }
        break;
    case 2:
        for (;;) {
            int ph = eventMng->GetEnablePhase();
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

    // Mutation: counts on from the clears already recorded
    for (i = SaveOf()->clearFlag + 1; i < vol; i++) {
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
            saveData->eventFlag[163] |= 0x4000000000000000L;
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
            saveData->eventFlag[263] |= 0x4000000000000000L;
        }
        else {
            for (grp = 250; grp < 300; grp++) {
                ccEventFlagSet(grp);
            }
        }
        grp = 300;
    }
    saveData->eventFlag[grp] |= 0x4000000000000000L;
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

void ccEventStream(int num, int mf)
{
    unsigned int bgcol;
    ccTscb* tsmStrm;
    ccStream* ccs;
    ccEvMsgData* sm;
    ccLayer* msgLayer;
    ccMsgData m;
    bgcol = ccSys->bgColor;
    ccSys->SetClearColor(0);

    tsmStrm = ccStartThread(ccThExecuteStream, 33, 0x1000);
    tsmStrm->SetParam(0, num);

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

#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 0, 1)
    if (sm) {
        msgLayer = new ccLayer(242, 0);
        msgLayer->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
        ccInitMenuWindow(msgLayer);
        ccMsg = new ccMessage;
        ccMsg->layer = msgLayer;
    }

    for (;;) {
        if (tsmStrm->param[0] == -1) {
            if (sm) {
                ccMsg->Close();
            }
            break;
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
                    ccMsg->Change(&m, smn->GetName(), -1, -1);
                }
            }
            ccLayer::active = msgLayer;
            ccMsg->Disp();
            menuWin->Trans();
        }
        ccBreathThread(1);
    }

    ccDeleteThread(tsmStrm);

    if (sm) {
        ccBreathThread(3);
        delete ccMsg;
        delete menuWin;
        delete msgLayer;
    }

    ccSys->SetClearColor(bgcol & 0xFFFFFF);
}

void ccThEvent(ccTscb* tscb)
{
    tscb->name = "EVENT";
    tscb->mask |= 3;
    for (;;) {
        ClearOperateState(eventMng);
        ClearAreaCodeSet(eventMng);
        tscb->Breath(1);

        if (game->status == 5 && eventMng->enablePhase >= 4) {
            if (compulsionGameOver) {
                continue;
            }
            // Mutation: the Grunty race holds events too
            if (gusoRace) {
                continue;
            }
        }
        if (game->GetStatus() == 5 && !game->gameCntStop && eventMng->enablePhase >= 4) {
            for (int i = 1; i < 3; i++) {
                int id = ccPartyManager.GetMemberID(i);
                if (id > 0) {
                    saveData->UpdatePartyTime(id);
                    if (saveData->GetPartyTime(id) % 7560 == 0) {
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








        // Mutation: volume 2's groups; each pass stops once an event disables the manager
        for (grp = 50; grp < 100; grp++) {
            if (eventMng->enablePhase < 0) {
                break;
            }
            eventSub(grp);
        }
        if (volumeNum == 2) {
            for (grp = 100; grp < 150; grp++) {
                if (eventMng->enablePhase < 0) {
                    break;
                }
                eventSub(grp);
            }
        }
        for (grp = 150; grp < 200; grp++) {
            if (eventMng->enablePhase < 0) {
                break;
            }
            eventSub(grp);
        }
        for (grp = 250; grp < 300; grp++) {
            if (eventMng->enablePhase < 0) {
                break;
            }
            eventSub(grp);
        }
        for (grp = 350; grp < 400; grp++) {
            if (eventMng->enablePhase < 0) {
                break;
            }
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

            eventMng->enablePhase = 1;
            while (eventMng->enablePhase == 1) {
                tscb->Breath(1);
            }
            break;
        case 2:

            eventMng->enablePhase = 3;
            while (eventMng->enablePhase == 3) {
                tscb->Breath(1);
            }
            break;
        case 4:
            if (worldman->hackFlag == 3) {
                if (ccMenu) {
                    ccMenu->interNoiz = 1;
                }
            }
            SetEnablePhase(eventMng, 5);
            break;
        }
    }
}

static void eventSub(int grp)
{
    ccEvTbl* tbl;
    signed short* eot;
    int ev;
    if (saveData->eventFlag[grp] & 0x4000000000000000L) {
        return;
    }
    if (saveData->eventFlag[grp] & 0x8000000000000000L) {
        return;
    }
    tbl = eventTbl[grp / 50];
    eot = tbl[grp % 50].tbl;
    if (!eot) {
        return;
    }
    if (!eventMng->CheckOpen(eot, grp, -1, 2)) {
        return;
    }

    eventMng->ClearCurrentOpen();

    ev = 0;
    for (; ev < 62; ev++) {
        // -1 terminates; the empty arm is intentional
        if (*eot != -1) {
        }
        else {
            break;
        }

        while (*eot == -2) {
            eot = eventMng->SetCurrentOpen(eot);
        }

        if (!(saveData->eventFlag[grp] & ((slong)1 << ev))) {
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

void ccEventFlagSet(int grp)
{
    ccEvTbl* tbl;
    signed short* eot;
    int ev;
    if (saveData->eventFlag[grp] & 0x4000000000000000L) {
        return;
    }
    if (saveData->eventFlag[grp] & 0x8000000000000000L) {
        return;
    }
    tbl = eventTbl[grp / 50];
    eot = tbl[grp % 50].tbl;
    if (!eot) {
        return;
    }
    eventMng->CheckOpen(eot, grp, -1, 0);
    ev = 0;
    for (; ev < 62; ev++) {
        // -1 terminates; the empty arm is intentional
        if (*eot != -1) {
        }
        else {
            break;
        }

        while (*eot == -2) {
            eot = eventMng->SetCurrentOpen(eot);
        }
        eventMng->CheckOpen(eot, grp, ev, 0);
        eventMng->Execute(eot, grp, ev, 1);
    }
}

void ccEntryEventMng()
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR rot;

    // Mutation: field 126 enters nothing
    if (game->field == 126) {
        return;
    }
    for (int i = 0; i < 16; i++) {
        ccEvEntry* ent = eventMng->GetEntry(i);

        if (ent->type != -1) {
            int t = 1 << ent->type;

            if (t & 7) {
                for (int i = 0; i < 5; i++) {
                    if (ent->code == RegistryIDOf(&ccSpcManager, i)) {
                        ccSpcChar* ch = ccSpcManager.GetCharPtr(i);

                        if (ent->marker >= 0) {
                            switch (game->GetArea()) {
                            case 0:
                                // Mutation: marker 99 keeps the character where it stands
                                if (ent->marker < 99) {
                                    ccDummyPosRotChunk* dmy = EventMarker(markerEvTbl[ent->marker]);

                                    sceVu0CopyVector(pos, dmy->pos);
                                    sceVu0CopyVector(rot, dmy->rot);
                                }
                                else {
                                    sceVu0CopyVector(pos, ch->pos);
                                    sceVu0CopyVector(rot, ch->dirc);
                                }
                                break;
                            case 1:
                            case 2: {
                                ccEvPos* ep = 0;

                                for (int i = 0; i < 16; i++) {
                                    ep = eventMng->GetEvPos(i);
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
                    ep = eventMng->GetEvPos(i);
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
                ccChar* ch = 0;

                if (t & 0x10) {
                    ch = ccSetMerchant(ent->code);
                }
                // Mutation: event NPCs place themselves
                else if (ent->param == -1) {
                    ccSetEventRtownPC(ent->code);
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
                                ep = eventMng->GetEvPos(i);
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
        ccEvEntryMc* ent = eventMng->GetEntryMc(i);

        if (ent->type != -1) {
            if (ent->type == 0 || ent->type == 1) {
                ccEvPos* ep = 0;

                for (int i = 0; i < 16; i++) {
                    ep = eventMng->GetEvPos(i);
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
        // Mutation: town 4 gets its random NPCs too
        case 4:
            ccSetChibiGuso();
            ccEntryRandomNpc();
            break;
        }
    }
}

static void ccEntryRandomNpc()
{
    if (game->area == 0) {
        for (int i = 0; i < 16; i++) {
            int id = eventMng->registNpc[i];
            if (id != -1) {
                ccSetRtownPC(id, i);
            }
        }
    }
}

void ccRegisterEventMng(int flag)
{
    ccInitRegisterAll();

    // Mutation: field 126 registers nothing
    if (game->field == 126) {
        return;
    }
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
            ccEvEntry* ent = eventMng->GetEntry(i);
            int t = ent->type;
            if (t != -1) {
                if (t & 0x40) {
                    de = 1;
                    break;
                }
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
        ccEvEntry* ent = eventMng->GetEntry(i);
        int t = ent->type;
        if (t != -1) {
            t = 1 << t;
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
        ccEvEntryMc* ent = eventMng->GetEntryMc(i);
        if (ent->type != -1) {
            int lid;
            if (ent->type == 0) {
                lid = ent->code;

                ccRegisterEnemyOne(lid);
            }
            else if (ent->type == 1) {
                ccRegisterGimmick(ent->code);
            }
        }
    }

    AddRegistNpcNum(eventMng, ccSpcManager.registryNum);

    ccRegisterRandomNpc(eventMng->registNpcNum);
}

static void ccRegisterDifficultyEnemy()
{
    int ltp;
    int lsv;
    int lrk;

    switch (game->area) {
    case 0:
        break;
    case 1:
    case 2:
        if (game->field > 0) {
            lsv = game->server;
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

            // Mutation: dungeon types 8 and 9 add no floor bonus
            if (game->area == 2 && worldman->GetDungeonType() != 8 && worldman->GetDungeonType() != 9) {
                int fl = game->floor + 1;

                if (fl < 0) {
                    fl = 0;
                }

                lrk += fl;
            }
        }
        else {
            lsv = game->server;
            ltp = worldman->GetFieldAttrb();
            WORDPARAM* wp = worldman->wordparam;
            lrk = (wp->areaLevel - 1) * 25 + 10 + wp->enemyOfs;
            if (game->area == 2 && worldman->GetDungeonType() != 8 && worldman->GetDungeonType() != 9) {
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
    // Mutation: NPCs for the extra random slots, unlocked by event flags
    static int extraNpc[6] = { 180, 181, 183, 182, 120, 121 };

    if (game->area == 0) {
        for (int i = 0; i < 16; i++) {
            SetRegistNpc(eventMng, i, -1);
        }

        int m = 16 - entNum;
        switch (game->server) {
        case 1:
            m -= 2;
            break;
        case 2:
            m -= 6;
            break;
        case 3:
            m -= 2;
            break;
        case 4:
            m -= 10;
            break;
        }
        if (m > 0) {
            char list[56];

            for (int i = 0; i < 56; i++) {
                list[i] = 0;
            }
            if (!CheckEventFlag(saveData, 300, 62)) {
                list[50] = 1;
                list[51] = 1;
                list[52] = 1;
            }
            if (!CheckEventFlag(saveData, 358, 62)) {
                list[53] = 1;
            }
            if (!CheckEventFlag(saveData, 315, 62)) {
                list[54] = 1;
                list[55] = 1;
            }

            for (int i = 0; i < m; i++) {
                int id;

                if (i < 3) {
                    id = ccRand() % 50;
                }
                else {
                    id = ccRand() % 56;
                }
                if (id < 0) {
                    id = -id;
                }
                for (;;) {
                    if (!list[id]) {
                        list[id] = 1;
                        if (id > 49) {
                            id = extraNpc[id - 50];
                        }
                        else {
                            id += 30;
                        }
                        SetRegistNpc(eventMng, i, id);
                        ccRegisterNpc(id);
                        break;
                    }
                    id++;
                    if (id >= 56) {
                        id = 0;
                    }
                }
            }
        }
    }
}

int gtHackFlag;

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
