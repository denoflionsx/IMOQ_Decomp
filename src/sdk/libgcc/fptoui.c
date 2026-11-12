#define FLOAT
#include "libgcc_fp.h"

extern void __unpack_f(float* src, fp_number_type* dst);

unsigned int fptoui(float arg_a)
{
    fp_number_type in;

    __unpack_f(&arg_a, &in);
    if (iszero(&in) || in.sign || in.normal_exp < 0) {
        return 0;
    }

    if (in.normal_exp > 31) {
        return ~0U;
    }

    if (in.normal_exp > 30) {
        return in.fraction.ll << (in.normal_exp - 30);
    }

    return in.fraction.ll >> (30 - in.normal_exp);
}
