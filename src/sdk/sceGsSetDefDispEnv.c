#include "libgraph_c.h"
#include "stdio.h"

// Pack whole GS register words; coordinate masks follow the retail setup path.
#define SET_DISPFB(fbp, fbw, psm, dbx, dby) \
    ((u_long)(fbp) | ((u_long)(fbw) << 9) | ((u_long)(psm) << 15) | ((u_long)(dbx) << 32) | ((u_long)(dby) << 43))
#define SET_DISPLAY(dx, dy, magh, magv, dw, dh) \
    ((u_long)(dx) | ((u_long)(dy) << 12) | ((u_long)(magh) << 23) | ((u_long)(magv) << 27) | ((u_long)(dw) << 32) | ((u_long)(dh) << 44))

void sceGsSetDefDispEnv(sceGsDispEnv* disp, short psm, short w, short h, short dx, short dy)
{
    sceGsGParam* gp = sceGsGetGParam();
    int magh;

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
    *(u_long*)&disp->dispfb = SET_DISPFB(0, ((w + 63) >> 6) & 63, psm & 15, 0, 0);
    if (gp->sceGsOutMode == 2) {
        if (gp->sceGsInterMode == 1) {
            magh = (w + 2559) / w;
            *(u_long*)&disp->display = SET_DISPLAY(
                ((u_long)(dx * magh) + 0x27C) & 0xFFF,
                (dy + 50) & 0xFFF,
                magh - 1,
                0,
                magh * w - 1,
                gp->sceGsFFMode ? h * 2 - 1 : h - 1
            );
        }
        else {
            magh = (w + 2559) / w;
            *(u_long*)&disp->display = SET_DISPLAY(
                ((u_long)(dx * magh) + 0x27C) & 0xFFF,
                (dy + 25) & 0xFFF,
                magh - 1,
                0,
                magh * w - 1,
                h - 1
            );
        }
    }
    else if (gp->sceGsOutMode == 3) {
        if (gp->sceGsInterMode == 1) {
            magh = (w + 2559) / w;
            *(u_long*)&disp->display = SET_DISPLAY(
                ((u_long)(dx * magh) + 0x290) & 0xFFF,
                (dy + 72) & 0xFFF,
                magh - 1,
                0,
                magh * w - 1,
                gp->sceGsFFMode ? h * 2 - 1 : h - 1
            );
        }
        else {
            magh = (w + 2559) / w;
            *(u_long*)&disp->display = SET_DISPLAY(
                ((u_long)(dx * magh) + 0x290) & 0xFFF,
                (dy + 36) & 0xFFF,
                magh - 1,
                0,
                magh * w - 1,
                h - 1
            );
        }
    }
    else {
        printf("sceGsDefDispEnv:Not support displaymode for %d!!\n", gp->sceGsOutMode);
    }
    *(u_long*)&disp->bgcolor = 0;
}
