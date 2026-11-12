#ifndef AREA01_H
#define AREA01_H

#include "libvu0.h"
#include "source/area.h"

class ccEff;

class EVENTAREA01 : public EVENTAREA {
public:
    /* 0x1C4 */ ccEff* eff[7];
    /* 0x1E0 */ sceVu0FVECTOR effPos[7];
    /* 0x250 */ int effCnt[7];
    /* 0x26C */ int effLife[7];
    /* 0x288 */ int effLife2[7];

    EVENTAREA01();
    ~EVENTAREA01();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void Draw();
}; /* size 0x2b0 */
typedef char check_size_EVENTAREA01[sizeof(EVENTAREA01) == 0x2b0 ? 1 : -1];

class LIGHT_INFO {
public:
    /* 0x00 */ int type;
    /* 0x04 */ char* lightName;
}; /* size 0x8 */
typedef char check_size_LIGHT_INFO[sizeof(LIGHT_INFO) == 0x8 ? 1 : -1];

#endif
