// Billboard effects (ccEff, system/libcc3d.cpp). Kept apart from libcc3d.h so
// files that don't use them see no change.
#ifndef LIBCC3D_EFF_H
#define LIBCC3D_EFF_H

#include "libgraph.h"
#include "libvu0.h"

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
};
typedef char check_size_ccEff[sizeof(ccEff) == 0x70 ? 1 : -1];

#endif
