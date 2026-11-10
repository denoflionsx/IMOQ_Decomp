#include "include_asm.h"
#include "system/shadow.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"

// GS register setup for drawing into the shadow buffer.
class gss_Packet {
public:
    /* 0x00 */ unsigned long nextTag;
    /* 0x08 */ unsigned int nextTagP[2];
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ unsigned long g0Tag[2];
    /* 0x30 */ unsigned long frame;
    /* 0x38 */ unsigned long framea;
    /* 0x40 */ unsigned long zbuf;
    /* 0x48 */ unsigned long zbufa;
    /* 0x50 */ unsigned long fba;
    /* 0x58 */ unsigned long fbaa;
    /* 0x60 */ unsigned long xyoffset;
    /* 0x68 */ unsigned long xyoffseta;
    /* 0x70 */ unsigned long test;
    /* 0x78 */ unsigned long testa;
    /* 0x80 */ unsigned long rgbaq;
    /* 0x88 */ unsigned long rgbaqa;
    /* 0x90 */ unsigned long scissor;
    /* 0x98 */ unsigned long scissora;
} __attribute__((aligned(16))); /* size 0xa0 */

// Copies the frame buffer into the shadow buffer.
class tfb_Packet {
public:
    /* 0x00 */ unsigned long nextTag;
    /* 0x08 */ unsigned int nextTagP[2];
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ unsigned long g0Tag[2];
    /* 0x30 */ unsigned long frame;
    /* 0x38 */ unsigned long framea;
    /* 0x40 */ unsigned long zbuf;
    /* 0x48 */ unsigned long zbufa;
    /* 0x50 */ unsigned long fba;
    /* 0x58 */ unsigned long fbaa;
    /* 0x60 */ unsigned long xyoffset;
    /* 0x68 */ unsigned long xyoffseta;
    /* 0x70 */ unsigned long tex1;
    /* 0x78 */ unsigned long tex1a;
    /* 0x80 */ unsigned long clamp;
    /* 0x88 */ unsigned long clampa;
    /* 0x90 */ unsigned long test;
    /* 0x98 */ unsigned long testa;
    /* 0xA0 */ unsigned long rgbaq;
    /* 0xA8 */ unsigned long rgbaqa;
    /* 0xB0 */ unsigned long texflush;
    /* 0xB8 */ unsigned long texflusha;
    /* 0xC0 */ unsigned long tex0;
    /* 0xC8 */ unsigned long tex0a;
    /* 0xD0 */ unsigned long scissor;
    /* 0xD8 */ unsigned long scissora;
    /* 0xE0 */ unsigned long uv0;
    /* 0xE8 */ unsigned long uv0a;
    /* 0xF0 */ unsigned long xyz0;
    /* 0xF8 */ unsigned long xyz0a;
    /* 0x100 */ unsigned long uv1;
    /* 0x108 */ unsigned long uv1a;
    /* 0x110 */ unsigned long xyz1;
    /* 0x118 */ unsigned long xyz1a;
} __attribute__((aligned(16))); /* size 0x120 */

// Fills the shadow buffer with a sprite.
class ftb_Packet {
public:
    /* 0x00 */ unsigned long nextTag;
    /* 0x08 */ unsigned int nextTagP[2];
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ sceGifTag g0Tag;
    /* 0x30 */ unsigned long frame;
    /* 0x38 */ unsigned long framea;
    /* 0x40 */ unsigned long xyoffset;
    /* 0x48 */ unsigned long xyoffseta;
    /* 0x50 */ unsigned long fba;
    /* 0x58 */ unsigned long fbaa;
    /* 0x60 */ unsigned long test;
    /* 0x68 */ unsigned long testa;
    /* 0x70 */ unsigned long zbuf;
    /* 0x78 */ unsigned long zbufa;
    /* 0x80 */ unsigned long alpha;
    /* 0x88 */ unsigned long alphaa;
    /* 0x90 */ unsigned long rgbaq;
    /* 0x98 */ unsigned long rgbaqa;
    /* 0xA0 */ unsigned long scissor;
    /* 0xA8 */ unsigned long scissora;
    /* 0xB0 */ unsigned long xyz0;
    /* 0xB8 */ unsigned long xyz0a;
    /* 0xC0 */ unsigned long xyz1;
    /* 0xC8 */ unsigned long xyz1a;
} __attribute__((aligned(16))); /* size 0xd0 */

class fsb_Sprite {
public:
    /* 0x00 */ unsigned long uv0;
    /* 0x08 */ unsigned long uv0a;
    /* 0x10 */ unsigned long xyz0;
    /* 0x18 */ unsigned long xyz0a;
    /* 0x20 */ unsigned long uv1;
    /* 0x28 */ unsigned long uv1a;
    /* 0x30 */ unsigned long xyz1;
    /* 0x38 */ unsigned long xyz1a;
}; /* size 0x40 */

