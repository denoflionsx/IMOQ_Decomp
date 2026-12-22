#include "eeregs.h"
#include "libgraph_c.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "eekernel.h"

#define READ_VPU_STATUS(value) __asm__ volatile("cfc2 %0,$29" : "=r"(value))

#define DUMP_PATH_STATUS() \
    scePrintf("\t<D1_CHCR=%08x:", *D1_CHCR); \
    scePrintf("D1_TADR=%08x:", *D1_TADR); \
    scePrintf("D1_MADR=%08x:", *D1_MADR); \
    scePrintf("D1_QWC=%08x>\r\n", *D1_QWC); \
    scePrintf("\t<D2_CHCR=%08x:", *D2_CHCR); \
    scePrintf("D2_TADR=%08x:", *D2_TADR); \
    scePrintf("D2_MADR=%08x:", *D2_MADR); \
    scePrintf("D2_QWC=%08x>\r\n", *D2_QWC); \
    scePrintf("\t<VIF1_STAT=%08x:", *VIF1_STAT); \
    scePrintf("GIF_STAT=%08x>\r\n", *GIF_STAT); \
    return -1
#else
#include "stdio.h"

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
#endif

int sceGsSyncPath(int mode, unsigned short timeout)
{
    // Retail ignores timeout; one budget for all five stages
    unsigned int count = 0;
    int result;
    int status;

    if (mode == 0) {
        while (*D1_CHCR & 0x100) {
            if (count++ > 0x1000000) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                scePrintf("sceGsSyncPath: DMA Ch.1 does not terminate\r\n");
#else
                printf("sceGsSyncPath: DMA Ch.1 does not terminate\r\n");
#endif
                DUMP_PATH_STATUS();
            }
        }

        while (*D2_CHCR & 0x100) {
            if (count++ > 0x1000000) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                scePrintf("sceGsSyncPath: DMA Ch.2 does not terminate\r\n");
#else
                printf("sceGsSyncPath: DMA Ch.2 does not terminate\r\n");
#endif
                DUMP_PATH_STATUS();
            }
        }

        while (*VIF1_STAT & 0x1F000003) {
            if (count++ > 0x1000000) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                scePrintf("sceGsSyncPath: VIF1 does not terminate\r\n");
#else
                printf("sceGsSyncPath: VIF1 does not terminate\r\n");
#endif
                DUMP_PATH_STATUS();
            }
        }

        READ_VPU_STATUS(status);
        while (status & 0x100) {
            if (count++ > 0x1000000) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                scePrintf("sceGsSyncPath: VU1 does not terminate\r\n");
#else
                printf("sceGsSyncPath: VU1 does not terminate\r\n");
#endif
                DUMP_PATH_STATUS();
            }

            READ_VPU_STATUS(status);
        }

        while (*GIF_STAT & 0xC00) {
            if (count++ > 0x1000000) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                scePrintf("sceGsSyncPath: GIF does not terminate\r\n");
#else
                printf("sceGsSyncPath: GIF does not terminate\r\n");
#endif
                DUMP_PATH_STATUS();
            }
        }

        return 0;
    }

    // Busy bits: VIF1 DMA, GIF DMA, VIF1, VU1, GIF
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
