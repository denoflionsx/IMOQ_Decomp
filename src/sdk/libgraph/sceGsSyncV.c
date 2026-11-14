#include "eeregs.h"
#include "libgraph_c.h"

extern void VSync(void);
extern slong VSync2(void);

int sceGsSyncV(int mode)
{
    sceGsGParam* gp;
    slong field;

    gp = sceGsGetGParam();
    if (!gp->sceGsVSCfunc) {
        VSync();
        if (gp->sceGsInterMode == 1) {
            return (int)((*GS_CSR >> 13) & 1);
        }
    }
    else {
        field = (VSync2() >> 13) & 1;
        if (gp->sceGsInterMode == 1) {
            return (int)field;
        }
    }

    return 1;
}