// Clears the shadow buffer to one alpha level.
class fsb_Packet {
public:
    /* 0x00 */ unsigned long nextTag;
    /* 0x08 */ unsigned int nextTagP[2];
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ unsigned long f1Tag[2];
    /* 0x30 */ unsigned long frame;
    /* 0x38 */ unsigned long framea;
    /* 0x40 */ unsigned long zbuf;
    /* 0x48 */ unsigned long zbufa;
    /* 0x50 */ unsigned long xyoffset;
    /* 0x58 */ unsigned long xyoffseta;
    /* 0x60 */ unsigned long scissor;
    /* 0x68 */ unsigned long scissora;
    /* 0x70 */ unsigned long fba;
    /* 0x78 */ unsigned long fbaa;
    /* 0x80 */ unsigned long texflush;
    /* 0x88 */ unsigned long texflusha;
    /* 0x90 */ unsigned long texa;
    /* 0x98 */ unsigned long texaa;
    /* 0xA0 */ unsigned long tex0;
    /* 0xA8 */ unsigned long tex0a;
    /* 0xB0 */ unsigned long tex1;
    /* 0xB8 */ unsigned long tex1a;
    /* 0xC0 */ unsigned long test;
    /* 0xC8 */ unsigned long testa;
    /* 0xD0 */ unsigned long alpha;
    /* 0xD8 */ unsigned long alphaa;
    /* 0xE0 */ unsigned long rgbaq;
    /* 0xE8 */ unsigned long rgbaqa;
    /* 0xF0 */ fsb_Sprite sp[1];
} __attribute__((aligned(16))); /* size 0x130 */

class BuffTransShdSprite {
public:
    /* 0x00 */ unsigned long clamp;
    /* 0x08 */ unsigned long clampa;
    /* 0x10 */ unsigned long uv0;
    /* 0x18 */ unsigned long uv0a;
    /* 0x20 */ unsigned long xyz0;
    /* 0x28 */ unsigned long xyz0a;
    /* 0x30 */ unsigned long uv1;
    /* 0x38 */ unsigned long uv1a;
    /* 0x40 */ unsigned long xyz1;
    /* 0x48 */ unsigned long xyz1a;
}; /* size 0x50 */

// Draws the shadow buffer over the frame, once per blur copy.
class BuffTransShdPacket {
public:
    /* 0x00 */ unsigned long nextTag;
    /* 0x08 */ unsigned int nextTagP[2];
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ unsigned long f1Tag[2];
    /* 0x30 */ unsigned long texflush;
    /* 0x38 */ unsigned long texflusha;
    /* 0x40 */ unsigned long texa;
    /* 0x48 */ unsigned long texaa;
    /* 0x50 */ unsigned long tex0;
    /* 0x58 */ unsigned long tex0a;
    /* 0x60 */ unsigned long tex1;
    /* 0x68 */ unsigned long tex1a;
    /* 0x70 */ unsigned long test;
    /* 0x78 */ unsigned long testa;
    /* 0x80 */ unsigned long alpha;
    /* 0x88 */ unsigned long alphaa;
    /* 0x90 */ unsigned long rgbaq;
    /* 0x98 */ unsigned long rgbaqa;
    /* 0xA0 */ unsigned long zbuf;
    /* 0xA8 */ unsigned long zbufa;
    /* 0xB0 */ BuffTransShdSprite sp[1];
} __attribute__((aligned(16))); /* size 0xb0 + 0x50 per copy */

extern unsigned long alphaBlendTbl[];

static void FillTexBuffer(ccLayer* layer, short tbp0, short tpsm, unsigned char tw, unsigned char th, unsigned int color, int alpha, unsigned int mask);

class ccShadowPolyWork {
public:
    /* 0x0 */ signed short id1;
    /* 0x2 */ signed short id2;
    /* 0x4 */ signed short id3;
    /* 0x6 */ signed short nid;
}; /* size 0x8 */

class ccShortVector3 {
public:
    /* 0x0 */ signed short x;
    /* 0x2 */ signed short y;
    /* 0x4 */ signed short z;
}; /* size 0x6 */

class ccShadowVertWork {
public:
    /* 0x0 */ ccShortVector3 vec;
    /* 0x6 */ signed short nid;
}; /* size 0x8 */

// One mesh edge: its two vertices and the normals of the polygons that share it.
class ccShadowWork {
public:
    /* 0x00 */ signed short flag;
    /* 0x04 */ signed int id1;
    /* 0x08 */ signed int id2;
    /* 0x0C */ signed int idn1;
    /* 0x10 */ signed int idn2;
}; /* size 0x14 */

