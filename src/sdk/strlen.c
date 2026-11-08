#include "string.h"
#include "ee_mmi.h"

unsigned int strlen(const char* s)
{
    const char* scan = s;
    const unsigned long ones = 0x0101010101010101UL;
    const unsigned long high_bits = 0x8080808080808080UL;

    if (!((unsigned int)scan & 7)) {
        if (!((unsigned int)scan & 15)) {
            const u_long128* quads = (const u_long128*)scan;
            u_long128 packed_ones = ee_pcpyld(ones, ones);
            u_long128 packed_high_bits = ee_pcpyld(high_bits, high_bits);
            u_long128 value;
            u_long128 difference;

            for (;;) {
                value = *quads;
                difference = ee_pand(ee_pand(ee_psubb(value, packed_ones), ee_pnot(value)), packed_high_bits);
                if (ee_reduce_or(difference)) {
                    break;
                }
                quads++;
            }
            scan = (const char*)quads;
        }
        else {
            const unsigned long* words = (const unsigned long*)scan;
            unsigned long value = *words;

            while (!((value - ones) & ~value & high_bits)) {
                words++;
                value = *words;
            }
            scan = (const char*)words;
        }
    }
    while (*scan) {
        scan++;
    }
    return scan - s;
}
