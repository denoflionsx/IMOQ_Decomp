#line 2 "D:\\usr\\RpgUS\\prog\\source\\town02.h"
#ifndef TOWN02_H
#define TOWN02_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class LENSFLARE;

class ROOTTOWN02 : public ROOTTOWN {
public:
#ifndef VERSION_JP
    /* 0x1B4 */ ccLayer* mapLayer2;
    /* 0x1B8 */ ccLayer* flagLayer;
#endif
    /* 0x1BC, JP 0x1B0 */ ccAnm* waterAnm[3];
    /* 0x1C8, JP 0x1BC */ ccTexChunkDesc desc;
    /* 0x1E0, JP 0x1D4 */ ccTexChunk* texChunk;
    /* 0x1E4, JP 0x1D8 */ CLOUD* cloud[25];
    /* 0x248, JP 0x23C */ LENSFLARE* lensflare;
    /* 0x24C, JP 0x240 */ ccStream* effccs;
    /* 0x250, JP 0x244 */ ccClump* bg2[5];

    ROOTTOWN02();
    ~ROOTTOWN02();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x264, JP 0x258 */
#ifdef VERSION_JP
typedef char check_size_ROOTTOWN02[sizeof(ROOTTOWN02) == 0x258 ? 1 : -1];
#else
typedef char check_size_ROOTTOWN02[sizeof(ROOTTOWN02) == 0x264 ? 1 : -1];
#endif

#endif
