#include "string.h"
#include "ee_mmi.h"

char* strchr(const char* s, int c)
{
    const unsigned char* bytes = (const unsigned char*)s;

    c = (unsigned char)c;
    if (!((unsigned int)bytes & 7)) {
        const unsigned long ones = 0x0101010101010101UL;
        const unsigned long high_bits = 0x8080808080808080UL;
        unsigned long needle = ((unsigned long)c << 8) + c;

        needle += needle << 16;
        needle += needle << 32;
        if (!((unsigned int)bytes & 15)) {
            u_long128 packed_ones = ee_pcpyld(ones, ones);
            u_long128 packed_high_bits = ee_pcpyld(high_bits, high_bits);
            u_long128 packed_needle = ee_pcpyld(needle, needle);
            u_long128 value;
            u_long128 difference;

            for (;;) {
                value = *(const u_long128*)bytes;
                difference = ee_pand(ee_pand(ee_psubb(value, packed_ones), ee_pnot(value)), packed_high_bits);
                if (ee_reduce_or(difference)) {
                    break;
                }
                value = ee_pxor(value, packed_needle);
                difference = ee_pand(ee_pand(ee_psubb(value, packed_ones), ee_pnot(value)), packed_high_bits);
                if (ee_reduce_or(difference)) {
                    break;
                }
                bytes += 16;
            }
        }
        else {
            unsigned long value;

            for (;;) {
                value = *(const unsigned long*)bytes;
                if ((value - ones) & ~value & high_bits) {
                    break;
                }
                value ^= needle;
                if ((value - ones) & ~value & high_bits) {
                    break;
                }
                bytes += 8;
            }
        }
    }
    while (*bytes && *bytes != c) {
        bytes++;
    }
    return *bytes == c ? (char*)bytes : 0;
}
