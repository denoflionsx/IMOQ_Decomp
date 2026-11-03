// Chunk index and search types (system/syshelper.cpp). Layouts from the game's
// DWARF info (docs/dwarf/system/syshelper.h).
#ifndef SYSHELPER_H
#define SYSHELPER_H

#include "types.h"

class ccAnmIndex;
class ccChunkIndex;

class ccChunkBasis {  // size 0x8
public:
    /* 0x00 */ ccChunkIndex* index;
    /* 0x04 */ unsigned int adrsFlag : 1;
};

class ccChunkIndex {  // size 0x40
public:
    /* 0x00 */ char* path;
    /* 0x04 */ u32 unk4;  // not in the debug info (name is 8-byte aligned)
    /* 0x08 */ char name[30];
    /* 0x26 */ unsigned short ccstag;
    /* 0x28 */ void* subst;
    /* 0x2C */ ccChunkBasis* chunk;
    /* 0x30 */ ccAnmIndex* anmIndex;
    /* 0x34 */ u32 unk34[3];  // not in the debug info
};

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

class ccSearchChunkName {  // size 0x20
public:
    /* 0x00 */ char name[30];
    /* 0x1E */ unsigned char flag;  // name contains a ? or * wildcard
};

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
