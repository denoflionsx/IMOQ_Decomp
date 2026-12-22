#include "eekernel.h"
#include "ee_stdarg.h"
#include "sifdev.h"
#include "sifcmd.h"
#include "sifrpc.h"
#include "string.h"
#include "types.h"

// Negative sema: no wait; result points to the caller's reply
#define FS_HEADER                                                                                                                                                        \
    int sema;                                                                                                                                                            \
    void* result;                                                                                                                                                        \
    int mode

typedef struct {
    int fd;
    int inuse;
    int unknown8;
    int unknownC;
} FsIob; /* size 0x10 */
typedef struct {
    char v[4];
} FsWordBytes;
typedef struct {
    char v[64];
} FsStatBytes;
typedef struct {
    char v[324];
} FsDirentBytes;
typedef struct {
    char v[1024];
} FsArgBytes;
typedef union {
    FsWordBytes wire;
    int value;
    unsigned int uvalue;
    void* pointer;
} FsReplyWord;
typedef struct {
    FsReplyWord id, cmd, buf, size, addr, len;
} FsReplyValues;
typedef struct {
    FS_HEADER;
    int flags;
    int permissions;
    char name[1024];
    int iob;
} FsOpenReq;
typedef struct {
    FS_HEADER;
    int fd;
    int iob;
} FsCloseReq;
typedef struct {
    FS_HEADER;
    int fd;
    int offset;
    int whence;
    int iob;
} FsSeekReq;
typedef struct {
    FS_HEADER;
    int fd;
    void* buf;
    int nbyte;
    int pad6;
    int iob;
} FsReadReq;
typedef struct {
    FS_HEADER;
    int fd;
    const void* buf;
    int nbyte;
    int headLen;
    char head[16];
    int iob;
} FsWriteReq;
typedef struct {
    FS_HEADER;
    int fd;
    int request;
    FsArgBytes arg;
    void* buf;
    unsigned int buflen;
    unsigned int arglen;
} FsIoctlReq;
typedef struct {
    FS_HEADER;
    char name[1024];
} FsNameReq;
typedef struct {
    FS_HEADER;
    int permissions;
    char name[1024];
} FsMkdirReq;
typedef struct {
    FS_HEADER;
    char dev[1024];
    char blockdev[1024];
    char arg[1024];
    int arglen;
} FsFormatReq;
typedef struct {
    FS_HEADER;
    void* drv;
} FsAddDrvReq;
typedef struct {
    FS_HEADER;
    int fd;
    void* buf;
} FsDreadReq;
typedef struct {
    FS_HEADER;
    void* stat;
    unsigned char name[1024];
} FsGetstatReq;
typedef struct {
    FS_HEADER;
    int mask;
    FsStatBytes stat;
    unsigned char name[1024];
} FsChstatReq;
typedef struct {
    FS_HEADER;
    char oldname[1024];
    char newname[1024];
} FsRenameReq;
typedef struct {
    FS_HEADER;
    int reserved;
    int flag;
    char name[1024];
} FsSyncReq;
typedef struct {
    FS_HEADER;
    char fsname[1024];
    char devname[1024];
    char arg[1024];
    int flag;
    int arglen;
} FsMountReq;
typedef struct {
    FS_HEADER;
    int fd;
    long long offset;
    int whence;
    int iob;
} FsSeek64Req;
typedef struct {
    FS_HEADER;
    char name[1024];
    char arg[1024];
    int cmd;
    unsigned int arglen;
    void* buf;
    unsigned int buflen;
} FsDevctlReq;
typedef struct {
    FS_HEADER;
    unsigned int len;
    void* buf;
    char name[1024];
} FsReadlinkReq;
typedef union {
    char storage[0xC40];
    FsOpenReq open;
    FsCloseReq close;
    FsSeekReq seek;
    FsReadReq rd;
    FsWriteReq wr;
    FsIoctlReq ioctl;
    FsNameReq name;
    FsMkdirReq mkdir;
    FsFormatReq format;
    FsAddDrvReq drv;
    FsDreadReq dread;
    FsGetstatReq st;
    FsChstatReq chstat;
    FsRenameReq rename;
    FsSyncReq sync;
    FsMountReq mount;
    FsSeek64Req seek64;
    FsDevctlReq devctl;
    FsReadlinkReq rl;
} FsSendData; /* size 0xC40 */
typedef struct {
    int n0, n1;
    char* d0;
    char* d1;
    char b0[64];
    char b1[64];
} FsReadEnd;
typedef struct {
    FsWordBytes dest;
    FsDirentBytes entry;
} FsDirReply;
typedef struct {
    FsWordBytes dest;
    FsStatBytes stat;
} FsStatReply;
typedef struct {
    FsWordBytes dest;
    FsWordBytes length;
    char data[1024];
} FsControlReply;
typedef union {
    FsReadEnd read;
    FsDirReply dir;
    FsStatReply stat;
    FsControlReply control;
} FsReplyExtra;
typedef union {
    char storage[0x430];
    long long position;
    struct {
        FsWordBytes status;
        FsReplyExtra extra;
    } reply;
} FsReplyBody;
typedef struct {
    FsWordBytes sema, cmd, buf, size;
    FsReplyBody data;
} FsReplyPacket; /* size 0x440 */
typedef void (*FsPowerCallback)(void*);
typedef struct {
    FsPowerCallback func;
    void* param;
    char reserved[56];
} FsPowerData;

