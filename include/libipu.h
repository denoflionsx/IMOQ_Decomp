#line 2 "include/libipu.h"
#ifndef LIBIPU_H
#define LIBIPU_H

#include "types.h"

typedef struct {
    upointer d4madr;
    unsigned int d4tadr;
    unsigned int d4qwc;
    unsigned int d4chcr;
    unsigned int d3madr;
    unsigned int d3qwc;
    unsigned int d3chcr;
    unsigned int ipubp;
    unsigned int ipuctrl;
} sceIpuDmaEnv; /* size 0x24 */

#endif
