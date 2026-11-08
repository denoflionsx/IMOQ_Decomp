/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved. See licenses/BSD-UC-1990.txt.
 */
#ifndef NEWLIB_STDIO_H
#define NEWLIB_STDIO_H

#include "newlib_reent.h"

void __sinit(struct _reent* ptr);
int _fwalk(struct _reent* ptr, int (*callback)(struct __sFILE* fp));

#define CHECK_INIT(fp) \
    do { \
        if ((fp)->_data == 0) { \
            (fp)->_data = _REENT; \
        } \
        if (!(fp)->_data->__sdidinit) { \
            __sinit((fp)->_data); \
        } \
    } while (0)

#endif
