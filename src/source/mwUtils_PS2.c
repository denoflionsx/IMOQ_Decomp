#line 2 "D:\\usr\\RpgUS\\prog\\source\\mwUtils_PS2.c"
#include "mwUtils_PS2.h"
#include "sifdev.h"
#include "eekernel.h"
#include "string.h"

void mwInit(void)
{
    __initialize_cpp_rts(__static_init, __static_init_end, __exception_table_start__, __exception_table_end__);
}

// Returns bytes read; -1 error, 0 empty or unreadable
int mwBload(char* pFilePath, void* pAddress)
{
    int rfd;
    void* pBuffer;
    int size;
    int size2;
    unsigned char argp[16];

    size = 0;
    rfd = sceOpen(pFilePath, SCE_RDONLY);
    if (rfd >= 0) {
        size = sceLseek(rfd, 0, SCE_SEEK_END);
        sceLseek(rfd, 0, SCE_SEEK_SET);
    }

    if (size > 0) {
        size2 = size;
        *(unsigned char*)argp = 0x10;
        sceDevctl("cdrom0:", 0x4382, argp, 1, 0, 0);
        pBuffer = pAddress;
        size = sceRead(rfd, pBuffer, size);
        if (size >= 0 && size != size2) {
            size = -1;
        }
    }

    if (rfd >= 0) {
        sceClose(rfd);
    }

    return size;
}

// PRG header: +0x14 BSS size, +0x18/+0x1C initializer bounds
// FAKEMATCH: hdr is not a retail local
int mwLoadOverlay(char* pFilePath, void* pAddress)
{
    int size;
    int result;
    int* hdr;

    result = 0;
    size = mwBload(pFilePath, pAddress);
    if (size > 0) {
        hdr = (int*)pAddress;
        result = hdr[5];
        FlushCache(2);
        if (result) {
            pAddress = (char*)pAddress + size;
            memset(pAddress, 0, result);
        }

        __initialize_cpp_rts((void (**)(void))hdr[6], (void (**)(void))hdr[7], 0, 0);
        result = 1;
    }

    return result;
}

// Unused; retail's link dropped them
static int mwHdlrID_VIF0;
static int mwHdlrID_VIF1;
static int mwHdlrState_VIF0;
static int mwHdlrState_VIF1;

static int mwHdlrID_DMAC_VIF0;
static int mwHdlrID_DMAC_VIF1;
static int mwHdlrID_DMAC_GIF;
static int mwHdlrID_DMAC_FROM_IPU;
static int mwHdlrID_DMAC_TO_IPU;
static int mwHdlrID_DMAC_FROM_SPR;
static int mwHdlrID_DMAC_TO_SPR;
static int mwHdlrState_DMAC_VIF0;
static int mwHdlrState_DMAC_VIF1;
static int mwHdlrState_DMAC_GIF;
