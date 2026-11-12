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

extern float __ieee754_sqrtf(float x);

float __ieee754_acosf(float x)
{
    const float one = 0x1.0p+0f;
    const float pi = 0x1.921fb4p+1f;
    const float pio2_hi = 0x1.921fb4p+0f;
    // Nearest single-precision values for the endpoint sums.
    const float pi_rounded = 0x1.921fb6p+1f;
    const float pio2_rounded = 0x1.921fb6p+0f;
    const float pio2_lo = 0x1.4442dp-24f;
    const float pS0 = 0x1.555556p-3f;
    const float pS1 = -0x1.4d612p-2f;
    const float pS2 = 0x1.9c155p-3f;
    const float pS3 = -0x1.48228cp-5f;
    const float pS4 = 0x1.9efe08p-11f;
    const float pS5 = 0x1.23de1p-15f;
    const float qS1 = -0x1.33a272p+1f;
    const float qS2 = 0x1.02ae5ap+1f;
    const float qS3 = -0x1.6066c2p-1f;
    const float qS4 = 0x1.3b8c5cp-4f;
    float z, p, q, r, w, s, c, df;
    int hx, ix;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7FFFFFFF;
    if (ix == 0x3F800000) {
        if (hx > 0) {
            return 0.0f;
        }
        else {
            return pi_rounded;
        }
    }
    else if (ix > 0x3F800000) {
        return (x - x) / (x - x);
    }
    if (ix < 0x3F000000) {
        if (ix <= 0x23000000) {
            return pio2_rounded;
        }
        z = x * x;
        p = z * (pS0 + z * (pS1 + z * (pS2 + z * (pS3 + z * (pS4 + z * pS5)))));
        q = one + z * (qS1 + z * (qS2 + z * (qS3 + z * qS4)));
        r = p / q;
        return pio2_hi - (x - (pio2_lo - x * r));
    }
    else if (hx < 0) {
        z = (one + x) * 0.5f;
        p = z * (pS0 + z * (pS1 + z * (pS2 + z * (pS3 + z * (pS4 + z * pS5)))));
        q = one + z * (qS1 + z * (qS2 + z * (qS3 + z * qS4)));
        s = __ieee754_sqrtf(z);
        r = p / q;
        w = r * s - pio2_lo;
        return pi - 2.0f * (s + w);
    }
    else {
        int idf;

        z = (one - x) * 0.5f;
        s = __ieee754_sqrtf(z);
        // Recover the root residual after truncating its low twelve mantissa bits.
        df = s;
        GET_FLOAT_WORD(idf, df);
        SET_FLOAT_WORD(df, idf & 0xFFFFF000);
        c = (z - df * df) / (s + df);
        p = z * (pS0 + z * (pS1 + z * (pS2 + z * (pS3 + z * (pS4 + z * pS5)))));
        q = one + z * (qS1 + z * (qS2 + z * (qS3 + z * qS4)));
        r = p / q;
        w = r * s + c;
        return 2.0f * (df + w);
    }
}
