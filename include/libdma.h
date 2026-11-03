// DMA tag from the PS2 SDK's libdma.h (only what the game's code uses so far).
#ifndef LIBDMA_H
#define LIBDMA_H

typedef struct _sceDmaTag {  // size 0x10
    /* 0x00 */ unsigned short qwc;
    /* 0x02 */ unsigned char mark;
    /* 0x03 */ unsigned char id;
    /* 0x04 */ struct _sceDmaTag* next;
    /* 0x08 */ unsigned int p[2];
} __attribute__((aligned(16))) sceDmaTag;  // the SDK's DMA tags are quadword aligned

#endif
