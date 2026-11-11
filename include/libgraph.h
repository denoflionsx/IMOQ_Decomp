#ifndef LIBGRAPH_H
#define LIBGRAPH_H

#include "eetypes.h"

// GS register packing macros from the SDK's libgraph.h.
#define SCE_GS_SET_ALPHA(a, b, c, d, fix) \
    ((u_long)(a) | ((u_long)(b) << 2) | ((u_long)(c) << 4) | ((u_long)(d) << 6) | ((u_long)(fix) << 32))
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u_long)(wms) | ((u_long)(wmt) << 2) | ((u_long)(minu) << 4) | ((u_long)(maxu) << 14) | ((u_long)(minv) << 24) | ((u_long)(maxv) << 34))
#define SCE_GS_SET_FBA(fba) ((u_long)(fba))
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmask) \
    ((u_long)(fbp) | ((u_long)(fbw) << 16) | ((u_long)(psm) << 24) | ((u_long)(fbmask) << 32))
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u_long)(r) | ((u_long)(g) << 8) | ((u_long)(b) << 16) | ((u_long)(a) << 24) | ((u_long)(q) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u_long)(scax0) | ((u_long)(scax1) << 16) | ((u_long)(scay0) << 32) | ((u_long)(scay1) << 48))
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u_long)(ate) | ((u_long)(atst) << 1) | ((u_long)(aref) << 4) | ((u_long)(afail) << 12) | ((u_long)(date) << 14) | ((u_long)(datm) << 15) \
     | ((u_long)(zte) << 16) | ((u_long)(ztst) << 17))
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long)(tbp) | ((u_long)(tbw) << 14) | ((u_long)(psm) << 20) | ((u_long)(tw) << 26) | ((u_long)(th) << 30) | ((u_long)(tcc) << 34) \
     | ((u_long)(tfx) << 35) | ((u_long)(cbp) << 37) | ((u_long)(cpsm) << 51) | ((u_long)(csm) << 55) | ((u_long)(csa) << 56) | ((u_long)(cld) << 61))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u_long)(lcm) | ((u_long)(mxl) << 2) | ((u_long)(mmag) << 5) | ((u_long)(mmin) << 6) | ((u_long)(mtba) << 9) | ((u_long)(l) << 19) | ((u_long)(k) << 32))
#define SCE_GS_SET_TEXA(ta0, aem, ta1) ((u_long)(ta0) | ((u_long)(aem) << 15) | ((u_long)(ta1) << 32))
#define SCE_GS_SET_UV(u, v) ((u_long)(u) | ((u_long)(v) << 16))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u_long)(ofx) | ((u_long)(ofy) << 32))
#define SCE_GS_SET_XYZ(x, y, z) ((u_long)(x) | ((u_long)(y) << 16) | ((u_long)(z) << 32))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u_long)(zbp) | ((u_long)(psm) << 24) | ((u_long)(zmsk) << 32))

class sceGsClamp {
public:
    /* 0x00 bit 0 */ unsigned long WMS : 2;
    /* 0x00 bit 2 */ unsigned long WMT : 2;
    /* 0x00 bit 4 */ unsigned long MINU : 10;
    /* 0x00 bit 14 */ unsigned long MAXU : 10;
    /* 0x00 bit 24 */ unsigned long MINV : 10;
    /* 0x00 bit 34 */ unsigned long MAXV : 10;
    /* 0x00 bit 44 */ unsigned long pad44 : 20;
}; /* size 0x8 */

class sceGsTex0 {
public:
    /* 0x00 bit 0 */ unsigned long TBP0 : 14;
    /* 0x00 bit 14 */ unsigned long TBW : 6;
    /* 0x00 bit 20 */ unsigned long PSM : 6;
    /* 0x00 bit 26 */ unsigned long TW : 4;
    /* 0x00 bit 30 */ unsigned long TH : 4;
    /* 0x00 bit 34 */ unsigned long TCC : 1;
    /* 0x00 bit 35 */ unsigned long TFX : 2;
    /* 0x00 bit 37 */ unsigned long CBP : 14;
    /* 0x00 bit 51 */ unsigned long CPSM : 4;
    /* 0x00 bit 55 */ unsigned long CSM : 1;
    /* 0x00 bit 56 */ unsigned long CSA : 5;
    /* 0x00 bit 61 */ unsigned long CLD : 3;
}; /* size 0x8 */
typedef char check_size_sceGsTex0[sizeof(sceGsTex0) == 0x8 ? 1 : -1];

