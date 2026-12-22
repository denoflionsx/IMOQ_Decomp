#line 2 "D:\\usr\\RpgUS\\prog\\source\\walltbl.h"
#ifndef WALLTBL_H
#define WALLTBL_H

#include "source/filelib.h"

class WallData {
public:
    /* 0x00 */ char* title;
    /* 0x04 */ int No;
    /* 0x08 */ ccFileList* Wall;
    /* 0x0C */ char* name;
    /* 0x10 */ char* AnmName;
    /* 0x14 */ char* comment;
}; /* size 0x18 */

#ifndef VERSION_JP
extern int ORIGINAL_WALL_1;
extern int ORIGINAL_WALL_2;
extern int ORIGINAL_WALL_3;
#endif
extern int MAX_WALL_NUM;
extern WallData WallTbl[];

#endif
