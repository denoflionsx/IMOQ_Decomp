#line 2 "include/libgraph.h"
#ifndef LIBGRAPH_H
#define LIBGRAPH_H

#include "eetypes.h"

#define SCE_GS_PSMT8 0x13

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

class sceGsTex0 {
public:
    /* 0x00 bit 0 */ ulong TBP0 : 14;
    /* 0x00 bit 14 */ ulong TBW : 6;
    /* 0x00 bit 20 */ ulong PSM : 6;
    /* 0x00 bit 26 */ ulong TW : 4;
    /* 0x00 bit 30 */ ulong TH : 4;
    /* 0x00 bit 34 */ ulong TCC : 1;
    /* 0x00 bit 35 */ ulong TFX : 2;
    /* 0x00 bit 37 */ ulong CBP : 14;
    /* 0x00 bit 51 */ ulong CPSM : 4;
    /* 0x00 bit 55 */ ulong CSM : 1;
    /* 0x00 bit 56 */ ulong CSA : 5;
    /* 0x00 bit 61 */ ulong CLD : 3;
}; /* size 0x8 */
typedef char check_size_sceGsTex0[sizeof(sceGsTex0) == 0x8 ? 1 : -1];

class sceGsTex1 {
public:
    /* 0x00 bit 0 */ ulong LCM : 1;
    /* 0x00 bit 1 */ ulong pad01 : 1;
    /* 0x00 bit 2 */ ulong MXL : 3;
    /* 0x00 bit 5 */ ulong MMAG : 1;
    /* 0x00 bit 6 */ ulong MMIN : 3;
    /* 0x00 bit 9 */ ulong MTBA : 1;
    /* 0x00 bit 10 */ ulong pad10 : 9;
    /* 0x00 bit 19 */ ulong L : 2;
    /* 0x00 bit 21 */ ulong pad21 : 11;
    /* 0x00 bit 32 */ ulong K : 12;
    /* 0x00 bit 44 */ ulong pad44 : 20;
}; /* size 0x8 */
typedef char check_size_sceGsTex1[sizeof(sceGsTex1) == 0x8 ? 1 : -1];

class sceGsMiptbp1 {
public:
    /* 0x00 bit 0 */ ulong TBP1 : 14;
    /* 0x00 bit 14 */ ulong TBW1 : 6;
    /* 0x00 bit 20 */ ulong TBP2 : 14;
    /* 0x00 bit 34 */ ulong TBW2 : 6;
    /* 0x00 bit 40 */ ulong TBP3 : 14;
    /* 0x00 bit 54 */ ulong TBW3 : 6;
    /* 0x00 bit 60 */ ulong pad60 : 4;
}; /* size 0x8 */
typedef char check_size_sceGsMiptbp1[sizeof(sceGsMiptbp1) == 0x8 ? 1 : -1];

class sceGsClamp {
public:
    /* 0x00 bit 0 */ ulong WMS : 2;
    /* 0x00 bit 2 */ ulong WMT : 2;
    /* 0x00 bit 4 */ ulong MINU : 10;
    /* 0x00 bit 14 */ ulong MAXU : 10;
    /* 0x00 bit 24 */ ulong MINV : 10;
    /* 0x00 bit 34 */ ulong MAXV : 10;
    /* 0x00 bit 44 */ ulong pad44 : 20;
}; /* size 0x8 */
typedef char check_size_sceGsClamp[sizeof(sceGsClamp) == 0x8 ? 1 : -1];

class sceGsTexflush {
public:
    /* 0x00 */ ulong pad00;
}; /* size 0x8 */

class sceGsFogcol {
public:
    /* 0x00 bit 0 */ ulong FCR : 8;
    /* 0x00 bit 8 */ ulong FCG : 8;
    /* 0x00 bit 16 */ ulong FCB : 8;
    /* 0x00 bit 24 */ ulong pad24 : 40;
}; /* size 0x8 */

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
    /* 0x00 bit 0 */ ulong NLOOP : 15;
    /* 0x00 bit 15 */ ulong EOP : 1;
    /* 0x00 bit 16 */ ulong pad16 : 16;
    /* 0x00 bit 32 */ ulong id : 14;
    /* 0x00 bit 46 */ ulong PRE : 1;
    /* 0x00 bit 47 */ ulong PRIM : 11;
    /* 0x00 bit 58 */ ulong FLG : 2;
    /* 0x00 bit 60 */ ulong NREG : 4;
    /* 0x08 bit 0 */ ulong REGS0 : 4;
    /* 0x08 bit 4 */ ulong REGS1 : 4;
    /* 0x08 bit 8 */ ulong REGS2 : 4;
    /* 0x08 bit 12 */ ulong REGS3 : 4;
    /* 0x08 bit 16 */ ulong REGS4 : 4;
    /* 0x08 bit 20 */ ulong REGS5 : 4;
    /* 0x08 bit 24 */ ulong REGS6 : 4;
    /* 0x08 bit 28 */ ulong REGS7 : 4;
    /* 0x08 bit 32 */ ulong REGS8 : 4;
    /* 0x08 bit 36 */ ulong REGS9 : 4;
    /* 0x08 bit 40 */ ulong REGS10 : 4;
    /* 0x08 bit 44 */ ulong REGS11 : 4;
    /* 0x08 bit 48 */ ulong REGS12 : 4;
    /* 0x08 bit 52 */ ulong REGS13 : 4;
    /* 0x08 bit 56 */ ulong REGS14 : 4;
    /* 0x08 bit 60 */ ulong REGS15 : 4;
}; /* size 0x10 */
typedef char check_size_sceGifTag[sizeof(sceGifTag) == 0x10 ? 1 : -1];