class Spad00 {
public:
    /* 0x00 */ sceVu0FVECTOR min;
    /* 0x10 */ sceVu0FVECTOR max;
    /* 0x20 */ sceVu0FVECTOR rv1;
    /* 0x30 */ sceVu0FVECTOR rv2;
    /* 0x40 */ sceVu0FVECTOR rv3;
    /* 0x50 */ sceVu0FVECTOR v1;
    /* 0x60 */ sceVu0FVECTOR v2;
    /* 0x70 */ sceVu0FVECTOR v3;
    /* 0x80 */ sceVu0FVECTOR n;
    /* 0x90 */ sceVu0FVECTOR n1;
    /* 0xA0 */ float (*nTbl)[4];
    /* 0xB0 */ sceVu0IVECTOR iv1;
    /* 0xC0 */ sceVu0IVECTOR iv2;
    /* 0xD0 */ sceVu0IVECTOR iv3;
    /* 0xE0 */ sceVu0IVECTOR in;
    /* 0xF0 */ sceVu0IVECTOR in1;
    /* 0x100 */ int (*inTbl)[4];
    /* 0x104 */ ccShadowPolyWork* pTbl;
    /* 0x108 */ ccShadowVertWork* vTbl;
    /* 0x10C */ ccShadowWork* wTbl;
    /* 0x110 */ int id1;
    /* 0x114 */ int id2;
    /* 0x118 */ int id3;
    /* 0x11C */ int idx;
    /* 0x120 */ int idmax;
    /* 0x124 */ short error;
    /* 0x126 */ short nNum;
    /* 0x128 */ int vNum;
    /* 0x12C */ int wNum;
    /* 0x130 */ int iNum;
    /* 0x134 */ int nf0;
    /* 0x138 */ int nf1;
    /* 0x13C */ int nf2;
}; /* size 0x140 */
typedef char check_size_Spad00[sizeof(Spad00) == 0x140 ? 1 : -1];

class Spad01 {
public:
    /* 0x000 */ unsigned char work[0x400];
}; /* size 0x400 */

ccShadowPacket* ccShadowPacket::root;

inline void* zzGetWork(ccDrawPacketCtrl* c, int size)
{
    return c->GetWork(size);
}

inline void AddPacketFront(ccDrawPacketCtrl* c, _sceDmaTag* head, _sceDmaTag* tail)
{
    _sceDmaTag* t;

    if (c->useGrp->dtag0) {
        t = tail;
        if ((1 << (t->id >> 4)) & 0x39) {
            t = (_sceDmaTag*)((char*)t + (t->qwc + 1) * 16);
        }
        t->next = c->useGrp->dtag0;
        c->useGrp->dtag0 = head;
    }
    else {
        c->useGrp->dtag0 = head;
        c->useGrp->dtag1 = tail;
    }
}

