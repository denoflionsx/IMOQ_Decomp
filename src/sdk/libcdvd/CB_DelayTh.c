#include "types.h"
#include "eekernel.h"
#include "libcdvd.h"
#include "sifrpc.h"

// Shared with the callback thread and SIF interrupt
#define CD_SHARED(value) (*(volatile int*)&(value))

typedef void (*CdCallback)(int);
typedef void (*CdPowerCallback)(void*);
typedef void (*SifCmdHandler)(void*, void*);
typedef void (*AlarmCallback)(int, unsigned short, void*);
typedef struct {
    unsigned char bytes[0x24];
} CdFileBytes; /* size 0x24, byte-aligned wire entry */
#if defined(VERSION_KR) || defined(VERSION_PAL)
typedef struct {
    CdFileBytes file;
    char name[256];
    void* addr;
    int layer;
} CdSearchReq; /* size 0x12C */
#else
typedef struct {
    CdFileBytes file;
    char name[256];
    void* addr;
} CdSearchReq; /* size 0x128 */
#endif
typedef struct {
    int size1;
    int size2;
    unsigned char* dest1;
    unsigned char* dest2;
    unsigned char buf1[64];
    unsigned char buf2[64];
} CdReadEnd; /* size 0x90 */

extern int _sceCd_ncmdrdata[24];
extern unsigned char _sceCd_ncmdsdata[4096];
extern unsigned char _sceCd_rd_intr_data[144];
extern unsigned int _sceCd_Read_cur_pos[4];
extern sceSifClientData _sceCd_cd_ncmd;
extern int _sceCd_scmdrdata[264];
extern int _sceCd_scmdsdata[258];
extern sceSifClientData _sceCd_cd_scmd;

static CdCallback sceCdCbfunc;
static CdPowerCallback sceCdPoffCbfunc;
static void* sceCdPoffCbdata;
static int sceCdPoffCbfunc_num;
static int my_thid;
static struct ThreadParam my_th_info;
static struct ThreadParam cb_tp;
static CdSearchReq _sf_data __attribute__((aligned(64)));
static int sfrdata[16] __attribute__((aligned(64)));
static sceSifClientData cdrdsf;
static sceSifClientData cdit;
static sceSifClientData cddr;
static int _i_mode __attribute__((aligned(64)));
static int _dr_mode __attribute__((aligned(16)));

#if defined(VERSION_KR) || defined(VERSION_PAL)
static char __ps2_libinfo__[16] = "PsIIlibcdvd 2530";
#else
static char __ps2_libinfo__[16] = "PsIIlibcdvd 2420";
#endif
int SCE_CD_debug __attribute__((section(".data"))) = 0;
static int cb_thid __attribute__((section(".data"))) = 0;
static int scmd_sema_keep_cmd __attribute__((section(".data"))) = 0;
static int ncmd_sema_keep_cmd __attribute__((section(".data"))) = 0;
static volatile int cb_semid = -1;
static int Init_seq __attribute__((section(".data"))) = 0;
volatile int _sceCd_ncmd_semid = -1;
volatile int _sceCd_scmd_semid = -1;
volatile int _sceCd_c_cb_sem __attribute__((section(".data"))) = 0;
int _sceCd_ee_read_mode __attribute__((section(".data"))) = 0;
static int _ncmd_bind = -1;
static int _icmd_bind = -1;
static int _sf_bind = -1;
static int _scmd_dr_bind = -1;
static int _scmd_bind = -1;

extern volatile int sceCdCbfunc_num;
extern volatile int sceCdCbfunc_number;

int iSignalSema(int);
int PollSema(int);
int ChangeThreadPriority(int, int);
void ExitDeleteThread(void);
int SetAlarm(unsigned short, AlarmCallback, void*);
void sceSifAddCmdHandler(int, SifCmdHandler, void*);
void sceSifRemoveCmdHandler(int);
void sceSifWriteBackDCache(void*, int);
void scePrintf(const char*, ...);
static void CB_DelayTh(int, unsigned short, void*);
void sceCdDelayThread(unsigned short);
void _sceCd_cd_callback(void*);
void _Cdvd_cbLoop(void*);
int sceCdInitEeCB(int, void*, int);
void _sceCd_cd_read_intr(void*);
static void cmd_sem_init(void);
static void cdvd_exit(void);
static void _sceCd_Poff_Intr(void*, void*);
static int PowerOffCB(void);
int _sceCd_ncmd_prechk(int);
int sceCdNcmdDiskReady(void);
int sceCdSyncS(int);
int _sceCd_scmd_prechk(int);

