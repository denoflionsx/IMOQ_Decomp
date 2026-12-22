#ifndef WAVETBL_H
#define WAVETBL_H

class WaveData {
public:
    /* 0x00 */ const char* title;
    /* 0x04 */ int category;
    /* 0x08 */ int fieldType;
    /* 0x0C */ int bgNum;
    /* 0x10 */ const char* comment;
    /* 0x14 */ int NO;
}; /* size 0x18 */

extern int MAX_WAVE_NUM; // Excludes DESKTOP_MEDIA_END.
// New-game setup needs the default track before DESKTOP is loaded.
inline constexpr int Default_WAVE_NUM = 50;
extern WaveData Wave[];

#endif
