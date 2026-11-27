#ifndef WALLTBL_H
#define WALLTBL_H

#include "source/filelib.h"

class WallData {
public:
    /* 0x00 */ const char* title;
    /* 0x04 */ int No;
    /* 0x08 */ ccFileList* Wall;
    /* 0x0C */ const char* name;
    /* 0x10 */ const char* AnmName;
    /* 0x14 */ const char* comment;
}; /* size 0x18 */

extern int ORIGINAL_WALL_1;
extern int ORIGINAL_WALL_2;
extern int ORIGINAL_WALL_3;
extern int MAX_WALL_NUM;
extern WallData WallTbl[];
int ccGetWallCount();

#endif
