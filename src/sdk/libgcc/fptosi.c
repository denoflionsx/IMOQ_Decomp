#define FLOAT
#include "libgcc_fp.h"

extern void __unpack_f(float* src, fp_number_type* dst);

int fptosi(float arg_a)
{
    fp_number_type in;
    unsigned int tmp;

    __unpack_f(&arg_a, &in);
    if (iszero(&in) || in.normal_exp < 0) {
        return 0;
    }

    if (in.normal_exp > 30) {
        return in.sign ? (-2147483647 - 1) : 2147483647;
    }

    tmp = in.fraction.ll >> (30 - in.normal_exp);
    return in.sign ? -tmp : tmp;
}
