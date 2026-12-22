#include "eeregs.h"
#include "libdma.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "eekernel.h"
#else
#include "stdio.h"
#endif

#define BUS(d) ((volatile sceDmaChan*)(d))
#define CHCR_WORD(d) (*(volatile unsigned int*)&(d)->chcr)

#if defined(VERSION_US) || defined(VERSION_JP)
extern sceDmaChan* dch[10];
extern int sceDmaDebugMode;
extern sceDmaEnv sceDmaCurrentEnv;
#endif
static void memclr(void*, int);
#if defined(VERSION_US) || defined(VERSION_JP)
int sceDmaDebug(int);
#endif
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
#define SYNC_TIMEOUT 0x1000000

static char __ps2_libinfo__[16] __attribute__((aligned(8))) = "PsIIlibdma  2500";
#endif

sceDmaChan* dch[10] = { (sceDmaChan*)0x10008000, (sceDmaChan*)0x10009000, (sceDmaChan*)0x1000A000, (sceDmaChan*)0x1000B000, (sceDmaChan*)0x1000B400,
                        (sceDmaChan*)0x1000C000, (sceDmaChan*)0x1000C400, (sceDmaChan*)0x1000C800, (sceDmaChan*)0x1000D000, (sceDmaChan*)0x1000D400 };

#if defined(VERSION_KR) || defined(VERSION_PAL)
sceDmaEnv sceDmaCurrentEnv __attribute__((section(".bss"), aligned(8)));
#else
int sceDmaDebugMode __attribute__((aligned(8))) = 0;
static char __ps2_libinfo__[16] __attribute__((aligned(8))) = "PsIIlibdma  2400";
static int isclr[10] __attribute__((aligned(8))) = { 1, 1, 1, 1, 1, 0, 0, 0, 1, 1 };
static unsigned char ststbl[10] __attribute__((aligned(8))) = { 0, 0, 0, 3, 0, 1, 0, 0, 2, 0 };
static unsigned char stdtbl[10] __attribute__((aligned(8))) = { 0, 1, 2, 0, 0, 0, 3, 0, 0, 0 };
static unsigned char mfdtbl[10] __attribute__((aligned(8))) = { 0, 2, 3, 0, 0, 0, 0, 0, 0, 0 };
sceDmaEnv sceDmaCurrentEnv __attribute__((aligned(8))) = { 0 };

// Clears STR with one whole-word CHCR write
static __inline__ void dmaTimeout(sceDmaChan* d)
{
    tD_CHCR chcr = d->chcr;
    tD_CHCR next;

    if (chcr.STR) {
        do {
            next = chcr;
            next.STR = 0;
            chcr = next;
        } while (chcr.STR);
        d->chcr = next;
    }
}

#define DMA_WAIT(d, n)                                                                                                                                                   \
    while (CHCR_WORD(d) & 0x100) {                                                                                                                                       \
        if (--(n) < 0) {                                                                                                                                                 \
            printf("libdma: sync timeout\n");                                                                                                                            \
            dmaTimeout(d);                                                                                                                                              \
        }                                                                                                                                                                \
    }
#endif

#define SET_CHCR(d, m, dir) ((d)->chcr.MOD = (m), (d)->chcr.DIR = (dir), (d)->chcr.STR = 1)

