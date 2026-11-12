// Float conversion originally by Ian Lance Taylor, Cygnus Support.

/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "ieee_words.h"

float __ieee754_sqrtf(float x)
{
    int ix, m, q, s, t, i;
    unsigned int hx;
    unsigned int r;
    float z;

    GET_FLOAT_WORD(ix, x);
    hx = ix & 0x7FFFFFFF;
    if (!FLT_UWORD_IS_FINITE(hx)) {
        return x * x + x;
    }

    if (FLT_UWORD_IS_ZERO(hx)) {
        return x;
    }

    if (ix < 0) {
        return (x - x) / (x - x);
    }

    m = ix >> 23;
    if (FLT_UWORD_IS_SUBNORMAL(hx)) {
        for (i = 0; (ix & 0x00800000) == 0; i++) {
            ix <<= 1;
        }

        m -= i - 1;
    }

    m -= 127;
    ix = (ix & 0x007FFFFF) | 0x00800000;
    if (m & 1) {
        ix += ix;
    }

    m >>= 1;
    ix += ix;
    q = s = 0;
    r = 0x01000000;
    while (r != 0) {
        t = s + r;
        if (t <= ix) {
            s = t + r;
            ix -= t;
            q += r;
        }

        ix += ix;
        r >>= 1;
    }

    if (ix != 0) {
        q += q & 1;
    }

    ix = (q >> 1) + 0x3F000000;
    ix += m << 23;
    SET_FLOAT_WORD(z, ix);
    return z;
}
