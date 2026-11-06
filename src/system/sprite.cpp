// D:\usr\RpgUS\prog\system\sprite.cpp
// 2-D sprites and masks: building and sending their GS packets, including text
// drawn from the font texture.

#include "cchalt.h"
#include "include_asm.h"
#include "libvu0.h"
#include "system/fade.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/sprite.h"
#include "system/sysblt.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"

#pragma inline_depth(4)

class ccChunkIndex;
class ccBltGrpChunk;

// Whole GS registers: nothing here reads their fields.
struct sceGsTexflush {
    unsigned long v;
};
struct sceGsClamp {
    unsigned long v;
};
struct sceGsMiptbp1 {
    unsigned long v;
};

class ccSpriteTex {  // size 0x90
public:
    /* 0x00 */ _sceDmaTag nextTag;
    /* 0x10 */ sceGifTag giftag;
    /* 0x20 */ sceGsTest test;
    /* 0x28 */ long testaddr;
    /* 0x30 */ sceGsZbuf zbuf;
    /* 0x38 */ long zbufaddr;
    /* 0x40 */ sceGsTexflush texflush;
    /* 0x48 */ long texflushaddr;
    /* 0x50 */ sceGsTex0 tex0;
    /* 0x58 */ long tex0addr;
    /* 0x60 */ sceGsTex1 tex1;
    /* 0x68 */ long tex1addr;
    /* 0x70 */ sceGsClamp clamp1;
    /* 0x78 */ long clamp1addr;
    /* 0x80 */ sceGsAlpha alpha1;
    /* 0x88 */ long alpha1addr;
};
typedef char check_size_ccSpriteTex[sizeof(ccSpriteTex) == 0x90 ? 1 : -1];

class ccTexChunk : public ccChunkBasis {  // size 0x48
public:
    /* 0x08 */ sceGsTex0 tex0;
    /* 0x10 */ sceGsTex1 tex1;
    /* 0x18 */ sceGsMiptbp1 miptbp1;
    /* 0x20 */ sceGsClamp clamp;
    /* 0x28 */ ccBltData* bltData;
    /* 0x2C */ unsigned short flag;
    /* 0x30 */ ccChunkIndex* clutIndex;
    /* 0x34 */ ccTexChunk* next;
    /* 0x38 */ ccBltGrpChunk* bltGrpChunk;
    /* 0x3C */ unsigned short w;
    /* 0x3E */ unsigned short h;
    /* 0x40 */ unsigned char mipmap;
    /* 0x41 */ unsigned char psm;
    /* 0x42 */ unsigned char aref;
    /* 0x43 */ unsigned char tw;
    /* 0x44 */ unsigned char th;
    /* 0x45 */ unsigned char dupBltData : 1;
    /* 0x45 */ unsigned char dupGrpChunk : 1;
};
typedef char check_size_ccTexChunk[sizeof(ccTexChunk) == 0x48 ? 1 : -1];

class ccClutChunk : public ccChunkBasis {  // size 0x28
public:
    /* 0x08 */ sceGsTex0 tex0;
    /* 0x10 */ ccBltData* bltData;
    /* 0x14 */ unsigned short flag;
    /* 0x18 */ ccClutChunk* next;
    /* 0x1C */ ccBltGrpChunk* bltGrpChunk;
    /* 0x20 */ unsigned short w;
    /* 0x22 */ unsigned short h;
    /* 0x24 */ unsigned char cpsm;
    /* 0x25 */ unsigned char psm;
    /* 0x26 */ unsigned char dupBltData : 1;
    /* 0x26 */ unsigned char dupGrpChunk : 1;
};
typedef char check_size_ccClutChunk[sizeof(ccClutChunk) == 0x28 ? 1 : -1];

extern unsigned long alphaBlendTbl[];
extern ccSprite* fontTex;

static const unsigned long ccSpriteGIFtagTF[2] = { 0x60AB400000008000, 0x0000000000535316 };
static const unsigned long ccSpriteGIFtagTRF[2] = { 0xA0AA400000000001, 0x0000005353535316 };
static const unsigned long ccSpriteGIFtagTG[2] = { 0xD0AE400000000001, 0x0005315315315316 };
static const unsigned long ccSpriteGIFtagTRG[2] = { 0xD0AE400000000001, 0x0005315315315316 };
static const unsigned long ccSpriteGIFtagF[2] = { 0x30A3400000008000, 0x0000000000000551 };
static const unsigned long ccSpriteGIFtagRF[2] = { 0x50A2400000000001, 0x0000000000055551 };
static const unsigned long ccSpriteGIFtagG[2] = { 0x80A6400000000001, 0x0000000051515151 };
static const unsigned long ccSpriteGIFtagRG[2] = { 0x80A6400000000001, 0x0000000051515151 };

