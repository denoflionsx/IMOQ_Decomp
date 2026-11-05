/* GIF packet building from the PS2 SDK's libvifpk.h (only what the game uses). */
#ifndef LIBGIFPK_H
#define LIBGIFPK_H

#include "eetypes.h"

typedef struct {  /* size 0x10 */
    unsigned int* pCurrent;
    u_long128* pBase;
    u_long128* pDmaTag;
    unsigned long* pGifTag;
} sceGifPacket;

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
void sceGifPkAddGsAD(sceGifPacket* pPacket, unsigned int addr, unsigned long data);
unsigned int* sceGifPkReserve(sceGifPacket* pPacket, unsigned int count);
#ifdef __cplusplus
}
#endif

#endif
