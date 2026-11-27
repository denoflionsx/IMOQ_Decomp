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

static const float atanhi[4] = {
    0x1.dac6700000000p-2f,
    0x1.921fb40000000p-1f,
    0x1.f730bc0000000p-1f,
    0x1.921fb40000000p+0f
};

static const float atanlo[4] = {
    0x1.586ed20000000p-28f,
    0x1.4442d00000000p-25f,
    0x1.281f680000000p-25f,
    0x1.4442d00000000p-24f
};

static const float aT[11] = {
    0x1.5555560000000p-2f,
    -0x1.99999a0000000p-3f,
    0x1.24924a0000000p-3f,
    -0x1.c71c700000000p-4f,
    0x1.745cdc0000000p-4f,
    -0x1.3b0f2a0000000p-4f,
    0x1.10d66a0000000p-4f,
    -0x1.dde2d60000000p-5f,
    0x1.97b4b20000000p-5f,
    -0x1.2b44420000000p-5f,
    0x1.0ad3ae0000000p-6f
};

static const float one = 1.0f;
static const float huge = 0x1.93e594p+99f;

float atanf(float x)
{
    float w, s1, s2, z;
    int ix, hx, id;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7FFFFFFF;
    if (ix >= 0x50800000) {
        if (hx > 0) {
            return atanhi[3] + atanlo[3];
        }

        return -atanhi[3] - atanlo[3];
    }

    if (ix < 0x3EE00000) {
        if (ix < 0x31000000) {
            if (huge + x > one) {
                return x;
            }
        }

        id = -1;
    }
    else {
        x = fabsf(x);
        if (ix < 0x3F980000) {
            if (ix < 0x3F300000) {
                id = 0;
                x = (2.0f * x - one) / (2.0f + x);
            }
            else {
                id = 1;
                x = (x - one) / (x + one);
            }
        }
        else {
            if (ix < 0x401C0000) {
                id = 2;
                x = (x - 1.5f) / (one + 1.5f * x);
            }
            else {
                id = 3;
                x = -1.0f / x;
            }
        }
    }

    z = x * x;
    w = z * z;
    s1 = z * (aT[0] + w * (aT[2] + w * (aT[4] + w * (aT[6] + w * (aT[8] + w * aT[10])))));
    s2 = w * (aT[1] + w * (aT[3] + w * (aT[5] + w * (aT[7] + w * aT[9]))));
    if (id < 0) {
        return x - x * (s1 + s2);
    }
    else {
        z = atanhi[id] - ((x * (s1 + s2) - atanlo[id]) - x);
        return hx < 0 ? -z : z;
    }
}