ccSprite::ccSprite()
{
    flipFlag = 0;
    ctrl = 0;
    type = 0;
    packetNum = 0;
    packetMax = 0;
    packetSize = 0;
    packet = 0;
    cy = 0.0f;
    cx = 0.0f;
    rot = 0.0f;
    dy = 0.0f;
    dx = 0.0f;
    sy = 0.0f;
    sx = 0.0f;
    sv = 0;
    su = 0;
    wv = 0;
    wu = 0;
    wi = 1;
    color[0][0] = color[0][1] = color[1][0] = color[1][1] = color[2][0] = color[2][1] = color[3][0] = color[3][1] =
        0x80 | ((unsigned long)0x80 << 32);
    transp = 1.0f;
    alphaBlendType = 0;
    layer = 0;
    bltGrp = 0;
    texChunk = 0;
    clutChunk = 0;
}

ccSprite::~ccSprite()
{
}

void ccSprite::SetPrim(int m, int t)
{
    if (m) {
        packetMax = m;
        type = t;
        switch (t) {
        case 1:
            ctrl = 0xB;
            tag[0] = ccSpriteGIFtagTRF[0];
            tag[1] = ccSpriteGIFtagTRF[1];
            nreg = 0xA;
            packetSize = m * (nreg + 1) + 1;
            break;
        case 2:
            ctrl = 0xD;
            tag[0] = ccSpriteGIFtagTG[0];
            tag[1] = ccSpriteGIFtagTG[1];
            nreg = 0xD;
            packetSize = m * (nreg + 1) + 1;
            break;
        case 3:
            ctrl = 0xF;
            tag[0] = ccSpriteGIFtagTRG[0];
            tag[1] = ccSpriteGIFtagTRG[1];
            nreg = 0xD;
            packetSize = m * (nreg + 1) + 1;
            break;
        case 5:
            ctrl = 0xA;
            tag[0] = ccSpriteGIFtagRF[0];
            tag[1] = ccSpriteGIFtagRF[1];
            nreg = 5;
            packetSize = m * (nreg + 1) + 1;
            break;
        case 6:
            ctrl = 0xC;
            tag[0] = ccSpriteGIFtagG[0];
            tag[1] = ccSpriteGIFtagG[1];
            nreg = 8;
            packetSize = m * (nreg + 1) + 1;
            break;
        case 7:
            ctrl = 0xE;
            tag[0] = ccSpriteGIFtagRG[0];
            tag[1] = ccSpriteGIFtagRG[1];
            nreg = 8;
            packetSize = m * (nreg + 1) + 1;
            break;
        case 0:
            ctrl = 1;
            tag[0] = ccSpriteGIFtagTF[0];
            tag[1] = ccSpriteGIFtagTF[1];
            nreg = 6;
            packetSize = m * nreg + 2;
            break;
        case 4:
            ctrl = 0;
            tag[0] = ccSpriteGIFtagF[0];
            tag[1] = ccSpriteGIFtagF[1];
            nreg = 3;
            packetSize = m * nreg + 2;
            break;
        }
    }
}

// Puts a packet in front of a layer's list, as in fade.cpp. The name is ours.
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
    } else {
        c->useGrp->dtag0 = head;
        c->useGrp->dtag1 = tail;
    }
}

// The sprite's layer, or the active one. The name is ours.
static inline ccLayer* LayerOf(ccSprite* s)
{
    ccLayer* l;

    l = s->layer;
    if (!l) {
        l = ccLayer::active;
    }
    return l;
}

// The write position in the sprite's packet, allocating it on first use. The
// name is ours.
static inline ccDma* PacketTop(ccSprite* s, ccLayer* l)
{
    if (!s->packet) {
        s->packet = (ccDma*)l->packetCtrl.GetWork((s->packetSize << 4) + 0x90);
        if (!s->packet) {
            return 0;
        }
    }
    if (s->ctrl & 8) {
        return (ccDma*)((char*)s->packet + (s->packetNum * (s->nreg + 1) << 4) + 0xA0);
    }
    return (ccDma*)((char*)s->packet + (s->packetNum * s->nreg << 4) + 0xB0);
}

// Chains the texture setup at the top of the packet. The name is ours.
static inline void SendTexTag(ccLayer* l, ccDma* t)
{
    t->ul64[0] = 0x20000008;
    AddPacketFront(&l->packetCtrl, &t->dmaTag, &t->dmaTag);
}

