#ifndef LIBCC3D_BLT_H
#define LIBCC3D_BLT_H

#include "system/syshelper.h"

class ccBltGrpClutList;
class ccBltGrpTexList;
class ccLayer;

#ifdef LIBCC3D_IMPL
class ccBltGrpTexList {
public:
    /* 0x00 */ ccBltGrpTexList* next;
    /* 0x04 */ class ccTexChunk* texChunk;
}; /* size 0x8 */

class ccBltGrpClutList {
public:
    /* 0x00 */ ccBltGrpClutList* next;
    /* 0x04 */ class ccClutChunk* clutChunk;
}; /* size 0x8 */
#endif

class ccBltGrpChunk : public ccChunkBasis {
public:
    /* 0x08 */ char name[30];
    /* 0x28 */ ccBltGrpTexList* texRoot;
    /* 0x2C */ ccBltGrpClutList* clutRoot;
    /* 0x30 */ ccBltGrpChunk* next;
    /* 0x34 */ int unk34; // Unknown field; retail size is 0x38.

#ifdef LIBCC3D_IMPL
    // Provisional header boundary: extra declarations change MWCC literal ordering.
    static ccBltGrpChunk* root;

    ccBltGrpChunk(ccChunkIndex* index)
    {
        texRoot = 0;
        clutRoot = 0;
        name[0] = index->name[0];
        next = root;
        root = this;
    }
    int IsEmpty()
    {
        if (texRoot == 0 && clutRoot == 0) {
            return 1;
        }
        return 0;
    }
    ~ccBltGrpChunk();
    static ccBltGrpChunk* SearchChunk(ccChunkIndex* index);
    void AddChunk(class ccTexChunk* chunk);
    void AddChunk(class ccClutChunk* chunk);
    void DelChunk(class ccTexChunk* chunk);
    void DelChunk(class ccClutChunk* chunk);
#endif
    void LockBlt();
    void UnlockBlt();
    void MakePacketLoadData(ccLayer* layer);
}; /* size 0x38 */
typedef char check_size_ccBltGrpChunk[sizeof(ccBltGrpChunk) == 0x38 ? 1 : -1];

#endif
