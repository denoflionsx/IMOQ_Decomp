#ifndef LIBGRAPH_C_H
#define LIBGRAPH_C_H

#include "eetypes.h"

// Register records for C SDK calls; unused bitfields remain opaque.
typedef struct {
    /* 0x00 bit 0 */ unsigned int EN1 : 1;
    /* 0x00 bit 1 */ unsigned int EN2 : 1;
    /* 0x00 bit 2 */ unsigned int CRTMD : 3;
    /* 0x00 bit 5 */ unsigned int MMOD : 1;
    /* 0x00 bit 6 */ unsigned int AMOD : 1;
    /* 0x00 bit 7 */ unsigned int SLBG : 1;
    /* 0x00 bit 8 */ unsigned int ALP : 8;
    /* 0x00 bit 16 */ unsigned int p0 : 16;
    /* 0x04 */ unsigned int p1;
} tGS_PMODE; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned int INT : 1;
    /* 0x00 bit 1 */ unsigned int FFMD : 1;
    /* 0x00 bit 2 */ unsigned int DPMS : 2;
    /* 0x00 bit 4 */ unsigned int p0 : 28;
    /* 0x04 */ unsigned int p1;
} tGS_SMODE2; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned int FBP : 9;
    /* 0x00 bit 9 */ unsigned int FBW : 6;
    /* 0x00 bit 15 */ unsigned int PSM : 5;
    /* 0x00 bit 20 */ unsigned int p0 : 12;
    /* 0x04 bit 0 */ unsigned int DBX : 11;
    /* 0x04 bit 11 */ unsigned int DBY : 11;
    /* 0x04 bit 22 */ unsigned int p1 : 10;
} tGS_DISPFB2; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned int DX : 12;
    /* 0x00 bit 12 */ unsigned int DY : 11;
    /* 0x00 bit 23 */ unsigned int MAGH : 4;
    /* 0x00 bit 27 */ unsigned int MAGV : 2;
    /* 0x00 bit 29 */ unsigned int p0 : 3;
    /* 0x04 bit 0 */ unsigned int DW : 12;
    /* 0x04 bit 12 */ unsigned int DH : 11;
    /* 0x04 bit 23 */ unsigned int p1 : 9;
} tGS_DISPLAY2; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned int R : 8;
    /* 0x00 bit 8 */ unsigned int G : 8;
    /* 0x00 bit 16 */ unsigned int B : 8;
    /* 0x00 bit 24 */ unsigned int p0 : 8;
    /* 0x04 */ unsigned int p1;
} tGS_BGCOLOR; /* size 0x8 */

typedef struct {
    /* 0x00 */ tGS_PMODE pmode;
    /* 0x08 */ tGS_SMODE2 smode2;
    /* 0x10 */ tGS_DISPFB2 dispfb;
    /* 0x18 */ tGS_DISPLAY2 display;
    /* 0x20 */ tGS_BGCOLOR bgcolor;
} sceGsDispEnv; /* size 0x28 */

typedef struct {
    short sceGsInterMode;
    short sceGsOutMode;
    short sceGsFFMode;
    short sceGsVersion;
    volatile int (*sceGsVSCfunc)(int);
    int sceGsVSCid;
} sceGsGParam __attribute__((aligned(16))); /* size 0x10 */

