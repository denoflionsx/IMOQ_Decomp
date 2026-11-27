/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "ieee_words.h"

static const double half = 0x1.0000000000000p-1;
static const double S1 = -0x1.5555555555549p-3;
static const double S2 = 0x1.111111110f8a6p-7;
static const double S3 = -0x1.a01a019c161d5p-13;
static const double S4 = 0x1.71de357b1fe7dp-19;
static const double S5 = -0x1.ae5e68a2b9cebp-26;
static const double S6 = 0x1.5d93a5acfd57cp-33;

double __kernel_sin(double x, double y, int iy)
{
    const double S6 = 0x1.5d93a5acfd57cp-33;
    const double S5 = -0x1.ae5e68a2b9cebp-26;
    const double S4 = 0x1.71de357b1fe7dp-19;
    const double S3 = -0x1.a01a019c161d5p-13;
    const double S2 = 0x1.111111110f8a6p-7;
    const double S1 = -0x1.5555555555549p-3;
    double z, r, v;
    int ix;

    GET_HIGH_WORD(ix, x);
    ix &= 0x7FFFFFFF;
    if (ix < 0x3E400000) {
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

    return x - ((z * (0.5 * y - v * r) - y) - v * S1);
}
