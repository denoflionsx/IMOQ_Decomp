#ifndef FADE_H
#define FADE_H

#include "eetypes.h"
#include "libdma.h"
#include "libgraph.h"

class ccLayer;

union ccDma {
    /* 0x00 */ u_long128 ul128;
    /* 0x00 */ unsigned long ul64[2];
    /* 0x00 */ unsigned int ul32[4];
    /* 0x00 */ _sceDmaTag dmaTag;
    /* 0x00 */ sceGifTag gifTag;
}; /* size 0x10 */
typedef char check_size_ccDma[sizeof(ccDma) == 0x10 ? 1 : -1];

class ccScFadeElement {
public:
    /* 0x00 */ signed short status;
    /* 0x02 */ signed short cnt;
    /* 0x04 */ signed short tcnt;
    /* 0x06 */ signed short tcnt1;
    /* 0x08 */ signed short tcnt2;
    /* 0x0C */ float dx;
    /* 0x10 */ float dy;
    /* 0x14 */ float sx;
    /* 0x18 */ float sy;
    /* 0x1C */ int col0;
    /* 0x20 */ int col1;
}; /* size 0x24 */
typedef char check_size_ccScFadeElement[sizeof(ccScFadeElement) == 0x24 ? 1 : -1];

class ccScFadeTexDL {
public:
    /* 0x00 */ _sceDmaTag nextTag;
    /* 0x10 */ sceGifTag giftag;
    /* 0x20 */ sceGsTest test;
    /* 0x28 */ long testaddr;
    /* 0x30 */ sceGsZbuf zbuf;
    /* 0x38 */ long zbufaddr;
    /* 0x40 */ sceGsAlpha alpha1;
    /* 0x48 */ long alpha1addr;
    /* 0x50 */ sceGsPabe pabe;
    /* 0x58 */ long pabeaddr;
    /* 0x60 */ sceGsFba fba1;
    /* 0x68 */ long fba1addr;
}; /* size 0x70 */
typedef char check_size_ccScFadeTexDL[sizeof(ccScFadeTexDL) == 0x70 ? 1 : -1];

class ccScFade {
public:
    /* 0x00 */ int flipFlag;
    /* 0x04 */ ccScFadeElement elm[4];
    /* 0x94 */ ccLayer* layer;

    ccScFade();
    ~ccScFade();
    void Init();
    void SendPacket();
#ifdef CCSCFADE_DEFAULT_HEIGHT
    int EntryFlash(int t, int c0, float dx, float dy, float sx, float sy = 384.0f);
#elif defined(CCSCFADE_FLASH_DEFAULTS)
    // Full-screen defaults; world's thunder flash relies on them for its argument order.
    int EntryFlash(int t, int c0, float dx = 0.0f, float dy = 0.0f, float sx = 512.0f, float sy = 384.0f);
#else
    int EntryFlash(int t, int c0, float dx, float dy, float sx, float sy);
#endif
#ifdef CCSCFADE_FLASH2_DEFAULTS
    // Full-screen defaults; boss03 relies on them for its argument order.
    int EntryFlash2(int t0, int t1, int c0, float dx = 0.0f, float dy = 0.0f, float sx = 512.0f, float sy = 384.0f);
#else
    int EntryFlash2(int t0, int t1, int c0, float dx, float dy, float sx, float sy);
#endif
    int EntryFlash3(int t0, int t1, int t2, int c0, float dx = 0.0f, float dy = 0.0f, float sx = 512.0f, float sy = 384.0f);
#ifdef CCSCFADE_FADE_DEFAULTS
    // Full-screen menu defaults.
    int EntryFade(int t, int c0, int c1, float dx = 0.0f, float dy = 0.0f, float sx = 512.0f, float sy = 448.0f);
#else
    int EntryFade(int t, int c0, int c1, float dx, float dy, float sx, float sy);
#endif
    void ContinueFade(int en, int t, int c1);
    int CheckFade(int pn);
    void DeleteFade(int pn);
    void SetTag(ccScFadeTexDL* t);
}; /* size 0x98 */
typedef char check_size_ccScFade[sizeof(ccScFade) == 0x98 ? 1 : -1];

extern ccScFade* scFadeSys;
extern ccScFade* scFadeDef;

#endif
