// Animations (system/libccs2.cpp). Generated from the game's DWARF info by
// tools/dwarf_class.py.
#ifndef LIBCCS2_H
#define LIBCCS2_H

#include "system/libcc3d.h"
#include "system/ringbuff.h"

class ccAnm;
class ccAnmChunk;
class ccAnmClumpList;
class ccAnmCtrlWork;
class ccAnmIndex;
class ccAnmModifyMatAll;
class ccAnmNote;
class ccCam;
class ccStream;

class ccAnm : public ccCoord {  // size 0x110
public:
    /* 0x90 */ ccAnm *next;
    /* 0x94 */ ccAnmChunk *anmChunk;
    /* 0x98 */ unsigned int frameNow;
    /* 0x9C */ unsigned short frameSpd;
    /* 0x9E */ unsigned short frameCnt;
    /* 0xA0 */ ccAnmNote *noteRoot;
    /* 0xA4 */ void (*funcNoteProcess)(ccAnmNote *);
    /* 0xA8 */ ccAnmClumpList *clumpListRoot;
    /* 0xAC */ ccAnmIndex *anmIndex;
    /* 0xB0 */ ccStreamReader reader;
    /* 0xF0 */ ccLightGrp lightGrp;
    /* 0xF8 */ ccStream *stream;
    /* 0xFC */ ccCam *cam;
    /* 0x100 */ ccAnmModifyMatAll *modifyMat;
    /* 0x104 */ ccAnmCtrlWork *workRoot;
    /* 0x108 */ unsigned char optFlag;

    ~ccAnm();
};
typedef char check_size_ccAnm[sizeof(ccAnm) == 0x110 ? 1 : -1];

#endif
