#line 2 "D:\\usr\\RpgUS\\prog\\system\\libcc3d.h"
#ifndef LIBCC3D_H
#define LIBCC3D_H

#include "system/renderstate.h"

#ifdef LIBCC3D_IMPL
class ccClutChunk;
class ccMaterialChunk;
#endif
class ccMaterialChunk;
#include "libvu0.h"
#include "libgraph.h"

class ccVertexMinMum;

class _sceDmaTag;
class ccBoneData;
class ccChunkIndex;
class ccDummyPosChunk;
class ccClumpChunk;
class ccClutChunk;
class ccMaterialChunk;
class ccShadowModel;
class ccSubstSearchResult;
class ccModelChunk;
class ccObjChunk;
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
class ccStream;

class ccCoord {
public:
    /* 0x00 */ sceVu0FVECTOR lwMatrix[4];
    /* 0x40 */ sceVu0FVECTOR matrix[4];
    /* 0x80 */ ccCoord* parent;
    /* 0x84 */ float worldtp;
    /* 0x88 */ float localtp;
    /* 0x8C */ unsigned char flag;
    /* 0x8D */ unsigned char matCalcSW;
    /* 0x8E */ unsigned short ccstag;

    ccCoord();
#ifdef BOSSEFF_IMPL
    void SetMatrix_Pos(float* pos);
#endif
    void SetMatrix_PosRotZYX(float* pos, float* rot);
    void SetMatrix_PosRotXYZ(float* pos, float* rot);
    void SetMatrix_PosRotZYXScale(float* pos, float* rot, float* scale);
    void SetMatrix_PosRotXYZScale(float* pos, float* rot, float* scale);
    void SetMatrix_RotZYX(float* rot);
    void _SetLWMatrix();
    float _GetTransparency();
#ifdef LIBCC3D_IMPL
    ccCoord(ccCoord& orig);
#endif
#if defined(LIBCC3D_IMPL) || defined(LIBCCS_IMPL) || defined(BOSSEFF_IMPL)
    void SetTransparency(float t);
#endif

    void UpdateLWMatrix()
    {
        if (parent == 0) {
            sceVu0CopyMatrix(lwMatrix, matrix);
            matCalcSW = 0;
        }
        else {
            _SetLWMatrix();
        }
    }
    void SetLocalTp(float tp)
    {
        localtp = tp;
    }
    void GetWorldPos(float* p)
    {
        UpdateLWMatrix();
        sceVu0CopyVector(p, lwMatrix[3]);
    }
    void SetTransMatrix(float* p)
    {
        sceVu0UnitMatrix(matrix);
        sceVu0TransMatrix(matrix, matrix, p);
        matCalcSW = 1;
    }
}; /* size 0x90 */
typedef char check_size_ccCoord[sizeof(ccCoord) == 0x90 ? 1 : -1];

class ccClump : public ccCoord {
public:
    /* 0x90 */ ccChunkIndex* index;
    /* 0x94 */ ccCoord** objTbl;
    /* 0x98 */ unsigned short objNum;
    /* 0x9A bit 0 */ unsigned short dupObj : 1;

    ccClump()
    {
    }
    ccClump(ccClumpChunk* chunk);
    ccClump(ccStream* ccsc, const char* name);
    ~ccClump();
    void Init(ccClumpChunk* chunk);
    void SetFogSw(int sw);
    void Draw();
    ccCoord* GetObjAdrsF(const char* name, int f, ccSubstSearchResult* result);

    void Duplicate(unsigned int dup);
    void ChangeClut(ccClutChunk* clut, ccMaterialChunk* mater);
    void ChangeTex(ccTexChunk* tex, ccMaterialChunk* mater);
    void SetTransparency(float t);
    void SetHitMatrix(ccCoord* coord);
    void HitEnable();
    void HitDisable();
#ifdef LIBCC3D_IMPL
    void SetParent();
#endif
    void ChangeClut(ccClutChunk* clutChunk, ccClutChunk* check);
    void HitEnable(int type);
    void SetHitMatrix(float m[4][4]);
    void SetShadowSw(int sw);
}; /* size 0xa0 */
typedef char check_size_ccClump[sizeof(ccClump) == 0xa0 ? 1 : -1];

