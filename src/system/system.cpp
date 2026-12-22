#line 2 "D:\\usr\\RpgUS\\prog\\system\\system.cpp"
#include "system/libcc3d.h"
#include "system/sysdl.h"

#pragma optimization_level 4
#ifdef VERSION_US
#pragma stale_helper_args(a0, a1)
#endif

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
#include "eeregs.h"
#include "libdev.h"
#include "libsdr.h"
#include "libvu0.h"
#include "sifrpc.h"
#include "system/font.h"
#include "system/shadow.h"
#include "system/sysblt.h"
#include "system/syshelper.h"
#include "system/syspcm.h"
#include "system/system.h"
#include "system/sysframe.h"
#include "system/sysview.h"
#ifdef VERSION_PAL
#include "source/mother.h"
#endif

#define DmaAddr(a) ((upointer)(a) & 0x0FFFFFFF)

struct INTCList {
    int cause;

    int (*handler)(int);
};

// ccInitDL.dsm's DMA data, kept out of small data
extern unsigned int ccInitDL_dsmS __attribute__((section(".vudata")));
extern unsigned int ccInitDL_dsmE __attribute__((section(".vudata")));
extern unsigned int mcVu0_Top __attribute__((section(".vudata")));

#ifdef VERSION_JP
void ccThLoadStream(void*);
extern unsigned char pcmFlag;
#elif defined(VERSION_US) || defined(VERSION_KR)
void ccThLoadStream(void*);
#endif

static void ccRefrashDL();

sceVu0FVECTOR col255to1Vector = { 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f };
sceVu0FVECTOR FZeroVector = { 0.0f, 0.0f, 0.0f, 0.0f };
sceVu0FVECTOR FZeroPosition = { 0.0f, 0.0f, 0.0f, 1.0f };
ccChunkIndex nullTexIndex = { 0, "NULL", 0x300 };
ccChunkIndex nullClutIndex = { 0, "NULL", 0x400 };
const ulong alphaBlendTbl[9] = {
    0x44, 0x48, 0x42, 0x09, 0x09, 0x8000000064, 0x8000000068, 0x8000000062, 0x8000000064,
};

ccSystem* ccSys;
unsigned char dma1trans;
unsigned int tick;

static INTCList IntcList[1] = { { 0, 0 } };

inline int ccGetFramePageNum(unsigned char psm, unsigned short w, int h)
{
    short bw;
    short bh;

    bw = (w + 63) / 64;
    switch (psm) {
    default:
        bh = (h + 31) / 32;
        break;
    case PSMCT16:
    case PSMCT16S:
    case PSMZ16:
    case PSMZ16S:
        bh = (h + 63) / 64;
        break;
    }

    return bw * bh;
}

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

static inline void ReadPadAll()
{
    ccPadActTimer(&ccSys->pad[0]);
    ccPadActTimer(&ccSys->pad[1]);
    ccSys->pad[0].Read();
    ccSys->pad[1].Read();
}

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

inline void ccResetViewFrameAll()
{
    ccView* v;

    for (v = ccView::root; v; v = v->next) {
        v->SetFrame(v->x, v->y, v->w, v->h, v->cx, v->cy, v->ax, v->ay);
    }
}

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

static void ccAddIntcHandlers()
{
    INTCList* e;

    for (e = IntcList; e->cause; e++) {
        AddIntcHandler(e->cause, e->handler, -1);
        EnableIntc(e->cause);
    }
}

static void ccAddDmacHandlers()
{
    AddDmacHandler(1, (int (*)(int))DmacVIF1, 0);
}

static inline void InitDLSortBuff()
{
    ccDLSort::buffTop = (ccDLSortNode*)ccMalloc(0x5000);
    ccDLSort::buffEnd = (ccDLSortNode*)((char*)ccDLSort::buffTop + 0x5000);
    ccDLSort::buffNow = ccDLSort::buffTop;
}

