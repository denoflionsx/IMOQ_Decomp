#include "eekernel.h"
#include "libgraph_c.h"

int (*sceGsSyncVCallback(int (*func)(int)))(int)
{
    sceGsGParam* gp;

    int (*previous)(int);

    gp = sceGsGetGParam();
    previous = (int (*)(int))gp->sceGsVSCfunc;
    if (!func) {
        DisableIntc(2);
        RemoveIntcHandler(2, gp->sceGsVSCid);
        gp->sceGsVSCid = 0;
        gp->sceGsVSCfunc = 0;
    }
    else {
        if (previous) {
            DisableIntc(2);
            RemoveIntcHandler(2, gp->sceGsVSCid);
        }

        gp->sceGsVSCfunc = (volatile int (*)(int))func;
        gp->sceGsVSCid = AddIntcHandler(2, func, -1);
        EnableIntc(2);
    }

    return previous;
}
