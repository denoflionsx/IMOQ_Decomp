// D:\usr\RpgUS\prog\source\mother.cpp
// The game's top-level thread: creates the game state, then switches between
// the title demo, the desktop, the top page, a new game and the game proper,
// loading each one's overlay and files. Also the pause screen and play time.

#include "include_asm.h"
#include "mwUtils_PS2.h"
#include "source/namemsg.h"

// The disc's volume number. It sits in .rodata, after the messages above;
// other files address it with lui/lw (see mother.h).
int volumeNum __attribute__((section(".rodata"))) __attribute__((aligned(8))) = 1;

#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/event.h"
#include "source/evmng.h"
#include "source/filelib.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/sndSYS.h"
#include "source/spcchar.h"
#include "source/stream.h"
#include "source/wavetbl.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/system.h"
#include "system/thread.h"

class EVENTAREA_INFO {  // size 0x54
public:
    /* 0x00 */ int code;
    /* 0x04 */ char* wordA;
    /* 0x08 */ char* wordB;
    /* 0x0C */ char* wordC;
    /* 0x10 */ int server;
    /* 0x14 */ int circle;
    /* 0x18 */ int enemy;
    /* 0x1C */ int item;
    /* 0x20 */ int model;
};

// Defined in source/stream.cpp; only the calls this file makes.
class ccStreamLoadPlay {
public:
    int CheckPause();
    void ResetPause();
};

// The linker command file writes the overlay load addresses right after the
// exception table.
extern void* __overlay_info[];

void ccThCamera(void* data);
void ccThDtMenu(void* data);
void ccThFieldDisp(void* data);
void ccThEvent(ccTscb* tsm);
void ccThParticle(void* data);
void ccThEffect(void* data);
void ccThToppage(void* data);  // toppage
void ccThDemo(void* data);  // demo
void ccThDesktop(void* data);  // desktop
void ccThEntryCtrl(void* data);  // gcmn
void ccThGameCtrl(ccTscb* tsm);  // gcmn
void ccThMenu(void* data);  // gcmn
void ccThSkill(void* data);  // gcmn
void ccThSpc(void* data);  // gcmn
void ccAddRequestFileListDemo();  // demo
void ccAddRequestFileListDesktop();  // desktop
void ccAddRequestFileListToppage();  // toppage
void ccAddRequestFileListEntry();  // gcmn
void ccAddRequestFileListSpc();  // gcmn
void ccAddRequestFileListInu();  // gcmn
void ccStoreSpcCondition();  // gcmn
void initHitCheck();  // gcmn
void ccGetStartPositions(int a, int b, int c);  // gcmn
void rebootSpcManager();  // gcmn
void ccEnableThEvent(int phase);
void ccDisableThEvent();
void ccStartThEvent();
void ccRegisterEventMng(int del);
void ccAllSoundOff();
void ccSndBgmCtrl();
void fontSetup();
void fontOnFlip();
void fontOffFlip();
void fieldSel();
void dungeonSel();
void ccRequestLoadStream(int code);
void ccRequestLoadStreamGateHack(int code, int town, int field);
void ccInitRand();
void ccStartEvent(int type, int num);

unsigned char ResetOpFlg __attribute__((aligned(4)));
void* overlay_loadaddr_1 = __overlay_info[1];
void* overlay_loadaddr_2 = __overlay_info[2];
void* overlay_tbl[2] = { __overlay_info[1], __overlay_info[2] };
ccGame* game;

static void ccThMotherDelete(void* data);
static void ccThLoadOverlay(ccTscb* tsm);
static void ccSetupDemo();
static void ccSetupDesktop();
static void ccSetupToppage();
static void ccSetupNewGame();
// Nonmatching (4 instructions): the game loads game for EntryFade after the
// float constants, in v0; here it loads it first, in v1. The `{}` knob fixes
// the float order (QUIRKS.md).
#ifdef NON_MATCHING
static void ccSetupGameCtrl();
void ccSetFileListCmn();
void ccSetFileListGcmn();
void ccSetFileListTown();
void ccSetFileListField();
void ccSetFileListDungeon();
void ccSetFileListDemo();
void ccSetFileListDesktop();
void ccSetFileListToppage();

