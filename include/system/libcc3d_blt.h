#ifndef LIBCC3D_BLT_H
#define LIBCC3D_BLT_H

#include "system/syshelper.h"

class ccBltGrpClutList;
class ccBltGrpTexList;
class ccLayer;

class ccBltGrpChunk : public ccChunkBasis {
public:
    /* 0x08 */ char name[30];
    /* 0x28 */ ccBltGrpTexList* texRoot;
    /* 0x2C */ ccBltGrpClutList* clutRoot;
    /* 0x30 */ ccBltGrpChunk* next;
    /* 0x34 */ int unk34; // Unknown field; retail size is 0x38.

    void LockBlt();
    void UnlockBlt();
    void MakePacketLoadData(ccLayer* layer);
}; /* size 0x38 */
typedef char check_size_ccBltGrpChunk[sizeof(ccBltGrpChunk) == 0x38 ? 1 : -1];

#endif
