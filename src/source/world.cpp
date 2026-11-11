#define CCANM_HIT_DISABLE
#define CCMODEL_SET_UV
#define CCSCFADE_FLASH_DEFAULTS
#define CCTEXCHUNK_CTOR
#include "include_asm.h"
#include "source/calc.h"
#include "source/entctrl.h"
#include "source/field.h"
#include "source/fieldmesh.h"
#include "source/fobject.h"
#include "source/fractal.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/snow.h"
#include "source/tobj.h"
#include "source/world.h"
#include "source/world_man.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libcc3d_eff.h"
#include "system/libcc3d_tex.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syshelper.h"
#include "system/syslayer.h"

extern "C" double fmod(double x, double y);
float collisionLP(float* ls, float* le, float* pv1, float* pv2, float* pv3, float* nv);

class FIELDMAPICON {
public:
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ int w;
    /* 0x0C */ int h;
    /* 0x10 */ int ofsx;
    /* 0x14 */ int ofsy;
}; /* size 0x18 */

class NAME_TABLE {
public:
    /* 0x00 */ char** p;
    /* 0x04 */ int num;
}; /* size 0x8 */

class BG_INFO_TABLE {
public:
    /* 0x00 */ char* p;
    /* 0x04 */ char* clumpname0;
    /* 0x08 */ char* clumpname1;
    /* 0x0C */ char* clumpname2;
    /* 0x10 */ char* clumpname3;
    /* 0x14 */ char* lgname;
    /* 0x18 */ char* anmname;
    /* 0x1C */ float fr;
    /* 0x20 */ float fg;
    /* 0x24 */ float fb;
    /* 0x28 */ float near;
    /* 0x2C */ float far;
    /* 0x30 */ float per;
}; /* size 0x34 */

