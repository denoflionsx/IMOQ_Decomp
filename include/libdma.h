#ifndef LIBDMA_H
#define LIBDMA_H

typedef struct _sceDmaTag {
    /* 0x00 */ unsigned short qwc;
    /* 0x02 */ unsigned char mark;
    /* 0x03 */ unsigned char id;
    /* 0x04 */ struct _sceDmaTag* next;
    /* 0x08 */ unsigned int p[2];
} __attribute__((aligned(16))) sceDmaTag; /* size 0x10 */ // the SDK's DMA tags are quadword aligned

// The SDK declares this in eeregs.h.
typedef struct {
    unsigned DIR : 1;
    unsigned p0 : 1;
    unsigned MOD : 2;
    unsigned ASP : 2;
    unsigned TTE : 1;
    unsigned TIE : 1;
    unsigned STR : 1;
    unsigned p1 : 7;
    unsigned TAG : 16;
} tD_CHCR; /* size 0x4 */

typedef struct {
    /* 0x00 */ tD_CHCR chcr;
    /* 0x04 */ unsigned int p0[3];
    /* 0x10 */ void* madr;
    /* 0x14 */ unsigned int p1[3];
    /* 0x20 */ unsigned int qwc;
    /* 0x24 */ unsigned int p2[3];
    /* 0x30 */ struct _sceDmaTag* tadr;
    /* 0x34 */ unsigned int p3[3];
    /* 0x40 */ void* as0;
    /* 0x44 */ unsigned int p4[3];
    /* 0x50 */ void* as1;
    /* 0x54 */ unsigned int p5[3];
    /* 0x60 */ unsigned int p6[4];
    /* 0x70 */ unsigned int p7[4];
    /* 0x80 */ void* sadr;
    /* 0x84 */ unsigned int p8[3];
} sceDmaChan; /* size 0x90 */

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
