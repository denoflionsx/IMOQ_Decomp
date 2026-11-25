#line 2 "D:\\usr\\RpgUS\\prog\\source\\town05.h"
#ifndef TOWN05_H
#define TOWN05_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class ccEff;

class ROOTTOWN05 : public ROOTTOWN {
public:
    /* 0x1B4 */ ccAnm* waterAnm[3];
    /* 0x1C0 */ ccTexChunkDesc desc;
    /* 0x1D8 */ ccTexChunk* texChunk;
    /* 0x1DC */ class CLOUD* cloud[25];
    /* 0x240 */ ccEff* LensFlare[6];
    /* 0x258 */ ccStream* effccs;
    /* 0x25C */ ccClump* bg2[5];

    ROOTTOWN05();
    ~ROOTTOWN05();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x270 */
typedef char check_size_ROOTTOWN05[sizeof(ROOTTOWN05) == 0x270 ? 1 : -1];

#endif
