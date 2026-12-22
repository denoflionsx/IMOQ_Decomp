#ifndef AREA01_H
#define AREA01_H

#include "libvu0.h"
#include "source/eventarea.h"

class ccEff;

class EVENTAREA01 : public EVENTAREA {
public:
    /* 0x06C */ ccEff* eff[7];
    /* 0x090 */ sceVu0FVECTOR effPos[7];
    /* 0x100 */ int effCnt[7];
    /* 0x11C */ int effLife[7];
    /* 0x138 */ int effLife2[7];

    EVENTAREA01();
    ~EVENTAREA01();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
}; /* size 0x160 */

#endif
