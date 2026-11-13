#line 2 "include/libgifpk.h"
#ifndef LIBGIFPK_H
#define LIBGIFPK_H

#include "eetypes.h"

typedef struct {
    unsigned int* pCurrent;
    u_long128* pBase;
    u_long128* pDmaTag;
    ulong* pGifTag;
} sceGifPacket; /* size 0x10 */

#ifdef __cplusplus
extern "C" {
#endif
void sceGifPkInit(sceGifPacket* pPacket, u_long128* pBase);
void sceGifPkReset(sceGifPacket* pPacket);
void sceGifPkCnt(sceGifPacket* pPacket, unsigned int opt1, unsigned int opt2, unsigned int flag);
void sceGifPkRef(sceGifPacket* pPacket, u_long128* pRef, unsigned int size, unsigned int opt1, unsigned int opt2, unsigned int flag);
void sceGifPkEnd(sceGifPacket* pPacket, unsigned int opt1, unsigned int opt2, unsigned int flag);
unsigned int* sceGifPkTerminate(sceGifPacket* pPacket);
void sceGifPkOpenGifTag(sceGifPacket* pPacket, u_long128 gifTag);
void sceGifPkCloseGifTag(sceGifPacket* pPacket);
void sceGifPkAddGsAD(sceGifPacket* pPacket, unsigned int addr, ulong data);
unsigned int* sceGifPkReserve(sceGifPacket* pPacket, unsigned int count);
#ifdef __cplusplus
}
#endif

#endif
