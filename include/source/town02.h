#line 2 "D:\\usr\\RpgUS\\prog\\source\\town02.h"
#ifndef TOWN02_H
#define TOWN02_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class LENSFLARE;

class ROOTTOWN02 : public ROOTTOWN {
public:
#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x1B4 */ ccLayer* mapLayer2;
    /* 0x1B8 */ ccLayer* flagLayer;
#endif
    /* 0x1B0, KR/PAL 0x1BC */ ccAnm* waterAnm[3];
    /* 0x1BC, KR/PAL 0x1C8 */ ccTexChunkDesc desc;
    /* 0x1D4, KR/PAL 0x1E0 */ ccTexChunk* texChunk;
    /* 0x1D8, KR/PAL 0x1E4 */ CLOUD* cloud[25];
    /* 0x23C, KR/PAL 0x248 */ LENSFLARE* lensflare;
    /* 0x240, KR/PAL 0x24C */ ccStream* effccs;
    /* 0x244, KR/PAL 0x250 */ ccClump* bg2[5];

    ROOTTOWN02();
    ~ROOTTOWN02();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x258, KR/PAL 0x264 */
#if defined(VERSION_KR) || defined(VERSION_PAL)
typedef char check_size_ROOTTOWN02[sizeof(ROOTTOWN02) == 0x264 ? 1 : -1];
#else
typedef char check_size_ROOTTOWN02[sizeof(ROOTTOWN02) == 0x258 ? 1 : -1];
#endif

#endif