extern char __ps2_klibinfo__[16];

static FsSendData _send_data __attribute__((aligned(64)));
static int _rcv_data_rpc[16] __attribute__((aligned(64)));
#if defined(VERSION_KR) || defined(VERSION_PAL)
static FsReplyPacket _rcv_data_cmd[2] __attribute__((aligned(64)));
#else
static FsReplyPacket _rcv_data_cmd __attribute__((aligned(64)));
#endif
static FsIob _iob[32];
static sceSifClientData _cd;
static FsWordBytes _fsversion;
static char _sif_FsRcv_Data[64] __attribute__((aligned(64)));
static FsPowerData _sif_FsPoff_Data __attribute__((aligned(64)));

// No-wait slots, released by the reply interrupt
volatile int _sceFs_q[32] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
#if defined(VERSION_KR) || defined(VERSION_PAL)
// Reply buffer the last answer came in
static int _rcv_index = 0;
#endif
static int _fs_init = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
// The file server answers into both reply buffers in turn
static int _fs_double_buffer = 0;
#endif
static int _fs_semid = -1;
static int _fs_iob_semid = -1;
static int _fs_fsq_semid = -1;

int iSignalSema(int);
static void _sceFsIobSemaMK(void);
static FsIob* new_iob(void);
static FsIob* get_iob(unsigned int);
static void _sceFs_Rcv_Intr(void*, void*);
static void _sceFsSemInit(void);
static int _sceFsWaitS(int);
static void _sceFsSigSema(void);
static void _sceFs_Poff_Intr(void*, void*);
int sceFsInit(void);
static int _fs_version(void);
static int _sceCallCode(const char*, int);

static void _sceFsIobSemaMK(void)
{
    struct SemaParam args;

    if (_fs_iob_semid == -1) {
        args.option = 0;
        args.initCount = 1;
        args.maxCount = 1;
        _fs_iob_semid = CreateSema(&args);
        _fs_fsq_semid = CreateSema(&args);
    }
}

static FsIob* new_iob(void)
{
    FsIob* p;
    FsIob* end;

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    p = _iob;
    end = _iob + 32;
    while (p < end) {
        if (p->inuse == 0) {
            p->inuse = 0x10000000;
            SignalSema(_fs_iob_semid);
            return p;
        }

        p++;
    }

    SignalSema(_fs_iob_semid);
    return 0;
}

static FsIob* get_iob(unsigned int i)
{
    FsIob* p;

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    if (i >= 32) {
        SignalSema(_fs_iob_semid);
        return 0;
    }

    p = &_iob[i];
    SignalSema(_fs_iob_semid);
    return p;
}

