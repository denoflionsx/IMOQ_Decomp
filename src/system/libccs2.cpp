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
}; /* size 0xC */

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

class S1 {
public:
    /* 0x00 */ float uf;
    /* 0x04 */ float vf;
    /* 0x08 */ unsigned short u;
    /* 0x0A */ unsigned short v;
}; /* size 0xC */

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

    ccLayerChunkTbl(unsigned int lnum, unsigned int snum)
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
    void SetTransparency(float t);
}; /* size 0x110 */

inline void ccModel::HitEnable(int type)
{
    if (hit) {
        hit->HitEnable(0);
        hit->type = type;
    }
}

inline unsigned long FogPrim(unsigned long prim, unsigned long sw)
{
    return (prim & ~0x20) | ((sw & 0xFFFF) << 5);
}

extern "C" void sceVu0ITOF4Vector(float*, int*);
// VU1 skinned-model entry points (absolute addresses)
extern char D_20C8[];
extern char D_2198[];
extern char D_26F0[];
extern char D_27D0[];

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
// The GS stores an 8-bit CLUT in blocks of 32 colours with the middle two groups of 8 swapped.
static unsigned char clut256Tbl[256] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
    0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
    0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77,
    0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F,
    0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
    0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F,
    0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7,
    0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7,
    0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF,
    0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7,
    0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF,
};
extern float col255to1Vector[4];

extern void (*funcDefaultNoteProcess)(ccAnmNote*);

void ccSetHitData(HIT_POLYGON* hit, float (*vt)[4], int, unsigned int attlibute)
{
    sceVu0FVECTOR t;
    unsigned short d;
    unsigned int nd;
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
    d = static_cast<unsigned int>((32768.0f * (3.1415927f + atan2f(hit->nv[2], sqrtf(sceVu0InnerProduct(t, t))))) / 3.1415927f - 32768.0f);
    if (d > 0x1C00 && d < 0x6400) {
        nd = 0x20000000;
    }
    else if (d > 0xA000 && d < 0xE000) {
        nd = 0x80000000;
    }
    else {
        nd = 0x40000000;
    }

    hit->attlibute = (attlibute & 0x1FFFFFFF) | nd;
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

static inline u_long128* TextureDataOf(ccTexChunk* chunk, int j)
{
    return chunk->bltData ? chunk->bltData[j].dataAdrs : 0;
}

static inline ccChunkIndex* ChunkIndexOf(ccStream* stream, unsigned int id)
{
    return &stream->chunkIndex[id];
}

static inline void* SubstOf(ccStream* stream, unsigned int id)
{
    return stream->anmIndex ? stream->anmIndex[id].subst : 0;
}

static inline ccChunkIndex* OptionalChunkIndexOf(ccStream* stream, unsigned int id)
{
    return id ? &stream->chunkIndex[id] : 0;
}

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

void ccStream::DecodeIndexSection()
{
    unsigned int l_cpathIndexNum;
    unsigned int l_chunkIndexNum;
    ccCpathIndex* l_cpathIndex;
    ccChunkIndex* l_chunkIndex;
    int i;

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

        // Zero-fills the whole 32-byte slot, past the 30-byte name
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
            return;
        default:
            ccHalt();
            break;
        }
    }
}

void ccStream::Decode_Setup()
{
}

void ccStream::Decode_FBPage()
{
    CCSTRM_FB_PAGE s0[1];
    CCSTRM_FB_PAGE_INFO s1[1];
    int i;

    readBuff->ReadStruct(s0, sizeof(s0));
    ChunkIndexOf(this, s0->myID)->ccstag = 0x1200;
    for (i = 0; i < s0->infoNum; i++) {
        readBuff->ReadStruct(s1, sizeof(s1));
    }
}

void ccStream::Decode_FBRect()
{
    CCSTRM_FB_RECT s0[1];

    readBuff->ReadStruct(s0, sizeof(s0));
    ChunkIndexOf(this, s0->myID)->ccstag = 0x1100;
}

void ccStream::Decode_BltGrp()
{
    CCSTRM_BLT_GRP s0[1];
    int i;
    ccChunkIndex* index;

    readBuff->ReadStruct(s0, sizeof(s0));
    index = ChunkIndexOf(this, s0->myID);
    index->ccstag = 0x1000;
    index->chunk = 0;
    for (i = 0; i < s0->texNum; i++) {
        readBuff->ReadU32();
    }
}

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