class BG_TABLE {
public:
    /* 0x00 */ BG_INFO_TABLE* p;
    /* 0x04 */ int num;
}; /* size 0x8 */

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_A);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_A);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_A);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_A);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_A);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_A);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_A2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_A);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_A);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_A2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_B);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_B);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_B);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_B);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_B);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_B);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_B2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_B);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_B);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_B2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_C);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_C);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_C);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", LakeObjTBL_C);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_C);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_C);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_C);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_C2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_C);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_C);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_C2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_D);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_D);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_D);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", LakeObjTBL_D);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_D);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_D);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_D);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_D2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_D);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_D);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_D2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_G);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_G);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_G);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_G);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_G);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_G);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_G);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_G2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_G);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_G2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_H);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_H);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_H);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_H);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_H);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_H);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_H);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_H2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_H);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_H2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_I);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_I);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_I);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_I);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_I);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_I);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_I2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_I);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_I);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_I2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_K);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_K);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", LakeObjTBL_K);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_K);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_K);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_K);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_K);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_K);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_K2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_K);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_K2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_M);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_M);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", LakeObjTBL_M);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_M);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_M);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_M);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_M);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_M2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_M);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_M);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_M2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", EnterObjTBL_P);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", KeyObjTBL_P);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SubObjTBL_P);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", LakeObjTBL_P);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BaseObjTBL_P);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", TreeObjTBL_P);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", SmallCoverMesh_P);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_P);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BgMatName_P2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_P);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", BG_TBL_P2);
extern const unsigned char lit2253_6F5998[];
extern const unsigned char lit2254_6F59A0[];
extern const unsigned char lit2255_6F59A8[];
extern const unsigned char lit2256_6F59B0[];
extern const unsigned char lit2257_6F59B8[];
extern const unsigned char lit2258_6F59C0[];
extern const unsigned char lit2259_6F59C8[];
extern const unsigned char lit2260_6F59D0[];
extern const unsigned char lit2261_6F59D8[];
extern const unsigned char lit2262_6F59E0[];
char* fieldccs[11] = {
    (char*)lit2253_6F5998,
    (char*)lit2254_6F59A0,
    (char*)lit2255_6F59A8,
    (char*)lit2256_6F59B0,
    0,
    (char*)lit2257_6F59B8,
    (char*)lit2258_6F59C0,
    (char*)lit2259_6F59C8,
    (char*)lit2260_6F59D0,
    (char*)lit2261_6F59D8,
    (char*)lit2262_6F59E0,
};
extern const unsigned char lit2263_6F59E8[];
extern const unsigned char lit2264_6F59F8[];
extern const unsigned char lit2265_6F5A08[];
extern const unsigned char lit2266_6F5A18[];
extern const unsigned char lit2267_6F5A28[];
extern const unsigned char lit2268_6F5A38[];
extern const unsigned char lit2269_6F5A48[];
extern const unsigned char lit2270_6F5A58[];
extern const unsigned char lit2271_6F5A68[];
extern const unsigned char lit2272_6F5A78[];
char* fieldccs2[11] = {
    (char*)lit2263_6F59E8,
    (char*)lit2264_6F59F8,
    (char*)lit2265_6F5A08,
    (char*)lit2266_6F5A18,
    0,
    (char*)lit2267_6F5A28,
    (char*)lit2268_6F5A38,
    (char*)lit2269_6F5A48,
    (char*)lit2270_6F5A58,
    (char*)lit2271_6F5A68,
    (char*)lit2272_6F5A78,
};
extern const unsigned char lit2273_6F5A88[];
extern const unsigned char lit2274_6F5A90[];
extern const unsigned char lit2275_6F5A98[];
extern const unsigned char lit2276_6F5AA0[];
extern const unsigned char lit2277_6F5AA8[];
extern const unsigned char lit2278_6F5AB0[];
extern const unsigned char lit2279_6F5AB8[];
extern const unsigned char lit2280_6F5AC0[];
extern const unsigned char lit2281_6F5AC8[];
extern const unsigned char lit2282_6F5AD0[];
char* backccs[11] = {
    (char*)lit2273_6F5A88,
    (char*)lit2274_6F5A90,
    (char*)lit2275_6F5A98,
    (char*)lit2276_6F5AA0,
    (char*)lit2277_6F5AA8,
    (char*)lit2278_6F5AB0,
    (char*)lit2279_6F5AB8,
    (char*)lit2280_6F5AC0,
    (char*)lit2281_6F5AC8,
    (char*)lit2282_6F5AD0,
    (char*)lit2277_6F5AA8,
};
extern const unsigned char lit2283_6F5AD8[];
extern const unsigned char lit2284_6F5AE0[];
extern const unsigned char lit2285_6F5AE8[];
extern const unsigned char lit2286_6F5AF0[];
extern const unsigned char lit2287_6F5AF8[];
extern const unsigned char lit2288_6F5B00[];
extern const unsigned char lit2289_6F5B08[];
extern const unsigned char lit2290_6F5B10[];
extern const unsigned char lit2291_6F5B18[];
extern const unsigned char lit2292_6F5B20[];
char* backccs2[11] = {
    (char*)lit2283_6F5AD8,
    (char*)lit2284_6F5AE0,
    (char*)lit2285_6F5AE8,
    (char*)lit2286_6F5AF0,
    0,
    (char*)lit2287_6F5AF8,
    (char*)lit2288_6F5B00,
    (char*)lit2289_6F5B08,
    (char*)lit2290_6F5B10,
    (char*)lit2291_6F5B18,
    (char*)lit2292_6F5B20,
};
extern const unsigned char lit2293_6F5B28[];
extern const unsigned char lit2294_6F5B38[];
extern const unsigned char lit2295_6F5B48[];
extern const unsigned char lit2296_6F5B58[];
extern const unsigned char lit2297_6F5B68[];
extern const unsigned char lit2298_6F5B78[];
extern const unsigned char lit2299_6F5B88[];
extern const unsigned char lit2300_6F5B98[];
extern const unsigned char lit2301_6F5BA8[];
extern const unsigned char lit2302_6F5BB8[];
char* fieldminimap[11] = {
    (char*)lit2293_6F5B28,
    (char*)lit2294_6F5B38,
    (char*)lit2295_6F5B48,
    (char*)lit2296_6F5B58,
    (char*)lit2297_6F5B68,
    (char*)lit2298_6F5B78,
    (char*)lit2299_6F5B88,
    (char*)lit2300_6F5B98,
    (char*)lit2301_6F5BA8,
    (char*)lit2302_6F5BB8,
    (char*)lit2297_6F5B68,
};
extern const unsigned char BaseMesh_A[];
extern const unsigned char BaseMesh_B[];
extern const unsigned char BaseMesh_C[];
extern const unsigned char BaseMesh_D[];
extern const unsigned char BaseMesh_P[];
extern const unsigned char BaseMesh_G[];
extern const unsigned char BaseMesh_H[];
extern const unsigned char BaseMesh_I[];
extern const unsigned char BaseMesh_K[];
extern const unsigned char BaseMesh_M[];
NAME_TABLE BaseMeshName[11] = {
    { (char**)BaseMesh_A, 1 },
    { (char**)BaseMesh_B, 1 },
    { (char**)BaseMesh_C, 1 },
    { (char**)BaseMesh_D, 1 },
    { (char**)BaseMesh_P, 1 },
    { (char**)BaseMesh_G, 1 },
    { (char**)BaseMesh_H, 1 },
    { (char**)BaseMesh_I, 1 },
    { (char**)BaseMesh_K, 1 },
    { (char**)BaseMesh_M, 1 },
    { (char**)BaseMesh_P, 1 },
};
extern const unsigned char SmallCoverMesh_A[];
extern const unsigned char SmallCoverMesh_B[];
extern const unsigned char SmallCoverMesh_C[];
extern const unsigned char SmallCoverMesh_D[];
extern const unsigned char SmallCoverMesh_P[];
extern const unsigned char SmallCoverMesh_G[];
extern const unsigned char SmallCoverMesh_H[];
extern const unsigned char SmallCoverMesh_I[];
extern const unsigned char SmallCoverMesh_K[];
extern const unsigned char SmallCoverMesh_M[];
NAME_TABLE SmallMeshName[11] = {
    { (char**)SmallCoverMesh_A, 7 },
    { (char**)SmallCoverMesh_B, 7 },
    { (char**)SmallCoverMesh_C, 7 },
    { (char**)SmallCoverMesh_D, 7 },
    { (char**)SmallCoverMesh_P, 7 },
    { (char**)SmallCoverMesh_G, 7 },
    { (char**)SmallCoverMesh_H, 7 },
    { (char**)SmallCoverMesh_I, 7 },
    { (char**)SmallCoverMesh_K, 7 },
    { (char**)SmallCoverMesh_M, 7 },
    { (char**)SmallCoverMesh_P, 7 },
};
extern const unsigned char BgMatName_A[];
extern const unsigned char BgMatName_B[];
extern const unsigned char BgMatName_C[];
extern const unsigned char BgMatName_D[];
extern const unsigned char BgMatName_G[];
extern const unsigned char BgMatName_H[];
extern const unsigned char BgMatName_I[];
extern const unsigned char BgMatName_K[];
extern const unsigned char BgMatName_M[];
extern const unsigned char BgMatName_P[];
extern const unsigned char BgMatName_A2[];
extern const unsigned char BgMatName_B2[];
extern const unsigned char BgMatName_C2[];
extern const unsigned char BgMatName_D2[];
extern const unsigned char BgMatName_G2[];
extern const unsigned char BgMatName_H2[];
extern const unsigned char BgMatName_I2[];
extern const unsigned char BgMatName_K2[];
extern const unsigned char BgMatName_M2[];
extern const unsigned char BgMatName_P2[];
NAME_TABLE BgMatName[11] = {
    { (char**)BgMatName_A, 4 },
    { (char**)BgMatName_B, 4 },
    { (char**)BgMatName_C, 4 },
    { (char**)BgMatName_D, 4 },
    { (char**)BgMatName_P, 8 },
    { (char**)BgMatName_G, 8 },
    { (char**)BgMatName_H, 6 },
    { (char**)BgMatName_I, 8 },
    { (char**)BgMatName_K, 8 },
    { (char**)BgMatName_M, 8 },
    { (char**)BgMatName_P, 8 },
};
NAME_TABLE BgMatName2[11] = {
    { (char**)BgMatName_A2, 4 },
    { (char**)BgMatName_B2, 4 },
    { (char**)BgMatName_C2, 4 },
    { (char**)BgMatName_D2, 4 },
    { (char**)BgMatName_P2, 8 },
    { (char**)BgMatName_G2, 8 },
    { (char**)BgMatName_H2, 6 },
    { (char**)BgMatName_I2, 8 },
    { (char**)BgMatName_K2, 8 },
    { (char**)BgMatName_M2, 8 },
    { (char**)BgMatName_P2, 8 },
};
extern const unsigned char BG_TBL_A[];
extern const unsigned char BG_TBL_B[];
extern const unsigned char BG_TBL_C[];
extern const unsigned char BG_TBL_D[];
extern const unsigned char BG_TBL_P[];
extern const unsigned char BG_TBL_G[];
extern const unsigned char BG_TBL_H[];
extern const unsigned char BG_TBL_I[];
extern const unsigned char BG_TBL_K[];
extern const unsigned char BG_TBL_M[];
BG_TABLE BGTBL[11] = {
    { (BG_INFO_TABLE*)BG_TBL_A, 4 },
    { (BG_INFO_TABLE*)BG_TBL_B, 8 },
    { (BG_INFO_TABLE*)BG_TBL_C, 4 },
    { (BG_INFO_TABLE*)BG_TBL_D, 4 },
    { (BG_INFO_TABLE*)BG_TBL_P, 8 },
    { (BG_INFO_TABLE*)BG_TBL_G, 6 },
    { (BG_INFO_TABLE*)BG_TBL_H, 6 },
    { (BG_INFO_TABLE*)BG_TBL_I, 8 },
    { (BG_INFO_TABLE*)BG_TBL_K, 8 },
    { (BG_INFO_TABLE*)BG_TBL_M, 8 },
    { (BG_INFO_TABLE*)BG_TBL_P, 8 },
};
extern const unsigned char BG_TBL_A2[];
extern const unsigned char BG_TBL_B2[];
extern const unsigned char BG_TBL_C2[];
extern const unsigned char BG_TBL_D2[];
extern const unsigned char BG_TBL_G2[];
extern const unsigned char BG_TBL_H2[];
extern const unsigned char BG_TBL_I2[];
extern const unsigned char BG_TBL_K2[];
extern const unsigned char BG_TBL_M2[];
extern const unsigned char BG_TBL_P2[];
BG_TABLE BGTBL2[11] = {
    { (BG_INFO_TABLE*)BG_TBL_A2, 4 },
    { (BG_INFO_TABLE*)BG_TBL_B2, 4 },
    { (BG_INFO_TABLE*)BG_TBL_C2, 4 },
    { (BG_INFO_TABLE*)BG_TBL_D2, 4 },
    { 0, 0 },
    { (BG_INFO_TABLE*)BG_TBL_G2, 6 },
    { (BG_INFO_TABLE*)BG_TBL_H2, 6 },
    { (BG_INFO_TABLE*)BG_TBL_I2, 8 },
    { (BG_INFO_TABLE*)BG_TBL_K2, 8 },
    { (BG_INFO_TABLE*)BG_TBL_M2, 8 },
    { (BG_INFO_TABLE*)BG_TBL_P2, 8 },
};
extern const unsigned char EnterObjTBL_A[];
extern const unsigned char EnterObjTBL_B[];
extern const unsigned char EnterObjTBL_C[];
extern const unsigned char EnterObjTBL_D[];
extern const unsigned char EnterObjTBL_P[];
extern const unsigned char EnterObjTBL_G[];
extern const unsigned char EnterObjTBL_H[];
extern const unsigned char EnterObjTBL_I[];
extern const unsigned char EnterObjTBL_K[];
extern const unsigned char EnterObjTBL_M[];
FOBJECT_TABLE EnterObjTABLE[11] = {
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_A, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_B, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_C, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_D, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_P, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_G, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_H, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_I, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_K, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_M, 1 },
    { (FOBJECT_INFO_TABLE*)EnterObjTBL_P, 1 },
};
extern const unsigned char KeyObjTBL_A[];
extern const unsigned char KeyObjTBL_B[];
extern const unsigned char KeyObjTBL_C[];
extern const unsigned char KeyObjTBL_D[];
extern const unsigned char KeyObjTBL_P[];
extern const unsigned char KeyObjTBL_G[];
extern const unsigned char KeyObjTBL_H[];
extern const unsigned char KeyObjTBL_I[];
extern const unsigned char KeyObjTBL_K[];
extern const unsigned char KeyObjTBL_M[];
FOBJECT_TABLE KeyObjTABLE[11] = {
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_A, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_B, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_C, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_D, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_P, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_G, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_H, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_I, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_K, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_M, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_P, 2 },
};
extern const unsigned char LakeObjTBL_C[];
extern const unsigned char LakeObjTBL_D[];
extern const unsigned char LakeObjTBL_K[];
extern const unsigned char LakeObjTBL_M[];
extern const unsigned char LakeObjTBL_P[];
FOBJECT_TABLE LakeObjTABLE[11] = {
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_A, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_B, 2 },
    { (FOBJECT_INFO_TABLE*)LakeObjTBL_C, 1 },
    { (FOBJECT_INFO_TABLE*)LakeObjTBL_D, 1 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_P, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_G, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_H, 2 },
    { (FOBJECT_INFO_TABLE*)KeyObjTBL_I, 2 },
    { (FOBJECT_INFO_TABLE*)LakeObjTBL_K, 1 },
    { (FOBJECT_INFO_TABLE*)LakeObjTBL_M, 1 },
    { (FOBJECT_INFO_TABLE*)LakeObjTBL_P, 1 },
};
extern const unsigned char SubObjTBL_A[];
extern const unsigned char SubObjTBL_B[];
extern const unsigned char SubObjTBL_C[];
extern const unsigned char SubObjTBL_D[];
extern const unsigned char SubObjTBL_P[];
extern const unsigned char SubObjTBL_G[];
extern const unsigned char SubObjTBL_H[];
extern const unsigned char SubObjTBL_I[];
extern const unsigned char SubObjTBL_K[];
extern const unsigned char SubObjTBL_M[];
FOBJECT_TABLE SubObjTABLE[11] = {
    { (FOBJECT_INFO_TABLE*)SubObjTBL_A, 7 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_B, 7 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_C, 7 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_D, 7 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_P, 7 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_G, 7 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_H, 7 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_I, 4 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_K, 9 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_M, 7 },
    { (FOBJECT_INFO_TABLE*)SubObjTBL_P, 7 },
};
extern const unsigned char BaseObjTBL_A[];
extern const unsigned char BaseObjTBL_B[];
extern const unsigned char BaseObjTBL_C[];
extern const unsigned char BaseObjTBL_D[];
extern const unsigned char BaseObjTBL_P[];
extern const unsigned char BaseObjTBL_G[];
extern const unsigned char BaseObjTBL_H[];
extern const unsigned char BaseObjTBL_I[];
extern const unsigned char BaseObjTBL_K[];
extern const unsigned char BaseObjTBL_M[];
FOBJECT_TABLE BaseObjTABLE[11] = {
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_A, 3 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_B, 3 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_C, 3 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_D, 3 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_P, 3 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_G, 3 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_H, 3 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_I, 6 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_K, 3 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_M, 3 },
    { (FOBJECT_INFO_TABLE*)BaseObjTBL_P, 3 },
};
extern const unsigned char TreeObjTBL_A[];
extern const unsigned char TreeObjTBL_B[];
extern const unsigned char TreeObjTBL_C[];
extern const unsigned char TreeObjTBL_D[];
extern const unsigned char TreeObjTBL_P[];
extern const unsigned char TreeObjTBL_G[];
extern const unsigned char TreeObjTBL_H[];
extern const unsigned char TreeObjTBL_I[];
extern const unsigned char TreeObjTBL_K[];
extern const unsigned char TreeObjTBL_M[];
FOBJECT_TABLE TreeObjTABLE[11] = {
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_A, 3 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_B, 5 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_C, 3 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_D, 3 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_P, 3 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_G, 3 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_H, 3 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_I, 3 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_K, 2 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_M, 3 },
    { (FOBJECT_INFO_TABLE*)TreeObjTBL_P, 3 },
};
extern const unsigned char lit2303_6F5BC8[];
extern const unsigned char lit2304_6F5BD0[];
extern const unsigned char lit2305_6F5BD8[];
extern const unsigned char lit2306_6F5BE8[];
extern const unsigned char lit2307_6F5BF0[];
char* tobjCCS[5] = {
    (char*)lit2303_6F5BC8,
    (char*)lit2304_6F5BD0,
    (char*)lit2305_6F5BD8,
    (char*)lit2306_6F5BE8,
    (char*)lit2307_6F5BF0,
};
extern const unsigned char lit2308_6F5BF8[];
extern const unsigned char lit2309_6F5C08[];
extern const unsigned char lit2310_6F5C18[];
extern const unsigned char lit2311_6F5C28[];
extern const unsigned char lit2312_6F5C38[];
char* tobjAnm[5] = {
    (char*)lit2308_6F5BF8,
    (char*)lit2309_6F5C08,
    (char*)lit2310_6F5C18,
    (char*)lit2311_6F5C28,
    (char*)lit2312_6F5C38,
};
// Minimap icon atlas rectangles and anchors per field type. The field-type 4 (L) set and
// the unused dungeon icons are discarded in retail, so their values are unknown.
static FIELDMAPICON FA_KEYOBJECT[2] = {
    { 114, 12, 18, 18, 9, 9 },
    { 132, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FA_SUBOBJECT[7] = {
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
    { 144, 0, 18, 18, 9, 9 },
    { 132, 0, 18, 18, 9, 9 },
    { 156, 0, 12, 12, 6, 6 },
    { 150, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FA_BASEOBJECT[3] = {
    { 168, 0, 12, 12, 6, 6 },
    { 180, 0, 12, 12, 6, 6 },
    { 168, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FA_TREEOBJECT[3] = {
    { 192, 0, 12, 12, 6, 6 },
    { 216, 0, 12, 12, 6, 6 },
    { 204, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FB_KEYOBJECT[2] = {
    { 114, 12, 18, 18, 9, 9 },
    { 132, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FB_SUBOBJECT[7] = {
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 156, 0, 12, 12, 6, 6 },
    { 168, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
    { 132, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FB_BASEOBJECT[3] = {
    { 180, 0, 12, 12, 6, 6 },
    { 192, 0, 12, 12, 6, 6 },
    { 204, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FB_TREEOBJECT[5] = {
    { 240, 0, 12, 12, 6, 6 },
    { 228, 12, 12, 12, 6, 6 },
    { 216, 0, 12, 12, 6, 6 },
    { 228, 0, 12, 12, 6, 6 },
    { 240, 12, 12, 12, 6, 6 },
};
static FIELDMAPICON FC_KEYOBJECT[2] = {
    { 114, 12, 18, 18, 9, 9 },
    { 132, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FC_SUBOBJECT[7] = {
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
    { 132, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
    { 156, 0, 12, 12, 6, 6 },
    { 168, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FC_BASEOBJECT[3] = {
    { 180, 0, 12, 12, 6, 6 },
    { 192, 0, 12, 12, 6, 6 },
    { 204, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FC_TREEOBJECT[3] = {
    { 216, 0, 12, 12, 6, 6 },
    { 228, 0, 12, 12, 6, 6 },
    { 240, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FD_KEYOBJECT[2] = {
    { 114, 12, 18, 18, 9, 9 },
    { 132, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FD_SUBOBJECT[7] = {
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
    { 132, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
    { 156, 0, 12, 12, 6, 6 },
    { 168, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FD_BASEOBJECT[3] = {
    { 180, 0, 12, 12, 6, 6 },
    { 192, 0, 12, 12, 6, 6 },
    { 204, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FD_TREEOBJECT[3] = {
    { 216, 0, 12, 12, 6, 6 },
    { 228, 0, 12, 12, 6, 6 },
    { 240, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FG_KEYOBJECT[2] = {
    { 132, 12, 18, 18, 9, 9 },
    { 114, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FG_SUBOBJECT[7] = {
    { 132, 0, 12, 12, 6, 6 },
    { 156, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
    { 150, 12, 18, 18, 9, 9 },
    { 168, 12, 18, 18, 9, 9 },
    { 204, 0, 12, 12, 6, 6 },
    { 216, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FG_BASEOBJECT[3] = {
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FG_TREEOBJECT[3] = {
    { 168, 0, 12, 12, 6, 6 },
    { 180, 0, 12, 12, 6, 6 },
    { 192, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FH_KEYOBJECT[2] = {
    { 114, 12, 18, 18, 9, 9 },
    { 132, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FH_SUBOBJECT[7] = {
    { 156, 0, 12, 12, 6, 6 },
    { 168, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
    { 132, 0, 12, 12, 6, 6 },
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FH_BASEOBJECT[3] = {
    { 216, 0, 12, 12, 6, 6 },
    { 228, 0, 12, 12, 6, 6 },
    { 240, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FH_TREEOBJECT[3] = {
    { 180, 0, 12, 12, 6, 6 },
    { 192, 0, 12, 12, 6, 6 },
    { 204, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FI_KEYOBJECT[2] = {
    { 114, 12, 18, 18, 9, 9 },
    { 132, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FI_SUBOBJECT[4] = {
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
    { 132, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FI_BASEOBJECT[6] = {
    { 180, 0, 12, 12, 6, 6 },
    { 192, 0, 12, 12, 6, 6 },
    { 204, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
    { 156, 0, 12, 12, 6, 6 },
    { 168, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FI_TREEOBJECT[3] = {
    { 216, 0, 12, 12, 6, 6 },
    { 228, 0, 12, 12, 6, 6 },
    { 240, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FK_KEYOBJECT[2] = {
    { 114, 12, 18, 18, 9, 9 },
    { 132, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FK_SUBOBJECT[9] = {
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
    { 132, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
    { 132, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
    { 156, 0, 12, 12, 6, 6 },
    { 168, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FK_BASEOBJECT[3] = {
    { 180, 0, 12, 12, 6, 6 },
    { 192, 0, 12, 12, 6, 6 },
    { 204, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FK_TREEOBJECT[3] = {
    { 216, 0, 12, 12, 6, 6 },
    { 228, 0, 12, 12, 6, 6 },
    { 240, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FM_KEYOBJECT[2] = {
    { 114, 12, 18, 18, 9, 9 },
    { 132, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FM_SUBOBJECT[7] = {
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
    { 132, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
    { 156, 0, 12, 12, 6, 6 },
    { 168, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FM_BASEOBJECT[3] = {
    { 180, 0, 12, 12, 6, 6 },
    { 192, 0, 12, 12, 6, 6 },
    { 204, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FM_TREEOBJECT[3] = {
    { 216, 0, 12, 12, 6, 6 },
    { 228, 0, 12, 12, 6, 6 },
    { 240, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FP_DUNGEON = { 96, 12, 18, 18, 9, 9 };
static FIELDMAPICON FP_KEYOBJECT[2] = {
    { 114, 12, 18, 18, 9, 9 },
    { 132, 12, 18, 18, 9, 9 },
};
static FIELDMAPICON FP_SUBOBJECT[9] = {
    { 168, 0, 12, 12, 6, 6 },
    { 180, 0, 12, 12, 6, 6 },
    { 192, 0, 12, 12, 6, 6 },
    { 150, 12, 18, 18, 9, 9 },
    { 168, 12, 18, 18, 9, 9 },
    { 204, 0, 12, 12, 6, 6 },
    { 216, 0, 12, 12, 6, 6 },
    { 216, 0, 12, 12, 6, 6 },
    { 216, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FP_BASEOBJECT[3] = {
    { 132, 0, 12, 12, 6, 6 },
    { 144, 0, 12, 12, 6, 6 },
    { 156, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON FP_TREEOBJECT[3] = {
    { 96, 0, 12, 12, 6, 6 },
    { 108, 0, 12, 12, 6, 6 },
    { 120, 0, 12, 12, 6, 6 },
};
static FIELDMAPICON* KeyIconTBL[11] = { FA_KEYOBJECT, FB_KEYOBJECT, FC_KEYOBJECT, FD_KEYOBJECT, 0, FG_KEYOBJECT, FH_KEYOBJECT, FI_KEYOBJECT, FK_KEYOBJECT, FM_KEYOBJECT, FP_KEYOBJECT };
static FIELDMAPICON* SubIconTBL[11] = { FA_SUBOBJECT, FB_SUBOBJECT, FC_SUBOBJECT, FD_SUBOBJECT, 0, FG_SUBOBJECT, FH_SUBOBJECT, FI_SUBOBJECT, FK_SUBOBJECT, FM_SUBOBJECT, FP_SUBOBJECT };
static FIELDMAPICON* BaseIconTBL[11] = { FA_BASEOBJECT, FB_BASEOBJECT, FC_BASEOBJECT, FD_BASEOBJECT, 0, FG_BASEOBJECT, FH_BASEOBJECT, FI_BASEOBJECT, FK_BASEOBJECT, FM_BASEOBJECT, FP_BASEOBJECT };
static FIELDMAPICON* TreeIconTBL[11] = { FA_TREEOBJECT, FB_TREEOBJECT, FC_TREEOBJECT, FD_TREEOBJECT, 0, FG_TREEOBJECT, FH_TREEOBJECT, FI_TREEOBJECT, FK_TREEOBJECT, FM_TREEOBJECT, FP_TREEOBJECT };
extern const unsigned char lit2313_6F5C50[];
extern const unsigned char lit2314_6F5C70[];
extern const unsigned char lit2315_6F5C90[];
char* field_i_etcObj[3] = {
    (char*)lit2313_6F5C50,
    (char*)lit2314_6F5C70,
    (char*)lit2315_6F5C90,
};
extern const unsigned char lit2316_6F5CB0[];
extern const unsigned char lit2317_6F5CC0[];
extern const unsigned char lit2318_6F5CE0[];
char* field_c_etcObj[3] = {
    (char*)lit2316_6F5CB0,
    (char*)lit2317_6F5CC0,
    (char*)lit2318_6F5CE0,
};


// Converts a field cell index to a minimap pixel coordinate across the two map halves.
// Inferred inline API; the name is ours.
static inline int MiniMapPos(int m, int* pos)
{
    if (m >= 40) {
        return pos[1] + (m - 40) * 4;
    }
    return pos[0] + m * 4;
}

void WORLD::DrawKeyObjectOnMiniMap(int subx, int suby, int* xpos, int* ypos, float rate)
{
    int i;
    int circleX;
    int circleY;

    for (i = 0; i < KeyObjNum; i++) {
        if (fobj2[i]->type == 1) {
            minimap->SetTexPos(KeyIconTBL[fieldType][fobj2[i]->idx].x, KeyIconTBL[fieldType][fobj2[i]->idx].y, 1);
            minimap->SetSize(KeyIconTBL[fieldType][fobj2[i]->idx].w, KeyIconTBL[fieldType][fobj2[i]->idx].h);
            minimap->SetAlpha(64.0f * rate);
            circleX = MiniMapPos(79 - fobj2[i]->mx, xpos);
            circleY = MiniMapPos(fobj2[i]->my, ypos);
            minimap->SetDrawPos(
                circleX - subx - KeyIconTBL[fieldType][fobj2[i]->idx].ofsx,
                circleY - suby - KeyIconTBL[fieldType][fobj2[i]->idx].ofsy
            );
            minimap->SetCenter(0.0f, 0.0f);
            minimap->MakePacket(0, 1);
        }
        else if (fobj2[i]->type == 2) {
            minimap->SetTexPos(SubIconTBL[fieldType][fobj2[i]->idx].x, SubIconTBL[fieldType][fobj2[i]->idx].y, 1);
            minimap->SetSize(SubIconTBL[fieldType][fobj2[i]->idx].w, SubIconTBL[fieldType][fobj2[i]->idx].h);
            minimap->SetAlpha(64.0f * rate);
            circleX = MiniMapPos(79 - fobj2[i]->mx, xpos);
            circleY = MiniMapPos(fobj2[i]->my, ypos);
            minimap->SetDrawPos(
                circleX - subx - SubIconTBL[fieldType][fobj2[i]->idx].ofsx,
                circleY - suby - SubIconTBL[fieldType][fobj2[i]->idx].ofsy
            );
            minimap->SetCenter(0.0f, 0.0f);
            minimap->MakePacket(0, 1);
        }
    }
}


void WORLD::DrawSubObjectOnMiniMap(int subx, int suby, int* xpos, int* ypos, float rate)
{
    int i;
    int j;
    int circleX;
    int circleY;

    for (i = 0; i < 40; i++) {
        for (j = 0; j < 40; j++) {
            if (fobj[i][j]) {
                if (fobj[i][j]->type == 3) {
                    minimap->SetTexPos(BaseIconTBL[fieldType][fobj[i][j]->idx].x, BaseIconTBL[fieldType][fobj[i][j]->idx].y, 1);
                    minimap->SetSize(BaseIconTBL[fieldType][fobj[i][j]->idx].w, BaseIconTBL[fieldType][fobj[i][j]->idx].h);
                    minimap->SetAlpha(64.0f * rate);
                    circleX = MiniMapPos(79 - fobj[i][j]->mx, xpos);
                    circleY = MiniMapPos(fobj[i][j]->my, ypos);
                    minimap->SetDrawPos(
                        circleX - subx - BaseIconTBL[fieldType][fobj[i][j]->idx].ofsx,
                        circleY - suby - BaseIconTBL[fieldType][fobj[i][j]->idx].ofsy
                    );
                    minimap->SetCenter(0.0f, 0.0f);
                    minimap->MakePacket(0, 1);
                }
                else if (fobj[i][j]->type == 4) {
                    minimap->SetTexPos(TreeIconTBL[fieldType][fobj[i][j]->idx].x, TreeIconTBL[fieldType][fobj[i][j]->idx].y, 1);
                    minimap->SetSize(TreeIconTBL[fieldType][fobj[i][j]->idx].w, TreeIconTBL[fieldType][fobj[i][j]->idx].h);
                    minimap->SetCenter(TreeIconTBL[fieldType][fobj[i][j]->idx].ofsx, TreeIconTBL[fieldType][fobj[i][j]->idx].ofsy);
                    minimap->SetAlpha(64.0f * rate);
                    circleX = MiniMapPos(79 - fobj[i][j]->mx, xpos);
                    circleY = MiniMapPos(fobj[i][j]->my, ypos);
                    minimap->SetDrawPos(
                        circleX - subx - TreeIconTBL[fieldType][fobj[i][j]->idx].ofsx,
                        circleY - suby - TreeIconTBL[fieldType][fobj[i][j]->idx].ofsy
                    );
                    minimap->SetCenter(0.0f, 0.0f);
                    minimap->MakePacket(0, 1);
                }
            }
        }
    }
}

void WORLD::DrawLakeOnMiniMap(int subx, int suby, int* xpos, int* ypos)
{
    float pos[4];
    int x;
    int y;
    int i;
    int circleX;
    int circleY;
    int posofs[18] = { 0, 0, -160, 0, 160, 0, 0, -160, 0, 160, -160, -160, 160, -160, -160, 160, 160, 160 };

    minimap->SetTexPos(185, 13, 1);
    minimap->SetSize(18, 18);
    minimap->SetAlpha(128);
    if (worldman->fieldMapMode == 1) {
        sceVu0CopyVector(pos, plw.pw->pos);
        x = pos[0] / 300.0f;
        y = pos[1] / 300.0f;
        subx = x;
        suby = 80 - y;
        x = fobj2[water]->wp[0] / 300.0f;
        x = 160 - x;
        y = fobj2[water]->wp[1] / 300.0f;
        for (i = 0; i < 9; i++) {
            // The cast keeps 80 and 9 separate, as retail computes them.
            minimap->SetDrawPos(x + (int)(subx - 80) - 9 + posofs[i * 2], y + suby - 9 + posofs[i * 2 + 1]);
            minimap->SetCenter(0.0f, 0.0f);
            minimap->MakePacket(0, 1);
        }
    }
    else {
        circleX = MiniMapPos(79 - fobj2[water]->mx, xpos);
        circleY = MiniMapPos(fobj2[water]->my, ypos);
        minimap->SetDrawPos(circleX - subx - 9, circleY - suby - 9);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->MakePacket(0, 1);
    }
}
void WORLD::DrawCircleOnMiniMap(int subx, int suby, int* xpos, int* ypos)
{
    int i;
    int x;
    int y;
    int circleX;
    int circleY;
    int posofs[18] = { 0, 0, -160, 0, 160, 0, 0, -160, 0, 160, -160, -160, 160, -160, -160, 160, 160, 160 };
    float pos[4];
    ccEntryObj* temp;

    minimap->SetTexPos(80, 0, 1);
    minimap->SetSize(16, 16);
    if (worldman->fieldMapMode == 1) {
        sceVu0CopyVector(pos, plw.pw->pos);
        x = pos[0] / 300.0f;
        y = pos[1] / 300.0f;
        subx = x - 80;
        suby = 80 - y;
        minimap->SetTexPos(88, 8, 1);
        minimap->SetSize(4, 4);
    }
    for (temp = g_entCtrl->mcHead; temp; temp = temp->next) {
        if (worldman->fieldMapMode == 1) {
            x = temp->entParam.x * 2;
            x = 160 - x;
            y = temp->entParam.y * 2;
            for (i = 0; i < 9; i++) {
                minimap->SetDrawPos(x + subx - 1 + posofs[i * 2], y + suby - 1 + posofs[i * 2 + 1]);
                minimap->SetCenter(0.0f, 0.0f);
                if (temp->destFlag) {
                    if (temp->alpha) {
                        temp->alpha--;
                    }
                    minimap->SetAlpha(temp->alpha);
                }
                else {
                    temp->alpha = 128;
                    minimap->SetAlpha(128);
                }
                minimap->MakePacket(0, 1);
            }
        }
        else {
            circleX = 79 - temp->entParam.x;
            circleY = temp->entParam.y;
            circleX = MiniMapPos(circleX, xpos);
            circleY = MiniMapPos(circleY, ypos);
            minimap->SetDrawPos(circleX - subx - 8, circleY - suby - 8);
            minimap->SetCenter(0.0f, 0.0f);
            if (temp->destFlag) {
                if (temp->alpha) {
                    temp->alpha--;
                }
                minimap->SetAlpha(temp->alpha);
            }
            else {
                temp->alpha = 128;
                minimap->SetAlpha(128);
            }
            minimap->MakePacket(0, 1);
        }
    }
}
void WORLD::DrawDungeonOnMiniMap(int subx, int suby, int* xpos, int* ypos)
{
    int circleX;
    int circleY;
    float pos[4];
    int x;
    int y;
    int i;
    int posofs[18] = { 0, 0, -160, 0, 160, 0, 0, -160, 0, 160, -160, -160, 160, -160, -160, 160, 160, 160 };

    minimap->SetTexPos(FP_DUNGEON.x, FP_DUNGEON.y, 1);
    minimap->SetSize(FP_DUNGEON.w, FP_DUNGEON.h);
    if (worldman->fieldMapMode == 1) {
        sceVu0CopyVector(pos, plw.pw->pos);
        x = pos[0] / 300.0f;
        y = pos[1] / 300.0f;
        subx = x;
        suby = 80 - y;
        x = dx[0] * 2;
        x = 160 - x;
        y = dy[0] * 2;
        for (i = 0; i < 9; i++) {
            minimap->SetTexPos(FP_DUNGEON.x, FP_DUNGEON.y, 1);
            minimap->SetSize(FP_DUNGEON.w, FP_DUNGEON.h);
            minimap->SetDrawPos(x + (int)(subx - 80) - 9 + posofs[i * 2], y + suby - 9 + posofs[i * 2 + 1]);
            minimap->SetCenter(0.0f, 0.0f);
            minimap->SetAlpha(128);
            minimap->MakePacket(0, 1);
            minimap->SetTexPos(81, 65, 1);
            minimap->SetSize(12, 15);
            minimap->SetDrawPos(x + (int)(subx - 80) - 6 + posofs[i * 2], y + suby - 17 + posofs[i * 2 + 1]);
            minimap->SetCenter(0.0f, 0.0f);
            minimap->MakePacket(0, 1);
        }
    }
    else {
        circleX = 79 - dx[0];
        circleY = dy[0];
        circleX = MiniMapPos(circleX, xpos);
        circleY = MiniMapPos(circleY, ypos);
        minimap->SetDrawPos(circleX - subx - FP_DUNGEON.ofsx, circleY - suby - FP_DUNGEON.ofsy);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(128);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(81, 65, 1);
        minimap->SetSize(12, 15);
        minimap->SetDrawPos(circleX - subx - FP_DUNGEON.ofsx + 3, circleY - suby - FP_DUNGEON.ofsy - 8);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(128);
        minimap->MakePacket(0, 1);
    }
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit3488);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit3489);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit3567);
void WORLD::DrawHeightOnMiniMap(int subx, int suby, int* xpos, int* ypos, float rate)
{
    float y;
    float x;
    float pos[4];

    if (worldman->fieldMapMode == 1) {
        sceVu0CopyVector(pos, plw.pw->pos);
        x = pos[0] / 300.0f;
        y = pos[1] / 300.0f;
        subx = x;
        suby = y;
        suby = 80 - suby;
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(80, 80);
        minimap->SetPos(subx - 80, suby);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(80, 80);
        minimap->SetPos(subx - 240, suby);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(80, 80);
        minimap->SetPos(subx + 80, suby);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(80, 80);
        minimap->SetPos(subx - 80, suby - 160);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(80, 80);
        minimap->SetPos(subx - 80, suby + 160);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(80, 80);
        minimap->SetPos(subx - 240, suby - 160);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(80, 80);
        minimap->SetPos(subx + 80, suby - 160);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(80, 80);
        minimap->SetPos(subx - 240, suby + 160);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(80, 80);
        minimap->SetPos(subx + 80, suby + 160);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
    }
    else {
        minimap->SetTexPos(0, 0, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(40, 40);
        minimap->SetDrawPos(xpos[0] - subx, ypos[0] - suby);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(112.0f * rate);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(40, 0, 1);
        minimap->SetDrawPos(xpos[1] - subx, ypos[0] - suby);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(0, 40, 1);
        minimap->SetDrawPos(xpos[0] - subx, ypos[1] - suby);
        minimap->MakePacket(0, 1);
        minimap->SetTexPos(40, 40, 1);
        minimap->SetDrawPos(xpos[1] - subx, ypos[1] - suby);
        minimap->MakePacket(0, 1);
    }
}
#ifdef NON_MATCHING
// Retail recomputes subx * 2 and (suby - 80) * 2 for every use but still shares the
// xpos[1]/ypos[1] addresses; linking also needs world's small data in C.
#include "math.h"
extern char* mapmsg[2];
unsigned char ccCheckFountain();
void ccRotate(float& rot, float rad);

// FAKEMATCH: retail had Global CSE on (shared addresses); this only stops the offset sharing.
#pragma global_optimizer off
void WORLD::DrawMiniMap()
{
    int xpos[2];
    int ypos[2];
    int subx;
    int suby;
    float x;
    float y;
    sceVu0FVECTOR direc;
    sceVu0FVECTOR pos;
    int alpha;
    static float r = 0.0f;
    static float alpharate = 0.7f;

    if (worldman->fieldMapMode != 2) {
        minimap->transp = worldman->GetMapAlpha();
        minimap2->transp = worldman->GetMapAlpha();
        kanji->transp = worldman->GetMapAlpha();
        kanji->SetPos(10.0f, 6.0f);
        kanji->SetColor(14);
        if (worldman->fieldMapMode == 1) {
            kanji->Disp(mapmsg[0], -1, 1.0f, 1.0f);
        }
        else {
            kanji->Disp(mapmsg[1], -1, 1.0f, 1.0f);
        }
        ccRotate(r, 0.31415927f);
        alpha = (int)(64.0f * cosf(r)) + 80;
        if (alpha > 128) {
            alpha = 128;
        }
        sceVu0CopyVector(direc, plw.pw->dirc);
        sceVu0CopyVector(pos, plw.pw->pos);
        x = pos[0] / 300.0f;
        y = pos[1] / 300.0f;
        subx = (int)x;
        suby = (int)y;
        subx = 80 - subx;
        xpos[0] = -80;
        xpos[1] = 80;
        ypos[0] = -80;
        ypos[1] = 80;
        if (xpos[0] - subx * 2 >= 0) {
            xpos[1] = -240;
        }
        else if (xpos[0] - subx * 2 < -159) {
            xpos[0] = 240;
        }
        if (ypos[0] - (suby - 80) * 2 >= 0) {
            ypos[1] = -240;
        }
        else if (ypos[0] - (suby - 80) * 2 < -159) {
            ypos[0] = 240;
        }
        DrawHeightOnMiniMap(subx * 2, (suby - 80) * 2, xpos, ypos, alpharate);
        if (worldman->fieldMapMode == 0) {
            DrawKeyObjectOnMiniMap(subx * 2, (suby - 80) * 2, xpos, ypos, alpharate);
            DrawSubObjectOnMiniMap(subx * 2, (suby - 80) * 2, xpos, ypos, alpharate);
        }
        switch (worldman->eventAreaNumber) {
        case 28:
        case 39:
        case 40:
        case 41:
        case 42:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
        case 78:
        case 79:
        case 80:
        case 81:
        case 82:
        case 109:
        case 110:
        case 111:
        case 112:
        case 113:
            break;
        default:
            DrawDungeonOnMiniMap(subx * 2, (suby - 80) * 2, xpos, ypos);
            break;
        }
        if (ccCheckFountain() == 1) {
            DrawLakeOnMiniMap(subx * 2, (suby - 80) * 2, xpos, ypos);
        }
        if (mapFlag) {
            DrawCircleOnMiniMap(subx * 2, (suby - 80) * 2, xpos, ypos);
        }
        minimap2->SetTexPos(0, 80, 1);
        minimap2->SetTexelSize(16, 16);
        minimap2->SetDrawSize(16.0f, 16.0f);
        minimap2->SetPos(80.0f, 80.0f);
        minimap2->rot = direc[2];
        minimap2->SetCenter(-8.0f, -4.0f);
        minimap2->SetAlpha(alpha);
        minimap2->ctrl |= 0x40;
        minimap2->MakePacketS(0, 1);
        minimap2->ctrl &= ~0x40;
        minimap->SetTexPos(96, 96, 1);
        minimap->SetDrawSize(160.0f, 160.0f);
        minimap->SetTexelSize(160, 160);
        minimap->SetPos(0.0f, 0.0f);
        minimap->SetCenter(0.0f, 0.0f);
        minimap->SetAlpha(0x70);
        minimap->MakePacket(0, 1);
        minimap2->SendPacketS();
        minimap->SendPacketS();
        worldman->SetActiveLayer(1);
    }
}
#pragma global_optimizer reset
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/world", DrawMiniMap__5WORLDFv);
#endif

// DrawMiniMap's statics, ahead of the later Draw routines' in the small data.
INCLUDE_RODATA("asm/main/nonmatchings/source/world", r$3072);
INCLUDE_RODATA("asm/main/nonmatchings/source/world", init$3073);
INCLUDE_RODATA("asm/main/nonmatchings/source/world", alpharate$3075);
INCLUDE_RODATA("asm/main/nonmatchings/source/world", init$3076);

WORLD::WORLD()
{
    worldman->GetWordParamPtr(0, 0, worldman->A);
    worldman->GetWordParamPtr(0, 1, worldman->B);
    worldman->GetWordParamPtr(0, 2, worldman->C);
    isHacked = 2;
    snowfirst = 0;
}

WORLD::~WORLD()
{
    Quit();
}

void WORLD::Quit()
{
    int i;
    int j;

    delete mirageWall;
    delete field;
    delete minimap;
    delete minimap2;
    delete kanji;
    delete eff2d;
    delete cmnEff;
    if (worldman->GetWeather() == 2 || worldman->GetWeather() == 3) {
        for (i = 0; i < 50; i++) {
            delete rain[i].eff;
            delete rain[i].mark;
        }
    }
    if (worldman->GetWeather() == 3) {
        delete thunder.eff[0];
        delete thunder.eff[1];
        delete thunder.eff[2];
        delete thunder.eff[3];
    }
    for (i = 0; i < 40; i++) {
        for (j = 0; j < 40; j++) {
            delete chip[i][j];
            if (fobj[i][j] != 0) {
                delete fobj[i][j];
            }
        }
    }
    for (i = 0; i < 40; i++) {
        for (j = 0; j < 40; j++) {
            if (fcover[i][j] != 0) {
                delete fcover[i][j];
            }
        }
    }
    for (i = 0; i < 200; i++) {
        if (fobj2[i] != 0) {
            delete fobj2[i];
        }
    }
    delete waterSurface;
    delete waterSurface2;
    delete waterSurface3;
    for (i = 0; i < 5; i++) {
        delete BG[i];
    }
    if (fieldType == 6) {
        delete BG[5];
    }
    delete tobj;
    delete bird;
    delete worldman->mapLayer;
    delete lgtAnm;
    if ((worldman->GetTime() == 2 || isHacked == 3) && worldman->GetFieldType() != 9) {
        for (i = 0; i < 5; i++) {
            delete firefly[i];
        }
    }
    if (worldman->GetFieldType() == 9) {
        for (i = 0; i < 15; i++) {
            delete firefly2[i];
        }
    }
    delete lensflare;
    delete texChunk;
    if (worldman->GetWeather() == 4 || worldman->GetWeather() == 5) {
        for (i = 0; i < 200; i++) {
            delete snow[i];
        }
    }
    if (fieldType == 0) {
        for (i = 0; i < 200; i++) {
            delete snow[i];
        }
    }
}

void CalcObjectVertexColor(float* amb, ccStream* ccs, ccObj* obj, ccDistantLight* light)
{
    int i;
    float n[4];
    float color[4];
    float direc[4];
    ccModel* model;
    ccMmat* mmat;
    ccModelDmaColor* colorData;
    ccModelDmaNormal* normalData;
    ccModelDmaVertex* vertexData;

    model = obj->model;
    if (model == 0) {
        return;
    }
    light->GetDirc(direc);
    for (mmat = model->mmat; mmat < model->mmat + model->mmatNum; mmat++) {
        colorData = mmat->colorData;
        normalData = mmat->normalData;
        vertexData = mmat->vertexData;
        if (model->type & 6) {
            continue;
        }
        for (i = 0; i < mmat->vertexNum; i++) {
            n[0] = normalData->x / 64.0f;
            n[1] = normalData->y / 64.0f;
            n[2] = normalData->z / 64.0f;
            if (n[0] == 0.0f && n[1] == 0.0f && n[2] == 1.0f) {
                color[0] = 0.0f;
            }
            color[0] = colorData->r;
            color[1] = colorData->g;
            color[2] = colorData->b;
            Lambert(light->dirc, n, color, amb, light->GetColor());
            colorData->r = (int)color[0];
            colorData->g = (int)color[1];
            colorData->b = (int)color[2];
            colorData++;
            normalData++;
            vertexData++;
        }
    }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit969_6F0B48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit970_6F0B58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit971_6F0B68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit972_6F0B78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit973_6F0B88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit974_6F0B98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit975_6F0BA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit976_6F0BB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit977_6F0BC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit978_6F0BD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit979_6F0BE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit980_6F0BF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit981_6F0C08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit982_6F0C18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit983_6F0C28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit984_6F0C38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit985_6F0C48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit986_6F0C58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit987_6F0C68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit988_6F0C78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit989_6F0C88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit990_6F0C98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit991_6F0CA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit992_6F0CB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit993_6F0CC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit994_6F0CD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit995_6F0CE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit996_6F0CF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit997_6F0D08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit998_6F0D18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit999_6F0D28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1000_6F0D38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1001_6F0D48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1002_6F0D58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1003_6F0D68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1004_6F0D78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1005_6F0D88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1006_6F0D98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1007_6F0DA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1008_6F0DB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1009_6F0DC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1010_6F0DD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1011_6F0DE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1012_6F0DF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1013_6F0E08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1014_6F0E18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1015_6F0E28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1016_6F0E38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1017_6F0E48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1018_6F0E58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1019_6F0E68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1020_6F0E78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1021_6F0E88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1022_6F0E98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1023_6F0EA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1024_6F0EB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1025_6F0EC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1026_6F0ED8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1027_6F0EE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1028_6F0EF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1029_6F0F08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1030_6F0F18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1031_6F0F28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1032_6F0F38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1033_6F0F48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1034_6F0F58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1035_6F0F68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1036_6F0F78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1037_6F0F88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1038_6F0F98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1039_6F0FA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1040_6F0FB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1041_6F0FC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1042_6F0FD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1043_6F0FE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1044_6F0FF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1045_6F1008);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1046_6F1018);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1047_6F1028);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1048_6F1038);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1049_6F1048);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1050_6F1058);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1051_6F1068);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1052_6F1078);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1053_6F1088);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1054_6F1098);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1055_6F10A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1056_6F10B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1059_6F10C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1060_6F10D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1061_6F10E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1062_6F10F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1063_6F1108);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1064_6F1118);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1065_6F1128);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1066_6F1138);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1067_6F1148);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1068_6F1158);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1069_6F1168);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1070_6F1178);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1071_6F1188);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1072_6F1198);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1073_6F11A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1074_6F11B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1075_6F11C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1076_6F11D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1077_6F11E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1078_6F11F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1079_6F1208);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1080_6F1218);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1081_6F1228);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1082_6F1238);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1083_6F1248);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1084_6F1258);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1085_6F1268);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1086_6F1278);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1087_6F1288);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1088_6F1298);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1089_6F12A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1090_6F12B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1091_6F12C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1092_6F12D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1093_6F12E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1094_6F12F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1095_6F1308);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1096_6F1318);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1097_6F1328);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1098_6F1338);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1099_6F1348);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1100_6F1358);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1101_6F1368);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1102_6F1378);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1103_6F1388);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1104_6F1398);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1105_6F13A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1106_6F13B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1107_6F13C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1108_6F13D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1109_6F13E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1110_6F13F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1111_6F1408);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1112_6F1418);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1113_6F1428);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1114_6F1438);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1115_6F1448);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1116_6F1458);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1117_6F1468);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1118_6F1478);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1119_6F1488);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1120_6F1498);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1121_6F14A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1122_6F14B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1123_6F14C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1124_6F14D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1125_6F14E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1126_6F14F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1127_6F1508);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1128_6F1518);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1129_6F1528);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1130_6F1538);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1131_6F1548);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1132_6F1558);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1133_6F1568);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1134_6F1578);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1135_6F1588);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1136_6F1598);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1137_6F15A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1138_6F15B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1139_6F15C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1140_6F15D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1141_6F15E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1142_6F15F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1143_6F1608);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1144_6F1618);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1145_6F1628);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1146_6F1638);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1147_6F1648);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1148_6F1658);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1149_6F1668);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1150_6F1678);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1151_6F1688);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1152_6F1698);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1155_6F16A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1156_6F16B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1157_6F16C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1158_6F16D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1159_6F16E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1160_6F16F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1161_6F1708);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1162_6F1718);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1163_6F1728);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1164_6F1738);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1165_6F1748);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1166_6F1758);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1167_6F1768);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1168_6F1778);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1169_6F1788);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1170_6F1798);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1171_6F17A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1172_6F17B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1173_6F17C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1174_6F17D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1175_6F17E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1176_6F17F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1177_6F1808);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1178_6F1818);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1179_6F1828);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1180_6F1838);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1181_6F1848);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1182_6F1858);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1183_6F1868);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1184_6F1878);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1185_6F1888);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1186_6F1898);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1187_6F18A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1188_6F18B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1189_6F18C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1190_6F18D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1191_6F18E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1192_6F18F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1193_6F1908);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1194_6F1918);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1195_6F1928);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1196_6F1938);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1197_6F1948);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1198_6F1958);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1199_6F1968);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1200_6F1978);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1201_6F1988);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1202_6F1998);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1203_6F19A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1204_6F19B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1205_6F19C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1206_6F19D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1207_6F19E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1208_6F19F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1209_6F1A08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1210_6F1A18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1211_6F1A28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1212_6F1A38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1213_6F1A48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1214_6F1A58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1215_6F1A68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1216_6F1A78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1217_6F1A88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1218_6F1A98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1219_6F1AA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1220_6F1AB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1221_6F1AC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1222_6F1AD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1223_6F1AE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1224_6F1AF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1225_6F1B08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1226_6F1B18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1227_6F1B28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1228_6F1B38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1229_6F1B48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1230_6F1B58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1231_6F1B68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1232_6F1B78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1233_6F1B88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1234_6F1B98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1235_6F1BA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1236_6F1BB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1237_6F1BC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1238_6F1BD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1239_6F1BE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1240_6F1BF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1241_6F1C08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1242_6F1C18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1243_6F1C28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1244_6F1C38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1245_6F1C48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1246_6F1C58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1247_6F1C68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1248_6F1C78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1251_6F1C88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1252_6F1C98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1253_6F1CA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1254_6F1CB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1255_6F1CC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1256_6F1CD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1257_6F1CE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1258_6F1CF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1259_6F1D08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1260_6F1D18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1261_6F1D28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1262_6F1D38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1263_6F1D48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1264_6F1D58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1265_6F1D68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1266_6F1D78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1267_6F1D88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1268_6F1D98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1269_6F1DA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1270_6F1DB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1271_6F1DC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1272_6F1DD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1273_6F1DE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1274_6F1DF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1275_6F1E08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1276_6F1E18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1277_6F1E28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1278_6F1E38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1279_6F1E48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1280_6F1E58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1281_6F1E68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1282_6F1E78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1283_6F1E88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1284_6F1E98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1285_6F1EA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1286_6F1EB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1287_6F1EC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1288_6F1ED8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1289_6F1EE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1290_6F1EF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1291_6F1F08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1292_6F1F18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1293_6F1F28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1294_6F1F38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1295_6F1F48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1296_6F1F58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1297_6F1F68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1298_6F1F78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1299_6F1F88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1300_6F1F98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1301_6F1FA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1302_6F1FB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1303_6F1FC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1304_6F1FD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1305_6F1FE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1306_6F1FF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1307_6F2008);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1308_6F2018);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1309_6F2028);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1310_6F2038);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1311_6F2048);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1312_6F2058);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1313_6F2068);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1314_6F2078);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1315_6F2088);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1316_6F2098);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1317_6F20A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1318_6F20B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1319_6F20C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1320_6F20D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1321_6F20E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1322_6F20F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1323_6F2108);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1324_6F2118);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1325_6F2128);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1326_6F2138);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1327_6F2148);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1328_6F2158);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1329_6F2168);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1330_6F2178);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1331_6F2188);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1332_6F2198);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1333_6F21A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1334_6F21B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1335_6F21C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1336_6F21D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1337_6F21E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1338_6F21F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1339_6F2208);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1340_6F2218);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1341_6F2228);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1342_6F2238);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1343_6F2248);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1344_6F2258);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1345_6F2268);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1346_6F2278);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1349_6F2288);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1350_6F2298);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1351_6F22A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1352_6F22B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1353_6F22C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1354_6F22D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1355_6F22E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1356_6F22F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1357_6F2308);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1358_6F2318);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1359_6F2328);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1360_6F2338);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1361_6F2348);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1362_6F2358);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1363_6F2368);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1364_6F2378);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1365_6F2388);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1366_6F2398);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1367_6F23A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1368_6F23B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1369_6F23C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1370_6F23D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1371_6F23E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1372_6F23F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1373_6F2408);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1374_6F2418);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1375_6F2428);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1376_6F2438);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1377_6F2448);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1378_6F2458);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1379_6F2468);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1380_6F2478);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1381_6F2488);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1382_6F2498);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1383_6F24A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1386_6F24B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1387_6F24C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1388_6F24D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1389_6F24E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1390_6F24F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1391_6F2508);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1392_6F2518);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1393_6F2528);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1394_6F2538);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1395_6F2548);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1396_6F2558);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1397_6F2568);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1398_6F2578);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1399_6F2588);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1400_6F2598);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1401_6F25A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1402_6F25B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1403_6F25C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1404_6F25D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1405_6F25E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1406_6F25F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1407_6F2608);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1408_6F2618);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1409_6F2628);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1410_6F2638);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1411_6F2648);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1412_6F2658);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1413_6F2668);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1414_6F2678);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1415_6F2688);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1416_6F2698);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1417_6F26A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1418_6F26B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1419_6F26C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1420_6F26D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1421_6F26E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1422_6F26F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1423_6F2708);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1424_6F2718);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1425_6F2728);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1426_6F2738);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1427_6F2748);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1428_6F2758);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1429_6F2768);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1430_6F2778);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1431_6F2788);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1432_6F2798);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1433_6F27A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1434_6F27B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1435_6F27C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1436_6F27D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1437_6F27E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1438_6F27F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1439_6F2808);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1440_6F2818);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1441_6F2828);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1442_6F2838);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1443_6F2848);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1444_6F2858);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1445_6F2868);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1446_6F2878);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1447_6F2888);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1448_6F2898);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1449_6F28A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1450_6F28B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1451_6F28C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1452_6F28D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1453_6F28E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1454_6F28F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1455_6F2908);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1456_6F2918);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1457_6F2928);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1458_6F2938);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1459_6F2948);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1460_6F2958);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1461_6F2968);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1462_6F2978);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1463_6F2988);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1464_6F2998);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1465_6F29A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1466_6F29B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1467_6F29C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1468_6F29D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1469_6F29E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1470_6F29F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1471_6F2A08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1472_6F2A18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1473_6F2A28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1474_6F2A38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1475_6F2A48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1476_6F2A58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1477_6F2A68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1478_6F2A78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1479_6F2A88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1480_6F2A98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1481_6F2AA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1482_6F2AB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1483_6F2AC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1484_6F2AD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1485_6F2AE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1486_6F2AF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1487_6F2B08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1488_6F2B18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1489_6F2B28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1490_6F2B38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1491_6F2B48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1492_6F2B58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1493_6F2B68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1494_6F2B78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1495_6F2B88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1496_6F2B98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1497_6F2BA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1498_6F2BB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1499_6F2BC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1500_6F2BD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1501_6F2BE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1502_6F2BF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1503_6F2C08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1504_6F2C18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1505_6F2C28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1506_6F2C38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1507_6F2C48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1508_6F2C58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1509_6F2C68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1510_6F2C78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1511_6F2C88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1512_6F2C98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1513_6F2CA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1514_6F2CB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1515_6F2CC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1518_6F2CD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1519_6F2CE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1520_6F2CF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1521_6F2D08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1522_6F2D18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1523_6F2D28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1524_6F2D38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1525_6F2D48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1526_6F2D58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1527_6F2D68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1528_6F2D78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1529_6F2D88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1530_6F2D98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1531_6F2DA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1532_6F2DB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1533_6F2DC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1534_6F2DD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1535_6F2DE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1536_6F2DF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1537_6F2E08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1538_6F2E18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1539_6F2E28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1540_6F2E38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1541_6F2E48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1542_6F2E58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1543_6F2E68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1544_6F2E78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1545_6F2E88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1546_6F2E98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1547_6F2EA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1548_6F2EB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1549_6F2EC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1550_6F2ED8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1551_6F2EE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1552_6F2EF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1553_6F2F08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1554_6F2F18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1555_6F2F28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1556_6F2F38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1557_6F2F48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1558_6F2F58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1559_6F2F68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1560_6F2F78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1561_6F2F88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1562_6F2F98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1563_6F2FA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1564_6F2FB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1565_6F2FC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1566_6F2FD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1567_6F2FE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1568_6F2FF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1569_6F3008);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1570_6F3018);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1571_6F3028);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1572_6F3038);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1573_6F3048);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1574_6F3058);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1575_6F3068);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1576_6F3078);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1577_6F3088);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1578_6F3098);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1579_6F30A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1580_6F30B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1581_6F30C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1582_6F30D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1583_6F30E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1584_6F30F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1585_6F3108);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1586_6F3118);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1587_6F3128);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1588_6F3138);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1589_6F3148);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1590_6F3158);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1591_6F3168);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1592_6F3178);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1593_6F3188);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1594_6F3198);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1595_6F31A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1596_6F31B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1597_6F31C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1598_6F31D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1599_6F31E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1600_6F31F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1601_6F3208);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1602_6F3218);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1603_6F3228);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1604_6F3238);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1605_6F3248);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1606_6F3258);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1607_6F3268);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1608_6F3278);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1609_6F3288);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1610_6F3298);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1611_6F32A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1612_6F32B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1613_6F32C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1614_6F32D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1615_6F32E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1616_6F32F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1617_6F3308);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1618_6F3318);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1619_6F3328);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1620_6F3338);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1621_6F3348);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1622_6F3358);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1623_6F3368);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1624_6F3378);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1625_6F3388);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1626_6F3398);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1627_6F33A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1628_6F33B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1629_6F33C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1630_6F33D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1631_6F33E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1632_6F33F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1633_6F3408);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1634_6F3418);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1635_6F3428);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1636_6F3438);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1637_6F3448);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1638_6F3458);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1639_6F3468);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1640_6F3478);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1641_6F3488);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1642_6F3498);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1643_6F34A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1644_6F34B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1645_6F34C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1646_6F34D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1647_6F34E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1648_6F34F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1649_6F3508);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1650_6F3518);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1651_6F3528);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1652_6F3538);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1653_6F3548);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1654_6F3558);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1655_6F3568);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1656_6F3578);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1657_6F3588);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1658_6F3598);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1659_6F35A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1660_6F35B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1661_6F35C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1662_6F35D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1663_6F35E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1664_6F35F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1665_6F3608);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1666_6F3618);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1667_6F3628);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1668_6F3638);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1669_6F3648);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1670_6F3658);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1671_6F3668);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1672_6F3678);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1673_6F3688);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1674_6F3698);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1675_6F36A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1676_6F36B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1677_6F36C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1678_6F36D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1679_6F36E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1680_6F36F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1681_6F3708);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1682_6F3718);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1683_6F3728);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1684_6F3738);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1685_6F3748);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1686_6F3758);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1687_6F3768);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1688_6F3778);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1689_6F3788);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1690_6F3798);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1691_6F37A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1692_6F37B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1693_6F37C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1694_6F37D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1695_6F37E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1696_6F37F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1697_6F3808);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1698_6F3818);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1699_6F3828);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1700_6F3838);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1701_6F3848);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1702_6F3858);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1703_6F3868);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1704_6F3878);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1705_6F3888);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1706_6F3898);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1707_6F38A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1708_6F38B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1709_6F38C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1710_6F38D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1711_6F38E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1712_6F38F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1713_6F3908);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1714_6F3918);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1715_6F3928);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1716_6F3938);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1717_6F3948);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1718_6F3958);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1719_6F3968);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1720_6F3978);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1721_6F3988);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1722_6F3998);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1723_6F39A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1724_6F39B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1725_6F39C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1726_6F39D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1727_6F39E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1728_6F39F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1729_6F3A08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1730_6F3A18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1731_6F3A28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1732_6F3A38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1733_6F3A48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1734_6F3A58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1735_6F3A68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1736_6F3A78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1737_6F3A88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1738_6F3A98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1739_6F3AA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1740_6F3AB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1741_6F3AC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1742_6F3AD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1743_6F3AE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1744_6F3AF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1745_6F3B08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1746_6F3B18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1747_6F3B28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1748_6F3B38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1749_6F3B48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1750_6F3B58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1751_6F3B68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1752_6F3B78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1753_6F3B88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1756_6F3B98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1757_6F3BA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1758_6F3BB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1759_6F3BC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1760_6F3BD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1761_6F3BE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1762_6F3BF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1763_6F3C08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1764_6F3C18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1765_6F3C28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1766_6F3C38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1767_6F3C48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1768_6F3C58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1769_6F3C68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1770_6F3C78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1771_6F3C88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1772_6F3C98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1773_6F3CA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1774_6F3CB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1775_6F3CC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1776_6F3CD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1777_6F3CE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1778_6F3CF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1779_6F3D08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1780_6F3D18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1781_6F3D28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1782_6F3D38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1783_6F3D48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1784_6F3D58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1785_6F3D68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1786_6F3D78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1787_6F3D88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1788_6F3D98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1789_6F3DA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1790_6F3DB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1791_6F3DC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1792_6F3DD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1793_6F3DE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1794_6F3DF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1795_6F3E08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1796_6F3E18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1797_6F3E28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1798_6F3E38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1799_6F3E48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1800_6F3E58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1801_6F3E68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1802_6F3E78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1803_6F3E88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1806_6F3E98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1807_6F3EA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1808_6F3EB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1809_6F3EC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1810_6F3ED8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1811_6F3EE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1812_6F3EF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1813_6F3F08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1814_6F3F18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1815_6F3F28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1816_6F3F38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1817_6F3F48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1818_6F3F58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1819_6F3F68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1820_6F3F78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1821_6F3F88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1822_6F3F98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1823_6F3FA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1824_6F3FB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1825_6F3FC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1826_6F3FD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1827_6F3FE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1828_6F3FF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1829_6F4008);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1830_6F4018);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1831_6F4028);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1832_6F4038);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1833_6F4048);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1834_6F4058);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1835_6F4068);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1836_6F4078);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1837_6F4088);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1838_6F4098);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1839_6F40A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1840_6F40B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1841_6F40C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1842_6F40D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1843_6F40E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1844_6F40F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1845_6F4108);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1846_6F4118);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1847_6F4128);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1848_6F4138);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1849_6F4148);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1850_6F4158);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1851_6F4168);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1852_6F4178);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1853_6F4188);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1854_6F4198);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1855_6F41A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1856_6F41B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1857_6F41C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1858_6F41D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1859_6F41E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1860_6F41F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1861_6F4208);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1862_6F4218);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1863_6F4228);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1864_6F4238);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1865_6F4248);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1866_6F4258);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1867_6F4268);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1868_6F4278);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1869_6F4288);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1870_6F4298);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1871_6F42A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1872_6F42B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1873_6F42C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1874_6F42D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1875_6F42E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1876_6F42F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1877_6F4308);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1878_6F4318);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1879_6F4328);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1880_6F4338);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1881_6F4348);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1882_6F4358);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1883_6F4368);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1884_6F4378);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1885_6F4388);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1886_6F4398);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1887_6F43A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1888_6F43B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1889_6F43C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1890_6F43D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1891_6F43E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1892_6F43F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1893_6F4408);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1894_6F4418);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1895_6F4428);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1896_6F4438);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1897_6F4448);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1898_6F4458);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1899_6F4468);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1900_6F4478);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1901_6F4488);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1902_6F4498);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1903_6F44A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1904_6F44B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1905_6F44C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1906_6F44D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1907_6F44E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1908_6F44F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1909_6F4508);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1910_6F4518);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1911_6F4528);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1912_6F4538);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1913_6F4548);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1914_6F4558);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1915_6F4568);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1916_6F4578);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1917_6F4588);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1918_6F4598);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1919_6F45A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1920_6F45B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1921_6F45C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1922_6F45D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1923_6F45E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1924_6F45F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1925_6F4608);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1926_6F4618);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1927_6F4628);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1928_6F4638);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1929_6F4648);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1930_6F4658);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1931_6F4668);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1932_6F4678);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1933_6F4688);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1934_6F4698);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1935_6F46A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1936_6F46B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1937_6F46C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1938_6F46D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1939_6F46E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1940_6F46F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1941_6F4708);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1942_6F4718);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1943_6F4728);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1944_6F4738);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1945_6F4748);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1946_6F4758);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1947_6F4768);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1948_6F4778);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1949_6F4788);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1950_6F4798);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1951_6F47A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1952_6F47B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1953_6F47C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1954_6F47D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1955_6F47E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1956_6F47F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1957_6F4808);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1958_6F4818);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1959_6F4828);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1960_6F4838);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1961_6F4848);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1962_6F4858);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1963_6F4868);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1964_6F4878);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1965_6F4888);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1966_6F4898);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1967_6F48A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1968_6F48B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1969_6F48C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1970_6F48D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1971_6F48E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1972_6F48F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1973_6F4908);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1974_6F4918);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1975_6F4928);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1976_6F4938);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1977_6F4948);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1978_6F4958);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1979_6F4968);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1980_6F4978);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1981_6F4988);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1982_6F4998);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1983_6F49A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1984_6F49B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1985_6F49C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1986_6F49D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1987_6F49E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1988_6F49F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1989_6F4A08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1990_6F4A18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1991_6F4A28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1992_6F4A38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1993_6F4A48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1994_6F4A58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1995_6F4A68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1996_6F4A78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1997_6F4A88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1998_6F4A98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit1999_6F4AA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2000_6F4AB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2001_6F4AC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2002_6F4AD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2003_6F4AE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2004_6F4AF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2005_6F4B08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2006_6F4B18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2007_6F4B28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2008_6F4B38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2009_6F4B48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2010_6F4B58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2011_6F4B68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2012_6F4B78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2013_6F4B88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2014_6F4B98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2015_6F4BA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2016_6F4BB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2017_6F4BC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2018_6F4BD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2019_6F4BE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2020_6F4BF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2021_6F4C08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2022_6F4C18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2023_6F4C28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2024_6F4C38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2025_6F4C48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2026_6F4C58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2027_6F4C68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2028_6F4C78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2029_6F4C88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2030_6F4C98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2031_6F4CA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2032_6F4CB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2033_6F4CC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2034_6F4CD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2035_6F4CE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2036_6F4CF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2037_6F4D08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2038_6F4D18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2039_6F4D28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2040_6F4D38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2041_6F4D48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2042_6F4D58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2043_6F4D68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2044_6F4D78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2045_6F4D88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2046_6F4D98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2047_6F4DA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2048_6F4DB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2049_6F4DC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2050_6F4DD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2051_6F4DE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2052_6F4DF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2053_6F4E08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2054_6F4E18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2055_6F4E28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2056_6F4E38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2057_6F4E48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2058_6F4E58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2059_6F4E68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2060_6F4E78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2061_6F4E88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2062_6F4E98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2063_6F4EA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2064_6F4EB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2065_6F4EC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2068_6F4ED8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2069_6F4EE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2070_6F4EF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2071_6F4F08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2072_6F4F18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2073_6F4F28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2074_6F4F38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2075_6F4F48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2076_6F4F58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2077_6F4F68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2078_6F4F78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2079_6F4F88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2080_6F4F98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2081_6F4FA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2082_6F4FB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2083_6F4FC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2084_6F4FD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2085_6F4FE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2086_6F4FF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2087_6F5008);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2088_6F5018);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2089_6F5028);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2090_6F5038);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2091_6F5048);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2092_6F5058);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2093_6F5068);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2094_6F5078);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2095_6F5088);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2096_6F5098);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2097_6F50A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2098_6F50B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2099_6F50C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2100_6F50D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2101_6F50E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2102_6F50F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2103_6F5108);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2104_6F5118);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2105_6F5128);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2106_6F5138);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2107_6F5148);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2108_6F5158);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2109_6F5168);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2110_6F5178);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2111_6F5188);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2112_6F5198);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2113_6F51A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2114_6F51B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2115_6F51C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2116_6F51D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2117_6F51E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2118_6F51F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2119_6F5208);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2120_6F5218);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2121_6F5228);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2122_6F5238);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2123_6F5248);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2124_6F5258);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2125_6F5268);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2126_6F5278);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2127_6F5288);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2128_6F5298);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2129_6F52A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2130_6F52B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2131_6F52C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2132_6F52D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2133_6F52E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2134_6F52F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2135_6F5308);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2136_6F5318);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2137_6F5328);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2138_6F5338);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2139_6F5348);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2140_6F5358);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2141_6F5368);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2142_6F5378);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2143_6F5388);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2144_6F5398);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2145_6F53A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2146_6F53B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2147_6F53C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2148_6F53D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2149_6F53E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2150_6F53F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2151_6F5408);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2152_6F5418);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2153_6F5428);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2154_6F5438);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2155_6F5448);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2156_6F5458);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2157_6F5468);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2158_6F5478);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2159_6F5488);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2160_6F5498);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2161_6F54A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2162_6F54B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2163_6F54C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2164_6F54D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2165_6F54E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2166_6F54F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2167_6F5508);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2168_6F5518);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2169_6F5528);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2170_6F5538);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2171_6F5548);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2172_6F5558);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2173_6F5568);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2174_6F5578);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2175_6F5588);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2176_6F5598);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2177_6F55A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2178_6F55B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2179_6F55C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2180_6F55D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2181_6F55E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2182_6F55F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2183_6F5608);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2184_6F5618);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2185_6F5628);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2186_6F5638);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2187_6F5648);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2188_6F5658);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2189_6F5668);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2190_6F5678);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2191_6F5688);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2192_6F5698);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2193_6F56A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2194_6F56B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2195_6F56C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2196_6F56D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2197_6F56E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2198_6F56F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2199_6F5708);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2200_6F5718);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2201_6F5728);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2202_6F5738);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2203_6F5748);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2204_6F5758);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2205_6F5768);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2206_6F5778);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2207_6F5788);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2208_6F5798);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2209_6F57A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2210_6F57B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2211_6F57C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2212_6F57D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2213_6F57E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2214_6F57F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2215_6F5808);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2216_6F5818);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2217_6F5828);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2218_6F5838);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2219_6F5848);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2220_6F5858);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2221_6F5868);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2222_6F5878);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2223_6F5888);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2224_6F5898);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2225_6F58A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2226_6F58B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2227_6F58C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2228_6F58D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2229_6F58E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2230_6F58F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2231_6F5908);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2232_6F5918);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2233_6F5928);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2234_6F5938);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2235_6F5948);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2236_6F5958);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2237_6F5968);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2241_6F5978);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2242_6F5988);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2253_6F5998);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2254_6F59A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2255_6F59A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2256_6F59B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2257_6F59B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2258_6F59C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2259_6F59C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2260_6F59D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2261_6F59D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2262_6F59E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2263_6F59E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2264_6F59F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2265_6F5A08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2266_6F5A18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2267_6F5A28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2268_6F5A38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2269_6F5A48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2270_6F5A58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2271_6F5A68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2272_6F5A78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2273_6F5A88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2274_6F5A90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2275_6F5A98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2276_6F5AA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2277_6F5AA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2278_6F5AB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2279_6F5AB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2280_6F5AC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2281_6F5AC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2282_6F5AD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2283_6F5AD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2284_6F5AE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2285_6F5AE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2286_6F5AF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2287_6F5AF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2288_6F5B00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2289_6F5B08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2290_6F5B10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2291_6F5B18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2292_6F5B20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2293_6F5B28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2294_6F5B38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2295_6F5B48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2296_6F5B58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2297_6F5B68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2298_6F5B78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2299_6F5B88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2300_6F5B98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2301_6F5BA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2302_6F5BB8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2303_6F5BC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2304_6F5BD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2305_6F5BD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2306_6F5BE8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2307_6F5BF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2308_6F5BF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2309_6F5C08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2310_6F5C18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2311_6F5C28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2312_6F5C38);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2313_6F5C50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2314_6F5C70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2315_6F5C90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2316_6F5CB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2317_6F5CC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit2318_6F5CE0);

