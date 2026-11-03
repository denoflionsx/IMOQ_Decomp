// D:\usr\RpgUS\prog\system\sysmem.cpp
// Heap allocator. Work in progress.
// TODO: ccHeap::InitFirst, ccHeapFree::AddTbl, _ccMalloc, _ccFree, ccMemReduce

#include "system/sysmem.h"

ccHeap* ccHeap::heapTop;
ccHeap* ccHeap::heapEnd;
ccHeap* ccHeap::heapNow;
unsigned int ccHeap::useEnd;
unsigned int ccHeap::useEndB;
unsigned int ccHeap::useMax;
unsigned int ccHeap::useSize;
ccHeapFreeList2 ccHeapFree::freeTbl[257];

static void* _ccMalloc(unsigned int align, unsigned int size, unsigned int, int flag);
static void _ccFree(void* adrs);

// Smallest free block of at least l_size bytes: first a non-empty 16-byte
// bucket at or above the size, then the sorted list of large blocks.
ccHeapFree* ccHeapFree::SearchFree(unsigned int l_size)
{
    ccHeapFreeList2* lend;
    ccHeapFreeList2* lnow;

    if (l_size < 0x1000) {
        lnow = &freeTbl[l_size >> 4];
        lend = &freeTbl[256];
        while (lnow < lend) {
            if (lnow != lnow->next) return (ccHeapFree*)lnow->next;
            lnow++;
        }
    }
    lend = &freeTbl[256];
    lnow = lend->next;
    while (lnow != lend) {
        if (((ccHeapFree*)lnow)->size >= l_size) return (ccHeapFree*)lnow;
        lnow = lnow->next;
    }
    return 0;
}

void* ccMalloc(unsigned int size)
{
    return _ccMalloc(0, size, 0, 0);
}

void* ccMallocB(unsigned int size)
{
    return _ccMalloc(0, size, 0, 2);
}

void* ccMemalign(unsigned int align, unsigned int size)
{
    return _ccMalloc(align, size, 0, 0);
}

void* ccMemalignB(unsigned int align, unsigned int size)
{
    return _ccMalloc(align, size, 0, 2);
}

void ccFree(void* adrs)
{
    _ccFree(adrs);
}

void* operator new(unsigned int size)
{
    return _ccMalloc(0, size, 0, 0);
}

void operator delete(void* adrs)
{
    _ccFree(adrs);
}
