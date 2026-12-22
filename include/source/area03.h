#ifndef AREA03_H
#define AREA03_H

#include "libvu0.h"
#include "source/eventarea.h"

class EVENTAREA03 : public EVENTAREA {
public:
    /* 0x06C */ int cnt;
    /* 0x070 */ int flag;

    EVENTAREA03();
    ~EVENTAREA03();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
}; /* size 0x074 */

// Event room 0x7E. It loads no scenery; drawing only sets the menu panel status.
class EVENTAREA08 : public EVENTAREA {
public:
    EVENTAREA08();
    ~EVENTAREA08();
    virtual void Draw();
}; /* size 0x06c */

#endif
