/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "ieee_words.h"

float __kernel_cosf(float x, float y)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    const float C1 = 4.1666667908e-02f;
    const float C2 = -1.3888889225e-03f;
    const float C3 = 2.4801587642e-05f;
    const float C4 = -2.7557314297e-07f;
    const float C5 = 2.0875723372e-09f;
    const float C6 = -1.1359647598e-11f;
#else
    const float C1 = 0x1.555556p-5f;
    const float C2 = -0x1.6c16c2p-10f;
    const float C3 = 0x1.a01a02p-16f;
    const float C4 = -0x1.27e4f8p-22f;
    const float C5 = 0x1.1ee9ecp-29f;
    const float C6 = -0x1.8fae9cp-37f;
#endif
    float a, hz, z, r, qx;
    int ix;

    GET_FLOAT_WORD(ix, x);
    ix &= 0x7FFFFFFF;
    if (ix < 0x32000000) {
        if ((int)x == 0) {
            return 1.0f;
        }
    }

    z = x * x;
    r = z * (C1 + z * (C2 + z * (C3 + z * (C4 + z * (C5 + z * C6)))));
    if (ix < 0x3E99999A) {
        return 1.0f - (0.5f * z - (z * r - x * y));
    }

    if (ix > 0x3F480000) {
        qx = 0.28125f;
    }
    else {
        SET_FLOAT_WORD(qx, ix - 0x01000000);
    }

    hz = 0.5f * z - qx;
    a = 1.0f - qx;
    return a - (hz - (z * r - x * y));
}
