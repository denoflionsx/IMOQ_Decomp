#ifndef TOWN06_H
#define TOWN06_H

#include "source/roottown.h"

class CLOUD;
class ccEff;

// Mutation's sixth root town. Its members follow ROOTTOWN05's; the constructor
// sets only bg2.
class ROOTTOWN06 : public ROOTTOWN {
public:
    /* 0x084 */ ccLayer* mapLayer2;
    /* 0x088 */ ccLayer* flagLayer;
    /* 0x08C */ ccAnm* waterAnm[3];
    /* 0x098 */ ccTexChunkDesc desc;
    /* 0x0B0 */ ccTexChunk* texChunk;
    /* 0x0B4 */ class CLOUD* cloud[25];
    /* 0x118 */ ccEff* LensFlare[6];
    /* 0x130 */ ccStream* effccs;
    /* 0x134 */ ccClump* bg2[5];

    ROOTTOWN06();
    ~ROOTTOWN06();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x148 */

#endif
