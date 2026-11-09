/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved. See licenses/BSD-UC-1990.txt.
 */

#include "stdio.h"
#include "string.h"
#include "newlib_stdio.h"
#include "newlib_fvwrite.h"

typedef unsigned int size_t;

#define cantwrite(fp) ((((fp)->_flags & __SWR) == 0 || (fp)->_bf._base == 0) && __swsetup(fp))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define COPY(n) (void)memmove((void*)fp->_p, (void*)p, (size_t)(n))

#define GETIOV(extra_work)                                                                                                                                               \
    while (len == 0) {                                                                                                                                                   \
        extra_work;                                                                                                                                                      \
        p = iov->iov_base;                                                                                                                                               \
        len = iov->iov_len;                                                                                                                                              \
        iov++;                                                                                                                                                           \
    }

int __sfvwrite(register struct __sFILE* fp, register struct __suio* uio)
{
    register size_t len;
    register const char* p;
    register struct __siov* iov;
    register int w, s;
    char* nl;
    int nlknown, nldist;

    if ((len = uio->uio_resid) == 0) {
        return 0;
    }

    if (cantwrite(fp)) {
        return EOF;
    }

    iov = uio->uio_iov;
    len = 0;

    if (fp->_flags & __SNBF) {
        do {
            GETIOV(;);
            w = (*fp->_write)(fp->_cookie, p, MIN(len, BUFSIZ));
            if (w <= 0) {
                goto err;
            }
            p += w;
            len -= w;
        } while ((uio->uio_resid -= w) != 0);
    }
    else if ((fp->_flags & __SLBF) == 0) {
        do {
            GETIOV(;);
            w = fp->_w;
            // String streams consume all input even when only a prefix fits.
            if (fp->_flags & __SSTR) {
                if (len < w) {
                    w = len;
                }
                COPY(w);
                fp->_w -= w;
                fp->_p += w;
                w = len;
            }
            else if (fp->_p > fp->_bf._base && len > w) {
                COPY(w);
                fp->_p += w;
                if (fflush(fp)) {
                    goto err;
                }
            }
            else if (len >= (w = fp->_bf._size)) {
                w = (*fp->_write)(fp->_cookie, p, w);
                if (w <= 0) {
                    goto err;
                }
            }
            else {
                w = len;
                COPY(w);
                fp->_w -= w;
                fp->_p += w;
            }
            p += w;
            len -= w;
        } while ((uio->uio_resid -= w) != 0);
    }
    else {
        nlknown = 0;
        do {
            GETIOV(nlknown = 0);
            if (!nlknown) {
                nl = memchr((void*)p, '\n', len);
                nldist = nl ? nl + 1 - p : len + 1;
                nlknown = 1;
            }
            s = MIN(len, nldist);
            w = fp->_w + fp->_bf._size;
            if (fp->_p > fp->_bf._base && s > w) {
                COPY(w);
                fp->_p += w;
                if (fflush(fp)) {
                    goto err;
                }
            }
            else if (s >= (w = fp->_bf._size)) {
                w = (*fp->_write)(fp->_cookie, p, w);
                if (w <= 0) {
                    goto err;
                }
            }
            else {
                w = s;
                COPY(w);
                fp->_w -= w;
                fp->_p += w;
            }
            if ((nldist -= w) == 0) {
                if (fflush(fp)) {
                    goto err;
                }
                nlknown = 0;
            }
            p += w;
            len -= w;
        } while ((uio->uio_resid -= w) != 0);
    }
    return 0;

err:
    fp->_flags |= __SERR;
    return EOF;
}
