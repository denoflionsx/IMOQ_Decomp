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
    /* 0x1B4 */ ccLayer* mapLayer2;
    /* 0x1B8 */ ccLayer* flagLayer;
#endif
    /* 0x1BC, JP 0x1B0 */ LENSFLARE* lensflare;
    /* 0x1C0, JP 0x1B4 */ ccStream* effccs;
    /* 0x1C4, JP 0x1B8 */ CLOUD* cloud[25];
    /* 0x228, JP 0x21C */ ccClump* bg2[5];

    ROOTTOWN04();
    ~ROOTTOWN04();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x23C, JP 0x230 */
#ifdef VERSION_JP
typedef char check_size_ROOTTOWN04[sizeof(ROOTTOWN04) == 0x230 ? 1 : -1];
#else
typedef char check_size_ROOTTOWN04[sizeof(ROOTTOWN04) == 0x23C ? 1 : -1];
#endif

#endif
