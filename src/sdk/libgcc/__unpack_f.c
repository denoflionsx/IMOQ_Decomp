#define FLOAT
#include "libgcc_fp.h"
#include "ieee_words.h"

void __unpack_f(float* src, fp_number_type* dst)
{
    fractype fraction;
    int exp;
    int sign;
    ieee_float_shape_type value;

    value.value = *src;
    fraction = value.word & 0x7FFFFF;
    exp = (value.word >> 23) & 0xFF;
    sign = value.word >> 31;
    dst->sign = sign;
    if (exp == 0) {
        dst->class = CLASS_ZERO;
    }
    else {
        dst->normal_exp = exp - 127;
        dst->class = CLASS_NUMBER;
        dst->fraction.ll = (fraction << 7) | 0x40000000;
    }
}