// Inline, as in the area files. The name is ours.
inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq =
        (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

// Inline, taking the game last: arguments bind right to left, so the game
// loads game before the value. The name is ours.
static inline void SetStatus(int st, ccGame* g)
{
    g->status = st;
}

static inline void SetEnableReset(int f, ccGame* g)
{
    g->enableReset = f;
}

static inline void SetGameStart(unsigned char f, ccSound* s)
{
    s->gameStart = f;
}

// Inline: the game loads game before the call. The names are ours.
static inline void FlipOn(ccGame* g)
{
    fontOnFlip();
    g->layer->OnFlipExcept();
}

// Inline, taking the layer: the game computes its address once. The name
// is ours.
static inline void DecFlip(ccLayer* l)
{
    if (--l->flipFlag < 0) {
        l->flipFlag = 0;
    }
}

static inline void FlipOff(ccGame* g)
{
    fontOffFlip();
    g->layer->OffFlipExcept();
    DecFlip(&ccSys->stillLayer);
    ccSleepNoSleepThread(1, 1);
}

// Inline, taking the fade first: the game loads the layer before the fade.
// The name is ours.
static inline void SetFadeLayer(ccScFade* f, ccLayer* l)
{
    f->layer = l;
}

// Inline: the game reads game once for both stores. The name is ours.
static inline void ClearBattle(ccGame* g)
{
    g->inBattle = 0;
    g->inBattleCnt = 0;
}

// Inline: the game reads game once for the whole shift. The name is ours.
static inline int PopRequest(ccGame* g)
{
    int req;

    req = g->request[0];
    g->request[0] = g->request[1];
    g->request[1] = g->request[2];
    g->request[2] = g->request[3];
    g->request[3] = 0;
    return req;
}

inline ccGame::ccGame()
{
    layer = new ccLayer(0xFE, 0);
    fade = new ccScFade;
    SetFadeLayer(fade, layer);
    Init();
}

void ccGame::Init()
{
    status = 0;
    request[0] = 0;
    request[1] = 0;
    request[2] = 0;
    request[3] = 0;
    setupMode = 0;
    gameCnt[0] = 0;
    gameCnt[1] = 0;
    gameCnt[2] = 0;
    gameCntTotal = 0;
    gameCntStop = 0;
    areaLevel = 0;
    pauseFlag = 0;
    enableReset = 0;
    InitScene();
}

void ccGame::ChangeRequest(int num, int sf)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (request[i] == 0) {
            request[i] = num;
            break;
        }
    }
    if (num != 6) {
        InitScene();
    }
    ccSnd->gameInterrupt();
    gameCnt[0] = 0;
    if (CheckSceneReplace()) {
        gameCnt[1] = 0;
    }
    if (areaPrev == 0 || areaPrev == -1) {
        gameCnt[2] = 0;
    }
    ccDisableThEvent();
    if (sf == 7) {
        FlipOff(this);
    }
}

void ccGame::InitScene()
{
    area = -1;
    areaPrev = -1;
    server = -1;
    town = -1;
    field = -1;
    dungeon = -1;
    floor = -1;
    block = -1;
    serverPrev = -1;
    townPrev = -1;
    fieldPrev = -1;
    dungeonPrev = -1;
    floorPrev = -1;
    blockPrev = -1;
    inBattle = 0;
    inBattleCnt = 0;
    inBattleDist = 2200.0f;
}

void ccGame::ChangeScene(int a, int t, int fd, int d, int f, int b)
{
    int town2server[8] = { 0, 1, 2, 3, 4, 0, 1, 2 };

    townPrev = town;
    if (t >= -1) {
        town = t;
        saveData->lastTown = t;
    }
    serverPrev = server;
    if (town >= 0) {
        server = town2server[town];
    }
    fieldPrev = field;
    if (fd >= -1) {
        field = fd;
    }
    dungeonPrev = dungeon;
    if (d >= -1) {
        dungeon = d;
    }
    floorPrev = floor;
    if (f >= -1) {
        floor = f;
    }
    blockPrev = block;
    if (b >= -1) {
        block = b;
    }
    areaPrev = area;
    if (a >= -1) {
        area = a;
    }
    inBattle = 0;
    inBattleCnt = 0;
    inBattleDist = 2200.0f;
    ChangeRequest(6, 7);
}