class ccLightGrp {
public:
    /* 0x00 */ ccLight* begin;
    /* 0x04 */ ccLight* end;

    void AddNext(ccLight* prev, ccLight* light);
    void AddGrp(ccLight* light);
    void DelGrp(ccLight* light);
}; /* size 0x8 */
typedef char check_size_ccLightGrp[sizeof(ccLightGrp) == 0x8 ? 1 : -1];

class ccDrawModelParam {
public:
    /* 0x00 */ sceVu0FVECTOR local_screen[4];
    /* 0x40 */ sceVu0FVECTOR m0[4];
    /* 0x80 */ sceVu0FVECTOR center;
    /* 0x90 */ float (*local_world)[4][4];
    /* 0xA0 */ sceVu0FVECTOR lightNormal[4];
    /* 0xE0 */ sceVu0FVECTOR lightColor[4];
    /* 0x120 */ float transparency;
    /* 0x124 */ float t;
    /* 0x128 */ ulong prim;
    /* 0x130 */ ulong prim2;
    /* 0x138 */ ulong alpha;
    /* 0x140 */ ulong test;
    /* 0x148 */ ulong tex1;
    /* 0x150 */ int microCode;
    /* 0x154 */ ccDrawEnv* env;
    /* 0x158 */ ccView* view;
    /* 0x15C */ ccLayer* layer;
    /* 0x160 */ ccModifier* modifier;
    /* 0x164 */ ccModel* model;
    /* 0x168 */ unsigned short flag;
    /* 0x16A */ unsigned short type;
    /* 0x16C */ float vertexScale;
    /* 0x170 */ ccMmat* mmat;
    /* 0x174 */ unsigned short mmatNum;
    /* 0x176 */ unsigned short rwflag;
    /* 0x178 */ unsigned short dmaTagSize;
    /* 0x17C */ _sceDmaTag* dmaTagData;
    /* 0x180 */ unsigned int vertexNum;
    /* 0x184 */ ccModelDmaVertex* vertexData;
    /* 0x188 */ ccModelDmaNormal* normalData;
    /* 0x18C */ ccModelDmaColor* colorData;
    /* 0x190 */ ccModelDmaST* stData;
    /* 0x194 */ ccMaterial* material;
    /* 0x198 */ ccTexChunk* texChunk;
    /* 0x19C */ ccBoneData* bone2Buff;
}; /* size 0x1a0 */
typedef char check_size_ccDrawModelParam[sizeof(ccDrawModelParam) == 0x1a0 ? 1 : -1];

class ccDrawEnv {
public:
    /* 0x00 */ sceVu0FVECTOR lightColor[4];
    /* 0x40 */ sceVu0FVECTOR lightNormal[4];
    /* 0x80 */ ccLightGrp lightGrp;
    /* 0x88 */ ccLightGrp* localLightGrp;
    /* 0x8C */ ccShadowPacket* shadowPacket;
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
#ifdef WORLD_MAN_INIT_API
    void SetShadowPacket(ccShadowPacket* packet)
    {
        shadowPacket = packet;
    }
#endif
    void SetFogBlend(float rate, unsigned int color);
    void ResetFogBlend();
    void SetFog(float fogNear, float fogFar, float fogMin, float fogMax, unsigned int color);
    void SetFog(float fogNear, float fogFar, unsigned int color);
    void SetLightMatrix(float (*lightNormal)[4], float (*lightColor)[4], float* checkPos);

    void SetShadowAlpha(float a)
    {
        shadowAlpha = ((int)(256.0f * a) + 1) >> 1;
    }
    void ResetShadowAlpha(int a)
    {
        shadowAlpha = a;
    }
    void AddLightGrp(ccLight* l)
    {
        lightGrp.AddGrp(l);
    }
    void DelLightGrp(ccLight* l)
    {
        lightGrp.DelGrp(l);
    }
}; /* size 0xe0 */
typedef char check_size_ccDrawEnv[sizeof(ccDrawEnv) == 0xe0 ? 1 : -1];