class sceGsFrame {
public:
    /* 0x00 bit 0 */ ulong FBP : 9;
    /* 0x00 bit 9 */ ulong pad09 : 7;
    /* 0x00 bit 16 */ ulong FBW : 6;
    /* 0x00 bit 22 */ ulong pad22 : 2;
    /* 0x00 bit 24 */ ulong PSM : 6;
    /* 0x00 bit 30 */ ulong pad30 : 2;
    /* 0x00 bit 32 */ ulong FBMSK : 32;
}; /* size 0x8 */
typedef char check_size_sceGsFrame[sizeof(sceGsFrame) == 0x8 ? 1 : -1];

class sceGsZbuf {
public:
    /* 0x00 bit 0 */ ulong ZBP : 9;
    /* 0x00 bit 9 */ ulong pad09 : 15;
    /* 0x00 bit 24 */ ulong PSM : 4;
    /* 0x00 bit 28 */ ulong pad28 : 4;
    /* 0x00 bit 32 */ ulong ZMSK : 1;
    /* 0x00 bit 33 */ ulong pad33 : 31;
}; /* size 0x8 */
typedef char check_size_sceGsZbuf[sizeof(sceGsZbuf) == 0x8 ? 1 : -1];

class sceGsXyoffset {
public:
    /* 0x00 bit 0 */ ulong OFX : 16;
    /* 0x00 bit 16 */ ulong pad16 : 16;
    /* 0x00 bit 32 */ ulong OFY : 16;
    /* 0x00 bit 48 */ ulong pad48 : 16;
}; /* size 0x8 */
typedef char check_size_sceGsXyoffset[sizeof(sceGsXyoffset) == 0x8 ? 1 : -1];

class sceGsScissor {
public:
    /* 0x00 bit 0 */ ulong SCAX0 : 11;
    /* 0x00 bit 11 */ ulong pad11 : 5;
    /* 0x00 bit 16 */ ulong SCAX1 : 11;
    /* 0x00 bit 27 */ ulong pad27 : 5;
    /* 0x00 bit 32 */ ulong SCAY0 : 11;
    /* 0x00 bit 43 */ ulong pad43 : 5;
    /* 0x00 bit 48 */ ulong SCAY1 : 11;
    /* 0x00 bit 59 */ ulong pad59 : 5;
}; /* size 0x8 */
typedef char check_size_sceGsScissor[sizeof(sceGsScissor) == 0x8 ? 1 : -1];

class sceGsPrmodecont {
public:
    /* 0x00 bit 0 */ ulong AC : 1;
    /* 0x00 bit 1 */ ulong pad01 : 63;
}; /* size 0x8 */
typedef char check_size_sceGsPrmodecont[sizeof(sceGsPrmodecont) == 0x8 ? 1 : -1];

class sceGsColclamp {
public:
    /* 0x00 bit 0 */ ulong CLAMP : 1;
    /* 0x00 bit 1 */ ulong pad01 : 63;
}; /* size 0x8 */
typedef char check_size_sceGsColclamp[sizeof(sceGsColclamp) == 0x8 ? 1 : -1];

class sceGsDthe {
public:
    /* 0x00 bit 0 */ ulong DTHE : 1;
    /* 0x00 bit 1 */ ulong pad01 : 63;
}; /* size 0x8 */
typedef char check_size_sceGsDthe[sizeof(sceGsDthe) == 0x8 ? 1 : -1];

class sceGsTest {
public:
    /* 0x00 bit 0 */ ulong ATE : 1;
    /* 0x00 bit 1 */ ulong ATST : 3;
    /* 0x00 bit 4 */ ulong AREF : 8;
    /* 0x00 bit 12 */ ulong AFAIL : 2;
    /* 0x00 bit 14 */ ulong DATE : 1;
    /* 0x00 bit 15 */ ulong DATM : 1;
    /* 0x00 bit 16 */ ulong ZTE : 1;
    /* 0x00 bit 17 */ ulong ZTST : 2;
    /* 0x00 bit 19 */ ulong pad19 : 45;
}; /* size 0x8 */
typedef char check_size_sceGsTest[sizeof(sceGsTest) == 0x8 ? 1 : -1];

