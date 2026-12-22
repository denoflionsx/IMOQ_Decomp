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

extern float fabsf(float x);
extern float __ieee754_sqrtf(float x);

float __ieee754_asinf(float x)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    const float one = 1.0f;
    const float huge = 1.0e30f;
    const float pio2_hi = 1.5707962513e+00f;
    const float pio2_lo = 7.5497894159e-08f;
    const float pio4_hi = 7.8539818525e-01f;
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
    const float huge = 0x1.93e594p+99f;
    const float pio2_hi = 0x1.921fb4p+0f;
    const float pio2_lo = 0x1.4442dp-24f;
    const float pio4_hi = 0x1.921fb6p-1f;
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
    float t, w, p, q, c, r, s;
    int hx, ix;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7FFFFFFF;
    if (ix == 0x3F800000) {
        return x * pio2_hi + x * pio2_lo;
    }
    else if (ix > 0x3F800000) {
        return (x - x) / (x - x);
    }
    else if (ix < 0x3F000000) {
        if (ix < 0x32000000) {
            if (huge + x > one) {
                return x;
            }
        }
        else {
            t = x * x;
            p = t * (pS0 + t * (pS1 + t * (pS2 + t * (pS3 + t * (pS4 + t * pS5)))));
            q = one + t * (qS1 + t * (qS2 + t * (qS3 + t * qS4)));
            w = p / q;
            return x + x * w;
        }
    }

    w = one - fabsf(x);
    t = w * 0.5f;
    p = t * (pS0 + t * (pS1 + t * (pS2 + t * (pS3 + t * (pS4 + t * pS5)))));
    q = one + t * (qS1 + t * (qS2 + t * (qS3 + t * qS4)));
    s = __ieee754_sqrtf(t);
    if (ix >= 0x3F79999A) {
        w = p / q;
        t = pio2_hi - (2.0f * (s + s * w) - pio2_lo);
    }
    else {
        int iw;

        // Truncated root in w; c corrects it
        w = s;
        GET_FLOAT_WORD(iw, w);
        SET_FLOAT_WORD(w, iw & 0xFFFFF000);
        c = (t - w * w) / (s + w);
        r = p / q;
        p = 2.0f * s * r - (pio2_lo - 2.0f * c);
        q = pio4_hi - 2.0f * w;
        t = pio4_hi - (p - q);
    }

    if (hx > 0) {
        return t;
    }
    else {
        return -t;
    }
}
