#include "math.h"
#include "ieee_words.h"

double copysign(double x, double y)
{
    int hx, hy;

    GET_HIGH_WORD(hx, x);
    GET_HIGH_WORD(hy, y);
    SET_HIGH_WORD(x, (hx & 0x7FFFFFFF) | (hy & 0x80000000));
    return x;
}