void WORLD::SetRainEffect()
{
    int j;
    int i;

    for (i = 0; i < 50; i++) {
        switch (fieldrand(4000) / 1000) {
        case 0:
            if (worldman->GetWeather() == 2) {
                rain[i].eff = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8rai1", 0), 1);
            }
            else {
                rain[i].eff = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8rai7", 0), 1);
            }
            break;
        case 1:
            if (worldman->GetWeather() == 2) {
                rain[i].eff = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8rai2", 0), 1);
            }
            else {
                rain[i].eff = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8rai8", 0), 1);
            }
            break;
        case 2:
            if (worldman->GetWeather() == 2) {
                rain[i].eff = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8rai3", 0), 1);
            }
            else {
                rain[i].eff = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8rai9", 0), 1);
            }
            break;
        case 3:
            if (worldman->GetWeather() == 2) {
                rain[i].eff = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8rai4", 0), 1);
            }
            else {
                rain[i].eff = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8rai10", 0), 1);
            }
            break;
        }
        rain[i].mark = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8rai6", 0), 1);
        rain[i].state = 0;
        rain[i].anum = fieldrand(20);
        rain[i].flag = 0;
    }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit3561);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit3562);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit3563);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit3564);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit3565);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit3566);
extern ccChunkIndex nullTexIndex;
extern ccChunkIndex nullClutIndex;
extern "C" void ChangeTex__7ccModelFP10ccTexChunkP10ccTexChunk(ccModel* m, ccTexChunk* t, ccTexChunk* c);
extern "C" void Duplicate__5ccObjFUi(ccObj* o, unsigned int dup);

