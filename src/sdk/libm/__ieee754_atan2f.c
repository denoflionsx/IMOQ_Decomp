// Float conversion originally by Ian Lance Taylor, Cygnus Support.

/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "math.h"
#include "ieee_words.h"

extern float atanf(float x);
extern float fabsf(float x);

float __ieee754_atan2f(float y, float x)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    const float pi_o_2 = 1.5707963705e+00f;
    const float pi = 3.1415925026e+00f;
    const float pi_lo = 1.5099578832e-07f;
    const float pi_o_2_hi = pi_o_2 + 0.5f * pi_lo;
#else
    const float pi_o_2 = 0x1.921fb6p+0f;
    const float pi = 0x1.921fb4p+1f;
    const float pi_o_2_hi = 0x1.921fb8p+0f;
    const float pi_lo = 0x1.4442dp-23f;
#endif
    float z;
    int k, m, hx, hy, ix, iy;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7FFFFFFF;
    GET_FLOAT_WORD(hy, y);
    iy = hy & 0x7FFFFFFF;
    if (hx == 0x3F800000) {
        return atanf(y);
    }

    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);

    // EE treats subnormals as zero
    if (iy <= 0x007FFFFF) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return pi;
        case 3:
            return -pi;
        }
    }

    if (ix <= 0x007FFFFF) {
        return hy < 0 ? -pi_o_2 : pi_o_2;
    }

    k = (iy - ix) >> 23;
    if (k > 60) {
        z = pi_o_2_hi;
    }
    else if (hx < 0 && k < -60) {
        z = 0.0f;
    }
    else {
        z = atanf(fabsf(y / x));
    }

    switch (m) {
    case 0:
        return z;
    case 1: {
        unsigned int zh;

        GET_FLOAT_WORD(zh, z);
        SET_FLOAT_WORD(z, zh ^ 0x80000000);
        return z;
    }
    case 2:
        return pi - (z - pi_lo);
    default:
        return (z - pi_lo) - pi;
    }
}