class sceGsDrawEnv1 {
public:
    /* 0x00 */ sceGsFrame frame1;
    /* 0x08 */ ulong frame1addr;
    /* 0x10 */ sceGsZbuf zbuf1;
    /* 0x18 */ slong zbuf1addr;
    /* 0x20 */ sceGsXyoffset xyoffset1;
    /* 0x28 */ slong xyoffset1addr;
    /* 0x30 */ sceGsScissor scissor1;
    /* 0x38 */ slong scissor1addr;
    /* 0x40 */ sceGsPrmodecont prmodecont;
    /* 0x48 */ slong prmodecontaddr;
    /* 0x50 */ sceGsColclamp colclamp;
    /* 0x58 */ slong colclampaddr;
    /* 0x60 */ sceGsDthe dthe;
    /* 0x68 */ slong dtheaddr;
    /* 0x70 */ sceGsTest test1;
    /* 0x78 */ slong test1addr;
}; /* size 0x80 */
typedef char check_size_sceGsDrawEnv1[sizeof(sceGsDrawEnv1) == 0x80 ? 1 : -1];

class sceGsPrim {
public:
    /* 0x00 bit 0 */ ulong PRIM : 3;
    /* 0x00 bit 3 */ ulong IIP : 1;
    /* 0x00 bit 4 */ ulong TME : 1;
    /* 0x00 bit 5 */ ulong FGE : 1;
    /* 0x00 bit 6 */ ulong ABE : 1;
    /* 0x00 bit 7 */ ulong AA1 : 1;
    /* 0x00 bit 8 */ ulong FST : 1;
    /* 0x00 bit 9 */ ulong CTXT : 1;
    /* 0x00 bit 10 */ ulong FIX : 1;
    /* 0x00 bit 11 */ ulong pad11 : 53;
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
    /* 0x00 bit 0 */ ulong X : 16;
    /* 0x00 bit 16 */ ulong Y : 16;
    /* 0x00 bit 32 */ ulong Z : 32;
}; /* size 0x8 */
typedef char check_size_sceGsXyz[sizeof(sceGsXyz) == 0x8 ? 1 : -1];

class sceGsClear {
public:
    /* 0x00 */ sceGsTest testa;
    /* 0x08 */ slong testaaddr;
    /* 0x10 */ sceGsPrim prim;
    /* 0x18 */ slong primaddr;
    /* 0x20 */ sceGsRgbaq rgbaq;
    /* 0x28 */ slong rgbaqaddr;
    /* 0x30 */ sceGsXyz xyz2a;
    /* 0x38 */ slong xyz2aaddr;
    /* 0x40 */ sceGsXyz xyz2b;
    /* 0x48 */ slong xyz2baddr;
    /* 0x50 */ sceGsTest testb;
    /* 0x58 */ slong testbaddr;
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
    /* 0x00 bit 0 */ ulong A : 2;
    /* 0x00 bit 2 */ ulong B : 2;
    /* 0x00 bit 4 */ ulong C : 2;
    /* 0x00 bit 6 */ ulong D : 2;
    /* 0x00 bit 8 */ ulong pad8 : 24;
    /* 0x00 bit 32 */ ulong FIX : 8;
    /* 0x00 bit 40 */ ulong pad40 : 24;
}; /* size 0x8 */
typedef char check_size_sceGsAlpha[sizeof(sceGsAlpha) == 0x8 ? 1 : -1];

class sceGsBitbltbuf {
public:
    /* 0x00 bit 0 */ ulong SBP : 14;
    /* 0x00 bit 14 */ ulong pad14 : 2;
    /* 0x00 bit 16 */ ulong SBW : 6;
    /* 0x00 bit 22 */ ulong pad22 : 2;
    /* 0x00 bit 24 */ ulong SPSM : 6;
    /* 0x00 bit 30 */ ulong pad30 : 2;
    /* 0x00 bit 32 */ ulong DBP : 14;
    /* 0x00 bit 46 */ ulong pad46 : 2;
    /* 0x00 bit 48 */ ulong DBW : 6;
    /* 0x00 bit 54 */ ulong pad54 : 2;
    /* 0x00 bit 56 */ ulong DPSM : 6;
    /* 0x00 bit 62 */ ulong pad62 : 2;
}; /* size 0x8 */
typedef char check_size_sceGsBitbltbuf[sizeof(sceGsBitbltbuf) == 0x8 ? 1 : -1];

