#include "libgcc_fp.h"

typedef union {
    double value;
    struct {
        fractype fraction : 52 __attribute__((packed));
        unsigned int exp : 11 __attribute__((packed));
        unsigned int sign : 1 __attribute__((packed));
    } bits;
} packed_double;

double __pack_d(fp_number_type* src)
{
    packed_double result;
    fractype fraction = src->fraction.ll;
    unsigned int sign = src->sign;
    int exp = 0;

    if (isnan(src)) {
        exp = 0x7FF;
        fraction |= 0x0008000000000000ULL;
    }
    else if (isinf(src)) {
        exp = 0x7FF;
        fraction = 0;
    }
    else if (iszero(src)) {
        fraction = 0;
    }
    else if (fraction != 0) {
        if (src->normal_exp < -1022) {
            fraction = 0;
        }
        else if (src->normal_exp > 1023) {
            exp = 0x7FF;
            fraction = 0;
        }
        else {
            exp = src->normal_exp + 1023;
            if ((fraction & 0xFF) == 0x80) {
                if (fraction & 0x100) {
                    fraction += 0x80;
                }
            }
            else {
                fraction += 0x7F;
            }

            if (fraction >= (1ULL << 61)) {
                fraction >>= 1;
                exp++;
            }

            fraction >>= 8;
        }
    }

    result.bits.fraction = fraction;
    result.bits.exp = exp;
    result.bits.sign = sign;
    return result.value;
}
