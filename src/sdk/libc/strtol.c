/*-
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved. See licenses/BSD-UC-1990.txt for redistribution terms.
 */

#include "ctype.h"
#include "newlib_reent.h"

#define ERANGE 34
#define isspace(c) ((_ctype_ + 1)[(unsigned)(c)] & _S)
#define isdigit(c) ((_ctype_ + 1)[(unsigned)(c)] & _N)
#define isalpha(c) ((_ctype_ + 1)[(unsigned)(c)] & (_U | _L))
#define LONG_MAX ((long)(~0UL >> 1))
#define LONG_MIN (-LONG_MAX - 1)

// long is 64 bits wide here
long _strtol_r(struct _reent* rptr, const char* nptr, char** endptr, int base)
{
    const char* s = nptr;
    unsigned long acc;
    int c;
    unsigned long cutoff;
    int neg = 0, any, cutlim;

    do {
        c = *s++;
    } while (isspace(c));

    if (c == '-') {
        neg = 1;
        c = *s++;
    }
    else if (c == '+') {
        c = *s++;
    }

    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }

    if (base == 0) {
        base = c == '0' ? 8 : 10;
    }

    cutoff = neg ? -(unsigned long)LONG_MIN : LONG_MAX;
    cutlim = cutoff % (unsigned long)base;
    cutoff /= (unsigned long)base;
    for (acc = 0, any = 0;; c = *s++) {
        if (isdigit(c)) {
            c -= '0';
        }
        else if (isalpha(c)) {
            c -= isupper(c) ? 'A' - 10 : 'a' - 10;
        }
        else {
            break;
        }

        if (c >= base) {
            break;
        }

        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim)) {
            any = -1;
        }
        else {
            any = 1;
            acc *= base;
            acc += c;
        }
    }

    if (any < 0) {
        acc = neg ? LONG_MIN : LONG_MAX;
        rptr->_errno = ERANGE;
    }
    else if (neg) {
        acc = -acc;
    }

    if (endptr != 0) {
        *endptr = (char*)(any ? s - 1 : nptr);
    }

    return acc;
}

long strtol(const char* s, char** ptr, int base)
{
    return _strtol_r(_impure_ptr, s, ptr, base);
}
