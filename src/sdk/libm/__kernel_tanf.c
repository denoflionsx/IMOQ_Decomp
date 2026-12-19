// Float conversion originally by Ian Lance Taylor, Cygnus Support.

/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "ieee_words.h"

extern float fabsf(float x);

static const float one = 1.0f;
static const float pio4 = 7.8539812565e-01f;
static const float pio4lo = 3.7748947079e-08f;
static const float T[13] = {
    3.3333334327e-01f,
    1.3333334029e-01f,
    5.3968254477e-02f,
    2.1869488060e-02f,
    8.8632395491e-03f,
    3.5920790397e-03f,
    1.4562094584e-03f,
    5.8804126456e-04f,
    2.4646313977e-04f,
    7.8179444245e-05f,
    7.1407252108e-05f,
    -1.8558637748e-05f,
    2.5907305826e-05f
};

float __kernel_tanf(float x, float y, int iy)
{
    float z, r, v, w, s;
    int ix, hx;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7FFFFFFF;
    if (ix < 0x31800000) {
        if ((int)x == 0) {
            if ((ix | (iy + 1)) == 0) {
                return one / fabsf(x);
            }

            return iy == 1 ? x : -one / x;
        }
    }

    if (ix >= 0x3F2CA140) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }

        z = pio4 - x;
        w = pio4lo - y;
        x = z + w;
        y = 0.0f;
    }

    z = x * x;
    w = z * z;
    r = T[1] + w * (T[3] + w * (T[5] + w * (T[7] + w * (T[9] + w * T[11]))));
    v = z * (T[2] + w * (T[4] + w * (T[6] + w * (T[8] + w * (T[10] + w * T[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += T[0] * s;
    w = x + r;
    if (ix >= 0x3F2CA140) {
        v = (float)iy;
        return (float)(1 - ((hx >> 30) & 2)) * (v - 2.0f * (x - (w * w / (w + v) - r)));
    }

    if (iy == 1) {
        return w;
    }
    else {
        float a, t;
        int i;

        // Computes -1/(x + r) accurately
        z = w;
        GET_FLOAT_WORD(i, z);
        SET_FLOAT_WORD(z, i & 0xFFFFF000);
        v = r - (z - x);
        t = a = -1.0f / w;
        GET_FLOAT_WORD(i, t);
        SET_FLOAT_WORD(t, i & 0xFFFFF000);
        s = 1.0f + t * z;
        return t + a * (s + t * v);
    }
}
