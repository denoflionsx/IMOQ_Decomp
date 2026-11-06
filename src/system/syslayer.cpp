#include "include_asm.h"
#include "system/libcc3d.h"
#include "system/sysdl.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/sysblt.h"
#include "system/system.h"
#include "stdlib.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

// VU0 conversion to a sign-extended integer.
inline int Ftoi0(float f)
{
    int i;

    __asm__ volatile("qmtc2.ni %1, $vf1; vftoi0.x $vf1, $vf1; qmfc2.ni %0, $vf1; dsll32 %0, %0, 0; dsra32 %0, %0, 0" : "=r"(i) : "r"(f));
    return i;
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

// Draws the frame buffer mirrored.
class ccBufferReverce {
public:
    ccBufferReverce();
    void Init();
    void MakePacket();
}; /* size 0x1 */

// DMA tag pairs invoke a callback when reached by the chain.
class bsPacket0 {
public:
    /* 0x000 */ sceDmaTag df[2];
    /* 0x020 */ sceDmaTag nextTag;
    /* 0x030 */ unsigned long giftag[2];
    /* 0x040 */ int texflush[2]; // the low word holds the page to sample
    /* 0x048 */ long texflushaddr;
    /* 0x050 */ unsigned long tex0;
    /* 0x058 */ long tex0addr;
    /* 0x060 */ unsigned long rest[34];
}; /* size 0x170 */

class bsPacket1 {
public:
    /* 0x000 */ sceDmaTag df[2];
    /* 0x020 */ sceDmaTag nextTag;
    /* 0x030 */ unsigned long giftag[2];
    /* 0x040 */ unsigned long pabe;
    /* 0x048 */ long pabeaddr;
    /* 0x050 */ unsigned long fba1;
    /* 0x058 */ long fba1addr;
    /* 0x060 */ unsigned long texa;
    /* 0x068 */ long texaaddr;
    /* 0x070 */ int texflush[2]; // the low word holds the page to sample
    /* 0x078 */ long texflushaddr;
    /* 0x080 */ unsigned long tex0;
    /* 0x088 */ long tex0addr;
    /* 0x090 */ unsigned long rest1[54];
    /* 0x240 */ unsigned long frame1; // bs2.frame1
    /* 0x248 */ unsigned long rest2[17];
}; /* size 0x2d0 */

class BuffTransPacket {
public:
    /* 0x000 */ sceDmaTag df[2];
    /* 0x020 */ unsigned long d0[16];
    /* 0x0A0 */ unsigned long tex0; // d0.vif0.gif0.tex0
    /* 0x0A8 */ unsigned long rest[17];
}; /* size 0x130 */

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

#ifdef NON_MATCHING
void ccRasterNoize::Init(ccLayer* l_layer)
{
    layer = l_layer;
    y = 0;
    h = Ftoi0(24.0f * l_layer->view->layer_screen[1][1]) >> 4;
    color = 0x80000000;
    if (h > 32) {
        h = 32;
    }
    SetNoize(32);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/system", Init__13ccRasterNoizeFP7ccLayer);
#endif

void ccRasterNoize::SetYH(int l_y, int l_h)
{
    y = Ftoi0(layer->view->layer_screen[1][1] * l_y) >> 4;
    h = Ftoi0(layer->view->layer_screen[1][1] * l_h) >> 4;
    if (h > 32) {
        h = 32;
    }
}

void ccRasterNoize::SetY(int l_y)
{
    y = Ftoi0(layer->view->layer_screen[1][1] * l_y) >> 4;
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

INCLUDE_ASM("asm/main/nonmatchings/system/system", MakePacket__13ccRasterNoizeFv);

ccBufferReverce::ccBufferReverce()
{
    Init();
}

void ccBufferReverce::Init()
{
}

INCLUDE_ASM("asm/main/nonmatchings/system/system", MakePacket__15ccBufferReverceFv);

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
    return sys->fbuffAdrs[(sys->page + 1 + n) & 1];
}

#ifdef NON_MATCHING
static void iFuncBuffSampling0(bsPacket0* pk0)
{
    pk0->tex0 = (long)FBuffAdrs(ccSys, pk0->texflush[0] + 1) | (0x64020000 | ((long)2 << 32));
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/system", iFuncBuffSampling0__FP9bsPacket0);
#endif

#ifdef NON_MATCHING
static void iFuncBuffSampling1(bsPacket1* pk1)
{
    unsigned long tbp;

    tbp = FBuffAdrs(ccSys, pk1->texflush[0] + 1);
    pk1->tex0 = tbp | (0x64020000 | ((long)2 << 32));
    pk1->frame1 = (tbp >> 5) | 0x80000;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/system", iFuncBuffSampling1__FP9bsPacket1);
#endif

INCLUDE_ASM("asm/main/nonmatchings/system/system", MakePacket__16ccBufferSamplingFP7ccLayer);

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

#ifdef NON_MATCHING

inline ccDLSortNode* NewDLSortNode(float z, _sceDmaTag* headTag, _sceDmaTag* tailTag)
{
    ccDLSortNode* n = ccDLSort::buffNow++;

    n->z = z;
    n->front = 0;
    n->back = 0;
    n->headTag = headTag;
    n->tailTag = tailTag;
    return n;
}

void ccDLSort::Add(float z, _sceDmaTag* headTag, _sceDmaTag* tailTag)
{
    ccDLSortNode* now;
    ccDLSortNode* nxt;
    ccDLSortNode* node;

    if (buffNow < buffEnd) {
        node = NewDLSortNode(z, headTag, tailTag);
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
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/system", Add__8ccDLSortFfP10_sceDmaTagP10_sceDmaTag);
#endif

#ifdef NON_MATCHING
// The default frame; the view is put on the view list.
inline ccView::ccView()
{
    ZERO_VECTOR(clipMin);
    ZERO_VECTOR(clipMax);
    clipMax[0] = clipMax[1] = 4095.0f;
    ZERO_VECTOR(bboxClipMin);
    ZERO_VECTOR(bboxClipMax);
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
    SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
    next = root;
    root = this;
}

void ccLayer::Init(short pri, ccView* v)
{
    if (v) {
        view = v;
        viewFlag = 0;
    }
    else {
        view = new ccView;
        viewFlag = 1;
    }
    priority = pri;
    flipFlag = 0;
    Add();
    page = 1;
    Refresh();
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/system", Init__7ccLayerFsP6ccView);
#endif

INCLUDE_ASM("asm/main/nonmatchings/system/system", __dt__7ccLayerFv);

void ccLayer::Refresh()
{
    sort.root = 0;
    if (flipFlag == 0) {
        page = (page + 1) & 1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/system/system", AddAll__7ccLayerFP10_sceDmaTag);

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
    pk->tex0 = (long)FBuffAdrs(ccSys, 1) | 0x20000 | ((long)ccSys->fbuffType << 20) | (0x64000000 | ((long)2 << 32));
}

INCLUDE_ASM("asm/main/nonmatchings/system/system", ccMakePacketDrawBuffTrans__FUiUiUiUiUiPiP7ccLayer);
INCLUDE_ASM("asm/main/nonmatchings/system/system", MakePacketDrawBuffTrans__7ccLayerFP10ccTexChunk);