static void _sceFs_Rcv_Intr(void* packet, void* arg)
{
    int id;
    int cmd;
    void* buf;
    unsigned int size;
    void* addr;
    unsigned int len;
    int i;
    unsigned int k;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    FsReplyPacket* received;

    _rcv_index = _fs_double_buffer ? ((int*)packet)[3] : 0;
    received = (FsReplyPacket*)((upointer)&_rcv_data_cmd[_rcv_index] | 0x20000000);

    *(FsWordBytes*)&id = received->sema;
    *(FsWordBytes*)&cmd = received->cmd;
    *(FsWordBytes*)&buf = received->buf;
    *(FsWordBytes*)&size = received->size;
#else
    *(FsWordBytes*)&id = *(FsWordBytes*)((upointer)&_rcv_data_cmd.sema | 0x20000000);
    *(FsWordBytes*)&cmd = *(FsWordBytes*)((upointer)&_rcv_data_cmd.cmd | 0x20000000);
    *(FsWordBytes*)&buf = *(FsWordBytes*)((upointer)&_rcv_data_cmd.buf | 0x20000000);
    *(FsWordBytes*)&size = *(FsWordBytes*)((upointer)&_rcv_data_cmd.size | 0x20000000);
#endif
    if (id >= 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        memcpy(buf, &received->data, size);
#else
        memcpy(buf, (void*)((upointer)&_rcv_data_cmd.data | 0x20000000), size);
#endif
    }

    switch (cmd) {
    case 2: {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        FsReadEnd* reply = &received->data.reply.extra.read;
#else
        FsReadEnd* reply = (FsReadEnd*)((upointer)&_rcv_data_cmd.data.reply.extra.read | 0x20000000);
#endif

        if (reply->n0 > 0) {
            char* dst = reply->d0;

            for (i = 0; i < reply->n0; i++) {
                dst[i] = reply->b0[i];
            }
        }

        if (reply->n1 > 0) {
            char* dst = reply->d1;

            for (i = 0; i < reply->n1; i++) {
                dst[i] = reply->b1[i];
            }
        }
        break;
    }
    case 11: {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        *(FsWordBytes*)&addr = received->data.reply.extra.dir.dest;
        *(FsDirentBytes*)addr = received->data.reply.extra.dir.entry;
#else
        *(FsWordBytes*)&addr = *(FsWordBytes*)((upointer)&_rcv_data_cmd.data.reply.extra.dir.dest | 0x20000000);
        *(FsDirentBytes*)addr = *(FsDirentBytes*)((upointer)&_rcv_data_cmd.data.reply.extra.dir.entry | 0x20000000);
#endif
        break;
    }
    case 12: {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        *(FsWordBytes*)&addr = received->data.reply.extra.stat.dest;
        *(FsStatBytes*)addr = received->data.reply.extra.stat.stat;
#else
        *(FsWordBytes*)&addr = *(FsWordBytes*)((upointer)&_rcv_data_cmd.data.reply.extra.stat.dest | 0x20000000);
        *(FsStatBytes*)addr = *(FsStatBytes*)((upointer)&_rcv_data_cmd.data.reply.extra.stat.stat | 0x20000000);
#endif
        break;
    }
    case 23:
    case 25:
#if defined(VERSION_KR) || defined(VERSION_PAL)
    case 26: {
        *(FsWordBytes*)&addr = received->data.reply.extra.control.dest;
        *(FsWordBytes*)&len = received->data.reply.extra.control.length;
        k = len;
        if (k > 1024) {
            len = 1024;
            k = 1024;
        }

        memcpy(addr, &received->data.reply.extra.control.data, k);
        break;
    }
#else
    case 26: {
        *(FsWordBytes*)&addr = *(FsWordBytes*)((upointer)&_rcv_data_cmd.data.reply.extra.control.dest | 0x20000000);
        *(FsWordBytes*)&len = *(FsWordBytes*)((upointer)&_rcv_data_cmd.data.reply.extra.control.length | 0x20000000);
        k = len;
        if (k > 1024) {
            len = 1024;
            k = 1024;
        }

        memcpy(addr, (void*)((upointer)&_rcv_data_cmd.data.reply.extra.control.data | 0x20000000), k);
        break;
    }
#endif
    }

    if (id < 0) {
        id = -id;
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == id) {
                _sceFs_q[i] = -1;
                break;
            }
        }
    }
    else {
        iSignalSema(id);
    }
}

static void _sceFsSemInit(void)
{
    struct SemaParam self;

    if (_fs_semid == -1) {
        self.initCount = 1;
        self.maxCount = 1;
        self.option = 0;
        _fs_semid = CreateSema(&self);
    }
}

static int _sceFsWaitS(int arg)
{
    _sceFsSemInit();
    WaitSema(_fs_semid);
    return 0;
}

static void _sceFsSigSema(void)
{
    SignalSema(_fs_semid);
}

