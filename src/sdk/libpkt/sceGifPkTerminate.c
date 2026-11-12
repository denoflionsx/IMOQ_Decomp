#include "libgifpk.h"

unsigned int* sceGifPkTerminate(sceGifPacket* pPacket)
{
    unsigned int* pCurrent = pPacket->pCurrent;
    u_long128* pDmaTag = pPacket->pDmaTag;

    while ((unsigned int)pCurrent & 0xC) {
        *pCurrent++ = 0;
    }

    if (pDmaTag) {
        int qwc = (u_long128*)pCurrent - pDmaTag - 1;

        *(unsigned int*)pDmaTag += qwc;
    }

    pPacket->pCurrent = pCurrent;
    pPacket->pDmaTag = 0;
    return pCurrent;
}
