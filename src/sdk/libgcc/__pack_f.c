#define FLOAT
#include "libgcc_fp.h"

typedef union {
    float value;
    struct {
        unsigned int fraction : 23;
        unsigned int exp : 8;
        unsigned int sign : 1;
    } bits;
} packed_float;

float __pack_f(fp_number_type* src)
{
    packed_float result;
    fractype fraction = src->fraction.ll;
    unsigned int sign = src->sign;
    int exp = 0;

    if (iszero(src)) {
        fraction = 0;
    }
    else if (fraction != 0) {
        if (src->normal_exp < -126) {
            fraction = 0;
        }
        else if (src->normal_exp > 128) {
            exp = 255;
            fraction = 0;
        }
        else {
            exp = src->normal_exp + 127;
            if ((fraction & 0x7F) == 0x40) {
                if (fraction & 0x80) {
                    fraction += 0x40;
                }
            }
            else {
                fraction += 0x3F;
            }

            if (fraction >= 0x80000000U) {
                fraction >>= 1;
                exp++;
            }

            fraction >>= 7;
        }
    }

    result.bits.fraction = fraction;
    result.bits.exp = exp;
    result.bits.sign = sign;
    return result.value;
}
