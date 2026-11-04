// Texture transfers to GS memory (system/sysblt.cpp). Generated from the
// game's DWARF info by tools/dwarf_class.py.
#ifndef SYSBLT_H
#define SYSBLT_H

#include "eetypes.h"
#include "libdma.h"
#include "libgraph.h"

class ccLayer;

// sysmem.cpp's allocator itself (static there; the link makes it global).
void* _ccMalloc(unsigned int align, unsigned int size, unsigned int, int flag);
void _ccFree(void* adrs);

class ccBltData;

class ccBltData {  // size 0x28
public:
    /* 0x00 */ ccBltData *next;
    /* 0x04 */ u_long128 *dataAdrs;
    /* 0x08 */ unsigned int dataSize;
    /* 0x0C */ signed short buffSize;
    /* 0x0E */ unsigned char type;
    /* 0x0F */ unsigned char flag;
    /* 0x10 */ sceGsBitbltbuf bitbltbuf;
    /* 0x18 */ sceGsTrxreg trxreg;
    /* 0x20 */ unsigned char dupFlag;

    // Inline (the game frees through _ccFree directly).
    ~ccBltData()
    {
        if (dupFlag) {
            _ccFree(dataAdrs);
        }
    }
    static void operator delete(void* p) { _ccFree(p); }
    void Init(unsigned char type, unsigned char psm, unsigned short w, unsigned short h);
    void MakePacketLoadDataSub(ccLayer* layer, int num, _sceDmaTag* tag);
    void MakePacketLoadDataSub(ccLayer* layer, _sceDmaTag* tag);
    void LoadData();
    void SetDataAdrs(u_long128* dataAdrs);
};
typedef char check_size_ccBltData[sizeof(ccBltData) == 0x28 ? 1 : -1];

class ccBltGrp {  // size 0x8
public:
    /* 0x00 */ ccBltData *infoRoot;
    /* 0x04 */ ccBltData *infoEnd;

    ccBltGrp();
    ~ccBltGrp();
    static void operator delete(void* p) { _ccFree(p); }
    void SetBuffAdrs(short adrs);
    void AddBltInfo(ccBltData* blt);
    void AddLoadImageDL(ccLayer* layer);
};
typedef char check_size_ccBltGrp[sizeof(ccBltGrp) == 0x8 ? 1 : -1];

#endif