int* scePowerOffHandler(FsPowerCallback handler, void* arg)
{
    FsPowerData* data = &_sif_FsPoff_Data;
    FsPowerCallback previous;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr;
#endif

    _sceFsWaitS(0x1B);
    if (_fs_init == 0) {
        sceFsInit();
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    intr = DIntr();
#else
    DIntr();
#endif
    previous = data->func;
    data->param = arg;
    data->func = handler;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (intr) {
        EIntr();
    }
#else
    EIntr();
#endif
    _sceFsSigSema();
    return previous;
}

static void _sceFs_Poff_Intr(void* packet, void* arg)
{
    FsPowerData* data = arg;

    if (data->func) {
        data->func(data->param);
    }

    __asm__ volatile("sync\n\tei" ::: "memory");
}

int sceFsInit(void)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    static FsReplyPacket* rcv_adr[2];
#else
    static FsReplyPacket* rcv_adr;
#endif
    FsPowerData* poff = &_sif_FsPoff_Data;
    FsIob* p;
    FsIob* end;
    int i;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr;
    FsReplyWord buffers;
#endif

    sceSifInitRpc(0);
    poff->func = 0;
    poff->param = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    intr = DIntr();
#else
    DIntr();
#endif
    sceSifAddCmdHandler(0x80000011, _sceFs_Rcv_Intr, _sif_FsRcv_Data);
    sceSifAddCmdHandler(0x80000013, _sceFs_Poff_Intr, poff);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (intr) {
        EIntr();
    }
#else
    EIntr();
#endif
    for (;;) {
        if (sceSifBindRpc(&_cd, 0x80000001, 0) < 0) {
            return -1;
        }

        if (_cd.serve != 0) {
            break;
        }

        for (i = 0x100000; i != -1; i--) {
        }
    }

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    p = _iob;
    end = _iob + 32;
    while (p < end) {
        p->inuse = 0;
        p++;
    }

    SignalSema(_fs_iob_semid);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    rcv_adr[0] = &_rcv_data_cmd[0];
    rcv_adr[1] = &_rcv_data_cmd[1];
    if (sceSifCallRpc(&_cd, 0xFF, 0, rcv_adr, 8, _rcv_data_rpc, 8, 0, 0) < 0) {
        return -0x10001;
    }

    _fsversion = *(FsWordBytes*)((upointer)&_rcv_data_rpc[0] | 0x20000000);
    buffers.wire = *(FsWordBytes*)((upointer)&_rcv_data_rpc[1] | 0x20000000);
    _fs_double_buffer = buffers.value == 2;
#else
    rcv_adr = &_rcv_data_cmd;
    if (sceSifCallRpc(&_cd, 0xFF, 0, &rcv_adr, 4, _rcv_data_rpc, 4, 0, 0) < 0) {
        return -0x10001;
    }

    _fsversion = *(FsWordBytes*)((upointer)_rcv_data_rpc | 0x20000000);
#endif
    _fs_init = 1;
    return 0;
}

static char* _fswildcard = "....";

static int _fs_version(void)
{
    const char* s3 = __ps2_klibinfo__ + 12;
    FsWordBytes* s1 = &_fsversion;
    int s2 = 0;
    int v0;

    v0 = memcmp(s1, s3, 4);
    if (v0 == 0) {
        goto done;
    }

    v0 = memcmp(s1, _fswildcard, 4);
    if (v0 == 0) {
        goto done;
    }

    v0 = memcmp(s3, _fswildcard, 4);
    s2 = (unsigned)0 < (unsigned)v0;
done:
    return s2;
}

int sceFsReset(void)
{
    _fs_init = 0;
    memset(&_fsversion, 0, 4);
    return 0;
}

int sceOpen(const char* name, int flags, ...)
{
    FsOpenReq* g = &_send_data.open;
    int mode;
    va_list ap;
    FsIob* iob;
    int i;
    int idx;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0);
    if (_fs_init == 0) {
        sceFsInit();
    }

    if (_fs_version() != 0) {
        _sceFsSigSema();
        return 0xFFFEFFFC;
    }

    iob = new_iob();
    if (iob == 0) {
        _sceFsSigSema();
        return -0x13;
    }

    va_start(ap, flags);
    mode = *(int*)ap;
    va_end(ap);
    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->name[0x3ff] = 0;
    }

    idx = iob - (FsIob*)_iob;
    g->flags = flags & 0x6FFFFFFF;
    g->permissions = mode;
    g->iob = idx;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0, 0, &_send_data, 0x418, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    rc = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (rc == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    if (result < 0) {
        WaitSema(_fs_iob_semid);
        iob->inuse = 0;
        SignalSema(_fs_iob_semid);
        return result;
    }

    rc = idx;
    WaitSema(_fs_iob_semid);
    iob->fd = result;
    iob->inuse |= flags;
    SignalSema(_fs_iob_semid);
    return rc;
}

