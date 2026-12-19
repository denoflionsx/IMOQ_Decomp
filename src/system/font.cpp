#line 2 "D:\\usr\\RpgUS\\prog\\system\\font.cpp"
#include "string.h"
#include "source/ccSaveData.h"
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
// Large event font, loaded from KFED.BIN and KFAED.BIN
void* kfed;
void* kfaed;
static char fontTempStr[128];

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
static short extendedFont[118][6] = {
    { 1, 0, -1, -1, -1, -1 }, { 1, 1, -1, -1, -1, -1 }, { 1, 2, -1, -1, -1, -1 }, { 1, 3, -1, -1, -1, -1 },
    { 1, 4, -1, -1, -1, -1 }, { 2, 5, 6, -1, -1, -1 }, { 3, 7, 8, 9, -1, -1 }, { 3, 10, 11, 12, -1, -1 },
    { 4, 13, 14, 15, 16, -1 }, { 4, 17, 18, 19, 20, -1 }, { 5, 21, 22, 23, 24, 25 }, { 3, 26, 27, 28, -1, -1 },
    { 4, 29, 30, 31, 32, -1 }, { 4, 33, 34, 35, 36, -1 }, { 3, 37, 38, 39, -1, -1 }, { 3, 40, 41, 42, -1, -1 },
    { 5, 43, 44, 45, 46, 47 }, { 4, 48, 49, 50, 51, -1 }, { 5, 52, 53, 54, 55, 56 }, { 3, 57, 58, 59, -1, -1 },
    { 2, 60, 61, -1, -1, -1 }, { 3, 62, 63, 64, -1, -1 }, { 3, 65, 66, 67, -1, -1 }, { 3, 68, 69, 70, -1, -1 },
    { 2, 71, 72, -1, -1, -1 }, { 3, 73, 74, 75, -1, -1 }, { 1, 76, -1, -1, -1, -1 }, { 1, 77, -1, -1, -1, -1 },
    { 1, 78, -1, -1, -1, -1 }, { 1, 79, -1, -1, -1, -1 }, { 1, 80, -1, -1, -1, -1 }, { 1, 81, -1, -1, -1, -1 },
    { 1, 82, -1, -1, -1, -1 }, { 1, 83, -1, -1, -1, -1 }, { 1, 84, -1, -1, -1, -1 }, { 1, 85, -1, -1, -1, -1 },
    { 1, 86, -1, -1, -1, -1 }, { 1, 87, -1, -1, -1, -1 }, { 1, 88, -1, -1, -1, -1 }, { 1, 89, -1, -1, -1, -1 },
    { 1, 90, -1, -1, -1, -1 }, { 1, 91, -1, -1, -1, -1 }, { 1, 92, -1, -1, -1, -1 }, { 1, 93, -1, -1, -1, -1 },
    { 1, 94, -1, -1, -1, -1 }, { 1, 95, -1, -1, -1, -1 }, { 1, 96, -1, -1, -1, -1 }, { 1, 97, -1, -1, -1, -1 },
    { 1, 98, -1, -1, -1, -1 }, { 1, 99, -1, -1, -1, -1 }, { 1, 100, -1, -1, -1, -1 }, { 1, 101, -1, -1, -1, -1 },
    { 1, 102, -1, -1, -1, -1 }, { 1, 103, -1, -1, -1, -1 }, { 1, 104, -1, -1, -1, -1 }, { 1, 105, -1, -1, -1, -1 },
    { 1, 106, -1, -1, -1, -1 }, { 1, 107, -1, -1, -1, -1 }, { 1, 108, -1, -1, -1, -1 }, { 1, 109, -1, -1, -1, -1 },
    { 1, 110, -1, -1, -1, -1 }, { 1, 111, -1, -1, -1, -1 }, { 1, 112, -1, -1, -1, -1 }, { 1, 113, -1, -1, -1, -1 },
    { 1, 114, -1, -1, -1, -1 }, { 1, 115, -1, -1, -1, -1 }, { 1, 116, -1, -1, -1, -1 }, { 1, 117, -1, -1, -1, -1 },
    { 1, 118, -1, -1, -1, -1 }, { 1, 119, -1, -1, -1, -1 }, { 1, 120, -1, -1, -1, -1 }, { 1, 121, -1, -1, -1, -1 },
    { 1, 122, -1, -1, -1, -1 }, { 1, 123, -1, -1, -1, -1 }, { 1, 124, -1, -1, -1, -1 }, { 1, 125, -1, -1, -1, -1 },
    { 1, 126, -1, -1, -1, -1 }, { 1, 127, -1, -1, -1, -1 }, { 1, 128, -1, -1, -1, -1 }, { 1, 129, -1, -1, -1, -1 },
    { 1, 130, -1, -1, -1, -1 }, { 1, 131, -1, -1, -1, -1 }, { 1, 132, -1, -1, -1, -1 }, { 1, 133, -1, -1, -1, -1 },
    { 1, 134, -1, -1, -1, -1 }, { 1, 135, -1, -1, -1, -1 }, { 1, 136, -1, -1, -1, -1 }, { 1, 137, -1, -1, -1, -1 },
    { 1, 138, -1, -1, -1, -1 }, { 1, 139, -1, -1, -1, -1 }, { 1, 140, -1, -1, -1, -1 }, { 1, 141, -1, -1, -1, -1 },
    { 1, 142, -1, -1, -1, -1 }, { 1, 143, -1, -1, -1, -1 }, { 1, 144, -1, -1, -1, -1 }, { 1, 145, -1, -1, -1, -1 },
    { 1, 146, -1, -1, -1, -1 }, { 1, 147, -1, -1, -1, -1 }, { 1, 148, -1, -1, -1, -1 }, { 1, 149, -1, -1, -1, -1 },
    { 1, 150, -1, -1, -1, -1 }, { 1, 151, -1, -1, -1, -1 }, { 1, 152, -1, -1, -1, -1 }, { 1, 153, -1, -1, -1, -1 },
    { 1, 154, -1, -1, -1, -1 }, { 1, 155, -1, -1, -1, -1 }, { 1, 156, -1, -1, -1, -1 }, { 1, 157, -1, -1, -1, -1 },
    { 1, 158, -1, -1, -1, -1 }, { 1, 159, -1, -1, -1, -1 }, { 1, 160, -1, -1, -1, -1 }, { 1, 161, -1, -1, -1, -1 },
    { 1, 162, -1, -1, -1, -1 }, { 1, 163, -1, -1, -1, -1 }, { 1, 164, -1, -1, -1, -1 }, { 1, 165, -1, -1, -1, -1 },
    { 1, 166, -1, -1, -1, -1 }, { 1, 167, -1, -1, -1, -1 },
};

