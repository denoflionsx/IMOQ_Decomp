#line 2 "D:\\usr\\RpgUS\\prog\\system\\syslayer.h"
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

// Also in libcc3d_tex.h; declaration order affects codegen
#ifndef LIBCC3D_TEX_H
class sceGsClamp {
public:
    /* 0x00 bit 0 */ ulong WMS : 2;
    /* 0x00 bit 2 */ ulong WMT : 2;
    /* 0x00 bit 4 */ ulong MINU : 10;
    /* 0x00 bit 14 */ ulong MAXU : 10;
    /* 0x00 bit 24 */ ulong MINV : 10;
    /* 0x00 bit 34 */ ulong MAXV : 10;
    /* 0x00 bit 44 */ ulong pad44 : 20;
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

class ccDLSortNode {
public:
    /* 0x00 */ float z;
    /* 0x04 */ ccDLSortNode* front;
    /* 0x08 */ ccDLSortNode* back;
    /* 0x0C */ _sceDmaTag* headTag;
    /* 0x10 */ _sceDmaTag* tailTag;

    void StoreDLNode(ccDrawPacketCtrl* packetCtrl);
}; /* size 0x14 */

class sceGsUv {
public:
    /* 0x00 bit 0 */ ulong U : 14;
    /* 0x00 bit 14 */ ulong pad14 : 2;
    /* 0x00 bit 16 */ ulong V : 14;
    /* 0x00 bit 30 */ ulong pad30 : 34;
}; /* size 0x8 */

class sceGsTexa {
public:
    /* 0x00 bit 0 */ ulong TA0 : 8;
    /* 0x00 bit 8 */ ulong pad08 : 7;
    /* 0x00 bit 15 */ ulong AEM : 1;
    /* 0x00 bit 16 */ ulong pad16 : 16;
    /* 0x00 bit 32 */ ulong TA1 : 8;
    /* 0x00 bit 40 */ ulong pad40 : 24;
}; /* size 0x8 */

class ccBufferSamplingBox {
public:
    /* 0x00 */ sceGsUv uv;
    /* 0x08 */ slong uvaddr;
    /* 0x10 */ sceGsXyz xyz;
    /* 0x18 */ slong xyzaddr;
}; /* size 0x20 */

class ccLayer_g0 {
public:
    /* 0x00 */ sceGsScissor scissor;
    /* 0x08 */ ulong scissorAdrs;
}; /* size 0x10 */

class ccLayer_d0 {
public:
    /* 0x00 */ sceDmaTag nextTag;
    /* 0x10 */ sceGifTag gifTag;
    /* 0x20 */ ccLayer_g0 g0;
}; /* size 0x30 */

class ccLayer_Packet {
public:
    /* 0x00 */ ccLayer_d0 d0;
}; /* size 0x30 */
typedef char check_size_ccLayer_Packet[sizeof(ccLayer_Packet) == 0x30 ? 1 : -1];

#endif
