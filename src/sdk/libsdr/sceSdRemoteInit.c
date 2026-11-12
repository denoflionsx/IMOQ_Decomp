#include "eekernel.h"
#include "sifrpc.h"
#include "stdio.h"
#include "ee_stdarg.h"

// This RPC reads integer words from eight-byte EE argument slots.
#define va_arg(ap, type) (*(type*)(((ap) += ((sizeof(type) + 7) & ~7)) - ((sizeof(type) + 7) & ~7)))

extern sceSifClientData sceSd_gCd;
extern sceSifDmaData transData __asm__("transData.6");
extern unsigned int sbuff[16];
extern sceSifEndFunc sceSd_gEnd_func;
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
            printf("sceSdRemoteInit() RPC bind error!\n");
            return -1;
        }
        // Leave time for the IOP server to publish its binding.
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
    unsigned int id;

    if (!isBlock) {
        return -1;
    }
    transData.data = (unsigned int)buff;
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
    int result;
    // FAKEMATCH: reserves the retail 16-byte local frame slot.
    int pad[4];

    va_start(args, arg);
    sbuff[0] = (unsigned int)sbuff;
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
    else {
        sceSifCallRpc(&sceSd_gCd, func, mode, sbuff, 64, sbuff, 16, callback, sbuff);
        result = sbuff[0];
    }
    // The 0x8140 receive path leaves the synchronous return value unspecified.
    return result;
}
