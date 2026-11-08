#include "libgifpk.h"

void sceGifPkReset(sceGifPacket* pPacket)
{
    pPacket->pDmaTag = 0;
    pPacket->pCurrent = (unsigned int*)pPacket->pBase;
}
