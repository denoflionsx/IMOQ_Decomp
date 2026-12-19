#line 2 "D:\\usr\\RpgUS\\prog\\source\\town05.h"
#ifndef TOWN05_H
#define TOWN05_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class ccEff;

class ROOTTOWN05 : public ROOTTOWN {
public:
    /* 0x1B4 */ ccLayer* mapBaseLayer;
    /* 0x1B8 */ ccLayer* fullMapLayer;
    /* 0x1BC */ ccAnm* waterAnm[3];
    /* 0x1C8 */ ccTexChunkDesc desc;
    /* 0x1E0 */ ccTexChunk* texChunk;
    /* 0x1E4 */ class CLOUD* cloud[25];
    /* 0x248 */ ccEff* LensFlare[6];
    /* 0x260 */ ccStream* effccs;
    /* 0x264 */ ccClump* bg2[5];

    ROOTTOWN05();
    ~ROOTTOWN05();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x278 */
typedef char check_size_ROOTTOWN05[sizeof(ROOTTOWN05) == 0x278 ? 1 : -1];

#endif
