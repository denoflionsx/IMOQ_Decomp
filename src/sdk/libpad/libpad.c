#include "sif.h"
#include "eekernel.h"
#include "libpad.h"
#include "sifrpc.h"
#if defined(VERSION_US) || defined(VERSION_JP)
#include "stdio.h"
#endif
#include "string.h"
#include "types.h"

typedef struct {
    unsigned char data[32];
    unsigned char unk_20[16];
    unsigned char act[4][4];
    unsigned char comb[4][4];
    unsigned short modeTbl[4];
    int frame;
    unsigned char unk_5C[4];
    int size;
    unsigned char infoLevel;
    unsigned char modeId;
    unsigned char maskLevel;
    unsigned char unk_67;
    unsigned char nmode;
    unsigned char curMode;
    unsigned char nact;
    unsigned char ncomb;
    unsigned char unk_6C[4];
    unsigned char state;
    unsigned char reqState;
    unsigned char infoValid;
    unsigned char unk_73[6];
    unsigned char buttonMask[4];
    unsigned char unk_7D[3];
} PadDmaFrame;

typedef struct {
    int frame;
    int command;
    int size;
    unsigned char data[20];
} PadCommand;

typedef struct {
    PadDmaFrame* dmaArea;
    PadCommand* cmdBuf;
    PadCommand* iopBuf;
    unsigned int dmaId;
    int opened;
    int unk_14;
    int unk_18;
} PadSlot;

typedef struct {
    unsigned char bytes[12];
} PadVrefParam;

static sceSifClientData padsif[2];
static PadSlot PadInfo[2][4];
static PadCommand dma_iop_data[2][4] __attribute__((aligned(64)));
static spointer buffer[32] __attribute__((aligned(64)));

#if defined(VERSION_KR) || defined(VERSION_PAL)
static char __ps2_libinfo__[16] = "PsIIlibpad  2500";
#else
static char __ps2_libinfo__[16] = "PsIIlibpad  2410";
#endif
static int isInit __attribute__((section(".data"))) = 0;
static int isWarning = 1;

static int _send_to_iop(int, int);
static int scePadInit2(int);
static PadDmaFrame* scePadGetDmaStr(int, int);
int scePadGetFrameCount(int, int);
void scePadStateIntToStr(int, char*);
static int scePadSetReqState(int, int, int);
void scePadReqIntToStr(int, char*);
int scePadInfoComb(int, int, int, int);
static int scePadGetButtonMask(int, int);
static int scePadSetButtonInfo(int, int, int);
int scePadExitPressMode(int, int);
static int scePadSetVrefParam(int, int, const unsigned char*);
static int scePadGetPortMax(void);
int scePadGetSlotMax(int);
static int scePadGetModVersion(void);

static int _send_to_iop(int port, int slot)
{
    sceSifDmaData dma[16];
    PadCommand* cmd = PadInfo[port][slot].cmdBuf;
    PadCommand* dest;
    unsigned int id;

    if (PadInfo[port][slot].dmaId != 0 && sceSifDmaStat(PadInfo[port][slot].dmaId) >= 0) {
        if (isWarning) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            scePrintf("libpad: sceSifSetDma faild\n");
#else
            printf("libpad: sceSifSetDma faild\n");
#endif
        }

        return 0;
    }

    cmd->frame++;
    dest = PadInfo[port][slot].iopBuf + (cmd->frame & 1);
    SyncDCache(cmd, cmd + 1);
    dma[0].addr = (upointer)dest;
    dma[0].data = (upointer)cmd;
    dma[0].size = sizeof(*cmd);
    dma[0].mode = 0;
    id = sceSifSetDma(dma, 1);
    if (id == 0) {
        if (isWarning) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            scePrintf("libpad: sceSifSetDma faild\n");
#else
            printf("libpad: sceSifSetDma faild\n");
#endif
        }

        return 0;
    }

    PadInfo[port][slot].dmaId = id;
    return 1;
}

