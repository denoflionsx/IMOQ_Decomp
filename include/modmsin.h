#line 2 "include/modmsin.h"
#ifndef MODMSIN_H
#define MODMSIN_H

#include "csl.h"

typedef struct {
    unsigned char d[7];
} sceMSInHsMsg; /* size 0x7 */

#ifdef __cplusplus
extern "C" {
#endif
int sceMSIn_Init(sceCslCtx* ctx);
int sceMSIn_PutMsg(sceCslCtx* ctx, unsigned int port, unsigned int msg);
int sceMSIn_PutHsMsg(sceCslCtx* ctx, unsigned int port, sceMSInHsMsg* msg);
#ifdef __cplusplus
}
#endif

#endif
