#ifndef TOWN04_H
#define TOWN04_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class LENSFLARE;

class ROOTTOWN04 : public ROOTTOWN {
public:
    /* 0x084 */ ccLayer* mapLayer2;
    /* 0x088 */ ccLayer* flagLayer;
    /* 0x08C */ LENSFLARE* lensflare;
    /* 0x090 */ ccStream* effccs;
    /* 0x094 */ CLOUD* cloud[25];
    /* 0x0F8 */ ccClump* bg2[5];

    ROOTTOWN04();
    ~ROOTTOWN04();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x10C */

#endif
