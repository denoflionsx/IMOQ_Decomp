#include "eekernel.h"
#include "libmc.h"
#include "sifrpc.h"
#include "types.h"

typedef struct {
    char info[32];
    char name[32];
} McFileInfoBytes; /* size 0x40, byte-aligned file information */
typedef struct {
    int port;
    int slot;
    int flags;
    int maxent;
    void* data;
    char name[1024];
} McNameReq; /* size 0x414 */
// Get-info reuses size, offset, headLen as format/free/type
typedef struct {
    int fd;
    int port;
    int slot;
    int size;
    int offset;
    unsigned int headLen;
    void* addr;
    void* recv;
    char head[16];
} McCommand; /* size 0x30 */
typedef struct {
    int n0;
    int n1;
    char* d0;
    char* d1;
    char b0[64];
    char b1[112];
} McReadReply; /* size 0xC0 */
typedef struct {
    int type;
    int free;
    char reserved[136];
    int format;
    char padding[44];
} McInfoReply; /* size 0xC0 */

// Async calls hold the semaphore until sceMcSync
static sceSifClientData mcClientID __attribute__((aligned(64)));
static int* typeAddr;
static int* freeAddr;
static int* formAddr;
static McFileInfoBytes buffFileInfo __attribute__((aligned(64)));
static McCommand sifParamOrd;
static McNameReq sifParamFname;
static McReadReply sifParamNext __attribute__((aligned(64)));
static char currentDir[4096] __attribute__((aligned(64)));
static int retval[16] __attribute__((aligned(64)));

#if defined(VERSION_KR) || defined(VERSION_PAL)
static char __ps2_libinfo__[16] = "PsIIlibmc   2540";
#else
static char __ps2_libinfo__[16] = "PsIIlibmc   2430";
#endif
static int mcRunCmdNo __attribute__((section(".data"))) = 0;
static int semaidRegFunc = -1;

#if defined(VERSION_KR) || defined(VERSION_PAL)
void scePrintf(const char* fmt, ...);
#else
int printf(const char*, ...);
#endif
char* strncpy(char*, const char*, usize);
usize strlen(const char*);
void* memcpy(void*, const void*, usize);
int PollSema(int);
int iWakeupThread(int);
int SetAlarm(unsigned short, void (*)(int, unsigned short, void*), void*);
void sceSifWriteBackDCache(void*, int);
static void mceIntrReadFixAlign(void*);
static void mcHearAlarm(int, unsigned short, void*);
static void mcDelayThread(int);
static void mceGetInfoApdx(void*);
static void mceStorePwd(void*);

int sceMcInit(void)
{
    struct SemaParam sema;
    sceSifClientData* cd;
    sceSifClientData* dev;
    int i;
    int r;

    if (semaidRegFunc < 0) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        semaidRegFunc = CreateSema(&sema);
    }

    sceMcSync(0, 0, 0);
    WaitSema(semaidRegFunc);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&mcClientID, 0x80000400, 0) < 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            scePrintf("bind error libmc \n");
#else
            printf("bind error libmc \n");
#endif
            for (;;) {
            }
        }

        cd = &mcClientID;
        if (cd->serve != 0) {
            break;
        }

        for (i = 0x100000; i != 0; i--) {
        }
    }

    dev = &mcClientID;
    r = sceSifCallRpc(dev, 0xFE, 0, &sifParamOrd, 0x30, retval, 0xC, 0, 0);
    SignalSema(semaidRegFunc);
    if (r < 0) {
        dev->serve = 0;
        return r - 0x64;
    }

    if (retval[1] < 0x20A) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        scePrintf("libmc: too old release of mcserv.irx\n");
#else
        printf("libmc: too old release of mcserv.irx\n");
#endif
        dev->serve = 0;
        return -0x78;
    }

    if (retval[2] < 0x20E) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        scePrintf("libmc: too old release of mcman.irx\n");
#else
        printf("libmc: too old release of mcman.irx\n");
#endif
        dev->serve = 0;
        return -0x79;
    }

    return retval[0];
}

int sceMcEnd(void)
{
    if (semaidRegFunc >= 0) {
        DeleteSema(semaidRegFunc);
        semaidRegFunc = -1;
    }

    return 1;
}

sceSifClientData* _lmcGetClientPtr(int** rdata, int** func)
{
    *rdata = retval;
    *func = &mcRunCmdNo;
    retval[15] = semaidRegFunc;
    return &mcClientID;
}

