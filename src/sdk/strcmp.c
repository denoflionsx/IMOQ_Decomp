#include "string.h"
#include "ee_mmi.h"

int strcmp(const char* a, const char* b)
{
    unsigned int alignment = (unsigned int)a | (unsigned int)b;
    const unsigned long ones = 0x0101010101010101UL;
    const unsigned long high_bits = 0x8080808080808080UL;

    if (!(alignment & 7)) {
        if (!(alignment & 15)) {
            u_long128 packed_ones = ee_pcpyld(ones, ones);
            u_long128 packed_high_bits = ee_pcpyld(high_bits, high_bits);
            u_long128 value;
            u_long128 difference;

            while (!ee_reduce_or(ee_psubw(*(const u_long128*)a, *(const u_long128*)b))) {
                value = *(const u_long128*)a;
                difference = ee_psubb(value, packed_ones);
                difference = ee_pand(difference, ee_pnot(value));
                difference = ee_pand(difference, packed_high_bits);
                a += 16;
                if (ee_reduce_or(difference)) {
                    return 0;
                }
                b += 16;
            }
        }
        else {
            unsigned long value;

            while (*(const unsigned long*)a == *(const unsigned long*)b) {
                value = *(const unsigned long*)a;
                a += 8;
                if ((value - ones) & ~value & high_bits) {
                    return 0;
                }
                b += 8;
            }
        }
    }
    {
        unsigned char value;

        while ((value = *a) != 0) {
            if ((char)value != *b) {
                break;
            }
            a++;
            b++;
        }
    }
    return (unsigned char)*a - (unsigned char)*b;
}