inline void ChangeTexOf(ccObj* o, ccTexChunk* t, ccTexChunk* c)
{
    if (o->model) {
        ChangeTex__7ccModelFP10ccTexChunkP10ccTexChunk(o->model, t, c);
    }
}

#ifdef NON_MATCHING
// Both SetFog calls set up 0.0f after the table address instead of before its final add.
#include "system/libcc3d_clump.h"
#include "system/syslayer_ctor.h"
#include "system/system.h"

inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq = (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

// The field minimap window. Inferred inline API; the name is ours.
inline void SetMapFrame(ccLayer* l)
{
    l->view[0].SetFrame(340.0f, 28.0f, 160.0f, 160.0f, 80.0f, 80.0f, 1.0f, 1.0f);
}

// Layer setters for the map masks and the font. Inferred inline APIs; the names are ours.
static inline void SetMaskLayer(ccMask* m, ccLayer* l)
{
    m->layer = l;
}

static inline void SetKanjiLayer(ccKanji* k, ccLayer* l)
{
    k->layer = l;
}

// Prelights a clump's objects once so their vertex colors carry the field light.
// Inferred inline API; the name is ours.
inline void CalcClumpVertexColor(float* amb, ccStream* ccs, char* name, ccDistantLight* light)
{
    ccClump* clump = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF(name, 0));
    int k;

    for (k = 0; k < clump->objNum; k++) {
        CalcObjectVertexColor(amb, ccs, (ccObj*)clump->objTbl[k], light);
    }
    delete clump;
}

