// D:\usr\RpgUS\prog\system\sysmem.cpp
// Heap allocator. Work in progress: only the public wrappers are decompiled.
// TODO: ccHeap::InitFirst, ccHeapFree::SearchFree, ccHeapFree::AddTbl,
//       _ccMalloc, _ccFree, ccMemReduce

void* _ccMalloc(unsigned int align, unsigned int size, unsigned int unk, int type);
void _ccFree(void* p);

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

void ccFree(void* p)
{
    _ccFree(p);
}

void* operator new(unsigned int size)
{
    return _ccMalloc(0, size, 0, 0);
}

void operator delete(void* p)
{
    _ccFree(p);
}
