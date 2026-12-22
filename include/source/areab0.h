#ifndef AREAB0_H
#define AREAB0_H

#include "source/eventarea.h"

class FIREFLY2;

class EVENTAREAB0 : public EVENTAREA {
public:
    /* 0x06C */ FIREFLY2* fly[54];
    /* 0x144 */ int sw[3];
    /* 0x150 */ ccStream* ccs2;
    /* 0x154 */ ccAnm* lastStage;
    /* 0x158 */ ccClump* lastStage2;
    /* 0x15C */ int stageSW;
    /* 0x160 */ int layerSw;
    /* 0x164 */ int dispFlag;

    EVENTAREAB0();
    ~EVENTAREAB0();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void SwitchLayer();
    void FloorOnOff(int onOffFlag);
    void NextStage();
}; /* size 0x168 */

#endif