int sceClose(int fd)
{
    FsCloseReq* g = &_send_data.close;
    FsIob* iob;
    int handle;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    iob = get_iob(fd);
    _sceFsWaitS(1);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }

    if (iob == 0 || iob->inuse == 0) {
        _sceFsSigSema();
        return -9;
    }

    handle = iob->fd;
    g->fd = handle;
    g->iob = iob - (FsIob*)_iob;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 1, 0, g, 0x14, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    iob->inuse = 0;
    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    if (result < 0) {
        return result;
    }

    return 0;
}

// A macro: a function definition here would advance the static-name counter (ip0.55).
#define isNowait(mode) ({ unsigned short m_ = (mode); m_ & SCE_NOWAIT; })

int sceLseek(int fd, int offset, int whence)
{
    FsSeekReq* g = &_send_data.seek;
    FsIob* iob;
    int inuse;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    iob = get_iob(fd);
    _sceFsWaitS(4);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }

    if (iob == 0 || (inuse = iob->inuse) == 0) {
        _sceFsSigSema();
        return -9;
    }

    g->fd = iob->fd;
    g->offset = offset;
    g->whence = whence;
    g->iob = iob - (FsIob*)_iob;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    if (inuse & SCE_NOWAIT) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = g->sema;
                g->sema = -g->sema;
                break;
            }
        }

        SignalSema(_fs_fsq_semid);
    }

    rc = sceSifCallRpc(&_cd, 4, 0, &_send_data, 0x1C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    if (isNowait(inuse)) {
        DeleteSema(h);
        return 0;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceRead(int fd, void* buf, int nbyte)
{
    FsReadReq* g = &_send_data.rd;
    FsIob* iob;
    int inuse;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam sema;

    iob = get_iob(fd);
    _sceFsWaitS(2);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }

    if (iob == 0 || (inuse = iob->inuse) == 0) {
        _sceFsSigSema();
        return -9;
    }

    g->fd = iob->fd;
    g->iob = iob - (FsIob*)_iob;
    g->buf = buf;
    g->nbyte = nbyte;
    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    _send_data.rd.sema = h = CreateSema(&sema);
    g->result = &result;
    g->mode = 4;
    if (inuse & SCE_NOWAIT) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = g->sema;
                g->sema = -g->sema;
                break;
            }
        }

        SignalSema(_fs_fsq_semid);
    }

    if ((inuse & 0x20000000) == 0) {
        sceSifWriteBackDCache(buf, nbyte);
    }

#if defined(VERSION_US) || defined(VERSION_JP)
    sceSifWriteBackDCache(&_rcv_data_cmd, 0xA4);
