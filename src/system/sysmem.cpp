#line 2 "D:\\usr\\RpgUS\\prog\\system\\sysmem.cpp"
#include "system/sysmem.h"
#include "cchalt.h"
#include "ccinterrupt.h"
#include "stdlib.h"

extern void* _end[];
extern void* _stack_size[];

ccHeap* ccHeap::heapTop;
ccHeap* ccHeap::heapEnd;
ccHeap* ccHeap::heapNow;
upointer ccHeap::useEnd;
upointer ccHeap::useEndB;
unsigned int ccHeap::useMax;
unsigned int ccHeap::useSize;
// Unused; retail's link dropped them
static ccTscb* hmtsm;
static int hmflag;
ccHeapFreeList2 ccHeapFree::freeTbl[257];

#line 259
void ccHeap::InitFirst()
{
    s32 heap_size;
    ccHeap* ht;
    ccHeap* he;
    ccHeapFree* free;












    if (reinterpret_cast<upointer>(_stack_size) != 0x8000) {











        ccHalt();
    }














    heap_size = 0x1ffe000 - (static_cast<s32>(reinterpret_cast<upointer>(_end) + (reinterpret_cast<upointer>(_stack_size) + 0x1000)) + 0x1000);





    ht = static_cast<ccHeap*>(malloc(heap_size - 0x10));
    if (ht == 0) {

        ccHalt();
    }
    he = reinterpret_cast<ccHeap*>(reinterpret_cast<spointer>(ht) + heap_size - 0x10) - 1;

    ht = reinterpret_cast<ccHeap*>((reinterpret_cast<upointer>(ht) + 15) & ~15U);
    he = reinterpret_cast<ccHeap*>(reinterpret_cast<spointer>(he) & ~15);

    heapTop = ht;
    heapEnd = he;
    heapNow = ht;
    useEndB = reinterpret_cast<upointer>(he);
    useEnd = reinterpret_cast<upointer>(ht + 1);
    useMax = useSize = 0;



    ccHeapFree::InitTbl();






    ht->before = 0;
    ht->next = he;
    ht->size = 0x10;

    he->before = ht;
    he->next = 0;
    he->size = 0x10;

    free = reinterpret_cast<ccHeapFree*>(ht + 1);
    free->heap = ht;
    free->AddTbl(reinterpret_cast<upointer>(he) - reinterpret_cast<upointer>(free));












































}

// 16-byte buckets below 4 KB, then the size-sorted large list
#line 506
ccHeapFree* ccHeapFree::SearchFree(unsigned int l_size)
{
    ccHeapFreeList2* lnow;
    ccHeapFreeList2* lend;

    if (l_size < 0x1000) {
        lnow = &freeTbl[l_size >> 4];
        lend = &freeTbl[256];
        for (; lnow < lend; lnow++) {
            if (lnow != lnow->next) {

                return (ccHeapFree*)lnow->next;
            }
        }
    }


    lend = &freeTbl[256];
    for (lnow = lend->next; lnow != lend; lnow = lnow->next) {

        if (((ccHeapFree*)lnow)->size >= l_size) {

            return (ccHeapFree*)lnow;
        }
    }


    return 0;
}

#line 548
// Buckets are address-ordered; the large list is size-ordered
void ccHeapFree::AddTbl(unsigned int l_size)
{
    ccHeapFreeList2* ltop;
    ccHeapFreeList2* lnow;

    if (l_size < 0x1000) {

        ltop = &freeTbl[l_size >> 4];


        size = l_size;





        if (&list <= ltop->next) {

            list.Insert_After(ltop);
            return; }
        for (lnow = ltop->before; lnow != ltop; lnow = lnow->next) {
            if (lnow < &list) {
                list.Insert_After(lnow);
                return;
            }
        }
        list.Insert_After(ltop);


        return;
    }
    ltop = &freeTbl[256];


    size = l_size;


    for (lnow = ltop->next; lnow != ltop; lnow = lnow->next) {
        if (&list < lnow) {
            list.Insert_Before(lnow);
            return;
        }
    }
    list.Insert_Before(ltop);


























}
#line 572

