#include "libgraph_c.h"

int sceGsSetDefDispEnv(sceGsDispEnv* disp, short psm, short w, short h, short dx, short dy);

int sceGsSetDefDBuff(sceGsDBuff* db, short psm, short w, short h, short ztest, short zpsm, short clear)
{
    sceGsGParam* gp = sceGsGetGParam();
    short zbuf;

    sceGsSetDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw0, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&db->draw1, psm, w, h, ztest, zpsm);
    if (clear) {
        sceGsSetDefClear(&db->clear0, ztest, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(&db->clear1, ztest, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0, 0);
    }

    *(u_long128*)&db->giftag0 = 0;
    *(u_long128*)&db->giftag1 = 0;
    db->giftag0.NLOOP = clear ? 14 : 8;
    db->giftag0.EOP = 1;
    db->giftag0.NREG = 1;
    db->giftag0.REGS0 = 14;
    db->giftag1.NLOOP = clear ? 14 : 8;
    db->giftag1.EOP = 1;
    db->giftag1.NREG = 1;
    db->giftag1.REGS0 = 14;
    zbuf = sceGszbufaddr(psm, w, h);
    if ((gp->sceGsInterMode == 1 && gp->sceGsFFMode == 1) || gp->sceGsInterMode == 0) {
        db->disp[1].dispfb.FBP = zbuf >> 1;
        db->draw0.frame1.bits.FBP = zbuf >> 1;
    }
}
