// Characters (source/common.cpp). Layouts from the game's DWARF info
// (docs/dwarf/source/common.h).
#ifndef COMMON_H
#define COMMON_H

#include "libvu0.h"

class ccAnm;
class ccCharBaseParam;
class ccClump;
class ccStream;

class ccCondition {  // size 0x24
public:
    /* 0x00 */ signed short dead;
    /* 0x02 */ signed short hold;
    /* 0x04 */ signed short drainHP;
    /* 0x06 */ signed short drainSP;
    /* 0x08 */ signed short critical;
    /* 0x0A */ signed short dying;
    /* 0x0C */ signed short invincible;
    /* 0x0E */ signed short regeneSP;
    /* 0x10 */ signed short curse;
    /* 0x12 */ signed short sleep;
    /* 0x14 */ signed short confusion;
    /* 0x16 */ signed short charm;
    /* 0x18 */ signed short regeneHP;
    /* 0x1A */ signed short poison;
    /* 0x1C */ signed short paralysis;
    /* 0x1E */ signed short speed;
    /* 0x20 */ float speedValue;
};

class ccChar {  // size 0xe0
public:
    /* 0x00 */ ccCharBaseParam* base;
    /* 0x04 */ void* personality;
    /* 0x08 */ ccCondition condition;
    /* 0x2C */ void* conditionEffect;
    /* 0x30 */ int conditionNum;
    /* 0x40 */ sceVu0FVECTOR pos;
    /* 0x50 */ sceVu0FVECTOR posP;
    /* 0x60 */ sceVu0FVECTOR dirc;
    /* 0x70 */ signed short HP;
    /* 0x72 */ signed short SP;
    /* 0x74 */ signed short maxHP;
    /* 0x76 */ signed short maxSP;
    /* 0x78 */ ccChar* targetChar;
    /* 0x7C */ signed short skillID;
    /* 0x7E */ signed short skillStatus;
    /* 0x80 */ int hitAttribute;
    /* 0x84 */ unsigned char hitFlip;
    /* 0x88 */ float transparency;
    /* 0x8C */ float setTransparency;
    /* 0x90 */ int transDist;
    /* 0x94 */ void (*affectFunc)(ccChar*);
    /* 0x98 */ ccChar* affectPerson;
    /* 0x9C */ signed short affectType;
    /* 0x9E */ signed short affectParam[3];
    /* 0xA4 */ signed short affectHoldNest;
    /* 0xA6 */ signed short affectColorFix;
    /* 0xA8 */ signed short affectColorCnt;
    /* 0xAA */ signed short affectColorRate;
    /* 0xAC */ unsigned int affectColor;
    /* 0xB0 */ int affectMask;
    /* 0xB4 */ signed short conditionColorCnt;
    /* 0xB6 */ signed short conditionColorRate;
    /* 0xB8 */ unsigned int conditionColor;
    /* 0xBC */ ccChar* cmndLink;
    /* 0xC0 */ ccChar* cmndSort;
    /* 0xC4 */ float cmndDist;
    /* 0xC8 */ float cmndDirc;
    /* 0xCC */ ccStream* ccsc;
    /* 0xD0 */ ccClump* clump;
    /* 0xD4 */ ccAnm* anm;

    ccChar();
};

class ccCharHit {  // size 0x50
public:
    /* 0x00 */ int hitSW;
    /* 0x04 */ int mask;
    /* 0x08 */ int mask2;
    /* 0x0C */ int type;
    /* 0x10 */ ccCharHit* next;
    /* 0x14 */ float radius;
    /* 0x18 */ float height;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ sceVu0FVECTOR offset;
    /* 0x40 */ unsigned int attlibute;
};

#endif
