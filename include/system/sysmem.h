// Heap allocator types (system/sysmem.cpp). Layouts from the game's DWARF info
// (docs/dwarf/system/sysmem.h).
#ifndef SYSMEM_H
#define SYSMEM_H

#include "types.h"

class ccHeap {  // size 0x10
public:
    /* 0x00 */ ccHeap* before;
    /* 0x04 */ ccHeap* next;
    /* 0x08 */ unsigned int size;
    /* 0x0C */ unsigned int unkC;  // not in the debug info; the class is 0x10 bytes

    static void InitFirst();

    static ccHeap* heapTop;
    static ccHeap* heapEnd;
    static ccHeap* heapNow;
    static unsigned int useEnd;
    static unsigned int useEndB;
    static unsigned int useMax;
    static unsigned int useSize;
};

class ccHeapFreeList2 {  // size 0x8
public:
    /* 0x00 */ ccHeapFreeList2* next;
    /* 0x04 */ ccHeapFreeList2* before;

    // Empty list: both links point at the head itself.
    void Init() { before = this; next = this; }
};

// A free block: linked into freeTbl by size (16-byte buckets below 4 KB,
// one sorted list above).
class ccHeapFree {  // size 0x10
public:
    /* 0x00 */ ccHeapFreeList2 list;
    /* 0x08 */ ccHeap* heap;
    /* 0x0C */ unsigned int size;

    static ccHeapFree* SearchFree(unsigned int l_size);
    void AddTbl(unsigned int l_size);

    static ccHeapFreeList2 freeTbl[257];

    static void InitTbl() {
        for (int i = 0; i < 257; i++) freeTbl[i].Init();
    }
};

void* ccMalloc(unsigned int size);
void* ccMallocB(unsigned int size);
void* ccMemalign(unsigned int align, unsigned int size);
void* ccMemalignB(unsigned int align, unsigned int size);
void ccFree(void* adrs);
int ccMemReduce(void* adrs, unsigned int newsize);

#endif
