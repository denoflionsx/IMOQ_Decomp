#ifndef AREA05_H
#define AREA05_H

#include "libvu0.h"
#include "source/eventarea.h"

class CLOUD;
class LENSFLARE;

class EVENTAREA05 : public EVENTAREA {
public:
    /* 0x06C */ int dirc;
    /* 0x070 */ sceVu0FVECTOR pos;
    /* 0x080 */ int anmFlag;
    /* 0x084 */ int cloudFlag;
    /* 0x088 */ int blk;
    /* 0x08C */ LENSFLARE* lensflare;
    /* 0x090 */ CLOUD* cloud[25];
    /* 0x0F4 */ ccStream* effccs;

    EVENTAREA05();
    ~EVENTAREA05();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
}; /* size 0x100 */

#endif
