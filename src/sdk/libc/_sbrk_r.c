#include "newlib_reent.h"

typedef ssize ptrdiff_t;

extern int errno;
extern void* sbrk(ptrdiff_t incr);

void* _sbrk_r(struct _reent* ptr, ptrdiff_t incr)
{
    void* ret;

    errno = 0;
    if ((ret = sbrk(incr)) == (void*)-1 && errno != 0) {
        ptr->_errno = errno;
    }

    return ret;
}
