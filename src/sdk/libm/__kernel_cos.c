/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "ieee_words.h"

static const double one = 1.0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
static const double C1 = 4.16666666666666019037e-02;
static const double C2 = -1.38888888888741095749e-03;
static const double C3 = 2.48015872894767294178e-05;
static const double C4 = -2.75573143513906633035e-07;
static const double C5 = 2.08757232129817482790e-09;
static const double C6 = -1.13596475577881948265e-11;
#else
static const double C1 = 0x1.555555555554cp-5;
static const double C2 = -0x1.6c16c16c15177p-10;
static const double C3 = 0x1.a01a019cb1590p-16;
static const double C4 = -0x1.27e4f809c52adp-22;
static const double C5 = 0x1.1ee9ebdb4b1c4p-29;
static const double C6 = -0x1.8fae9be8838d4p-37;
#endif

double __kernel_cos(double x, double y)
{
    double a, hz, z, r, qx;
    int ix;

    GET_HIGH_WORD(ix, x);
    ix &= 0x7FFFFFFF;
    if (ix < 0x3E400000) {
        if ((int)x == 0) {
            return one;
        }
    }

    z = x * x;
    r = z * (C1 + z * (C2 + z * (C3 + z * (C4 + z * (C5 + z * C6)))));
    if (ix < 0x3FD33333) {
        return one - (0.5 * z - (z * r - x * y));
    }
    else {
        if (ix > 0x3FE90000) {
            qx = 0.28125;
        }
        else {
            INSERT_WORDS(qx, ix - 0x00200000, 0);
        }

        hz = 0.5 * z - qx;
        a = one - qx;
        return a - (hz - (z * r - x * y));
    }
}
