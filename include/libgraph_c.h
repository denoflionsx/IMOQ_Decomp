#ifndef LIBGRAPH_C_H
#define LIBGRAPH_C_H

#include "eetypes.h"

// Register records for C SDK calls; unused bitfields remain opaque.
typedef struct {
    unsigned long registers[5];
} sceGsDispEnv; /* size 0x28 */

typedef struct {
    unsigned long registers[2];
} sceGifTag; /* size 0x10 */

typedef struct {
    unsigned long value;
} sceGsFrame;
typedef struct {
    unsigned long value;
} sceGsZbuf;
typedef struct {
    unsigned long value;
} sceGsPrmodecont;
typedef struct {
    unsigned long value;
} sceGsColclamp;
typedef struct {
    unsigned long value;
} sceGsDthe;
typedef struct {
    unsigned long value;
} sceGsTest;

typedef struct {
    /* 0x00 bit 0 */ unsigned long OFX : 16;
    /* 0x00 bit 16 */ unsigned long pad16 : 16;
    /* 0x00 bit 32 */ unsigned long OFY : 16;
    /* 0x00 bit 48 */ unsigned long pad48 : 16;
} sceGsXyoffset; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned long SCAX0 : 11;
    /* 0x00 bit 11 */ unsigned long pad11 : 5;
    /* 0x00 bit 16 */ unsigned long SCAX1 : 11;
    /* 0x00 bit 27 */ unsigned long pad27 : 5;
    /* 0x00 bit 32 */ unsigned long SCAY0 : 11;
    /* 0x00 bit 43 */ unsigned long pad43 : 5;
    /* 0x00 bit 48 */ unsigned long SCAY1 : 11;
    /* 0x00 bit 59 */ unsigned long pad59 : 5;
} sceGsScissor; /* size 0x8 */

typedef struct {
    /* 0x00 */ sceGsFrame frame1;
    /* 0x08 */ unsigned long frame1addr;
    /* 0x10 */ sceGsZbuf zbuf1;
    /* 0x18 */ long zbuf1addr;
    /* 0x20 */ sceGsXyoffset xyoffset1;
    /* 0x28 */ long xyoffset1addr;
    /* 0x30 */ sceGsScissor scissor1;
    /* 0x38 */ long scissor1addr;
    /* 0x40 */ sceGsPrmodecont prmodecont;
    /* 0x48 */ long prmodecontaddr;
    /* 0x50 */ sceGsColclamp colclamp;
    /* 0x58 */ long colclampaddr;
    /* 0x60 */ sceGsDthe dthe;
    /* 0x68 */ long dtheaddr;
    /* 0x70 */ sceGsTest test1;
    /* 0x78 */ long test1addr;
} sceGsDrawEnv1; /* size 0x80 */

typedef struct {
    unsigned long registers[12];
} sceGsClear; /* size 0x60 */

typedef struct {
    /* 0x000 */ sceGsDispEnv disp[2];
    /* 0x050 */ sceGifTag giftag0;
    /* 0x060 */ sceGsDrawEnv1 draw0;
    /* 0x0E0 */ sceGsClear clear0;
    /* 0x140 */ sceGifTag giftag1;
    /* 0x150 */ sceGsDrawEnv1 draw1;
    /* 0x1D0 */ sceGsClear clear1;
} sceGsDBuff; /* size 0x230 */

void sceGsPutDispEnv(sceGsDispEnv* env);
int sceGsPutDrawEnv(sceGifTag* env);
int sceGsSwapDBuff(sceGsDBuff* db, int id);
void sceGsSetHalfOffset(sceGsDrawEnv1* draw, short centerx, short centery, short halfoff);

#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u_long)(ofx) | ((u_long)(ofy) << 32))

#endif
