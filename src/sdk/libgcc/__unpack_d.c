#include "libgcc_fp.h"

void __unpack_d(double* src, fp_number_type* dst)
{
    fractype fraction;
    int exp;
    int sign;

    union {
        double value;
        struct {
            fractype fraction : 52 __attribute__((packed));
            unsigned int exp : 11 __attribute__((packed));
            unsigned int sign : 1 __attribute__((packed));
        } bits;
    } value;

    value.value = *src;
    fraction = value.bits.fraction;
    exp = value.bits.exp;
    sign = value.bits.sign;
    dst->sign = sign;
    if (exp == 0) {
        dst->class = CLASS_ZERO;
    }
    else if (exp == 0x7FF) {
        if (fraction == 0) {
            dst->class = CLASS_INFINITY;
        }
        else {
            if (fraction & 0x0008000000000000ULL) {
                dst->class = CLASS_QNAN;
            }
            else {
                dst->class = CLASS_SNAN;
            }

            dst->fraction.ll = fraction;
        }
    }
    else {
        dst->normal_exp = exp - 1023;
        dst->class = CLASS_NUMBER;
        dst->fraction.ll = (fraction << 8) | 0x1000000000000000ULL;
    }
}
