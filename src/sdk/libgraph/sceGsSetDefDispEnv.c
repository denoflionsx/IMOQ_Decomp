#include "libgraph_c.h"
#include "eekernel.h"
#include "sifdev.h"
#include "stdlib.h"

// First boot ROM that reports the display position set in the console's menu
#define DISPLAY_OFFSET_ROM_DATE 20010608
#define ROM_VERSION_LENGTH      256
// The date is the last eight digits of the version line
#define ROM_DATE_LENGTH 9

typedef long long s_long;

static int hasDisplayOffset(void)
{
    char version[ROM_VERSION_LENGTH];
    int fd = sceOpen("rom0:ROMVER", SCE_RDONLY);
    unsigned int length;

    if (fd < 0) {
        return -1;
    }

    for (length = 0; length < ROM_VERSION_LENGTH; length++) {
        sceRead(fd, &version[length], 1);
        if (version[length] == 0) {
            break;
        }
    }

    sceClose(fd);
    return atoi(&version[length - ROM_DATE_LENGTH]) > DISPLAY_OFFSET_ROM_DATE;
}

static void GetGsDxDyOffset(int mode, int* dx, int* dy, int* dw, int* dh)
{
    __asm__ volatile(
        "addiu $3, $0, 128\n\tsyscall"
        :
        :
        : "$2", "$3", "memory"
    );
}

void sceGsSetDefDispEnv(sceGsDispEnv* disp, short psm, short w, short h, short dx, short dy)
{
    int offsetX;
    int offsetY;
    int offsetW;
    int offsetH;
    sceGsGParam* gp = sceGsGetGParam();

    if (gp->sceGsOutMode != 2 && gp->sceGsOutMode != 3 && hasDisplayOffset()) {
        GetGsDxDyOffset(gp->sceGsOutMode, &offsetX, &offsetY, &offsetW, &offsetH);
    }
    else {
        offsetX = offsetY = offsetW = offsetH = 0;
    }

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
            s_long ddy = (s_long)((dy + offsetY + 0x32) & 0xFFF) << 12;
            int q = (w + 0x9FF) / w;
            s_long left = (s_long)offsetX + 0x27C;
            s_long magh = (s_long)(q - 1) << 23;
            s_long ddx = ((s_long)(dx * q) + left) & 0xFFF;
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
            s_long left = (s_long)offsetX + 0x27C;

            *(u_long*)&disp->display = (s_long)(q - 1) << 23 | (((s_long)(dx * q) + left) & 0xFFF)
                | ((s_long)((dy + offsetY + 0x19) & 0xFFF) << 12 | (s_long)(q * w - 1) << 32) | (s_long)(h - 1) << 44;
        }
    }
    else if (gp->sceGsOutMode == 3) {
        if (gp->sceGsInterMode == 1) {
            s_long ddy = (s_long)((dy + offsetY + 0x48) & 0xFFF) << 12;
            int q = (w + 0x9FF) / w;
            s_long left = (s_long)offsetX + 0x290;
            s_long magh = (s_long)(q - 1) << 23;
            s_long ddx = ((s_long)(dx * q) + left) & 0xFFF;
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
            s_long left = (s_long)offsetX + 0x290;

            *(u_long*)&disp->display = (s_long)(q - 1) << 23 | (((s_long)(dx * q) + left) & 0xFFF)
                | ((s_long)((dy + offsetY + 0x24) & 0xFFF) << 12 | (s_long)(q * w - 1) << 32) | (s_long)(h - 1) << 44;
        }
    }
    else if (gp->sceGsOutMode == 0x50) {
        int margin = (720 - w) / 2 * 2;
        s_long left = (s_long)(dx * 2) + 0xE8;

        *(u_long*)&disp->display = (s_long)(h - 1) << 44 | ((s_long)1 << 23 | (s_long)(w * 2 - 1) << 32 | (((s_long)offsetX + margin + left) & 0xFFF))
            | (s_long)((dy + offsetY + 0x23) & 0xFFF) << 12;
    }
    else {
        scePrintf("sceGsDefDispEnv:Not support displaymode for 0x%x!!\n", gp->sceGsOutMode);
    }

    *(u_long*)&disp->bgcolor = 0;
}
