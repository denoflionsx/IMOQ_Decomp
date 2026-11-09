/*
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 */

#include "ieee_words.h"

#define INSERT_WORDS(d, ix0, ix1) \
    do { \
        ieee_double_shape_type iw_u; \
        iw_u.parts.msw = (ix0); \
        iw_u.parts.lsw = (ix1); \
        (d) = iw_u.value; \
    } while (0)

extern const double D_00349D78;

double floor(double x)
{
    int i0, i1, j0;
    unsigned int i, j;

    EXTRACT_WORDS(i0, i1, x);
    j0 = ((i0 >> 20) & 0x7FF) - 0x3FF;
    if (j0 < 20) {
        if (j0 < 0) {
            if (x + D_00349D78 > 0.0) {
                if (i0 >= 0) {
                    i0 = i1 = 0;
                }
                else if (((i0 & 0x7FFFFFFF) | i1) != 0) {
                    i0 = 0xBFF00000;
                    i1 = 0;
                }
            }
        }
        else {
            i = 0x000FFFFF >> j0;
            if (((i0 & i) | i1) == 0) {
                return x;
            }
            if (x + D_00349D78 > 0.0) {
                if (i0 < 0) {
                    i0 += 0x00100000 >> j0;
                }
                i0 &= ~i;
                i1 = 0;
            }
        }
    }
    else if (j0 > 51) {
        if (j0 == 0x400) {
            return x + x;
        }
        return x;
    }
    else {
        i = 0xFFFFFFFFU >> (j0 - 20);
        if ((i1 & i) == 0) {
            return x;
        }
        if (x + D_00349D78 > 0.0) {
            if (i0 < 0) {
                if (j0 == 20) {
                    i0 += 1;
                }
                else {
                    j = i1 + (1 << (52 - j0));
                    if (j < (unsigned int)i1) {
                        i0 += 1;
                    }
                    i1 = j;
                }
            }
            i1 &= ~i;
        }
    }
    INSERT_WORDS(x, i0, i1);
    return x;
}

const double D_00349D78 = 0x1.7e43c8800759cp+996;