// In words, for n vertices
static inline int ccMmatPacketSize(int n)
{
    return n == 0 ? 0 : n + 6 + (n + 1 + (n * 3 + 12));
}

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
        size = mmat->vertexNum + 13 + (mmat->offsetNum + 1 + ((mmat->offsetNum * 3 + 1) / 2 + 6 + mmat->offsetNum * 3));
        size += ((mmat->offsetNum * 3 + 1 + mmat->vertexNum * 3) / 248 + 1) * 20;
        size = (size * 11 / 10 + 3) & ~3;
        s->data = (unsigned int*)ccMalloc(size * 4);
        mmat->csBoneData = s->data;
        mmat->csBoneSize = size / 4;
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
                        ofsNum++;
                    } while (!s->ofs[s->tonum++].flag);
                }
                else {
                    for (i = 0; i < ofsNum; i++) {
                        s->ofs[i] = s->ofs[s->tonum + i];
                    }

                    s->tvnum = 0;
                    s->tonum = ofsNum;
                }

                if (s->tonum * 3 + 1 + s->tvnum * 3 > 248) {
                    s->tonum -= ofsNum;
                    break;
                }

                if (!s->offsetNum) {
                    s->tvnum++;
                    s->transNum = k + 1;
                    ofsNum = 0;
                    break;
                }

                s->tvnum++;
                ofsNum = 0;
            }

            s->vnumTbl[k] = s->tvnum;
            s->onumTbl[k] = s->tonum;
            d32 = vd32;
            vd32 += s->tvnum + 13 + (s->tonum + 1 + ((s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3));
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
                    d16[-3 * ocnt + 2] = ocnt + 1;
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
                if (vmm.minx > s->ofs[i].x) {
                    vmm.minx = s->ofs[i].x;
                }
                else if (s->ofs[i].x > vmm.maxx) {
                    vmm.maxx = s->ofs[i].x;
                }

                if (vmm.miny > s->ofs[i].y) {
                    vmm.miny = s->ofs[i].y;
                }
                else if (s->ofs[i].y > vmm.maxy) {
                    vmm.maxy = s->ofs[i].y;
                }

                if (vmm.minz > s->ofs[i].z) {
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
                *d32++ = *(unsigned int*)&s->v0[0];
                *d32++ = *(unsigned int*)&s->v0[1];
                *d32++ = *(unsigned int*)&s->v0[2];
            }
        }

        vd32 = s->data;
        for (k = 0; k < s->transNum; k++) {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + ((s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3);
            vd32 += s->tvnum + 13 + (s->tonum + 1 + ((s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3));
            *d32++ = 0x6E008003 | (s->tonum << 16);
            for (i = 0; i < s->tonum; i++) {
                *d32++ = readBuff->ReadU32();
            }
        }

        vd32 = s->data;
        for (k = 0; k < s->transNum; k++) {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + ((s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3) + (s->tonum + 1);
            vd32 += s->tvnum + 13 + (s->tonum + 1 + ((s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3));
            *d32++ = 0x01000404;
            *d32++ = 0x05000001;
            *d32++ = 0x20000000;
            *d32++ = 0x50505050;
            *d32++ = (s->tvnum << 16) | ((s->tonum * 3 + 1) | 0xC000) | 0x75000000;
            for (i = 0; i < s->tvnum; i++) {
                *d32++ = (readBuff->ReadU32() & 0x0FFF0FFF) * 16;
            }
        }

        vd32 = s->data;
        for (k = 0; k < s->transNum; k++) {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + ((s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3) + (s->tonum + 1) + (s->tvnum + 5);
            vd32 += s->tvnum + 13 + (s->tonum + 1 + ((s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3));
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
        s->calAdrs = (int)D_20C8 >> 3;
        for (k = 0; k < s->transNum; k++) {
            s->tvnum = s->vnumTbl[k];
            s->tonum = s->onumTbl[k];
            d32 = vd32 + ((s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3) + (s->tonum + 1) + (s->tvnum + 5) + 6;
            vd32 += s->tvnum + 13 + (s->tonum + 1 + ((s->tonum * 3 + 1) / 2 + 6 + s->tonum * 3));
            *d32++ = 0x11000000;
            *d32++ = 0x14000000 | s->calAdrs;
            s->calAdrs = (int)D_2198 >> 3;
        }

        while ((unsigned int)d32 & 15) {
            *d32++ = 0;
        }

        mmat->csBoneSize = ((char*)d32 - (char*)mmat->csBoneData) >> 4;
        if (size / 4 < mmat->csBoneSize) {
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
        int i;
        int k;
        int vcnt;
        s->vertexNum = mmat->vertexNum;
        s->sc = model->vertexScale / 256.0f;
        size = 1;
        size += s->vertexNum / 82 * 429;
        size += ccMmatPacketSize(s->vertexNum % 82);
        size = (size + 3) & ~3;
        s->data = (unsigned int*)ccMalloc(size * 4);
        *(u_long128*)&s->data[size - 4] = 0;
        mmat->csBoneData = s->data;
        mmat->csBoneSize = size / 4;
        s->matrixAdrs = readBuff->ReadU32();
        s->matrixAdrs = s->matrixAdrs * 4 + 20;
        *s->data = 0x01000103;
        s->data++;
        vd32 = s->data;
        k = 0;
        for (vcnt = s->vertexNum; vcnt > 0;) {
            d32 = vd32;
            i = vcnt > 82 ? 82 : vcnt;
            vd32 += ccMmatPacketSize(i);
            vcnt -= i;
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
        for (vcnt = s->vertexNum; vcnt > 0;) {
            k = vcnt > 82 ? 82 : vcnt;
            d32 = vd32 + 8;
            vd32 += ccMmatPacketSize(k);
            vcnt -= k;
            *d32++ = 0x05000000;
            *d32++ = 0x20000000;
            *d32++ = 0x40404040;
            *d32++ = 0x7800C001 | (k << 16);
            for (i = 0; i < k; i++) {
                s->vi0[0] = readBuff->ReadS16();
                s->vi0[1] = readBuff->ReadS16();
                s->vi0[2] = readBuff->ReadS16();
                if (vmm.minx > s->vi0[0]) {
                    vmm.minx = s->vi0[0];
                }
                else if (s->vi0[0] > vmm.maxx) {
                    vmm.maxx = s->vi0[0];
                }

                if (vmm.miny > s->vi0[1]) {
                    vmm.miny = s->vi0[1];
                }
                else if (s->vi0[1] > vmm.maxy) {
                    vmm.maxy = s->vi0[1];
                }

                if (vmm.minz > s->vi0[2]) {
                    vmm.minz = s->vi0[2];
                }
                else if (s->vi0[2] > vmm.maxz) {
                    vmm.maxz = s->vi0[2];
                }

                sceVu0ITOF4Vector(s->v0, s->vi0);
                sceVu0ScaleVector(s->v0, s->v0, s->sc);
                *d32++ = *(unsigned int*)&s->v0[0];
                *d32++ = *(unsigned int*)&s->v0[1];
                *d32++ = *(unsigned int*)&s->v0[2];
            }
        }

        readBuff->ReadPadding(4);
        vd32 = s->data;
        for (vcnt = s->vertexNum; vcnt > 0;) {
            k = vcnt > 82 ? 82 : vcnt;
            d32 = vd32 + 8 + (k * 3 + 4);
            vd32 += ccMmatPacketSize(k);
            vcnt -= k;
            *d32++ = 0x6E008002 | (k << 16);
            for (i = 0; i < k; i++) {
                *d32++ = readBuff->ReadU32();
            }
        }

        vd32 = s->data;
        for (vcnt = s->vertexNum; vcnt > 0;) {
            k = vcnt > 82 ? 82 : vcnt;
            d32 = vd32 + 8 + (k * 3 + 4) + (k + 1);
            vd32 += ccMmatPacketSize(k);
            vcnt -= k;
            *d32++ = 0x05000001;
            *d32++ = 0x20000000;
            *d32++ = 0x50505050;
            *d32++ = 0x7500C003 | (k << 16);
            for (i = 0; i < k; i++) {
                *d32++ = (readBuff->ReadU32() & 0x0FFF0FFF) * 16;
            }
        }

        s->calAdrs = (int)D_26F0 >> 3;
        vd32 = s->data;
        for (vcnt = s->vertexNum; vcnt > 0;) {
            k = vcnt > 82 ? 82 : vcnt;
            d32 = vd32 + 8 + (k * 3 + 4) + (k + 1) + (k + 4);
            vd32 += ccMmatPacketSize(k);
            vcnt -= k;
            *d32++ = 0x11000000;
            *d32++ = 0x14000000 | s->calAdrs;
            s->calAdrs = (int)D_27D0 >> 3;
        }
    }
}

void ccStream::Decode_Mmat01(ccModelChunk*, ccMmatChunk* mmat, unsigned short type, ccVertexMinMum& vmm)
{
    unsigned int size;
    int i;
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
        mmat->stData = static_cast<ccModelDmaST*>(ccMemalign(128, size));
        reinterpret_cast<u_long128*>(mmat->stData)[size / 16 - 1] = 0;
    }

    mmat->colorData = 0;
    if (!(type & 0x200)) {
        size = ccModelDmaColor_GetUseSize(mmat->vertexNum);
        mmat->colorData = static_cast<ccModelDmaColor*>(ccMemalign(128, size));
        reinterpret_cast<u_long128*>(mmat->colorData)[size / 16 - 1] = 0;
    }

    mmat->normalData = 0;
    if (!(type & 0x40)) {
        size = ccModelDmaNormal_GetUseSize(mmat->vertexNum);
        mmat->normalData = static_cast<ccModelDmaNormal*>(ccMemalign(128, size));
        reinterpret_cast<u_long128*>(mmat->normalData)[size / 16 - 1] = 0;
    }

    if (type & 2) {
        mmat->dmaTagSize = ccModelDmaTag_GetUseSize(mmat->vertexNum, type);
        mmat->dmaTagData = 0;
        mmat->vertexData = 0;
    }
    else {
        size = ccModelDmaVertex_GetUseSize(mmat->vertexNum);
        mmat->vertexData = static_cast<ccModelDmaVertex*>(ccMemalign(128, size));
        reinterpret_cast<u_long128*>(mmat->vertexData)[size / 16 - 1] = 0;
        size = ccModelDmaTag_GetUseSize(mmat->vertexNum, type);
        mmat->dmaTagSize = size;
        mmat->dmaTagData = static_cast<_sceDmaTag*>(ccMemalign(128, size));
        ccModelDmaTag_SetTag(mmat->dmaTagData, mmat->vertexNum, type);
        ccModelDmaTag_SetVertex(mmat->dmaTagData, mmat->vertexNum, type, mmat->vertexData);
        ccModelDmaTag_SetNormal(mmat->dmaTagData, mmat->vertexNum, type, mmat->normalData);
        ccModelDmaTag_SetColor(mmat->dmaTagData, mmat->vertexNum, type, mmat->colorData);
        ccModelDmaTag_SetST(mmat->dmaTagData, mmat->vertexNum, type, mmat->stData);
        for (i = 0; i < mmat->vertexNum; i++) {
            mmat->vertexData[i].x = readBuff->ReadS16();
            mmat->vertexData[i].y = readBuff->ReadS16();
            mmat->vertexData[i].z = readBuff->ReadS16();
            if (vmm.minx > mmat->vertexData[i].x) {
                vmm.minx = mmat->vertexData[i].x;
            }
            else if (mmat->vertexData[i].x > vmm.maxx) {
                vmm.maxx = mmat->vertexData[i].x;
            }

            if (vmm.miny > mmat->vertexData[i].y) {
                vmm.miny = mmat->vertexData[i].y;
            }
            else if (mmat->vertexData[i].y > vmm.maxy) {
                vmm.maxy = mmat->vertexData[i].y;
            }

            if (vmm.minz > mmat->vertexData[i].z) {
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
            reinterpret_cast<unsigned int*>(mmat->normalData)[i] = readBuff->ReadU32();
        }
    }

    if (!(type & 0x200)) {
        if (!(type & 1)) {
            for (i = 0; i < mmat->vertexNum; i++) {
                reinterpret_cast<unsigned int*>(mmat->colorData)[i] = readBuff->ReadU32();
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
            reinterpret_cast<unsigned int*>(mmat->stData)[i] = readBuff->ReadU32();
        }
    }
}

void ccStream::Decode_Model()
{
    float vertexScale;
    unsigned short mtype;
    unsigned short flag;
    unsigned short mmatNum;
    short zoffs;
    ccModelChunk* chunk;
    ccMmatChunk* mmat;
    ccVertexMinMum vmm;
    ccChunkIndex* mmatIndex;
    int c;
    ccChunkIndex* index;
    index = ChunkIndexOf(this, readBuff->ReadU32());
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
    if (mmatNum == 0) {
        index->chunk = 0;
        return;
    }

    if (index->chunk && index->chunk != reinterpret_cast<ccChunkBasis*>(4)) {
        ccHalt();
    }

    chunk = static_cast<ccModelChunk*>(ccMalloc(sizeof(ccModelChunk) + mmatNum * sizeof(ccMmatChunk)));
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
    vmm.minx = vmm.miny = vmm.minz = 0x10000;
    vmm.maxx = vmm.maxy = vmm.maxz = -0x10000;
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
        vmm.minx = (vmm.minx << 1) + c;
        vmm.maxx = (vmm.maxx << 1) + c;
        c = -((vmm.maxy - vmm.miny) >> 1);
        vmm.miny = (vmm.miny << 1) + c;
        vmm.maxy = (vmm.maxy << 1) + c;
        c = -((vmm.maxz - vmm.minz) >> 1);
        vmm.minz = (vmm.minz << 1) + c;
        vmm.maxz = (vmm.maxz << 1) + c;
    }

    ccBbox_SetBox(&chunk->bbox, &vmm, chunk->vertexScale);
}

void ccStream::Decode_Anime()
{
    ccAnmChunk* chunk;
    unsigned int size;
    unsigned int frameMax;
    unsigned int* data;
    ccChunkIndex* index;

    index = &chunkIndex[readBuff->ReadU32()];
    frameMax = readBuff->ReadU32();
    size = readBuff->ReadU32();
    chunk = (ccAnmChunk*)ccMalloc(sizeof(ccAnmChunk) + size * 4);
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
    chunk->data = data = (unsigned int*)(chunk + 1);
    chunk->stream = this;
    chunk->ambient = 0x80000000;
    MakeAnimeIndex(chunk);
}

void ccStream::Decode_Clump()
{
    ccClumpChunk* chunk;
    unsigned int objNum;
    int i;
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

void ccStream::Decode_Shadow()
{
    class S {
    public:
        CCSTRM_SHADOW shd;
    } s[1];
    ccShadowChunk* chunk;
    ccChunkIndex* index;

    readBuff->ReadStruct(s, sizeof(s));
    index = &chunkIndex[s->shd.myID];
    if (s->shd.myID) {
        chunk = (ccShadowChunk*)index->chunk;
        switch (reinterpret_cast<unsigned int>(chunk)) {
        case 4:
        case 0:
            chunk = (ccShadowChunk*)ccMalloc(sizeof(ccShadowChunk));
            ((ccChunkBasis*)chunk)->index = index;
            index->ccstag = 0x1800;
            index->chunk = (ccChunkBasis*)chunk;
            chunk->pri = 0;
            break;
        }
    }
    else {
        ccLayerChunkTbl* table = layerChunkTbl;

        if (!table) {
            ccHalt();
        }

        chunk = table->defaultShadowChunk;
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

void ccStream::Decode_Layer()
{
    unsigned short layerNum;
    class StreamLayer {
    public:
        /* 0x00 */ unsigned char layerType;
        /* 0x04 */ ccChunkIndex* layerIndex;
    }* sltbl; /* size 0x8 */
    unsigned int lnum;
    unsigned int dlnum;
    unsigned int snum;
    unsigned int dsnum;
    unsigned int i;
    int pri;
    ccLayerChunk* layerChunk;
    ccShadowChunk* shadowChunk;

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
        sltbl[i].layerIndex = OptionalChunkIndexOf(this, readBuff->ReadU32());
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

    ccLayerChunkTbl* tbl = new ccLayerChunkTbl(lnum + 1 - dlnum, snum + 1 - dsnum);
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

                // 4: chunk not decoded yet
                switch (reinterpret_cast<unsigned int>(shadowChunk)) {
                case 4:
                case 0:
                    shadowChunk = new ccShadowChunk;
                    sltbl[i].layerIndex->ccstag = 0x1800;
                    sltbl[i].layerIndex->chunk = reinterpret_cast<ccChunkBasis*>(shadowChunk);
                    break;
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
    if (index->ccstag == 0x100) {
        ccObjChunk* chunk = (ccObjChunk*)index->chunk;
        chunk->succession = succession;
        chunk->modifierIndex = modifierIndex;
        chunk->layerIndex = layerIndex;
        chunk->slayerIndex = slayerIndex;
    }
    else if (index->ccstag == 0xE00) {
        ccEffChunk* chunk = (ccEffChunk*)index->chunk;
        chunk->succession = succession;
        chunk->layerIndex = layerIndex;
    }
    else if (index->ccstag == 0xA00) {
        ccExtObjChunk* chunk = (ccExtObjChunk*)index->chunk;
        chunk->succession = succession;
        chunk->modifierIndex = modifierIndex;
        chunk->layerIndex = layerIndex;
        chunk->slayerIndex = slayerIndex;
    }
    else {
        ccObj2Chunk* chunk = new ccObj2Chunk;
        chunk->succession = succession;
        chunk->modifierIndex = modifierIndex;
        chunk->layerIndex = layerIndex;
        chunk->slayerIndex = slayerIndex;
        index->ccstag = 0x2000;
        index->chunk = chunk;
    }
}

void ccStream::Decode_Obj()
{
    ccChunkIndex* shadowIndex;
    unsigned int succession;
    ccChunkIndex* modifierIndex;
    ccChunkIndex* layerIndex;
    ccChunkIndex* slayerIndex;
    ccObj2Chunk* obj2chunk;
    ccObjChunk* chunk;
    ccChunkIndex* index;
    ccChunkIndex* parentIndex;
    ccChunkIndex* objectIndex;

    index = &chunkIndex[readBuff->ReadU32()];
    parentIndex = &chunkIndex[readBuff->ReadU32()];
    objectIndex = &chunkIndex[readBuff->ReadU32()];
    shadowIndex = 0;
    if (version >= 0x96) {
        shadowIndex = OptionalChunkIndexOf(this, readBuff->ReadU32());
    }

    succession = 0;
    modifierIndex = 0;
    layerIndex = 0;
    slayerIndex = 0;
    if (index->ccstag == 0x2000) {
        obj2chunk = (ccObj2Chunk*)index->chunk;
        succession = obj2chunk->succession;
        modifierIndex = obj2chunk->modifierIndex;
        layerIndex = obj2chunk->layerIndex;
        slayerIndex = obj2chunk->slayerIndex;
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

void ccStream::Decode_ExtObj()
{
    unsigned int succession;
    ccChunkIndex* modifierIndex;
    ccChunkIndex* layerIndex;
    ccChunkIndex* slayerIndex;
    ccObj2Chunk* obj2chunk;
    ccExtObjChunk* chunk;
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
        succession = obj2chunk->succession;
        modifierIndex = obj2chunk->modifierIndex;
        layerIndex = obj2chunk->layerIndex;
        slayerIndex = obj2chunk->slayerIndex;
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

void ccStream::Decode_Eff()
{
    CCSTRM_EFF s[1];
    unsigned int succession;
    ccChunkIndex* layerIndex;
    ccObj2Chunk* obj2chunk;
    ccEffChunk* chunk;
    int i;
    ccChunkIndex* index;
    ccChunkIndex* texIndex;

    readBuff->ReadStruct(s, sizeof(s));
    index = &chunkIndex[s->myID];
    texIndex = &chunkIndex[s->texID];
    succession = 0;
    layerIndex = 0;
    if (index->ccstag == 0x2000) {
        obj2chunk = (ccObj2Chunk*)index->chunk;
        succession = obj2chunk->succession;
        layerIndex = obj2chunk->layerIndex;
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

void ccStream::Decode_Hit()
{
    CCSTRM_HIT s[1];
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
    unsigned int vertexNum;
    ccHitChunk* chunk;
    HIT_MODEL* hitModel;
    HIT_OBJECT* hitObject;
    HIT_POLYGON* hitPolygon;
    int i;
    ccChunkIndex* index;
    ccChunkIndex* modelIndex;
    readBuff->ReadStruct(s, sizeof(s));
    index = ChunkIndexOf(this, s->myID);
    modelIndex = ChunkIndexOf(this, s->parentID);
    if (s->hmatNum) {
        chunk = static_cast<ccHitChunk*>(ccMalloc(sizeof(ccHitChunk)));
        chunk->next = hitChunkRoot;
        hitChunkRoot = chunk;
        chunk->index = index;
        chunk->modelIndex = modelIndex;
        index->ccstag = 0xB00;
        index->chunk = chunk;
        h->v[2][3] = h->v[1][3] = h->v[0][3] = 0.0f;
        h->xmin = h->ymin = h->zmin = 16777216.0f;
        h->xmax = h->ymax = h->zmax = -16777216.0f;
        s->totalVertexNum /= 3;
        hitModel = static_cast<HIT_MODEL*>(ccMalloc(sizeof(HIT_MODEL) + sizeof(HIT_OBJECT) + s->totalVertexNum * sizeof(HIT_POLYGON)));
        hitObject = reinterpret_cast<HIT_OBJECT*>(hitModel + 1);
        hitPolygon = reinterpret_cast<HIT_POLYGON*>(hitObject + 1);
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

void ccStream::Decode_Material()
{
    float transparency;
    unsigned short cropU;
    unsigned short cropV;
    ccMaterialChunk* chunk;
    ccChunkIndex* index;
    ccChunkIndex* tex;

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

void ccStream::Decode_Light()
{
    short type;
    ccLightChunk* chunk;
    ccChunkIndex* index;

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
    bltIndex = 0;
    s->desc.pos.y = 0;
    s->desc.pos.x = 0;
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
    if (!(s->desc.pos.x | s->desc.pos.y)) {
        f = 1;
    }
    else if (s->desc.pos.x < 0x300) {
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
    alpha = 0;
    s->dataAdrs = chunk->bltData ? (unsigned int*)chunk->bltData->dataAdrs : 0;
    if (s->desc.psm == 0x13) {
        for (i = 0; i < s->dataSize; i++) {
            d = readBuff->ReadU32();
            s->dataAdrs[clut256Tbl[i]] = d;
            alpha |= d & 0xFF000000;
        }
    }
    else {
        for (i = 0; i < s->dataSize; i++) {
            d = readBuff->ReadU32();
            s->dataAdrs[i] = d;
            alpha |= d & 0xFF000000;
        }
    }

    s->desc.flag |= (alpha & 0x7F000000) == 0 ? 0 : 4;
    if (!(s->desc.flag & 1)) {
        chunk->bltData->LoadData();
        chunk->DelBltData();
    }

    chunk->flag = s->desc.flag;
    if (bltIndex && bltIndex->name[0]) {
        chunk->AddBltGrp(bltIndex);
    }
}

void ccStream::Decode_Texture()
{
    class S {
    public:
        ccTexChunkDesc desc;
        ccBltData* bltData;
        u_long128* dataAdrs;
        unsigned int dataSize;
        unsigned short w;
        unsigned short h;
    } s[1];
    ccChunkIndex* bltIndex;
    unsigned int i;
    unsigned short w;
    unsigned short h;
    unsigned int dataSize;
    unsigned int alpha;
    int j;
    unsigned int size;
    unsigned int* dp;
    int f;
    static const short warnPos[4][2] = { { 0x380, 0 }, { 0x3C0, 0 }, { 0x3C0, 0x200 }, { 0x3C0, 0x300 } };
    ccChunkIndex* index;
    ccChunkIndex* clutIndex;
    ccTexChunk* chunk;
    bltIndex = 0;
    index = ChunkIndexOf(this, readBuff->ReadU32());
    clutIndex = ChunkIndexOf(this, readBuff->ReadU32());
    if (version >= 0x92) {
        bltIndex = ChunkIndexOf(this, readBuff->ReadU32());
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

    w = 1 << s->desc.tw;
    h = 1 << s->desc.th;
    s->dataSize = 0;
    for (i = 0; i <= s->desc.mipmap; i++) {
        s->desc.pos[i].x = 0;
        s->desc.pos[i].y = 0;
        dataSize = ccGetTexTransSize(s->desc.psm, w, h) * 4;
        s->dataSize += dataSize;
    }

    if (index->chunk && index->chunk != reinterpret_cast<ccChunkBasis*>(4)) {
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
        dp = reinterpret_cast<unsigned int*>(TextureDataOf(chunk, j));
        s->desc.pos[j].x = readBuff->ReadU16();
        s->desc.pos[j].y = readBuff->ReadU16();
        size = readBuff->ReadU32();
        if (size) {
            do {
                dataSize = readBuff->ReadU32();
                *dp++ = dataSize;
                size--;
                alpha |= dataSize >> 24;
            } while (size);
        }
    }

    if (!clutIndex) {
        if (!(alpha & 0x7F)) {
            s->desc.flag |= 4;
        }
    }

    for (i = 0; i <= s->desc.mipmap; i++) {
        f = 0;
        if (!(s->desc.pos[i].x | s->desc.pos[i].y)) {
            f = 1;
        }
        else if (s->desc.pos[i].x < 0x300) {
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
    j = 0;
    if (!(s->desc.flag & 1)) {
        for (; j <= chunk->mipmap; j++) {
            chunk->bltData[j].LoadData();
        }

        chunk->DelBltData();
    }

    chunk->flag = s->desc.flag;
    if (bltIndex && bltIndex->name[0]) {
        chunk->AddBltGrp(bltIndex);
    }
}

void ccStream::Decode_Pcm()
{
    class S {
    public:
        CCSTRM_PCM setPcm;
    } s;
    int i;
    int j;
    unsigned int* adrs;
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

void ccStream::DecodeFrameSection()
{
    unsigned int nowf;
    unsigned int decf;
    int add;
    noteRoot->DelAll();
    noteRoot = 0;
    switch (ctrl & 0x20) {
    default: {
        ctrl &= ~0x20;
        if (frameOffsetTbl) {
            readBuff->SetReadPointer(reinterpret_cast<void*>(frameOffsetTbl[0]));
            if (frameSpd != 256) {
                drawLayerList->SetTransparency(0.0f);
            }

            frameNow = 1;
            DecodeFrameChunk(0, 1, 0);
        }

        return;
    }
    case 0: {
        nowf = decf = frameNow;
        add = 0;
        if (ctrl & 4) {
            ctrl &= ~4;
            goto advance;
        }

        if (~ctrl & 1) {
advance:
            frameCnt += frameSpd;
            add = frameCnt >> 8;
            frameCnt = static_cast<signed char>(frameCnt);
        }

        if (add >= 0) {
            decf += add;
            if (decf > frameEnd) {
                ctrl |= 1;
                decf = frameEnd;
            }

            if (decf != nowf) {
                if (frameOffsetTbl) {
                    unsigned int i;
                    for (i = decf; i > nowf; i--) {
                        if (frameOffsetTbl[i]) {
                            readBuff->SetReadPointer(reinterpret_cast<void*>(frameOffsetTbl[i]));
                            break;
                        }
                    }
                }

                if (frameSpd != 256) {
                    drawLayerList->SetTransparency(0.0f);
                }

                frameNow = decf;
                decf = DecodeFrameChunk(nowf, decf, 0);
                if (decf == static_cast<unsigned int>(-1)) {
                    state |= 4;
                    state |= 0x10;
                }
                else if (decf == static_cast<unsigned int>(-2)) {
                    state |= 4;
                    state |= 0x10;
                    ResetScene();
                }
            }
        }
        else {
            if (decf < static_cast<unsigned int>(1 - add)) {
                decf = 1;
                ctrl |= 1;
            }
            else {
                decf += add;
            }

            if (decf < nowf && frameOffsetTbl) {
                unsigned int i;
                for (i = decf;; i--) {
                    if (frameOffsetTbl[i]) {
                        readBuff->SetReadPointer(reinterpret_cast<void*>(frameOffsetTbl[i]));
                        if (frameSpd != 256) {
                            drawLayerList->SetTransparency(0.0f);
                        }

                        frameNow = decf;
                        DecodeFrameChunk(i, decf, 0);
                        break;
                    }
                }
            }
        }
        break;
    }
    }
}

unsigned int ccStream::DecodeFrameChunk(unsigned int nowf, unsigned int decf, int over)
{
    int oberCheckSave;
    unsigned int dp;
    unsigned short fchunk;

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
        case 0x108:
            DecodeF_Note(nowf);
            break;
        case 0xFF01: {
            nowf = DecodeF_Top();
            if (frameOffsetTbl && nowf < frameMax) {
                frameOffsetTbl[nowf] = dp;
            }
            break;
        }
        case 5:
            Decode_Frame();
            break;
        case 0x2201:
            DecodeF_Pcm();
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

void ccStream::DecodeF_Pcm()
{
    class S {
    public:
        CCSTRM_FSET_PCM fsetPcm;
    } s;
    int i;
    int j;
    unsigned int* adrs;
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

void ccStream::DecodeF_Material()
{
    ccAnmModifyMat* mma;
    ccMaterial* material;
    unsigned int myID;
    unsigned int flag;
    int i;
    S1 s;

    myID = readBuff->ReadU32();
    flag = readBuff->ReadU32();
    if (!(flag & 2)) {
        s.uf = readBuff->ReadFloat();
    }

    if (!(flag & 2)) {
        s.vf = readBuff->ReadFloat();
    }

    // 12 fractional bits; wraps as signed 16-bit
    s.u = static_cast<int>(4096.0f * s.uf);
    s.v = static_cast<int>(4096.0f * s.vf);
    mma = static_cast<ccAnmModifyMat*>(SubstOf(this, myID));
    if (mma) {
        for (i = 0; i < mma->substNum; i++) {
            material = mma->substTbl[i];
            material->u = static_cast<short>(s.u) - material->chunk->cropU;
            material->v = static_cast<short>(s.v) - material->chunk->cropV;
        }
    }
}

void ccStream::DecodeF_Morpher()
{
    class S {
    public:
        CCSTRM_FSET_MORPHER f;
        CCSTRM_FSET_MORPHER_TBL t;
    } s[1];
    int i;
    int tnum;
    ccMorpher* morpher;
    int num;
    ccModel* targetModel;
    readBuff->ReadStruct(&s->f, sizeof(s->f));
    tnum = s->f.targetNum;
    morpher = (ccMorpher*)SubstOf(this, s->f.myID);
    if (morpher) {
        num = 0;
        for (i = 0; i < tnum; i++) {
            readBuff->ReadStruct(&s->t, sizeof(s->t));
            targetModel = (ccModel*)SubstOf(this, s->t.targetID);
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

void ccStream::DecodeF_Shadow()
{
    class S {
    public:
        CCSTRM_FSET_SHADOW f;
        sceVu0FMATRIX m;
        sceVu0FVECTOR rot;
        sceVu0FVECTOR vec;
        float tp;
    } s[1];
    ccStreamShadow* shadow;

    readBuff->ReadStruct(&s->f, sizeof(s->f));
    shadow = static_cast<ccStreamShadow*>(SubstOf(this, s->f.myID));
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

inline void ccEffObj::SetTransparency(float t)
{
    ccCoord::SetTransparency(t);
    eff.transparency = t;
}

void ccStream::DecodeF_Obj()
{
    class S2 {
    public:
        sceVu0FVECTOR pos;
        sceVu0FVECTOR rot;
        sceVu0FVECTOR scale;
    } s2[1];
    CCSTRM_FSET_OBJ s[1];
    ccCoord* coord;
    ccObj* obj;
    ccEffObj* eff;

    readBuff->ReadStruct(s, sizeof(s));
    coord = static_cast<ccCoord*>(SubstOf(this, s->myID));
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

void ccStream::DecodeF_Camera()
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR rot;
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
    s->ivec[2] = (s->rgb >> 16) & 0xFF;
    s->ivec[3] = 0;
    sceVu0ITOF0Vector(s->fvec, s->ivec);
    sceVu0MulVector(ambient, s->fvec, col255to1Vector);
}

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

void ccStream::DecodeF_DirectLight()
{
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
    ccDirectLight* light;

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
        light->fallOff2 = light->fallOff * light->fallOff;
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

void ccStream::DecodeF_SpotLight()
{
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
    ccSpotLight* light;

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
        light->hotSpotTan = tanf(light->hotSpot);
        light->fallOff = s->fallOff;
        light->fallOffTan = tanf(light->fallOff);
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

void ccStream::DecodeF_OmniLight()
{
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
    ccOmniLight* light;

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
        light->farDownEnd2 = light->farDownEnd * light->farDownEnd;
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

void ccStream::DecodeF_ModelVertex()
{
    unsigned int myID;
    unsigned int mmatNum;
    unsigned int vertexNum;
    unsigned int i;
    unsigned int j;
    ccCoord* coord;
    ccModel* model;
    ccMmat* mmat;

    myID = readBuff->ReadU32();
    mmatNum = readBuff->ReadU32();
    coord = static_cast<ccCoord*>(SubstOf(this, myID));
    if (!coord) {
        goto skip;
    }

    switch (coord->ccstag) {
    case 0x100:
        model = static_cast<ccObj*>(coord)->model;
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
            break;
        }

        // Fall through
    default:
skip:
        for (i = 0; i < mmatNum; i++) {
            vertexNum = readBuff->ReadU32();
            for (j = 0; j < vertexNum; j++) {
                readBuff->ReadS16();
                readBuff->ReadS16();
                readBuff->ReadS16();
            }

            readBuff->ReadPadding(4);
        }
        break;
    }
}

void ccStream::DecodeF_ModelNormal()
{
    unsigned int myID;
    unsigned int mmatNum;
    unsigned int vertexNum;
    unsigned int i;
    unsigned int j;
    ccCoord* coord;
    ccModel* model;
    ccMmat* mmat;

    myID = readBuff->ReadU32();
    mmatNum = readBuff->ReadU32();
    coord = static_cast<ccCoord*>(SubstOf(this, myID));
    if (!coord) {
        goto skip;
    }

    switch (coord->ccstag) {
    case 0x100:
        model = static_cast<ccObj*>(coord)->model;
        if (model) {
            for (mmat = model->mmat; mmat < model->mmat + model->mmatNum; mmat++) {
                vertexNum = readBuff->ReadU32();
                for (j = 0; j < vertexNum; j++) {
                    reinterpret_cast<int*>(mmat->normalData)[j] = readBuff->ReadS32();
                }
            }
            break;
        }

        // Fall through
    default:
skip:
        for (i = 0; i < mmatNum; i++) {
            vertexNum = readBuff->ReadU32();
            for (j = 0; j < vertexNum; j++) {
                readBuff->ReadS32();
            }
        }
        break;
    }
}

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

static inline void FreeCtrlWork(ccAnm* anm)
{
    if (anm->workRoot) {
        ccAnmCtrlWork* next;
        ccAnmCtrlWork* now;

        now = anm->workRoot;
        while (now) {
            next = now->next;
            ccFree(now);
            now = next;
        }

        anm->workRoot = 0;
    }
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

    FreeCtrlWork(this);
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

void ccAnm::DeleteAnmIndex()
{
    ccAnmIndex* l_anmIndex;
    unsigned int l_indexNum;
    unsigned int i;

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

// Offset is relative to the material's crop origin
static inline void SetMaterialUV(ccMaterial* material, int u, int v)
{
    material->u = u - material->chunk->cropU;
    material->v = v - material->chunk->cropV;
}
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
        S1* s = (S1*)ccSpadAlloc(sizeof(S1));
        ccAnmMatCtrl* ctrl = (ccAnmMatCtrl*)wp->ctrl;
        ccAnmModifyMat* mma;
        ccMaterial* material;
        int i;

        ccAnmCtrlFloat_Set(s->uf, work, time, ctrl->flag.upos, 0.0f);
        ccAnmCtrlFloat_Set(s->vf, work, time, ctrl->flag.vpos, 0.0f);
        s->u = (int)(4096.0f * s->uf);
        s->v = (int)(4096.0f * s->vf);
        mma = (ccAnmModifyMat*)wp->anmIndex->subst;
        for (i = 0; i < mma->substNum; i++) {
            material = mma->substTbl[i];
            SetMaterialUV(material, s->u, s->v);
        }

        ccSys->spadAdrs = (unsigned int)s;
        break;
    }
    case 0x603: {
        SLightWork* s0 = (SLightWork*)ccSpadAlloc(sizeof(*s0));
        ccDistantLight* light0 = (ccDistantLight*)wp->anmIndex->subst;
        ccAnmDistantLightCtrl* ctrl0 = (ccAnmDistantLightCtrl*)wp->ctrl;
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
        SLightWork* s1 = (SLightWork*)ccSpadAlloc(sizeof(*s1));
        ccDirectLight* light1 = (ccDirectLight*)wp->anmIndex->subst;
        ccAnmDirectLightCtrl* ctrl1 = (ccAnmDirectLightCtrl*)wp->ctrl;
        ccAnmCtrlFVec3_Set(s1->trans, work, time, ctrl1->flag.trans);
        ccAnmCtrlRot_Set(s1->rot, work, time, ctrl1->flag.rot);
        ccAnmCtrlColor_Set(&s1->color[0], work, time, ctrl1->flag.color);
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
        light1->fallOff2 = light1->fallOff * light1->fallOff;
        ccSys->spadAdrs = (unsigned int)s1;
        break;
    }
    case 0x607: {
        SLightWork* s2 = (SLightWork*)ccSpadAlloc(sizeof(SLightWork));
        ccSpotLight* light2 = (ccSpotLight*)wp->anmIndex->subst;
        ccAnmSpotLightCtrl* ctrl2 = (ccAnmSpotLightCtrl*)wp->ctrl;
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
        ccOmniLight* light3 = (ccOmniLight*)wp->anmIndex->subst;
        ccAnmOmniLightCtrl* ctrl3 = (ccAnmOmniLightCtrl*)wp->ctrl;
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
        light3->farDownEnd2 = light3->farDownEnd * light3->farDownEnd;
        ccSys->spadAdrs = (unsigned int)s3;
        break;
    }
    }
}

static inline void AddModifyMatName(ccAnmModifyMatAll* mma, char (*name)[30])
{
    mma->modifyMatTbl[mma->matNum++].name = name;
}

// matNum entries, 16 substitutes each
static inline ccAnmModifyMatAll* NewModifyMatAll(int matNum)
{
    ccAnmModifyMatAll* mma;
    unsigned int i;

    mma = (ccAnmModifyMatAll*)ccMalloc(matNum * (sizeof(ccAnmModifyMat) + 16 * sizeof(ccMaterial*)) + sizeof(ccAnmModifyMatAll));
    mma->modifyMatNum = matNum;
    mma->matNum = 0;
    mma->substTbl = (ccMaterial**)&mma->modifyMatTbl[matNum];
    for (i = 0; i < matNum; i++) {
        mma->modifyMatTbl[i].substTbl = &mma->substTbl[i * 16];
        mma->modifyMatTbl[i].substNum = 0;
    }

    return mma;
}

static inline void AddSubstMaterial(ccAnmModifyMatAll* mma, ccMaterial* material)
{
    int m;
    int n;

    for (m = 0; m < mma->modifyMatNum; m++) {
        if (ccCmpChunkName(*mma->modifyMatTbl[m].name, material->chunk->index->name)) {
            int num = mma->modifyMatTbl[m].substNum;
            ccMaterial** tbl = mma->modifyMatTbl[m].substTbl;

            for (n = 0; n < num; n++) {
                if (tbl[n] == material) {
                    return;
                }
            }

            mma->modifyMatTbl[m].substTbl[mma->modifyMatTbl[m].substNum++] = material;
            return;
        }
    }
}

void ccAnm::SetAnm(ccAnmChunk* l_anmChunk, unsigned int)
{
    unsigned int i;
    unsigned int j;
    unsigned int matNo;
    ccAnmClumpList* cl;
    ccObj* obj;
    ccModel* model;
    ccChunkIndex* index;
    unsigned int l_indexNum;
    ccAnmIndexTbl* l_anmIndexTbl;
    ccChunkIndex** l_indexTbl;
    ccAnmIndex* l_anmIndex;
    ccCoord* coord;
    ccModel** modelTblP0;
    ccLight* light;
    ccModel** modelTblP1;
    ccModelChunk* modelChunk;
    ccExtObjChunk* chunk;
    static ccModel* modelTbl[64];
    if (anmIndex) {
        DeleteAnmIndex();
    }

    FreeCtrlWork(this);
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
        index = ccGetExternalIndex(l_anmIndexTbl[i].index);
        l_indexTbl[i] = index;
    }

    l_anmIndex = anmIndex = (ccAnmIndex*)ccMalloc(l_indexNum * sizeof(ccAnmIndex));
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
        modifyMat = NewModifyMatAll(l_anmChunk->matNum);
        for (i = 0; i < l_indexNum; i++) {
            index = l_anmIndexTbl[i].index;
            if (index->ccstag == 0x200) {
                AddModifyMatName(modifyMat, (char(*)[30])index->name);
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
                        for (j = 0; j < model->useMatNum; j++) {
                            AddSubstMaterial(modifyMat, model->useMatTbl[j]);
                        }
                    }
                }
                break;
            case 0xE00:
            case 0xD00:
                ccHalt();
                break;
            }
        }
    }

    modelTblP0 = modelTbl;
    matNo = 0;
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
                        for (j = 0; j < obj->model->useMatNum; j++) {
                            AddSubstMaterial(modifyMat, obj->model->useMatTbl[j]);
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
                l_anmIndex[i].subst = &modifyMat->modifyMatTbl[matNo++];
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
        switch (l_indexTbl[i]->ccstag) {
        case 0x100:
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
            break;
        }
    }

    for (i = 0; i < l_indexNum; i++) {
        index = l_indexTbl[i];
        index->anmIndex = 0;
    }

    ccFree(l_indexTbl);
}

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

    if (f == false) {
        ccHalt();
    }

    return 0;
}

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

void ccAnm::SetHitMatrix()
{
    int i;
    ccObj* obj;

    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x100:
            obj = (ccObj*)anmIndex[i].subst;
            if (obj->model) {
                obj->UpdateLWMatrix();
                obj->model->SetHitMatrix(obj);
            }
            break;
        }
    }
}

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

int ccAnm::_AnimateForward(unsigned int addframe)
{
    unsigned int fnow;
    unsigned int fdec;
    unsigned int fmax;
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

    stream->readBuff = &reader;
    frameCnt = fdec & 0xFF;
    frameNow = (fdec >>= 8);
    if (fnow != fdec) {
        stream->anm = this;
        stream->anmIndex = anmIndex;
        flg = 0;
        fnow = stream->DecodeFrameChunk(fnow, fdec, 0);
        if (fnow == static_cast<unsigned int>(-2)) {
            for (now = workRoot; now; now = now->next) {
                ResetAnmCtrlWork(now);
            }

            reader.SetDataAdrs(anmChunk->data);
            frameNow = 0;
            frameCnt = 0;
        }
        else if (fnow == static_cast<unsigned int>(-1)) {
            flg = 1;
        }
    }

    return flg;
}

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

static inline ccView* ActiveViewOf()
{
    return ccLayer::active->view;
}

void ccAnm::Draw()
{
    int i;
    ccView* saveView;
    ccView* localView;
    unsigned int saveAmbient;

    if (cam) {
        saveView = ActiveViewOf();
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

static inline void SetEffectFog(ccEffObj* object, int sw)
{
    object->eff.SetPrim(FogPrim(object->eff.GetPrim(), sw));
}

void ccAnm::SetFogSw(int sw)
{
    int i;
    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x100:
            ((ccObj*)anmIndex[i].subst)->fogSW = sw;
            break;
        case 0xE00:
            SetEffectFog(static_cast<ccEffObj*>(anmIndex[i].subst), sw);
            break;
        }
    }
}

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

static inline void SetModelBlendType(ccModel* model, int type)
{
    *reinterpret_cast<unsigned long*>(&model->alpha) = alphaBlendTbl[type];
    if (type == 0) {
        model->SetRenderState(S_ZWRITEENABLE, 1);
        model->flag &= ~0x20;
    }
    else {
        model->SetRenderState(S_ZWRITEENABLE, 0);
        model->flag |= 0x20;
    }
}

void ccAnm::SetBlendType(unsigned char type)
{
    int i;

    for (i = 0; i < anmChunk->indexNum; i++) {
        switch (anmIndex[i].ccstag) {
        case 0x100:
            if (((ccObj*)anmIndex[i].subst)->model) {
                SetModelBlendType(((ccObj*)anmIndex[i].subst)->model, type);
            }
            break;
        case 0xE00:
            ((ccEffObj*)anmIndex[i].subst)->eff.SetBlendType(type);
            break;
        }
    }
}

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
