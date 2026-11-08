#include "string.h"

typedef int quadword_vector __attribute__((mode(V2DI)));
typedef int byte_vector __attribute__((mode(V16QI)));

typedef union {
    quadword_vector vector;
    byte_vector bytes;
    unsigned long halves[2];
} quadword_buffer;

char* strcpy(char* dst, const char* src)
{
    char* bytes_dst = dst;
    const char* bytes_src = src;
    unsigned int alignment = (unsigned int)bytes_dst | (unsigned int)bytes_src;
    const unsigned long ones = 0x0101010101010101UL;
    const unsigned long high_bits = 0x8080808080808080UL;

    if (!(alignment & 7)) {
        if (!(alignment & 15)) {
            quadword_vector* quads_dst = (quadword_vector*)bytes_dst;
            const quadword_vector* quads_src = (const quadword_vector*)bytes_src;
            quadword_buffer packed_ones;
            quadword_buffer packed_high_bits;
            quadword_buffer value;
            quadword_buffer difference;
            quadword_vector inverse;

            packed_ones.halves[0] = packed_ones.halves[1] = ones;
            packed_high_bits.halves[0] = packed_high_bits.halves[1] = high_bits;
            for (;;) {
                value.vector = *quads_src;
                difference.bytes = __builtin_mips5900_psubb(value.bytes, packed_ones.bytes);
                inverse = __builtin_mips5900_pnor(value.vector, value.vector);
                difference.vector = __builtin_mips5900_pand(difference.vector, inverse);
                difference.vector = __builtin_mips5900_pand(difference.vector, packed_high_bits.vector);
                if (difference.halves[0] | difference.halves[1]) {
                    break;
                }
                *quads_dst++ = value.vector;
                quads_src++;
            }
            bytes_dst = (char*)quads_dst;
            bytes_src = (const char*)quads_src;
        }
        else {
            unsigned long* words_dst = (unsigned long*)bytes_dst;
            const unsigned long* words_src = (const unsigned long*)bytes_src;
            unsigned long value = *words_src;

            while (!((value - ones) & ~value & high_bits)) {
                *words_dst++ = value;
                words_src++;
                value = *words_src;
            }
            bytes_dst = (char*)words_dst;
            bytes_src = (const char*)words_src;
        }
    }
    while ((*bytes_dst++ = *bytes_src++) != 0) {
    }
    return dst;
}
