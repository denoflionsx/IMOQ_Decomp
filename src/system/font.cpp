#line 2 "D:\\usr\\RpgUS\\prog\\system\\font.cpp"
#include "string.h"
#include "source/ccSaveData.h"
#ifdef VERSION_PAL
#include "source/message.h"
#endif
#include "system/fade.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/sysblt.h"
#include "system/sysmem.h"
#include "system/system.h"
#include "system/oakdebug.h"

ccLayer* fontLayer;
ccFont* font;
ccFont* fontDef;
ccFont* fontSys;
ccSprite* fontTex;
#ifdef VERSION_PAL
// Button icons in a message: while the flag is set, the glyphs "%5" to "%8" and "%F" to "%I" also report their place
slong buttonIconFlag;
void* edFontData;
void* edFontAlphaData;
#endif
static char fontTempStr[128];

#ifdef VERSION_PAL
slong buttonIconKt; // extra width of type 3 text
static int buttonIconType = -1;
static int buttonIconX = 60;
static int buttonIconY = 380;
#endif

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

static void bits2str(int bit, int clm, ulong num, char* str);
static void dec2str(int clm, ulong num, char* str, int f);
static void sdec2str(int clm, slong num, char* str, int f);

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
        fontDef->SetDrawLayer(fontLayer);
        fontDef->SendPacket();

        scFadeSys->layer = sl;
        scFadeSys->SendPacket();
        scFadeDef->SetDrawLayer(fontLayer);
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
        SetTexPos(0, 0, 16);
        break;
    case 0:
        SetSize(8, 12);
        SetTexPos(128, 168, 16);
        break;
    case 2:
        SetSize(10, 12);
        SetTexPos(128, 96, 12);
        break;
    case 3:
        SetSize(14, 16);
        SetTexPos(192, 0, 4);
        break;
    }
}

void ccFont::MakeNum(int t, int clm, ulong num)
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

void ccFont::MakeSignedNum(int clm, slong num)
{
    if (clm > 126) {
        clm = 126;
    }
    sdec2str(clm, num, fontTempStr, 0);
    MakePacketStr(fontTempStr, 0);
}

static void bits2str(int bit, int clm, ulong num, char* str)
{
    ulong mask;
    int i;

    mask = maskTbl[bit];

    str[clm] = 0;

    for (i = clm - 1; i >= 0; i--) {
        str[i] = hexTbl[num & mask];
        num >>= bit;
    }
}

static void dec2str(int clm, ulong num, char* str, int f)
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

static void sdec2str(int clm, slong num, char* str, int f)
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
    int scw;
    int sch;
    SetPrim(m, 0);
    kt = 0;

    CopyTex(fontTex);

    if (l > 3) {
        l = 3;
    }
    tex0.TW = 7;
    tex0.TH = l + 4;
#ifdef VERSION_JP
    tex0.TBW /= 2;
#else
    tex0.TBW = tex0.TBW >> 1;
#endif
    stw = 1 << tex0.TW;
    sth = 1 << tex0.TH;

    bltGrp = new ccBltGrp;
    biT = new ccBltData(0, tex0.PSM, stw, sth);

    bltGrp->AddBltInfo(biT);

    bltGrp->SetBuffAdrs(tex0.TBP0);

#ifdef VERSION_JP
    texAdrs = (u_long128*)ccMalloc(biT->dataSize * 16);
    biT->SetDataAdrs(texAdrs);
#else
    texAdrsIndex = 0;
    texAdrs[0] = (u_long128*)ccMalloc(biT->dataSize * 16);
    texAdrs[1] = (u_long128*)ccMalloc(biT->dataSize * 16);
    biT->SetDataAdrs(texAdrs[texAdrsIndex]);
#endif

    ctrl |= 0x10;
}

ccKanji::~ccKanji()
{
#ifdef VERSION_JP
    ccFree(texAdrs);
#else
    ccFree(texAdrs[1]);
    ccFree(texAdrs[0]);
#endif
    delete bltGrp;
}

#ifdef VERSION_JP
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
    case 0xE4A9:
        code = 0x2551;
        break;
    case 0xE748:
        code = 0x2552;
        break;
    case 0xE5E1:
        code = 0x2553;
        break;
    case 0x994E:
        code = 0x2554;
        break;
    case 0xE6D1:
        code = 0x2555;
        break;
    case 0xE17A:
        code = 0x2556;
        break;
    case 0x9DB9:
        code = 0x2557;
        break;
    case 0xE0F8:
        code = 0x2558;
        break;
    case 0x9A67:
        code = 0x2559;
        break;
    case 0x9FAD:
        code = 0x255A;
        break;
    case 0xEA69:
        code = 0x255B;
        break;
    case 0x9ABA:
        code = 0x255C;
        break;
    case 0xE8A6:
        code = 0x255D;
        break;
    case 0xE183:
        code = 0x255E;
        break;
    case 0xE3C4:
        code = 0x255F;
        break;
    case 0xE387:
        code = 0x2560;
        break;
    case 0x99EF:
        code = 0x2561;
        break;
    case 0x9A4C:
        code = 0x2562;
        break;
    case 0xE1FB:
        code = 0x2563;
        break;
    case 0xE08A:
        code = 0x2564;
        break;
    case 0x99E1:
        code = 0x2565;
        break;
    case 0xE080:
        code = 0x2566;
        break;
    case 0x9C66:
        code = 0x2567;
        break;
    case 0x9C72:
        code = 0x2568;
        break;
    case 0xE5EB:
        code = 0x2569;
        break;
    case 0xE359:
        code = 0x256A;
        break;
    case 0xE477:
        code = 0x256B;
        break;
    case 0xE590:
        code = 0x256C;
        break;
    case 0xE592:
        code = 0x256D;
        break;
    case 0xE58E:
        code = 0x256E;
        break;
    case 0xE59E:
        code = 0x256F;
        break;
    case 0xE595:
        code = 0x2570;
        break;
    case 0x9E86:
        code = 0x2571;
        break;
    case 0xE9EB:
        code = 0x2572;
        break;
    case 0x9E4F:
        code = 0x2573;
        break;
    case 0x9AEE:
        code = 0x2574;
        break;
    case 0xE34A:
        code = 0x2575;
        break;
    case 0xE581:
        code = 0x2576;
        break;
    case 0x9A6A:
        code = 0x2577;
        break;
    case 0x9980:
        code = 0x2578;
        break;
    case 0xE7EB:
        code = 0x2579;
        break;
    case 0xE666:
        code = 0x257A;
        break;
    case 0xE0A3:
        code = 0x257B;
        break;
    case 0xEA61:
        code = 0x257C;
        break;
    case 0x998B:
        code = 0x257D;
        break;
    case 0xE6F8:
        code = 0x257E;
        break;
    case 0xE757:
        code = 0x257F;
        break;
    case 0xE485:
        code = 0x2580;
        break;
    case 0x99EA:
        code = 0x2581;
        break;
    case 0xE944:
        code = 0x2582;
        break;
    case 0x9D9E:
        code = 0x2583;
        break;
    case 0x9D7C:
        code = 0x2584;
        break;
    case 0x9A6B:
        code = 0x2585;
        break;
    case 0xE587:
        code = 0x2586;
        break;
    case 0xE3A9:
        code = 0x2587;
        break;
    case 0xE0C9:
        code = 0x2588;
        break;
    case 0xE0D3:
        code = 0x2589;
        break;
    case 0xE978:
        code = 0x258A;
        break;
    case 0xE753:
        code = 0x258B;
        break;
    case 0xE74F:
        code = 0x258C;
        break;
    case 0x9B5A:
        code = 0x258D;
        break;
    case 0x9FE9:
        code = 0x258E;
        break;
    case 0xE6D2:
        code = 0x258F;
        break;
    case 0x9968:
        code = 0x2590;
        break;
    case 0x9D43:
        code = 0x2591;
        break;
    case 0xE249:
        code = 0x2592;
        break;
    case 0x9E77:
        code = 0x2593;
        break;
    case 0x9C41:
        code = 0x2594;
        break;
    case 0xE056:
        code = 0x2595;
        break;
    case 0xE282:
        code = 0x2596;
        break;
    case 0xE8B9:
        code = 0x2597;
        break;
    case 0x9EF2:
        code = 0x2598;
        break;
    case 0x9C70:
        code = 0x2599;
        break;
    case 0x9C6A:
        code = 0x259A;
        break;
    case 0x98EB:
        code = 0x259B;
        break;
    case 0xE1D5:
        code = 0x259C;
        break;
    case 0x9BB3:
        code = 0x259D;
        break;
    case 0x99F4:
        code = 0x259E;
        break;
    case 0x9A4B:
        code = 0x259F;
        break;
    case 0x9F4E:
        code = 0x25A0;
        break;
    case 0x9FF9:
        code = 0x25A1;
        break;
    case 0x9B9B:
        code = 0x25A2;
        break;
    case 0x9C63:
        code = 0x25A3;
        break;
    case 0xE774:
        code = 0x25A4;
        break;
    case 0xE36B:
        code = 0x25A5;
        break;
    case 0xE3E8:
        code = 0x25A6;
        break;
    case 0x9FAF:
        code = 0x25A7;
        break;
    case 0xE472:
        code = 0x25A8;
        break;
    case 0x9D66:
        code = 0x25A9;
        break;
    case 0x9DE3:
        code = 0x25AA;
        break;
    case 0x9CD4:
        code = 0x25AB;
        break;
    case 0xE1C1:
        code = 0x25AC;
        break;
    }
    return code;
}

