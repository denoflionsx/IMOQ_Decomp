#include "libgifpk.h"

void sceGifPkCloseGifTag(sceGifPacket* pPacket)
{
    unsigned long* tag = pPacket->pGifTag;
    unsigned int* current = pPacket->pCurrent;
    unsigned long value = *tag;
    unsigned int count = (unsigned long*)current - tag - 2;
    unsigned long format = (value >> 58) & 3;
    unsigned int registers;
    unsigned int* aligned;

    if (format != 1) {
        count >>= 1;
    }

    if (format != 2) {
        registers = value >> 60;
        if (!registers) {
            registers = 16;
        }

        count = (count + registers - 1) / registers;
    }

    pPacket->pGifTag = 0;
    *tag = value + count;
    aligned = current;
    while ((unsigned int)aligned & 0xC) {
        *aligned++ = 0;
    }

    pPacket->pCurrent = aligned;
}
