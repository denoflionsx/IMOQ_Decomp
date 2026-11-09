#include "libdma.h"
#include "stdio.h"

typedef struct {
    /* 0x00 */ unsigned char sts;
    /* 0x01 */ unsigned char std;
    /* 0x02 */ unsigned char mfd;
    /* 0x03 */ unsigned char rcycle;
    /* 0x04 */ unsigned short express;
    /* 0x06 */ unsigned short notify;
    /* 0x08 */ unsigned short sqwc;
    /* 0x0A */ unsigned short tqwc;
    /* 0x0C */ void* rbadr;
    /* 0x10 */ unsigned int rbmsk;
} sceDmaEnv; /* size 0x14 */

#define D_CTRL ((volatile unsigned int*)0x1000E000)
#define D_STAT ((volatile unsigned int*)0x1000E010)
#define D_PCR ((volatile unsigned int*)0x1000E020)
#define D_SQWC ((volatile unsigned int*)0x1000E030)
#define D_RBSR ((volatile unsigned int*)0x1000E040)
#define D_RBOR ((volatile unsigned int*)0x1000E050)
#define D_STADR ((volatile unsigned int*)0x1000E060)
#define D_ENABLE_R ((volatile unsigned int*)0x1000F520)
#define D_ENABLE_W ((volatile unsigned int*)0x1000F590)
#define BUS(d) ((volatile sceDmaChan*)(d))
#define CHCR_WORD(d) (*(volatile unsigned int*)&(d)->chcr)

extern sceDmaChan* dch[10];
extern int sceDmaDebugMode;
extern sceDmaEnv sceDmaCurrentEnv;
static void memclr(void*, int);
int sceDmaDebug(int);
int sceDmaPutEnv(sceDmaEnv*);
sceDmaEnv* sceDmaGetEnv(sceDmaEnv*);
void* sceDmaPutStallAddr(void*);
void sceDmaSendN(sceDmaChan*, void*, int);
void sceDmaSendI(sceDmaChan*, void*, int);
void sceDmaRecv(sceDmaChan*);
void sceDmaRecvN(sceDmaChan*, void*, int);
void sceDmaRecvI(sceDmaChan*, void*, int);
int sceDmaSync(sceDmaChan*, int, int);
int sceDmaWatch(sceDmaChan*, void*, int, int);
unsigned int sceDmaPause(sceDmaChan*);
int sceDmaRestart(sceDmaChan*, unsigned int);

sceDmaChan* dch[10] = { (sceDmaChan*)0x10008000, (sceDmaChan*)0x10009000, (sceDmaChan*)0x1000A000, (sceDmaChan*)0x1000B000, (sceDmaChan*)0x1000B400,
                        (sceDmaChan*)0x1000C000, (sceDmaChan*)0x1000C400, (sceDmaChan*)0x1000C800, (sceDmaChan*)0x1000D000, (sceDmaChan*)0x1000D400 };

int sceDmaDebugMode __attribute__((aligned(8))) = 0;
static char __ps2_libinfo__[16] __attribute__((aligned(8))) = "PsIIlibdma  2400";
static int isclr[10] __attribute__((aligned(8))) = { 1, 1, 1, 1, 1, 0, 0, 0, 1, 1 };
static unsigned char ststbl[10] __attribute__((aligned(8))) = { 0, 0, 0, 3, 0, 1, 0, 0, 2, 0 };
static unsigned char stdtbl[10] __attribute__((aligned(8))) = { 0, 1, 2, 0, 0, 0, 3, 0, 0, 0 };
static unsigned char mfdtbl[10] __attribute__((aligned(8))) = { 0, 2, 3, 0, 0, 0, 0, 0, 0, 0 };
sceDmaEnv sceDmaCurrentEnv __attribute__((aligned(8))) = { 0 };

// Poll the full register word; update a local copy before publishing it.
#define DMA_TIMEOUT(d)                                                                                                                                                   \
    do {                                                                                                                                                                 \
        tD_CHCR chcr = (d)->chcr;                                                                                                                                        \
        if (chcr.STR) {                                                                                                                                                  \
            do {                                                                                                                                                         \
                chcr.STR = 0;                                                                                                                                            \
            } while (chcr.STR);                                                                                                                                          \
            (d)->chcr = chcr;                                                                                                                                            \
        }                                                                                                                                                                \
    } while (0)

#define DMA_WAIT(d, n)                                                                                                                                                   \
    while (CHCR_WORD(d) & 0x100) {                                                                                                                                       \
        if (--(n) < 0) {                                                                                                                                                 \
            printf("libdma: sync timeout\n");                                                                                                                            \
            DMA_TIMEOUT(d);                                                                                                                                              \
        }                                                                                                                                                                \
    }

#define SET_CHCR(d, m, dir)                                                                                                                                              \
    do {                                                                                                                                                                 \
        tD_CHCR chcr = (d)->chcr;                                                                                                                                        \
        chcr.MOD = (m);                                                                                                                                                  \
        chcr.DIR = (dir);                                                                                                                                                \
        chcr.STR = 1;                                                                                                                                                    \
        (d)->chcr = chcr;                                                                                                                                                \
    } while (0)

static void memclr(void* dest, int n)
{
    unsigned char* p = dest;

    while (n--) {
        *p++ = 0;
    }
}

sceDmaChan* sceDmaGetChan(int id)
{
    return (unsigned int)id < 10 ? dch[id] : 0;
}