void ccSprite::SendPacket()
{
    ccLayer* l;
    ccDma* p;

    if (!flipFlag) {
        l = LayerOf(this);
        if (packetNum && packet) {
            p = &packet[9];
            p->ul128 = 0;
            if (ctrl & 8) {
                int pn;

                pn = packetNum * (nreg + 1);
                p->ul32[2] = 0x11000000;
                p->ul32[3] = pn | 0x50000000;
                ((ccDma*)((char*)p + (pn << 4) + 16 - ((nreg + 1) << 4)))->ul64[0] |= 0x8000;
                p->ul64[0] = (unsigned int)(((unsigned int)(((pn + 1) << 4) + 15) >> 4) + 0x1FFFFFFF);
                AddPacketFront(&l->packetCtrl, &p->dmaTag, &p->dmaTag);
            } else {
                int pn;

                pn = packetNum * nreg;
                p->ul32[2] = 0x11000000;
                p->ul32[3] = (pn + 1) | 0x50000000;
                p[1].ul64[0] = tag[0];
                p[1].ul64[1] = tag[1];
                p[1].ul32[0] |= packetNum;
                p->ul64[0] = (unsigned int)(((unsigned int)(((pn + 2) << 4) + 15) >> 4) + 0x1FFFFFFF);
                AddPacketFront(&l->packetCtrl, &p->dmaTag, &p->dmaTag);
            }
        }
        if (packet) {
            SetTag((ccSpriteTex*)packet);
            SendTexTag(l, packet);
            Trans();
        }
        packetNum = 0;
        packet = 0;
    }
}

void ccSprite::MakePacket(int code, int t)
{
    char str[2];

    str[0] = code;
    if (!t) {
        str[1] = 0;
    } else {
        str[1] = -1;
    }
    MakePacketStr(str, t);
}

struct S {
    ccDma tex;
    ccDma rgba01;
    ccDma rgba02;
    ccDma rgba03;
    ccDma rgba04;
    ccDma trgba01;
    ccDma trgba02;
    ccDma trgba03;
    ccDma trgba04;
    ccDma srgba01;
    ccDma srgba02;
    ccDma srgba03;
    ccDma srgba04;
    ccDma v01;
    ccDma v02;
    ccDma v03;
    ccDma v04;
    ccDma t01;
    ccDma t02;
    ccDma t03;
    ccDma t04;
    int u;
    int v;
    int inv;
    int wu;
    int wv;
    int wi;
    unsigned int cdi;
    int bvi;
    int rlim;
    float bvf[2][2];
    sceVu0FVECTOR dv;
    sceVu0FVECTOR sv;
    sceVu0FVECTOR nxv;
    sceVu0FVECTOR nyv;
    sceVu0IVECTOR dvi;
    sceVu0IVECTOR svi;
    sceVu0FMATRIX m;
};
typedef char check_size_S[sizeof(S) == 0x230 ? 1 : -1];

