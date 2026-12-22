#line 2 "D:\\usr\\RpgUS\\prog\\source\\area03.h"
#ifndef AREA03_H
#define AREA03_H

#include "libvu0.h"
#include "source/eventarea.h"

class EVENTAREA03 : public EVENTAREA {
public:
    /* 0x1C4 */ int cnt;
    /* 0x1C8 */ int flag;

    EVENTAREA03();
    ~EVENTAREA03();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
}; /* size 0x1cc */
typedef char check_size_EVENTAREA03[sizeof(EVENTAREA03) == 0x1cc ? 1 : -1];

#if defined(VERSION_KR) || defined(VERSION_PAL)
// Event room 0x7E. It loads no scenery; drawing only sets the menu panel status.
class EVENTAREA08 : public EVENTAREA {
public:
    EVENTAREA08();
    ~EVENTAREA08();
    virtual void Draw();
}; /* size 0x1c4 */
typedef char check_size_EVENTAREA08[sizeof(EVENTAREA08) == 0x1c4 ? 1 : -1];
#endif

#endif