void WORLD::Init()
{
    int i;
    int j;
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    ccObj* obj;
    int r;
    int g;
    int b;
    unsigned int fogcolor;

    texChunk = 0;
    fireNum = 0;
    field = new FIELD;
    fieldType = worldman->GetFieldType();
    bgNum = worldman->GetBG();
    dungeonNum = 0;
    KeyObjNum = 0;
    mountNum = 0;
    flag = 0;
    ofs_x = 0.0f;
    ofs_y = 0.0f;
    mapFlag = 0;
    worldman->mapLayer = new ccLayer(50, 0);
    SetMapFrame(worldman->mapLayer);
    minimap = new ccMask(512, 64);
    SetMaskLayer(minimap, worldman->mapLayer);
    if (isHacked == 2) {
        minimap->SetTex(fieldccs[fieldType], fieldminimap[fieldType], 1);
    }
    else {
        minimap->SetTex(fieldccs2[fieldType], fieldminimap[fieldType], 1);
    }
    minimap2 = new ccMask(16, 16);
    SetMaskLayer(minimap2, worldman->mapLayer);
    minimap2->SetTex("xallow0", "TEX_xallow0", 1);
    eff2d = new ccMask(64, 64);
    SetMaskLayer(eff2d, worldman->effLayer);
    eff2d->SetTex("field_eff", "TEX_sfsmo1", 1);
    kanji = ccInitKanji(16, 0);
    kanji->ctrl |= 0x10;
    SetKanjiLayer(kanji, worldman->mapLayer);
    if (isHacked == 2) {
        ccs = ccStream::GetCCSAdrs(fieldccs[fieldType]);
    }
    else {
        ccs = ccStream::GetCCSAdrs(fieldccs2[fieldType]);
    }
    if (game->server == 0 || game->server == 1 || game->server == 2 || game->server == 3 || game->server == 4) {
        tccs = ccStream::GetCCSAdrs(tobjCCS[game->server]);
    }
    else {
        tccs = 0;
    }
    effccs = ccStream::GetCCSAdrs("field_eff");
    lensflare = new LENSFLARE(effccs);
    for (i = 0; i < 50; i++) {
        rain[i].eff = 0;
        rain[i].mark = 0;
    }
    thunder.eff[0] = 0;
    thunder.eff[1] = 0;
    thunder.eff[2] = 0;
    thunder.eff[3] = 0;
    field->SetCCS(ccs);
    for (i = 0; i < 40; i++) {
        for (j = 0; j < 40; j++) {
            fobj[i][j] = 0;
            chip[i][j] = 0;
        }
    }
    for (i = 0; i < 40; i++) {
        for (j = 0; j < 40; j++) {
            fcover[i][j] = 0;
        }
    }
    for (i = 0; i < 200; i++) {
        fobj2[i] = 0;
    }
    waterSurface = 0;
    waterSurface2 = 0;
    waterSurface3 = 0;
    for (i = 0; i < 5; i++) {
        BG[i] = 0;
    }
    if (isHacked == 2) {
        backccs[fieldType][4] = bgNum + '1';
        bgccs = ccStream::GetCCSAdrs(backccs[fieldType]);
    }
    else {
        backccs2[fieldType][6] = bgNum + '1';
        bgccs = ccStream::GetCCSAdrs(backccs2[fieldType]);
    }
    if (isHacked == 2) {
        BG[0] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(BGTBL[fieldType].p[bgNum].clumpname0, 0));
        BG[1] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(BGTBL[fieldType].p[bgNum].clumpname1, 0));
        BG[2] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(BGTBL[fieldType].p[bgNum].clumpname2, 0));
        BG[3] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(BGTBL[fieldType].p[bgNum].clumpname3, 0));
        BG[0]->SetFogSw(0);
        BG[1]->SetFogSw(0);
        BG[2]->SetFogSw(0);
        BG[3]->SetFogSw(0);
        r = BGTBL[fieldType].p[bgNum].fr;
        g = BGTBL[fieldType].p[bgNum].fg;
        b = BGTBL[fieldType].p[bgNum].fb;
    }
    else {
        BG[0] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(BGTBL2[fieldType].p[bgNum].p, 0));
        BG[1] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(BGTBL2[fieldType].p[bgNum].clumpname0, 0));
        BG[2] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(BGTBL2[fieldType].p[bgNum].clumpname1, 0));
        BG[3] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(BGTBL2[fieldType].p[bgNum].clumpname2, 0));
        BG[4] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(BGTBL2[fieldType].p[bgNum].clumpname3, 0));
        BG[0]->SetFogSw(0);
        BG[1]->SetFogSw(0);
        BG[2]->SetFogSw(0);
        BG[3]->SetFogSw(0);
        BG[4]->SetFogSw(0);
        r = BGTBL2[fieldType].p[bgNum].fr;
        g = BGTBL2[fieldType].p[bgNum].fg;
        b = BGTBL2[fieldType].p[bgNum].fb;
    }
    if (fieldType == 6) {
        char* aur_name[6] = { "CMP_sfh7aur1", "CMP_sfh7aur2", "CMP_sfh7aur3", "CMP_sfh7aur4", "CMP_sfh7aur5", "CMP_sfh7aur6" };

        BG[5] = new ccClump((ccClumpChunk*)bgccs->GetChunkAdrsF(aur_name[bgNum], 0));
        BG[5]->SetFogSw(0);
    }
    float ambient[4];
    ccDistantLight* light;
    ccTexChunk* texc;

    fogcolor = (b << 16) | (g << 8) | r;
    if (isHacked == 2) {
        cc3d->SetFog(BGTBL[fieldType].p[bgNum].near, BGTBL[fieldType].p[bgNum].far, 0.0f, BGTBL[fieldType].p[bgNum].per, fogcolor);
    }
    else {
        cc3d->SetFog(BGTBL2[fieldType].p[bgNum].near, BGTBL2[fieldType].p[bgNum].far, 0.0f, BGTBL2[fieldType].p[bgNum].per, fogcolor);
    }
    SetBgColor(ccSys, fogcolor & 0xFFFFFF);
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv((ccAnmOption)1);
    if (isHacked == 2) {
        lgtAnm->SetAnm((ccAnmChunk*)bgccs->GetChunkAdrsF(BGTBL[fieldType].p[bgNum].anmname, 0), 0);
        lgtAnm->AnimateForward();
        light = (ccDistantLight*)lgtAnm->GetSubstAdrsF(BGTBL[fieldType].p[bgNum].lgname, false);
    }
    else {
        lgtAnm->SetAnm((ccAnmChunk*)bgccs->GetChunkAdrsF(BGTBL2[fieldType].p[bgNum].anmname, 0), 0);
        lgtAnm->AnimateForward();
        light = (ccDistantLight*)lgtAnm->GetSubstAdrsF(BGTBL2[fieldType].p[bgNum].lgname, false);
    }
    lgtAnm->GetAmbient(ambient);
    cc3d->lightGrp.AddGrp(light);
    cc3d->SetAmbient(ambient);
    worldman->SetLightDirection(light);
    for (i = 0; i < EnterObjTABLE[fieldType].num; i++) {
        CalcClumpVertexColor(ambient, ccs, EnterObjTABLE[fieldType].p[i].clumpname, light);
    }
    for (i = 0; i < BaseObjTABLE[fieldType].num; i++) {
        CalcClumpVertexColor(ambient, ccs, BaseObjTABLE[fieldType].p[i].clumpname, light);
    }
    for (i = 0; i < SubObjTABLE[fieldType].num; i++) {
        CalcClumpVertexColor(ambient, ccs, SubObjTABLE[fieldType].p[i].clumpname, light);
    }
    for (i = 0; i < KeyObjTABLE[fieldType].num; i++) {
        CalcClumpVertexColor(ambient, ccs, KeyObjTABLE[fieldType].p[i].clumpname, light);
    }
    for (i = 0; i < TreeObjTABLE[fieldType].num; i++) {
        CalcClumpVertexColor(ambient, ccs, TreeObjTABLE[fieldType].p[i].clumpname, light);
    }
    if (fieldType == 10 || fieldType == 2 || fieldType == 3 || fieldType == 9 || fieldType == 8) {
        for (i = 0; i < LakeObjTABLE[fieldType].num; i++) {
            CalcClumpVertexColor(ambient, ccs, LakeObjTABLE[fieldType].p[i].clumpname, light);
        }
    }
    switch (fieldType) {
    case 2:
        for (i = 0; i < sizeof(field_c_etcObj) / sizeof(char*); i++) {
            CalcClumpVertexColor(ambient, ccs, field_c_etcObj[i], light);
        }
        break;
    case 7:
        for (i = 0; i < sizeof(field_i_etcObj) / sizeof(char*); i++) {
            CalcClumpVertexColor(ambient, ccs, field_i_etcObj[i], light);
        }
        break;
    }
    for (i = 0; i < 40; i++) {
        for (j = 0; j < 40; j++) {
            chip[i][j] = new FIELD_MESH;
            chip[i][j]->SetParent(field);
        }
    }
    bgTexGrp = (ccBltGrpChunk*)bgccs->GetChunkAdrsF("BLT_bg", 0);
    objTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_obj", 0);
    objTexGrp2 = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_obj2", 0);
    floorTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_floor", 0);
    for (i = 0; i < 200; i++) {
        snow[i] = 0;
    }
    if (worldman->GetWeather() == 4 || worldman->GetWeather() == 5) {
        if (worldman->GetWeather() == 5) {
            for (i = 0; i < 200; i++) {
                snow[i] = new SNOW(ccs, 1);
            }
        }
        else {
            for (i = 0; i < 100; i++) {
                snow[i] = new SNOW(ccs, 0);
            }
        }
    }
    if (fieldType == 0) {
        for (i = 0; i < 16; i++) {
            snow[i] = new SNOW(ccs, 2);
        }
    }
    if (fieldType == 2 || fieldType == 3 || fieldType == 5 || fieldType == 6) {
        smokeSleepTime = fieldrand(300);
        smokeSleepTime += 150;
        for (i = 0; i < 5; i++) {
            SetSmoke2d(i);
        }
    }
    tobj = 0;
    bird = 0;
    particle = ccStream::GetCCSAdrs("particle");
    cmnEff = 0;
    cmnEff = new ccEff((ccEffChunk*)particle->GetChunkAdrsF("EFF_x001", 0), 1);
    switch (fieldType) {
    case 0:
        DrawSteam(0);
        break;
    }
    if (worldman->GetFieldType() == 0 || worldman->GetFieldType() == 1 || worldman->GetFieldType() == 2 || worldman->GetFieldType() == 3) {
        mirage = ccStream::GetCCSAdrs("sfzair1");
        mirageWall = new ccAnm;
        mirageWall->SetAnm((ccAnmChunk*)mirage->GetChunkAdrsF("ANM_sfzair1a", 0), 0);
        mirageWall->SetFogSw(0);
        obj = (ccObj*)mirageWall->GetSubstAdrsF("OBJ_sfzair00", false);
        Duplicate__5ccObjFUi(obj, 0x2008);
        desc.flag = 0x50;
        desc.psm = 0;
        desc.tw = 7;
        desc.th = 7;
        desc.aref = 0x70;
        desc.mipmap = 0;
        desc.pos[0].x = 0x380;
        desc.pos[0].y = 0;
        texChunk = new ccTexChunk(&nullTexIndex, &nullClutIndex, &desc);
        ChangeTexOf(obj, texChunk, 0);
    }
    else {
        mirage = 0;
        mirageWall = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/world", Init__5WORLDFv);
#endif

void WORLD::SetSmoke2d(int i)
{
    smoke2d[i].x = fieldrand(512);
    smoke2d[i].x = -smoke2d[i].x;
    smoke2d[i].y = fieldrand(384);
    smoke2d[i].speedX = fieldrand(20);
    smoke2d[i].speedX += 20;
    smoke2d[i].speedY = fieldrand(20);
    smoke2d[i].speedY -= 10;
}

#ifdef NON_MATCHING
// Raises a FRACTAL2 patch somewhere CheckMount allows; gives up after 100 tries.
// The patch is placed on even grid coordinates and marked in the 40x40 mnt grid.
int WORLD::MakeHill(int size)
{
    int x;
    int y;
    int i;
    int j;
    FRACTAL2* fractal;
    int cnt;

    cnt = 0;
    fractal = new FRACTAL2(size);
    fractal->Generate();
    while (1) {
        x = fieldrand(80 - size);
        y = fieldrand(80 - size);
        if (!field->CheckMount(x / 2 * 2 / 2, y / 2 * 2 / 2, x / 2 * 2 / 2 + size / 2, y / 2 * 2 / 2 + size / 2)) {
            break;
        }
        if (++cnt == 100) {
            delete fractal;
            return 0;
        }
    }
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            field->SetHeight(i + x / 2 * 2, j + y / 2 * 2, fractal->getHeight(i, j));
            field->mnt[x / 2 * 2 / 2 + i / 2][y / 2 * 2 / 2 + j / 2] = 1;
        }
    }
    delete fractal;
    return 1;
}

#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/world", MakeHill__5WORLDFi);
#endif

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4126);
#include "system/sysblt.h"

