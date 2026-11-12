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

extern float __kernel_cosf(float x, float y);
extern float __kernel_sinf(float x, float y, int iy);
extern int __ieee754_rem_pio2f(float x, float* y);

float sinf(float x)
{
    float y[2];
    float z = 0.0f;
    int n, ix;

    GET_FLOAT_WORD(ix, x);
    ix &= 0x7FFFFFFF;
    if (ix <= 0x3F490FD8) {
        return __kernel_sinf(x, z, 0);
    }

    n = __ieee754_rem_pio2f(x, y);
    switch (n & 3) {
    case 0:
        return __kernel_sinf(y[0], y[1], 1);
    case 1:
        return __kernel_cosf(y[0], y[1]);
    case 2:
        return -__kernel_sinf(y[0], y[1], 1);
    default:
        return -__kernel_cosf(y[0], y[1]);
    }
}