class sceGsTrxreg {
public:
    /* 0x00 bit 0 */ ulong RRW : 12;
    /* 0x00 bit 12 */ ulong pad12 : 20;
    /* 0x00 bit 32 */ ulong RRH : 12;
    /* 0x00 bit 44 */ ulong pad44 : 20;
}; /* size 0x8 */
typedef char check_size_sceGsTrxreg[sizeof(sceGsTrxreg) == 0x8 ? 1 : -1];

class sceGsTrxpos {
public:
    /* 0x00 bit 0 */ ulong SSAX : 11;
    /* 0x00 bit 11 */ ulong pad11 : 5;
    /* 0x00 bit 16 */ ulong SSAY : 11;
    /* 0x00 bit 27 */ ulong pad27 : 5;
    /* 0x00 bit 32 */ ulong DSAX : 11;
    /* 0x00 bit 43 */ ulong pad43 : 5;
    /* 0x00 bit 48 */ ulong DSAY : 11;
    /* 0x00 bit 59 */ ulong DIR : 2;
    /* 0x00 bit 61 */ ulong pad61 : 3;
}; /* size 0x8 */
typedef char check_size_sceGsTrxpos[sizeof(sceGsTrxpos) == 0x8 ? 1 : -1];

class sceGsTrxdir {
public:
    /* 0x00 bit 0 */ ulong XDR : 2;
    /* 0x00 bit 2 */ ulong pad02 : 62;
}; /* size 0x8 */
typedef char check_size_sceGsTrxdir[sizeof(sceGsTrxdir) == 0x8 ? 1 : -1];

class sceGsLoadImage {
public:
    /* 0x00 */ sceGifTag giftag0;
    /* 0x10 */ sceGsBitbltbuf bitbltbuf;
    /* 0x18 */ slong bitbltbufaddr;
    /* 0x20 */ sceGsTrxpos trxpos;
    /* 0x28 */ slong trxposaddr;
    /* 0x30 */ sceGsTrxreg trxreg;
    /* 0x38 */ slong trxregaddr;
    /* 0x40 */ sceGsTrxdir trxdir;
    /* 0x48 */ slong trxdiraddr;
    /* 0x50 */ sceGifTag giftag1;
}; /* size 0x60 */
typedef char check_size_sceGsLoadImage[sizeof(sceGsLoadImage) == 0x60 ? 1 : -1];

class sceGsFinish {
public:
    /* 0x00 */ ulong pad00;
}; /* size 0x8 */
typedef char check_size_sceGsFinish[sizeof(sceGsFinish) == 0x8 ? 1 : -1];

class sceGsStoreImage {
public:
    /* 0x00 */ unsigned int vifcode[4];
    /* 0x10 */ sceGifTag giftag;
    /* 0x20 */ sceGsBitbltbuf bitbltbuf;
    /* 0x28 */ slong bitbltbufaddr;
    /* 0x30 */ sceGsTrxpos trxpos;
    /* 0x38 */ slong trxposaddr;
    /* 0x40 */ sceGsTrxreg trxreg;
    /* 0x48 */ slong trxregaddr;
    /* 0x50 */ sceGsFinish finish;
    /* 0x58 */ slong finishaddr;
    /* 0x60 */ sceGsTrxdir trxdir;
    /* 0x68 */ slong trxdiraddr;
}; /* size 0x70 */
typedef char check_size_sceGsStoreImage[sizeof(sceGsStoreImage) == 0x70 ? 1 : -1];

class sceGsPabe {
public:
    /* 0x00 bit 0 */ ulong PABE : 1;
    /* 0x00 bit 1 */ ulong pad01 : 63;
}; /* size 0x8 */
typedef char check_size_sceGsPabe[sizeof(sceGsPabe) == 0x8 ? 1 : -1];

class sceGsUv {
public:
    /* 0x00 bit 0 */ ulong U : 14;
    /* 0x00 bit 14 */ ulong pad14 : 2;
    /* 0x00 bit 16 */ ulong V : 14;
    /* 0x00 bit 30 */ ulong pad30 : 34;
}; /* size 0x8 */

class sceGsTexa {
public:
    /* 0x00 bit 0 */ ulong TA0 : 8;
    /* 0x00 bit 8 */ ulong pad08 : 7;
    /* 0x00 bit 15 */ ulong AEM : 1;
    /* 0x00 bit 16 */ ulong pad16 : 16;
    /* 0x00 bit 32 */ ulong TA1 : 8;
    /* 0x00 bit 40 */ ulong pad40 : 24;
}; /* size 0x8 */

class sceGsFba {
public:
    /* 0x00 bit 0 */ ulong FBA : 1;
    /* 0x00 bit 1 */ ulong pad01 : 63;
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
