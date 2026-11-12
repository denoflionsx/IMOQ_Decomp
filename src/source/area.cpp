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
