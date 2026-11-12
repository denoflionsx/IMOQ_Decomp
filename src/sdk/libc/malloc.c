#include "stdlib.h"
#include "newlib_reent.h"

typedef unsigned int size_t;

extern void __malloc_lock(struct _reent* ptr);
extern void __malloc_unlock(struct _reent* ptr);
extern void* _malloc_r(struct _reent* ptr, size_t nbytes);
extern void _free_r(struct _reent* ptr, void* aptr);

void* malloc(size_t nbytes)
{
    void* ptr;

    __malloc_lock(_impure_ptr);
    ptr = _malloc_r(_impure_ptr, nbytes);
    __malloc_unlock(_impure_ptr);
    return ptr;
}

void free(void* aptr)
{
    __malloc_lock(_impure_ptr);
    _free_r(_impure_ptr, aptr);
    __malloc_unlock(_impure_ptr);
}
