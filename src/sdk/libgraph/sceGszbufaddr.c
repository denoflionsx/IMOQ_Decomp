#include "libgraph_c.h"

short sceGszbufaddr(short psm, short width, short height)
{
    sceGsGParam* gp;
    int pages_wide;
    int pages_high;

    gp = sceGsGetGParam();
    pages_wide = (width + 63) / 64;
    if (psm & 2) {
        pages_high = (height + 63) / 64;
    }
    else {
        pages_high = (height + 31) / 32;
    }

    if (gp->sceGsInterMode == 1 && gp->sceGsFFMode == 0) {
        return pages_wide * pages_high;
    }

    return pages_wide * pages_high * 2;
}