inline void CopyIVector(int* dst, int* src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

inline void OuterProductIVector(int* dst, int* a, int* b)
{
    long x = (long)a[1] * (long)b[2] - (long)a[2] * (long)b[1];
    long y = (long)a[2] * (long)b[0] - (long)a[0] * (long)b[2];
    long z = (long)a[0] * (long)b[1] - (long)a[1] * (long)b[0];

    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

// Inferred inline APIs; the names are ours. The normals are 12-bit fixed point,
// so the cross product is shifted back.
inline void OuterProductIVector12(int* dst, int* a, int* b)
{
    long x = (long)a[1] * (long)b[2] - (long)a[2] * (long)b[1];
    long y = (long)a[2] * (long)b[0] - (long)a[0] * (long)b[2];
    long z = (long)a[0] * (long)b[1] - (long)a[1] * (long)b[0];

    dst[0] = x >> 12;
    dst[1] = y >> 12;
    dst[2] = z >> 12;
}

inline void ShortToIVector(int* dst, ccShortVector3* v)
{
    dst[0] = v->x;
    dst[1] = v->y;
    dst[2] = v->z;
    dst[3] = 1;
}

static int SetShadowNormal2(Spad00* s)
{
    int i;
    float f;

    s->iv2[0] = s->iv2[0] - s->iv1[0];
    s->iv2[1] = s->iv2[1] - s->iv1[1];
    s->iv2[2] = s->iv2[2] - s->iv1[2];
    s->iv2[3] = s->iv2[3] - s->iv1[3];
    s->iv3[0] = s->iv3[0] - s->iv1[0];
    s->iv3[1] = s->iv3[1] - s->iv1[1];
    s->iv3[2] = s->iv3[2] - s->iv1[2];
    s->iv3[3] = s->iv3[3] - s->iv1[3];
    s->in[0] = s->iv2[0] - s->iv3[0];
    s->in[1] = s->iv2[1] - s->iv3[1];
    s->in[2] = s->iv2[2] - s->iv3[2];
    s->in[3] = s->iv2[3] - s->iv3[3];
    OuterProductIVector(s->in, s->in, s->iv3);
    s->in[3] = 1;
    sceVu0ITOF0Vector(s->v1, s->in);
    sceVu0Normalize(s->v1, s->v1);
    for (i = 0; i < s->nNum; i++) {
        sceVu0ITOF0Vector(s->v2, s->inTbl[i]);
        sceVu0Normalize(s->v2, s->v2);
        f = sceVu0InnerProduct(s->v1, s->v2);
        // Reuse nearly parallel normals.
        if (f > 0.99609375f) {
            return i;
        }
    }
    CopyIVector(s->inTbl[s->nNum], s->in);
    __asm__ volatile("lqc2 $vf4, 0(%1); vitof12.xyzw $vf5, $vf4; sqc2 $vf5, 0(%0)" : : "r"(s->n), "r"(s->in) : "memory");
    sceVu0DivVector(s->nTbl[s->nNum], s->n, 4096.0f);
    s->nTbl[s->nNum][3] = 0.0f;
    return s->nNum++;
}

static void SetShadowWork2(Spad00* s, int nNum, ccChunkIndex*)
{
    int i;

    ShortToIVector(s->iv1, &s->vTbl[s->id1].vec);
    ShortToIVector(s->iv2, &s->vTbl[s->id2].vec);
    ShortToIVector(s->iv3, &s->vTbl[s->id3].vec);
    s->iv2[0] = s->iv2[0] - s->iv1[0];
    s->iv2[1] = s->iv2[1] - s->iv1[1];
    s->iv2[2] = s->iv2[2] - s->iv1[2];
    s->iv2[3] = s->iv2[3] - s->iv1[3];
    s->iv3[0] = s->iv3[0] - s->iv1[0];
    s->iv3[1] = s->iv3[1] - s->iv1[1];
    s->iv3[2] = s->iv3[2] - s->iv1[2];
    s->iv3[3] = s->iv3[3] - s->iv1[3];
    for (i = 0; i < s->wNum; i++) {
        if (s->wTbl[i].flag == 0 && s->id1 == s->wTbl[i].id2 && s->id2 == s->wTbl[i].id1) {
            if (nNum == s->wTbl[i].idn1) {
                s->nf2++;
                if (i == s->wNum - 1) {
                    s->wNum--;
                }
                else {
                    s->wNum--;
                    s->wTbl[i] = s->wTbl[s->wNum];
                }
                return;
            }
            CopyIVector(s->in1, s->inTbl[s->wTbl[i].idn1]);
            if ((long)s->in1[0] * (long)s->iv3[0] + (long)s->in1[1] * (long)s->iv3[1] + (long)s->in1[2] * (long)s->iv3[2] < 0) {
                s->nf0++;
                OuterProductIVector12(s->in1, s->in1, s->in);
                s->in1[3] = 1;
                s->wTbl[i].idn2 = s->wTbl[i].idn1;
                s->wTbl[i].idn1 = nNum;
                return;
            }
            else {
                s->nf1++;
                OuterProductIVector12(s->in1, s->in, s->in1);
                s->in1[3] = 1;
                s->wTbl[i].idn2 = s->wTbl[i].idn1;
                s->wTbl[i].idn1 = nNum;
                return;
            }
        }
    }
    s->wTbl[s->wNum].flag = 0;
    s->wTbl[s->wNum].id1 = s->id1;
    s->wTbl[s->wNum].id2 = s->id2;
    s->wTbl[s->wNum].idn1 = nNum;
    s->wTbl[s->wNum].idn2 = -1 - nNum;
    s->wNum++;
}

INCLUDE_ASM("asm/main/nonmatchings/system/shadow", DecodeShadowModel__FP11ccMmatChunkP12ccChunkIndexP14ccStreamReaderR14ccVertexMinMum);
INCLUDE_ASM("asm/main/nonmatchings/system/shadow", Draw__13ccShadowModelFP16ccDrawModelParam);
void ccShadowPacket::SetShadowGSReg(ccLayer* layer, short tbp0, short zbp0, short tpsm, unsigned char tw, unsigned char th)
{
    gss_Packet* pk;
    short h;
    short tbw0;

    pk = (gss_Packet*)layer->packetCtrl.GetWork(sizeof(gss_Packet));
    if (!pk) {
        return;
    }
    pk->nextTag = 0x20000009;
    AddPacketFront(&layer->packetCtrl, (sceDmaTag*)pk, (sceDmaTag*)pk);
    pk->nextTagP[0] = 0;
    pk->nextTagP[1] = 0;
    pk->vif0Tag[0] = 0;
    pk->vif0Tag[1] = 0;
    pk->vif0Tag[2] = 0x13000000;
    pk->vif0Tag[3] = 0x51000008;
    h = 1 << th;
    tbw0 = (short)(1 << tw) < 64 ? 1 : (short)(1 << tw) / 64;
    pk->g0Tag[1] = 0xEEEEEEEEEEEEEEEE;
    pk->g0Tag[0] = 0x8007 | (0x10000000UL << 32);
    if (type == 2 || type == 3) {
        pk->frame = (long)(tbp0 / 32) | ((long)tbw0 << 16) | ((long)tpsm << 24);
    }
    else {
        pk->frame = (long)(tbp0 / 32) | ((long)tbw0 << 16) | ((long)tpsm << 24) | (0xFF000000UL << 32);
    }
    pk->framea = 0x4D;
    pk->zbuf = (long)(zbp0 / 32) | (0x30000000 | ((long)1 << 32));
    pk->zbufa = 0x4F;
    pk->fba = 0;
    pk->fbaa = 0x4B;
    pk->xyoffset = (long)(0x8000 - (short)(1 << tw) * 8) | ((long)(0x8000 - h * 8) << 32);
    pk->xyoffseta = 0x19;
    pk->scissor = ((long)((short)(1 << tw) - 1) << 16) | ((long)(h - 1) << 48);
    pk->scissora = 0x41;
    pk->rgbaq = (0x8000UL << 16) | 0x10 | (0x3F800000UL << 32);
    pk->rgbaqa = 1;
    pk->test = 0x70000;
    pk->testa = 0x48;
}
static void TransFrameBuffer(ccLayer* layer, short tbp0, short tpsm, unsigned char tw, unsigned char th, unsigned int flag, unsigned int mask)
{
    tfb_Packet* pk;
    int wpos[4];
    int spos[4];
    short sbp0;
    short spsm;
    short sbw0;
    short h;
    short tbw0;

    pk = (tfb_Packet*)zzGetWork(&layer->packetCtrl, sizeof(tfb_Packet));
    if (!pk) {
        return;
    }
    pk->nextTag = 0x20000011;
    AddPacketFront(&layer->packetCtrl, (sceDmaTag*)pk, (sceDmaTag*)pk);
    pk->nextTagP[0] = 0;
    pk->nextTagP[1] = 0;
    pk->vif0Tag[0] = 0;
    pk->vif0Tag[1] = 0;
    pk->vif0Tag[2] = 0x13000000;
    pk->vif0Tag[3] = 0x51000010;
    if (!flag) {
        sbp0 = ccSys->fbuffAdrs[(ccSys->page + 1) & 1];
        spsm = ccSys->fbuffType;
    }
    else {
        sbp0 = ccSys->zbuffAdrs;
        spsm = ccSys->zbuffType;
    }
    sbw0 = ccSys->screenW < 64 ? 1 : ccSys->screenW / 64;
    layer->view->GetScreenClip(spos);
    layer->view->GetWindowPos(wpos);
    h = 1 << th;
    tbw0 = (short)(1 << tw) < 64 ? 1 : (short)(1 << tw) / 64;
    pk->g0Tag[1] = 0xEEEEEEEEEEEEEEEE;
    pk->g0Tag[0] = 0x800F | (0x118B4000UL << 32);
    pk->frame = (long)(tbp0 / 32) | ((long)tbw0 << 16) | ((long)tpsm << 24) | ((unsigned long)mask << 32);
    pk->framea = 0x4D;
    pk->zbuf = (long)1 << 32;
    pk->zbufa = 0x4F;
    pk->fba = 0;
    pk->fbaa = 0x4B;
    pk->xyoffset = 0;
    pk->xyoffseta = 0x19;
    pk->tex1 = 0;
    pk->tex1a = 0x15;
    pk->clamp = 5;
    pk->clampa = 9;
    pk->rgbaq = 0x80808080 | (0x3F800000UL << 32);
    pk->rgbaqa = 1;
    pk->test = 0x30000;
    pk->testa = 0x48;
    pk->texflush = 0;
    pk->texflusha = 0x3F;
    pk->tex0 = ((long)sbp0 | ((long)sbw0 << 14) | ((long)spsm << 20)) | (0x64000000 | ((long)6 << 32));
    pk->tex0a = 7;
    pk->scissor = ((long)((short)(1 << tw) - 1) << 16) | ((long)(h - 1) << 48);
    pk->scissora = 0x41;
    pk->uv0 = wpos[0] | ((long)wpos[1] << 16);
    pk->uv0a = 3;
    pk->xyz0 = 0;
    pk->xyz0a = 0xD;
    pk->uv1 = wpos[2] | ((long)wpos[3] << 16);
    pk->uv1a = 3;
    pk->xyz1 = ((short)(1 << tw) << 4) | ((long)(h << 4) << 16);
    pk->xyz1a = 5;
}

static inline void SetFillTag(sceGifTag* tag, int alpha)
{
    ((unsigned long*)tag)[1] = 0xEEEEEEEEEEEEEEEE;
    if (alpha == -1) {
        *(unsigned long*)tag = 0x800A | (0x11034000UL << 32);
    }
    else {
        *(unsigned long*)tag = 0x800A | (0x11234000UL << 32);
    }
}

static void FillTexBuffer(ccLayer* layer, short tbp0, short tpsm, unsigned char tw, unsigned char th, unsigned int color, int alpha, unsigned int mask)
{
    ftb_Packet* pk;
    short h;
    short tbw0;

    pk = (ftb_Packet*)layer->packetCtrl.GetWork(sizeof(ftb_Packet));
    if (!pk) {
        return;
    }
    pk->nextTag = 0x2000000C;
    AddPacketFront(&layer->packetCtrl, (sceDmaTag*)pk, (sceDmaTag*)pk);
    pk->nextTagP[0] = 0;
    pk->nextTagP[1] = 0;
    pk->vif0Tag[0] = 0;
    pk->vif0Tag[1] = 0;
    pk->vif0Tag[2] = 0x13000000;
    pk->vif0Tag[3] = 0x5100000B;
    h = 1 << th;
    tbw0 = (short)(1 << tw) < 64 ? 1 : (short)(1 << tw) >> 6;
    SetFillTag(&pk->g0Tag, alpha);
    pk->frame = (long)(tbp0 / 32) | ((long)tbw0 << 16) | ((long)tpsm << 24) | ((unsigned long)mask << 32);
    pk->framea = 0x4D;
    pk->xyoffset = 0;
    pk->xyoffseta = 0x19;
    pk->fba = 0;
    pk->fbaa = 0x4B;
    pk->test = 0x30000;
    pk->testa = 0x48;
    pk->zbuf = (long)1 << 32;
    pk->zbufa = 0x4F;
    pk->alpha = alpha == -1 ? 0 : alphaBlendTbl[alpha];
    pk->alphaa = 0x43;
    pk->rgbaq = color | (0x3F800000UL << 32);
    pk->rgbaqa = 1;
    pk->scissor = ((long)((short)(1 << tw) - 1) << 16) | ((long)(h - 1) << 48);
    pk->scissora = 0x41;
    pk->xyz0 = 0;
    pk->xyz0a = 0xD;
    pk->xyz1 = ((short)(1 << tw) << 4) | ((long)(h << 4) << 16);
    pk->xyz1a = 5;
}

void ccShadowPacket::TransShadowTex(int flag)
{
    static int zureTbl[10][2] = {
        { 0, 0 }, { 16, 16 }, { -16, -16 }, { 0, 14 }, { -14, -8 }, { 14, -8 }, { 16, 16 }, { -16, 16 }, { 16, -16 }, { -16, -16 },
    };
    int ctrl;
    BuffTransShdPacket* pk;
    short w;
    short h;
    short tw;
    short th;
    short tbp0;
    short tbw0;
    int spos[4];
    int i;
    int zurex;
    int zurey;
    int num;

    num = type < 2 ? multi : 1;
    ctrl = shift;
    pk = (BuffTransShdPacket*)zzGetWork(&layer.packetCtrl, num * sizeof(BuffTransShdSprite) + 0xB0);
    if (!pk) {
        return;
    }
    pk->nextTag = (unsigned int)(((num * sizeof(BuffTransShdSprite) + 0xBF) >> 4) + 0x1FFFFFFF);
    AddPacketFront(&layer.packetCtrl, (sceDmaTag*)pk, (sceDmaTag*)pk);
    pk->nextTagP[0] = 0;
    pk->nextTagP[1] = 0;
    pk->vif0Tag[0] = 0;
    pk->vif0Tag[1] = 0;
    pk->vif0Tag[2] = 0x13000000;
    pk->vif0Tag[3] = ((num * sizeof(BuffTransShdSprite) + 0x90) >> 4) | 0x51000000;
    w = 1 << buffTw;
    h = 1 << buffTh;
    tw = buffTw;
    th = buffTh;
    tbw0 = w < 64 ? 1 : w >> 6;
    tbp0 = buffAdrs;
    layer.view->GetScreenClip(spos);
    pk->f1Tag[0] = ((num * sizeof(BuffTransShdSprite) + 0x80) >> 4) | (0x8000 | (0x10AB4000UL << 32));
    pk->f1Tag[1] = 0xEEEEEEEEEEEEEEEE;
    pk->texflusha = 0x3F;
    pk->texaa = 0x3B;
    pk->tex0a = 6;
    pk->tex1a = 0x14;
    pk->testa = 0x47;
    pk->zbufa = 0x4E;
    pk->alphaa = 0x42;
    pk->rgbaqa = 1;
    pk->texflush = 0;
    pk->texa = SCE_GS_SET_TEXA(alpha, 1, 0);
    if (type == 2 || type == 3) {
        pk->tex0 = SCE_GS_SET_TEX0(tbp0, tbw0, 1, tw, th, 1, 0, 0, 0, 0, 0, 0);
        pk->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    }
    else if (!flag) {
        pk->tex0 = SCE_GS_SET_TEX0(tbp0, tbw0, 1, tw, th, 1, 0, 0, 0, 0, 0, 0);
        pk->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 0x80, 0x3F800000);
    }
    else {
        pk->tex0 = SCE_GS_SET_TEX0(tbp0, tbw0, 0, tw, th, 1, 0, 0, 0, 0, 0, 0);
        pk->rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, alpha, 0x3F800000);
    }
    pk->tex1 = SCE_GS_SET_TEX1(0, 0, 1, 0, 0, 0, 0);
    pk->test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    pk->zbuf = SCE_GS_SET_ZBUF(0, 0, 1);
    pk->alpha = alphaBlendTbl[0];
    for (i = 0; i < num; i++) {
        pk->sp[i].clampa = 8;
        pk->sp[i].uv0a = 3;
        pk->sp[i].xyz0a = 0xD;
        pk->sp[i].uv1a = 3;
        pk->sp[i].xyz1a = 5;
        zurex = zureTbl[i + num * (num - 1) / 2][0] * ctrl >> 4;
        zurey = zureTbl[i + num * (num - 1) / 2][1] * ctrl >> 4;
        pk->sp[i].clamp = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
        pk->sp[i].xyz0 = SCE_GS_SET_XYZ(spos[0] + zurex, spos[1] + zurex, 0);
        pk->sp[i].xyz1 = SCE_GS_SET_XYZ(spos[2] + zurey, spos[3] + zurey, 0);
        pk->sp[i].uv0 = SCE_GS_SET_UV(0, 0);
        pk->sp[i].uv1 = SCE_GS_SET_UV(w << 4, h << 4);
    }
}
void ccShadowPacket::FillShadowBuff(unsigned char alpha)
{
    fsb_Packet* pk;
    short w;
    short h;
    short tw;
    short th;
    short tbp0;
    int i;
    short tbw0;

    pk = (fsb_Packet*)layer.packetCtrl.GetWork(sizeof(fsb_Packet));
    if (!pk) {
        return;
    }
    pk->nextTag = 0x20000012;
    AddPacketFront(&layer.packetCtrl, (sceDmaTag*)pk, (sceDmaTag*)pk);
    pk->nextTagP[0] = 0;
    pk->nextTagP[1] = 0;
    pk->vif0Tag[0] = 0;
    pk->vif0Tag[1] = 0;
    pk->vif0Tag[2] = 0x13000000;
    pk->vif0Tag[3] = 0x51000011;
    w = 1 << buffTw;
    h = 1 << buffTh;
    tw = buffTw;
    th = buffTh;
    tbw0 = w < 64 ? 1 : w >> 6;
    tbp0 = buffAdrs;
    pk->f1Tag[1] = 0xEEEEEEEEEEEEEEEE;
    pk->f1Tag[0] = 0x8010 | (0x118B4000UL << 32);
    pk->framea = 0x4D;
    pk->zbufa = 0x4F;
    pk->xyoffseta = 0x19;
    pk->fbaa = 0x4B;
    pk->scissora = 0x41;
    pk->texflusha = 0x3F;
    pk->texaa = 0x3B;
    pk->tex0a = 7;
    pk->tex1a = 0x15;
    pk->testa = 0x48;
    pk->alphaa = 0x43;
    pk->rgbaqa = 1;
    pk->frame = SCE_GS_SET_FRAME(tbp0 >> 5, tbw0, 0, 0);
    pk->zbuf = SCE_GS_SET_ZBUF(0, 0x30, 1);
    pk->xyoffset = SCE_GS_SET_XYOFFSET(0, 0);
    pk->fba = SCE_GS_SET_FBA(0);
    pk->scissor = SCE_GS_SET_SCISSOR(0, w - 1, 0, h - 1);
    pk->texflush = 0;
    pk->texa = SCE_GS_SET_TEXA(alpha, 1, 0);
    pk->tex0 = SCE_GS_SET_TEX0(tbp0, tbw0, 1, tw, th, 1, 0, 0, 0, 0, 0, 0);
    pk->tex1 = SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
    pk->test = SCE_GS_SET_TEST(1, 5, alpha, 0, 0, 0, 1, 1);
    pk->alpha = alphaBlendTbl[0];
    pk->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    for (i = 0; i < 1; i++) {
        pk->sp[i].uv0a = 3;
        pk->sp[i].xyz0a = 0xD;
        pk->sp[i].uv1a = 3;
        pk->sp[i].xyz1a = 5;
        pk->sp[i].xyz0 = SCE_GS_SET_XYZ(0, 0, 0);
        pk->sp[i].xyz1 = SCE_GS_SET_XYZ(w << 4, h << 4, 0);
        pk->sp[i].uv0 = SCE_GS_SET_UV(0, 0);
        pk->sp[i].uv1 = SCE_GS_SET_UV(w << 4, h << 4);
    }
}

