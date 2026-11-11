#include "include_asm.h"
#include "system/libcc3d.h"
#include "system/libcc3d_tex.h"
#include "system/sysdl.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/sysblt.h"
#include "system/system.h"
#include "stdlib.h"

// VU0 conversion to a sign-extended integer.
inline int Ftoi0(float f)
{
    int i;

    __asm__ volatile("qmtc2.ni %1, $vf1; vftoi0.x $vf1, $vf1; qmfc2.ni %0, $vf1; dsll32 %0, %0, 0; dsra32 %0, %0, 0" : "=r"(i) : "r"(f));
    return i;
}

inline int ScaleY(ccLayer* layer, float y)
{
    return Ftoi0(layer->view->layer_screen[1][1] * y) >> 4;
}

// A node of a layer's depth-sorted display list: a binary tree on z.
class ccDLSortNode {
public:
    /* 0x00 */ float z;
    /* 0x04 */ ccDLSortNode* front;
    /* 0x08 */ ccDLSortNode* back;
    /* 0x0C */ _sceDmaTag* headTag;
    /* 0x10 */ _sceDmaTag* tailTag;

    void StoreDLNode(ccDrawPacketCtrl* packetCtrl);
}; /* size 0x14 */

// Horizontal wave distortion of the frame buffer, one offset per line band.
class ccRasterNoize {
public:
    /* 0x00 */ ccLayer* layer;
    /* 0x04 */ short y;
    /* 0x06 */ short h;
    /* 0x08 */ unsigned int color;
    /* 0x0C */ unsigned short tbp0;
    /* 0x0E */ unsigned short tbw;
    /* 0x10 */ unsigned short tpsm;
    /* 0x12 */ short ampli[32];

    void Init(ccLayer* l_layer);
    void SetYH(int l_y, int l_h);
    void SetY(int l_y);
    void SetTex(unsigned int fx, unsigned int fy);
    void SetNoize(int max);
    void MakePacket();
}; /* size 0x54 */

// Applies a full-screen framebuffer blend.
class ccBufferReverce {
public:
    ccBufferReverce();
    void Init();
    void MakePacket();
}; /* size 0x1 */

class sceGsUv {
public:
    /* 0x00 bit 0 */ unsigned long U : 14;
    /* 0x00 bit 14 */ unsigned long pad14 : 2;
    /* 0x00 bit 16 */ unsigned long V : 14;
    /* 0x00 bit 30 */ unsigned long pad30 : 34;
}; /* size 0x8 */

class sceGsTexflush {
public:
    /* 0x00 */ unsigned long pad00;
}; /* size 0x8 */

class sceGsTexa {
public:
    /* 0x00 bit 0 */ unsigned long TA0 : 8;
    /* 0x00 bit 8 */ unsigned long pad08 : 7;
    /* 0x00 bit 15 */ unsigned long AEM : 1;
    /* 0x00 bit 16 */ unsigned long pad16 : 16;
    /* 0x00 bit 32 */ unsigned long TA1 : 8;
    /* 0x00 bit 40 */ unsigned long pad40 : 24;
}; /* size 0x8 */

class ccBufferSamplingBox {
public:
    /* 0x00 */ sceGsUv uv;
    /* 0x08 */ long uvaddr;
    /* 0x10 */ sceGsXyz xyz;
    /* 0x18 */ long xyzaddr;
}; /* size 0x20 */

class ccBufferSamplingPacket0 {
public:
    /* 0x00 */ sceDmaTag nextTag;
    /* 0x10 */ sceGifTag giftag;
    /* 0x20 */ sceGsTexflush texflush;
    /* 0x28 */ long texflushaddr;
    /* 0x30 */ sceGsTex0 tex0;
    /* 0x38 */ long tex0addr;
    /* 0x40 */ sceGsTex1 tex1;
    /* 0x48 */ long tex1addr;
    /* 0x50 */ sceGsClamp clamp1;
    /* 0x58 */ long clamp1addr;
    /* 0x60 */ sceGsAlpha alpha1;
    /* 0x68 */ long alpha1addr;
    /* 0x70 */ sceGsPabe pabe;
    /* 0x78 */ long pabeaddr;
    /* 0x80 */ sceGsTexa texa;
    /* 0x88 */ long texaaddr;
    /* 0x90 */ sceGsRgbaq rgbaq;
    /* 0x98 */ long rgbaqaddr;
    /* 0xA0 */ sceGsFba fba1;
    /* 0xA8 */ long fba1addr;
    /* 0xB0 */ sceGsZbuf zbuf;
    /* 0xB8 */ unsigned long zbufaddr;
    /* 0xC0 */ sceGsTest test;
    /* 0xC8 */ long testaddr;
    /* 0xD0 */ ccBufferSamplingBox box[4];
}; /* size 0x150 */

class ccBufferSamplingPacket1 {
public:
    /* 0x00 */ sceDmaTag nextTag;
    /* 0x10 */ sceGifTag giftag;
    /* 0x20 */ sceGsPabe pabe;
    /* 0x28 */ long pabeaddr;
    /* 0x30 */ sceGsFba fba1;
    /* 0x38 */ long fba1addr;
    /* 0x40 */ sceGsTexa texa;
    /* 0x48 */ long texaaddr;
    /* 0x50 */ sceGsTexflush texflush;
    /* 0x58 */ long texflushaddr;
    /* 0x60 */ sceGsTex0 tex0;
    /* 0x68 */ long tex0addr;
    /* 0x70 */ sceGsTex1 tex1;
    /* 0x78 */ long tex1addr;
    /* 0x80 */ sceGsClamp clamp1;
    /* 0x88 */ long clamp1addr;
    /* 0x90 */ sceGsTest test;
    /* 0x98 */ long testaddr;
    /* 0xA0 */ sceGsRgbaq rgbaq;
    /* 0xA8 */ long rgbaqaddr;
    /* 0xB0 */ sceGsXyoffset xyoffs;
    /* 0xB8 */ long xyoffsaddr;
    /* 0xC0 */ sceGsScissor scissor;
    /* 0xC8 */ long scissoraddr;
    /* 0xD0 */ sceGsZbuf zbuf;
    /* 0xD8 */ unsigned long zbufaddr;
    /* 0xE0 */ sceGsFrame frame1;
    /* 0xE8 */ long frame1addr;
    /* 0xF0 */ ccBufferSamplingBox box[4];
}; /* size 0x170 */

class ccBufferSamplingPacket2 {
public:
    /* 0x00 */ sceDmaTag nextTag;
    /* 0x10 */ sceGifTag giftag;
    /* 0x20 */ sceGsFba fba1;
    /* 0x28 */ long fba1addr;
    /* 0x30 */ sceGsTexflush texflush;
    /* 0x38 */ long texflushaddr;
    /* 0x40 */ sceGsTex0 tex0;
    /* 0x48 */ long tex0addr;
    /* 0x50 */ sceGsTex1 tex1;
    /* 0x58 */ long tex1addr;
    /* 0x60 */ sceGsClamp clamp1;
    /* 0x68 */ long clamp1addr;
    /* 0x70 */ sceGsAlpha alpha1;
    /* 0x78 */ long alpha1addr;
    /* 0x80 */ sceGsTest test;
    /* 0x88 */ long testaddr;
    /* 0x90 */ sceGsRgbaq rgbaq;
    /* 0x98 */ long rgbaqaddr;
    /* 0xA0 */ sceGsZbuf zbuf;
    /* 0xA8 */ unsigned long zbufaddr;
    /* 0xB0 */ sceGsFrame frame1;
    /* 0xB8 */ long frame1addr;
    /* 0xC0 */ ccBufferSamplingBox box[4];
}; /* size 0x140 */

