#include "eetypes.h"
#include "eeregs.h"

void sceGsResetPath(void)
{
    static unsigned int init_vif_regs[8] __attribute__((aligned(16))) = {
        0x01000404, 0x20000000, 0, 0x05000000,
        0x06000000, 0x03000000, 0x02000000, 0x04000000
    };

    *VIF1_FBRST = 1;
    *VIF1_ERR = 2;
    __asm__ volatile(
        "sync\n"
        "cfc2 %0, $28\n"
        "ori %0, %0, 0x200\n"
        "ctc2 %0, $28\n"
        "sync.p\n"
        :
        : "r"(0)
        : "memory");
    *VIF1_FIFO = ((u_long128*)init_vif_regs)[0];
    *VIF1_FIFO = ((u_long128*)init_vif_regs)[1];
    *GIF_CTRL = 1;
}
