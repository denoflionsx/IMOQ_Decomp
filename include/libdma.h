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

typedef struct {  // only the base the game passes around
    volatile unsigned int chcr;
} sceDmaChan;

#ifdef __cplusplus
extern "C" {
#endif
sceDmaChan* sceDmaGetChan(int id);
void sceDmaSend(sceDmaChan* d, void* tag);
int sceDmaReset(int mode);
#ifdef __cplusplus
}
#endif

#endif
