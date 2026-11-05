// Weather effects: snow, clouds, lens flares and leaves (source/snow.cpp).
#ifndef SNOW_H
#define SNOW_H

#include "libvu0.h"

class ccEff;
class ccModel;
class ccStream;

class SNOW {  // size 0x50
public:
    /* 0x00 */ int life;
    /* 0x04 */ int type;
    /* 0x08 */ int cnt;
    /* 0x0C */ float range;
    /* 0x10 */ float speed;
    /* 0x14 */ ccEff* eff;
    /* 0x20 */ sceVu0FVECTOR basePos;
    /* 0x30 */ sceVu0FVECTOR pos;
    /* 0x40 */ sceVu0FVECTOR direc;

    SNOW(ccStream* ccs, int tp);
    SNOW(ccStream* ccs, float* base);
    ~SNOW();
    void Move();
    void Draw();
};
typedef char check_size_SNOW[sizeof(SNOW) == 0x50 ? 1 : -1];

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

class LEAF {  // size 0x50
public:
    /* 0x00 */ int life;
    /* 0x04 */ int cnt;
    /* 0x08 */ float range;
    /* 0x0C */ float speed;
    /* 0x10 */ float rollspeed;
    /* 0x14 */ float roll;
    /* 0x18 */ float pitch;
    /* 0x1C */ ccModel* model;
    /* 0x20 */ sceVu0FVECTOR base;
    /* 0x30 */ sceVu0FVECTOR pos;
    /* 0x40 */ sceVu0FVECTOR direc;

    LEAF(ccStream* ccs, float* p);
    ~LEAF();
    void Draw();
    void Move();
};
typedef char check_size_LEAF[sizeof(LEAF) == 0x50 ? 1 : -1];

#endif
