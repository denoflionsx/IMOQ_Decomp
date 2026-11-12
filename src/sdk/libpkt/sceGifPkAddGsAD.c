#include "libgifpk.h"

void sceGifPkAddGsAD(sceGifPacket* pPacket, unsigned int addr, unsigned long data)
{
    unsigned long* pCurrent = (unsigned long*)pPacket->pCurrent;

    *pCurrent++ = data;
    *pCurrent++ = addr;
    pPacket->pCurrent = (unsigned int*)pCurrent;
}