class bsPacket0 {
public:
    /* 0x000 */ ccDmaFuncTag df;
    /* 0x020 */ ccBufferSamplingPacket0 bs0;
}; /* size 0x170 */
typedef char check_size_bsPacket0[sizeof(bsPacket0) == 0x170 ? 1 : -1];

class bsPacket1 {
public:
    /* 0x000 */ ccDmaFuncTag df;
    /* 0x020 */ ccBufferSamplingPacket1 bs1;
    /* 0x190 */ ccBufferSamplingPacket2 bs2;
}; /* size 0x2D0 */
typedef char check_size_bsPacket1[sizeof(bsPacket1) == 0x2D0 ? 1 : -1];

class BuffTransGif0 {
public:
    /* 0x00 */ sceGsFrame frame;
    /* 0x08 */ unsigned long framea;
    /* 0x10 */ sceGsScissor scissor;
    /* 0x18 */ unsigned long scissora;
    /* 0x20 */ sceGsXyoffset xyoffset;
    /* 0x28 */ unsigned long xyoffseta;
    /* 0x30 */ sceGsTest test;
    /* 0x38 */ unsigned long testa;
    /* 0x40 */ sceGsZbuf zbuf;
    /* 0x48 */ unsigned long zbufa;
    /* 0x50 */ sceGsTex0 tex0;
    /* 0x58 */ unsigned long tex0a;
    /* 0x60 */ sceGsTex1 tex1;
    /* 0x68 */ unsigned long tex1a;
    /* 0x70 */ sceGsClamp clamp;
    /* 0x78 */ unsigned long clampa;
    /* 0x80 */ sceGsTexflush texflush;
    /* 0x88 */ unsigned long texflusha;
    /* 0x90 */ sceGsRgbaq rgbaq;
    /* 0x98 */ unsigned long rgbaqa;
    /* 0xA0 */ sceGsUv uv0;
    /* 0xA8 */ unsigned long uv0a;
    /* 0xB0 */ sceGsXyz xyz0;
    /* 0xB8 */ unsigned long xyz0a;
    /* 0xC0 */ sceGsUv uv1;
    /* 0xC8 */ unsigned long uv1a;
    /* 0xD0 */ sceGsXyz xyz1;
    /* 0xD8 */ unsigned long xyz1a;
}; /* size 0xE0 */

class BuffTransVif0 {
public:
    /* 0x00 */ sceGifTag gif0Tag;
    /* 0x10 */ BuffTransGif0 gif0;
}; /* size 0xF0 */

class BuffTransDma0 {
public:
    /* 0x00 */ sceDmaTag nextTag;
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ BuffTransVif0 vif0;
}; /* size 0x110 */

class BuffTransPacket {
public:
    /* 0x000 */ ccDmaFuncTag df;
    /* 0x020 */ BuffTransDma0 d0;
}; /* size 0x130 */
typedef char check_size_BuffTransPacket[sizeof(BuffTransPacket) == 0x130 ? 1 : -1];

