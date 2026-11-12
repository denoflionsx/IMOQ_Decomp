#include "libgraph_c.h"

int sceGsSetDefClear(
    sceGsClear* cp,
    short ztest,
    short x,
    short y,
    short w,
    short h,
    unsigned char r,
    unsigned char g,
    unsigned char b,
    unsigned char a,
    unsigned int z
)
{
    cp->testaaddr = 0x47;
    cp->testa.value = 0x30000;
    cp->primaddr = 0;
    *(u_long*)&cp->prim = 6;
    cp->rgbaqaddr = 1;
    *(u_long*)&cp->rgbaq = SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000);
    cp->xyz2aaddr = 5;
    *(u_long*)&cp->xyz2a = SCE_GS_SET_XYZ(x << 4, y << 4, z);
    cp->xyz2baddr = 5;
    *(u_long*)&cp->xyz2b = SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, z);
    cp->testbaddr = 0x47;
    if (ztest) {
        cp->testb.value = ((u_long)(ztest & 3) << 17) | 0x10000;
    }
    else {
        cp->testb.value = 0x30000;
    }

    __asm__ volatile("sync" : : : "memory");
    return 6;
}
