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
static const double huge = 0x1.7e43c8800759cp+996;
static const double tiny = 0x1.56e1fc2f8f359p-997;

// FAKEMATCH: retail loads its 1e-300 and 1e300 operands from a constant pool after the statics. The pinned compiler reads
// the 1e-300 limit one ULP low and emits that operand as an immediate; these tentative definitions keep both in memory.
static const double D_00349DA0;
static const double D_00349DA8;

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
            return x * D_00349DA0;
        }
    }

    if (k == 0x7FF) {
        return x + x;
    }

    k += n;
    if (k > 0x7FE) {
        return copysign(D_00349DA8, x) * D_00349DA8;
    }

    if (k > 0) {
        SET_HIGH_WORD(x, (hx & 0x800FFFFF) | (k << 20));
        return x;
    }

    if (k <= -54) {
        if (n > 50000) {
            return copysign(D_00349DA8, x) * D_00349DA8;
        }

        return copysign(D_00349DA0, x) * D_00349DA0;
    }

    k += 54;
    SET_HIGH_WORD(x, (hx & 0x800FFFFF) | (k << 20));
    return x * twom54;
}

static const double D_00349DA0 = 0x1.56e1fc2f8f359p-997;
static const double D_00349DA8 = 0x1.7e43c8800759cp+996;
