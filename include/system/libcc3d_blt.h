// Texture group chunks (system/libcc3d.cpp), kept apart from libcc3d.h so
// that header doesn't need syshelper.h. Generated from the game's DWARF info by
// tools/dwarf_class.py.
#ifndef LIBCC3D_BLT_H
#define LIBCC3D_BLT_H

#include "system/syshelper.h"

class ccBltGrpClutList;
class ccBltGrpTexList;
class ccLayer;

class ccBltGrpChunk : public ccChunkBasis {  // size 0x38
public:
    /* 0x08 */ char name[30];
    /* 0x28 */ ccBltGrpTexList *texRoot;
    /* 0x2C */ ccBltGrpClutList *clutRoot;
    /* 0x30 */ ccBltGrpChunk *next;
    /* 0x34 */ int unk34;  // not in the dump; the size is 0x38

    void LockBlt();
    void UnlockBlt();
    void MakePacketLoadData(ccLayer* layer);
};
typedef char check_size_ccBltGrpChunk[sizeof(ccBltGrpChunk) == 0x38 ? 1 : -1];

#endif
