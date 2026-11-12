#include "newlib_malloc.h"

void* _calloc_r(struct _reent* ptr, unsigned int count, unsigned int size)
{
    struct malloc_chunk* p;
    INTERNAL_SIZE_T csz;
    INTERNAL_SIZE_T sz = count * size;
    void* mem;

    mem = _malloc_r(ptr, sz);
    if (mem == 0) {
        return 0;
    }
    else {
        p = mem2chunk(mem);
        csz = chunksize(p);
        MALLOC_ZERO(mem, csz - SIZE_SZ);
        return mem;
    }
}
