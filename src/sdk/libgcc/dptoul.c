#include "libgcc_fp.h"

extern void __unpack_d(double* src, fp_number_type* dst);

unsigned int dptoul(double arg_a)
{
    fp_number_type in;

    __unpack_d(&arg_a, &in);
    if (iszero(&in)) {
        return 0;
    }

    if (isnan(&in)) {
        return 0;
    }

    if (in.sign) {
        return 0;
    }

    if (isinf(&in)) {
        return ~0U;
    }

    if (in.normal_exp < 0) {
        return 0;
    }

    if (in.normal_exp > 31) {
        return ~0U;
    }

    if (in.normal_exp > 60) {
        return in.fraction.ll << (in.normal_exp - 60);
    }

    return in.fraction.ll >> (60 - in.normal_exp);
}