typedef struct {
    /* 0x00 bit 0 */ unsigned long NLOOP : 15;
    /* 0x00 bit 15 */ unsigned long EOP : 1;
    /* 0x00 bit 16 */ unsigned long pad16 : 16;
    /* 0x00 bit 32 */ unsigned long id : 14;
    /* 0x00 bit 46 */ unsigned long PRE : 1;
    /* 0x00 bit 47 */ unsigned long PRIM : 11;
    /* 0x00 bit 58 */ unsigned long FLG : 2;
    /* 0x00 bit 60 */ unsigned long NREG : 4;
    /* 0x08 bit 0 */ unsigned long REGS0 : 4;
    /* 0x08 bit 4 */ unsigned long REGS1 : 4;
    /* 0x08 bit 8 */ unsigned long REGS2 : 4;
    /* 0x08 bit 12 */ unsigned long REGS3 : 4;
    /* 0x08 bit 16 */ unsigned long REGS4 : 4;
    /* 0x08 bit 20 */ unsigned long REGS5 : 4;
    /* 0x08 bit 24 */ unsigned long REGS6 : 4;
    /* 0x08 bit 28 */ unsigned long REGS7 : 4;
    /* 0x08 bit 32 */ unsigned long REGS8 : 4;
    /* 0x08 bit 36 */ unsigned long REGS9 : 4;
    /* 0x08 bit 40 */ unsigned long REGS10 : 4;
    /* 0x08 bit 44 */ unsigned long REGS11 : 4;
    /* 0x08 bit 48 */ unsigned long REGS12 : 4;
    /* 0x08 bit 52 */ unsigned long REGS13 : 4;
    /* 0x08 bit 56 */ unsigned long REGS14 : 4;
    /* 0x08 bit 60 */ unsigned long REGS15 : 4;
} sceGifTag; /* size 0x10 */

typedef union {
    unsigned long value;
    struct {
        /* 0x00 bit 0 */ unsigned long FBP : 9;
        /* 0x00 bit 9 */ unsigned long pad09 : 7;
        /* 0x00 bit 16 */ unsigned long FBW : 6;
        /* 0x00 bit 22 */ unsigned long pad22 : 2;
        /* 0x00 bit 24 */ unsigned long PSM : 6;
        /* 0x00 bit 30 */ unsigned long pad30 : 2;
        /* 0x00 bit 32 */ unsigned long FBMSK : 32;
    } bits;
} sceGsFrame; /* size 0x8 */
typedef struct {
    unsigned long value;
} sceGsZbuf;
typedef struct {
    /* 0x00 bit 0 */ unsigned long AC : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 63;
} sceGsPrmodecont; /* size 0x8 */
typedef struct {
    /* 0x00 bit 0 */ unsigned long CLAMP : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 63;
} sceGsColclamp; /* size 0x8 */
typedef struct {
    /* 0x00 bit 0 */ unsigned long DTHE : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 63;
} sceGsDthe; /* size 0x8 */
typedef struct {
    unsigned long value;
} sceGsTest;

typedef struct {
    /* 0x00 bit 0 */ unsigned long OFX : 16;
    /* 0x00 bit 16 */ unsigned long pad16 : 16;
    /* 0x00 bit 32 */ unsigned long OFY : 16;
    /* 0x00 bit 48 */ unsigned long pad48 : 16;
} sceGsXyoffset; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned long SCAX0 : 11;
    /* 0x00 bit 11 */ unsigned long pad11 : 5;
    /* 0x00 bit 16 */ unsigned long SCAX1 : 11;
    /* 0x00 bit 27 */ unsigned long pad27 : 5;
    /* 0x00 bit 32 */ unsigned long SCAY0 : 11;
    /* 0x00 bit 43 */ unsigned long pad43 : 5;
    /* 0x00 bit 48 */ unsigned long SCAY1 : 11;
    /* 0x00 bit 59 */ unsigned long pad59 : 5;
} sceGsScissor; /* size 0x8 */

typedef struct {
    /* 0x00 */ sceGsFrame frame1;
    /* 0x08 */ unsigned long frame1addr;
    /* 0x10 */ sceGsZbuf zbuf1;
    /* 0x18 */ long zbuf1addr;
    /* 0x20 */ sceGsXyoffset xyoffset1;
    /* 0x28 */ long xyoffset1addr;
    /* 0x30 */ sceGsScissor scissor1;
    /* 0x38 */ long scissor1addr;
    /* 0x40 */ sceGsPrmodecont prmodecont;
    /* 0x48 */ long prmodecontaddr;
    /* 0x50 */ sceGsColclamp colclamp;
    /* 0x58 */ long colclampaddr;
    /* 0x60 */ sceGsDthe dthe;
    /* 0x68 */ long dtheaddr;
    /* 0x70 */ sceGsTest test1;
    /* 0x78 */ long test1addr;
} sceGsDrawEnv1; /* size 0x80 */

