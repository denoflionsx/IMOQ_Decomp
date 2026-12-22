#ifndef TOWN01_H
#define TOWN01_H

#include "source/dungeon.h"
#include "source/roottown.h"

class ccObj;

class ROOTTOWN01 : public ROOTTOWN {
public:
    /* 0x084 */ int clip[3];
    /* 0x090 */ ccAnm* waterAnm[5];
    /* 0x0A4 */ ccTexChunkDesc desc;
    /* 0x0BC */ ccTexChunk* texChunk;
    /* 0x0C0 */ ccStream* wat1;
    /* 0x0C4 */ ccObj* waterObj[12];

    ROOTTOWN01();
    ~ROOTTOWN01();
    void Draw();
    void DrawBG();
    void DrawObj(float* camPos);
    void DrawObj2(float* camPos);
    void DrawFloor(float* camPos);
    void DrawMap();
}; /* size 0x0F4 */

#endif
