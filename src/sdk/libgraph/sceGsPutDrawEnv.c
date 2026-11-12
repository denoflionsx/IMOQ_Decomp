#include "libgraph_c.h"
#include "stdio.h"

#define D2_CHCR ((volatile unsigned int*)0x1000A000)
#define D2_MADR ((volatile unsigned int*)0x1000A010)
#define D2_QWC ((volatile unsigned int*)0x1000A020)

int sceGsPutDrawEnv(sceGifTag* env)
{
    unsigned int count = 0;

    while (*D2_CHCR & 0x100) {
        if (count++ > 0x01000000) {
            printf("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }

    *D2_QWC = (int)env->NLOOP + 1;
    if (((unsigned int)env & 0x70000000) == 0x70000000) {
        *D2_MADR = ((unsigned int)env & 0x0FFFFFFF) | 0x80000000;
    }
    else {
        *D2_MADR = (unsigned int)env & 0x0FFFFFFF;
    }

    *D2_CHCR = 0x101;
    return 0;
}