class sceGsTex1 {
public:
    /* 0x00 bit 0 */ unsigned long LCM : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 1;
    /* 0x00 bit 2 */ unsigned long MXL : 3;
    /* 0x00 bit 5 */ unsigned long MMAG : 1;
    /* 0x00 bit 6 */ unsigned long MMIN : 3;
    /* 0x00 bit 9 */ unsigned long MTBA : 1;
    /* 0x00 bit 10 */ unsigned long pad10 : 9;
    /* 0x00 bit 19 */ unsigned long L : 2;
    /* 0x00 bit 21 */ unsigned long pad21 : 11;
    /* 0x00 bit 32 */ unsigned long K : 12;
    /* 0x00 bit 44 */ unsigned long pad44 : 20;
}; /* size 0x8 */
typedef char check_size_sceGsTex1[sizeof(sceGsTex1) == 0x8 ? 1 : -1];

class tGS_PMODE {
public:
    /* 0x00 bit 0 */ unsigned int EN1 : 1;
    /* 0x00 bit 1 */ unsigned int EN2 : 1;
    /* 0x00 bit 2 */ unsigned int CRTMD : 3;
    /* 0x00 bit 5 */ unsigned int MMOD : 1;
    /* 0x00 bit 6 */ unsigned int AMOD : 1;
    /* 0x00 bit 7 */ unsigned int SLBG : 1;
    /* 0x00 bit 8 */ unsigned int ALP : 8;
    /* 0x00 bit 16 */ unsigned int p0 : 16;
    /* 0x04 */ unsigned int p1;
}; /* size 0x8 */
typedef char check_size_tGS_PMODE[sizeof(tGS_PMODE) == 0x8 ? 1 : -1];

class tGS_SMODE2 {
public:
    /* 0x00 bit 0 */ unsigned int INT : 1;
    /* 0x00 bit 1 */ unsigned int FFMD : 1;
    /* 0x00 bit 2 */ unsigned int DPMS : 2;
    /* 0x00 bit 4 */ unsigned int p0 : 28;
    /* 0x04 */ unsigned int p1;
}; /* size 0x8 */
typedef char check_size_tGS_SMODE2[sizeof(tGS_SMODE2) == 0x8 ? 1 : -1];

class tGS_DISPFB2 {
public:
    /* 0x00 bit 0 */ unsigned int FBP : 9;
    /* 0x00 bit 9 */ unsigned int FBW : 6;
    /* 0x00 bit 15 */ unsigned int PSM : 5;
    /* 0x00 bit 20 */ unsigned int p0 : 12;
    /* 0x04 bit 0 */ unsigned int DBX : 11;
    /* 0x04 bit 11 */ unsigned int DBY : 11;
    /* 0x04 bit 22 */ unsigned int p1 : 10;
}; /* size 0x8 */
typedef char check_size_tGS_DISPFB2[sizeof(tGS_DISPFB2) == 0x8 ? 1 : -1];

class tGS_DISPLAY2 {
public:
    /* 0x00 bit 0 */ unsigned int DX : 12;
    /* 0x00 bit 12 */ unsigned int DY : 11;
    /* 0x00 bit 23 */ unsigned int MAGH : 4;
    /* 0x00 bit 27 */ unsigned int MAGV : 2;
    /* 0x00 bit 29 */ unsigned int p0 : 3;
    /* 0x04 bit 0 */ unsigned int DW : 12;
    /* 0x04 bit 12 */ unsigned int DH : 11;
    /* 0x04 bit 23 */ unsigned int p1 : 9;
}; /* size 0x8 */
typedef char check_size_tGS_DISPLAY2[sizeof(tGS_DISPLAY2) == 0x8 ? 1 : -1];

