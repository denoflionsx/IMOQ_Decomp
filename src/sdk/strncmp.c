#include "string.h"
#include "ee_mmi.h"

int strncmp(const char* a, const char* b, unsigned int n)
{
    unsigned int alignment = (unsigned int)a | (unsigned int)b;
    const unsigned long ones = 0x0101010101010101UL;
    const unsigned long high_bits = 0x8080808080808080UL;

    if (n == 0) {
        return 0;
    }
    if (!(alignment & 7)) {
        const char* left = a;
        const char* right = b;

        if (!(alignment & 15) && n >= 16) {
            u_long128 packed_ones = ee_pcpyld(ones, ones);
            u_long128 packed_high_bits = ee_pcpyld(high_bits, high_bits);
            u_long128 value;
            u_long128 zeros;

            while (!ee_reduce_or(ee_psubw(*(const u_long128*)left, *(const u_long128*)right))) {
                n -= 16;
                if (n == 0) {
                    return 0;
                }
                value = *(const u_long128*)left;
                zeros = ee_pand(ee_pand(ee_psubb(value, packed_ones), ee_pnot(value)), packed_high_bits);
                left += 16;
                if (ee_reduce_or(zeros)) {
                    return 0;
                }
                right += 16;
                if (n < 16) {
                    break;
                }
            }
        }
        else if (n >= 8) {
            unsigned long value;

            while (*(const unsigned long*)left == *(const unsigned long*)right) {
                n -= 8;
                if (n == 0) {
                    return 0;
                }
                value = *(const unsigned long*)left;
                left += 8;
                if ((value - ones) & ~value & high_bits) {
                    return 0;
                }
                right += 8;
                if (n < 8) {
                    break;
                }
            }
        }
        a = left;
        b = right;
    }
    while (n-- && *a == *b) {
        if (n == 0) {
            return 0;
        }
        if (*a == 0) {
            return 0;
        }
        a++;
        b++;
    }
    return (unsigned char)*a - (unsigned char)*b;
}
