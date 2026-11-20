#line 2 "D:\\usr\\RpgUS\\prog\\source\\mwUtils_PS2.c"
#include "mwUtils_PS2.h"
#include "eekernel.h"
#include "eeregs.h"
#include "sifdev.h"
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

typedef struct {
    /* 0x00 */ unsigned char identifier[3];
    /* 0x03 */ unsigned char version;
    /* 0x04 */ unsigned int id;
    /* 0x08 */ unsigned int address;
    /* 0x0C */ unsigned int sz_text;
    /* 0x10 */ unsigned int sz_data;
    /* 0x14 */ unsigned int sz_bss;
    /* 0x18 */ unsigned int _static_init;
    /* 0x1C */ unsigned int _static_init_end;
    /* 0x20 */ unsigned char name[32];
} mwOverlayHeader; /* size 0x40 */

// Clears the BSS after the image and runs the overlay's constructors
static void mwStartOverlay(void** ppAddress, int size)
{
    mwOverlayHeader* hdr;
    int bss;

    hdr = (mwOverlayHeader*)*ppAddress;
    bss = hdr->sz_bss;
    FlushCache(2);
    if (bss) {
        *ppAddress = (char*)*ppAddress + size;
        memset(*ppAddress, 0, bss);
    }

    __initialize_cpp_rts((StaticInitializer*)hdr->_static_init, (StaticInitializer*)hdr->_static_init_end, 0, 0);
}

#ifdef DEBUG
#if defined(__MWERKS__)
#pragma auto_inline off
asm void mwOverlayNotifyToDebugger(const void* pAddress)
{
#pragma unused(pAddress)
    jr ra
    nop
}
#pragma auto_inline reset
#else
// The debugger identifies newly loaded code at this call.
__attribute__((noinline))
void mwOverlayNotifyToDebugger(const void* pAddress)
{
    __asm__ volatile ("" : : "r"(pAddress) : "memory");
}
#endif
#endif

int mwLoadOverlay(char* pFilePath, void* pAddress)
{
    int size = 0;
    int result = 0;

    // An empty file has no overlay to start.
    size = mwBload(pFilePath, pAddress);
    if (size > 0)
    {
        // Register symbols before an overlay constructor can run.
        mwOverlayNotifyToDebugger(pAddress);
        // The bytes after the loaded image hold its BSS.
        mwStartOverlay(&pAddress, size);
        result = 1;
    }

    return result;
}

// The VIF debug interrupts and the DMA handlers are unused in the retail link.
static int mwHdlrID_VIF0 = -1;
static int mwHdlrID_VIF1 = -1;
static int mwHdlrState_VIF0;
static int mwHdlrState_VIF1;

// The debugger sets its breakpoint on this function.
#ifdef __MWERKS__
#pragma auto_inline off
asm void mwDbgVifBreak(void)
{
    .set noreorder
    breakc 0
    jr ra
    nop
}
#pragma auto_inline reset
#else
__attribute__((noinline)) void mwDbgVifBreak(void)
{
    __asm__ volatile("break");
}
#endif

int mwDbgVifHandler(int ca)
{
    switch (ca) {
    case INTC_VIF0:
        if (*VIF0_STAT) {
            tVIF_MARK mark;
            *(unsigned int*)&mark = *VIF0_MARK;
            if (mark.MARK == 0x1234) {
                mwDbgVifBreak();
                *VIF0_MARK = 0;
                *VIF0_FBRST = VIF0_FBRST_STC_M;
            }
        }
        break;
    case INTC_VIF1:
        if (*VIF1_STAT) {
            tVIF_MARK mark;
            *(unsigned int*)&mark = *VIF1_MARK;
            if (mark.MARK == 0x1234) {
                mwDbgVifBreak();
                *VIF1_MARK = 0;
                *VIF1_FBRST = VIF1_FBRST_STC_M;
            }
        }
        break;
    }

#ifdef __MWERKS__
    asm {
        sync.l
        ei
    }
#else
    ExitHandler();
#endif
    return 0;
}

#ifdef __cplusplus
extern "C" {
#endif

int mwDbgVifBreakEnable(void)
{
    if (mwHdlrID_VIF0 == -1) {
        mwHdlrID_VIF0 = AddIntcHandler(INTC_VIF0, mwDbgVifHandler, 0);
    }
    if (mwHdlrID_VIF1 == -1) {
        mwHdlrID_VIF1 = AddIntcHandler(INTC_VIF1, mwDbgVifHandler, 0);
    }
    if (mwHdlrState_VIF0 == 0) {
        mwHdlrState_VIF0 = EnableIntc(INTC_VIF0);
    }
    if (mwHdlrState_VIF1 == 0) {
        mwHdlrState_VIF1 = EnableIntc(INTC_VIF1);
    }
    return 0;
}

int mwDbgVifBreakDisable(void)
{
    if (mwHdlrID_VIF0 != -1) {
        RemoveIntcHandler(INTC_VIF0, mwHdlrID_VIF0);
        mwHdlrID_VIF0 = -1;
    }
    if (mwHdlrID_VIF1 != -1) {
        RemoveIntcHandler(INTC_VIF1, mwHdlrID_VIF1);
        mwHdlrID_VIF1 = -1;
    }
    // The disable calls take the unit numbers used by the original utility.
    if (mwHdlrState_VIF0 == 1) {
        DisableIntc(0);
        mwHdlrState_VIF0 = 0;
    }
    if (mwHdlrState_VIF1 != -1) {
        DisableIntc(1);
        mwHdlrState_VIF1 = 0;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif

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
