// D:\usr\RpgUS\prog\source\area.cpp
// An event area's setup and teardown; drawing is done by derived classes.

#include "include_asm.h"
#include "source/area.h"
#include "source/sobj.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"

EVENTAREA::EVENTAREA()
{
    int i;

    for (i = 0; i < 6; i++) {
        bg[i] = 0;
    }
}

#ifdef NON_MATCHING
/* NONMATCHING: the game has an extra `nop` just before the condition of the
   second and third loops (before `slti`/`bgtz`); the first and last loops have
   none. Calling DelGrp through an inline helper gives the game's order in the
   third loop (lightList[i] loaded before cc3d). */
inline void DelLight(ccLight* light)
{
    cc3d->lightGrp.DelGrp(light);
}

EVENTAREA::~EVENTAREA()
{
    int i;

    for (i = 0; i < 50; i++) {
        delete modelArray[i];
    }
    for (i = 0; i < 25; i++) {
        delete anmArray[i];
    }
    for (i = lightNum - 1; i > 0; i--) {
        DelLight(lightList[i]);
    }
    for (i = 0; i < 6; i++) {
        delete bg[i];
    }
    delete lgtAnm;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/area/__dt__9EVENTAREAFv.s")
#endif

void EVENTAREA::SetCenter(float x, float y)
{
    cx = x;
    cy = y;
}

void EVENTAREA::AddCenter(float x, float y)
{
    cx += x;
    cy += y;
}

void EVENTAREA::DrawBG()
{
}

void EVENTAREA::DrawObj()
{
}

void EVENTAREA::DrawObj2()
{
}

void EVENTAREA::DrawFloor()
{
}
