#include "libgifpk.h"

unsigned int* sceGifPkReserve(sceGifPacket* pPacket, unsigned int count)
{
    unsigned int* pCurrent = pPacket->pCurrent;

    pPacket->pCurrent += count;
    return pCurrent;
}
