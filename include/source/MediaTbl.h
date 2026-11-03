// Movie list (source/MediaTbl.cpp). Layout from the game's DWARF info
// (docs/dwarf/source/MediaTbl.h).
#ifndef MEDIATBL_H
#define MEDIATBL_H

class StrData {  // size 0xc
public:
    /* 0x0 */ char* name;
    /* 0x4 */ char* comment;   // two NUL-separated lines
    /* 0x8 */ int StrNum;      // stream number; -1 ends the list
};

extern StrData Stream[90];

#endif
