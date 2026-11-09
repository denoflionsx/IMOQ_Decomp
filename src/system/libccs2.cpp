#define CCCOORD_ROT_ZYX
#define LIBCCS_IMPL
#define LIBCCS2_IMPL
#define CCOBJ_CHUNK_CTOR
#define CCEFF_DEFAULT_CTOR
#define CCOBJ_DRAW
#define CCMODEL_RENDER_STATE
#define SYSFRAME_OUT_OF_LINE
#define CCSHADOWCHUNK_CTOR

#include "include_asm.h"
#include "cchalt.h"
#include "math.h"
#include "system/syshelper.h"
#include "system/anmctrl.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/libcc3d.h"
#include "system/libcc3d_eff.h"
#include "system/libcc3d_tex.h"
#include "system/sysblt.h"
#include "system/sysframe.h"
#include "system/syslayer.h"
#include "system/libhit.h"
#include "system/shadow.h"
#include "system/sysview.h"
#include "system/sysmem.h"
#include "system/system.h"
#include "system/syspcm.h"

class HIT_POLYGON {
public:
    /* 0x00 */ float xmin;
    /* 0x04 */ float ymin;
    /* 0x08 */ float zmin;
    /* 0x0C */ unsigned int attlibute;
    /* 0x10 */ float xmax;
    /* 0x14 */ float ymax;
    /* 0x18 */ float zmax;
    /* 0x1C */ float d;
    /* 0x20 */ sceVu0FVECTOR vp1;
    /* 0x30 */ sceVu0FVECTOR vp2;
    /* 0x40 */ sceVu0FVECTOR vp3;
    /* 0x50 */ sceVu0FVECTOR nv;
    /* 0x60 */ sceVu0FVECTOR dv1;
    /* 0x70 */ sceVu0FVECTOR dv2;
    /* 0x80 */ sceVu0FVECTOR dv3;
    /* 0x90 */ sceVu0FVECTOR dvs;
}; /* size 0xa0 */
typedef char check_size_HIT_POLYGON[sizeof(HIT_POLYGON) == 0xa0 ? 1 : -1];

class CCSTRM_PCM {
public:
    unsigned int myID;
    unsigned char type;
    unsigned char bitNum;
    unsigned char trackType;
    unsigned int dataNum;
    unsigned int dataSize;
}; /* size 0x10 */

class CCSTRM_FSET_PCM {
public:
    unsigned int myID;
    unsigned short dataNum;
    unsigned int dataSize;
}; /* size 0xC */

class CCSTRM_EFF {
public:
    unsigned int myID;
    unsigned int texID;
    unsigned short flag;
    signed short zoffs;
    unsigned char aref;
    unsigned char pad0;
    unsigned short patNum;
    float x0;
    float y0;
    float x1;
    float y1;
    unsigned short w;
    unsigned short h;
};

class ccEffUVPat {
public:
    unsigned short u;
    unsigned short v;
    unsigned short transparency;
    signed short pad0;
};

class HIT_MODEL {
public:
    /* 0x00 */ float xmin;
    /* 0x04 */ float ymin;
    /* 0x08 */ float zmin;
    /* 0x0C */ float dummy;
    /* 0x10 */ float xmax;
    /* 0x14 */ float ymax;
    /* 0x18 */ float zmax;
    /* 0x1C */ int objectNum;
}; /* size 0x20 */
typedef char check_size_HIT_MODEL[sizeof(HIT_MODEL) == 0x20 ? 1 : -1];

class HIT_OBJECT {
public:
    /* 0x00 */ float xmin;
    /* 0x04 */ float ymin;
    /* 0x08 */ float zmin;
    /* 0x0C */ float dummy;
    /* 0x10 */ float xmax;
    /* 0x14 */ float ymax;
    /* 0x18 */ float zmax;
    /* 0x1C */ int polygonNum;
}; /* size 0x20 */
typedef char check_size_HIT_OBJECT[sizeof(HIT_OBJECT) == 0x20 ? 1 : -1];

class CCSTRM_HIT {
public:
    unsigned int myID;
    unsigned int parentID;
    unsigned short hmatNum;
    signed short pad0;
    unsigned int totalVertexNum;
};

class ccHitChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccHitChunk* next;
    /* 0x0C */ ccChunkIndex* modelIndex;
    /* 0x10 */ HIT_MODEL* hitModel;
}; /* size 0x14 */

class CCSTRM_FSET_OBJ {
public:
    unsigned int myID;
    unsigned int flag;
    float tx;
    float ty;
    float tz;
    float rx;
    float ry;
    float rz;
    float sx;
    float sy;
    float sz;
    float transparency;
    unsigned int dispSW;
};

class CCSTRM_BBOX {
public:
    unsigned int myID;
    unsigned int modelID;
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
}; /* size 0x20 */

class CCSTRM_SHADOW {
public:
    unsigned int myID;
    unsigned short buffx;
    unsigned short buffy;
    unsigned short buffw;
    unsigned short buffh;
    unsigned short zbuffx;
    unsigned short zbuffy;
    unsigned char multi;
    unsigned char shift;
    unsigned short pad0;
    float length;
}; /* size 0x18 */

class CCSTRM_FSET_MORPHER {
public:
    unsigned int myID;
    unsigned short targetNum;
    unsigned short pad0;
}; /* size 0x8 */

class CCSTRM_FSET_MORPHER_TBL {
public:
    unsigned int targetID;
    float blendRate;
}; /* size 0x8 */

class CCSTRM_FSET_SHADOW {
public:
    unsigned int myID;
    float rx;
    float ry;
    float rz;
    float transparency;
}; /* size 0x14 */

class ccStreamShadow : public ccShadowPacket {
public:
    /* 0x160 */ sceVu0FVECTOR dirc;
    /* 0x170 */ float length;
    /* 0x174 */ float alpha;
}; /* size 0x180 */

class ccBboxChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccBboxChunk* next;
    /* 0x0C */ ccChunkIndex* modelIndex;
    /* 0x10 */ ccBbox bbox;
}; /* size 0x40 */

class ccAnmObjCtrlFlag {
public:
    unsigned int trans : 3;
    unsigned int rot : 3;
    unsigned int scale : 3;
    unsigned int tp : 3;
};

class ccAnmMatCtrlFlag {
public:
    unsigned int upos : 3;
    unsigned int vpos : 3;
};

class ccAnmLightCtrlFlag {
public:
    unsigned int trans : 3;
    unsigned int rot : 3;
    unsigned int color : 3;
    unsigned int intensity : 3;
    unsigned int farDownStart : 3;
    unsigned int farDownEnd : 3;
    unsigned int hotSpot : 3;
    unsigned int fallOff : 3;
};

class ccAnmObjCtrl : public ccAnmCtrl {
public:
    class ccAnmObjCtrlFlag flag;
    void* trans;
    void* rot;
    void* scale;
    void* tp;
};

class ccAnmMatCtrl : public ccAnmCtrl {
public:
    class ccAnmMatCtrlFlag flag;
    void* upos;
    void* vpos;
};

class ccAnmDistantLightCtrl : public ccAnmCtrl {
public:
    class ccAnmLightCtrlFlag flag;
    void* rot;
    void* color;
    void* intensity;
};

class ccAnmDirectLightCtrl : public ccAnmCtrl {
public:
    class ccAnmLightCtrlFlag flag;
    void* trans;
    void* rot;
    void* color;
    void* intensity;
    void* farDownStart;
    void* farDownEnd;
    void* hotSpot;
    void* fallOff;
};

class ccAnmSpotLightCtrl : public ccAnmCtrl {
public:
    class ccAnmLightCtrlFlag flag;
    void* trans;
    void* rot;
    void* color;
    void* intensity;
    void* farDownStart;
    void* farDownEnd;
    void* hotSpot;
    void* fallOff;
};

class ccAnmOmniLightCtrl : public ccAnmCtrl {
public:
    class ccAnmLightCtrlFlag flag;
    void* trans;
    void* color;
    void* intensity;
    void* farDownStart;
    void* farDownEnd;
};

class ccObjChunk : public ccCoordChunk {
public:
    /* 0x10 */ ccObjChunk* next;
    /* 0x14 */ ccChunkIndex* modelIndex;
    /* 0x18 */ ccChunkIndex* shadowIndex;
    /* 0x1C */ ccChunkIndex* modifierIndex;
    /* 0x20 */ ccChunkIndex* layerIndex;
    /* 0x24 */ ccChunkIndex* slayerIndex;
}; /* size 0x28 */

class ccEffChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccEffChunk* next;
    /* 0x0C */ ccChunkIndex* texIndex;
    /* 0x10 */ unsigned int succession;
    /* 0x14 */ ccChunkIndex* layerIndex;
    /* 0x18 */ unsigned short flag;
    /* 0x1A */ signed short zoffs;
    /* 0x1C */ unsigned short patNum;
    /* 0x1E */ unsigned char blendType;
    /* 0x20 */ float x0;
    /* 0x24 */ float y0;
    /* 0x28 */ float x1;
    /* 0x2C */ float y1;
    /* 0x30 */ unsigned int wh;
    /* 0x34 */ ccEffUVPat* pat;
};

class ccObj2Chunk : public ccChunkBasis {
public:
    /* 0x08 */ ccChunkIndex* modifierIndex;
    /* 0x0C */ ccChunkIndex* layerIndex;
    /* 0x10 */ ccChunkIndex* slayerIndex;
    /* 0x14 */ unsigned int succession;
}; /* size 0x18 */

class ccDirectLight : public ccLight {
public:
    /* 0xB0 */ sceVu0FMATRIX matrix;
    /* 0xF0 */ sceVu0FMATRIX invertMatrix;
    /* 0x130 */ sceVu0FVECTOR color;
    /* 0x140 */ float intensity;
    /* 0x144 */ float farDownStart;
    /* 0x148 */ float farDownEnd;
    /* 0x14C */ float hotSpot;
    /* 0x150 */ float fallOff;
    /* 0x154 */ float fallOff2;

    void Init(ccLightChunk* c);
    int CheckRange(ccLightSetInfo* info, float* pos);
};

class ccSpotLight : public ccLight {
public:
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

    void Init(ccLightChunk* c);
    int CheckRange(ccLightSetInfo* info, float* pos);
};

class ccMmatChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccChunkIndex* materialIndex;
    /* 0x0C */ unsigned int vertexNum;
    /* 0x10 */ unsigned short dmaTagSize;
    /* 0x14 */ _sceDmaTag* dmaTagData;
    /* 0x18 */ ccModelDmaVertex* vertexData;
    /* 0x1C */ ccModelDmaNormal* normalData;
    /* 0x20 */ ccModelDmaColor* colorData;
    /* 0x24 */ ccModelDmaST* stData;
    /* 0x28 */ ccChunkIndex** boneData;
    /* 0x2C */ unsigned int boneNum;
    /* 0x30 */ ccBoneData* offsetTbl;
    /* 0x34 */ unsigned int offsetNum;
    /* 0x38 */ ccBoneData** bone2Id;
    /* 0x3C */ unsigned short matrixNum;
    /* 0x40 */ void* csBoneData;
    /* 0x44 */ unsigned int csBoneSize;
} __attribute__((aligned(16))); /* size 0x50 */

class ccModelChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccModelChunk* next;
    /* 0x0C */ ccChunkIndex* hitIndex;
    /* 0x10 */ ccBbox bbox;
    /* 0x40 */ float vertexScale;
    /* 0x44 */ ccChunkIndex** objIndexTbl;
    /* 0x48 */ signed int objIndexNum;
    /* 0x4C */ unsigned char blendType;
    /* 0x4E */ signed short zoffs;
    /* 0x50 */ unsigned short type;
    /* 0x52 */ unsigned short mmatNum;
    /* 0x60 */ class ccMmatChunk mmat[0];
};

class ccVertexMinMum {
public:
    /* 0x00 */ signed int minx;
    /* 0x04 */ signed int maxx;
    /* 0x08 */ signed int miny;
    /* 0x0C */ signed int maxy;
    /* 0x10 */ signed int minz;
    /* 0x14 */ signed int maxz;
};

class SLightWork {
public:
    sceVu0FVECTOR trans;
    sceVu0FMATRIX rot;
    sceVu0FVECTOR color;
    sceVu0FVECTOR dirc;
    float inten;
    float fards;
    float farde;
    float hotsp;
    float falof;
};

class ccBoneData {
public:
    short x;
    short y;
    short z;
    unsigned short pow : 9;
    unsigned short flag : 1;
    unsigned short id : 6;
}; /* size 0x8 */

class ccsVertex {
public:
    short x;
    short y;
    short z;
}; /* size 0x6 */

class ccDma {
public:
    union {
        u_long128 ul128;
        unsigned long ul64[2];
        unsigned int ul32[4];
        _sceDmaTag dmaTag;
        sceGifTag gifTag;
    };
}; /* size 0x10 */

class ccAnmModifyMat {
public:
    /* 0x00 */ ccMaterial** substTbl;
    /* 0x04 */ signed short substNum;
    /* 0x08 */ char (*name)[30];
};

class ccAnmModifyMatAll {
public:
    /* 0x00 */ ccMaterial** substTbl;
    /* 0x04 */ short modifyMatNum;
    /* 0x06 */ short matNum;
    /* 0x08 */ ccAnmModifyMat modifyMatTbl[0];
}; /* size 0x8 */

class ccAnmClumpList {
public:
    /* 0x00 */ ccAnmClumpList* next;
    /* 0x04 */ ccClump* clump;
}; /* size 0x8 */

/* size 0xC */

class CCSTRM_FB_PAGE {
public:
    unsigned int myID;
    unsigned int infoNum;
}; /* size 0x8 */

class CCSTRM_FB_PAGE_INFO {
public:
    unsigned char px;
    unsigned char py;
    unsigned char pw;
    unsigned char ph;
    unsigned char type;
    unsigned char pad0[3];
}; /* size 0x8 */

class CCSTRM_FB_RECT {
public:
    unsigned int myID;
    unsigned char type;
    unsigned char pad0[3];
    unsigned short fx;
    unsigned short fy;
    unsigned short w;
    unsigned short h;
}; /* size 0x10 */

class CCSTRM_BLT_GRP {
public:
    unsigned int myID;
    unsigned int texNum;
}; /* size 0x8 */

class ccCamChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccCamChunk* next;
}; /* size 0xC */

class ccCpathIndex {
public:
    char name[32];
}; /* size 0x20 */

class ccStreamDrawLayer;
class ccStreamDrawLayerList {
public:
    /* 0x00 */ ccStreamDrawLayer* root;

    ~ccStreamDrawLayerList();
    void Draw();
    void SetTransparency(float);
}; /* size 0x4 */

class ccAnmIndex {
public:
    /* 0x00 */ void* work;
    /* 0x04 */ void* subst;
    /* 0x08 */ unsigned short ccstag;
    /* 0x0A */ unsigned char flag;
}; /* size 0xC */

class ccPartChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccPartChunk* next;
    /* 0x0C */ ccChunkIndex* parentIndex;
}; /* size 0x10 */

class ccMorpherChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccChunkIndex* modelIndex;
}; /* size 0xC */

class CCSTRM_PARTICLE {
public:
    unsigned int myID;
    unsigned int parentID;
    unsigned short type;
    short pad0;
}; /* size 0xC */

class CCSTRM_DUMMY_POS {
public:
    unsigned int myID;
    float x;
    float y;
    float z;
}; /* size 0x10 */

class CCSTRM_DUMMY_POSROT {
public:
    unsigned int myID;
    float tx;
    float ty;
    float tz;
    float rx;
    float ry;
    float rz;
}; /* size 0x1C */

class ccPart : public ccCoord {
public:
    /* 0x90 */ ccChunkIndex* index;

    ccPart(ccPartChunk* chunk)
    {
        Init(chunk);
    }
    void Init(ccPartChunk* chunk);
}; /* size 0xA0 */

class ccAnmIndexTbl {
public:
    /* 0x00 */ ccChunkIndex* index;
    /* 0x04 */ ccAnmCtrl* ctrl;
}; /* size 0x8 */

class ccLayerChunk : public ccChunkBasis {
public:
    /* 0x08 */ short pri;
}; /* size 0xC */

class ccLayerChunkTbl {
public:
    /* 0x00 */ unsigned short chunkNum;
    /* 0x02 */ unsigned short layerChunkNum;
    /* 0x04 */ unsigned short shadowChunkNum;
    /* 0x08 */ ccShadowChunk* defaultShadowChunk;
    /* 0x0C */ ccLayerChunk* defaultLayerChunk;

    ccLayerChunkTbl(unsigned short lnum, unsigned short snum)
    {
        chunkNum = lnum + snum;
        layerChunkNum = lnum;
        shadowChunkNum = snum;
        defaultLayerChunk = 0;
        defaultShadowChunk = 0;
    }
    ~ccLayerChunkTbl();
}; /* size 0x10 */

class ccModifier {
public:
    /* 0x00 */ ccModifier* next;
    /* 0x04 */ ccModifier* back;
    /* 0x08 */ unsigned short type;

    virtual ~ccModifier()
    {
    }
    virtual void Modify(ccDrawModelParam* param);
}; /* size 0x10 */

class ccMorphTarget {
public:
    /* 0x00 */ ccModel* targetModel;
    /* 0x04 */ float rate;
}; /* size 0x8 */

class ccMorpher : public ccModifier {
public:
    /* 0x10 */ unsigned short targetNum;
    /* 0x14 */ ccMorphTarget targetTbl[16];

    ccMorpher()
    {
        type = 1;
        targetNum = 0;
    }
    void SetTarget(ccModel* model, float rate, int num);
    void SetTargetNum(int num);
    void Modify(ccDrawModelParam* param);
}; /* size 0x94 */

class ccEffObj : public ccCoord {
public:
    /* 0x090 */ ccEff eff;
    /* 0x100 */ ccChunkIndex* index;
    /* 0x104 */ unsigned char partFlag;
    /* 0x106 */ unsigned short pat;

    ccEffObj(ccEffChunk* chunk)
    {
        Init(chunk);
    }
    ccEffObj(ccEffChunk* chunk, ccCoordChunk* coord);
    void Init(ccEffChunk* chunk);
    void ChangeClut(ccClutChunk* clutChunk, ccClutChunk* chunk);
    void SetRenderState(CC_RENDER_STATE_TYPE state, int value);
    void DrawNoAnm();
    int Animate(int frame);
    void StartAnm();
    void EndAnm();
    int CheckAnimate();
}; /* size 0x110 */

