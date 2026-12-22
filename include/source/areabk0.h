#ifndef AREABK0_H
#define AREABK0_H

#include "libvu0.h"
#include "source/eventarea.h"

class CLOUD;
class ccCam;

class FLOATROCK {
public:
    /* 0x00 */ unsigned int x;
    /* 0x04 */ unsigned int y;
    /* 0x08 */ int cnt;
    /* 0x0C */ int life;
    /* 0x10 */ float dirc;
    /* 0x14 */ float rot;
    /* 0x18 */ float speed;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ ccClump* rock;
}; /* size 0x40 */
static_assert(sizeof(FLOATROCK) == 0x40);

class EVENTAREAB8 : public EVENTAREA {
public:
    /* 0x06C */ int discCnt;
    /* 0x070 */ int move;
    /* 0x074 */ ccCam* cam;
    /* 0x078 */ ccStream* effccs;
    /* 0x07C */ ccStream* bodyccs;
    /* 0x080 */ ccClump* body[6];
    /* 0x098 */ ccAnm* bodyanm;
    /* 0x0A0 */ FLOATROCK rock[40];
    /* 0xAA0 */ CLOUD* cloud[25];
    /* 0xB10 */ sceVu0FVECTOR discCenter;
    /* 0xB20 */ sceVu0FVECTOR discDiff;
    /* 0xB30 */ sceVu0FVECTOR discPos;
    /* 0xB40 */ sceVu0FVECTOR discPrevPos;
    /* 0xB50 */ ccAnm* discAnm;

    EVENTAREAB8();
    ~EVENTAREAB8();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void Move();
    int IsMove();
    void HitDisable(int num);
    void HitEnable(int num);
    void MoveDisc();
    void DrawRock();
}; /* size 0xb60 */

class ThunderData {
public:
    /* 0x00 */ float DefaultAngle;
    /* 0x04 */ float RandAngle;
    /* 0x08 */ int DefaultScale;
    /* 0x0C */ int RandScale;
    /* 0x10 */ int Mode;
    /* 0x14 */ unsigned char EFF_SW;
    /* 0x20 */ sceVu0FVECTOR RndPoint;
    /* 0x30 */ sceVu0FVECTOR OffSet;
}; /* size 0x40 */

#endif
