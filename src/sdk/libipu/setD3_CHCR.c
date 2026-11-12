#include "libipu.h"
#include "eekernel.h"

#define D_ENABLE_R ((volatile unsigned int*)0x1000F520)
#define D_ENABLE_W ((volatile unsigned int*)0x1000F590)
#define D3_CHCR ((volatile unsigned int*)0x1000B000)
#define D3_MADR ((volatile unsigned int*)0x1000B010)
#define D3_QWC ((volatile unsigned int*)0x1000B020)
#define D4_CHCR ((volatile unsigned int*)0x1000B400)
#define D4_MADR ((volatile unsigned int*)0x1000B410)
#define D4_QWC ((volatile unsigned int*)0x1000B420)
#define D4_TADR ((volatile unsigned int*)0x1000B430)
#define IPU_CMD ((volatile unsigned int*)0x10002000)
#define IPU_CTRL ((volatile unsigned int*)0x10002010)
#define IPU_BP ((volatile unsigned int*)0x10002020)

void setD3_CHCR(unsigned int value)
{
    DIntr();
    *D_ENABLE_W = *D_ENABLE_R | 0x10000;
    *D3_CHCR = value;
    *D_ENABLE_W = *D_ENABLE_R & ~0x10000;
    EIntr();
}

void setD4_CHCR(unsigned int value)
{
    DIntr();
    *D_ENABLE_W = *D_ENABLE_R | 0x10000;
    *D4_CHCR = value;
    *D_ENABLE_W = *D_ENABLE_R & ~0x10000;
    EIntr();
}

void sceIpuStopDMA(sceIpuDmaEnv* env)
{
    setD4_CHCR(1);
    env->d4madr = *D4_MADR;
    env->d4tadr = *D4_TADR;
    env->d4qwc = *D4_QWC;
    env->d4chcr = *D4_CHCR;
    while (*IPU_CTRL & 0xF0) {
    }
    setD3_CHCR(0);
    env->d3madr = *D3_MADR;
    env->d3qwc = *D3_QWC;
    env->d3chcr = *D3_CHCR;
    env->ipubp = *IPU_BP;
    env->ipuctrl = *IPU_CTRL;
}

void sceIpuRestartDMA(sceIpuDmaEnv* env)
{
    unsigned int bp = env->ipubp;
    int bitOffset = bp & 0x7F;
    int buffered = ((bp >> 16) & 3) + ((bp >> 8) & 15);
    // Rewind the input transfer by the quadwords still buffered inside the IPU.
    int madr = env->d4madr - buffered * 16;
    int qwc = env->d4qwc + buffered;

    if (env->d3madr && env->d3qwc) {
        *D3_MADR = env->d3madr;
        *D3_QWC = env->d3qwc;
        setD3_CHCR(env->d3chcr | 0x100);
    }
    while ((int)*IPU_CTRL < 0) {
    }
    *IPU_CMD = bitOffset;
    while ((int)*IPU_CTRL < 0) {
    }
    if (madr) {
        if (qwc) {
            *D4_MADR = madr;
            *D4_TADR = env->d4tadr;
            *D4_QWC = qwc;
            setD4_CHCR(env->d4chcr | 0x100);
        }
    }
}

int sceIpuSync(int mode, int timeout)
{
    unsigned int result = 0;

    switch (mode) {
    case 0:
        while ((int)*IPU_CTRL < 0) {
        }
        result = 0;
        break;
    case 1:
        result = *IPU_CTRL >> 31;
        break;
    }
    return result;
}
