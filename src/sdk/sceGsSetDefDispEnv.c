#include "libgraph_c.h"
#include "stdio.h"

void sceGsSetDefDispEnv(sceGsDispEnv* disp, short psm, short w, short h, short dx, short dy)
{
    sceGsGParam* gp = sceGsGetGParam();

    *(u_long*)&disp->pmode = 0x66;
    if (gp->sceGsInterMode) {
        if (gp->sceGsFFMode) {
            *(u_long*)&disp->smode2 = 3;
        }
        else {
            *(u_long*)&disp->smode2 = 1;
        }
    }
    else {
        *(u_long*)&disp->smode2 = 2;
    }
    *(u_long*)&disp->dispfb = (((long)(psm & 15) << 15) | ((long)(((w + 63) >> 6) & 63) << 9));
    // DISPLAY coordinates wrap at twelve bits; its dimensions retain their full shifted values.
    if (gp->sceGsOutMode == 2) {
        if (gp->sceGsInterMode == 1) {
            long y = (long)((dy + 50) & 0xFFF) << 12;
            int q = (w + 2559) / w;
            long scale = (long)(q - 1) << 23;
            long x = ((long)(dx * q) + 0x27C) & 0xFFF;
            long width = (long)(q * w - 1) << 32;
            long display;

            if (gp->sceGsFFMode) {
                display = ((scale | (width | (x | ((long)(h * 2 - 1) << 44)))) | y);
            }
            else {
                display = ((scale | (width | (x | ((long)(h - 1) << 44)))) | y);
            }
            *(u_long*)&disp->display = display;
        }
        else {
            int q = (w + 2559) / w;
            long height = (long)(h - 1) << 44;
            long y = (long)((dy + 25) & 0xFFF) << 12;
            long x = ((long)(dx * q) + 0x27C) & 0xFFF;
            long width = (long)(q * w - 1) << 32;
            long scale = (long)(q - 1) << 23;
            long display = scale;
            display |= width;
            x |= height;
            display |= x;
            display |= y;
            *(u_long*)&disp->display = display;
        }
    }
    else if (gp->sceGsOutMode == 3) {
        if (gp->sceGsInterMode == 1) {
            long y = (long)((dy + 72) & 0xFFF) << 12;
            int q = (w + 2559) / w;
            long scale = (long)(q - 1) << 23;
            long x = ((long)(dx * q) + 0x290) & 0xFFF;
            long width = (long)(q * w - 1) << 32;
            long display;

            if (gp->sceGsFFMode) {
                display = ((scale | (width | (x | ((long)(h * 2 - 1) << 44)))) | y);
            }
            else {
                display = ((scale | (width | (x | ((long)(h - 1) << 44)))) | y);
            }
            *(u_long*)&disp->display = display;
        }
        else {
            int q = (w + 2559) / w;
            long height = (long)(h - 1) << 44;
            long y = (long)((dy + 36) & 0xFFF) << 12;
            long x = ((long)(dx * q) + 0x290) & 0xFFF;
            long width = (long)(q * w - 1) << 32;
            long scale = (long)(q - 1) << 23;
            long display = scale;
            display |= width;
            x |= height;
            display |= x;
            display |= y;
            *(u_long*)&disp->display = display;
        }
    }
    else {
        printf("sceGsDefDispEnv:Not support displaymode for %d!!\n", gp->sceGsOutMode);
    }
    *(u_long*)&disp->bgcolor = 0;
}
