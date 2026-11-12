#include "libgifpk.h"

void sceGifPkRef(sceGifPacket* pPacket, u_long128* pRef, unsigned int size, unsigned int opt1, unsigned int opt2, unsigned int flag)
{
    sceGifPkTerminate(pPacket);
    size |= 0x30000000;
    *pPacket->pCurrent++ = flag | size;
    // Preserve the scratchpad bit while stripping the CPU segment bits.
    *pPacket->pCurrent++ = (unsigned int)pRef & 0x9FFFFFFF;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}
