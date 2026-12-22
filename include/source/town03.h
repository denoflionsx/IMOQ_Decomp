#ifndef TOWN03_H
#define TOWN03_H

#include "source/dungeon.h"
#include "source/roottown.h"

class ROOTTOWN03 : public ROOTTOWN {
public:
    /* 0x084 */ ccLayer* mapLayer2;
    /* 0x088 */ ccLayer* flagLayer;
    /* 0x08C */ ccAnm* waterAnm[3];
    /* 0x098 */ ccClump* bg2[5];
    /* 0x0AC */ ccTexChunkDesc desc;
    /* 0x0C4 */ ccTexChunk* texChunk;
    /* 0x0C8 */ ccStream* effccs;

    ROOTTOWN03();
    ~ROOTTOWN03();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x0CC */

#endif