class ccLightSetInfo {
public:
    /* 0x00 */ sceVu0FVECTOR color;
    /* 0x10 */ sceVu0FVECTOR normal;
    /* 0x20 */ float intensity;
}; /* size 0x30 */
typedef char check_size_ccLightSetInfo[sizeof(ccLightSetInfo) == 0x30 ? 1 : -1];

class ccLight : public ccCoord {
public:
    /* 0x90 */ ccLightChunk* chunk;
    /* 0x94 */ signed short type;
    /* 0x96 */ signed char priority;
    /* 0x98 */ ccLight* next;
    /* 0x9C */ ccLight* before;
    /* 0xA0 */ ccLightGrp* grpRoot;

    ccLight* GetNext()
    {
        return next;
    }

    ccLight(short typ, signed char pri);
    ccLight(ccLightChunk* c, signed char pri);
    virtual ~ccLight();
    virtual int CheckRange(ccLightSetInfo*, float*)
    {
        return 0;
    }
    /* 0xA4: vtable pointer */
}; /* size 0xb0 */
#ifdef __MWERKS__
typedef char check_size_ccLight[sizeof(ccLight) == 0xb0 ? 1 : -1];
#endif

class ccDistantLight : public ccLight {
public:
    /* 0xB0 */ float intensity;
    /* 0xC0 */ sceVu0FVECTOR color;
    /* 0xD0 */ sceVu0FVECTOR dirc;

    ccDistantLight();
#if defined(LIBCC3D_IMPL) || defined(SHADOW_IMPL)
    // FAKEMATCH: visibility guard
    ~ccDistantLight();
#endif
    void Init(ccLightChunk* c);
    void GetDirc(float* d);
#ifdef LIBCC3D_IMPL
    ccDistantLight(ccLightChunk* c)
        : ccLight(c, -1)
    {
        Init(c);
    }
    int CheckRange(ccLightSetInfo* info, float* pos);

    void CalcDirc();
#endif
    void SetIntensity(float value)
    {
        intensity = value;
    }
    float* GetColor()
    {
        return color;
    }
}; /* size 0xe0 */
typedef char check_size_ccDistantLight[sizeof(ccDistantLight) == 0xe0 ? 1 : -1];

class ccOmniLight : public ccLight {
public:
    /* 0xB0 */ sceVu0FVECTOR color;
    /* 0xC0 */ float intensity;
    /* 0xC4 */ float farDownStart;
    /* 0xC8 */ float farDownEnd;
    /* 0xCC */ float farDownEnd2;

    ccOmniLight()
        : ccLight(4, 1)
    {
        Init(chunk);
    }
#ifdef LIBCC3D_IMPL
    ccOmniLight(ccLightChunk* c)
        : ccLight(c, 0)
    {
        Init(c);
    }
#endif
#if defined(LIBCC3D_IMPL) || defined(SHADOW_IMPL)
    // FAKEMATCH: visibility guard
    ~ccOmniLight();
#endif
    void Init(ccLightChunk* c);
    int CheckRange(ccLightSetInfo* info, float* pos);
    void SetFar(float e, float e2);
    void SetColor(unsigned int col, float rate);
}; /* size 0xd0 */
#ifdef __MWERKS__
typedef char check_size_ccOmniLight[sizeof(ccOmniLight) == 0xd0 ? 1 : -1];
#endif

#if defined(LIBCC3D_IMPL) || defined(LIBCCS_IMPL) || defined(SHADOW_IMPL)
class ccLightChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccLightChunk* next;
    /* 0x0C */ signed short type;
}; /* size 0x10 */
#endif

class ccDirectLight : public ccLight {
public:
    ccDirectLight(ccLightChunk* c)
        : ccLight(c, 0)
    {
        Init(c);
    }

    /* 0xB0 */ sceVu0FMATRIX matrix;
    /* 0xF0 */ sceVu0FMATRIX invertMatrix;
    /* 0x130 */ sceVu0FVECTOR color;
    /* 0x140 */ float intensity;
    /* 0x144 */ float farDownStart;
    /* 0x148 */ float farDownEnd;
    /* 0x14C */ float hotSpot;
    /* 0x150 */ float fallOff;
    /* 0x154 */ float fallOff2;

