// Map entry objects (source/entctrl.cpp). Layouts from the game's DWARF info
// (docs/dwarf/source/entctrl.h).
#ifndef ENTCTRL_H
#define ENTCTRL_H

#include "source/common.h"

class ccAnm;
class ccClump;
class ccStream;

class ccEntryParam {  // size 0x60
public:
    /* 0x00 */ sceVu0FVECTOR pos;
    /* 0x10 */ sceVu0FVECTOR dirc;
    /* 0x20 */ int type;
    /* 0x24 */ int id;
    /* 0x28 */ int area;
    /* 0x2C */ int areaNum;
    /* 0x30 */ int floor;
    /* 0x34 */ int block;
    /* 0x38 */ int x;
    /* 0x3C */ int y;
    /* 0x40 */ int entRoot;
    /* 0x44 */ int land;
    /* 0x48 */ int param[4];
};

class ccEntryObj : public ccChar {  // size 0x1d0
public:
    /* 0xE0 */ unsigned char objFlag : 1;
    /* 0xE0 */ unsigned char initFlag : 1;
    /* 0xE0 */ unsigned char freezeFlag : 1;
    /* 0xE0 */ unsigned char affectFlag : 1;
    /* 0xE0 */ unsigned char dispSW : 1;
    /* 0xE0 */ unsigned char destFlag : 1;
    /* 0xE0 */ unsigned char cmndFlag : 1;
    /* 0xE0 */ unsigned char ccs2Flag : 1;
    /* 0xE4 */ float plDist;
    /* 0xE8 */ float plDirc;
    /* 0xEC */ int alpha;
    /* 0xF0 */ signed short fadeFlag;
    /* 0xF2 */ signed short fadeCnt;
    /* 0xF4 */ signed short grotDeg;
    /* 0xF6 */ signed short grotSpd;
    /* 0x100 */ ccEntryParam entParam;
    /* 0x160 */ ccCharHit bodyHit;
    /* 0x1B0 */ char (*anmTbl)[30];
    /* 0x1B4 */ ccStream* ccsc2;
    /* 0x1B8 */ ccClump* clump2;
    /* 0x1BC */ ccAnm* anm2;
    /* 0x1C0 */ ccEntryObj* pre;
    /* 0x1C4 */ ccEntryObj* next;
    /* 0x1C8 */ void (*destFunc)(ccEntryObj*);
    /* 0x1CC */ // vtable pointer

    ccEntryObj();
    ~ccEntryObj();
    virtual void main();
};

#endif