void ccShadowPacket::SetShadowPacket()
{
    Spad01* s;
    ccShadowPacketList* pl;
    int flag;

    if (!plistRoot) {
        return;
    }
    s = (Spad01*)ccSpadAlloc(sizeof(Spad01));
    if (type == 2 || type == 3) {
        TransShadowTex(0);
        for (pl = plistRoot; pl; pl = pl->next) {
            AddPacketFront(&layer.packetCtrl, pl->tags, pl->tage);
        }
        SetShadowGSReg(&layer, buffAdrs, zbuffAdrs, 0, buffTw, buffTh);
        FillTexBuffer(&layer, buffAdrs, 0, buffTw, buffTh, 0, -1, 0);
        TransFrameBuffer(&layer, zbuffAdrs, 0x30, buffTw, buffTh, 1, 0);
        plistRoot = 0;
    }
    else {
        flag = plistNum < 2 && plistRoot->alpha == 0x80 ? 0 : 1;
        TransShadowTex(flag);
        for (pl = plistRoot; pl; pl = pl->next) {
            if (flag) {
                FillShadowBuff(pl->alpha);
                FillTexBuffer(&layer, buffAdrs, 0, buffTw, buffTh, 0x80808080, 2, 0xFF000000);
            }
            else {
                FillTexBuffer(&layer, buffAdrs, 0, buffTw, buffTh, 0x80808080, 2, 0);
            }
            AddPacketFront(&layer.packetCtrl, pl->tags, pl->tage);
            SetShadowGSReg(&layer, buffAdrs, zbuffAdrs, 0, buffTw, buffTh);
            if (!pl->next) {
                FillTexBuffer(&layer, buffAdrs, 0, buffTw, buffTh, 0x808080, -1, 0);
            }
            else {
                FillTexBuffer(&layer, buffAdrs, 0, buffTw, buffTh, 0x80808080, -1, 0xFF000000);
            }
        }
        TransFrameBuffer(&layer, zbuffAdrs, 0x30, buffTw, buffTh, 1, 0);
        plistRoot = 0;
    }
    plistNum = 0;
    ccSys->spadAdrs = (unsigned int)s;
}

