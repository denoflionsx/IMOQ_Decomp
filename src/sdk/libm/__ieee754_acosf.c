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
#if defined(VERSION_KR) || defined(VERSION_PAL)
    const float one = 1.0f;
    const float pi = 3.1415925026e+00f;
    const float pio2_hi = 1.5707962513e+00f;

    // Rounded sums pi + 2*pio2_lo and pio2_hi + pio2_lo
    const float pi_rounded = 3.1415927410e+00f;
    const float pio2_rounded = 1.5707963705e+00f;
    const float pio2_lo = 7.5497894159e-08f;
    const float pS0 = 1.6666667163e-01f;
    const float pS1 = -3.2556581497e-01f;
    const float pS2 = 2.0121252537e-01f;
    const float pS3 = -4.0055535734e-02f;
    const float pS4 = 7.9153501429e-04f;
    const float pS5 = 3.4793309169e-05f;
    const float qS1 = -2.4033949375e+00f;
    const float qS2 = 2.0209457874e+00f;
    const float qS3 = -6.8828397989e-01f;
    const float qS4 = 7.7038154006e-02f;
#else
    const float one = 0x1.0p+0f;
    const float pi = 0x1.921fb4p+1f;
    const float pio2_hi = 0x1.921fb4p+0f;

    // Rounded sums pi + 2*pio2_lo and pio2_hi + pio2_lo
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
#endif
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

        // Truncated root in df; c corrects it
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