#endif
    sceSifWriteBackDCache(g, 0x20);
    rc = sceSifCallRpc(&_cd, 2, 0, &_send_data.rd, 0x20, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    if (isNowait(inuse)) {
        DeleteSema(h);
        return 0;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceWrite(int fd, const void* buf, int nbyte)
{
    FsWriteReq* g = &_send_data.wr;
    FsIob* iob;
    int inuse;
    int uv;
    int h;
    int rc;
    int i;
    int j;
    char* dst;
    int nb;
    int result;
    struct SemaParam sema;

    iob = get_iob(fd);
    _sceFsWaitS(3);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }

    if (iob == 0 || (inuse = iob->inuse) == 0) {
        _sceFsSigSema();
        return -9;
    }

    g->fd = iob->fd;
    g->iob = iob - (FsIob*)_iob;
    g->nbyte = nbyte;
    g->buf = buf;
    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    _send_data.wr.sema = h = CreateSema(&sema);
    g->result = &result;
    g->mode = 4;
    if (inuse & SCE_NOWAIT) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = g->sema;
                g->sema = -g->sema;
                break;
            }
        }

        SignalSema(_fs_fsq_semid);
    }

    if (((upointer)buf & 0xF) == 0) {
        nb = 0;
    }
    else {
        nb = (upointer)buf / 16 * 16 + 16 - (upointer)buf;
    }

    if (nb > nbyte) {
        nb = nbyte;
    }

    if ((inuse & 0x20000000) == 0) {
        sceSifWriteBackDCache(buf, nbyte);
    }

    buf = (char*)((upointer)buf | 0x20000000);
    g->headLen = nb;

    for (j = 0; j < nb; j++) {
        dst = g->head;
        dst[j] = ((char*)buf)[j];
    }

    rc = sceSifCallRpc(&_cd, 3, 0, &_send_data.wr, 0x30, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    if (isNowait(inuse)) {
        DeleteSema(h);
        return 0;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceIoctl(int fd, int request, void* argp)
{
    FsIoctlReq* g = &_send_data.ioctl;
    static int* ip0;
    FsIob* iob;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam sema;

    // FAKEMATCH
    rc = 1;
    iob = get_iob(fd);
    _sceFsWaitS(5);
    ip0 = argp;
    if (_fs_init == 0) {
        sceFsInit();
    }

    if (iob == 0 || iob->inuse == 0) {
        _sceFsSigSema();
        return -9;
    }

    g->buf = 0;
    g->buflen = 0;
    switch (request) {
    case 1:
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] != -1) {
                break;
            }
        }

        if (i == 0x20) {
            *ip0 = 0;
        }
        else {
            *ip0 = 1;
        }

        SignalSema(_fs_fsq_semid);
        _sceFsSigSema();
        return 0;
    case 2:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        *(int*)argp = *(int*)((upointer)&_rcv_data_cmd[_rcv_index].data | 0x20000000);
#else
        *(int*)argp = *(int*)((upointer)&_rcv_data_cmd.data | 0x20000000);
#endif
        _sceFsSigSema();
        return 0;
    case 3:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        *(long long*)argp = *(long long*)((upointer)&_rcv_data_cmd[_rcv_index].data | 0x20000000);
#else
        *(long long*)argp = *(long long*)((upointer)&_rcv_data_cmd.data | 0x20000000);
#endif
        _sceFsSigSema();
        return 0;
    }

    g->fd = iob->fd;
    g->request = request;
    if (argp == 0) {
        g->arglen = 0;
    }
    else {
        g->arglen = 1024;
        g->arg = *(FsArgBytes*)argp;
    }

    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    h = CreateSema(&sema);
    g->mode = 4;
    g->result = &result;
    g->sema = h;
    sceSifWriteBackDCache(&_send_data, 0x420);
    rc = sceSifCallRpc(&_cd, 5, 0, &_send_data, 0x420, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceIoctl2(int fd, int request, const void* argp, unsigned int arglen, void* bufp, unsigned int buflen)
{
    FsIoctlReq* g = &_send_data.ioctl;
    FsIob* iob;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    iob = get_iob(fd);
    _sceFsWaitS(0x1A);
    if (_fs_init == 0) {
        sceFsInit();
    }

    if (iob == 0 || iob->inuse == 0) {
        _sceFsSigSema();
        return -9;
    }

    if (arglen > 0x400 || buflen > 0x400) {
        _sceFsSigSema();
        return -0x16;
    }

    if (argp == 0) {
        g->arglen = 0;
    }
    else {
        memcpy(g->arg.v, argp, arglen);
    }

    g->fd = iob->fd;
    g->request = request;
    g->arglen = arglen;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    h = CreateSema(&buf);
    g->result = &result;
    g->buflen = buflen;
    g->mode = 4;
    g->buf = bufp;
    g->sema = h;
    sceSifWriteBackDCache(&_send_data, 0x420);
    rc = sceSifCallRpc(&_cd, 0x1A, 0, &_send_data, 0x420, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

static int _sceCallCode(const char* name, int code)
{
    FsNameReq* g = &_send_data.name;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(code);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->name[i] = ((char*)name)[i];
        if (g->name[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->name[0x3ff] = 0;
        i = 0x3FF;
    }

    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, code, 0, &_send_data, i + 0xD, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceRemove(const char* name)
{
    return _sceCallCode(name, 6);
}

int sceMkdir(const char* name, int mode)
{
    FsMkdirReq* g = &_send_data.mkdir;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(7);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->name[0x3ff] = 0;
        i = 0x3FF;
    }

    g->permissions = mode;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 7, 0, &_send_data, i + 0x11, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceRmdir(const char* name)
{
    return _sceCallCode(name, 8);
}

int sceFormat(const char* dev, const char* blockdev, void* arg, int arglen)
{
    FsFormatReq* g = &_send_data.format;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xE);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->dev[i] = dev[i];
        if (g->dev[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->dev[0x3ff] = 0;
    }

    if (blockdev == 0) {
        g->blockdev[0x0] = 0;
    }
    else {
        for (i = 0; i < 0x400; i++) {
            char* d = g->blockdev;

            d[i] = blockdev[i];
            if (d[i] == 0) {
                break;
            }
        }

        if (i == 0x400) {
            g->blockdev[0x3ff] = 0;
        }
    }

    if (arglen > 0x400) {
        _sceFsSigSema();
        return -7;
    }

    for (i = 0; i < arglen; i++) {
        char* d = g->arg;

        d[i] = ((unsigned char*)arg)[i];
    }

    g->arglen = arglen;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    sceSifWriteBackDCache(&_send_data, 0xC10);
    rc = sceSifCallRpc(&_cd, 0xE, 0, &_send_data, 0xC10, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceAddDrv(void* drv)
{
    FsAddDrvReq* g = &_send_data.drv;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xF);
    if (_fs_init == 0) {
        sceFsInit();
    }

    g->drv = drv;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    _send_data.drv.sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0xF, 0, g, 0x10, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -1;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -1;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceDelDrv(const char* name)
{
    return _sceCallCode(name, 0x10);
}

int sceDopen(const char* name)
{
    FsIob* iob;
    int rc;

    _sceFsWaitS(9);
    if (_fs_init == 0) {
        sceFsInit();
    }

    _sceFsSigSema();
    iob = new_iob();
    if (iob == 0) {
        return -19;
    }

    rc = _sceCallCode(name, 9);
    if (rc < 0) {
        WaitSema(_fs_iob_semid);
        iob->inuse = 0;
        SignalSema(_fs_iob_semid);
        return rc;
    }

    WaitSema(_fs_iob_semid);
    iob->fd = rc;
    rc = iob - (FsIob*)_iob;
    SignalSema(_fs_iob_semid);
    return rc;
}

int sceDclose(int fd)
{
    FsCloseReq* g = &_send_data.close;
    FsIob* obj;
    int handle;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    obj = get_iob(fd);
    _sceFsWaitS(0xA);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }

    if (obj == 0 || obj->inuse == 0) {
        _sceFsSigSema();
        return -9;
    }

    handle = obj->fd;
    g->fd = handle;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0xA, 0, g, 0x14, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    obj->inuse = 0;
    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    if (result < 0) {
        return result;
    }

    return 0;
}

int sceDread(int fd, struct sce_dirent* dbuf)
{
    FsDreadReq* g = &_send_data.dread;
    FsIob* obj;
    int handle;
    int uv;
    int rc;
    int h;
    int result;
    struct SemaParam buf;

    obj = get_iob(fd);
    _sceFsWaitS(0xB);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }

    if (obj == 0 || obj->inuse == 0) {
        _sceFsSigSema();
        return -9;
    }

    handle = obj->fd;
    g->buf = dbuf;
    g->fd = handle;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0xB, 0, g, 0x20, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        WaitSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceGetstat(const char* name, struct sce_stat* stat)
{
    FsGetstatReq* g = &_send_data.st;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xC);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->name[0x3FF] = 0;
        i = 0x3FF;
    }

    g->stat = stat;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0xC, 0, &_send_data.st, i + 0x11, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceChstat(const char* name, struct sce_stat* stat, unsigned int mask)
{
    FsChstatReq* g = &_send_data.chstat;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xD);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->name[0x3ff] = 0;
        i = 0x3FF;
    }

    g->stat = *(FsStatBytes*)stat;
    g->mask = mask;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    sceSifWriteBackDCache(&_send_data, 0x450);
    rc = sceSifCallRpc(&_cd, 0xD, 0, &_send_data, i + 0x51, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceRename(const char* oldname, const char* newname)
{
    FsRenameReq* g = &_send_data.rename;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x11);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->oldname[i] = oldname[i];
        if (g->oldname[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->oldname[0x3ff] = 0;
    }

    for (i = 0; i < 0x400; i++) {
        char* d = g->newname;

        d[i] = newname[i];
        if (d[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->newname[0x3ff] = 0;
    }

    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    sceSifWriteBackDCache(&_send_data, 0x80C);
    rc = sceSifCallRpc(&_cd, 0x11, 0, &_send_data, 0x80C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceChdir(const char* name)
{
    return _sceCallCode(name, 0x12);
}

int sceSync(const char* name, int flag)
{
    FsSyncReq* g = &_send_data.sync;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x13);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->name[0x3ff] = 0;
    }

    g->flag = flag;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0x13, 0, &_send_data, 0x414, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceMount(const char* fsname, const char* devname, int flag, void* arg, int arglen)
{
    FsMountReq* g = &_send_data.mount;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x14);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->fsname[i] = fsname[i];
        if (g->fsname[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->fsname[0x3ff] = 0;
    }

    for (i = 0; i < 0x400; i++) {
        char* d = g->devname;

        d[i] = devname[i];
        if (d[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->devname[0x3ff] = 0;
    }

    if (arglen > 0x400) {
        _sceFsSigSema();
        return -7;
    }

    for (i = 0; i < arglen; i++) {
        char* d = g->arg;

        d[i] = ((unsigned char*)arg)[i];
    }

    g->arglen = arglen;
    g->flag = flag;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    sceSifWriteBackDCache(&_send_data, 0xC14);
    rc = sceSifCallRpc(&_cd, 0x14, 0, &_send_data, 0xC14, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceUmount(const char* name)
{
    return _sceCallCode(name, 0x15);
}

slong sceLseek64(int fd, slong offset, int whence)
{
    FsSeek64Req* g = &_send_data.seek64;
    FsIob* iob;
    int inuse;
    int uv;
    int h;
    int rc;
    int i;
    long long result;
    struct SemaParam buf;

    iob = get_iob(fd);
    _sceFsWaitS(0x16);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }

    if (iob == 0 || (inuse = iob->inuse) == 0) {
        _sceFsSigSema();
        return -9;
    }

    g->offset = offset;
    g->fd = iob->fd;
    g->whence = whence;
    g->iob = iob - (FsIob*)_iob;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    h = CreateSema(&buf);
    g->result = &result;
    g->mode = 8;
    g->sema = h;
    if (inuse & SCE_NOWAIT) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = g->sema;
                g->sema = -g->sema;
                break;
            }
        }

        SignalSema(_fs_fsq_semid);
    }

    rc = sceSifCallRpc(&_cd, 0x16, 0, &_send_data, 0x20, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    if (isNowait(inuse)) {
        DeleteSema(h);
        return 0;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceDevctl(const char* name, int cmd, const void* arg, unsigned int arglen, void* bufp, unsigned int buflen)
{
    FsDevctlReq* g = &_send_data.devctl;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x17);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->name[0x3ff] = 0;
    }

    if (arglen > 0x400 || buflen > 0x400) {
        _sceFsSigSema();
        return -0x16;
    }

    for (i = 0; i < arglen; i++) {
        char* d = g->arg;

        d[i] = ((const char*)arg)[i];
    }

    g->arglen = arglen;
    g->cmd = cmd;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    h = CreateSema(&buf);
    g->buflen = buflen;
    g->result = &result;
    g->mode = 4;
    g->buf = bufp;
    g->sema = h;
    sceSifWriteBackDCache(&_send_data, 0x81C);
    rc = sceSifCallRpc(&_cd, 0x17, 0, &_send_data, 0x81C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceSymlink(const char* existing, const char* newpath)
{
    FsRenameReq* g = &_send_data.rename;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x11);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->oldname[i] = existing[i];
        if (g->oldname[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->oldname[0x3ff] = 0;
    }

    for (i = 0; i < 0x400; i++) {
        char* d = g->newname;

        d[i] = newpath[i];
        if (d[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->newname[0x3ff] = 0;
    }

    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0x18, 0, &_send_data, 0x80C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceReadlink(const char* name, char* buf, unsigned int len)
{
    FsReadlinkReq* g = &_send_data.rl;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam sema;

    _sceFsWaitS(0x11);
    if (_fs_init == 0) {
        sceFsInit();
    }

    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }

    if (i == 0x400) {
        g->name[0x3FF] = 0;
    }

    if (len >= 0x400) {
        len = 0x3FF;
    }

    g->buf = buf;
    g->len = len;
    sceSifWriteBackDCache(buf, len);
    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    g->sema = h = CreateSema(&sema);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0x19, 0, &_send_data.rl, 0x80C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }

    uv = *(int*)((upointer)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }

    WaitSema(h);
    DeleteSema(h);
    return result;
}
