#ifndef LIBGRAPH_C_H
#define LIBGRAPH_C_H

#include "eetypes.h"

// Opaque register records for C SDK calls; libgraph.h names their bitfields.
typedef struct {
    unsigned long registers[5];
} sceGsDispEnv; /* size 0x28 */

typedef struct {
    unsigned long registers[2];
} sceGifTag; /* size 0x10 */

typedef struct {
    unsigned long registers[16];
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

#endif