int scePadInit(int mode)
{
    int ver;
    int major;
    int i;

    // Dead size check; its string is still emitted
    if (sizeof(PadDmaFrame) != 128) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        scePrintf("libpad: tPadDma Structure Invalid\n");
#else
        printf("libpad: tPadDma Structure Invalid\n");
#endif
        return 0;
    }

    isInit = 1;
    while (1) {
        sceSifBindRpc(&padsif[0], 0x80000100, 0);
        if (padsif[0].serve != 0) {
            break;
        }

        for (i = 0x10000; i != -1; i--) {
        }
    }

    while (1) {
        sceSifBindRpc(&padsif[1], 0x80000101, 0);
        if (padsif[1].serve != 0) {
            break;
        }

        for (i = 0x10000; i != -1; i--) {
        }
    }

    ver = scePadGetModVersion();
    major = ver >> 8;
    if (major != 4) {
        if (isWarning != 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            scePrintf("libpad: Module version mismatch ");
            scePrintf("[libpad.a = %d.%d, padman.irx = %d.%d]\n", 4, 0, major, ver & 0xFF);
#else
            printf("libpad: Module version mismatch ");
            printf("[libpad.a = %d.%d, padman.irx = %d.%d]\n", 4, 0, major, ver & 0xFF);
#endif
        }

        return 0;
    }

    return scePadInit2(mode);
}

static int scePadInit2(int mode)
{
    int ret;
    int i;

    for (i = 0; i < 4; i++) {
        PadInfo[0][i].opened = 0;
        PadInfo[0][i].unk_18 = 0;
        PadInfo[0][i].unk_14 = 0;
        PadInfo[1][i].opened = 0;
        PadInfo[1][i].unk_18 = 0;
        PadInfo[1][i].unk_14 = 0;
    }

    buffer[0] = 0x10;
    buffer[4] = 0;
    ret = sceSifCallRpc(&padsif[0], 1, 0, buffer, 0x80, buffer, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    return buffer[3];
}

int scePadEnd(void)
{
    int ret;
    int val;

    buffer[0] = 0xF;
    ret = sceSifCallRpc(&padsif[0], 1, 0, buffer, 0x80, buffer, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    val = buffer[3];
    if (val == 1) {
        isInit = 0;
    }

    return val;
}

int scePadPortOpen(int port, int slot, u_long128* addr)
{
    int i;
    PadDmaFrame* p;
    PadCommand* cmd;

    if ((upointer)addr & 63) {
        if (isWarning) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            scePrintf("libpad: buffer addr is not 64 byte align. %08x\n", addr);
#else
            printf("libpad: buffer addr is not 64 byte align. %08x\n", addr);
#endif
        }

        return 0;
    }

    if (PadInfo[port][slot].opened == 1) {
        if (isWarning) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            scePrintf("libpad: pad port is already open [%d][%d]\n", port, slot);
#else
            printf("libpad: pad port is already open [%d][%d]\n", port, slot);
#endif
        }

        return 0;
    }

    p = (PadDmaFrame*)addr;
    for (i = 0; i < 2; i++) {
        p->frame = 0;
        p->state = 5;
        p->reqState = 2;
        p->unk_67 = 0;
        memset(p->data, 0xFF, 32);
        p->size = 0;
        p++;
    }

    buffer[0] = 1;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[4] = (spointer)addr;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        return 0;
    }

    PadInfo[port][slot].opened = 1;
    PadInfo[port][slot].iopBuf = *(PadCommand**)&buffer[5];
    PadInfo[port][slot].dmaArea = (PadDmaFrame*)addr;
    cmd = &dma_iop_data[port][slot];
    PadInfo[port][slot].cmdBuf = cmd;
    cmd->frame = 0;
    PadInfo[port][slot].dmaId = 0;
    return buffer[3];
}

