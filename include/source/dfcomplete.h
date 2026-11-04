// The "data drain complete" banner (source/dfcomplete.cpp). Generated from the
// game's DWARF info by tools/dwarf_class.py.
#ifndef DFCOMPLETE_H
#define DFCOMPLETE_H

class ccLayer;
class ccSprite;
class ccTscb;

class ccDfComp {  // size 0x2c
public:
    /* 0x00 */ signed short m_Mode;
    /* 0x04 */ int m_n0;
    /* 0x08 */ int m_n1;
    /* 0x0C */ int m_n2;
    /* 0x10 */ float m_scale;
    /* 0x14 */ int m_Sy;
    /* 0x18 */ int m_Sx;
    /* 0x1C */ float m_Y;
    /* 0x20 */ float m_X;
    /* 0x24 */ ccSprite *m_dfInfo;
    /* 0x28 */ ccLayer *m_layer;

    ccDfComp() { Clear(); }
    int Main();
    void Clear();
    void Init();
    void Delete();
};
typedef char check_size_ccDfComp[sizeof(ccDfComp) == 0x2c ? 1 : -1];

void ccThDfComp(ccTscb* tscb);

#endif