typedef struct {
    /* 0x00 bit 0 */ unsigned long PRIM : 3;
    /* 0x00 bit 3 */ unsigned long IIP : 1;
    /* 0x00 bit 4 */ unsigned long TME : 1;
    /* 0x00 bit 5 */ unsigned long FGE : 1;
    /* 0x00 bit 6 */ unsigned long ABE : 1;
    /* 0x00 bit 7 */ unsigned long AA1 : 1;
    /* 0x00 bit 8 */ unsigned long FST : 1;
    /* 0x00 bit 9 */ unsigned long CTXT : 1;
    /* 0x00 bit 10 */ unsigned long FIX : 1;
    /* 0x00 bit 11 */ unsigned long pad11 : 53;
} sceGsPrim; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned int R : 8;
    /* 0x00 bit 8 */ unsigned int G : 8;
    /* 0x00 bit 16 */ unsigned int B : 8;
    /* 0x00 bit 24 */ unsigned int A : 8;
    /* 0x04 */ float Q;
} sceGsRgbaq; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned long X : 16;
    /* 0x00 bit 16 */ unsigned long Y : 16;
    /* 0x00 bit 32 */ unsigned long Z : 32;
} sceGsXyz; /* size 0x8 */

typedef struct {
    /* 0x00 */ sceGsTest testa;
    /* 0x08 */ long testaaddr;
    /* 0x10 */ sceGsPrim prim;
    /* 0x18 */ long primaddr;
    /* 0x20 */ sceGsRgbaq rgbaq;
    /* 0x28 */ long rgbaqaddr;
    /* 0x30 */ sceGsXyz xyz2a;
    /* 0x38 */ long xyz2aaddr;
    /* 0x40 */ sceGsXyz xyz2b;
    /* 0x48 */ long xyz2baddr;
    /* 0x50 */ sceGsTest testb;
    /* 0x58 */ long testbaddr;
} sceGsClear __attribute__((aligned(16))); /* size 0x60 */

typedef struct {
    /* 0x000 */ sceGsDispEnv disp[2];
    /* 0x050 */ sceGifTag giftag0;
    /* 0x060 */ sceGsDrawEnv1 draw0;
    /* 0x0E0 */ sceGsClear clear0;
    /* 0x140 */ sceGifTag giftag1;
    /* 0x150 */ sceGsDrawEnv1 draw1;
    /* 0x1D0 */ sceGsClear clear1;
} sceGsDBuff; /* size 0x230 */

typedef struct {
    /* 0x00 bit 0 */ unsigned long SBP : 14;
    /* 0x00 bit 14 */ unsigned long pad14 : 2;
    /* 0x00 bit 16 */ unsigned long SBW : 6;
    /* 0x00 bit 22 */ unsigned long pad22 : 2;
    /* 0x00 bit 24 */ unsigned long SPSM : 6;
    /* 0x00 bit 30 */ unsigned long pad30 : 2;
    /* 0x00 bit 32 */ unsigned long DBP : 14;
    /* 0x00 bit 46 */ unsigned long pad46 : 2;
    /* 0x00 bit 48 */ unsigned long DBW : 6;
    /* 0x00 bit 54 */ unsigned long pad54 : 2;
    /* 0x00 bit 56 */ unsigned long DPSM : 6;
    /* 0x00 bit 62 */ unsigned long pad62 : 2;
} sceGsBitbltbuf; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned long RRW : 12;
    /* 0x00 bit 12 */ unsigned long pad12 : 20;
    /* 0x00 bit 32 */ unsigned long RRH : 12;
    /* 0x00 bit 44 */ unsigned long pad44 : 20;
} sceGsTrxreg; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned long SSAX : 11;
    /* 0x00 bit 11 */ unsigned long pad11 : 5;
    /* 0x00 bit 16 */ unsigned long SSAY : 11;
    /* 0x00 bit 27 */ unsigned long pad27 : 5;
    /* 0x00 bit 32 */ unsigned long DSAX : 11;
    /* 0x00 bit 43 */ unsigned long pad43 : 5;
    /* 0x00 bit 48 */ unsigned long DSAY : 11;
    /* 0x00 bit 59 */ unsigned long DIR : 2;
    /* 0x00 bit 61 */ unsigned long pad61 : 3;
} sceGsTrxpos; /* size 0x8 */