class tGS_BGCOLOR {
public:
    /* 0x00 bit 0 */ unsigned int R : 8;
    /* 0x00 bit 8 */ unsigned int G : 8;
    /* 0x00 bit 16 */ unsigned int B : 8;
    /* 0x00 bit 24 */ unsigned int p0 : 8;
    /* 0x04 */ unsigned int p1;
}; /* size 0x8 */
typedef char check_size_tGS_BGCOLOR[sizeof(tGS_BGCOLOR) == 0x8 ? 1 : -1];

class sceGsDispEnv {
public:
    /* 0x00 */ tGS_PMODE pmode;
    /* 0x08 */ tGS_SMODE2 smode2;
    /* 0x10 */ tGS_DISPFB2 dispfb;
    /* 0x18 */ tGS_DISPLAY2 display;
    /* 0x20 */ tGS_BGCOLOR bgcolor;
}; /* size 0x28 */
typedef char check_size_sceGsDispEnv[sizeof(sceGsDispEnv) == 0x28 ? 1 : -1];

class sceGifTag {
public:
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
}; /* size 0x10 */
typedef char check_size_sceGifTag[sizeof(sceGifTag) == 0x10 ? 1 : -1];

class sceGsFrame {
public:
    /* 0x00 bit 0 */ unsigned long FBP : 9;
    /* 0x00 bit 9 */ unsigned long pad09 : 7;
    /* 0x00 bit 16 */ unsigned long FBW : 6;
    /* 0x00 bit 22 */ unsigned long pad22 : 2;
    /* 0x00 bit 24 */ unsigned long PSM : 6;
    /* 0x00 bit 30 */ unsigned long pad30 : 2;
    /* 0x00 bit 32 */ unsigned long FBMSK : 32;
}; /* size 0x8 */
typedef char check_size_sceGsFrame[sizeof(sceGsFrame) == 0x8 ? 1 : -1];

class sceGsZbuf {
public:
    /* 0x00 bit 0 */ unsigned long ZBP : 9;
    /* 0x00 bit 9 */ unsigned long pad09 : 15;
    /* 0x00 bit 24 */ unsigned long PSM : 4;
    /* 0x00 bit 28 */ unsigned long pad28 : 4;
    /* 0x00 bit 32 */ unsigned long ZMSK : 1;
    /* 0x00 bit 33 */ unsigned long pad33 : 31;
}; /* size 0x8 */
typedef char check_size_sceGsZbuf[sizeof(sceGsZbuf) == 0x8 ? 1 : -1];

class sceGsXyoffset {
public:
    /* 0x00 bit 0 */ unsigned long OFX : 16;
    /* 0x00 bit 16 */ unsigned long pad16 : 16;
    /* 0x00 bit 32 */ unsigned long OFY : 16;
    /* 0x00 bit 48 */ unsigned long pad48 : 16;
}; /* size 0x8 */
typedef char check_size_sceGsXyoffset[sizeof(sceGsXyoffset) == 0x8 ? 1 : -1];

class sceGsScissor {
public:
    /* 0x00 bit 0 */ unsigned long SCAX0 : 11;
    /* 0x00 bit 11 */ unsigned long pad11 : 5;
    /* 0x00 bit 16 */ unsigned long SCAX1 : 11;
    /* 0x00 bit 27 */ unsigned long pad27 : 5;
    /* 0x00 bit 32 */ unsigned long SCAY0 : 11;
    /* 0x00 bit 43 */ unsigned long pad43 : 5;
    /* 0x00 bit 48 */ unsigned long SCAY1 : 11;
    /* 0x00 bit 59 */ unsigned long pad59 : 5;
}; /* size 0x8 */
typedef char check_size_sceGsScissor[sizeof(sceGsScissor) == 0x8 ? 1 : -1];

class sceGsPrmodecont {
public:
    /* 0x00 bit 0 */ unsigned long AC : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 63;
}; /* size 0x8 */
typedef char check_size_sceGsPrmodecont[sizeof(sceGsPrmodecont) == 0x8 ? 1 : -1];

class sceGsColclamp {
public:
    /* 0x00 bit 0 */ unsigned long CLAMP : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 63;
}; /* size 0x8 */
typedef char check_size_sceGsColclamp[sizeof(sceGsColclamp) == 0x8 ? 1 : -1];

