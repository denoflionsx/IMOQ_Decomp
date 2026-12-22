#ifndef AREA07_H
#define AREA07_H

#include "libvu0.h"
#include "source/eventarea.h"

class CLOUD;
class LENSFLARE;

class EVENTAREA07 : public EVENTAREA {
public:
    /* 0x06C */ int dirc;
    /* 0x070 */ sceVu0FVECTOR pos;
    /* 0x080 */ int anmFlag;
    /* 0x084 */ int blk;
    /* 0x088 */ LENSFLARE* lensflare;
    /* 0x08C */ CLOUD* cloud[25];
    /* 0x0F0 */ ccStream* effccs;

    EVENTAREA07();
    ~EVENTAREA07();
    void ChangeBlock(int block);
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
}; /* size 0x100 */

#endif