void ccShadowPacket::SetShadowPacketAll()
{
    ccShadowPacket* shd;

    for (shd = root; shd; shd = shd->next) {
        shd->SetShadowPacket();
    }
}

ccShadowPacketList* ccShadowPacket::GetPacketList(int alpha)
{
    ccShadowPacketList* ptbl;
    ccShadowPacketList* ptbl2;

    ptbl2 = 0;
    for (ptbl = plistRoot; ptbl; ptbl = ptbl->next) {
        if (ptbl->alpha == alpha) {
            return ptbl;
        }
        if (alpha < ptbl->alpha) {
            ptbl2 = ptbl;
        }
    }
    if (plistNum < 15) {
        plistTbl[plistNum].alpha = alpha;
        plistTbl[plistNum].tage = 0;
        if (!ptbl2) {
            plistTbl[plistNum].next = plistRoot;
            plistRoot = &plistTbl[plistNum];
        }
        else {
            plistTbl[plistNum].next = ptbl2->next;
            ptbl2->next = &plistTbl[plistNum];
        }
        return &plistTbl[plistNum++];
    }
    if (!ptbl2) {
        return plistRoot;
    }
    if (ptbl2->next && ptbl2->next->alpha - alpha > alpha - ptbl2->alpha) {
        return ptbl2->next;
    }
    return ptbl2;
}

