#line 2 "D:\\usr\\RpgUS\\prog\\source\\town01.h"
#ifndef TOWN01_H
#define TOWN01_H

#include "source/dungeon.h"
#include "source/roottown.h"

class ccObj;

class ROOTTOWN01 : public ROOTTOWN {
public:
    /* 0x1B0, KR/PAL 0x1B4 */ int clip[3];
    /* 0x1BC, KR/PAL 0x1C0 */ ccAnm* waterAnm[5];
    /* 0x1D0, KR/PAL 0x1D4 */ ccTexChunkDesc desc;
    /* 0x1E8, KR/PAL 0x1EC */ ccTexChunk* texChunk;
    /* 0x1EC, KR/PAL 0x1F0 */ ccStream* wat1;
    /* 0x1F0, KR/PAL 0x1F4 */ ccObj* waterObj[12];

    ROOTTOWN01();
    ~ROOTTOWN01();
    void Draw();
    void DrawBG();
    void DrawObj(float* camPos);
    void DrawObj2(float* camPos);
    void DrawFloor(float* camPos);
    void DrawMap();
}; /* size 0x220, KR/PAL 0x224 */
#if defined(VERSION_KR) || defined(VERSION_PAL)
typedef char check_size_ROOTTOWN01[sizeof(ROOTTOWN01) == 0x224 ? 1 : -1];
#else
typedef char check_size_ROOTTOWN01[sizeof(ROOTTOWN01) == 0x220 ? 1 : -1];
#endif

#endif
