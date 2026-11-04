// Draw layers (system/syslayer.cpp). Generated from the game's DWARF info by
// tools/dwarf_class.py.
#ifndef SYSLAYER_H
#define SYSLAYER_H


class _sceDmaTag;
class ccDLSortNode;
class ccDrawPacket;
class ccDrawPacketGrp;
class ccDrawPacketTag;
class ccLayer;
class ccView;

class ccDrawPacketGrp {  // size 0xc
public:
    /* 0x00 */ ccDrawPacketTag *grpRoot;
    /* 0x04 */ _sceDmaTag *dtag0;
    /* 0x08 */ _sceDmaTag *dtag1;
};
typedef char check_size_ccDrawPacketGrp[sizeof(ccDrawPacketGrp) == 0xc ? 1 : -1];

class ccDrawPacketCtrl {  // size 0x20
public:
    /* 0x00 */ ccDrawPacketGrp *useGrp;
    /* 0x04 */ ccDrawPacketGrp *drawGrp;
    /* 0x08 */ ccDrawPacketGrp grp[2];

    ccDrawPacketCtrl();
    void* GetWork(int size);
};
typedef char check_size_ccDrawPacketCtrl[sizeof(ccDrawPacketCtrl) == 0x20 ? 1 : -1];

class ccDLSort {  // size 0x4
public:
    /* 0x00 */ ccDLSortNode *root;

    ccDLSort();
    void Add(float z, _sceDmaTag* headTag, _sceDmaTag* tailTag);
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

    ccLayer(short pri, ccView* v);  // inline: system/syslayer_ctor.h
    ~ccLayer();
    void Init(short pri, ccView* v);
    static ccLayer* root;
    static ccLayer* active;
} __attribute__((aligned(16)));
typedef char check_size_ccLayer[sizeof(ccLayer) == 0x40 ? 1 : -1];

extern ccLayer sysLayer;

#endif
