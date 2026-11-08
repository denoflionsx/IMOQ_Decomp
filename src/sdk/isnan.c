#include "math.h"
#include "ieee_words.h"

int isnan(double x)
{
    int hx, lx;

    EXTRACT_WORDS(hx, lx, x);
    hx &= 0x7FFFFFFF;
    hx |= (unsigned int)(lx | -lx) >> 31;
    hx = 0x7FF00000 - hx;
    return (unsigned int)hx >> 31;
}
