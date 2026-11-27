#include "types.h"
#include "libgifpk.h"

u_long128* sceGifPkTerminate(sceGifPacket* pPacket)
{
    unsigned int* pCurrent = pPacket->pCurrent;
    u_long128* pDmaTag = pPacket->pDmaTag;

    while ((upointer)pCurrent & 0xC) {
        *pCurrent++ = 0;
    }

    if (pDmaTag) {
        int qwc = (u_long128*)pCurrent - pDmaTag - 1;

        *(unsigned int*)pDmaTag += qwc;
    }

    pPacket->pCurrent = pCurrent;
    pPacket->pDmaTag = 0;
    return (u_long128*)pCurrent;
}