#define SKIP_DATA(t)                                                                                                                                                     \
    if ((1 << ((t)->id >> 4)) & 0x39) {                                                                                                                                  \
        (t) = (sceDmaTag*)((char*)(t) + ((t)->qwc + 1) * 16);                                                                                                            \
    }

void ccShadowPacket::AddPacket(int alpha, void* tag1, void* tag2)
{
    ccShadowPacketList* plist;
    sceDmaTag* t1;
    sceDmaTag* t2;

    plist = GetPacketList(alpha);
    if (plist->tage) {
        t1 = plist->tage;
        t2 = (sceDmaTag*)tag2;
        SKIP_DATA(t1);
        SKIP_DATA(t2);
        t2->next = t1->next;
        t1->next = (sceDmaTag*)tag1;
        plist->tage = (sceDmaTag*)tag2;
    }
    else {
        plist->tags = (sceDmaTag*)tag1;
        plist->tage = (sceDmaTag*)tag2;
    }
}

ccShadowPacket::ccShadowPacket(short pri, ccView* view)
    : layer(pri, view)
{
    next = root;
    root = this;
    plistNum = 0;
    plistRoot = 0;
    type = 1;
    buffTw = 0;
    buffTh = 0;
    buffAdrs = 0;
    zbuffAdrs = 0;
    multi = 1;
    shift = 0;
    alpha = 0x20;
}

