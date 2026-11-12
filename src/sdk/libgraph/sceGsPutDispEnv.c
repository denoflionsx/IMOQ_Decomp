#include "libgraph_c.h"

#define GS_PMODE ((volatile u_long*)0x12000000)
#define GS_SMODE2 ((volatile u_long*)0x12000020)
#define GS_DISPFB1 ((volatile u_long*)0x12000070)
#define GS_DISPLAY1 ((volatile u_long*)0x12000080)
#define GS_DISPFB2 ((volatile u_long*)0x12000090)
#define GS_DISPLAY2 ((volatile u_long*)0x120000A0)
#define GS_BGCOLOR1 ((volatile u_long*)0x120000C0)
#define GS_BGCOLOR ((volatile u_long*)0x120000E0)

void sceGsPutDispEnv(sceGsDispEnv* env)
{
    if (sceGsGetGParam()->sceGsVersion == 1) {
        *GS_PMODE = *(u_long*)&env->pmode;
        *GS_DISPFB1 = *(u_long*)&env->dispfb;
        *GS_DISPLAY1 = *(u_long*)&env->display;
        *GS_BGCOLOR1 = *(u_long*)&env->bgcolor;
    }
    else {
        *GS_PMODE = *(u_long*)&env->pmode;
        *GS_SMODE2 = *(u_long*)&env->smode2;
        *GS_DISPFB2 = *(u_long*)&env->dispfb;
        *GS_DISPLAY2 = *(u_long*)&env->display;
        *GS_BGCOLOR = *(u_long*)&env->bgcolor;
    }
}
