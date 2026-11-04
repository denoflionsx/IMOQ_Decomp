// D:\usr\RpgUS\prog\system\fade.cpp
// Screen fades and flashes: up to four colored rectangles whose color moves
// from one value to another over a number of frames.

#include "eetypes.h"
#include "include_asm.h"
#include "libvu0.h"
#include "system/fade.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"

extern ccLayer* fontLayer;

// Not in the debug info.
static const unsigned long ccFadeGIFtag[2] = { 0x80A2400000000001, 0x51515151 };

// Puts a packet in front of a layer's list. Inline: the game has no copy of it
// (AddPacketBack is the out-of-line one). The name is ours.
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

ccScFade::ccScFade()
{
    int i;

    flipFlag = 0;
    for (i = 0; i < 4; i++) {
        elm[i].status = 0;
    }
    layer = 0;
}

ccScFade::~ccScFade()
{
}

void ccScFade::Init()
{
    int i;

    for (i = 0; i < 4; i++) {
        elm[i].status = 0;
    }
}

#ifdef NON_MATCHING
// Matches except for the s registers of s, pp and the second loop's i and e
// (game: i s2, e s3, s s4, pp s5). Declaring that loop's e before i gets
// closer but gives the wrong debug info order.
void ccScFade::SendPacket()
{
    struct S {
        ccDma rgba;
        ccDma v01;
        ccDma v02;
        ccDma v03;
        ccDma v04;
        float dv[4];
        float sv[4];
        int dvi[4];
        int svi[4];
        long r;
        long g;
        long b;
        long a;
        long t0;
        long t1;
    };
    S* s;
    ccLayer* l;
    ccDma* p;
    ccDma* pp;
    int pn;

    if (flipFlag == 0) {
        s = (S*)ccSpadAlloc(sizeof(S));
        l = layer;
        if (!l) {
            l = fontLayer;
        }
        p = 0;
        pp = 0;
        pn = 0;
        for (int i = 0; i < 4; i++) {
            ccScFadeElement* e = &elm[i];

            if (e->status & 1) {
                pn++;
            }
        }
        if (pn) {
            pp = (ccDma*)l->packetCtrl.GetWork((pn * 9 + 1) * 16 + 0x70);
            if (pp) {
                p = pp + 8;
            }
            for (int i = 0; i < 4; i++) {
                ccScFadeElement* e = &elm[i];

                if (e->status & 1) {
                    if (p) {
                        s->t0 = e->col0 & 0xFF;
                        s->t1 = e->col1 & 0xFF;
                        s->r = (s->t1 - s->t0) * e->cnt / e->tcnt;
                        s->r = (s->r + s->t0) & 0xFF;
                        s->t0 = (e->col0 >> 8) & 0xFF;
                        s->t1 = (e->col1 >> 8) & 0xFF;
                        s->g = (s->t1 - s->t0) * e->cnt / e->tcnt;
                        s->g = (s->g + s->t0) & 0xFF;
                        s->t0 = (e->col0 >> 16) & 0xFF;
                        s->t1 = (e->col1 >> 16) & 0xFF;
                        s->b = (s->t1 - s->t0) * e->cnt / e->tcnt;
                        s->b = (s->b + s->t0) & 0xFF;
                        s->t0 = (e->col0 >> 24) & 0xFF;
                        s->t1 = (e->col1 >> 24) & 0xFF;
                        s->a = (s->t1 - s->t0) * e->cnt / e->tcnt;
                        s->a = (s->a + s->t0) & 0xFF;
                        s->rgba.ul128 = 0;
                        s->rgba.ul64[0] = (s->g << 32) | s->r;
                        s->rgba.ul64[1] = (s->a << 32) | s->b;
                        s->dv[0] = e->dx;
                        s->dv[1] = e->dy;
                        s->dv[2] = 0.0f;
                        s->dv[3] = 1.0f;
                        l->view->ApplyLayerScreenMatrix(s->dvi, s->dv);
                        s->sv[0] = e->sx * l->view->layer_screen[0][0];
                        s->sv[1] = e->sy * l->view->layer_screen[1][1];
                        s->sv[2] = 0.0f;
                        s->sv[3] = 1.0f;
                        sceVu0FTOI0Vector(s->svi, s->sv);
                        s->v01.ul128 = 0;
                        s->v01.ul32[0] = s->dvi[0];
                        s->v01.ul32[1] = s->dvi[1];
                        s->v02 = s->v01;
                        s->v02.ul32[1] += s->svi[1];
                        s->v03 = s->v01;
                        s->v03.ul32[0] += s->svi[0];
                        s->v04 = s->v01;
                        s->v04.ul32[0] += s->svi[0];
                        s->v04.ul32[1] += s->svi[1];
                        p[0].ul64[0] = ccFadeGIFtag[0];
                        p[0].ul64[1] = ccFadeGIFtag[1];
                        p[1] = s->rgba;
                        p[2] = s->v01;
                        p[3] = s->rgba;
                        p[4] = s->v02;
                        p[5] = s->rgba;
                        p[6] = s->v03;
                        p[7] = s->rgba;
                        p[8] = s->v04;
                        p += 9;
                    }
                    e->cnt++;
                    if (e->cnt > e->tcnt) {
                        if (e->status & 2) {
                            e->status = 0;
                        } else if (e->status & 4) {
                            e->status &= ~4;
                            e->status |= 2;
                            e->cnt = 0;
                            e->tcnt = e->tcnt1;
                            e->col0 = e->col1;
                            e->col1 &= 0xFFFFFF;
                        } else if (e->status & 8) {
                            e->status &= ~8;
                            e->status |= 4;
                            e->cnt = 0;
                            e->tcnt = e->tcnt2;
                            e->col0 = e->col1;
                        } else {
                            e->cnt = e->tcnt;
                        }
                    }
                }
            }
        }
        ccSys->spadAdrs = (unsigned int)s;
        if (pp) {
            p = pp + 7;
            p->ul128 = 0;
            p->ul32[2] = 0x11000000;
            p->ul32[3] = (pn * 9) | 0x50000000;
            p[(pn - 1) * 9 + 1].ul64[0] |= 0x8000;
            p->ul64[0] = (((pn * 9 + 1) * sizeof(ccDma) + 15) >> 4) - 1 + 0x20000000;
            AddPacketFront(&l->packetCtrl, &p->dmaTag, &p->dmaTag);
            SetTag((ccScFadeTexDL*)pp);
            pp->ul64[0] = 0x20000006;
            AddPacketFront(&l->packetCtrl, &pp->dmaTag, &pp->dmaTag);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/system/fade/SendPacket__8ccScFadeFv.s")
#endif

int ccScFade::EntryFlash(int t, int c0, float dx, float dy, float sx, float sy)
{
    ccScFadeElement* e;
    int pn;
    int i;

    pn = -1;
    for (i = 0; i < 4; i++) {
        e = &elm[i];
        if (e->status == 0) {
            e->status = 3;
            e->tcnt = t;
            e->cnt = 0;
            e->col0 = c0;
            e->col1 = c0 & 0xFFFFFF;
            e->dx = dx;
            e->dy = dy;
            e->sx = sx;
            e->sy = sy;
            pn = i;
            break;
        }
    }
    return pn;
}

int ccScFade::EntryFlash2(int t0, int t1, int c0, float dx, float dy, float sx, float sy)
{
    ccScFadeElement* e;
    int pn;
    int i;

    pn = -1;
    for (i = 0; i < 4; i++) {
        e = &elm[i];
        if (e->status == 0) {
            e->status = 5;
            e->tcnt = t0;
            e->tcnt1 = t1;
            e->cnt = 0;
            e->col0 = c0 & 0xFFFFFF;
            e->col1 = c0;
            e->dx = dx;
            e->dy = dy;
            e->sx = sx;
            e->sy = sy;
            pn = i;
            break;
        }
    }
    return pn;
}

int ccScFade::EntryFlash3(int t0, int t1, int t2, int c0, float dx, float dy, float sx, float sy)
{
    ccScFadeElement* e;
    int pn;
    int i;

    pn = -1;
    for (i = 0; i < 4; i++) {
        e = &elm[i];
        if (e->status == 0) {
            e->status = 9;
            e->tcnt = t0;
            e->tcnt1 = t1;
            e->tcnt2 = t2;
            e->cnt = 0;
            e->col0 = c0 & 0xFFFFFF;
            e->col1 = c0;
            e->dx = dx;
            e->dy = dy;
            e->sx = sx;
            e->sy = sy;
            pn = i;
            break;
        }
    }
    return pn;
}

int ccScFade::EntryFade(int t, int c0, int c1, float dx, float dy, float sx, float sy)
{
    ccScFadeElement* e;
    int pn;
    int i;

    pn = -1;
    for (i = 0; i < 4; i++) {
        e = &elm[i];
        if (e->status == 0) {
            e->status = 1;
            e->tcnt = t;
            e->cnt = 0;
            e->col0 = c0;
            e->col1 = c1;
            e->dx = dx;
            e->dy = dy;
            e->sx = sx;
            e->sy = sy;
            pn = i;
            break;
        }
    }
    return pn;
}

void ccScFade::ContinueFade(int en, int t, int c1)
{
    ccScFadeElement* e;

    e = &elm[en];
    e->status = 1;
    e->tcnt = t;
    e->cnt = 0;
    e->col0 = e->col1;
    e->col1 = c1;
}

#ifdef NON_MATCHING
// The game converts the compare through a branch (bnez; 0 or 1; andi 0xFF);
// ours keeps the slt result.
int ccScFade::CheckFade(int pn)
{
    ccScFadeElement* e;

    e = &elm[pn];
    return e->cnt < e->tcnt;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/fade/CheckFade__8ccScFadeFi.s")
#endif

void ccScFade::DeleteFade(int pn)
{
    elm[pn].status = 0;
}

void ccScFade::SetTag(ccScFadeTexDL* t)
{
    *(u_long128*)&t->nextTag = 0;
    t->nextTag.p[0] = 0x11000000;
    t->nextTag.p[1] = 0x50000006;
    *(u_long128*)&t->giftag = 0;
    t->giftag.NLOOP = 5;
    t->giftag.EOP = 1;
    t->giftag.NREG = 1;
    t->giftag.REGS0 = 0xE;
    t->testaddr = 0x47;
    *(unsigned long*)&t->test = 0x30000;
    t->zbufaddr = 0x4E;
    *(unsigned long*)&t->zbuf = ccSys->zbuf_1 | ((unsigned long)1 << 32);
    t->alpha1addr = 0x42;
    *(unsigned long*)&t->alpha1 = 0x44;
    t->pabeaddr = 0x49;
    *(unsigned long*)&t->pabe = 0;
    t->fba1addr = 0x4A;
    *(unsigned long*)&t->fba1 = 0;
}