class ccLayer_g0 {
public:
    /* 0x00 */ sceGsScissor scissor;
    /* 0x08 */ unsigned long scissorAdrs;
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

void* ccMakePacketDrawBuffTrans(unsigned int tbp0, unsigned int tbw, unsigned int tpsm, unsigned int texw, unsigned int texh, int* wpos, ccLayer* layer);

unsigned char* ccDrawPacket::checkAdrs;
int ccDrawPacket::checkSize;
ccDrawPacketTag* ccDrawPacket::checkTag;
ccDrawPacketTag** ccDrawPacket::checkRoot;
unsigned short ccDrawPacket::delGrpNum;
ccView* ccView::root;
ccDrawEnv* cc3d;
ccDrawEnv* ccDrawEnv::active;
ccDLSortNode* ccDLSort::buffTop;
ccDLSortNode* ccDLSort::buffNow;
ccDLSortNode* ccDLSort::buffEnd;
ccLayer* ccLayer::root;
ccLayer* ccLayer::active;

ccDrawPacketTag* ccDrawPacket::delGrpTbl[64];
ccLayer sysLayer;

// Inferred layer packet APIs; the names are ours.
inline void* GetLayerWork(ccLayer* layer, unsigned int size0, unsigned int size1)
{
    ccDrawPacketTag*& grpRoot = layer->packetCtrl.useGrp->grpRoot;
    int csize = ccDrawPacket::checkSize;

    if (csize == 0 || csize < static_cast<int>(size0 + size1)) {
        return ccDrawPacket::SearchFreeWork(size0 + size1, grpRoot, csize);
    }
    if (ccDrawPacket::checkRoot != &grpRoot) {
        // The tail belongs to another group: split it off as a block of its own.
        int size;
        ccDrawPacketTag* ctag;
        ccDrawPacketTag* tag;
        unsigned char* next;

        size = size0 + size1;
        size += sizeof(ccDrawPacketTag);
        ctag = ccDrawPacket::checkTag;
        tag = reinterpret_cast<ccDrawPacketTag*>(ccDrawPacket::checkAdrs);
        csize += sizeof(ccDrawPacketTag);
        ctag->size = reinterpret_cast<unsigned char*>(tag) - reinterpret_cast<unsigned char*>(ctag);
        next = reinterpret_cast<unsigned char*>(tag) + size;
        tag->size = csize;
        csize -= size;
        tag->grpRootPtr = &grpRoot;
        tag->next = grpRoot;
        grpRoot = tag;
        if (csize <= sizeof(ccDrawPacketTag) * 2) {
            ccDrawPacket::checkSize = 0;
        }
        else {
            ccDrawPacket::checkAdrs = next;
            ccDrawPacket::checkSize = csize - sizeof(ccDrawPacketTag);
            ccDrawPacket::checkRoot = &grpRoot;
            ccDrawPacket::checkTag = tag;
        }
        return tag + 1;
    }
    else {
        unsigned char* adrs = ccDrawPacket::checkAdrs;

        ccDrawPacket::checkSize = csize - (size0 + size1);
        ccDrawPacket::checkAdrs = adrs + (size0 + size1);
        return adrs;
    }
}

inline void LinkTag(sceDmaTag* t, sceDmaTag* next)
{
    if ((1 << (t->id >> 4)) & 0x39) {
        t = (sceDmaTag*)((char*)t + (t->qwc + 1) * 16);
    }
    t->next = next;
}

inline void AddLayerPacketFront(ccLayer* layer, sceDmaTag* head, sceDmaTag* tail)
{
    if (layer->packetCtrl.useGrp->dtag0) {
        LinkTag(tail, layer->packetCtrl.useGrp->dtag0);
        layer->packetCtrl.useGrp->dtag0 = head;
    }
    else {
        layer->packetCtrl.useGrp->dtag0 = head;
        layer->packetCtrl.useGrp->dtag1 = tail;
    }
}

void ccRasterNoize::Init(ccLayer* l_layer)
{
    layer = l_layer;
    y = 0;
    h = ScaleY(l_layer, 24.0f);
    color = 0x80000000;
    if (h > 32) {
        h = 32;
    }
    SetNoize(32);
}

void ccRasterNoize::SetYH(int l_y, int l_h)
{
    y = ScaleY(layer, l_y);
    h = ScaleY(layer, l_h);
    if (h > 32) {
        h = 32;
    }
}

void ccRasterNoize::SetY(int l_y)
{
    y = ScaleY(layer, l_y);
}

void ccRasterNoize::SetTex(unsigned int fx, unsigned int fy)
{
    tpsm = ccSys->fbuffType;
    tbp0 = ccGetBuffAdrs(ccSys->fbuffType, fx, fy);
}

void ccRasterNoize::SetNoize(int max)
{
    int i;

    max = Ftoi0(layer->view->layer_screen[0][0] * max);
    for (i = 0; i < h; i++) {
        ampli[i] = rand() % (max * 2) - max;
    }
}

#pragma inline_depth(3)
void ccRasterNoize::MakePacket()
{
    struct packet_line0 {
        sceGsUv uv0;
        unsigned long uv0Adrs;
        sceGsXyz xyz0;
        unsigned long xyz0Adrs;
        sceGsUv uv1;
        unsigned long uv1Adrs;
        sceGsXyz xyz1;
        unsigned long xyz1Adrs;
    };
    struct packet_g0 {
        sceGsZbuf zbuf;
        unsigned long zbufAdrs;
        sceGsTest test;
        unsigned long testAdrs;
        sceGsTex0 tex0;
        unsigned long tex0Adrs;
        sceGsTex1 tex1;
        unsigned long tex1Adrs;
        sceGsClamp clamp;
        unsigned long clampAdrs;
        sceGsTexflush texflush;
        unsigned long texflushAdrs;
        sceGsRgbaq rgbaq;
        unsigned long rgbaqAdrs;
        packet_line0 line[0];
    };
    struct packet_v0 {
        unsigned long gtag0[2];
        packet_g0 g0;
    };
    struct packet_p0 {
        sceDmaTag dtag0;
        packet_v0 v0;
    };
    unsigned int size0;
    unsigned int size1;
    unsigned int sizel0;
    packet_p0* pk0;
    int wpos[4];
    int spos[4];
    int w;
    int i;

    sizel0 = sizeof(packet_line0) * h;
    size0 = sizeof(packet_p0) + sizel0;
    size1 = 0x50 + 0x20 * h;
    pk0 = (packet_p0*)GetLayerWork(layer, size0, size1);
    if (pk0) {
        layer->view->GetWindowPos(wpos);
        layer->view->GetScreenClip(spos);
        w = wpos[2] - wpos[0];
        *(u_long128*)&pk0->dtag0 = 0;
        pk0->dtag0.id = 0x20;
        pk0->dtag0.qwc = (size0 - sizeof(sceDmaTag)) >> 4;
        pk0->dtag0.p[0] = 0x13000000;
        pk0->dtag0.p[1] = 0x51000000 | ((sizeof(packet_v0) + sizel0) >> 4);
        pk0->v0.gtag0[0] = 0x108B400000008000UL | ((sizeof(packet_g0) + sizel0) >> 4);
        pk0->v0.gtag0[1] = 14;
        *(unsigned long*)&pk0->v0.g0.zbuf = ccSys->zbuf_1 | ((unsigned long)1 << 32);
        pk0->v0.g0.zbufAdrs = 0x4E;
        *(unsigned long*)&pk0->v0.g0.test = 0x30000;
        pk0->v0.g0.testAdrs = 0x47;
        *(unsigned long*)&pk0->v0.g0.tex0 = (unsigned long)tbp0 | 0x20000 | ((unsigned long)tpsm << 20) | 0x164000000UL;
        pk0->v0.g0.tex0Adrs = 6;
        *(unsigned long*)&pk0->v0.g0.tex1 = 0;
        pk0->v0.g0.tex1Adrs = 0x14;
        *(unsigned long*)&pk0->v0.g0.clamp = 0;
        pk0->v0.g0.clampAdrs = 8;
        *(unsigned long*)&pk0->v0.g0.texflush = 0;
        pk0->v0.g0.texflushAdrs = 0x3F;
        *(unsigned long*)&pk0->v0.g0.rgbaq = 0x80808080UL;
        pk0->v0.g0.rgbaqAdrs = 1;
        for (i = 0; i < h; i++) {
            *(unsigned long*)&pk0->v0.g0.line[i].uv0 = (unsigned long)((y + i) << 4) << 16;
            pk0->v0.g0.line[i].uv0Adrs = 3;
            *(unsigned long*)&pk0->v0.g0.line[i].xyz0 = (unsigned long)(spos[0] + ampli[i]) | ((unsigned long)(spos[1] + ((y + i) << 4)) << 16) | ((unsigned long)-1 << 32);
            pk0->v0.g0.line[i].xyz0Adrs = 13;
            *(unsigned long*)&pk0->v0.g0.line[i].uv1 = (unsigned long)w | ((unsigned long)((y + i + 1) << 4) << 16);
            pk0->v0.g0.line[i].uv1Adrs = 3;
            *(unsigned long*)&pk0->v0.g0.line[i].xyz1 = (unsigned long)(spos[2] + ampli[i]) | ((unsigned long)(spos[1] + ((y + i + 1) << 4)) << 16) | ((unsigned long)-1 << 32);
            pk0->v0.g0.line[i].xyz1Adrs = 5;
        }
        AddLayerPacketFront(layer, &pk0->dtag0, &pk0->dtag0);
        wpos[1] += y << 4;
        wpos[3] = wpos[1] + 0x200;
        ccMakePacketDrawBuffTrans(tbp0, 8, tpsm, 512, 32, wpos, layer);
    }
}
#pragma inline_depth(smart)

ccBufferReverce::ccBufferReverce()
{
    Init();
}

void ccBufferReverce::Init()
{
}

#pragma inline_depth(3)
void ccBufferReverce::MakePacket()
{
    struct packet_g0 {
        sceGsZbuf zbuf;
        unsigned long zbufAdrs;
        sceGsAlpha test;
        unsigned long testAdrs;
        sceGsAlpha alpha;
        unsigned long alphaAdrs;
        sceGsRgbaq rgbaq;
        unsigned long rgbaqAdrs;
        sceGsXyz xyz0;
        unsigned long xyz0Adrs;
        sceGsXyz xyz1;
        unsigned long xyz1Adrs;
    };
    struct packet_v0 {
        unsigned long gtag0[2];
        packet_g0 g0;
    };
    struct packet_d0 {
        packet_v0 v0;
    };
    struct packet_p0 {
        sceDmaTag dtag0;
        packet_d0 d0;
    };
    ccLayer* layer;
    packet_p0* pk;
    int pos[4];

    layer = ccLayer::GetActive();
    pk = (packet_p0*)layer->packetCtrl.GetWork(sizeof(packet_p0));
    if (pk) {
        *(u_long128*)&pk->dtag0 = 0;
        pk->dtag0.id = 0x20;
        pk->dtag0.qwc = 7;
        pk->dtag0.p[0] = 0x13000000;
        pk->dtag0.p[1] = 0x51000007;
        pk->d0.v0.gtag0[0] = 0x10A3400000008006UL;
        pk->d0.v0.gtag0[1] = 14;
        layer->view->GetScreenClip(pos);
        *(unsigned long*)&pk->d0.v0.g0.zbuf = ccSys->zbuf_1 | ((unsigned long)1 << 32);
        pk->d0.v0.g0.zbufAdrs = 0x4E;
        *(unsigned long*)&pk->d0.v0.g0.test = 0x1001;
        pk->d0.v0.g0.testAdrs = 0x47;
        *(unsigned long*)&pk->d0.v0.g0.alpha = 0x80000000A4UL;
        pk->d0.v0.g0.alphaAdrs = 0x42;
        *(unsigned long*)&pk->d0.v0.g0.rgbaq = 0x3F80000080FFFFFFUL;
        pk->d0.v0.g0.rgbaqAdrs = 1;
        *(unsigned long*)&pk->d0.v0.g0.xyz0 = (unsigned long)pos[0] | ((unsigned long)pos[1] << 16) | ((unsigned long)-1 << 32);
        pk->d0.v0.g0.xyz0Adrs = 13;
        *(unsigned long*)&pk->d0.v0.g0.xyz1 = (unsigned long)pos[2] | ((unsigned long)pos[3] << 16) | ((unsigned long)-1 << 32);
        pk->d0.v0.g0.xyz1Adrs = 5;
        AddPacketFront(&layer->packetCtrl, &pk->dtag0, &pk->dtag0);
    }
}
#pragma inline_depth(smart)

ccBufferSampling::ccBufferSampling()
{
    Init();
}

void ccBufferSampling::Init()
{
    z = 0.0f;
    sx = sy = 1.0f;
    cx = cy = 0.0f;
    ox = oy = 0.0f;
    roll = 0.0f;
    color = 0x80808080;
    page = 0;
    blend = 0;
    clamp = 5;
    texuse = 0;
    tw = 7;
    th = 7;
    tbp = ccGetBuffAdrs(0, 0x380, 0);
    psm = 0;
}

static inline void ClearViewVector(float* v)
{
    __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v));
}

