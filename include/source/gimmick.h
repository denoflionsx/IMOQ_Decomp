#ifndef GIMMICK_H
#define GIMMICK_H

#include "source/entctrl.h"

class ccGimmick : public ccEntryObj {
public:
    /* 0x1BC */ int gimId;
    /* 0x1C0 */ int actNum;
    /* 0x1C4 */ int actCnt;
    /* 0x1C8 */ int anmFlag;

    ccGimmick();
    ~ccGimmick();
}; /* size 0x1d0 */

void ccGimmickAffect(ccChar* p);

class ccRtpcGroup {
public:
    /* 0x00 */ short gpID;
    /* 0x02 */ short gpNum;
}; /* size 0x4 */

#endif