ccShadowPacket::ccShadowPacket(ccShadowChunk* chunk, ccView* view)
    : layer(chunk->pri, view)
{
    next = root;
    root = this;
    plistNum = 0;
    plistRoot = 0;
    type = 1;
    alpha = 0x20;
    multi = chunk->multi;
    shift = chunk->shift;
    SetBuffer(chunk->buffx, chunk->buffy, chunk->buffw, chunk->buffh);
    zbuffAdrs = ccGetPageAdrs(0x30, chunk->zbuffx, chunk->zbuffy) << 5;
}

ccShadowPacket::~ccShadowPacket()
{
    ccShadowPacket* old;
    ccShadowPacket* shd;

    old = 0;
    for (shd = root; shd; shd = shd->next) {
        if (shd == this) {
            if (old) {
                old->next = shd->next;
            }
            else {
                root = shd->next;
            }
            break;
        }
        old = shd;
    }
}

void ccShadowPacket::SetBuffer(int x, int y, int w, int h)
{
    int i;
    int j;

    buffAdrs = ccGetBuffAdrs(0, x, y);
    for (i = 0; (w >> i) >= 2; i++) {
    }
    for (j = 0; (h >> j) >= 2; j++) {
    }
    buffTw = i;
    buffTh = j;
}

INCLUDE_ASM("asm/main/nonmatchings/system/shadow", __dt__10ccModifierFv);
INCLUDE_ASM("asm/main/nonmatchings/system/shadow", __dt__9ccMorpherFv);
INCLUDE_ASM("asm/main/nonmatchings/system/shadow", __dt__11ccOmniLightFv);
INCLUDE_ASM("asm/main/nonmatchings/system/shadow", __dt__11ccSpotLightFv);
INCLUDE_ASM("asm/main/nonmatchings/system/shadow", __dt__13ccDirectLightFv);
INCLUDE_ASM("asm/main/nonmatchings/system/shadow", __dt__14ccDistantLightFv);