typedef struct {
    /* 0x00 bit 0 */ unsigned long XDR : 2;
    /* 0x00 bit 2 */ unsigned long pad02 : 62;
} sceGsTrxdir; /* size 0x8 */

typedef struct {
    /* 0x00 */ sceGifTag giftag0;
    /* 0x10 */ sceGsBitbltbuf bitbltbuf;
    /* 0x18 */ long bitbltbufaddr;
    /* 0x20 */ sceGsTrxpos trxpos;
    /* 0x28 */ long trxposaddr;
    /* 0x30 */ sceGsTrxreg trxreg;
    /* 0x38 */ long trxregaddr;
    /* 0x40 */ sceGsTrxdir trxdir;
    /* 0x48 */ long trxdiraddr;
    /* 0x50 */ sceGifTag giftag1;
} sceGsLoadImage; /* size 0x60 */

sceGsGParam* sceGsGetGParam(void);
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
short sceGszbufaddr(short psm, short width, short height);
int sceGsSetDefDrawEnv(sceGsDrawEnv1* dp, short psm, short w, short h, short ztest, short zpsm);
void sceGsPutDispEnv(sceGsDispEnv* env);
int sceGsPutDrawEnv(sceGifTag* env);
int sceGsExecLoadImage(sceGsLoadImage* lp, u_long128* srcaddr);
int sceGsSetDefLoadImage(sceGsLoadImage* lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsSyncV(int mode);
int (*sceGsSyncVCallback(int (*func)(int)))(int);
int sceGsSwapDBuff(sceGsDBuff* db, int id);
int sceGsSetDefClear(
    sceGsClear* cp,
    short ztest,
    short x,
    short y,
    short w,
    short h,
    unsigned char r,
    unsigned char g,
    unsigned char b,
    unsigned char a,
    unsigned int z
);
void sceGsSetHalfOffset(sceGsDrawEnv1* draw, short centerx, short centery, short halfoff);

#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmask) \
    ((u_long)(fbp) | ((u_long)(fbw) << 16) | ((u_long)(psm) << 24) | ((u_long)(fbmask) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u_long)(scax0) | ((u_long)(scax1) << 16) | ((u_long)(scay0) << 32) | ((u_long)(scay1) << 48))
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u_long)(ate) | ((u_long)(atst) << 1) | ((u_long)(aref) << 4) | ((u_long)(afail) << 12) | ((u_long)(date) << 14) | ((u_long)(datm) << 15) \
     | ((u_long)(zte) << 16) | ((u_long)(ztst) << 17))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u_long)(zbp) | ((u_long)(psm) << 24) | ((u_long)(zmsk) << 32))

#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long)(sbp) | ((u_long)(sbw) << 16) | ((u_long)(spsm) << 24) | ((u_long)(dbp) << 32) | ((u_long)(dbw) << 48) | ((u_long)(dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long)(ssax) | ((u_long)(ssay) << 16) | ((u_long)(dsax) << 32) | ((u_long)(dsay) << 48) | ((u_long)(dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long)(rrw) | ((u_long)(rrh) << 32))

#define SCE_GS_SET_RGBAQ(r, g, b, a, q) ((u_long)(r) | ((u_long)(g) << 8) | ((u_long)(b) << 16) | ((u_long)(a) << 24) | ((u_long)(q) << 32))
#define SCE_GS_SET_XYZ(x, y, z) ((u_long)(x) | ((u_long)(y) << 16) | ((u_long)(z) << 32))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u_long)(ofx) | ((u_long)(ofy) << 32))

#endif
