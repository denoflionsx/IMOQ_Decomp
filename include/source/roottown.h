#ifndef ROOTTOWN_H
#define ROOTTOWN_H

#include "imoq/vector.h"

#include "source/sobj.h"

class ccAnm;
class ccBltGrpChunk;
class ccClump;
class ccLight;
class ccMask;
class ccStream;

class ROOTTOWN {
public:
    /* 0x04 */ int townCode;
    /* 0x08 */ int cloudFlag;
    /* 0x0C */ float cx;
    /* 0x10 */ float cy;
    /* 0x14 */ ccMask* map[4];
    /* 0x24 */ int lightNum;
    /* 0x28 */ imoq::Vector<ccLight*> lightList;
    /* 0x34 */ ccClump* cbg[3];
    /* 0x40 */ int mapw;
    /* 0x44 */ int maph;
    /* 0x48 */ float stepw;
    /* 0x4C */ float steph;
    /* 0x50 */ ccBltGrpChunk* bgTexGrp;
    /* 0x54 */ ccBltGrpChunk* objTexGrp;
    /* 0x58 */ ccBltGrpChunk* objTexGrp2;
    /* 0x5C */ ccBltGrpChunk* floorTexGrp;
    /* 0x60 */ ccAnm* lgtAnm;
    /* 0x64 */ imoq::Vector<STATICMODEL*> modelArray;
    /* 0x070 */ imoq::Vector<STATICOBJECT*> anmArray;
    /* 0x07C */ ccStream* ccs;
    /* 0x080 */ ccClump* bg;

    virtual ~ROOTTOWN();
    void SetCenter(float x, float y);
    void AddCenter(float x, float y);
    float GetHeight(float x, float y);
    virtual void Draw()
    {
    }
    virtual void DrawBG()
    {
    }
    virtual void DrawObj()
    {
    }
    virtual void DrawObj2()
    {
    }
    virtual void DrawFloor()
    {
    }
    virtual void DrawMap()
    {
    }
    virtual void DrawObj(float*)
    {
    }
    virtual void DrawObj2(float*)
    {
    }
    virtual void DrawFloor(float*)
    {
    }
}; /* size 0x084 */

class ICONPOS {
public:
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ int u;
    /* 0x0C */ int v;
    /* 0x10 */ int tmpx;
    /* 0x14 */ int tmpy;
    /* 0x18 */ int tmpx2;
    /* 0x1C */ int tmpy2;
    /* 0x20 */ int alpha;
}; /* size 0x24 */
static_assert(sizeof(ICONPOS) == 0x24);

#endif