// The default frame; the view is put on the view list. Defined ahead of its use in
// ccLayer::Init; its position sets MWCC float-argument order for the SetFrame call.
inline ccView::ccView()
{
    ClearViewVector(clipMin);
    ClearViewVector(clipMax);
    clipMax[0] = clipMax[1] = 4095.0f;
    ClearViewVector(bboxClipMin);
    ClearViewVector(bboxClipMax);
    bboxClipMax[0] = bboxClipMax[1] = 4095.0f;
    bboxClipMin[3] = 32.0f;
    clipMin[3] = 32.0f;
    bboxClipMax[3] = 1048576.0f;
    clipMax[3] = 1048576.0f;
    divZ = 1000.0f;
    bboxClipMin[3] = 8.0f;
    clipMin[3] = 8.0f;
    bboxClipMax[3] = 1048576.0f;
    clipMax[3] = 1048576.0f;
    divZ = 1000.0f;
    frot = 0.0f;
    fcx = 0.0f;
    fcy = 0.0f;
    zmin = 1.0f;
    zmax = 268435456.0f;
    this->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
    next = root;
    root = this;
}

void ccBufferSampling::SetReflex(float scale, float r, unsigned int abgr)
{
    clamp = 5;
    z = 0.0f;
    page = 1;
    sx = sy = scale;
    cx = cy = 0.0f;
    ox = oy = 0.0f;
    roll = r;
    color = abgr;
    blend = 0;
}

void ccBufferSampling::SetShade(int blockSize, float zpos, unsigned int abgr)
{
    clamp = 0xF | ((long)(0x400 - blockSize) << 4) | ((long)(blockSize >> 1) << 14) | ((long)(0x400 - blockSize) << 24) | ((long)(blockSize >> 1) << 34);
    z = zpos;
    page = 0;
    sx = sy = 1.0f;
    cx = cy = 0.0f;
    ox = oy = 0.0f;
    roll = 0.0f;
    color = abgr;
    blend = 0;
    texuse = 0;
}

void ccBufferSampling::SetShade(int _psm, int fx, int fy, int _tw, int _th, float zpos, unsigned int abgr)
{
    clamp = 5;
    z = zpos;
    page = 0;
    sx = sy = 1.0f;
    cx = cy = 0.0f;
    ox = oy = 0.0f;
    roll = 0.0f;
    color = abgr;
    blend = 0;
    tbp = ccGetBuffAdrs(psm, fx, fy);
    psm = _psm;
    tw = _tw;
    th = _th;
    texuse = 1;
}

inline short FBuffAdrs(ccSystem* sys, int n)
{
    n = sys->page + 1 + n;
    return sys->fbuffAdrs[n & 1];
}

static void iFuncBuffSampling0(bsPacket0* pk0)
{
    *(unsigned long*)&pk0->bs0.tex0 = (long)FBuffAdrs(ccSys, *(int*)&pk0->bs0.texflush + 1) | (0x64020000 | ((long)2 << 32));
}

static void iFuncBuffSampling1(bsPacket1* pk1)
{
    unsigned long tbp;

    tbp = FBuffAdrs(ccSys, *(int*)&pk1->bs1.texflush + 1);
    *(unsigned long*)&pk1->bs1.tex0 = tbp | (0x64020000 | ((long)2 << 32));
    *(unsigned long*)&pk1->bs2.frame1 = (tbp >> 5) | 0x80000;
}

#ifdef NON_MATCHING
extern const unsigned long alphaBlendTbl[9];

