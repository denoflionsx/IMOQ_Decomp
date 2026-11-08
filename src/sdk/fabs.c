#include "math.h"
#include "ieee_words.h"

double fabs(double x)
{
    int high;

    GET_HIGH_WORD(high, x);
    SET_HIGH_WORD(x, high & 0x7FFFFFFF);
    return x;
}
