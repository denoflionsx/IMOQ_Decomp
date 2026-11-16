#include "types.h"
#include "libgifpk.h"

void sceGifPkAddGsAD(sceGifPacket* pPacket, unsigned int addr, ulong data)
{
    ulong* pCurrent = (ulong*)pPacket->pCurrent;

    *pCurrent++ = data;
    *pCurrent++ = addr;
    pPacket->pCurrent = (unsigned int*)pCurrent;
}
