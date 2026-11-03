// D:\usr\RpgUS\prog\source\roottown.cpp
// A town map's teardown and position helpers; drawing is done by each town.

#include "include_asm.h"
#include "source/roottown.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"

#ifdef NON_MATCHING
/* NONMATCHING: like EVENTAREA's destructor (source/area.cpp), the game has an
   extra `nop` before the condition of the STATICOBJECT and light loops. */
ROOTTOWN::~ROOTTOWN()
{
    int i;

    for (i = 0; i < 50; i++) {
        delete modelArray[i];
    }
    for (i = 0; i < 15; i++) {
        delete anmArray[i];
    }
    for (i = lightNum - 1; i > 0; i--) {
        cc3d->lightGrp.DelGrp(lightList[i]);
    }
    delete lgtAnm;
    delete bg;
    for (i = 0; i < 3; i++) {
        delete cbg[i];
    }
    delete worldman->mapLayer;
    delete map[0];
    delete map[1];
    delete map[2];
}
#else
INCLUDE_ASM("asm/nonmatchings/source/roottown/__dt__8ROOTTOWNFv.s")
#endif

void ROOTTOWN::SetCenter(float x, float y)
{
    cx = x;
    cy = y;
}

void ROOTTOWN::AddCenter(float x, float y)
{
    cx += x;
    cy += y;
}

float ROOTTOWN::GetHeight(float, float)
{
    return 0.0f;
}