int sceDmaReset(int mode)
{
    sceDmaEnv env;
    int old = *D_CTRL & 1;
    int i;

    for (i = 0; i < 10; i++) {
        if (isclr[i]) {
            sceDmaChan* d = dch[i];

            d->chcr = (tD_CHCR) { 0 };
            d->tadr = 0;
            d->madr = 0;
            d->as1 = 0;
            d->as0 = 0;
            d->sadr = 0;
        }
    }
    *D_STAT = 0xFF1F;
    *D_STAT = *D_STAT & 0xFF1F0000;
    memclr(&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (mode == 1) {
        *D_CTRL |= 1;
    }
    return old;
}

int sceDmaDebug(int mode)
{
    int old = sceDmaDebugMode;

    sceDmaDebugMode = mode;
    return old;
}

int sceDmaPutEnv(sceDmaEnv* env)
{
    unsigned int ctrl;
    unsigned int pcr, sqwc, rbor, rbsr;

    ctrl = *D_CTRL;
    pcr = *D_PCR;
    sqwc = *D_SQWC;
    rbor = *D_RBOR;
    rbsr = *D_RBSR;
    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcycle >= 7) {
        return -4;
    }
    ctrl = (ctrl & 0xFFFFFFCF) | (ststbl[env->sts] << 4);
    ctrl = (ctrl & 0xFFFFFF3F) | (stdtbl[env->std] << 6);
    ctrl = (ctrl & 0xFFFFFFF3) | (mfdtbl[env->mfd] << 2);
    if (env->rcycle) {
        ctrl |= 2;
        ctrl = (ctrl & 0xFFFFFCFF) | ((env->rcycle - 1) << 8);
    }
    else {
        ctrl &= 0xFFFFFFFD;
    }
    pcr = ((unsigned int)env->express << 16) | env->notify;
    sqwc = ((unsigned int)env->tqwc << 16) | env->sqwc;
    rbor = (unsigned int)env->rbadr;
    rbsr = env->rbmsk;
    *D_CTRL = ctrl;
    *D_PCR = pcr;
    *D_SQWC = sqwc;
    *D_RBOR = rbor;
    *D_RBSR = rbsr;
    sceDmaCurrentEnv = *env;
    return 0;
}

sceDmaEnv* sceDmaGetEnv(sceDmaEnv* env)
{
    *env = sceDmaCurrentEnv;
    return env;
}

void* sceDmaPutStallAddr(void* addr)
{
    void* old = (void*)*D_STADR;

    if (addr != (void*)-1) {
        *D_STADR = (unsigned int)addr;
    }
    return old;
}

void sceDmaSend(sceDmaChan* d, void* addr)
{
    int n = 0x1000000;

    DMA_WAIT(d, n);
    if (BUS(d)->tadr != (void*)-1) {
        d->tadr = (sceDmaTag*)addr;
    }
    d->qwc = 0;
    SET_CHCR(d, 1, 1);
}

void sceDmaSendN(sceDmaChan* d, void* addr, int size)
{
    int n = 0x1000000;

    DMA_WAIT(d, n);
    if (BUS(d)->madr != (void*)-1) {
        d->madr = addr;
    }
    d->qwc = size;
    SET_CHCR(d, 0, 1);
}

void sceDmaSendI(sceDmaChan* d, void* addr, int size)
{
    int n = 0x1000000;

    DMA_WAIT(d, n);
    if (BUS(d)->madr != (void*)-1) {
        d->madr = addr;
    }
    d->qwc = size;
    SET_CHCR(d, 2, 1);
}

void sceDmaRecv(sceDmaChan* d)
{
    int n = 0x1000000;

    DMA_WAIT(d, n);
    d->qwc = 0;
    SET_CHCR(d, 1, 0);
}

void sceDmaRecvN(sceDmaChan* d, void* addr, int size)
{
    int n = 0x1000000;

    DMA_WAIT(d, n);
    if (BUS(d)->madr != (void*)-1) {
        d->madr = addr;
    }
    d->qwc = size;
    SET_CHCR(d, 0, 0);
}

void sceDmaRecvI(sceDmaChan* d, void* addr, int size)
{
    int n = 0x1000000;

    DMA_WAIT(d, n);
    if (BUS(d)->madr != (void*)-1) {
        d->madr = addr;
    }
    d->qwc = size;
    SET_CHCR(d, 2, 0);
}

int sceDmaSync(sceDmaChan* d, int mode, int timeout)
{
    if (mode == 1) {
        return (CHCR_WORD(d) >> 8) & 1;
    }
    if (timeout == 0) {
        timeout = 0x1000000;
    }
    DMA_WAIT(d, timeout);
    return 0;
}

int sceDmaWatch(sceDmaChan* d, void* addr, int mode, int timeout)
{
    if (mode == 1) {
        return (unsigned int)BUS(d)->madr < (unsigned int)addr;
    }
    if (timeout == 0) {
        timeout = 0x1000000;
    }
    while ((unsigned int)BUS(d)->madr < (unsigned int)addr) {
        if (--timeout < 0) {
            printf("libdma: sync timeout\n");
            DMA_TIMEOUT(d);
        }
    }
    return 0;
}

unsigned int sceDmaPause(sceDmaChan* d)
{
    union {
        unsigned int word;
        tD_CHCR bits;
    } chcr;

    if (*D_ENABLE_R == 0) {
        *D_ENABLE_W = 0x1000;
    }
    chcr.word = CHCR_WORD(d);
    CHCR_WORD(d) = chcr.word & 0xFFFFFEFF;
    *D_ENABLE_W = 0;
    return chcr.word;
}

int sceDmaRestart(sceDmaChan* d, unsigned int value)
{
    union {
        unsigned int word;
        tD_CHCR bits;
    } old, next;

    old.bits = BUS(d)->chcr;
    next.word = value;
    BUS(d)->chcr = next.bits;
    return old.bits.STR;
}