#ifdef NON_MATCHING
// Saved registers differ (the game has p, s and l in s1, s2 and s3).
void ccSprite::MakePacketStr(char* str, int t)
{
    ccLayer* l;
    ccDma* p;
    S* s;
    unsigned long a;
    int nl;
    int i;

    if (flipFlag || !fontTex) {
        goto ret;
    }
    p = PacketTop(this, LayerOf(this));
    l = LayerOf(this);
    if (!p) {
        goto ret;
    }
    s = (S*)ccSpadAlloc(sizeof(S));
    if (ctrl & 1) {
        s->tex.ul128 = 0;
        s->tex.ul64[0] = *(unsigned long*)&tex0;
        s->u = su << 4;
        s->v = sv << 4;
        s->inv = (1 << tex0.TH) << 4;
        s->wu = wu;
        s->wv = wv;
        s->wi = wi;
    }
    if (ctrl & 2) {
        sceVu0UnitMatrix(s->m);
        sceVu0RotMatrixZ(s->m, s->m, -rot);
        s->nxv[0] = sx;
        s->nxv[1] = 0.0f;
        s->nxv[2] = 0.0f;
        s->nxv[3] = 1.0f;
        sceVu0ApplyMatrix(s->nxv, s->m, s->nxv);
        s->nyv[0] = 0.0f;
        s->nyv[1] = sy;
        s->nyv[2] = 0.0f;
        s->nyv[3] = 1.0f;
        sceVu0ApplyMatrix(s->nyv, s->m, s->nyv);
        s->dv[0] = cx;
        s->dv[1] = cy;
        s->dv[2] = 0.0f;
        s->dv[3] = 1.0f;
        sceVu0ApplyMatrix(s->dv, s->m, s->dv);
        s->dv[0] += dx;
        s->dv[1] += dy;
        s->dv[2] = 0.0f;
        s->dv[3] = 1.0f;
        s->bvf[0][0] = s->dv[0];
        s->bvf[0][1] = s->dv[1];
        s->bvf[1][0] = dx;
        s->bvf[1][1] = dy;
    } else {
        s->dv[0] = dx + cx;
        s->dv[1] = dy + cy;
        s->dv[2] = 0.0f;
        s->dv[3] = 1.0f;
        l->view->ApplyLayerScreenMatrix(s->dvi, s->dv);
        s->sv[0] = sx * l->view->layer_screen[0][0];
        s->sv[1] = sy * l->view->layer_screen[1][1];
        s->sv[2] = 0.0f;
        s->sv[3] = 1.0f;
        sceVu0FTOI0Vector(s->svi, s->sv);
        s->bvi = s->dvi[0];
        s->bvf[1][0] = dx;
    }
    a = (color[0][1] >> 32) & 0xFF;
    a = (unsigned long)((float)a * transp);
    s->rgba01.ul64[0] = color[0][0];
    s->rgba01.ul64[1] = (color[0][1] & 0xFF) | (a << 32);
    if (ctrl & 4) {
        a = (color[1][1] >> 32) & 0xFF;
        a = (unsigned long)((float)a * transp);
        s->rgba02.ul64[0] = color[1][0];
        s->rgba02.ul64[1] = (color[1][1] & 0xFF) | (a << 32);
        a = (color[2][1] >> 32) & 0xFF;
        a = (unsigned long)((float)a * transp);
        s->rgba03.ul64[0] = color[2][0];
        s->rgba03.ul64[1] = (color[2][1] & 0xFF) | (a << 32);
        a = (color[3][1] >> 32) & 0xFF;
        a = (unsigned long)((float)a * transp);
        s->rgba04.ul64[0] = color[3][0];
        s->rgba04.ul64[1] = (color[3][1] & 0xFF) | (a << 32);
    }
    if (ctrl & 0x10) {
        a = (color[0][1] >> 32) & 0xFF;
        a = (unsigned long)((float)a * transp);
        s->srgba01.ul64[0] = 0x10 | ((unsigned long)0x10 << 32);
        s->srgba01.ul64[1] = 0x10 | (a << 32);
        if (ctrl & 4) {
            a = (color[1][1] >> 32) & 0xFF;
            a = (unsigned long)((float)a * transp);
            s->srgba02.ul64[0] = 0x10 | ((unsigned long)0x10 << 32);
            s->srgba02.ul64[1] = 0x10 | (a << 32);
            a = (color[2][1] >> 32) & 0xFF;
            a = (unsigned long)((float)a * transp);
            s->srgba03.ul64[0] = 0x10 | ((unsigned long)0x10 << 32);
            s->srgba03.ul64[1] = 0x10 | (a << 32);
            a = (color[3][1] >> 32) & 0xFF;
            a = (unsigned long)((float)a * transp);
            s->srgba04.ul64[0] = 0x10 | ((unsigned long)0x10 << 32);
            s->srgba04.ul64[1] = 0x10 | (a << 32);
        }
    }
    while (1) {
        s->cdi = *str;
        str++;
        s->cdi &= 0xFF;
        nl = 0;
        if (!t) {
            if (s->cdi == 0) {
                break;
            }
            if (s->cdi == 10) {
                nl = 1;
            }
            if (s->cdi <= 32 || s->cdi >= 0x80) {
                goto advance;
            }
            s->cdi -= 32;
        } else {
            if (s->cdi == 0xFF) {
                break;
            }
            if (s->cdi == 0xFE) {
                nl = 1;
            }
        }
        if (nl) {
            if (ctrl & 2) {
                s->bvf[0][0] += s->nyv[0];
                s->bvf[0][1] += s->nyv[1];
                s->dv[0] = s->bvf[0][0];
                s->dv[1] = s->bvf[0][1];
                dx = s->bvf[1][0] + s->nyv[0];
                dy = s->bvf[1][1] + s->nyv[1];
            } else {
                s->dvi[0] = s->bvi;
                s->dvi[1] += s->svi[1];
                dx = s->bvf[1][0];
                dy += sy;
            }
            continue;
        }
        for (i = 0; i < 2; i++) {
            if (packetMax <= packetNum) {
                goto end;
            }
            if (i == 0) {
                if (!(ctrl & 0x10)) {
                    continue;
                }
                if (ctrl & 2) {
                    s->dv[0] += l->view->layer_screen[0][0];
                    s->dv[1] += l->view->layer_screen[1][1];
                } else {
                    s->dvi[0] = s->dvi[0] + l->view->layer_screen[0][0];
                    s->dvi[1] = s->dvi[1] + l->view->layer_screen[1][1];
                }
                s->rgba01.ul128 = s->srgba01.ul128;
                s->rgba02.ul128 = s->srgba02.ul128;
                s->rgba03.ul128 = s->srgba03.ul128;
                s->rgba04.ul128 = s->srgba04.ul128;
            } else {
                if (ctrl & 0x10) {
                    if (ctrl & 2) {
                        s->dv[0] -= l->view->layer_screen[0][0];
                        s->dv[1] -= l->view->layer_screen[1][1];
                    } else {
                        s->dvi[0] = s->dvi[0] - l->view->layer_screen[0][0];
                        s->dvi[1] = s->dvi[1] - l->view->layer_screen[1][1];
                    }
                }
                s->rgba01.ul128 = s->trgba01.ul128;
                s->rgba02.ul128 = s->trgba02.ul128;
                s->rgba03.ul128 = s->trgba03.ul128;
                s->rgba04.ul128 = s->trgba04.ul128;
            }
            if (ctrl & 8) {
                if (ctrl & 1) {
                    s->t01.ul128 = 0;
                    s->t01.ul32[0] = s->u * (s->cdi % s->wi) + s->wu;
                    s->t01.ul32[1] = s->inv - s->wv - s->v * (s->cdi / s->wi) - 1;
                    s->t02.ul128 = s->t01.ul128;
                    s->t02.ul32[1] -= s->v - 1;
                    s->t03.ul128 = s->t01.ul128;
                    s->t03.ul32[0] += s->u;
                    s->t04.ul128 = s->t01.ul128;
                    s->t04.ul32[0] += s->u;
                    s->t04.ul32[1] -= s->v - 1;
                    if (ctrl & 0x20) {
                        s->v01.ul128 = s->t01.ul128;
                        s->t01.ul128 = s->t03.ul128;
                        s->t03.ul128 = s->v01.ul128;
                        s->v01.ul128 = s->t02.ul128;
                        s->t02.ul128 = s->t04.ul128;
                        s->t04.ul128 = s->v01.ul128;
                        s->t01.ul32[0]--;
                        s->t02.ul32[0]--;
                        s->t03.ul32[0]--;
                        s->t04.ul32[0]--;
                    }
                    if (ctrl & 0x40) {
                        s->v01.ul128 = s->t01.ul128;
                        s->t01.ul128 = s->t02.ul128;
                        s->t02.ul128 = s->v01.ul128;
                        s->v01.ul128 = s->t03.ul128;
                        s->t03.ul128 = s->t04.ul128;
                        s->t04.ul128 = s->v01.ul128;
                    }
                }
                if (ctrl & 2) {
                    s->rlim = 0;
                    l->view->ApplyLayerScreenMatrix(s->dvi, s->dv);
                    if (0x9000 < s->dvi[0] || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8E00 || s->dvi[1] + s->svi[1] < 0x7200) {
                        s->rlim++;
                    }
                    s->v01.ul128 = 0;
                    s->v01.ul32[0] = s->dvi[0];
                    s->v01.ul32[1] = s->dvi[1];
                    s->sv[0] = s->dv[0] + s->nyv[0];
                    s->sv[1] = s->dv[1] + s->nyv[1];
                    s->sv[2] = 0.0f;
                    s->sv[3] = 1.0f;
                    l->view->ApplyLayerScreenMatrix(s->dvi, s->sv);
                    if (s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8E00 || s->dvi[1] + s->svi[1] < 0x7200) {
                        s->rlim++;
                    }
                    s->v02.ul128 = 0;
                    s->v02.ul32[0] = s->dvi[0];
                    s->v02.ul32[1] = s->dvi[1];
                    s->sv[0] = s->dv[0] + s->nxv[0];
                    s->sv[1] = s->dv[1] + s->nxv[1];
                    s->sv[2] = 0.0f;
                    s->sv[3] = 1.0f;
                    l->view->ApplyLayerScreenMatrix(s->dvi, s->sv);
                    if (s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8E00 || s->dvi[1] + s->svi[1] < 0x7200) {
                        s->rlim++;
                    }
                    s->v03.ul128 = 0;
                    s->v03.ul32[0] = s->dvi[0];
                    s->v03.ul32[1] = s->dvi[1];
                    s->sv[0] = s->nyv[0] + (s->dv[0] + s->nxv[0]);
                    s->sv[1] = s->nyv[1] + (s->dv[1] + s->nxv[1]);
                    s->sv[2] = 0.0f;
                    s->sv[3] = 1.0f;
                    l->view->ApplyLayerScreenMatrix(s->dvi, s->sv);
                    if (s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8E00 || s->dvi[1] + s->svi[1] < 0x7200) {
                        s->rlim++;
                    }
                    s->v04.ul128 = 0;
                    s->v04.ul32[0] = s->dvi[0];
                    s->v04.ul32[1] = s->dvi[1];
                    if (s->rlim >= 4) {
                        continue;
                    }
                } else {
                    if (s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8E00 || s->dvi[1] + s->svi[1] < 0x7200) {
                        continue;
                    }
                    s->v01.ul128 = 0;
                    s->v01.ul32[0] = s->dvi[0];
                    s->v01.ul32[1] = s->dvi[1];
                    s->v02.ul128 = s->v01.ul128;
                    s->v02.ul32[1] += s->svi[1];
                    s->v03.ul128 = s->v01.ul128;
                    s->v03.ul32[0] += s->svi[0];
                    s->v04.ul128 = s->v01.ul128;
                    s->v04.ul32[0] += s->svi[0];
                    s->v04.ul32[1] += s->svi[1];
                }
                p[0].ul64[0] = tag[0];
                p[0].ul64[1] = tag[1];
                switch (type) {
                case 1:
                    p[1].ul128 = s->tex.ul128;
                    p[2].ul128 = s->rgba01.ul128;
                    p[3].ul128 = s->t01.ul128;
                    p[4].ul128 = s->v01.ul128;
                    p[5].ul128 = s->t02.ul128;
                    p[6].ul128 = s->v02.ul128;
                    p[7].ul128 = s->t03.ul128;
                    p[8].ul128 = s->v03.ul128;
                    p[9].ul128 = s->t04.ul128;
                    p[10].ul128 = s->v04.ul128;
                    break;
                case 2:
                case 3:
                    p[1].ul128 = s->tex.ul128;
                    p[2].ul128 = s->rgba01.ul128;
                    p[3].ul128 = s->t01.ul128;
                    p[4].ul128 = s->v01.ul128;
                    p[5].ul128 = s->rgba02.ul128;
                    p[6].ul128 = s->t02.ul128;
                    p[7].ul128 = s->v02.ul128;
                    p[8].ul128 = s->rgba03.ul128;
                    p[9].ul128 = s->t03.ul128;
                    p[10].ul128 = s->v03.ul128;
                    p[11].ul128 = s->rgba04.ul128;
                    p[12].ul128 = s->t04.ul128;
                    p[13].ul128 = s->v04.ul128;
                    break;
                case 5:
                    p[1].ul128 = s->rgba01.ul128;
                    p[2].ul128 = s->v01.ul128;
                    p[3].ul128 = s->v02.ul128;
                    p[4].ul128 = s->v03.ul128;
                    p[5].ul128 = s->v04.ul128;
                    break;
                case 6:
                case 7:
                    p[1].ul128 = s->rgba01.ul128;
                    p[2].ul128 = s->v01.ul128;
                    p[3].ul128 = s->rgba02.ul128;
                    p[4].ul128 = s->v02.ul128;
                    p[5].ul128 = s->rgba03.ul128;
                    p[6].ul128 = s->v03.ul128;
                    p[7].ul128 = s->rgba04.ul128;
                    p[8].ul128 = s->v04.ul128;
                    break;
                }
                packetNum++;
                p += nreg + 1;
            } else {
                if (s->dvi[0] > 0x9000 || s->dvi[0] + s->svi[0] < 0x7000 || s->dvi[1] > 0x8E00 || s->dvi[1] + s->svi[1] < 0x7200) {
                    continue;
                }
                s->v01.ul128 = 0;
                s->v01.ul32[0] = s->dvi[0];
                s->v01.ul32[1] = s->dvi[1];
                s->v02.ul128 = s->v01.ul128;
                s->v02.ul32[0] += s->svi[0];
                s->v02.ul32[1] += s->svi[1];
                if (ctrl & 1) {
                    s->t01.ul128 = 0;
                    s->t01.ul32[0] = s->u * (s->cdi % s->wi) + s->wu;
                    s->t01.ul32[1] = s->inv - s->wv - s->v * (s->cdi / s->wi) - 1;
                    s->t02.ul128 = s->t01.ul128;
                    s->t02.ul32[0] += s->u;
                    s->t02.ul32[1] -= s->v - 1;
                    if (ctrl & 0x20) {
                        s->v03.ul32[0] = s->t01.ul32[0];
                        s->t01.ul32[0] = s->t02.ul32[0];
                        s->t02.ul32[0] = s->v03.ul32[0];
                        s->t01.ul32[0]--;
                        s->t02.ul32[0]--;
                    }
                    if (ctrl & 0x40) {
                        s->v03.ul32[1] = s->t01.ul32[1];
                        s->t01.ul32[1] = s->t02.ul32[1];
                        s->t02.ul32[1] = s->v03.ul32[1];
                    }
                    p[0].ul128 = s->tex.ul128;
                    p[1].ul128 = s->rgba01.ul128;
                    p[2].ul128 = s->t01.ul128;
                    p[3].ul128 = s->v01.ul128;
                    p[4].ul128 = s->t02.ul128;
                    p[5].ul128 = s->v02.ul128;
                } else {
                    p[0].ul128 = s->rgba01.ul128;
                    p[1].ul128 = s->v01.ul128;
                    p[2].ul128 = s->v02.ul128;
                }
                packetNum++;
                p += nreg;
            }
        }
    advance:
        if (ctrl & 2) {
            s->dv[0] += s->nxv[0];
            s->dv[1] += s->nxv[1];
            dx += s->nxv[0];
            dy += s->nxv[1];
        } else {
            s->dvi[0] += s->svi[0];
            dx += sx;
        }
    }
end:
    ccSys->spadAdrs = (unsigned int)s;
ret:
    return;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/sprite/MakePacketStr__8ccSpriteFPci.s")
#endif

void ccSprite::SetTag(ccSpriteTex* t)
{
    *(u_long128*)&t->nextTag = 0;
    ((unsigned int*)&t->nextTag)[2] = 0x11000000;
    ((unsigned int*)&t->nextTag)[3] = 0x50000008;
    *(u_long128*)&t->giftag = 0;
    t->giftag.NLOOP = 7;
    t->giftag.EOP = 1;
    t->giftag.NREG = 1;
    t->giftag.REGS0 = 0xE;
    t->testaddr = 0x47;
    *(unsigned long*)&t->test = 0x30000;
    t->zbufaddr = 0x4E;
    *(unsigned long*)&t->zbuf = ccSys->zbuf_1 | ((unsigned long)1 << 32);
    t->texflushaddr = 0x3F;
    *(unsigned long*)&t->texflush = 0;
    t->tex0addr = 6;
    t->tex0 = tex0;
    t->tex1addr = 0x14;
    t->tex1 = tex1;
    t->tex1.MXL = 0;
    t->clamp1addr = 8;
    *(unsigned long*)&t->clamp1 = 0;
    t->alpha1addr = 0x42;
    *(unsigned long*)&t->alpha1 = alphaBlendTbl[alphaBlendType];
}

void ccSprite::CopyTex(ccSprite* m)
{
    tex0 = m->tex0;
    tex1 = m->tex1;
}

// Sends a texture's pixels if they aren't resident. The names are ours.
static inline void LoadBlt(ccBltData* d, ccLayer* l, int num)
{
    if (~d->flag & 2) {
        d->MakePacketLoadDataSub(l, num, 0);
    }
}

static inline void LoadClut(ccBltData* d, ccLayer* l)
{
    if (~d->flag & 2) {
        d->MakePacketLoadDataSub(l, (_sceDmaTag*)0);
    }
}

void ccSprite::Trans()
{
    ccLayer* l;

    l = LayerOf(this);
    if (texChunk) {
        if (texChunk->bltData) {
            LoadBlt(texChunk->bltData, l, texChunk->mipmap + 1);
        }
        if (clutChunk && clutChunk->bltData) {
            LoadClut(clutChunk->bltData, l);
        }
    } else if (bltGrp) {
        bltGrp->AddLoadImageDL(l);
    }
}

// The clut chunk behind an index, if it holds one. The names are ours.
static inline ccClutChunk* CheckClut(ccClutChunk* c)
{
    if (c == 0 || c == (ccClutChunk*)4) {
        goto none;
    }
    return c;
none:
    return 0;
}

static inline ccClutChunk* ClutOf(ccChunkIndex* i)
{
    return CheckClut(*(ccClutChunk**)((char*)i + 0x2C));
}

static inline unsigned long Tex0Of(ccTexChunk* tc)
{
    if (ClutOf(tc->clutIndex)) {
        return *(unsigned long*)&ClutOf(tc->clutIndex)->tex0 | *(unsigned long*)&tc->tex0;
    }
    return *(unsigned long*)&tc->tex0;
}

#ifdef NON_MATCHING
// The game keeps the clut index in a2 and reads the chunk through it each time.
void ccSprite::SetTex(char* ccs, char* chunk, int tr)
{
    ccStream* ccsc;
    ccTexChunk* tc;
    ccClutChunk* cc;

    ccsc = ccStream::GetCCSAdrs(ccs);
    tc = (ccTexChunk*)ccsc->GetChunkAdrsF(chunk, 0);
    cc = 0;
    if (tc) {
        cc = ClutOf(tc->clutIndex);
        if (cc) {
            *(unsigned long*)&tex0 = *(unsigned long*)&cc->tex0 | Tex0Of(tc);
        } else {
            *(unsigned long*)&tex0 = Tex0Of(tc);
        }
        tex1 = tc->tex1;
    } else {
        *(unsigned long*)&tex0 = 0;
        *(unsigned long*)&tex1 = 0;
    }
    if (tr) {
        texChunk = tc;
        clutChunk = cc;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/system/sprite/SetTex__8ccSpriteFPcPci.s")
#endif

ccMask::ccMask(int m, int ms)
{
    SetPrim(m, 0);
    msp = 0;
    if (ms) {
        msp = new ccSprite;
        msp->SetPrim(ms, 1);
    }
}

ccMask::~ccMask()
{
    if (msp) {
        delete msp;
    }
}

// SendPacketS's own copy of PacketTop. Its result is discarded through
// (void), which keeps the branches (the ctrl test) but drops the address
// arithmetic, as in the game. The failed allocation jumps to the shared
// return 0. The name is ours.
static inline ccDma* PacketTopS(ccSprite* s, ccLayer* l)
{
    if (!s->packet) {
        s->packet = (ccDma*)l->packetCtrl.GetWork((s->packetSize << 4) + 0x90);
        if (!s->packet) {
            goto fail;
        }
    }
    return (s->ctrl & 8) ? (ccDma*)((char*)s->packet + (s->packetNum * (s->nreg + 1) << 4) + 0xA0)
                         : (ccDma*)((char*)s->packet + (s->packetNum * s->nreg << 4) + 0xB0);
fail:
    return 0;
}

// Through the inline's parameter, msp is loaded once even with common
// subexpressions off. The name is ours.
static inline void SendIf(ccSprite* p)
{
    if (p) {
        p->SendPacket();
    }
}

// Common subexpressions off: the game reloads packet after storing it and
// keeps no saved &packet.
#pragma opt_common_subs off
void ccMask::SendPacketS()
{
    SendIf(msp);
    if (!packetNum) {
        (void)PacketTopS(this, LayerOf(this));
    }
    SendPacket();
}
#pragma opt_common_subs reset

// Pointer-first setters: the game evaluates the values before the sprite
// pointer. The names are ours.
static inline void SetTexSize(ccSprite* s, int u, int v)
{
    s->su = u;
    s->sv = v;
}

static inline void SetScale(ccSprite* s, float w, float h)
{
    s->sx = w;
    s->sy = h;
}

static inline void SetPosOf(ccSprite* s, float x, float y)
{
    s->dx = x;
    s->dy = y;
}

static inline void SetCenterOf(ccSprite* s, float x, float y)
{
    s->cx = x;
    s->cy = y;
}

static inline unsigned long ColorOf(ccSprite* s)
{
    return (s->color[0][0] & 0xFF) | ((s->color[0][0] & 0xFF00000000) >> 24) | ((s->color[0][1] & 0xFF) << 16) |
           ((s->color[0][1] & 0xFF00000000) >> 8);
}

static inline void SetColorOf(ccSprite* s, unsigned long col)
{
    s->color[0][0] = (col & 0xFF) | ((col & 0xFF00) << 24);
    s->color[0][1] = (s->color[0][1] & 0xFFFFFFFF00000000) | ((col & 0xFF0000) >> 16);
}

static inline void CopyTexTo(ccSprite* d, ccSprite* m)
{
    d->tex0 = m->tex0;
    d->tex1 = m->tex1;
}

static inline void SetCtrl(ccSprite* s, int on, int bit)
{
    if (on) {
        s->ctrl |= bit;
    } else {
        s->ctrl &= ~bit;
    }
}

#ifdef NON_MATCHING
// v0 and v1 are swapped in the first few statements.
void ccMask::MakePacketS(int code, int t)
{
    CopyTexTo(msp, this);
    msp->layer = layer;
    msp->SetTexPos(wu >> 4, wv >> 4, wi);
    SetTexSize(msp, su, (int)sy);
    SetScale(msp, sx, sy);
    SetPosOf(msp, dx, dy);
    SetColorOf(msp, ColorOf(this));
    msp->SetAlpha((color[0][1] >> 32) & 0xFF);
    msp->transp = transp;
    msp->rot = rot;
    SetCenterOf(msp, cx, cy);
    SetCtrl(msp, ctrl & 0x10, 0x10);
    SetCtrl(msp, ctrl & 0x20, 0x20);
    SetCtrl(msp, ctrl & 0x40, 0x40);
    msp->MakePacket(code, t);
}
#else
INCLUDE_ASM("asm/nonmatchings/system/sprite/MakePacketS__6ccMaskFii.s")
#endif