void WORLD::Generate()
{
    int i;
    int j;
    int k;
    int size;
    ccObj* obj;
    int cnt;
    int small;
    int large;
    sceVu0FVECTOR pos = { 24000.0f, 24000.0f, 0.0f, 1.0f };
    sceVu0FVECTOR startPos;
    sceVu0FVECTOR ambient;
    float percent;
    float dist;
    int flag;
    sceVu0FVECTOR dirc;
    sceVu0FVECTOR flyPos;
    ccTexChunk* tex;
    unsigned char* texp;
    float h;
    ccTexChunk* texc;

    water = 0;
    field->MakeField(0);
    if (game->field) {
        for (j = -1; j < 2; j++) {
            for (i = -1; i < 2; i++) {
                field->check[20 + i][20 + j] = 1;
                field->mnt[20 + i][20 + j] = 1;
            }
        }
        field->Flat(20, 20, 3, 3);
        field->CalcWorldMeshPosition(pos, 20, 20);
        worldman->SetStartPos(pos);
    }
    switch (worldman->wordparam->ground) {
    case 0:
        small = 3;
        large = 1;
        break;
    case 1:
        small = 5;
        large = 1;
        break;
    case 2:
        small = 8;
        large = 1;
        break;
    }
    while (large) {
        size = fieldrand(10) + 20;
        if (MakeHill(size) == 1) {
            large--;
        }
    }
    while (small) {
        size = fieldrand(10) + 10;
        if (MakeHill(size) == 1) {
            small--;
        }
    }
    cc3d->GetAmbient(ambient);
    for (i = 0; i < 40; i++) {
        for (j = 0; j < 40; j++) {
            chip[i][j]->SetClump(ccs, BaseMeshName[fieldType].p[0]);
        }
    }
    switch (worldman->eventAreaNumber) {
    case 28:
    case 39:
    case 40:
    case 41:
    case 42:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
        break;
    default:
        SetDungeonEnter(0, &EnterObjTABLE[fieldType]);
        break;
    }
    if (fieldType == 10 || fieldType == 2 || fieldType == 3 || fieldType == 9 || fieldType == 8) {
        SetLake(&LakeObjTABLE[fieldType]);
    }
    maxKeyObj = 20;
    maxBaseObj = 35;
    maxSubObj = 30;
    maxTreeObj = 35;
    if (fieldType == 7) {
        maxKeyObj /= 2;
        maxBaseObj /= 3;
        maxTreeObj /= 2;
    }
    if (fieldType == 1) {
        maxTreeObj /= 6;
    }
    percent = 1.0f;
    switch (worldman->wordparam->object) {
    case 0:
        percent = 0.8f;
        break;
    case 1:
        percent = 0.9f;
        break;
    }
    maxKeyObj = maxKeyObj * percent;
    maxSubObj = maxSubObj * percent;
    maxBaseObj = maxBaseObj * percent;
    maxTreeObj = maxTreeObj * percent;
    field->InitQuad();
    SetKeyObject(&KeyObjTABLE[fieldType], maxKeyObj);
    SetSubObject(&SubObjTABLE[fieldType], maxSubObj);
    SetBaseObject(&BaseObjTABLE[fieldType], maxBaseObj);
    if (fieldType != 1) {
        SetTreeObject(&TreeObjTABLE[fieldType], maxTreeObj);
    }
    else {
        SetTreeObject_B(&TreeObjTABLE[fieldType], maxTreeObj);
    }
    field->InitQuad();
    if (isHacked == 2) {
        field->CalcVertexColor(ambient, (ccDistantLight*)lgtAnm->GetSubstAdrsF(BGTBL[fieldType].p[bgNum].lgname, false));
    }
    else {
        field->CalcVertexColor(ambient, (ccDistantLight*)lgtAnm->GetSubstAdrsF(BGTBL2[fieldType].p[bgNum].lgname, false));
    }
    SetCover();
    for (;;) {
        for (j = 0; j < 40; j++) {
            for (i = 0; i < 40; i++) {
                if (!field->check[i][j] && !field->check[i + 1][j] && !field->check[i][j + 1] && !field->check[i + 1][j + 1] && fieldrand(100) > 95) {
                    field->CalcWorldMeshPosition(startPos, i, j);
                    if (!worldman->IsProtectArea()) {
                        goto found;
                    }
                    dist = ccGetDist(startPos, worldman->dungeonPos[0]);
                    if (!(dist <= 7000.0f)) {
                        goto found;
                    }
                }
            }
        }
    }
found:
    if (game->field) {
        field->CalcWorldMeshPosition(startPos, 20, 20);
    }
    worldman->SetStartPos(startPos);
    if ((game->server == 0 || game->server == 1 || game->server == 2 || game->server == 3 || game->server == 4) && fieldrand(100) > 85) {
        tobj = new TOBJ;
        tobj->Init(tccs, tobjAnm[game->server], game->server);
    }
    if (worldman->GetWeather() == 2 || worldman->GetWeather() == 3) {
        SetRainEffect();
    }
    if (worldman->GetWeather() == 3) {
        thunder.cnt = 0;
        thunder.eff[0] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8thu1", 0), 1);
        thunder.eff[0]->SetPrim(thunder.eff[0]->GetPrim() & ~0x20UL);
        thunder.eff[1] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8thu2", 0), 1);
        thunder.eff[1]->SetPrim(thunder.eff[1]->GetPrim() & ~0x20);
        thunder.eff[2] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8thu3", 0), 1);
        thunder.eff[2]->SetPrim(thunder.eff[2]->GetPrim() & ~0x20);
        thunder.eff[3] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sfp8thu4", 0), 1);
        thunder.eff[3]->SetPrim(thunder.eff[3]->GetPrim() & ~0x20);
    }
    if ((worldman->GetTime() == 2 || isHacked == 3) && worldman->GetFieldType() != 9) {
        for (i = 0; i < 5; i++) {
            firefly[i] = new FIREFLY;
            flag = 1;
            while (flag) {
                pos[0] = fieldrand(worldman->maxx);
                pos[1] = fieldrand(worldman->maxy);
                pos[2] = GetHeight(pos[0], pos[1]);
                firefly[i]->SetBasePosition(pos);
                if (isHacked == 3) {
                    firefly[i]->Init(effccs, 600);
                }
                else {
                    firefly[i]->Init(effccs, "EFF_sfpfir_1", "EFF_sfpfir_2", 300);
                }
                flag = 0;
            }
        }
    }
    if (worldman->GetFieldType() == 9) {
        for (i = 0; i < 15; i++) {
            j = fieldrand(2000) - 1000;
            dirc[0] = j / 1000.0f;
            j = fieldrand(2000) - 1000;
            dirc[1] = j / 1000.0f;
            j = fieldrand(2000) - 1000;
            dirc[2] = j / 1000.0f;
            sceVu0CopyVector(flyPos, startPos);
            flyPos[2] = flyPos[2] + fieldrand(300);
            firefly2[i] = new FIREFLY2;
            firefly2[i]->Init(effccs, "EFF_sfzfir1");
            firefly2[i]->SetDirc(dirc);
            firefly2[i]->SetBasePosition(flyPos);
        }
    }
    tex = (ccTexChunk*)ccs->GetChunkAdrsF(fieldminimap[fieldType], 0);
    if (tex->bltData) {
        texp = (unsigned char*)tex->bltData->dataAdrs;
    }
    else {
        texp = 0;
    }
    for (j = 0; j < 80; j++) {
        k = 79;
        for (i = 0; i < 80; i++) {
            h = field->GetHeight(i, j);
            h *= 0.12402344f;
            texp[k + ((255 - j) << 8)] = (char)(unsigned char)h + 128;
            k--;
        }
    }
    if (fieldType == 10 && worldman->GetTime() != 2 && worldman->GetWeather() != 2 && worldman->GetWeather() != 3) {
        bird = new BIRD;
        bird->Init(effccs, "CMP_sfp8how1", 0);
        bird->SetPos(worldman->dungeonPos[0][0], worldman->dungeonPos[0][1]);
    }
    desc.flag = 0x50;
    desc.psm = 0;
    desc.tw = 7;
    desc.th = 7;
    desc.aref = 0x70;
    desc.mipmap = 0;
    desc.pos[0].x = 0x380;
    desc.pos[0].y = 0;
    if (!texChunk) {
        texChunk = new ccTexChunk(&nullTexIndex, &nullClutIndex, &desc);
    }
    if (waterSurface2) {
        obj = (ccObj*)waterSurface2->GetSubstAdrsF("OBJ_water00", false);
        Duplicate__5ccObjFUi(obj, 0x2008);
        ChangeTexOf(obj, texChunk, 0);
        obj = (ccObj*)waterSurface3->GetSubstAdrsF("OBJ_water00", false);
        Duplicate__5ccObjFUi(obj, 0x2000);
    }
}
// VU0 conversion to signed 12-bit fixed point.
inline long Ftoi12(float f)
{
    long fixed_point;

    __asm__ volatile("qmtc2.ni %1, $vf1; vftoi12.x $vf1, $vf1; qmfc2.ni %0, $vf1; dsll32 %0, %0, 0; dsra32 %0, %0, 0"
                     : "=r"(fixed_point)
                     : "r"(f));
    return fixed_point;
}

// The UV variant truncates to the 16-bit texture offset.
inline unsigned short Ftoi12UV(float f)
{
    long fixed_point;

    __asm__ volatile("qmtc2.ni %1, $vf1; vftoi12.x $vf1, $vf1; qmfc2.ni %0, $vf1; dsll32 %0, %0, 0; dsra32 %0, %0, 0"
                     : "=r"(fixed_point)
                     : "r"(f));
    return fixed_point;
}

// Inferred inline APIs; the names are ours.
inline void ObjSetUV(ccObj* o, int u, int v, ccMaterialChunk* check, int mask)
{
    if (o->model) {
        o->model->SetUV(u, v, check, mask);
    }
}

inline void SetUVOf(ccObj* o, float u, float v, int n)
{
    unsigned short iu = Ftoi12UV(u);
    unsigned short iv = Ftoi12UV(v);

    ObjSetUV(o, iu, iv, 0, n);
}

void WORLD::DrawBG()
{
    static float v = 0.0f;
    static float v2 = 1.0f;
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    ccMaterial* mat;
    static sceVu0FVECTOR rot2 = { 0.0f, 0.0f, 0.0f, 1.0f };
    static sceVu0FVECTOR rot3 = { 0.0f, 0.0f, 0.0f, 1.0f };

    BGPos[0] = ofs_x;
    BGPos[1] = ofs_y;
    BGPos[2] = 0.0f;
    if (isHacked == 2) {
        mat = (ccMaterial*)bgccs->GetSubstAdrsF(BgMatName[fieldType].p[bgNum], 0);
        mat->v = Ftoi12(v) - mat->chunk->cropV;
        v += 0.003f;
        if (v > 1.0f) {
            v -= 1.0f;
        }
    }
    else {
        rot2[2] += 0.001f;
        if (rot2[2] > 3.14f) {
            rot2[2] = -3.14f;
        }
        rot3[2] -= 0.001f;
        if (rot3[2] < -3.14f) {
            rot3[2] = 3.14f;
        }
        mat = (ccMaterial*)bgccs->GetSubstAdrsF(BgMatName2[fieldType].p[bgNum], 0);
        mat->v = Ftoi12(v) - mat->chunk->cropV;
        ccLayer::active = worldman->bgLayer[4];
        BG[4]->SetMatrix_PosRotZYX(BGPos, rot);
        BG[4]->Draw();
        v -= 0.003f;
        if (v < 0.0f) {
            v += 1.0f;
        }
    }
    ccLayer::active = worldman->bgLayer[0];
    BG[0]->SetMatrix_PosRotZYX(BGPos, rot);
    BG[0]->Draw();
    ccLayer::active = worldman->bgLayer[1];
    BG[1]->SetMatrix_PosRotZYX(BGPos, rot);
    BG[1]->Draw();
    ccLayer::active = worldman->bgLayer[2];
    BG[2]->SetMatrix_PosRotZYX(BGPos, rot2);
    BG[2]->Draw();
    if (fieldType == 6) {
        SetUVOf((ccObj*)BG[5]->objTbl[0], v, 0.0f, 2);
        BG[5]->SetMatrix_PosRotZYX(BGPos, rot3);
        BG[5]->Draw();
    }
    ccLayer::active = worldman->bgLayer[3];
    BG[3]->SetMatrix_PosRotZYX(BGPos, rot3);
    BG[3]->Draw();
    ccLayer::active = worldman->bgLayer[0];
}

// Inferred inline helper; the name is ours.
static inline int WrapChip(int n)
{
    int r;

    r = n;
    if (n >= 40) {
        r = n - 40;
    }
    else if (n < 0) {
        r = n + 40;
    }
    return r;
}

void WORLD::DrawObject()
{
    int i;
    int j;
    int x;
    int y;
    int k;
    int l;

    x = ofs_x / 1200.0f;
    y = ofs_y / 1200.0f;
    for (i = 0; i < KeyObjNum; i++) {
        if (fobj2[i]->type != 0 && fobj2[i]->type != 1 && fobj2[i]->type != 6) {
            fobj2[i]->Draw();
        }
    }
    for (i = x - 6; i < x + 6; i++) {
        for (j = y - 6; j < y + 6; j++) {
            k = WrapChip(i);
            l = WrapChip(j);
            if (fobj[k][l] != 0) {
                if (fobj[k][l]->clump != 0) {
                    fobj[k][l]->clump->HitDisable();
                }
                else {
                    fobj[k][l]->anm->HitDisable();
                }
            }
            if (fobj[chip[k][l]->mx][chip[k][l]->my] != 0) {
                fobj[chip[k][l]->mx][chip[k][l]->my]->Draw(chip[k][l]->wp);
            }
        }
    }
}

void WORLD::DrawMesh()
{
    int i;
    int j;
    int x;
    int y;
    int k;
    int l;
    float lp[4];

    for (i = 0; i < KeyObjNum; i++) {
        if (fobj2[i]->type == 6) {
            fobj2[i]->Draw();
        }
    }
    x = ofs_x / 1200.0f;
    y = ofs_y / 1200.0f;
    for (i = x - 6; i < x + 6; i++) {
        for (j = y - 6; j < y + 6; j++) {
            chip[WrapChip(i)][WrapChip(j)]->draw();
        }
    }
    for (i = x - 6; i < x + 6; i++) {
        for (j = y - 6; j < y + 6; j++) {
            k = WrapChip(i);
            l = WrapChip(j);
            if (fcover[chip[k][l]->mx][chip[k][l]->my] != 0) {
                sceVu0AddVector(lp, fcover[chip[k][l]->mx][chip[k][l]->my]->pos, chip[k][l]->wp);
                fcover[chip[k][l]->mx][chip[k][l]->my]->Draw(lp);
            }
        }
    }
}

#include "system/fade.h"

int checkCameraType();
void cameraGetRot(float* rot, int id);
void cameraGetRot2(float* rot, int id);
void ccSeOn(int code);
void cameraGetPos(float* pos, int id);

void WORLD::DrawRain()
{
    int x;
    int y;
    int i;
    sceVu0FVECTOR wp;
    sceVu0FVECTOR cpos;
    sceVu0FVECTOR tmp;
    sceVu0FMATRIX m;
    sceVu0FVECTOR crot;
    float r;
    static int tcnt = fieldrand(60) + 60;
    static int tcnt2 = 750;
    static int secnt = 0;
    static int seflag = 0;

    cameraGetPos(cpos, 1);
    for (i = 0; i < 50; i++) {
        if (!rain[i].flag) {
            x = fieldrand(3000) - 1500;
            y = fieldrand(3000) - 1500;
            rain[i].pos[0] = x + cpos[0];
            rain[i].pos[1] = y + cpos[1];
            flag = 1;
        }
        ccTransPosW2P(tmp, rain[i].pos);
        ccTransPosP2W(wp, tmp);
        wp[2] = GetHeight(wp[0], wp[1]);
        sceVu0CopyVector(rain[i].eff->pos, wp);
        rain[i].eff->Draw(rain[i].anum);
        rain[i].anum++;
        if (rain[i].anum == 20) {
            rain[i].anum = 0;
            rain[i].anum2 = 0;
            rain[i].state = 1;
            rain[i].flag = 0;
            sceVu0CopyVector(rain[i].pos2, rain[i].pos);
            rain[i].pos2[2] += 10.0f;
        }
        if (rain[i].state == 1) {
            wp[2] = 10.0f + GetHeight(wp[0], wp[1]);
            sceVu0CopyVector(rain[i].mark->pos, wp);
            rain[i].mark->Draw(rain[i].anum2);
            rain[i].anum2++;
            if (rain[i].anum2 == 15) {
                rain[i].state = 0;
            }
        }
    }
    if (worldman->GetWeather() == 3) {
        tcnt--;
        tcnt2--;
        if (!tcnt) {
            thunder.type = fieldrand(4000) / 1000;
            thunder.eff[thunder.type]->pos[0] = 0.0f;
            thunder.eff[thunder.type]->pos[1] = -12000.0f;
            thunder.eff[thunder.type]->pos[1] += fieldrand(6000) - 3000;
            thunder.eff[thunder.type]->pos[2] = 900.0f;
            sceVu0UnitMatrix(m);
            if (checkCameraType() == 1) {
                cameraGetRot2(crot, 1);
            }
            else {
                cameraGetRot(crot, 1);
            }
            crot[0] = 0.0f;
            crot[1] = 0.0f;
            r = fieldrand(157) / 100.0f - 0.785f;
            if (crot[2] + r < -3.14f || crot[2] + r > 3.14f) {
                crot[2] = -1.0f * crot[2];
            }
            crot[2] += r;
            sceVu0RotMatrix(m, m, crot);
            sceVu0ApplyMatrix(thunder.eff[thunder.type]->pos, m, thunder.eff[thunder.type]->pos);
            thunder.cnt = 4;
            tcnt = fieldrand(30) + 30;
        }
        if (!tcnt2) {
            scFadeDef->EntryFlash(10, 0x80FFFFFF);
            tcnt2 = fieldrand(600) + 900;
            secnt = fieldrand(20) + 30;
            seflag = 1;
        }
        if (seflag) {
            secnt--;
        }
        if (!secnt && seflag == 1) {
            ccSeOn(0xEC);
            seflag = 0;
        }
        if (thunder.cnt) {
            thunder.eff[thunder.type]->pos[0] += ofs_x;
            thunder.eff[thunder.type]->pos[1] += ofs_y;
            thunder.eff[thunder.type]->Draw(0);
            thunder.eff[thunder.type]->pos[0] -= ofs_x;
            thunder.eff[thunder.type]->pos[1] -= ofs_y;
            thunder.cnt--;
        }
    }
}

void WORLD::DrawSnow()
{
    int i;
    int weather;

    weather = worldman->GetWeather();
    if (weather == 4 || weather == 5) {
        if (weather == 5) {
            for (i = 0; i < 200; i++) {
                snow[i]->Move();
            }
            for (i = 0; i < 200; i++) {
                snow[i]->Draw();
            }
        }
        else {
            for (i = 0; i < 100; i++) {
                snow[i]->Move();
            }
            for (i = 0; i < 100; i++) {
                snow[i]->Draw();
            }
        }
    }
}


#include "system/system.h"

extern short camID;
void cameraGetPos(float* pos, int id);
int effSmoke(float* pos, float* speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out);

// Stores VU0's constant vf0, (0, 0, 0, 1). The name is ours.
static inline void ClearVector(float* v)
{
    __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v));
}

void WORLD::DrawEffect()
{
    int i;
    int weather = worldman->GetWeather();
    float dist;
    sceVu0FVECTOR tmp;
    sceVu0FVECTOR camPos;
    sceVu0FVECTOR expPos;
    sceVu0FVECTOR expSpd;
    sceVu0FMATRIX lmat;
    static int sleep = 0;

    cameraGetPos(camPos, camID);
    if (weather == 2 || weather == 3) {
        DrawRain();
    }
    if (fieldType == 7) {
        for (i = 0; i < fireNum; i++) {
            ccTransPosW2P(tmp, firePos[i]);
            ccTransPosP2W(firePos[i], tmp);
            dist = ccGetDist(camPos, firePos[i]);
            if (dist < 6500.0f && !(ccSys->count & 1)) {
                sceVu0UnitMatrix(lmat);
                sceVu0RotMatrixX(lmat, lmat, DEG2RAD(ccRand() & 0xFFFF));
                sceVu0RotMatrixY(lmat, lmat, DEG2RAD(ccRand() & 0xFFFF));
                sceVu0RotMatrixZ(lmat, lmat, DEG2RAD(ccRand() & 0xFFFF));
                ClearVector(expSpd);
                expSpd[0] = 10.0f;
                sceVu0ApplyMatrix(expSpd, lmat, expSpd);
                sceVu0CopyVector(expPos, firePos[i]);
                expPos[0] += expSpd[0];
                expPos[1] += expSpd[1];
                expPos[2] += expSpd[2];
                ClearVector(expSpd);
                expSpd[0] = 1.0f;
                sceVu0ApplyMatrix(expSpd, lmat, expSpd);
                expSpd[2] += 2.5f;
                effSmoke(expPos, expSpd, 1.0f, 8, 0xD0, 0x200, 0x20);
            }
        }
    }
    DrawSnow();
    if (fieldType == 0) {
        for (i = 0; i < 16; i++) {
            snow[i]->Move();
        }
        for (i = 0; i < 16; i++) {
            snow[i]->Draw();
        }
    }
    if (fieldType == 2 || fieldType == 3 || fieldType == 5 || fieldType == 6) {
        if (smokeSleepTime) {
            smokeSleepTime--;
            if (!smokeSleepTime) {
                smokeActiveTime = fieldrand(300);
                smokeActiveTime += 150;
                smokeAlpha = 1;
                smokeNum = fieldrand(4);
                smokeNum += 1;
            }
        }
        else {
            if (smokeActiveTime) {
                smokeActiveTime--;
            }
            else {
                if (smokeAlpha) {
                    smokeAlpha -= 0.005f;
                }
                if (smokeAlpha <= 0.0f) {
                    smokeSleepTime = fieldrand(300);
                    smokeSleepTime += 150;
                }
            }
            eff2d->transp = smokeAlpha;
            for (i = 0; i < smokeNum; i++) {
                eff2d->SetDrawSize(512.0f, 512.0f);
                eff2d->SetTexelSize(0x80, 0x80);
                eff2d->SetDrawPos(smoke2d[i].x, smoke2d[i].y);
                eff2d->SetCenter(0.0f, 0.0f);
                eff2d->SetAlpha(0x60);
                eff2d->MakePacket(0, 1);
                smoke2d[i].x += smoke2d[i].speedX;
                smoke2d[i].y += smoke2d[i].speedY;
                if (smoke2d[i].x > 512.0f || smoke2d[i].y > 384.0f || smoke2d[i].y < -512) {
                    smoke2d[i].x = fieldrand(512);
                    smoke2d[i].x = -smoke2d[i].x;
                    smoke2d[i].y = fieldrand(384);
                    smoke2d[i].speedX = fieldrand(20);
                    smoke2d[i].speedX += 20;
                    smoke2d[i].speedY = fieldrand(20);
                    smoke2d[i].speedY -= 10;
                }
            }
            eff2d->SendPacketS();
        }
    }
    if (worldman->GetTime() == 2 || isHacked == 3 || worldman->GetFieldType() == 9) {
        if (worldman->GetFieldType() == 9) {
            if (worldman->GetWeather() == 2 || worldman->GetWeather() == 3) {
                return;
            }
            for (i = 0; i < 15; i++) {
                firefly2[i]->Move();
                firefly2[i]->Draw();
            }
        }
        else {
            for (i = 0; i < 5; i++) {
                firefly[i]->Move();
                firefly[i]->Draw();
            }
        }
    }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4969);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4970);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4971);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4972);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4973);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4974);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4975);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4977);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4978);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4979);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4980);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4981);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4982);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4983);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4985);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4986);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4987);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4988);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4989);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4990);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4991_6F61A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4993_6F61C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4994);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4995);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4996);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4997);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4998);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit4999);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5001);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5002);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5003);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5004);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5006_6F6320);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5007);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5008);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5009);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5011);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5012);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5013);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5014);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5016);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5017);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5018);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5019);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5021);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5022);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5023);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5024);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5025);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5026);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5027);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5029);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5030);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5031);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5032);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5033);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5034);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/world", lit5035);
