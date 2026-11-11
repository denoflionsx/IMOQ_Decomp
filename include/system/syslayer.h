#ifndef SYSLAYER_H
#define SYSLAYER_H

#include "system/sysdl.h"
#include "system/sysview.h"

class _sceDmaTag;
class ccDLSortNode;
class ccTexChunk;
class ccLayer;
class ccView;

class ccDLSort {
public:
    /* 0x00 */ ccDLSortNode* root;

    ccDLSort();
    void Add(float z, _sceDmaTag* headTag, _sceDmaTag* tailTag);
    static ccDLSortNode* buffTop;
    static ccDLSortNode* buffNow;
    static ccDLSortNode* buffEnd;
}; /* size 0x4 */
typedef char check_size_ccDLSort[sizeof(ccDLSort) == 0x4 ? 1 : -1];

class ccLayer {
public:
    /* 0x00 */ ccLayer* next;
    /* 0x04 */ signed short priority;
    /* 0x06 */ signed char flipFlag;
    /* 0x08 */ ccDrawPacketCtrl packetCtrl;
    /* 0x28 */ ccDLSort sort;
    /* 0x2C */ ccView* view;
    /* 0x30 */ unsigned char viewFlag;
    /* 0x31 */ unsigned char page;
    /* 0x34 */ ccDrawPacket* dl;

    void SetFrame(float x, float y, float w, float h, float cx, float cy, float ax, float ay)
    {
        view->SetFrame(x, y, w, h, cx, cy, ax, ay);
    }

#ifdef WORLD_MAN_INIT_API
    void SetFrame(float x, float y, float w, float h)
    {
        view->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, 1.0f);
    }

#endif

    ccLayer();
    ccLayer(short pri, ccView* v);
    ~ccLayer();
    void Init(short pri, ccView* v);
    void Refresh();
    void OffFlipExcept();
    void OnFlipExcept();
    void Add();
    void Del();
    void MakePacketDrawBuffTrans(ccTexChunk* texChunk);
    static ccLayer* GetActive()
    {
        return active;
    }
    static void AddAll(_sceDmaTag* tag);
    static ccLayer* root;
    static ccLayer* active;
} __attribute__((aligned(16))); /* size 0x40 */
typedef char check_size_ccLayer[sizeof(ccLayer) == 0x40 ? 1 : -1];

extern ccLayer sysLayer;

// Declared here as well as in libcc3d_tex.h, each under the other's include guard: the type's position in a
// unit's declarations affects MWCC's later code generation (as does a new macro), and units matched against
// either order.
#ifndef LIBCC3D_TEX_H
class sceGsClamp {
public:
    /* 0x00 bit 0 */ unsigned long WMS : 2;
    /* 0x00 bit 2 */ unsigned long WMT : 2;
    /* 0x00 bit 4 */ unsigned long MINU : 10;
    /* 0x00 bit 14 */ unsigned long MAXU : 10;
    /* 0x00 bit 24 */ unsigned long MINV : 10;
    /* 0x00 bit 34 */ unsigned long MAXV : 10;
    /* 0x00 bit 44 */ unsigned long pad44 : 20;
}; /* size 0x8 */
#endif

class ccBufferSampling {
public:
    /* 0x00 */ sceGsClamp clamp;
    /* 0x08 */ float z;
    /* 0x0C */ float roll;
    /* 0x10 */ float sx;
    /* 0x14 */ float sy;
    /* 0x18 */ float cx;
    /* 0x1C */ float cy;
    /* 0x20 */ float ox;
    /* 0x24 */ float oy;
    /* 0x28 */ unsigned int color;
    /* 0x2C */ unsigned char page;
    /* 0x2D */ unsigned char blend;
    /* 0x2E */ unsigned char texuse;
    /* 0x30 */ signed short tbp;
    /* 0x32 */ signed short tw;
    /* 0x34 */ signed short th;
    /* 0x36 */ signed short psm;

    ccBufferSampling();
    void Init();
    void SetReflex(float scale, float r, unsigned int abgr);
    void SetShade(int blockSize, float zpos, unsigned int abgr);
    void SetShade(int _psm, int fx, int fy, int _tw, int _th, float zpos, unsigned int abgr);
    void MakePacket(ccLayer* layer);
}; /* size 0x38 */
typedef char check_size_ccBufferSampling[sizeof(ccBufferSampling) == 0x38 ? 1 : -1];

#endif