void InitCCSys()
{
    unsigned int* data;
    int i;

    sceDevVif0Reset();
    sceDevVu0Reset();
    sceGsResetPath();
    sceDmaReset(1);

    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSdRemoteInit();

    data = (unsigned int*)ccMalloc(0x40000);
    for (i = 0; i < 0x10000; i++) {
        data[i] = 0;
    }
    {
        int i;
        sceGsLoadImage gs_limage;
        for (i = 0; i < 0x100000; i += 0x10000) {
            sceGsSetDefLoadImage(&gs_limage, i / 64, 4, 0, 0, 0, 256, 256);
            FlushCache(0);
            sceGsExecLoadImage(&gs_limage, (u_long128*)data);
            sceGsSyncPath(0, 0);
        }
    }
    ccFree(data);

    ccAddDmacHandlers();
    ccAddIntcHandlers();

    ccSys = new ccSystem;
    ccSys->Init();

    *T0_MODE = 0x83;
    *T0_COUNT = 0;
    ccSys->vif1Pcount = 0;
    ccSys->cpuPcount = 0;
    sceDmaChan* dma0;

    dma0 = sceDmaGetChan(0);
    dma0->chcr.TTE = 1;
    sceDmaSend(dma0, &mcVu0_Top);

    ccSys->sysPacket = new ccDrawPacket(0x300000);

    sysLayer.Init(0, 0);
    ccLayer::active = &sysLayer;
    ccSys->debugLayer.Init(0x7FFE, 0);

    ccSys->stillLayer.Init(0x7FFF, ccSys->debugLayer.view);
    ccRefrashDL();

    InitDLSortBuff();

    fontInit();

    cc3d = new ccDrawEnv;
    ccDrawEnv::active = cc3d;
}

static short interMode;

