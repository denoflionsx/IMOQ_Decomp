#define FLOAT
#include "libgcc_fp.h"

extern void __unpack_f(float* src, fp_number_type* dst);
extern double __make_dp(fp_class_type class, unsigned int sign, int exp, unsigned long long frac);

double fptodp(float arg_a)
{
    fp_number_type in;

    __unpack_f(&arg_a, &in);
    return __make_dp(in.class, in.sign, in.normal_exp, (unsigned long long)in.fraction.ll << 30);
}
