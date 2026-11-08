#define FLOAT
#include "libgcc_fp.h"

extern float __pack_f(fp_number_type* src);

float __make_fp(fp_class_type class, unsigned int sign, int exp, fractype frac)
{
    fp_number_type in;

    in.class = class;
    in.sign = sign;
    in.normal_exp = exp;
    in.fraction.ll = frac;
    return __pack_f(&in);
}