    ~ccDirectLight();
    void Init(ccLightChunk* c);
    int CheckRange(ccLightSetInfo* info, float* pos);
}; /* size 0x160 */

class ccSpotLight : public ccLight {
public:
    ccSpotLight(ccLightChunk* c)
        : ccLight(c, 0)
    {
        Init(c);
    }

    /* 0xB0 */ sceVu0FMATRIX matrix;
    /* 0xF0 */ sceVu0FMATRIX invertMatrix;
    /* 0x130 */ sceVu0FVECTOR color;
    /* 0x140 */ float intensity;
    /* 0x144 */ float farDownStart;
    /* 0x148 */ float farDownEnd;
    /* 0x14C */ float hotSpot;
    /* 0x150 */ float fallOff;
    /* 0x154 */ float hotSpotTan;
    /* 0x158 */ float fallOffTan;

    ~ccSpotLight();
    void Init(ccLightChunk* c);
    int CheckRange(ccLightSetInfo* info, float* pos);
}; /* size 0x160 */

#ifdef SHADOW_IMPL
// FAKEMATCH: shadow's inline copies
inline void ccLightGrp::DelGrp(ccLight* light)
{
    if (!light->grpRoot || light->grpRoot != this) {
        return;
    }

    if (light->next) {
        light->next->before = light->before;
    }
    else {
        end = light->before;
    }

    if (light->before) {
        light->before->next = light->next;
    }
    else {
        begin = light->next;
    }

    light->grpRoot = 0;
    light->before = 0;
    light->next = 0;
}

inline ccLight::~ccLight()
{
    if (grpRoot) {
        grpRoot->DelGrp(this);
    }
}
#endif

extern float lightVector[4];
#ifdef LIBCC3D_IMPL

inline void ccDistantLight::CalcDirc()
{
    if (matCalcSW) {
        if (matCalcSW) {
            matCalcSW = 1;
            if (parent == 0) {
                sceVu0CopyMatrix(lwMatrix, matrix);
            }
            else {
                _SetLWMatrix();
            }
        }

        sceVu0ApplyMatrix(dirc, lwMatrix, lightVector);
        matCalcSW = 0;
    }
}
#endif
class ccBbox {
public:
    /* 0x00 */ sceVu0FVECTOR vertex[2];
    /* 0x20 */ sceVu0FVECTOR center;
}; /* size 0x30 */
typedef char check_size_ccBbox[sizeof(ccBbox) == 0x30 ? 1 : -1];

class ccModelDmaVertex {
public:
    /* 0x00 */ signed short x;
    /* 0x02 */ signed short y;
    /* 0x04 */ signed short z;
}; /* size 0x6 */
typedef char check_size_ccModelDmaVertex[sizeof(ccModelDmaVertex) == 0x6 ? 1 : -1];

class ccModelDmaNormal {
public:
    /* 0x00 */ signed char x;
    /* 0x01 */ signed char y;
    /* 0x02 */ signed char z;
    /* 0x03 */ signed char s;
}; /* size 0x4 */
typedef char check_size_ccModelDmaNormal[sizeof(ccModelDmaNormal) == 0x4 ? 1 : -1];

class ccModelDmaColor {
public:
    /* 0x00 */ unsigned char r;
    /* 0x01 */ unsigned char g;
    /* 0x02 */ unsigned char b;
    /* 0x03 */ unsigned char a;
}; /* size 0x4 */
typedef char check_size_ccModelDmaColor[sizeof(ccModelDmaColor) == 0x4 ? 1 : -1];

class ccModelDmaST {
public:
    /* 0x00 */ unsigned short s;
    /* 0x02 */ unsigned short t;
}; /* size 0x4 */
typedef char check_size_ccModelDmaST[sizeof(ccModelDmaST) == 0x4 ? 1 : -1];

