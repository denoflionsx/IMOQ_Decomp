#line 2 "D:\\usr\\RpgUS\\prog\\source\\town02.h"
#ifndef TOWN02_H
#define TOWN02_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class LENSFLARE;

class ROOTTOWN02 : public ROOTTOWN {
public:
    /* 0x1B4 */ ccAnm* waterAnm[3];
    /* 0x1C0 */ ccTexChunkDesc desc;
    /* 0x1D8 */ ccTexChunk* texChunk;
    /* 0x1DC */ CLOUD* cloud[25];
    /* 0x240 */ LENSFLARE* lensflare;
    /* 0x244 */ ccStream* effccs;
    /* 0x248 */ ccClump* bg2[5];

    ROOTTOWN02();
    ~ROOTTOWN02();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x25c */
typedef char check_size_ROOTTOWN02[sizeof(ROOTTOWN02) == 0x25C ? 1 : -1];

#endif
