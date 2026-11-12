#ifndef TOWN02_H
#define TOWN02_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class LENSFLARE;

class ROOTTOWN02 : public ROOTTOWN {
public:
    /* 0x1B0 */ ccAnm* waterAnm[3];
    /* 0x1BC */ ccTexChunkDesc desc;
    /* 0x1D4 */ ccTexChunk* texChunk;
    /* 0x1D8 */ CLOUD* cloud[25];
    /* 0x23C */ LENSFLARE* lensflare;
    /* 0x240 */ ccStream* effccs;
    /* 0x244 */ ccClump* bg2[5];

    ROOTTOWN02();
    ~ROOTTOWN02();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x258 */
typedef char check_size_ROOTTOWN02[sizeof(ROOTTOWN02) == 0x258 ? 1 : -1];

class ICONPOS {
public:
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ int u;
    /* 0x0C */ int v;
    /* 0x10 */ int tmpx;
    /* 0x14 */ int tmpy;
    /* 0x18 */ int tmpx2;
    /* 0x1C */ int tmpy2;
    /* 0x20 */ int alpha;
}; /* size 0x24 */
typedef char check_size_ICONPOS[sizeof(ICONPOS) == 0x24 ? 1 : -1];

#endif