int scePadPortClose(int port, int slot)
{
    int ret;

    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    buffer[0] = 0xE;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[4] = 1;
    ret = sceSifCallRpc(&padsif[0], 1, 0, buffer, 0x80, buffer, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    PadInfo[port][slot].opened = 0;
    return buffer[3];
}

static PadDmaFrame* scePadGetDmaStr(int port, int slot)
{
    PadDmaFrame* p = PadInfo[port][slot].dmaArea;
    int newer;

    // Sync both frames before comparing sequence numbers
    SyncDCache(p, p + 2);
    newer = p[0].frame < p[1].frame;
    return &p[newer];
}

int scePadGetFrameCount(int port, int slot)
{
    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    return scePadGetDmaStr(port, slot)->frame;
}

int scePadRead(int port, int slot, unsigned char* data)
{
    PadDmaFrame* p;

    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    p = scePadGetDmaStr(port, slot);
    memcpy(data, p->data, p->size);
    return p->size;
}

int scePadGetState(int port, int slot)
{
    PadDmaFrame* p;

    if (PadInfo[port][slot].opened == 0) {
        return 0x63;
    }

    p = scePadGetDmaStr(port, slot);
    if (p->state != 6) {
        return p->state;
    }

    if (p->reqState == 2) {
        return 5;
    }

    return p->state;
}

static char* PadStateStr[8] = { "DISCONNECT", "", "FINDCTP1", "", "", "EXECCMD", "STABLE", "ERROR" };

void scePadStateIntToStr(int state, char* str)
{
    if ((unsigned int)state < 8) {
        strcpy(str, PadStateStr[state]);
    }
    else {
        strcpy(str, "");
    }
}

static int scePadSetReqState(int port, int slot, int state)
{
    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    scePadGetDmaStr(port, slot)->reqState = state;
    return 1;
}

int scePadGetReqState(int port, int slot)
{
    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    return scePadGetDmaStr(port, slot)->reqState;
}

static char* ReqStateStr[3] = { "COMPLETE", "FAILED", "BUSY" };

void scePadReqIntToStr(int state, char* str)
{
    if ((unsigned int)state < 4) {
        strcpy(str, ReqStateStr[state]);
    }
    else {
        strcpy(str, "");
    }
}

int scePadInfoAct(int port, int slot, int act, int term)
{
    PadDmaFrame* p;

    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    p = scePadGetDmaStr(port, slot);
    if (p->infoValid != 1) {
        return 0;
    }

    if (p->infoLevel < 2) {
        return 0;
    }

    if (act >= p->nact) {
        return 0;
    }

    if (act == -1) {
        return p->nact;
    }

    switch (term) {
    case 1:
        return p->act[act][0];
    case 2:
        return p->act[act][1];
    case 3:
        return p->act[act][2];
    case 4:
        return p->act[act][3];
    }

    return 0;
}

int scePadInfoComb(int port, int slot, int comb, int term)
{
    PadDmaFrame* p;

    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    p = scePadGetDmaStr(port, slot);
    if (p->infoValid != 1) {
        return 0;
    }

    if (p->infoLevel < 2) {
        return 0;
    }

    if (comb == -1) {
        return p->ncomb;
    }

    if (comb >= p->ncomb) {
        return 0;
    }

    switch (term) {
    case -1:
        return p->comb[comb][0];
    case 0:
        return p->comb[comb][1];
    case 1:
        return p->comb[comb][2];
    case 2:
        return p->comb[comb][3];
    }

    return 0;
}

int scePadInfoMode(int port, int slot, int term, int offs)
{
    PadDmaFrame* p;

    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    p = scePadGetDmaStr(port, slot);
    if (p->infoValid != 1 || p->reqState == 2) {
        return 0;
    }

    switch (term) {
    case 1:
        if (p->modeId == 0xF3) {
            return 0;
        }

        return p->modeId >> 4;
    case 2:
        if (p->infoLevel == 1) {
            return 0;
        }

        return p->modeTbl[p->curMode];
    case 3:
        if (p->infoLevel == 1) {
            return 0;
        }

        return p->curMode;
    case 4:
        if (p->infoLevel == 1) {
            return 0;
        }

        if (offs == -1) {
            return p->nmode;
        }

        if (offs >= p->nmode) {
            return 0;
        }

        return p->modeTbl[offs];
    }

    return 0;
}

int scePadSetMainMode(int port, int slot, int mode, int option)
{
    int* s0 = buffer;
    void* local = 0;
    int ret;
    int s;

    buffer[0] = 6;
    s0[1] = port;
    s0[2] = slot;
    s0[3] = mode;
    s0[4] = option;
    ret = sceSifCallRpc(&padsif[0], 1, 0, s0, 0x80, s0, 0x80, 0, local);
    if (ret < 0) {
        return 0;
    }

    s = s0[5];
    if (s == 1) {
        scePadSetReqState(port, slot, 2);
        s = s0[5];
    }

    return s;
}

int scePadSetActDirect(int port, int slot, const unsigned char* act)
{
    PadCommand* p;
    int i;
    int ret;

    if (scePadGetDmaStr(port, slot)->infoValid != 1) {
        return 0;
    }

    p = PadInfo[port][slot].cmdBuf;
    for (i = 0; i < 6; i++) {
        p->data[i] = act[i];
    }

    ret = 1;
    p->command = ret;
    p->size = 6;
    if (_send_to_iop(port, slot) != 1) {
        ret = 0;
    }

    return ret;
}

int scePadSetActAlign(int port, int slot, const unsigned char* act)
{
    int* buf = buffer;
    int i;
    int val;
    int ret;
    char* dst;

    buffer[0] = 8;
    buf[1] = port;
    buf[2] = slot;
    dst = (char*)buf + 0xC;
    for (i = 0; i < 6; i++) {
        dst[i] = act[i];
    }

    ret = sceSifCallRpc(&padsif[0], 1, 0, buf, 0x80, buf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    val = buf[5];
    if (val == 1) {
        scePadSetReqState(port, slot, 2);
        val = buf[5];
    }

    return val;
}

static int scePadGetButtonMask(int port, int slot)
{
    PadDmaFrame* p;

    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    p = scePadGetDmaStr(port, slot);
    if (p->infoValid != 1) {
        return 0;
    }

    if (p->infoLevel < 2) {
        return 0;
    }

    if (p->maskLevel < 2) {
        return 0;
    }

    return (long long)p->buttonMask[0] + ((long long)p->buttonMask[1] << 8) + ((long long)p->buttonMask[2] << 16) + ((long long)p->buttonMask[3] << 24);
}

static int scePadSetButtonInfo(int port, int slot, int mask)
{
    int ret;

    buffer[3] = mask;
    buffer[0] = 0xA;
    buffer[1] = port;
    buffer[2] = slot;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 0x80, buffer, 0x80, 0, 0) < 0) {
        return 0;
    }

    ret = buffer[4];
    if (ret == 1) {
        scePadSetReqState(port, slot, 2);
        ret = buffer[4];
    }

    return ret;
}