#pragma inline_depth(3)
// Temporary-texture setup still differs in scheduling and registers.
void ccBufferSampling::MakePacket(ccLayer* layer)
{
    struct S {
        int wpos[4];
        float spos[4];
        float m0[4][4];
        float v0[4];
        float v1[4];
        float v2[4];
        float v3[4];
        int i0[4];
    };
    ccView* view;

    view = layer->view;
    if (texuse) {
        bsPacket1* pk1;
        ccBufferSamplingPacket1* bs1;
        ccBufferSamplingPacket2* bs2;
        S* s;
        int iw;
        int ih;
        float w;
        float h;
        int thw;

        pk1 = (bsPacket1*)GetWorkSub(sizeof(bsPacket1), layer->packetCtrl.useGrp->grpRoot, ccDrawPacket::checkSize);
        if (pk1) {
            *(u_long128*)&pk1->bs2.nextTag = 0;
            pk1->bs2.nextTag.id = 0x20;
            pk1->bs2.nextTag.qwc = 0x13;
            AddLayerPacketFront(layer, &pk1->bs2.nextTag, &pk1->bs2.nextTag);
            *(u_long128*)&pk1->bs1.nextTag = 0;
            pk1->bs1.nextTag.id = 0x20;
            pk1->bs1.nextTag.qwc = 0x16;
            AddLayerPacketFront(layer, &pk1->bs1.nextTag, &pk1->bs1.nextTag);
            s = (S*)ccSpadAlloc(sizeof(S));
            bs1 = &pk1->bs1;
            bs2 = &pk1->bs2;
            view->GetWindowPos(s->wpos);
            view->GetScreenClip(s->spos);
            bs1->box[0].uv.U = bs1->box[2].uv.U = s->wpos[0];
            bs1->box[1].uv.U = bs1->box[3].uv.U = s->wpos[2];
            bs1->box[0].uv.V = bs1->box[1].uv.V = s->wpos[1];
            bs1->box[2].uv.V = bs1->box[3].uv.V = s->wpos[3];
            bs1->box[0].uvaddr = bs1->box[1].uvaddr = bs1->box[2].uvaddr = bs1->box[3].uvaddr = 3;
            bs1->box[0].xyz.Z = bs1->box[1].xyz.Z = bs1->box[2].xyz.Z = bs1->box[3].xyz.Z = 0xFFFFFFFF;
            iw = (1 << tw) << 4;
            ih = (1 << th) << 4;
            bs1->box[0].xyz.X = bs1->box[2].xyz.X = 8;
            bs1->box[1].xyz.X = bs1->box[3].xyz.X = iw + 8;
            bs1->box[0].xyz.Y = bs1->box[1].xyz.Y = 8;
            bs1->box[2].xyz.Y = bs1->box[3].xyz.Y = ih + 8;
            bs1->box[0].xyzaddr = bs1->box[1].xyzaddr = 13;
            bs1->box[2].xyzaddr = bs1->box[3].xyzaddr = 5;
            bs2->box[0].uv.U = bs2->box[2].uv.U = 0;
            bs2->box[1].uv.U = bs2->box[3].uv.U = iw;
            bs2->box[0].uv.V = bs2->box[1].uv.V = 0;
            bs2->box[2].uv.V = bs2->box[3].uv.V = ih;
            bs2->box[0].uvaddr = bs2->box[1].uvaddr = bs2->box[2].uvaddr = bs2->box[3].uvaddr = 3;
            sceVu0UnitMatrix(s->m0);
            w = s->spos[2] - s->spos[0];
            h = s->spos[3] - s->spos[1];
            s->m0[0][0] = 8.0f * (sx * w);
            s->m0[1][1] = 8.0 * (sy * h);
            sceVu0RotMatrixZ(s->m0, s->m0, roll);
            s->m0[3][0] = 8.0f * (s->spos[2] + s->spos[0]) + w * ox;
            s->m0[3][1] = 8.0f * (s->spos[3] + s->spos[1]) + h * oy;
            s->v0[0] = s->v2[0] = -1.0f - cx;
            s->v1[0] = s->v3[0] = 1.0f - cx;
            s->v0[1] = s->v1[1] = -1.0f - cy;
            s->v2[1] = s->v3[1] = 1.0f - cy;
            s->v0[2] = s->v1[2] = s->v2[2] = s->v3[2] = 0.0f;
            s->v0[3] = s->v1[3] = s->v2[3] = s->v3[3] = 1.0f;
            sceVu0ApplyMatrix(s->v0, s->m0, s->v0);
            sceVu0ApplyMatrix(s->v1, s->m0, s->v1);
            sceVu0ApplyMatrix(s->v2, s->m0, s->v2);
            sceVu0ApplyMatrix(s->v3, s->m0, s->v3);
            sceVu0FTOI0Vector(s->i0, s->v0);
            bs2->box[0].xyz.X = s->i0[0] - 8;
            bs2->box[0].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector(s->i0, s->v1);
            bs2->box[1].xyz.X = s->i0[0] - 8;
            bs2->box[1].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector(s->i0, s->v2);
            bs2->box[2].xyz.X = s->i0[0] - 8;
            bs2->box[2].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector(s->i0, s->v3);
            bs2->box[3].xyz.X = s->i0[0] - 8;
            bs2->box[3].xyz.Y = s->i0[1] - 8;
            s->v0[0] = 0.0f;
            s->v0[1] = 0.0f;
            s->v0[2] = z;
            s->v0[3] = 1.0f;
            sceVu0ApplyMatrix(s->v0, view->view_screen, s->v0);
            s->v0[2] /= s->v0[3];
            sceVu0FTOI4Vector(s->i0, s->v0);
            bs2->box[0].xyz.Z = bs2->box[1].xyz.Z = bs2->box[2].xyz.Z = bs2->box[3].xyz.Z = s->i0[2];
            ccSys->spadAdrs = (unsigned int)s;
            bs2->box[0].xyzaddr = bs2->box[1].xyzaddr = 13;
            bs2->box[2].xyzaddr = bs2->box[3].xyzaddr = 5;
            thw = (1 << tw) >> 6;
            if (thw == 0) {
                thw = 1;
            }
            bs1->nextTag.p[0] = 0x11000000;
            bs1->nextTag.p[1] = 0x50000000 | bs1->nextTag.qwc;
            *(unsigned long*)&bs1->giftag = 0x118A400000008000UL | (long)(bs1->nextTag.qwc - 1);
            ((unsigned long*)&bs1->giftag)[1] = 14;
            *(unsigned long*)&bs1->pabe = 0;
            bs1->pabeaddr = 0x49;
            *(unsigned long*)&bs1->fba1 = 1;
            bs1->fba1addr = 0x4B;
            *(unsigned long*)&bs1->texa = 0x810000807FUL;
            bs1->texaaddr = 0x3B;
            *(unsigned long*)&bs1->texflush = page;
            bs1->texflushaddr = 0x3F;
            *(unsigned long*)&bs1->tex0 = (long)FBuffAdrs(ccSys, page) | 0x264020000UL;
            bs1->tex0addr = 7;
            *(unsigned long*)&bs1->tex1 = 0x60;
            bs1->tex1addr = 0x15;
            *(unsigned long*)&bs1->clamp1 = 5;
            bs1->clamp1addr = 9;
            *(unsigned long*)&bs1->test = 0;
            bs1->testaddr = 0x48;
            *(unsigned long*)&bs1->rgbaq = 0x3F80000080808080UL;
            bs1->rgbaqaddr = 1;
            *(unsigned long*)&bs1->xyoffs = 0x1000000010UL;
            bs1->xyoffsaddr = 0x19;
            *(unsigned long*)&bs1->scissor = ((long)((1 << tw) - 1) << 16) | ((long)((1 << th) - 1) << 48);
            bs1->scissoraddr = 0x41;
            *(unsigned long*)&bs1->zbuf = 1UL << 32;
            bs1->zbufaddr = 0x4F;
            *(unsigned long*)&bs1->frame1 = (long)(tbp / 32) | ((long)thw << 16) | ((long)psm << 24);
            bs1->frame1addr = 0x4D;
            bs2->nextTag.p[0] = 0x11000000;
            bs2->nextTag.p[1] = 0x50000000 | bs2->nextTag.qwc;
            *(unsigned long*)&bs2->giftag = 0x10AA400000008000UL | (long)(bs2->nextTag.qwc - 1);
            ((unsigned long*)&bs2->giftag)[1] = 14;
            *(unsigned long*)&bs2->fba1 = 1;
            bs2->fba1addr = 0x4A;
            *(unsigned long*)&bs2->texflush = 0;
            bs2->texflushaddr = 0x3F;
            *(unsigned long*)&bs2->tex0 = (long)tbp | ((long)thw << 14) | ((long)psm << 20) | ((long)tw << 26) | ((long)th << 30);
            bs2->tex0addr = 6;
            *(unsigned long*)&bs2->tex1 = 0x60;
            bs2->tex1addr = 0x14;
            *(unsigned long*)&bs2->clamp1 = clamp;
            bs2->clamp1addr = 8;
            *(unsigned long*)&bs2->alpha1 = alphaBlendTbl[blend];
            bs2->alpha1addr = 0x42;
            *(unsigned long*)&bs2->test = 0x51001;
            bs2->testaddr = 0x47;
            *(unsigned long*)&bs2->rgbaq = color | 0x3F80000000000000UL;
            bs2->rgbaqaddr = 1;
            *(unsigned long*)&bs2->zbuf = ccSys->zbuf_1 | (1UL << 32);
            bs2->zbufaddr = 0x4E;
            *(unsigned long*)&bs2->frame1 = (long)(FBuffAdrs(ccSys, page) / 32) | 0x80000;
            bs2->frame1addr = 0x7F;
            *(u_long128*)&pk1->df.dmaTag = 0;
            pk1->df.dmaTag.id = 0x70;
            pk1->df.dmaTag.qwc = 0;
            *(u_long128*)&pk1->df.dmaTag2 = 0;
            pk1->df.dmaTag2.id = 0x20;
            pk1->df.dmaTag2.qwc = 0;
            pk1->df.dmaTag.next = (sceDmaTag*)1;
            pk1->df.dmaTag2.p[0] = (unsigned int)iFuncBuffSampling1;
            pk1->df.dmaTag2.p[1] = (unsigned int)pk1;
            AddLayerPacketFront(layer, &pk1->df.dmaTag, &pk1->df.dmaTag2);
        }
    }
    else {
        bsPacket0* pk0;
        ccBufferSamplingPacket0* bs0;
        S* s;
        float w;
        float h;

        pk0 = (bsPacket0*)GetWorkSub(sizeof(bsPacket0), layer->packetCtrl.useGrp->grpRoot, ccDrawPacket::checkSize);
        if (pk0) {
            *(u_long128*)&pk0->bs0.nextTag = 0;
            pk0->bs0.nextTag.id = 0x20;
            pk0->bs0.nextTag.qwc = 0x14;
            AddLayerPacketFront(layer, &pk0->bs0.nextTag, &pk0->bs0.nextTag);
            bs0 = &pk0->bs0;
            s = (S*)ccSpadAlloc(sizeof(S));
            view->GetWindowPos(s->wpos);
            view->GetScreenClip(s->spos);
            bs0->box[0].uv.U = bs0->box[2].uv.U = s->wpos[0];
            bs0->box[1].uv.U = bs0->box[3].uv.U = s->wpos[2];
            bs0->box[0].uv.V = bs0->box[1].uv.V = s->wpos[1];
            bs0->box[2].uv.V = bs0->box[3].uv.V = s->wpos[3];
            sceVu0UnitMatrix(s->m0);
            w = s->spos[2] - s->spos[0];
            h = s->spos[3] - s->spos[1];
            s->m0[0][0] = 8.0f * (sx * w);
            s->m0[1][1] = 8.0 * (sy * h);
            sceVu0RotMatrixZ(s->m0, s->m0, roll);
            s->m0[3][0] = 8.0f * (s->spos[2] + s->spos[0]) + w * ox;
            s->m0[3][1] = 8.0f * (s->spos[3] + s->spos[1]) + h * oy;
            s->v0[0] = s->v2[0] = -1.0f - cx;
            s->v1[0] = s->v3[0] = 1.0f - cx;
            s->v0[1] = s->v1[1] = -1.0f - cy;
            s->v2[1] = s->v3[1] = 1.0f - cy;
            s->v0[2] = s->v1[2] = s->v2[2] = s->v3[2] = 0.0f;
            s->v0[3] = s->v1[3] = s->v2[3] = s->v3[3] = 1.0f;
            sceVu0ApplyMatrix(s->v0, s->m0, s->v0);
            sceVu0ApplyMatrix(s->v1, s->m0, s->v1);
            sceVu0ApplyMatrix(s->v2, s->m0, s->v2);
            sceVu0ApplyMatrix(s->v3, s->m0, s->v3);
            sceVu0FTOI0Vector(s->i0, s->v0);
            bs0->box[0].xyz.X = s->i0[0] - 8;
            bs0->box[0].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector(s->i0, s->v1);
            bs0->box[1].xyz.X = s->i0[0] - 8;
            bs0->box[1].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector(s->i0, s->v2);
            bs0->box[2].xyz.X = s->i0[0] - 8;
            bs0->box[2].xyz.Y = s->i0[1] - 8;
            sceVu0FTOI0Vector(s->i0, s->v3);
            bs0->box[3].xyz.X = s->i0[0] - 8;
            bs0->box[3].xyz.Y = s->i0[1] - 8;
            s->v0[0] = 0.0f;
            s->v0[1] = 0.0f;
            s->v0[2] = z;
            s->v0[3] = 1.0f;
            sceVu0ApplyMatrix(s->v0, view->view_screen, s->v0);
            s->v0[2] /= s->v0[3];
            sceVu0FTOI4Vector(s->i0, s->v0);
            bs0->box[0].xyz.Z = bs0->box[1].xyz.Z = bs0->box[2].xyz.Z = bs0->box[3].xyz.Z = s->i0[2];
            ccSys->spadAdrs = (unsigned int)s;
            bs0->nextTag.p[0] = 0x11000000;
            bs0->nextTag.p[1] = 0x50000000 | bs0->nextTag.qwc;
            *(unsigned long*)&bs0->giftag = 0x10AA400000008000UL | (long)(bs0->nextTag.qwc - 1);
            ((unsigned long*)&bs0->giftag)[1] = 14;
            bs0->texflushaddr = 0x3F;
            bs0->tex0addr = 6;
            bs0->tex1addr = 0x14;
            bs0->clamp1addr = 8;
            *(unsigned long*)&bs0->texflush = page;
            *(unsigned long*)&bs0->tex0 = (long)FBuffAdrs(ccSys, page) | 0x264020000UL;
            *(unsigned long*)&bs0->tex1 = 0x60;
            *(unsigned long*)&bs0->clamp1 = clamp;
            bs0->alpha1addr = 0x42;
            bs0->pabeaddr = 0x49;
            bs0->texaaddr = 0x3B;
            bs0->fba1addr = 0x4A;
            *(unsigned long*)&bs0->alpha1 = alphaBlendTbl[blend];
            *(unsigned long*)&bs0->pabe = 0;
            *(unsigned long*)&bs0->texa = 0x810000807FUL;
            *(unsigned long*)&bs0->fba1 = 1;
            bs0->rgbaqaddr = 1;
            *(unsigned long*)&bs0->rgbaq = color | 0x3F80000000000000UL;
            bs0->testaddr = 0x47;
            *(unsigned long*)&bs0->test = 0x51001;
            bs0->zbufaddr = 0x4E;
            *(unsigned long*)&bs0->zbuf = ccSys->zbuf_1 | (1UL << 32);
            bs0->box[0].uvaddr = bs0->box[1].uvaddr = bs0->box[2].uvaddr = bs0->box[3].uvaddr = 3;
            bs0->box[0].xyzaddr = bs0->box[1].xyzaddr = 13;
            bs0->box[2].xyzaddr = bs0->box[3].xyzaddr = 5;
            *(u_long128*)&pk0->df.dmaTag = 0;
            pk0->df.dmaTag.id = 0x70;
            pk0->df.dmaTag.qwc = 0;
            *(u_long128*)&pk0->df.dmaTag2 = 0;
            pk0->df.dmaTag2.id = 0x20;
            pk0->df.dmaTag2.qwc = 0;
            pk0->df.dmaTag.next = (sceDmaTag*)1;
            pk0->df.dmaTag2.p[0] = (unsigned int)iFuncBuffSampling0;
            pk0->df.dmaTag2.p[1] = (unsigned int)pk0;
            AddLayerPacketFront(layer, &pk0->df.dmaTag, &pk0->df.dmaTag2);
        }
    }
}
#pragma inline_depth(smart)
#else
INCLUDE_ASM("asm/main/nonmatchings/system/system", MakePacket__16ccBufferSamplingFP7ccLayer);
#endif

