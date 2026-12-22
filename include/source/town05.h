#line 2 "D:\\usr\\RpgUS\\prog\\source\\town05.h"
#ifndef TOWN05_H
#define TOWN05_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class ccEff;

class ROOTTOWN05 : public ROOTTOWN {
public:
#ifndef VERSION_JP
    // Flickering effects at the town's omni light points
    /* 0x1B4 */ ccEff* eff[19];
    /* 0x200 */ sceVu0FVECTOR effPos[19];
    /* 0x330 */ int effCnt[19];
    /* 0x37C */ int effLife[19];
    /* 0x3C8 */ int effLife2[19];
#endif
    /* 0x414, JP 0x1B4 */ ccLayer* mapLayer2;
    /* 0x418, JP 0x1B8 */ ccLayer* flagLayer;
    /* 0x41C, JP 0x1BC */ ccAnm* waterAnm[3];
    /* 0x428, JP 0x1C8 */ ccTexChunkDesc desc;
    /* 0x440, JP 0x1E0 */ ccTexChunk* texChunk;
    /* 0x444, JP 0x1E4 */ class CLOUD* cloud[25];
    /* 0x4A8, JP 0x248 */ ccEff* LensFlare[6];
    /* 0x4C0, JP 0x260 */ ccStream* effccs;
    /* 0x4C4, JP 0x264 */ ccClump* bg2[5];

    ROOTTOWN05();
    ~ROOTTOWN05();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x4e0, JP 0x278 */
#ifdef VERSION_JP
typedef char check_size_ROOTTOWN05[sizeof(ROOTTOWN05) == 0x278 ? 1 : -1];
#else
typedef char check_size_ROOTTOWN05[sizeof(ROOTTOWN05) == 0x4E0 ? 1 : -1];
#endif

#endif
