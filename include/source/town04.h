#line 2 "D:\\usr\\RpgUS\\prog\\source\\town04.h"
#ifndef TOWN04_H
#define TOWN04_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class LENSFLARE;

class ROOTTOWN04 : public ROOTTOWN {
public:
    /* 0x1B4 */ LENSFLARE* lensflare;
    /* 0x1B8 */ ccStream* effccs;
    /* 0x1BC */ CLOUD* cloud[25];
    /* 0x220 */ ccClump* bg2[5];

    ROOTTOWN04();
    ~ROOTTOWN04();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x234 */
typedef char check_size_ROOTTOWN04[sizeof(ROOTTOWN04) == 0x234 ? 1 : -1];

#endif
