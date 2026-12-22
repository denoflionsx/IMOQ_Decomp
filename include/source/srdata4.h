#line 2 "D:\\usr\\RpgUS\\prog\\source\\srdata4.h"
#ifndef SRDATA4_H
#define SRDATA4_H

struct StfRoll4Text {
    /* 0x0 */ float x;
    /* 0x4 */ float y;
    /* 0x8 */ char* str;
}; /* size 0xc */

#ifdef VERSION_JP
extern StfRoll4Text stfRoll4Credits[155];
#elif defined(VERSION_KR)
extern StfRoll4Text stfRoll4Credits[209];
#else
extern StfRoll4Text stfRoll4Credits[221];
#endif
extern StfRoll4Text stfRoll4EndMsg[3];

#endif
