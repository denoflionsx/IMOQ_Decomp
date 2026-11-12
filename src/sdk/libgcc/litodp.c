#include "libgcc_fp.h"

extern double __pack_d(fp_number_type* src);

double litodp(int arg_a)
{
    fp_number_type in;

    in.class = CLASS_NUMBER;
    in.sign = arg_a < 0;
    if (arg_a == 0) {
        in.class = CLASS_ZERO;
    }
    else {
        in.normal_exp = 60;
        if (in.sign) {
            if (arg_a == (-2147483647 - 1)) {
                return -2147483648.0;
            }

            in.fraction.ll = -arg_a;
        }
        else {
            in.fraction.ll = arg_a;
        }

        while (in.fraction.ll < 0x1000000000000000ULL) {
            in.fraction.ll <<= 1;
            in.normal_exp--;
        }
    }

    return __pack_d(&in);
}
