#include "libgifpk.h"

void sceGifPkCnt(sceGifPacket* pPacket, unsigned int opt1, unsigned int opt2, unsigned int flag)
{
    pPacket->pDmaTag = (u_long128*)sceGifPkTerminate(pPacket);
    *pPacket->pCurrent++ = flag | 0x10000000;
    *pPacket->pCurrent++ = 0;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}
