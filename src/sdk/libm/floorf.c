/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "ieee_words.h"

float floorf(float x)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    const float huge = 1.0e30f;
#else
    const float huge = 0x1.93e594p+99f;
#endif
    int i0, j0, i;
    unsigned int ix;

    GET_FLOAT_WORD(i0, x);
    ix = i0 & 0x7FFFFFFF;
    j0 = (ix >> 23) - 127;
    if (j0 < 23) {
        if (j0 < 0) {
            if (huge + x > 0.0f) {
                if (i0 >= 0) {
                    i0 = 0;
                }
                else if (ix > 0x007FFFFF) {
                    i0 = 0xBF800000;
                }
            }
        }
        else {
            i = 0x007FFFFF >> j0;
            if ((i0 & i) == 0) {
                return x;
            }

            if (huge + x > 0.0f) {
                if (i0 < 0) {
                    i0 += 0x00800000 >> j0;
                }

                i0 &= ~i;
            }
        }

        SET_FLOAT_WORD(x, i0);
    }

    return x;
}
