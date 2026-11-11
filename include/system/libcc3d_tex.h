#ifndef LIBCC3D_TEX_H
#define LIBCC3D_TEX_H

#include "libgraph.h"
#include "system/syshelper.h"

class ccBltData;
class ccBltGrpChunk;

#ifndef SCE_GS_PSMT8
#define SCE_GS_PSMT8 0x13
#endif

class sceGsMiptbp1 {
public:
    /* 0x00 bit 0 */ unsigned long TBP1 : 14;
    /* 0x00 bit 14 */ unsigned long TBW1 : 6;
    /* 0x00 bit 20 */ unsigned long TBP2 : 14;
    /* 0x00 bit 34 */ unsigned long TBW2 : 6;
    /* 0x00 bit 40 */ unsigned long TBP3 : 14;
    /* 0x00 bit 54 */ unsigned long TBW3 : 6;
    /* 0x00 bit 60 */ unsigned long pad60 : 4;
}; /* size 0x8 */

// Also declared by syslayer.h, for units that do not take the texture classes.
#ifndef SYSLAYER_H
class sceGsClamp {
public:
    /* 0x00 bit 0 */ unsigned long WMS : 2;
    /* 0x00 bit 2 */ unsigned long WMT : 2;
    /* 0x00 bit 4 */ unsigned long MINU : 10;
    /* 0x00 bit 14 */ unsigned long MAXU : 10;
    /* 0x00 bit 24 */ unsigned long MINV : 10;
    /* 0x00 bit 34 */ unsigned long MAXV : 10;
    /* 0x00 bit 44 */ unsigned long pad44 : 20;
}; /* size 0x8 */
#endif

// A VRAM position in 64-pixel frame-buffer units.
#ifndef CCBUFFPOS_DEFINED
#define CCBUFFPOS_DEFINED
class ccBuffPos {
public:
    /* 0x00 */ signed short x;
    /* 0x02 */ signed short y;
}; /* size 0x4 */
typedef char check_size_ccBuffPos[sizeof(ccBuffPos) == 0x4 ? 1 : -1];
#endif

class ccClutChunkDesc {
public:
    /* 0x00 */ unsigned short flag;
    /* 0x02 */ unsigned char cpsm;
    /* 0x03 */ unsigned char psm;
    /* 0x04 */ ccBuffPos pos;
}; /* size 0x8 */
typedef char check_size_ccClutChunkDesc[sizeof(ccClutChunkDesc) == 0x8 ? 1 : -1];

#ifndef CCTEXCHUNKDESC_DEFINED
#define CCTEXCHUNKDESC_DEFINED
class ccTexChunkDesc {
public:
    /* 0x00 */ unsigned short flag;
    /* 0x02 */ unsigned char psm;
    /* 0x03 */ unsigned char tw;
    /* 0x04 */ unsigned char th;
    /* 0x05 */ unsigned char mipmap;
    /* 0x06 */ unsigned char aref;
    /* 0x08 */ ccBuffPos pos[4];
}; /* size 0x18 */
typedef char check_size_ccTexChunkDesc[sizeof(ccTexChunkDesc) == 0x18 ? 1 : -1];
#endif

class ccClutChunk : public ccChunkBasis {
public:
    /* 0x08 */ sceGsTex0 tex0;
    /* 0x10 */ ccBltData* bltData;
    /* 0x14 */ unsigned short flag;
    /* 0x18 */ ccClutChunk* next;
    /* 0x1C */ ccBltGrpChunk* bltGrpChunk;
    /* 0x20 */ unsigned short w;
    /* 0x22 */ unsigned short h;
    /* 0x24 */ unsigned char cpsm;
    /* 0x25 */ unsigned char psm;
    /* 0x26 bit 0 */ unsigned char dupBltData : 1;
    /* 0x26 bit 1 */ unsigned char dupGrpChunk : 1;

    void Init(ccChunkIndex* index, ccClutChunkDesc* desc);
#ifdef LIBCCS2_IMPL
    ccClutChunk(ccChunkIndex* index, ccClutChunkDesc* desc)
    {
        Init(index, desc);
    }
#endif
    ~ccClutChunk();
    void AddBltGrp(ccChunkIndex* index);
    void SetBltData(ccClutChunkDesc* desc);
    void DelBltData();
    void SetBuffAdrs(short fx, short fy);
}; /* size 0x28 */
typedef char check_size_ccClutChunk[sizeof(ccClutChunk) == 0x28 ? 1 : -1];

class ccClutRoll {
public:
    /* 0x00 */ unsigned int* data;
    /* 0x04 */ ccClutChunk* clutChunk;
    /* 0x08 */ signed int cnt;
    /* 0x0C */ signed short start;
    /* 0x0E */ signed short end;

    ~ccClutRoll();
    void ClearRollRange();
}; /* size 0x10 */
typedef char check_size_ccClutRoll[sizeof(ccClutRoll) == 0x10 ? 1 : -1];

class ccTexChunk : public ccChunkBasis {
public:
    /* 0x08 */ sceGsTex0 tex0;
    /* 0x10 */ sceGsTex1 tex1;
    /* 0x18 */ sceGsMiptbp1 miptbp1;
    /* 0x20 */ sceGsClamp clamp;
    /* 0x28 */ ccBltData* bltData;
    /* 0x2C */ unsigned short flag;
    /* 0x30 */ ccChunkIndex* clutIndex;
    /* 0x34 */ ccTexChunk* next;
    /* 0x38 */ ccBltGrpChunk* bltGrpChunk;
    /* 0x3C */ unsigned short w;
    /* 0x3E */ unsigned short h;
    /* 0x40 */ unsigned char mipmap;
    /* 0x41 */ unsigned char psm;
    /* 0x42 */ unsigned char aref;
    /* 0x43 */ unsigned char tw;
    /* 0x44 */ unsigned char th;
    /* 0x45 bit 0 */ unsigned char dupBltData : 1;
    /* 0x45 bit 1 */ unsigned char dupGrpChunk : 1;

    void Init(ccChunkIndex* index, ccChunkIndex* clutIndex, ccTexChunkDesc* desc);
#if defined(LIBCCS2_IMPL) || defined(CCTEXCHUNK_CTOR)
    ccTexChunk(ccChunkIndex* index, ccChunkIndex* clutIndex, ccTexChunkDesc* desc)
    {
        Init(index, clutIndex, desc);
    }
#endif
    ~ccTexChunk();
    void AddBltGrp(ccChunkIndex* index);
    void SetBltData(ccTexChunkDesc* desc);
    void DelBltData();
    void SetBuffAdrs(short* buffAdrs);
    void SetBuffAdrs(ccBuffPos* pos);
}; /* size 0x48 */
typedef char check_size_ccTexChunk[sizeof(ccTexChunk) == 0x48 ? 1 : -1];

#endif
