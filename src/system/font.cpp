#include "include_asm.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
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

// "#0" and "#1" in a message expand to these. The names are ours.
inline char* PlName()
{
    return saveData->plName;
}

inline char* PlRealName()
{
    return saveData->plRealName;
}
void vLineSysInit(int n);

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

void fontInit()
{
    fontTex = 0;
    fontSys = new ccFont;
    fontSys->SetPrim(0x200, 0);
    fontDef = new ccFont;
    fontDef->SetPrim(0x400, 0);
    fontSys->SetType(0);
    fontDef->SetType(0);
    font = fontDef;
    fontLayer = new ccLayer(0xF0, 0);
    scFadeSys = new ccScFade;
    scFadeDef = new ccScFade;
    vLineSysInit(64);
}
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
void ccFont::SetType(int t)
{
    switch (t) {
    case 1:
        SetSize(12, 16);
        wu = 0;
        wv = 0;
        wi = 16;
        break;
    case 0:
        SetSize(8, 12);
        wu = 0x800;
        wv = 0xA80;
        wi = 16;
        break;
    case 2:
        SetSize(10, 12);
        wu = 0x800;
        wv = 0x600;
        wi = 12;
        break;
    case 3:
        SetSize(14, 16);
        wu = 0xC00;
        wv = 0;
        wi = 4;
        break;
    }
}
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
static void dec2str(int clm, unsigned long num, char* str, int f)
{
    int i;

    str[clm] = 0;
    for (i = clm - 1; i >= 0; i--) {
        str[i] = (char)(num % 10) + '0';
        num /= 10;
    }
    if (num == 0 && f == 0) {
        for (i = 0; i < clm - 1; i++) {
            if (str[i] != '0') {
                break;
            }
            str[i] = ' ';
        }
    }
}
static void sdec2str(int clm, long num, char* str, int f)
{
    int i;
    char s;

    if (num < 0 || f < 0) {
        s = '-';
        num = -num;
    }
    else {
        s = ' ';
    }
    str[0] = '0';
    str[clm + 1] = 0;
    for (i = clm; i > 0; i--) {
        str[i] = (char)(num % 10) + '0';
        num /= 10;
    }
    if (num == 0) {
        for (i = 0; i < clm; i++) {
            if (str[i] != '0') {
                break;
            }
            str[i] = ' ';
        }
        str[i - 1] = s;
    }
    else {
        str[0] = s;
    }
}
void ccKanji::Init(int l, int m)
{
    int stw;
    int sth;

    SetPrim(m, 0);
    kt = 0;
    CopyTex(fontTex);
    if (l > 3) {
        l = 3;
    }
    tex0.TW = 7;
    tex0.TH = l + 4;
    tex0.TBW = tex0.TBW >> 1;
    stw = 1 << tex0.TW;
    sth = 1 << tex0.TH;
    bltGrp = new ccBltGrp;
    biT = new ccBltData(0, tex0.PSM, stw, sth);
    bltGrp->AddBltInfo(biT);
    bltGrp->SetBuffAdrs(tex0.TBP0);
    texAdrsIndex = 0;
    texAdrs[0] = (u_long128*)ccMalloc(biT->dataSize * 16);
    texAdrs[1] = (u_long128*)ccMalloc(biT->dataSize * 16);
    biT->SetDataAdrs(texAdrs[texAdrsIndex]);
    ctrl |= 0x10;
}
ccKanji::~ccKanji()
{
    ccFree(texAdrs[1]);
    ccFree(texAdrs[0]);
    delete bltGrp;
}
static unsigned short ccGetExtendedCode(unsigned short code)
{
    switch (code) {
    case 0x83A2:
        code = 0x2530;
        break;
    case 0x83A9:
        code = 0x2531;
        break;
    case 0x83B0:
        code = 0x2532;
        break;
    case 0x83B6:
        code = 0x2533;
        break;
    case 0x83A6:
        code = 0x2534;
        break;
    case 0x819B:
        code = 0x2535;
        break;
    case 0x81A2:
        code = 0x2536;
        break;
    case 0x81A0:
        code = 0x2537;
        break;
    case 0x817E:
        code = 0x2538;
        break;
    case 0x8165:
        code = 0x2544;
        break;
    }
    return code;
}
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
void ccKanjiStrcat(char* s0, char* s1, int m)
{
    char* s2;
    int i;
    char str[51];
    unsigned int code;

    s2 = str;
    i = 0;
    for (;;) {
        if (i >= m) {
            break;
        }
        if (s1 == 0) {
            *s2++ = ' ';
            i++;
        }
        else if (s1[0] == '#' && s1[1] == '0') {
            char* name = PlName();

            while (i < m && *name) {
                *s2++ = *name++;
                i++;
            }
            s1 += 2;
        }
        else if (s1[0] == '#' && s1[1] == '1') {
            char* name = PlRealName();

            while (i < m && *name) {
                *s2++ = *name++;
                i++;
            }
            s1 += 2;
        }
        else if (s1[0] == 0) {
            *s2++ = ' ';
            i++;
        }
        else if (s1[0] == '#') {
            s2[0] = s1[0];
            s2[1] = s1[1];
            s2 += 2;
            s1 += 2;
        }
        else if (s1[0] == '%') {
            s2[0] = s1[0];
            s2[1] = s1[1];
            s2 += 2;
            s1 += 2;
            i++;
        }
        else if (s1[0] >= 0x20 && s1[0] < 0x80) {
            *s2 = *s1;
            s2++;
            s1++;
            i++;
        }
        else {
            code = ccGetExtendedCode(((unsigned char)s1[0] << 8) | (unsigned char)s1[1]);
            if ((unsigned char)(code >> 8) == 0x25) {
                s2[0] = code >> 8;
                s2[1] = code;
                s2 += 2;
                s1 += 2;
                i++;
            }
            else {
                *s2++ = '_';
                s1++;
                i++;
            }
        }
    }
    *s2 = 0;
    strcat(s0, str);
}
int ccKanjiStrlen(char* m)
{
    int i;
    unsigned int code;

    i = 0;
    for (;;) {
        if (*m == 0) {
            break;
        }
        else if (*m == '#') {
            if (m[1] == '0') {
                i += ccKanjiStrlen(PlName());
            }
            else if (m[1] == '1') {
                i += ccKanjiStrlen(PlRealName());
            }
            m += 2;
        }
        else if (*m == '%') {
            if (m[1] == '%') {
                m += 2;
                i++;
            }
            else if (m[1] == '#') {
                m += 2;
                i++;
            }
            else {
                m += 2;
            }
        }
        else if ((unsigned char)*m >= 0x20 && (unsigned char)*m < 0x80) {
            m++;
            i++;
        }
        else {
            code = ccGetExtendedCode(((unsigned char)m[0] << 8) | (unsigned char)m[1]);
            if ((unsigned char)(code >> 8) == 0x25) {
                m += 2;
                i++;
            }
            else {
                m++;
                i++;
            }
        }
    }
    return i;
}
int ccKanjiStrWidth(char* m, int kt)
{
    int i;
    unsigned int code;

    i = 0;
    for (;;) {
        if (*m == 0) {
            break;
        }
        else if (*m == '#') {
            if (m[1] == '0') {
                i += ccKanjiStrWidth(PlName(), kt);
            }
            else if (m[1] == '1') {
                i += ccKanjiStrWidth(PlRealName(), kt);
            }
            m += 2;
        }
        else if (*m == '%') {
            if (kt == 1) {
                i += 8;
            }
            else if (kt == 0) {
                if (m[1] >= '0' && m[1] <= '9') {
                    i += 8 - englishFontOfsS[m[1] + 0x2F];
                }
                else if (m[1] >= 'A' && m[1] <= 'Z') {
                    i += 8 - englishFontOfsS[m[1] + 0x28];
                }
                else if (m[1] == '%') {
                    i += 8 - englishFontOfsS[m[1] - 0x20];
                }
                else if (m[1] == '#') {
                    i += 8 - englishFontOfsS[m[1] - 0x20];
                }
            }
            else if (kt == 3) {
                i += 12;
            }
            else {
                if (m[1] >= '0' && m[1] <= '9') {
                    i += 12 - englishFontOfsL[m[1] + 0x2F];
                }
                else if (m[1] >= 'A' && m[1] <= 'Z') {
                    i += 12 - englishFontOfsL[m[1] + 0x28];
                }
                else if (m[1] == '%') {
                    i += 12 - englishFontOfsL[m[1] - 0x20];
                }
                else if (m[1] == '#') {
                    i += 12 - englishFontOfsL[m[1] - 0x20];
                }
            }
            m += 2;
        }
        else if ((unsigned char)*m >= 0x20 && (unsigned char)*m < 0x80) {
            if (kt == 1) {
                i += 8;
            }
            else if (kt == 0) {
                i += 8 - englishFontOfsS[*m - 0x20];
            }
            else if (kt == 3) {
                i += 12;
            }
            else {
                i += 12 - englishFontOfsL[*m - 0x20];
            }
            m++;
        }
        else {
            code = ccGetExtendedCode(((unsigned char)m[0] << 8) | (unsigned char)m[1]);
            if ((unsigned char)(code >> 8) == 0x25) {
                if (kt == 1) {
                    i += 8;
                }
                else if (kt == 0) {
                    if ((code & 0xFF) >= '0' && (code & 0xFF) <= '9') {
                        i += 8 - englishFontOfsS[(code & 0xFF) + 0x2F];
                    }
                    else if (m[1] >= 'A' && m[1] <= 'Z') {
                        i += 8 - englishFontOfsS[(unsigned char)code + 0x28];
                    }
                }
                else if (kt == 3) {
                    i += 12;
                }
                else {
                    if ((code & 0xFF) >= '0' && (code & 0xFF) <= '9') {
                        i += 12 - englishFontOfsL[(code & 0xFF) + 0x2F];
                    }
                    else if (m[1] >= 'A' && m[1] <= 'Z') {
                        i += 12 - englishFontOfsL[(unsigned char)code + 0x28];
                    }
                }
                m += 2;
            }
            else {
                if (kt == 1) {
                    i += 8;
                }
                else if (kt == 0) {
                    i += 8 - englishFontOfsS['_' - 0x20];
                }
                else if (kt == 3) {
                    i += 12;
                }
                else {
                    i += 12 - englishFontOfsL['_' - 0x20];
                }
                m++;
            }
        }
    }
    return i;
}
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
#ifdef NON_MATCHING
// The second loop index takes num's register instead of clm's.
char* dec2sjis(int num, char* sj, int clm, int ctrl)
{
    char* ret = sj;
    char n[16];

    if (clm > 0) {
        {
            int i;

            for (i = 15; i >= 0; i--) {
                n[i] = 0;
                if (num) {
                    n[i] = num % 10;
                    num /= 10;
                }
            }
        }
        {
            int i = 16 - clm;

            for (; i < 16; i++) {
                            if (n[i] || ctrl == 2) {
                    *sj++ = n[i] + '0';
                    ctrl = 2;
                }
                else if ((ctrl == 0 && i == 15) || (n[i] == 0 && i == 15)) {
                    *sj++ = '0';
                }
                else if (ctrl == 1) {
                    *sj++ = ' ';
                }
            }
        }
    }
    *sj = 0;
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/font", dec2sjis__FiPcii);
#endif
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
