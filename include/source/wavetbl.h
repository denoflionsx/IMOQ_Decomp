// Music list (source/wavetbl.cpp). Layout from the game's DWARF info
// (docs/dwarf/source/wavetbl.h).
#ifndef WAVETBL_H
#define WAVETBL_H

class WaveData {  // size 0x18
public:
    /* 0x00 */ char* title;
    /* 0x04 */ int category;
    /* 0x08 */ int fieldType;
    /* 0x0C */ int bgNum;
    /* 0x10 */ char* comment;
    /* 0x14 */ int NO;
};

extern int MAX_WAVE_NUM;
extern WaveData Wave[52];

#endif
