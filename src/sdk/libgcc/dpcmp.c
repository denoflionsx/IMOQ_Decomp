#include "libgcc_fp.h"

extern void __unpack_d(double* src, fp_number_type* dst);
extern int __fpcmp_parts_d(fp_number_type* a, fp_number_type* b);

int dpcmp(double arg_a, double arg_b)
{
    fp_number_type a, b;

    __unpack_d(&arg_a, &a);
    __unpack_d(&arg_b, &b);
    return __fpcmp_parts_d(&a, &b);
}
