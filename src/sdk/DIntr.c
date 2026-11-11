/*
# _____     ___ ____     ___ ____
#  ____|   |    ____|   |        | |____|
# |     ___|   |____ ___|    ____| |    \    PS2DEV Open Source Project.
#-----------------------------------------------------------------------
# (c) 2003 Marcus R. Brown (mrbrown@0xd6.org)
# Licenced under Academic Free License version 2.0
# Review ps2sdk README & LICENSE files for further details.
*/

#include "eekernel.h"
#include "include_asm.h"

#ifdef NON_MATCHING
int DIntr(void)
{
    int status;
    int enabled;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    status &= 0x10000;
    enabled = status != 0;
    if (status) {
        __asm__(".p2align 3");
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(status));
            status &= 0x10000;
        } while (status);
    }
    else {
        enabled = 0;
    }
    return enabled;
}

#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/DIntr", DIntr);
#endif

int EIntr(void)
{
    int status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    status &= 0x10000;
    __asm__ volatile("ei");
    return status != 0;
}
