#include "libgraph_c.h"
#include "stdio.h"

// Signed 64-bit GS register word.
typedef long long s_long;

void sceGsSetDefDispEnv(sceGsDispEnv* disp, short psm, short w, short h, short dx, short dy)
{
    sceGsGParam* gp = sceGsGetGParam();

    *(u_long*)&disp->pmode = 0x66;
    if (gp->sceGsInterMode != 0) {
        if (gp->sceGsFFMode != 0) {
            *(u_long*)&disp->smode2 = 3;
        }
        else {
            *(u_long*)&disp->smode2 = 1;
        }
    }
    else {
        *(u_long*)&disp->smode2 = 2;
    }
    *(u_long*)&disp->dispfb = ((s_long)(psm & 0xF) << 15) | ((s_long)(((w + 0x3F) >> 6) & 0x3F) << 9);

    if (gp->sceGsOutMode == 2) {
        if (gp->sceGsInterMode == 1) {
            // FAKEMATCH: the empty asm reads the offset sum before masking, which places
            // the divide-by-zero trap ahead of the shift.
            s_long ddy = (s_long)(({
                int e = dy + 0x32;
                __asm__("" : "+r"(e));
                e;
            }) & 0xFFF) << 12;
            int q = (w + 0x9FF) / w;
            s_long magh = (s_long)(q - 1) << 23;
            s_long ddx = ((s_long)(dx * q) + 0x27C) & 0xFFF;
            s_long dw = (s_long)(q * w - 1) << 32;
            s_long display;

            if (gp->sceGsFFMode) {
                display = magh | dw | (ddx | (s_long)(h * 2 - 1) << 44) | ddy;
            }
            else {
                display = magh | dw | (ddx | (s_long)(h - 1) << 44) | ddy;
            }
            *(u_long*)&disp->display = display;
        }
        else {
            int q = (w + 0x9FF) / w;
            s_long dh = (s_long)(h - 1) << 44;

            *(u_long*)&disp->display = (s_long)(q - 1) << 23 | (s_long)(q * w - 1) << 32 | ((((s_long)(dx * q) + 0x27C) & 0xFFF) | dh)
                | (s_long)((dy + 0x19) & 0xFFF) << 12;
        }
    }
    else if (gp->sceGsOutMode == 3) {
        if (gp->sceGsInterMode == 1) {
            // FAKEMATCH: the empty asm reads the offset sum before masking, which places
            // the divide-by-zero trap ahead of the shift.
            s_long ddy = (s_long)(({
                int e = dy + 0x48;
                __asm__("" : "+r"(e));
                e;
            }) & 0xFFF) << 12;
            int q = (w + 0x9FF) / w;
            s_long magh = (s_long)(q - 1) << 23;
            s_long ddx = ((s_long)(dx * q) + 0x290) & 0xFFF;
            s_long dw = (s_long)(q * w - 1) << 32;
            s_long display;

            if (gp->sceGsFFMode) {
                display = magh | dw | (ddx | (s_long)(h * 2 - 1) << 44) | ddy;
            }
            else {
                display = magh | dw | (ddx | (s_long)(h - 1) << 44) | ddy;
            }
            *(u_long*)&disp->display = display;
        }
        else {
            int q = (w + 0x9FF) / w;
            s_long dh = (s_long)(h - 1) << 44;

            *(u_long*)&disp->display = (s_long)(q - 1) << 23 | (s_long)(q * w - 1) << 32 | ((((s_long)(dx * q) + 0x290) & 0xFFF) | dh)
                | (s_long)((dy + 0x24) & 0xFFF) << 12;
        }
    }
    else {
        printf("sceGsDefDispEnv:Not support displaymode for %d!!\n", gp->sceGsOutMode);
    }
    *(u_long*)&disp->bgcolor = 0;
}
