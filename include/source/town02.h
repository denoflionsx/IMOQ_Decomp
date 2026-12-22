#ifndef TOWN02_H
#define TOWN02_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class LENSFLARE;

class ROOTTOWN02 : public ROOTTOWN {
public:
    /* 0x084 */ ccLayer* mapLayer2;
    /* 0x088 */ ccLayer* flagLayer;
    /* 0x08C */ ccAnm* waterAnm[3];
    /* 0x098 */ ccTexChunkDesc desc;
    /* 0x0B0 */ ccTexChunk* texChunk;
    /* 0x0B4 */ CLOUD* cloud[25];
    /* 0x118 */ LENSFLARE* lensflare;
    /* 0x11C */ ccStream* effccs;
    /* 0x120 */ ccClump* bg2[5];

    ROOTTOWN02();
    ~ROOTTOWN02();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x134 */

#endif