// Glyphs of the extended font that make up one extended character: the count, then up to five glyph numbers
static short extendedFont[708] = {
    1, 0, -1, -1, -1, -1, 1, 1, -1, -1, -1, -1, 1, 2, -1, -1, -1, -1, 1, 3, -1, -1, -1, -1,
    1, 4, -1, -1, -1, -1, 2, 5, 6, -1, -1, -1, 3, 7, 8, 9, -1, -1, 3, 10, 11, 12, -1, -1,
    4, 13, 14, 15, 16, -1, 4, 17, 18, 19, 20, -1, 5, 21, 22, 23, 24, 25, 3, 26, 27, 28, -1, -1,
    4, 29, 30, 31, 32, -1, 4, 33, 34, 35, 36, -1, 3, 37, 38, 39, -1, -1, 3, 40, 41, 42, -1, -1,
    5, 43, 44, 45, 46, 47, 4, 48, 49, 50, 51, -1, 5, 52, 53, 54, 55, 56, 3, 57, 58, 59, -1, -1,
    2, 60, 61, -1, -1, -1, 3, 62, 63, 64, -1, -1, 3, 65, 66, 67, -1, -1, 3, 68, 69, 70, -1, -1,
    2, 71, 72, -1, -1, -1, 3, 73, 74, 75, -1, -1, 1, 76, -1, -1, -1, -1, 1, 77, -1, -1, -1, -1,
    1, 78, -1, -1, -1, -1, 1, 79, -1, -1, -1, -1, 1, 80, -1, -1, -1, -1, 1, 81, -1, -1, -1, -1,
    1, 82, -1, -1, -1, -1, 1, 83, -1, -1, -1, -1, 1, 84, -1, -1, -1, -1, 1, 85, -1, -1, -1, -1,
    1, 86, -1, -1, -1, -1, 1, 87, -1, -1, -1, -1, 1, 88, -1, -1, -1, -1, 1, 89, -1, -1, -1, -1,
    1, 90, -1, -1, -1, -1, 1, 91, -1, -1, -1, -1, 1, 92, -1, -1, -1, -1, 1, 93, -1, -1, -1, -1,
    1, 94, -1, -1, -1, -1, 1, 95, -1, -1, -1, -1, 1, 96, -1, -1, -1, -1, 1, 97, -1, -1, -1, -1,
    1, 98, -1, -1, -1, -1, 1, 99, -1, -1, -1, -1, 1, 100, -1, -1, -1, -1, 1, 101, -1, -1, -1, -1,
    1, 102, -1, -1, -1, -1, 1, 103, -1, -1, -1, -1, 1, 104, -1, -1, -1, -1, 1, 105, -1, -1, -1, -1,
    1, 106, -1, -1, -1, -1, 1, 107, -1, -1, -1, -1, 1, 108, -1, -1, -1, -1, 1, 109, -1, -1, -1, -1,
    1, 110, -1, -1, -1, -1, 1, 111, -1, -1, -1, -1, 1, 112, -1, -1, -1, -1, 1, 113, -1, -1, -1, -1,
    1, 114, -1, -1, -1, -1, 1, 115, -1, -1, -1, -1, 1, 116, -1, -1, -1, -1, 1, 117, -1, -1, -1, -1,
    1, 118, -1, -1, -1, -1, 1, 119, -1, -1, -1, -1, 1, 120, -1, -1, -1, -1, 1, 121, -1, -1, -1, -1,
    1, 122, -1, -1, -1, -1, 1, 123, -1, -1, -1, -1, 1, 124, -1, -1, -1, -1, 1, 125, -1, -1, -1, -1,
    1, 126, -1, -1, -1, -1, 1, 127, -1, -1, -1, -1, 1, 128, -1, -1, -1, -1, 1, 129, -1, -1, -1, -1,
    1, 130, -1, -1, -1, -1, 1, 131, -1, -1, -1, -1, 1, 132, -1, -1, -1, -1, 1, 133, -1, -1, -1, -1,
    1, 134, -1, -1, -1, -1, 1, 135, -1, -1, -1, -1, 1, 136, -1, -1, -1, -1, 1, 137, -1, -1, -1, -1,
    1, 138, -1, -1, -1, -1, 1, 139, -1, -1, -1, -1, 1, 140, -1, -1, -1, -1, 1, 141, -1, -1, -1, -1,
    1, 142, -1, -1, -1, -1, 1, 143, -1, -1, -1, -1, 1, 144, -1, -1, -1, -1, 1, 145, -1, -1, -1, -1,
    1, 146, -1, -1, -1, -1, 1, 147, -1, -1, -1, -1, 1, 148, -1, -1, -1, -1, 1, 149, -1, -1, -1, -1,
    1, 150, -1, -1, -1, -1, 1, 151, -1, -1, -1, -1, 1, 152, -1, -1, -1, -1, 1, 153, -1, -1, -1, -1,
    1, 154, -1, -1, -1, -1, 1, 155, -1, -1, -1, -1, 1, 156, -1, -1, -1, -1, 1, 157, -1, -1, -1, -1,
    1, 158, -1, -1, -1, -1, 1, 159, -1, -1, -1, -1, 1, 160, -1, -1, -1, -1, 1, 161, -1, -1, -1, -1,
    1, 162, -1, -1, -1, -1, 1, 163, -1, -1, -1, -1, 1, 164, -1, -1, -1, -1, 1, 165, -1, -1, -1, -1,
    1, 166, -1, -1, -1, -1, 1, 167, -1, -1, -1, -1,
};

extern char kf14x16[];
extern char kfa14x16[];
extern char kf20x20[];
extern char kfa20x20[];
#elif defined(VERSION_KR)
extern char cf20x20[];
extern char cf14x16[];

static inline unsigned int KoreanGlyphIndex(unsigned int code)
{
    unsigned int index = 0xFFFFFFFF;

    if (code >= 0xA1A1 && code <= 0xC8FE) {
        unsigned int offset = code - 0xA1A1;
        unsigned int row = offset >> 8;
        if ((offset & 0xFF) < 96) {
            index = offset - row * 160;
        }
        if (index != 0xFFFFFFFF && code >= 0xADA1) {
            if (code <= 0xAFFE) {
                index = 0xFFFFFFFF;
            }
            else {
                index -= 288;
            }
        }
    }
    return index;
}
#elif defined(VERSION_PAL)
static unsigned short ccGetExtendedCode(unsigned short code)
{
    switch (code) {
    case 0x83A2:
        code = 0x2530;
        break;
    case 0x83A9:
    case 0x3FA9:
        code = 0x2531;
        break;
    case 0x83B0:
    case 0x3FB0:
        code = 0x2532;
        break;
    case 0x83B6:
    case 0x3FB6:
        code = 0x2533;
        break;
    case 0x83A6:
    case 0x3FA6:
        code = 0x2534;
        break;
    case 0x819B:
    case 0x3FB9:
        code = 0x2535;
        break;
    case 0x81A2:
    case 0x3FA2:
        code = 0x2536;
        break;
    case 0x81A0:
    case 0x3FA0:
        code = 0x2537;
        break;
    case 0x817E:
    case 0x3FE7:
        code = 0x2538;
        break;
    case 0x8165:
        code = 0x2544;
        break;
    }
    return code;
}

// Is it the two-byte code of a pad button symbol?
inline int ccIsExtendedCode(unsigned short code)
{
    int ret = 0;
    switch (code) {
    case 0x83A2:
    case 0x83A9:
    case 0x83B0:
    case 0x83B6:
    case 0x83A6:
    case 0x819B:
    case 0x81A2:
    case 0x81A0:
    case 0x817E:
    case 0x8165:
    case 0x3FA9:
    case 0x3FB0:
    case 0x3FB6:
    case 0x3FA6:
    case 0x3FB9:
    case 0x3FA2:
    case 0x3FA0:
    case 0x3FE7:
        ret = 1;
        break;
    }
    return ret;
}

