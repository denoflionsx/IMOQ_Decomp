#include "math.h"
#include "ieee_words.h"

float scalbnf(float x, int n)
{
    // 1e30 and 1e-30
#if defined(VERSION_KR) || defined(VERSION_PAL)
    const float huge = 1.0e30f;
    const float tiny = 1.0e-30f;
#else
    const float huge = 0x1.93e594p+99f;
    const float tiny = 0x1.4484c0p-100f;
#endif
    int ix, k;
    unsigned int ax;

    GET_FLOAT_WORD(ix, x);
    ax = ix & 0x7FFFFFFF;
    k = ax >> 23;
    if (ax <= 0x007FFFFF) {
        return x;
    }

    k += n;
    if (k > 255) {
        return copysignf(huge, x) * huge;
    }

    if (k > 0) {
        SET_FLOAT_WORD(x, (ix & 0x807FFFFF) | (k << 23));
        return x;
    }

    if (n > 50000) {
        return copysignf(huge, x) * huge;
    }

    return copysignf(tiny, x) * tiny;
}
