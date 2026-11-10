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
#ifdef NON_MATCHING
// Retail spills u instead of x and keeps different empty join blocks.
void ccKanji::Disp(char* str, int c, float, float)
{
    char strn[82];
    int ix;
    int ixn;
    unsigned int code;
    int u;
    int v;
    int x;
    float dxo;
    int cn;
    int cm;
    int cs;
    int f;
    int aflp;
    int afi;
    char ch;
    int alpha;
    unsigned long col0;
    unsigned long col1;

    if (c) {
        ix = 0;
        ixn = 0;
        while (str[ix]) {
            if (str[ix] == '#' && str[ix + 1] == '0') {
                char* name;

                name = PlName();
                while (*name) {
                    strn[ixn] = *name;
                    name++;
                    ixn++;
                }
                ix += 2;
            }
            else if (str[ix] == '#' && str[ix + 1] == '1') {
                char* name;

                name = PlRealName();
                while (*name) {
                    strn[ixn] = *name;
                    name++;
                    ixn++;
                }
                ix += 2;
            }
            else if (str[ix] == '#' || str[ix] == '%') {
                strn[ixn] = str[ix];
                strn[ixn + 1] = str[ix + 1];
                ix += 2;
                ixn += 2;
            }
            else if (str[ix] >= 0x20 && str[ix] < 0x80) {
                strn[ixn] = str[ix];
                ix++;
                ixn++;
            }
            else {
                code = ccGetExtendedCode(((unsigned char)str[ix] << 8) | (unsigned char)str[ix + 1]);
                if ((unsigned char)(code >> 8) == '%') {
                    strn[ixn] = code >> 8;
                    strn[ixn + 1] = code;
                    ix += 2;
                    ixn += 2;
                }
                else {
                    strn[ixn] = '_';
                    ix++;
                    ixn++;
                }
            }
        }
        strn[ixn] = 0;
        str = strn;
        Extract(str);
        if (c < 0 || clm < c) {
            c = clm;
        }
        if (kt == 0 || kt == 1) {
            u = 8;
            v = 16;
            x = 16;
        }
        else {
            u = 12;
            v = 20;
            x = 10;
        }
        cn = 0;
        cm = 0;
        cs = 0;
        f = 0;
        aflp = 0;
        afi = 0;
        col0 = color[0][0];
        col1 = color[0][1];
        ch = 0;
        for (;;) {
            if (*str == 0 || cn >= c) {
                f |= 2;
                if (cm) {
                    f |= 1;
                }
            }
            else if (*str == '#') {
                ch = str[1];
                if (cm) {
                    f |= 1;
                }
                str += 2;
            }
            else if (*str == '%') {
                if (str[1] >= '0' && str[1] <= '9') {
                    afi += u;
                    if (kt == 2) {
                        afi -= englishFontOfsL[str[1] - '0' + 0x5F];
                    }
                    else if (kt == 0) {
                        afi -= englishFontOfsS[str[1] - '0' + 0x5F];
                    }
                }
                else if (str[1] >= 'A' && str[1] <= 'Z') {
                    afi += u;
                    if (kt == 2) {
                        afi -= englishFontOfsL[str[1] - 'A' + 0x69];
                    }
                    else if (kt == 0) {
                        afi -= englishFontOfsS[str[1] - 'A' + 0x69];
                    }
                }
                else if (str[1] == '%') {
                    afi += u;
                    if (kt == 2) {
                        afi -= englishFontOfsL[str[1] - 0x20];
                    }
                    else if (kt == 0) {
                        afi -= englishFontOfsS[str[1] - 0x20];
                    }
                }
                else if (str[1] == '#') {
                    afi += u;
                    if (kt == 2) {
                        afi -= englishFontOfsL[str[1] - 0x20];
                    }
                    else if (kt == 0) {
                        afi -= englishFontOfsS[str[1] - 0x20];
                    }
                }
                else {
                    str += 2;
                    continue;
                }
                str += 2;
                cn++;
                cm++;
                if (cs + cm >= x) {
                    f |= 1;
                }
            }
            else if (*str >= 0x20 && *str < 0x80) {
                cn++;
                cm++;
                if (cs + cm >= x) {
                    f |= 1;
                }
                afi += u;
                if (kt == 2) {
                    afi -= englishFontOfsL[*str - 0x20];
                }
                else if (kt == 0) {
                    afi -= englishFontOfsS[*str - 0x20];
                }
                str++;
            }
            else {
                cn++;
                cm++;
                if (cs + cm >= x) {
                    f |= 1;
                }
                afi += u;
                if (kt == 2) {
                    afi -= englishFontOfsL['_' - 0x20];
                }
                else if (kt == 0) {
                    afi -= englishFontOfsS['_' - 0x20];
                }
                str++;
            }
            if (f & 1) {
                if (kt == 2) {
                    sx = afi;
                    sy = v;
                    su = afi - 1;
                    sv = v;
                }
                else if (kt == 0) {
                    sx = afi - 1;
                    sy = v;
                    su = afi;
                    sv = v;
                }
                else {
                    SetSize(afi, v);
                }
                wu = aflp * 16;
                wv = v * ((cn - 1) / x) * 16;
                wi = 1;
                aflp += afi;
                afi = 0;
                MakePacket(0, 1);
                if (kt == 0) {
                    dx += 1.0f;
                    dy = dy;
                }
                f &= ~1;
                cs += cm;
                if (cs >= x) {
                    cs = 0;
                    aflp = 0;
                }
                cm = 0;
            }
            if (f & 2) {
                break;
            }
            if (ch) {
                alpha = (color[0][1] >> 32) & 0xFF;
                switch (ch) {
                case 'W':
                    color[0][0] = col0;
                    color[0][1] = col1;
                    break;
                case 'R':
                    SetColor(18);
                    break;
                case 'G':
                    SetColor(20);
                    break;
                case 'B':
                    SetColor(17);
                    break;
                case 'Y':
                    SetColor(6);
                    break;
                }
                SetAlpha(alpha);
                ch = 0;
            }
        }
        color[0][0] = col0;
        color[0][1] = col1;
        SendPacket();
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/font", Disp__7ccKanjiFPciff);
#endif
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
ccKanji* ccInitKanji(int m, int t)
{
    int ln = (t == 0) ? 2 : 3;
    ccKanji* k;

    k = new ccKanji(ln, m);

    k->kt = t;
    return k;
}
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
char* dec2sjis(int num, char* sj, int clm, int ctrl)
{
    char n[16];
    char* ret = sj;

    if (clm > 0) {
        for (int i = 15; i >= 0; i--) {
            n[i] = 0;
            if (num) {
                n[i] = num % 10;
                num /= 10;
            }
        }
        clm = 16 - clm;
        for (int i = clm; i < 16; i++) {
            if (n[i] != 0 || ctrl == 2) {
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
    *sj = 0;
    return ret;
}

int sjis2dec(char* sj)
{
    int num;

    if (sj[0] < '0' || sj[0] > '9') {
        return -1;
    }
    if (sj[1] < '0' || sj[1] > '9') {
        return -1;
    }
    num = (sj[0] - '0') * 10;
    num += sj[1] - '0';
    return num;
}