inline void ccModel::HitEnable(int type)
{
    if (hit) {
        hit->HitEnable(0);
        hit->type = type;
    }
}

inline int FogPrim(int prim, int sw)
{
    return (prim & ~0x20) | ((sw & 0xFFFF) << 5);
}

extern "C" void sceVu0ITOF4Vector(float*, int*);
extern unsigned int mc03b_DrawModel0[];
extern unsigned int mc03b_DrawModel1[];
extern unsigned int mc03m_DrawModel0[];
extern unsigned int mc03m_DrawModel1[];

extern "C" void sceVu0MulVector(float v0[4], float v1[4], float v2[4]);

unsigned int ccAnmCtrlColor_GetSize(unsigned int);
void ccAnmCtrlColor_Init(char*&, void*, unsigned int);
unsigned int ccAnmCtrlFloat_GetSize(unsigned int);
void ccAnmCtrlFloat_Init(char*&, void*, unsigned int);
unsigned int ccAnmCtrlFVec3_GetSize(unsigned int);
void ccAnmCtrlFVec3_Init(char*&, void*, unsigned int);
unsigned int ccAnmCtrlRot_GetSize(unsigned int);
void ccAnmCtrlRot_Init(char*&, void*, unsigned int);

void ccModelDmaTag_SetTag(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type);
void ccModelDmaTag_SetVertex(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type, ccModelDmaVertex* vertexData);
void ccModelDmaTag_SetNormal(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type, ccModelDmaNormal* normalData);
void ccModelDmaTag_SetColor(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type, ccModelDmaColor* colorData);
void ccModelDmaTag_SetST(_sceDmaTag* dp, unsigned int vertexNum, unsigned short type, ccModelDmaST* stData);
unsigned int ccModelDmaTag_GetUseSize(unsigned int, unsigned short);
unsigned int ccModelDmaVertex_GetUseSize(unsigned int);
unsigned int ccModelDmaNormal_GetUseSize(unsigned int);
unsigned int ccModelDmaColor_GetUseSize(unsigned int);
unsigned int ccModelDmaST_GetUseSize(unsigned int);

void ccAnmCtrlColor_Set(float*, char*&, unsigned int, unsigned int);
void ccAnmCtrlFloat_Set(float&, char*&, unsigned int, unsigned int, float);
void ccAnmCtrlFVec3_Set(float*, char*&, unsigned int, unsigned int);
void ccAnmCtrlFVec3_Set(float (*)[4], char*&, unsigned int, unsigned int);
void ccAnmCtrlRot_Set(float (*)[4], char*&, unsigned int, unsigned int);

ccLight* ccCreateLight(ccLightChunk*);
void ccBbox_SetBox(ccBbox*, ccVertexMinMum*, float);
void DecodeShadowModel(ccMmatChunk*, ccChunkIndex*, ccStreamReader*, ccVertexMinMum&);
void ccSetColor(float*, unsigned int, float);
void makeNormal(float*, float*, float*, float*);

extern ccStream* pcmTransStream;
extern unsigned long alphaBlendTbl[];
extern unsigned char clut256Tbl[256];
extern float col255to1Vector[4];

extern void (*funcDefaultNoteProcess)(ccAnmNote*);