#pragma dont_inline on
void ccDLSortNode::StoreDLNode(ccDrawPacketCtrl* packetCtrl)
{
    if (front) {
        front->StoreDLNode(packetCtrl);
    }
    packetCtrl->AddPacketBack(headTag, tailTag);
    if (back) {
        back->StoreDLNode(packetCtrl);
    }
}
#pragma dont_inline reset

void ccDLSort::Add(float z, _sceDmaTag* headTag, _sceDmaTag* tailTag)
{
    ccDLSortNode* now;
    ccDLSortNode* nxt;
    ccDLSortNode* node;

    if (buffNow < buffEnd) {
        node = buffNow++;
        node->z = z;
        node->front = 0;
        node->back = 0;
        node->headTag = headTag;
        node->tailTag = tailTag;
        for (nxt = root; nxt;) {
            now = nxt;
            if (z > nxt->z) {
                nxt = nxt->back;
                if (nxt == 0) {
                    now->back = node;
                    return;
                }
            }
            else {
                nxt = nxt->front;
                if (nxt == 0) {
                    now->front = node;
                    return;
                }
            }
        }
        root = node;
        return;
    }
}

#pragma global_optimizer off
void ccLayer::Init(short pri, ccView* view)
{
    if (view) {
        this->view = view;
        viewFlag = 0;
    }
    else {
        this->view = new ccView;
        viewFlag = 1;
    }
    priority = pri;
    flipFlag = 0;
    Add();
    page = 1;
    Refresh();
}
#pragma global_optimizer reset