class sceGsDthe {
public:
    /* 0x00 bit 0 */ unsigned long DTHE : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 63;
}; /* size 0x8 */
typedef char check_size_sceGsDthe[sizeof(sceGsDthe) == 0x8 ? 1 : -1];

class sceGsTest {
public:
    /* 0x00 bit 0 */ unsigned long ATE : 1;
    /* 0x00 bit 1 */ unsigned long ATST : 3;
    /* 0x00 bit 4 */ unsigned long AREF : 8;
    /* 0x00 bit 12 */ unsigned long AFAIL : 2;
    /* 0x00 bit 14 */ unsigned long DATE : 1;
    /* 0x00 bit 15 */ unsigned long DATM : 1;
    /* 0x00 bit 16 */ unsigned long ZTE : 1;
    /* 0x00 bit 17 */ unsigned long ZTST : 2;
    /* 0x00 bit 19 */ unsigned long pad19 : 45;
}; /* size 0x8 */
typedef char check_size_sceGsTest[sizeof(sceGsTest) == 0x8 ? 1 : -1];

class sceGsDrawEnv1 {
public:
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
}; /* size 0x80 */
typedef char check_size_sceGsDrawEnv1[sizeof(sceGsDrawEnv1) == 0x80 ? 1 : -1];

class sceGsPrim {
public:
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
}; /* size 0x8 */
typedef char check_size_sceGsPrim[sizeof(sceGsPrim) == 0x8 ? 1 : -1];

class sceGsRgbaq {
public:
    /* 0x00 bit 0 */ unsigned int R : 8;
    /* 0x00 bit 8 */ unsigned int G : 8;
    /* 0x00 bit 16 */ unsigned int B : 8;
    /* 0x00 bit 24 */ unsigned int A : 8;
    /* 0x04 */ float Q;
}; /* size 0x8 */
typedef char check_size_sceGsRgbaq[sizeof(sceGsRgbaq) == 0x8 ? 1 : -1];

class sceGsXyz {
public:
    /* 0x00 bit 0 */ unsigned long X : 16;
    /* 0x00 bit 16 */ unsigned long Y : 16;
    /* 0x00 bit 32 */ unsigned long Z : 32;
}; /* size 0x8 */
typedef char check_size_sceGsXyz[sizeof(sceGsXyz) == 0x8 ? 1 : -1];

class sceGsClear {
public:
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
}; /* size 0x60 */
typedef char check_size_sceGsClear[sizeof(sceGsClear) == 0x60 ? 1 : -1];

class sceGsDBuff {
public:
    /* 0x00 */ sceGsDispEnv disp[2];
    /* 0x50 */ sceGifTag giftag0;
    /* 0x60 */ sceGsDrawEnv1 draw0;
    /* 0xE0 */ sceGsClear clear0;
    /* 0x140 */ sceGifTag giftag1;
    /* 0x150 */ sceGsDrawEnv1 draw1;
    /* 0x1D0 */ sceGsClear clear1;
}; /* size 0x230 */
typedef char check_size_sceGsDBuff[sizeof(sceGsDBuff) == 0x230 ? 1 : -1];

class tGS_DISPLAY1 {
public:
    /* 0x00 bit 0 */ unsigned int DX : 12;
    /* 0x00 bit 12 */ unsigned int DY : 11;
    /* 0x00 bit 23 */ unsigned int MAGH : 4;
    /* 0x00 bit 27 */ unsigned int MAGV : 2;
    /* 0x00 bit 29 */ unsigned int p0 : 3;
    /* 0x04 bit 0 */ unsigned int DW : 12;
    /* 0x04 bit 12 */ unsigned int DH : 11;
    /* 0x04 bit 23 */ unsigned int p1 : 9;
}; /* size 0x8 */
typedef char check_size_tGS_DISPLAY1[sizeof(tGS_DISPLAY1) == 0x8 ? 1 : -1];

