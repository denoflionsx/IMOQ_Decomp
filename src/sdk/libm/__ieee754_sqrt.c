/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "ieee_words.h"

double __ieee754_sqrt(double x)
{
    const double one = 1.0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    const double tiny = 1.0e-300;
#else
    const double tiny = 0x1.56e1fc2f8f359p-997;
#endif
    double z;
    int sign = 0x80000000;
    unsigned int r, t1, s1, ix1, q1;
    int ix0, s0, q, m, t, i;

    EXTRACT_WORDS(ix0, ix1, x);
    if ((ix0 & 0x7FF00000) == 0x7FF00000) {
        return x * x + x;
    }

    if (ix0 <= 0) {
        if (((ix0 & ~sign) | ix1) == 0) {
            return x;
        }
        else if (ix0 < 0) {
            return (x - x) / (x - x);
        }
    }

    m = ix0 >> 20;
    if (m == 0) {
        while (ix0 == 0) {
            m -= 21;
            ix0 |= ix1 >> 11;
            ix1 <<= 21;
        }

        for (i = 0; (ix0 & 0x00100000) == 0; i++) {
            ix0 <<= 1;
        }

        m -= i - 1;
        ix0 |= ix1 >> (32 - i);
        ix1 <<= i;
    }

    m -= 1023;
    ix0 = (ix0 & 0x000FFFFF) | 0x00100000;
    if (m & 1) {
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
    }

    m >>= 1;
    ix0 += ix0 + ((ix1 & sign) >> 31);
    ix1 += ix1;

    // Root bit by bit; ix0:ix1 keeps the remainder
    q = q1 = s0 = s1 = 0;
    r = 0x00200000;
    while (r != 0) {
        t = s0 + r;
        if (t <= ix0) {
            s0 = t + r;
            ix0 -= t;
            q += r;
        }

        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    r = sign;
    while (r != 0) {
        t1 = s1 + r;
        t = s0;
        if (t < ix0 || (t == ix0 && t1 <= ix1)) {
            s1 = t1 + r;
            if ((t1 & sign) == sign && (s1 & sign) == 0) {
                s0 += 1;
            }

            ix0 -= t;
            if (ix1 < t1) {
                ix0 -= 1;
            }

            ix1 -= t1;
            q1 += r;
        }

        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    // Nonzero remainder: round the result
    if ((ix0 | ix1) != 0) {
        z = one - tiny;
        if (z >= one) {
            z = one + tiny;
            if (q1 == 0xFFFFFFFFU) {
                q1 = 0;
                q += 1;
            }
            else if (z > one) {
                if (q1 == 0xFFFFFFFEU) {
                    q += 1;
                }

                q1 += 2;
            }
            else {
                q1 += q1 & 1;
            }
        }
    }

    ix0 = (q >> 1) + 0x3FE00000;
    ix1 = q1 >> 1;
    if ((q & 1) == 1) {
        ix1 |= sign;
    }

    ix0 += m << 20;
    INSERT_WORDS(z, ix0, ix1);
    return z;
}
