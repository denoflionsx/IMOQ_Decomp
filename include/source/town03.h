#line 2 "D:\\usr\\RpgUS\\prog\\source\\town03.h"
#ifndef TOWN03_H
#define TOWN03_H

#include "source/dungeon.h"
#include "source/roottown.h"

class ROOTTOWN03 : public ROOTTOWN {
public:
#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x1B4 */ ccLayer* mapLayer2;
    /* 0x1B8 */ ccLayer* flagLayer;
#endif
    /* 0x1B0, KR/PAL 0x1BC */ ccAnm* waterAnm[3];
    /* 0x1BC, KR/PAL 0x1C8 */ ccClump* bg2[5];
    /* 0x1D0, KR/PAL 0x1DC */ ccTexChunkDesc desc;
    /* 0x1E8, KR/PAL 0x1F4 */ ccTexChunk* texChunk;
    /* 0x1EC, KR/PAL 0x1F8 */ ccStream* effccs;

    ROOTTOWN03();
    ~ROOTTOWN03();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x1F0, KR/PAL 0x1FC */
#if defined(VERSION_KR) || defined(VERSION_PAL)
typedef char check_size_ROOTTOWN03[sizeof(ROOTTOWN03) == 0x1FC ? 1 : -1];
#else
typedef char check_size_ROOTTOWN03[sizeof(ROOTTOWN03) == 0x1F0 ? 1 : -1];
#endif

#endif