int scePadInfoPressMode(int port, int slot)
{
    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    return scePadGetButtonMask(port, slot) == 0x3FFFF;
}

int scePadEnterPressMode(int port, int slot)
{
    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    return scePadSetButtonInfo(port, slot, 0xFFF);
}

int scePadExitPressMode(int port, int slot)
{
    if (PadInfo[port][slot].opened == 0) {
        return 0;
    }

    return scePadSetButtonInfo(port, slot, 0);
}

static int scePadSetVrefParam(int port, int slot, const unsigned char* param)
{
    int ret;

    buffer[1] = port;
    buffer[0] = 11;
    buffer[2] = slot;
    *(PadVrefParam*)&buffer[3] = *(const PadVrefParam*)param;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        return 0;
    }

    ret = buffer[7];
    if (ret == 1) {
        scePadSetReqState(port, slot, 2);
        ret = buffer[7];
    }

    return ret;
}

static int scePadGetPortMax(void)
{
    int ret;

    buffer[0] = 0xC;
    ret = sceSifCallRpc(&padsif[0], 1, 0, buffer, 0x80, buffer, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    return buffer[3];
}

int scePadGetSlotMax(int port)
{
    int ret;

    buffer[0] = 0xD;
    buffer[1] = port;
    ret = sceSifCallRpc(&padsif[0], 1, 0, buffer, 0x80, buffer, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    return buffer[3];
}

static int scePadGetModVersion(void)
{
    int ret;

    buffer[0] = 0x12;
    ret = sceSifCallRpc(&padsif[0], 1, 0, buffer, 0x80, buffer, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    return buffer[3];
}

int scePadSetWarningLevel(int level)
{
    int ret;

    buffer[0] = 0x14;
    buffer[1] = level;
    ret = sceSifCallRpc(&padsif[0], 1, 0, buffer, 0x80, buffer, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }

    return buffer[2];
}