class tGS_DISPFB1 {
public:
    /* 0x00 bit 0 */ unsigned int FBP : 9;
    /* 0x00 bit 9 */ unsigned int FBW : 6;
    /* 0x00 bit 15 */ unsigned int PSM : 5;
    /* 0x00 bit 20 */ unsigned int p0 : 12;
    /* 0x04 bit 0 */ unsigned int DBX : 11;
    /* 0x04 bit 11 */ unsigned int DBY : 11;
    /* 0x04 bit 22 */ unsigned int p1 : 10;
}; /* size 0x8 */
typedef char check_size_tGS_DISPFB1[sizeof(tGS_DISPFB1) == 0x8 ? 1 : -1];

class sceGsAlpha {
public:
    /* 0x00 bit 0 */ unsigned long A : 2;
    /* 0x00 bit 2 */ unsigned long B : 2;
    /* 0x00 bit 4 */ unsigned long C : 2;
    /* 0x00 bit 6 */ unsigned long D : 2;
    /* 0x00 bit 8 */ unsigned long pad8 : 24;
    /* 0x00 bit 32 */ unsigned long FIX : 8;
    /* 0x00 bit 40 */ unsigned long pad40 : 24;
}; /* size 0x8 */
typedef char check_size_sceGsAlpha[sizeof(sceGsAlpha) == 0x8 ? 1 : -1];

class sceGsBitbltbuf {
public:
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
}; /* size 0x8 */
typedef char check_size_sceGsBitbltbuf[sizeof(sceGsBitbltbuf) == 0x8 ? 1 : -1];

class sceGsTrxreg {
public:
    /* 0x00 bit 0 */ unsigned long RRW : 12;
    /* 0x00 bit 12 */ unsigned long pad12 : 20;
    /* 0x00 bit 32 */ unsigned long RRH : 12;
    /* 0x00 bit 44 */ unsigned long pad44 : 20;
}; /* size 0x8 */
typedef char check_size_sceGsTrxreg[sizeof(sceGsTrxreg) == 0x8 ? 1 : -1];

class sceGsTrxpos {
public:
    /* 0x00 bit 0 */ unsigned long SSAX : 11;
    /* 0x00 bit 11 */ unsigned long pad11 : 5;
    /* 0x00 bit 16 */ unsigned long SSAY : 11;
    /* 0x00 bit 27 */ unsigned long pad27 : 5;
    /* 0x00 bit 32 */ unsigned long DSAX : 11;
    /* 0x00 bit 43 */ unsigned long pad43 : 5;
    /* 0x00 bit 48 */ unsigned long DSAY : 11;
    /* 0x00 bit 59 */ unsigned long DIR : 2;
    /* 0x00 bit 61 */ unsigned long pad61 : 3;
}; /* size 0x8 */
typedef char check_size_sceGsTrxpos[sizeof(sceGsTrxpos) == 0x8 ? 1 : -1];

class sceGsTrxdir {
public:
    /* 0x00 bit 0 */ unsigned long XDR : 2;
    /* 0x00 bit 2 */ unsigned long pad02 : 62;
}; /* size 0x8 */
typedef char check_size_sceGsTrxdir[sizeof(sceGsTrxdir) == 0x8 ? 1 : -1];

class sceGsLoadImage {
public:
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
}; /* size 0x60 */
typedef char check_size_sceGsLoadImage[sizeof(sceGsLoadImage) == 0x60 ? 1 : -1];

class sceGsPabe {
public:
    /* 0x00 bit 0 */ unsigned long PABE : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 63;
}; /* size 0x8 */
typedef char check_size_sceGsPabe[sizeof(sceGsPabe) == 0x8 ? 1 : -1];

class sceGsFba {
public:
    /* 0x00 bit 0 */ unsigned long FBA : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 63;
}; /* size 0x8 */
typedef char check_size_sceGsFba[sizeof(sceGsFba) == 0x8 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif
int sceGsSetDefLoadImage(sceGsLoadImage* lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage* lp, u_long128* srcaddr);
int sceGsSyncV(int mode);
int (*sceGsSyncVCallback(int (*func)(int)))(int);
int sceGsSyncPath(int mode, unsigned short timeout);
void sceGsResetPath(void);
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
void sceGsSetDefDBuff(sceGsDBuff* dp, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuff(sceGsDBuff* db, int id);
void sceGsSetHalfOffset(sceGsDrawEnv1* draw, short centerx, short centery, short halfoff);
#ifdef __cplusplus
}
#endif

#endif