class ccMmat {
public:
    /* 0x00 */ ccMaterial* material;
    /* 0x04 */ unsigned int vertexNum;
    /* 0x08 */ unsigned short dupFlag;
    /* 0x0A */ unsigned short dmaTagSize;
    /* 0x0C */ _sceDmaTag* dmaTagData;
    /* 0x10 */ ccModelDmaVertex* vertexData;
    /* 0x14 */ ccModelDmaNormal* normalData;
    /* 0x18 */ ccModelDmaColor* colorData;
    /* 0x1C */ ccModelDmaST* stData;
    /* 0x20 */ unsigned int boneNum;
    /* 0x24 */ ccBoneData* offsetTbl;
    /* 0x28 */ unsigned int offsetNum;
    /* 0x2C */ ccBoneData** bone2Id;
    /* 0x30 */ void* csBoneData;
    /* 0x34 */ unsigned int csBoneSize;
    ccMmat()
    {
    }
    ~ccMmat();
    void Init(class ccMmatChunk* chunk);
    void Copy(const ccMmat& orig);
    void Duplicate(unsigned int dup, unsigned short type);
} __attribute__((aligned(16))); /* size 0x40 */
typedef char check_size_ccMmat[sizeof(ccMmat) == 0x40 ? 1 : -1];

class ccModel {
public:
    /* 0x00 */ ccChunkIndex* index;
    /* 0x04 */ ccBbox* bbox;
    /* 0x08 */ ccMmat* mmat;
    /* 0x0C */ float vertexScale;
    /* 0x10 */ ccCoord** objTbl;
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
    /* 0x38 */ ccMaterial** useMatTbl;
    /* 0x3C */ ccModelHit* hit;

#if defined(LIBCCS2_IMPL) && !defined(LIBCC3D_IMPL)
    void SetHitMatrix(ccCoord* coord);
    ccModel(ccModelChunk* chunk, ccCoord** boneObjTbl, unsigned int boneObjNum)
    {
        Init(chunk, boneObjTbl, boneObjNum);
    }
    void ChangeClut(ccClutChunk* clutChunk, ccClutChunk* check);
    void SetUV(int u, int v, ccMaterialChunk* check, int mask);
    void HitEnable(int type);
#elif !defined(LIBCC3D_IMPL)
    ccModel(ccModelChunk* chunk, ccCoord** boneObjTbl, unsigned int boneObjNum)
    {
        Init(chunk, boneObjTbl, boneObjNum);
    }
#endif
    ccModel(ccModelChunk* chunk);
    ~ccModel();
    void SetHitMatrix(float m[4][4]);
    void Init(ccModelChunk* chunk, ccCoord** boneObjTbl, unsigned int boneObjNum);
    void Draw(ccDrawModelParam* param);
    void Duplicate(unsigned int dup);
#if !defined(LIBCCS2_IMPL) && !defined(LIBCC3D_IMPL)
    void SetUV(int u, int v, ccMaterialChunk* check, int mask);
#endif
#if !defined(LIBCCS2_IMPL) && !defined(LIBCC3D_IMPL)
    void ChangeClut(ccClutChunk* clutChunk, ccClutChunk* check);
    void ChangeTex(ccTexChunk* texChunk, ccTexChunk* check);
#endif
#ifdef LIBCC3D_IMPL
    // FAKEMATCH: visibility guard
    ccModel(ccModelChunk* chunk, ccCoord** boneObjTbl, unsigned int boneObjNum)
    {
        Init(chunk, boneObjTbl, boneObjNum);
    }
    ccModel(const ccModel& orig)
    {
        Copy(orig);
    }
    void Copy(const ccModel& orig);
    void ChangeClut(ccClutChunk* clutChunk, ccClutChunk* check);
    void ChangeTex(ccTexChunk* texChunk, ccTexChunk* check);
    void SetUV(int u, int v, ccMaterialChunk* check, int mask);
    void SetUseMaterialTbl();
#endif
    void SetRenderState(CC_RENDER_STATE_TYPE state, int value);
#ifdef LIBCC3D_IMPL
    void HitEnable(int type);
    void SetHitMatrix(ccCoord* coord);
    void ChangeClut(ccClutChunk* clutChunk, ccMaterialChunk* check);
    void ChangeTex(ccTexChunk* texChunk, ccMaterialChunk* check);
    void SetBoneObjTbl(ccCoord** boneObjTbl, unsigned int boneObjNum);
    int CheckBoundingBox(float lw[4][4]);
    void DrawBoneType(ccDrawModelParam* param);
#endif
}; /* size 0x40 */
typedef char check_size_ccModel[sizeof(ccModel) == 0x40 ? 1 : -1];

