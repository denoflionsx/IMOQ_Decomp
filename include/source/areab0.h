#line 2 "D:\\usr\\RpgUS\\prog\\source\\areab0.h"
#ifndef AREAB0_H
#define AREAB0_H

#include "source/eventarea.h"

class FIREFLY2;

class EVENTAREAB0 : public EVENTAREA {
public:
    /* 0x1C4 */ FIREFLY2* fly[54];
    /* 0x29C */ int sw[3];
    /* 0x2A8 */ ccStream* ccs2;
    /* 0x2AC */ ccAnm* lastStage;
#ifdef VERSION_JP
    /* 0x2B0 */ int stageSW;
#elif defined(VERSION_US)
    /* 0x2B0 */ int stageSW;
    /* 0x2B4 */ int layerSw;
#else
    /* 0x2B0 */ ccClump* lastStage2;
    /* 0x2B4 */ int stageSW;
    /* 0x2B8 */ int layerSw;
    /* 0x2BC */ int dispFlag;
#endif

    EVENTAREAB0();
    ~EVENTAREAB0();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
#ifdef VERSION_US
    void SwitchLayer();
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    void SwitchLayer();
    void FloorOnOff(int onOffFlag);
#endif
    void NextStage();
}; /* size 0x2c0, US 0x2b8, JP 0x2B4 */
#ifdef VERSION_JP
typedef char check_size_EVENTAREAB0[sizeof(EVENTAREAB0) == 0x2B4 ? 1 : -1];
#elif defined(VERSION_US)
typedef char check_size_EVENTAREAB0[sizeof(EVENTAREAB0) == 0x2b8 ? 1 : -1];
#else
typedef char check_size_EVENTAREAB0[sizeof(EVENTAREAB0) == 0x2c0 ? 1 : -1];
#endif

#endif
