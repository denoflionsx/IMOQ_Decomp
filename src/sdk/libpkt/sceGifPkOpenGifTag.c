#include "types.h"
#include "libgifpk.h"

void sceGifPkOpenGifTag(sceGifPacket* pPacket, u_long128 gifTag)
{
    unsigned int* pCurrent = pPacket->pCurrent;

    pPacket->pCurrent = pCurrent + 4;
    pPacket->pGifTag = (ulong*)pCurrent;
    *(u_long128*)pCurrent = gifTag;
}
