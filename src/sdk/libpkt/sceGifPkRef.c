#include "types.h"
#include "libgifpk.h"

void sceGifPkRef(sceGifPacket* pPacket, u_long128* pRef, unsigned int size, unsigned int opt1, unsigned int opt2, unsigned int flag)
{
    sceGifPkTerminate(pPacket);
    size |= 0x30000000;
    *pPacket->pCurrent++ = flag | size;

    // Strip segment bits, keep the scratchpad bit
    *pPacket->pCurrent++ = (upointer)pRef & 0x9FFFFFFF;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}