// flag & 2: top-down; flag & 1: null on exhaustion
#line 655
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


            RestoreInterrupts(dif);



            if (flag & 1) {
                return 0;
            }














        halt:
            ccHalt();
        }


        before = free->heap;
        next = before->next;
        now = (ccHeap*)free;


        free->list.Remove();

    }
    else {


        top = ccHeap::heapTop;
        before = ccHeap::heapEnd;
        do {
            next = before;
            before = before->before;

            free = (ccHeapFree*)((char*)before + before->size);
            fsize = reinterpret_cast<upointer>(next) - reinterpret_cast<upointer>(free);
            if (fsize >= size) { break; }
        } while (before != top);



        if ((upointer)free < ccHeap::useEndB) {
            if (fsize >= 0x20) {
                free->list.Remove();
            }
        }




        now = (ccHeap*)((char*)next - size);

        if ((upointer)now < ccHeap::useEnd) {


            RestoreInterrupts(dif);



            if (flag & 1) {
                return 0;
            }

            goto halt;
        }
    }



    if (align) {
        al = ((upointer)now + 0x10) & (align - 1);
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
    if (ccHeap::useMax < ccHeap::useSize) {
        ccHeap::useMax = ccHeap::useSize;
    }


    if (!(flag & 2)) {


        if (ccHeap::useEnd < (upointer)(free = (ccHeapFree*)((char*)now + size))) {
            ccHeap::useEnd = (upointer)free;
        }

        fsize = reinterpret_cast<upointer>(next) - reinterpret_cast<upointer>(free);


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

    }


    else if ((upointer)now < ccHeap::useEndB) {
        ccHeap::useEndB = (upointer)now;



        free = (ccHeapFree*)((char*)before + before->size);
        fsize = (char*)now - (char*)free;
        if (fsize >= 0x20) {
            free->AddTbl(fsize);
            free->heap = before;
        }
    }

































    RestoreInterrupts(dif);


    return now + 1;
}

#line 1105
static void _ccFree(void* adrs)
{ int dif; ccHeap* now; ccHeap* before; ccHeap* next;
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





















    if ((upointer)now < ccHeap::useEnd) {
        ccHeapFree* free;
        unsigned int size;

        if (ccHeap::useEnd == (upointer)now + now->size) {
            ccHeap::useEnd = (upointer)before + before->size;
        }




        free = (ccHeapFree*)((char*)now + now->size);
        size = reinterpret_cast<upointer>(next) - reinterpret_cast<upointer>(free);
        if (size >= 0x20) {
            free->list.Remove();
        }

        free = reinterpret_cast<ccHeapFree*>(reinterpret_cast<upointer>(before) + before->size);
        size = reinterpret_cast<upointer>(now) - reinterpret_cast<upointer>(free);
        if (size >= 0x20) {
            free->list.Remove();
        }







        size = reinterpret_cast<upointer>(next) - reinterpret_cast<upointer>(free);
        if (size >= 0x20) {
            free->AddTbl(size);
            free->heap = before;
        }

    }



    else if (ccHeap::useEndB == (upointer)now) {
        ccHeapFree* free;
        unsigned int size;




        free = reinterpret_cast<ccHeapFree*>(reinterpret_cast<upointer>(before) + before->size);

        if (reinterpret_cast<upointer>(now) - reinterpret_cast<upointer>(free) >= 0x20) {
            free->list.Remove();
        }


        free = reinterpret_cast<ccHeapFree*>(reinterpret_cast<upointer>(before) + before->size);
        size = reinterpret_cast<upointer>(next) - reinterpret_cast<upointer>(free);
        if (size >= 0x20) {
            free->AddTbl(size);
            free->heap = before;
        }



        ccHeap::useEndB = (upointer)next;
    }











    RestoreInterrupts(dif);


}
#line 966

#line 1245
int ccMemReduce(void* adrs, unsigned int newsize)
{
    ccHeap* now; int dif; ccHeap* next; ccHeapFree* free; unsigned int size;
    now = (ccHeap*)adrs - 1;
    newsize = (newsize + 0x1F) & ~0xF;






    if (newsize == now->size) {

        return 0;
    }



    dif = DIntr();




    next = now->next;


    ccHeap::useSize -= now->size - newsize;

    if ((upointer)now < ccHeap::useEnd) {


        if (ccHeap::useEnd == (upointer)now + now->size) {
            ccHeap::useEnd = (upointer)now + newsize;
        }




        free = (ccHeapFree*)((char*)now + now->size);
        size = reinterpret_cast<upointer>(next) - reinterpret_cast<upointer>(free);
        if (size >= 0x20) {
            free->list.Remove();
        }


        free = (ccHeapFree*)((char*)now + newsize);






        size = reinterpret_cast<upointer>(next) - reinterpret_cast<upointer>(free);
        if (size >= 0x20) {
            free->AddTbl(size);
            free->heap = now;
        }


    }



    else if (ccHeap::useEndB == (upointer)now) {
        ccHeap::useEndB = (upointer)next;
    }

    now->size = newsize;














    RestoreInterrupts(dif);



    return 1;
}

#line 1634
void* ccMalloc(unsigned int size)
{
    return _ccMalloc(0, size, 0, 0);
}

#line 1636
void* ccMallocB(unsigned int size)
{
    return _ccMalloc(0, size, 0, 2);
}

#line 1638
void* ccMemalign(unsigned int align, unsigned int size)
{
    return _ccMalloc(align, size, 0, 0);
}

#line 1640
void* ccMemalignB(unsigned int align, unsigned int size)
{
    return _ccMalloc(align, size, 0, 2);
}

#line 1642
void ccFree(void* adrs)
{
    _ccFree(adrs);
}

#line 1643
void* operator new(usize size)
{
    return _ccMalloc(0, size, 0, 0);
}

#line 1644
void operator delete(void* adrs)
{
    _ccFree(adrs);
}
