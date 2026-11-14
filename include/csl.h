#line 2 "include/csl.h"
#ifndef CSL_H
#define CSL_H

typedef struct {
    /* 0x00 */ int sema;
    /* 0x04 */ void* buff;
} sceCslBuffCtx; /* size 0x8 */

typedef struct {
    /* 0x00 */ int buffNum;
    /* 0x04 */ sceCslBuffCtx* buffCtx;
} sceCslBuffGrp; /* size 0x8 */

typedef struct {
    /* 0x00 */ int buffGrpNum;
    /* 0x04 */ sceCslBuffGrp* buffGrp;
    /* 0x08 */ void* conf;
    /* 0x0C */ void* callBack;
    /* 0x10 */ char** extmod;
} sceCslCtx; /* size 0x14 */

#endif