class ccObj : public ccCoord {
public:
    /* 0x90 */ ccChunkIndex* index;
    /* 0x94 */ ccModel* model;
    /* 0x98 */ ccModifier* modifier;
    /* 0x9C */ ccShadowModel* shadow;
    /* 0xA0 bit 0 */ unsigned short dupModel : 1;
    /* 0xA0 bit 1 */ unsigned short dupShadow : 1;
    /* 0xA0 bit 2 */ unsigned short shadowSW : 1;
    /* 0xA0 bit 3 */ unsigned short fogSW : 1;
    /* 0xA0 bit 4 */ unsigned short aa1SW : 1;
    /* 0xA0 bit 5 */ unsigned short transTex : 1;
    /* 0xA1 */ unsigned char partFlag;
    /* 0xA2 */ unsigned char dispSW;

#ifndef LIBCC3D_IMPL
    void SetRenderState(CC_RENDER_STATE_TYPE state, int value);
#endif
    int CheckBoundingBox();
    ~ccObj();
    void Init(ccObjChunk* chunk, ccCoord** boneObjTbl, unsigned int boneObjNum);
    void Draw(float t);
#ifdef CCOBJ_STREAM_CTOR
    ccObj(ccStream* ccsc, const char* name);
#endif
#ifdef CCOBJ_CHUNK_CTOR
    ccObj(ccObjChunk* chunk, ccCoord** boneObjTbl, unsigned int boneObjNum)
    {
        Init(chunk, boneObjTbl, boneObjNum);
    }
#endif
#ifndef LIBCC3D_IMPL
    void SetModel(ccModel* model);
#endif
#ifdef LIBCC3D_IMPL
    ccObj(ccCoordChunk* coord, ccObjChunk* chunk, ccCoord** boneObjTbl, unsigned int boneObjNum);
    ccObj(ccObj& orig);
    void SetBoneObjTbl(ccCoord** boneObjTbl, unsigned int boneObjNum);
    void Duplicate(unsigned int dup);
    void SetModel(ccModel* model);
    void SetRenderState(CC_RENDER_STATE_TYPE state, int value);
#endif
#ifndef LIBCC3D_IMPL
    void Duplicate(unsigned int dup);
#endif
}; /* size 0xb0 */
typedef char check_size_ccObj[sizeof(ccObj) == 0xb0 ? 1 : -1];

extern ccDrawEnv* cc3d;

void ccBbox_SetBox(ccBbox* bbox, ccVertexMinMum* vmm, float scale);
ccLight* ccCreateLight(ccLightChunk* chunk);
void ccSetColor(float* vec, unsigned int col, float rate);
void ccSetBlendColor(float* color, unsigned int col1, unsigned int col2, float rate);
unsigned int ccModelDmaTag_GetUseSize(unsigned int vertexNum, unsigned short type);
unsigned int ccModelDmaVertex_GetUseSize(unsigned int vertexNum);
unsigned int ccModelDmaNormal_GetUseSize(unsigned int vertexNum);
unsigned int ccModelDmaColor_GetUseSize(unsigned int vertexNum);
unsigned int ccModelDmaST_GetUseSize(unsigned int vertexNum);
void ccModelDmaTag_SetTag(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type);
void ccModelDmaTag_SetVertex(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type, ccModelDmaVertex* vertexData);
void ccModelDmaTag_SetNormal(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type, ccModelDmaNormal* normalData);
void ccModelDmaTag_SetColor(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type, ccModelDmaColor* colorData);
void ccModelDmaTag_SetST(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type, ccModelDmaST* stData);
int _ccCheckBoundingBoxEx(float vec[][4], ccView* view, float localScreen[][4], int func);

#endif