#if defined(VERSION_KR) || defined(VERSION_PAL)
static void waitTransfer(sceDmaChan* d)
{
    int n = SYNC_TIMEOUT;

    while (CHCR_WORD(d) & 0x100) {
        if (--n < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

static void waitAddress(sceDmaChan* d, void* addr, int timeout)
{
    int n = SYNC_TIMEOUT;

    if (timeout != 0) {
        n = timeout;
    }

    while ((upointer)BUS(d)->madr < (upointer)addr) {
        if (--n < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

// The DMA controller marks a scratchpad address with its top bit
static void* getDmaAddress(void* addr)
{
    upointer address = (upointer)addr;

    if (address >> 28 == 7) {
        address &= 0x0FFFFFFF;
        address |= 0x80000000;
    }

    return (void*)address;
}
#endif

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
static const int isclr[10] __attribute__((aligned(8))) = { 1, 1, 1, 1, 1, 0, 0, 0, 1, 1 };
static const unsigned char ststbl[10] __attribute__((aligned(8))) = { 0, 0, 0, 3, 0, 1, 0, 0, 2, 0 };
static const unsigned char stdtbl[10] __attribute__((aligned(8))) = { 0, 1, 2, 0, 0, 0, 3, 0, 0, 0 };
static const unsigned char mfdtbl[10] __attribute__((aligned(8))) = { 0, 2, 3, 0, 0, 0, 0, 0, 0, 0 };
#endif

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

#if defined(VERSION_US) || defined(VERSION_JP)
int sceDmaDebug(int mode)
{
    int old = sceDmaDebugMode;

    sceDmaDebugMode = mode;
    return old;
}
#endif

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
    rbor = (upointer)env->rbadr;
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    *D_STADR = (upointer)addr;
#else
    if (addr != (void*)-1) {
        *D_STADR = (upointer)addr;
    }
#endif

    return old;
}

void sceDmaSend(sceDmaChan* d, void* addr)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    addr = getDmaAddress(addr);
    waitTransfer(d);
#else
    int n = 0x1000000;

    DMA_WAIT(d, n);
#endif
    if (BUS(d)->tadr != (void*)-1) {
        d->tadr = (sceDmaTag*)addr;
    }

    d->qwc = 0;
    SET_CHCR(d, 1, 1);
}

void sceDmaSendN(sceDmaChan* d, void* addr, int size)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    addr = getDmaAddress(addr);
    waitTransfer(d);
#else
    int n = 0x1000000;

    DMA_WAIT(d, n);
#endif
    if (BUS(d)->madr != (void*)-1) {
        d->madr = addr;
    }

    d->qwc = size;
    SET_CHCR(d, 0, 1);
}

void sceDmaSendI(sceDmaChan* d, void* addr, int size)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    addr = getDmaAddress(addr);
    waitTransfer(d);
#else
    int n = 0x1000000;

    DMA_WAIT(d, n);
#endif
    if (BUS(d)->madr != (void*)-1) {
        d->madr = addr;
    }

    d->qwc = size;
    SET_CHCR(d, 2, 1);
}

void sceDmaRecv(sceDmaChan* d)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    waitTransfer(d);
#else
    int n = 0x1000000;

    DMA_WAIT(d, n);
#endif
    d->qwc = 0;
    SET_CHCR(d, 1, 0);
}

void sceDmaRecvN(sceDmaChan* d, void* addr, int size)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    addr = getDmaAddress(addr);
    waitTransfer(d);
#else
    int n = 0x1000000;

    DMA_WAIT(d, n);
#endif
    if (BUS(d)->madr != (void*)-1) {
        d->madr = addr;
    }

    d->qwc = size;
    SET_CHCR(d, 0, 0);
}

void sceDmaRecvI(sceDmaChan* d, void* addr, int size)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    addr = getDmaAddress(addr);
    waitTransfer(d);
#else
    int n = 0x1000000;

    DMA_WAIT(d, n);
#endif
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    waitTransfer(d);
#else
    if (timeout == 0) {
        timeout = 0x1000000;
    }

    DMA_WAIT(d, timeout);
#endif
    return 0;
}

int sceDmaWatch(sceDmaChan* d, void* addr, int mode, int timeout)
{
    if (mode == 1) {
        return (upointer)BUS(d)->madr < (upointer)addr;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    waitAddress(d, addr, timeout);
#else
    if (timeout == 0) {
        timeout = 0x1000000;
    }

    while ((upointer)BUS(d)->madr < (upointer)addr) {
        if (--timeout < 0) {
            printf("libdma: sync timeout\n");
            dmaTimeout(d);
        }
    }
#endif

    return 0;
}

unsigned int sceDmaPause(sceDmaChan* d)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr = DIntr();
    unsigned int enable = *D_ENABLER;
    unsigned int chcr;

    if ((enable & 0x10000) == 0) {
        *D_ENABLEW = enable | 0x10000;
    }

    // Reading back makes sure the controller has stopped
    (void)*D_CTRL;
    chcr = CHCR_WORD(d);
    CHCR_WORD(d) = chcr & 0xFFFFFEFF;
    *D_ENABLEW = enable;
    if (intr) {
        EIntr();
    }

    return chcr;
#else
    union {
        unsigned int word;
        tD_CHCR bits;
    } chcr;

    if (*D_ENABLER == 0) {
        *D_ENABLEW = 0x1000;
    }

    chcr.word = CHCR_WORD(d);
    CHCR_WORD(d) = chcr.word & 0xFFFFFEFF;
    *D_ENABLEW = 0;
    return chcr.word;
#endif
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