static void CB_DelayTh(int id, unsigned short time, void* arg)
{
    iSignalSema((spointer)arg);

    // Alarm callbacks return with interrupts enabled
    __asm__ volatile("sync\n\tei" ::: "memory");
}

void sceCdDelayThread(unsigned short ticks)
{
    struct SemaParam buf;
    unsigned short id = ticks;
    int r;

    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    r = CreateSema(&buf);
    SetAlarm(id, CB_DelayTh, (void*)r);
    WaitSema(r);
    DeleteSema(r);
}

int* sceCdCallback(CdCallback func)
{
    CdCallback ret;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr;
#endif

    if (sceCdSync(1) != 0) {
        return 0;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    intr = DIntr();
#else
    DIntr();
#endif
    ret = sceCdCbfunc;
    sceCdCbfunc = func;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (intr) {
        EIntr();
    }
#else
    EIntr();
#endif
    return ret;
}

void _sceCd_cd_callback(void* data)
{
    int* result = data;

    sceCdCbfunc_num = result[0];
    sceCdCbfunc_number = sceCdCbfunc_num;
    if (sceCdCbfunc_num == 11) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        return;
    }

    iSignalSema(CD_SHARED(_sceCd_ncmd_semid));
    if (cb_thid != 0 && sceCdCbfunc != 0) {
        iSignalSema(CD_SHARED(cb_semid));
    }
    else {
        _sceCd_c_cb_sem = 0;
    }

    sceCdCbfunc_num = 0;
}

void _Cdvd_cbLoop(void* arg)
{
    while (1) {
        WaitSema(cb_semid);
        if (sceCdCbfunc_num == -1) {
            _sceCd_c_cb_sem = 0;
            sceCdCbfunc_num = 0;
            CD_SHARED(cb_thid) = 0;
            CD_SHARED(sceCdPoffCbfunc_num) = 0;
            ExitDeleteThread();
        }

        if (SCE_CD_debug > 0) {
            scePrintf("sceCdCbfunc= %d sceCdCbfunc_num= %d\n", sceCdCbfunc, sceCdCbfunc_number);
        }

        if (sceCdCbfunc != 0 && sceCdCbfunc_number != 0) {
            sceCdCbfunc(sceCdCbfunc_number);
        }

        _sceCd_c_cb_sem = 0;
    }
}

int sceCdInitEeCB(int priority, void* stack, int stackSize)
{
    int r = 1;

    if (cb_thid == 0) {
        my_thid = GetThreadId();
        ReferThreadStatus(my_thid, &my_th_info);
        cb_tp.stackSize = stackSize;
        cb_tp.gpReg = &_gp;
        cb_tp.entry = _Cdvd_cbLoop;
        cb_tp.stack = stack;
        cb_tp.initPriority = priority;
        cb_thid = CreateThread(&cb_tp);
        StartThread(cb_thid, 0);
    }
    else {
        ChangeThreadPriority(cb_thid, priority);
        r = 0;
    }

    return r;
}

void _sceCd_cd_read_intr(void* pkt)
{
    CdReadEnd* r = (CdReadEnd*)((upointer)pkt | 0x20000000);
    unsigned char* dst;
    int i;

    if (r->size1 > 0) {
        dst = r->dest1;
        for (i = 0; i < r->size1; i++) {
            dst[i] = r->buf1[i];
        }
    }

    if (r->size2 > 0) {
        dst = r->dest2;
        for (i = 0; i < r->size2; i++) {
            dst[i] = r->buf2[i];
        }
    }

    // Copies must finish before the read is released
    _sceCd_cd_callback((void*)&sceCdCbfunc_num);
}

static void cmd_sem_init(void)
{
    struct SemaParam buf;

    if (_sceCd_ncmd_semid == -1 || _sceCd_scmd_semid == -1) {
        buf.option = 0;
        buf.initCount = 1;
        buf.maxCount = 1;

        CD_SHARED(_sceCd_ncmd_semid) = CreateSema(&buf);
        _sceCd_scmd_semid = CreateSema(&buf);
        buf.initCount = 0;
        CD_SHARED(cb_semid) = CreateSema(&buf);
        _sceCd_c_cb_sem = 0;
    }
}

static void cdvd_exit(void)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr;
#endif
    if (cb_thid != 0) {
        sceCdCbfunc_num = -1;

        SignalSema(CD_SHARED(cb_semid));
    }

    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(cb_semid);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    intr = DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    if (intr) {
        EIntr();
    }
#else
    DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    EIntr();
#endif
}

