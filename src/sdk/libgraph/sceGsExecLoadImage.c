#include "eeregs.h"
#include "libgraph_c.h"
#include "eekernel.h"

int sceGsExecLoadImage(sceGsLoadImage* lp, u_long128* srcaddr)
{
    // One timeout budget for both DMA waits
    unsigned int count = 0;

    while (*D2_CHCR & 0x100) {
        if (count++ > 0x01000000) {
            scePrintf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }

    *D2_QWC = 6;
    if (((upointer)lp & 0x70000000) == 0x70000000) {
        *D2_MADR = ((upointer)lp & 0x0FFFFFFF) | 0x80000000;
    }
    else {
        *D2_MADR = (upointer)lp & 0x0FFFFFFF;
    }

    *D2_CHCR = 0x101;
    while (*D2_CHCR & 0x100) {
        if (count++ > 0x01000000) {
            scePrintf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }

    *D2_QWC = (int)lp->giftag1.NLOOP;
    if (((upointer)srcaddr & 0x70000000) == 0x70000000) {
        *D2_MADR = ((upointer)srcaddr & 0x0FFFFFFF) | 0x80000000;
    }
    else {
        *D2_MADR = (upointer)srcaddr & 0x0FFFFFFF;
    }

    *D2_CHCR = 0x101;
    return 0;
}