void ccSystem::Ctrl()
{
    int changeScreen;

    font = fontSys;
    font->SetType(0);

    pad[0].directSave = pad[0].direct;
    pad[1].directSave = pad[1].direct;
    do {
        ccShadowPacket::SetShadowPacketAll();

#ifdef VERSION_PAL
        if (nowLoadingFlag) {
            ccDispNowLoading();
        }
#endif

        if (stillFlag != 1) {
            cpuPcount = *T0_COUNT;
        }

        do {
            if (sceGsSyncPath(0, 0)) {
                sceGsResetPath();
#ifndef VERSION_JP
                dma1trans = 0;
#endif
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
            }
            else {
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

        ReadPadAll();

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

static inline void ResetSpad()
{
    ccSys->spadAdrs = 0x70000000;
    ccSys->spadWork = 0x70000000;
    ccSys->spadSw = 1;
}

static inline void InitPadAll()
{
    ccSys->pad[0].Init(0, 0);
    ccSys->pad[1].Init(1, 0);
    padDeviceFlag = 0;
}

void ccSystem::Init()
{
    ResetSpad();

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

#ifdef VERSION_PAL
    SetScreenMode(512, 512, 0);
#else
    SetScreenMode(512, 448, 0);
#endif

    SetScreenModeMain();

    SetFrameRate(1);

    dataFileDir = "cdrom0:\\DATA\\";

    InitPadAll();
}

void ccSystem::RefrashDMA()
{
    sceDmaTag* dp;

    dp = rootTagBuff[count & 1];

    sendTagDMA1 = dp;
    *(u_long128*)dp = 0;
    dp->id = 0x30;
    dp->next = (sceDmaTag*)&ccInitDL_dsmS;
    dp->qwc = ((upointer)&ccInitDL_dsmE - (upointer)&ccInitDL_dsmS + 15) >> 4;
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
        *GS_DISPFB1 = *(ulong*)&db.disp[l_page].dispfb;
        *GS_DISPLAY1 = *(ulong*)&fsaaInfo[l_page].display1;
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

// Halts if pages are allocated or VRAM overflows
inline void SetFreeTop(ccFrameBuffer* fb, int adrs)
{
    int end;

    if (fb->page.size) {
        ccHalt();
    }

    end = fb->free.adrs + fb->free.size;
    if (end < adrs) {
        ccHalt();
    }

    fb->free.size = end - adrs;
    fb->free.adrs = adrs;
    fb->page.adrs = adrs;
}

void ccSystem::SetScreenModeMain()
{
    int hf;
    unsigned short fh;
#ifdef VERSION_JP
    int size;
#endif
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
        screenH >>= 1;
        fh >>= 1;
    }

    screenAspect = 4.0f / 3.0f * screenH / screenW;

#ifdef VERSION_JP
    size = ccGetFramePageNum(fbuffType, screenW, screenH) * 32;
    fbuffAdrs[0] = 0;
    fbuffAdrs[1] = size;
    adrs = ccGetFramePageNum(fbuffType, screenW, fh) * 64;

    size = zbuffSw ? ccGetFramePageNum(fbuffType, screenW, fh) * 32 : 0;
    zbuffAdrs = adrs;
    adrs += size;

    size = sbuffSw ? ccGetFramePageNum(sbuffType, screenW, fh) * 32 : 0;
    sbuffAdrs = adrs;
    adrs += size;

    buffEndAdrs = adrs;
    SetFreeTop(&frameBuffer, adrs);
#else
    ccFBTex buffer;

    buffer.size = ccGetFramePageNum(fbuffType, screenW, screenH) * 32;
    fbuffAdrs[0] = 0;
    fbuffAdrs[1] = adrs = buffer.size; // FAKEMATCH: retains the first framebuffer address in the cursor
    adrs = ccGetFramePageNum(fbuffType, screenW, fh);
    buffer.adrs = adrs * 64;

    buffer.size = zbuffSw ? ccGetFramePageNum(fbuffType, screenW, fh) * 32 : 0;
    zbuffAdrs = buffer.adrs;
    buffer.adrs += buffer.size;

    buffer.size = sbuffSw ? ccGetFramePageNum(sbuffType, screenW, fh) * 32 : 0;
    sbuffAdrs = buffer.adrs;
    buffer.adrs += buffer.size;

    buffEndAdrs = buffer.adrs;
    SetFreeTop(&frameBuffer, buffer.adrs);
#endif

    if (changeScreen_h <= 256) {
#ifdef VERSION_PAL
        sceGsResetGraph(0, interMode = 0, 3, 1);
#else
        sceGsResetGraph(0, interMode = 0, 2, 1);
#endif
    }
    else if (!hf) {
#ifdef VERSION_PAL
        sceGsResetGraph(0, interMode = 1, 3, 0);
#else
        sceGsResetGraph(0, interMode = 1, 2, 0);
#endif
    }
    else {
#ifdef VERSION_PAL
        sceGsResetGraph(0, interMode = 1, 3, 1);
#else
        sceGsResetGraph(0, interMode = 1, 2, 1);
#endif
    }

    sceGsSetDefDBuff(&db, fbuffType, screenW, screenH, zbuffSw == 0 ? 0 : 3, zbuffType, 1);

    if (!hf) {
        db.disp[0].dispfb.FBP = fbuffAdrs[1] >> 5;
        db.draw1.frame1.FBP = fbuffAdrs[1] >> 5;
        db.draw0.zbuf1.ZBP = db.draw1.zbuf1.ZBP = zbuffAdrs >> 5;
    }

    zbuf_1 = (ulong)(zbuffAdrs >> 5) | ((ulong)fbuffType << 24);

    db.disp[0].pmode.ALP = 0;
    db.disp[1].pmode.ALP = 0;
    FlushCache(0);
    SwapDoubleBuffer(page);
    sceGsSyncPath(0, 0);

    FlushCache(0);
    SwapDoubleBuffer(page ^ 1);
    sceGsSyncPath(0, 0);

    clearBuff = (unsigned int*)ccMalloc(0x2000);

    for (i = 0; i < 0x800; i++) {
        clearBuff[i] = 0;
    }

    tailAdrs = zbuffAdrs * 64;

#ifdef VERSION_US
    for (adrs = 0; adrs < tailAdrs; adrs += 0x800) {
        sceGsSetDefLoadImage(&gs_limage, adrs / 64, 1, 0, 0, 0, 64, 32);
        FlushCache(0);
        sceGsExecLoadImage(&gs_limage, (u_long128*)clearBuff);
        sceGsSyncPath(0, 0);
    }
#else
    int b;
    int a = 0;
    if (0 < tailAdrs) {
        b = 0;
        do {
            sceGsSetDefLoadImage(&gs_limage, b, 1, 0, 0, 0, 64, 32);
            FlushCache(0);
            sceGsExecLoadImage(&gs_limage, (u_long128*)clearBuff);
            sceGsSyncPath(0, 0);
            a += 0x800;
            b += 32;
        } while (a < tailAdrs);
    }
#endif

    ccFree(clearBuff);

    if (!hf) {
        db.disp[0].pmode.EN1 = 1;
        db.disp[1].pmode.EN1 = 1;
        db.disp[0].pmode.ALP = 0x7F;
        db.disp[1].pmode.ALP = 0x7F;
        *(ulong*)&fsaaInfo[0].display1 = *(ulong*)&db.disp[0].display;
        *(ulong*)&fsaaInfo[1].display1 = *(ulong*)&db.disp[1].display;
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
