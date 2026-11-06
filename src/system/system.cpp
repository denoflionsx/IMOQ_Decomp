// The system object: hardware and library setup, the frame loop, display
// modes and double buffering.
//
// As in the game, this is one compile that includes the other system files
// first (the game's debug info has one file-level unit for all of main
// 0x100370-0x10B624). Their functions, data and vtables come out of this
// object in that order, and -inline auto lets later files inline earlier
// files' functions.
// The command line is -O2,p; the files' code is level 4. Header inlines
// defined before this pragma (ccLight::CheckRange in libcc3d.h) keep the
// command line's unscheduled code, as in the game.
// Debug symbols off for the headers parsed before the level-4 pragma: the game has
// no debug-info entries for the inline copies they produce (ccLight::CheckRange,
// ccDrawPacketCtrl::AddPacketBack).
#pragma sym off
#include "system/libcc3d.h"
#include "system/sysdl.h"
#pragma sym on
#pragma optimization_level 4
#include "system/sysmem.cpp"
#include "system/sysdebug.cpp"
#include "system/syshelper.cpp"
#include "system/syspad.cpp"
#include "system/sysframe.cpp"
#include "system/sysdl.cpp"
#include "system/sysblt.cpp"
#include "system/sysview.cpp"
#include "system/sysdrawenv.cpp"
#include "system/sysaxis.cpp"
#include "system/syslayer.cpp"
#include "system/syspcm.cpp"

#include "cchalt.h"
#include "eekernel.h"
#include "include_asm.h"
#include "libdev.h"
#include "libdma.h"
#include "libgraph.h"
#include "libsdr.h"
#include "libvu0.h"
#include "sifrpc.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/shadow.h"
#include "system/sysblt.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/syspcm.h"
#include "system/system.h"
#include "system/system_ctor.h"
#include "system/sysframe.h"
#include "system/sysview.h"

#define T0_COUNT ((volatile unsigned int*)0x10000000)
#define T0_MODE ((volatile unsigned int*)0x10000010)
#define D1_CHCR ((volatile unsigned int*)0x10009000)
#define D1_MADR ((volatile unsigned int*)0x10009010)
#define D1_QWC ((volatile unsigned int*)0x10009020)
#define D1_TADR ((volatile unsigned int*)0x10009030)
#define D_STAT ((volatile unsigned int*)0x1000E010)
#define D_ENABLER ((volatile unsigned int*)0x1000F520)
#define D_ENABLEW ((volatile unsigned int*)0x1000F590)
#define GS_DISPFB1 ((volatile unsigned long*)0x12000070)
#define GS_DISPLAY1 ((volatile unsigned long*)0x12000080)
#define GS_CSR ((volatile unsigned long*)0x12001000)

#define DmaAddr(a) ((unsigned int)(a) & 0x0FFFFFFF)
#define ExitHandler() asm volatile("sync.l; ei")

// A DMA tag pair whose second tag holds a function to call when the chain
// reaches it.
class ccDmaFuncTag {  // size 0x20
public:
    /* 0x00 */ sceDmaTag dmaTag;
    /* 0x10 */ sceDmaTag dmaTag2;
};

struct ccIntcEntry {
    int cause;
    int (*handler)(int);
};

extern unsigned int ccInitDL_dsmS[];
extern unsigned int ccInitDL_dsmE[];
static void ccRefrashDL();

float ccDefAmbientColor[4] = {0.35f, 0.35f, 0.35f, 0.0f};
float ccDefLightColor[4] = {0.65f, 0.65f, 0.65f, 0.0f};
float ccDefBlackColor[4] = {0.0f, 0.0f, 0.0f, 0.0f};
float col255to1Vector[4] = {1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f};
float FZeroVector[4] = {0.0f, 0.0f, 0.0f, 0.0f};
float FZeroPosition[4] = {0.0f, 0.0f, 0.0f, 1.0f};
ccChunkIndex nullTexIndex = {0, "NULL", 0x300};
ccChunkIndex nullClutIndex = {0, "NULL", 0x400};
const unsigned long alphaBlendTbl[9] = {
    0x44, 0x48, 0x42, 0x09, 0x09, 0x8000000064, 0x8000000068, 0x8000000062, 0x8000000064,
};

static ccIntcEntry IntcList[1] = {{0, 0}};

