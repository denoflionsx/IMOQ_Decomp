/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved. See licenses/BSD-UC-1990.txt for redistribution terms.
 */

#include "stdio.h"
#include "string.h"
#include "newlib_stdio.h"

#define NDYNAMIC 4
#define ENOMEM 12

extern void* _malloc_r(struct _reent* ptr, unsigned int size);
static void std(struct __sFILE* ptr, int flags, int file, struct _reent* data)
{
    ptr->_p = 0;
    ptr->_r = 0;
    ptr->_w = 0;
    ptr->_flags = flags;
    ptr->_file = file;
    ptr->_bf._base = 0;
    ptr->_bf._size = 0;
    ptr->_lbfsize = 0;
    ptr->_cookie = ptr;
    ptr->_read = __sread;
    ptr->_write = __swrite;
    ptr->_seek = __sseek;
    ptr->_close = __sclose;
    ptr->_data = data;
}

struct _glue* __sfmoreglue(struct _reent* d, register int n)
{
    struct _glue* g;
    struct __sFILE* p;

    g = _malloc_r(d, sizeof(*g) + n * sizeof(struct __sFILE));
    if (g == 0) {
        return 0;
    }
    p = (struct __sFILE*)(g + 1);
    g->_next = 0;
    g->_niobs = n;
    g->_iobs = p;
    memset(p, 0, n * sizeof(struct __sFILE));
    return g;
}

struct __sFILE* __sfp(struct _reent* d)
{
    struct __sFILE* fp;
    int n;
    struct _glue* g;

    if (!d->__sdidinit) {
        __sinit(d);
    }
    for (g = &d->__sglue;; g = g->_next) {
        for (fp = g->_iobs, n = g->_niobs; --n >= 0; fp++) {
            if (fp->_flags == 0) {
                goto found;
            }
        }
        if (g->_next == 0 && (g->_next = __sfmoreglue(d, NDYNAMIC)) == 0) {
            break;
        }
    }
    d->_errno = ENOMEM;
    return 0;
found:
    // Reserve the slot before the caller installs its actual stream flags.
    fp->_flags = 1;
    fp->_p = 0;
    fp->_w = 0;
    fp->_r = 0;
    fp->_bf._base = 0;
    fp->_bf._size = 0;
    fp->_lbfsize = 0;
    fp->_file = -1;
    fp->_ub._base = 0;
    fp->_ub._size = 0;
    fp->_lb._base = 0;
    fp->_lb._size = 0;
    fp->_data = d;
    return fp;
}

void _cleanup_r(struct _reent* ptr)
{
    (void)_fwalk(ptr, fflush);
}

void _cleanup(void)
{
    _cleanup_r(_REENT);
}

void __sinit(struct _reent* s)
{
    s->__cleanup = _cleanup_r;
    s->__sdidinit = 1;
    std(s->__sf + 0, __SRD, 0, s);
    std(s->__sf + 1, __SWR | __SLBF, 1, s);
    std(s->__sf + 2, __SWR | __SNBF, 2, s);
    s->__sglue._next = 0;
    s->__sglue._niobs = 3;
    s->__sglue._iobs = &s->__sf[0];
}
