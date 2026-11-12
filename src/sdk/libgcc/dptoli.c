#include "libgcc_fp.h"

extern void __unpack_d(double* src, fp_number_type* dst);

int dptoli(double arg_a)
{
    fp_number_type in;
    int tmp;

    __unpack_d(&arg_a, &in);
    if (iszero(&in) || isnan(&in)) {
        return 0;
    }

    if (isinf(&in)) {
        return in.sign ? (-2147483647 - 1) : 2147483647;
    }

    if (in.normal_exp < 0) {
        return 0;
    }

    if (in.normal_exp > 30) {
        return in.sign ? (-2147483647 - 1) : 2147483647;
    }

    tmp = in.fraction.ll >> (60 - in.normal_exp);
    return in.sign ? -tmp : tmp;
}
