#include "math.h"
#include "ieee_words.h"

extern float __kernel_tanf(float x, float y, int iy);
extern int __ieee754_rem_pio2f(float x, float* y);

float tanf(float x)
{
    float y[2];
    float z = 0.0f;
    int n, ix;

    GET_FLOAT_WORD(ix, x);
    ix &= 0x7FFFFFFF;
    if (ix <= 0x3F490FDA) {
        return __kernel_tanf(x, z, 1);
    }

    n = __ieee754_rem_pio2f(x, y);
    return __kernel_tanf(y[0], y[1], 1 - ((n & 1) << 1));
}
