#include "ieee_words.h"

float modff(float x, float* iptr)
{
    int i0, j0;
    int i;

    GET_FLOAT_WORD(i0, x);
    j0 = ((i0 >> 23) & 0xFF) - 127;
    if (j0 < 23) {
        if (j0 < 0) {
            SET_FLOAT_WORD(*iptr, i0 & 0x80000000);
            return x;
        }

        i = 0x007FFFFF >> j0;
        if ((i0 & i) != 0) {
            SET_FLOAT_WORD(*iptr, i0 & ~i);
            return x - *iptr;
        }
    }

    *iptr = x;
    SET_FLOAT_WORD(x, i0 & 0x80000000);
    return x;
}
