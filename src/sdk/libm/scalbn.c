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

static const double two54 = 1.80143985094819840000e+16;
static const double twom54 = 5.55111512312578270212e-17;
static const double huge = 1.0e+300;
static const double tiny = 1.0e-300;

double scalbn(double x, int n)
{
    int k, hx, lx;

    EXTRACT_WORDS(hx, lx, x);
    k = (hx & 0x7FF00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7FFFFFFF)) == 0) {
            return x;
        }

        x *= two54;
        GET_HIGH_WORD(hx, x);
        k = ((hx & 0x7FF00000) >> 20) - 54;
        if (n < -50000) {
            return tiny * x;
        }
    }

    if (k == 0x7FF) {
        return x + x;
    }

    k += n;
    if (k > 0x7FE) {
        return huge * copysign(huge, x);
    }

    if (k > 0) {
        SET_HIGH_WORD(x, (hx & 0x800FFFFF) | (k << 20));
        return x;
    }

    if (k <= -54) {
        if (n > 50000) {
            return huge * copysign(huge, x);
        }

        return tiny * copysign(tiny, x);
    }

    k += 54;
    SET_HIGH_WORD(x, (hx & 0x800FFFFF) | (k << 20));
    return x * twom54;
}
