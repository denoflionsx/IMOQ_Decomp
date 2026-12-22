#line 2 "D:\\usr\\RpgUS\\prog\\source\\area06.h"
#ifndef AREA06_H
#define AREA06_H

#include "libvu0.h"
#include "source/eventarea.h"

class CLOUD;
class ccEff;

class EVENTAREA06 : public EVENTAREA {
public:
    /* 0x1C4 */ int dirc;
    /* 0x1D0 */ sceVu0FVECTOR pos;
    /* 0x1E0 */ int anmFlag;
#ifndef VERSION_JP
    /* 0x1E4 */ int cloudFlag;
#endif
    /* 0x1E8, JP 0x1E4 */ int blk;
    /* 0x1EC, JP 0x1E8 */ ccEff* LensFlare[6];
    /* 0x204, JP 0x200 */ CLOUD* cloud[25];
    /* 0x268, JP 0x264 */ ccStream* effccs;

    EVENTAREA06();
    ~EVENTAREA06();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
}; /* size 0x270 */
typedef char check_size_EVENTAREA06[sizeof(EVENTAREA06) == 0x270 ? 1 : -1];

#endif
