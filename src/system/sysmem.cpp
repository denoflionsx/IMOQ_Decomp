// D:\usr\RpgUS\prog\system\sysmem.cpp
// Heap allocator: one malloc'd arena split into blocks (ccHeap headers),
// with free gaps tracked in size-bucketed lists (ccHeapFree::freeTbl).
// Status: all 13 functions and the data match; the game is linked from this file.

#include "system/sysmem.h"

extern "C" {
void* malloc(unsigned int size);
int DIntr(void);
int EIntr(void);
}

extern void* _end[];
extern void* _stack_size[];

ccHeap* ccHeap::heapTop;
ccHeap* ccHeap::heapEnd;
ccHeap* ccHeap::heapNow;
unsigned int ccHeap::useEnd;
unsigned int ccHeap::useEndB;
unsigned int ccHeap::useMax;
unsigned int ccHeap::useSize;
ccHeapFreeList2 ccHeapFree::freeTbl[257];

// Halt on a fatal error by writing to address 0. The original has a nop
// after the store; __I_nop() (the compiler's nop intrinsic) reproduces it.
inline void ccHalt() {
    *reinterpret_cast<s32*>(0) = 0;
    __I_nop();
}

// Allocate the whole arena below the stack and register it as one free block.
void ccHeap::InitFirst() {
    s32 heap_size;
    ccHeap* ht;
    ccHeap* he;
    ccHeapFree* free;

    if (reinterpret_cast<u32>(_stack_size) != 0x8000) {
        ccHalt();
    }

    heap_size = 0x1ffe000 - (static_cast<s32>(reinterpret_cast<u32>(_end) +
        (reinterpret_cast<u32>(_stack_size) + 0x1000)) + 0x1000);
    ht = static_cast<ccHeap*>(malloc(heap_size - 0x10));
    if (ht == 0) {
        ccHalt();
    }

    he = reinterpret_cast<ccHeap*>(reinterpret_cast<s32>(ht) + heap_size - 0x10) - 1;
    ht = reinterpret_cast<ccHeap*>((reinterpret_cast<u32>(ht) + 15) & ~15U);
    he = reinterpret_cast<ccHeap*>(reinterpret_cast<s32>(he) & ~15);

    heapTop = ht;
    heapEnd = he;
    heapNow = ht;
    useEndB = reinterpret_cast<u32>(he);
    useEnd = reinterpret_cast<u32>(ht + 1);
    useSize = 0;
    useMax = 0;

    // Inline helper: the debug info has no loop counter or entry pointer here.
    ccHeapFree::InitTbl();

    ht->before = 0;
    ht->next = he;
    ht->size = 0x10;

    he->before = ht;
    he->next = 0;
    he->size = 0x10;

    free = reinterpret_cast<ccHeapFree*>(ht + 1);
    free->heap = ht;
    free->AddTbl(reinterpret_cast<u32>(he) - reinterpret_cast<u32>(free));
}

