#include "ieee_words.h"

float __ieee754_sqrtf(float x)
{
    int ix, m, q, s, t;
    unsigned int r;
    float z;

    GET_FLOAT_WORD(ix, x);
    if ((unsigned int)(ix & 0x7FFFFFFF) <= 0x007FFFFFU) {
        return x;
    }
    if (ix < 0) {
        return (x - x) / (x - x);
    }
    m = ix >> 23;
    m -= 127;
    ix = (ix & 0x007FFFFF) | 0x00800000;
    ix <<= m & 1;
    m >>= 1;
    ix += ix;
    q = s = 0;
    r = 0x01000000;
    while (r != 0) {
        t = s + r;
        if (t <= ix) {
            s = t + r;
            ix -= t;
            q += r;
        }
        ix += ix;
        r >>= 1;
    }
    if (ix != 0) {
        q += q & 1;
    }
    ix = (q >> 1) + 0x3F000000;
    ix += m << 23;
    SET_FLOAT_WORD(z, ix);
    return z;
}
