#ifndef MENUWIN_H
#define MENUWIN_H

#include "system/sprite.h"

class ccBufferReverce;
class ccBufferSampling;
class ccLayer;
class ccRasterNoizeMenuSDM;

class ccNoiz {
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
    void SetNoizRn(int rn);
    void SetNoizBs(int bs);
    void SetNoizBr(int br);
    void SetNoiz(int rn, int bs, int br);
    void Draw();
}; /* size 0x20 */
typedef char check_size_ccNoiz[sizeof(ccNoiz) == 0x20 ? 1 : -1];

class ccMenuWindow : public ccSprite {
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
    void InitCursol(int f);
    void DispSelectCursol(float x, float y, int w, int sn, int a, int df);
    void SetType(int t);
    void DispLine(int cn, int len, char* str);
    void DispSquare(int w, int h, char* str);
    void DispSquareName(spointer w, int h);
    void DispSquareTag(int w, int h, int n, int m, int sn);
    void DispSquareW2(int w0, int w1, int h, char* str);
    void DispSquareSB(int w, int h, int n0, int n1, int, char* str);
    void DispScrollBar(int w, int h, int n, int m);
    void DispSlideBar(int w, int now, int m);
    void DispLineH(int h);
    void DispLineV(int v);
    void DispButton(int bn);
    void DispTarget(int sn, int df);
    void DispPageCursol(int f);

    void SetScale(int w, int h)
    {
        sx = w;
        sy = h;
    }
}; /* size 0x1b0 */
typedef char check_size_ccMenuWindow[sizeof(ccMenuWindow) == 0x1b0 ? 1 : -1];

#endif
