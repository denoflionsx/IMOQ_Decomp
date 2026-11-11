#ifndef LIBCC3D_EFF_H
#define LIBCC3D_EFF_H

#include "libgraph.h"
#include "libvu0.h"
#include "system/renderstate.h"
#include "system/syshelper.h"

class ccChunkIndex;
class ccClutChunk;
class ccEffChunk;
class ccEffUVPat;
class ccTexChunk;

class ccTex {
public:
    /* 0x0 */ ccTexChunk* texChunk;
    /* 0x4 */ ccClutChunk* clutChunk;
    /* 0x8 */ unsigned int dupFlag;

#ifdef LIBCC3D_IMPL
    // Binds a texture and its CLUT, skipping unresolved chunk links. The name is ours.
    void Set(ccTexChunk* t);
    // Replaces the texture, keeping the CLUT when the new texture has none. The name is ours.
    void Change(ccTexChunk* t);
#endif
}; /* size 0xc */
typedef char check_size_ccTex[sizeof(ccTex) == 0xc ? 1 : -1];

class ccMaterialChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccMaterialChunk* next;
    /* 0x0C */ ccChunkIndex* texIndex;
    /* 0x10 */ float transparency;
    /* 0x14 */ unsigned short cropU;
    /* 0x16 */ unsigned short cropV;
}; /* size 0x18 */
typedef char check_size_ccMaterialChunk[sizeof(ccMaterialChunk) == 0x18 ? 1 : -1];

class ccMaterial {
public:
    /* 0x00 */ ccTex tex;
    /* 0x0C */ ccMaterialChunk* chunk;
    /* 0x10 */ float transparency;
    /* 0x14 */ unsigned short u;
    /* 0x16 */ unsigned short v;

#if defined(LIBCC3D_IMPL) || defined(LIBCCS_IMPL)
    // Provisional header boundary: extra declarations change MWCC literal ordering.
    void Init(ccMaterialChunk* chunk);
#endif
#ifdef LIBCC3D_IMPL
    // A copy shares the texture chunks but owns no duplicated data.
    ccMaterial(const ccMaterial& m)
    {
        tex.texChunk = m.tex.texChunk;
        tex.clutChunk = m.tex.clutChunk;
        tex.dupFlag = 0;
        chunk = m.chunk;
        transparency = m.transparency;
        u = m.u;
        v = m.v;
    }
#endif
#ifdef LIBCCS_IMPL
    ccMaterial(ccMaterialChunk* chunk)
    {
        Init(chunk);
    }
#endif
}; /* size 0x18 */
typedef char check_size_ccMaterial[sizeof(ccMaterial) == 0x18 ? 1 : -1];


class ccEff {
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

    ccEff(ccEffChunk* chunk, int n)
    {
        Init(chunk, n);
    }
#ifdef CCEFF_STREAM_CONSTRUCTOR
    ccEff(class ccStream* stream, const char* name, int n);
#endif
    void Init(ccEffChunk* chunk, int n);
    int GetPrim()
    {
        return prim;
    }
    void SetPrim(int value)
    {
        prim = value;
    }
    void Draw(float* pos, unsigned short frame);
    void Draw(unsigned short frame);
    void SetRenderState(CC_RENDER_STATE_TYPE type, int value);
#if defined(LIBCC3D_IMPL) || defined(CCEFF_DEFAULT_CTOR)
    ccEff()
    {
    }
#endif
#if defined(LIBCC3D_IMPL) || defined(LIBCCS2_IMPL) || defined(BOSSEFF_IMPL)
    void ChangeClut(ccClutChunk* clutChunk, ccClutChunk* check);
    void SetBlendType(int type);
#elif defined(CCEFF_CHANGE_CLUT)
    void ChangeClut(ccClutChunk* clutChunk, ccClutChunk* check);
#endif
#if defined(CCEFF_SET_BLEND_TYPE) && !defined(LIBCC3D_IMPL) && !defined(LIBCCS2_IMPL) && !defined(BOSSEFF_IMPL)
    void SetBlendType(int type);
#endif
}; /* size 0x70 */
typedef char check_size_ccEff[sizeof(ccEff) == 0x70 ? 1 : -1];

#endif