// Smallest free block of at least l_size bytes: first a non-empty 16-byte
// bucket at or above the size, then the sorted list of large blocks.
ccHeapFree* ccHeapFree::SearchFree(unsigned int l_size)
{
    ccHeapFreeList2* lnow;
    ccHeapFreeList2* lend;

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

// Link a free block into freeTbl: small blocks into their 16-byte bucket
// (kept in address order), large ones into the size-sorted list.
void ccHeapFree::AddTbl(unsigned int l_size)
{
    ccHeapFreeList2* ltop;
    ccHeapFreeList2* lnow;
    if (l_size < 0x1000) {
        size = l_size;
        ltop = &freeTbl[l_size >> 4];
        if (&list <= ltop->next) {
            list.next = ltop->next;
            list.before = ltop;
            ltop->next->before = &list;
            ltop->next = &list;
            return;
        }
        for (lnow = ltop->before; lnow != ltop; lnow = lnow->next) {
            if (lnow < &list) {
                list.next = lnow->next;
                list.before = lnow;
                lnow->next->before = &list;
                lnow->next = &list;
                return;
            }
        }
        list.next = ltop->next;
        list.before = ltop;
        ltop->next->before = &list;
        ltop->next = &list;
        return;
    }
    size = l_size;
    ltop = &freeTbl[256];
    lnow = ltop->next;
    while (lnow != ltop) {
        if (&list < lnow) {
            list.next = lnow;
            list.before = lnow->before;
            lnow->before->next = &list;
            lnow->before = &list;
            return;
        }
        lnow = lnow->next;
    }
    list.next = ltop;
    list.before = ltop->before;
    ltop->before->next = &list;
    ltop->before = &list;
}

// Both "out of memory" paths share one halt: the top-down path jumps into the
// bottom-up path's error block (goto halt). That shared path is what makes the
// compiler keep `free` in one register, so it is needed to match.
// flag & 2: allocate from the top of the arena; flag & 1: return 0 instead
// of halting when out of memory.
static void* _ccMalloc(unsigned int align, unsigned int size, unsigned int, int flag)
{
    int dif;
    ccHeap* before;
    ccHeap* next;
    ccHeap* now;
    ccHeapFree* free;
    ccHeap* top;
    unsigned int fsize;
    unsigned int al;

    dif = DIntr();
    size = (align + 0x1F + size) & ~0xF;
    if (!(flag & 2)) {
        if ((free = ccHeapFree::SearchFree(size)) == 0) {
            if (dif) EIntr();
            if (flag & 1) return 0;
        halt:
            ccHalt();
        }
        before = free->heap;
        next = before->next;
        now = (ccHeap*)free;
        if (&free->list != free->list.next) {
            free->list.next->before = free->list.before;
            free->list.before->next = free->list.next;
        }
    } else {
        top = ccHeap::heapTop;
        before = ccHeap::heapEnd;
        do {
            next = before;
            before = before->before;
            free = (ccHeapFree*)((char*)before + before->size);
            fsize = (char*)next - (char*)free;
            if (fsize >= size) break;
        } while (before != top);
        if ((unsigned int)free < ccHeap::useEndB && fsize >= 0x20) {
            if (&free->list != free->list.next) {
                free->list.next->before = free->list.before;
                free->list.before->next = free->list.next;
            }
        }
        now = (ccHeap*)((char*)next - size);
        if ((unsigned int)now < ccHeap::useEnd) {
            if (dif) EIntr();
            if (flag & 1) return 0;
            goto halt;
        }
    }
    if (align) {
        al = ((unsigned int)now + 0x10) & (align - 1);
        if (al) {
            now = (ccHeap*)((char*)now + align - al);
            size -= align - al;
        }
    }
    now->size = size;
    now->before = before;
    now->next = next;
    next->before = now;
    before->next = now;
    ccHeap::useSize += size;
    if (ccHeap::useMax < ccHeap::useSize) ccHeap::useMax = ccHeap::useSize;
    if (!(flag & 2)) {
        free = (ccHeapFree*)((char*)now + size);
        fsize = (char*)next - (char*)free;
        if (ccHeap::useEnd < (unsigned int)free) ccHeap::useEnd = (unsigned int)free;
        if (fsize >= 0x20) {
            free->AddTbl(fsize);
            free->heap = now;
        }
        free = (ccHeapFree*)((char*)before + before->size);
        fsize = (char*)now - (char*)free;
        if (fsize >= 0x20) {
            free->AddTbl(fsize);
            free->heap = before;
        }
    } else if ((unsigned int)now < ccHeap::useEndB) {
        ccHeap::useEndB = (unsigned int)now;
        free = (ccHeapFree*)((char*)before + before->size);
        fsize = (char*)now - (char*)free;
        if (fsize >= 0x20) {
            free->AddTbl(fsize);
            free->heap = before;
        }
    }
    if (dif) EIntr();
    return now + 1;
}

// Unlink a block, merge it with the free gaps on both sides, and give the gap back.
static void _ccFree(void* adrs)
{
    int dif;
    ccHeap* now;
    ccHeap* before;
    ccHeap* next;

    if (adrs == 0) {
        return;
    }
    dif = DIntr();
    now = (ccHeap*)adrs - 1;
    before = now->before;
    next = now->next;
    before->next = next;
    next->before = before;
    ccHeap::useSize -= now->size;
    if ((unsigned int)now < ccHeap::useEnd) {
        ccHeapFree* free;
        unsigned int size;
        if (ccHeap::useEnd == (unsigned int)now + now->size) {
            ccHeap::useEnd = (unsigned int)before + before->size;
        }
        free = (ccHeapFree*)((char*)now + now->size);
        if ((unsigned int)((char*)next - (char*)free) >= 0x20) {
            if (&free->list != free->list.next) {
                free->list.next->before = free->list.before;
                free->list.before->next = free->list.next;
            }
        }
        free = (ccHeapFree*)((char*)before + before->size);
        if ((unsigned int)((char*)now - (char*)free) >= 0x20) {
            if (&free->list != free->list.next) {
                free->list.next->before = free->list.before;
                free->list.before->next = free->list.next;
            }
        }
        size = (char*)next - (char*)free;
        if (size >= 0x20) {
            free->AddTbl(size);
            free->heap = before;
        }
    } else if (ccHeap::useEndB == (unsigned int)now) {
        ccHeapFree* free;
        unsigned int size;
        free = (ccHeapFree*)((char*)before + before->size);
        if ((unsigned int)((char*)now - (char*)free) >= 0x20) {
            if (&free->list != free->list.next) {
                free->list.next->before = free->list.before;
                free->list.before->next = free->list.next;
            }
        }
        free = (ccHeapFree*)((char*)before + before->size);
        size = (char*)next - (char*)free;
        if (size >= 0x20) {
            free->AddTbl(size);
            free->heap = before;
        }
        ccHeap::useEndB = (unsigned int)next;
    }
    if (dif) {
        EIntr();
    }
}

// Shrink an allocation in place and return the tail to the free lists.
int ccMemReduce(void* adrs, unsigned int newsize)
{
    // Debug-info mismatch: the original declared next before free (the game's
    // debug info lists size, free, next, dif, now). That order changes register
    // allocation here (15 instructions differ), so some other difference in the
    // original source is still unknown; this order matches the code.
    ccHeap* now;
    int dif;
    ccHeapFree* free;
    ccHeap* next;
    unsigned int size;

    now = (ccHeap*)adrs - 1;
    newsize = (newsize + 0x1F) & ~0xF;
    if (newsize == now->size) {
        return 0;
    }
    dif = DIntr();
    next = now->next;
    ccHeap::useSize -= now->size - newsize;
    if ((unsigned int)now < ccHeap::useEnd) {
        if (ccHeap::useEnd == (unsigned int)now + now->size) {
            ccHeap::useEnd = (unsigned int)now + newsize;
        }
        free = (ccHeapFree*)((char*)now + now->size);
        if ((unsigned int)((char*)next - (char*)free) >= 0x20) {
            if (&free->list != free->list.next) {
                free->list.next->before = free->list.before;
                free->list.before->next = free->list.next;
            }
        }
        free = (ccHeapFree*)((char*)now + newsize);
        size = (char*)next - (char*)free;
        if (size >= 0x20) {
            free->AddTbl(size);
            free->heap = now;
        }
    } else if (ccHeap::useEndB == (unsigned int)now) {
        ccHeap::useEndB = (unsigned int)next;
    }
    now->size = newsize;
    if (dif) {
        EIntr();
    }
    return 1;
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
