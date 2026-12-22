/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "ieee_words.h"

float __kernel_sinf(float x, float y, int iy)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    const float S1 = -1.6666667163e-01f;
    const float S2 = 8.3333337680e-03f;
    const float S3 = -1.9841270114e-04f;
    const float S4 = 2.7557314297e-06f;
    const float S5 = -2.5050759689e-08f;
    const float S6 = 1.5896910177e-10f;
#else
    const float S1 = -0x1.5555560000000p-3f;
    const float S2 = 0x1.1111120000000p-7f;
    const float S3 = -0x1.a01a020000000p-13f;
    const float S4 = 0x1.71de360000000p-19f;
    const float S5 = -0x1.ae5e680000000p-26f;
    const float S6 = 0x1.5d93a60000000p-33f;
#endif
    float z, r, v;
    int ix;

    GET_FLOAT_WORD(ix, x);
    ix &= 0x7FFFFFFF;
    if (ix < 0x32000000) {
        if ((int)x == 0) {
            return x;
        }
    }

    z = x * x;
    v = z * x;
    r = S2 + z * (S3 + z * (S4 + z * (S5 + z * S6)));
    if (iy == 0) {
        return x + v * (S1 + z * r);
    }

    return x - ((z * (0.5f * y - v * r) - y) - v * S1);
}
