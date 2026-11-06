// 3-D basics (system/libcc3d.cpp): coordinates, clumps, lights and the draw
// environment. Generated from the game's DWARF info by tools/dwarf_class.py.
#ifndef LIBCC3D_H
#define LIBCC3D_H

#include "libvu0.h"
#include "libgraph.h"

class _sceDmaTag;
class ccBoneData;
class ccChunkIndex;
class ccDummyPosChunk;
class ccClumpChunk;
#ifdef CCCLUMP_CHANGE_CLUT
class ccClutChunk;
class ccMaterialChunk;
#endif
class ccShadowModel;
class ccSubstSearchResult;
class ccModelChunk;
class ccModelHit;
class ccBbox;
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

    ccCoord();
    void SetMatrix_PosRotZYX(float* pos, float* rot);
#ifdef CCCOORD_ROT_XYZ
    // Only for the files that call it (they define CCCOORD_ROT_XYZ before their
    // includes): one more declaration here shifts the stale float-order bytes
    // of knob-tuned files that include this header (enemyB's moveEB).
    void SetMatrix_PosRotXYZ(float* pos, float* rot);
#endif
    void SetMatrix_PosRotZYXScale(float* pos, float* rot, float* scale);
    void _SetLWMatrix();
    // Bring the world matrix up to date. Inline: the game copies the local
    // matrix for a root coord and calls _SetLWMatrix otherwise. The name is
    // ours.
    void UpdateLWMatrix()
    {
        if (parent == 0) {
            sceVu0CopyMatrix(lwMatrix, matrix);
            matCalcSW = 0;
        } else {
            _SetLWMatrix();
        }
    }
};
typedef char check_size_ccCoord[sizeof(ccCoord) == 0x90 ? 1 : -1];

class ccClump : public ccCoord {  // size 0xa0
public:
    /* 0x90 */ ccChunkIndex *index;
    /* 0x94 */ ccCoord **objTbl;
    /* 0x98 */ unsigned short objNum;
    /* 0x9A bit 0 */ unsigned short dupObj : 1;

    ccClump(ccClumpChunk* chunk);  // inline; see source/gmgate.cpp
    ~ccClump();
    void Init(ccClumpChunk* chunk);
    void SetFogSw(int sw);
    void Draw();
    ccCoord* GetObjAdrsF(const char* name, int f, ccSubstSearchResult* result);
#ifdef CCCLUMP_CHANGE_CLUT
    // Only for the files that call them (they define CCCLUMP_CHANGE_CLUT before
    // their includes): more declarations here can shift the stale float-order
    // bytes of knob-tuned files that include this header.
    void Duplicate(unsigned int dup);
    void ChangeClut(ccClutChunk* clut, ccMaterialChunk* mater);
#endif
    void SetTransparency(float t);
    void SetHitMatrix(ccCoord* coord);
    void HitEnable();
    void HitDisable();
};
typedef char check_size_ccClump[sizeof(ccClump) == 0xa0 ? 1 : -1];

class ccLightGrp {  // size 0x8
public:
    /* 0x00 */ ccLight *begin;
    /* 0x04 */ ccLight *end;

    void AddGrp(ccLight* light);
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
    static ccDrawEnv* active;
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

    ccLight(short typ, signed char pri);
    virtual ~ccLight();
    virtual int CheckRange(ccLightSetInfo*, float*) { return 0; }
    /* 0xA4 */ // vtable pointer
};
typedef char check_size_ccLight[sizeof(ccLight) == 0xb0 ? 1 : -1];

class ccDistantLight : public ccLight {  // size 0xe0
public:
    /* 0xB0 */ float intensity;
    /* 0xC0 */ sceVu0FVECTOR color;
    /* 0xD0 */ sceVu0FVECTOR dirc;

    void GetDirc(float* d);
    float* GetColor() { return color; }  // inline: field's CalcVertexColor takes the color first
};
typedef char check_size_ccDistantLight[sizeof(ccDistantLight) == 0xe0 ? 1 : -1];

class ccOmniLight : public ccLight {  // size 0xd0
public:
    /* 0xB0 */ sceVu0FVECTOR color;
    /* 0xC0 */ float intensity;
    /* 0xC4 */ float farDownStart;
    /* 0xC8 */ float farDownEnd;
    /* 0xCC */ float farDownEnd2;

    // Inline: the game's code calls the base constructor and Init. The
    // arguments are the game's.
    ccOmniLight() : ccLight(4, 1) { Init(chunk); }
    void Init(ccLightChunk* c);
    int CheckRange(ccLightSetInfo* info, float* pos);
};
typedef char check_size_ccOmniLight[sizeof(ccOmniLight) == 0xd0 ? 1 : -1];