ccSystem* ccSys;
static unsigned char dma1trans;
static unsigned int tick;
static short interMode;


// The number of frame-buffer pages for a w x h buffer; 16-bit formats have
// 64-line pages, the others 32-line ones. The name is ours.
inline int ccGetFramePageNum(unsigned char psm, unsigned short w, unsigned short h)
{
    short bw;
    short bh;

    bw = (w + 63) / 64;
    if (psm == PSMZ16S || psm == PSMZ16 || psm == PSMCT16S || psm == PSMCT16) {
        bh = (h + 63) / 64;
    } else {
        bh = (h + 31) / 32;
    }
    return bw * bh;
}

// Count down the running actuator step of a pad. The name is ours.
inline void ccPadActTimer(ccPad* pad)
{
    int time;

    while (pad->actCtrlNum > 0 && pad->actCtrl[pad->actCtrlNum].time == 0) {
        pad->actCtrlNum--;
    }
    if (pad->actCtrlNum > 0) {
        time = pad->actCtrl[pad->actCtrlNum].time;
        time -= ccSys->GetFrameRate();
        if (time < 0) {
            time = 0;
        }
        pad->actCtrl[pad->actCtrlNum].time = time;
    }
}

// Clear every layer's sort list and flip its page. The name is ours.
inline void ccFlipLayerAll()
{
    ccLayer* l;

    for (l = ccLayer::root; l; l = l->next) {
        l->sort.root = 0;
        if (!l->flipFlag) {
            l->page = (l->page + 1) & 1;
        }
    }
}

// Install the interrupt handlers of IntcList. The name is ours.
inline void ccAddIntcHandlers()
{
    ccIntcEntry* e;

    for (e = IntcList; e->cause; e++) {
        AddIntcHandler(e->cause, e->handler, -1);
        EnableIntc(e->cause);
    }
}

// Run every view's SetFrame again with its own settings. The name is ours.
inline void ccResetViewFrameAll()
{
    ccView* v;

    for (v = ccView::root; v; v = v->next) {
        v->SetFrame(v->x, v->y, v->w, v->h, v->cx, v->cy, v->ax, v->ay);
    }
}

// The D_STAT tests return through a shared label after the last return: the
// branch-chaining pass then leaves the block predecessor lists empty, which gives
// the game's delay slots. id is computed before irq for the game's registers.
static void DmacVIF1()
{
    unsigned int dStat;
    unsigned int d1chcr;
    unsigned int id;
    unsigned int irq;
    unsigned int asp;
    ccDmaFuncTag* ft;

    dStat = *D_STAT;
    if (dStat & 0x4000) {
        goto ret;
    }
    if (dStat & 0x2000) {
        goto ret;
    }
    if (dStat & 0x8000) {
        goto ret;
    }
    d1chcr = *D1_CHCR;
    id = (d1chcr >> 24) & 0x70;
    irq = (d1chcr >> 31) & 1;
    asp = (d1chcr >> 4) & 3;
    if (irq == 1) {
        return;
    }
    if (id == 0x50 && asp == 2) {
        return;
    }
    if (id == 0x60 && asp == 0) {
        return;
    }
    if (id != 0x70 && id != 0) {
        return;
    }
    ft = (ccDmaFuncTag*)(*D1_MADR - 0x10);
    if (ft->dmaTag.next == 0) {
        ccSys->vif1Pcount = *T0_COUNT;
        iDisableDmac(1);
        dma1trans = 0;
        ExitHandler();
        return;
    }
    if (ft->dmaTag2.p[0]) {
        ((void (*)(void*))ft->dmaTag2.p[0])((void*)ft->dmaTag2.p[1]);
    }
    *D1_QWC = 0;
    *D1_MADR = 0;
    *D1_TADR = DmaAddr(ft->dmaTag2.next);
    iFlushCache(0);
    *D1_CHCR = 0x145;
    ExitHandler();
    return;
ret:
    return;
}

static void VSyncCallBack()
{
    ccSys->frameRateCnt++;
    tick++;
    ExitHandler();
}

// The game inlines every level of the menu items' constructor chain: an
// explicit depth of at least 4 does that, the default ("smart") stops earlier.
#pragma inline_depth(4)