ccLayer::~ccLayer()
{
    Del();
    if (active == this) {
        active = &sysLayer;
    }
    if (viewFlag) {
        delete view;
    }
}

void ccLayer::Refresh()
{
    sort.root = 0;
    if (flipFlag == 0) {
        page = (page + 1) & 1;
    }
}

#pragma inline_depth(3)
void ccLayer::AddAll(_sceDmaTag* tag)
{
    ccLayer* now;
    ccLayer_Packet* pk;

    for (now = root; now; now = now->next) {
        if (now->sort.root) {
            now->sort.root->StoreDLNode(&now->packetCtrl);
        }
        if (now->flipFlag == 0) {
            pk = (ccLayer_Packet*)GetWorkSub(sizeof(ccLayer_Packet), now->packetCtrl.useGrp->grpRoot, ccDrawPacket::checkSize);
            if (pk) {
                *(u_long128*)&pk->d0.nextTag = 0;
                pk->d0.nextTag.id = 0x20;
                pk->d0.nextTag.qwc = 2;
                pk->d0.nextTag.p[0] = 0x11000000;
                pk->d0.nextTag.p[1] = 0x50000002;
                // One end-of-packet packed A+D register.
                ((unsigned long*)&pk->d0.gifTag)[1] = 14;
                *(unsigned long*)&pk->d0.gifTag = 0x1000000000008001UL;
                pk->d0.g0.scissorAdrs = 0x40;
                pk->d0.g0.scissor = now->view->scissor;
                AddPacketFront(&now->packetCtrl, &pk->d0.nextTag, &pk->d0.nextTag);
            }
            FlipPacketGroups(&now->packetCtrl);
        }
        if (now->packetCtrl.drawGrp->dtag0) {
            AddPacketAfter(tag, now->packetCtrl.drawGrp->dtag0, now->packetCtrl.drawGrp->dtag1);
        }
    }
}
#pragma inline_depth(smart)

void ccLayer::OffFlipExcept()
{
    ccLayer* tbl[1];
    ccLayer* now;
    ccLayer** p;

    tbl[0] = this;
    for (now = root; now; now = now->next) {
        for (p = tbl; p < tbl + 1; p++) {
            if (now == *p) {
                goto next;
            }
        }
        if (++now->flipFlag > 0x7E) {
            now->flipFlag = 0x7E;
        }
    next:;
    }
}

void ccLayer::OnFlipExcept()
{
    ccLayer* tbl[1];
    ccLayer* now;
    ccLayer** p;

    tbl[0] = this;
    for (now = root; now; now = now->next) {
        for (p = tbl; p < tbl + 1; p++) {
            if (now == *p) {
                goto next;
            }
        }
        if (--now->flipFlag < 0) {
            now->flipFlag = 0;
        }
    next:;
    }
}

void ccLayer::Add()
{
    ccLayer* old;
    ccLayer* now;

    old = (ccLayer*)&root;
    for (now = old->next; now; now = now->next) {
        if (now->priority < priority) {
            break;
        }
        old = now;
    }
    next = old->next;
    old->next = this;
}

void ccLayer::Del()
{
    ccLayer* now;
    ccLayer* old;

    old = (ccLayer*)&root;
    for (now = old->next; now; now = now->next) {
        if (now == this) {
            old->next = now->next;
            return;
        }
        old = now;
    }
}

static void iFuncDrawBuffTrans(BuffTransPacket* pk)
{
    *(unsigned long*)&pk->d0.vif0.gif0.tex0 = (long)FBuffAdrs(ccSys, 1) | 0x20000 | ((long)ccSys->fbuffType << 20) | (0x64000000 | ((long)2 << 32));
}

#pragma inline_depth(3)
void* ccMakePacketDrawBuffTrans(unsigned int tbp0, unsigned int tbw, unsigned int tpsm, unsigned int texw, unsigned int texh, int* wpos, ccLayer* layer)
{
    BuffTransPacket* pk;

    pk = (BuffTransPacket*)GetWorkSub(sizeof(BuffTransPacket), layer->packetCtrl.useGrp->grpRoot, ccDrawPacket::checkSize);
    if (pk) {
        *(unsigned __int128*)&pk->d0.nextTag = 0;
        pk->d0.nextTag.id = 0x20;
        pk->d0.nextTag.qwc = 0x10;
        AddPacketFront(&layer->packetCtrl, &pk->d0.nextTag, &pk->d0.nextTag);
        *(unsigned __int128*)&pk->df.dmaTag = 0;
        pk->df.dmaTag.id = 0x70;
        pk->df.dmaTag.qwc = 0;
        *(unsigned __int128*)&pk->df.dmaTag2 = 0;
        pk->df.dmaTag2.id = 0x20;
        pk->df.dmaTag2.qwc = 0;
        pk->df.dmaTag.next = (sceDmaTag*)1;
        pk->df.dmaTag2.p[0] = (unsigned int)iFuncDrawBuffTrans;
        pk->df.dmaTag2.p[1] = (unsigned int)pk;
        AddPacketFront(&layer->packetCtrl, &pk->df.dmaTag, &pk->df.dmaTag2);
        pk->d0.nextTag.p[0] = 0;
        pk->d0.nextTag.p[1] = 0;
        pk->d0.vif0Tag[0] = 0;
        pk->d0.vif0Tag[1] = 0;
        pk->d0.vif0Tag[2] = 0x13000000;
        pk->d0.vif0Tag[3] = 0x5100000F;
        ((unsigned long*)&pk->d0.vif0.gif0Tag)[1] = 0xEEEEEEEEEEEEEEEEUL;
        *(unsigned long*)&pk->d0.vif0.gif0Tag = 0xE18B400000008001UL;
        *(unsigned long*)&pk->d0.vif0.gif0.frame = (unsigned long)(tbp0 >> 5) | ((unsigned long)tbw << 16) | ((unsigned long)tpsm << 24);
        pk->d0.vif0.gif0.framea = 0x4D;
        *(unsigned long*)&pk->d0.vif0.gif0.scissor = ((unsigned long)(texw - 1) << 16) | ((unsigned long)(texh - 1) << 48);
        pk->d0.vif0.gif0.scissora = 0x41;
        *(unsigned long*)&pk->d0.vif0.gif0.xyoffset = 0;
        pk->d0.vif0.gif0.xyoffseta = 0x19;
        *(unsigned long*)&pk->d0.vif0.gif0.test = 0x30000;
        pk->d0.vif0.gif0.testa = 0x48;
        *(unsigned long*)&pk->d0.vif0.gif0.zbuf = ccSys->zbuf_1 | (1UL << 32);
        pk->d0.vif0.gif0.zbufa = 0x4F;
        *(unsigned long*)&pk->d0.vif0.gif0.tex0 = (long)FBuffAdrs(ccSys, 0) | 0x20000 | ((long)ccSys->fbuffType << 20) | (0x64000000 | ((long)2 << 32));
        pk->d0.vif0.gif0.tex0a = 0x7;
        *(unsigned long*)&pk->d0.vif0.gif0.tex1 = 0;
        pk->d0.vif0.gif0.tex1a = 0x15;
        *(unsigned long*)&pk->d0.vif0.gif0.clamp = 5;
        pk->d0.vif0.gif0.clampa = 0x9;
        *(unsigned long*)&pk->d0.vif0.gif0.texflush = 0;
        pk->d0.vif0.gif0.texflusha = 0x3F;
        *(unsigned long*)&pk->d0.vif0.gif0.rgbaq = 0x3F80000080808080UL;
        pk->d0.vif0.gif0.rgbaqa = 0x1;
        *(unsigned long*)&pk->d0.vif0.gif0.uv0 = (unsigned long)wpos[0] | ((unsigned long)wpos[1] << 16);
        pk->d0.vif0.gif0.uv0a = 0x3;
        *(unsigned long*)&pk->d0.vif0.gif0.xyz0 = 0;
        pk->d0.vif0.gif0.xyz0a = 0xD;
        *(unsigned long*)&pk->d0.vif0.gif0.uv1 = (unsigned long)wpos[2] | ((unsigned long)wpos[3] << 16);
        pk->d0.vif0.gif0.uv1a = 0x3;
        *(unsigned long*)&pk->d0.vif0.gif0.xyz1 = (unsigned long)(texw << 4) | ((unsigned long)(texh << 4) << 16);
        pk->d0.vif0.gif0.xyz1a = 0x5;
    }
    return pk;
}
#pragma inline_depth(smart)
static inline ccClutChunk* ClutOf(ccChunkIndex* i)
{
    if (i->chunk == 0 || i->chunk == (ccChunkBasis*)4) {
        goto none;
    }
    return static_cast<ccClutChunk*>(i->chunk);
none:
    return 0;
}

