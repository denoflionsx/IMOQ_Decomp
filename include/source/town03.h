#line 2 "D:\\usr\\RpgUS\\prog\\source\\town03.h"
#ifndef TOWN03_H
#define TOWN03_H

#include "source/dungeon.h"
#include "source/roottown.h"

class ROOTTOWN03 : public ROOTTOWN {
public:
    /* 0x1B4 */ ccAnm* waterAnm[3];
    /* 0x1C0 */ ccClump* bg2[5];
    /* 0x1D4 */ ccTexChunkDesc desc;
    /* 0x1EC */ ccTexChunk* texChunk;
    /* 0x1F0 */ ccStream* effccs;

    ROOTTOWN03();
    ~ROOTTOWN03();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x1F4 */
typedef char check_size_ROOTTOWN03[sizeof(ROOTTOWN03) == 0x1F4 ? 1 : -1];

#endif
