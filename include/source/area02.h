#ifndef AREA02_H
#define AREA02_H

#include "libvu0.h"
#include "source/eventarea.h"

class ccEff;

class EVENTAREA02 : public EVENTAREA {
public:
    /* 0x06C */ ccEff* LensFlare[6];
    /* 0x084 */ ccStream* effccs;
    /* 0x088 */ int blk;
    /* 0x08C */ ccAnm* revAnm;

    EVENTAREA02();
    ~EVENTAREA02();
    void ChangeBlock(int block);
    void DrawLensFlare();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
}; /* size 0x090 */

#endif
