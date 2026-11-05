// Ring buffers (system/ringbuff.cpp) and the stream reader built on them.
// Generated from the game's DWARF info by tools/dwarf_class.py.
#ifndef RINGBUFF_H
#define RINGBUFF_H

#include "eekernel.h"


class BlockInfo {  // size 0xc
public:
    /* 0x00 */ unsigned int size;
    /* 0x04 */ char *adrs;
    /* 0x08 */ volatile unsigned char state;  // shared with the other thread; the game reloads it
};
typedef char check_size_BlockInfo[sizeof(BlockInfo) == 0xc ? 1 : -1];

class ccRingBufferTh {  // size 0x40
public:
    /* 0x00 */ unsigned int buffSize;
    /* 0x04 */ char *buffAdrs;
    /* 0x08 */ unsigned char buffType;
    /* 0x09 */ unsigned char buffMine;
    /* 0x0A */ char exitWrite;
    /* 0x0C */ BlockInfo *wblock;
    /* 0x10 */ char *wbptr;
    /* 0x14 */ char *wbend;
    /* 0x18 */ int wsema;
    /* 0x1C */ unsigned int wbyte;
    /* 0x20 */ BlockInfo *rblock;
    /* 0x24 */ char *rbptr;
    /* 0x28 */ char *rbend;
    /* 0x2C */ int rsema;
    /* 0x30 */ unsigned int rbyte;
    /* 0x34 */ unsigned int blockSize;
    /* 0x38 */ unsigned short blockNum;
    /* 0x3A */ signed short overCheck;
    /* 0x3C */ BlockInfo *blockInfo;

    ccRingBufferTh();
    ~ccRingBufferTh();
    void OpenData(void* adrs);
    void OpenBufferData(void* adrs, unsigned int size, unsigned int bsize);
    void OpenBuffer(unsigned int bsize, unsigned int bnum);
    void OpenBuffer(void* adrs, unsigned int bsize, unsigned int bnum);
    void CloseBuffer();
    void ResetBuffer();
    int CheckCancelWriteBlock();
    void EndWriteBlock();
    unsigned int CheckWriteBlock(char** wadrs);
    void SetWriteBlock(unsigned int wsize);
    void CancelReadBlock();
    void EndReadBlock();
    unsigned int CheckReadBlock(char** radrs);
    void SetReadBlock(unsigned int rsize);
    void* GetReadPointer();
    void SetReadPointer(void* adrs);
    unsigned char ReadU8();
    unsigned short ReadU16();
    signed short ReadS16();
    unsigned int ReadU32();
    int ReadS32();
    float ReadFloat();
    void ReadStruct(void* data, unsigned int size);
    void ReadPadding(int val);
    // Inline: OpenBuffer's semaphore setup (the game's debug info has no
    // SemaParam local there). The name is ours.
    void CreateSemas()
    {
        SemaParam sp;

        sp.currentCount = 1;
        sp.maxCount = 1;
        sp.initCount = 0;
        wsema = CreateSema(&sp);
        rsema = CreateSema(&sp);
    }
};
typedef char check_size_ccRingBufferTh[sizeof(ccRingBufferTh) == 0x40 ? 1 : -1];

class ccStreamReader : public ccRingBufferTh {  // size 0x40
public:
    ccStreamReader();
    ~ccStreamReader();
    void SetStreamBuffer(void* adrs, int bsize, short bnum, short (*check)(), short flag);
};
typedef char check_size_ccStreamReader[sizeof(ccStreamReader) == 0x40 ? 1 : -1];

#endif
