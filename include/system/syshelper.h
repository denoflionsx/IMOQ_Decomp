// Chunk index and search types (system/syshelper.cpp). Layouts from the game's
// DWARF info (docs/dwarf/system/syshelper.h).
#ifndef SYSHELPER_H
#define SYSHELPER_H

#include "libvu0.h"

#include "types.h"

typedef char ccChunkName[30] __attribute__((aligned(8)));

class ccAnmIndex;
class ccChunkIndex;
class ccDummyPosRotChunk;

class ccChunkBasis {  // size 0x8
public:
    /* 0x00 */ ccChunkIndex* index;
    /* 0x04 */ unsigned int adrsFlag : 1;
};

class ccChunkIndex {
public:
    /* 0x00 */ char* path;
    /* 0x08 */ ccChunkName name;
    /* 0x26 */ unsigned short ccstag;
    /* 0x28 */ void* subst;
    /* 0x2C */ ccChunkBasis* chunk;
    /* 0x30 */ ccAnmIndex* anmIndex;
} /* sizeof = 0x40 */ __attribute__((aligned(16)));

class ccClumpChunk : public ccChunkBasis {  // size 0x18
public:
    /* 0x08 */ ccClumpChunk *next;
    /* 0x0C */ unsigned short objNum;
    /* 0x0E bit 0 */ unsigned short shadowCheckFlag : 1;
    /* 0x10 */ ccChunkIndex **objIndexTbl;
    /* 0x14 */ signed short *parentTbl;
};
typedef char check_size_ccClumpChunk[sizeof(ccClumpChunk) == 0x18 ? 1 : -1];

class ccDummyPosChunk : public ccChunkBasis {  // size 0x20
public:
    /* 0x08 */ ccDummyPosChunk *next;
    /* 0x10 */ sceVu0FVECTOR pos;
};
typedef char check_size_ccDummyPosChunk[sizeof(ccDummyPosChunk) == 0x20 ? 1 : -1];

class ccDummyPosRotChunk : public ccChunkBasis {  // size 0x30
public:
    /* 0x08 */ ccDummyPosRotChunk *next;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR rot;
};
typedef char check_size_ccDummyPosRotChunk[sizeof(ccDummyPosRotChunk) == 0x30 ? 1 : -1];

class ccCoordChunk : public ccChunkBasis {  // size 0x10
public:
    /* 0x08 */ ccChunkIndex* parentIndex;
    /* 0x0C */ unsigned int succession;
};

class ccExtObjChunk : public ccCoordChunk {  // size 0x24
public:
    /* 0x10 */ ccExtObjChunk* next;
    /* 0x14 */ ccChunkIndex* objIndex;
    /* 0x18 */ ccChunkIndex* modifierIndex;
    /* 0x1C */ ccChunkIndex* layerIndex;
    /* 0x20 */ ccChunkIndex* slayerIndex;
};

class ccSearchChunkName {
public:
    /* 0x00 */ ccChunkName name;
    /* 0x1E */ unsigned char flag;  // name contains a ? or * wildcard
} /* sizeof = 0x20 */;

class ccChunkSearchTbl {  // size 0x8
public:
    /* 0x00 */ ccChunkBasis* adrs;
    /* 0x04 */ signed short ccstag;
};

class ccChunkSearchResult {  // size 0x8
public:
    /* 0x00 */ ccChunkSearchTbl* tbl;
    /* 0x04 */ unsigned short num;
    /* 0x06 */ unsigned short tblSize;

    void Reset(unsigned short tSize);
    void SetTbl(ccChunkBasis* data);
};

class ccSubstSearchTbl {  // size 0x8
public:
    /* 0x00 */ void* adrs;
    /* 0x04 */ signed short ccstag;
};

class ccSubstSearchResult {  // size 0x8
public:
    /* 0x00 */ ccSubstSearchTbl* tbl;
    /* 0x04 */ unsigned short num;
    /* 0x06 */ unsigned short tblSize;

    // Inline: the game clears the table and resets it on entry, and frees it
    // on every way out of the function.
    ccSubstSearchResult()
    {
        tbl = 0;
        Reset(0x40);
    }
    ~ccSubstSearchResult()
    {
        if (tbl) {
            delete[] tbl;
        }
    }
    void Reset(unsigned short tSize);
    void SetTbl(void* data, unsigned short ccstag);
};

int ccCmpChunkName(const char* name1, const char* name2);
int ccCmpChunkPathName(const char* cpath, const char* cname, ccChunkIndex* index, int flag);
void ccSetSearchChunkName(ccSearchChunkName& tmp, const char* name);
ccChunkIndex* ccGetExternalIndex(const ccChunkIndex* index);
ccChunkIndex* ccGetExternalCCSIndex(const ccChunkIndex* index);
ccChunkIndex* ccMatchIndex(const ccSearchChunkName& match, const ccChunkIndex* index);
void ccRotate(float& rot, float rad);
int ccMatchStr(const char* sp, const char* p0);

#endif
