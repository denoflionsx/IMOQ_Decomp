#line 2 "include/eeregs.h"
#ifndef EEREGS_H
#define EEREGS_H

#include "eetypes.h"

typedef struct {
    unsigned DIR : 1;
    unsigned p0 : 1;
    unsigned MOD : 2;
    unsigned ASP : 2;
    unsigned TTE : 1;
    unsigned TIE : 1;
    unsigned STR : 1;
    unsigned p1 : 7;
    unsigned TAG : 16;
} tD_CHCR; /* size 0x4 */

#define T0_COUNT ((volatile u_int*)(0x10000000))
#define T0_MODE ((volatile u_int*)(0x10000010))
#define T3_MODE ((volatile u_int*)(0x10001810))

#define IPU_CMD ((volatile u_int*)(0x10002000))
#define IPU_CTRL ((volatile u_int*)(0x10002010))
#define IPU_BP ((volatile u_int*)(0x10002020))

#define GIF_CTRL ((volatile u_int*)(0x10003000))
#define GIF_STAT ((volatile u_int*)(0x10003020))

#define VIF0_STAT ((volatile u_int*)(0x10003800))
#define VIF0_FBRST ((volatile u_int*)(0x10003810))
#define VIF0_ERR ((volatile u_int*)(0x10003820))
#define VIF0_MARK ((volatile u_int*)(0x10003830))
#define VIF0_CYCLE ((volatile u_int*)(0x10003840))
#define VIF0_MODE ((volatile u_int*)(0x10003850))
#define VIF0_NUM ((volatile u_int*)(0x10003860))
#define VIF0_MASK ((volatile u_int*)(0x10003870))
#define VIF0_CODE ((volatile u_int*)(0x10003880))
#define VIF0_ITOPS ((volatile u_int*)(0x10003890))
#define VIF0_ITOP ((volatile u_int*)(0x100038d0))
#define VIF0_R0 ((volatile u_int*)(0x10003900))
#define VIF0_R1 ((volatile u_int*)(0x10003910))
#define VIF0_R2 ((volatile u_int*)(0x10003920))
#define VIF0_R3 ((volatile u_int*)(0x10003930))
#define VIF0_C0 ((volatile u_int*)(0x10003940))
#define VIF0_C1 ((volatile u_int*)(0x10003950))
#define VIF0_C2 ((volatile u_int*)(0x10003960))
#define VIF0_C3 ((volatile u_int*)(0x10003970))

#define VIF1_STAT ((volatile u_int*)(0x10003c00))
#define VIF1_FBRST ((volatile u_int*)(0x10003c10))
#define VIF1_ERR ((volatile u_int*)(0x10003c20))

#define VIF0_FIFO ((volatile u_long128*)(0x10004000))
#define VIF1_FIFO ((volatile u_long128*)(0x10005000))
#define IPU_in_FIFO ((volatile u_long128*)(0x10007010))

#define D1_CHCR ((volatile u_int*)(0x10009000))
#define D1_MADR ((volatile u_int*)(0x10009010))
#define D1_QWC ((volatile u_int*)(0x10009020))
#define D1_TADR ((volatile u_int*)(0x10009030))
#define D2_CHCR ((volatile u_int*)(0x1000a000))
#define D2_MADR ((volatile u_int*)(0x1000a010))
#define D2_QWC ((volatile u_int*)(0x1000a020))
#define D2_TADR ((volatile u_int*)(0x1000a030))
#define D3_CHCR ((volatile u_int*)(0x1000b000))
#define D3_MADR ((volatile u_int*)(0x1000b010))
#define D3_QWC ((volatile u_int*)(0x1000b020))
#define D4_CHCR ((volatile u_int*)(0x1000b400))
#define D4_MADR ((volatile u_int*)(0x1000b410))
#define D4_QWC ((volatile u_int*)(0x1000b420))
#define D4_TADR ((volatile u_int*)(0x1000b430))
#define D9_CHCR ((volatile u_int*)(0x1000d400))
#define D9_QWC ((volatile u_int*)(0x1000d420))

#define D_CTRL ((volatile u_int*)(0x1000e000))
#define D_STAT ((volatile u_int*)(0x1000e010))
#define D_PCR ((volatile u_int*)(0x1000e020))
#define D_SQWC ((volatile u_int*)(0x1000e030))
#define D_RBSR ((volatile u_int*)(0x1000e040))
#define D_RBOR ((volatile u_int*)(0x1000e050))
#define D_STADR ((volatile u_int*)(0x1000e060))
#define D_ENABLER ((volatile u_int*)(0x1000f520))
#define D_ENABLEW ((volatile u_int*)(0x1000f590))

#define GS_PMODE ((volatile u_long*)(0x12000000))
#define GS_SMODE2 ((volatile u_long*)(0x12000020))
#define GS_DISPFB1 ((volatile u_long*)(0x12000070))
#define GS_DISPLAY1 ((volatile u_long*)(0x12000080))
#define GS_DISPFB2 ((volatile u_long*)(0x12000090))
#define GS_DISPLAY2 ((volatile u_long*)(0x120000a0))
#define GS_BGCOLOR ((volatile u_long*)(0x120000e0))
#define GS_CSR ((volatile u_long*)(0x12001000))

#endif
