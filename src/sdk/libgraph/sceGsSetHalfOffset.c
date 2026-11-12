#include "libgraph_c.h"

void sceGsSetHalfOffset(sceGsDrawEnv1* draw, short centerx, short centery, short halfoff)
{
    u_long y_fixed;
    u_long y = (u_long)centery - (u_long)(draw->scissor1.SCAY1 + 1) / 2;
    u_long x = ((u_long)centerx - (u_long)(draw->scissor1.SCAX1 + 1) / 2) << 4;
    u_long packed_y;

    y_fixed = y << 4;
    if (halfoff) {
        packed_y = (y_fixed + 8) << 32;
    }
    else {
        packed_y = y << 36;
    }

    *(u_long*)&draw->xyoffset1 = x | packed_y;
}
