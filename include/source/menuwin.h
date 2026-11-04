// Menu windows and screen noise (source/menuwin.cpp). Generated from the
// game's DWARF info by tools/dwarf_class.py.
#ifndef MENUWIN_H
#define MENUWIN_H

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

#endif