static inline unsigned long Tex0Of(ccClutChunk* cc)
{
    return *(unsigned long*)&cc->tex0;
}

static inline unsigned long Tex0Of(ccTexChunk* tc)
{
    if (ClutOf(tc->clutIndex)) {
        return Tex0Of(ClutOf(tc->clutIndex)) | *(unsigned long*)&tc->tex0;
    }
    return *(unsigned long*)&tc->tex0;
}

#pragma inline_depth(3)
void ccLayer::MakePacketDrawBuffTrans(ccTexChunk* texChunk)
{
    BuffTransPacket* pk;
    sceGsTex0 tex0;
    int wpos[4];

    pk = (BuffTransPacket*)GetWorkSub(sizeof(BuffTransPacket), packetCtrl.useGrp->grpRoot, ccDrawPacket::checkSize);
    if (pk) {
        *(unsigned __int128*)&pk->d0.nextTag = 0;
        pk->d0.nextTag.id = 0x20;
        pk->d0.nextTag.qwc = 0x10;
        AddPacketFront(&packetCtrl, &pk->d0.nextTag, &pk->d0.nextTag);
        *(unsigned __int128*)&pk->df.dmaTag = 0;
        pk->df.dmaTag.id = 0x70;
        pk->df.dmaTag.qwc = 0;
        *(unsigned __int128*)&pk->df.dmaTag2 = 0;
        pk->df.dmaTag2.id = 0x20;
        pk->df.dmaTag2.qwc = 0;
        pk->df.dmaTag.next = (sceDmaTag*)1;
        pk->df.dmaTag2.p[0] = (unsigned int)iFuncDrawBuffTrans;
        pk->df.dmaTag2.p[1] = (unsigned int)pk;
        AddPacketFront(&packetCtrl, &pk->df.dmaTag, &pk->df.dmaTag2);
        pk->d0.nextTag.p[0] = 0;
        pk->d0.nextTag.p[1] = 0;
        pk->d0.vif0Tag[0] = 0;
        pk->d0.vif0Tag[1] = 0;
        pk->d0.vif0Tag[2] = 0x13000000;
        pk->d0.vif0Tag[3] = 0x5100000F;
        ((unsigned long*)&pk->d0.vif0.gif0Tag)[1] = 0xEEEEEEEEEEEEEEEEUL;
        *(unsigned long*)&pk->d0.vif0.gif0Tag = 0xE18B400000008001UL;
        *(unsigned long*)&tex0 = Tex0Of(texChunk);
        *(unsigned long*)&pk->d0.vif0.gif0.frame = (long)((int)tex0.TBP0 / 32) | ((unsigned long)tex0.TBW << 16) | ((unsigned long)tex0.PSM << 24);
        pk->d0.vif0.gif0.framea = 0x4D;
        *(unsigned long*)&pk->d0.vif0.gif0.scissor = ((long)(texChunk->w - 1) << 16) | ((long)(texChunk->h - 1) << 48);
        pk->d0.vif0.gif0.scissora = 0x41;
        *(unsigned long*)&pk->d0.vif0.gif0.xyoffset = 0;
        pk->d0.vif0.gif0.xyoffseta = 0x19;
        *(unsigned long*)&pk->d0.vif0.gif0.test = 0x30000;
        pk->d0.vif0.gif0.testa = 0x48;
        *(unsigned long*)&pk->d0.vif0.gif0.zbuf = ccSys->zbuf_1 | (1UL << 32);
        pk->d0.vif0.gif0.zbufa = 0x4F;
        *(unsigned long*)&pk->d0.vif0.gif0.tex0 = (long)FBuffAdrs(ccSys, 0) | 0x20000 | ((long)ccSys->fbuffType << 20) | (0x64000000 | ((long)2 << 32));
        pk->d0.vif0.gif0.tex0a = 0x7;
        *(unsigned long*)&pk->d0.vif0.gif0.tex1 = 0;
        pk->d0.vif0.gif0.tex1a = 0x15;
        *(unsigned long*)&pk->d0.vif0.gif0.clamp = 5;
        pk->d0.vif0.gif0.clampa = 0x9;
        *(unsigned long*)&pk->d0.vif0.gif0.texflush = 0;
        pk->d0.vif0.gif0.texflusha = 0x3F;
        view->GetWindowPos(wpos);
        *(unsigned long*)&pk->d0.vif0.gif0.rgbaq = 0x3F80000080808080UL;
        pk->d0.vif0.gif0.rgbaqa = 0x1;
        *(unsigned long*)&pk->d0.vif0.gif0.uv0 = (long)wpos[0] | ((long)wpos[1] << 16);
        pk->d0.vif0.gif0.uv0a = 0x3;
        *(unsigned long*)&pk->d0.vif0.gif0.xyz0 = 0;
        pk->d0.vif0.gif0.xyz0a = 0xD;
        *(unsigned long*)&pk->d0.vif0.gif0.uv1 = (long)wpos[2] | ((long)wpos[3] << 16);
        pk->d0.vif0.gif0.uv1a = 0x3;
        *(unsigned long*)&pk->d0.vif0.gif0.xyz1 = (long)(texChunk->w << 4) | ((long)(texChunk->h << 4) << 16);
        pk->d0.vif0.gif0.xyz1a = 0x5;
    }
}
#pragma inline_depth(smart)
