#include "libdev.h"
#include "eetypes.h"

#define VIF0_STAT ((volatile unsigned int*)0x10003800)
#define VIF0_FBRST ((volatile unsigned int*)0x10003810)
#define VIF0_ERR ((volatile unsigned int*)0x10003820)
#define VIF0_MARK ((volatile unsigned int*)0x10003830)
#define VIF0_CYCLE ((volatile unsigned int*)0x10003840)
#define VIF0_MODE ((volatile unsigned int*)0x10003850)
#define VIF0_NUM ((volatile unsigned int*)0x10003860)
#define VIF0_MASK ((volatile unsigned int*)0x10003870)
#define VIF0_CODE ((volatile unsigned int*)0x10003880)
#define VIF0_ITOPS ((volatile unsigned int*)0x10003890)
#define VIF0_ITOP ((volatile unsigned int*)0x100038D0)
#define VIF0_R0 ((volatile unsigned int*)0x10003900)
#define VIF0_R1 ((volatile unsigned int*)0x10003910)
#define VIF0_R2 ((volatile unsigned int*)0x10003920)
#define VIF0_R3 ((volatile unsigned int*)0x10003930)
#define VIF0_C0 ((volatile unsigned int*)0x10003940)
#define VIF0_C1 ((volatile unsigned int*)0x10003950)
#define VIF0_C2 ((volatile unsigned int*)0x10003960)
#define VIF0_C3 ((volatile unsigned int*)0x10003970)
#define VIF0_FIFO ((volatile u_long128*)0x10004000)

typedef struct {
    /* 0x00 */ unsigned int r[4];
    /* 0x10 */ unsigned int c[4];
    /* 0x20 */ unsigned int mask;
    /* 0x24 */ unsigned int code;
    /* 0x28 */ unsigned int stat;
    /* 0x2C */ unsigned short itop;
    /* 0x2E */ unsigned short itops;
    /* 0x30 */ unsigned short mark;
    /* 0x32 */ unsigned short num;
    /* 0x34 */ unsigned char err;
    /* 0x35 */ unsigned char cl;
    /* 0x36 */ unsigned char wl;
    /* 0x37 */ unsigned char mode;
} Vif0Condition; /* size 0x38 */

int sceDevVif0Sync(void);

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

int sceDevVif0PutErr(int mii, int me0, int me1)
{
    int result = mii | (me0 << 1) | (me1 << 2);

    *VIF0_ERR = result;
    return result;
}

int sceDevVif0GetErr(void)
{
    return *VIF0_ERR;
}

int sceDevVif0Sync(void)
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

int sceDevVif0GetCnd(Vif0Condition* cnd)
{
    unsigned int cycle = *VIF0_CYCLE;

    if ((unsigned int)sceDevVif0Sync() >= 2) {
        return 0;
    }

    cnd->r[0] = *VIF0_R0;
    cnd->r[1] = *VIF0_R1;
    cnd->r[2] = *VIF0_R2;
    cnd->r[3] = *VIF0_R3;
    cnd->c[0] = *VIF0_C0;
    cnd->c[1] = *VIF0_C1;
    cnd->c[2] = *VIF0_C2;
    cnd->c[3] = *VIF0_C3;
    cnd->mask = *VIF0_MASK;
    cnd->code = *VIF0_CODE;
    cnd->stat = *VIF0_STAT;
    cnd->itop = *VIF0_ITOP;
    cnd->itops = *VIF0_ITOPS;
    cnd->mark = *VIF0_MARK;
    cnd->num = *VIF0_NUM;
    cnd->err = *VIF0_ERR;
    cnd->cl = cycle;
    cnd->wl = cycle >> 8;
    cnd->mode = *VIF0_MODE;
    return 1;
}

int sceDevVif0PutFifo(const u_long128* src, int qwc)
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
