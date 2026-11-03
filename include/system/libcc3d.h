// 3-D basics (system/libcc3d.cpp): coordinates, clumps, lights and the draw
// environment. Generated from the game's DWARF info by tools/dwarf_class.py.
#ifndef LIBCC3D_H
#define LIBCC3D_H

#include "libvu0.h"
#include "libgraph.h"

class _sceDmaTag;
class ccBoneData;
class ccChunkIndex;
class ccCoord;
class ccDrawEnv;
class ccLayer;
class ccLight;
class ccLightChunk;
class ccLightGrp;
class ccMaterial;
class ccMmat;
class ccModel;
class ccModelDmaColor;
class ccModelDmaNormal;
class ccModelDmaST;
class ccModelDmaVertex;
class ccModifier;
class ccShadowPacket;
class ccTexChunk;
class ccView;

class ccCoord {  // size 0x90
public:
    /* 0x00 */ sceVu0FVECTOR lwMatrix[4];
    /* 0x40 */ sceVu0FVECTOR matrix[4];
    /* 0x80 */ ccCoord *parent;
    /* 0x84 */ float worldtp;
    /* 0x88 */ float localtp;
    /* 0x8C */ unsigned char flag;
    /* 0x8D */ unsigned char matCalcSW;
    /* 0x8E */ unsigned short ccstag;
};
typedef char check_size_ccCoord[sizeof(ccCoord) == 0x90 ? 1 : -1];

class ccClump : public ccCoord {  // size 0xa0
public:
    /* 0x90 */ ccChunkIndex *index;
    /* 0x94 */ ccCoord **objTbl;
    /* 0x98 */ unsigned short objNum;
    /* 0x9A bit 0 */ unsigned short dupObj : 1;

    ~ccClump();
};
typedef char check_size_ccClump[sizeof(ccClump) == 0xa0 ? 1 : -1];

class ccLightGrp {  // size 0x8
public:
    /* 0x00 */ ccLight *begin;
    /* 0x04 */ ccLight *end;

    void DelGrp(ccLight* light);
};
typedef char check_size_ccLightGrp[sizeof(ccLightGrp) == 0x8 ? 1 : -1];

class ccDrawModelParam {  // size 0x1a0
public:
    /* 0x00 */ sceVu0FVECTOR local_screen[4];
    /* 0x40 */ sceVu0FVECTOR m0[4];
    /* 0x80 */ sceVu0FVECTOR center;
    /* 0x90 */ float (*local_world)[4][4];
    /* 0xA0 */ sceVu0FVECTOR lightNormal[4];
    /* 0xE0 */ sceVu0FVECTOR lightColor[4];
    /* 0x120 */ float transparency;
    /* 0x124 */ float t;
    /* 0x128 */ unsigned long prim;
    /* 0x130 */ unsigned long prim2;
    /* 0x138 */ unsigned long alpha;
    /* 0x140 */ unsigned long test;
    /* 0x148 */ unsigned long tex1;
    /* 0x150 */ int microCode;
    /* 0x154 */ ccDrawEnv *env;
    /* 0x158 */ ccView *view;
    /* 0x15C */ ccLayer *layer;
    /* 0x160 */ ccModifier *modifier;
    /* 0x164 */ ccModel *model;
    /* 0x168 */ unsigned short flag;
    /* 0x16A */ unsigned short type;
    /* 0x16C */ float vertexScale;
    /* 0x170 */ ccMmat *mmat;
    /* 0x174 */ unsigned short mmatNum;
    /* 0x176 */ unsigned short rwflag;
    /* 0x178 */ unsigned short dmaTagSize;
    /* 0x17C */ _sceDmaTag *dmaTagData;
    /* 0x180 */ unsigned int vertexNum;
    /* 0x184 */ ccModelDmaVertex *vertexData;
    /* 0x188 */ ccModelDmaNormal *normalData;
    /* 0x18C */ ccModelDmaColor *colorData;
    /* 0x190 */ ccModelDmaST *stData;
    /* 0x194 */ ccMaterial *material;
    /* 0x198 */ ccTexChunk *texChunk;
    /* 0x19C */ ccBoneData *bone2Buff;
};
typedef char check_size_ccDrawModelParam[sizeof(ccDrawModelParam) == 0x1a0 ? 1 : -1];

class ccDrawEnv {  // size 0xe0
public:
    /* 0x00 */ sceVu0FVECTOR lightColor[4];
    /* 0x40 */ sceVu0FVECTOR lightNormal[4];
    /* 0x80 */ ccLightGrp lightGrp;
    /* 0x88 */ ccLightGrp *localLightGrp;
    /* 0x8C */ ccShadowPacket *shadowPacket;
    /* 0x90 */ sceVu0FVECTOR shadowVector;
    /* 0xA0 */ float shadowLength;
    /* 0xA4 */ unsigned char shadowAlpha;
    /* 0xA8 */ sceGsTex1 tex1;
    /* 0xB0 */ float blendRate;
    /* 0xB4 */ unsigned int blendColor;
    /* 0xB8 */ float fogNear;
    /* 0xBC */ float fogFar;
    /* 0xC0 */ float nearRate;
    /* 0xC4 */ float farRate;
    /* 0xC8 */ float fMin;
    /* 0xCC */ float fMax;
    /* 0xD0 */ float fogA;
    /* 0xD4 */ float fogB;
    /* 0xD8 */ unsigned int fogColor;

    ccDrawEnv();
    void Reset();
    void SetMipmap(int k, int l);
    void SetMipmapMode(int mmag, int mmin);
    void SetLightNormal(float* n1, float* n2, float* n3);
    void SetLightColor(float* c1, float* c2, float* c3, float* ambient);
    void SetAmbient(float* ambient);
    void SetAmbient(unsigned int amb);
    unsigned int GetAmbient();
    void GetAmbient(float* amb);
    void SetFogBlend(float rate, unsigned int color);
    void ResetFogBlend();
    void SetFog(float fogNear, float fogFar, float fogMin, float fogMax, unsigned int color);
    void SetFog(float fogNear, float fogFar, unsigned int color);
    void SetLightMatrix(float (*lightNormal)[4], float (*lightColor)[4], float* checkPos);
};
typedef char check_size_ccDrawEnv[sizeof(ccDrawEnv) == 0xe0 ? 1 : -1];

class ccLightSetInfo {  // size 0x30
public:
    /* 0x00 */ sceVu0FVECTOR color;
    /* 0x10 */ sceVu0FVECTOR normal;
    /* 0x20 */ float intensity;
};
typedef char check_size_ccLightSetInfo[sizeof(ccLightSetInfo) == 0x30 ? 1 : -1];

class ccLight : public ccCoord {  // size 0xb0
public:
    /* 0x90 */ ccLightChunk *chunk;
    /* 0x94 */ signed short type;
    /* 0x96 */ signed char priority;
    /* 0x98 */ ccLight *next;
    /* 0x9C */ ccLight *before;
    /* 0xA0 */ ccLightGrp *grpRoot;

    virtual ~ccLight();
    virtual int CheckRange(ccLightSetInfo*, float*) { return 0; }
    /* 0xA4 */ // vtable pointer
};
typedef char check_size_ccLight[sizeof(ccLight) == 0xb0 ? 1 : -1];

extern float lightVector[4];  // system/libcc3d.cpp
extern ccDrawEnv* cc3d;  // system/syslayer.cpp

#endif
