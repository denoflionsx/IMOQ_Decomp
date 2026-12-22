#include "eeregs.h"
#include "libgraph_c.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "eekernel.h"
#else
#include "stdio.h"
#endif

int sceGsPutDrawEnv(sceGifTag* env)
{
    unsigned int count = 0;

    while (*D2_CHCR & 0x100) {
        if (count++ > 0x01000000) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            scePrintf("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
#else
            printf("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
#endif
            return -1;
        }
    }

    *D2_QWC = (int)env->NLOOP + 1;
    if (((upointer)env & 0x70000000) == 0x70000000) {
        *D2_MADR = ((upointer)env & 0x0FFFFFFF) | 0x80000000;
    }
    else {
        *D2_MADR = (upointer)env & 0x0FFFFFFF;
    }

    *D2_CHCR = 0x101;
    return 0;
}