#ifdef NON_MATCHING
void ccSetHitData(HIT_POLYGON* hit, float (*vt)[4], int, unsigned int attlibute)
{
    unsigned short d;
    sceVu0FVECTOR t;
    sceVu0CopyVector(hit->vp1, vt[0]);
    sceVu0CopyVector(hit->vp2, vt[1]);
    sceVu0CopyVector(hit->vp3, vt[2]);
    hit->vp3[3] = 1.0f;
    hit->vp2[3] = 1.0f;
    hit->vp1[3] = 1.0f;
    hit->xmin = hit->vp1[0];
    if (hit->vp2[0] < hit->xmin) {
        hit->xmin = hit->vp2[0];
    }
    if (hit->vp3[0] < hit->xmin) {
        hit->xmin = hit->vp3[0];
    }
    hit->ymin = hit->vp1[1];
    if (hit->vp2[1] < hit->ymin) {
        hit->ymin = hit->vp2[1];
    }
    if (hit->vp3[1] < hit->ymin) {
        hit->ymin = hit->vp3[1];
    }
    hit->zmin = hit->vp1[2];
    if (hit->vp2[2] < hit->zmin) {
        hit->zmin = hit->vp2[2];
    }
    if (hit->vp3[2] < hit->zmin) {
        hit->zmin = hit->vp3[2];
    }
    hit->xmax = hit->vp1[0];
    if (!(hit->vp2[0] <= hit->xmax)) {
        hit->xmax = hit->vp2[0];
    }
    if (!(hit->vp3[0] <= hit->xmax)) {
        hit->xmax = hit->vp3[0];
    }
    hit->ymax = hit->vp1[1];
    if (!(hit->vp2[1] <= hit->ymax)) {
        hit->ymax = hit->vp2[1];
    }
    if (!(hit->vp3[1] <= hit->ymax)) {
        hit->ymax = hit->vp3[1];
    }
    hit->zmax = hit->vp1[2];
    if (!(hit->vp2[2] <= hit->zmax)) {
        hit->zmax = hit->vp2[2];
    }
    if (!(hit->vp3[2] <= hit->zmax)) {
        hit->zmax = hit->vp3[2];
    }
    makeNormal(hit->vp1, hit->vp2, hit->vp3, hit->nv);
    sceVu0CopyVector(t, hit->nv);
    t[2] = 0.0f;
    d = (unsigned int)((32768.0f * (3.1415927f + atan2f(hit->nv[2], sqrtf(sceVu0InnerProduct(t, t))))) / 3.1415927f - 32768.0f);
    if (d >= 0x1C01 && d < 0x6400) {
        hit->attlibute = (attlibute & 0x1FFFFFFF) | 0x20000000;
    }
    else if (d >= 0xA001 && d < 0xE000) {
        hit->attlibute = (attlibute & 0x1FFFFFFF) | 0x80000000;
    }
    else {
        hit->attlibute = (attlibute & 0x1FFFFFFF) | 0x40000000;
    }
    sceVu0SubVector(hit->dv1, hit->vp2, hit->vp1);
    hit->dv1[3] = 1.0f;
    hit->dvs[0] = sqrtf(sceVu0InnerProduct(hit->dv1, hit->dv1));
    sceVu0Normalize(hit->dv1, hit->dv1);
    sceVu0SubVector(hit->dv2, hit->vp3, hit->vp2);
    hit->dv2[3] = 1.0f;
    hit->dvs[1] = sqrtf(sceVu0InnerProduct(hit->dv2, hit->dv2));
    sceVu0Normalize(hit->dv2, hit->dv2);
    sceVu0SubVector(hit->dv3, hit->vp1, hit->vp3);
    hit->dv3[3] = 1.0f;
    hit->dvs[2] = sqrtf(sceVu0InnerProduct(hit->dv3, hit->dv3));
    sceVu0Normalize(hit->dv3, hit->dv3);
    hit->d = -1.0f * sceVu0InnerProduct(hit->nv, hit->vp1);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", ccSetHitData__FP11HIT_POLYGONPA4_fiUi);
#endif

void ccStream::DecodeHeaderSection()
{
    int i;
    readBuff->ReadStruct(ccsName, sizeof(ccsName));
    version = readBuff->ReadU16();
    readBuff->ReadPadding(4);
    if (version < 0x90) {
        ccHalt();
    }
    frameMax = readBuff->ReadU32();
    sceneNum = readBuff->ReadU32();
    if (sceneNum) {
        sceneSizeTbl = (unsigned int*)ccMalloc(sceneNum * sizeof(unsigned int));
        for (i = 0; i < sceneNum; i++) {
            sceneSizeTbl[i] = readBuff->ReadU32();
        }
    }
    else {
        sceneSizeTbl = 0;
    }
    state |= 1;
}

#ifdef NON_MATCHING
void ccStream::DecodeIndexSection()
{
    int i;
    ccChunkIndex* l_chunkIndex;
    ccCpathIndex* l_cpathIndex;
    unsigned int l_chunkIndexNum;
    unsigned int l_cpathIndexNum;
    l_cpathIndexNum = readBuff->ReadU32();
    l_chunkIndexNum = readBuff->ReadU32();
    l_cpathIndex = (ccCpathIndex*)ccMalloc(l_cpathIndexNum * sizeof(ccCpathIndex));
    l_chunkIndex = (ccChunkIndex*)ccMalloc(l_chunkIndexNum * sizeof(ccChunkIndex));
    for (i = 0; i < l_cpathIndexNum; i++) {
        int j;
        readBuff->ReadStruct(l_cpathIndex[i].name, 32);
        for (j = 0; j < 32; j++) {
            if (!l_cpathIndex[i].name[j]) {
                break;
            }
        }
        for (; j < 32; j++) {
            l_cpathIndex[i].name[j] = 0;
        }
    }
    for (i = 0; i < l_chunkIndexNum; i++) {
        int j;
        l_chunkIndex[i].chunk = (ccChunkBasis*)4;
        l_chunkIndex[i].subst = 0;
        l_chunkIndex[i].anmIndex = 0;
        l_chunkIndex[i].ccstag = 0;
        readBuff->ReadStruct(l_chunkIndex[i].name, 30);
        l_chunkIndex[i].path = l_cpathIndex[readBuff->ReadU16()].name;
        // Retail normalizes the full 32-byte name/tag slot.
        for (j = 0; j < 32; j++) {
            if (!l_chunkIndex[i].name[j]) {
                break;
            }
        }
        for (; j < 32; j++) {
            l_chunkIndex[i].name[j] = 0;
        }
    }
    l_chunkIndex[0].name[0] = 0;
    l_chunkIndex[0].chunk = 0;
    cpathIndex = l_cpathIndex;
    chunkIndex = l_chunkIndex;
    cpathIndexNum = l_cpathIndexNum;
    chunkIndexNum = l_chunkIndexNum;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeIndexSection__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeSetupSection()
{
    unsigned short ccstag;
    unsigned int dp;
    section = 1;
    while (section == 1) {
        dp = (unsigned int)readBuff->GetReadPointer();
        ccstag = readBuff->ReadU16();
        readBuff->ReadU16();
        readBuff->ReadU32();
        switch (ccstag) {
        default:
            ccHalt();
            break;
        case 0x2200:
            Decode_Pcm();
            break;
        case 0x1000:
            Decode_BltGrp();
            break;
        case 0x1800:
            Decode_Shadow();
            break;
        case 0x1900:
            Decode_Morpher();
            break;
        case 0x1700:
            Decode_Layer();
            break;
        case 0x1200:
            Decode_FBPage();
            break;
        case 0x1100:
            Decode_FBRect();
            break;
        case 0x3:
            Decode_Setup();
            break;
        case 0x700:
            Decode_Anime();
            break;
        case 0xC00:
            Decode_Bbox();
            break;
        case 0xD00:
            Decode_Particle();
            break;
        case 0x100:
            Decode_Obj();
            break;
        case 0x2000:
            Decode_Obj2();
            break;
        case 0xA00:
            Decode_ExtObj();
            break;
        case 0xE00:
            Decode_Eff();
            break;
        case 0xB00:
            Decode_Hit();
            break;
        case 0x800:
            Decode_Model();
            break;
        case 0x900:
            Decode_Clump();
            break;
        case 0x500:
            Decode_Camera();
            break;
        case 0x200:
            Decode_Material();
            break;
        case 0x600:
            Decode_Light();
            break;
        case 0x1300:
            Decode_DummyPos();
            break;
        case 0x1400:
            Decode_DummyPosRot();
            break;
        case 0x300:
            Decode_Texture();
            break;
        case 0x400:
            Decode_Clut();
            break;
        case 5:
            Decode_Frame();
            if (readBuff->buffType == 2 || readBuff->buffType == 1) {
                frameDataStart = (unsigned int*)dp;
            }
            CompleteDecodeSetup();
            section = 2;
            state |= 2;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeSetupSection__8ccStreamFv);
#endif

void ccStream::Decode_Setup()
{
}

#ifdef NON_MATCHING
void ccStream::Decode_FBPage()
{
    int i;
    CCSTRM_FB_PAGE_INFO s1[1];
    CCSTRM_FB_PAGE s0[1];
    readBuff->ReadStruct(s0, sizeof(s0));
    chunkIndex[s0->myID].ccstag = 0x1200;
    for (i = 0; i < s0->infoNum; i++) {
        readBuff->ReadStruct(s1, sizeof(s1));
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_FBPage__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_FBRect()
{
    CCSTRM_FB_RECT s0[1];
    readBuff->ReadStruct(s0, sizeof(s0));
    chunkIndex[s0->myID].ccstag = 0x1100;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_FBRect__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_BltGrp()
{
    int i;
    CCSTRM_BLT_GRP s0[1];
    readBuff->ReadStruct(s0, sizeof(s0));
    chunkIndex[s0->myID].ccstag = 0x1000;
    chunkIndex[s0->myID].chunk = 0;
    for (i = 0; i < s0->texNum; i++) {
        readBuff->ReadU32();
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_BltGrp__8ccStreamFv);
#endif

void ccStream::Decode_Bbox()
{
    CCSTRM_BBOX s[1];
    ccBboxChunk* chunk;
    ccChunkIndex* index;
    ccChunkIndex* model;
    readBuff->ReadStruct(s, sizeof(s));
    index = &chunkIndex[s->myID];
    model = &chunkIndex[s->modelID];
    if (!index->chunk || index->chunk == (ccChunkBasis*)4) {
        chunk = (ccBboxChunk*)ccMalloc(sizeof(ccBboxChunk));
        index->chunk = chunk;
        index->ccstag = 0xC00;
        chunk->next = bboxChunkRoot;
        bboxChunkRoot = chunk;
        chunk->index = index;
        chunk->modelIndex = model;
        chunk->bbox.vertex[0][0] = s->minX;
        chunk->bbox.vertex[1][0] = s->maxX;
        chunk->bbox.vertex[0][1] = s->minY;
        chunk->bbox.vertex[1][1] = s->maxY;
        chunk->bbox.vertex[0][2] = s->minZ;
        chunk->bbox.vertex[1][2] = s->maxZ;
        chunk->bbox.vertex[1][3] = 1.0f;
        chunk->bbox.vertex[0][3] = 1.0f;
        chunk->bbox.center[0] = (s->minX + s->maxX) / 2.0f;
        chunk->bbox.center[1] = (s->minY + s->maxY) / 2.0f;
        chunk->bbox.center[2] = (s->minZ + s->maxZ) / 2.0f;
        chunk->bbox.center[3] = 1.0f;
    }
}

#ifdef NON_MATCHING
void ccStream::Decode_Mmat02(ccModelChunk* model, ccMmatChunk* mmat, unsigned short, ccVertexMinMum& vmm)
{
    unsigned int* d32;
    unsigned int* vd32;
    unsigned int size;
    int i;
    int k;
    mmat->dmaTagData = 0;
    mmat->vertexData = 0;
    mmat->normalData = 0;
    mmat->colorData = 0;
    mmat->stData = 0;
    mmat->offsetTbl = 0;
    mmat->boneData = 0;
    mmat->bone2Id = 0;
    if (mmat->offsetNum) {
        static const int transAdrs[3] = { 0x118, 0x210, 0x308 };
        class S {
        public:
            ccBoneData ofs[128];
            short onumTbl[2048];
            short vnumTbl[2048];
            sceVu0FVECTOR v0;
            sceVu0IVECTOR vi0;
            unsigned int* data;
            unsigned int offsetNum;
            unsigned int transNum;
            unsigned int tvnum;
            unsigned int tonum;
            ccDma gtag;
            float sc;
            int calAdrs;
        }* s = new S;
        unsigned int ofsNum;
        unsigned short* d16;
        short ocnt;
        s->sc = model->vertexScale / 256.0f;
        size = ((mmat->vertexNum + 13 + mmat->offsetNum + 1 + (mmat->offsetNum * 3 + 1) / 2 + 6 + mmat->offsetNum * 3
                 + (((mmat->offsetNum * 3 + 1 + mmat->vertexNum * 3) / 248 + 1) * 20))
                    * 11 / 10
                + 3)
            & ~3;
        s->data = (unsigned int*)ccMalloc(size * 4);
        unsigned int allocated = size / 4;
        mmat->csBoneData = s->data;
        mmat->csBoneSize = allocated;
        s->offsetNum = mmat->offsetNum;
        s->transNum = -1;
        s->tvnum = 0;
        s->tonum = 0;
        vd32 = s->data;
        ofsNum = 0;
        for (k = 0; k < s->transNum; k++) {
            for (;;) {
                if (!ofsNum) {
                    do {
                        readBuff->ReadStruct(&s->ofs[s->tonum], sizeof(ccBoneData));
                        s->offsetNum--;
                        s->tonum++;
                        ofsNum++;
                    } while (!s->ofs[s->tonum - 1].flag);
                }
                else {
                    for (i = 0; i < ofsNum; i++) {
                        s->ofs[i] = s->ofs[s->tonum + i];
                    }
                    s->tvnum = 0;
                    s->tonum = ofsNum;
                }
                if (s->tonum * 3 + 1 + s->tvnum * 3 >= 249) {
                    s->tonum -= ofsNum;
                    break;
                }
                if (!s->offsetNum) {
                    s->tvnum++;
                    ofsNum = 0;
                    s->transNum = k + 1;
                    break;
                }
                s->tvnum++;
                ofsNum = 0;
            }
            d32 = vd32;
            s->vnumTbl[k] = s->tvnum;
            s->onumTbl[k] = s->tonum;
            vd32 += s->tvnum + 13 + s->tonum + 1 + (s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3;
            *d32++ = 0x03000000 | transAdrs[k % 3];
            *d32++ = 0x02000000;
            *d32++ = 0x01000103;
            *d32++ = 0x05000000;
            *d32++ = 0x6900C001 | (s->tonum << 16);
            d16 = (unsigned short*)d32;
            ocnt = 0;
            for (i = 0; i < s->tonum; i++) {
                d16[0] = s->ofs[i].pow * 16;
                d16[1] = s->ofs[i].id * 4 + 20;
                if (!s->ofs[i].flag) {
                    ocnt++;
                }
                else {
                    d16[-ocnt * 3 + 2] = ocnt + 1;
                    ocnt = 0;
                }
                d16[2] = 1;
                d16 += 3;
            }
            if ((unsigned int)d16 & 2) {
                *d16++ = 0;
            }
            d32 = (unsigned int*)d16;
            *d32++ = 0x68008002 | (s->tonum << 16);
            for (i = 0; i < s->tonum; i++) {
                if (s->ofs[i].x < vmm.minx) {
                    vmm.minx = s->ofs[i].x;
                }
                else if (s->ofs[i].x > vmm.maxx) {
                    vmm.maxx = s->ofs[i].x;
                }
                if (s->ofs[i].y < vmm.miny) {
                    vmm.miny = s->ofs[i].y;
                }
                else if (s->ofs[i].y > vmm.maxy) {
                    vmm.maxy = s->ofs[i].y;
                }
                if (s->ofs[i].z < vmm.minz) {
                    vmm.minz = s->ofs[i].z;
                }
                else if (s->ofs[i].z > vmm.maxz) {
                    vmm.maxz = s->ofs[i].z;
                }
                s->vi0[0] = s->ofs[i].x;
                s->vi0[1] = s->ofs[i].y;
                s->vi0[2] = s->ofs[i].z;
                sceVu0ITOF4Vector(s->v0, s->vi0);
                sceVu0ScaleVector(s->v0, s->v0, s->sc);
                *(float*)d32++ = s->v0[0];
                *(float*)d32++ = s->v0[1];
                *(float*)d32++ = s->v0[2];
            }
        }
        vd32 = s->data;
        for (k = 0; k < s->transNum; k++) {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + (s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3;
            vd32 += s->tvnum + 13 + s->tonum + 1 + (s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3;
            *d32++ = 0x6E008003 | (s->tonum << 16);
            for (i = 0; i < s->tonum; i++) {
                *d32++ = readBuff->ReadU32();
            }
        }
        vd32 = s->data;
        for (k = 0; k < s->transNum; k++) {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + (s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3 + s->tonum + 1;
            vd32 += s->tvnum + 13 + s->tonum + 1 + (s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3;
            *d32++ = 0x01000404;
            *d32++ = 0x05000001;
            *d32++ = 0x20000000;
            *d32++ = 0x50505050;
            *d32++ = 0x75000000 | (s->tvnum << 16) | (s->tonum * 3 + 1) | 0xC000;
            for (i = 0; i < s->tvnum; i++) {
                *d32++ = (readBuff->ReadU32() & 0x0FFF0FFF) * 16;
            }
        }
        vd32 = s->data;
        for (k = 0; k < s->transNum; k++) {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + (s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3 + s->tonum + 1 + s->tvnum + 5;
            vd32 += s->tvnum + 13 + s->tonum + 1 + (s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3;
            *d32++ = 0x05000000;
            *d32++ = 0x6C01C000;
            s->gtag.ul64[0] = (unsigned long)s->tvnum | 0x3000000000008000UL;
            s->gtag.ul64[1] = 0x512;
            *d32++ = s->gtag.ul32[0];
            *d32++ = s->gtag.ul32[1];
            *d32++ = s->gtag.ul32[2];
            *d32++ = s->tonum * 3 + 1;
        }
        vd32 = s->data;
        s->calAdrs = (int)mc03b_DrawModel0 >> 3;
        for (k = 0; k < s->transNum; k++) {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + (s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3 + s->tonum + 1 + s->tvnum + 5 + 6;
            vd32 += s->tvnum + 13 + s->tonum + 1 + (s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3;
            *d32++ = 0x11000000;
            *d32++ = 0x14000000 | s->calAdrs;
            s->calAdrs = (int)mc03b_DrawModel1 >> 3;
        }
        while ((unsigned int)d32 & 15) {
            *d32++ = 0;
        }
        mmat->csBoneSize = ((char*)d32 - (char*)mmat->csBoneData) / 16;
        if (allocated < mmat->csBoneSize) {
            ccHalt();
        }
        delete s;
    }
    else {
        static const int transAdrs[3] = { 0x118, 0x210, 0x308 };
        class S {
        public:
            sceVu0FVECTOR v0;
            sceVu0IVECTOR vi0;
            ccDma gtag;
            unsigned int* data;
            ccsVertex vert;
            float sc;
            int vertexNum;
            int matrixAdrs;
            int calAdrs;
        } s[1];
        int vcnt;
        s->vertexNum = mmat->vertexNum;
        s->sc = model->vertexScale / 256.0f;
        vcnt = s->vertexNum % 82;
        size = (s->vertexNum / 82 * 429 + 1 + (vcnt ? vcnt + 6 + vcnt + 1 + vcnt * 3 + 12 : 0) + 3) & ~3;
        s->data = (unsigned int*)ccMalloc(size * 4);
        ((u_long128*)s->data)[size / 4 - 1] = 0;
        mmat->csBoneData = s->data;
        mmat->csBoneSize = size / 4;
        s->matrixAdrs = readBuff->ReadU32();
        s->matrixAdrs = s->matrixAdrs * 4 + 20;
        *s->data++ = 0x01000103;
        vd32 = s->data;
        k = 0;
        for (vcnt = s->vertexNum; vcnt > 0; vcnt -= i) {
            i = vcnt > 82 ? 82 : vcnt;
            d32 = vd32;
            vd32 += i ? i + 6 + i + 1 + i * 3 + 12 : 0;
            *d32++ = 0x03000000 | transAdrs[k++ % 3];
            *d32++ = 0x02000000;
            *d32++ = 0x05000000;
            *d32++ = 0x6C01C000;
            s->gtag.ul64[0] = (unsigned long)i | 0x3000000000008000UL;
            s->gtag.ul64[1] = 0x512;
            *d32++ = s->gtag.ul32[0];
            *d32++ = s->gtag.ul32[1];
            *d32++ = s->gtag.ul32[2];
            *d32++ = s->matrixAdrs;
        }
        vd32 = s->data;
        for (vcnt = s->vertexNum; vcnt > 0; vcnt -= i) {
            i = vcnt > 82 ? 82 : vcnt;
            d32 = vd32 + 8;
            vd32 += i ? i + 6 + i + 1 + i * 3 + 12 : 0;
            *d32++ = 0x05000000;
            *d32++ = 0x20000000;
            *d32++ = 0x40404040;
            *d32++ = 0x7800C001 | (i << 16);
            for (k = 0; k < i; k++) {
                s->vi0[0] = readBuff->ReadS16();
                s->vi0[1] = readBuff->ReadS16();
                s->vi0[2] = readBuff->ReadS16();
                if (s->vi0[0] < vmm.minx) {
                    vmm.minx = s->vi0[0];
                }
                else if (s->vi0[0] > vmm.maxx) {
                    vmm.maxx = s->vi0[0];
                }
                if (s->vi0[1] < vmm.miny) {
                    vmm.miny = s->vi0[1];
                }
                else if (s->vi0[1] > vmm.maxy) {
                    vmm.maxy = s->vi0[1];
                }
                if (s->vi0[2] < vmm.minz) {
                    vmm.minz = s->vi0[2];
                }
                else if (s->vi0[2] > vmm.maxz) {
                    vmm.maxz = s->vi0[2];
                }
                sceVu0ITOF4Vector(s->v0, s->vi0);
                sceVu0ScaleVector(s->v0, s->v0, s->sc);
                *(float*)d32++ = s->v0[0];
                *(float*)d32++ = s->v0[1];
                *(float*)d32++ = s->v0[2];
            }
        }
        readBuff->ReadPadding(4);
        vd32 = s->data;
        for (vcnt = s->vertexNum; vcnt > 0; vcnt -= i) {
            i = vcnt > 82 ? 82 : vcnt;
            d32 = vd32 + i * 3 + 12;
            vd32 += i ? i + 6 + i + 1 + i * 3 + 12 : 0;
            *d32++ = 0x6E008002 | (i << 16);
            for (k = 0; k < i; k++) {
                *d32++ = readBuff->ReadU32();
            }
        }
        vd32 = s->data;
        for (vcnt = s->vertexNum; vcnt > 0; vcnt -= i) {
            i = vcnt > 82 ? 82 : vcnt;
            d32 = vd32 + i * 3 + 12 + i + 1;
            vd32 += i ? i + 6 + i + 1 + i * 3 + 12 : 0;
            *d32++ = 0x05000001;
            *d32++ = 0x20000000;
            *d32++ = 0x50505050;
            *d32++ = 0x7500C003 | (i << 16);
            for (k = 0; k < i; k++) {
                *d32++ = (readBuff->ReadU32() & 0x0FFF0FFF) * 16;
            }
        }
        s->calAdrs = (int)mc03m_DrawModel0 >> 3;
        vd32 = s->data;
        for (vcnt = s->vertexNum; vcnt > 0; vcnt -= i) {
            i = vcnt > 82 ? 82 : vcnt;
            d32 = vd32 + i * 3 + 12 + i + 1 + i + 4;
            vd32 += i ? i + 6 + i + 1 + i * 3 + 12 : 0;
            *d32++ = 0x11000000;
            *d32++ = 0x14000000 | s->calAdrs;
            s->calAdrs = (int)mc03m_DrawModel1 >> 3;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Mmat02__8ccStreamFP12ccModelChunkP11ccMmatChunkUsR14ccVertexMinMum);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Mmat01(ccModelChunk*, ccMmatChunk* mmat, unsigned short type, ccVertexMinMum& vmm)
{
    int i;
    unsigned int size;
    if (type & 2) {
        ccHalt();
    }
    else {
        mmat->boneData = 0;
        mmat->offsetTbl = 0;
        mmat->bone2Id = 0;
    }
    mmat->stData = 0;
    if (!(type & 0x400)) {
        size = ccModelDmaST_GetUseSize(mmat->vertexNum);
        mmat->stData = (ccModelDmaST*)ccMemalign(128, size);
        ((u_long128*)mmat->stData)[size / 16 - 1] = 0;
    }
    mmat->colorData = 0;
    if (!(type & 0x200)) {
        size = ccModelDmaColor_GetUseSize(mmat->vertexNum);
        mmat->colorData = (ccModelDmaColor*)ccMemalign(128, size);
        ((u_long128*)mmat->colorData)[size / 16 - 1] = 0;
    }
    mmat->normalData = 0;
    if (!(type & 0x40)) {
        size = ccModelDmaNormal_GetUseSize(mmat->vertexNum);
        mmat->normalData = (ccModelDmaNormal*)ccMemalign(128, size);
        ((u_long128*)mmat->normalData)[size / 16 - 1] = 0;
    }
    if (type & 2) {
        mmat->dmaTagSize = ccModelDmaTag_GetUseSize(mmat->vertexNum, type);
        mmat->dmaTagData = 0;
        mmat->vertexData = 0;
    }
    else {
        size = ccModelDmaVertex_GetUseSize(mmat->vertexNum);
        mmat->vertexData = (ccModelDmaVertex*)ccMemalign(128, size);
        ((u_long128*)mmat->vertexData)[size / 16 - 1] = 0;
        mmat->dmaTagSize = ccModelDmaTag_GetUseSize(mmat->vertexNum, type);
        mmat->dmaTagData = (_sceDmaTag*)ccMemalign(128, mmat->dmaTagSize);
        ccModelDmaTag_SetTag(mmat->dmaTagData, mmat->vertexNum, type);
        ccModelDmaTag_SetVertex(mmat->dmaTagData, mmat->vertexNum, type, mmat->vertexData);
        ccModelDmaTag_SetNormal(mmat->dmaTagData, mmat->vertexNum, type, mmat->normalData);
        ccModelDmaTag_SetColor(mmat->dmaTagData, mmat->vertexNum, type, mmat->colorData);
        ccModelDmaTag_SetST(mmat->dmaTagData, mmat->vertexNum, type, mmat->stData);
        for (i = 0; i < mmat->vertexNum; i++) {
            mmat->vertexData[i].x = readBuff->ReadS16();
            mmat->vertexData[i].y = readBuff->ReadS16();
            mmat->vertexData[i].z = readBuff->ReadS16();
            if (mmat->vertexData[i].x < vmm.minx) {
                vmm.minx = mmat->vertexData[i].x;
            }
            else if (mmat->vertexData[i].x > vmm.maxx) {
                vmm.maxx = mmat->vertexData[i].x;
            }
            if (mmat->vertexData[i].y < vmm.miny) {
                vmm.miny = mmat->vertexData[i].y;
            }
            else if (mmat->vertexData[i].y > vmm.maxy) {
                vmm.maxy = mmat->vertexData[i].y;
            }
            if (mmat->vertexData[i].z < vmm.minz) {
                vmm.minz = mmat->vertexData[i].z;
            }
            else if (mmat->vertexData[i].z > vmm.maxz) {
                vmm.maxz = mmat->vertexData[i].z;
            }
        }
        readBuff->ReadPadding(4);
    }
    if (!(type & 0x40)) {
        for (i = 0; i < mmat->vertexNum; i++) {
            ((unsigned int*)mmat->normalData)[i] = readBuff->ReadU32();
        }
    }
    if (!(type & 0x200)) {
        if (!(type & 1)) {
            for (i = 0; i < mmat->vertexNum; i++) {
                ((unsigned int*)mmat->colorData)[i] = readBuff->ReadU32();
            }
        }
        else {
            for (i = 0; i < mmat->vertexNum; i++) {
                readBuff->ReadU32();
            }
        }
    }
    if (!(type & 0x400)) {
        for (i = 0; i < mmat->vertexNum; i++) {
            ((unsigned int*)mmat->stData)[i] = readBuff->ReadU32();
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Mmat01__8ccStreamFP12ccModelChunkP11ccMmatChunkUsR14ccVertexMinMum);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Model()
{
    int c;
    ccChunkIndex* mmatIndex;
    ccVertexMinMum vmm;
    ccMmatChunk* mmat;
    ccModelChunk* chunk;
    short zoffs;
    unsigned short mmatNum;
    unsigned short flag;
    unsigned short mtype;
    float vertexScale;
    ccChunkIndex* index;
    index = &chunkIndex[readBuff->ReadU32()];
    vertexScale = readBuff->ReadFloat();
    mtype = readBuff->ReadU16();
    mmatNum = readBuff->ReadU16();
    flag = readBuff->ReadU16();
    zoffs = readBuff->ReadS16();
    readBuff->ReadU8();
    readBuff->ReadPadding(4);
    if (version < 0x100) {
        mtype &= 0xFF;
    }
    index->ccstag = 0x800;
    if (!mmatNum) {
        index->chunk = 0;
        return;
    }
    if (index->chunk && index->chunk != (ccChunkBasis*)4) {
        ccHalt();
    }
    chunk = (ccModelChunk*)ccMalloc(sizeof(ccModelChunk) + mmatNum * sizeof(ccMmatChunk));
    index->chunk = chunk;
    chunk->next = modelChunkRoot;
    modelChunkRoot = chunk;
    chunk->index = index;
    chunk->mmatNum = mmatNum;
    chunk->vertexScale = vertexScale;
    chunk->type = mtype;
    chunk->blendType = flag & 3;
    chunk->zoffs = zoffs;
    chunk->hitIndex = 0;
    chunk->objIndexTbl = 0;
    chunk->objIndexNum = 0;
    vmm.minz = vmm.miny = vmm.minx = 0x10000;
    vmm.maxz = vmm.maxy = vmm.maxx = -0x10000;
    for (mmat = chunk->mmat; mmat < chunk->mmat + mmatNum; mmat++) {
        if (chunk->type & 2) {
            mmatIndex = &chunkIndex[readBuff->ReadU32()];
            mmat->materialIndex = &chunkIndex[readBuff->ReadU32()];
            mmat->vertexNum = readBuff->ReadU32();
            mmat->boneNum = readBuff->ReadU32();
            mmat->offsetNum = readBuff->ReadU32();
            mmat->csBoneData = 0;
            mmat->csBoneSize = 0;
        }
        else if (chunk->type & 4) {
            mmatIndex = 0;
            mmat->materialIndex = &chunkIndex[readBuff->ReadU32()];
            mmat->vertexNum = readBuff->ReadU32();
            mmat->offsetNum = readBuff->ReadU32();
            mmat->boneNum = 0;
        }
        else {
            mmat->boneNum = 0;
            mmat->offsetNum = 0;
            mmat->csBoneData = 0;
            mmat->csBoneSize = 0;
            if (chunk->type & 8) {
                mmatIndex = 0;
                mmat->materialIndex = chunkIndex;
                mmat->vertexNum = 0;
            }
            else {
                mmatIndex = &chunkIndex[readBuff->ReadU32()];
                mmat->materialIndex = &chunkIndex[readBuff->ReadU32()];
                mmat->vertexNum = readBuff->ReadU32();
            }
        }
        if (mmatIndex) {
            mmatIndex->ccstag = 0;
            mmatIndex->chunk = 0;
        }
        if (mtype & 4) {
            Decode_Mmat02(chunk, mmat, chunk->type, vmm);
        }
        else if (chunk->type & 8) {
            DecodeShadowModel(mmat, index, readBuff, vmm);
        }
        else {
            Decode_Mmat01(chunk, mmat, chunk->type, vmm);
        }
    }
    if (mtype & 6) {
        c = -((vmm.maxx - vmm.minx) >> 1);
        vmm.minx = vmm.minx * 2 + c;
        vmm.maxx = vmm.maxx * 2 + c;
    }
    if (mtype & 6) {
        c = -((vmm.maxy - vmm.miny) >> 1);
        vmm.miny = vmm.miny * 2 + c;
        vmm.maxy = vmm.maxy * 2 + c;
    }
    if (mtype & 6) {
        c = -((vmm.maxz - vmm.minz) >> 1);
        vmm.minz = vmm.minz * 2 + c;
        vmm.maxz = vmm.maxz * 2 + c;
    }
    ccBbox_SetBox(&chunk->bbox, &vmm, chunk->vertexScale);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Model__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Anime()
{
    unsigned int* data;
    unsigned int frameMax;
    unsigned int size;
    ccAnmChunk* chunk;
    ccChunkIndex* index;
    index = &chunkIndex[readBuff->ReadU32()];
    frameMax = readBuff->ReadU32();
    size = readBuff->ReadU32();
    chunk = (ccAnmChunk*)ccMalloc(sizeof(ccAnmChunk) + size * 4);
    data = (unsigned int*)(chunk + 1);
    index->ccstag = 0x700;
    index->chunk = chunk;
    index->subst = 0;
    chunk->next = anmChunkRoot;
    anmChunkRoot = chunk;
    chunk->index = index;
    chunk->indexTbl = 0;
    chunk->indexNum = 0;
    chunk->parentTbl = 0;
    chunk->flag = 0;
    chunk->frameMax = frameMax;
    chunk->size = size;
    chunk->data = data;
    chunk->stream = this;
    chunk->ambient = 0x80000000;
    MakeAnimeIndex(chunk);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Anime__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Clump()
{
    int i;
    unsigned int objNum;
    ccClumpChunk* chunk;
    ccChunkIndex* index;
    index = &chunkIndex[readBuff->ReadU32()];
    objNum = readBuff->ReadU16();
    readBuff->ReadPadding(4);
    chunk = (ccClumpChunk*)ccMalloc(sizeof(ccClumpChunk) + objNum * sizeof(ccChunkIndex*));
    chunk->index = index;
    chunk->parentTbl = 0;
    chunk->objNum = objNum;
    chunk->objIndexTbl = (ccChunkIndex**)(chunk + 1);
    chunk->shadowCheckFlag = 1;
    for (i = 0; i < objNum; i++) {
        chunk->objIndexTbl[i] = &chunkIndex[readBuff->ReadU32()];
    }
    index->ccstag = 0x900;
    index->chunk = chunk;
    index->subst = 0;
    if (chunk->objIndexTbl[0]->ccstag == 0xE00) {
        chunk->index->chunk = 0;
        DelClumpChunk(chunk);
        return;
    }
    chunk->next = clumpChunkRoot;
    clumpChunkRoot = chunk;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Clump__8ccStreamFv);
#endif

void ccStream::Decode_Particle()
{
    ccPartChunk* chunk;
    CCSTRM_PARTICLE s[1];
    ccChunkIndex* index;
    ccChunkIndex* parent;
    readBuff->ReadStruct(s, sizeof(s));
    index = &chunkIndex[s->myID];
    parent = &chunkIndex[s->parentID];
    if (!index->chunk || (int)index->chunk == 4) {
        chunk = (ccPartChunk*)ccMalloc(sizeof(ccPartChunk));
        chunk->next = partChunkRoot;
        partChunkRoot = chunk;
        chunk->index = index;
        chunk->parentIndex = parent;
        index->chunk = chunk;
        index->ccstag = 0xD00;
    }
}

#ifdef NON_MATCHING
void ccStream::Decode_Shadow()
{
    ccShadowChunk* chunk;
    class S {
    public:
        CCSTRM_SHADOW shd;
    } s[1];
    ccChunkIndex* index;
    readBuff->ReadStruct(s, sizeof(s));
    index = &chunkIndex[s->shd.myID];
    if (s->shd.myID) {
        chunk = (ccShadowChunk*)index->chunk;
        if (!chunk || chunk == (ccShadowChunk*)4) {
            chunk = (ccShadowChunk*)ccMalloc(sizeof(ccShadowChunk));
            ((ccChunkBasis*)chunk)->index = index;
            index->ccstag = 0x1800;
            index->chunk = (ccChunkBasis*)chunk;
            chunk->pri = 0;
        }
    }
    else {
        if (!layerChunkTbl) {
            ccHalt();
        }
        chunk = layerChunkTbl->defaultShadowChunk;
    }
    chunk->buffx = s->shd.buffx;
    chunk->buffy = s->shd.buffy;
    chunk->buffw = s->shd.buffw;
    chunk->buffh = s->shd.buffh;
    chunk->zbuffx = s->shd.zbuffx;
    chunk->zbuffy = s->shd.zbuffy;
    chunk->multi = s->shd.multi;
    chunk->shift = s->shd.shift;
    chunk->length = s->shd.length;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Shadow__8ccStreamFv);
#endif

ccLayerChunkTbl::~ccLayerChunkTbl()
{
    if (defaultLayerChunk) {
        delete defaultLayerChunk;
    }
    if (defaultShadowChunk) {
        delete defaultShadowChunk;
    }
}

void ccStream::Decode_Morpher()
{
    ccMorpherChunk* chunk;
    ccChunkIndex* index;
    ccChunkIndex* model;
    unsigned int modelID;
    index = &chunkIndex[readBuff->ReadU32()];
    modelID = readBuff->ReadU32();
    model = modelID ? &chunkIndex[modelID] : 0;
    chunk = (ccMorpherChunk*)ccMalloc(sizeof(ccMorpherChunk));
    index->ccstag = 0x1900;
    index->chunk = chunk;
    chunk->index = index;
    chunk->modelIndex = model;
}

#ifdef NON_MATCHING
void ccStream::Decode_Layer()
{
    ccShadowChunk* shadowChunk;
    ccLayerChunk* layerChunk;
    int pri;
    unsigned int i;
    unsigned int dsnum;
    unsigned int snum;
    unsigned int dlnum;
    unsigned int lnum;
    class StreamLayer {
    public:
        unsigned char layerType;
        ccChunkIndex* layerIndex;
    }* sltbl;
    unsigned short layerNum;
    ccLayerChunkTbl* tbl;
    if (layerChunkTbl) {
        ccHalt();
    }
    layerNum = readBuff->ReadU16();
    readBuff->ReadPadding(4);
    sltbl = new StreamLayer[layerNum];
    lnum = 0;
    dlnum = 0;
    snum = 0;
    dsnum = 0;
    for (i = 0; i < layerNum; i++) {
        sltbl[i].layerType = readBuff->ReadU8();
        readBuff->ReadPadding(4);
        unsigned int id = readBuff->ReadU32();
        sltbl[i].layerIndex = id ? &chunkIndex[id] : 0;
        switch (sltbl[i].layerType) {
        case 0:
            if (!sltbl[i].layerIndex) {
                dlnum++;
            }
            lnum++;
            break;
        case 1:
            if (!sltbl[i].layerIndex) {
                dsnum++;
            }
            snum++;
            break;
        }
    }
    tbl = new ccLayerChunkTbl(lnum + 1 - dlnum, snum + 1 - dsnum);
    pri = 0;
    if (!dlnum) {
        tbl->defaultLayerChunk = new ccLayerChunk;
        tbl->defaultLayerChunk->pri = pri++;
    }
    if (!dsnum) {
        tbl->defaultShadowChunk = new ccShadowChunk;
        tbl->defaultShadowChunk->pri = pri++;
    }
    for (i = 0; i < layerNum; i++) {
        switch (sltbl[i].layerType) {
        case 0:
            if (sltbl[i].layerIndex) {
                layerChunk = new ccLayerChunk;
                sltbl[i].layerIndex->ccstag = 0x1700;
                sltbl[i].layerIndex->chunk = layerChunk;
            }
            else {
                layerChunk = new ccLayerChunk;
                tbl->defaultLayerChunk = layerChunk;
            }
            layerChunk->pri = pri;
            break;
        case 1:
            if (sltbl[i].layerIndex) {
                shadowChunk = (ccShadowChunk*)sltbl[i].layerIndex->chunk;
                if (!shadowChunk || shadowChunk == (ccShadowChunk*)4) {
                    shadowChunk = new ccShadowChunk;
                    sltbl[i].layerIndex->ccstag = 0x1800;
                    sltbl[i].layerIndex->chunk = (ccChunkBasis*)shadowChunk;
                }
            }
            else {
                shadowChunk = new ccShadowChunk;
                tbl->defaultShadowChunk = shadowChunk;
            }
            shadowChunk->pri = pri;
            break;
        }
        pri++;
    }
    layerChunkTbl = tbl;
    delete[] sltbl;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Layer__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Obj2()
{
    unsigned int succession;
    ccChunkIndex* index;
    ccChunkIndex* modifierIndex;
    ccChunkIndex* layerIndex;
    ccChunkIndex* slayerIndex;
    unsigned int id;
    index = &chunkIndex[readBuff->ReadU32()];
    succession = readBuff->ReadU32();
    id = readBuff->ReadU32();
    modifierIndex = id ? &chunkIndex[id] : 0;
    id = readBuff->ReadU32();
    layerIndex = id ? &chunkIndex[id] : 0;
    id = readBuff->ReadU32();
    slayerIndex = id ? &chunkIndex[id] : 0;
    switch (index->ccstag) {
    case 0x100: {
        ccObjChunk* chunk = (ccObjChunk*)index->chunk;
        chunk->succession = succession;
        chunk->modifierIndex = modifierIndex;
        chunk->layerIndex = layerIndex;
        chunk->slayerIndex = slayerIndex;
        break;
    }
    case 0xE00: {
        ccEffChunk* chunk = (ccEffChunk*)index->chunk;
        chunk->succession = succession;
        chunk->layerIndex = layerIndex;
        break;
    }
    case 0xA00: {
        ccExtObjChunk* chunk = (ccExtObjChunk*)index->chunk;
        chunk->succession = succession;
        chunk->modifierIndex = modifierIndex;
        chunk->layerIndex = layerIndex;
        chunk->slayerIndex = slayerIndex;
        break;
    }
    default: {
        ccObj2Chunk* chunk = new ccObj2Chunk;
        chunk->succession = succession;
        chunk->modifierIndex = modifierIndex;
        chunk->layerIndex = layerIndex;
        chunk->slayerIndex = slayerIndex;
        index->ccstag = 0x2000;
        index->chunk = chunk;
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Obj2__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Obj()
{
    ccObjChunk* chunk;
    ccObj2Chunk* obj2chunk;
    ccChunkIndex* slayerIndex;
    ccChunkIndex* layerIndex;
    ccChunkIndex* modifierIndex;
    unsigned int succession;
    ccChunkIndex* shadowIndex;
    ccChunkIndex* index;
    ccChunkIndex* parentIndex;
    ccChunkIndex* objectIndex;
    index = &chunkIndex[readBuff->ReadU32()];
    parentIndex = &chunkIndex[readBuff->ReadU32()];
    objectIndex = &chunkIndex[readBuff->ReadU32()];
    shadowIndex = 0;
    if (version >= 0x96) {
        unsigned int id = readBuff->ReadU32();
        if (id) {
            shadowIndex = &chunkIndex[id];
        }
    }
    succession = 0;
    modifierIndex = 0;
    layerIndex = 0;
    slayerIndex = 0;
    if (index->ccstag == 0x2000) {
        obj2chunk = (ccObj2Chunk*)index->chunk;
        modifierIndex = obj2chunk->modifierIndex;
        layerIndex = obj2chunk->layerIndex;
        slayerIndex = obj2chunk->slayerIndex;
        succession = obj2chunk->succession;
        delete obj2chunk;
    }
    chunk = (ccObjChunk*)ccMalloc(sizeof(ccObjChunk));
    chunk->next = objChunkRoot;
    objChunkRoot = chunk;
    index->ccstag = 0x100;
    index->chunk = chunk;
    chunk->index = index;
    chunk->succession = succession;
    chunk->modifierIndex = modifierIndex;
    chunk->layerIndex = layerIndex;
    chunk->slayerIndex = slayerIndex;
    chunk->parentIndex = parentIndex;
    chunk->modelIndex = objectIndex;
    chunk->shadowIndex = shadowIndex;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Obj__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_ExtObj()
{
    ccExtObjChunk* chunk;
    ccObj2Chunk* obj2chunk;
    ccChunkIndex* slayerIndex;
    ccChunkIndex* layerIndex;
    ccChunkIndex* modifierIndex;
    unsigned int succession;
    ccChunkIndex* index;
    ccChunkIndex* parentIndex;
    ccChunkIndex* objectIndex;
    index = &chunkIndex[readBuff->ReadU32()];
    parentIndex = &chunkIndex[readBuff->ReadU32()];
    objectIndex = &chunkIndex[readBuff->ReadU32()];
    succession = 0;
    modifierIndex = 0;
    layerIndex = 0;
    slayerIndex = 0;
    if (index->ccstag == 0x2000) {
        obj2chunk = (ccObj2Chunk*)index->chunk;
        modifierIndex = obj2chunk->modifierIndex;
        layerIndex = obj2chunk->layerIndex;
        slayerIndex = obj2chunk->slayerIndex;
        succession = obj2chunk->succession;
        delete obj2chunk;
    }
    chunk = (ccExtObjChunk*)ccMalloc(sizeof(ccExtObjChunk));
    chunk->next = extObjChunkRoot;
    extObjChunkRoot = chunk;
    index->ccstag = 0xA00;
    index->chunk = chunk;
    index->name[0] = 'E';
    index->name[1] = 'X';
    index->name[2] = 'T';
    chunk->index = index;
    chunk->succession = succession;
    chunk->modifierIndex = modifierIndex;
    chunk->layerIndex = layerIndex;
    chunk->slayerIndex = slayerIndex;
    chunk->parentIndex = parentIndex;
    chunk->objIndex = objectIndex;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_ExtObj__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Eff()
{
    int i;
    ccEffChunk* chunk;
    ccObj2Chunk* obj2chunk;
    ccChunkIndex* layerIndex;
    unsigned int succession;
    CCSTRM_EFF s[1];
    ccChunkIndex* index;
    ccChunkIndex* texIndex;
    readBuff->ReadStruct(s, sizeof(s));
    index = &chunkIndex[s->myID];
    texIndex = &chunkIndex[s->texID];
    succession = 0;
    layerIndex = 0;
    if (index->ccstag == 0x2000) {
        obj2chunk = (ccObj2Chunk*)index->chunk;
        layerIndex = obj2chunk->layerIndex;
        succession = obj2chunk->succession;
        delete obj2chunk;
    }
    chunk = (ccEffChunk*)ccMalloc(sizeof(ccEffChunk) + s->patNum * sizeof(ccEffUVPat));
    chunk->next = effChunkRoot;
    effChunkRoot = chunk;
    index->ccstag = 0xE00;
    index->chunk = chunk;
    chunk->index = index;
    chunk->succession = succession;
    chunk->layerIndex = layerIndex;
    chunk->texIndex = texIndex;
    chunk->flag = s->flag;
    chunk->zoffs = s->zoffs;
    chunk->patNum = s->patNum;
    chunk->x0 = s->x0;
    chunk->x1 = s->x1;
    chunk->y0 = s->y0;
    chunk->y1 = s->y1;
    chunk->wh = s->w + (s->h << 16);
    chunk->pat = (ccEffUVPat*)(chunk + 1);
    for (i = 0; i < s->patNum; i++) {
        chunk->pat[i].u = readBuff->ReadU16();
        chunk->pat[i].v = readBuff->ReadU16();
        chunk->pat[i].transparency = readBuff->ReadU16();
        readBuff->ReadPadding(4);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Eff__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Hit()
{
    int i;
    HIT_POLYGON* hitPolygon;
    HIT_OBJECT* hitObject;
    HIT_MODEL* hitModel;
    ccHitChunk* chunk;
    unsigned int vertexNum;
    class H {
    public:
        sceVu0FVECTOR v[3];
        float xmin;
        float ymin;
        float zmin;
        unsigned int color;
        float xmax;
        float ymax;
        float zmax;
    } h[1];
    CCSTRM_HIT s[1];
    ccChunkIndex* index;
    ccChunkIndex* modelIndex;
    readBuff->ReadStruct(s, sizeof(s));
    index = &chunkIndex[s->myID];
    modelIndex = &chunkIndex[s->parentID];
    if (s->hmatNum) {
        chunk = (ccHitChunk*)ccMalloc(sizeof(ccHitChunk));
        chunk->next = hitChunkRoot;
        hitChunkRoot = chunk;
        chunk->index = index;
        chunk->modelIndex = modelIndex;
        index->ccstag = 0xB00;
        index->chunk = chunk;
        h->v[0][3] = h->v[1][3] = h->v[2][3] = 0.0f;
        h->zmin = h->ymin = h->xmin = 16777216.0f;
        h->zmax = h->ymax = h->xmax = -16777216.0f;
        s->totalVertexNum /= 3;
        hitModel = (HIT_MODEL*)ccMalloc(sizeof(HIT_MODEL) + sizeof(HIT_OBJECT) + s->totalVertexNum * sizeof(HIT_POLYGON));
        hitObject = (HIT_OBJECT*)(hitModel + 1);
        hitPolygon = (HIT_POLYGON*)(hitObject + 1);
        for (i = 0; i < s->hmatNum; i++) {
            vertexNum = readBuff->ReadU32();
            h->color = readBuff->ReadU32();
            vertexNum /= 3;
            for (int j = 0; j < vertexNum; j++) {
                h->v[0][0] = readBuff->ReadFloat();
                h->v[0][1] = readBuff->ReadFloat();
                h->v[0][2] = readBuff->ReadFloat();
                h->v[1][0] = readBuff->ReadFloat();
                h->v[1][1] = readBuff->ReadFloat();
                h->v[1][2] = readBuff->ReadFloat();
                h->v[2][0] = readBuff->ReadFloat();
                h->v[2][1] = readBuff->ReadFloat();
                h->v[2][2] = readBuff->ReadFloat();
                ccSetHitData(&hitPolygon[j], h->v, 3, h->color);
                if (!(h->xmin <= hitPolygon[j].xmin)) {
                    h->xmin = hitPolygon[j].xmin;
                }
                if (!(h->ymin <= hitPolygon[j].ymin)) {
                    h->ymin = hitPolygon[j].ymin;
                }
                if (!(h->zmin <= hitPolygon[j].zmin)) {
                    h->zmin = hitPolygon[j].zmin;
                }
                if (h->xmax < hitPolygon[j].xmax) {
                    h->xmax = hitPolygon[j].xmax;
                }
                if (h->ymax < hitPolygon[j].ymax) {
                    h->ymax = hitPolygon[j].ymax;
                }
                if (h->zmax < hitPolygon[j].zmax) {
                    h->zmax = hitPolygon[j].zmax;
                }
            }
            for (int j = 0; j < vertexNum; j++) {
                h->v[0][0] = readBuff->ReadFloat();
                h->v[0][1] = readBuff->ReadFloat();
                h->v[0][2] = readBuff->ReadFloat();
                h->v[1][0] = readBuff->ReadFloat();
                h->v[1][1] = readBuff->ReadFloat();
                h->v[1][2] = readBuff->ReadFloat();
                h->v[2][0] = readBuff->ReadFloat();
                h->v[2][1] = readBuff->ReadFloat();
                h->v[2][2] = readBuff->ReadFloat();
            }
            hitPolygon += vertexNum;
        }
        chunk->hitModel = hitModel;
        hitObject->xmin = h->xmin;
        hitObject->ymin = h->ymin;
        hitObject->zmin = h->zmin;
        hitObject->dummy = 0.0f;
        hitObject->xmax = h->xmax;
        hitObject->ymax = h->ymax;
        hitObject->zmax = h->zmax;
        hitObject->polygonNum = s->totalVertexNum;
        hitModel->xmin = h->xmin;
        hitModel->ymin = h->ymin;
        hitModel->zmin = h->zmin;
        hitModel->dummy = 0.0f;
        hitModel->xmax = h->xmax;
        hitModel->ymax = h->ymax;
        hitModel->zmax = h->zmax;
        hitModel->objectNum = 1;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Hit__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Material()
{
    ccMaterialChunk* chunk;
    ccChunkIndex* index;
    ccChunkIndex* tex;
    float transparency;
    unsigned short cropU;
    unsigned short cropV;
    index = &chunkIndex[readBuff->ReadU32()];
    tex = &chunkIndex[readBuff->ReadU32()];
    transparency = readBuff->ReadFloat();
    cropU = readBuff->ReadU16();
    cropV = readBuff->ReadU16();
    if (!index->chunk || index->chunk == (ccChunkBasis*)4) {
        chunk = (ccMaterialChunk*)ccMalloc(sizeof(ccMaterialChunk));
        chunk->next = materialChunkRoot;
        materialChunkRoot = chunk;
        chunk->index = index;
        chunk->texIndex = tex;
        chunk->transparency = transparency;
        chunk->cropU = cropU;
        chunk->cropV = cropV;
        index->ccstag = 0x200;
        index->chunk = chunk;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Material__8ccStreamFv);
#endif

void ccStream::Decode_Camera()
{
    ccChunkIndex* index;
    ccCamChunk* chunk;
    index = &chunkIndex[readBuff->ReadU32()];
    chunk = (ccCamChunk*)ccMalloc(sizeof(ccCamChunk));
    chunk->next = camChunkRoot;
    camChunkRoot = chunk;
    chunk->index = index;
    index->ccstag = 0x500;
    index->chunk = chunk;
}

#ifdef NON_MATCHING
void ccStream::Decode_Light()
{
    ccChunkIndex* index;
    short type;
    ccLightChunk* chunk;
    index = &chunkIndex[readBuff->ReadU32()];
    type = readBuff->ReadS16();
    readBuff->ReadPadding(4);
    chunk = (ccLightChunk*)ccMalloc(sizeof(ccLightChunk));
    chunk->next = lightChunkRoot;
    lightChunkRoot = chunk;
    chunk->index = index;
    chunk->type = type;
    index->chunk = chunk;
    index->ccstag = 0x600;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Light__8ccStreamFv);
#endif

void ccStream::Decode_DummyPos()
{
    ccDummyPosChunk* chunk;
    CCSTRM_DUMMY_POS s[1];
    ccChunkIndex* index;
    readBuff->ReadStruct(s, sizeof(s));
    index = &chunkIndex[s->myID];
    if (!index->chunk || (int)index->chunk == 4) {
        chunk = (ccDummyPosChunk*)ccMalloc(sizeof(ccDummyPosChunk));
        chunk->next = dummyPointChunkRoot;
        dummyPointChunkRoot = chunk;
        chunk->index = index;
        chunk->pos[0] = s->x;
        chunk->pos[1] = s->y;
        chunk->pos[2] = s->z;
        chunk->pos[3] = 1.0f;
        index->ccstag = 0x1300;
        index->chunk = chunk;
    }
}

void ccStream::Decode_DummyPosRot()
{
    ccDummyPosRotChunk* chunk;
    CCSTRM_DUMMY_POSROT s[1];
    ccChunkIndex* index;
    readBuff->ReadStruct(s, sizeof(s));
    index = &chunkIndex[s->myID];
    if (!index->chunk || (int)index->chunk == 4) {
        chunk = (ccDummyPosRotChunk*)ccMalloc(sizeof(ccDummyPosRotChunk));
        chunk->next = dummyPosRotChunkRoot;
        dummyPosRotChunkRoot = chunk;
        chunk->index = index;
        chunk->pos[0] = s->tx;
        chunk->pos[1] = s->ty;
        chunk->pos[2] = s->tz;
        chunk->pos[3] = 1.0f;
        chunk->rot[0] = 3.1415927f * s->rx / 180.0f;
        chunk->rot[1] = 3.1415927f * s->ry / 180.0f;
        chunk->rot[2] = 3.1415927f * s->rz / 180.0f;
        chunk->rot[3] = 0.0f;
        index->chunk = chunk;
        index->ccstag = 0x1400;
    }
}

#ifdef NON_MATCHING
void ccStream::Decode_Clut()
{
    unsigned int alpha;
    unsigned int d;
    int f;
    unsigned int i;
    ccChunkIndex* bltIndex;
    class S {
    public:
        ccBltData* bltData;
        ccClutChunkDesc desc;
        unsigned short w;
        unsigned short h;
        unsigned int dataSize;
        unsigned int* dataAdrs;
    } s[1];
    ccChunkIndex* index;
    ccClutChunk* chunk;
    s->desc.pos.y = 0;
    s->desc.pos.x = 0;
    bltIndex = 0;
    index = &chunkIndex[readBuff->ReadU32()];
    if (version >= 0x92) {
        bltIndex = &chunkIndex[readBuff->ReadU32()];
    }
    if (version >= 0x90) {
        s->desc.flag = readBuff->ReadU8();
        s->desc.cpsm = readBuff->ReadU8();
        readBuff->ReadU8();
        readBuff->ReadU8();
        s->desc.pos.x = readBuff->ReadU16();
        s->desc.pos.y = readBuff->ReadU16();
        s->dataSize = readBuff->ReadU32();
    }
    if (s->dataSize > 16) {
        s->desc.psm = 0x13;
        s->w = 16;
        s->h = 16;
    }
    else {
        s->desc.psm = 0x14;
        s->w = 8;
        s->h = 2;
    }
    f = 0;
    if (!(s->desc.pos.x | s->desc.pos.y) || s->desc.pos.x < 0x300) {
        f = 1;
    }
    if (f) {
        s->desc.pos.x = 0x380;
        s->desc.pos.y = 0x3E0;
        s->desc.flag |= 1;
    }
    if (index->chunk && index->chunk != (ccChunkBasis*)4) {
        for (i = 0; i < s->dataSize; i++) {
            readBuff->ReadU32();
        }
        return;
    }
    chunk = new ccClutChunk(index, &s->desc);
    chunk->next = clutChunkRoot;
    clutChunkRoot = chunk;
    index->chunk = chunk;
    index->ccstag = 0x400;
    s->dataAdrs = chunk->bltData ? (unsigned int*)chunk->bltData->dataAdrs : 0;
    alpha = 0;
    if (s->desc.psm == 0x13) {
        for (i = 0; i < s->dataSize; i++) {
            d = readBuff->ReadU32();
            alpha |= d & 0xFF000000;
            s->dataAdrs[clut256Tbl[i]] = d;
        }
    }
    else {
        for (i = 0; i < s->dataSize; i++) {
            d = readBuff->ReadU32();
            alpha |= d & 0xFF000000;
            s->dataAdrs[i] = d;
        }
    }
    s->desc.flag |= (alpha & 0x7F000000) ? 4 : 0;
    if (!(s->desc.flag & 1)) {
        chunk->bltData->LoadData();
        chunk->DelBltData();
    }
    chunk->flag = s->desc.flag;
    if (bltIndex && bltIndex->name[0]) {
        chunk->AddBltGrp(bltIndex);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Clut__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Texture()
{
    int f;
    unsigned int* dp;
    unsigned int size;
    int j;
    unsigned int alpha;
    unsigned int dataSize;
    unsigned short h;
    unsigned short w;
    unsigned int i;
    ccChunkIndex* bltIndex;
    class S {
    public:
        ccTexChunkDesc desc;
        ccBltData* bltData;
        u_long128* dataAdrs;
        unsigned int dataSize;
        unsigned short w;
        unsigned short h;
    } s[1];
    static const short warnPos[4][2] = { { 0x380, 0 }, { 0x3C0, 0 }, { 0x3C0, 0x200 }, { 0x3C0, 0x300 } };
    ccChunkIndex* index;
    ccChunkIndex* clutIndex;
    ccTexChunk* chunk;
    bltIndex = 0;
    index = &chunkIndex[readBuff->ReadU32()];
    clutIndex = &chunkIndex[readBuff->ReadU32()];
    if (version >= 0x92) {
        bltIndex = &chunkIndex[readBuff->ReadU32()];
    }
    s->desc.flag = readBuff->ReadU8();
    s->desc.psm = readBuff->ReadU8();
    if (version >= 0x90) {
        s->desc.mipmap = readBuff->ReadU8();
        s->desc.aref = readBuff->ReadU8();
        s->desc.tw = readBuff->ReadU8();
        s->desc.th = readBuff->ReadU8();
        readBuff->ReadPadding(4);
    }
    s->dataSize = 0;
    for (i = 0; i <= s->desc.mipmap; i++) {
        s->desc.pos[i].x = 0;
        s->desc.pos[i].y = 0;
        w = 1 << s->desc.tw;
        h = 1 << s->desc.th;
        s->dataSize += ccGetTexTransSize(s->desc.psm, w, h) * 4;
    }
    if (index->chunk && index->chunk != (ccChunkBasis*)4) {
        for (i = 0; i < s->dataSize; i++) {
            readBuff->ReadU32();
        }
        return;
    }
    chunk = new ccTexChunk(index, clutIndex, &s->desc);
    chunk->next = texChunkRoot;
    texChunkRoot = chunk;
    index->chunk = chunk;
    index->ccstag = 0x300;
    alpha = 0;
    for (j = 0; j <= s->desc.mipmap; j++) {
        dp = chunk->bltData ? (unsigned int*)chunk->bltData[j].dataAdrs : 0;
        s->desc.pos[j].x = readBuff->ReadU16();
        s->desc.pos[j].y = readBuff->ReadU16();
        size = readBuff->ReadU32();
        while (size) {
            dataSize = readBuff->ReadU32();
            *dp++ = dataSize;
            size--;
            alpha |= dataSize >> 24;
        }
    }
    if (!clutIndex) {
        if (!(alpha & 0x7F)) {
            s->desc.flag |= 4;
        }
    }
    for (i = 0; i <= s->desc.mipmap; i++) {
        f = 0;
        if (!(s->desc.pos[i].x | s->desc.pos[i].y) || s->desc.pos[i].x < 0x300) {
            f = 1;
        }
        if (f) {
            s->desc.pos[i].x = warnPos[i][0];
            s->desc.pos[i].y = warnPos[i][1];
            s->desc.flag |= 1;
            chunk->SetBuffAdrs(s->desc.pos);
        }
    }
    chunk->SetBuffAdrs(s->desc.pos);
    if (!(s->desc.flag & 1)) {
        for (j = 0; j <= chunk->mipmap; j++) {
            chunk->bltData[j].LoadData();
        }
        chunk->DelBltData();
    }
    chunk->flag = s->desc.flag;
    if (bltIndex && bltIndex->name[0]) {
        chunk->AddBltGrp(bltIndex);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Texture__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::Decode_Pcm()
{
    unsigned int* adrs;
    int j;
    int i;
    class S {
    public:
        CCSTRM_PCM setPcm;
    } s;
    ccPcmSound* pcm;
    readBuff->ReadStruct(&s, sizeof(s));
    state |= 0x80;
    pcm = ccPcmSound::active;
    if (pcm) {
        pcm->NextData();
        pcmTransStream = this;
    }
    for (i = 0; i < s.setPcm.dataNum; i++) {
        adrs = 0;
        if (pcm) {
            adrs = (unsigned int*)pcm->GetWriteBlock();
        }
        if (adrs) {
            for (j = 0; j < s.setPcm.dataSize; j++) {
                *adrs++ = readBuff->ReadU32();
            }
            pcm->SetWriteBlock();
        }
        else {
            for (j = 0; j < s.setPcm.dataSize; j++) {
                readBuff->ReadU32();
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Decode_Pcm__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeFrameSection()
{
    int add;
    unsigned int decf;
    unsigned int nowf;
    noteRoot->DelAll();
    noteRoot = 0;
    if (ctrl & 0x20) {
        ctrl &= ~0x20;
        if (frameOffsetTbl) {
            readBuff->SetReadPointer((void*)frameOffsetTbl[0]);
            if (frameSpd != 256) {
                drawLayerList->SetTransparency(0.0f);
            }
            frameNow = 1;
            DecodeFrameChunk(0, 1, 0);
        }
    }
    else {
        nowf = frameNow;
        add = 0;
        if ((ctrl & 4) || !(ctrl & 1)) {
            if (ctrl & 4) {
                ctrl &= ~4;
            }
            frameCnt += frameSpd;
            add = frameCnt >> 8;
            frameCnt = (signed char)frameCnt;
        }
        if (add >= 0) {
            decf = nowf + add;
            if (decf > frameEnd) {
                ctrl |= 1;
                decf = frameEnd;
            }
            if (decf != nowf) {
                if (frameOffsetTbl) {
                    unsigned int i;
                    for (i = decf; i > nowf; i--) {
                        if (frameOffsetTbl[i]) {
                            readBuff->SetReadPointer((void*)frameOffsetTbl[i]);
                            break;
                        }
                    }
                }
                if (frameSpd != 256) {
                    drawLayerList->SetTransparency(0.0f);
                }
                frameNow = decf;
                switch (DecodeFrameChunk(nowf, decf, 0)) {
                case (unsigned int)-1:
                    state |= 4;
                    state |= 0x10;
                    break;
                case (unsigned int)-2:
                    state |= 4;
                    state |= 0x10;
                    ResetScene();
                    break;
                }
            }
        }
        else {
            if (nowf < (unsigned int)(1 - add)) {
                decf = 1;
                ctrl |= 1;
            }
            else {
                decf = nowf + add;
            }
            if (decf < nowf && frameOffsetTbl) {
                unsigned int i;
                for (i = decf; !frameOffsetTbl[i]; i--) {
                }
                readBuff->SetReadPointer((void*)frameOffsetTbl[i]);
                if (frameSpd != 256) {
                    drawLayerList->SetTransparency(0.0f);
                }
                frameNow = decf;
                DecodeFrameChunk(i, decf, 0);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeFrameSection__8ccStreamFv);
#endif

#ifdef NON_MATCHING
unsigned int ccStream::DecodeFrameChunk(unsigned int nowf, unsigned int decf, int over)
{
    unsigned short fchunk;
    unsigned int dp;
    int oberCheckSave;
    oberCheckSave = overCheck;
    overCheck = over;
    if (readBuff) {
        readBuff->overCheck = over;
    }
    while (nowf <= decf) {
        dp = (unsigned int)readBuff->GetReadPointer();
        fchunk = readBuff->ReadU16();
        readBuff->ReadPadding(4);
        readBuff->ReadU32();
        switch (fchunk) {
        case 0x1901:
            DecodeF_Morpher();
            break;
        case 0x201:
            DecodeF_Material();
            break;
        case 0x1801:
            DecodeF_Shadow();
            break;
        case 0x101:
            DecodeF_Obj();
            break;
        case 0x802:
            DecodeF_ModelVertex();
            break;
        case 0x803:
            DecodeF_ModelNormal();
            break;
        case 0x502:
            DecodeF_Camera();
            break;
        case 0x601:
            DecodeF_Ambient();
            break;
        case 0x602:
            DecodeF_DistantLight();
            break;
        case 0x604:
            DecodeF_DirectLight();
            break;
        case 0x606:
            DecodeF_SpotLight();
            break;
        case 0x608:
            DecodeF_OmniLight();
            break;
        case 0x2201:
            DecodeF_Pcm();
            break;
        case 0x108:
            DecodeF_Note(nowf);
            break;
        case 0xFF01: {
            unsigned int* tbl = frameOffsetTbl;
            nowf = DecodeF_Top();
            if (tbl && nowf < frameMax) {
                tbl[nowf] = dp;
            }
            break;
        }
        case 5:
            Decode_Frame();
            break;
        default:
            ccHalt();
            break;
        }
    }
    overCheck = oberCheckSave;
    if (readBuff) {
        readBuff->overCheck = oberCheckSave;
    }
    return nowf;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeFrameChunk__8ccStreamFUiUii);
#endif

void ccStream::Decode_Frame()
{
    frameEnd = readBuff->ReadU32() - 1;
}

unsigned int ccStream::DecodeF_Top()
{
    unsigned int frame;
    frame = readBuff->ReadU32();
    return frame;
}

#ifdef NON_MATCHING
void ccStream::DecodeF_Pcm()
{
    unsigned int* adrs;
    int j;
    int i;
    class S {
    public:
        CCSTRM_FSET_PCM fsetPcm;
    } s;
    ccPcmSound* pcm;
    readBuff->ReadStruct(&s, sizeof(s));
    pcm = ccPcmSound::active;
    for (i = 0; i < s.fsetPcm.dataNum; i++) {
        adrs = 0;
        if ((!pcmTransStream || pcmTransStream == this) && pcm) {
            adrs = (unsigned int*)pcm->GetWriteBlock();
        }
        if (adrs) {
            for (j = 0; j < s.fsetPcm.dataSize; j++) {
                *adrs++ = readBuff->ReadU32();
            }
            pcm->SetWriteBlock();
        }
        else {
            for (j = 0; j < s.fsetPcm.dataSize; j++) {
                readBuff->ReadU32();
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_Pcm__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeF_Material()
{
    int i;
    unsigned int flag;
    unsigned int myID;
    ccMaterial* material;
    ccAnmModifyMat* mma;
    float u;
    float v;
    short cropU;
    short cropV;
    myID = readBuff->ReadU32();
    flag = readBuff->ReadU32();
    if (!(flag & 2)) {
        u = readBuff->ReadFloat();
    }
    if (!(flag & 2)) {
        v = readBuff->ReadFloat();
    }
    cropU = (int)(4096.0f * u);
    cropV = (int)(4096.0f * v);
    mma = anmIndex ? (ccAnmModifyMat*)anmIndex[myID].subst : 0;
    if (mma) {
        for (i = 0; i < mma->substNum; i++) {
            material = mma->substTbl[i];
            material->u = cropU - material->chunk->cropU;
            material->v = cropV - material->chunk->cropV;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_Material__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeF_Morpher()
{
    ccModel* targetModel;
    int num;
    ccMorpher* morpher;
    int tnum;
    int i;
    class S {
    public:
        CCSTRM_FSET_MORPHER f;
        CCSTRM_FSET_MORPHER_TBL t;
    } s[1];
    readBuff->ReadStruct(&s->f, sizeof(s->f));
    tnum = s->f.targetNum;
    morpher = anmIndex ? (ccMorpher*)anmIndex[s->f.myID].subst : 0;
    if (morpher) {
        num = 0;
        for (i = 0; i < tnum; i++) {
            readBuff->ReadStruct(&s->t, sizeof(s->t));
            targetModel = anmIndex ? (ccModel*)anmIndex[s->t.targetID].subst : 0;
            if (targetModel) {
                morpher->SetTarget(targetModel, s->t.blendRate, num++);
            }
        }
        morpher->SetTargetNum(num);
    }
    else {
        for (i = 0; i < tnum; i++) {
            readBuff->ReadStruct(&s->t, sizeof(s->t));
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_Morpher__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeF_Shadow()
{
    ccStreamShadow* shadow;
    class S {
    public:
        CCSTRM_FSET_SHADOW f;
        sceVu0FMATRIX m;
        sceVu0FVECTOR rot;
        sceVu0FVECTOR vec;
        float tp;
    } s[1];
    readBuff->ReadStruct(&s->f, sizeof(s->f));
    shadow = anmIndex ? (ccStreamShadow*)anmIndex[s->f.myID].subst : 0;
    if (!shadow) {
        shadow = defaultShadow;
    }
    if (shadow) {
        s->rot[0] = (3.1415927f * s->f.rx) / 180.0f;
        s->rot[1] = (3.1415927f * s->f.ry) / 180.0f;
        s->rot[2] = (3.1415927f * s->f.rz) / 180.0f;
        s->vec[0] = 0.0f;
        s->vec[2] = -1.0f;
        s->vec[1] = 0.0f;
        sceVu0UnitMatrix(s->m);
        sceVu0RotMatrix(s->m, s->m, s->rot);
        sceVu0ApplyMatrix(shadow->dirc, s->m, s->vec);
        shadow->alpha = s->f.transparency;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_Shadow__8ccStreamFv);
#endif

inline void ccCoord::SetTransparency(float t)
{
    localtp = t;
    if (flag & 1) {
        flag |= 4;
    }
    else {
        worldtp = t;
    }
}

#ifdef NON_MATCHING
void ccStream::DecodeF_Obj()
{
    ccEffObj* eff;
    ccObj* obj;
    ccCoord* coord;
    CCSTRM_FSET_OBJ s[1];
    class S2 {
    public:
        sceVu0FVECTOR pos;
        sceVu0FVECTOR rot;
        sceVu0FVECTOR scale;
    } s2[1];
    readBuff->ReadStruct(s, sizeof(s));
    coord = anmIndex ? (ccCoord*)anmIndex[s->myID].subst : 0;
    if (coord) {
        s2->pos[0] = s->tx;
        s2->pos[1] = s->ty;
        s2->pos[2] = s->tz;
        s2->pos[3] = 1.0f;
        s2->rot[0] = (3.1415927f * s->rx) / 180.0f;
        s2->rot[1] = (3.1415927f * s->ry) / 180.0f;
        s2->rot[2] = (3.1415927f * s->rz) / 180.0f;
        s2->rot[3] = 0.0f;
        s2->scale[0] = s->sx;
        s2->scale[1] = s->sy;
        s2->scale[3] = 1.0f;
        s2->scale[2] = s->sz;
        if (s->transparency < 0.0f) {
            s->transparency = 0.0f;
        }
        else if (!(s->transparency <= 1.0f)) {
            s->transparency = 1.0f;
        }
        switch (coord->ccstag) {
        case 0x100:
            obj = (ccObj*)coord;
            if (obj->partFlag & 1) {
                if (s2->pos[0] != 0.0f || s2->pos[1] != 0.0f || s2->pos[2] != 0.0f) {
                    obj->dispSW = (s->dispSW & 1) | 2;
                }
                else {
                    obj->dispSW = s->dispSW & 1;
                }
            }
            else {
                obj->dispSW = (s->dispSW & 1) | 2;
            }
            obj->SetMatrix_PosRotZYXScale(s2->pos, s2->rot, s2->scale);
            obj->SetTransparency(s->transparency);
            break;
        case 0xE00:
            eff = (ccEffObj*)coord;
            if ((eff->partFlag & 1) && !eff->CheckAnimate()) {
                if (s2->pos[0] != 0.0f || s2->pos[1] != 0.0f || s2->pos[2] != 0.0f) {
                    eff->StartAnm();
                }
            }
            else if (eff->localtp == 0.0f && s->transparency != 0.0f) {
                eff->StartAnm();
            }
            eff->Animate(1);
            sceVu0UnitMatrix(eff->matrix);
            sceVu0TransMatrix(eff->matrix, eff->matrix, s2->pos);
            eff->matCalcSW = 1;
            eff->SetTransparency(s->transparency);
            eff->eff.transparency = s->transparency;
            eff->eff.rotate = s2->rot[2];
            eff->eff.scaleX = s2->scale[0];
            eff->eff.scaleY = s2->scale[1];
            break;
        case 0xD00:
            coord->SetMatrix_PosRotZYXScale(s2->pos, s2->rot, s2->scale);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_Obj__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeF_Camera()
{
    sceVu0FVECTOR rot;
    sceVu0FVECTOR pos;
    unsigned int flag;
    unsigned int myID;
    ccCam* cam;
    myID = readBuff->ReadU32();
    flag = readBuff->ReadU32();
    cam = anmIndex ? (ccCam*)anmIndex[myID].subst : 0;
    if (cam) {
        if (!(flag & 1)) {
            if (!(flag & 2)) {
                pos[0] = readBuff->ReadFloat();
            }
            if (!(flag & 4)) {
                pos[1] = readBuff->ReadFloat();
            }
            if (!(flag & 8)) {
                pos[2] = readBuff->ReadFloat();
            }
            if (!(flag & 16)) {
                rot[0] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
            }
            if (!(flag & 32)) {
                rot[1] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
            }
            if (!(flag & 64)) {
                rot[2] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
            }
            if (!(flag & 0x80)) {
                rot[3] = readBuff->ReadFloat();
            }
            if (!(flag & 0x100)) {
                cam->viewRange = readBuff->ReadFloat();
            }
            cptr = cam;
            cam->SetMatrix_PosRotXYZ(pos, rot);
            sceVu0CopyVector(camPos, pos);
            sceVu0CopyVector(camRot, rot);
        }
    }
    else {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_Camera__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeF_Ambient()
{
    struct S {
        int ivec[4];
        sceVu0FVECTOR fvec;
        unsigned int rgb;
    };
    S s[1];
    s->rgb = readBuff->ReadU32();
    s->ivec[0] = s->rgb & 0xFF;
    s->ivec[1] = (s->rgb >> 8) & 0xFF;
    s->ivec[3] = 0;
    s->ivec[2] = (s->rgb >> 16) & 0xFF;
    sceVu0ITOF0Vector(s->fvec, s->ivec);
    sceVu0MulVector(ambient, s->fvec, col255to1Vector);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_Ambient__8ccStreamFv);
#endif

void ccStream::DecodeF_DistantLight()
{
    ccDistantLight* light;
    class S {
    public:
        unsigned int myID;
        unsigned int flag;
        sceVu0FVECTOR rot;
        unsigned int color;
        float intensity;
    } s[1];
    s->myID = readBuff->ReadU32();
    s->flag = readBuff->ReadU32();
    light = anmIndex ? (ccDistantLight*)anmIndex[s->myID].subst : 0;
    if (light) {
        s->rot[0] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
        s->rot[1] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
        s->rot[2] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
        s->color = readBuff->ReadU32();
        light->SetMatrix_RotZYX(s->rot);
        ccSetColor(light->color, s->color, 1.0f);
        if (s->flag & 0x20) {
            s->intensity = readBuff->ReadFloat();
            light->intensity = s->intensity;
        }
    }
    else {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadU32();
        if (s->flag & 0x20) {
            readBuff->ReadFloat();
        }
    }
}

#ifdef NON_MATCHING
void ccStream::DecodeF_DirectLight()
{
    ccDirectLight* light;
    class S {
    public:
        unsigned int myID;
        unsigned int flag;
        sceVu0FVECTOR trans;
        sceVu0FVECTOR rot;
        unsigned int color;
        float intensity;
        float farDownStart;
        float farDownEnd;
        float hotSpot;
        float fallOff;
    } s[1];
    s->myID = readBuff->ReadU32();
    s->flag = readBuff->ReadU32();
    light = anmIndex ? (ccDirectLight*)anmIndex[s->myID].subst : 0;
    if (light) {
        s->trans[0] = readBuff->ReadFloat();
        s->trans[1] = readBuff->ReadFloat();
        s->trans[2] = readBuff->ReadFloat();
        s->trans[3] = 1.0f;
        s->rot[0] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
        s->rot[1] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
        s->rot[2] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
        s->color = readBuff->ReadU32();
        s->intensity = readBuff->ReadFloat();
        s->hotSpot = readBuff->ReadFloat();
        s->fallOff = readBuff->ReadFloat();
        s->farDownStart = readBuff->ReadFloat();
        s->farDownEnd = readBuff->ReadFloat();
        ccSetColor(light->color, s->color, 1.0f);
        light->intensity = s->intensity;
        light->SetMatrix_PosRotZYX(s->trans, s->rot);
        light->farDownStart = s->farDownStart;
        light->farDownEnd = s->farDownEnd;
        light->hotSpot = s->hotSpot;
        light->fallOff = s->fallOff;
        light->fallOff2 = s->fallOff * s->fallOff;
    }
    else {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadU32();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_DirectLight__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeF_SpotLight()
{
    ccSpotLight* light;
    class S {
    public:
        unsigned int myID;
        unsigned int flag;
        sceVu0FVECTOR trans;
        sceVu0FVECTOR rot;
        unsigned int color;
        float intensity;
        float farDownStart;
        float farDownEnd;
        float hotSpot;
        float fallOff;
    } s[1];
    s->myID = readBuff->ReadU32();
    s->flag = readBuff->ReadU32();
    light = anmIndex ? (ccSpotLight*)anmIndex[s->myID].subst : 0;
    if (light) {
        s->trans[0] = readBuff->ReadFloat();
        s->trans[1] = readBuff->ReadFloat();
        s->trans[2] = readBuff->ReadFloat();
        s->trans[3] = 1.0f;
        s->rot[0] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
        s->rot[1] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
        s->rot[2] = (3.1415927f * readBuff->ReadFloat()) / 180.0f;
        s->color = readBuff->ReadU32();
        s->intensity = readBuff->ReadFloat();
        s->hotSpot = ((3.1415927f * readBuff->ReadFloat()) / 180.0f) / 2.0f;
        s->fallOff = ((3.1415927f * readBuff->ReadFloat()) / 180.0f) / 2.0f;
        s->farDownStart = readBuff->ReadFloat();
        s->farDownEnd = readBuff->ReadFloat();
        light->SetMatrix_PosRotZYX(s->trans, s->rot);
        ccSetColor(light->color, s->color, 1.0f);
        light->intensity = s->intensity;
        light->hotSpot = s->hotSpot;
        light->hotSpotTan = tanf(s->hotSpot);
        light->fallOff = s->fallOff;
        light->fallOffTan = tanf(s->fallOff);
        light->farDownStart = s->farDownStart;
        light->farDownEnd = s->farDownEnd;
    }
    else {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadU32();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_SpotLight__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeF_OmniLight()
{
    ccOmniLight* light;
    class S {
    public:
        unsigned int myID;
        unsigned int flag;
        sceVu0FVECTOR trans;
        unsigned int color;
        float intensity;
        float farDownStart;
        float farDownEnd;
    } s[1];
    s->myID = readBuff->ReadU32();
    s->flag = readBuff->ReadU32();
    light = anmIndex ? (ccOmniLight*)anmIndex[s->myID].subst : 0;
    if (light) {
        s->trans[0] = readBuff->ReadFloat();
        s->trans[1] = readBuff->ReadFloat();
        s->trans[2] = readBuff->ReadFloat();
        s->trans[3] = 1.0f;
        s->color = readBuff->ReadU32();
        s->intensity = readBuff->ReadFloat();
        s->farDownStart = readBuff->ReadFloat();
        s->farDownEnd = readBuff->ReadFloat();
        sceVu0UnitMatrix(light->matrix);
        sceVu0TransMatrix(light->matrix, light->matrix, s->trans);
        light->matCalcSW = 1;
        ccSetColor(light->color, s->color, 1.0f);
        light->intensity = s->intensity;
        light->farDownStart = s->farDownStart;
        light->farDownEnd = s->farDownEnd;
        light->farDownEnd2 = s->farDownEnd * s->farDownEnd;
    }
    else {
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadU32();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
        readBuff->ReadFloat();
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_OmniLight__8ccStreamFv);
#endif

void ccStream::DecodeF_Note(unsigned int time)
{
    ccAnmNote* note;
    unsigned int index;
    unsigned int event;
    unsigned int param;
    index = readBuff->ReadU32();
    event = readBuff->ReadU32();
    param = readBuff->ReadU32();
    note = new ccAnmNote;
    note->event = event;
    note->param = param;
    note->coord = anmIndex ? (ccCoord*)anmIndex[index].subst : 0;
    note->ccstag = anmIndex ? anmIndex[index].ccstag : 0;
    note->time = time;
    if (anm) {
        note->next = anm->noteRoot;
        anm->noteRoot = note;
    }
    else {
        note->next = noteRoot;
        noteRoot = note;
    }
}

#ifdef NON_MATCHING
void ccStream::DecodeF_ModelVertex()
{
    ccMmat* mmat;
    ccModel* model;
    ccCoord* coord;
    unsigned int j;
    unsigned int i;
    unsigned int vertexNum;
    unsigned int mmatNum;
    unsigned int myID;
    myID = readBuff->ReadU32();
    mmatNum = readBuff->ReadU32();
    coord = anmIndex ? (ccCoord*)anmIndex[myID].subst : 0;
    if (coord && coord->ccstag == 0x100) {
        model = ((ccObj*)coord)->model;
        if (model) {
            for (mmat = model->mmat; mmat < model->mmat + model->mmatNum; mmat++) {
                vertexNum = readBuff->ReadU32();
                for (j = 0; j < vertexNum; j++) {
                    mmat->vertexData[j].x = readBuff->ReadS16();
                    mmat->vertexData[j].y = readBuff->ReadS16();
                    mmat->vertexData[j].z = readBuff->ReadS16();
                }
                readBuff->ReadPadding(4);
            }
            return;
        }
    }
    for (i = 0; i < mmatNum; i++) {
        vertexNum = readBuff->ReadU32();
        for (j = 0; j < vertexNum; j++) {
            readBuff->ReadS16();
            readBuff->ReadS16();
            readBuff->ReadS16();
        }
        readBuff->ReadPadding(4);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_ModelVertex__8ccStreamFv);
#endif

#ifdef NON_MATCHING
void ccStream::DecodeF_ModelNormal()
{
    ccMmat* mmat;
    ccModel* model;
    ccCoord* coord;
    unsigned int j;
    unsigned int i;
    unsigned int vertexNum;
    unsigned int mmatNum;
    unsigned int myID;
    myID = readBuff->ReadU32();
    mmatNum = readBuff->ReadU32();
    coord = anmIndex ? (ccCoord*)anmIndex[myID].subst : 0;
    if (coord && coord->ccstag == 0x100) {
        model = ((ccObj*)coord)->model;
        if (model) {
            for (mmat = model->mmat; mmat < model->mmat + model->mmatNum; mmat++) {
                vertexNum = readBuff->ReadU32();
                for (j = 0; j < vertexNum; j++) {
                    ((int*)mmat->normalData)[j] = readBuff->ReadS32();
                }
            }
            return;
        }
    }
    for (i = 0; i < mmatNum; i++) {
        vertexNum = readBuff->ReadU32();
        for (j = 0; j < vertexNum; j++) {
            readBuff->ReadS32();
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DecodeF_ModelNormal__8ccStreamFv);
#endif

ccAnm::ccAnm()
{
    lightGrp.begin = 0;
    lightGrp.end = 0;
    clumpListRoot = 0;
    frameSpd = 256;
    anmIndex = 0;
    anmChunk = 0;
    noteRoot = 0;
    cam = 0;
    modifyMat = 0;
    workRoot = 0;
    optFlag = 0;
    funcNoteProcess = funcDefaultNoteProcess;
}

ccAnm::~ccAnm()
{
    ccAnmClumpList* next;
    ccAnmClumpList* now;
    if (anmChunk) {
        HitDisable();
    }
    now = clumpListRoot;
    if (now) {
        do {
            next = now->next;
            ccFree(now);
            now = next;
        } while (now);
    }
    if (workRoot) {
        ccAnmCtrlWork* next;
        ccAnmCtrlWork* now;
        now = workRoot;
        while (now) {
            next = now->next;
            ccFree(now);
            now = next;
        }
        workRoot = 0;
    }
    if (anmIndex) {
        DeleteAnmIndex();
    }
    if (modifyMat) {
        ccFree(modifyMat);
    }
    if (noteRoot) {
        noteRoot->DelAll();
        noteRoot = 0;
    }
}

#ifdef NON_MATCHING
void ccAnm::DeleteAnmIndex()
{
    unsigned int i;
    unsigned int l_indexNum;
    ccAnmIndex* l_anmIndex;
    l_anmIndex = anmIndex;
    l_indexNum = anmChunk->indexNum;
    for (i = 0; i < l_indexNum; i++) {
        if (l_anmIndex[i].flag & 1) {
            switch (anmIndex[i].ccstag) {
            case 0x100:
                delete (ccObj*)l_anmIndex[i].subst;
                break;
            case 0xD00:
                delete (ccPart*)l_anmIndex[i].subst;
                break;
            case 0xE00:
                delete (ccEffObj*)l_anmIndex[i].subst;
                break;
            case 0x500:
                delete (ccCam*)l_anmIndex[i].subst;
                break;
            case 0x600:
                delete (ccLight*)l_anmIndex[i].subst;
                break;
            case 0x800:
                delete (ccModel*)l_anmIndex[i].subst;
                break;
            case 0x1900:
                delete (ccMorpher*)l_anmIndex[i].subst;
                break;
            }
        }
    }
    ccFree(anmIndex);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", DeleteAnmIndex__5ccAnmFv);
#endif

void ccAnm::ApplyClump(ccClump* clump, ccStream*)
{
    ccAnmClumpList* cl;
    cl = (ccAnmClumpList*)ccMalloc(sizeof(ccAnmClumpList));
    cl->clump = clump;
    cl->next = clumpListRoot;
    clumpListRoot = cl;
}

void ccAnm::ResetAnmCtrlWork(ccAnmCtrlWork* wp)
{
    char* work;
    work = (char*)(wp + 1);
    switch (wp->ctrl->ccstag) {
    case 0x102: {
        ccAnmObjCtrl* ctrl = (ccAnmObjCtrl*)wp->ctrl;
        ccAnmCtrlFVec3_Init(work, ctrl->trans, ctrl->flag.trans);
        ccAnmCtrlRot_Init(work, ctrl->rot, ctrl->flag.rot);
        ccAnmCtrlFVec3_Init(work, ctrl->scale, ctrl->flag.scale);
        ccAnmCtrlFloat_Init(work, ctrl->tp, ctrl->flag.tp);
        break;
    }
    case 0x202: {
        ccAnmMatCtrl* ctrl = (ccAnmMatCtrl*)wp->ctrl;
        ccAnmCtrlFloat_Init(work, ctrl->upos, ctrl->flag.upos);
        ccAnmCtrlFloat_Init(work, ctrl->vpos, ctrl->flag.vpos);
        break;
    }
    case 0x603: {
        ccAnmDistantLightCtrl* ctrl = (ccAnmDistantLightCtrl*)wp->ctrl;
        ccAnmCtrlRot_Init(work, ctrl->rot, ctrl->flag.rot);
        ccAnmCtrlColor_Init(work, ctrl->color, ctrl->flag.color);
        ccAnmCtrlFloat_Init(work, ctrl->intensity, ctrl->flag.intensity);
        break;
    }
    case 0x605: {
        ccAnmDirectLightCtrl* ctrl = (ccAnmDirectLightCtrl*)wp->ctrl;
        ccAnmCtrlFVec3_Init(work, ctrl->trans, ctrl->flag.trans);
        ccAnmCtrlRot_Init(work, ctrl->rot, ctrl->flag.rot);
        ccAnmCtrlColor_Init(work, ctrl->color, ctrl->flag.color);
        ccAnmCtrlFloat_Init(work, ctrl->intensity, ctrl->flag.intensity);
        ccAnmCtrlFloat_Init(work, ctrl->farDownStart, ctrl->flag.farDownStart);
        ccAnmCtrlFloat_Init(work, ctrl->farDownEnd, ctrl->flag.farDownEnd);
        ccAnmCtrlFloat_Init(work, ctrl->hotSpot, ctrl->flag.hotSpot);
        ccAnmCtrlFloat_Init(work, ctrl->fallOff, ctrl->flag.fallOff);
        break;
    }
    case 0x607: {
        ccAnmSpotLightCtrl* ctrl = (ccAnmSpotLightCtrl*)wp->ctrl;
        ccAnmCtrlFVec3_Init(work, ctrl->trans, ctrl->flag.trans);
        ccAnmCtrlRot_Init(work, ctrl->rot, ctrl->flag.rot);
        ccAnmCtrlColor_Init(work, ctrl->color, ctrl->flag.color);
        ccAnmCtrlFloat_Init(work, ctrl->intensity, ctrl->flag.intensity);
        ccAnmCtrlFloat_Init(work, ctrl->farDownStart, ctrl->flag.farDownStart);
        ccAnmCtrlFloat_Init(work, ctrl->farDownEnd, ctrl->flag.farDownEnd);
        ccAnmCtrlFloat_Init(work, ctrl->hotSpot, ctrl->flag.hotSpot);
        ccAnmCtrlFloat_Init(work, ctrl->fallOff, ctrl->flag.fallOff);
        break;
    }
    case 0x609: {
        ccAnmOmniLightCtrl* ctrl = (ccAnmOmniLightCtrl*)wp->ctrl;
        ccAnmCtrlFVec3_Init(work, ctrl->trans, ctrl->flag.trans);
        ccAnmCtrlColor_Init(work, ctrl->color, ctrl->flag.color);
        ccAnmCtrlFloat_Init(work, ctrl->intensity, ctrl->flag.intensity);
        ccAnmCtrlFloat_Init(work, ctrl->farDownStart, ctrl->flag.farDownStart);
        ccAnmCtrlFloat_Init(work, ctrl->farDownEnd, ctrl->flag.farDownEnd);
        break;
    }
    }
}

void ccAnm::InitAnmCtrlWork(ccAnmCtrl* c, ccAnmIndex* anmIndex)
{
    ccAnmCtrlWork* wp;
    unsigned int size;
    size = sizeof(ccAnmCtrlWork);
    switch (c->ccstag) {
    case 0x102: {
        ccAnmObjCtrl* ctrl = (ccAnmObjCtrl*)c;
        size += ccAnmCtrlFVec3_GetSize(ctrl->flag.trans);
        size += ccAnmCtrlRot_GetSize(ctrl->flag.rot);
        size += ccAnmCtrlFVec3_GetSize(ctrl->flag.scale);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.tp);
        break;
    }
    case 0x202: {
        ccAnmMatCtrl* ctrl = (ccAnmMatCtrl*)c;
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.upos);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.vpos);
        break;
    }
    case 0x603: {
        ccAnmDistantLightCtrl* ctrl = (ccAnmDistantLightCtrl*)c;
        size += ccAnmCtrlRot_GetSize(ctrl->flag.rot);
        size += ccAnmCtrlColor_GetSize(ctrl->flag.color);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.intensity);
        break;
    }
    case 0x605: {
        ccAnmDirectLightCtrl* ctrl = (ccAnmDirectLightCtrl*)c;
        size += ccAnmCtrlFVec3_GetSize(ctrl->flag.trans);
        size += ccAnmCtrlRot_GetSize(ctrl->flag.rot);
        size += ccAnmCtrlColor_GetSize(ctrl->flag.color);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.intensity);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.farDownStart);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.farDownEnd);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.hotSpot);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.fallOff);
        break;
    }
    case 0x607: {
        ccAnmSpotLightCtrl* ctrl = (ccAnmSpotLightCtrl*)c;
        size += ccAnmCtrlFVec3_GetSize(ctrl->flag.trans);
        size += ccAnmCtrlRot_GetSize(ctrl->flag.rot);
        size += ccAnmCtrlColor_GetSize(ctrl->flag.color);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.intensity);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.farDownStart);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.farDownEnd);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.hotSpot);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.fallOff);
        break;
    }
    case 0x609: {
        ccAnmOmniLightCtrl* ctrl = (ccAnmOmniLightCtrl*)c;
        size += ccAnmCtrlFVec3_GetSize(ctrl->flag.trans);
        size += ccAnmCtrlColor_GetSize(ctrl->flag.color);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.intensity);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.farDownStart);
        size += ccAnmCtrlFloat_GetSize(ctrl->flag.farDownEnd);
        break;
    }
    }
    wp = (ccAnmCtrlWork*)ccMalloc(size);
    wp->next = workRoot;
    workRoot = wp;
    wp->ctrl = c;
    wp->anmIndex = anmIndex;
    ResetAnmCtrlWork(wp);
}

#ifdef NON_MATCHING
void ccAnm::SetAnmCtrlWork(ccAnmCtrlWork* wp, int time)
{
    char* work;
    work = (char*)(wp + 1);
    switch (wp->ctrl->ccstag) {
    case 0x102: {
        class S0 {
        public:
            sceVu0FVECTOR tr;
            sceVu0FMATRIX m0;
            sceVu0FMATRIX m1;
            sceVu0FMATRIX m2;
            float tp;
        }* s = (S0*)ccSpadAlloc(sizeof(S0));
        ccAnmObjCtrl* ctrl = (ccAnmObjCtrl*)wp->ctrl;
        ccAnmCtrlFVec3_Set(s->tr, work, time, ctrl->flag.trans);
        ccAnmCtrlRot_Set(s->m2, work, time, ctrl->flag.rot);
        ccAnmCtrlFVec3_Set(s->m1, work, time, ctrl->flag.scale);
        ccAnmCtrlFloat_Set(s->tp, work, time, ctrl->flag.tp, 1.0f);
        sceVu0MulMatrix(s->m0, s->m2, s->m1);
        sceVu0TransMatrix(s->m0, s->m0, s->tr);
        switch (wp->anmIndex->ccstag) {
        case 0x100: {
            ccObj* obj = (ccObj*)wp->anmIndex->subst;
            sceVu0CopyMatrix(obj->matrix, s->m0);
            obj->matCalcSW = 1;
            obj->SetTransparency(s->tp);
            break;
        }
        case 0xE00: {
            ccEffObj* eff = (ccEffObj*)wp->anmIndex->subst;
            if ((eff->partFlag & 1) && !eff->CheckAnimate()) {
                if (s->tr[0] != 0.0f || s->tr[1] != 0.0f || s->tr[2] != 0.0f) {
                    eff->StartAnm();
                }
            }
            else if (eff->localtp == 0.0f && s->tp != 0.0f) {
                eff->StartAnm();
            }
            sceVu0CopyMatrix(eff->matrix, s->m0);
            eff->matCalcSW = 1;
            eff->SetTransparency(s->tp);
            eff->eff.transparency = s->tp;
            eff->eff.scaleX = s->m1[0][0];
            eff->eff.scaleY = s->m1[1][1];
            break;
        }
        case 0xD00: {
            ccPart* part = (ccPart*)wp->anmIndex->subst;
            sceVu0CopyMatrix(part->matrix, s->m0);
            part->matCalcSW = 1;
            break;
        }
        }
        ccSys->spadAdrs = (unsigned int)s;
        break;
    }
    case 0x202: {
        class S1 {
        public:
            float uf;
            float vf;
            unsigned short u;
            unsigned short v;
        }* s = (S1*)ccSpadAlloc(sizeof(S1));
        ccAnmMatCtrl* ctrl = (ccAnmMatCtrl*)wp->ctrl;
        ccAnmCtrlFloat_Set(s->uf, work, time, ctrl->flag.upos, 0.0f);
        ccAnmCtrlFloat_Set(s->vf, work, time, ctrl->flag.vpos, 0.0f);
        s->u = (int)(4096.0f * s->uf);
        s->v = (int)(4096.0f * s->vf);
        ccAnmModifyMat* mma = (ccAnmModifyMat*)wp->anmIndex->subst;
        for (int i = 0; i < mma->substNum; i++) {
            ccMaterial* material = mma->substTbl[i];
            material->u = s->u - material->chunk->cropU;
            material->v = s->v - material->chunk->cropV;
        }
        ccSys->spadAdrs = (unsigned int)s;
        break;
    }
    case 0x603: {
        SLightWork* s0 = (SLightWork*)ccSpadAlloc(sizeof(SLightWork));
        ccAnmDistantLightCtrl* ctrl0 = (ccAnmDistantLightCtrl*)wp->ctrl;
        ccDistantLight* light0 = (ccDistantLight*)wp->anmIndex->subst;
        ccAnmCtrlRot_Set(s0->rot, work, time, ctrl0->flag.rot);
        ccAnmCtrlColor_Set(s0->color, work, time, ctrl0->flag.color);
        ccAnmCtrlFloat_Set(s0->inten, work, time, ctrl0->flag.intensity, 1.0f);
        sceVu0CopyMatrix(light0->ccCoord::matrix, s0->rot);
        light0->matCalcSW = 1;
        sceVu0CopyVector(light0->color, s0->color);
        light0->intensity = s0->inten;
        ccSys->spadAdrs = (unsigned int)s0;
        break;
    }
    case 0x605: {
        SLightWork* s1 = (SLightWork*)ccSpadAlloc(sizeof(SLightWork));
        ccAnmDirectLightCtrl* ctrl1 = (ccAnmDirectLightCtrl*)wp->ctrl;
        ccDirectLight* light1 = (ccDirectLight*)wp->anmIndex->subst;
        ccAnmCtrlFVec3_Set(s1->trans, work, time, ctrl1->flag.trans);
        ccAnmCtrlRot_Set(s1->rot, work, time, ctrl1->flag.rot);
        ccAnmCtrlColor_Set(s1->color, work, time, ctrl1->flag.color);
        ccAnmCtrlFloat_Set(s1->inten, work, time, ctrl1->flag.intensity, 1.0f);
        ccAnmCtrlFloat_Set(s1->fards, work, time, ctrl1->flag.farDownStart, 0.0f);
        ccAnmCtrlFloat_Set(s1->farde, work, time, ctrl1->flag.farDownEnd, 0.0f);
        ccAnmCtrlFloat_Set(s1->hotsp, work, time, ctrl1->flag.hotSpot, 0.0f);
        ccAnmCtrlFloat_Set(s1->falof, work, time, ctrl1->flag.fallOff, 0.0f);
        sceVu0TransMatrix(s1->rot, s1->rot, s1->trans);
        sceVu0CopyMatrix(light1->ccCoord::matrix, s1->rot);
        light1->matCalcSW = 1;
        sceVu0CopyVector(light1->color, s1->color);
        light1->intensity = s1->inten;
        light1->farDownStart = s1->fards;
        light1->farDownEnd = s1->farde;
        light1->hotSpot = s1->hotsp;
        light1->fallOff = s1->falof;
        light1->fallOff2 = s1->falof * s1->falof;
        ccSys->spadAdrs = (unsigned int)s1;
        break;
    }
    case 0x607: {
        SLightWork* s2 = (SLightWork*)ccSpadAlloc(sizeof(SLightWork));
        ccAnmSpotLightCtrl* ctrl2 = (ccAnmSpotLightCtrl*)wp->ctrl;
        ccSpotLight* light2 = (ccSpotLight*)wp->anmIndex->subst;
        ccAnmCtrlFVec3_Set(s2->trans, work, time, ctrl2->flag.trans);
        ccAnmCtrlRot_Set(s2->rot, work, time, ctrl2->flag.rot);
        ccAnmCtrlColor_Set(s2->color, work, time, ctrl2->flag.color);
        ccAnmCtrlFloat_Set(s2->inten, work, time, ctrl2->flag.intensity, 1.0f);
        ccAnmCtrlFloat_Set(s2->fards, work, time, ctrl2->flag.farDownStart, 0.0f);
        ccAnmCtrlFloat_Set(s2->farde, work, time, ctrl2->flag.farDownEnd, 0.0f);
        ccAnmCtrlFloat_Set(s2->hotsp, work, time, ctrl2->flag.hotSpot, 0.0f);
        ccAnmCtrlFloat_Set(s2->falof, work, time, ctrl2->flag.fallOff, 0.0f);
        sceVu0TransMatrix(s2->rot, s2->rot, s2->trans);
        sceVu0CopyMatrix(light2->ccCoord::matrix, s2->rot);
        light2->matCalcSW = 1;
        sceVu0CopyVector(light2->color, s2->color);
        light2->intensity = s2->inten;
        light2->farDownStart = s2->fards;
        light2->farDownEnd = s2->farde;
        light2->hotSpot = ((3.1415927f * s2->hotsp) / 180.0f) / 2.0f;
        light2->hotSpotTan = tanf(light2->hotSpot);
        light2->fallOff = ((3.1415927f * s2->falof) / 180.0f) / 2.0f;
        light2->fallOffTan = tanf(light2->fallOff);
        ccSys->spadAdrs = (unsigned int)s2;
        break;
    }
    case 0x609: {
        SLightWork* s3 = (SLightWork*)ccSpadAlloc(sizeof(SLightWork));
        ccAnmOmniLightCtrl* ctrl3 = (ccAnmOmniLightCtrl*)wp->ctrl;
        ccOmniLight* light3 = (ccOmniLight*)wp->anmIndex->subst;
        ccAnmCtrlFVec3_Set(s3->trans, work, time, ctrl3->flag.trans);
        ccAnmCtrlColor_Set(s3->color, work, time, ctrl3->flag.color);
        ccAnmCtrlFloat_Set(s3->inten, work, time, ctrl3->flag.intensity, 1.0f);
        ccAnmCtrlFloat_Set(s3->fards, work, time, ctrl3->flag.farDownStart, 0.0f);
        ccAnmCtrlFloat_Set(s3->farde, work, time, ctrl3->flag.farDownEnd, 0.0f);
        sceVu0UnitMatrix(light3->matrix);
        sceVu0TransMatrix(light3->matrix, light3->matrix, s3->trans);
        light3->matCalcSW = 1;
        sceVu0CopyVector(light3->color, s3->color);
        light3->intensity = s3->inten;
        light3->farDownStart = s3->fards;
        light3->farDownEnd = s3->farde;
        light3->farDownEnd2 = s3->farde * s3->farde;
        ccSys->spadAdrs = (unsigned int)s3;
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", SetAnmCtrlWork__5ccAnmFP13ccAnmCtrlWorki);
#endif

#ifdef NON_MATCHING
void ccAnm::SetAnm(ccAnmChunk* l_anmChunk, unsigned int)
{
    ccExtObjChunk* chunk;
    ccModelChunk* modelChunk;
    ccModel** modelTblP1;
    ccLight* light;
    ccModel** modelTblP0;
    ccCoord* coord;
    ccAnmIndex* l_anmIndex;
    ccChunkIndex** l_indexTbl;
    ccAnmIndexTbl* l_anmIndexTbl;
    unsigned int l_indexNum;
    ccChunkIndex* index;
    ccModel* model;
    ccObj* obj;
    ccAnmClumpList* cl;
    unsigned int j;
    unsigned int i;
    static ccModel* modelTbl[64];
    if (anmIndex) {
        DeleteAnmIndex();
    }
    if (workRoot) {
        ccAnmCtrlWork* now;
        ccAnmCtrlWork* next;
        for (now = workRoot; now; now = next) {
            next = now->next;
            ccFree(now);
        }
        workRoot = 0;
    }
    cam = 0;
    reader.SetDataAdrs(l_anmChunk->data);
    stream = l_anmChunk->stream;
    stream->readBuff = &reader;
    frameNow = 0;
    frameCnt = 0;
    anmChunk = l_anmChunk;
    l_indexNum = l_anmChunk->indexNum;
    l_anmIndexTbl = l_anmChunk->indexTbl;
    l_indexTbl = (ccChunkIndex**)ccMalloc(l_indexNum * sizeof(ccChunkIndex*));
    for (i = 0; i < l_indexNum; i++) {
        l_indexTbl[i] = ccGetExternalIndex(l_anmIndexTbl[i].index);
    }
    anmIndex = (ccAnmIndex*)ccMalloc(l_indexNum * sizeof(ccAnmIndex));
    l_anmIndex = anmIndex;
    for (i = 0; i < l_indexNum; i++) {
        l_anmIndex[i].subst = 0;
        l_anmIndex[i].flag = 1;
        l_anmIndex[i].ccstag = l_indexTbl[i]->ccstag;
        l_indexTbl[i]->anmIndex = &l_anmIndex[i];
        if (l_anmIndexTbl[i].ctrl) {
            InitAnmCtrlWork(l_anmIndexTbl[i].ctrl, &l_anmIndex[i]);
        }
    }
    if (modifyMat) {
        ccFree(modifyMat);
        modifyMat = 0;
    }
    if (l_anmChunk->matNum) {
        short n = l_anmChunk->matNum;
        ccAnmModifyMatAll* mma = (ccAnmModifyMatAll*)ccMalloc(sizeof(ccAnmModifyMatAll) + n * (sizeof(ccAnmModifyMat) + 16 * sizeof(ccMaterial*)));
        mma->modifyMatNum = n;
        mma->matNum = 0;
        mma->substTbl = (ccMaterial**)(mma->modifyMatTbl + n);
        for (i = 0; i < n; i++) {
            mma->modifyMatTbl[i].substTbl = &mma->substTbl[i * 16];
            mma->modifyMatTbl[i].substNum = 0;
        }
        modifyMat = mma;
        for (i = 0; i < l_indexNum; i++) {
            index = l_anmIndexTbl[i].index;
            if (index->ccstag == 0x200) {
                modifyMat->modifyMatTbl[modifyMat->matNum++].name = (char(*)[30])index->name;
            }
        }
    }
    for (cl = clumpListRoot; cl; cl = cl->next) {
        for (i = 0; i < cl->clump->objNum; i++) {
            coord = cl->clump->objTbl[i];
            switch (coord->ccstag) {
            case 0x100:
                obj = (ccObj*)coord;
                index = ccGetExternalIndex(obj->index);
                obj->modifier = 0;
                if (index->anmIndex) {
                    index->anmIndex->subst = obj;
                    index->anmIndex->flag = 6;
                }
                model = obj->model;
                if (model) {
                    if (model->index->anmIndex) {
                        model->index->anmIndex->subst = model;
                        model->index->anmIndex->flag = 0;
                    }
                    if (modifyMat) {
                        for (unsigned int mi = 0; mi < model->useMatNum; mi++) {
                            ccMaterial* material = model->useMatTbl[mi];
                            for (int m = 0; m < modifyMat->modifyMatNum; m++) {
                                ccAnmModifyMat* mma = &modifyMat->modifyMatTbl[m];
                                if (ccCmpChunkName(*mma->name, material->chunk->index->name)) {
                                    int k;
                                    for (k = 0; k < mma->substNum; k++) {
                                        if (mma->substTbl[k] == material) {
                                            break;
                                        }
                                    }
                                    if (k == mma->substNum) {
                                        mma->substTbl[mma->substNum++] = material;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                break;
            case 0xD00:
            case 0xE00:
                ccHalt();
                break;
            }
        }
    }
    modelTblP0 = modelTbl;
    j = 0;
    for (i = 0; i < l_indexNum; i++) {
        if (l_anmIndex[i].flag & 1) {
            index = l_indexTbl[i];
            switch (index->ccstag) {
            case 0x100:
                obj = new ccObj((ccObjChunk*)index->chunk, 0, 0);
                obj->index = l_anmIndexTbl[i].index;
                l_anmIndex[i].subst = obj;
                l_anmIndex[i].flag |= 6;
                if (obj->model) {
                    if (obj->model->type & 6) {
                        *modelTblP0++ = obj->model;
                    }
                    if (modifyMat) {
                        for (unsigned int mi = 0; mi < obj->model->useMatNum; mi++) {
                            ccMaterial* material = obj->model->useMatTbl[mi];
                            for (int m = 0; m < modifyMat->modifyMatNum; m++) {
                                ccAnmModifyMat* mma = &modifyMat->modifyMatTbl[m];
                                if (ccCmpChunkName(*mma->name, material->chunk->index->name)) {
                                    int k;
                                    for (k = 0; k < mma->substNum; k++) {
                                        if (mma->substTbl[k] == material) {
                                            break;
                                        }
                                    }
                                    if (k == mma->substNum) {
                                        mma->substTbl[mma->substNum++] = material;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                break;
            case 0xE00:
                l_anmIndex[i].subst = new ccEffObj((ccEffChunk*)index->chunk);
                l_anmIndex[i].flag |= 6;
                break;
            case 0xD00:
                l_anmIndex[i].subst = new ccPart((ccPartChunk*)index->chunk);
                l_anmIndex[i].flag |= 2;
                break;
            case 0x800:
                l_anmIndex[i].subst = new ccModel((ccModelChunk*)index->chunk, 0, 0);
                l_anmIndex[i].flag = 1;
                break;
            case 0x1900:
                l_anmIndex[i].subst = new ccMorpher;
                l_anmIndex[i].flag = 1;
                break;
            case 0x500:
                cam = new ccCam((ccCamChunk*)index->chunk);
                l_anmIndex[i].subst = cam;
                break;
            case 0x600:
                light = ccCreateLight((ccLightChunk*)index->chunk);
                light->parent = this;
                l_anmIndex[i].subst = light;
                if (optFlag & 1) {
                    ccDrawEnv::active->lightGrp.AddGrp(light);
                }
                else {
                    lightGrp.AddGrp(light);
                }
                break;
            case 0x200:
                l_anmIndex[i].subst = &modifyMat->modifyMatTbl[j++];
                break;
            }
        }
    }
    for (modelTblP1 = modelTbl; modelTblP1 < modelTblP0; modelTblP1++) {
        model = *modelTblP1;
        modelChunk = (ccModelChunk*)model->index->chunk;
        model->dupFlag |= 0x40;
        model->objNum = modelChunk->objIndexNum;
        model->objTbl = (ccCoord**)ccMalloc(model->objNum * sizeof(ccCoord*));
        for (i = 0; i < model->objNum; i++) {
            if (modelChunk->objIndexTbl[i]->anmIndex) {
                model->objTbl[i] = (ccCoord*)modelChunk->objIndexTbl[i]->anmIndex->subst;
            }
            else {
                model->objTbl[i] = 0;
            }
        }
    }
    for (i = 0; i < l_indexNum; i++) {
        if (l_anmIndex[i].flag & 2) {
            if (l_anmChunk->parentTbl[i] != -1) {
                ((ccCoord*)l_anmIndex[i].subst)->parent = (ccCoord*)l_anmIndex[l_anmChunk->parentTbl[i]].subst;
            }
            else {
                ((ccCoord*)l_anmIndex[i].subst)->parent = this;
            }
        }
    }
    for (i = 0; i < l_indexNum; i++) {
        if (l_indexTbl[i]->ccstag == 0x100) {
            index = l_anmIndexTbl[i].index;
            if (index->ccstag == 0x100) {
                ccObjChunk* chunk = (ccObjChunk*)index->chunk;
                if (chunk && chunk->modifierIndex) {
                    ((ccObj*)l_anmIndex[i].subst)->modifier = (ccModifier*)chunk->modifierIndex->anmIndex->subst;
                }
            }
            else {
                chunk = (ccExtObjChunk*)index->chunk;
                if (chunk && chunk->modifierIndex) {
                    ((ccObj*)l_anmIndex[i].subst)->modifier = (ccModifier*)chunk->modifierIndex->anmIndex->subst;
                }
            }
        }
    }
    for (i = 0; i < l_indexNum; i++) {
        l_indexTbl[i]->anmIndex = 0;
    }
    ccFree(l_indexTbl);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", SetAnm__5ccAnmFP10ccAnmChunkUi);
#endif

void ccAnm::SetAnm(ccStream* ccsc, char* name, unsigned int chgframe)
{
    SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(name, 0), chgframe);
}

void ccAnm::SetLightEnv(ccAnmOption opt)
{
    optFlag = (optFlag & ~1) | (opt & 1);
}

void ccAnm::GetSubstAdrs(const char* name, ccSubstSearchResult* result)
{
    int i;
    ccSearchChunkName tmp;
    ccSetSearchChunkName(tmp, name);
    for (i = 0; i < anmChunk->indexNum; i++) {
        if (ccMatchIndex(tmp, anmChunk->indexTbl[i].index)) {
            result->SetTbl(anmIndex[i].subst, anmIndex[i].ccstag);
        }
    }
}

#ifdef NON_MATCHING
void* ccAnm::GetSubstAdrsF(const char* name, bool f)
{
    int i;
    ccSearchChunkName tmp;
    ccSetSearchChunkName(tmp, name);
    for (i = 0; i < anmChunk->indexNum; i++) {
        if (ccMatchIndex(tmp, anmChunk->indexTbl[i].index)) {
            return anmIndex[i].subst;
        }
    }
    if (!f) {
        ccHalt();
    }
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", GetSubstAdrsF__5ccAnmFPCcb);
#endif

void ccAnm::HitEnable()
{
    int i;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x800:
            if (((ccModel*)anmIndex[i].subst)->hit) {
                ((ccModel*)anmIndex[i].subst)->hit->HitEnable(0);
            }
            break;
        case 0x100:
            if (((ccObj*)anmIndex[i].subst)->model) {
                if (((ccObj*)anmIndex[i].subst)->model->hit) {
                    ((ccObj*)anmIndex[i].subst)->model->hit->HitEnable(0);
                }
            }
            break;
        }
    }
}

void ccAnm::HitEnable(int type)
{
    int i;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x800:
            ((ccModel*)anmIndex[i].subst)->HitEnable(type);
            break;
        case 0x100:
            if (((ccObj*)anmIndex[i].subst)->model) {
                ((ccObj*)anmIndex[i].subst)->model->HitEnable(type);
            }
            break;
        }
    }
}

void ccAnm::HitDisable()
{
    int i;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x800:
            if (((ccModel*)anmIndex[i].subst)->hit) {
                ((ccModel*)anmIndex[i].subst)->hit->HitDisable();
            }
            break;
        case 0x100:
            if (((ccObj*)anmIndex[i].subst)->model) {
                if (((ccObj*)anmIndex[i].subst)->model->hit) {
                    ((ccObj*)anmIndex[i].subst)->model->hit->HitDisable();
                }
            }
            break;
        }
    }
}

inline void ccModel::SetHitMatrix(ccCoord* coord)
{
    if (hit) {
        coord->UpdateLWMatrix();
        sceVu0CopyMatrix(hit->rm, coord->lwMatrix);
        sceVu0InversMatrix(hit->im, coord->lwMatrix);
    }
}

#ifdef NON_MATCHING
void ccAnm::SetHitMatrix()
{
    int i;
    ccObj* obj;
    for (i = 0; i < anmChunk->indexNum; i++) {
        if (anmIndex[i].ccstag == 0x100) {
            obj = (ccObj*)anmIndex[i].subst;
            if (obj->model) {
                obj->UpdateLWMatrix();
                obj->model->SetHitMatrix(obj);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", SetHitMatrix__5ccAnmFv);
#endif

void ccAnm::NoteProcess()
{
    ccAnmNote* note;
    if (funcNoteProcess) {
        note = noteRoot;
        if (note) {
            do {
                funcNoteProcess(note);
                note = note->next;
            } while (note);
        }
    }
}

#ifdef NON_MATCHING
int ccAnm::_AnimateForward(unsigned int addframe)
{
    unsigned int fnow;
    unsigned int fdec;
    unsigned int fmax;
    unsigned int decf;
    unsigned int result;
    int flg;
    ccAnmCtrlWork* now;
    noteRoot->DelAll();
    noteRoot = 0;
    fnow = frameNow;
    fdec = addframe + ((fnow << 8) + frameCnt);
    fmax = (anmChunk->frameMax - 1) << 8;
    flg = 0;
    if (fdec > fmax) {
        flg = 1;
        addframe -= fdec - fmax;
        fdec = fmax;
    }
    if (addframe) {
        for (now = workRoot; now; now = now->next) {
            SetAnmCtrlWork(now, addframe);
        }
    }
    decf = fdec >> 8;
    stream->readBuff = &reader;
    frameCnt = fdec & 0xFF;
    frameNow = decf;
    if (fnow != decf) {
        stream->anm = this;
        stream->anmIndex = anmIndex;
        flg = 0;
        result = stream->DecodeFrameChunk(fnow, decf, 0);
        if (result == (unsigned int)-2) {
            for (now = workRoot; now; now = now->next) {
                ResetAnmCtrlWork(now);
            }
            reader.SetDataAdrs(anmChunk->data);
            frameNow = 0;
            frameCnt = 0;
        }
        else if (result == (unsigned int)-1) {
            flg = 1;
        }
    }
    return flg;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", _AnimateForward__5ccAnmFUi);
#endif

int ccAnm::_AnimateFrame(unsigned int frame)
{
    unsigned int f;
    ccAnmCtrlWork* now;
    void (*funcSave)(ccAnmNote*);
    int fn;
    if (!anmIndex) {
        return 0;
    }
    f = (frameNow << 8) + frameCnt;
    if (frame == f) {
        noteRoot->DelAll();
        noteRoot = 0;
        return 0;
    }
    if (frame < f) {
        for (now = workRoot; now; now = now->next) {
            ResetAnmCtrlWork(now);
        }
        frameNow = 0;
        frameCnt = 0;
        f = 0;
    }
    funcSave = funcNoteProcess;
    funcNoteProcess = 0;
    fn = _AnimateForward(frame - f);
    funcNoteProcess = funcSave;
    return fn;
}

#ifdef NON_MATCHING
void ccAnm::Draw()
{
    unsigned int saveAmbient;
    ccView* localView;
    ccView* saveView;
    int i;
    if (cam) {
        saveView = ccLayer::active->view;
        localView = (ccView*)ccMalloc(sizeof(ccView));
        *localView = *saveView;
        ccLayer::active->view = localView;
        ccLayer::active->view->SetView(*cam, 0);
    }
    ccDrawEnv::active->localLightGrp = &lightGrp;
    if (anmChunk->ambient != 0x80000000) {
        saveAmbient = ccDrawEnv::active->GetAmbient();
        ccDrawEnv::active->SetAmbient(anmChunk->ambient);
    }
    for (i = 0; i < anmChunk->indexNum; i++) {
        if (anmIndex[i].flag & 4) {
            switch (anmIndex[i].ccstag) {
            case 0x100:
                ((ccObj*)anmIndex[i].subst)->Draw(localtp);
                break;
            case 0xE00:
                ((ccEffObj*)anmIndex[i].subst)->DrawNoAnm();
                break;
            }
        }
    }
    if (cam) {
        ccFree(localView);
        ccLayer::active->view = saveView;
    }
    if (anmChunk->ambient != 0x80000000) {
        ccDrawEnv::active->SetAmbient(saveAmbient);
    }
    ccDrawEnv::active->localLightGrp = 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", Draw__5ccAnmFv);
#endif

void ccAnm::GetAmbient(float* amb)
{
    amb[0] = (float)(anmChunk->ambient & 0xFF) / 255.0f;
    amb[1] = (float)((anmChunk->ambient >> 8) & 0xFF) / 255.0f;
    amb[2] = (float)((anmChunk->ambient >> 16) & 0xFF) / 255.0f;
}

void ccAnm::SetShadowSw(int sw)
{
    int i;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x100:
            ((ccObj*)anmIndex[i].subst)->shadowSW = sw;
            break;
        }
    }
}

#ifdef NON_MATCHING
void ccAnm::SetFogSw(int sw)
{
    int i;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x100:
            ((ccObj*)anmIndex[i].subst)->fogSW = sw;
            break;
        case 0xE00:
            ((ccEffObj*)anmIndex[i].subst)->eff.SetPrim(FogPrim(((ccEffObj*)anmIndex[i].subst)->eff.GetPrim(), sw));
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", SetFogSw__5ccAnmFi);
#endif

void ccAnm::SetRenderState(CC_RENDER_STATE_TYPE state, int value)
{
    int i;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x100:
            ((ccObj*)anmIndex[i].subst)->SetRenderState(state, value);
            break;
        case 0xE00:
            ((ccEffObj*)anmIndex[i].subst)->SetRenderState(state, value);
            break;
        }
    }
}

#ifdef NON_MATCHING
void ccAnm::SetBlendType(unsigned char type)
{
    int i;
    ccModel* model;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x100:
            model = ((ccObj*)anmIndex[i].subst)->model;
            if (model) {
                *(unsigned long*)&model->alpha = alphaBlendTbl[type];
                if (!type) {
                    model->SetRenderState(S_ZWRITEENABLE, 1);
                    model->flag &= ~0x20;
                }
                else {
                    model->SetRenderState(S_ZWRITEENABLE, 0);
                    model->flag |= 0x20;
                }
            }
            break;
        case 0xE00:
            ((ccEffObj*)anmIndex[i].subst)->eff.SetBlendType(type);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs2", SetBlendType__5ccAnmFUc);
#endif

void ccAnm::ChangeClut(ccClutChunk* clut1, ccClutChunk* clut2)
{
    int i;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x100:
            if (((ccObj*)anmIndex[i].subst)->model) {
                ((ccObj*)anmIndex[i].subst)->model->ChangeClut(clut1, clut2);
            }
            break;
        case 0xE00:
            ((ccEffObj*)anmIndex[i].subst)->ChangeClut(clut1, clut2);
            break;
        }
    }
}

void ccAnm::SetUV(int u, int v, ccMaterialChunk* check, int mask)
{
    int i;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x100:
            if (((ccObj*)anmIndex[i].subst)->model) {
                ((ccObj*)anmIndex[i].subst)->model->SetUV(u, v, check, mask);
            }
            break;
        }
    }
}
