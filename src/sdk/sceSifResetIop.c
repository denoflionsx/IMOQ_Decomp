#include "sifrpc.h"
#include "include_asm.h"

typedef struct {
    /* 0x00 bit 0 */ unsigned long psize : 8;
    /* 0x00 bit 8 */ unsigned long dsize : 24;
    /* 0x04 */ unsigned int dest;
    /* 0x08 */ unsigned int cid;
    /* 0x0C */ unsigned int opt;
} SifCmdHeader; /* size 0x10 */

typedef struct {
    /* 0x00 */ SifCmdHeader header;
    /* 0x10 */ unsigned int arglen;
    /* 0x14 */ int mode;
    /* 0x18 */ char args[80];
} ResetPacket; /* size 0x68 */

// Only the reset-packet prefix of this BSS allocation is understood.
extern ResetPacket rdata_37DD00;

unsigned int sceSifGetReg(unsigned int reg);
unsigned int sceSifSetReg(unsigned int reg, unsigned int value);
void sceSifStopDma(void);
void sceSifWriteBackDCache(void* ptr, int size);
void sceSifExitRpc(void);
int sceResetttyinit(void);
int scePrintf(const char* fmt, ...);

int sceSifResetIop(const char* arg, int mode)
{
    sceSifDmaData dma;
    unsigned int dest;
    unsigned int i;

    sceSifStopDma();
    dest = sceSifGetReg(0x80000000);
    rdata_37DD00.mode = mode;
    // The receiver uses arglen; retail does not append a terminator here.
    for (i = 0; arg[i]; i++) {
        rdata_37DD00.args[i] = arg[i];
    }
    rdata_37DD00.header.dest = 0;
    rdata_37DD00.arglen = i;
    rdata_37DD00.header.cid = 0x80000003;
    rdata_37DD00.header.dsize = 0;
    rdata_37DD00.header.psize = 0x68;
    dma.data = (unsigned int)&rdata_37DD00;
    dma.addr = dest;
    dma.size = 0x68;
    dma.mode = 0x44;
    sceSifWriteBackDCache(&rdata_37DD00, 0x68);
    sceSifSetReg(4, 0x40000);
    if (sceSifSetDma(&dma, 1)) {
        sceSifSetReg(4, 0x10000);
        sceSifSetReg(4, 0x20000);
        sceSifSetReg(0x80000002, 0);
        sceSifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}

int sceSifIsAliveIop(void)
{
    if (sceSifGetReg(4) & 0x10000) {
        return 1;
    }
    return 0;
}

int sceSifSyncIop(void)
{
    if (sceSifGetReg(4) & 0x40000) {
        sceResetttyinit();
        return 1;
    }
    return 0;
}

#ifdef NON_MATCHING
int sceSifRebootIop(const char* img)
{
    const char* prefix = "rom0:UDNL ";
    char args[80];
    char* out;
    const char* end = img;

    while (*end) {
        end++;
    }
    if ((unsigned int)(end - img) + sizeof("rom0:UDNL ") > sizeof(args)) {
        scePrintf("too long parameter '%s'\n", img);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    out = args;
    while (*prefix) {
        *out++ = *prefix++;
    }
    while (*img) {
        *out++ = *img++;
    }
    *out = 0;
    return sceSifResetIop(args, 0);
}

#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceSifResetIop", sceSifRebootIop);
#endif
