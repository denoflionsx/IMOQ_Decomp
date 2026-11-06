// Draw layers (system/syslayer.cpp). Generated from the game's DWARF info by
// tools/dwarf_class.py.
#ifndef SYSLAYER_H
#define SYSLAYER_H

#include "system/sysdl.h"

class _sceDmaTag;
class ccDLSortNode;
class ccTexChunk;
class ccLayer;
class ccView;

class ccDLSort {  // size 0x4
public:
    /* 0x00 */ ccDLSortNode *root;

    ccDLSort();
    void Add(float z, _sceDmaTag* headTag, _sceDmaTag* tailTag);
    static ccDLSortNode* buffTop;
    static ccDLSortNode* buffNow;
    static ccDLSortNode* buffEnd;
};
typedef char check_size_ccDLSort[sizeof(ccDLSort) == 0x4 ? 1 : -1];

class ccLayer {  // size 0x40
public:
    /* 0x00 */ ccLayer *next;
    /* 0x04 */ signed short priority;
    /* 0x06 */ signed char flipFlag;
    /* 0x08 */ ccDrawPacketCtrl packetCtrl;
    /* 0x28 */ ccDLSort sort;
    /* 0x2C */ ccView *view;
    /* 0x30 */ unsigned char viewFlag;
    /* 0x31 */ unsigned char page;
    /* 0x34 */ ccDrawPacket *dl;

    ccLayer();  // inline: system/syslayer_ctor.h
    ccLayer(short pri, ccView* v);  // inline: system/syslayer_ctor.h
    ~ccLayer();
    void Init(short pri, ccView* v);
    void Refresh();
    void OffFlipExcept();
    void OnFlipExcept();
    void Add();
    void Del();
    void MakePacketDrawBuffTrans(ccTexChunk* texChunk);
    static void AddAll(_sceDmaTag* tag);
    static ccLayer* root;
    static ccLayer* active;
} __attribute__((aligned(16)));
typedef char check_size_ccLayer[sizeof(ccLayer) == 0x40 ? 1 : -1];

extern ccLayer sysLayer;

class ccBufferSampling {  // size 0x38
public:
    /* 0x00 */ unsigned long clamp;  // sceGsClamp
    /* 0x08 */ float z;
    /* 0x0C */ float roll;
    /* 0x10 */ float sx;
    /* 0x14 */ float sy;
    /* 0x18 */ float cx;
    /* 0x1C */ float cy;
    /* 0x20 */ float ox;
    /* 0x24 */ float oy;
    /* 0x28 */ unsigned int color;
    /* 0x2C */ unsigned char page;
    /* 0x2D */ unsigned char blend;
    /* 0x2E */ unsigned char texuse;
    /* 0x30 */ signed short tbp;
    /* 0x32 */ signed short tw;
    /* 0x34 */ signed short th;
    /* 0x36 */ signed short psm;

    ccBufferSampling();
    void Init();
    void SetReflex(float scale, float r, unsigned int abgr);
    void SetShade(int blockSize, float zpos, unsigned int abgr);
    void SetShade(int _psm, int fx, int fy, int _tw, int _th, float zpos, unsigned int abgr);
    void MakePacket(ccLayer* layer);
};
typedef char check_size_ccBufferSampling[sizeof(ccBufferSampling) == 0x38 ? 1 : -1];

#endif
