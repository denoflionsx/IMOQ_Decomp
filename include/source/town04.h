#line 2 "D:\\usr\\RpgUS\\prog\\source\\town04.h"
#ifndef TOWN04_H
#define TOWN04_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class LENSFLARE;

class ROOTTOWN04 : public ROOTTOWN {
public:
#ifndef VERSION_JP
#ifndef VERSION_US
    /* 0x1B4 */ ccLayer* mapLayer2;
    /* 0x1B8 */ ccLayer* flagLayer;
#endif
    /* 0x1BC, US 0x1B0 */ LENSFLARE* lensflare;
#endif
    /* 0x1C0, US 0x1B4, JP 0x1B0 */ ccStream* effccs;
    /* 0x1C4, US 0x1B8, JP 0x1B4 */ CLOUD* cloud[25];
    /* 0x228, US 0x21C, JP 0x218 */ ccClump* bg2[5];

    ROOTTOWN04();
    ~ROOTTOWN04();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x23C, US 0x230, JP 0x22C */
#ifdef VERSION_JP
typedef char check_size_ROOTTOWN04[sizeof(ROOTTOWN04) == 0x22C ? 1 : -1];
#elif defined(VERSION_US)
typedef char check_size_ROOTTOWN04[sizeof(ROOTTOWN04) == 0x230 ? 1 : -1];
#else
typedef char check_size_ROOTTOWN04[sizeof(ROOTTOWN04) == 0x23C ? 1 : -1];
#endif

#endif
