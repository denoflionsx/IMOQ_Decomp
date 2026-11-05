// Collision results and checks (system/libhit.cpp). Generated from the game's
// DWARF info by tools/dwarf_class.py.
#ifndef LIBHIT_H
#define LIBHIT_H

#include "libvu0.h"

class HIT_MODEL;
class ccModelHit;

class HIT_FACE {  // size 0x20
public:
    /* 0x00 */ int objectNum;
    /* 0x04 */ int polygonNum;
    /* 0x08 */ unsigned int attlibute;
    /* 0x10 */ sceVu0FVECTOR nv;
};
typedef char check_size_HIT_FACE[sizeof(HIT_FACE) == 0x20 ? 1 : -1];

class HIT_RESULT {  // size 0x60
public:
    /* 0x00 */ sceVu0FVECTOR cp;
    /* 0x10 */ sceVu0FVECTOR nv;
    /* 0x20 */ float dist;
    /* 0x24 */ int step;
    /* 0x28 */ int evFlag;
    /* 0x2C */ int temp;
    /* 0x30 */ ccModelHit *model;
    /* 0x40 */ HIT_FACE face;
};
typedef char check_size_HIT_RESULT[sizeof(HIT_RESULT) == 0x60 ? 1 : -1];

class ccModelHit {  // size 0xa0
public:
    /* 0x00 */ int hitSW;
    /* 0x04 */ ccModelHit *next;
    /* 0x08 */ int type;
    /* 0x0C */ HIT_MODEL *data;
    /* 0x10 */ sceVu0FVECTOR rm[4];
    /* 0x50 */ sceVu0FVECTOR im[4];
    /* 0x90 */ unsigned int hitObjMask;
    /* 0x94 */ signed short sn;
    /* 0x96 */ signed short age;

    ccModelHit();
    ~ccModelHit();
    void HitEnable(int t);
    void HitDisable();
    void MultiplexEntryCheck();
};
typedef char check_size_ccModelHit[sizeof(ccModelHit) == 0xa0 ? 1 : -1];

extern int hitResultNum;
extern HIT_RESULT hitResult[];
extern HIT_RESULT hitResultNearest;

void initHitCheck1();
float ccHitCheckLM2(float* sp, float* ep, unsigned int mask);
float ccHitCheckLM(float* sp, float* ep, unsigned int mask);
float ccModelHitCheckQZ(float* mp, float* pos, float r, unsigned int mask, int f);

#endif
