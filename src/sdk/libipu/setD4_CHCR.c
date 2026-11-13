#include "eekernel.h"
#include "eetypes.h"

#define D_ENABLE_R ((volatile unsigned int*)0x1000F520)
#define D_ENABLE_W ((volatile unsigned int*)0x1000F590)
#define D4_CHCR ((volatile unsigned int*)0x1000B400)
#define IPU_CMD ((volatile unsigned int*)0x10002000)
#define IPU_CTRL ((volatile unsigned int*)0x10002010)
#define IPU_FIFO ((volatile u_long128*)0x10007010)

typedef union {
    unsigned int words[4];
    u_long128 value;
} IpuQuadword;

static char __ps2_libinfo__[16] = "PsIIlibipu  2400";

volatile IpuQuadword iqval[5] = {
    { { 0x13101008, 0x16161310, 0x16161616, 0x1B1A181A } },
    { { 0x1A1A1B1B, 0x1B1B1A1A, 0x1D1D1D1B, 0x1D222222 } },
    { { 0x1B1B1D1D, 0x20201D1D, 0x26252222, 0x22232325 } },
    { { 0x28262623, 0x30302828, 0x38382E2E, 0x5345453A } },
    { { 0x10101010, 0x10101010, 0x10101010, 0x10101010 } },
};

volatile IpuQuadword vqval[2] = {
    { { 0x04210000, 0x03E00842, 0x14A51084, 0x1CE718C6 } },
    { { 0x2529001F, 0x7C00294A, 0x35AD318C, 0x39CE7FFF } },
};

static void setD4_CHCR(unsigned int value)
{
    DIntr();
    *D_ENABLE_W = *D_ENABLE_R | 0x10000;
    *D4_CHCR = value;
    *D_ENABLE_W = *D_ENABLE_R & ~0x10000;
    EIntr();
}

void sceIpuInit(void)
{
    setD4_CHCR(1);
    *IPU_CTRL = 0x40000000;
    while ((int)*IPU_CTRL < 0) {
    }

    *IPU_CMD = 0;
    while ((int)*IPU_CTRL < 0) {
    }

    *IPU_FIFO = iqval[0].value;
    *IPU_FIFO = iqval[1].value;
    *IPU_FIFO = iqval[2].value;
    *IPU_FIFO = iqval[3].value;

    // Flat non-intra matrix: same quadword four times
    *IPU_FIFO = iqval[4].value;
    *IPU_FIFO = iqval[4].value;
    *IPU_FIFO = iqval[4].value;
    *IPU_FIFO = iqval[4].value;
    *IPU_CMD = 0x50000000;
    while ((int)*IPU_CTRL < 0) {
    }

    *IPU_CMD = 0x58000000;
    while ((int)*IPU_CTRL < 0) {
    }

    *IPU_FIFO = vqval[0].value;
    *IPU_FIFO = vqval[1].value;
    *IPU_CMD = 0x60000000;
    while ((int)*IPU_CTRL < 0) {
    }

    *IPU_CMD = 0x90000000;
    while ((int)*IPU_CTRL < 0) {
    }

    *IPU_CTRL = 0x40000000;
    while ((int)*IPU_CTRL < 0) {
    }

    *IPU_CMD = 0;
    while ((int)*IPU_CTRL < 0) {
    }
}
