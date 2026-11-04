// Enemy helpers: box radiance, dust rings (source/enesub.cpp). Generated from
// the game's DWARF info by tools/dwarf_class.py.
#ifndef ENESUB_H
#define ENESUB_H

#include "libvu0.h"

class ccChar;
class ccOmniLight;
class ccPrimPart;
class ccPrimRadInfo;
class cczQW;

class ccPrimPacket {  // size 0x14
public:
    /* 0x00 */ int flip;
    /* 0x04 */ float sortZ;
    /* 0x08 */ int packetNum;
    /* 0x0C */ int packetSize;
    /* 0x10 */ cczQW *packetTop;
};
typedef char check_size_ccPrimPacket[sizeof(ccPrimPacket) == 0x14 ? 1 : -1];

class ccPrimRadiate {  // size 0xa0
public:
    /* 0x00 bit 0 */ unsigned char radFlag : 1;
    /* 0x00 bit 1 */ unsigned char lgtFlag : 1;
    /* 0x02 */ signed short type;
    /* 0x04 */ signed short pnum;
    /* 0x08 */ float center;
    /* 0x0C */ float scale;
    /* 0x10 */ float lscale;
    /* 0x14 */ float angle;
    /* 0x18 */ float bank;
    /* 0x1C */ float alpha;
    /* 0x20 */ float length;
    /* 0x24 */ float width;
    /* 0x28 */ float fzoom;
    /* 0x2C */ float dpLength;
    /* 0x30 */ float dpBank;
    /* 0x34 */ ccChar *user;
    /* 0x38 */ ccPrimRadInfo *info;
    /* 0x3C */ ccPrimPart *part;
    /* 0x40 */ ccPrimPart *partC;
    /* 0x44 */ ccPrimPacket packet;
    /* 0x58 */ ccOmniLight *lgt;
    /* 0x60 */ sceVu0FVECTOR pos;
    /* 0x70 */ sceVu0FVECTOR rot;
    /* 0x80 */ signed short attr;
    /* 0x82 */ signed short life;
    /* 0x84 */ signed short actNum;
    /* 0x86 */ signed short actCnt;
    /* 0x88 */ float param[4];

    ~ccPrimRadiate();
    void main();
};
typedef char check_size_ccPrimRadiate[sizeof(ccPrimRadiate) == 0xa0 ? 1 : -1];

ccPrimRadiate* entryBoxRadiate(ccChar* user);
void ccEnemyEffDustRing(ccChar* chr, float* opos, float scale, float radius, int div, int life, int ptcl);
float ccPiLimit(float rot);

#endif
