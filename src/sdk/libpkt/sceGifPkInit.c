#include "libgifpk.h"

void sceGifPkInit(sceGifPacket* pPacket, u_long128* pBase)
{
    pPacket->pDmaTag = 0;
    pPacket->pBase = pBase;
    pPacket->pCurrent = (unsigned int*)pBase;
}
