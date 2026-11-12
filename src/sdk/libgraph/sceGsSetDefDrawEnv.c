#include "libgraph_c.h"

int sceGsSetDefDrawEnv(sceGsDrawEnv1* dp, short psm, short w, short h, short ztest, short zpsm)
{
    dp->frame1addr = 0x4C;
    dp->frame1.value = SCE_GS_SET_FRAME(0, ((w + 63) >> 6) & 63, psm & 15, 0);
    dp->zbuf1addr = 0x4E;
    if (ztest == 0) {
        dp->zbuf1.value = SCE_GS_SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 15, 1);
    }
    else {
        dp->zbuf1.value = SCE_GS_SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 15, 0);
    }

    dp->xyoffset1addr = 0x18;
    *(u_long*)&dp->xyoffset1 = SCE_GS_SET_XYOFFSET((0x800 - (u_long)(short)(w >> 1)) << 4, (0x800 - (u_long)(short)(h >> 1)) << 4);
    dp->scissor1addr = 0x40;
    *(u_long*)&dp->scissor1 = SCE_GS_SET_SCISSOR(0, w - 1, 0, h - 1);
    dp->prmodecontaddr = 0x1A;
    dp->prmodecont.AC = 1;
    dp->colclampaddr = 0x46;
    dp->colclamp.CLAMP = 1;
    dp->dtheaddr = 0x45;
    if (psm & 2) {
        dp->dthe.DTHE = 1;
    }
    else {
        dp->dthe.DTHE = 0;
    }

    dp->test1addr = 0x47;
    if (ztest) {
        dp->test1.value = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, ztest & 3);
    }
    else {
        dp->test1.value = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    }

    __asm__ volatile("sync" : : : "memory");
    return 8;
}
