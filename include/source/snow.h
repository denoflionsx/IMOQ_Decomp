// Weather effects: snow, clouds, lens flares (source/snow.cpp). Only what
// other files use so far.
#ifndef SNOW_H
#define SNOW_H

#include "libvu0.h"

class ccEff;
class ccStream;

class CLOUD {  // size 0x40
public:
    /* 0x00 */ float rot;
    /* 0x04 */ float rotSpeed;
    /* 0x08 */ int type;
    /* 0x0C */ int patNum;
    /* 0x10 */ int speed;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ ccEff* eff;

    CLOUD();
    ~CLOUD();
    void SetPos();
    void Init(ccStream* ccs, int t);
    void Move();
    void Draw();
};
typedef char check_size_CLOUD[sizeof(CLOUD) == 0x40 ? 1 : -1];

class LENSFLARE {  // size 0x18
public:
    /* 0x00 */ ccEff* eff[6];

    LENSFLARE(ccStream* ccs);
    ~LENSFLARE();
    void Draw(ccStream* flare, char* target, int flag);
};
typedef char check_size_LENSFLARE[sizeof(LENSFLARE) == 0x18 ? 1 : -1];

#endif
