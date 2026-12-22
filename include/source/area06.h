#ifndef AREA06_H
#define AREA06_H

#include "libvu0.h"
#include "source/eventarea.h"

class CLOUD;
class ccEff;

class EVENTAREA06 : public EVENTAREA {
public:
    /* 0x06C */ int dirc;
    /* 0x070 */ sceVu0FVECTOR pos;
    /* 0x080 */ int anmFlag;
    /* 0x084 */ int cloudFlag;
    /* 0x088 */ int blk;
    /* 0x08C */ ccEff* LensFlare[6];
    /* 0x0A4 */ CLOUD* cloud[25];
    /* 0x108 */ ccStream* effccs;

    EVENTAREA06();
    ~EVENTAREA06();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
}; /* size 0x110 */

#endif
