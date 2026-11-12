#include "libgcc_fp.h"

extern double __pack_d(fp_number_type* src);

double __make_dp(fp_class_type class, unsigned int sign, int exp, fractype frac)
{
    fp_number_type in;

    in.class = class;
    in.sign = sign;
    in.normal_exp = exp;
    in.fraction.ll = frac;
    return __pack_d(&in);
}
