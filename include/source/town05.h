#ifndef TOWN05_H
#define TOWN05_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class ccEff;

class ROOTTOWN05 : public ROOTTOWN {
public:
    // Flickering effects at the town's omni light points
    /* 0x084 */ ccEff* eff[19];
    /* 0x0D0 */ sceVu0FVECTOR effPos[19];
    /* 0x200 */ int effCnt[19];
    /* 0x24C */ int effLife[19];
    /* 0x298 */ int effLife2[19];
    /* 0x2E4 */ ccLayer* mapLayer2;
    /* 0x2E8 */ ccLayer* flagLayer;
    /* 0x2EC */ ccAnm* waterAnm[3];
    /* 0x2F8 */ ccTexChunkDesc desc;
    /* 0x310 */ ccTexChunk* texChunk;
    /* 0x314 */ class CLOUD* cloud[25];
    /* 0x378 */ ccEff* LensFlare[6];
    /* 0x390 */ ccStream* effccs;
    /* 0x394 */ ccClump* bg2[5];

    ROOTTOWN05();
    ~ROOTTOWN05();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x3b0 */

#endif
