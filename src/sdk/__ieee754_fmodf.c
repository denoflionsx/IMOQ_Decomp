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

static const float Zero[2] = { 0.0f, -0.0f };

float __ieee754_fmodf(float x, float y)
{
    int n, hx, hy, hz, ix, iy, sx;

    GET_FLOAT_WORD(hx, x);
    GET_FLOAT_WORD(hy, y);
    sx = hx & 0x80000000;
    hx ^= sx;
    hy &= 0x7FFFFFFF;
    // Retail rejects zero and subnormal divisors before integer reduction.
    if (hy <= 0x007FFFFF) {
        return (x * y) / (x * y);
    }
    if (hx < hy) {
        return x;
    }
    if (hx == hy) {
        return Zero[(unsigned int)sx >> 31];
    }
    ix = (hx >> 23) - 127;
    iy = (hy >> 23) - 127;
    if (ix >= -126) {
        hx = (hx & 0x007FFFFF) | 0x00800000;
    }
    else {
        n = -126 - ix;
        hx <<= n;
    }
    if (iy >= -126) {
        hy = (hy & 0x007FFFFF) | 0x00800000;
    }
    else {
        n = -126 - iy;
        hy <<= n;
    }
    n = ix - iy;
    while (n--) {
        hz = hx - hy;
        if (hz < 0) {
            hx += hx;
        }
        else {
            if (hz == 0) {
                return Zero[(unsigned int)sx >> 31];
            }
            hx = hz + hz;
        }
    }
    hz = hx - hy;
    if (hz >= 0) {
        hx = hz;
    }
    if (hx == 0) {
        return Zero[(unsigned int)sx >> 31];
    }
    while (hx < 0x00800000) {
        hx += hx;
        iy--;
    }
    if (iy >= -126) {
        hx = (hx - 0x00800000) | ((iy + 127) << 23);
        SET_FLOAT_WORD(x, hx | sx);
    }
    else {
        n = -126 - iy;
        hx >>= n;
        SET_FLOAT_WORD(x, hx | sx);
    }
    return x;
}
