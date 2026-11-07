#include "include_asm.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/sysblt.h"
#include "system/sysmem.h"

ccLayer* fontLayer;
ccFont* font;
ccFont* fontDef;
ccFont* fontSys;
ccSprite* fontTex;
ccScFade* scFadeSys;
ccScFade* scFadeDef;
static char fontTempStr[128];

unsigned long ccSpriteColorTable[24] = {
    0x80484848, 0x80801814, 0x80141880, 0x80800880,
    0x80108010, 0x80808000, 0x80008080, 0x80808080,
    0x80202020, 0x80600808, 0x80080860, 0x80600060,
    0x80086008, 0x80606000, 0x80006060, 0x80000000,
    0x80606060, 0x80805030, 0x80383880, 0x80804080,
    0x80488048, 0x80808048, 0x80488080, 0x80105080,
};

static short englishFontOfsL[128] = {
    3, 6, 2, 1, 1, 1, 0, 5, 4, 4, 0, 0, 5, 0, 5, 0,
    0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 6, 6, 1, 0, 1, 0,
    0, 0, 0, 0, 0, 1, 1, 0, 0, 7, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 5, 0, 4, 4, 0,
    0, 1, 0, 1, 1, 0, 2, 1, 1, 7, 1, 1, 6, 1, 1, 0,
    0, 1, 2, 1, 2, 1, 0, 0, 1, 2, 3, 5, 7, 5, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static short englishFontOfsS[128] = {
    1, 3, 3, 0, 1, 0, 0, 3, 3, 3, 0, 1, 3, 0, 3, 1,
    0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 1, 0, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 3, 0, 3, 1, 0,
    0, 0, 0, 0, 0, 0, 1, 0, 0, 5, 0, 0, 4, 0, 0, 0,
    0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 2, 1, 5, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void vLineSend();

inline void SetLayerOf(ccSprite* s, ccLayer* l)
{
    s->layer = l;
}

inline void SetLayerOf(ccScFade* f, ccLayer* l)
{
    f->layer = l;
}

inline void FlipDown(int* f)
{
    if (--*f < 0) {
        *f = 0;
    }
}

inline void FlipUp(int* f)
{
    if (++*f > 126) {
        *f = 126;
    }
}
static void bits2str(int bit, int clm, unsigned long num, char* str);
static void dec2str(int clm, unsigned long num, char* str, int f);
static void sdec2str(int clm, long num, char* str, int f);

static const short maskTbl[5] = { 0, 1, 3, 7, 15 };
static const char hexTbl[17] = "0123456789ABCDEF";

INCLUDE_ASM("asm/main/nonmatchings/system/font", fontInit__Fv);
void fontSetup()
{
    fontTex = new ccSprite;
    fontTex->SetPrim(0, 0);
    fontTex->SetTex("xasc00", "TEX_xasc00", 1);
    fontSys->CopyTex(fontTex);
    fontDef->CopyTex(fontTex);
}
void fontSend(ccLayer* sl)
{
    if (fontTex) {
        fontSys->layer = sl;
        fontSys->SendPacket();
        SetLayerOf(fontDef, fontLayer);
        fontDef->SendPacket();
        scFadeSys->layer = sl;
        scFadeSys->SendPacket();
        SetLayerOf(scFadeDef, fontLayer);
        scFadeDef->SendPacket();
        vLineSend();
    }
}
void fontOnFlip()
{
    FlipDown(&fontDef->flipFlag);
    FlipDown(&scFadeDef->flipFlag);
}
void fontOffFlip()
{
    FlipUp(&fontDef->flipFlag);
    FlipUp(&scFadeDef->flipFlag);
}
INCLUDE_ASM("asm/main/nonmatchings/system/font", SetType__6ccFontFi);
void ccFont::MakeNum(int t, int clm, unsigned long num)
{
    if (clm > 127) {
        clm = 127;
    }
    if (t) {
        bits2str(t, clm, num, fontTempStr);
    }
    else {
        dec2str(clm, num, fontTempStr, 0);
    }
    MakePacketStr(fontTempStr, 0);
}
void ccFont::MakeSignedNum(int clm, long num)
{
    if (clm > 126) {
        clm = 126;
    }
    sdec2str(clm, num, fontTempStr, 0);
    MakePacketStr(fontTempStr, 0);
}
static void bits2str(int bit, int clm, unsigned long num, char* str)
{
    unsigned long mask;
    int i;

    mask = maskTbl[bit];
    str[clm] = 0;
    for (i = clm - 1; i >= 0; i--) {
        str[i] = hexTbl[num & mask];
        num >>= bit;
    }
}
INCLUDE_ASM("asm/main/nonmatchings/system/font", dec2str__FiUlPci);
INCLUDE_ASM("asm/main/nonmatchings/system/font", sdec2str__FilPci);
INCLUDE_ASM("asm/main/nonmatchings/system/font", Init__7ccKanjiFii);
ccKanji::~ccKanji()
{
    ccFree(texAdrs[1]);
    ccFree(texAdrs[0]);
    delete bltGrp;
}
INCLUDE_ASM("asm/main/nonmatchings/system/font", ccGetExtendedCode__FUs);
INCLUDE_ASM("asm/main/nonmatchings/system/font", Extract__7ccKanjiFPc);
INCLUDE_ASM("asm/main/nonmatchings/system/font", Disp__7ccKanjiFPciff);
void ccKanji::SetClm(int c, int u, int v, int wi)
{
    int w;
    int h;

    if (c < 0) {
        c = clm;
    }
    if (kt == 0 || kt == 1) {
        w = 8;
        h = 16;
    }
    else {
        w = 12;
        h = 20;
    }
    SetSize(c * w, h);
    wu = u * w * 16;
    wv = v * h * 16;
    this->wi = wi;
}
#ifdef NON_MATCHING
// Retail selects the kanji layer with movn instead of movz.
ccKanji* ccInitKanji(int m, int t)
{
    int l = (t) ? 3 : 2;
    ccKanji* k;

    k = new ccKanji(l, m);

    k->kt = t;
    return k;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/font", ccInitKanji__Fii);
#endif
INCLUDE_ASM("asm/main/nonmatchings/system/font", ccKanjiStrcat__FPcPci);
INCLUDE_ASM("asm/main/nonmatchings/system/font", ccKanjiStrlen__FPc);
INCLUDE_ASM("asm/main/nonmatchings/system/font", ccKanjiStrWidth__FPci);
char* ccKanjiStrSeparate(char* m, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        for (;;) {
            if (*m == 0) {
                m++;
                break;
            }
            if (*m >= 0x20 && *m < 0x80) {
                m++;
            }
            else {
                m += 2;
            }
        }
    }
    return m;
}
INCLUDE_ASM("asm/main/nonmatchings/system/font", dec2sjis__FiPcii);
#ifdef NON_MATCHING
// The first digit is loaded into a different register.
int sjis2dec(char* sj)
{
    if (sj[0] < '0' || sj[0] > '9') {
        return -1;
    }
    if (sj[1] < '0' || sj[1] > '9') {
        return -1;
    }
    return (sj[0] - '0') * 10 + (sj[1] - '0');
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/font", sjis2dec__FPc);
#endif
