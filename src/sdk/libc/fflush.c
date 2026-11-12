/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved. See licenses/BSD-UC-1990.txt.
 */

#include "stdio.h"
#include "newlib_stdio.h"

int fflush(register struct __sFILE* fp)
{
    register unsigned char* p;
    register int n, t;

    if (fp == 0) {
        return _fwalk(_REENT, fflush);
    }
    CHECK_INIT(fp);
    t = fp->_flags;
    if ((t & __SWR) == 0 || (p = fp->_bf._base) == 0) {
        return 0;
    }
    n = fp->_p - p;
    // Reset before the write callback can change buffering or longjmp.
    fp->_p = p;
    fp->_w = t & (__SLBF | __SNBF) ? 0 : fp->_bf._size;
    while (n > 0) {
        t = fp->_write(fp->_cookie, (char*)p, n);
        if (t <= 0) {
            fp->_flags |= __SERR;
            return EOF;
        }
        p += t;
        n -= t;
    }
    return 0;
}