#include "system/libcc3d_blt.h"

int checkCameraType();
int checkCameraID();
void cameraGetRot(float* rot, int id);
void cameraGetRot2(float* rot, int id);
void waterUVModifi(ccObj* obj);

// Inferred inline APIs; the names are ours.
inline void GetWorldPos(ccCoord* c, float* p)
{
    c->UpdateLWMatrix();
    sceVu0CopyVector(p, c->lwMatrix[3]);
}

inline void SetWorldPos(ccCoord* c, float* p)
{
    sceVu0UnitMatrix(c->matrix);
    sceVu0TransMatrix(c->matrix, c->matrix, p);
    c->matCalcSW = 1;
}

// Inferred inline API; the name is ours.
inline void SetLocalTp(ccCoord* c, float t)
{
    c->localtp = t;
}

void WORLD::Draw()
{
    static float u = 0.0f;
    static float v = 0.0f;
    int i;
    sceVu0FMATRIX m;
    sceVu0FVECTOR pos = { 24000.0f, 24000.0f, 100.0f, 1.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR tmp;
    sceVu0FVECTOR ppos;
    sceVu0FVECTOR scale;
    ccMaterial* mat;
    ccObj* obj;

    if (!snowfirst) {
        snowfirst = 1;
        if (worldman->GetWeather() == 4 || worldman->GetWeather() == 5) {
            for (i = 0; i < 10; i++) {
                DrawSnow();
            }
        }
    }
    if (!game->inBattle) {
        DrawMiniMap();
    }
    worldman->dof2->MakePacket(&sysLayer);
    worldman->dof->MakePacket(&sysLayer);
    worldman->SetActiveLayer(6);
    if (mirageWall) {
        sceVu0CopyVector(ppos, plw.pw->pos);
        ppos[2] = 0.0f;
        pos[0] = 0.0f;
        pos[1] = -6000.0f;
        if (worldman->GetFieldType() == 0 || worldman->GetFieldType() == 1) {
            pos[1] = -3000.0f;
        }
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        if (checkCameraType() == 1) {
            cameraGetRot2(rot, 1);
        }
        else {
            cameraGetRot(rot, checkCameraID());
        }
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        scale[0] = 1.3f;
        scale[1] = 1.0f;
        scale[2] = 1.0f;
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, rot);
        sceVu0ApplyMatrix(pos, m, pos);
        sceVu0AddVector(pos, ppos, pos);
        pos[3] = 1.0f;
        ccTransPosW2P(tmp, pos);
        ccTransPosP2W(pos, tmp);
        mirageWall->SetMatrix_PosRotXYZScale(pos, rot, scale);
        mirageWall->AnimateForward();
        SetLocalTp(mirageWall, 0.7f);
        waterUVModifi((ccObj*)mirageWall->GetSubstAdrsF("OBJ_sfzair00", false));
        mirageWall->Draw();
    }
    if (waterSurface2) {
        mat = (ccMaterial*)effccs->GetSubstAdrsF("MAT_sfzwat1_1", 0);
        mat->u = Ftoi12(u) - mat->chunk->cropU;
        obj = (ccObj*)waterSurface3->GetSubstAdrsF("OBJ_water00", false);
        SetUVOf(obj, 0.0f, v, 1);
        worldman->SetActiveLayer(1);
        GetWorldPos(waterSurface2, pos);
        ccTransPosW2P(tmp, pos);
        ccTransPosP2W(pos, tmp);
        SetWorldPos(waterSurface, pos);
        waterSurface->AnimateForward();
        waterSurface->Draw();
        SetWorldPos(waterSurface3, pos);
        waterSurface3->AnimateForward();
        waterSurface3->Draw();
        worldman->SetActiveLayer(6);
        SetWorldPos(waterSurface2, pos);
        waterSurface2->AnimateForward();
        waterUVModifi((ccObj*)waterSurface2->GetSubstAdrsF("OBJ_water00", false));
        waterSurface2->Draw();
        u += 0.005f;
        v += 0.005f;
        if (v > 1.0f) {
            u = 0.0f;
            v = 0.0f;
        }
    }
    worldman->refLayer->MakePacketDrawBuffTrans(texChunk);
    worldman->SetActiveLayer(1);
    objTexGrp->LockBlt();
    DrawObject();
    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData(ccLayer::active);
    worldman->SetActiveLayer(2);
    objTexGrp2->LockBlt();
    for (i = 0; i < KeyObjNum; i++) {
        if (fobj2[i]->type == 0 || fobj2[i]->type == 1) {
            fobj2[i]->Draw();
        }
    }
    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData(ccLayer::active);
    worldman->SetActiveLayer(4);
    floorTexGrp->LockBlt();
    DrawMesh();
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData(ccLayer::active);
    worldman->SetActiveLayer(3);
    DrawEffect();
    worldman->SetActiveLayer(5);
    if (tobj) {
        tobj->Move();
        tobj->Draw();
    }
    if (bird) {
        bird->Move();
        bird->Draw();
    }
    worldman->SetActiveLayer(3);
    if (worldman->CheckLensFlare()) {
        float dist[6] = { 0.2f, 0.3f, 0.5f, 0.55f, 0.75f, 0.8f };
        char* dmynameP[7] = { "DMY_sfp7lig_1point", "DMY_sfp7lig_2point", "DMY_sfp7lig_3point", "DMY_sfp7lig_4point",
                              "DMY_sfp7lig_5point", "DMY_sfp7lig_6point", "DMY_sfp7lig_7point" };
        char* dmynameK[7] = { "DMY_sfklig_1point", "DMY_sfklig_2point", "DMY_sfklig_3point", "DMY_sfklig_4point",
                              "DMY_sfklig_5point", "DMY_sfklig_6point", "DMY_sfklig_7point" };
        char* dmynameG[7] = { "DMY_sfglig_1point", "DMY_sfglig_2point", "DMY_sfglig_3point", "DMY_sfglig_4point",
                              "DMY_sfglig_5point", "DMY_sfglig_6point", "DMY_sfglig_7point" };
        char* dmynameH[7] = { "DMY_sfhlig_1point", "DMY_sfhlig_2point", "DMY_sfhlig_3point", "DMY_sfhlig_4point",
                              "DMY_sfhlig_5point", "DMY_sfhlig_6point", "DMY_sfhlig_7point" };
        char* dmynameA[4] = { "DMY_sfalig_1point", "DMY_sfalig_2point", "DMY_sfalig_3point", "DMY_sfalig_4point" };
        char* dmynameB[4] = { "DMY_sfblig_1point", "DMY_sfblig_2point", "DMY_sfblig_3point", "DMY_sfblig_4point" };
        char* dmynameC[4] = { "DMY_sfclig_1point", "DMY_sfclig_2point", "DMY_sfclig_3point", "DMY_sfclig_4point" };
        char* dmynameD[4] = { "DMY_sfdlig_1point", "DMY_sfdlig_2point", "DMY_sfdlig_3point", "DMY_sfdlig_4point" };
        char* dmynameI[7] = { "DMY_sfilig_1point", "DMY_sfilig_2point", "DMY_sfilig_3point", "DMY_sfilig_4point",
                              "DMY_sfilig_5point", "DMY_sfilig_6point", "DMY_sfilig_7point" };
        char* dmynameM[7] = { "DMY_sfmlig_1point", "DMY_sfmlig_2point", "DMY_sfmlig_3point", "DMY_sfmlig_4point",
                              "DMY_sfmlig_5point", "DMY_sfmlig_6point", "DMY_sfmlig_7point" };

        switch (fieldType) {
        case 0:
            lensflare->Draw(bgccs, dmynameA[bgNum], 1);
            break;
        case 1:
            lensflare->Draw(bgccs, dmynameB[bgNum], 1);
            break;
        case 2:
            lensflare->Draw(bgccs, dmynameC[bgNum], 1);
            break;
        case 3:
            lensflare->Draw(bgccs, dmynameD[bgNum], 1);
            break;
        case 5:
            lensflare->Draw(bgccs, dmynameG[bgNum], 1);
            break;
        case 6:
            lensflare->Draw(bgccs, dmynameH[bgNum], 1);
            break;
        case 7:
            lensflare->Draw(bgccs, dmynameI[bgNum], 1);
            break;
        case 8:
            lensflare->Draw(bgccs, dmynameK[bgNum], 1);
            break;
        case 9:
            lensflare->Draw(bgccs, dmynameM[bgNum], 1);
            break;
        case 10:
            lensflare->Draw(bgccs, dmynameP[bgNum], 1);
            break;
        }
    }
    switch (fieldType) {
    case 0:
        DrawSteam(1);
        break;
    }
    DrawBG();
    worldman->SetActiveLayer(0);
}

