#ifndef SYSBLT_H
#define SYSBLT_H

#include "eetypes.h"
#include "libdma.h"
#include "libgraph.h"
#ifdef LIBCC3D_IMPL
#include "system/sysmem.h"
#endif

class ccLayer;

// Direct entry to the sysmem allocator; the link copy exports it.
void* _ccMalloc(unsigned int align, unsigned int size, unsigned int, int flag);
void _ccFree(void* adrs);

class ccBltData;

class ccBltData {
public:
    /* 0x00 */ ccBltData* next;
    /* 0x04 */ u_long128* dataAdrs;
    /* 0x08 */ unsigned int dataSize;
    /* 0x0C */ signed short buffSize;
    /* 0x0E */ unsigned char type;
    /* 0x0F */ unsigned char flag;
    /* 0x10 */ sceGsBitbltbuf bitbltbuf;
    /* 0x18 */ sceGsTrxreg trxreg;
    /* 0x20 */ unsigned char dupFlag;

#ifdef LIBCC3D_IMPL
    // libcc3d was built against an earlier ccBltData: default construction,
    // ccFree, and the global operator delete.
    ccBltData()
    {
    }
    ~ccBltData()
    {
        if (dupFlag) {
            ccFree(dataAdrs);
        }
    }

    // Points both transfer addresses at one VRAM block. The name is ours.
    void SetBuffAdrs(short adrs)
    {
        bitbltbuf.DBP = bitbltbuf.SBP = adrs;
    }
    // Queues the upload unless the data is already resident in VRAM. The names are ours.
    void MakePacketLoadData(ccLayer* layer, int num, _sceDmaTag* tag)
    {
        if (~flag & 2) {
            MakePacketLoadDataSub(layer, num, tag);
        }
    }
    void MakePacketLoadData(ccLayer* layer, _sceDmaTag* tag)
    {
        if (~flag & 2) {
            MakePacketLoadDataSub(layer, tag);
        }
    }
#else
    ccBltData(unsigned char type, unsigned char psm, unsigned short w, unsigned short h)
    {
        Init(type, psm, w, h);
    }
    ~ccBltData()
    {
        if (dupFlag) {
            _ccFree(dataAdrs);
        }
    }
    static void operator delete(void* p)
    {
        _ccFree(p);
    }
#endif
    void Init(unsigned char type, unsigned char psm, unsigned short w, unsigned short h);
    void MakePacketLoadDataSub(ccLayer* layer, int num, _sceDmaTag* tag);
    void MakePacketLoadDataSub(ccLayer* layer, _sceDmaTag* tag);
    void LoadData();
    void SetDataAdrs(u_long128* dataAdrs);
}; /* size 0x28 */
typedef char check_size_ccBltData[sizeof(ccBltData) == 0x28 ? 1 : -1];

class ccBltGrp {
public:
    /* 0x00 */ ccBltData* infoRoot;
    /* 0x04 */ ccBltData* infoEnd;

    ccBltGrp();
    ~ccBltGrp();
    static void operator delete(void* p)
    {
        _ccFree(p);
    }
    void SetBuffAdrs(short adrs);
    void AddBltInfo(ccBltData* blt);
    void AddLoadImageDL(ccLayer* layer);
}; /* size 0x8 */
typedef char check_size_ccBltGrp[sizeof(ccBltGrp) == 0x8 ? 1 : -1];

#endif
