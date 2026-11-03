// Wallpapers (source/walltbl.cpp). Layout from the game's DWARF info
// (docs/dwarf/source/walltbl.h).
#ifndef WALLTBL_H
#define WALLTBL_H

#include "source/filelist.h"

class WallData {  // size 0x18
public:
    /* 0x00 */ char* title;
    /* 0x04 */ int No;
    /* 0x08 */ ccFileList* Wall;
    /* 0x0C */ char* name;
    /* 0x10 */ char* AnmName;
    /* 0x14 */ char* comment;
};

extern int ORIGINAL_WALL_1;
extern int ORIGINAL_WALL_2;
extern int ORIGINAL_WALL_3;
extern int MAX_WALL_NUM;
extern WallData WallTbl[53];

#endif
