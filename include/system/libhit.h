// Collision results and checks (system/libhit.cpp). Generated from the game's
// DWARF info by tools/dwarf_class.py.
#ifndef LIBHIT_H
#define LIBHIT_H

#include "libvu0.h"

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

extern int hitResultNum;
extern HIT_RESULT hitResult[];
extern HIT_RESULT hitResultNearest;

void initHitCheck1();
float ccHitCheckLM2(float* sp, float* ep, unsigned int mask);

#endif