#ifdef NON_MATCHING
// The game inlines the constructors of ccSystem (menu items named "----"),
// ccView and ccDrawEnv, and ccLayer::Init.
void InitCCSys()
{
    unsigned int* data;
    int i;
    sceGsLoadImage gs_limage;
    sceDmaChan* dma0;

    sceDevVif0Reset();
    sceDevVu0Reset();
    sceGsResetPath();
    sceDmaReset(1);
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSdRemoteInit();
    data = (unsigned int*)_ccMalloc(0, 0x40000, 0, 0);
    for (i = 0; i < 0x10000; i++) {
        data[i] = 0;
    }
    {
        int i;

        for (i = 0; i < 0x100000; i += 0x10000) {
            sceGsSetDefLoadImage(&gs_limage, i / 64, 4, 0, 0, 0, 256, 256);
            FlushCache(0);
            sceGsExecLoadImage(&gs_limage, (u_long128*)data);
            sceGsSyncPath(0, 0);
        }
    }
    _ccFree(data);
    AddDmacHandler(1, (int (*)(int))DmacVIF1, 0);
    ccAddIntcHandlers();
    ccSys = new ccSystem;
    ccSys->Init();
    *T0_MODE = 0x83;
    *T0_COUNT = 0;
    ccSys->vif1Pcount = 0;
    ccSys->cpuPcount = 0;
    dma0 = sceDmaGetChan(0);
    dma0->chcr |= 0x40;
    sceDmaSend(dma0, ccInitDL_dsmE);
    ccSys->sysPacket = (ccDrawPacket*)_ccMalloc(0, sizeof(ccDrawPacket), 0, 0);
    if (ccSys->sysPacket) {
        ccSys->sysPacket->Init(0x300000);
    }
    sysLayer.Init(0, 0);
    ccLayer::active = &sysLayer;
    ccSys->debugLayer.Init(0x7FFE, 0);
    ccSys->stillLayer.Init(0x7FFF, ccSys->debugLayer.view);
    ccRefrashDL();
    ccDLSort::buffTop = (ccDLSortNode*)_ccMalloc(0, 0x5000, 0, 0);
    ccDLSort::buffNow = ccDLSort::buffTop;
    ccDLSort::buffEnd = (ccDLSortNode*)((char*)ccDLSort::buffTop + 0x5000);
    fontInit();
    cc3d = new ccDrawEnv;
    ccDrawEnv::active = cc3d;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/system/InitCCSys__Fv.s")
#endif

void ccSystem::Ctrl()
{
    int changeScreen;

    font = fontSys;
    font->SetType(0);
    pad[0].directSave = pad[0].direct;
    pad[1].directSave = pad[1].direct;
    do {
        ccShadowPacket::SetShadowPacketAll();
        if (stillFlag != 1) {
            cpuPcount = *T0_COUNT;
        }
        do {
            if (sceGsSyncPath(0, 0)) {
                sceGsResetPath();
                dma1trans = 0;
            }
        } while (dma1trans == 1);
        if (!vblankMode) {
            do {
                sceGsSyncV(0);
            } while (frameRate > frameRateCnt);
        }
        *T0_COUNT = 0;
        frameRateCnt = 0;
        count++;
        changeScreen = changeScreen_hf;
        if (!vblankMode) {
            if (changeScreen >= 0) {
                SetScreenModeMain();
            } else {
                FlushCache(0);
                SwapDoubleBuffer(page ^ 1);
            }
        }
        fontSend(&stillLayer);
        ccLayer::AddAll(rootTagDMA1);
        if (changeScreen < 0) {
            SendDMA();
            iEnableDmac(1);
        }
        ccPadActTimer(&ccSys->pad[0]);
        ccPadActTimer(&ccSys->pad[1]);
        ccSys->pad[0].Read();
        ccSys->pad[1].Read();
        ccRefrashDL();
        ccDLSort::buffNow = ccDLSort::buffTop;
    } while (stillFlag == 1);
    font = fontDef;
}

static void ccRefrashDL()
{
    ccSys->RefrashDMA();
    ccFlipLayerAll();
    ccDrawPacket::UnifyFreeWorkAll();
}

void ccSystem::Init()
{
    ccSys->spadAdrs = 0x70000000;
    ccSys->spadWork = 0x70000000;
    ccSys->spadSw = 1;
    count = 0;
    page = 0;
    vblankMode = 0;
    changeScreen_w = 0;
    changeScreen_h = 0;
    changeScreen_hf = -1;
    stillFlag = 0;
    pMeterSW = 1;
    memStatusSW = 0;
    harfMode = 0;
    screenW = 0;
    screenH = 0;
    zbuffSw = 1;
    sbuffSw = 0;
    fbuffType = PSMCT32;
    zbuffType = PSMZ32;
    sbuffType = PSMZ32;
    bgColor = 0;
    noendThreadCnt = 0;
    gsDisplayDxOffs = 0;
    gsDisplayDyOffs = 0;
    gsDisplayDx = 0;
    gsDisplayDy = 0;
    SetScreenMode(512, 448, 0);
    SetScreenModeMain();
    SetFrameRate(1);
    dataFileDir = "cdrom0:\\DATA\\";
    ccSys->pad[0].Init(0, 0);
    ccSys->pad[1].Init(1, 0);
    padDeviceFlag = 0;
}

void ccSystem::RefrashDMA()
{
    sceDmaTag* dp;

    dp = rootTagBuff[count & 1];
    sendTagDMA1 = dp;
    *(u_long128*)dp = 0;
    dp->id = 0x30;
    dp->next = (sceDmaTag*)ccInitDL_dsmS;
    dp->qwc = ((unsigned int)ccInitDL_dsmE - (unsigned int)ccInitDL_dsmS + 15) >> 4;
    dp++;
    rootTagDMA1 = dp;
    *(u_long128*)dp = 0;
    dp->id = 0x20;
    dp->next = dp + 1;
    dp++;
    *(u_long128*)dp = 0;
    dp->id = 0x70;
    dp++;
    *(u_long128*)dp = 0;
    dp->id = 0x70;
}

void ccSystem::SendDMA()
{
    sendTagDMAOld = sendTagDMA1;
    *D1_QWC = 0;
    *D1_MADR = 0;
    *D1_TADR = DmaAddr(sendTagDMA1);
    *D_STAT = 2;
    FlushCache(0);
    dma1trans = 1;
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D1_CHCR = 0x145;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
}

void ccSystem::SetDisplayOffset(int x, int y)
{
    gsDisplayDxOffs = x;
    gsDisplayDyOffs = y;
    x += gsDisplayDx;
    if (x < 0) {
        x = 0;
    }
    if (x > 0xFFF) {
        x = 0xFFF;
    }
    y += gsDisplayDy;
    if (y < 0) {
        y = 0;
    }
    if (y > 0x7FE) {
        y = 0x7FE;
    }
    db.disp[0].display.DX = x;
    db.disp[1].display.DX = x;
    db.disp[0].display.DY = y;
    db.disp[1].display.DY = y;
    if (!harfMode) {
        fsaaInfo[0].display1.DX = x;
        fsaaInfo[1].display1.DX = x;
        fsaaInfo[0].display1.DY = y + 1;
        fsaaInfo[1].display1.DY = y + 1;
    }
}

void ccSystem::SwapDoubleBuffer(int l_page)
{
    if (!harfMode) {
        *GS_DISPFB1 = *(unsigned long*)&db.disp[l_page].dispfb;
        *GS_DISPLAY1 = *(unsigned long*)&fsaaInfo[l_page].display1;
    }
    field = ((*GS_CSR >> 13) & 1) != 0;
    if (harfMode) {
        sceGsSetHalfOffset(l_page ? &db.draw1 : &db.draw0, 0x800, 0x800, field ^ 1);
    }
    sceGsSwapDBuff(&db, l_page);
    page = l_page;
}

void ccSystem::SetFrameRate(int frame)
{
    frameRate = frame;
    frameRateCnt = 0;
}

int ccSystem::GetFrameRate()
{
    return frameRate;
}

void ccSystem::SetScreenMode(unsigned short w, unsigned short h, unsigned int hf)
{
    changeScreen_w = w;
    changeScreen_h = h;
    changeScreen_hf = hf;
    vblankMode = 0;
}

#ifdef NON_MATCHING
void ccSystem::SetScreenModeMain()
{
    int hf;
    unsigned short fh;
    int adrs;
    unsigned int* clearBuff;
    int i;
    int tailAdrs;
    sceGsLoadImage gs_limage;

    hf = changeScreen_hf;
    if (changeScreen_h <= 256) {
        hf = 0;
    }
    harfMode = hf;
    screenW = changeScreen_w;
    screenH = changeScreen_h;
    fh = changeScreen_h <= 256 ? 256 : 512;
    displayH = fh;
    if (hf) {
        fh >>= 1;
        screenH >>= 1;
    }
    screenAspect = 4.0f / 3.0f * screenH / screenW;
    fbuffAdrs[0] = 0;
    fbuffAdrs[1] = ccGetFramePageNum(fbuffType, screenW, screenH) * 32;
    tailAdrs = ccGetFramePageNum(fbuffType, screenW, fh) * 64;
    zbuffAdrs = tailAdrs;
    tailAdrs += zbuffSw ? ccGetFramePageNum(fbuffType, screenW, fh) * 32 : 0;
    sbuffAdrs = tailAdrs;
    tailAdrs += sbuffSw ? ccGetFramePageNum(sbuffType, screenW, fh) * 32 : 0;
    buffEndAdrs = tailAdrs;
    if (frameBuffer.page.size) {
        ccHalt();
    }
    if (frameBuffer.free.adrs + frameBuffer.free.size < tailAdrs) {
        ccHalt();
    }
    frameBuffer.free.size = frameBuffer.free.adrs + frameBuffer.free.size - tailAdrs;
    frameBuffer.free.adrs = tailAdrs;
    frameBuffer.page.adrs = tailAdrs;
    if (changeScreen_h <= 256) {
        interMode = 0;
        sceGsResetGraph(0, interMode, 2, 1);
    } else if (!hf) {
        interMode = 1;
        sceGsResetGraph(0, interMode, 2, 0);
    } else {
        interMode = 1;
        sceGsResetGraph(0, interMode, 2, 1);
    }
    sceGsSetDefDBuff(&db, fbuffType, screenW, screenH, zbuffSw ? 3 : 0, zbuffType, 1);
    if (!hf) {
        db.disp[0].dispfb.FBP = fbuffAdrs[1] >> 5;
        db.draw1.frame1.FBP = fbuffAdrs[1] >> 5;
        db.draw0.zbuf1.ZBP = db.draw1.zbuf1.ZBP = zbuffAdrs >> 5;
    }
    zbuf_1 = (unsigned long)(zbuffAdrs >> 5) | ((unsigned long)fbuffType << 24);
    db.disp[0].pmode.ALP = 0;
    db.disp[1].pmode.ALP = 0;
    FlushCache(0);
    SwapDoubleBuffer(page);
    sceGsSyncPath(0, 0);
    FlushCache(0);
    SwapDoubleBuffer(page ^ 1);
    sceGsSyncPath(0, 0);
    clearBuff = (unsigned int*)_ccMalloc(0, 0x2000, 0, 0);
    for (i = 0; i < 0x800; i++) {
        clearBuff[i] = 0;
    }
    tailAdrs = zbuffAdrs * 64;
    for (adrs = 0; adrs < tailAdrs; adrs += 0x800) {
        sceGsSetDefLoadImage(&gs_limage, adrs / 64, 1, 0, 0, 0, 64, 32);
        FlushCache(0);
        sceGsExecLoadImage(&gs_limage, (u_long128*)clearBuff);
        sceGsSyncPath(0, 0);
    }
    _ccFree(clearBuff);
    if (!hf) {
        db.disp[0].pmode.EN1 = 1;
        db.disp[1].pmode.EN1 = 1;
        db.disp[0].pmode.ALP = 0x7F;
        db.disp[1].pmode.ALP = 0x7F;
        *(unsigned long*)&fsaaInfo[0].display1 = *(unsigned long*)&db.disp[0].display;
        *(unsigned long*)&fsaaInfo[1].display1 = *(unsigned long*)&db.disp[1].display;
        fsaaInfo[0].display1.DY = fsaaInfo[0].display1.DY + 1;
        fsaaInfo[1].display1.DY = fsaaInfo[1].display1.DY + 1;
    }
    gsDisplayDx = db.disp[0].display.DX;
    gsDisplayDy = db.disp[0].display.DY;
    SetDisplayOffset(gsDisplayDxOffs, gsDisplayDyOffs);
    sceGsSyncVCallback((int (*)(int))VSyncCallBack);
    ccResetViewFrameAll();
    changeScreen_hf = -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/system/SetScreenModeMain__8ccSystemFv.s")
#endif