int sceMcChangeThreadPriority(int arg)
{
    sceSifClientData* dev;
    McCommand* blk;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    blk = &sifParamOrd;
    blk->headLen = arg;
    r = sceSifCallRpc(dev, 0x14, 1, blk, 0x30, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0x14;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcGetSlotMax(int arg)
{
    sceSifClientData* dev;
    McCommand* blk;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    blk = &sifParamOrd;
    blk->port = arg;
    r = sceSifCallRpc(dev, 0x15, 0, blk, 0x30, retval, 4, 0, 0);
    if (r != 0) {
        SignalSema(semaidRegFunc);
        return r;
    }

    SignalSema(semaidRegFunc);
    return retval[0];
}

int sceMcOpen(int port, int slot, const char* name, int flags)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    if (name == 0) {
        goto badname;
    }

    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.port = port;
    sifParamFname.flags = flags;
    sifParamFname.slot = slot;
    sifParamFname.name[0x3FF] = 0;
    r = sceSifCallRpc(dev, 2, 1, &sifParamFname, 0x414, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 2;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcMkdir(int port, int slot, const char* name)
{
    int ret = sceMcOpen(port, slot, name, 0x40);

    if (ret == 0) {
        mcRunCmdNo = 0xB;
    }

    return ret;
}

int sceMcClose(int arg)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    sifParamOrd.fd = arg;
    r = sceSifCallRpc(dev, 0x3, 1, &sifParamOrd, 0x30, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0x3;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcSeek(int fd, int offset, int origin)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    sifParamOrd.fd = fd;
    sifParamOrd.offset = offset;
    sifParamOrd.headLen = origin;
    r = sceSifCallRpc(dev, 4, 1, &sifParamOrd, 0x30, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 4;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

static void mceIntrReadFixAlign(void* arg)
{
    McReadReply* p;
    char* d;
    int i;

    // Read DMA replies uncached
    p = (McReadReply*)((upointer)arg | 0x20000000);
    if (p->n0 != 0) {
        d = p->d0;
        for (i = 0; i < p->n0; i++) {
            *d++ = p->b0[i];
        }
    }

    if (p->n1 != 0) {
        d = p->d1;
        for (i = 0; i < p->n1; i++) {
            *d++ = p->b1[i];
        }
    }
}

int sceMcRead(int fd, void* buf, int len)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    sifParamOrd.fd = fd;
    sifParamOrd.recv = &sifParamNext;
    sifParamOrd.addr = buf;
    sifParamOrd.size = len;
    sceSifWriteBackDCache(buf, len);
    sceSifWriteBackDCache(&sifParamNext, 0xC0);
    r = sceSifCallRpc(dev, 5, 1, &sifParamOrd, 0x30, retval, 4, mceIntrReadFixAlign, &sifParamNext);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 5;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcWrite(int fd, const void* buf, int len)
{
    sceSifClientData* dev;
    int n;
    unsigned int i;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    sifParamOrd.fd = fd;
    if (len < 0x11) {
        sifParamOrd.headLen = len;
        sifParamOrd.size = 0;
        sifParamOrd.addr = 0;
    }
    else {
        n = (int)(((((upointer)buf - 1) & 0xFFFFFFF0) + 0x10) - (upointer)buf);
        sifParamOrd.headLen = n;
        sifParamOrd.size = len - n;
        sifParamOrd.addr = (char*)buf + n;
    }

    for (i = 0; i < sifParamOrd.headLen; i++) {
        sifParamOrd.head[i] = ((const char*)buf)[i];
    }

    FlushCache(0);
    r = sceSifCallRpc(&mcClientID, 6, 1, &sifParamOrd, 0x30, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 6;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

static void mcHearAlarm(int id, unsigned short time, void* arg)
{
    iWakeupThread((spointer)arg);
    __asm__ volatile("sync\n\tei" ::: "memory");
}

static void mcDelayThread(int time)
{
    SetAlarm((unsigned short)time, mcHearAlarm, (void*)GetThreadId());
    SleepThread();
}

int sceMcSync(int mode, int* cmd, int* result)
{
    int r;

    if (mcRunCmdNo == 0) {
        return 0xFFFFFFFF;
    }

    r = sceSifCheckStatRpc(&mcClientID.rpcd);
    if (mode == 0 && r != 0) {
        while (sceSifCheckStatRpc(&mcClientID.rpcd) != 0) {
            mcDelayThread(0x3C);
        }

        r = 0;
    }

    r = (r == 0);
    if (cmd != 0) {
        *cmd = mcRunCmdNo;
    }

    if (r != 0) {
        mcRunCmdNo = 0;
        if (result != 0) {
            *result = retval[0];
        }

        SignalSema(semaidRegFunc);
    }

    return r;
}

static void mceGetInfoApdx(void* arg)
{
    McInfoReply* info = (McInfoReply*)((upointer)arg | 0x20000000);

    if (typeAddr) {
        *typeAddr = info->type;
    }

    if (freeAddr) {
        *freeAddr = info->free;
    }

    if (formAddr) {
        *formAddr = info->format;
    }
}

int sceMcGetInfo(int port, int slot, int* type, int* free, int* format)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    sifParamOrd.recv = &sifParamNext;
    if (type != 0) {
        sifParamOrd.headLen = 1;
    }
    else {
        sifParamOrd.headLen = 0;
    }

    if (free != 0) {
        sifParamOrd.offset = 1;
    }
    else {
        sifParamOrd.offset = 0;
    }

    if (format != 0) {
        sifParamOrd.size = 1;
    }
    else {
        sifParamOrd.size = 0;
    }

    typeAddr = type;
    freeAddr = free;
    formAddr = format;
    sceSifWriteBackDCache(&sifParamNext, 0xC0);
    r = sceSifCallRpc(&mcClientID, 1, 1, &sifParamOrd, 0x30, retval, 4, mceGetInfoApdx, &sifParamNext);
    if (r == 0) {
        mcRunCmdNo = 1;
    }
    else {
        SignalSema(semaidRegFunc);
    }

    return r;
}

int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(&mcClientID, 0x35, 0, &sifParamOrd, 0x30, retval, 4, 0, 0) != 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        scePrintf("sceMcUdCheckNewCard RPC faild\n");
#else
        printf("sceMcUdCheckNewCard RPC faild\n");
#endif
        return -1;
    }

    return retval[0];
}

int sceMcGetDir(int port, int slot, const char* name, unsigned int flags, int nblk, sceMcTblGetDir* table)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    if (name == 0) {
        goto badname;
    }

    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = flags;
    sifParamFname.maxent = nblk;
    sifParamFname.data = table;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    if (nblk >= 0) {
        sceSifWriteBackDCache(table, nblk * 64);
    }

    r = sceSifCallRpc(dev, 0xD, 1, &sifParamFname, 0x414, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0xD;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

static void mceStorePwd(void* arg)
{
    char* pwd = arg;
    int n;

    if (pwd != 0) {
        if ((unsigned int)strlen((char*)((spointer)currentDir | 0x20000000)) < 0x400) {
            n = strlen((char*)((spointer)currentDir | 0x20000000));
        }
        else {
            n = 0x3FF;
        }

        memcpy(pwd, (char*)((spointer)currentDir | 0x20000000), n);
        pwd[n] = 0;
    }
}

int sceMcChdir(int port, int slot, const char* name, char* pwd)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    if (name == 0) {
        goto badname;
    }

    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    sifParamFname.port = port;
    sifParamFname.data = currentDir;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    sceSifWriteBackDCache(currentDir, 0x400);
    r = sceSifCallRpc(dev, 0xC, 1, &sifParamFname, 0x414, retval, 4, mceStorePwd, pwd);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0xC;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcFormat(int port, int slot)
{
    sceSifClientData* dev;
    McCommand* blk;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    blk = &sifParamOrd;
    blk->port = port;
    blk->slot = slot;
    r = sceSifCallRpc(dev, 0x10, 1, blk, 0x30, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0x10;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcDelete(int port, int slot, const char* name)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    if (name == 0) {
        goto badname;
    }

    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.name[0x3FF] = 0;
    sifParamFname.flags = 0;
    r = sceSifCallRpc(dev, 0xF, 1, &sifParamFname, 0x414, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0xF;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcFlush(int arg)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    sifParamOrd.fd = arg;
    r = sceSifCallRpc(dev, 0xA, 1, &sifParamOrd, 0x30, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0xA;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcSetFileInfo(int port, int slot, const char* name, const char* src, unsigned int flags)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    if (name == 0) {
        goto badname;
    }

    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    flags &= 7;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = flags;
    buffFileInfo = *(McFileInfoBytes*)src;
    sifParamFname.data = &buffFileInfo;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    FlushCache(0);
    r = sceSifCallRpc(dev, 0xE, 1, &sifParamFname, 0x414, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0xE;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcRename(int port, int slot, const char* name, const char* newname)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    if (name == 0) {
        goto badname;
    }

    if (*name == 0) {
        goto badname;
    }

    if (newname != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = 0x10;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    strncpy(buffFileInfo.name, newname, 0x20);
    buffFileInfo.name[0x1F] = 0;
    sifParamFname.data = &buffFileInfo;
    FlushCache(0);
    r = sceSifCallRpc(dev, 0xE, 1, &sifParamFname, 0x414, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0x13;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcUnformat(int port, int slot)
{
    sceSifClientData* dev;
    McCommand* blk;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    blk = &sifParamOrd;
    blk->port = port;
    blk->slot = slot;
    r = sceSifCallRpc(dev, 0x11, 1, blk, 0x30, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0x11;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcGetEntSpace(int port, int slot, const char* name)
{
    sceSifClientData* dev;
    int r;

#if defined(VERSION_US) || defined(VERSION_JP)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    dev = &mcClientID;
    if (dev->serve == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        SignalSema(semaidRegFunc);
#endif
        return -0x64;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (PollSema(semaidRegFunc) < 0) {
        return -0xC8;
    }
#endif

    if (name == 0) {
        goto badname;
    }

    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    r = sceSifCallRpc(dev, 0x12, 1, &sifParamFname, 0x414, retval, 4, 0, 0);
    if (r != 0) {
        goto unlock;
    }

    mcRunCmdNo = 0x12;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}