extern float lightVector[4];  // system/libcc3d.cpp
class ccBbox {  // size 0x30
public:
    /* 0x00 */ sceVu0FVECTOR vertex[2];
    /* 0x20 */ sceVu0FVECTOR center;
};
typedef char check_size_ccBbox[sizeof(ccBbox) == 0x30 ? 1 : -1];

class ccModelDmaVertex {  // size 0x6
public:
    /* 0x00 */ signed short x;
    /* 0x02 */ signed short y;
    /* 0x04 */ signed short z;
};
typedef char check_size_ccModelDmaVertex[sizeof(ccModelDmaVertex) == 0x6 ? 1 : -1];

class ccModelDmaColor {  // size 0x4
public:
    /* 0x00 */ unsigned char r;
    /* 0x01 */ unsigned char g;
    /* 0x02 */ unsigned char b;
    /* 0x03 */ unsigned char a;
};
typedef char check_size_ccModelDmaColor[sizeof(ccModelDmaColor) == 0x4 ? 1 : -1];

class ccModelDmaST {  // size 0x4
public:
    /* 0x00 */ unsigned short s;
    /* 0x02 */ unsigned short t;
};
typedef char check_size_ccModelDmaST[sizeof(ccModelDmaST) == 0x4 ? 1 : -1];

class ccMmat {  // size 0x40
public:
    /* 0x00 */ ccMaterial *material;
    /* 0x04 */ unsigned int vertexNum;
    /* 0x08 */ unsigned short dupFlag;
    /* 0x0A */ unsigned short dmaTagSize;
    /* 0x0C */ _sceDmaTag *dmaTagData;
    /* 0x10 */ ccModelDmaVertex *vertexData;
    /* 0x14 */ ccModelDmaNormal *normalData;
    /* 0x18 */ ccModelDmaColor *colorData;
    /* 0x1C */ ccModelDmaST *stData;
    /* 0x20 */ unsigned int boneNum;
    /* 0x24 */ ccBoneData *offsetTbl;
    /* 0x28 */ unsigned int offsetNum;
    /* 0x2C */ ccBoneData **bone2Id;
    /* 0x30 */ void *csBoneData;
    /* 0x34 */ unsigned int csBoneSize;
} __attribute__((aligned(16)));  // the dump's size (0x40) is the members (0x38) rounded to 16
typedef char check_size_ccMmat[sizeof(ccMmat) == 0x40 ? 1 : -1];

class ccModel {  // size 0x40
public:
    /* 0x00 */ ccChunkIndex *index;
    /* 0x04 */ ccBbox *bbox;
    /* 0x08 */ ccMmat *mmat;
    /* 0x0C */ float vertexScale;
    /* 0x10 */ ccCoord **objTbl;
    /* 0x14 */ unsigned int objNum;
    /* 0x18 */ unsigned char flag;
    /* 0x19 */ unsigned char boneFlag;
    /* 0x1C */ float zoffs;
    /* 0x20 */ unsigned short type;
    /* 0x22 */ unsigned short mmatNum;
    /* 0x24 */ unsigned short dupFlag;
    /* 0x28 */ sceGsAlpha alpha;
    /* 0x30 */ unsigned int test;
    /* 0x34 */ signed short useMatNum;
    /* 0x38 */ ccMaterial **useMatTbl;
    /* 0x3C */ ccModelHit *hit;

    ccModel(ccModelChunk* chunk);  // inline: system/libcc3d_clump.h
    ~ccModel();
    void SetHitMatrix(float m[4][4]);  // inline: system/libcc3d_clump.h
    void Init(ccModelChunk* chunk, ccCoord** boneObjTbl, unsigned int boneObjNum);
    void Draw(ccDrawModelParam* param);
    void Duplicate(unsigned int dup);
};
typedef char check_size_ccModel[sizeof(ccModel) == 0x40 ? 1 : -1];

class ccObj : public ccCoord {  // size 0xb0
public:
    /* 0x90 */ ccChunkIndex *index;
    /* 0x94 */ ccModel *model;
    /* 0x98 */ ccModifier *modifier;
    /* 0x9C */ ccShadowModel *shadow;
    /* 0xA0 bit 0 */ unsigned short dupModel : 1;
    /* 0xA0 bit 1 */ unsigned short dupShadow : 1;
    /* 0xA0 bit 2 */ unsigned short shadowSW : 1;
    /* 0xA0 bit 3 */ unsigned short fogSW : 1;
    /* 0xA0 bit 4 */ unsigned short aa1SW : 1;
    /* 0xA0 bit 5 */ unsigned short transTex : 1;
    /* 0xA1 */ unsigned char partFlag;
    /* 0xA2 */ unsigned char dispSW;

    int CheckBoundingBox();
};
typedef char check_size_ccObj[sizeof(ccObj) == 0xb0 ? 1 : -1];

extern ccDrawEnv* cc3d;  // system/syslayer.cpp

#endif