void ccGame::ChangeArea(int a, int n)
{
    switch (a) {
    case 0:
        ChangeScene(0, n, -1, -1, -1, -1);
        break;
    case 1:
        ChangeScene(1, -2, n, -1, -1, -1);
        break;
    case 2:
        ChangeScene(2, -2, -2, n, 0, 0);
        break;
    default:
        ChangeScene(0, 0, -1, -1, -1, -1);
        break;
    }
}

int ccGame::CheckSceneReplace()
{
    if (CompArea() == 0) {
        return 1;
    }
    if (CompTown() == 0) {
        return 1;
    }
    if (CompField() == 0) {
        return 1;
    }
    if (CompDungeon() == 0) {
        return 1;
    }
    return 0;
}

int ccGame::CompArea()
{
    int ret = 0;

    if (area == areaPrev) {
        ret = 1;
    }
    return ret;
}

int ccGame::CompTown()
{
    int ret = 0;

    if (town == townPrev) {
        ret = 1;
    }
    return ret;
}

int ccGame::CompField()
{
    int ret = 0;

    if (field == fieldPrev) {
        ret = 1;
    }
    return ret;
}

int ccGame::CompDungeon()
{
    int ret = 0;

    if (dungeon == dungeonPrev) {
        ret = 1;
    }
    return ret;
}

void ccGame::SetInBattle(int n)
{
    if (inBattleCnt <= 0) {
        if (inBattle != n) {
            inBattleCnt = 60;
            if (inBattle == 1 && n == 0) {
                n = 2;
            }
            inBattle = n;
        }
    } else {
        inBattleCnt--;
    }
}

void ccResetPlayTime()
{
    if (game) {
        game->gameCnt[0] = 0;
        game->gameCnt[1] = 0;
        game->gameCnt[2] = 0;
        game->gameCntTotal = 0;
        saveData->playTime = 0;
    }
}

