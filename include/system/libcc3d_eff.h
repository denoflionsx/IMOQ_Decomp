// Billboard effects (ccEff, system/libcc3d.cpp). Kept apart from libcc3d.h so
// files that don't use them see no change.
#ifndef LIBCC3D_EFF_H
#define LIBCC3D_EFF_H

#include "libgraph.h"
#include "libvu0.h"
#include "system/syshelper.h"

class ccChunkIndex;
class ccClutChunk;
class ccEffChunk;
class ccEffUVPat;
class ccTexChunk;

class ccTex {  // size 0xc
public:
    /* 0x0 */ ccTexChunk* texChunk;
    /* 0x4 */ ccClutChunk* clutChunk;
    /* 0x8 */ unsigned int dupFlag;
};
typedef char check_size_ccTex[sizeof(ccTex) == 0xc ? 1 : -1];

class ccMaterialChunk : public ccChunkBasis {  // size 0x18
public:
    /* 0x08 */ ccMaterialChunk* next;
    /* 0x0C */ ccChunkIndex* texIndex;
    /* 0x10 */ float transparency;
    /* 0x14 */ unsigned short cropU;
    /* 0x16 */ unsigned short cropV;
};
typedef char check_size_ccMaterialChunk[sizeof(ccMaterialChunk) == 0x18 ? 1 : -1];

class ccMaterial {  // size 0x18
public:
    /* 0x00 */ ccTex tex;
    /* 0x0C */ ccMaterialChunk* chunk;
    /* 0x10 */ float transparency;
    /* 0x14 */ unsigned short u;
    /* 0x16 */ unsigned short v;
};
typedef char check_size_ccMaterial[sizeof(ccMaterial) == 0x18 ? 1 : -1];

// Render-state switches (DWARF from system/libcc3d.cpp; values as dumped).
enum CC_RENDER_STATE_TYPE {
    S_ZENABLE = 0x52434300,
    S_ZWRITEENABLE = 0x52434301,
};

class ccEff {  // size 0x70
public:
    /* 0x00 */ float x0;
    /* 0x04 */ float y0;
    /* 0x08 */ float x1;
    /* 0x0C */ float y1;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ float scaleX;
    /* 0x24 */ float scaleY;
    /* 0x28 */ float rotate;
    /* 0x2C */ unsigned int color;
    /* 0x30 */ unsigned short patNum;
    /* 0x32 */ signed short zoffs;
    /* 0x34 */ float transparency;
    /* 0x38 */ ccTex tex;
    /* 0x44 */ ccChunkIndex* index;
    /* 0x48 */ ccEffUVPat* pat;
    /* 0x4C */ unsigned int wh;
    /* 0x50 */ sceGsAlpha alpha;
    /* 0x58 */ unsigned long test;
    /* 0x60 */ unsigned short flag;
    /* 0x62 */ unsigned short prim;

    // Inline: the game's code calls only Init. The parameters are ours.
    ccEff(ccEffChunk* chunk, int n) { Init(chunk, n); }
    void Init(ccEffChunk* chunk, int n);
    void Draw(float* pos, unsigned short frame);
    void Draw(unsigned short frame);
    void SetRenderState(CC_RENDER_STATE_TYPE type, int value);
};
typedef char check_size_ccEff[sizeof(ccEff) == 0x70 ? 1 : -1];

#endif