int* sceCdPOffCallback(CdPowerCallback func, void* arg)
{
    CdPowerCallback ret;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr;
#endif

    if (_icmd_bind < 0) {
        PowerOffCB();
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    intr = DIntr();
#else
    DIntr();
#endif
    ret = sceCdPoffCbfunc;
    sceCdPoffCbdata = arg;
    sceCdPoffCbfunc = func;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (intr) {
        EIntr();
    }
#else
    EIntr();
#endif
    return ret;
}

static void _sceCd_Poff_Intr(void* packet, void* data)
{
    if (sceCdPoffCbfunc != 0 && CD_SHARED(Init_seq) == 0) {
        sceCdPoffCbfunc(sceCdPoffCbdata);
    }
}

static int PowerOffCB(void)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr;
#endif
    CD_SHARED(Init_seq) = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    intr = DIntr();
    sceSifAddCmdHandler(0x80000012, _sceCd_Poff_Intr, 0);
    if (intr) {
        EIntr();
    }
#else
    DIntr();
    sceSifAddCmdHandler(0x80000012, _sceCd_Poff_Intr, 0);
    EIntr();
#endif
    CD_SHARED(Init_seq) = 0;
    _icmd_bind = 1;
    return 1;
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
int sceCdLayerSearchFile(sceCdlFILE* fp, const char* name, int layer)
{
    CdSearchReq* req;
    int w;
    int i;
    int v;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(CD_SHARED(_sceCd_ncmd_semid))) {
        return 0;
    }

    ncmd_sema_keep_cmd = 1;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(1) != 0) {
        SignalSema(CD_SHARED(_sceCd_ncmd_semid));
        return 0;
    }

    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrdsf, 0x80000597, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdSearchFile\n");
                }

                w = 0x100000;
                while (w--) {
                }

                continue;
            }

            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }

            w = 0x100000;
            while (w--) {
            }
        }
    }

    for (i = 0; i < 0x100; i++) {
        if ((_sf_data.name[i] = name[i]) == 0) {
            break;
        }
    }

    if (i == 0x100) {
        _sf_data.name[i - 1] = 0;
    }

    if (SCE_CD_debug > 0) {
        scePrintf("ee call cmd search %s\n", _sf_data.name);
    }

    req = &_sf_data;
    req->layer = layer;
    req->addr = req;
    sceSifWriteBackDCache(req, sizeof(*req));
    if (sceSifCallRpc(&cdrdsf, 0, 0, req, sizeof(*req), sfrdata, 4, 0, 0) < 0) {
        SignalSema(CD_SHARED(_sceCd_ncmd_semid));
        return 0;
    }

    // IOP returns the byte-aligned file entry in the request
    *(CdFileBytes*)fp = ((CdSearchReq*)((upointer)req | 0x20000000))->file;
    if (SCE_CD_debug > 0) {
        scePrintf("search name %s\n", fp->name);
        if (SCE_CD_debug > 0) {
            scePrintf("search size %d\n", fp->size);
            if (SCE_CD_debug > 0) {
                scePrintf("search loc lbn %d\n", fp->lsn);
            }
        }
    }

    v = *(int*)((spointer)sfrdata | 0x20000000);
    SignalSema(CD_SHARED(_sceCd_ncmd_semid));
    return v;
}
#endif

int sceCdSearchFile(sceCdlFILE* fp, const char* name)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    return sceCdLayerSearchFile(fp, name, 0);
#else
    CdSearchReq* req;
    int w;
    int i;
    int v;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(CD_SHARED(_sceCd_ncmd_semid))) {
        return 0;
    }

    ncmd_sema_keep_cmd = 1;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(1) != 0) {
        SignalSema(CD_SHARED(_sceCd_ncmd_semid));
        return 0;
    }

    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrdsf, 0x80000597, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdSearchFile\n");
                }

                w = 0x100000;
                while (w--) {
                }

                continue;
            }

            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }

            w = 0x100000;
            while (w--) {
            }
        }
    }

    for (i = 0; i < 0x100; i++) {
        if ((_sf_data.name[i] = name[i]) == 0) {
            break;
        }
    }

    if (i == 0x100) {
        _sf_data.name[i - 1] = 0;
    }

    req = &_sf_data;
    req->addr = req;
    if (SCE_CD_debug > 0) {
        scePrintf("ee call cmd search %s\n", req->name);
    }

    sceSifWriteBackDCache(req, 0x128);
    if (sceSifCallRpc(&cdrdsf, 0, 0, req, 0x128, sfrdata, 4, 0, 0) < 0) {
        SignalSema(CD_SHARED(_sceCd_ncmd_semid));
        return 0;
    }

    // IOP returns the byte-aligned file entry in the request
    *(CdFileBytes*)fp = ((CdSearchReq*)((upointer)req | 0x20000000))->file;
    if (SCE_CD_debug > 0) {
        scePrintf("search name %s\n", fp->name);
        if (SCE_CD_debug > 0) {
            scePrintf("search size %d\n", fp->size);
            if (SCE_CD_debug > 0) {
                scePrintf("search loc lbn %d\n", fp->lsn);
            }
        }
    }

    v = *(int*)((spointer)sfrdata | 0x20000000);
    SignalSema(CD_SHARED(_sceCd_ncmd_semid));
    return v;