#ifdef NON_MATCHING
void WORLD::SetCenter(float x, float y)
{
    int i;
    int j;
    float addx;
    float addy;

    ofs_x = x;
    ofs_y = y;
    field->mx = x / 600.0f;
    field->my = y / 600.0f;
    // FAKEMATCH: never read. Retail forms both cell offsets as values, which needs a later access to the same
    // members; what the original derived from them is unknown.
    addx = field->mx;
    addy = field->my;
    for (i = 0; i < 40; i++) {
        for (j = 0; j < 40; j++) {
            chip[i][j]->RelocateMesh(i, j);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/world", SetCenter__5WORLDFff);
#endif

void WORLD::AddCenter(float x, float y)
{
    int skip;
    float ls[4] = { 0.0f, 0.0f, 2000.0f, 0.0f };
    float le[4] = { 0.0f, 0.0f, -100.0f, 0.0f };

    skip = 0;
    ofs_x += x;
    ofs_y += y;
    field->flagx = skip;
    field->flagy = skip;
    if (!(ofs_x <= field->maxx)) {
        ofs_x += field->minx - field->maxx;
    }
    else if (ofs_x < field->minx) {
        ofs_x += field->maxx - field->minx;
    }
    if (!(ofs_y <= field->maxy)) {
        ofs_y += field->miny - field->maxy;
    }
    else if (ofs_y < field->miny) {
        ofs_y += field->maxy - field->miny;
    }
}

// Returns the terrain height under a world position, or -500 over a blocked cell.
float WORLD::GetHeight(float xpos, float ypos)
{
    float x;
    float y;
    float xofs;
    float yofs;
    int mx;
    int my;
    float r;
    float x1;
    float y1;
    float z1;
    float x2;
    float y2;
    float z2;
    float x3;
    float y3;
    float z3;

    mx = xpos / 600.0f;
    my = ypos / 600.0f;
    if (field->check3[mx / 2][my / 2] == 1) {
        return -500.0f;
    }
    xofs = fmod(xpos, 600.0);
    yofs = fmod(ypos, 600.0);
    float v[6][4] = {
        { 0.0f, 600.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 600.0f, 600.0f, 0.0f, 1.0f },
        { 600.0f, 0.0f, 0.0f, 1.0f },
        { 600.0f, 600.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
    };
    float ls[4];
    float le[4];
    float ln[4];
    float n[4];

    v[0][2] = field->GetHeight(mx, my + 1);
    v[1][2] = field->GetHeight(mx, my);
    v[2][2] = field->GetHeight(mx + 1, my + 1);
    v[3][2] = field->GetHeight(mx + 1, my);
    v[4][2] = field->GetHeight(mx + 1, my + 1);
    v[5][2] = field->GetHeight(mx, my);
    ls[0] = xofs;
    ls[1] = yofs;
    ls[2] = 2500.0f;
    le[0] = xofs;
    le[1] = yofs;
    le[2] = -1200.0f;
    x1 = v[0][0];
    y1 = v[0][1];
    z1 = v[0][2];
    x2 = v[1][0];
    y2 = v[1][1];
    z2 = v[1][2];
    x3 = v[2][0];
    y3 = v[2][1];
    z3 = v[2][2];
    ln[0] = (y2 - y1) * (z3 - z2) - (z2 - z1) * (y3 - y2);
    ln[1] = (z2 - z1) * (x3 - x2) - (x2 - x1) * (z3 - z2);
    ln[2] = (x2 - x1) * (y3 - y2) - (y2 - y1) * (x3 - x2);
    sceVu0Normalize(n, ln);
    r = collisionLP(ls, le, v[0], v[1], v[2], n);
    if (r != -1.0f) {
        return le[2];
    }
    ls[0] = xofs;
    ls[1] = yofs;
    ls[2] = 2500.0f;
    le[0] = xofs;
    le[1] = yofs;
    le[2] = -1200.0f;
    x1 = v[3][0];
    y1 = v[3][1];
    z1 = v[3][2];
    x2 = v[4][0];
    y2 = v[4][1];
    z2 = v[4][2];
    x3 = v[5][0];
    y3 = v[5][1];
    z3 = v[5][2];
    ln[0] = (y2 - y1) * (z3 - z2) - (z2 - z1) * (y3 - y2);
    ln[1] = (z2 - z1) * (x3 - x2) - (x2 - x1) * (z3 - z2);
    ln[2] = (x2 - x1) * (y3 - y2) - (y2 - y1) * (x3 - x2);
    sceVu0Normalize(n, ln);
    r = collisionLP(ls, le, v[3], v[4], v[5], n);
    if (r != -1.0f) {
        return le[2];
    }
    return -1.0f;
}
void WORLD::SetFood()
{
    int i;
    int j;
    int k;
    ccSubstSearchResult result;
    ccCoord* coord;
    float pos[4];
    ccEntryParam param;
    int foodNum;
    int foodIndex[3];

    if (water != 0) {
        ccEntryParamClear(&param);
        sceVu0CopyVector(param.pos, fobj2[water]->wp);
        param.pos[2] = 0.0f;
        param.type = 1;
        param.id = 20;
        param.area = 1;
        param.entRoot = -1;
        param.areaNum = game->field;
        param.land = 0;
        g_entCtrl->entryObject(&param);
    }
    for (i = 0; i < KeyObjNum; i++) {
        result.num = 0;
        if (fobj2[i]->anm != 0) {
            fobj2[i]->anm->GetSubstAdrs("OBJ_xgfood0a*", &result);
        }
        else {
            fobj2[i]->clump->GetObjAdrsF("OBJ_xgfood0a*", 0, &result);
        }
        if (result.num < 4 && result.num != 0) {
            foodNum = fieldrand(result.num) + 1;
            foodIndex[0] = 0;
            foodIndex[1] = 0;
            foodIndex[2] = 0;
            while (foodNum != 0) {
                while (1) {
                    k = ccRand();
                    k %= result.num;
                    if (foodIndex[k] == 0) {
                        break;
                    }
                }
                foodIndex[k] = 1;
                coord = (ccCoord*)result.tbl[k].adrs;
                coord->UpdateLWMatrix();
                sceVu0CopyVector(pos, coord->lwMatrix[3]);
                sceVu0AddVector(pos, pos, fobj2[i]->wp);
                pos[3] = 1.0f;
                ccEntryParamClear(&param);
                sceVu0CopyVector(param.pos, pos);
                param.type = 1;
                param.id = worldman->GetFood();
                param.area = 1;
                param.entRoot = -1;
                param.areaNum = game->field;
                param.land = 0;
                g_entCtrl->entryObject(&param);
                foodNum--;
            }
        }
    }
    for (j = 0; j < 40; j++) {
        for (i = 0; i < 40; i++) {
            result.num = 0;
            if (fobj[i][j] != 0) {
                if (fobj[i][j]->anm != 0) {
                    fobj[i][j]->anm->GetSubstAdrs("OBJ_xgfood0a*", &result);
                }
                else {
                    fobj[i][j]->clump->GetObjAdrsF("OBJ_xgfood0a*", 0, &result);
                }
                if (result.num < 4 && result.num != 0) {
                    foodNum = fieldrand(result.num) + 1;
                    foodIndex[0] = 0;
                    foodIndex[1] = 0;
                    foodIndex[2] = 0;
                    while (foodNum != 0) {
                        while (1) {
                            k = ccRand();
                            k %= result.num;
                            if (foodIndex[k] == 0) {
                                break;
                            }
                        }
                        foodIndex[k] = 1;
                        coord = (ccCoord*)result.tbl[k].adrs;
                        coord->UpdateLWMatrix();
                        sceVu0CopyVector(pos, coord->lwMatrix[3]);
                        sceVu0AddVector(pos, pos, fobj[i][j]->wp);
                        pos[3] = 1.0f;
                        ccEntryParamClear(&param);
                        sceVu0CopyVector(param.pos, pos);
                        param.type = 1;
                        param.id = worldman->GetFood();
                        param.area = 1;
                        param.entRoot = -1;
                        param.areaNum = game->field;
                        param.land = 0;
                        g_entCtrl->entryObject(&param);
                        foodNum--;
                    }
                }
            }
        }
    }
}

void WORLD::SetSpecialObj()
{
    int i;
    int j;
    int k;
    int idx;
    ccSubstSearchResult result;
    ccCoord* coord;
    float pos[4];
    float in0[4];
    float in1[4];
    ccEntryParam param;

    worldman->GetDungeonMarkerPoint(in0, in1);
    ccEntryParamClear(&param);
    sceVu0CopyVector(param.pos, in0);
    param.type = 1;
    param.id = 0x15;
    param.area = 1;
    param.entRoot = -1;
    param.areaNum = game->field;
    param.land = 0;
    switch (worldman->eventAreaNumber) {
    case 0x1C:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x6D:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x71:
        break;
    default:
        g_entCtrl->entryObject(&param);
        sceVu0CopyVector(param.pos, in1);
        g_entCtrl->entryObject(&param);
        break;
    }
    for (i = 0; i < KeyObjNum; i++) {
        result.num = 0;
        if (fobj2[i]->anm) {
            fobj2[i]->anm->GetSubstAdrs("OBJ_xgsymb*", &result);
        }
        else {
            fobj2[i]->clump->GetObjAdrsF("OBJ_xgsymb*", 0, &result);
        }
        if (result.num && fieldrand(100) > 40) {
            coord = (ccCoord*)result.tbl[fieldrand(result.num)].adrs;
            coord->UpdateLWMatrix();
            sceVu0CopyVector(pos, coord->lwMatrix[3]);
            sceVu0AddVector(pos, pos, fobj2[i]->wp);
            pos[3] = 1.0f;
            ccEntryParamClear(&param);
            sceVu0CopyVector(param.pos, pos);
            param.type = 1;
            param.id = 0x12;
            param.area = 1;
            param.entRoot = -1;
            param.areaNum = game->field;
            param.land = 0;
            g_entCtrl->entryObject(&param);
        }
    }
    for (j = 0; j < 40; j++) {
        for (i = 0; i < 40; i++) {
            result.num = 0;
            if (fobj[i][j]) {
                if (fobj[i][j]->anm) {
                    fobj[i][j]->anm->GetSubstAdrs("OBJ_xgsymb*", &result);
                }
                if (result.num && fieldrand(100) > 40) {
                    coord = (ccCoord*)result.tbl[fieldrand(result.num)].adrs;
                    coord->UpdateLWMatrix();
                    sceVu0CopyVector(pos, coord->lwMatrix[3]);
                    sceVu0AddVector(pos, pos, fobj[i][j]->wp);
                    pos[3] = 1.0f;
                    ccEntryParamClear(&param);
                    sceVu0CopyVector(param.pos, pos);
                    param.type = 1;
                    param.id = 0x12;
                    param.area = 1;
                    param.entRoot = -1;
                    param.areaNum = game->field;
                    param.land = 0;
                    g_entCtrl->entryObject(&param);
                }
            }
        }
    }
    if (worldman->GetFieldType() == 7) {
        for (j = 0; j < 40; j++) {
            for (i = 0; i < 40; i++) {
                if (fobj[i][j]) {
                    result.num = 0;
                    if (fobj[i][j]->anm) {
                        fobj[i][j]->anm->GetSubstAdrs("OBJ_roc1fire", &result);
                    }
                    if (result.num) {
                        coord = (ccCoord*)result.tbl[0].adrs;
                        coord->UpdateLWMatrix();
                        sceVu0CopyVector(pos, coord->lwMatrix[3]);
                        sceVu0AddVector(firePos[fireNum], pos, fobj[i][j]->wp);
                        firePos[fireNum][3] = 1.0f;
                        fireNum++;
                    }
                    result.num = 0;
                    if (fobj[i][j]->anm) {
                        fobj[i][j]->anm->GetSubstAdrs("OBJ_roc3fire", &result);
                    }
                    if (result.num) {
                        coord = (ccCoord*)result.tbl[0].adrs;
                        coord->UpdateLWMatrix();
                        sceVu0CopyVector(pos, coord->lwMatrix[3]);
                        sceVu0AddVector(firePos[fireNum], pos, fobj[i][j]->wp);
                        firePos[fireNum][3] = 1.0f;
                        fireNum++;
                    }
                }
            }
        }
    }
}

void WORLD::SetMagicCircle()
{
    int i;
    int j;
    int k;
    int l;
    int m;
    int w;
    int h;
    int cnt;
    ccEntryParam param;
    int cNum;
    int circle[16];
    int circleNum;
    float pos[16][4];
    float dist;

    cNum = 0;
    circleNum = 12;
    for (i = 0; i < 16; i++) {
        circle[i] = 0;
    }
    switch (worldman->wordparam->circleOfs) {
    case 0:
        circleNum = 4;
        break;
    case 1:
        circleNum = 8;
        break;
    case 2:
        circleNum = 12;
        break;
    case 3:
        return;
    }
    for (i = 0; i < circleNum; i++) {
        do {
            k = fieldrand(16);
        } while (circle[k] == 1);
        circle[k] = 1;
    }
    if (game->field != 0) {
        for (i = 0; i < 16; i++) {
            circle[i] = 1;
        }
    }
    for (j = 0; j < 40; j += 10) {
        for (i = 0; i < 40; i += 10) {
            do {
                cnt = 0;
                w = fieldrand(10);
                h = fieldrand(10);
                if (field->check[i + w][j + h] == 0) {
                    ccEntryParamClear(&param);
                    field->CalcWorldMeshPosition(param.pos, i + w, j + h);
                    param.pos[2] = GetHeight(param.pos[0], param.pos[1]);
                    dist = ccGetDist(worldman->fieldStartPos, param.pos);
                    for (m = 0; m < cNum; m++) {
                        if (ccGetDist(pos[m], param.pos) < 6000.0f) {
                            dist = 4000.0f;
                        }
                    }
                    if (dist > 3500.0f) {
                        sceVu0CopyVector(pos[cNum], param.pos);
                        if (worldman->eventAreaNumber != 14) {
                            if (circle[cNum]) {
                                param.type = 1;
                                param.id = 15;
                                param.area = 1;
                                param.entRoot = -1;
                                param.areaNum = game->field;
                                param.x = param.pos[0] / 600.0f;
                                param.y = param.pos[1] / 600.0f;
                                g_entCtrl->entryObject(&param);
                            }
                            else {
                                param.type = 0;
                                param.id = -1;
                                param.area = 1;
                                param.entRoot = -1;
                                param.areaNum = game->field;
                                g_entCtrl->entryObject(&param);
                            }
                        }
                        cNum++;
                        if (cNum == 16) {
                            return;
                        }
                        break;
                    }
                }
                else {
                    cnt++;
                }
            } while (cnt != 100);
        }
    }
}

void WORLD::SetCover()
{
    int i;
    int j;
    FCOVER* fc;
    float xpos;
    float ypos;
    int x;
    int y;
    int t;
    float z;

    for (i = 0; i < 40; i++) {
        for (j = 0; j < 40; j++) {
            if (field->check2[i][j] != 1 && field->check3[i][j] == 0) {
                t = fieldrand(4);
                xpos = 1200.0f * i;
                ypos = 1200.0f * j;
                switch (t) {
                case 0:
                    y = 0;
                    x = 0;
                    xpos -= 300.0f;
                    ypos -= 300.0f;
                    break;
                case 1:
                    x = 1;
                    y = 0;
                    xpos += 300.0f;
                    ypos -= 300.0f;
                    break;
                case 2:
                    x = 0;
                    y = 1;
                    xpos -= 300.0f;
                    ypos += 300.0f;
                    break;
                case 3:
                    x = 1;
                    y = 1;
                    xpos += 300.0f;
                    ypos += 300.0f;
                    break;
                }
                z = GetHeight(xpos, ypos);
                fc = new FCOVER;
                fc->SetPosition(i, j, t, field, ccs, SmallMeshName[fieldType].p[fieldrand(SmallMeshName[fieldType].num)], z);
                fcover[i][j] = fc;
                field->SetSmallMESH(i * 2 + 1 + x, j * 2 + 1 + y, fcover[i][j]->model);
            }
        }
    }
}

void WORLD::SetDungeonEnter(int index, FOBJECT_TABLE* tbl)
{
    FOBJECT2* fp;
    int i;
    int x;
    int y;
    float dpos[4];
    float dist;
    ccDummyPosRotChunk* dmy;

    for (i = 0; i < 1; i++) {
        for (;;) {
            x = fieldrand(40 - tbl->p->w);
            y = fieldrand(40 - tbl->p->h);
            if (field->CheckMount(x, y, x + tbl->p->w, y + tbl->p->h)) {
                continue;
            }
            if (field->CheckArea(x, y, x + tbl->p->w, y + tbl->p->h)) {
                continue;
            }
            if (game->field) {
                dpos[0] = 1200.0f * x + 1200.0f * tbl->p->w / 2.0f;
                dpos[1] = 1200.0f * y + 1200.0f * tbl->p->h / 2.0f;
                dpos[2] = 0.0f;
                dpos[3] = 0.0f;
                dist = ccGetDist(worldman->fieldStartPos, dpos);
                if (worldman->eventAreaNumber != 14) {
                    if (dist < 8000.0f) {
                        continue;
                    }
                }
                else if (!(dist < 8000.0f)) {
                    continue;
                }
            }
            break;
        }
        if (tbl->p->flat & 2) {
            field->Flat(x, y, tbl->p->w * 3, tbl->p->h * 3);
            field->Hide(x, y, tbl->p->w, tbl->p->h);
        }
        fp = new FOBJECT2;
        fp->type = 0;
        fp->SetPosition2(x, y, tbl->p->w, tbl->p->h, field, ccs, tbl->p->clumpname, tbl->p->anmname);
        fp->wp[2] = 0.0f;
        dx[index] = fp->mx;
        dy[index] = fp->my;
        worldman->dungeonPos[i][0] = fp->wp[0];
        worldman->dungeonPos[i][1] = fp->wp[1];
        worldman->dungeonPos[i][2] = 0.0f;
        float in0[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        float in1[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

        dmy = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF("DMY_inpoint0", 0);
        sceVu0AddVector(in0, in0, dmy->pos);
        sceVu0AddVector(in0, in0, fp->wp);
        dmy = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF("DMY_inpoint1", 0);
        sceVu0AddVector(in1, in1, dmy->pos);
        sceVu0AddVector(in1, in1, fp->wp);
        worldman->SetDungeonMarkerPoint(in0, in1);
        fp->HitEnable();
        fobj2[KeyObjNum] = fp;
        KeyObjNum++;
    }
}

void WORLD::SetKeyObject(FOBJECT_TABLE* tbl, int loop)
{
    FOBJECT2* fp;
    int i;
    int x;
    int y;
    int cnt;
    int idx;
    FOBJECT_INFO_TABLE* ptr;

    cnt = 0;
    for (i = 0; i < loop; i++) {
        ptr = tbl->p;
        idx = fieldrand(tbl->num);
        ptr += idx;
        while (1) {
            x = fieldrand(40 - ptr->w);
            y = fieldrand(40 - ptr->h);
            if ((ptr->flat & 2) || (ptr->flat & 4)) {
                if (!field->CheckMount(x, y, x + ptr->w, y + ptr->h) && !field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                    break;
                }
            }
            else if (ptr->flat & 8) {
                if (!field->CheckMount(x, y, x + ptr->w, y + ptr->h) && !field->CheckAreaHeight(x, y, ptr->w, ptr->h)
                    && !field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                    break;
                }
            }
            else if (!field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                break;
            }
            cnt++;
            if (cnt == 300) {
                return;
            }
        }
        if (ptr->flat & 2) {
            field->Flat(x, y, ptr->w * 3, ptr->h * 3);
            field->Hide(x, y, ptr->w, ptr->h);
        }
        fp = new FOBJECT2;
        fp->type = 1;
        fp->idx = idx;
        fp->SetPosition2(x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname);
        fp->wp[2] = GetHeight(fp->wp[0], fp->wp[1]);
        if (ptr->flat & 2) {
            fp->wp[2] = 0.0f;
        }
        fobj2[KeyObjNum] = fp;
        KeyObjNum++;
    }
}

void WORLD::SetSubObject(FOBJECT_TABLE* tbl, int loop)
{
    FOBJECT2* fp;
    int i;
    int x;
    int y;
    int cnt;
    int idx;
    FOBJECT_INFO_TABLE* ptr;

    cnt = 0;
    for (i = 0; i < loop; i++) {
        ptr = tbl->p;
        idx = fieldrand(tbl->num);
        ptr += idx;
        while (1) {
            x = fieldrand(40 - ptr->w);
            y = fieldrand(40 - ptr->h);
            if ((ptr->flat & 2) || (ptr->flat & 4)) {
                if (!field->CheckMount(x, y, x + ptr->w, y + ptr->h) && !field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                    break;
                }
            }
            else if (ptr->flat & 8) {
                if (!field->CheckMount(x, y, x + ptr->w, y + ptr->h) && !field->CheckAreaHeight(x, y, ptr->w, ptr->h)
                    && !field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                    break;
                }
            }
            else if (!field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                break;
            }
            cnt++;
            if (cnt == 300) {
                return;
            }
        }
        if ((ptr->flat & 2) || (ptr->flat & 4)) {
            field->Hide(x, y, ptr->w, ptr->h);
            field->Flat(x, y, ptr->w * 3, ptr->h * 3);
        }
        fp = new FOBJECT2;
        fp->type = 2;
        fp->idx = idx;
        fp->SetPosition2(x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname);
        fp->wp[2] = GetHeight(fp->wp[0], fp->wp[1]);
        if ((ptr->flat & 2) || (ptr->flat & 4)) {
            fp->wp[2] = 0.0f;
        }
        fobj2[KeyObjNum] = fp;
        KeyObjNum++;
    }
}

// Inferred helper; places a coordinate frame at a translation.
inline void ccSetCoordTrans(ccCoord* coord, float* pos)
{
    sceVu0UnitMatrix(coord->matrix);
    sceVu0TransMatrix(coord->matrix, coord->matrix, pos);
    coord->matCalcSW = 1;
}

void WORLD::SetLake(FOBJECT_TABLE* tbl)
{
    FOBJECT2* fp;
    int i;
    int j;
    int x;
    int y;
    int cnt;
    int idx;
    FOBJECT_INFO_TABLE* ptr;

    ptr = tbl->p;
    idx = fieldrand(tbl->num);
    ptr += idx;
    do {
        x = fieldrand(37);
        y = fieldrand(37);
    } while (field->CheckMount(x, y, x + 3, y + 3) || field->CheckArea(x, y, x + 3, y + 3));
    field->Hide(x + 1, y + 1, 1, 1);
    field->Flat(x, y, 9, 9);
    for (j = y; j < y + 3; j++) {
        for (i = x; i < x + 3; i++) {
            field->check[i][j] = 1;
        }
    }
    fp = new FOBJECT2;
    fp->type = 7;
    fp->idx = idx;
    fp->SetPosition2(x + 1, y + 1, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname);
    fp->wp[2] = GetHeight(fp->wp[0], fp->wp[1]);
    fp->wp[2] = 0.0f;
    fobj2[KeyObjNum] = fp;
    water = KeyObjNum;
    waterSurface = new ccAnm;
    waterSurface->SetAnm((ccAnmChunk*)effccs->GetChunkAdrsF("ANM_sfwat1_1a", 0), 0);
    ccSetCoordTrans(waterSurface, fp->wp);
    waterSurface2 = new ccAnm;
    waterSurface2->SetAnm((ccAnmChunk*)effccs->GetChunkAdrsF("ANM_sfwat1_1a", 0), 0);
    ccSetCoordTrans(waterSurface2, fp->wp);
    waterSurface3 = new ccAnm;
    waterSurface3->SetAnm((ccAnmChunk*)effccs->GetChunkAdrsF("ANM_sfwat1_1a", 0), 0);
    ccSetCoordTrans(waterSurface3, fp->wp);
    waterSurface->SetFogSw(0);
    waterSurface2->SetFogSw(0);
    waterSurface3->SetFogSw(0);
    KeyObjNum++;
}

void WORLD::SetBaseObject(FOBJECT_TABLE* tbl, int loop)
{
    FOBJECT* fp;
    int i;
    int x;
    int y;
    int cnt;
    int idx;
    FOBJECT_INFO_TABLE* ptr;

    cnt = 0;
    for (i = 0; i < loop; i++) {
        ptr = tbl->p;
        idx = fieldrand(tbl->num);
        ptr += idx;
        while (1) {
            x = fieldrand(40 - ptr->w);
            y = fieldrand(40 - ptr->h);
            if ((ptr->flat & 2) || (ptr->flat & 4)) {
                if (!field->CheckMount(x, y, x + ptr->w, y + ptr->h) && !field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                    break;
                }
            }
            else if (ptr->flat & 8) {
                if (!field->CheckMount(x, y, x + ptr->w, y + ptr->h) && !field->CheckAreaHeight(x, y, ptr->w, ptr->h)
                    && !field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                    break;
                }
            }
            else if (!field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                break;
            }
            cnt++;
            if (cnt == 300) {
                return;
            }
        }
        if (ptr->flat & 2) {
            field->Flat(x, y, ptr->w * 3, ptr->h * 3);
            field->Hide(x, y, ptr->w, ptr->h);
        }
        fp = new FOBJECT;
        fp->type = 3;
        fp->idx = idx;
        fp->SetPosition2(x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname);
        fp->wp[2] = GetHeight(fp->wp[0], fp->wp[1]);
        if (ptr->flat & 2) {
            fp->wp[2] = 0.0f;
        }
        fobj[x][y] = fp;
    }
}

void WORLD::SetTreeObject(FOBJECT_TABLE* tbl, int loop)
{
    FOBJECT* fp;
    int i;
    int x;
    int y;
    int cnt;
    int idx;
    FOBJECT_INFO_TABLE* ptr;

    cnt = 0;
    for (i = 0; i < loop; i++) {
        ptr = tbl->p;
        idx = fieldrand(tbl->num);
        ptr += idx;
        while (1) {
            x = fieldrand(40 - ptr->w);
            y = fieldrand(40 - ptr->h);
            if ((ptr->flat & 2) || (ptr->flat & 4)) {
                if (!field->CheckMount(x, y, x + ptr->w, y + ptr->h) && !field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                    break;
                }
            }
            else if (ptr->flat & 8) {
                if (!field->CheckMount(x, y, x + ptr->w, y + ptr->h) && !field->CheckAreaHeight(x, y, ptr->w, ptr->h)
                    && !field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                    break;
                }
            }
            else if (!field->CheckArea(x, y, x + ptr->w, y + ptr->h)) {
                break;
            }
            cnt++;
            if (cnt == 300) {
                return;
            }
        }
        if (ptr->flat & 2) {
            field->Flat(x, y, ptr->w * 3, ptr->h * 3);
            field->Hide(x, y, ptr->w, ptr->h);
        }
        fp = new FOBJECT;
        fp->type = 4;
        fp->idx = idx;
        fp->SetPosition2(x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname);
        fp->wp[2] = GetHeight(fp->wp[0], fp->wp[1]);
        if (ptr->flat & 2) {
            fp->wp[2] = 0.0f;
        }
        fobj[x][y] = fp;
    }
}

void WORLD::SetTreeObject_B(FOBJECT_TABLE* tbl, int loop)
{
    FOBJECT* fp;
    int i;
    int j;
    int x;
    int y;
    int cnt;
    int len;
    FOBJECT_INFO_TABLE* ptr;

    cnt = 0;
    for (i = 0; i < loop; i++) {
        len = fieldrand(3) + 3;
        while (1) {
            x = fieldrand(40 - len);
            y = fieldrand(39);
            if (!field->CheckMount(x, y, x + len, y + 1) && !field->CheckArea(x, y, x + len, y + 1)) {
                break;
            }
            cnt++;
            if (cnt == 300) {
                return;
            }
        }
        field->Flat(x, y, len * 3, 3);
        field->Hide(x, y, len, 1);
        fp = new FOBJECT;
        fp->type = 4;
        fp->idx = fieldrand(2);
        ptr = tbl->p;
        ptr += fp->idx;
        fp->SetPosition2(x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname);
        fp->wp[2] = 0.0f;
        fobj[x][y] = fp;
        for (j = 0; j < len - 2; j++) {
            fp = new FOBJECT;
            fp->type = 4;
            fp->idx = fieldrand(2) + 2;
            ptr = tbl->p;
            ptr += fp->idx;
            fp->SetPosition2(x + j + 1, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname);
            fp->wp[2] = 0.0f;
            fobj[x + j + 1][y] = fp;
        }
        fp = new FOBJECT;
        fp->type = 4;
        fp->idx = 4;
        ptr = tbl->p;
        ptr += fp->idx;
        fp->SetPosition2(x + len - 1, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname);
        fp->wp[2] = 0.0f;
        fobj[x + len - 1][y] = fp;
    }
}

void WORLD::SetHackFlag(int f)
{
    isHacked = f;
}


void ccSeOn3D(int code, float* pos);
int effSmoke(float* pos, float* speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out);

void WORLD::DrawSteam(int flag)
{
    int i;
    int size;
    int cnt;
    sceVu0FVECTOR pos2;
    int x;
    int y;
    static int life = 0;
    static int sleep = 0;
    static int num;
    static float step = 0.5f;
    static sceVu0FVECTOR pos;

    if (!flag) {
        sleep = 0;
        step = 0.5f;
        num = 0;
        return;
    }
    if (!sleep) {
        if (!num) {
            x = fieldrand(2000) - 1000;
            y = fieldrand(2000) - 1000;
            pos[0] = x;
            pos[1] = y;
            ccTransPosP2W(pos, pos);
            pos[2] = GetHeight(pos[0], pos[1]) + 20.0f;
            pos[3] = 1.0f;
            ccSeOn3D(0x2B, pos);
        }
        sleep = fieldrand(4) + 3;
        cnt = fieldrand(5) + 2;
        for (i = 0; i < cnt; i++) {
            pos2[0] = fieldrand(50);
            pos2[0] /= 100.0f;
            pos2[1] = fieldrand(50);
            pos2[1] /= 100.0f;
            pos2[2] = fieldrand(10) + 10;
            pos2[3] = 1.0f;
            size = fieldrand(5) + 3;
            life = fieldrand(3) + 1;
            life *= 10;
            effSmoke(pos, pos2, size, life, 0x6D, 0x200, 0x20);
        }
        num++;
        if (num == 8) {
            sleep = fieldrand(6) + 4;
            sleep *= 30;
            num = 0;
        }
    }
    sleep--;
}

void WORLD::ShowMap()
{
    mapFlag = 1;
}
