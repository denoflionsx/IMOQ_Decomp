#include "libgraph_c.h"
#include "eekernel.h"

// Declared here rather than in eekernel.h: the extra header declarations shift MWCC's
// float-constant order in enemy4's moveE4 and break the GCMN checksum.
extern void SetGsCrt(short inter, short omode, short ffmode);
extern unsigned long GsPutIMR(unsigned long imr);

static char __ps2_libinfo__[16] = "PsIIlibgraph2400";

#define GS_CSR ((volatile unsigned long*)0x12001000)

void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
{
    sceGsGParam* gp;

    switch (mode) {
    case 0:
        gp = sceGsGetGParam();
        *GS_CSR = 0x200;
        gp->sceGsInterMode = inter;
        gp->sceGsOutMode = omode;
        gp->sceGsVersion = (*GS_CSR >> 16) & 0xFF;
        GsPutIMR(0xFF00);
        gp->sceGsFFMode = ffmode != 0;
        if (gp->sceGsVSCfunc) {
            DisableIntc(2);
            RemoveIntcHandler(2, gp->sceGsVSCid);
            gp->sceGsVSCfunc = 0;
            gp->sceGsVSCid = 0;
        }
        SetGsCrt(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    case 1:
        *GS_CSR = 0x100;
        break;
    case 5:
        gp = sceGsGetGParam();
        gp->sceGsFFMode = ffmode != 0;
        gp->sceGsInterMode = inter;
        gp->sceGsOutMode = omode;
        gp->sceGsVersion = (*GS_CSR >> 16) & 0xFF;
        SetGsCrt(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    }
}

sceGsGParam* sceGsGetGParam(void)
{
    static sceGsGParam gp = {1, 2, 1, 3, 0, 0};

    return &gp;
}