// Nonmatching: the game loads game before each GetFrameRate call and keeps
// it in s0 (and shares the limit constant in the first test); here game is
// reloaded after each call.
#ifdef NON_MATCHING
void ccAddPlayTime()
{
    if (game && !game->gameCntStop) {
        game->gameCnt[0] += ccSys->GetFrameRate();
        if (game->gameCnt[0] > 215999940) {
            game->gameCnt[0] = 215999940;
        }
        game->gameCnt[1] += ccSys->GetFrameRate();
        if (game->gameCnt[1] > 215999940) {
            game->gameCnt[1] = 215999940;
        }
        game->gameCnt[2] += ccSys->GetFrameRate();
        if (game->gameCnt[2] > 215999940) {
            game->gameCnt[2] = 215999940;
        }
        game->gameCntTotal += ccSys->GetFrameRate();
        if (game->gameCntTotal > 215999940) {
            game->gameCntTotal = 215999940;
        }
        saveData->playTime += ccSys->GetFrameRate();
        if (saveData->playTime > 215999940) {
            saveData->playTime = 215999940;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/mother/ccAddPlayTime__Fv.s")
#endif

static void ccThMotherDelete(void* data)
{
    ccGame* g;

    g = game;
    if (g) {
        delete g->fade;
        delete g->layer;
        delete g;
    }
    delete saveData;
    delete saveSys;
    delete eventMng;
}

// Nonmatching: registers and the pad-status select (`move a0,zero; movn`)
// differ, and the pause loop reloads font in other places.
#ifdef NON_MATCHING
void ccThMother(void* data)
{
    ccTscb* tsm;
    int fn;
    ccFont* fb;
    ccTscb* evTscb;

    tsm = (ccTscb*)data;
    tsm->name = "MOTHER";
    tsm->mask |= 3;
    tsm->func = ccThMotherDelete;
    tsm->tmng = 0;
    ccSetFileListCmn();
    ccLoadResourceFL();
    fontSetup();
    ccStartThread(ccSoundMain, 0x70, 0x1000);
    tsm->Breath(1);
    ccSndSysWait();
    ccSetFileListGcmn();
    ccLoadResourceFL();
    game = new ccGame;
    saveSys = new ccSaveSys;
    saveData = new ccSaveData;
    eventMng = new ccEvent;
    evTscb = ccStartThread((void (*)(void*))ccThEvent, 0x20, 0x1000);
    tsm->Breath(1);
restart:
    ccAllSoundOff();
    SetStatus(0, game);
    FlipOn(game);
    ccDeleteAllThread();
    SetBgColor(ccSys, 0);
    cc3d->Reset();
    tsm->Breath(2);
    font = fontDef;
    font->SetAlpha(0x80);
    scFadeDef->Init();
    ccSys->SetFrameRate(1);
    ccSetFileListGcmn();
    ccFileExistCheck(0);
    game->Init();
    saveData->Init(1);
    eventMng->Init();
    ccStartEvent(1, 0);
    game->ChangeRequest(2, 7);
    while (1) {
        switch (PopRequest(game)) {
        case 1:
            goto restart;
        case 2:
            ccSetupDemo();
            break;
        case 3:
            ccSetupDesktop();
            break;
        case 4:
            ccSetupToppage();
            break;
        case 5:
            ccSetupNewGame();
            break;
        case 6:
            ccSetupGameCtrl();
            break;
        case 0x1000:
            FlipOn(game);
            ccDeleteAllThread();
            break;
        default:
            if (eventMng->enablePhase >= 4 && !game->pauseFlag && !(ccSys->pad[0].status ? 1 : 0)) {
                FlipOff(game);
                evTscb->mask &= ~2;
                ccSleepThread(evTscb);
                fn = game->fade->EntryFade(1, 0, 0x58000000, 0.0f, 0.0f, 512.0f, 384.0f);
                while (1) {
                    game->fade->SendPacket();
                    fb = font;
                    font = fontSys;
                    font->SetType(1);
                    font->SetAlpha(0x80);
                    font->dx = 16.0f * font->sx;
                    font->dy = 10.0f * font->sy;
                    font->SetColor(20);
                    font->MakePacketStr("P A U S E", 0);
                    font->SetType(0);
                    if (ccSys->pad[0].status ? 1 : 0) {
                        font->dx = 18.0f * font->sx;
                        font->dy = 16.0f * font->sy;
                        font->MakePacketStr("START button: Retun to game", 0);
                        font->SetColor(7);
                        if (ccSys->pad[0].push & 0x800) {
                            break;
                        }
                    }
                    font = fb;
                    tsm->Breath(1);
                }
                game->fade->DeleteFade(fn);
                ccWakeAllThread();
                ccBreathThread(1);
                FlipOn(game);
                ccWakeThread(evTscb);
                evTscb->mask |= 2;
            }
            break;
        }
        tsm->Breath(1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/mother/ccThMother__FPv.s")
#endif

int ccLoadOverlay(int num, char* fn)
{
    ccTscb* tsm;
    int ret;

    tsm = ccStartThread((void (*)(void*))ccThLoadOverlay, 0x11, 0xC00);
    tsm->param[0] = num;
    tsm->param[1] = (int)fn;
    tsm->param[2] = 1;
    while (tsm->param[2]) {
        ccBreathThread(1);
    }
    ret = tsm->param[3];
    ccDeleteThread(tsm);
    return ret;
}

static void ccThLoadOverlay(ccTscb* tsm)
{
    int num;
    char* fn;
    int ret;

    num = tsm->param[0] - 1;
    fn = (char*)tsm->param[1];
    tsm->name = "Overlay";
    tsm->mask |= 4;
    while (!(ret = mwLoadOverlay(fn, overlay_tbl[num]))) {
    }
    tsm->param[3] = ret;
    tsm->param[2] = 0;
    while (1) {
        tsm->Breath(1);
    }
}

static void ccSetupDemo()
{
    ccAllSoundOff();
    game->enableReset = 0;
    SetStatus(1, game);
    FlipOn(game);
    ccDeleteAllThread();
    SetBgColor(ccSys, 0);
    cc3d->Reset();
    ccBreathThread(2);
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    font->SetAlpha(0x80);
    scFadeDef->Init();
    ccSys->SetFrameRate(1);
    ccSndSQLoad(7);
    ccLoadOverlay(1, "cdrom0:\\DATA\\DEMO.PRG");
    saveData->NewGame(1);
    ccSetFileListDemo();
    ccLoadResourceFL();
    ccStartThread(ccThDemo, 0x21, 0x1000);
    ccStartThread(ccThDtMenu, 0x21, 0x1000);
    ccSndBgmCtrl();
}

static void ccSetupDesktop()
{
    game->enableReset = 0;
    SetStatus(2, game);
    FlipOn(game);
    ccDeleteAllThread();
    SetBgColor(ccSys, 0);
    cc3d->Reset();
    ccBreathThread(2);
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    font->SetAlpha(0x80);
    scFadeDef->Init();
    ccStartThEvent();
    ccEnableThEvent(0);
    if (game->request[0]) {
        return;
    }
    ccLoadOverlay(1, "cdrom0:\\DATA\\DESKTOP.PRG");
    ccSetFileListDesktop();
    ccFileExistCheck(0);
    ccAllSoundOff();
    ccEnableThEvent(2);
    if (game->request[0]) {
        return;
    }
    ccSndChangeData(&Wave[saveData->dtBgm], -1);
    ccLoadResourceFL();
    ccSys->SetFrameRate(1);
    SetEnableReset(1, game);
    ccStartThread(ccThDtMenu, 0x21, 0x1000);
    ccStartThread(ccThDesktop, 0x21, 0x4000);
    ccEnableThEvent(4);
    if (game->request[0]) {
        return;
    }
    scFadeDef->Init();
    SetGameStart(1, ccSnd);
    ccSndBgmCtrl();
}

static void ccSetupToppage()
{
    game->enableReset = 0;
    SetStatus(3, game);
    FlipOn(game);
    ccDeleteAllThread();
    SetBgColor(ccSys, 0);
    cc3d->Reset();
    ccBreathThread(2);
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    font->SetAlpha(0x80);
    scFadeDef->Init();
    ccStartThEvent();
    ccEnableThEvent(0);
    if (game->request[0]) {
        return;
    }
    ccLoadOverlay(1, "cdrom0:\\DATA\\TOPPAGE.PRG");
    ccSetFileListToppage();
    ccFileExistCheck(0);
    ccEnableThEvent(2);
    if (game->request[0]) {
        return;
    }
    ccAllSoundOff();
    ccSndSQLoad(0);
    ccLoadResourceFL();
    ccSys->SetFrameRate(1);
    SetEnableReset(1, game);
    ccStartThread(ccThDtMenu, 0x21, 0x1000);
    ccStartThread(ccThToppage, 0x21, 0x800);
    ccEnableThEvent(4);
    if (game->request[0]) {
        return;
    }
    scFadeDef->Init();
    SetGameStart(1, ccSnd);
    ccSndBgmCtrl();
}

static void ccSetupNewGame()
{
    ccAllSoundOff();
    SetStatus(4, game);
    FlipOn(game);
    ccDeleteAllThread();
    SetBgColor(ccSys, 0);
    cc3d->Reset();
    ccBreathThread(2);
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    font->SetAlpha(0x80);
    scFadeDef->Init();
    ccLoadOverlay(1, "cdrom0:\\DATA\\GCMN.PRG");
    ccSys->SetFrameRate(2);
    saveData->InitSpcParam();
    if (saveData->newGameFlag != 1) {
        saveData->newGameFlag = 1;
    }
    saveData->SetSpcBaseMsg();
    worldman->Init();
    ccSpcManager.Initialise();
    ccPartyManager.InitParty();
    cameraInit(0);
}

static void ccSetupGameCtrl()
{
    ccTscb* tscb;
    int fn;
    int area;
    EVENTAREA_INFO* info;
    {}

    if (game->CheckSceneReplace()) {
        ccSoundFadeOut();
    }
    game->enableReset = 0;
    ccStoreSpcCondition();
    fn = game->fade->EntryFade(10, 0, 0x80000000, 0.0f, 0.0f, 512.0f, 384.0f);
    while (game->fade->CheckFade(fn)) {
        game->fade->SendPacket();
        ccBreathThread(1);
    }
    if (game->CheckSceneReplace()) {
        ccAllSoundOff();
    } else {
        ccEvVoiceStop();
    }
    SetStatus(5, game);
    FlipOn(game);
    ccDeleteAllThread();
    SetBgColor(ccSys, 0);
    game->fade->SendPacket();
    ccBreathThread(1);
    game->fade->SendPacket();
    ccBreathThread(1);
    ClearBattle(game);
    rpc3called = 0;
    rpc4called = 0;
    font = fontDef;
    font->SetAlpha(0x80);
    scFadeDef->Init();
    ccInitRand();
    ccStartThEvent();
    worldman->SetEventData();
    ccEnableThEvent(0);
    if (game->request[0]) {
        return;
    }
    area = game->area;
    switch (area) {
    case 0:
        if (game->CheckSceneReplace()) {
            if (game->areaPrev) {
                saveData->SetSpcItemTown();
            }
            saveData->SetTradeItemTown();
        }
        ccSetFileListTown();
        break;
    case 1:
        if (game->CheckSceneReplace() && !game->areaPrev) {
            saveData->SetTradeItemTown();
        }
        fieldSel();
        ccSetFileListField();
        break;
    case 2:
        if (game->CheckSceneReplace() && !game->areaPrev) {
            saveData->SetTradeItemTown();
        }
        dungeonSel();
        ccSetFileListDungeon();
        break;
    }
    ccFileExistCheck(0);
    ccEnableThEvent(2);
    if (game->request[0]) {
        return;
    }
    switch (area) {
    case 0:
        if (game->CheckSceneReplace()) {
            ccSndSQLoad(2);
        }
        break;
    case 1:
        if (game->CheckSceneReplace()) {
            info = worldman->GetEventAreaInfo(game->GetField());
            if (game->field && info->model == 1) {
                ccSndSQLoad(5);
            } else {
                ccSndSQLoad(3);
            }
        }
        break;
    case 2:
        if (game->CheckSceneReplace()) {
            ccSndSQLoad(4);
        } else if (worldman->specialRoom >= 0) {
            ccSndSQLoad(5);
        }
        break;
    }
    if (game->setupMode) {
        tscb = ccStartThread((void (*)(void*))ccThExecuteStream, 0x41, 0x1000);
        tscb->param[0] = 0x6B;
        ccBreathThread(1);
        while (!strPtr) {
            ccBreathThread(1);
        }
        while (1) {
            if (!strPtr || strPtr->CheckPause()) {
                break;
            }
            ccBreathThread(1);
        }
    }
    ccLoadResourceFL();
    if (game->setupMode && strPtr) {
        strPtr->ResetPause();
        while (tscb->param[0] != -1) {
            ccBreathThread(1);
        }
        ccDeleteThread(tscb);
    }
    SetEnableReset(1, game);
    initHitCheck();
    ccStartThread((void (*)(void*))ccThGameCtrl, 0x21, 0x800);
    ccStartThread(ccThMenu, 0x22, 0x2000);
    ccBreathThread(1);
    ccStartThread(ccThEntryCtrl, 0x40, 0x1000);
    ccStartThread(ccThFieldDisp, 0x60, 0x1000);
    ccStartThread(ccThCamera, 0x28, 0x800);
    ccStartThread(ccThSpc, 0x30, 0x800);
    if (area) {
        ccStartThread(ccThSkill, 0x52, 0x1000);
    }
    ccStartThread(ccThEffect, 0x50, 0x1000);
    ccStartThread(ccThParticle, 0x62, 0x800)->param[0] = 0;
    worldman->GO(area);
    ccGetStartPositions(1, 2, 3);
    rebootSpcManager();
    ccEnableThEvent(4);
    if (game->request[0]) {
        return;
    }
    SetGameStart(1, ccSnd);
    game->fade->ContinueFade(fn, 10, 0);
    while (game->fade->CheckFade(fn)) {
        game->fade->SendPacket();
        ccBreathThread(1);
    }
    game->fade->DeleteFade(fn);
    game->setupMode = 0;
    scFadeDef->Init();
    ccSndBgmCtrl();
}
#else
INCLUDE_ASM("asm/nonmatchings/source/mother/ccSetupGameCtrl__Fv.s")
#endif

void ccThExecuteStream(ccTscb* tsm)
{
    tsm->name = "EXECUTE STREAM";
    if (tsm->param[0] == 0x6B) {
        ccRequestLoadStreamGateHack(tsm->param[0], game->town, game->GetField());
    } else {
        ccRequestLoadStream(tsm->param[0]);
    }
    tsm->param[0] = -1;
    while (1) {
        tsm->Breath(1);
    }
}

ccFileList cmnFileList[7] = {
    { 0, "XASC00.CCS" },
    { 0, "XNOTE.CCS" },
    { 0, "XDL_LOAD.CCS" },
    { 0, "XDL_TIT.CCS" },
    { 0, "XALLOW0.CCS" },
    { 1, "XWINDOW.CCS" },
    { -1, 0 },
};
ccFileList gcmnFileList[32] = {
    { 1, "XWIN_BG.CCS" },
    { 5, "XWIN_VIR.CCS" },
    { 5, "XWIN_F00.CCS" },
    { 9, "CTU1BODY.CCS" },
    { 6, "DRAIN.CCS" },
    { 6, "PARTICLE.CCS" },
    { 6, "X104.CCS" },
    { 6, "X204.CCS" },
    { 6, "X304.CCS" },
    { 6, "X404.CCS" },
    { 6, "X504.CCS" },
    { 6, "X604.CCS" },
    { 6, "X704.CCS" },
    { 6, "X703.CCS" },
    { 6, "X705.CCS" },
    { 6, "X706.CCS" },
    { 8, "ctu0ski2" },
    { 8, "ctu0ski3" },
    { 8, "ctu0ski4" },
    { 8, "cbu0ski2" },
    { 8, "cbu0ski3" },
    { 8, "cbu0ski4" },
    { 8, "cha0ski2" },
    { 8, "cha0ski3" },
    { 8, "cha0ski4" },
    { 8, "cla0ski2" },
    { 8, "cla0ski3" },
    { 8, "cla0ski4" },
    { 8, "chb0ski2" },
    { 8, "chb0ski3" },
    { 8, "chb0ski4" },
    { -1, 0 },
};
ccFileList strcmnFileList = { 1, "STR8000E.CCS" };
ccFileList datadrainFileList = { 1, "STR8001E.CCS" };
ccFileList happyakuyujunFileList = { 1, "STR8800E.CCS" };

void ccSetFileListCmn()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
}

void ccSetFileListGcmn()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
}

void ccSetFileListTown()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
    ccRegisterEventMng(0);
    ccAddRequestFileListEntry();
    ccAddRequestFileListSpc();
    ccAddRequestFileListInu();
    worldman->RequestCCS(0);
    ccAddFileListOne(&happyakuyujunFileList);
}

void ccSetFileListTownDel()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
    ccRegisterEventMng(1);
    ccAddRequestFileListEntry();
    worldman->RequestCCS(0);
    ccAddFileListOne(&happyakuyujunFileList);
}

void ccSetFileListField()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
    ccRegisterEventMng(0);
    ccAddRequestFileListEntry();
    ccAddRequestFileListSpc();
    worldman->RequestCCS(1);
    ccAddFileListOne(&datadrainFileList);
}

void ccSetFileListFieldDel()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
    ccRegisterEventMng(1);
    ccAddRequestFileListEntry();
    worldman->RequestCCS(1);
    ccAddFileListOne(&datadrainFileList);
}

void ccSetFileListDungeon()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
    ccRegisterEventMng(0);
    ccAddRequestFileListEntry();
    ccAddRequestFileListSpc();
    worldman->RequestCCS(2);
    ccAddFileListOne(&datadrainFileList);
}

void ccSetFileListDungeonDel()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
    ccRegisterEventMng(1);
    ccAddRequestFileListEntry();
    worldman->RequestCCS(2);
    ccAddFileListOne(&datadrainFileList);
}

void ccSetFileListDemo()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
    ccAddRequestFileListDemo();
}

void ccSetFileListDesktop()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
    ccAddRequestFileListDesktop();
    ccAddFileListOne(&strcmnFileList);
    ccAddFileListOne(&datadrainFileList);
    ccAddFileListOne(&happyakuyujunFileList);
}

void ccSetFileListToppage()
{
    ccInitFileList();
    ccAddFileList(cmnFileList);
    ccAddFileList(gcmnFileList);
    ccAddFileListOne(&strcmnFileList);
    ccAddRequestFileListToppage();
}
