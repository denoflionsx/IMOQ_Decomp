#line 2 "D:\\usr\\RpgUS\\prog\\source\\town05.h"
#ifndef TOWN05_H
#define TOWN05_H

#include "source/dungeon.h"
#include "source/roottown.h"

class CLOUD;
class ccEff;

class ROOTTOWN05 : public ROOTTOWN {
public:
#if defined(VERSION_KR) || defined(VERSION_PAL)
    // Flickering effects at the town's omni light points
    /* 0x1B4 */ ccEff* eff[19];
    /* 0x200 */ sceVu0FVECTOR effPos[19];
    /* 0x330 */ int effCnt[19];
    /* 0x37C */ int effLife[19];
    /* 0x3C8 */ int effLife2[19];
    /* 0x414 */ ccLayer* mapLayer2;
    /* 0x418 */ ccLayer* flagLayer;
#endif
    /* 0x1B0, KR/PAL 0x41C */ ccAnm* waterAnm[3];
    /* 0x1BC, KR/PAL 0x428 */ ccTexChunkDesc desc;
    /* 0x1D4, KR/PAL 0x440 */ ccTexChunk* texChunk;
    /* 0x1D8, KR/PAL 0x444 */ class CLOUD* cloud[25];
    /* 0x23C, KR/PAL 0x4A8 */ ccEff* LensFlare[6];
    /* 0x254, KR/PAL 0x4C0 */ ccStream* effccs;
    /* 0x258, KR/PAL 0x4C4 */ ccClump* bg2[5];

    ROOTTOWN05();
    ~ROOTTOWN05();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x4e0, US 0x26c, JP 0x26C */
#if defined(VERSION_KR) || defined(VERSION_PAL)
typedef char check_size_ROOTTOWN05[sizeof(ROOTTOWN05) == 0x4E0 ? 1 : -1];
#else
typedef char check_size_ROOTTOWN05[sizeof(ROOTTOWN05) == 0x26C ? 1 : -1];
#endif

#endif