#endif
}

int _sceCd_ncmd_prechk(int cmd)
{
    int w;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(CD_SHARED(_sceCd_ncmd_semid))) {
        if (SCE_CD_debug > 0) {
            scePrintf("Ncmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, ncmd_sema_keep_cmd);
        }

        return 0;
    }

    ncmd_sema_keep_cmd = cmd;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(1) != 0) {
        SignalSema(CD_SHARED(_sceCd_ncmd_semid));
        return 0;
    }

    sceSifInitRpc(0);
    if (_ncmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCd_cd_ncmd, 0x80000595, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err N CMD\n");
                }

                w = 0x100000;
                while (w--) {
                }

                continue;
            }

            if (_sceCd_cd_ncmd.serve != 0) {
                _ncmd_bind = 0;
                break;
            }

            w = 0x100000;
            while (w--) {
            }
        }
    }

    return 1;
}

int sceCdNcmdDiskReady(void)
{
    int* p;
    int v;

    if (_sceCd_ncmd_prechk(2) == 0) {
        return 0;
    }

    p = _sceCd_ncmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 0xE, 0, 0, 0, p, 4, 0, 0) < 0) {
        SignalSema(CD_SHARED(_sceCd_ncmd_semid));
        return 0;
    }

    v = *(int*)((spointer)p | 0x20000000);
    SignalSema(CD_SHARED(_sceCd_ncmd_semid));
    return v;
}

int sceCdSync(int mode)
{
    if (!mode) {
        if (SCE_CD_debug > 0) {
            scePrintf("N cmd wait\n");
        }

        while (_sceCd_c_cb_sem != 0 || sceSifCheckStatRpc(&_sceCd_cd_ncmd.rpcd)) {
            sceCdDelayThread(0x3C);
        }

        return 0;
    }

    if (_sceCd_c_cb_sem != 0 || sceSifCheckStatRpc(&_sceCd_cd_ncmd.rpcd) != 0) {
        return 1;
    }

    return 0;
}

int sceCdSyncS(int mode)
{
    if (!mode) {
        if (SCE_CD_debug > 0) {
            scePrintf("S cmd wait\n");
        }

        while (sceSifCheckStatRpc(&_sceCd_cd_scmd.rpcd)) {
            sceCdDelayThread(0x3C);
        }

        return 0;
    }

    return sceSifCheckStatRpc(&_sceCd_cd_scmd.rpcd);
}

int _sceCd_scmd_prechk(int cmd)
{
    int w;

    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(CD_SHARED(_sceCd_scmd_semid))) {
        if (SCE_CD_debug > 0) {
            scePrintf("Scmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, scmd_sema_keep_cmd);
        }

        return 0;
    }

    scmd_sema_keep_cmd = cmd;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSyncS(1) != 0) {
        SignalSema(CD_SHARED(_sceCd_scmd_semid));
        return 0;
    }

    sceSifInitRpc(0);
    if (_scmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCd_cd_scmd, 0x80000593, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err S cmd\n");
                }

                w = 0x100000;
                while (w--) {
                }

                continue;
            }

            if (_sceCd_cd_scmd.serve != 0) {
                _scmd_bind = 0;
                break;
            }

            w = 0x100000;
            while (w--) {
            }
        }
    }

    return 1;
}

static int _it_bind = -1;

