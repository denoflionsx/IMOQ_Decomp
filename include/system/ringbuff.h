// Ring buffers (system/ringbuff.cpp) and the stream reader built on them.
// Generated from the game's DWARF info by tools/dwarf_class.py.
#ifndef RINGBUFF_H
#define RINGBUFF_H


class BlockInfo;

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
};
typedef char check_size_ccRingBufferTh[sizeof(ccRingBufferTh) == 0x40 ? 1 : -1];

class ccStreamReader : public ccRingBufferTh {  // size 0x40
public:
};
typedef char check_size_ccStreamReader[sizeof(ccStreamReader) == 0x40 ? 1 : -1];

#endif