static short englishFontOfsL[256] = {
    3, 6, 5, 1, 1, 0, 0, 6, 4, 4, 1, 0, 5, 0, 5, 1, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 6, 6, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 5, 1, 5, 4, 1,
    0, 1, 1, 1, 1, 2, 3, 0, 1, 7, 4, 1, 5, 0, 1, 1, 1, 1, 4, 2, 2, 1, 1, 0, 1, 1, 1, 5, 7, 5, 1, 1,
    0, 1, 5, 0, 4, 0, 1, 1, 1, 0, 0, 2, 0, 0, 0, 0, 0, 5, 5, 4, 4, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0,
    6, 2, 0, 1, 0, 6, 2, 0, 0, 1, 0, 1, 0, 0, 3, 0, 1, 0, 2, 2, 1, 1, 1, 0, 0, 3, 2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 5, 5, 5, 5, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1,
    1, 1, 1, 1, 1, 1, 0, 2, 1, 1, 1, 1, 5, 5, 5, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static short englishFontOfsS[256] = {
    1, 3, 3, 0, 0, 0, 0, 3, 3, 3, 1, 1, 3, 1, 3, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 3, 4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1, 3, 1, 1,
    1, 0, 0, 2, 0, 0, 2, 0, 0, 4, 2, 0, 4, 0, 0, 0, 1, 0, 2, 0, 1, 1, 0, 0, 0, 0, 1, 2, 5, 2, 0, 0,
    0, 2, 2, 0, 1, 0, 0, 0, 0, 0, 0, 3, 0, 2, 0, 0, 0, 2, 2, 1, 1, 0, 1, 0, 0, 0, 0, 3, 0, 0, 0, 0,
    4, 0, 0, 0, 0, 5, 0, 1, 0, 1, 1, 1, 1, 0, 2, 0, 1, 1, 1, 1, 2, 0, 0, 0, 2, 1, 1, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

extern char ef12x20[];
extern char ef8x16[];
#else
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

static short englishFontOfsL[128] = {
    3, 6, 2, 1, 1, 1, 0, 5, 4, 4, 0, 0, 5, 0, 5, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 6, 6, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 7, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 5, 0, 4, 4, 0, 0, 1, 0, 1, 1, 0, 2, 1, 1, 7, 1, 1, 6, 1, 1, 0, 0, 1, 2, 1, 2, 1,
    0, 0, 1, 2, 3, 5, 7, 5, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static short englishFontOfsS[128] = {
    1, 3, 3, 0, 1, 0, 0, 3, 3, 3, 0, 1, 3, 0, 3, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0,
    0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 3, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 5, 0, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 0, 1, 2, 1, 5, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

extern char ef12x20[];
extern char ef8x16[];
#endif

void ccKanji::Extract(char* str)
{
    class S {
#if defined(VERSION_JP) || defined(VERSION_KR)
    public:
        /* 0x00 */ ulong code;
        /* 0x08 */ ulong hi;
        /* 0x10 */ ulong lo;
#ifdef VERSION_JP
        /* 0x18 */ char* im;
        /* 0x1C */ char* tx;
#else
        /* 0x18 */ unsigned char* im;
        /* 0x1C */ unsigned char* tx;
#endif
        /* 0x20 */ int tw;
        /* 0x24 */ int th;
        /* 0x28 */ int clm;
        /* 0x2C */ int c;
        /* 0x30 */ int line;
        /* 0x34 */ int l;
        /* 0x38 */ unsigned char col;
        /* 0x39 */ unsigned char s0;
        /* 0x3A */ unsigned char s1;
        /* 0x3B */ unsigned char s2;
        /* 0x3C */ int afi;
#ifdef VERSION_KR
        /* 0x40 */ int afo;
#endif
        /* 0x40, KR 0x44 */ int aflp;
#else
    public: /* 0x00 */
        ulong code; /* 0x08 */
        ulong hi; /* 0x10 */
        ulong lo; /* 0x18 */
        unsigned char* im; /* 0x1C */
        unsigned char* tx; /* 0x20 */
        int tw; /* 0x24 */
        int th; /* 0x28 */
        int clm; /* 0x2C */
        int c; /* 0x30 */
        int line; /* 0x34 */
        int l; /* 0x38 */
        unsigned char col; /* 0x39 */
        unsigned char s0; /* 0x3A */
        unsigned char s1; /* 0x3B */
        unsigned char s2; /* 0x3C */
        int afi; /* 0x40 */
        int afo; /* 0x44 */
        int aflp;
#endif
    };
    S* s;
#ifdef VERSION_JP
    char* img;
    int kanjiMax = 0x4F53;
#elif defined(VERSION_PAL)
    unsigned char* img;
    slong width;
    char* top;
    slong icon;
    char* end;
    texAdrsIndex++;
    texAdrsIndex &= 1;
    biT->SetDataAdrs(texAdrs[texAdrsIndex]);
#else
    unsigned char* img;
    texAdrsIndex++;
    texAdrsIndex &= 1;
    biT->SetDataAdrs(texAdrs[texAdrsIndex]);
#endif

    s = (S*)ccSpadAlloc(sizeof(S));

    s->tw = 1 << tex0.TW;
    s->th = 1 << tex0.TH;
    s->c = 0;
    s->l = 0;
    s->col = 0;
    s->afi = 0;
#ifndef VERSION_JP
    s->afo = 0;
#endif
    s->aflp = 0;

    clm = 0;

#ifdef VERSION_JP
    if (kt == 0) {
        s->clm = s->tw / 14;
        s->line = s->th / 16;
    }
#elif defined(VERSION_KR)
    if (kt == 0) {
        s->clm = s->tw / 2;
        s->line = s->th / 16;
    }
#elif defined(VERSION_PAL)
    width = 0;
    top = str;
    icon = 0;

    if (kt == 0 || kt == 1) {
        s->clm = s->tw / 8;
        s->line = s->th / 16;
    }
#else
    if (kt == 0 || kt == 1) {
        s->clm = s->tw / 8;
        s->line = s->th / 16;
    }
#endif
    else {
#ifdef VERSION_JP
        s->clm = s->tw / 20;
#elif defined(VERSION_KR)
        s->clm = s->tw / 2;
#else
        s->clm = s->tw / 12;
#endif
        s->line = s->th / 20;
    }
    s->tw /= 2;
#ifdef VERSION_PAL
    end = str + strlen(str);
#endif
    for (;;) {
#ifdef VERSION_KR
        if (*str == 0 || (str[0] == '\\' && str[1] == '0')) {
            break;
        }
#elif defined(VERSION_PAL)
        if (*str == 0) {
            break;
        }
        if (str[0] == '\\' && str[1] == '0') {
            break;
        }
        if (!(str <= end)) {
            break;
        }
#else
        if (*str == 0) {
            break;
        }
#endif
        s->hi = str[0] & 0xFF;
        s->lo = str[1] & 0xFF;

#ifdef VERSION_KR
        s->hi = (unsigned short)((s->hi << 8) | s->lo);
#else
        s->hi = ccGetExtendedCode((s->hi << 8) | s->lo);
#endif
        s->lo = (unsigned char)s->hi;
        s->hi >>= 8;

        if (s->hi == '#') {
            str += 2;
            continue;
        }

#ifdef VERSION_JP
        if (s->hi == '%') {
            if (s->aflp == 0) {
                if (s->lo >= '0' && s->lo <= '9') {
                    s->afi = s->lo - '0';
                }
                else if (s->lo >= 'A' && s->lo <= 0xAD) {
                    s->afi = s->lo - 'A' + 10;
                }
                else {
                    str += 2;
                    continue;
                }
            }
            s->aflp++;
            s->code = extendedFont[s->afi * 6 + s->aflp];
            if (s->aflp >= extendedFont[s->afi * 6]) {
                s->aflp = 0;
                str += 2;
            }
            if (kt == 0) {
                img = kfa14x16;
            }
            else {
                img = kfa20x20;
            }
        }
        else if ((unsigned char)s->hi < 0x80 || ((unsigned char)s->hi >= 0xA0 && (unsigned char)s->hi < 0xE0)) {
            s->code = 0x60;
            str++;
            if (kt == 0) {
                img = kf14x16;
            }
            else {
                img = kf20x20;
            }
        }
#elif defined(VERSION_KR)
        if (s->hi >= 0x20 && s->hi < 0x80) {
            str++;
            if (s->hi == ' ') {
                s->hi = 0x7F;
            }
            s->hi -= 0x21;
            if (kt == 0) {
                // The last three rows contain half-width glyphs.
                img = (unsigned char*)cf14x16 + 222 * 0x700;
                s->im = img + (s->hi >> 5) * 0x700;
                s->im += (s->hi & 0x1F) * 3;
            }
            else {
                img = (unsigned char*)cf20x20 + 222 * 0xC80;
                s->im = img + (s->hi >> 5) * 0xC80 + (s->hi & 0x1F) * 5;
            }

            if (kt == 0) {
                if (s->c >= s->clm - 3) {
                    s->c = 0;
                    s->l++;
                    if (s->l >= s->line) {
                        break;
                    }
                }

                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c + s->tw * ((s->line - s->l) * 16) - s->tw;
                for (int i = 0; i < 16; i++) {
                    for (int j = 0; j < 3; j++) {
                        s->tx[j] = s->im[j];
                    }
                    s->tx -= s->tw;
                    s->im += 0x70;
                }

                s->c += 3;
                if (s->c >= s->clm - 3) {
                    s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c + s->tw * ((s->line - s->l) * 16) - s->tw;
                    for (int i = 0; i < 16; i++) {
                        for (int j = 0; j < s->clm - s->c; j++) {
                            s->tx[j] = 0;
                        }
                        s->tx -= s->tw;
                    }
                }
            }
            else {
                if (s->c >= s->clm - 5) {
                    s->c = 0;
                    s->l++;
                    if (s->l >= s->line) {
                        break;
                    }
                }

                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;
                for (int i = 0; i < 20; i++) {
                    for (int j = 0; j < 5; j++) {
                        s->tx[j] = s->im[j];
                    }
                    s->tx -= s->tw;
                    s->im += 0xa0;
                }

                s->c += 5;
                if (s->c >= s->clm - 5) {
                    s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;
                    for (int i = 0; i < 20; i++) {
                        for (int j = 0; j < s->clm - s->c; j++) {
                            s->tx[j] = 0;
                        }
                        s->tx -= s->tw;
                    }
                }
            }
            clm++;
        }
#elif defined(VERSION_PAL)
        if (s->hi == '%') {
            str += 2;
            if (s->lo >= '0' && s->lo <= '9') {
                s->code = s->lo + 0xB0;
            }
            else if (s->lo == 'E') {
                s->code = 0x8D;
            }
            else if (s->lo >= 'A' && s->lo <= 'Z') {
                s->code = s->lo + 0xA9;
            }
            else if (s->lo == '%') {
                s->code = 5;
            }
            else if (s->lo == '#') {
                s->code = 3;
            }
            else {
                continue;
            }
        }
        else if (s->hi >= 0x20 && s->hi < 0x100) {
            if (s->hi >= 0xA1 && s->hi < 0xB0) {
                s->code = s->hi - 0x21;
            }
            else if (kt == 0 || kt == 1) {
                // The small font has these two the other way round
                if (s->hi == 0xC8) {
                    s->code = 0xA9;
                }
                else if (s->hi == 0xC9) {
                    s->code = 0xA8;
                }
                else {
                    s->code = s->hi - 0x20;
                }
            }
            else {
                s->code = s->hi - 0x20;
            }
            str++;
        }
#else
        if (s->hi == '%') {
            str += 2;
            if (s->lo >= '0' && s->lo <= '9') {
                s->code = s->lo + 0x2F;
            }
            else if (s->lo >= 'A' && s->lo <= 'Z') {
                s->code = s->lo + 0x28;
            }
            else if (s->lo == '%') {
                s->code = 5;
            }
            else if (s->lo == '#') {
                s->code = 3;
            }
            else {
                continue;
            }
        }
        else if (s->hi >= 0x20 && s->hi < 0x80) {
            s->code = s->hi - 0x20;
            str++;
        }
#endif
        else {
#ifdef VERSION_JP
            if (kt == 0) {
                img = kf14x16;
            }
            else {
                img = kf20x20;
            }
            str += 2;

            // Shift JIS to JIS
            if (s->hi >= 0x81 && s->hi <= 0x9F) {
                s->hi -= 0x81;
            }
            s->hi <<= 1;
            if (s->lo >= 0x40 && s->lo <= 0x7E) {
                s->lo -= 0x40;
            }
            else if (s->lo >= 0x80 && s->lo <= 0x9E) {
                s->lo = s->lo - 0x40 - 1;
            }
            else if (s->lo >= 0x9F && s->lo <= 0xFC) {
                s->lo -= 0x9F;
                s->hi++;
            }
            s->code = ((s->hi + 1) << 8) + s->lo + 0x2021;
            if (s->code < 0x2121 || s->code > kanjiMax) {
                s->code = 0x2223;
            }

            // JIS to glyph number
            s->hi = s->code >> 8;
            if (s->hi >= 0x26) {
                s->hi -= 10;
                s->hi = (s->hi - 0x20 - 1) * 94;
                s->lo = (s->code & 0xFF) - 0x20 - 1;
                s->code = s->hi + s->lo - 5 - 1;
            }
            else {
                s->hi = (s->hi - 0x20 - 1) * 94;
                s->lo = (s->code & 0xFF) - 0x20 - 1;
                s->code = s->hi + s->lo;
            }
#elif defined(VERSION_KR)
            if (kt == 0) {
                img = (unsigned char*)cf14x16;
            }
            else {
                img = (unsigned char*)cf20x20;
            }
            str += 2;

            s->code = KoreanGlyphIndex((s->hi << 8) | s->lo);
            if (s->code == 0xFFFFFFFF) {
                s->code = 64;
            }

            if (kt == 0) {
                if (s->c >= s->clm - 7) {
                    s->c = 0;
                    s->l++;
                    if (s->l >= s->line) {
                        break;
                    }
                }

                s->im = img + (s->code >> 4) * 0x700 + (s->code & 0xF) * 7;
                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c + s->tw * ((s->line - s->l) * 16) - s->tw;
                for (int i = 0; i < 16; i++) {
                    for (int j = 0; j < 7; j++) {
                        s->tx[j] = s->im[j];
                    }
                    s->tx -= s->tw;
                    s->im += 0x70;
                }

                s->c += 7;
                if (s->c >= s->clm - 7) {
                    s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c + s->tw * ((s->line - s->l) * 16) - s->tw;
                    for (int i = 0; i < 16; i++) {
                        for (int j = 0; j < s->clm - s->c; j++) {
                            s->tx[j] = 0;
                        }
                        s->tx -= s->tw;
                    }
                }
            }
            else {
                if (s->c >= s->clm - 10) {
                    s->c = 0;
                    s->l++;
                    if (s->l >= s->line) {
                        break;
                    }
                }

                s->im = img + (s->code >> 4) * 0xc80 + (s->code & 0xF) * 10;
                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;
                for (int i = 0; i < 20; i++) {
                    for (int j = 0; j < 10; j++) {
                        s->tx[j] = s->im[j];
                    }
                    s->tx -= s->tw;
                    s->im += 0xa0;
                }

                s->c += 10;
                if (s->c >= s->clm - 10) {
                    s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;
                    for (int i = 0; i < 20; i++) {
                        for (int j = 0; j < s->clm - s->c; j++) {
                            s->tx[j] = 0;
                        }
                        s->tx -= s->tw;
                    }
                }
            }
            clm += 2;
#else
            s->code = 0x3F;
            str++;
#endif
        }

#ifndef VERSION_KR
#ifdef VERSION_JP
        if (kt == 0) {
            s->im = img + (s->code >> 4) * 0x700 + (s->code & 0xF) * 7;
            s->tx = (char*)texAdrs + s->c * 7 + s->tw * ((s->line - s->l) * 16) - s->tw;

            for (int i = 0; i < 16; i++) {
                for (int j = 0; j < 7; j++) {
                    s->s0 = s->im[j];
                    s->tx[j] = s->s0;
                }
                s->tx -= s->tw;
                s->im += 0x70;
            }
        }
#else
        if (kt == 0 || kt == 1) {
            img = (unsigned char*)ef8x16;

            s->im = img + ((s->code >> 4) << 10) + ((s->code & 0xF) << 2);
#ifdef VERSION_PAL
            if (s->code == 0xF3) {
                s->im = img;
            }
#endif

            s->afi = englishFontOfsS[s->code];

            if (kt == 0) {
                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + (s->c * 4 - s->aflp / 2) + s->tw * ((s->line - s->l) * 16) - s->tw;

                s->afo = (9 - s->afi) / 2;
                if (!(s->aflp & 1)) {
                    for (int i = 0; i < 16; i++) {
                        for (int j = 0; j < s->afo; j++) {
                            s->tx[j] = s->im[j];
                        }
                        s->tx -= s->tw;
                        s->im += 0x40;
                    }
                }
                else {
                    for (int i = 0; i < 16; i++) {
                        for (int j = 0; j < s->afo; j++) {
                            s->tx[j - 1] = (s->tx[j - 1] & 0xF) | ((s->im[j] << 4) & 0xF0);
                            s->tx[j] = (s->im[j] >> 4) & 0xF;
                        }
                        s->tx -= s->tw;
                        s->im += 0x40;
                    }
                }
                s->aflp += s->afi;
            }
            else {
                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c * 4 + s->tw * ((s->line - s->l) * 16) - s->tw;

                for (int i = 0; i < 16; i++) {
                    s->afo = s->afi / 4;
                    for (int j = 0; j < s->afo; j++) {
                        s->tx[j] = 0;
                    }
                    for (int j = s->afo; j < 4; j++) {
                        s->tx[j] = s->im[j - s->afo];
                    }
                    s->tx -= s->tw;
                    s->im += 0x40;
                }
            }
        }
#endif
        else {
#ifdef VERSION_JP
            s->im = img + (s->code >> 4) * 0xC80 + (s->code & 0xF) * 10;
            s->tx = (char*)texAdrs + s->c * 10 + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;

            for (int i = 0; i < 20; i++) {
                for (int j = 0; j < 10; j++) {
                    s->s0 = s->im[j];
                    s->tx[j] = s->s0;
                }
                s->tx -= s->tw;
                s->im += 0xA0;
            }
#else
            img = (unsigned char*)ef12x20;

#ifdef VERSION_PAL
            bool button = false;
            bool shoulder = false;
            if (buttonIconFlag == 1) {
                button = s->code >= 0xE5 && s->code < 0xE9;
                shoulder = s->code >= 0xEF && s->code < 0xF3;
            }

            if (button || shoulder) {
                slong x;
                slong y;

                if (s->code == 0xE5) {
                    buttonIconType = 0;
                }
                if (s->code == 0xE6) {
                    buttonIconType = 1;
                }
                if (s->code == 0xE7) {
                    buttonIconType = 2;
                }
                if (s->code == 0xE8) {
                    buttonIconType = 3;
                }
                if (s->code == 0xEF) {
                    buttonIconType = 4;
                }
                if (s->code == 0xF0) {
                    buttonIconType = 5;
                }
                if (s->code == 0xF1) {
                    buttonIconType = 6;
                }
                if (s->code == 0xF2) {
                    buttonIconType = 7;
                }

                s->im = img;
                if (button) {
                    x = width + 4;
                    y = 11;
                }
                else {
                    x = width + 16;
                    y = 11;
                }
                buttonIconX = dx;
                buttonIconX += (int)x;
                buttonIconY = dy;
                buttonIconY += (int)y;
                ccSetButtonIcon(buttonIconType, buttonIconX, buttonIconY, top, icon);
                icon++;
            }
            else {
                s->im = img + (s->code >> 4) * 0x780 + (s->code & 0xF) * 6;
            }
#else
            s->im = img + (s->code >> 4) * 0x780 + (s->code & 0xF) * 6;
#endif

            s->afi = englishFontOfsL[s->code];
#ifdef VERSION_PAL
            width += 12 - s->afi;
#endif

            if (kt == 2) {
                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + (s->c * 6 - s->aflp / 2) + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;

                s->afo = (13 - s->afi) / 2;
                if (!(s->aflp & 1)) {
                    for (int i = 0; i < 20; i++) {
                        for (int j = 0; j < s->afo; j++) {
                            s->tx[j] = s->im[j];
                        }
                        s->tx -= s->tw;
                        s->im += 0x60;
                    }
                }
                else {
                    for (int i = 0; i < 20; i++) {
                        for (int j = 0; j < s->afo; j++) {
                            s->tx[j - 1] = (s->tx[j - 1] & 0xF) | ((s->im[j] << 4) & 0xF0);
                            s->tx[j] = (s->im[j] >> 4) & 0xF;
                        }
                        s->tx -= s->tw;
                        s->im += 0x60;
                    }
                }
                s->aflp += s->afi;
            }
            else {
                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c * 6 + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;

                for (int i = 0; i < 20; i++) {
                    s->afo = s->afi / 4;
                    for (int j = 0; j < s->afo; j++) {
                        s->tx[j] = 0;
                    }
                    for (int j = s->afo; j < 6; j++) {
                        s->tx[j] = s->im[j - s->afo];
                    }
                    s->tx -= s->tw;
                    s->im += 0x60;
                }
            }
#endif
        }

        clm++;
        s->c++;
        if (s->c >= s->clm) {
#ifndef VERSION_JP
            if (kt == 2) {
                s->im = img;
                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + (s->c * 6 - s->aflp / 2) + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;
                s->afo = s->aflp / 2 + (0x40 - s->c * 6);
                for (int i = 0; i < 20; i++) {
                    for (int j = 0; j < s->afo; j++) {
                        s->tx[j] = *s->im;
                    }
                    s->tx -= s->tw;
                    s->im += 0x60;
                }
            }
            else if (kt == 0) {
                s->im = img;
                s->tx = (unsigned char*)texAdrs[texAdrsIndex] + (s->c * 4 - s->aflp / 2) + s->tw * ((s->line - s->l) * 16) - s->tw;
                s->afo = s->aflp / 2 + (0x40 - s->c * 4);
                for (int i = 0; i < 16; i++) {
                    for (int j = 0; j < s->afo; j++) {
                        s->tx[j] = *s->im;
                    }
                    s->tx -= s->tw;
                    s->im += 0x40;
                }
            }
            s->aflp = 0;
#endif

            s->c = 0;
            s->l++;
            if (s->l < s->line) {
                continue;
            }
            break;
        }
#endif
    }

#if defined(VERSION_US) || defined(VERSION_PAL)
    if (s->c) {
        if (kt == 2) {
            s->im = img;
            s->tx = (unsigned char*)texAdrs[texAdrsIndex] + (s->c * 6 - s->aflp / 2) + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;
            s->afo = s->aflp / 2 + (0x40 - s->c * 6);
            for (int i = 0; i < 20; i++) {
                for (int j = 0; j < s->afo; j++) {
                    s->tx[j] = *s->im;
                }
                s->tx -= s->tw;
                s->im += 0x60;
            }
        }
        else if (kt == 0) {
            s->im = img;
            s->tx = (unsigned char*)texAdrs[texAdrsIndex] + (s->c * 4 - s->aflp / 2) + s->tw * ((s->line - s->l) * 16) - s->tw;
            s->afo = s->aflp / 2 + (0x40 - s->c * 4);
            for (int i = 0; i < 16; i++) {
                for (int j = 0; j < s->afo; j++) {
                    s->tx[j] = *s->im;
                }
                s->tx -= s->tw;
                s->im += 0x40;
            }
        }
    }
#endif

    ccSys->spadAdrs = (upointer)s;
}

static inline int LimitGlyphColumns(int columns, const short& maximum)
{
    if (columns < 0 || maximum < columns) {
        columns = maximum;
    }

    return columns;
}

#if defined(VERSION_JP) || defined(VERSION_KR)
void ccKanji::Disp(char* str, int c, float s0, float s1)
#else
void ccKanji::Disp(char* str, int c, float, float)
#endif
{
    char strn[82];
    int ix;
    int ixn;
    if (c) {
#ifdef VERSION_PAL
        char* end;
#endif
        ix = 0;
        ixn = 0;
#ifdef VERSION_JP
        while (str[ix]) {
            if (str[ix] == '#' && str[ix + 1] == '0') {
                char* name;
                name = PlName();
                while (*name) {
                    strn[ixn] = name[0];
                    strn[ixn + 1] = name[1];
                    name += 2;
                    ixn += 2;
                }
                ix += 2;
            }
            else if (str[ix] == '#' && str[ix + 1] == '1') {
                char* name;
                name = PlRealName();
                while (*name) {
                    strn[ixn] = name[0];
                    strn[ixn + 1] = name[1];
                    name += 2;
                    ixn += 2;
                }
                ix += 2;
            }
            else if (((unsigned char)str[ix] < 0x80 && str[ix] != '#' && str[ix] != '%')
                || ((unsigned char)str[ix] >= 0xA0 && (unsigned char)str[ix] < 0xE0)) {
                strn[ixn] = 0x81;
                strn[ixn + 1] = 0xA0;
                ixn += 2;
                ix++;
            }
            else {
                strn[ixn] = str[ix];
                strn[ixn + 1] = str[ix + 1];
                ix += 2;
                ixn += 2;
            }
        }
#elif defined(VERSION_KR)
        while (str[ix] != 0 && !(str[ix] == '\\' && str[ix + 1] == '0')) {
            if (str[ix] == '#' && str[ix + 1] == '0') {
                char* name;
                name = PlName();
                while (*name) {
                    if (*name >= 0x20 && *name < 0x80) {
                        strn[ixn] = *name;
                        name++;
                        ixn++;
                    }
                    else {
                        strn[ixn] = name[0];
                        strn[ixn + 1] = name[1];
                        name += 2;
                        ixn += 2;
                    }
                }
                ix += 2;
            }
            else if (str[ix] == '#' && str[ix + 1] == '1') {
                char* name;
                name = PlRealName();
                while (*name) {
                    if (*name >= 0x20 && *name < 0x80) {
                        strn[ixn] = *name;
                        name++;
                        ixn++;
                    }
                    else {
                        strn[ixn] = name[0];
                        strn[ixn + 1] = name[1];
                        name += 2;
                        ixn += 2;
                    }
                }
                ix += 2;
            }
            else if (str[ix] == '#') {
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
                strn[ixn] = str[ix];
                strn[ixn + 1] = str[ix + 1];
                ix += 2;
                ixn += 2;
            }
        }
#else
#ifdef VERSION_PAL
        end = str + strlen(str);
#endif
        while (str[ix]) {
#ifdef VERSION_PAL
            if (!(str <= end)) {
                break;
            }
            if (*str == '\\' && str[1] == '0') {
                break;
            }
#endif
            if (str[ix] == '#' && str[ix + 1] == '0') {
                char* name;
                name = PlName();
                while (*name) {
                    strn[ixn] = *name++;
                    ixn++;
                }
                ix += 2;
            }
            else if (str[ix] == '#' && str[ix + 1] == '1') {
                char* name;
                name = PlRealName();
                while (*name) {
                    strn[ixn] = *name++;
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

#ifdef VERSION_PAL
            else if ((unsigned char)str[ix] >= 0x20 && !ccIsExtendedCode(((unsigned char)str[ix] << 8) | (unsigned char)str[ix + 1])) {
                strn[ixn] = str[ix];
                ix++;
                ixn++;
            }
#else
            else if (str[ix] >= 0x20 && str[ix] < 0x80) {
                strn[ixn] = str[ix];
                ix++;
                ixn++;
            }
#endif
            else {
                unsigned int code;
#ifdef VERSION_PAL
                int ext = ccIsExtendedCode(((unsigned char)str[ix] << 8) | (unsigned char)str[ix + 1]);
#endif
                code = ccGetExtendedCode(((unsigned char)str[ix] << 8) | (unsigned char)str[ix + 1]);
#ifdef VERSION_PAL
                if ((unsigned char)(code >> 8) == '%' && ext == 1) {
                    strn[ixn] = code >> 8;
                    strn[ixn + 1] = code;
                    ix += 2;
                    ixn += 2;
                }
#else
                if ((unsigned char)(code >> 8) == '%') {
                    strn[ixn] = code >> 8;
                    strn[ixn + 1] = code;
                    ix += 2;
                    ixn += 2;
                }
#endif
                else {
                    strn[ixn] = '_';
                    ix++;
                    ixn++;
                }
            }
        }
#endif
        strn[ixn] = 0;
        str = strn;

        Extract(str);

        c = LimitGlyphColumns(c, clm);
        int u;
        int v;
        int x;
#if defined(VERSION_US) || defined(VERSION_PAL)
        float dxo;
#endif
        int cn;
        int cm;
        int cs;
        int f;
        int aflp;
        int afi;
        char ch;
        int alpha;
        // Preserve the packed color across text color commands
#ifdef VERSION_JP
        ulong col[2];
        if (kt == 0) {
            u = 14;
            v = 16;
            x = 9;
        }
#elif defined(VERSION_KR)
        ulong col0;
        ulong col1;
        if (kt == 0) {
            u = 7;
            v = 16;
        }
#else
        ulong col[2];
        if (kt == 0 || kt == 1) {
            u = 8;
            v = 16;
            x = 16;
        }
#endif
        else {
#ifdef VERSION_JP
            v = u = 20;
            x = 6;
#elif defined(VERSION_KR)
            u = 10;
            v = 20;
#else
            u = 12;
            v = 20;
            x = 10;
#endif
        }

#ifdef VERSION_KR
        x = (1 << tex0.TW) / 2;
#endif

        cn = 0;
        cm = 0;
        cs = 0;
        f = 0;
        aflp = 0;
        afi = 0;

#ifdef VERSION_KR
        col0 = color[0][0];
        col1 = color[0][1];
#else
        col[0] = color[0][0];
        col[1] = color[0][1];
#endif
        ch = 0;
#ifdef VERSION_PAL
        char* top = str;
        slong icon = 0;
#endif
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

#ifdef VERSION_JP
            else if (*str == '%') {
                if (aflp == 0) {
                    if (str[1] >= '0' && str[1] <= '9') {
                        afi = str[1] - '0';
                    }
                    else if (str[1] >= 'A' && str[1] <= 'Z') {
                        afi = str[1] - 'A' + 10;
                    }
                    else if (str[1] >= 'a' && str[1] <= 'z') {
                        afi = str[1] - 'a' + 36;
                    }
                    else {
                        str += 2;
                        continue;
                    }
                }
                aflp++;
                if (aflp >= extendedFont[afi * 6]) {
                    aflp = 0;
                    str += 2;
                }
                cn++;
                cm++;
                if (cs + cm >= x) {
                    f |= 1;
                }
            }
#elif defined(VERSION_KR)
            else if (*str >= 0x20 && *str < 0x80) {
                cn++;
                cm += u / 2;
                str++;

                int ci = 0;
                char ct = str[ci];
                while (ct == '#') {
                    ci += 2;
                    ct = str[ci];
                }

                if (ct >= 0x20 && ct < 0x80) {
                    if (cs + cm >= x - u / 2) {
                        f |= 1;
                        afi++;
                    }
                }
                else {
                    if (cs + cm >= x - u) {
                        f |= 1;
                        afi++;
                    }
                }
            }
#else
            else if (*str == '%') {
                if (str[1] >= '0' && str[1] <= '9') {
#ifdef VERSION_PAL
                    slong code = str[1] - '0' + 0xE0;
                    if (buttonIconFlag == 1 && code >= 0xE5 && code < 0xE9) {
                        ccDispButtonIcon(top, icon);
                        icon++;
                    }
#endif
                    afi += u;
                    if (kt == 2) {
#ifdef VERSION_PAL
                        afi -= englishFontOfsL[str[1] - '0' + 0xE0];
#else
                        afi -= englishFontOfsL[str[1] - '0' + 0x5F];
#endif
                    }
                    else if (kt == 0) {
#ifdef VERSION_PAL
                        afi -= englishFontOfsS[str[1] - '0' + 0xE0];
#else
                        afi -= englishFontOfsS[str[1] - '0' + 0x5F];
#endif
                    }
                }
                else if (str[1] >= 'A' && str[1] <= 'Z') {
#ifdef VERSION_PAL
                    slong code = str[1] - 'A' + 0xEA;
                    if (buttonIconFlag == 1 && code >= 0xEF && code < 0xF3) {
                        ccDispButtonIcon(top, icon);
                        icon++;
                    }
#endif
                    afi += u;
                    if (kt == 2) {
#ifdef VERSION_PAL
                        afi -= englishFontOfsL[str[1] - 'A' + 0xEA];
#else
                        afi -= englishFontOfsL[str[1] - 'A' + 0x69];
#endif
                    }
                    else if (kt == 0) {
#ifdef VERSION_PAL
                        afi -= englishFontOfsS[str[1] - 'A' + 0xEA];
#else
                        afi -= englishFontOfsS[str[1] - 'A' + 0x69];
#endif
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

#ifdef VERSION_PAL
            else if ((unsigned char)*str >= 0x20) {
                cn++;
                cm++;
                if (cs + cm >= x) {
                    f |= 1;
                }
                afi += u;
                slong code = (unsigned char)*str - 0x20;
                if ((unsigned char)*str >= 0xA1 && (unsigned char)*str < 0xB0) {
                    code--;
                }
                if (kt == 2) {
                    afi -= englishFontOfsL[(int)code];
                }
                else if (kt == 0) {
                    afi -= englishFontOfsS[(int)code];
                }
                str++;
            }
#else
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
#endif
#endif
            else {
#ifdef VERSION_JP
                cn++;
                cm++;
                if (cs + cm >= x) {
                    f |= 1;
                }
                str += 2;
#elif defined(VERSION_KR)
                cn += 2;
                cm += u;
                str += 2;

                int ci = 0;
                char ct = str[ci];
                while (ct == '#') {
                    ci += 2;
                    ct = str[ci];
                }

                if (ct >= 0x20 && ct < 0x80) {
                    if (cs + cm >= x - u / 2) {
                        f |= 1;
                        afi++;
                    }
                }
                else {
                    if (cs + cm >= x - u) {
                        f |= 1;
                        afi++;
                    }
                }
#else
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
#endif
            }

            if (f & 1) {
#ifdef VERSION_JP
                SetSize(u * cm, v);
                SetTexPos(cs * u, v * ((cn - 1) / x), 1);
                Scale(s0, s1);
#elif defined(VERSION_KR)
                if (ch) {
                    SetSize(cm + cm, v);
                }
                else {
                    SetSize(cm + cm + 1, v);
                }
                SetTexPos(cs + cs, aflp * v, 1);
                if (aflp != afi) {
                    cs = 0;
                }
                else {
                    cs += cm;
                }
                cm = 0;
                aflp = afi;
                Scale(s0, s1);
#else
                if (kt == 2) {
                    SetDrawSize(afi, v);
                    SetTexelSize(afi - 1, v);
                    SetTexPos(aflp, v * ((cn - 1) / x), 1);
                    aflp += afi;
                    afi = 0;
                }
                else if (kt == 0) {
#ifdef VERSION_PAL
                    SetDrawSize(afi, v);
                    SetTexelSize(afi + 1, v);
#else
                    SetDrawSize(afi - 1, v);
                    SetTexelSize(afi, v);
#endif
                    SetTexPos(aflp, v * ((cn - 1) / x), 1);
                    aflp += afi;
                    afi = 0;
                }

#ifdef VERSION_PAL
                else if (kt == 3) {
                    SetDrawSize(afi, v);
                    SetTexelSize(afi + 1 + buttonIconKt, v);
                    SetTexPos(aflp, v * ((cn - 1) / x), 1);
                    aflp += afi;
                    afi = 0;
                }
#endif
                else {
                    SetSize(afi, v);
                    SetTexPos(aflp, v * ((cn - 1) / x), 1);
                    aflp += afi;
                    afi = 0;
                }
#endif

                MakePacket(0, 1);
#ifdef VERSION_PAL
                if (kt == 0) {
                    SetPos(-1.0f + (1.0f + dx), dy);
                }
#elif defined(VERSION_US)
                if (kt == 0) {
                    SetPos(dx + 1.0f, dy);
                }
#endif

                f &= ~1;
#ifdef VERSION_JP
                cs += cm;
                if (cs >= x) {
                    cs = 0;
                }
                cm = 0;
#elif defined(VERSION_US) || defined(VERSION_PAL)
                cs += cm;
                if (cs >= x) {
                    cs = 0;
                    aflp = 0;
                }
                cm = 0;
#endif
            }

            if (f & 2) {
                break;
            }
            if (ch) {
                alpha = (color[0][1] >> 32) & 0xFF;
                switch (ch) {
                case 'W':
#ifdef VERSION_KR
                    color[0][0] = col0;
                    color[0][1] = col1;
#else
                    color[0][0] = col[0];
                    color[0][1] = col[1];
#endif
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

#ifdef VERSION_KR
        color[0][0] = col0;
        color[0][1] = col1;
#else
        color[0][0] = col[0];
        color[0][1] = col[1];
#endif

        SendPacket();
    }
}

void ccKanji::SetClm(int c, int u, int v, int wi)
{
    int su;
    int sv;

    if (c < 0) {
        c = clm;
    }

#if defined(VERSION_JP) || defined(VERSION_KR)
    if (kt == 0) {
        su = 14;
        sv = 16;
    }
#else
    if (kt == 0 || kt == 1) {
        su = 8;
        sv = 16;
    }
#endif
    else {
#if defined(VERSION_JP) || defined(VERSION_KR)
        sv = su = 20;
#else
        su = 12;
        sv = 20;
#endif
    }

    SetSize(c * su, sv);
    SetTexPos(u * su, v * sv, wi);
}

ccKanji* ccInitKanji(int m, int t)
{
    int ln;
    ccKanji* k;
    if (t == 0) {
        ln = 2;
    }
    else {
        ln = 3;
    }
    k = new ccKanji(ln, m);
    k->kt = t;
#ifdef VERSION_PAL
    buttonIconKt = 0;
#endif
    return k;
}

void ccKanjiStrcat(char* s0, char* s1, int m)
{
    char str[51];
    char* s2;
    int i;
    s2 = str;
    i = 0;
#ifdef VERSION_KR
    m += m;
#endif
    for (;;) {
#ifdef VERSION_JP
        if (i >= m) {
            break;
        }

        if (s1 == 0) {
            s2[0] = 0x81;
            s2[1] = 0x40;
            s2 += 2;
            i++;
        }
#elif defined(VERSION_KR)
        if (i >= m && m >= 0) {
            break;
        }

        if (s1 == 0 || s1[0] == 0 || (s1[0] == '\\' && s1[1] == '0')) {
            if (m < 0) {
                break;
            }
            if (m - i > 1) {
                s2[0] = 0xA1;
                s2[1] = 0xA1;
                s2 += 2;
                i += 2;
            }
            else {
                *s2 = ' ';
                s2++;
                i++;
            }
        }
#else
        if (i >= m) {
            break;
        }

        if (s1 == 0) {
            *s2 = ' ';
            s2++;
            i++;
        }
#endif
        else if (s1[0] == '#' && s1[1] == '0') {
            char* name = saveData->plName;
#ifdef VERSION_JP
            while (i < m && *name) {
                s2[0] = name[0];
                s2[1] = name[1];
                name += 2;
                s2 += 2;
                i++;
            }
#elif defined(VERSION_KR)
            while (i < m && *name != 0) {
                if (*name >= 0x20 && *name < 0x80) {
                    *s2 = *name;
                    name++;
                    s2++;
                    i++;
                }
                else {
                    s2[0] = name[0];
                    s2[1] = name[1];
                    name += 2;
                    s2 += 2;
                    i += 2;
                }
            }
#else
            while (i < m && *name) {
                *s2 = *name;
                name++;
                s2++;
                i++;
            }
#endif
            s1 += 2;
        }
        else if (s1[0] == '#' && s1[1] == '1') {
            char* name = saveData->plRealName;
#ifdef VERSION_JP
            while (i < m && *name) {
                s2[0] = name[0];
                s2[1] = name[1];
                name += 2;
                s2 += 2;
                i++;
            }
#elif defined(VERSION_KR)
            while (i < m && *name != 0) {
                if (*name >= 0x20 && *name < 0x80) {
                    *s2 = *name;
                    name++;
                    s2++;
                    i++;
                }
                else {
                    s2[0] = name[0];
                    s2[1] = name[1];
                    name += 2;
                    s2 += 2;
                    i += 2;
                }
            }
#else
            while (i < m && *name) {
                *s2 = *name;
                name++;
                s2++;
                i++;
            }
#endif
            s1 += 2;
        }

#ifdef VERSION_JP
        else if (s1[0] == 0) {
            s2[0] = 0x81;
            s2[1] = 0x40;
            s2 += 2;
            i++;
        }
        else if (s1[0] == '#' || s1[0] == '%') {
            s2[0] = s1[0];
            s2[1] = s1[1];
            s2 += 2;
        }
        else if ((unsigned char)s1[0] < 0x80 || ((unsigned char)s1[0] >= 0xA0 && (unsigned char)s1[0] < 0xE0)) {
            s2[0] = 0x81;
            s2[1] = 0xA0;
            s2 += 2;
            s1++;
            i++;
        }
#elif defined(VERSION_KR)
        else if (s1[0] == '#') {
            s2[0] = s1[0];
            s2[1] = s1[1];
            s2 += 2;
            s1 += 2;
        }
        else if (s1[0] >= 0x20 && s1[0] < 0x80) {
            *s2 = *s1;
            s1++;
            s2++;
            i++;
        }
#else
        else if (s1[0] == 0) {
            *s2 = ' ';
            s2++;
            i++;
        }

#ifdef VERSION_PAL
        else if (s1[0] == '\\' && s1[1] == '0') {
            *s2 = ' ';
            s2++;
            s1 += 2;
            i++;
        }
#endif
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

#ifdef VERSION_PAL
        else if ((unsigned char)s1[0] >= 0x20 && !ccIsExtendedCode(((unsigned char)s1[0] << 8) | (unsigned char)s1[1])) {
            *s2 = *s1;
            s2++;
            s1++;
            i++;
        }
#else
        else if (s1[0] >= 0x20 && s1[0] < 0x80) {
            *s2 = *s1;
            s2++;
            s1++;
            i++;
        }
#endif
#endif
        else {
#ifdef VERSION_JP
            s2[0] = s1[0];
            s2[1] = s1[1];
            s1 += 2;
            s2 += 2;
            i++;
#elif defined(VERSION_KR)
            s2[0] = s1[0];
            s2[1] = s1[1];
            s1 += 2;
            s2 += 2;
            i += 2;
#else
            unsigned int code;
            code = ccGetExtendedCode(((unsigned char)s1[0] << 8) | (unsigned char)s1[1]);
#ifdef VERSION_PAL
            int ext = ccIsExtendedCode(((unsigned char)s1[0] << 8) | (unsigned char)s1[1]);
            if ((unsigned char)(code >> 8) == 0x25 && ext == 1) {
#else
            if ((unsigned char)(code >> 8) == 0x25) {
#endif
                s2[0] = code >> 8;
                s2[1] = code;
                s2 += 2;
                s1 += 2;
                i++;
            }
            else {
                *s2 = '_';
                s2++;
                s1++;
                i++;
            }
#endif
        }
    }
    *s2 = 0;
    strcat(s0, str);
}

int ccKanjiStrlen(char* m)
{
    int i;
#ifdef VERSION_PAL
    char* end;
#endif
    i = 0;
#ifdef VERSION_PAL
    end = m + strlen(m);
#endif
    for (;;) {
#ifdef VERSION_JP
        if (*m == 0) {
            break;
        }
        else if (*m == '#') {
            if (m[1] == '0') {
                char* name = PlName();
                i += ccKanjiStrlen(name);
            }
            else if (m[1] == '1') {
                char* name = PlRealName();
                i += ccKanjiStrlen(name);
            }

            m += 2;
        }
        else if (*m == '%') {
            int afi;
            if (m[1] >= '0' && m[1] <= '9') {
                afi = m[1] - '0';
            }
            else if (m[1] >= 'A' && m[1] <= 'Z') {
                afi = m[1] - 'A' + 10;
            }
            else if (m[1] >= 'a' && m[1] <= 'z') {
                afi = m[1] - 'a' + 36;
            }
            else {
                m += 2;
                continue;
            }
            i += extendedFont[afi * 6];
            m += 2;
        }
        else if ((unsigned char)*m < 0x80 || ((unsigned char)*m >= 0xA0 && (unsigned char)*m < 0xE0)) {
            m++;
        }
#elif defined(VERSION_KR)
        if (*m == 0 || (m[0] == '\\' && m[1] == '0')) {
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
        else if ((unsigned char)*m >= 0x20 && (unsigned char)*m < 0x7F) {
            m++;
            i++;
        }
#elif defined(VERSION_PAL)
        if (*m == 0) {
            break;
        }
        if (!(m <= end)) {
            break;
        }
        if (m[0] == '\\' && m[1] == '0') {
            break;
        }
        if (*m == '#') {
            if (m[1] == '0') {
                char* name = PlName();
                i += ccKanjiStrlen(name);
            }
            else if (m[1] == '1') {
                char* name = PlRealName();
                i += ccKanjiStrlen(name);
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
                i++;
            }
        }
        else if ((unsigned char)m[0] >= 0x20 && !ccIsExtendedCode(((unsigned char)m[0] << 8) | (unsigned char)m[1])) {
            m++;
            i++;
        }
#else
        if (*m == 0) {
            break;
        }
        else if (*m == '#') {
            if (m[1] == '0') {
                char* name = PlName();
                i += ccKanjiStrlen(name);
            }
            else if (m[1] == '1') {
                char* name = PlRealName();
                i += ccKanjiStrlen(name);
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
#endif
        else {
#ifdef VERSION_JP
            m += 2;
            i++;
#elif defined(VERSION_KR)
            m += 2;
            i += 2;
#else
            unsigned int code = ccGetExtendedCode(((unsigned char)m[0] << 8) | (unsigned char)m[1]);
            if ((unsigned char)(code >> 8) == 0x25) {
                m += 2;
                i++;
            }
            else {
                m++;
                i++;
            }
#endif
        }
    }
    return i;
}

#ifndef VERSION_JP
int ccKanjiStrWidth(char* m, int kt)
{
    int i;
#ifdef VERSION_PAL
    char* end;
#endif
    i = 0;
#ifdef VERSION_PAL
    end = m + strlen(m);
#endif
    for (;;) {
#ifdef VERSION_KR
        if (*m == 0 || (m[0] == '\\' && m[1] == '0')) {
            break;
        }
        else if (*m >= 0x20 && *m < 0x80) {
            if (*m == '#') {
                if (m[1] == '0') {
                    i += ccKanjiStrWidth(PlName(), kt);
                }
                else if (m[1] == '1') {
                    i += ccKanjiStrWidth(PlRealName(), kt);
                }
                m += 2;
            }
            else {
                m++;
                if (kt == 0) {
                    i += 7;
                }
                else {
                    i += 10;
                }
            }
        }
#else
        if (*m == 0) {
            break;
        }

#ifdef VERSION_PAL
        if (!(m <= end)) {
            break;
        }
        if (m[0] == '\\' && m[1] == '0') {
            break;
        }
        if (*m == '#') {
#else
        else if (*m == '#') {
#endif
            if (m[1] == '0') {
                char* name = PlName();
                i += ccKanjiStrWidth(name, kt);
            }
            else if (m[1] == '1') {
                char* name = PlRealName();
                i += ccKanjiStrWidth(name, kt);
            }

            m += 2;
        }
        else if (*m == '%') {
            if (kt == 1) {
                i += 8;
            }
            else if (kt == 0) {
                if (m[1] >= '0' && m[1] <= '9') {
#ifdef VERSION_PAL
                    i += 8 - englishFontOfsS[m[1] + 0xB0];
#else
                    i += 8 - englishFontOfsS[m[1] + 0x2F];
#endif
                }
                else if (m[1] >= 'A' && m[1] <= 'Z') {
#ifdef VERSION_PAL
                    i += 8 - englishFontOfsS[m[1] + 0xA9];
#else
                    i += 8 - englishFontOfsS[m[1] + 0x28];
#endif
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
#ifdef VERSION_PAL
                    i += 12 - englishFontOfsL[m[1] + 0xB0];
#else
                    i += 12 - englishFontOfsL[m[1] + 0x2F];
#endif
                }
                else if (m[1] >= 'A' && m[1] <= 'Z') {
#ifdef VERSION_PAL
                    i += 12 - englishFontOfsL[m[1] + 0xA9];
#else
                    i += 12 - englishFontOfsL[m[1] + 0x28];
#endif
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

#ifdef VERSION_PAL
        else if ((unsigned char)m[0] >= 0x20 && !ccIsExtendedCode(((unsigned char)m[0] << 8) | (unsigned char)m[1])) {
            unsigned char* glyph = (unsigned char*)m;
            int code = *glyph - 0x20;
            if (*glyph >= 0xA1 && *glyph < 0xB0) {
                code--;
            }
            if (kt == 1) {
                i += 8;
            }
            else if (kt == 0) {
                i += 8 - englishFontOfsS[code];
            }
            else if (kt == 3) {
                i += 12;
            }
            else {
                i += 12 - englishFontOfsL[code];
            }
            m++;
        }
#else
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
#endif
#endif
        else {
#ifdef VERSION_KR
            m += 2;
            if (kt == 0) {
                i += 14;
            }
#else
            unsigned int code = ccGetExtendedCode(((unsigned char)m[0] << 8) | (unsigned char)m[1]);
            if ((unsigned char)(code >> 8) == 0x25) {
                if (kt == 1) {
                    i += 8;
                }
                else if (kt == 0) {
                    if ((code & 0xFF) >= '0' && (code & 0xFF) <= '9') {
#ifdef VERSION_PAL
                        i += 8 - englishFontOfsS[(code & 0xFF) + 0xB0];
#else
                        i += 8 - englishFontOfsS[(code & 0xFF) + 0x2F];
#endif
                    }
                    else if (m[1] >= 'A' && m[1] <= 'Z') {
#ifdef VERSION_PAL
                        i += 8 - englishFontOfsS[(unsigned char)code + 0xA9];
#else
                        i += 8 - englishFontOfsS[(unsigned char)code + 0x28];
#endif
                    }
                }
                else if (kt == 3) {
                    i += 12;
                }
                else {
                    if ((code & 0xFF) >= '0' && (code & 0xFF) <= '9') {
#ifdef VERSION_PAL
                        i += 12 - englishFontOfsL[(code & 0xFF) + 0xB0];
#else
                        i += 12 - englishFontOfsL[(code & 0xFF) + 0x2F];
#endif
                    }
                    else if (m[1] >= 'A' && m[1] <= 'Z') {
#ifdef VERSION_PAL
                        i += 12 - englishFontOfsL[(unsigned char)code + 0xA9];
#else
                        i += 12 - englishFontOfsL[(unsigned char)code + 0x28];
#endif
                    }
                }
                m += 2;
            }
#endif
            else {
#ifdef VERSION_KR
                i += 20;
#else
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
#endif
            }
        }
    }
    return i;
}
#endif

char* ccKanjiStrSeparate(char* m, int n)
{
    int i;
#ifdef VERSION_PAL
    strlen(m);
#endif

    for (i = 0; i < n; i++) {
        for (;;) {
            if (*m == 0) {
                m++;
                break;
            }

#ifdef VERSION_PAL
            else if (m[0] == '\\' && m[1] == '0') {
                m += 2;
                break;
            }
            else if (ccIsExtendedCode(((unsigned char)m[0] << 8) | (unsigned char)m[1]) == 1) {
                m += 2;
            }
#else
#ifdef VERSION_KR
            else if (*m == '\\' && m[1] == '0') {
                m += 2;
                break;
            }
#endif
            else if (*m >= 0x20 && *m < 0x80) {
                m++;
            }
#endif
            else {
#ifdef VERSION_PAL
                m++;
#else
                m += 2;
#endif
            }
        }
    }
    return m;
}

char* dec2sjis(int num, char* sj, int clm, int ctrl)
{
    char* ret = sj;
    char n[16];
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
#ifdef VERSION_JP
                *sj++ = 0x82;
                *sj++ = n[i] + 0x4F;
#elif defined(VERSION_KR)
                *sj++ = 0xA3;
                *sj++ = (char)n[i] + 0xB0;
#elif defined(VERSION_PAL)
                *sj++ = (char)n[i] + '0';
#else
                *sj++ = n[i] + '0';
#endif
                ctrl = 2;
            }
            else if ((ctrl == 0 && i == 15) || (n[i] == 0 && i == 15)) {
#ifdef VERSION_JP
                *sj++ = 0x82;
                *sj++ = 0x4F;
#elif defined(VERSION_KR)
                *sj++ = 0xA3;
                *sj++ = 0xB0;
#else
                *sj++ = '0';
#endif
            }
            else if (ctrl == 1) {
#ifdef VERSION_JP
                *sj++ = 0x81;
                *sj++ = 0x40;
#elif defined(VERSION_KR)
                *sj++ = 0xA1;
                *sj++ = 0xA1;
#else
                *sj++ = ' ';
#endif
            }
        }
    }
    *sj = 0;
    return ret;
}

int sjis2dec(char* sj)
{
#if defined(VERSION_JP) || defined(VERSION_KR)
    unsigned int code;
#endif
    int num;

#ifdef VERSION_JP
    code = (unsigned char)sj[0] << 8;
    code += sj[1];
    if (code < 0x824F || code > 0x8258) {
        return -1;
    }

    code = (unsigned char)sj[2] << 8;
    code += sj[3];
    if (code < 0x824F || code > 0x8258) {
        return -1;
    }
    num = ((char)sj[1] - 0x4F) * 10;
    num += (char)sj[3] - 0x4F;
#elif defined(VERSION_KR)
    code = (unsigned char)sj[0] << 8;
    code |= (unsigned char)sj[1];
    if (code < 0xA3B0 || code > 0xA3B9) {
        return -1;
    }

    code = (unsigned char)sj[2] << 8;
    code |= (unsigned char)sj[3];
    if (code < 0xA3B0 || code > 0xA3B9) {
        return -1;
    }
    num = ((unsigned char)sj[1] - 0xB0) * 10;
    num += (unsigned char)sj[3] - 0xB0;
#else
    if (sj[0] < '0' || sj[0] > '9') {
        return -1;
    }

    if (sj[1] < '0' || sj[1] > '9') {
        return -1;
    }

    num = (sj[0] - '0') * 10;
    num += sj[1] - '0';
#endif
    return num;
}

// Unused
static char* a2sTbl;