int sceCdInit(int mode)
{
    int* p;
    int ver;
    int r;
    int w;
    int type;
    int v1;
    int v2;

    static int c_cnt __attribute__((section(".data"))) = 0;

    if (sceCdSyncS(1) != 0) {
        return 0;
    }

    sceSifInitRpc(0);
    my_thid = GetThreadId();
    CD_SHARED(Init_seq) = 1;
    _sf_bind = -1;
    _ncmd_bind = -1;
    _scmd_bind = -1;
    _scmd_dr_bind = -1;
    _it_bind = -1;
    _icmd_bind = -1;
    CD_SHARED(_sceCd_ee_read_mode) = 0;
    c_cnt++;
    while (1) {
        r = sceSifBindRpc(&cdit, 0x80000592, 0);
        if (r < 0) {
            if (SCE_CD_debug > 0) {
                scePrintf("Libcdvd bind err %d CD_Init %d\n", r, c_cnt);
            }

            w = 0x100000;
            while (w--) {
            }

            continue;
        }

        if (cdit.serve != 0) {
            _i_mode = mode;
            _it_bind = 0;
            sceSifWriteBackDCache(&_i_mode, 4);
            p = _sceCd_scmdrdata;
            if (sceSifCallRpc(&cdit, 0, 0, &_i_mode, 4, p, 16, 0, 0) < 0) {
                CD_SHARED(Init_seq) = 0;
                return 0;
            }
            break;
        }

        w = 0x100000;
        while (w--) {
        }
    }

    v1 = *(int*)((spointer)(p + 1) | 0x20000000);
    v2 = *(int*)((spointer)(p + 2) | 0x20000000);
    type = *(int*)((spointer)(p + 3) | 0x20000000);
    ver = 1;
    if (type != 0xFF) {
        if (type == 0xFE) {
            SCE_CD_debug = 1;
        }
        else if (v1 / 256 < 2 || v2 / 256 < 2) {
            ver = 2;
        }
    }

    CD_SHARED(Init_seq) = 0;
    switch (mode) {
    case 5:
        if (SCE_CD_debug > 0) {
            scePrintf("Libcdvd Exit\n");
        }

        cdvd_exit();
        CD_SHARED(_sceCd_ncmd_semid) = -1;
        CD_SHARED(_sceCd_scmd_semid) = -1;
        CD_SHARED(cb_semid) = -1;
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        PowerOffCB();
        break;
    }

    return ver;
}

int sceCdDiskReady(int mode)
{
    int v;
    int w;

    if (SCE_CD_debug > 0) {
        scePrintf("DiskReady 0\n");
    }

    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(CD_SHARED(_sceCd_scmd_semid))) {
        return 6;
    }

    if (sceCdSyncS(1) != 0) {
        SignalSema(CD_SHARED(_sceCd_scmd_semid));
        return (mode != 8) ? 6 : -1;
    }

    sceSifInitRpc(0);
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, 0x8000059A, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdDiskReady\n");
                }

                w = 0x100000;
                while (w--) {
                }

                continue;
            }

            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }

            w = 0x100000;
            while (w--) {
            }
        }
    }

    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(CD_SHARED(_sceCd_scmd_semid));
        return (mode != 8) ? 6 : -1;
    }

    if (SCE_CD_debug > 0) {
        scePrintf("DiskReady ended\n");
    }

    v = *(int*)((spointer)_sceCd_scmdrdata | 0x20000000);
    SignalSema(CD_SHARED(_sceCd_scmd_semid));
    return v;
}

int sceCdMmode(int media)
{
    int* p;
    int* sd;
    int v;

    sd = _sceCd_scmdsdata;
    if (_sceCd_scmd_prechk(0x22) == 0) {
        return 0;
    }

    sd[0] = media;
    sceSifWriteBackDCache(sd, 4);
    p = _sceCd_scmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 0x22, 0, sd, 4, p, 4, 0, 0) < 0) {
        SignalSema(CD_SHARED(_sceCd_scmd_semid));
        return 0;
    }

    v = *(int*)((spointer)p | 0x20000000);
    SignalSema(CD_SHARED(_sceCd_scmd_semid));
    return v;
}

volatile int sceCdCbfunc_num __attribute__((section(".data"))) = 0;
volatile int sceCdCbfunc_number __attribute__((section(".data"))) = 0;

int _sceCd_ncmdrdata[24] __attribute__((aligned(64))) = { 0 };
unsigned char _sceCd_ncmdsdata[4096] __attribute__((aligned(64))) = { 0 };
unsigned char _sceCd_rd_intr_data[144] __attribute__((aligned(64))) = { 0 };
unsigned int _sceCd_Read_cur_pos[4] __attribute__((aligned(64))) = { 0 };
sceSifClientData _sceCd_cd_ncmd = { 0 };
int _sceCd_scmdrdata[264] __attribute__((aligned(64))) = { 0 };
int _sceCd_scmdsdata[258] __attribute__((aligned(64))) = { 0 };
sceSifClientData _sceCd_cd_scmd = { 0 };
