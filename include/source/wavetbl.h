#line 2 "D:\\usr\\RpgUS\\prog\\source\\wavetbl.h"
#ifndef WAVETBL_H
#define WAVETBL_H

class WaveData {
public:
    /* 0x00 */ char* title;
    /* 0x04 */ int category;
    /* 0x08 */ int fieldType;
    /* 0x0C */ int bgNum;
    /* 0x10 */ char* comment;
    /* 0x14 */ int NO;
}; /* size 0x18 */

#ifdef VERSION_JP
extern int MAX_WAVE_LIST_NUM;
#endif

extern int MAX_WAVE_NUM;
#if defined(VERSION_KR) || defined(VERSION_PAL)
extern int Default_WAVE_NUM; // Index of the original track.
#endif
extern WaveData Wave[];

#endif
