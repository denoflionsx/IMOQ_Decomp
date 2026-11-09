#include "libgraph_c.h"
#include "stdio.h"

#define D1_CHCR ((volatile unsigned int*)0x10009000)
#define D1_MADR ((volatile unsigned int*)0x10009010)
#define D1_QWC ((volatile unsigned int*)0x10009020)
#define D1_TADR ((volatile unsigned int*)0x10009030)
#define D2_CHCR ((volatile unsigned int*)0x1000A000)
#define D2_MADR ((volatile unsigned int*)0x1000A010)
#define D2_QWC ((volatile unsigned int*)0x1000A020)
#define D2_TADR ((volatile unsigned int*)0x1000A030)
#define VIF1_STAT ((volatile unsigned int*)0x10003C00)
#define GIF_STAT ((volatile unsigned int*)0x10003020)
#define READ_VPU_STATUS(value) __asm__ volatile("cfc2 %0,$29" : "=r"(value))

#define DUMP_PATH_STATUS() \
    printf("\t<D1_CHCR=%08x:", *D1_CHCR); \
    printf("D1_TADR=%08x:", *D1_TADR); \
    printf("D1_MADR=%08x:", *D1_MADR); \
    printf("D1_QWC=%08x>\r\n", *D1_QWC); \
    printf("\t<D2_CHCR=%08x:", *D2_CHCR); \
    printf("D2_TADR=%08x:", *D2_TADR); \
    printf("D2_MADR=%08x:", *D2_MADR); \
    printf("D2_QWC=%08x>\r\n", *D2_QWC); \
    printf("\t<VIF1_STAT=%08x:", *VIF1_STAT); \
    printf("GIF_STAT=%08x>\r\n", *GIF_STAT); \
    return -1

int sceGsSyncPath(int mode, unsigned short timeout)
{
    // Retail ignores timeout and shares one polling budget across all five stages.
    unsigned int count = 0;
    int result;
    int status;

    if (mode == 0) {
        while (*D1_CHCR & 0x100) {
            if (count++ > 0x1000000) {
                printf("sceGsSyncPath: DMA Ch.1 does not terminate\r\n");
                DUMP_PATH_STATUS();
            }
        }
        while (*D2_CHCR & 0x100) {
            if (count++ > 0x1000000) {
                printf("sceGsSyncPath: DMA Ch.2 does not terminate\r\n");
                DUMP_PATH_STATUS();
            }
        }
        while (*VIF1_STAT & 0x1F000003) {
            if (count++ > 0x1000000) {
                printf("sceGsSyncPath: VIF1 does not terminate\r\n");
                DUMP_PATH_STATUS();
            }
        }
        READ_VPU_STATUS(status);
        while (status & 0x100) {
            if (count++ > 0x1000000) {
                printf("sceGsSyncPath: VU1 does not terminate\r\n");
                DUMP_PATH_STATUS();
            }
            READ_VPU_STATUS(status);
        }
        while (*GIF_STAT & 0xC00) {
            if (count++ > 0x1000000) {
                printf("sceGsSyncPath: GIF does not terminate\r\n");
                DUMP_PATH_STATUS();
            }
        }
        return 0;
    }
    // Busy bits: VIF1 DMA, GIF DMA, VIF1, VU1, GIF.
    result = 0;
    if (*D1_CHCR & 0x100) {
        result |= 1;
    }
    if (*D2_CHCR & 0x100) {
        result |= 2;
    }
    if (*VIF1_STAT & 0x1F000003) {
        result |= 4;
    }
    READ_VPU_STATUS(status);
    if (status & 0x100) {
        result |= 8;
    }
    if (*GIF_STAT & 0xC00) {
        result |= 0x10;
    }
    return result;
}
