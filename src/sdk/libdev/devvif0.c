#include "eetypes.h"
#include "libdev.h"
#include "eeregs.h"

static int sceDevVif0Sync(void);

void sceDevVif0Reset(void)
{
    *VIF0_FBRST = 1;
    *VIF0_ERR = 6;
}

int sceDevVif0Pause(int mode)
{
    int status = sceDevVif0Sync();

    if (status == 0) {
        return 0;
    }

    if (status == 1) {
        return 0;
    }

    if (mode == 0) {
        *VIF0_FBRST = 2;
    }
    else if (mode == 1) {
        *VIF0_FBRST = 4;
    }

    return 1;
}

int sceDevVif0Continue(void)
{
    if (sceDevVif0Sync() != 1) {
        return 0;
    }

    *VIF0_FBRST = 8;
    return 1;
}

u_int sceDevVif0PutErr(int mii, int me0, int me1)
{
    int result = mii | (me0 << 1) | (me1 << 2);

    *VIF0_ERR = result;
    return result;
}

u_int sceDevVif0GetErr(void)
{
    return *VIF0_ERR;
}

static int sceDevVif0Sync(void)
{
    unsigned int status = *VIF0_STAT;

    if (!(status & 3)) {
        return 0;
    }

    if (status & 0x700) {
        return 1;
    }

    if (status & 0xC) {
        return 2;
    }

    return status & 0x3000 ? 3 : 4;
}

int sceDevVif0GetCnd(sceDevVif0Cnd* cnd)
{
    unsigned int cycle = *VIF0_CYCLE;

    if ((unsigned int)sceDevVif0Sync() >= 2) {
        return 0;
    }

    cnd->row[0] = *VIF0_R0;
    cnd->row[1] = *VIF0_R1;
    cnd->row[2] = *VIF0_R2;
    cnd->row[3] = *VIF0_R3;
    cnd->col[0] = *VIF0_C0;
    cnd->col[1] = *VIF0_C1;
    cnd->col[2] = *VIF0_C2;
    cnd->col[3] = *VIF0_C3;
    cnd->mask = *VIF0_MASK;
    cnd->code = *VIF0_CODE;
    cnd->stat = *VIF0_STAT;
    cnd->itop = *VIF0_ITOP;
    cnd->itops = *VIF0_ITOPS;
    cnd->mark = *VIF0_MARK;
    cnd->num = *VIF0_NUM;
    cnd->error = *VIF0_ERR;
    cnd->cl = cycle;
    cnd->wl = cycle >> 8;
    cnd->cmod = *VIF0_MODE;
    return 1;
}

int sceDevVif0PutFifo(u_long128* src, int qwc)
{
    int written = 0;

    while (qwc--) {
        if (*VIF0_STAT & 0x10000000) {
            return written;
        }

        *VIF0_FIFO = *src++;
        written++;
    }

    return written;
}