extern char kf14x16[];
extern char kfa14x16[];
extern char kf20x20[];
extern char kfa20x20[];

void ccKanji::Extract(char* str)
{
    class S {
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
        int ex; /* 0x40 */
        int exn;
    };
    S* s;
    unsigned char* img;
    texAdrsIndex++;
    texAdrsIndex &= 1;
    biT->SetDataAdrs(texAdrs[texAdrsIndex]);

    s = (S*)ccSpadAlloc(sizeof(S));

    s->tw = 1 << tex0.TW;
    s->th = 1 << tex0.TH;
    s->c = 0;
    s->l = 0;
    s->col = 0;
    s->ex = 0;
    s->exn = 0;

    clm = 0;

    if (kt == 0) {
        s->clm = s->tw / 14;
        s->line = s->th / 16;
    }
    else {
        s->clm = s->tw / 20;
        s->line = s->th / 20;
    }
    s->tw /= 2;
    for (;;) {
        if (*str == 0) {
            break;
        }
        s->hi = str[0] & 0xFF;
        s->lo = str[1] & 0xFF;

        s->hi = ccGetExtendedCode((s->hi << 8) | s->lo);
        s->lo = (unsigned char)s->hi;
        s->hi >>= 8;

        if (s->hi == '#') {
            str += 2;
            continue;
        }

        if (s->hi == '%') {
            if (s->exn == 0) {
                if (s->lo >= '0' && s->lo <= '9') {
                    s->ex = s->lo - '0';
                }
                else if (s->lo >= 'A' && s->lo <= 0xAD) {
                    s->ex = s->lo - 'A' + 10;
                }
                else {
                    str += 2;
                    continue;
                }
            }
            s->exn++;
            s->code = extendedFont[0][s->ex * 6 + s->exn];
            if (s->exn >= extendedFont[s->ex][0]) {
                s->exn = 0;
                str += 2;
            }
            if (kt == 0) {
                img = (unsigned char*)kfa14x16;
            }
            else if (kt == 1) {
                img = (unsigned char*)kfa20x20;
            }
            else {
                img = (unsigned char*)kfaed;
            }
        }
        else if ((unsigned char)s->hi < 0x80 || ((unsigned char)s->hi >= 0xA0 && (unsigned char)s->hi < 0xE0)) {
            s->code = 0x60;
            str++;
            if (kt == 0) {
                img = (unsigned char*)kf14x16;
            }
            else if (kt == 1) {
                img = (unsigned char*)kf20x20;
            }
            else {
                img = (unsigned char*)kfed;
            }
        }
        else {
            if (kt == 0) {
                img = (unsigned char*)kf14x16;
            }
            else if (kt == 1) {
                img = (unsigned char*)kf20x20;
            }
            else {
                img = (unsigned char*)kfed;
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
            if (s->code < 0x2121 || s->code > 0x4F53) {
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
        }

        if (kt == 0) {
            s->im = img + (s->code >> 4) * 0x700 + (s->code & 0xF) * 7;
            s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c * 7 + s->tw * ((s->line - s->l) * 16) - s->tw;

            for (int i = 0; i < 16; i++) {
                for (int j = 0; j < 7; j++) {
                    s->s0 = s->im[j];
                    s->tx[j] = s->s0;
                }
                s->tx -= s->tw;
                s->im += 0x70;
            }
        }
        else {
            s->im = img + (s->code >> 4) * 0xC80 + (s->code & 0xF) * 10;
            s->tx = (unsigned char*)texAdrs[texAdrsIndex] + s->c * 10 + s->tw * 8 + s->tw * ((s->line - s->l) * 20) - s->tw;

            for (int i = 0; i < 20; i++) {
                for (int j = 0; j < 10; j++) {
                    s->s0 = s->im[j];
                    s->tx[j] = s->s0;
                }
                s->tx -= s->tw;
                s->im += 0xA0;
            }
        }

        clm++;
        s->c++;
        if (s->c >= s->clm) {
            s->c = 0;
            s->l++;
            if (s->l < s->line) {
                continue;
            }
            break;
        }
    }

    ccSys->spadAdrs = (upointer)s;
}

static inline int LimitGlyphColumns(int columns, const short& maximum)
{
    if (columns < 0 || maximum < columns) {
        columns = maximum;
    }

    return columns;
}

void ccKanji::Disp(char* str, int c, float sx, float sy)
{
    char strn[82];
    int ix;
    int ixn;
    if (c) {
        ix = 0;
        ixn = 0;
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
        strn[ixn] = 0;
        str = strn;

        Extract(str);

        c = LimitGlyphColumns(c, clm);
        int u;
        int v;
        int x;
        int cn;
        int cm;
        int cs;
        int f;
        int exn;
        int ex;
        char ch;
        int alpha;
        // Preserve the packed color across text color commands
        ulong col[2];
        if (kt == 0) {
            u = 14;
            v = 16;
            x = 9;
        }
        else {
            v = u = 20;
            x = 6;
        }

        cn = 0;
        cm = 0;
        cs = 0;
        f = 0;
        exn = 0;
        ex = 0;

        col[0] = color[0][0];
        col[1] = color[0][1];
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
                if (exn == 0) {
                    if (str[1] >= '0' && str[1] <= '9') {
                        ex = str[1] - '0';
                    }
                    else if (str[1] >= 'A' && str[1] <= 'Z') {
                        ex = str[1] - 'A' + 10;
                    }
                    else if (str[1] >= 'a' && str[1] <= 'z') {
                        ex = str[1] - 'a' + 36;
                    }
                    else {
                        str += 2;
                        continue;
                    }
                }
                exn++;
                if (exn >= extendedFont[ex][0]) {
                    exn = 0;
                    str += 2;
                }
                cn++;
                cm++;
                if (cs + cm >= x) {
                    f |= 1;
                }
            }
            else {
                cn++;
                cm++;
                if (cs + cm >= x) {
                    f |= 1;
                }
                str += 2;
            }

            if (f & 1) {
                SetSize(u * cm, v);
                SetTexPos(cs * u, v * ((cn - 1) / x), 1);
                Scale(sx, sy);
                MakePacket(0, 1);

                f &= ~1;
                cs += cm;
                if (cs >= x) {
                    cs = 0;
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
                    color[0][0] = col[0];
                    color[0][1] = col[1];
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

        color[0][0] = col[0];
        color[0][1] = col[1];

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

    if (kt == 0) {
        su = 14;
        sv = 16;
    }
    else {
        sv = su = 20;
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
    return k;
}

void ccKanjiStrcat(char* s0, char* s1, int m)
{
    char str[51];
    char* s2;
    int i;
    s2 = str;
    i = 0;
    for (;;) {
        if (i >= m) {
            break;
        }

        if (s1 == 0) {
            s2[0] = 0x81;
            s2[1] = 0x40;
            s2 += 2;
            i++;
        }
        else if (s1[0] == '#' && s1[1] == '0') {
            char* name = saveData->plName;
            while (i < m && *name) {
                s2[0] = name[0];
                s2[1] = name[1];
                name += 2;
                s2 += 2;
                i++;
            }
            s1 += 2;
        }
        else if (s1[0] == '#' && s1[1] == '1') {
            char* name = saveData->plRealName;
            while (i < m && *name) {
                s2[0] = name[0];
                s2[1] = name[1];
                name += 2;
                s2 += 2;
                i++;
            }
            s1 += 2;
        }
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
        else {
            s2[0] = s1[0];
            s2[1] = s1[1];
            s1 += 2;
            s2 += 2;
            i++;
        }
    }
    *s2 = 0;
    strcat(s0, str);
}

int ccKanjiStrlen(char* m)
{
    int i;
    i = 0;
    for (;;) {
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
            int ex;
            if (m[1] >= '0' && m[1] <= '9') {
                ex = m[1] - '0';
            }
            else if (m[1] >= 'A' && m[1] <= 'Z') {
                ex = m[1] - 'A' + 10;
            }
            else if (m[1] >= 'a' && m[1] <= 'z') {
                ex = m[1] - 'a' + 36;
            }
            else {
                m += 2;
                continue;
            }
            i += extendedFont[ex][0];
            m += 2;
        }
        else if ((unsigned char)*m < 0x80 || ((unsigned char)*m >= 0xA0 && (unsigned char)*m < 0xE0)) {
            m++;
        }
        else {
            m += 2;
            i++;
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
            else if (*m >= 0x20 && *m < 0x80) {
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
                *sj++ = 0x82;
                *sj++ = n[i] + 0x4F;
                ctrl = 2;
            }
            else if ((ctrl == 0 && i == 15) || (n[i] == 0 && i == 15)) {
                *sj++ = 0x82;
                *sj++ = 0x4F;
            }
            else if (ctrl == 1) {
                *sj++ = 0x81;
                *sj++ = 0x40;
            }
        }
    }
    *sj = 0;
    return ret;
}

int sjis2dec(char* sj)
{
    unsigned int code;
    int num;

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
    return num;
}

// Unused
static char* a2sTbl;
