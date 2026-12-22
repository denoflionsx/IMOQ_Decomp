#include "libgraph_c.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "eekernel.h"
#else
#include "stdio.h"
#endif

int sceGsSetDefLoadImage(sceGsLoadImage* lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h)
{
    int qwc = 0;

    switch (dpsm) {
    case 0:
    case 0x30:
        qwc = (w * h) >> 2;
        break;
    case 1:
    case 0x31:
        qwc = (w * h * 3) >> 4;
        break;
    case 2:
    case 0xA:
    case 0x32:
    case 0x3A:
        qwc = (w * h) >> 3;
        break;
    case 0x13:
    case 0x1B:
        qwc = (w * h) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        qwc = (w * h) >> 5;
        break;
    }

    if (qwc > 0x7FFF) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        scePrintf("sceGsSetDefLoadImage: too big size\r\n");
#else
        printf("sceGsSetDefLoadImage: too big size\r\n");
#endif
        return 0;
    }

    *(u_long128*)&lp->giftag0 = 0;
    lp->giftag0.NLOOP = 4;
    lp->giftag0.NREG = 1;
    lp->giftag0.REGS0 = 0xE;
    *(u_long*)&lp->bitbltbuf = SCE_GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm);
    lp->bitbltbufaddr = 0x50;
    *(u_long*)&lp->trxpos = SCE_GS_SET_TRXPOS(0, 0, x, y, 0);
    lp->trxposaddr = 0x51;
    *(u_long*)&lp->trxreg = SCE_GS_SET_TRXREG(w, h);
    lp->trxregaddr = 0x52;
    *(u_long*)&lp->trxdir = 0;
    lp->trxdiraddr = 0x53;
    *(u_long128*)&lp->giftag1 = 0;
    lp->giftag1.NLOOP = qwc;
    lp->giftag1.EOP = 1;
    lp->giftag1.FLG = 2;
    __asm__ volatile("sync" : : : "memory");
    return 6;
}
