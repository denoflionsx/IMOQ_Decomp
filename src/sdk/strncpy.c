#include "string.h"
#include "ee_mmi.h"

char* strncpy(char* dst, const char* src, unsigned int n)
{
    char* original = dst;
    unsigned int alignment = (unsigned int)dst | (unsigned int)src;
    unsigned int block_size = (alignment & 15) ? 8 : 16;
    const unsigned long ones = 0x0101010101010101UL;
    const unsigned long high_bits = 0x8080808080808080UL;
    unsigned long word;

    if (!(alignment & 7) && n >= block_size) {
        if (!(alignment & 15)) {
            u_long128 packed_ones = ee_pcpyld(ones, ones);
            u_long128 packed_high_bits = ee_pcpyld(high_bits, high_bits);
            u_long128 value = ee_pnot(*(const u_long128*)src);
            u_long128 difference;

            // Retail's first packed probe uses the inverted bytes in both operands.
            difference = ee_pand(ee_pand(ee_psubb(value, packed_ones), value), packed_high_bits);
            if (ee_reduce_or(difference)) {
                goto bytes;
            }
            *(u_long128*)dst = *(const u_long128*)src;
            n -= 16;
            src += 16;
            dst += 16;
            if (n < 16) {
                goto bytes;
            }
            value = *(const u_long128*)src;
            difference = ee_pand(ee_pand(ee_psubb(value, packed_ones), ee_pnot(value)), packed_high_bits);
            if (ee_reduce_or(difference)) {
                goto bytes;
            }
            word = *(const unsigned long*)src;
            goto copy_word;
        }
        word = *(const unsigned long*)src;
        for (;;) {
            if ((word - ones) & ~word & high_bits) {
                break;
            }
copy_word:
            *(unsigned long*)dst = word;
            n -= 8;
            src += 8;
            dst += 8;
            if (n < 8) {
                break;
            }
            word = *(const unsigned long*)src;
        }
    }
bytes:
    while (n) {
        n--;
        if ((*dst++ = *src++) == 0) {
            while (n--) {
                *dst++ = 0;
            }
            break;
        }
    }
    return original;
}
