#include "libgcc_fp.h"

extern void __unpack_d(double* src, fp_number_type* dst);
extern float __make_fp(fp_class_type class, unsigned int sign, int exp, unsigned int frac);

float dptofp(double arg_a)
{
    fp_number_type in;
    unsigned int frac;

    __unpack_d(&arg_a, &in);
    frac = in.fraction.ll >> 30;
    if (in.fraction.ll & 0x3FFFFFFF) {
        frac |= 1;
    }

    return __make_fp(in.class, in.sign, in.normal_exp, frac);
}
