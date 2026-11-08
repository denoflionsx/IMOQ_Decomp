#include "math.h"
#include "ieee_words.h"

float copysignf(float x, float y)
{
    int ix, iy;

    GET_FLOAT_WORD(ix, x);
    GET_FLOAT_WORD(iy, y);
    SET_FLOAT_WORD(x, (ix & 0x7FFFFFFF) | (iy & 0x80000000));
    return x;
}
