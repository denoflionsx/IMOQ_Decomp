/* IPU DMA environment from the PS2 SDK's libipu.h (only what the game uses). */
#ifndef LIBIPU_H
#define LIBIPU_H

typedef struct {  /* size 0x24 */
    unsigned int d4madr;
    unsigned int d4tadr;
    unsigned int d4qwc;
    unsigned int d4chcr;
    unsigned int d3madr;
    unsigned int d3qwc;
    unsigned int d3chcr;
    unsigned int ipubp;
    unsigned int ipuctrl;
} sceIpuDmaEnv;

#endif
