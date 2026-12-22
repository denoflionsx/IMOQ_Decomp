#include "sif.h"
#include "eekernel.h"
#include "sifrpc.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "libsdr.h"
#else
#include "stdio.h"
#endif
#include "ee_stdarg.h"
#include "types.h"

// EE argument slots are 8 bytes
#define va_arg(ap, type) (*(type*)(((ap) += ((sizeof(type) + 7) & ~7)) - ((sizeof(type) + 7) & ~7)))

// Unused padding to sbuff's 64-byte alignment; size is a guess
static unsigned char stack[0x130];
static upointer sbuff[16] __attribute__((aligned(64)));
static sceSifClientData sceSd_gCd;

#if defined(VERSION_KR) || defined(VERSION_PAL)
static char __ps2_libinfo__[16] = "PsIIlibsdr  2530";
#else
static char __ps2_libinfo__[16] = "PsIIlibsdr  2400";
#endif
static sceSifEndFunc sceSd_gEnd_func = 0;

extern unsigned int _sce_sdr_transIntr0Hdr;
extern unsigned int _sce_sdr_transIntr1Hdr;
extern unsigned int _sce_sdr_spu2IntrHdr;
extern unsigned int _sce_sdr_transIntr0Arg;
extern unsigned int _sce_sdr_transIntr1Arg;
extern unsigned int _sce_sdr_spu2IntrArg;

int sceSdRemoteInit(void)
{
    int delay;

    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&sceSd_gCd, 0x80000701, 0) < 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            scePrintf("sceSdRemoteInit() RPC bind error!\n");
#else
            printf("sceSdRemoteInit() RPC bind error!\n");
#endif
            return -1;
        }

        // Give the IOP time to bind
        for (delay = 10000; delay != -1; delay--) {
        }

        if (sceSd_gCd.serve) {
            break;
        }
    }

    FlushCache(0);
    return 0;
}

int sceSdTransToIOP(void* buff, unsigned int sendAddr, unsigned int size, unsigned int isBlock)
{
    static sceSifDmaData transData;
    unsigned int id;

    if (!isBlock) {
        return -1;
    }

    transData.data = (upointer)buff;
    transData.addr = sendAddr;
    transData.size = size;
    transData.mode = 0;
    id = sceSifSetDma(&transData, 1);
    if (!id) {
        return -1;
    }

    if (isBlock == 1) {
        while (sceSifDmaStat(id) >= 0) {
        }
    }

    return 0;
}

sceSifEndFunc sceSdCallBack(sceSifEndFunc end_func)
{
    sceSifEndFunc old = sceSd_gEnd_func;

    sceSd_gEnd_func = end_func;
    return old;
}

int sceSdRemote(int arg, ...)
{
    va_list args;
    unsigned int* out;
    int i;
    unsigned int func;
    unsigned int mode;
    sceSifEndFunc callback = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    unsigned int old;
#else
    int result;
#endif

    // FAKEMATCH
    int pad[4];
#if defined(VERSION_KR) || defined(VERSION_PAL)
    unsigned int result;
#endif

    va_start(args, arg);
    sbuff[0] = (upointer)sbuff;
    func = va_arg(args, unsigned int);
    out = &sbuff[1];
    for (i = 0; i < 6; i++) {
        *out++ = va_arg(args, unsigned int);
    }

    va_end(args);
    mode = 0;
    if (arg == 0) {
        mode = 1;
        callback = sceSd_gEnd_func;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    old = 0;
    if (func == rSdSetTransIntrHandler) {
        if (sbuff[1] == 0) {
            old = _sce_sdr_transIntr0Hdr;
            _sce_sdr_transIntr0Hdr = sbuff[2];
            _sce_sdr_transIntr0Arg = sbuff[3];
        }
        else {
            old = _sce_sdr_transIntr1Hdr;
            _sce_sdr_transIntr1Hdr = sbuff[2];
            _sce_sdr_transIntr1Arg = sbuff[3];
        }
    }
    else if (func == rSdSetSpu2IntrHandler) {
        old = _sce_sdr_spu2IntrHdr;
        _sce_sdr_spu2IntrHdr = sbuff[1];
        _sce_sdr_spu2IntrArg = sbuff[2];
    }

    result = 0;
    if (func == rSdSetEffectAttr || func == rSdSetEffectMode || func == rSdSetEffectModeParams) {
        sceSifCallRpc(&sceSd_gCd, func | sbuff[1], mode, (void*)sbuff[2], 64, sbuff, 64, callback, (void*)sbuff[0]);
        result = sbuff[0];
    }
    else if (func == rSdGetEffectAttr) {
        sceSifCallRpc(&sceSd_gCd, rSdGetEffectAttr | sbuff[1], mode, sbuff, 64, (void*)sbuff[2], 64, callback, (void*)sbuff[2]);
    }
    else if (func == rSdProcBatch2 || func == rSdProcBatchEx2) {
        sceSdBatch* batch = (sceSdBatch*)sbuff[1];
        void* returns;
        int size;

        // The first entry carries the arguments of the whole batch
        batch->entry = sbuff[2];
        if (func == rSdProcBatchEx2) {
            batch->value = sbuff[5];
        }

        returns = (void*)sbuff[3];
        size = sbuff[4];
        if (returns == 0) {
            returns = &result;
            size = sizeof(result);
        }

        sceSifCallRpc(&sceSd_gCd, func, mode, (void*)sbuff[1], (sbuff[2] + 1) * sizeof(sceSdBatch), returns, size, callback, sbuff);
        if (sbuff[3] != 0) {
            result = *(unsigned int*)sbuff[3];
        }
    }
    else if (func >= rSdUserCommand0 && func <= rSdUserCommandF) {
        sceSifCallRpc(&sceSd_gCd, func, mode, (void*)sbuff[1], sbuff[2], sbuff, 16, callback, sbuff);
        result = sbuff[0];
    }
#else
    if (func == 0x8160) {
        if (sbuff[1] == 0) {
            _sce_sdr_transIntr0Hdr = sbuff[2];
            _sce_sdr_transIntr0Arg = sbuff[3];
        }
        else {
            _sce_sdr_transIntr1Hdr = sbuff[2];
            _sce_sdr_transIntr1Arg = sbuff[3];
        }
    }
    else if (func == 0x8170) {
        _sce_sdr_spu2IntrHdr = sbuff[1];
        _sce_sdr_spu2IntrArg = sbuff[2];
    }

    if (func == 0x8130) {
        sceSifCallRpc(&sceSd_gCd, 0x8130 | sbuff[1], mode, (void*)sbuff[2], 64, 0, 0, callback, (void*)sbuff[0]);
        result = sbuff[0];
    }
    else if (func == 0x8140) {
        sceSifCallRpc(&sceSd_gCd, 0x8140 | sbuff[1], mode, sbuff, 64, (void*)sbuff[2], 64, callback, (void*)sbuff[2]);
    }
    else if (func >= 0x9000 && func <= 0x90F0) {
        sceSifCallRpc(&sceSd_gCd, func, mode, (void*)sbuff[1], sbuff[2], sbuff, 16, callback, sbuff);
        result = sbuff[0];
    }
#endif
    else {
        sceSifCallRpc(&sceSd_gCd, func, mode, sbuff, 64, sbuff, 16, callback, sbuff);
        result = sbuff[0];
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (func == rSdSetTransIntrHandler || func == rSdSetSpu2IntrHandler) {
        result = old;
    }
#else
    // Unset on the 0x8140 path
#endif
    return result;
}
