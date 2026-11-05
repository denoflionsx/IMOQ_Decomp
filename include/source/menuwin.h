// Menu windows and screen noise (source/menuwin.cpp). Generated from the
// game's DWARF info by tools/dwarf_class.py.
#ifndef MENUWIN_H
#define MENUWIN_H

#include "system/sprite.h"

class ccBufferReverce;
class ccBufferSampling;
class ccLayer;
class ccRasterNoizeMenuSDM;

class ccNoiz {  // size 0x20
public:
    /* 0x00 */ int cntRn;
    /* 0x04 */ int cntBs;
    /* 0x08 */ int cntBsRem;
    /* 0x0C */ int cntBr;
    /* 0x10 */ ccLayer* noizLayer;
    /* 0x14 */ ccRasterNoizeMenuSDM* raster;
    /* 0x18 */ ccBufferSampling* bsample;
    /* 0x1C */ ccBufferReverce* breverse;

    ccNoiz();
    ~ccNoiz();
    void Draw();
    void SetNoizBr(int br);
    void SetNoizBs(int bs);
    void SetNoizRn(int rn);
};
typedef char check_size_ccNoiz[sizeof(ccNoiz) == 0x20 ? 1 : -1];

class ccMenuWindow : public ccSprite {  // size 0x1b0
public:
    /* 0x0D0 */ signed short cursolSelNum;
    /* 0x0D2 */ signed short cursolIndex;
    /* 0x0D4 */ signed short cursolAlpha[12];
    /* 0x0EC */ float cursolW[12];
    /* 0x11C */ float cursolX[12];
    /* 0x14C */ float cursolY[12];
    /* 0x17C */ float wingX[6];
    /* 0x194 */ float wingY[6];
    /* 0x1AC */ signed short pageCursolAlpha;
    /* 0x1AE */ signed short pageCursolAlphaCnt;

    ccMenuWindow();
    void InitCursol(int n);
    void DispSelectCursol(float x, float y, int w, int n, int a, int c);
    void SetType(int t);
    void DispLine(int x, int y, char* s);
    void DispSquare(int w, int h, char* s);
    void DispSquareName(int w, int h);
    void DispPageCursol(int t);
};
typedef char check_size_ccMenuWindow[sizeof(ccMenuWindow) == 0x1b0 ? 1 : -1];

#endif
